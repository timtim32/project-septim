// Vulkan RHI backend: screen-space ambient occlusion (GTAO).
//
// Runs between the engine's draws, over the bound render target and depth buffer (Main::DrawWorld calls it once the
// world is drawn and the depth pyramid is built, before the first person pass clears the depth). Two compute passes at
// half size into RG16F images (occlusion, linear depth): the horizon search (GTAO, below) and a 5x5 depth-aware
// denoise; then a full-screen triangle that upsamples the result bilaterally and multiplies the target by it inside the
// engine's viewport. The engine's bound pipeline, push descriptors and dynamic state are invalidated afterwards, so its
// next draw rebinds everything.
#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>
#include "RHI/Vulkan/ShaderSources.h"

namespace rhi
{
const char* volatile g_pAmbientOcclusionStatus = "not run yet";

namespace vk
{

// ---- GTAO ----------------------------------------------------------------------------------------------------------
//
// Ground-truth ambient occlusion after Jimenez et al. 2016, "Practical Real-Time Strategies for Accurate Indirect
// Occlusion", ported from Intel's XeGTAO (https://github.com/GameTechDev/XeGTAO, MIT licence, Copyright (C) 2016-2021
// Intel Corporation): the slice set-up, the horizon search with its falloff, the cosine-weighted arc integration and
// the fast acos follow XeGTAO_MainPass. Differences: half resolution; the nearest samples read the depth buffer, the
// others the pyramid's linear depth and minimum levels (BuildDepthPyramid); a 4x4 Bayer pattern replaces the Hilbert
// noise, so one 5x5 denoise pass covers it without temporal accumulation.
//
// Push constants (112 bytes), shared by the two compute passes and the composite:
//   proj = P00, P11, P20, P21                       proj2 = P22, P32, far, last min/max level
//   vp   = world viewport x, y, w, h (full px)     prm   = radius, power, fade start, fade end (view units)
//   misc = slices, max steps per slice, half w, h  misc2 = max radius (half px), 1 / far, mark stride, mark rows
// (the mark: sky ambient receivers that applied the occlusion to their ambient themselves, VkSkyAmbient.cpp; the
// composite leaves the pixels whose depth matches it; stride 0: none)
//   view = full pixel centre -> view x, y per unit depth: (x, y) * view.xy + view.zw
static std::string kGtaoCommon() { return shaders::Source("ssao/gtao_common"); }

static std::string kGtaoCS() { return shaders::Source("ssao/gtao_cs"); }

static std::string kGtaoMain() { return shaders::Source("ssao/gtao_main"); }

// 5x5 depth-aware average at half size (covers the 4x4 noise period), over a 12x12 tile of (occlusion, linear depth)
// loaded once per 8x8 group.
static std::string kGtaoDenoise() { return shaders::Source("ssao/gtao_denoise"); }

// Full size: the four nearest half-size texels, bilinear weights times depth similarity (the closest depth when none
// is similar); the sky and everything past the fade distance stay exactly 1.
static std::string kGtaoComposite() { return shaders::Source("ssao/gtao_composite"); }

void VulkanDevice::DestroyAOPass()
{
    for (auto& e : m_kGtaoComposite)
        vkDestroyPipeline(m_hDevice, e.second, 0);
    m_kGtaoComposite.clear();
    VkPipeline* aphPipes[2] = {&m_hGtaoMainPipe, &m_hGtaoDenoisePipe};
    for (VkPipeline* p : aphPipes)
    {
        if (*p)
            vkDestroyPipeline(m_hDevice, *p, 0);
        *p = VK_NULL_HANDLE;
    }
    VkShaderModule* aphMods[2] = {&m_hAOVS, &m_hGtaoCompositePS};
    for (VkShaderModule* p : aphMods)
    {
        if (*p)
            vkDestroyShaderModule(m_hDevice, *p, 0);
        *p = VK_NULL_HANDLE;
    }
    if (m_hGtaoPipeLayout)
        vkDestroyPipelineLayout(m_hDevice, m_hGtaoPipeLayout, 0);
    m_hGtaoPipeLayout = VK_NULL_HANDLE;
    if (m_hGtaoSetLayout)
        vkDestroyDescriptorSetLayout(m_hDevice, m_hGtaoSetLayout, 0);
    m_hGtaoSetLayout = VK_NULL_HANDLE;
    for (GpuImage& kImg : m_akGtaoImage)
        DestroyImage(kImg);
}

VkPipeline VulkanDevice::AOPipeline(VkShaderModule hPS, VkFormat eFormat, int iMode, VkPipelineLayout hLayout)
{
    VkPipelineShaderStageCreateInfo akStages[2] = {
        {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_VERTEX_BIT, m_hAOVS, "main"},
        {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_FRAGMENT_BIT, hPS, "main"},
    };
    VkPipelineVertexInputStateCreateInfo kVi = {VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    VkPipelineInputAssemblyStateCreateInfo kIa = {VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
    kIa.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    VkPipelineViewportStateCreateInfo kVp = {VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    kVp.viewportCount = kVp.scissorCount = 1;
    VkPipelineRasterizationStateCreateInfo kRs = {VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    kRs.polygonMode = VK_POLYGON_MODE_FILL;
    kRs.cullMode = VK_CULL_MODE_NONE;
    kRs.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    kRs.lineWidth = 1.0f;
    VkPipelineMultisampleStateCreateInfo kMs = {VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    kMs.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo kDs = {VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    VkPipelineColorBlendAttachmentState kAtt = {};
    if (iMode == kAOBlend)
    {
        // target.rgb = mix(target.rgb, out.rgb, out.a); alpha kept
        kAtt.blendEnable = VK_TRUE;
        kAtt.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
        kAtt.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        kAtt.colorBlendOp = VK_BLEND_OP_ADD;
        kAtt.srcAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
        kAtt.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        kAtt.alphaBlendOp = VK_BLEND_OP_ADD;
        kAtt.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT;
    }
    else if (iMode == kAOMultiply)
    {
        // target.rgb *= occlusion; alpha kept
        kAtt.blendEnable = VK_TRUE;
        kAtt.srcColorBlendFactor = VK_BLEND_FACTOR_ZERO;
        kAtt.dstColorBlendFactor = VK_BLEND_FACTOR_SRC_COLOR;
        kAtt.colorBlendOp = VK_BLEND_OP_ADD;
        kAtt.srcAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
        kAtt.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        kAtt.alphaBlendOp = VK_BLEND_OP_ADD;
        kAtt.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT;
    }
    else if (iMode == kAOVolume)
    {
        // target.rgb = target.rgb * out.a + out.rgb (transmittance, in-scattered light); alpha kept
        kAtt.blendEnable = VK_TRUE;
        kAtt.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
        kAtt.dstColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
        kAtt.colorBlendOp = VK_BLEND_OP_ADD;
        kAtt.srcAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
        kAtt.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        kAtt.alphaBlendOp = VK_BLEND_OP_ADD;
        kAtt.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT;
    }
    else if (iMode == kAOAdd)
    {
        // target.rgb += out.rgb; alpha kept
        kAtt.blendEnable = VK_TRUE;
        kAtt.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
        kAtt.dstColorBlendFactor = VK_BLEND_FACTOR_ONE;
        kAtt.colorBlendOp = VK_BLEND_OP_ADD;
        kAtt.srcAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
        kAtt.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        kAtt.alphaBlendOp = VK_BLEND_OP_ADD;
        kAtt.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT;
    }
    else if (iMode == kAOWriteAll)
        kAtt.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT |
                              VK_COLOR_COMPONENT_A_BIT;   // write the output with its alpha
    else
        kAtt.colorWriteMask = eFormat == VK_FORMAT_R8_UNORM
                                  ? VK_COLOR_COMPONENT_R_BIT
                                  : VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT;
    VkPipelineColorBlendStateCreateInfo kCb = {VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    kCb.attachmentCount = 1;
    kCb.pAttachments = &kAtt;
    static const VkDynamicState akDyn[2] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    VkPipelineDynamicStateCreateInfo kDyn = {VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
    kDyn.dynamicStateCount = 2;
    kDyn.pDynamicStates = akDyn;
    VkPipelineRenderingCreateInfo kRend = {VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    kRend.colorAttachmentCount = 1;
    kRend.pColorAttachmentFormats = &eFormat;
    VkGraphicsPipelineCreateInfo kInfo = {VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    kInfo.pNext = &kRend;
    kInfo.stageCount = 2;
    kInfo.pStages = akStages;
    kInfo.pVertexInputState = &kVi;
    kInfo.pInputAssemblyState = &kIa;
    kInfo.pViewportState = &kVp;
    kInfo.pRasterizationState = &kRs;
    kInfo.pMultisampleState = &kMs;
    kInfo.pDepthStencilState = &kDs;
    kInfo.pColorBlendState = &kCb;
    kInfo.pDynamicState = &kDyn;
    kInfo.layout = hLayout;
    VkPipeline hPipe = VK_NULL_HANDLE;
    if (vkCreateGraphicsPipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, &hPipe) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    return hPipe;
}

// The full-screen triangle the composites draw (also used by the contact shadows).
bool VulkanDevice::EnsureAOVertexShader()
{
    if (m_hAOVS)
        return true;
    const std::string kVs = shaders::Source("ssao/vs");
    ShaderModule kMod;
    if (!CompileModule(kVs, false, "ssao_vs", kMod, false))
        return false;
    m_hAOVS = kMod.module;
    return true;
}

// GTAO's final power per strength unit: visibility^(power * strength / 100).
static const float kGtaoPowerPerStrength = 0.7f;

bool VulkanDevice::EnsureGtaoPass()
{
    if (m_hGtaoMainPipe && m_hGtaoDenoisePipe && m_hGtaoCompositePS && m_hAOVS)
        return true;
    VkFormatProperties kProps = {};
    vkGetPhysicalDeviceFormatProperties(m_hPhysical, VK_FORMAT_R16G16_SFLOAT, &kProps);
    if (!(kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT) ||
        !(kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT))
    {
        Log("Vulkan: GTAO unavailable: RG16F is not a storage image here");
        return false;
    }
    if (!m_hGtaoSetLayout)
    {
        const VkShaderStageFlags eBoth = VK_SHADER_STAGE_COMPUTE_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        VkDescriptorSetLayoutBinding akBind[6] = {
            {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, eBoth, 0},
            {1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, eBoth, 0},
            {2, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, eBoth, 0},
            {3, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
            {4, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, eBoth, 0},
            {5, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},  // the receiver tag
        };
        VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
        kSet.bindingCount = 6;
        kSet.pBindings = akBind;
        if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hGtaoSetLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hGtaoPipeLayout)
    {
        VkPushConstantRange kRange = {VK_SHADER_STAGE_COMPUTE_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0,
                                      28 * sizeof(float)};
        VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        kLayout.setLayoutCount = 1;
        kLayout.pSetLayouts = &m_hGtaoSetLayout;
        kLayout.pushConstantRangeCount = 1;
        kLayout.pPushConstantRanges = &kRange;
        if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hGtaoPipeLayout) != VK_SUCCESS)
            return false;
    }
    if (!EnsureAOVertexShader())
        return false;
    if (!m_hGtaoCompositePS)
    {
        ShaderModule kMod;
        if (!CompileModule(std::string(kGtaoCommon()) + kGtaoComposite(), true, "gtao_composite_ps", kMod, false))
            return false;
        m_hGtaoCompositePS = kMod.module;
    }
    struct
    {
        VkPipeline* p;
        std::string body;
        const char* name;
    } akCS[2] = {{&m_hGtaoMainPipe, kGtaoMain(), "gtao_main_cs"},
                 {&m_hGtaoDenoisePipe, kGtaoDenoise(), "gtao_denoise_cs"}};
    for (auto& c : akCS)
    {
        if (*c.p)
            continue;
        ShaderModule kMod;
        if (!CompileModule(std::string(kGtaoCommon()) + kGtaoCS() + c.body, ShaderCompiler::STAGE_COMPUTE, c.name, kMod,
                           false))
            return false;
        VkComputePipelineCreateInfo kInfo = {VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO};
        kInfo.stage = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_COMPUTE_BIT,
                       kMod.module, "main"};
        kInfo.layout = m_hGtaoPipeLayout;
        VkResult r = vkCreateComputePipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, c.p);
        vkDestroyShaderModule(m_hDevice, kMod.module, 0);
        if (r != VK_SUCCESS)
        {
            *c.p = VK_NULL_HANDLE;
            return false;
        }
    }
    return true;
}

bool VulkanDevice::EnsureGtaoImages(uint32_t uiWidth, uint32_t uiHeight)
{
    if (m_akGtaoImage[0].image && m_akGtaoImage[0].width == uiWidth && m_akGtaoImage[0].height == uiHeight)
        return true;
    for (GpuImage& r : m_akGtaoImage)
    {
        DestroyImage(r);
        VkImageCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        kInfo.imageType = VK_IMAGE_TYPE_2D;
        kInfo.format = VK_FORMAT_R16G16_SFLOAT;   // occlusion, linear depth
        kInfo.extent = {uiWidth, uiHeight, 1};
        kInfo.mipLevels = kInfo.arrayLayers = 1;
        kInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        kInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        kInfo.usage = VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
        VmaAllocationCreateInfo kAlloc = {};
        kAlloc.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
        kAlloc.flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT;
        if (vmaCreateImage(m_hAllocator, &kInfo, &kAlloc, &r.image, &r.alloc, 0) != VK_SUCCESS)
        {
            r = GpuImage();
            return false;
        }
        r.format = kInfo.format;
        r.aspect = VK_IMAGE_ASPECT_COLOR_BIT;
        r.width = uiWidth;
        r.height = uiHeight;
        r.usage = kInfo.usage;
        r.viewType = VK_IMAGE_VIEW_TYPE_2D;
        r.layout = VK_IMAGE_LAYOUT_UNDEFINED;
        r.sampledView = CreateView(r, VK_IMAGE_VIEW_TYPE_2D, 0, 1, 0, 1, false, 0);
        NameObject(VK_OBJECT_TYPE_IMAGE, (uint64_t)r.image, "GTAO");
    }
    Log("Vulkan: GTAO images %ux%u", uiWidth, uiHeight);
    return true;
}

void VulkanDevice::ApplyGtao(const AmbientOcclusionParams& k, GpuImage& kColor, GpuImage& kDepth, VkImageView hTarget,
                             uint32_t w, uint32_t h, const int32_t aiView[4])
{
    uint32_t hw = (w + 1) / 2, hh = (h + 1) / 2;
    const FrameParams& f = m_kFrameParams;
    if (m_uiPyrBuiltPresent != m_uiPresents || m_kPyrLinear.width != hw || m_kPyrLinear.height != hh ||
        !m_bHaveFrameParams || f.fFar <= 0.0f || !m_hDbgSampler)
    {
        g_pAmbientOcclusionStatus = "skipped: depth pyramid not built this frame";
        return;
    }
    VkCommandBuffer hCmd = MainCmd();
    VkPipeline hComposite = VK_NULL_HANDLE;
    if (EnsureGtaoPass() && EnsureGtaoImages(hw, hh))
    {
        uint64_t uiKey = ((uint64_t)kColor.format << 1) | (k.bDebug ? 0 : 1);
        for (auto& e : m_kGtaoComposite)
            if (e.first == uiKey)
                hComposite = e.second;
        if (!hComposite)
        {
            hComposite = AOPipeline(m_hGtaoCompositePS, kColor.format, !k.bDebug, m_hGtaoPipeLayout);
            if (hComposite)
                m_kGtaoComposite.push_back(std::make_pair(uiKey, hComposite));
        }
    }
    if (!hComposite)
    {
        m_bAOFailed = true;
        Log("Vulkan: GTAO unavailable (pipeline or image creation failed)");
        g_pAmbientOcclusionStatus = "failed: pipeline or image creation (see log)";
        return;
    }

    static const float s_afSlices[3] = {2.0f, 3.0f, 4.0f}, s_afSteps[3] = {2.0f, 3.0f, 3.0f};
    int iQ = std::min(std::max(k.iQuality, 0), 2);
    float afPC[28] = {k.fP00, k.fP11, k.fP20, k.fP21,
                      k.fP22, k.fP32, f.fFar, (float)(m_kPyrLevelViews.size() - 1),
                      (float)aiView[0], (float)aiView[1], (float)aiView[2], (float)aiView[3],
                      k.fRadius, kGtaoPowerPerStrength * k.fIntensity, k.fFadeStart, k.fFadeEnd,
                      s_afSlices[iQ], s_afSteps[iQ], (float)hw, (float)hh,
                      std::max(2.0f, (float)aiView[3] * 0.125f), 1.0f / f.fFar, 0.0f, 0.0f,
                      // ndc = ((p - v.xy) / v.zw * 2 - 1) with y flipped; view = (ndc - P2x) / Pxx, per unit depth
                      2.0f / ((float)aiView[2] * k.fP00), -2.0f / ((float)aiView[3] * k.fP11),
                      (-1.0f - 2.0f * (float)aiView[0] / (float)aiView[2] - k.fP20) / k.fP00,
                      (1.0f + 2.0f * (float)aiView[1] / (float)aiView[3] - k.fP21) / k.fP11};
    const VkShaderStageFlags eBoth = VK_SHADER_STAGE_COMPUTE_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    // Pixels the sky ambient receivers occluded themselves this frame (not in the debug view, which shows it all).
    bool bMark = !k.bDebug && m_bSkyAOActive && m_uiSkyMarkPresent == m_uiPresents && m_kRecvTag.image;
    if (bMark)
    {
        afPC[22] = (float)m_kRecvTag.width;
        afPC[23] = (float)std::min<uint32_t>(std::min(m_uiSkyMarkRows, m_kRecvTag.height), h);
    }
    bool bTag = RecvTagReadable(hCmd);   // binding 5 holds the tag (1x1 before any receiver used it)

    // The depth buffer readable by compute and fragment shaders (an execution and memory dependency on its writes
    // even when it already is in its sampled layout); the GTAO images: earlier reads done before they are written.
    VkImageMemoryBarrier2 akBar[3];
    akBar[0] = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    akBar[0].srcStageMask = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    akBar[0].srcAccessMask = VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    akBar[0].dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    akBar[0].dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
    akBar[0].oldLayout = kDepth.layout;
    akBar[0].newLayout = SampledLayout(kDepth);
    akBar[0].srcQueueFamilyIndex = akBar[0].dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    akBar[0].image = kDepth.image;
    akBar[0].subresourceRange = {kDepth.aspect, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS};
    for (int i = 0; i < 2; i++)
    {
        VkImageMemoryBarrier2& b = akBar[1 + i];
        b = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
        b.srcStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
        b.dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
        b.dstAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT | VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
        b.oldLayout = m_akGtaoImage[i].layout == VK_IMAGE_LAYOUT_GENERAL ? VK_IMAGE_LAYOUT_GENERAL
                                                                         : VK_IMAGE_LAYOUT_UNDEFINED;
        b.newLayout = VK_IMAGE_LAYOUT_GENERAL;
        b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        b.image = m_akGtaoImage[i].image;
        b.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
        m_akGtaoImage[i].layout = VK_IMAGE_LAYOUT_GENERAL;
    }
    VkDependencyInfo kDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    kDep.imageMemoryBarrierCount = 3;
    kDep.pImageMemoryBarriers = akBar;
    vkCmdPipelineBarrier2(hCmd, &kDep);
    kDepth.layout = SampledLayout(kDepth);

    // Bindings: 0 depth, 1 linear depth, 2 min/max levels, 3 the target (compute), 4 the occlusion read, 5 the mark
    // (composite).
    auto Push = [&](VkPipelineBindPoint eBind, VkImageView hDst, VkImageView hSrc) {
        VkDescriptorImageInfo akImg[5] = {{m_hDbgSampler, kDepth.sampledView, SampledLayout(kDepth)},
                                          {m_hDbgSampler, m_kPyrLinear.sampledView, VK_IMAGE_LAYOUT_GENERAL},
                                          {m_hDbgSampler, m_kPyrMinMax.sampledView, VK_IMAGE_LAYOUT_GENERAL},
                                          {VK_NULL_HANDLE, hDst, VK_IMAGE_LAYOUT_GENERAL},
                                          {m_hDbgSampler, hSrc, VK_IMAGE_LAYOUT_GENERAL}};
        VkWriteDescriptorSet akWrites[5];
        uint32_t n = 0;
        for (uint32_t i = 0; i < 5; i++)
        {
            if (i == 3 && !hDst)
                continue;
            VkWriteDescriptorSet& wr = akWrites[n++];
            wr = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
            wr.dstBinding = i;
            wr.descriptorCount = 1;
            wr.descriptorType = i == 3 ? VK_DESCRIPTOR_TYPE_STORAGE_IMAGE : VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            wr.pImageInfo = &akImg[i];
        }
        VkDescriptorImageInfo kMark = {m_hDbgSampler, m_kRecvTag.sampledView, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
        VkWriteDescriptorSet kMarkWrite = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
        if (eBind == VK_PIPELINE_BIND_POINT_GRAPHICS && bTag)
        {
            kMarkWrite.dstBinding = 5;
            kMarkWrite.descriptorCount = 1;
            kMarkWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            kMarkWrite.pImageInfo = &kMark;
        }
        vkCmdPushDescriptorSetKHR(hCmd, eBind, m_hGtaoPipeLayout, 0, n, akWrites);
        if (kMarkWrite.dstBinding == 5)
            vkCmdPushDescriptorSetKHR(hCmd, eBind, m_hGtaoPipeLayout, 0, 1, &kMarkWrite);
        vkCmdPushConstants(hCmd, m_hGtaoPipeLayout, eBoth, 0, sizeof(afPC), afPC);
    };
    VkMemoryBarrier2 kStep = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
    kStep.srcStageMask = kStep.dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    kStep.srcAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
    kStep.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT | VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
    VkDependencyInfo kStepDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    kStepDep.memoryBarrierCount = 1;
    kStepDep.pMemoryBarriers = &kStep;

    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_COMPUTE, m_hGtaoMainPipe);
    Push(VK_PIPELINE_BIND_POINT_COMPUTE, m_akGtaoImage[0].sampledView, m_akGtaoImage[1].sampledView);
    vkCmdDispatch(hCmd, (hw + 7) / 8, (hh + 7) / 8, 1);
    vkCmdPipelineBarrier2(hCmd, &kStepDep);
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_COMPUTE, m_hGtaoDenoisePipe);
    Push(VK_PIPELINE_BIND_POINT_COMPUTE, m_akGtaoImage[1].sampledView, m_akGtaoImage[0].sampledView);
    vkCmdDispatch(hCmd, (hw + 7) / 8, (hh + 7) / 8, 1);

    // The denoised occlusion readable by the composite; the compute depth reads chained to the fragment stages the
    // engine's next depth transition waits on.
    // The receivers' mark writes (fragment) are part of the same dependency.
    VkMemoryBarrier2 kDone = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
    kDone.srcStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    kDone.srcAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
    kDone.dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
                         VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    kDone.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT | VK_ACCESS_2_SHADER_STORAGE_READ_BIT;
    VkDependencyInfo kDoneDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    kDoneDep.memoryBarrierCount = 1;
    kDoneDep.pMemoryBarriers = &kDone;
    vkCmdPipelineBarrier2(hCmd, &kDoneDep);

    Transition(hCmd, kColor, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    VkRect2D kView = {{aiView[0], aiView[1]}, {(uint32_t)aiView[2], (uint32_t)aiView[3]}};
    VkRenderingAttachmentInfo kAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    kAtt.imageView = hTarget;
    kAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    kAtt.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    kAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    VkRenderingInfo kPass = {VK_STRUCTURE_TYPE_RENDERING_INFO};
    kPass.renderArea = kView;
    kPass.layerCount = 1;
    kPass.colorAttachmentCount = 1;
    kPass.pColorAttachments = &kAtt;
    vkCmdBeginRendering(hCmd, &kPass);
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hComposite);
    VkViewport vp = {(float)kView.offset.x, (float)kView.offset.y, (float)kView.extent.width,
                     (float)kView.extent.height, 0.0f, 1.0f};
    vkCmdSetViewport(hCmd, 0, 1, &vp);
    vkCmdSetScissor(hCmd, 0, 1, &kView);
    Push(VK_PIPELINE_BIND_POINT_GRAPHICS, VK_NULL_HANDLE, m_akGtaoImage[1].sampledView);
    vkCmdDraw(hCmd, 3, 1, 0, 0);
    vkCmdEndRendering(hCmd);

    kColor.lastUse = kColor.lastMainUse = m_uiSerial;
    kDepth.lastUse = kDepth.lastMainUse = m_uiSerial;
    m_kPyrLinear.lastUse = m_kPyrLinear.lastMainUse = m_uiSerial;
    m_kPyrMinMax.lastUse = m_kPyrMinMax.lastMainUse = m_uiSerial;
    for (GpuImage& r : m_akGtaoImage)
        r.lastUse = r.lastMainUse = m_uiSerial;
    // The next frame's sky ambient receivers read this run's image (m_akGtaoImage[1]).
    m_uiGtaoPresent = k.bDebug ? ~0ull : m_uiPresents;
    for (int i = 0; i < 4; i++)
        m_afGtaoView[i] = (float)aiView[i];
    m_fGtaoFar = f.fFar;
    g_pAmbientOcclusionStatus = k.bDebug ? "running GTAO (debug view)" : "running GTAO";
}

void VulkanDevice::W_ApplyAmbientOcclusion(const AmbientOcclusionParams& k)
{
    ProfEffectScope kProf(this, "fx_ao");
    VkSurfaceObj* pRT = m_apRT[0];
    VkSurfaceObj* pDS = m_pDS;
    if (m_bAOFailed || !pRT || !pDS || !pRT->m_pStorage->hasImage || !pDS->m_pStorage->hasImage)
        return;
    GpuImage& kColor = pRT->m_pStorage->img;
    GpuImage& kDepth = pDS->m_pStorage->img;
    if (kColor.samples != 1 || kDepth.samples != 1 || !kDepth.sampledView || k.fP00 == 0.0f || k.fP11 == 0.0f)
    {
        static int s_iLogged;
        if (!s_iLogged++)
            Log("Vulkan: ambient occlusion skipped: multisampled or unsampleable target");
        g_pAmbientOcclusionStatus = "skipped: multisampled (MSAA) or unsampleable depth";
        return;
    }
    uint32_t w = std::min(pRT->Width(), pDS->Width()), h = std::min(pRT->Height(), pDS->Height());
    int32_t iVX = std::max<int32_t>(0, (int32_t)m_kViewport.X), iVY = std::max<int32_t>(0, (int32_t)m_kViewport.Y);
    int32_t iVW = std::min<int32_t>((int32_t)m_kViewport.Width, (int32_t)w - iVX);
    int32_t iVH = std::min<int32_t>((int32_t)m_kViewport.Height, (int32_t)h - iVY);
    if (iVW <= 0 || iVH <= 0)
        return;

    EndRendering();
    const int32_t aiView[4] = {iVX, iVY, iVW, iVH};
    ApplyGtao(k, kColor, kDepth, pRT->AttachmentView(), w, h, aiView);
    // The engine's next draw binds its own pipeline, descriptors, buffers and dynamic state again.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
}

}  // namespace vk
}  // namespace rhi
