// Vulkan RHI backend: the water style block (improve-water-shading).
//
// The engine sends the water style, the current water type's wind and the style tuning once per world frame
// (SetWaterParams). The replacement water shaders (VkReplacement.cpp, kWaterPS, flagged water) read them from the Water
// uniform block at set 0 binding 52, written into the frame's upload ring when the parameters change or a new frame
// starts. Style 0 is the original's shading and reads nothing but the style.

#include "RHI/Vulkan/VkDevice.h"

#include <math.h>
#include <string.h>

namespace rhi
{
namespace vk
{

namespace
{

// Mirrors kWaterBlockPS in VkReplacement.cpp (std140).
struct WaterBlock
{
    float afStyle[4];     // style, wind velocity, wind direction (radians), the depth map's waterline
    float afTune[3][4];   // WaterParams::afTune
    float afFoam[4];      // foam style, time (seconds)
    float afFoamTune[3][4];  // WaterParams::afFoamTune
    float afObj[4];       // object foam: P22, P32, far, 1 when the depth chain is bound this frame (else 0)
};

}  // namespace

void VulkanDevice::W_SetWaterParams(const WaterParams& k)
{
    if (memcmp(&k, &m_kWater, sizeof(k)))
    {
        m_kWater = k;
        m_bWaterBlockDirty = true;
    }
}

// Slot kWaterDepthSlot of a water draw: the SSR depth chain if this frame's SSR built it (GENERAL since its run, with a
// barrier to fragment reads), else the 2D dummy (the block's flag is then 0).
void VulkanDevice::BindWaterDepth(VkCommandBuffer hCmd, VkImageView& hView, VkSampler& hSampler, VkImageLayout& eLayout)
{
    if (!m_hWaterDepthSampler)
    {
        VkSamplerCreateInfo kSamp = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        kSamp.magFilter = kSamp.minFilter = VK_FILTER_NEAREST;
        kSamp.addressModeU = kSamp.addressModeV = kSamp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        if (vkCreateSampler(m_hDevice, &kSamp, 0, &m_hWaterDepthSampler) != VK_SUCCESS)
            m_hWaterDepthSampler = VK_NULL_HANDLE;
    }
    GpuImage& c = m_kSsrPyr;
    if (m_uiWaterChainPresent == m_uiPresents && c.image && c.sampledView && c.layout == VK_IMAGE_LAYOUT_GENERAL &&
        m_hWaterDepthSampler)
    {
        c.lastUse = c.lastMainUse = m_uiSerial;
        hView = c.sampledView;
        hSampler = m_hWaterDepthSampler;
        eLayout = VK_IMAGE_LAYOUT_GENERAL;
        return;
    }
    GpuImage& d = m_kDummy2D.img;
    VkImageLayout eWant = SampledLayout(d);
    if (d.layout != eWant)
    {
        EndRendering();
        Transition(hCmd, d, eWant);
    }
    d.lastUse = d.lastMainUse = m_uiSerial;
    if (!m_ahStageSampler[kWaterDepthSlot])
        m_ahStageSampler[kWaterDepthSlot] = GetSampler(kWaterDepthSlot);
    hView = d.sampledView;
    hSampler = m_ahStageSampler[kWaterDepthSlot];
    eLayout = eWant;
}

void VulkanDevice::PushWaterBlock(VkCommandBuffer hCmd)
{
    if (m_bWaterBlockDirty || m_uiWaterBlockSerial != m_uiPresents || !m_hWaterBlockBuffer)
    {
        uint8_t* pMapped = nullptr;
        if (!RingAlloc(sizeof(WaterBlock), 256, m_hWaterBlockBuffer, m_uiWaterBlockOffset, pMapped))
        {
            m_hWaterBlockBuffer = VK_NULL_HANDLE;
            return;
        }
        const WaterParams& p = m_kWater;
        WaterBlock b = {};
        b.afStyle[0] = (float)p.iStyle;
        b.afStyle[1] = p.fWindVelocity;
        b.afStyle[2] = p.fWindDirection * 0.0174532925f;
        b.afStyle[3] = p.fDepthWaterline;
        memcpy(b.afTune, p.afTune, sizeof(b.afTune));
        b.afFoam[0] = (float)p.iFoamStyle;
        b.afFoam[1] = p.fTime;
        memcpy(b.afFoamTune, p.afFoamTune, sizeof(b.afFoamTune));
        b.afFoam[2] = p.fObjectFoam;
        if (m_uiWaterChainPresent == m_uiPresents && m_kSsrPyr.image && m_hWaterDepthSampler)
        {
            memcpy(b.afObj, m_afWaterChain, sizeof(m_afWaterChain));
            b.afObj[3] = 1.0f;
        }
        memcpy(pMapped, &b, sizeof(b));
        m_uiWaterBlockSerial = m_uiPresents;
        m_bWaterBlockDirty = false;
    }
    VkDescriptorBufferInfo kBuf = {m_hWaterBlockBuffer, m_uiWaterBlockOffset, sizeof(WaterBlock)};
    VkWriteDescriptorSet kWrite = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
    kWrite.dstBinding = kBindingWater;
    kWrite.descriptorCount = 1;
    kWrite.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    kWrite.pBufferInfo = &kBuf;
    vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hPipelineLayout, 0, 1, &kWrite);
}

}  // namespace vk
}  // namespace rhi
