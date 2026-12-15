// The final post stage (Device::ApplyPostProcess): full-screen passes over the back buffer after the game's
// image-space effects and before the interface. The back buffer is copied to a scratch image, which the passes read.
// Effects run in a fixed order here: anti-aliasing first (FXAA or SMAA).
#include "RHI/Vulkan/VkDevice.h"
#include "RHI/Vulkan/ShaderSources.h"

#include <algorithm>
#include <cstring>
#include <string>

namespace rhi
{
const char* volatile g_pTonemapStatus = "original";
const char* volatile g_pBloomStatus = "game bloom";
const char* volatile g_pPostProcessStatus = "not run yet";

namespace vk
{

enum PostShader : uint32_t
{
    POST_FXAA = 1,
    POST_SMAA_EDGES,
    POST_SMAA_WEIGHTS,
    POST_SMAA_BLEND,
    POST_CAS,
    POST_GRADE,
    POST_LENS,
    POST_TONEMAP,
    POST_BLOOM_PREFILTER,
    POST_BLOOM_DOWN,
    POST_BLOOM_UP,
};

static std::string kPostVs() { return shaders::Source("post/post_vs"); }

// Bindings 0-2 sample linear, 3 point; push constants: rcpFrame.xy, frame size.zw, then per-pass values.
static std::string kPostCommon() { return shaders::Source("post/post_common"); }

// FXAA 3.11 (Timothy Lottes, NVIDIA, public domain), PC quality path with the steps of preset 29.
static std::string kFxaa() { return shaders::Source("post/fxaa"); }

// SMAA 1x (Jorge Jimenez et al., MIT), from src/ThirdParty/smaa/SMAA.hlsl in its GLSL mode. The vertex shader
// offsets are computed per pixel (they are affine in the texture coordinate). The area texture is A8L8 (R8G8 seen as
// luminance and alpha), so its two channels are .r and .a; the search texture is sampled through binding 3 (point).
static std::string kSmaaPrefix() { return shaders::Source("post/smaa_prefix"); }
static const char kSmaaLibrary[] =
#include "ThirdParty/smaa/SMAAShader.inc"
    ;
static std::string kSmaaEdges() { return shaders::Source("post/smaa_edges"); }
static std::string kSmaaWeights() { return shaders::Source("post/smaa_weights"); }
static std::string kSmaaBlend() { return shaders::Source("post/smaa_blend"); }

// AMD FidelityFX CAS (MIT), the no-scaling filter of ffx_cas.h: a 3x3 cross whose negative lobe weight comes from the
// local min/max, so flat areas and strong edges get little sharpening and nothing rings. pc.a.x is the sharpness 0..1.
static std::string kCas() { return shaders::Source("post/cas"); }

// Color grading. White balance, lift and gain in (approximately) linear light, gamma, then contrast, saturation and
// vibrance on the display-encoded value, then the LUT strip (n^2 x n, blue picks the tile) with a manual blend
// between the two nearest blue tiles. The output is dithered against 8-bit banding.
// pc.a = (contrast, saturation, vibrance, -), pc.b = (temperature, tint, lift, gain), pc.c = (gamma, lut size, -, lut amount)
static std::string kGrade() { return shaders::Source("post/grade"); }

// Lens effects in one pass: chromatic aberration (red and blue fetched along the radius, apart), a vignette whose
// corners match a 16:9 screen on wider ones (the falloff is an ellipse there, not darker corners), and film grain on
// luma, strongest in the midtones, from an integer hash (PCG) of pixel and frame, so it moves and stays exact on any
// GPU (a sin() hash loses precision at large pixel coordinates).
// pc.a = (vignette, vignette radius, grain, chromatic), pc.b.x = frame seed
static std::string kLens() { return shaders::Source("post/lens"); }

// Filmic tonemapping of the HDR final combine (scene * target/adapted luminance + bloom, unclipped). That value is
// display-encoded (1 = the old clip point), so it is linearised with 2.2, mapped and encoded again. The white point W
// (pc.a.z, in the game's units, 2-6) is where both curves reach white. The game is graded for its own straight output,
// whose shadows the curves' toes would crush (0.1 became 0.04), so below 0.3 (brightest channel) the original value
// is kept and up to 0.8 it blends into the curve: only the highlights roll off. The exposure scales the whole image.
// pc.frame = (viewport x, y, 1/w, 1/h), pc.a = (mode, exposure, W, -).
static std::string kTonemap() { return shaders::Source("post/tonemap"); }

// Mip-chain bloom (Jimenez, "Next generation post processing in Call of Duty: Advanced Warfare"): a thresholded copy,
// 13-tap downsamples (the first with Karis averaging against fireflies) and 3x3 tent upsamples, each level blended
// with the wider one below it by the scatter factor, so the result keeps the input's energy.
// Prefilter: pc.a = (threshold, knee, -, -).
static std::string kBloomPrefilter() { return shaders::Source("post/bloom_prefilter"); }
// Down: pc.b = (input texel w, h, karis, -).
static std::string kBloomDown() { return shaders::Source("post/bloom_down"); }
// Up: uTex0 = this level, uTex1 = the wider level below; pc.b = (wider level's texel w, h, scatter, intensity).
static std::string kBloomUp() { return shaders::Source("post/bloom_up"); }

static std::string PostShaderSource(uint32_t uiShader)
{
    switch (uiShader)
    {
        case POST_FXAA: return kFxaa();
        case POST_CAS: return kCas();
        case POST_GRADE: return kGrade();
        case POST_LENS: return kLens();
        case POST_TONEMAP: return kTonemap();
        case POST_BLOOM_PREFILTER: return kBloomPrefilter();
        case POST_BLOOM_DOWN: return kBloomDown();
        case POST_BLOOM_UP: return kBloomUp();
        case POST_SMAA_EDGES: return std::string(kSmaaPrefix()) + kSmaaLibrary + kSmaaEdges();
        case POST_SMAA_WEIGHTS: return std::string(kSmaaPrefix()) + kSmaaLibrary + kSmaaWeights();
        case POST_SMAA_BLEND: return std::string(kSmaaPrefix()) + kSmaaLibrary + kSmaaBlend();
        default: return std::string();
    }
}

void VulkanDevice::DestroyPostPass()
{
    for (auto& e : m_kPostPipes)
        vkDestroyPipeline(m_hDevice, e.second, 0);
    m_kPostPipes.clear();
    for (auto& e : m_kPostPS)
        vkDestroyShaderModule(m_hDevice, e.second, 0);
    m_kPostPS.clear();
    if (m_hPostVS)
        vkDestroyShaderModule(m_hDevice, m_hPostVS, 0);
    m_hPostVS = VK_NULL_HANDLE;
    if (m_hPostPipeLayout)
        vkDestroyPipelineLayout(m_hDevice, m_hPostPipeLayout, 0);
    m_hPostPipeLayout = VK_NULL_HANDLE;
    if (m_hPostSetLayout)
        vkDestroyDescriptorSetLayout(m_hDevice, m_hPostSetLayout, 0);
    m_hPostSetLayout = VK_NULL_HANDLE;
    if (m_hPostLinear)
        vkDestroySampler(m_hDevice, m_hPostLinear, 0);
    if (m_hPostPoint)
        vkDestroySampler(m_hDevice, m_hPostPoint, 0);
    m_hPostLinear = m_hPostPoint = VK_NULL_HANDLE;
    GpuImage* apImg[4] = {&m_kPostScratch, &m_kPostScratch2, &m_kSmaaEdges, &m_kSmaaWeights};
    for (GpuImage* p : apImg)
    {
        DestroyImage(*p);
        *p = GpuImage();
    }
}

bool VulkanDevice::EnsurePostPass()
{
    if (m_hPostVS && m_hPostPipeLayout && m_hPostLinear && m_hPostPoint)
        return true;
    if (!m_hPostSetLayout)
    {
        VkDescriptorSetLayoutBinding akBind[4];
        for (uint32_t i = 0; i < 4; i++)
            akBind[i] = {i, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0};
        VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
        kSet.bindingCount = 4;
        kSet.pBindings = akBind;
        if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hPostSetLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hPostPipeLayout)
    {
        VkPushConstantRange kRange = {VK_SHADER_STAGE_FRAGMENT_BIT, 0, 16 * sizeof(float)};
        VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        kLayout.setLayoutCount = 1;
        kLayout.pSetLayouts = &m_hPostSetLayout;
        kLayout.pushConstantRangeCount = 1;
        kLayout.pPushConstantRanges = &kRange;
        if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hPostPipeLayout) != VK_SUCCESS)
            return false;
    }
    VkSampler* aphSamp[2] = {&m_hPostLinear, &m_hPostPoint};
    for (int i = 0; i < 2; i++)
    {
        if (*aphSamp[i])
            continue;
        VkSamplerCreateInfo kSamp = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        kSamp.magFilter = kSamp.minFilter = i == 0 ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
        kSamp.addressModeU = kSamp.addressModeV = kSamp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        if (vkCreateSampler(m_hDevice, &kSamp, 0, aphSamp[i]) != VK_SUCCESS)
            return false;
    }
    if (!m_hPostVS)
    {
        ShaderModule kMod;
        if (!CompileModule(kPostVs(), false, "post_vs", kMod, false))
            return false;
        m_hPostVS = kMod.module;
    }
    return true;
}

VkPipeline VulkanDevice::PostPipeline(uint32_t uiShader, VkFormat eFormat, uint32_t uiSamples)
{
    uint64_t uiKey = ((uint64_t)uiShader << 40) | ((uint64_t)uiSamples << 32) | (uint32_t)eFormat;
    for (auto& e : m_kPostPipes)
        if (e.first == uiKey)
            return e.second;
    VkShaderModule hPS = VK_NULL_HANDLE;
    for (auto& e : m_kPostPS)
        if (e.first == uiShader)
            hPS = e.second;
    if (!hPS)
    {
        std::string kBody = PostShaderSource(uiShader);
        ShaderModule kMod;
        if (kBody.empty() || !CompileModule(std::string(kPostCommon()) + kBody, true, "post_ps", kMod, false))
            return VK_NULL_HANDLE;
        hPS = kMod.module;
        m_kPostPS.push_back(std::make_pair((uint64_t)uiShader, hPS));
    }
    VkPipelineShaderStageCreateInfo akStages[2] = {
        {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_VERTEX_BIT, m_hPostVS, "main"},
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
    kMs.rasterizationSamples = (VkSampleCountFlagBits)uiSamples;
    VkPipelineDepthStencilStateCreateInfo kDs = {VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    VkPipelineColorBlendAttachmentState kAtt = {};
    kAtt.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT |
                          VK_COLOR_COMPONENT_A_BIT;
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
    kInfo.layout = m_hPostPipeLayout;
    VkPipeline hPipe = VK_NULL_HANDLE;
    if (vkCreateGraphicsPipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, &hPipe) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    m_kPostPipes.push_back(std::make_pair(uiKey, hPipe));
    return hPipe;
}

bool VulkanDevice::EnsurePostImage(GpuImage& r, uint32_t uiWidth, uint32_t uiHeight, VkFormat eFormat, const char* pName)
{
    if (r.image && r.width == uiWidth && r.height == uiHeight && r.format == eFormat)
        return true;
    DestroyImage(r);
    r = GpuImage();
    VkImageCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    kInfo.imageType = VK_IMAGE_TYPE_2D;
    kInfo.format = eFormat;
    kInfo.extent = {uiWidth, uiHeight, 1};
    kInfo.mipLevels = kInfo.arrayLayers = 1;
    kInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    kInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    kInfo.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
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
    NameObject(VK_OBJECT_TYPE_IMAGE, (uint64_t)r.image, pName);
    return r.sampledView != VK_NULL_HANDLE;
}

// One full-screen triangle into kTarget, sampling phInputs (all in SHADER_READ_ONLY layout) at bindings 0.., the
// fourth binding through the point sampler.
void VulkanDevice::PostDraw(VkCommandBuffer hCmd, GpuImage& kTarget, VkImageView hTargetView, VkPipeline hPipe,
                            const VkImageView* phInputs, uint32_t uiInputs, const float* pfPush, bool bClear)
{
    Transition(hCmd, kTarget, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    kTarget.lastUse = kTarget.lastMainUse = m_uiSerial;
    VkRenderingAttachmentInfo kAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    kAtt.imageView = hTargetView;
    kAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    kAtt.loadOp = bClear ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    kAtt.clearValue.color = {{0.0f, 0.0f, 0.0f, 0.0f}};
    kAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    VkRect2D kArea = {{0, 0}, {kTarget.width, kTarget.height}};
    VkRenderingInfo kPass = {VK_STRUCTURE_TYPE_RENDERING_INFO};
    kPass.renderArea = kArea;
    kPass.layerCount = 1;
    kPass.colorAttachmentCount = 1;
    kPass.pColorAttachments = &kAtt;
    vkCmdBeginRendering(hCmd, &kPass);
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hPipe);
    VkViewport vp = {0.0f, 0.0f, (float)kTarget.width, (float)kTarget.height, 0.0f, 1.0f};
    vkCmdSetViewport(hCmd, 0, 1, &vp);
    vkCmdSetScissor(hCmd, 0, 1, &kArea);
    VkDescriptorImageInfo akImg[4];
    VkWriteDescriptorSet akWrites[4];
    for (uint32_t i = 0; i < uiInputs && i < 4; i++)
    {
        akImg[i] = {i == 3 ? m_hPostPoint : m_hPostLinear, phInputs[i], VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
        akWrites[i] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
        akWrites[i].dstBinding = i;
        akWrites[i].descriptorCount = 1;
        akWrites[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        akWrites[i].pImageInfo = &akImg[i];
    }
    vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hPostPipeLayout, 0, std::min(uiInputs, 4u),
                              akWrites);
    vkCmdPushConstants(hCmd, m_hPostPipeLayout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, 16 * sizeof(float), pfPush);
    vkCmdDraw(hCmd, 3, 1, 0, 0);
    vkCmdEndRendering(hCmd);
}

void VulkanDevice::W_ApplyPostProcess(const PostProcessParams& k, TexStorage* pSmaaArea, TexStorage* pSmaaSearch,
                                      TexStorage* pLut)
{
    ProfEffectScope kProf(this, "fx_post");
    if (m_bPostFailed || !m_pBackBuffer || !m_pBackBuffer->m_pStorage->hasImage)
        return;
    GpuImage& kBack = m_pBackBuffer->m_pStorage->img;
    if (kBack.samples != 1 || !kBack.sampledView)
    {
        g_pPostProcessStatus = "skipped: multisampled back buffer (MSAA already smooths edges)";
        return;
    }
    bool bAA = k.iAAMode > 0;
    bool bSmaa = k.iAAMode == 2;
    bool bCas = k.fSharpen > 0.0f;
    bool bGrade = k.bGrade;
    bool bLens = k.fVignette > 0.0f || k.fGrain > 0.0f || k.fChromatic > 0.0f;
    if (pLut && (!pLut->hasImage || !pLut->img.sampledView))
        pLut = nullptr;
    int iPasses = (bAA ? 1 : 0) + (bGrade ? 1 : 0) + (bCas ? 1 : 0) + (bLens ? 1 : 0);
    if (bSmaa && (!pSmaaArea || !pSmaaArea->hasImage || !pSmaaArea->img.sampledView || !pSmaaSearch ||
                  !pSmaaSearch->hasImage || !pSmaaSearch->img.sampledView))
    {
        g_pPostProcessStatus = "skipped: SMAA lookup textures missing";
        return;
    }
    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    uint32_t w = kBack.width, h = kBack.height;
    bool bOk = EnsurePostPass() && EnsurePostImage(m_kPostScratch, w, h, kBack.format, "PostScratch");
    VkPipeline hFxaa = VK_NULL_HANDLE, hEdges = VK_NULL_HANDLE, hWeights = VK_NULL_HANDLE, hBlend = VK_NULL_HANDLE,
               hCas = VK_NULL_HANDLE, hGrade = VK_NULL_HANDLE, hLens = VK_NULL_HANDLE;
    if (bOk && bAA && !bSmaa)
        bOk = (hFxaa = PostPipeline(POST_FXAA, kBack.format)) != VK_NULL_HANDLE;
    if (bOk && bSmaa)
        bOk = EnsurePostImage(m_kSmaaEdges, w, h, VK_FORMAT_R8G8_UNORM, "SMAAEdges") &&
              EnsurePostImage(m_kSmaaWeights, w, h, VK_FORMAT_R8G8B8A8_UNORM, "SMAAWeights") &&
              (hEdges = PostPipeline(POST_SMAA_EDGES, VK_FORMAT_R8G8_UNORM)) &&
              (hWeights = PostPipeline(POST_SMAA_WEIGHTS, VK_FORMAT_R8G8B8A8_UNORM)) &&
              (hBlend = PostPipeline(POST_SMAA_BLEND, kBack.format));
    if (bOk && bCas)
        bOk = (hCas = PostPipeline(POST_CAS, kBack.format)) != VK_NULL_HANDLE;
    if (bOk && bGrade)
        bOk = (hGrade = PostPipeline(POST_GRADE, kBack.format)) != VK_NULL_HANDLE;
    if (bOk && bLens)
        bOk = (hLens = PostPipeline(POST_LENS, kBack.format)) != VK_NULL_HANDLE;
    // With more than one pass the passes ping-pong between the second scratch image and the first (free once read).
    if (bOk && iPasses > 1)
        bOk = EnsurePostImage(m_kPostScratch2, w, h, kBack.format, "PostScratch2");
    if (!bOk)
    {
        m_bPostFailed = true;
        Log("Vulkan: post process stage unavailable (pipeline or image creation failed)");
        g_pPostProcessStatus = "failed: pipeline or image creation (see log)";
        return;
    }

    // The frame so far into the scratch image, which the first pass reads.
    GpuImage& kScratch = m_kPostScratch;
    Transition(hCmd, kBack, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    Transition(hCmd, kScratch, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    VkImageCopy kCopy = {};
    kCopy.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    kCopy.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    kCopy.extent = {w, h, 1};
    vkCmdCopyImage(hCmd, kBack.image, kBack.layout, kScratch.image, kScratch.layout, 1, &kCopy);
    Transition(hCmd, kScratch, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    kScratch.lastUse = kScratch.lastMainUse = m_uiSerial;

    // Each pass reads pIn and writes the next ping-pong image, the last one the back buffer.
    GpuImage* pIn = &kScratch;
    GpuImage* apPing[2] = {&m_kPostScratch2, &m_kPostScratch};
    int iPing = 0;
    GpuImage* pOut = nullptr;
    VkImageView hOutView = VK_NULL_HANDLE;
    auto NextTarget = [&]()
    {
        if (--iPasses == 0)
        {
            pOut = &kBack;
            hOutView = m_pBackBuffer->AttachmentView();
        }
        else
        {
            pOut = apPing[iPing];
            iPing ^= 1;
            hOutView = pOut->sampledView;
        }
    };
    auto PassDone = [&]()
    {
        if (pOut != &kBack)
        {
            Transition(hCmd, *pOut, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
            pIn = pOut;
        }
    };

    float afPush[16] = {1.0f / w, 1.0f / h, (float)w, (float)h};
    if (bAA && !bSmaa)
    {
        NextTarget();
        PostDraw(hCmd, *pOut, hOutView, hFxaa, &pIn->sampledView, 1, afPush);
        PassDone();
    }
    else if (bSmaa)
    {
        TexStorage* apLut[2] = {pSmaaArea, pSmaaSearch};
        for (TexStorage* p : apLut)
        {
            Transition(hCmd, p->img, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
            p->img.lastUse = p->img.lastMainUse = m_uiSerial;
        }
        PostDraw(hCmd, m_kSmaaEdges, m_kSmaaEdges.sampledView, hEdges, &pIn->sampledView, 1, afPush, true);
        Transition(hCmd, m_kSmaaEdges, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        VkImageView ahWeightIn[4] = {m_kSmaaEdges.sampledView, pSmaaArea->img.sampledView, pSmaaArea->img.sampledView,
                                     pSmaaSearch->img.sampledView};
        PostDraw(hCmd, m_kSmaaWeights, m_kSmaaWeights.sampledView, hWeights, ahWeightIn, 4, afPush, true);
        Transition(hCmd, m_kSmaaWeights, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        NextTarget();
        VkImageView ahBlendIn[2] = {pIn->sampledView, m_kSmaaWeights.sampledView};
        PostDraw(hCmd, *pOut, hOutView, hBlend, ahBlendIn, 2, afPush);
        PassDone();
    }
    if (bGrade)
    {
        if (pLut)
        {
            Transition(hCmd, pLut->img, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
            pLut->img.lastUse = pLut->img.lastMainUse = m_uiSerial;
        }
        const float* g = k.afGrade;
        float afGrade[16] = {1.0f / w, 1.0f / h, (float)w, (float)h,
                             g[0], g[1], g[2], 0.0f,
                             g[3], g[4], g[5], g[7],
                             g[6] > 0.01f ? g[6] : 0.01f, pLut ? (float)k.iLutSize : 0.0f, 0.0f,
                             pLut ? k.fLutAmount : 0.0f};
        NextTarget();
        // Binding 1 always holds an image: the LUT, or the input again when there is none (the shader skips it).
        VkImageView ahIn[2] = {pIn->sampledView, pLut ? pLut->img.sampledView : pIn->sampledView};
        PostDraw(hCmd, *pOut, hOutView, hGrade, ahIn, 2, afGrade);
        PassDone();
    }
    if (bCas)
    {
        float afCas[16] = {1.0f / w, 1.0f / h, (float)w, (float)h, k.fSharpen};
        NextTarget();
        PostDraw(hCmd, *pOut, hOutView, hCas, &pIn->sampledView, 1, afCas);
        PassDone();
    }
    if (bLens)
    {
        uint32_t uiSeed = m_uiSerial % 4096u;
        if (m_bWorldFrozen)  // the world hold: the grain of the first frame drawn frozen
        {
            if (!m_bFrozenGrainSet)
                m_uiFrozenGrain = uiSeed, m_bFrozenGrainSet = true;
            uiSeed = m_uiFrozenGrain;
        }
        float afLens[16] = {1.0f / w,          1.0f / h, (float)w,     (float)h,     k.fVignette,
                            k.fVignetteRadius, k.fGrain, k.fChromatic, (float)uiSeed};
        NextTarget();
        PostDraw(hCmd, *pOut, hOutView, hLens, &pIn->sampledView, 1, afLens);
        PassDone();
    }
    static char s_acStatus[96];
    const char* apPart[4] = {bSmaa ? "SMAA" : bAA ? "FXAA" : nullptr,
                             bGrade ? (pLut ? "grading (LUT)" : "grading") : nullptr, bCas ? "CAS" : nullptr,
                             bLens ? "lens" : nullptr};
    s_acStatus[0] = 0;
    for (const char* p : apPart)
        if (p)
        {
            if (s_acStatus[0])
                strncat(s_acStatus, " + ", sizeof(s_acStatus) - strlen(s_acStatus) - 1);
            strncat(s_acStatus, p, sizeof(s_acStatus) - strlen(s_acStatus) - 1);
        }
    g_pPostProcessStatus = s_acStatus;

    // The engine's next draw binds its own pipeline, descriptors, buffers and dynamic state again.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
}

void VulkanDevice::W_ApplyTonemap(TexStorage* pHdr, const TonemapParams& k)
{
    ProfEffectScope kProf(this, "fx_tonemap");
    VkSurfaceObj* pRT = m_apRT[0];
    if (m_bPostFailed || !pRT || !pRT->m_pStorage->hasImage || !pHdr || !pHdr->hasImage || !pHdr->img.sampledView)
    {
        g_pTonemapStatus = "skipped: no target or HDR image";
        return;
    }
    GpuImage& kTarget = pRT->m_pStorage->img;
    GpuImage& kHdr = pHdr->img;
    uint32_t w = pRT->Width(), h = pRT->Height();
    int32_t iVX = std::max<int32_t>(0, (int32_t)m_kViewport.X), iVY = std::max<int32_t>(0, (int32_t)m_kViewport.Y);
    int32_t iVW = std::min<int32_t>((int32_t)m_kViewport.Width, (int32_t)w - iVX);
    int32_t iVH = std::min<int32_t>((int32_t)m_kViewport.Height, (int32_t)h - iVY);
    if (iVW <= 0 || iVH <= 0)
        return;
    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    VkPipeline hPipe = EnsurePostPass() ? PostPipeline(POST_TONEMAP, kTarget.format, kTarget.samples) : VK_NULL_HANDLE;
    if (!hPipe)
    {
        m_bPostFailed = true;
        Log("Vulkan: tonemapping unavailable (pipeline creation failed)");
        g_pTonemapStatus = "failed: pipeline creation (see log)";
        return;
    }
    Transition(hCmd, kHdr, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    kHdr.lastUse = kHdr.lastMainUse = m_uiSerial;
    Transition(hCmd, kTarget, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    kTarget.lastUse = kTarget.lastMainUse = m_uiSerial;

    VkRenderingAttachmentInfo kAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    kAtt.imageView = pRT->AttachmentView();
    kAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    kAtt.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    kAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    VkRect2D kArea = {{iVX, iVY}, {(uint32_t)iVW, (uint32_t)iVH}};
    VkRenderingInfo kPass = {VK_STRUCTURE_TYPE_RENDERING_INFO};
    kPass.renderArea = kArea;
    kPass.layerCount = 1;
    kPass.colorAttachmentCount = 1;
    kPass.pColorAttachments = &kAtt;
    vkCmdBeginRendering(hCmd, &kPass);
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hPipe);
    VkViewport vp = {(float)iVX, (float)iVY, (float)iVW, (float)iVH, 0.0f, 1.0f};
    vkCmdSetViewport(hCmd, 0, 1, &vp);
    vkCmdSetScissor(hCmd, 0, 1, &kArea);
    VkDescriptorImageInfo kImg = {m_hPostLinear, kHdr.sampledView, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
    VkWriteDescriptorSet kWrite = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
    kWrite.dstBinding = 0;
    kWrite.descriptorCount = 1;
    kWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    kWrite.pImageInfo = &kImg;
    vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hPostPipeLayout, 0, 1, &kWrite);
    float afPush[16] = {(float)iVX, (float)iVY, 1.0f / iVW, 1.0f / iVH, (float)k.iMode, k.fExposure, k.fWhite};
    vkCmdPushConstants(hCmd, m_hPostPipeLayout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(afPush), afPush);
    vkCmdDraw(hCmd, 3, 1, 0, 0);
    vkCmdEndRendering(hCmd);
    g_pTonemapStatus = k.iMode == 2 ? "AgX" : "ACES";

    // The engine's next draw binds its own pipeline, descriptors, buffers and dynamic state again.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
}

void VulkanDevice::W_ApplyBloom(TexStorage* pBright, const BloomParams& k)
{
    ProfEffectScope kProf(this, "fx_bloom");
    VkSurfaceObj* pRT = m_apRT[0];
    if (m_bPostFailed || !pRT || !pRT->m_pStorage->hasImage || !pBright || !pBright->hasImage ||
        !pBright->img.sampledView || pRT->m_pStorage != pBright)
    {
        g_pBloomStatus = "skipped: the bright pass is not the render target";
        return;
    }
    GpuImage& kBright = pBright->img;
    uint32_t w = kBright.width, h = kBright.height;
    const VkFormat eFormat = VK_FORMAT_R16G16B16A16_SFLOAT;
    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    bool bOk = EnsurePostPass();
    for (uint32_t i = 0; bOk && i <= kBloomLevels; i++)
    {
        uint32_t lw = std::max(1u, w >> i), lh = std::max(1u, h >> i);
        bOk = EnsurePostImage(m_akBloomDown[i], lw, lh, eFormat, "BloomDown") &&
              (i == 0 || i == kBloomLevels || EnsurePostImage(m_akBloomUp[i], lw, lh, eFormat, "BloomUp"));
    }
    VkPipeline hPre = bOk ? PostPipeline(POST_BLOOM_PREFILTER, eFormat) : VK_NULL_HANDLE;
    VkPipeline hDown = bOk ? PostPipeline(POST_BLOOM_DOWN, eFormat) : VK_NULL_HANDLE;
    VkPipeline hUp = bOk ? PostPipeline(POST_BLOOM_UP, eFormat) : VK_NULL_HANDLE;
    VkPipeline hFinal = bOk ? PostPipeline(POST_BLOOM_UP, kBright.format, kBright.samples) : VK_NULL_HANDLE;
    if (!hPre || !hDown || !hUp || !hFinal)
    {
        m_bPostFailed = true;
        Log("Vulkan: bloom unavailable (pipeline or image creation failed)");
        g_pBloomStatus = "failed: pipeline or image creation (see log)";
        return;
    }
    auto Read = [&](GpuImage& r) {
        Transition(hCmd, r, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        r.lastUse = r.lastMainUse = m_uiSerial;
        return r.sampledView;
    };
    float afPush[16] = {};
    // Thresholded copy of the bright pass, so the final pass can read it while writing the render target.
    afPush[4] = k.fThreshold;
    afPush[5] = k.fThreshold * 0.5f;
    VkImageView hIn = Read(kBright);
    PostDraw(hCmd, m_akBloomDown[0], m_akBloomDown[0].sampledView, hPre, &hIn, 1, afPush);
    for (uint32_t i = 1; i <= kBloomLevels; i++)
    {
        GpuImage& kSrc = m_akBloomDown[i - 1];
        float afDown[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1.0f / kSrc.width, 1.0f / kSrc.height, i == 1 ? 1.0f : 0.0f, 0};
        hIn = Read(kSrc);
        PostDraw(hCmd, m_akBloomDown[i], m_akBloomDown[i].sampledView, hDown, &hIn, 1, afDown);
    }
    // Up: Up[i] = mix(Down[i], tent(Up[i + 1]), scatter); the widest level has no wider one, Up[kBloomLevels] = Down.
    for (uint32_t i = kBloomLevels; i-- > 0;)
    {
        GpuImage& kWide = i + 1 == kBloomLevels ? m_akBloomDown[kBloomLevels] : m_akBloomUp[i + 1];
        float afUp[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1.0f / kWide.width, 1.0f / kWide.height, k.fScatter,
                          i == 0 ? k.fIntensity : 1.0f};
        VkImageView ahIn[2] = {Read(m_akBloomDown[i]), Read(kWide)};
        if (i == 0)
        {
            Transition(hCmd, kBright, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
            PostDraw(hCmd, kBright, pRT->AttachmentView(), hFinal, ahIn, 2, afUp);
        }
        else
            PostDraw(hCmd, m_akBloomUp[i], m_akBloomUp[i].sampledView, hUp, ahIn, 2, afUp);
    }
    g_pBloomStatus = "mip chain";

    // The engine's next draw binds its own pipeline, descriptors, buffers and dynamic state again.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
}

}  // namespace vk
}  // namespace rhi
