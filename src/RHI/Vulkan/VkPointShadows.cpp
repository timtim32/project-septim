// Vulkan RHI backend: point-light shadows (add-point-light-shadows).
//
// The atlas is a depth-only image the backend owns (D16, or D32F where D16 cannot be filtered; one allocation): one
// row per shadowed light, six cube faces side by side. The engine culls and submits each face's casters itself (render
// mode 5, the depth-map passes) between BeginPointShadowFace and EndPointShadowFace; meanwhile every draw goes into
// that face with no colour attachment, whatever render target, depth buffer and viewport the engine binds. Receivers
// are replacement shaders flagged pointShadow (VkReplacement.cpp, kPointShadowPS): their draws get the atlas in pixel
// sampler slot s13 (comparison sampler) and s14 (plain sampler, the PCSS blocker search), the PointShadow block at set 0
// binding 53 (written once per frame and when the viewport changes) and the atlas rows of light slots 0..3 as a
// 16-byte fragment push constant (SetPointShadowSlot, changed per draw by the engine's light setup). With no lights the
// block says so and the receivers stay exact copies of the originals.

#include "RHI/Vulkan/VkDevice.h"

#include <string.h>

namespace rhi
{
namespace vk
{

namespace
{

// Mirrors the GLSL block in VkReplacement.cpp (std140).
struct PointShadowBlock
{
    float afProj[4];
    float afProj2[4];
    float afViewport[4];
    float afZRange[4];
    float afAtlas[4];
    float aafRot[3][4];
    int32_t aiMisc[4];
    float aafLight[2 * kMaxPointShadowLights][4];
    float aafToFace[6 * kMaxPointShadowLights][16];
};

bool FilterableDepth(VkPhysicalDevice h, VkFormat e)
{
    VkFormatProperties k = {};
    vkGetPhysicalDeviceFormatProperties(h, e, &k);
    const VkFormatFeatureFlags uiNeed = VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT |
                                        VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT;
    return (k.optimalTilingFeatures & uiNeed) == uiNeed;
}

}  // namespace

bool VulkanDevice::InitPointShadows()
{
    // An explicit depth format without stencil that filters its comparisons (research 14.3, X10).
    if (FilterableDepth(m_hPhysical, VK_FORMAT_D16_UNORM))
        m_ePshFormat = VK_FORMAT_D16_UNORM;
    else if (FilterableDepth(m_hPhysical, VK_FORMAT_D32_SFLOAT))
        m_ePshFormat = VK_FORMAT_D32_SFLOAT;
    else
    {
        Log("Vulkan: point-light shadows unavailable: neither D16 nor D32F filters depth comparisons");
        return false;
    }
    VkSamplerCreateInfo k = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    k.magFilter = k.minFilter = VK_FILTER_LINEAR;
    k.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
    k.addressModeU = k.addressModeV = k.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    k.compareEnable = VK_TRUE;
    k.compareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
    k.maxLod = 0.0f;
    if (vkCreateSampler(m_hDevice, &k, 0, &m_hPshCompareSampler) != VK_SUCCESS)
        return false;
    k.magFilter = k.minFilter = VK_FILTER_NEAREST;
    k.compareEnable = VK_FALSE;
    if (vkCreateSampler(m_hDevice, &k, 0, &m_hPshRawSampler) != VK_SUCCESS)
        return false;

    GpuImage& d = m_kPshDummy;
    d.format = m_ePshFormat;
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
    NameObject(VK_OBJECT_TYPE_IMAGE, (uint64_t)d.image, "point shadow dummy atlas");
    Log("Vulkan: point-light shadow atlas format %s", m_ePshFormat == VK_FORMAT_D16_UNORM ? "D16_UNORM" : "D32_SFLOAT");
    return true;
}

void VulkanDevice::DestroyPointShadows()
{
    if (m_hPshCompareSampler)
        vkDestroySampler(m_hDevice, m_hPshCompareSampler, 0);
    if (m_hPshRawSampler)
        vkDestroySampler(m_hDevice, m_hPshRawSampler, 0);
    m_hPshCompareSampler = m_hPshRawSampler = VK_NULL_HANDLE;
    if (m_kPshDummy.sampledView)
        vkDestroyImageView(m_hDevice, m_kPshDummy.sampledView, 0);
    if (m_kPshDummy.image)
        vmaDestroyImage(m_hAllocator, m_kPshDummy.image, m_kPshDummy.alloc);
    m_kPshDummy = GpuImage();
    if (m_kPshAtlas.image)
    {
        if (m_kPshAtlas.sampledView)
            vkDestroyImageView(m_hDevice, m_kPshAtlas.sampledView, 0);
        vmaDestroyImage(m_hAllocator, m_kPshAtlas.image, m_kPshAtlas.alloc);
    }
    m_kPshAtlas = GpuImage();
    m_iPshFaceSize = m_iPshRows = 0;
    m_bPointShadowsReady = false;
    m_iPshFormatPublic = 0;
}

void VulkanDevice::W_SetPointShadowAtlas(int iFaceSize, int iRows)
{
    if (!m_bPointShadowsReady)
        return;
    if (iFaceSize < 16 || iRows <= 0)
        iFaceSize = iRows = 0;
    if (iRows > kMaxPointShadowLights)
        iRows = kMaxPointShadowLights;
    if (iFaceSize == m_iPshFaceSize && iRows == m_iPshRows && (m_kPshAtlas.image || !iRows))
        return;
    EndRendering();
    m_iPshFaceRow = -1;
    DestroyImage(m_kPshAtlas);
    m_kPshAtlas = GpuImage();
    m_iPshFaceSize = m_iPshRows = 0;
    m_kPsh.iLights = 0;
    m_bPshBlockDirty = true;
    if (!iRows)
    {
        Log("Vulkan: point-light shadow atlas freed");
        return;
    }
    // The atlas is 6 faces wide and a face high per row: 12 rows of 512 are 6144 high, within every desktop GPU's
    // limit (16384) but over Vulkan's guaranteed minimum (4096), so check it; over the limit the shadows stay off.
    if ((uint32_t)iFaceSize * 6 > m_kProps.limits.maxImageDimension2D ||
        (uint32_t)iFaceSize * (uint32_t)iRows > m_kProps.limits.maxImageDimension2D)
    {
        Log("Vulkan: point-light shadow atlas of %d rows of 6 x %d is over the image limit %u: off", iRows, iFaceSize,
            m_kProps.limits.maxImageDimension2D);
        return;
    }
    GpuImage& a = m_kPshAtlas;
    a.format = m_ePshFormat;
    a.aspect = VK_IMAGE_ASPECT_DEPTH_BIT;
    a.width = (uint32_t)iFaceSize * 6;
    a.height = (uint32_t)iFaceSize * (uint32_t)iRows;
    a.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    VkImageCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    kInfo.imageType = VK_IMAGE_TYPE_2D;
    kInfo.format = a.format;
    kInfo.extent = {a.width, a.height, 1};
    kInfo.mipLevels = 1;
    kInfo.arrayLayers = 1;
    kInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    kInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    kInfo.usage = a.usage;
    kInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VmaAllocationCreateInfo kAlloc = {};
    kAlloc.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    VkImageViewCreateInfo kView = {VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    kView.viewType = VK_IMAGE_VIEW_TYPE_2D;
    kView.format = a.format;
    kView.subresourceRange = {VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, 1};
    if (vmaCreateImage(m_hAllocator, &kInfo, &kAlloc, &a.image, &a.alloc, 0) != VK_SUCCESS ||
        (kView.image = a.image, vkCreateImageView(m_hDevice, &kView, 0, &a.sampledView) != VK_SUCCESS))
    {
        Log("Vulkan: point-light shadow atlas %ux%u could not be created", a.width, a.height);
        DestroyImage(a);
        a = GpuImage();
        return;
    }
    NameObject(VK_OBJECT_TYPE_IMAGE, (uint64_t)a.image, "point shadow atlas");
    m_iPshFaceSize = iFaceSize;
    m_iPshRows = iRows;
    Log("Vulkan: point-light shadow atlas %ux%u (%d rows of 6 x %d), %.1f MB", a.width, a.height, iRows, iFaceSize,
        a.width * (double)a.height * (a.format == VK_FORMAT_D16_UNORM ? 2.0 : 4.0) / (1024.0 * 1024.0));
}

VkRect2D VulkanDevice::PointShadowFaceRect() const
{
    VkRect2D r;
    r.offset = {m_iPshFace * m_iPshFaceSize, m_iPshFaceRow * m_iPshFaceSize};
    r.extent = {(uint32_t)m_iPshFaceSize, (uint32_t)m_iPshFaceSize};
    return r;
}

void VulkanDevice::W_BeginPointShadowFace(int iRow, int iFace, bool bClear)
{
    EndRendering();
    m_iPshFaceRow = -1;
    if (!m_kPshAtlas.image || iRow < 0 || iRow >= m_iPshRows || iFace < 0 || iFace > 5)
        return;
    m_iPshFaceRow = iRow;
    m_iPshFace = iFace;
    m_bKeyStateDirty = m_bDynDirty = true;
    if (bClear)
    {
        BeginRenderingIfNeeded();
        VkClearAttachment kAtt = {};
        kAtt.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
        kAtt.clearValue.depthStencil = {1.0f, 0};
        VkClearRect kRect = {PointShadowFaceRect(), 0, 1};
        vkCmdClearAttachments(MainCmd(), 1, &kAtt, 1, &kRect);
    }
}

void VulkanDevice::W_EndPointShadowFace()
{
    if (m_iPshFaceRow < 0)
        return;
    EndRendering();
    m_iPshFaceRow = -1;
    m_bKeyStateDirty = m_bDynDirty = true;
}

void VulkanDevice::W_SetPointShadows(const PointShadowParams& kParams)
{
    m_kPsh = kParams;
    int n = kParams.iLights < 0 ? 0 : kParams.iLights > kMaxPointShadowLights ? kMaxPointShadowLights : kParams.iLights;
    if (!m_kPshAtlas.image || kParams.iFaceSize != m_iPshFaceSize || n > m_iPshRows)
        n = 0;   // the atlas the engine drew is not (or no longer) the one the backend has
    m_kPsh.iLights = n;
    m_bPshBlockDirty = true;
    static int s_iLastOn = -1;   // the receivers go off after every world draw: log only a new row count
    if (n && n != s_iLastOn)
    {
        Log("Vulkan: point-light shadows with %d rows from frame %llu", n, (unsigned long long)m_uiPresents);
        s_iLastOn = n;
    }
}

void VulkanDevice::PreparePointShadowSlots(VkCommandBuffer hCmd, VkImageView* pViews, VkSampler* pSamplers,
                                           VkImageLayout* pLayouts)
{
    if (m_kPshDummy.layout != VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL)
    {
        EndRendering();
        Transition(hCmd, m_kPshDummy, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        VkClearDepthStencilValue kClear = {1.0f, 0};
        VkImageSubresourceRange kRange = {VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, 1};
        vkCmdClearDepthStencilImage(hCmd, m_kPshDummy.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &kClear, 1, &kRange);
        Transition(hCmd, m_kPshDummy, VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL);
    }
    // Never sample the atlas while a face is being drawn into it.
    bool bAtlas = m_kPsh.iLights > 0 && m_kPshAtlas.image && !PointShadowFaceActive();
    GpuImage& use = bAtlas ? m_kPshAtlas : m_kPshDummy;
    if (use.layout != VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL)
    {
        EndRendering();
        Transition(hCmd, use, VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL);
    }
    use.lastUse = use.lastMainUse = m_uiSerial;
    pViews[0] = pViews[1] = use.sampledView;
    pSamplers[0] = m_hPshCompareSampler;
    pSamplers[1] = m_hPshRawSampler;
    pLayouts[0] = pLayouts[1] = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
    m_uiPshDraws++;
}

void VulkanDevice::PushPointShadowBlock(VkCommandBuffer hCmd)
{
    const D3DVIEWPORT9& v = m_kViewport;
    float afView[6] = {(float)v.X + 0.5f, (float)v.Y + 0.5f, (float)v.Width, (float)v.Height, v.MinZ, v.MaxZ};
    if (m_bPshBlockDirty || m_uiPshBlockSerial != m_uiPresents || memcmp(afView, m_afPshBlockViewport, sizeof(afView)))
    {
        uint8_t* pMapped = nullptr;
        if (!RingAlloc(sizeof(PointShadowBlock), 256, m_hPshBlockBuffer, m_uiPshBlockOffset, pMapped))
        {
            m_hPshBlockBuffer = VK_NULL_HANDLE;
            return;
        }
        const PointShadowParams& p = m_kPsh;
        PointShadowBlock b = {};
        b.afProj[0] = p.fP00;
        b.afProj[1] = p.fP11;
        b.afProj[2] = p.fP20;
        b.afProj[3] = p.fP21;
        b.afProj2[0] = p.fP22;
        b.afProj2[1] = p.fP32;
        b.afProj2[2] = p.fSoftness;
        memcpy(b.afViewport, afView, sizeof(b.afViewport));
        b.afZRange[0] = v.MinZ;
        b.afZRange[1] = v.MaxZ > v.MinZ ? 1.0f / (v.MaxZ - v.MinZ) : 1.0f;
        if (m_iPshFaceSize > 0)
        {
            b.afAtlas[0] = 1.0f / (float)m_kPshAtlas.width;
            b.afAtlas[1] = 1.0f / (float)m_kPshAtlas.height;
            b.afAtlas[2] = (float)m_iPshFaceSize;
            b.afAtlas[3] = (float)kPointShadowBorder;
        }
        memcpy(b.aafRot, p.afViewToWorld, sizeof(b.aafRot));
        bool bOn = p.iLights > 0 && p.fP00 != 0.0f && p.fP32 != 0.0f && v.Width && v.Height && m_kPshAtlas.image;
        b.aiMisc[0] = bOn ? p.iLights : 0;
        b.aiMisc[1] = p.iPcss;
        b.aiMisc[2] = p.iDebug;
        b.aiMisc[3] = bOn ? p.iLights : 0;
        for (int i = 0; i < kMaxPointShadowLights; i++)
        {
            const PointShadowLight& l = p.akLight[i];
            float* a = b.aafLight[2 * i];
            a[0] = l.afPosView[0];
            a[1] = l.afPosView[1];
            a[2] = l.afPosView[2];
            a[3] = l.fRadius;
            float* c = b.aafLight[2 * i + 1];
            c[0] = l.fP22;
            c[1] = l.fP32;
            c[2] = l.fTanHalf;
            c[3] = i < p.iLights ? l.fStrength : 0.0f;
            memcpy(b.aafToFace[6 * i], l.aafViewToFace, sizeof(l.aafViewToFace));
        }
        memcpy(pMapped, &b, sizeof(b));
        memcpy(m_afPshBlockViewport, afView, sizeof(afView));
        m_uiPshBlockSerial = m_uiPresents;
        m_bPshBlockDirty = false;
    }
    if (!m_hPshBlockBuffer)
        return;
    VkDescriptorBufferInfo kBuf = {m_hPshBlockBuffer, m_uiPshBlockOffset, sizeof(PointShadowBlock)};
    VkWriteDescriptorSet kWrite = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
    kWrite.dstBinding = kBindingPointShadow;
    kWrite.descriptorCount = 1;
    kWrite.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    kWrite.pBufferInfo = &kBuf;
    vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hPipelineLayout, 0, 1, &kWrite);
}

void VulkanDevice::PushPointShadowRows(VkCommandBuffer hCmd)
{
    // Other passes bind their own layouts (and clear m_hBoundPipeline), which leaves push constants undefined.
    if (m_hPshPushedPipeline == m_hBoundPipeline && !memcmp(m_aiPshPushed, m_aiPshRows, sizeof(m_aiPshRows)))
        return;
    vkCmdPushConstants(hCmd, m_hPipelineLayout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(m_aiPshRows), m_aiPshRows);
    memcpy(m_aiPshPushed, m_aiPshRows, sizeof(m_aiPshRows));
    m_hPshPushedPipeline = m_hBoundPipeline;
}

// ---- front end ----------------------------------------------------------------------------------------------------

void VulkanDevice::SetPointShadowAtlas(int iFaceSize, int iRows)
{
    Emit([this, iFaceSize, iRows]() { W_SetPointShadowAtlas(iFaceSize, iRows); });
}

void VulkanDevice::BeginPointShadowFace(int iRow, int iFace, bool bClear)
{
    Emit([this, iRow, iFace, bClear]() { W_BeginPointShadowFace(iRow, iFace, bClear); });
}

void VulkanDevice::EndPointShadowFace()
{
    Emit([this]() { W_EndPointShadowFace(); });
}

void VulkanDevice::SetPointShadows(const PointShadowParams& kParams)
{
    PointShadowParams k = kParams;
    Emit([this, k]() { W_SetPointShadows(k); });
}

void VulkanDevice::SetPointShadowSlot(int iSlot, int iRow)
{
    if (iSlot < 0 || iSlot > 3 || m_aiPshApiRows[iSlot] == iRow)
        return;
    m_aiPshApiRows[iSlot] = iRow;
    Emit([this, iSlot, iRow]() { m_aiPshRows[iSlot] = iRow; });
}

}  // namespace vk
}  // namespace rhi
