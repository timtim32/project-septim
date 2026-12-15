// Vulkan RHI backend: sky ambient receivers.
//
// The engine builds the sky ambient's spherical harmonics (RHI/SkyAmbient.cpp) and sends them with the world camera
// around the world draw (SetSkyAmbient, bOn). Receivers are replacement shaders (VkReplacement.cpp) flagged
// skyAmbient: their draws get the SkyAmbient uniform block at set 0 binding 51, written into the frame's upload ring
// whenever the parameters or the viewport change. Outside the world draw the block's strength is 0 and the shaders
// keep their flat ambient, exactly as the originals.
//
// Occlusion on the ambient term: with the sky ambient on, the receivers multiply their ambient (not the sun, point
// lights, specular or glow) by the previous frame's GTAO (m_akGtaoImage[1], in pixel slot s15), reprojected into it
// with SkyAmbientParams.afReproj and rejected where the depth there differs (disocclusion: no occlusion). Each
// receiver fragment that passes its alpha test writes its view depth into the mark buffer (binding 52, atomicMin);
// the GTAO composite of the same frame leaves the pixels whose depth matches the mark, so they are not darkened
// twice. Without a GTAO run in the previous frame the receivers apply none and mark nothing.

#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>
#include <string.h>

namespace rhi
{
namespace vk
{

namespace
{

// Mirrors the GLSL block in VkReplacement.cpp (std140).
struct SkyAmbientBlock
{
    float afSH[9][4];
    float afRot[3][4];
    float afProj[4];      // P00, P11, P20, P21
    float afProj2[4];     // P22, P32, strength, contrast
    float afViewport[4];  // x + 0.5, y + 0.5, width, height
    float afZRange[4];    // MinZ, 1 / (MaxZ - MinZ), mark stride, mark rows (0: no occlusion)
    float afReproj[16];   // view space -> the previous frame's clip space (D3D row vectors)
    float afAOView[4];    // the previous GTAO run's world viewport (full pixels)
    float afAOMisc[4];    // 1 / its far plane, its width, height (half size), unused
};

}  // namespace

void VulkanDevice::PushSkyAmbientBlock(VkCommandBuffer hCmd)
{
    const D3DVIEWPORT9& v = m_kViewport;
    float afView[6] = {(float)v.X + 0.5f, (float)v.Y + 0.5f, (float)v.Width, (float)v.Height, v.MinZ, v.MaxZ};
    if (m_bSkyBlockDirty || m_uiSkyBlockSerial != m_uiPresents || memcmp(afView, m_afSkyBlockViewport, sizeof(afView)))
    {
        uint8_t* pMapped = nullptr;
        if (!RingAlloc(sizeof(SkyAmbientBlock), 256, m_hSkyBlockBuffer, m_uiSkyBlockOffset, pMapped))
        {
            m_hSkyBlockBuffer = VK_NULL_HANDLE;
            return;
        }
        const SkyAmbientParams& p = m_kSkyAmbient;
        SkyAmbientBlock b = {};
        memcpy(b.afSH, p.afSH, sizeof(b.afSH));
        memcpy(b.afRot, p.afViewToWorld, sizeof(b.afRot));
        b.afProj[0] = p.fP00;
        b.afProj[1] = p.fP11;
        b.afProj[2] = p.fP20;
        b.afProj[3] = p.fP21;
        b.afProj2[0] = p.fP22;
        b.afProj2[1] = p.fP32;
        bool bValid = m_bHaveSkyAmbient && p.bOn && p.fP00 != 0.0f && p.fP32 != 0.0f && v.Width && v.Height;
        b.afProj2[2] = bValid ? p.fStrength : 0.0f;
        b.afProj2[3] = p.fContrast;
        memcpy(b.afViewport, afView, sizeof(b.afViewport));
        b.afZRange[0] = v.MinZ;
        b.afZRange[1] = v.MaxZ > v.MinZ ? 1.0f / (v.MaxZ - v.MinZ) : 1.0f;
        if (bValid && m_bSkyAOActive && m_uiSkyMarkPresent == m_uiPresents)
        {
            b.afZRange[2] = (float)m_kRecvTag.width;
            b.afZRange[3] = (float)m_uiSkyMarkRows;
            memcpy(b.afReproj, p.afReproj, sizeof(b.afReproj));
            memcpy(b.afAOView, m_afGtaoView, sizeof(b.afAOView));
            b.afAOMisc[0] = m_fGtaoFar > 0.0f ? 1.0f / m_fGtaoFar : 0.0f;
            b.afAOMisc[1] = (float)m_akGtaoImage[1].width;
            b.afAOMisc[2] = (float)m_akGtaoImage[1].height;
        }
        memcpy(pMapped, &b, sizeof(b));
        memcpy(m_afSkyBlockViewport, afView, sizeof(afView));
        m_uiSkyBlockSerial = m_uiPresents;
        m_bSkyBlockDirty = false;
    }
    if (!m_hSkyBlockBuffer)
        return;
    VkDescriptorBufferInfo kBuf = {m_hSkyBlockBuffer, m_uiSkyBlockOffset, sizeof(SkyAmbientBlock)};
    VkWriteDescriptorSet kWrite = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
    kWrite.dstBinding = kBindingSkyAmbient;
    kWrite.descriptorCount = 1;
    kWrite.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    kWrite.pBufferInfo = &kBuf;
    vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hPipelineLayout, 0, 1, &kWrite);
}

bool VulkanDevice::EnsureRecvTag(uint32_t w, uint32_t h)
{
    w = std::max(w, 1u);
    h = std::max(h, 1u);
    // Probe mode (VkProbes.cpp): four channels, b the draw ID and a the light terms.
    VkFormat eFormat = m_bProbeMode ? VK_FORMAT_R32G32B32A32_UINT : VK_FORMAT_R32G32_UINT;
    if (m_kRecvTag.image && m_kRecvTag.width == w && m_kRecvTag.height == h && m_kRecvTag.format == eFormat)
        return true;
    DestroyImage(m_kRecvTag);
    VkImageCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    kInfo.imageType = VK_IMAGE_TYPE_2D;
    kInfo.format = eFormat;   // r sky mark (view depth bits), g sun record (probe mode: b draw ID, a terms)
    kInfo.extent = {w, h, 1};
    kInfo.mipLevels = kInfo.arrayLayers = 1;
    kInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    kInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    kInfo.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    VmaAllocationCreateInfo kAlloc = {};
    kAlloc.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    kAlloc.flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT;
    GpuImage& r = m_kRecvTag;
    if (vmaCreateImage(m_hAllocator, &kInfo, &kAlloc, &r.image, &r.alloc, 0) != VK_SUCCESS)
    {
        r = GpuImage();
        return false;
    }
    r.format = kInfo.format;
    r.aspect = VK_IMAGE_ASPECT_COLOR_BIT;
    r.width = w;
    r.height = h;
    r.usage = kInfo.usage;
    r.viewType = VK_IMAGE_VIEW_TYPE_2D;
    r.layout = VK_IMAGE_LAYOUT_UNDEFINED;
    r.sampledView = CreateView(r, VK_IMAGE_VIEW_TYPE_2D, 0, 1, 0, 1, false, 0);
    NameObject(VK_OBJECT_TYPE_IMAGE, (uint64_t)r.image, "receiver tag");
    m_uiRecvTagCleared = ~0ull;
    if (w > 1)
        Log("Vulkan: receiver tag %ux%u", w, h);
    return true;
}

bool VulkanDevice::ActivateRecvTag()
{
    if (!m_bRecvTagReady || !m_apRT[0] || !m_apRT[0]->m_pStorage->hasImage || m_apRT[0]->m_pStorage->img.samples > 1)
        return false;
    const TexStorage* pTarget = m_apRT[0]->m_pStorage;
    if (m_uiRecvTagPresent == m_uiPresents && m_pRecvTagTarget == pTarget && m_kRecvTag.image &&
        (m_kRecvTag.format == VK_FORMAT_R32G32B32A32_UINT) == m_bProbeMode)
        return true;
    EndRendering();   // the next pass on the target takes the tag
    if (!EnsureRecvTag(m_apRT[0]->Width(), m_apRT[0]->Height()))
        return false;
    if (m_pRecvTagTarget != pTarget)
        m_uiRecvTagCleared = ~0ull;
    m_pRecvTagTarget = pTarget;
    m_uiRecvTagPresent = m_uiPresents;
    return true;
}

bool VulkanDevice::RecvTagInPass() const
{
    if (PointShadowFaceActive() || m_uiRecvTagPresent != m_uiPresents || !m_kRecvTag.image || !m_apRT[0] || m_apRT[0]->m_pStorage != m_pRecvTagTarget)
        return false;
    for (uint32_t i = 1; i < kMaxRenderTargets; i++)
        if (m_apRT[i])
            return false;
    return m_kRecvTag.width >= m_apRT[0]->Width() && m_kRecvTag.height >= m_apRT[0]->Height();
}

bool VulkanDevice::RecvTagReadable(VkCommandBuffer hCmd)
{
    if (!m_kRecvTag.image && !(m_bRecvTagReady && EnsureRecvTag(1, 1)))
        return false;
    Transition(hCmd, m_kRecvTag, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    m_kRecvTag.lastUse = m_kRecvTag.lastMainUse = m_uiSerial;
    return true;
}

void VulkanDevice::W_SetSkyAmbient(const SkyAmbientParams& k)
{
    m_kSkyAmbient = k;
    m_bHaveSkyAmbient = true;
    m_bSkyBlockDirty = true;
    // Occlusion on the ambient term this world draw: the sky ambient on, the sun shadows drawn (without them the
    // composite darkens all of the light as before), a GTAO run in the previous frame (its image is what the receivers
    // read), a reprojection, and the mark buffer cleared for the composite.
    bool bWant = k.bOn && k.fStrength > 0.0f && k.bSunShadows && k.bReproj && m_bSkyMarkReady && m_uiGtaoPresent + 1 == m_uiPresents &&
                 m_akGtaoImage[1].image && m_akGtaoImage[1].layout == VK_IMAGE_LAYOUT_GENERAL && m_apRT[0];
    if (!k.bOn)
        return;   // off after the world draw: keep m_bSkyAOActive and the mark for this frame's composite
    m_bSkyAOActive = false;
    // Log when the occlusion on the ambient term turns on or off, with what is missing.
    static int s_iLast = -1;
    if ((int)bWant != s_iLast && k.fStrength > 0.0f)
    {
        s_iLast = (int)bWant;
        Log("Vulkan: sky ambient occlusion %s from frame %llu (sun shadows %d, reproj %d, mark %d, last GTAO frame %lld, image %d)",
            bWant ? "on the ambient term" : "off", (unsigned long long)m_uiPresents, k.bSunShadows, k.bReproj, (int)m_bSkyMarkReady,
            m_uiGtaoPresent == ~0ull ? -1ll : (long long)m_uiGtaoPresent,
            m_akGtaoImage[1].image && m_akGtaoImage[1].layout == VK_IMAGE_LAYOUT_GENERAL);
    }
    if (!bWant)
        return;
    uint32_t h = m_apRT[0]->Height();
    if (!ActivateRecvTag())
        return;
    m_uiSkyMarkRows = h;
    m_uiSkyMarkPresent = m_uiPresents;
    m_bSkyAOActive = true;
}

}  // namespace vk
}  // namespace rhi
