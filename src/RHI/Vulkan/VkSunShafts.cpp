// Sun shafts: screen-space light shafts from the sun (GPU Gems 3, chapter 13, at half resolution).
//
// At the ambient occlusion point (world depth complete, before the first-person view and before HDR):
//   mask       half resolution, R16F: the scene's brightness on sky pixels (depth at the far plane), weighted by a
//              falloff around the sun's screen position; anything nearer than the sky blocks.
//   blur x 2   radial blur toward the sun, iSamples taps per pass; the first steps over fLength of the distance to the
//              sun, the second over one step of the first, so the two give iSamples^2 taps.
//   composite  full resolution, additive: the blurred mask times the sun's colour, intensity and visibility.
// The sun's screen position and visibility come from FrameParams (afSunDiscDir through the view-projection): the
// shafts fade as the sun leaves the screen (gone at 0.6 of the screen beyond its edge) and as the disc nears the
// horizon; behind the camera, below the horizon, at night and in interiors nothing is recorded.

#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>
#include <math.h>
#include <string.h>

namespace rhi
{

const char* volatile g_pSunShaftStatus = "not run yet";

namespace vk
{

namespace
{

// Push constants of all three passes.
struct ShPushConstants
{
    float afSun[4];    // xy: the sun's position in the viewport (0..1, y down); zw: 1 / the target's size
    float afView[4];   // xy: the full-resolution viewport's origin (pixels); zw: 1 / its size
    float afPass[4];   // mask: x falloff radius (in viewport heights), y aspect (w / h); blur: x step (share of the
                       // distance to the sun), y decay per tap, z taps
    float afColor[4];  // composite: rgb the shafts' colour; w 1 for the debug view (the sun's position as a dot)
};
static_assert(sizeof(ShPushConstants) <= 128, "push constants beyond the guaranteed 128 bytes");

const char kShCommon[] =
    "#version 450\n"
    "layout(push_constant) uniform PC { vec4 sun; vec4 view; vec4 pass; vec4 color; } pc;\n"
    "layout(binding = 0) uniform sampler2D uTex;\n"     // linear: the scene (mask) or the shafts
    "layout(binding = 1) uniform sampler2D uDepth;\n"   // point: the world depth (mask only)
    "layout(location = 0) out vec4 outColor;\n";

// One half-resolution pixel covers 2x2 full-resolution pixels: the sky share of their depths times the brightness of
// their (bilinear) average colour, clamped so the sun disc does not dominate.
const char kShMask[] =
    "void main() {\n"
    "    vec2 uv = gl_FragCoord.xy * pc.sun.zw;\n"
    "    vec2 full = pc.view.xy + uv / pc.view.zw;\n"
    "    ivec2 p = ivec2(full - 0.5);\n"
    "    float sky = 0.0;\n"
    "    for (int i = 0; i < 4; i++)\n"
    "        sky += texelFetch(uDepth, p + ivec2(i & 1, i >> 1), 0).r >= 0.999999 ? 0.25 : 0.0;\n"
    "    vec3 c = texture(uTex, full / vec2(textureSize(uTex, 0))).rgb;\n"
    "    float b = min(dot(c, vec3(0.2126, 0.7152, 0.0722)), 4.0);\n"
    "    vec2 d = (uv - pc.sun.xy) * vec2(pc.pass.y, 1.0);\n"
    "    float f = clamp(1.0 - length(d) / pc.pass.x, 0.0, 1.0);\n"
    "    outColor = vec4(sky * b * pow(f, pc.pass.z), 0.0, 0.0, 1.0);\n"
    "}\n";

// Radial blur toward the sun with exponentially decaying weights, normalised by their sum.
const char kShBlur[] =
    "void main() {\n"
    "    vec2 uv = gl_FragCoord.xy * pc.sun.zw;\n"
    "    int n = int(pc.pass.z);\n"
    "    vec2 dt = (pc.sun.xy - uv) * (pc.pass.x / float(n));\n"
    "    float s = 0.0, w = 1.0, sw = 0.0;\n"
    "    for (int i = 0; i < n; i++) {\n"
    "        s += texture(uTex, uv + dt * float(i)).r * w;\n"
    "        sw += w;\n"
    "        w *= pc.pass.y;\n"
    "    }\n"
    "    outColor = vec4(s / sw, 0.0, 0.0, 1.0);\n"
    "}\n";

const char kShAdd[] =
    "void main() {\n"
    "    vec2 uv = (gl_FragCoord.xy - pc.view.xy) * pc.view.zw;\n"
    "    vec3 c = texture(uTex, uv).r * pc.color.rgb;\n"
    "    if (pc.color.w > 0.5) {\n"   // debug: a ring at the sun's position
    "        float r = length((uv - pc.sun.xy) / pc.view.zw);\n"
    "        if (r > 6.0 && r < 9.0) c = vec3(1.0, 0.0, 1.0);\n"
    "    }\n"
    "    outColor = vec4(c, 1.0);\n"
    "}\n";

}   // namespace

void VulkanDevice::DestroySunShaftPass()
{
    for (auto& e : m_kShAddPipes)
        vkDestroyPipeline(m_hDevice, e.second, 0);
    m_kShAddPipes.clear();
    VkPipeline* aphPipe[2] = {&m_hShMaskPipe, &m_hShBlurPipe};
    for (VkPipeline* p : aphPipe)
    {
        if (*p)
            vkDestroyPipeline(m_hDevice, *p, 0);
        *p = VK_NULL_HANDLE;
    }
    VkShaderModule* aphPS[3] = {&m_hShMaskPS, &m_hShBlurPS, &m_hShAddPS};
    for (VkShaderModule* p : aphPS)
    {
        if (*p)
            vkDestroyShaderModule(m_hDevice, *p, 0);
        *p = VK_NULL_HANDLE;
    }
    if (m_hShPipeLayout)
        vkDestroyPipelineLayout(m_hDevice, m_hShPipeLayout, 0);
    m_hShPipeLayout = VK_NULL_HANDLE;
    if (m_hShSetLayout)
        vkDestroyDescriptorSetLayout(m_hDevice, m_hShSetLayout, 0);
    m_hShSetLayout = VK_NULL_HANDLE;
    VkSampler* aphSamp[2] = {&m_hShLinear, &m_hShPoint};
    for (VkSampler* p : aphSamp)
    {
        if (*p)
            vkDestroySampler(m_hDevice, *p, 0);
        *p = VK_NULL_HANDLE;
    }
    for (GpuImage& r : m_akShaft)
    {
        DestroyImage(r);
        r = GpuImage();
    }
}

bool VulkanDevice::EnsureSunShaftPass()
{
    if (!m_hShSetLayout)
    {
        VkDescriptorSetLayoutBinding akBind[2] = {
            {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
            {1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
        };
        VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
        kSet.bindingCount = 2;
        kSet.pBindings = akBind;
        if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hShSetLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hShPipeLayout)
    {
        VkPushConstantRange kRange = {VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(ShPushConstants)};
        VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        kLayout.setLayoutCount = 1;
        kLayout.pSetLayouts = &m_hShSetLayout;
        kLayout.pushConstantRangeCount = 1;
        kLayout.pPushConstantRanges = &kRange;
        if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hShPipeLayout) != VK_SUCCESS)
            return false;
    }
    VkSampler* aphSamp[2] = {&m_hShLinear, &m_hShPoint};
    for (int i = 0; i < 2; i++)
    {
        if (*aphSamp[i])
            continue;
        VkSamplerCreateInfo kSamp = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        kSamp.magFilter = kSamp.minFilter = i == 0 ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
        kSamp.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
        kSamp.addressModeU = kSamp.addressModeV = kSamp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        if (vkCreateSampler(m_hDevice, &kSamp, 0, aphSamp[i]) != VK_SUCCESS)
            return false;
    }
    if (!EnsureAOVertexShader())
        return false;
    struct
    {
        VkShaderModule* ph;
        const char* pBody;
        const char* pName;
    } akPS[3] = {{&m_hShMaskPS, kShMask, "sun_shaft_mask_ps"},
                 {&m_hShBlurPS, kShBlur, "sun_shaft_blur_ps"},
                 {&m_hShAddPS, kShAdd, "sun_shaft_add_ps"}};
    for (auto& e : akPS)
    {
        if (*e.ph)
            continue;
        ShaderModule kMod;
        if (!CompileModule(std::string(kShCommon) + e.pBody, true, e.pName, kMod, false))
            return false;
        *e.ph = kMod.module;
    }
    if (!m_hShMaskPipe)
        m_hShMaskPipe = AOPipeline(m_hShMaskPS, VK_FORMAT_R16_SFLOAT, kAOWrite, m_hShPipeLayout);
    if (!m_hShBlurPipe)
        m_hShBlurPipe = AOPipeline(m_hShBlurPS, VK_FORMAT_R16_SFLOAT, kAOWrite, m_hShPipeLayout);
    return m_hShMaskPipe && m_hShBlurPipe;
}

void VulkanDevice::W_ApplySunShafts(const SunShaftParams& k)
{
    const FrameParams& f = m_kFrameParams;
    if (!m_bHaveFrameParams || f.afProj[11] == 0.0f || f.bInterior)
    {
        g_pSunShaftStatus = "skipped: no frame data, orthographic camera or interior";
        return;
    }
    // The sun's screen position: the disc's direction through the view-projection (row vectors; a direction has
    // w = 0, so the camera's translation drops out).
    const float* d = f.afSunDiscDir;
    const float* M = f.afViewProj;
    float afClip[4];
    for (int j = 0; j < 4; j++)
        afClip[j] = d[0] * M[j] + d[1] * M[4 + j] + d[2] * M[8 + j];
    float fHorizon = std::min(std::max(d[2] / 0.05f, 0.0f), 1.0f);   // the disc's last ~3 degrees above the horizon
    float fScreen = 0.0f, fU = 0.0f, fV = 0.0f;
    if (afClip[3] > 1e-4f)
    {
        float fX = afClip[0] / afClip[3], fY = afClip[1] / afClip[3];
        fU = fX * 0.5f + 0.5f;
        fV = 0.5f - fY * 0.5f;
        float fEdge = std::max(fabsf(fX), fabsf(fY));
        fScreen = std::min(std::max((1.6f - fEdge) / 0.6f, 0.0f), 1.0f);
    }
    float fVis = fHorizon * fScreen * (f.fSunIntensity > 0.0f ? 1.0f : 0.0f);
    if (fVis <= 0.001f || k.fIntensity <= 0.0f)
    {
        g_pSunShaftStatus = "idle (the sun is not on or near the screen)";
        return;
    }

    ProfEffectScope kProf(this, "fx_shafts");
    VkSurfaceObj* pRT = m_apRT[0];
    VkSurfaceObj* pDS = m_pDS;
    if (m_bShFailed || !pRT || !pDS || !pRT->m_pStorage->hasImage || !pDS->m_pStorage->hasImage)
        return;
    GpuImage& kColor = pRT->m_pStorage->img;
    GpuImage& kDepth = pDS->m_pStorage->img;
    if (kColor.samples != 1 || kDepth.samples != 1 || !kDepth.sampledView || !kColor.sampledView)
    {
        g_pSunShaftStatus = "skipped: multisampled (MSAA) or unsampleable scene or depth";
        return;
    }
    uint32_t w = std::min(pRT->Width(), pDS->Width()), h = std::min(pRT->Height(), pDS->Height());
    int32_t iVX = std::max<int32_t>(0, (int32_t)m_kViewport.X), iVY = std::max<int32_t>(0, (int32_t)m_kViewport.Y);
    int32_t iVW = std::min<int32_t>((int32_t)m_kViewport.Width, (int32_t)w - iVX);
    int32_t iVH = std::min<int32_t>((int32_t)m_kViewport.Height, (int32_t)h - iVY);
    if (iVW <= 1 || iVH <= 1)
        return;
    uint32_t uiHW = (uint32_t)(iVW + 1) / 2, uiHH = (uint32_t)(iVH + 1) / 2;

    VkPipeline hAdd = VK_NULL_HANDLE;
    bool bOk = EnsureSunShaftPass() && EnsurePostImage(m_akShaft[0], uiHW, uiHH, VK_FORMAT_R16_SFLOAT, "SunShaftA") &&
               EnsurePostImage(m_akShaft[1], uiHW, uiHH, VK_FORMAT_R16_SFLOAT, "SunShaftB");
    if (bOk)
    {
        int iKey = (int)kColor.format * 2 + (k.iDebug ? 1 : 0);
        for (auto& e : m_kShAddPipes)
            if (e.first == iKey)
                hAdd = e.second;
        if (!hAdd)
        {
            hAdd = AOPipeline(m_hShAddPS, kColor.format, k.iDebug ? kAOWrite : kAOAdd, m_hShPipeLayout);
            if (hAdd)
                m_kShAddPipes.push_back(std::make_pair(iKey, hAdd));
        }
    }
    if (!hAdd)
    {
        m_bShFailed = true;
        Log("Vulkan: sun shafts unavailable (pipeline or image creation failed)");
        g_pSunShaftStatus = "failed: pipeline or image creation (see log)";
        return;
    }

    EndRendering();
    VkCommandBuffer hCmd = MainCmd();

    // The depth readable by the fragment shader (also a dependency on its writes in its sampled layout), the scene
    // colour as a sampled image for the mask.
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
    Transition(hCmd, kColor, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

    ShPushConstants kPC = {};
    kPC.afSun[0] = fU;
    kPC.afSun[1] = fV;
    kPC.afView[0] = (float)iVX;
    kPC.afView[1] = (float)iVY;
    kPC.afView[2] = 1.0f / (float)iVW;
    kPC.afView[3] = 1.0f / (float)iVH;

    // One full-screen triangle into kTarget (rect kArea), sampling hTex (linear) and hDepth (point).
    auto Draw = [&](GpuImage& kTarget, VkImageView hTargetView, VkRect2D kArea, bool bLoad, VkPipeline hPipe,
                    VkImageView hTex, VkImageLayout eTexLayout, VkImageView hDepthView, VkImageLayout eDepthLayout) {
        Transition(hCmd, kTarget, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        kTarget.lastUse = kTarget.lastMainUse = m_uiSerial;
        VkRenderingAttachmentInfo kAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
        kAtt.imageView = hTargetView;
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
        VkDescriptorImageInfo akImg[2] = {{m_hShLinear, hTex, eTexLayout}, {m_hShPoint, hDepthView, eDepthLayout}};
        VkWriteDescriptorSet akWrite[2];
        for (uint32_t i = 0; i < 2; i++)
        {
            akWrite[i] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
            akWrite[i].dstBinding = i;
            akWrite[i].descriptorCount = 1;
            akWrite[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            akWrite[i].pImageInfo = &akImg[i];
        }
        vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hShPipeLayout, 0, 2, akWrite);
        vkCmdPushConstants(hCmd, m_hShPipeLayout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(kPC), &kPC);
        vkCmdDraw(hCmd, 3, 1, 0, 0);
        vkCmdEndRendering(hCmd);
    };
    auto Read = [&](GpuImage& r) {
        Transition(hCmd, r, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        r.lastUse = r.lastMainUse = m_uiSerial;
        return r.sampledView;
    };
    const VkImageLayout eRead = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    VkRect2D kHalf = {{0, 0}, {uiHW, uiHH}};
    kPC.afSun[2] = 1.0f / (float)uiHW;
    kPC.afSun[3] = 1.0f / (float)uiHH;

    // Mask.
    // A tight falloff (radius 0.5 viewport heights, cubed) keeps the source near the sun, so occluders cut it into
    // beams instead of the whole sky blurring into a haze.
    kPC.afPass[0] = 0.5f;
    kPC.afPass[1] = (float)iVW / (float)iVH;
    kPC.afPass[2] = 3.0f;
    kColor.lastUse = kColor.lastMainUse = m_uiSerial;
    Draw(m_akShaft[0], m_akShaft[0].sampledView, kHalf, false, m_hShMaskPipe, kColor.sampledView, eRead,
         kDepth.sampledView, SampledLayout(kDepth));
    // Blur: A -> B over fLength of the distance to the sun, B -> A over one step of the first pass.
    int iTaps = std::min(std::max(k.iSamples, 4), 64);
    float fLength = std::min(std::max(k.fLength, 0.05f), 1.0f);
    kPC.afPass[0] = fLength;
    kPC.afPass[1] = 0.96f;
    kPC.afPass[2] = (float)iTaps;
    Draw(m_akShaft[1], m_akShaft[1].sampledView, kHalf, false, m_hShBlurPipe, Read(m_akShaft[0]), eRead,
         kDepth.sampledView, SampledLayout(kDepth));
    kPC.afPass[0] = fLength / (float)iTaps;
    kPC.afPass[1] = 1.0f;
    Draw(m_akShaft[0], m_akShaft[0].sampledView, kHalf, false, m_hShBlurPipe, Read(m_akShaft[1]), eRead,
         kDepth.sampledView, SampledLayout(kDepth));
    // Composite into the scene, scaled from the half-resolution grid to the viewport.
    kPC.afSun[2] = kPC.afView[2];
    kPC.afSun[3] = kPC.afView[3];
    float fGain = 8.0f * k.fIntensity * fVis * f.fSunIntensity;   // the tighter source carries less light
    for (int j = 0; j < 3; j++)
        kPC.afColor[j] = f.afSunColor[j] * fGain;
    kPC.afColor[3] = k.iDebug ? 1.0f : 0.0f;
    VkImageView hShaft = Read(m_akShaft[0]);
    VkRect2D kView = {{iVX, iVY}, {(uint32_t)iVW, (uint32_t)iVH}};
    Draw(kColor, pRT->AttachmentView(), kView, true, hAdd, hShaft, eRead, kDepth.sampledView, SampledLayout(kDepth));
    kDepth.lastUse = kDepth.lastMainUse = m_uiSerial;

    static char s_acStatus[96];
    snprintf(s_acStatus, sizeof(s_acStatus), "running, sun at %.2f %.2f, visibility %.2f, %dx%d", fU, fV, fVis,
             (int)uiHW, (int)uiHH);
    g_pSunShaftStatus = s_acStatus;

    // The engine's next draw binds its own pipeline, descriptors, buffers and dynamic state again.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
}

}   // namespace vk
}   // namespace rhi
