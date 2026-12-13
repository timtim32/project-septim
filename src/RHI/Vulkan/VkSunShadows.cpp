// Vulkan RHI backend: sun shadow receivers.
//
// The engine renders the sun's shadow cascades itself (Main.cpp, SunShadows_*): orthographic depth maps drawn with
// its own culling and depth-only passes into render targets whose depth buffers it hands over through SetSunShadows,
// with the matrices that take the world camera's view space into each cascade. Receivers are replacement shaders
// (VkReplacement.cpp) flagged sunShadow: their draws get the cascade depth images in pixel sampler slots s8..s11
// (comparison sampler, for filtered depth tests) and s12..s15 (plain sampler, for the blocker search), plus the
// SunShadow uniform block at set 0 binding 49. The block also carries the draw's viewport, so a pixel's view-space
// position follows from gl_FragCoord and the projection; it is written into the frame's upload ring whenever the
// parameters or the viewport change. Without cascades (iCascades 0) the block says so and the shaders leave the sun
// unshadowed, which keeps them exact copies of the originals.

#include "RHI/Vulkan/VkDevice.h"

#include <string.h>

namespace rhi
{

const char* volatile g_pSunShadowStatus = "off";

namespace vk
{

namespace
{

// Mirrors the GLSL block in VkReplacement.cpp (std140).
struct SunShadowBlock
{
    float aafToShadow[kMaxSunCascades][16];
    float afSplitFar[4];
    float afTexelWorld[4];
    float afDepthRange[4];
    float afProj[4];      // P00, P11, P20, P21
    float afProj2[4];     // P22, P32, softness (texels of cascade 0), fade share
    float afViewport[4];  // x + 0.5, y + 0.5, width, height (the pixel centre of D3D9's half-pixel convention)
    float afZRange[4];    // MinZ, 1 / (MaxZ - MinZ), strength
    int32_t aiMisc[4];    // cascades, PCSS, debug, record stride (0: no record)
};

}  // namespace

bool VulkanDevice::InitSunShadows()
{
    VkSamplerCreateInfo k = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    k.magFilter = k.minFilter = VK_FILTER_LINEAR;
    k.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
    k.addressModeU = k.addressModeV = k.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    k.compareEnable = VK_TRUE;
    k.compareOp = VK_COMPARE_OP_LESS_OR_EQUAL;  // lit where the receiver is not deeper than the stored depth
    k.maxLod = 0.0f;
    if (vkCreateSampler(m_hDevice, &k, 0, &m_hSunCompareSampler) != VK_SUCCESS)
        return false;
    k.magFilter = k.minFilter = VK_FILTER_NEAREST;
    k.compareEnable = VK_FALSE;
    if (vkCreateSampler(m_hDevice, &k, 0, &m_hSunRawSampler) != VK_SUCCESS)
        return false;

    // The dummy cascade: one texel of depth 1.0, cleared the first time a receiver draws.
    GpuImage& d = m_kSunDummy;
    d.format = VK_FORMAT_D32_SFLOAT;
    d.aspect = VK_IMAGE_ASPECT_DEPTH_BIT;
    d.width = d.height = 1;
    d.usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    VkImageCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    kInfo.imageType = VK_IMAGE_TYPE_2D;
    kInfo.format = d.format;
    kInfo.extent = {1, 1, 1};
    kInfo.mipLevels = 1;
    kInfo.arrayLayers = 1;
    kInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    kInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    kInfo.usage = d.usage;
    kInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VmaAllocationCreateInfo kAlloc = {};
    kAlloc.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    if (vmaCreateImage(m_hAllocator, &kInfo, &kAlloc, &d.image, &d.alloc, 0) != VK_SUCCESS)
        return false;
    VkImageViewCreateInfo kView = {VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    kView.image = d.image;
    kView.viewType = VK_IMAGE_VIEW_TYPE_2D;
    kView.format = d.format;
    kView.subresourceRange = {VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, 1};
    if (vkCreateImageView(m_hDevice, &kView, 0, &d.sampledView) != VK_SUCCESS)
        return false;
    NameObject(VK_OBJECT_TYPE_IMAGE, (uint64_t)d.image, "sun shadow dummy cascade");
    m_bSunShadowsReady = true;
    return true;
}

void VulkanDevice::DestroySunShadows()
{
    if (m_hSunCompareSampler)
        vkDestroySampler(m_hDevice, m_hSunCompareSampler, 0);
    if (m_hSunRawSampler)
        vkDestroySampler(m_hDevice, m_hSunRawSampler, 0);
    m_hSunCompareSampler = m_hSunRawSampler = VK_NULL_HANDLE;
    if (m_kSunDummy.sampledView)
        vkDestroyImageView(m_hDevice, m_kSunDummy.sampledView, 0);
    if (m_kSunDummy.image)
        vmaDestroyImage(m_hAllocator, m_kSunDummy.image, m_kSunDummy.alloc);
    m_kSunDummy = GpuImage();
    m_bSunShadowsReady = false;
}

void VulkanDevice::W_SetSunShadows(const SunShadowParams& kParams)
{
    m_kSunShadow = kParams;
    int n = kParams.iCascades < 0 ? 0 : kParams.iCascades > kMaxSunCascades ? kMaxSunCascades : kParams.iCascades;
    m_kSunShadow.iCascades = n;
    // The receivers are switched on before the world and off after it each frame; log when the count drawn changes.
    static int s_iLastOn = 0;
    if (n > 0 && n != s_iLastOn)
    {
        Log("Vulkan: sun shadows with %d cascades from frame %llu", n, (unsigned long long)m_uiPresents);
        s_iLastOn = n;
    }
    for (int i = 0; i < kMaxSunCascades; i++)
    {
        TexStorage* s = nullptr;
        if (i < n && kParams.apDepth[i])
        {
            s = static_cast<VkSurfaceObj*>(kParams.apDepth[i])->m_pStorage;
            if (!s || !s->hasImage || !s->img.sampledView || !(s->img.aspect & VK_IMAGE_ASPECT_DEPTH_BIT) ||
                s->img.samples != 1)
            {
                static int s_iWarned;
                if (!s_iWarned++)
                    Log("Vulkan: sun shadow cascade %d is not a sampleable depth image; receivers stay unshadowed", i);
                s = nullptr;
                m_kSunShadow.iCascades = 0;
            }
        }
        m_apSunDepth[i] = s;
        VkSurfaceObj* pNew = s ? static_cast<VkSurfaceObj*>(kParams.apDepth[i]) : nullptr;
        if (pNew != m_apSunDepthRef[i])
        {
            if (pNew)
                pNew->AddRef();
            if (m_apSunDepthRef[i])
                m_apSunDepthRef[i]->Release();
            m_apSunDepthRef[i] = pNew;
        }
    }
    m_bSunBlockDirty = true;
    // The record: the receiver tag, active once per frame when the receivers turn on for the world draw.
    if (m_bSunRecord && m_kSunShadow.iCascades > 0 && m_apRT[0] && m_uiSunRecordPresent != m_uiPresents)
    {
        if (ActivateRecvTag())
            m_uiSunRecordPresent = m_uiPresents;
    }
}

void VulkanDevice::PrepareSunShadowSlots(VkCommandBuffer hCmd, VkImageView* pViews, VkSampler* pSamplers,
                                         VkImageLayout* pLayouts)
{
    if (m_kSunDummy.layout != VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL)
    {
        EndRendering();
        Transition(hCmd, m_kSunDummy, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        VkClearDepthStencilValue kClear = {1.0f, 0};
        VkImageSubresourceRange kRange = {VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, 1};
        vkCmdClearDepthStencilImage(hCmd, m_kSunDummy.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &kClear, 1, &kRange);
        Transition(hCmd, m_kSunDummy, VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL);
    }
    for (int i = 0; i < kMaxSunCascades; i++)
    {
        TexStorage* s = i < m_kSunShadow.iCascades ? m_apSunDepth[i] : nullptr;
        if (s)
        {
            for (VkSurfaceObj* rt : m_apRT)
                if (rt && rt->m_pStorage == s)
                    s = nullptr;
            if (s && m_pDS && m_pDS->m_pStorage == s)
                s = nullptr;  // still the bound depth buffer: never sample what is being drawn
        }
        GpuImage& use = s ? s->img : m_kSunDummy;
        if (use.layout != VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL)
        {
            EndRendering();
            Transition(hCmd, use, VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL);
        }
        use.lastUse = use.lastMainUse = m_uiSerial;
        pViews[i] = pViews[i + 4] = use.sampledView;
        pSamplers[i] = m_hSunCompareSampler;
        pSamplers[i + 4] = m_hSunRawSampler;
        pLayouts[i] = pLayouts[i + 4] = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
    }
}

void VulkanDevice::PushSunShadowBlock(VkCommandBuffer hCmd)
{
    const D3DVIEWPORT9& v = m_kViewport;
    float afView[6] = {(float)v.X + 0.5f, (float)v.Y + 0.5f, (float)v.Width, (float)v.Height, v.MinZ, v.MaxZ};
    if (m_bSunBlockDirty || m_uiSunBlockSerial != m_uiPresents || memcmp(afView, m_afSunBlockViewport, sizeof(afView)))
    {
        uint8_t* pMapped = nullptr;
        if (!RingAlloc(sizeof(SunShadowBlock), 256, m_hSunBlockBuffer, m_uiSunBlockOffset, pMapped))
        {
            m_hSunBlockBuffer = VK_NULL_HANDLE;
            return;
        }
        const SunShadowParams& p = m_kSunShadow;
        SunShadowBlock b = {};
        memcpy(b.aafToShadow, p.aafViewToShadow, sizeof(b.aafToShadow));
        for (int i = 0; i < kMaxSunCascades; i++)
        {
            b.afSplitFar[i] = p.afSplitFar[i];
            b.afTexelWorld[i] = p.afTexelWorld[i];
            b.afDepthRange[i] = p.afDepthRange[i] > 0.0f ? p.afDepthRange[i] : 1.0f;
        }
        b.afProj[0] = p.fP00;
        b.afProj[1] = p.fP11;
        b.afProj[2] = p.fP20;
        b.afProj[3] = p.fP21;
        b.afProj2[0] = p.fP22;
        b.afProj2[1] = p.fP32;
        b.afProj2[2] = p.fSoftness;
        b.afProj2[3] = p.fFade;
        memcpy(b.afViewport, afView, sizeof(b.afViewport));
        b.afZRange[0] = v.MinZ;
        b.afZRange[1] = v.MaxZ > v.MinZ ? 1.0f / (v.MaxZ - v.MinZ) : 1.0f;
        b.afZRange[2] = p.fStrength;
        b.aiMisc[0] = (p.fP00 != 0.0f && p.fP32 != 0.0f && v.Width && v.Height) ? p.iCascades : 0;
        b.aiMisc[1] = p.iPcss;
        b.aiMisc[2] = p.iDebug;
        b.aiMisc[3] = m_bSunRecord && m_uiSunRecordPresent == m_uiPresents ? (int32_t)m_kRecvTag.width : 0;
        memcpy(pMapped, &b, sizeof(b));
        memcpy(m_afSunBlockViewport, afView, sizeof(afView));
        m_uiSunBlockSerial = m_uiPresents;
        m_bSunBlockDirty = false;
    }
    if (!m_hSunBlockBuffer)
        return;
    VkDescriptorBufferInfo kBuf = {m_hSunBlockBuffer, m_uiSunBlockOffset, sizeof(SunShadowBlock)};
    VkWriteDescriptorSet kWrite = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
    kWrite.dstBinding = kBindingSunShadow;
    kWrite.descriptorCount = 1;
    kWrite.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    kWrite.pBufferInfo = &kBuf;
    vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hPipelineLayout, 0, 1, &kWrite);
    m_uiSunDraws++;
}

void VulkanDevice::SetSunShadows(const SunShadowParams& kParams)
{
    SunShadowParams k = kParams;
    // The surfaces stay alive until the worker takes its own references (W_SetSunShadows).
    CsRef<Surface> r0(k.apDepth[0]), r1(k.apDepth[1]), r2(k.apDepth[2]), r3(k.apDepth[3]);
    Emit([this, k, r0 = std::move(r0), r1 = std::move(r1), r2 = std::move(r2), r3 = std::move(r3)]() {
        W_SetSunShadows(k);
    });
}

}  // namespace vk
}  // namespace rhi
