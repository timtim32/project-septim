// Height fog: exponential fog that thickens toward the ground, on top of the engine's linear distance fog.
//
// One full-screen pass over the world depth at the ambient-occlusion point (before the first-person view and before
// HDR). Per pixel it integrates the density a * exp(-b * height) along the view ray in closed form, turns that into
// a fog amount F = 1 - exp(-optical depth), and blends the weather's fog colour over the scene by only what F adds
// to the engine's own fog at that distance: the engine already mixed the scene toward the same colour by
// f = saturate((distance - fog near) / (fog far - fog near)), so the pass blends by (F - f) / (1 - f) where F > f.
// The result is max(F, f) of fog: nothing changes at or beyond fog far, where f = 1.
//
// Sky pixels (depth at the far plane) take the layer along their own ray up to fog far, with the optical depth scaled
// by the sky share and no engine fog to subtract (the dome keeps its authored colours): F = 1 - exp(-share x depth).
// A ray just above a fogged hill top runs on through the same layer, so the sky beside a silhouette gets at least the
// hill's fog and the layer shows no edge there; rays that climb out of the layer collect little. Share 0 leaves the
// sky untouched (fix-fog-sky-edge).

#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>
#include <math.h>
#include <string.h>
#include <string>

namespace rhi
{

const char* volatile g_pHeightFogStatus = "not run yet";

namespace vk
{

namespace
{

// rot rows are the inverse view matrix's rotation (world = view.x * r0 + view.y * r1 + view.z * r2); their w carry
// the projection terms and the camera's height above the base height.
struct HfPushConstants
{
    float afView[4];   // view position per unit depth: xy = pixel * view.xy + view.zw
    float afR0[4];     // w: P22
    float afR1[4];     // w: P32
    float afR2[4];     // w: camera height above the base height (world units)
    float afFog[4];    // rgb: the weather's fog colour; a: extinction at the base height (per world unit)
    float afPrm[4];    // x: height falloff (per world unit); y: fog near; z: fog far; w: sky share (0..1)
};
static_assert(sizeof(HfPushConstants) <= 128, "push constants beyond the guaranteed 128 bytes");

const char kHfFragment[] =
    "#version 450\n"
    "layout(push_constant) uniform PC { vec4 view; vec4 r0; vec4 r1; vec4 r2; vec4 fog; vec4 prm; } pc;\n"
    "layout(binding = 0) uniform sampler2D uDepth;\n"
    "layout(location = 0) out vec4 outColor;\n"
    "void main() {\n"
    "    ivec2 p = ivec2(gl_FragCoord.xy);\n"
    "    float d = texelFetch(uDepth, p, 0).r;\n"
    "    bool sky = d >= 0.999999;\n"
    "    if (sky && pc.prm.w <= 0.0) discard;\n"   // sky share 0: the dome keeps its own horizon colours
    "    vec3 v = vec3((vec2(p) + 0.5) * pc.view.xy + pc.view.zw, 1.0);\n"
    // Sky: the ray to fog far; otherwise the pixel's view position.
    "    v *= sky ? pc.prm.z / length(v) : pc.r1.w / (d - pc.r0.w);\n"
    "    float L = length(v);\n"
    // The ray's total change in world height, and the closed form of the integral of a * exp(-b * h) along it:
    // a * exp(-b * h0) * L * (1 - exp(-x)) / x with x = b * dz (1 - x / 2 near 0).
    "    float dz = v.x * pc.r0.z + v.y * pc.r1.z + v.z * pc.r2.z;\n"
    "    float b = pc.prm.x;\n"
    "    float h0 = clamp(b * pc.r2.w, -20.0, 80.0);\n"
    "    float x = max(b * dz, -40.0);\n"
    "    float g = abs(x) < 1e-4 ? 1.0 - 0.5 * x : (1.0 - exp(-x)) / x;\n"
    "    float F = 1.0 - exp(-pc.fog.a * exp(-h0) * L * g * (sky ? pc.prm.w : 1.0));\n"
    "    float fe = sky ? 0.0 : clamp((L - pc.prm.y) / max(pc.prm.z - pc.prm.y, 1.0), 0.0, 1.0);\n"
    "    outColor = vec4(pc.fog.rgb, max(F - fe, 0.0) / max(1.0 - fe, 1e-4));\n"
    "}\n";

}   // namespace

void VulkanDevice::DestroyHeightFogPass()
{
    for (auto& e : m_kHfPipelines)
        vkDestroyPipeline(m_hDevice, e.second, 0);
    m_kHfPipelines.clear();
    if (m_hHfPS)
        vkDestroyShaderModule(m_hDevice, m_hHfPS, 0);
    m_hHfPS = VK_NULL_HANDLE;
    if (m_hHfPipeLayout)
        vkDestroyPipelineLayout(m_hDevice, m_hHfPipeLayout, 0);
    m_hHfPipeLayout = VK_NULL_HANDLE;
    if (m_hHfSetLayout)
        vkDestroyDescriptorSetLayout(m_hDevice, m_hHfSetLayout, 0);
    m_hHfSetLayout = VK_NULL_HANDLE;
    if (m_hHfSampler)
        vkDestroySampler(m_hDevice, m_hHfSampler, 0);
    m_hHfSampler = VK_NULL_HANDLE;
}

bool VulkanDevice::EnsureHeightFogPass()
{
    if (!m_hHfSetLayout)
    {
        VkDescriptorSetLayoutBinding kBind = {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1,
                                              VK_SHADER_STAGE_FRAGMENT_BIT, 0};
        VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
        kSet.bindingCount = 1;
        kSet.pBindings = &kBind;
        if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hHfSetLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hHfPipeLayout)
    {
        VkPushConstantRange kRange = {VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(HfPushConstants)};
        VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        kLayout.setLayoutCount = 1;
        kLayout.pSetLayouts = &m_hHfSetLayout;
        kLayout.pushConstantRangeCount = 1;
        kLayout.pPushConstantRanges = &kRange;
        if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hHfPipeLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hHfSampler)
    {
        VkSamplerCreateInfo kSamp = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        kSamp.magFilter = kSamp.minFilter = VK_FILTER_NEAREST;
        kSamp.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
        kSamp.addressModeU = kSamp.addressModeV = kSamp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        if (vkCreateSampler(m_hDevice, &kSamp, 0, &m_hHfSampler) != VK_SUCCESS)
            return false;
    }
    if (!EnsureAOVertexShader())
        return false;
    if (!m_hHfPS)
    {
        ShaderModule kMod;
        if (!CompileModule(kHfFragment, true, "height_fog_ps", kMod, false))
            return false;
        m_hHfPS = kMod.module;
    }
    return true;
}

void VulkanDevice::W_ApplyHeightFog(const HeightFogParams& k)
{
    ProfEffectScope kProf(this, "fx_fog");
    VkSurfaceObj* pRT = m_apRT[0];
    VkSurfaceObj* pDS = m_pDS;
    if (m_bHfFailed || !pRT || !pDS || !pRT->m_pStorage->hasImage || !pDS->m_pStorage->hasImage)
        return;
    GpuImage& kColor = pRT->m_pStorage->img;
    GpuImage& kDepth = pDS->m_pStorage->img;
    if (kColor.samples != 1 || kDepth.samples != 1 || !kDepth.sampledView)
    {
        g_pHeightFogStatus = "skipped: multisampled (MSAA) or unsampleable depth";
        return;
    }
    const FrameParams& f = m_kFrameParams;
    if (!m_bHaveFrameParams || f.afProj[11] == 0.0f || f.afProj[0] == 0.0f || f.afProj[5] == 0.0f)
    {
        g_pHeightFogStatus = "skipped: no frame data or orthographic camera";
        return;
    }
    uint32_t w = std::min(pRT->Width(), pDS->Width()), h = std::min(pRT->Height(), pDS->Height());
    int32_t iVX = std::max<int32_t>(0, (int32_t)m_kViewport.X), iVY = std::max<int32_t>(0, (int32_t)m_kViewport.Y);
    int32_t iVW = std::min<int32_t>((int32_t)m_kViewport.Width, (int32_t)w - iVX);
    int32_t iVH = std::min<int32_t>((int32_t)m_kViewport.Height, (int32_t)h - iVY);
    if (iVW <= 0 || iVH <= 0)
        return;

    VkPipeline hPipe = VK_NULL_HANDLE;
    if (EnsureHeightFogPass())
    {
        for (auto& e : m_kHfPipelines)
            if (e.first == (int)kColor.format)
                hPipe = e.second;
        if (!hPipe)
        {
            hPipe = AOPipeline(m_hHfPS, kColor.format, kAOBlend, m_hHfPipeLayout);
            if (hPipe)
                m_kHfPipelines.push_back(std::make_pair((int)kColor.format, hPipe));
        }
    }
    if (!hPipe)
    {
        m_bHfFailed = true;
        Log("Vulkan: height fog unavailable (pipeline creation failed)");
        g_pHeightFogStatus = "failed: pipeline creation (see log)";
        return;
    }

    EndRendering();
    VkCommandBuffer hCmd = MainCmd();

    HfPushConstants kPC = {};
    const float P00 = f.afProj[0], P11 = f.afProj[5], P20 = f.afProj[8], P21 = f.afProj[9];
    // ndc = ((p - v.xy) / v.zw * 2 - 1) with y flipped; view = (ndc - P2x) / Pxx, per unit depth
    kPC.afView[0] = 2.0f / ((float)iVW * P00);
    kPC.afView[1] = -2.0f / ((float)iVH * P11);
    kPC.afView[2] = (-1.0f - 2.0f * (float)iVX / (float)iVW - P20) / P00;
    kPC.afView[3] = (1.0f + 2.0f * (float)iVY / (float)iVH - P21) / P11;
    float* apRow[3] = {kPC.afR0, kPC.afR1, kPC.afR2};
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            apRow[i][j] = f.afInvView[i * 4 + j];
    kPC.afR0[3] = f.afProj[10];
    kPC.afR1[3] = f.afProj[14];
    kPC.afR2[3] = f.afCameraPos[2] - k.fBaseHeight;
    memcpy(kPC.afFog, f.afFog, sizeof(float) * 3);
    kPC.afFog[3] = k.fDensity;
    kPC.afPrm[0] = k.fFalloff;
    kPC.afPrm[1] = f.fFogNear;
    kPC.afPrm[2] = f.fFogFar;
    kPC.afPrm[3] = k.fSkyShare;

    // The depth buffer readable by the fragment shader (an execution and memory dependency on its writes even when
    // it already is in its sampled layout).
    VkImageMemoryBarrier2 kBar = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    kBar.srcStageMask = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    kBar.srcAccessMask = VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    kBar.dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    kBar.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
    kBar.oldLayout = kDepth.layout;
    kBar.newLayout = SampledLayout(kDepth);
    kBar.srcQueueFamilyIndex = kBar.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    kBar.image = kDepth.image;
    kBar.subresourceRange = {kDepth.aspect, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS};
    VkDependencyInfo kDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    kDep.imageMemoryBarrierCount = 1;
    kDep.pImageMemoryBarriers = &kBar;
    vkCmdPipelineBarrier2(hCmd, &kDep);
    kDepth.layout = SampledLayout(kDepth);

    Transition(hCmd, kColor, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    VkRect2D kView = {{iVX, iVY}, {(uint32_t)iVW, (uint32_t)iVH}};
    VkRenderingAttachmentInfo kAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    kAtt.imageView = pRT->AttachmentView();
    kAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    kAtt.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    kAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    VkRenderingInfo kPass = {VK_STRUCTURE_TYPE_RENDERING_INFO};
    kPass.renderArea = kView;
    kPass.layerCount = 1;
    kPass.colorAttachmentCount = 1;
    kPass.pColorAttachments = &kAtt;
    vkCmdBeginRendering(hCmd, &kPass);
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hPipe);
    VkViewport vp = {(float)iVX, (float)iVY, (float)iVW, (float)iVH, 0.0f, 1.0f};
    vkCmdSetViewport(hCmd, 0, 1, &vp);
    vkCmdSetScissor(hCmd, 0, 1, &kView);
    VkDescriptorImageInfo kImg = {m_hHfSampler, kDepth.sampledView, SampledLayout(kDepth)};
    VkWriteDescriptorSet kWrite = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
    kWrite.dstBinding = 0;
    kWrite.descriptorCount = 1;
    kWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    kWrite.pImageInfo = &kImg;
    vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hHfPipeLayout, 0, 1, &kWrite);
    vkCmdPushConstants(hCmd, m_hHfPipeLayout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(kPC), &kPC);
    vkCmdDraw(hCmd, 3, 1, 0, 0);
    vkCmdEndRendering(hCmd);

    kColor.lastUse = kColor.lastMainUse = m_uiSerial;
    kDepth.lastUse = kDepth.lastMainUse = m_uiSerial;
    g_pHeightFogStatus = "running";

    // The engine's next draw binds its own pipeline, descriptors, buffers and dynamic state again.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
}

}   // namespace vk
}   // namespace rhi
