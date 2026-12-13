// Vulkan 1.2 plus extensions (see VkBaseline.h).
#include "RHI/Vulkan/VkBaseline.h"

namespace rhi
{
namespace vk
{
namespace baseline
{

Support Query(VkPhysicalDevice hPhysical)
{
    Support s;
    VkPhysicalDeviceProperties kProps;
    vkGetPhysicalDeviceProperties(hPhysical, &kProps);
    if (kProps.apiVersion < VK_API_VERSION_1_2)
    {
        s.kMissing = "Vulkan 1.2";
        return s;
    }

    uint32_t uiCount = 0;
    vkEnumerateDeviceExtensionProperties(hPhysical, 0, &uiCount, 0);
    std::vector<VkExtensionProperties> kExts(uiCount);
    vkEnumerateDeviceExtensionProperties(hPhysical, 0, &uiCount, kExts.data());
    auto Has = [&](const char* pName) {
        for (const VkExtensionProperties& e : kExts)
            if (!strcmp(e.extensionName, pName))
                return true;
        return false;
    };
    static const char* const kRequired[] = {VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME, VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME,
                                            VK_EXT_EXTENDED_DYNAMIC_STATE_EXTENSION_NAME,
                                            VK_EXT_EXTENDED_DYNAMIC_STATE_2_EXTENSION_NAME};
    for (const char* p : kRequired)
    {
        if (Has(p))
            s.kExtensions.push_back(p);
        else
            s.kMissing += std::string(p) + " ";
    }
    if (!s.kMissing.empty())
        return s;

    // Only structs of extensions the device lists go in the query chain.
    Enable q;
    q.kRendering.pNext = &q.kSync2;
    q.kSync2.pNext = &q.kEds;
    q.kEds.pNext = &q.kEds2;
    void** ppTail = &q.kEds2.pNext;
    const bool bMaint4Ext = Has(VK_KHR_MAINTENANCE_4_EXTENSION_NAME);
    const bool b4444Ext = Has(VK_EXT_4444_FORMATS_EXTENSION_NAME);
    if (bMaint4Ext)
    {
        *ppTail = &q.kMaint4;
        ppTail = &q.kMaint4.pNext;
    }
    if (b4444Ext)
        *ppTail = &q.k4444;
    VkPhysicalDeviceFeatures2 kF2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
    kF2.pNext = &q.kRendering;
    vkGetPhysicalDeviceFeatures2(hPhysical, &kF2);
    if (!q.kRendering.dynamicRendering)
        s.kMissing += "dynamicRendering ";
    if (!q.kSync2.synchronization2)
        s.kMissing += "synchronization2 ";
    if (!q.kEds.extendedDynamicState)
        s.kMissing += "extendedDynamicState ";
    if (!q.kEds2.extendedDynamicState2)
        s.kMissing += "extendedDynamicState2 ";
    s.bMaintenance4 = bMaint4Ext && q.kMaint4.maintenance4;
    if (s.bMaintenance4)
        s.kExtensions.push_back(VK_KHR_MAINTENANCE_4_EXTENSION_NAME);
    s.b4444 = b4444Ext && q.k4444.formatA4R4G4B4;
    if (s.b4444)
        s.kExtensions.push_back(VK_EXT_4444_FORMATS_EXTENSION_NAME);
    s.bOk = s.kMissing.empty();
    return s;
}

void* Chain(Enable& e, const Support& s, void* pNext)
{
    e.kRendering.dynamicRendering = VK_TRUE;
    e.kSync2.synchronization2 = VK_TRUE;
    e.kEds.extendedDynamicState = VK_TRUE;
    e.kEds2.extendedDynamicState2 = VK_TRUE;
    e.kRendering.pNext = &e.kSync2;
    e.kSync2.pNext = &e.kEds;
    e.kEds.pNext = &e.kEds2;
    e.kEds2.pNext = pNext;
    void* pHead = &e.kRendering;
    if (s.bMaintenance4)
    {
        e.kMaint4.maintenance4 = VK_TRUE;
        e.kMaint4.pNext = pHead;
        pHead = &e.kMaint4;
    }
    if (s.b4444)
    {
        e.k4444.formatA4R4G4B4 = VK_TRUE;   // A4B4G4R4 is unused
        e.k4444.pNext = pHead;
        pHead = &e.k4444;
    }
    return pHead;
}

void LoadEntryPoints(const Support&)
{
    // Unconditional: a 1.3 driver may also answer the core names, which a 1.2 application must not call.
#define VIBLIVION_VK_EXT(name, ext) name = name##ext;
    VIBLIVION_VK_EXT(vkCmdBeginRendering, KHR)
    VIBLIVION_VK_EXT(vkCmdEndRendering, KHR)
    VIBLIVION_VK_EXT(vkCmdPipelineBarrier2, KHR)
    VIBLIVION_VK_EXT(vkQueueSubmit2, KHR)
    VIBLIVION_VK_EXT(vkCmdWriteTimestamp2, KHR)
    VIBLIVION_VK_EXT(vkCmdSetEvent2, KHR)
    VIBLIVION_VK_EXT(vkCmdResetEvent2, KHR)
    VIBLIVION_VK_EXT(vkCmdWaitEvents2, KHR)
    VIBLIVION_VK_EXT(vkCmdSetCullMode, EXT)
    VIBLIVION_VK_EXT(vkCmdSetFrontFace, EXT)
    VIBLIVION_VK_EXT(vkCmdSetPrimitiveTopology, EXT)
    VIBLIVION_VK_EXT(vkCmdSetViewportWithCount, EXT)
    VIBLIVION_VK_EXT(vkCmdSetScissorWithCount, EXT)
    VIBLIVION_VK_EXT(vkCmdBindVertexBuffers2, EXT)
    VIBLIVION_VK_EXT(vkCmdSetDepthTestEnable, EXT)
    VIBLIVION_VK_EXT(vkCmdSetDepthWriteEnable, EXT)
    VIBLIVION_VK_EXT(vkCmdSetDepthCompareOp, EXT)
    VIBLIVION_VK_EXT(vkCmdSetDepthBoundsTestEnable, EXT)
    VIBLIVION_VK_EXT(vkCmdSetStencilTestEnable, EXT)
    VIBLIVION_VK_EXT(vkCmdSetStencilOp, EXT)
    VIBLIVION_VK_EXT(vkCmdSetDepthBiasEnable, EXT)
    VIBLIVION_VK_EXT(vkCmdSetRasterizerDiscardEnable, EXT)
    VIBLIVION_VK_EXT(vkCmdSetPrimitiveRestartEnable, EXT)
#undef VIBLIVION_VK_EXT
    // Promoted-to-1.3 names the backend does not call stay unreachable.
    vkGetDeviceBufferMemoryRequirements = 0;
    vkGetDeviceImageMemoryRequirements = 0;
    vkGetDeviceImageSparseMemoryRequirements = 0;
}

}  // namespace baseline
}  // namespace vk
}  // namespace rhi
