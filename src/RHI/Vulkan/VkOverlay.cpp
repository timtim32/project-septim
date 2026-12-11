// Debug overlay (RHI/DebugOverlay.cpp): Dear ImGui's triangles over the back buffer, drawn at Present before the
// resolve and the gamma pass. Vertices and indices go through the frame's ring buffer; the font is an A8 texture.
#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>
#include <cstring>

namespace rhi
{
namespace vk
{

static const char kOverlayVs[] =
    "#version 450\n"
    "layout(push_constant) uniform PC { vec2 scale; vec2 translate; } pc;\n"
    "layout(location = 0) in vec2 aPos;\n"
    "layout(location = 1) in vec2 aUV;\n"
    "layout(location = 2) in vec4 aColor;\n"
    "layout(location = 0) out vec4 vColor;\n"
    "layout(location = 1) out vec2 vUV;\n"
    "void main() {\n"
    "    vColor = aColor;\n"
    "    vUV = aUV;\n"
    "    gl_Position = vec4(aPos * pc.scale + pc.translate, 0.0, 1.0);\n"
    "}\n";

static const char kOverlayPs[] =
    "#version 450\n"
    "layout(set = 0, binding = 0) uniform sampler2D uFont;\n"
    "layout(location = 0) in vec4 vColor;\n"
    "layout(location = 1) in vec2 vUV;\n"
    "layout(location = 0) out vec4 outColor;\n"
    "void main() {\n"
    "    outColor = vec4(vColor.rgb, vColor.a * texture(uFont, vUV).a);\n"
    "}\n";

void VulkanDevice::W_DrawOverlay(TexStorage* pFont, std::vector<uint8_t>& kFrame)
{
    m_pOverlayFont = pFont;
    m_kOverlayFrame.swap(kFrame);
}

void VulkanDevice::DestroyOverlayPass()
{
    for (auto& e : m_kOvPipelines)
        vkDestroyPipeline(m_hDevice, e.second, 0);
    m_kOvPipelines.clear();
    if (m_hOvVS)
        vkDestroyShaderModule(m_hDevice, m_hOvVS, 0);
    if (m_hOvPS)
        vkDestroyShaderModule(m_hDevice, m_hOvPS, 0);
    m_hOvVS = m_hOvPS = VK_NULL_HANDLE;
    if (m_hOvPipeLayout)
        vkDestroyPipelineLayout(m_hDevice, m_hOvPipeLayout, 0);
    m_hOvPipeLayout = VK_NULL_HANDLE;
    if (m_hOvSetLayout)
        vkDestroyDescriptorSetLayout(m_hDevice, m_hOvSetLayout, 0);
    m_hOvSetLayout = VK_NULL_HANDLE;
    if (m_hOvSampler)
        vkDestroySampler(m_hDevice, m_hOvSampler, 0);
    m_hOvSampler = VK_NULL_HANDLE;
    m_kOverlayFrame.clear();
    m_pOverlayFont = nullptr;
}

bool VulkanDevice::EnsureOverlayPass()
{
    if (m_hOvVS && m_hOvPS && m_hOvPipeLayout && m_hOvSampler)
        return true;
    if (!m_hOvSetLayout)
    {
        VkDescriptorSetLayoutBinding kBind = {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0};
        VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
        kSet.bindingCount = 1;
        kSet.pBindings = &kBind;
        if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hOvSetLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hOvPipeLayout)
    {
        VkPushConstantRange kRange = {VK_SHADER_STAGE_VERTEX_BIT, 0, 4 * sizeof(float)};
        VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        kLayout.setLayoutCount = 1;
        kLayout.pSetLayouts = &m_hOvSetLayout;
        kLayout.pushConstantRangeCount = 1;
        kLayout.pPushConstantRanges = &kRange;
        if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hOvPipeLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hOvSampler)
    {
        VkSamplerCreateInfo kSamp = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        kSamp.magFilter = kSamp.minFilter = VK_FILTER_LINEAR;
        kSamp.addressModeU = kSamp.addressModeV = kSamp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        if (vkCreateSampler(m_hDevice, &kSamp, 0, &m_hOvSampler) != VK_SUCCESS)
            return false;
    }
    if (!m_hOvVS)
    {
        ShaderModule kMod;
        if (!CompileModule(kOverlayVs, false, "overlay_vs", kMod, false))
            return false;
        m_hOvVS = kMod.module;
    }
    if (!m_hOvPS)
    {
        ShaderModule kMod;
        if (!CompileModule(kOverlayPs, true, "overlay_ps", kMod, false))
            return false;
        m_hOvPS = kMod.module;
    }
    return true;
}

VkPipeline VulkanDevice::OverlayPipeline(VkFormat eFormat, uint32_t uiSamples)
{
    uint64_t uiKey = ((uint64_t)eFormat << 8) | uiSamples;
    for (auto& e : m_kOvPipelines)
        if (e.first == uiKey)
            return e.second;
    VkPipelineShaderStageCreateInfo akStages[2] = {
        {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_VERTEX_BIT, m_hOvVS, "main"},
        {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_FRAGMENT_BIT, m_hOvPS, "main"},
    };
    VkVertexInputBindingDescription kBinding = {0, sizeof(OverlayVertex), VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription akAttr[3] = {
        {0, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(OverlayVertex, x)},
        {1, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(OverlayVertex, u)},
        {2, 0, VK_FORMAT_R8G8B8A8_UNORM, offsetof(OverlayVertex, color)},
    };
    VkPipelineVertexInputStateCreateInfo kVi = {VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    kVi.vertexBindingDescriptionCount = 1;
    kVi.pVertexBindingDescriptions = &kBinding;
    kVi.vertexAttributeDescriptionCount = 3;
    kVi.pVertexAttributeDescriptions = akAttr;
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
    kAtt.blendEnable = VK_TRUE;
    kAtt.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
    kAtt.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    kAtt.colorBlendOp = VK_BLEND_OP_ADD;
    kAtt.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    kAtt.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    kAtt.alphaBlendOp = VK_BLEND_OP_ADD;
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
    kInfo.layout = m_hOvPipeLayout;
    VkPipeline hPipe = VK_NULL_HANDLE;
    if (vkCreateGraphicsPipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, &hPipe) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    m_kOvPipelines.push_back(std::make_pair(uiKey, hPipe));
    return hPipe;
}

void VulkanDevice::RenderOverlay(VkCommandBuffer hCmd, GpuImage& kTarget, VkImageView hView)
{
    std::vector<uint8_t> kFrame;
    kFrame.swap(m_kOverlayFrame);   // one frame each DrawOverlay
    TexStorage* pFont = m_pOverlayFont;
    if (m_bOvFailed || kFrame.size() < sizeof(OverlayFrame) || !pFont || !pFont->hasImage || !pFont->img.sampledView ||
        !hView)
        return;
    OverlayFrame kHead;
    memcpy(&kHead, kFrame.data(), sizeof(kHead));
    size_t uiCmdBytes = (size_t)kHead.commandCount * sizeof(OverlayCommand);
    size_t uiVtxBytes = (size_t)kHead.vertexCount * sizeof(OverlayVertex);
    size_t uiIdxBytes = (size_t)kHead.indexCount * sizeof(uint16_t);
    if (!kHead.commandCount || !kHead.vertexCount || !kHead.indexCount ||
        kFrame.size() < sizeof(kHead) + uiCmdBytes + uiVtxBytes + uiIdxBytes)
        return;
    const OverlayCommand* pCmds = (const OverlayCommand*)(kFrame.data() + sizeof(kHead));
    const uint8_t* pVtx = kFrame.data() + sizeof(kHead) + uiCmdBytes;
    const uint8_t* pIdx = pVtx + uiVtxBytes;

    EndRendering();
    VkPipeline hPipe = EnsureOverlayPass() ? OverlayPipeline(kTarget.format, kTarget.samples) : VK_NULL_HANDLE;
    VkBuffer hVB = VK_NULL_HANDLE, hIB = VK_NULL_HANDLE;
    VkDeviceSize uiVBOff = 0, uiIBOff = 0;
    uint8_t *pVBMap = 0, *pIBMap = 0;
    if (!hPipe)
    {
        m_bOvFailed = true;
        Log("Vulkan: debug overlay unavailable (pipeline creation failed)");
        return;
    }
    if (!RingAlloc(uiVtxBytes, 16, hVB, uiVBOff, pVBMap) || !RingAlloc(uiIdxBytes, 16, hIB, uiIBOff, pIBMap))
        return;
    memcpy(pVBMap, pVtx, uiVtxBytes);
    memcpy(pIBMap, pIdx, uiIdxBytes);

    VkImageLayout eFontLayout = SampledLayout(pFont->img);
    if (pFont->img.layout != eFontLayout)
        Transition(hCmd, pFont->img, eFontLayout);
    pFont->img.lastUse = pFont->img.lastMainUse = m_uiSerial;
    Transition(hCmd, kTarget, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    kTarget.lastUse = kTarget.lastMainUse = m_uiSerial;

    VkRenderingAttachmentInfo kAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    kAtt.imageView = hView;
    kAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    kAtt.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    kAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    VkRenderingInfo kPass = {VK_STRUCTURE_TYPE_RENDERING_INFO};
    kPass.renderArea = {{0, 0}, {kTarget.width, kTarget.height}};
    kPass.layerCount = 1;
    kPass.colorAttachmentCount = 1;
    kPass.pColorAttachments = &kAtt;
    vkCmdBeginRendering(hCmd, &kPass);
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hPipe);
    VkViewport vp = {0.0f, 0.0f, (float)kTarget.width, (float)kTarget.height, 0.0f, 1.0f};
    vkCmdSetViewport(hCmd, 0, 1, &vp);
    float afPC[4] = {2.0f / kTarget.width, 2.0f / kTarget.height, -1.0f, -1.0f};
    vkCmdPushConstants(hCmd, m_hOvPipeLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(afPC), afPC);
    VkDescriptorImageInfo kImg = {m_hOvSampler, pFont->img.sampledView, eFontLayout};
    VkWriteDescriptorSet kWrite = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
    kWrite.dstBinding = 0;
    kWrite.descriptorCount = 1;
    kWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    kWrite.pImageInfo = &kImg;
    vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hOvPipeLayout, 0, 1, &kWrite);
    vkCmdBindVertexBuffers(hCmd, 0, 1, &hVB, &uiVBOff);
    vkCmdBindIndexBuffer(hCmd, hIB, uiIBOff, VK_INDEX_TYPE_UINT16);
    for (uint32_t i = 0; i < kHead.commandCount; i++)
    {
        const OverlayCommand& c = pCmds[i];
        float fX0 = std::max(0.0f, c.clip[0]), fY0 = std::max(0.0f, c.clip[1]);
        float fX1 = std::min((float)kTarget.width, c.clip[2]), fY1 = std::min((float)kTarget.height, c.clip[3]);
        if (fX1 <= fX0 || fY1 <= fY0 || !c.indexCount ||
            (uint64_t)c.indexOffset + c.indexCount > kHead.indexCount || c.vertexOffset >= kHead.vertexCount)
            continue;
        VkRect2D kClip = {{(int32_t)fX0, (int32_t)fY0}, {(uint32_t)(fX1 - (int32_t)fX0), (uint32_t)(fY1 - (int32_t)fY0)}};
        vkCmdSetScissor(hCmd, 0, 1, &kClip);
        vkCmdDrawIndexed(hCmd, c.indexCount, 1, c.indexOffset, (int32_t)c.vertexOffset, 0);
    }
    vkCmdEndRendering(hCmd);

    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
}

}  // namespace vk
}  // namespace rhi
