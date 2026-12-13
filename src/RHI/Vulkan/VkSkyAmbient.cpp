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
    float afProj2[4];     // P22, P32, strength, unused
    float afViewport[4];  // x + 0.5, y + 0.5, width, height
    float afZRange[4];    // MinZ, 1 / (MaxZ - MinZ), mark stride, mark rows (0: no occlusion)
    float afReproj[16];   // view space -> the previous frame's clip space (D3D row vectors)
    float afAOView[4];    // the previous GTAO run's world viewport (full pixels)
    float afAOMisc[4];    // 1 / its far plane, its half width, half height, unused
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
        memcpy(b.afViewport, afView, sizeof(b.afViewport));
        b.afZRange[0] = v.MinZ;
        b.afZRange[1] = v.MaxZ > v.MinZ ? 1.0f / (v.MaxZ - v.MinZ) : 1.0f;
        if (bValid && m_bSkyAOActive && m_uiSkyMarkPresent == m_uiPresents)
        {
            b.afZRange[2] = (float)m_uiSkyMarkW;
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
    VkWriteDescriptorSet aw[2] = {{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET}, {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET}};
    aw[0].dstBinding = kBindingSkyAmbient;
    aw[0].descriptorCount = 1;
    aw[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    aw[0].pBufferInfo = &kBuf;
    uint32_t n = 1;
    VkDescriptorBufferInfo kMark = {VK_NULL_HANDLE, 0, VK_WHOLE_SIZE};
    if (m_bSkyMarkReady && (m_kSkyMark.buffer || EnsureSkyMark(1, 1)))
    {
        kMark.buffer = m_kSkyMark.buffer;
        aw[1].dstBinding = kBindingSkyMark;
        aw[1].descriptorCount = 1;
        aw[1].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        aw[1].pBufferInfo = &kMark;
        n = 2;
    }
    vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hPipelineLayout, 0, n, aw);
}

bool VulkanDevice::EnsureSkyMark(uint32_t w, uint32_t h)
{
    if (m_kSkyMark.buffer && m_uiSkyMarkW >= w && m_uiSkyMarkH >= h)
        return true;
    if (m_kSkyMark.buffer)
    {
        GpuBuffer kOld = m_kSkyMark;
        Defer([this, kOld]() mutable { DestroyBuffer(kOld); });
        m_kSkyMark = GpuBuffer();
    }
    w = std::max(w, 1u);
    h = std::max(h, 1u);
    if (!CreateBuffer((VkDeviceSize)w * h * 4, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
                      false, m_kSkyMark))
    {
        m_kSkyMark = GpuBuffer();
        m_uiSkyMarkW = m_uiSkyMarkH = 0;
        return false;
    }
    NameObject(VK_OBJECT_TYPE_BUFFER, (uint64_t)m_kSkyMark.buffer, "sky ambient mark");
    m_uiSkyMarkW = w;
    m_uiSkyMarkH = h;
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
    uint32_t w = m_apRT[0]->Width(), h = m_apRT[0]->Height();
    if (!EnsureSkyMark(w, h))
        return;
    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    VkMemoryBarrier2 kBar = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
    kBar.srcStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    kBar.srcAccessMask = VK_ACCESS_2_SHADER_STORAGE_READ_BIT | VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
    kBar.dstStageMask = VK_PIPELINE_STAGE_2_CLEAR_BIT;
    kBar.dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    VkDependencyInfo kDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    kDep.memoryBarrierCount = 1;
    kDep.pMemoryBarriers = &kBar;
    vkCmdPipelineBarrier2(hCmd, &kDep);
    vkCmdFillBuffer(hCmd, m_kSkyMark.buffer, 0, (VkDeviceSize)m_uiSkyMarkW * h * 4, 0xFFFFFFFFu);
    kBar.srcStageMask = VK_PIPELINE_STAGE_2_CLEAR_BIT;
    kBar.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    kBar.dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    kBar.dstAccessMask = VK_ACCESS_2_SHADER_STORAGE_READ_BIT | VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
    vkCmdPipelineBarrier2(hCmd, &kDep);
    m_uiSkyMarkRows = h;
    m_uiSkyMarkPresent = m_uiPresents;
    m_bSkyAOActive = true;
}

}  // namespace vk
}  // namespace rhi
