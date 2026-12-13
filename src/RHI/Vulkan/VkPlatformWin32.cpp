// Win32 implementation of VkPlatform.h (builds without VIBLIVION_SDL).
#ifndef VIBLIVION_SDL
#include "RHI/Vulkan/VkPlatform.h"

#include <algorithm>

namespace rhi
{
namespace vk
{
namespace platform
{

PFN_vkGetInstanceProcAddr GetLoader() { return 0; }

void GetSurfaceInstanceExtensions(std::vector<const char*>& kOut)
{
    kOut.push_back(VK_KHR_SURFACE_EXTENSION_NAME);
    kOut.push_back(VK_KHR_WIN32_SURFACE_EXTENSION_NAME);
}

VkResult CreateSurface(VkInstance hInstance, void* pNativeWindow, VkSurfaceKHR* pSurface)
{
    VkWin32SurfaceCreateInfoKHR kInfo = {VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR};
    kInfo.hinstance = GetModuleHandleA(0);
    kInfo.hwnd = (HWND)pNativeWindow;
    return vkCreateWin32SurfaceKHR(hInstance, &kInfo, 0, pSurface);
}

bool GetWindowClientSize(void* pNativeWindow, uint32_t& uiWidth, uint32_t& uiHeight)
{
    RECT kRect;
    if (!IsWindow((HWND)pNativeWindow) || !GetClientRect((HWND)pNativeWindow, &kRect))
        return false;
    uiWidth = (uint32_t)(kRect.right - kRect.left);
    uiHeight = (uint32_t)(kRect.bottom - kRect.top);
    return uiWidth && uiHeight;
}

void MakeFullscreenWindow(void* pNativeWindow)
{
    HWND hWnd = (HWND)pNativeWindow;
    if (!IsWindow(hWnd) || (GetWindowLongA(hWnd, GWL_STYLE) & WS_CHILD))
        return;
    MONITORINFO kInfo = {sizeof(kInfo)};
    if (!GetMonitorInfoA(MonitorFromWindow(hWnd, MONITOR_DEFAULTTOPRIMARY), &kInfo))
        return;
    const RECT& r = kInfo.rcMonitor;
    SetWindowLongA(hWnd, GWL_STYLE, WS_POPUP | WS_VISIBLE);
    SetWindowPos(hWnd, HWND_TOP, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
}

void EnumDisplayModes(std::vector<DisplayMode>& kOut)
{
    kOut.clear();
    DEVMODEA kMode;
    memset(&kMode, 0, sizeof(kMode));
    kMode.dmSize = sizeof(kMode);
    for (DWORD i = 0; EnumDisplaySettingsA(0, i, &kMode); i++)
    {
        if (kMode.dmBitsPerPel != 32 && kMode.dmBitsPerPel != 16)
            continue;
        DisplayMode k = {kMode.dmPelsWidth, kMode.dmPelsHeight, kMode.dmDisplayFrequency, kMode.dmBitsPerPel};
        bool bDup = false;
        for (const DisplayMode& o : kOut)
            bDup |= o.width == k.width && o.height == k.height && o.refreshRate == k.refreshRate &&
                    o.bitsPerPixel == k.bitsPerPixel;
        if (!bDup)
            kOut.push_back(k);
    }
    std::sort(kOut.begin(), kOut.end(), [](const DisplayMode& a, const DisplayMode& b) {
        if (a.width != b.width)
            return a.width < b.width;
        if (a.height != b.height)
            return a.height < b.height;
        return a.refreshRate < b.refreshRate;
    });
}

DisplayMode GetCurrentDisplayMode()
{
    DEVMODEA kMode;
    memset(&kMode, 0, sizeof(kMode));
    kMode.dmSize = sizeof(kMode);
    EnumDisplaySettingsA(0, ENUM_CURRENT_SETTINGS, &kMode);
    DisplayMode k = {kMode.dmPelsWidth, kMode.dmPelsHeight, kMode.dmDisplayFrequency, kMode.dmBitsPerPel};
    return k;
}

void* GetPrimaryMonitor()
{
    POINT kOrigin = {0, 0};
    return MonitorFromPoint(kOrigin, MONITOR_DEFAULTTOPRIMARY);
}

}  // namespace platform
}  // namespace vk
}  // namespace rhi

#endif
