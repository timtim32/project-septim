// Vulkan RHI backend: screen-space ambient occlusion.
//
// Runs between the engine's draws, over the bound render target and depth buffer (Main::DrawWorld calls it once the
// world is drawn, before the first person pass clears the depth). Three passes into two R8 images the size of the
// target: occlusion from the depth buffer (view positions from the camera's D3D projection, normals from the depth
// gradient, a 16-sample golden-angle disk with per-pixel rotation), a depth-aware blur across and one down, then a
// full-screen triangle that multiplies the target by the result inside the engine's viewport. The engine's bound
// pipeline, push descriptors and dynamic state are invalidated afterwards, so its next draw rebinds everything.
#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>

namespace rhi
{
const char* volatile g_pAmbientOcclusionStatus = "not run yet";

namespace vk
{

// Push constants, shared by the three fragment shaders.
//   proj  = P00, P11, P20, P21        proj2 = P22, P32, radius, intensity
//   vp    = viewport x, y, w, h (px)  misc  = fade start, fade end, blur direction x, y
static const char kAOCommon[] =
    "#version 450\n"
    "layout(push_constant) uniform PC { vec4 proj; vec4 proj2; vec4 vp; vec4 misc; } pc;\n"
    "layout(set = 0, binding = 0) uniform sampler2D uDepth;\n"
    "layout(location = 0) out vec4 outColor;\n"
    "float ViewZ(float d) { return pc.proj2.y / (d - pc.proj2.x); }\n"
    "float DepthAt(ivec2 p) { return texelFetch(uDepth, p, 0).r; }\n"
    "vec3 ViewPos(ivec2 p) {\n"
    "    float z = ViewZ(DepthAt(p));\n"
    "    vec2 ndc = vec2((float(p.x) + 0.5 - pc.vp.x) / pc.vp.z * 2.0 - 1.0,\n"
    "                    1.0 - (float(p.y) + 0.5 - pc.vp.y) / pc.vp.w * 2.0);\n"
    "    return vec3(z * (ndc.x - pc.proj.z) / pc.proj.x, z * (ndc.y - pc.proj.w) / pc.proj.y, z);\n"
    "}\n"
    "bool Outside(ivec2 p, out ivec2 lo, out ivec2 hi) {\n"
    "    lo = ivec2(pc.vp.xy);\n"
    "    hi = ivec2(pc.vp.xy + pc.vp.zw) - 1;\n"
    "    return any(lessThan(p, lo)) || any(greaterThan(p, hi));\n"
    "}\n";

static const char kAOMain[] =
    "void main() {\n"
    "    ivec2 p = ivec2(gl_FragCoord.xy), lo, hi;\n"
    "    if (Outside(p, lo, hi) || DepthAt(p) >= 0.999999) { outColor = vec4(1.0); return; }\n"
    "    vec3 P = ViewPos(p);\n"
    "    if (P.z <= 0.0 || P.z >= pc.misc.y) { outColor = vec4(1.0); return; }\n"
    // The normal from the neighbour on the flatter side, so silhouettes do not bend it.
    "    vec3 pr = ViewPos(min(p + ivec2(1, 0), hi)), pl = ViewPos(max(p - ivec2(1, 0), lo));\n"
    "    vec3 pd = ViewPos(min(p + ivec2(0, 1), hi)), pu = ViewPos(max(p - ivec2(0, 1), lo));\n"
    "    vec3 dx = abs(pr.z - P.z) < abs(P.z - pl.z) ? pr - P : P - pl;\n"
    "    vec3 dy = abs(pd.z - P.z) < abs(P.z - pu.z) ? pd - P : P - pu;\n"
    "    vec3 N = normalize(cross(dx, dy));\n"
    "    if (dot(N, P) > 0.0) N = -N;\n"
    "    float r = pc.proj2.z, r2 = r * r;\n"
    "    float rPix = min(r * pc.proj.x / P.z * pc.vp.z * 0.5, pc.vp.w * 0.25);\n"
    "    if (rPix < 1.0) { outColor = vec4(1.0); return; }\n"
    "    float noise = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));\n"
    "    float ang = noise * 6.2831853;\n"
    "    const int kSamples = 16;\n"
    "    float sum = 0.0;\n"
    "    for (int i = 0; i < kSamples; i++) {\n"
    "        float t = (float(i) + 0.5) / float(kSamples);\n"
    "        float a = ang + float(i) * 2.3999632;\n"
    "        ivec2 q = clamp(p + ivec2(round(vec2(cos(a), sin(a)) * rPix * t)), lo, hi);\n"
    "        vec3 v = ViewPos(q) - P;\n"
    "        float vv = dot(v, v);\n"
    "        float falloff = clamp(1.0 - vv / r2, 0.0, 1.0);\n"
    "        sum += falloff * max(dot(v, N) * inversesqrt(vv + 1e-4) - 0.1, 0.0);\n"
    "    }\n"
    "    float ao = clamp(1.0 - pc.proj2.w * 2.0 * sum / float(kSamples), 0.0, 1.0);\n"
    "    outColor = vec4(mix(ao, 1.0, smoothstep(pc.misc.x, pc.misc.y, P.z)));\n"
    "}\n";

static const char kAOBlur[] =
    "layout(set = 0, binding = 1) uniform sampler2D uAO;\n"
    "void main() {\n"
    "    ivec2 p = ivec2(gl_FragCoord.xy), lo, hi;\n"
    "    if (Outside(p, lo, hi)) { outColor = vec4(1.0); return; }\n"
    "    float z = ViewZ(DepthAt(p));\n"
    "    ivec2 dir = ivec2(pc.misc.zw);\n"
    "    float total = 0.0, wsum = 0.0;\n"
    "    for (int i = -4; i <= 4; i++) {\n"
    "        ivec2 q = clamp(p + dir * i, lo, hi);\n"
    "        float zq = ViewZ(DepthAt(q));\n"
    "        float w = exp(-float(i * i) / 8.0) * max(0.0, 1.0 - abs(zq - z) / (0.05 * z + 1.0));\n"
    "        total += texelFetch(uAO, q, 0).r * w;\n"
    "        wsum += w;\n"
    "    }\n"
    "    outColor = vec4(wsum > 1e-4 ? total / wsum : texelFetch(uAO, p, 0).r);\n"
    "}\n";

static const char kAOComposite[] =
    "layout(set = 0, binding = 1) uniform sampler2D uAO;\n"
    "void main() {\n"
    "    float ao = texelFetch(uAO, ivec2(gl_FragCoord.xy), 0).r;\n"
    "    outColor = vec4(ao, ao, ao, 1.0);\n"
    "}\n";

void VulkanDevice::DestroyAOPass()
{
    for (auto& e : m_kAOComposite)
        vkDestroyPipeline(m_hDevice, e.second, 0);
    m_kAOComposite.clear();
    VkPipeline* aphPipes[2] = {&m_hAOPipeline, &m_hAOBlurPipeline};
    for (VkPipeline* p : aphPipes)
    {
        if (*p)
            vkDestroyPipeline(m_hDevice, *p, 0);
        *p = VK_NULL_HANDLE;
    }
    VkShaderModule* aphMods[4] = {&m_hAOVS, &m_hAOPS, &m_hAOBlurPS, &m_hAOCompositePS};
    for (VkShaderModule* p : aphMods)
    {
        if (*p)
            vkDestroyShaderModule(m_hDevice, *p, 0);
        *p = VK_NULL_HANDLE;
    }
    if (m_hAOPipeLayout)
        vkDestroyPipelineLayout(m_hDevice, m_hAOPipeLayout, 0);
    m_hAOPipeLayout = VK_NULL_HANDLE;
    if (m_hAOSetLayout)
        vkDestroyDescriptorSetLayout(m_hDevice, m_hAOSetLayout, 0);
    m_hAOSetLayout = VK_NULL_HANDLE;
    if (m_hAOSampler)
        vkDestroySampler(m_hDevice, m_hAOSampler, 0);
    m_hAOSampler = VK_NULL_HANDLE;
    for (GpuImage& kImg : m_akAOImage)
        DestroyImage(kImg);
}

VkPipeline VulkanDevice::AOPipeline(VkShaderModule hPS, VkFormat eFormat, bool bMultiply)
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
    if (bMultiply)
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
    kInfo.layout = m_hAOPipeLayout;
    VkPipeline hPipe = VK_NULL_HANDLE;
    if (vkCreateGraphicsPipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, &hPipe) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    return hPipe;
}

bool VulkanDevice::EnsureAOPass()
{
    if (m_hAOPipeline && m_hAOBlurPipeline)
        return true;
    VkFormatProperties kProps = {};
    vkGetPhysicalDeviceFormatProperties(m_hPhysical, VK_FORMAT_R8_UNORM, &kProps);
    if (!(kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT)
        || !(kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT))
        return false;
    if (!m_hAOSetLayout)
    {
        VkDescriptorSetLayoutBinding akBind[2] = {
            {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
            {1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
        };
        VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
        kSet.bindingCount = 2;
        kSet.pBindings = akBind;
        if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hAOSetLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hAOPipeLayout)
    {
        VkPushConstantRange kRange = {VK_SHADER_STAGE_FRAGMENT_BIT, 0, 16 * sizeof(float)};
        VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        kLayout.setLayoutCount = 1;
        kLayout.pSetLayouts = &m_hAOSetLayout;
        kLayout.pushConstantRangeCount = 1;
        kLayout.pPushConstantRanges = &kRange;
        if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hAOPipeLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hAOSampler)
    {
        VkSamplerCreateInfo kSamp = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        kSamp.magFilter = kSamp.minFilter = VK_FILTER_NEAREST;
        kSamp.addressModeU = kSamp.addressModeV = kSamp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        if (vkCreateSampler(m_hDevice, &kSamp, 0, &m_hAOSampler) != VK_SUCCESS)
            return false;
    }
    if (!m_hAOVS)
    {
        static const char kVs[] =
            "#version 450\n"
            "void main() {\n"
            "    vec2 p = vec2((gl_VertexIndex & 1) != 0 ? 3.0 : -1.0, (gl_VertexIndex & 2) != 0 ? 3.0 : -1.0);\n"
            "    gl_Position = vec4(p, 0.0, 1.0);\n"
            "}\n";
        ShaderModule kMod;
        if (!CompileModule(kVs, false, "ssao_vs", kMod, false))
            return false;
        m_hAOVS = kMod.module;
    }
    struct
    {
        VkShaderModule* p;
        const char* body;
        const char* name;
    } akPS[3] = {{&m_hAOPS, kAOMain, "ssao_ps"}, {&m_hAOBlurPS, kAOBlur, "ssao_blur_ps"},
                 {&m_hAOCompositePS, kAOComposite, "ssao_composite_ps"}};
    for (auto& s : akPS)
    {
        if (*s.p)
            continue;
        ShaderModule kMod;
        if (!CompileModule(std::string(kAOCommon) + s.body, true, s.name, kMod, false))
            return false;
        *s.p = kMod.module;
    }
    if (!m_hAOPipeline)
        m_hAOPipeline = AOPipeline(m_hAOPS, VK_FORMAT_R8_UNORM, false);
    if (!m_hAOBlurPipeline)
        m_hAOBlurPipeline = AOPipeline(m_hAOBlurPS, VK_FORMAT_R8_UNORM, false);
    return m_hAOPipeline && m_hAOBlurPipeline;
}

bool VulkanDevice::EnsureAOImages(uint32_t uiWidth, uint32_t uiHeight)
{
    if (m_akAOImage[0].image && m_akAOImage[0].width == uiWidth && m_akAOImage[0].height == uiHeight)
        return true;
    for (GpuImage& r : m_akAOImage)
    {
        DestroyImage(r);
        VkImageCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        kInfo.imageType = VK_IMAGE_TYPE_2D;
        kInfo.format = VK_FORMAT_R8_UNORM;
        kInfo.extent = {uiWidth, uiHeight, 1};
        kInfo.mipLevels = kInfo.arrayLayers = 1;
        kInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        kInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        kInfo.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
        VmaAllocationCreateInfo kAlloc = {};
        kAlloc.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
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
        NameObject(VK_OBJECT_TYPE_IMAGE, (uint64_t)r.image, "SSAO");
    }
    return true;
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
    VkCommandBuffer hCmd = MainCmd();
    VkPipeline hComposite = VK_NULL_HANDLE;
    if (EnsureAOPass() && EnsureAOImages(w, h))
    {
        uint64_t uiKey = ((uint64_t)kColor.format << 1) | (k.bDebug ? 0 : 1);
        for (auto& e : m_kAOComposite)
            if (e.first == uiKey)
                hComposite = e.second;
        if (!hComposite)
        {
            hComposite = AOPipeline(m_hAOCompositePS, kColor.format, !k.bDebug);
            if (hComposite)
                m_kAOComposite.push_back(std::make_pair(uiKey, hComposite));
        }
    }
    if (!hComposite)
    {
        m_bAOFailed = true;
        Log("Vulkan: ambient occlusion unavailable (pipeline or image creation failed)");
        g_pAmbientOcclusionStatus = "failed: pipeline or image creation (see log)";
        return;
    }

    float afPC[16] = {k.fP00, k.fP11, k.fP20, k.fP21, k.fP22, k.fP32, k.fRadius, k.fIntensity,
                      (float)iVX, (float)iVY, (float)iVW, (float)iVH, k.fFadeStart, k.fFadeEnd, 0.0f, 0.0f};
    Transition(hCmd, kDepth, SampledLayout(kDepth));
    kDepth.lastUse = kDepth.lastMainUse = m_uiSerial;

    // One full-screen triangle into hView over kArea, reading the depth and (when hAO) an occlusion image.
    auto Pass = [&](VkImageView hView, VkRect2D kArea, bool bLoad, VkPipeline hPipe, VkImageView hAO) {
        VkRenderingAttachmentInfo kAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
        kAtt.imageView = hView;
        kAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        kAtt.loadOp = bLoad ? VK_ATTACHMENT_LOAD_OP_LOAD : VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        kAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        VkRenderingInfo kPass = {VK_STRUCTURE_TYPE_RENDERING_INFO};
        kPass.renderArea = kArea;
        kPass.layerCount = 1;
        kPass.colorAttachmentCount = 1;
        kPass.pColorAttachments = &kAtt;
        vkCmdBeginRendering(hCmd, &kPass);
        vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hPipe);
        VkViewport vp = {(float)kArea.offset.x, (float)kArea.offset.y, (float)kArea.extent.width,
                         (float)kArea.extent.height, 0.0f, 1.0f};
        vkCmdSetViewport(hCmd, 0, 1, &vp);
        vkCmdSetScissor(hCmd, 0, 1, &kArea);
        VkDescriptorImageInfo akImg[2] = {{m_hAOSampler, kDepth.sampledView, SampledLayout(kDepth)},
                                          {m_hAOSampler, hAO, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL}};
        VkWriteDescriptorSet akWrites[2] = {{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET}, {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET}};
        for (uint32_t i = 0; i < 2; i++)
        {
            akWrites[i].dstBinding = i;
            akWrites[i].descriptorCount = 1;
            akWrites[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            akWrites[i].pImageInfo = &akImg[i];
        }
        vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hAOPipeLayout, 0, hAO ? 2 : 1, akWrites);
        vkCmdPushConstants(hCmd, m_hAOPipeLayout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(afPC), afPC);
        vkCmdDraw(hCmd, 3, 1, 0, 0);
        vkCmdEndRendering(hCmd);
    };
    VkRect2D kFull = {{0, 0}, {w, h}};
    GpuImage& kAO0 = m_akAOImage[0];
    GpuImage& kAO1 = m_akAOImage[1];

    Transition(hCmd, kAO0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    Pass(kAO0.sampledView, kFull, false, m_hAOPipeline, VK_NULL_HANDLE);
    Transition(hCmd, kAO0, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

    afPC[14] = 1.0f;   // blur across
    Transition(hCmd, kAO1, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    Pass(kAO1.sampledView, kFull, false, m_hAOBlurPipeline, kAO0.sampledView);
    Transition(hCmd, kAO1, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

    afPC[14] = 0.0f;   // and down
    afPC[15] = 1.0f;
    Transition(hCmd, kAO0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    Pass(kAO0.sampledView, kFull, false, m_hAOBlurPipeline, kAO1.sampledView);
    Transition(hCmd, kAO0, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

    Transition(hCmd, kColor, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    VkRect2D kView = {{iVX, iVY}, {(uint32_t)iVW, (uint32_t)iVH}};
    Pass(pRT->AttachmentView(), kView, true, hComposite, kAO0.sampledView);

    kColor.lastUse = kColor.lastMainUse = m_uiSerial;
    kAO0.lastUse = kAO0.lastMainUse = kAO1.lastUse = kAO1.lastMainUse = m_uiSerial;
    // The engine's next draw binds its own pipeline, descriptors, buffers and dynamic state again.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
    g_pAmbientOcclusionStatus = k.bDebug ? "running (debug view)" : "running";
}

}  // namespace vk
}  // namespace rhi
