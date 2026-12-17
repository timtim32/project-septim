// Vulkan RHI backend: instance, adapter queries and the D3D9 capability report.
//
// GetDeviceCaps reports a shader model 3 device and is ported from DXVK's D3D9Adapter::GetDeviceCaps
// (src/d3d9/d3d9_adapter.cpp, DXVK v2.7.1):
//   Copyright (c) 2017 Philip Rebohle
//   Copyright (c) 2019 Joshua Ashton
//   zlib/libpng licence: This software is provided 'as-is', without any express or implied warranty. In no event
//   will the authors be held liable for any damages arising from the use of this software. Permission is granted
//   to anyone to use this software for any purpose, including commercial applications, and to alter it and
//   redistribute it freely, subject to the following restrictions: 1. The origin of this software must not be
//   misrepresented; you must not claim that you wrote the original software. If you use this software in a
//   product, an acknowledgment in the product documentation would be appreciated but is not required.
//   2. Altered source versions must be plainly marked as such, and must not be misrepresented as being the
//   original software. 3. This notice may not be removed or altered from any source distribution.
#include "RHI/Vulkan/VkBaseline.h"
#include "DevTools/DevTools.h"
#include "RHI/Vulkan/VkFormats.h"
#include "RHI/Vulkan/VkDevice.h"
#include "RHI/Vulkan/VkPlatform.h"

#include <stdio.h>
#include <stdlib.h>

namespace rhi
{
int g_iGpuClass = GPU_UNKNOWN;
namespace vk
{

const char* VkResultName(VkResult e)
{
    switch (e)
    {
#define R(x) case x: return #x;
        R(VK_SUCCESS) R(VK_NOT_READY) R(VK_TIMEOUT) R(VK_INCOMPLETE) R(VK_ERROR_OUT_OF_HOST_MEMORY)
        R(VK_ERROR_OUT_OF_DEVICE_MEMORY) R(VK_ERROR_INITIALIZATION_FAILED) R(VK_ERROR_DEVICE_LOST)
        R(VK_ERROR_MEMORY_MAP_FAILED) R(VK_ERROR_LAYER_NOT_PRESENT) R(VK_ERROR_EXTENSION_NOT_PRESENT)
        R(VK_ERROR_FEATURE_NOT_PRESENT) R(VK_ERROR_INCOMPATIBLE_DRIVER) R(VK_ERROR_FORMAT_NOT_SUPPORTED)
        R(VK_ERROR_SURFACE_LOST_KHR) R(VK_ERROR_NATIVE_WINDOW_IN_USE_KHR) R(VK_SUBOPTIMAL_KHR)
        R(VK_ERROR_OUT_OF_DATE_KHR)
#undef R
    default:
        return "VK_ERROR_?";
    }
}

void ReportVkError(const char* pExpr, VkResult eResult, const char* pFile, int iLine)
{
    static int s_iCount;
    if (s_iCount++ < 50)
        Log("Vulkan: %s failed: %s (%d) at %s:%d", pExpr, VkResultName(eResult), (int)eResult, pFile, iLine);
}

// VK_EXT_layer_settings (newer validation layers); declared here because the bundled headers predate it.
#ifndef VK_EXT_layer_settings
#define VK_EXT_LAYER_SETTINGS_EXTENSION_NAME "VK_EXT_layer_settings"
static const VkStructureType kLayerSettingsCreateInfo = (VkStructureType)1000496000;
typedef enum VkLayerSettingTypeEXT
{
    VK_LAYER_SETTING_TYPE_BOOL32_EXT = 0,
    VK_LAYER_SETTING_TYPE_STRING_EXT = 7,
} VkLayerSettingTypeEXT;
typedef struct VkLayerSettingEXT
{
    const char* pLayerName;
    const char* pSettingName;
    VkLayerSettingTypeEXT type;
    uint32_t valueCount;
    const void* pValues;
} VkLayerSettingEXT;
typedef struct VkLayerSettingsCreateInfoEXT
{
    VkStructureType sType;
    const void* pNext;
    uint32_t settingCount;
    const VkLayerSettingEXT* pSettings;
} VkLayerSettingsCreateInfoEXT;
#else
static const VkStructureType kLayerSettingsCreateInfo = VK_STRUCTURE_TYPE_LAYER_SETTINGS_CREATE_INFO_EXT;
#endif

// Validation messages: every message id is counted, the first few of each are logged in full, and the counts are
// written at shutdown (VkValidation.log).
static FILE* s_pValidationLog;
// Never destroyed: the layer can still report from the worker thread while the process runs its exit handlers.
static std::mutex& s_kValidationMutex = *new std::mutex;
static std::unordered_map<std::string, std::pair<int, int>>& s_kValidationCounts =
    *new std::unordered_map<std::string, std::pair<int, int>>;  // id -> (count, severity)

static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT eSeverity,
                                                   VkDebugUtilsMessageTypeFlagsEXT, const VkDebugUtilsMessengerCallbackDataEXT* pData,
                                                   void*)
{
    if (eSeverity < VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
        return VK_FALSE;
    std::lock_guard<std::mutex> kLock(s_kValidationMutex);
    if (!s_pValidationLog)
        s_pValidationLog = fopen("VkValidation.log", "w");
    devtools::Event(devtools::EV_VALIDATION, "%s %s: %s",
                    eSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT ? "error" : "warning",
                    pData->pMessageIdName ? pData->pMessageIdName : "?", pData->pMessage ? pData->pMessage : "");
    std::pair<int, int>& c = s_kValidationCounts[pData->pMessageIdName ? pData->pMessageIdName : "?"];
    c.second = eSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT ? 1 : 0;
    if (s_pValidationLog && c.first++ < 3)
    {
        fprintf(s_pValidationLog, "[%s] %s\n\n", c.second ? "E" : "W", pData->pMessage);
        fflush(s_pValidationLog);
    }
    return VK_FALSE;
}

static void WriteValidationSummary()
{
    std::lock_guard<std::mutex> kLock(s_kValidationMutex);
    static bool s_bWritten;
    if (s_bWritten)
        return;
    s_bWritten = true;
    if (!s_pValidationLog)
        s_pValidationLog = fopen("VkValidation.log", "w");
    if (!s_pValidationLog)
        return;
    int iErrors = 0, iWarnings = 0;
    fprintf(s_pValidationLog, "==== summary ====\n");
    for (auto& kv : s_kValidationCounts)
    {
        (kv.second.second ? iErrors : iWarnings) += kv.second.first;
        fprintf(s_pValidationLog, "%s %6d  %s\n", kv.second.second ? "E" : "W", kv.second.first, kv.first.c_str());
    }
    fprintf(s_pValidationLog, "total: %d errors, %d warnings\n", iErrors, iWarnings);
    fflush(s_pValidationLog);  // kept open: late messages append after the summary
}

// VK_RHI_VALIDATION=core|sync|gpuav|bp (1 = core): one validation mode per run, as LunarG advises. The layer is
// configured through VK_EXT_layer_settings when it has it, else through a vk_layer_settings.txt written next to the
// game and named by VK_LAYER_SETTINGS_PATH.
struct ValidationMode
{
    const char* name;
    const char* enables;   // khronos_validation.enables
    const char* disables;  // khronos_validation.disables
};
static const ValidationMode s_akValidationModes[] = {
    {"core", "", ""},
    {"sync", "VK_VALIDATION_FEATURE_ENABLE_SYNCHRONIZATION_VALIDATION_EXT",
     "VK_VALIDATION_FEATURE_DISABLE_CORE_CHECKS_EXT,VK_VALIDATION_FEATURE_DISABLE_THREAD_SAFETY_EXT,"
     "VK_VALIDATION_FEATURE_DISABLE_API_PARAMETERS_EXT,VK_VALIDATION_FEATURE_DISABLE_OBJECT_LIFETIMES_EXT"},
    {"gpuav", "VK_VALIDATION_FEATURE_ENABLE_GPU_ASSISTED_EXT,VK_VALIDATION_FEATURE_ENABLE_GPU_ASSISTED_RESERVE_BINDING_SLOT_EXT",
     "VK_VALIDATION_FEATURE_DISABLE_THREAD_SAFETY_EXT,VK_VALIDATION_FEATURE_DISABLE_API_PARAMETERS_EXT,"
     "VK_VALIDATION_FEATURE_DISABLE_OBJECT_LIFETIMES_EXT"},
    {"bp", "VK_VALIDATION_FEATURE_ENABLE_BEST_PRACTICES_EXT,VALIDATION_CHECK_ENABLE_VENDOR_SPECIFIC_NVIDIA,"
           "VALIDATION_CHECK_ENABLE_VENDOR_SPECIFIC_ARM",
     "VK_VALIDATION_FEATURE_DISABLE_CORE_CHECKS_EXT,VK_VALIDATION_FEATURE_DISABLE_THREAD_SAFETY_EXT,"
     "VK_VALIDATION_FEATURE_DISABLE_OBJECT_LIFETIMES_EXT"},
};

static const ValidationMode* ParseValidationMode(const char* p)
{
    if (!p || !*p || !strcmp(p, "0"))
        return 0;
    if (!strcmp(p, "1"))
        return &s_akValidationModes[0];
    for (const ValidationMode& m : s_akValidationModes)
        if (!_stricmp(p, m.name))
            return &m;
    return &s_akValidationModes[0];
}

VulkanInstance* g_pVkInstance;

VulkanInstance::~VulkanInstance()
{
    if (g_pVkInstance == this)
        g_pVkInstance = 0;
    DestroyHandles();
}

void VulkanInstance::DestroyHandles()
{
    if (m_bValidation)
        WriteValidationSummary();
    m_bValidation = false;
    if (m_hMessenger)
        vkDestroyDebugUtilsMessengerEXT(m_hInstance, m_hMessenger, 0);
    if (m_hInstance)
        vkDestroyInstance(m_hInstance, 0);
    m_hMessenger = VK_NULL_HANDLE;
    m_hInstance = VK_NULL_HANDLE;
}

bool VulkanInstance::Init(std::string& error)
{
    PFN_vkGetInstanceProcAddr pfnLoader = platform::GetLoader();
    if (pfnLoader)
        volkInitializeCustom(pfnLoader);
    if (!pfnLoader && volkInitialize() != VK_SUCCESS)
    {
        error = "no Vulkan loader (vulkan-1)";
        return false;
    }
    if (volkGetInstanceVersion() < VK_API_VERSION_1_2)
    {
        error = "Vulkan loader older than 1.2";
        return false;
    }
    const ValidationMode* pMode = ParseValidationMode(getenv("VK_RHI_VALIDATION"));
    m_bValidation = pMode != 0;

    uint32_t uiCount = 0;
    vkEnumerateInstanceExtensionProperties(0, &uiCount, 0);
    std::vector<VkExtensionProperties> kExts(uiCount);
    vkEnumerateInstanceExtensionProperties(0, &uiCount, kExts.data());
    std::vector<const char*> kEnable;
    platform::GetSurfaceInstanceExtensions(kEnable);
    bool bPortability = false;
    for (const VkExtensionProperties& e : kExts)
    {
        if (!strcmp(e.extensionName, VK_EXT_DEBUG_UTILS_EXTENSION_NAME))
            m_bDebugUtils = true;
        if (!strcmp(e.extensionName, VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME))
            bPortability = true;
    }
    if (m_bDebugUtils)
        kEnable.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
    // MoltenVK and other non-conformant implementations are listed only when asked for.
    if (bPortability)
        kEnable.push_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);

    std::vector<const char*> kLayers;
    if (m_bValidation)
    {
        vkEnumerateInstanceLayerProperties(&uiCount, 0);
        std::vector<VkLayerProperties> kLayerProps(uiCount);
        vkEnumerateInstanceLayerProperties(&uiCount, kLayerProps.data());
        bool bFound = false;
        for (const VkLayerProperties& l : kLayerProps)
            bFound |= !strcmp(l.layerName, "VK_LAYER_KHRONOS_validation");
        if (bFound)
            kLayers.push_back("VK_LAYER_KHRONOS_validation");
        Log("Vulkan: validation layer %s (%s)", bFound ? "enabled" : "requested but not found (set VK_LAYER_PATH)",
            pMode->name);
    }
    // Layer settings for the chosen mode.
    bool bLayerSettingsExt = false;
    if (!kLayers.empty())
    {
        vkEnumerateInstanceExtensionProperties(kLayers[0], &uiCount, 0);
        std::vector<VkExtensionProperties> kLayerExts(uiCount);
        vkEnumerateInstanceExtensionProperties(kLayers[0], &uiCount, kLayerExts.data());
        for (const VkExtensionProperties& e : kLayerExts)
            bLayerSettingsExt |= !strcmp(e.extensionName, VK_EXT_LAYER_SETTINGS_EXTENSION_NAME);
        if (bLayerSettingsExt)
            kEnable.push_back(VK_EXT_LAYER_SETTINGS_EXTENSION_NAME);
        else
        {
            FILE* f = fopen("vk_layer_settings.txt", "w");
            if (f)
            {
                fprintf(f, "khronos_validation.enables = %s\nkhronos_validation.disables = %s\n", pMode->enables,
                        pMode->disables);
                fprintf(f, "khronos_validation.report_flags = error,warn,perf\nkhronos_validation.debug_action = "
                           "VK_DBG_LAYER_ACTION_CALLBACK\n");
                fclose(f);
                char acPath[MAX_PATH];
                if (GetFullPathNameA("vk_layer_settings.txt", MAX_PATH, acPath, 0))
                {
                    SetEnvironmentVariableA("VK_LAYER_SETTINGS_PATH", acPath);
                    _putenv_s("VK_LAYER_SETTINGS_PATH", acPath);
                }
            }
        }
    }
    // Settings strings split at the commas for VK_EXT_layer_settings.
    std::vector<std::string> kEnableNames, kDisableNames;
    auto Split = [](const char* p, std::vector<std::string>& out) {
        for (const char* q = p; *q;)
        {
            const char* e = strchr(q, ',');
            out.push_back(e ? std::string(q, e) : std::string(q));
            q = e ? e + 1 : q + strlen(q);
        }
    };
    std::vector<const char*> kEnablePtrs, kDisablePtrs;
    VkLayerSettingEXT akSettings[2];
    VkLayerSettingsCreateInfoEXT kSettings = {kLayerSettingsCreateInfo};
    if (bLayerSettingsExt)
    {
        Split(pMode->enables, kEnableNames);
        Split(pMode->disables, kDisableNames);
        for (std::string& s : kEnableNames)
            kEnablePtrs.push_back(s.c_str());
        for (std::string& s : kDisableNames)
            kDisablePtrs.push_back(s.c_str());
        akSettings[0] = {"VK_LAYER_KHRONOS_validation", "enables", VK_LAYER_SETTING_TYPE_STRING_EXT,
                         (uint32_t)kEnablePtrs.size(), kEnablePtrs.data()};
        akSettings[1] = {"VK_LAYER_KHRONOS_validation", "disables", VK_LAYER_SETTING_TYPE_STRING_EXT,
                         (uint32_t)kDisablePtrs.size(), kDisablePtrs.data()};
        kSettings.settingCount = 2;
        kSettings.pSettings = akSettings;
    }

    VkApplicationInfo kApp = {VK_STRUCTURE_TYPE_APPLICATION_INFO};
    kApp.pApplicationName = "Oblivion";
    kApp.pEngineName = "Gamebryo RHI";
    kApp.apiVersion = VK_API_VERSION_1_2;   // VkBaseline.h
    VkInstanceCreateInfo kInfo = {VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    kInfo.pApplicationInfo = &kApp;
    kInfo.enabledExtensionCount = (uint32_t)kEnable.size();
    kInfo.ppEnabledExtensionNames = kEnable.data();
    kInfo.enabledLayerCount = (uint32_t)kLayers.size();
    kInfo.ppEnabledLayerNames = kLayers.data();
    if (bPortability)
        kInfo.flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
    if (bLayerSettingsExt)
        kInfo.pNext = &kSettings;
    VkResult r = vkCreateInstance(&kInfo, 0, &m_hInstance);
    if (r != VK_SUCCESS)
    {
        error = std::string("vkCreateInstance: ") + VkResultName(r);
        return false;
    }
    volkLoadInstance(m_hInstance);
    if (m_bValidation)
        atexit(WriteValidationSummary);  // the game may exit without releasing the device

    if (m_bDebugUtils && m_bValidation)
    {
        VkDebugUtilsMessengerCreateInfoEXT kMsg = {VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT};
        kMsg.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
        kMsg.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                           VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
        kMsg.pfnUserCallback = DebugCallback;
        vkCreateDebugUtilsMessengerEXT(m_hInstance, &kMsg, 0, &m_hMessenger);
    }

    // Physical device: the first discrete GPU with what VkBaseline.h needs, else the first other one.
    vkEnumeratePhysicalDevices(m_hInstance, &uiCount, 0);
    std::vector<VkPhysicalDevice> kDevs(uiCount);
    vkEnumeratePhysicalDevices(m_hInstance, &uiCount, kDevs.data());
    int iBest = -1, iBestScore = -1;
    for (uint32_t i = 0; i < uiCount; i++)
    {
        VkPhysicalDeviceProperties p;
        vkGetPhysicalDeviceProperties(kDevs[i], &p);
        baseline::Support kCore = baseline::Query(kDevs[i]);
        if (!kCore.bOk)
        {
            Log("Vulkan: skipping %s: missing %s", p.deviceName, kCore.kMissing.c_str());
            continue;
        }
        int iScore = p.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ? 2 : 1;
        if (iScore > iBestScore)
        {
            iBest = (int)i;
            iBestScore = iScore;
        }
    }
    if (iBest < 0)
    {
        error = "no GPU with Vulkan 1.2, dynamic rendering, synchronization2 and extended dynamic state";
        return false;
    }
    m_hPhysical = kDevs[iBest];
    vkGetPhysicalDeviceProperties(m_hPhysical, &m_kProps);
    SetPacked4444(baseline::Query(m_hPhysical).b4444);
    const char* pDeck = getenv("SteamDeck");
    if ((pDeck && !strcmp(pDeck, "1")) || strstr(m_kProps.deviceName, "AMD Custom GPU 0405") ||
        strstr(m_kProps.deviceName, "AMD Custom GPU 0932"))
        g_iGpuClass = GPU_STEAMDECK;
    else if (m_kProps.vendorID == 0x106B || !strncmp(m_kProps.deviceName, "Apple", 5))
        g_iGpuClass = GPU_APPLE;
    else if (m_kProps.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
        g_iGpuClass = GPU_DISCRETE;
    else
        g_iGpuClass = GPU_INTEGRATED;
    Log("Vulkan: GPU %s, driver 0x%08X, API %u.%u.%u", m_kProps.deviceName, m_kProps.driverVersion,
        VK_API_VERSION_MAJOR(m_kProps.apiVersion), VK_API_VERSION_MINOR(m_kProps.apiVersion),
        VK_API_VERSION_PATCH(m_kProps.apiVersion));
    return true;
}

HRESULT VulkanInstance::GetAdapterIdentifier(UINT Adapter, DWORD, D3DADAPTER_IDENTIFIER9* p)
{
    if (Adapter != 0 || !p)
        return D3DERR_INVALIDCALL;
    memset(p, 0, sizeof(*p));
    // The game picks its shader path from the D3D9 driver DLL name ("nv..." / "ati..."); any other name gets the
    // SM2 package without the HDR shaders. AMD keeps its path; every other device (Intel, Mesa, Apple, Mali) takes
    // the NVIDIA one, which this backend runs everywhere.
    const char* pDriver = "nvldumdx.dll";
    if (m_kProps.vendorID == 0x1002)
        pDriver = "aticfx64.dll";
    strncpy(p->Driver, pDriver, sizeof(p->Driver) - 1);
    strncpy(p->Description, m_kProps.deviceName, sizeof(p->Description) - 1);
    strncpy(p->DeviceName, "\\\\.\\DISPLAY1", sizeof(p->DeviceName) - 1);
    p->DriverVersion.QuadPart = m_kProps.driverVersion;
    p->VendorId = m_kProps.vendorID;
    p->DeviceId = m_kProps.deviceID;
    memcpy(&p->DeviceIdentifier, m_kProps.pipelineCacheUUID, sizeof(p->DeviceIdentifier));
    p->WHQLLevel = 1;
    return D3D_OK;
}

static bool IsDisplayFormat(D3DFORMAT f)
{
    return f == D3DFMT_X8R8G8B8 || f == D3DFMT_A8R8G8B8 || f == D3DFMT_R5G6B5 || f == D3DFMT_X1R5G5B5;
}

UINT VulkanInstance::GetAdapterModeCount(UINT Adapter, D3DFORMAT Format)
{
    if (Adapter != 0 || !IsDisplayFormat(Format))
        return 0;
    std::vector<platform::DisplayMode> kModes;
    platform::EnumDisplayModes(kModes);
    UINT n = 0;
    uint32_t uiBpp = (Format == D3DFMT_X8R8G8B8 || Format == D3DFMT_A8R8G8B8) ? 32 : 16;
    for (const platform::DisplayMode& m : kModes)
        n += m.bitsPerPixel == uiBpp;
    return n;
}

HRESULT VulkanInstance::EnumAdapterModes(UINT Adapter, D3DFORMAT Format, UINT Mode, D3DDISPLAYMODE* pMode)
{
    if (Adapter != 0 || !IsDisplayFormat(Format) || !pMode)
        return D3DERR_INVALIDCALL;
    std::vector<platform::DisplayMode> kModes;
    platform::EnumDisplayModes(kModes);
    uint32_t uiBpp = (Format == D3DFMT_X8R8G8B8 || Format == D3DFMT_A8R8G8B8) ? 32 : 16;
    UINT n = 0;
    for (const platform::DisplayMode& m : kModes)
    {
        if (m.bitsPerPixel != uiBpp)
            continue;
        if (n++ == Mode)
        {
            pMode->Width = m.width;
            pMode->Height = m.height;
            pMode->RefreshRate = m.refreshRate;
            pMode->Format = Format;
            return D3D_OK;
        }
    }
    return D3DERR_INVALIDCALL;
}

HRESULT VulkanInstance::GetAdapterDisplayMode(UINT Adapter, D3DDISPLAYMODE* pMode)
{
    if (Adapter != 0 || !pMode)
        return D3DERR_INVALIDCALL;
    platform::DisplayMode m = platform::GetCurrentDisplayMode();
    pMode->Width = m.width;
    pMode->Height = m.height;
    pMode->RefreshRate = m.refreshRate;
    pMode->Format = m.bitsPerPixel == 16 ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
    return D3D_OK;
}

HRESULT VulkanInstance::CheckDeviceType(UINT Adapter, D3DDEVTYPE DevType, D3DFORMAT AdapterFormat,
                                        D3DFORMAT BackBufferFormat, BOOL)
{
    if (Adapter != 0 || DevType != D3DDEVTYPE_HAL)
        return D3DERR_NOTAVAILABLE;
    if (!IsDisplayFormat(AdapterFormat))
        return D3DERR_NOTAVAILABLE;
    if (BackBufferFormat != D3DFMT_UNKNOWN && !IsDisplayFormat(BackBufferFormat))
        return D3DERR_NOTAVAILABLE;
    return D3D_OK;
}

VkFormat VulkanInstance::ResolveFormat(D3DFORMAT eFormat, DWORD dwUsage, D3DRESOURCETYPE eType)
{
    const FormatInfo& k = GetFormatInfo(eFormat);
    if (k.vk == VK_FORMAT_UNDEFINED)
        return VK_FORMAT_UNDEFINED;
    VkFormat eVk = k.vk;
    VkFormatProperties kProps;
    vkGetPhysicalDeviceFormatProperties(m_hPhysical, eVk, &kProps);
    VkFormatFeatureFlags eNeed = 0;
    if (dwUsage & D3DUSAGE_DEPTHSTENCIL)
        eNeed |= VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT;
    else if (eType != D3DRTYPE_VERTEXBUFFER && eType != D3DRTYPE_INDEXBUFFER)
    {
        if (eType != D3DRTYPE_SURFACE || !(dwUsage & D3DUSAGE_RENDERTARGET))
            eNeed |= VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT;
        if (dwUsage & D3DUSAGE_RENDERTARGET)
            eNeed |= VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT;
        if (dwUsage & D3DUSAGE_QUERY_FILTER)
            eNeed |= VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT;
        if (dwUsage & D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING)
            eNeed |= VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BLEND_BIT;
    }
    if ((kProps.optimalTilingFeatures & eNeed) == eNeed)
        return eVk;
    if (k.depth && k.stencil)
    {
        vkGetPhysicalDeviceFormatProperties(m_hPhysical, VK_FORMAT_D32_SFLOAT_S8_UINT, &kProps);
        if ((kProps.optimalTilingFeatures & eNeed) == eNeed)
            return VK_FORMAT_D32_SFLOAT_S8_UINT;
    }
    return VK_FORMAT_UNDEFINED;
}

HRESULT VulkanInstance::CheckDeviceFormat(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT, DWORD Usage,
                                          D3DRESOURCETYPE RType, D3DFORMAT CheckFormat)
{
    if (Adapter != 0 || DeviceType != D3DDEVTYPE_HAL)
        return D3DERR_NOTAVAILABLE;
    if (Usage & (D3DUSAGE_QUERY_SRGBREAD | D3DUSAGE_QUERY_SRGBWRITE | D3DUSAGE_QUERY_VERTEXTEXTURE |
                 D3DUSAGE_QUERY_LEGACYBUMPMAP | D3DUSAGE_QUERY_WRAPANDMIP))
    {
        // Not emulated: report unsupported so the game does not depend on them.
        if (Usage & (D3DUSAGE_QUERY_SRGBREAD | D3DUSAGE_QUERY_SRGBWRITE | D3DUSAGE_QUERY_VERTEXTEXTURE))
            return D3DERR_NOTAVAILABLE;
    }
    const FormatInfo& k = GetFormatInfo(CheckFormat);
    if ((Usage & D3DUSAGE_DEPTHSTENCIL) && !k.depth)
        return D3DERR_NOTAVAILABLE;
    if ((Usage & D3DUSAGE_RENDERTARGET) && (k.depth || k.blockDim > 1))
        return D3DERR_NOTAVAILABLE;
    if (RType == D3DRTYPE_VOLUMETEXTURE && (k.depth || k.blockDim > 1))
        return k.blockDim > 1 ? D3D_OK : D3DERR_NOTAVAILABLE;
    if (CheckFormat == (D3DFORMAT)MAKEFOURCC('N', 'U', 'L', 'L'))
        return D3DERR_NOTAVAILABLE;
    return ResolveFormat(CheckFormat, Usage, RType) != VK_FORMAT_UNDEFINED ? D3D_OK : D3DERR_NOTAVAILABLE;
}

HRESULT VulkanInstance::CheckDeviceMultiSampleType(UINT Adapter, D3DDEVTYPE, D3DFORMAT, BOOL,
                                                   D3DMULTISAMPLE_TYPE MultiSampleType, DWORD* pQualityLevels)
{
    if (pQualityLevels)
        *pQualityLevels = 1;
    if (Adapter != 0)
        return D3DERR_INVALIDCALL;
    if (pQualityLevels)
        *pQualityLevels = 1;
    if (MultiSampleType == D3DMULTISAMPLE_NONE)
        return D3D_OK;
    // Colour and depth must both support the count (the back buffer and its auto depth share it).
    uint32_t n = MultiSampleType == D3DMULTISAMPLE_NONMASKABLE ? 4 : (uint32_t)MultiSampleType;
    VkSampleCountFlags e = m_kProps.limits.framebufferColorSampleCounts & m_kProps.limits.framebufferDepthSampleCounts;
    return (n <= 16 && !(n & (n - 1)) && (e & n)) ? D3D_OK : D3DERR_NOTAVAILABLE;
}

HRESULT VulkanInstance::CheckDepthStencilMatch(UINT Adapter, D3DDEVTYPE, D3DFORMAT, D3DFORMAT, D3DFORMAT DepthStencilFormat)
{
    if (Adapter != 0)
        return D3DERR_INVALIDCALL;
    return GetFormatInfo(DepthStencilFormat).depth ? D3D_OK : D3DERR_NOTAVAILABLE;
}

HMONITOR VulkanInstance::GetAdapterMonitor(UINT Adapter)
{
    return Adapter == 0 ? (HMONITOR)platform::GetPrimaryMonitor() : 0;
}

HRESULT VulkanInstance::GetDeviceCaps(UINT Adapter, D3DDEVTYPE DeviceType, D3DCAPS9* pCaps)
{
    if (!pCaps || Adapter != 0)
        return D3DERR_INVALIDCALL;
    if (DeviceType != D3DDEVTYPE_HAL)
        return D3DERR_NOTAVAILABLE;
    memset(pCaps, 0, sizeof(*pCaps));
    pCaps->DeviceType = DeviceType;
    pCaps->AdapterOrdinal = 0;
    pCaps->Caps = D3DCAPS_READ_SCANLINE;
    pCaps->Caps2 = D3DCAPS2_FULLSCREENGAMMA | D3DCAPS2_DYNAMICTEXTURES | D3DCAPS2_CANAUTOGENMIPMAP;
    pCaps->Caps3 = D3DCAPS3_ALPHA_FULLSCREEN_FLIP_OR_DISCARD | D3DCAPS3_COPY_TO_VIDMEM | D3DCAPS3_COPY_TO_SYSTEMMEM;
    pCaps->PresentationIntervals = D3DPRESENT_INTERVAL_DEFAULT | D3DPRESENT_INTERVAL_ONE | D3DPRESENT_INTERVAL_IMMEDIATE;
    pCaps->CursorCaps = D3DCURSORCAPS_COLOR;
    pCaps->DevCaps = D3DDEVCAPS_EXECUTESYSTEMMEMORY | D3DDEVCAPS_EXECUTEVIDEOMEMORY | D3DDEVCAPS_TLVERTEXSYSTEMMEMORY |
                     D3DDEVCAPS_TLVERTEXVIDEOMEMORY | D3DDEVCAPS_TEXTUREVIDEOMEMORY | D3DDEVCAPS_DRAWPRIMTLVERTEX |
                     D3DDEVCAPS_CANRENDERAFTERFLIP | D3DDEVCAPS_TEXTURENONLOCALVIDMEM | D3DDEVCAPS_DRAWPRIMITIVES2 |
                     D3DDEVCAPS_DRAWPRIMITIVES2EX | D3DDEVCAPS_HWTRANSFORMANDLIGHT | D3DDEVCAPS_CANBLTSYSTONONLOCAL |
                     D3DDEVCAPS_HWRASTERIZATION | D3DDEVCAPS_PUREDEVICE;
    pCaps->PrimitiveMiscCaps = D3DPMISCCAPS_MASKZ | D3DPMISCCAPS_CULLNONE | D3DPMISCCAPS_CULLCW | D3DPMISCCAPS_CULLCCW |
                               D3DPMISCCAPS_COLORWRITEENABLE | D3DPMISCCAPS_CLIPPLANESCALEDPOINTS |
                               D3DPMISCCAPS_CLIPTLVERTS | D3DPMISCCAPS_TSSARGTEMP | D3DPMISCCAPS_BLENDOP |
                               D3DPMISCCAPS_INDEPENDENTWRITEMASKS | D3DPMISCCAPS_PERSTAGECONSTANT |
                               D3DPMISCCAPS_FOGANDSPECULARALPHA | D3DPMISCCAPS_SEPARATEALPHABLEND |
                               D3DPMISCCAPS_MRTINDEPENDENTBITDEPTHS | D3DPMISCCAPS_MRTPOSTPIXELSHADERBLENDING |
                               D3DPMISCCAPS_FOGVERTEXCLAMPED;
    pCaps->RasterCaps = D3DPRASTERCAPS_DITHER | D3DPRASTERCAPS_ZTEST | D3DPRASTERCAPS_FOGVERTEX | D3DPRASTERCAPS_FOGTABLE |
                        D3DPRASTERCAPS_MIPMAPLODBIAS | D3DPRASTERCAPS_FOGRANGE | D3DPRASTERCAPS_ANISOTROPY |
                        D3DPRASTERCAPS_WFOG | D3DPRASTERCAPS_ZFOG | D3DPRASTERCAPS_COLORPERSPECTIVE |
                        D3DPRASTERCAPS_SCISSORTEST | D3DPRASTERCAPS_SLOPESCALEDEPTHBIAS | D3DPRASTERCAPS_DEPTHBIAS |
                        D3DPRASTERCAPS_MULTISAMPLE_TOGGLE;
    pCaps->ZCmpCaps = D3DPCMPCAPS_NEVER | D3DPCMPCAPS_LESS | D3DPCMPCAPS_EQUAL | D3DPCMPCAPS_LESSEQUAL |
                      D3DPCMPCAPS_GREATER | D3DPCMPCAPS_NOTEQUAL | D3DPCMPCAPS_GREATEREQUAL | D3DPCMPCAPS_ALWAYS;
    pCaps->SrcBlendCaps = D3DPBLENDCAPS_ZERO | D3DPBLENDCAPS_ONE | D3DPBLENDCAPS_SRCCOLOR | D3DPBLENDCAPS_INVSRCCOLOR |
                          D3DPBLENDCAPS_SRCALPHA | D3DPBLENDCAPS_INVSRCALPHA | D3DPBLENDCAPS_DESTALPHA |
                          D3DPBLENDCAPS_INVDESTALPHA | D3DPBLENDCAPS_DESTCOLOR | D3DPBLENDCAPS_INVDESTCOLOR |
                          D3DPBLENDCAPS_SRCALPHASAT | D3DPBLENDCAPS_BOTHSRCALPHA | D3DPBLENDCAPS_BOTHINVSRCALPHA |
                          D3DPBLENDCAPS_BLENDFACTOR;
    pCaps->DestBlendCaps = pCaps->SrcBlendCaps;
    pCaps->AlphaCmpCaps = pCaps->ZCmpCaps;
    pCaps->ShadeCaps = D3DPSHADECAPS_COLORGOURAUDRGB | D3DPSHADECAPS_SPECULARGOURAUDRGB |
                       D3DPSHADECAPS_ALPHAGOURAUDBLEND | D3DPSHADECAPS_FOGGOURAUD;
    pCaps->TextureCaps = D3DPTEXTURECAPS_PERSPECTIVE | D3DPTEXTURECAPS_ALPHA |
                         D3DPTEXTURECAPS_TEXREPEATNOTSCALEDBYSIZE | D3DPTEXTURECAPS_ALPHAPALETTE |
                         D3DPTEXTURECAPS_PROJECTED | D3DPTEXTURECAPS_CUBEMAP | D3DPTEXTURECAPS_VOLUMEMAP |
                         D3DPTEXTURECAPS_MIPMAP | D3DPTEXTURECAPS_MIPVOLUMEMAP | D3DPTEXTURECAPS_MIPCUBEMAP;
    pCaps->TextureFilterCaps = D3DPTFILTERCAPS_MINFPOINT | D3DPTFILTERCAPS_MINFLINEAR | D3DPTFILTERCAPS_MINFANISOTROPIC |
                               D3DPTFILTERCAPS_MIPFPOINT | D3DPTFILTERCAPS_MIPFLINEAR | D3DPTFILTERCAPS_MAGFPOINT |
                               D3DPTFILTERCAPS_MAGFLINEAR | D3DPTFILTERCAPS_MAGFANISOTROPIC;
    pCaps->CubeTextureFilterCaps = pCaps->TextureFilterCaps;
    pCaps->VolumeTextureFilterCaps = pCaps->TextureFilterCaps;
    pCaps->TextureAddressCaps = D3DPTADDRESSCAPS_WRAP | D3DPTADDRESSCAPS_MIRROR | D3DPTADDRESSCAPS_CLAMP |
                                D3DPTADDRESSCAPS_BORDER | D3DPTADDRESSCAPS_INDEPENDENTUV | D3DPTADDRESSCAPS_MIRRORONCE;
    pCaps->VolumeTextureAddressCaps = pCaps->TextureAddressCaps;
    pCaps->LineCaps = D3DLINECAPS_TEXTURE | D3DLINECAPS_ZTEST | D3DLINECAPS_BLEND | D3DLINECAPS_ALPHACMP |
                      D3DLINECAPS_FOG | D3DLINECAPS_ANTIALIAS;
    pCaps->MaxTextureWidth = 16384;
    pCaps->MaxTextureHeight = 16384;
    pCaps->MaxVolumeExtent = 8192;
    pCaps->MaxTextureRepeat = 8192;
    pCaps->MaxTextureAspectRatio = 8192;
    pCaps->MaxAnisotropy = 16;
    pCaps->MaxVertexW = 1e10f;
    pCaps->GuardBandLeft = -32768.0f;
    pCaps->GuardBandTop = -32768.0f;
    pCaps->GuardBandRight = 32768.0f;
    pCaps->GuardBandBottom = 32768.0f;
    pCaps->StencilCaps = D3DSTENCILCAPS_KEEP | D3DSTENCILCAPS_ZERO | D3DSTENCILCAPS_REPLACE | D3DSTENCILCAPS_INCRSAT |
                         D3DSTENCILCAPS_DECRSAT | D3DSTENCILCAPS_INVERT | D3DSTENCILCAPS_INCR | D3DSTENCILCAPS_DECR |
                         D3DSTENCILCAPS_TWOSIDED;
    pCaps->FVFCaps = (8 & D3DFVFCAPS_TEXCOORDCOUNTMASK) | D3DFVFCAPS_PSIZE;
    pCaps->TextureOpCaps = D3DTEXOPCAPS_DISABLE | D3DTEXOPCAPS_SELECTARG1 | D3DTEXOPCAPS_SELECTARG2 |
                           D3DTEXOPCAPS_MODULATE | D3DTEXOPCAPS_MODULATE2X | D3DTEXOPCAPS_MODULATE4X | D3DTEXOPCAPS_ADD |
                           D3DTEXOPCAPS_ADDSIGNED | D3DTEXOPCAPS_ADDSIGNED2X | D3DTEXOPCAPS_SUBTRACT |
                           D3DTEXOPCAPS_ADDSMOOTH | D3DTEXOPCAPS_BLENDDIFFUSEALPHA | D3DTEXOPCAPS_BLENDTEXTUREALPHA |
                           D3DTEXOPCAPS_BLENDFACTORALPHA | D3DTEXOPCAPS_BLENDTEXTUREALPHAPM |
                           D3DTEXOPCAPS_BLENDCURRENTALPHA | D3DTEXOPCAPS_PREMODULATE |
                           D3DTEXOPCAPS_MODULATEALPHA_ADDCOLOR | D3DTEXOPCAPS_MODULATECOLOR_ADDALPHA |
                           D3DTEXOPCAPS_MODULATEINVALPHA_ADDCOLOR | D3DTEXOPCAPS_MODULATEINVCOLOR_ADDALPHA |
                           D3DTEXOPCAPS_BUMPENVMAP | D3DTEXOPCAPS_BUMPENVMAPLUMINANCE | D3DTEXOPCAPS_DOTPRODUCT3 |
                           D3DTEXOPCAPS_MULTIPLYADD | D3DTEXOPCAPS_LERP;
    pCaps->MaxTextureBlendStages = 8;
    pCaps->MaxSimultaneousTextures = 8;
    pCaps->VertexProcessingCaps = D3DVTXPCAPS_TEXGEN | D3DVTXPCAPS_MATERIALSOURCE7 | D3DVTXPCAPS_DIRECTIONALLIGHTS |
                                  D3DVTXPCAPS_POSITIONALLIGHTS | D3DVTXPCAPS_LOCALVIEWER | D3DVTXPCAPS_TWEENING |
                                  D3DVTXPCAPS_TEXGEN_SPHEREMAP;
    pCaps->MaxActiveLights = 8;
    pCaps->MaxUserClipPlanes = 6;
    pCaps->MaxVertexBlendMatrices = 4;
    pCaps->MaxVertexBlendMatrixIndex = 0;
    pCaps->MaxPointSize = 256.0f;
    pCaps->MaxPrimitiveCount = 0x00555555;
    pCaps->MaxVertexIndex = 0x00ffffff;
    pCaps->MaxStreams = 16;
    pCaps->MaxStreamStride = 508;
    pCaps->VertexShaderVersion = D3DVS_VERSION(3, 0);
    pCaps->MaxVertexShaderConst = 256;
    pCaps->PixelShaderVersion = D3DPS_VERSION(3, 0);
    pCaps->PixelShader1xMaxValue = 3.402823466e+38f;
    pCaps->DevCaps2 = D3DDEVCAPS2_STREAMOFFSET | D3DDEVCAPS2_CAN_STRETCHRECT_FROM_TEXTURES |
                      D3DDEVCAPS2_VERTEXELEMENTSCANSHARESTREAMOFFSET;
    pCaps->NumberOfAdaptersInGroup = 1;
    pCaps->DeclTypes = D3DDTCAPS_UBYTE4 | D3DDTCAPS_UBYTE4N | D3DDTCAPS_SHORT2N | D3DDTCAPS_SHORT4N |
                       D3DDTCAPS_USHORT2N | D3DDTCAPS_USHORT4N | D3DDTCAPS_UDEC3 | D3DDTCAPS_DEC3N |
                       D3DDTCAPS_FLOAT16_2 | D3DDTCAPS_FLOAT16_4;
    pCaps->NumSimultaneousRTs = 4;
    pCaps->StretchRectFilterCaps = D3DPTFILTERCAPS_MINFPOINT | D3DPTFILTERCAPS_MINFLINEAR | D3DPTFILTERCAPS_MAGFPOINT |
                                   D3DPTFILTERCAPS_MAGFLINEAR;
    pCaps->VS20Caps.Caps = D3DVS20CAPS_PREDICATION;
    pCaps->VS20Caps.DynamicFlowControlDepth = D3DVS20_MAX_DYNAMICFLOWCONTROLDEPTH;
    pCaps->VS20Caps.NumTemps = D3DVS20_MAX_NUMTEMPS;
    pCaps->VS20Caps.StaticFlowControlDepth = D3DVS20_MAX_STATICFLOWCONTROLDEPTH;
    pCaps->PS20Caps.Caps = D3DPS20CAPS_ARBITRARYSWIZZLE | D3DPS20CAPS_GRADIENTINSTRUCTIONS | D3DPS20CAPS_PREDICATION |
                           D3DPS20CAPS_NODEPENDENTREADLIMIT | D3DPS20CAPS_NOTEXINSTRUCTIONLIMIT;
    pCaps->PS20Caps.DynamicFlowControlDepth = D3DPS20_MAX_DYNAMICFLOWCONTROLDEPTH;
    pCaps->PS20Caps.NumTemps = D3DPS20_MAX_NUMTEMPS;
    pCaps->PS20Caps.StaticFlowControlDepth = D3DPS20_MAX_STATICFLOWCONTROLDEPTH;
    pCaps->PS20Caps.NumInstructionSlots = D3DPS20_MAX_NUMINSTRUCTIONSLOTS;
    pCaps->VertexTextureFilterCaps = 0;  // vertex texture fetch is not offered (see CheckDeviceFormat)
    pCaps->MaxVShaderInstructionsExecuted = 4294967295u;
    pCaps->MaxPShaderInstructionsExecuted = 4294967295u;
    pCaps->MaxVertexShader30InstructionSlots = 32768;
    pCaps->MaxPixelShader30InstructionSlots = 32768;
    return D3D_OK;
}

HRESULT VulkanInstance::CreateDevice(UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD,
                                     D3DPRESENT_PARAMETERS* pParams, Device** ppDevice)
{
    if (!ppDevice || !pParams || Adapter != 0 || DeviceType != D3DDEVTYPE_HAL)
        return D3DERR_INVALIDCALL;
    *ppDevice = 0;
    VulkanDevice* pDevice = new VulkanDevice(this);
    std::string kError;
    if (!pDevice->Init(hFocusWindow, pParams, kError))
    {
        Log("Vulkan: device creation failed: %s", kError.c_str());
        pDevice->Release();
        return D3DERR_NOTAVAILABLE;
    }
    *ppDevice = pDevice;
    g_pActiveDevice = pDevice;
    g_pVkDevice = pDevice;
    return D3D_OK;
}

}  // namespace vk

Instance* CreateVulkanInstance()
{
    vk::VulkanInstance* p = new vk::VulkanInstance();
    std::string kError;
    if (!p->Init(kError))
    {
        Log("Vulkan: instance creation failed: %s", kError.c_str());
        p->Release();
        return 0;
    }
    vk::g_pVkInstance = p;
    return p;
}

}  // namespace rhi
