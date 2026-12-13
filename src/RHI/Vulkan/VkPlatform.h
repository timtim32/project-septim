// Window-system and OS services the Vulkan backend needs: VkPlatformWin32.cpp, or VkPlatformSDL.cpp in VIBLIVION_SDL
// builds (SDL2; the only one off Windows).
#pragma once

#include "RHI/Vulkan/VkCommon.h"

namespace rhi
{
namespace vk
{
namespace platform
{

struct DisplayMode
{
    uint32_t width, height, refreshRate, bitsPerPixel;
};

// vkGetInstanceProcAddr of a loader the platform already opened (SDL's); null: volk loads the system one.
PFN_vkGetInstanceProcAddr GetLoader();
// Instance extensions needed to present to a native window (VK_KHR_surface + the platform's surface extension).
void GetSurfaceInstanceExtensions(std::vector<const char*>& kOut);
// Creates a surface for the engine's native window handle (an HWND; ignored by the SDL build).
VkResult CreateSurface(VkInstance hInstance, void* pNativeWindow, VkSurfaceKHR* pSurface);
// Client-area size of the window in pixels; false if the window is gone or minimised to 0x0.
bool GetWindowClientSize(void* pNativeWindow, uint32_t& uiWidth, uint32_t& uiHeight);
// D3D9 fullscreen without exclusive mode: a borderless window covering its monitor (Present scales the back buffer).
// Call on the window's thread.
void MakeFullscreenWindow(void* pNativeWindow);
// Display modes of the primary monitor, and the current one.
void EnumDisplayModes(std::vector<DisplayMode>& kOut);
DisplayMode GetCurrentDisplayMode();
void* GetPrimaryMonitor();

}  // namespace platform
}  // namespace vk
}  // namespace rhi
