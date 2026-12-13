// Nintendo Switch implementation of VkPlatform.h: NVK is linked statically and presents to libnx's default NWindow
// through VK_NN_vi_surface. The output is 1920x1080 docked and 1280x720 handheld; the compositor scales any other
// swapchain size to it.
#if defined(VIBLIVION_SDL) && defined(__SWITCH__)

#include "RHI/Vulkan/VkPlatform.h"
#include "Port/Switch/SwitchPort.h"

// The driver's loader interface; there is no loader on Horizon.
extern "C" VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vk_icdGetInstanceProcAddr(VkInstance, const char*);
extern "C" VKAPI_ATTR VkResult VKAPI_CALL vk_icdNegotiateLoaderICDInterfaceVersion(uint32_t*);

namespace rhi
{
namespace vk
{
namespace platform
{

PFN_vkGetInstanceProcAddr GetLoader()
{
    uint32_t uiVersion = 5;   // surfaces are the driver's own objects
    vk_icdNegotiateLoaderICDInterfaceVersion(&uiVersion);
    return (PFN_vkGetInstanceProcAddr)vk_icdGetInstanceProcAddr;
}

void GetSurfaceInstanceExtensions(std::vector<const char*>& kOut)
{
    kOut.push_back(VK_KHR_SURFACE_EXTENSION_NAME);
    kOut.push_back(VK_NN_VI_SURFACE_EXTENSION_NAME);
}

VkResult CreateSurface(VkInstance hInstance, void*, VkSurfaceKHR* pSurface)
{
    port::nx::ClaimDefaultWindow();
    VkViSurfaceCreateInfoNN kInfo = {VK_STRUCTURE_TYPE_VI_SURFACE_CREATE_INFO_NN};
    kInfo.window = port::nx::DefaultWindow();
    return vkCreateViSurfaceNN(hInstance, &kInfo, 0, pSurface);
}

DisplayMode GetCurrentDisplayMode()
{
    return port::nx::IsDocked() ? DisplayMode{1920, 1080, 60, 32} : DisplayMode{1280, 720, 60, 32};
}

bool GetWindowClientSize(void*, uint32_t& uiWidth, uint32_t& uiHeight)
{
    DisplayMode m = GetCurrentDisplayMode();
    uiWidth = m.width;
    uiHeight = m.height;
    return true;
}

void MakeFullscreenWindow(void*) {}

// Every 16:9 size 640x360..1920x1080 in 16 px steps, for Switch:iRenderScale; Present stretches it.
void EnumDisplayModes(std::vector<DisplayMode>& kOut)
{
    kOut.clear();
    for (uint32_t w = 640; w <= 1920; w += 16)
        kOut.push_back({w, w * 9 / 16, 60, 32});
}

void* GetPrimaryMonitor()
{
    return (void*)(intptr_t)1;
}

}  // namespace platform
}  // namespace vk
}  // namespace rhi

#endif
