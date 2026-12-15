// Backend selection, logging and the screenshot request shared by all RHI backends.
#include "RHI/RHI.h"
#include "DevTools/DevTools.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

namespace rhi
{

static CRITICAL_SECTION* LogLock()
{
    static CRITICAL_SECTION s_kLock;
    static LONG s_lInit;
    if (InterlockedCompareExchange(&s_lInit, 1, 0) == 0)
    {
        InitializeCriticalSection(&s_kLock);
        InterlockedExchange(&s_lInit, 2);
    }
    while (s_lInit != 2)
        Sleep(0);
    return &s_kLock;
}

void Log(const char* pFormat, ...)
{
    char acLine[2048];
    va_list kArgs;
    va_start(kArgs, pFormat);
    _vsnprintf(acLine, sizeof(acLine) - 2, pFormat, kArgs);
    va_end(kArgs);
    acLine[sizeof(acLine) - 2] = 0;
    size_t uiLen = strlen(acLine);
    if (!uiLen || acLine[uiLen - 1] != '\n')
    {
        acLine[uiLen++] = '\n';
        acLine[uiLen] = 0;
    }
    EnterCriticalSection(LogLock());
    static bool s_bFirst = true;
    FILE* pFile = fopen("RHI.log", s_bFirst ? "w" : "a");
    s_bFirst = false;
    if (pFile)
    {
        fputs(acLine, pFile);
        fclose(pFile);
    }
    LeaveCriticalSection(LogLock());
    OutputDebugStringA(acLine);
    // Problems the renderer logs, as vibctl warning events.
    if (strstr(acLine, "FAILED") || strstr(acLine, "failed") || strstr(acLine, "error") || strstr(acLine, "Error") ||
        strstr(acLine, "warning") || strstr(acLine, "WARNING"))
    {
        acLine[uiLen - 1] = 0;
        devtools::Event(devtools::EV_WARNING, "%s", acLine);
    }
}

Instance* CreateInstance(Backend eBackend)
{
    StartProfilerForCurrentThread();
    Instance* pInstance = 0;
    (void)eBackend;
    pInstance = CreateVulkanInstance();
    Log("RHI: Vulkan backend %s", pInstance ? "created" : "FAILED");
    return pInstance;
}

Device* g_pActiveDevice;

volatile bool g_bProbeMode;
bool g_bTwoSidedCasters;
bool g_bCasterNoColour;
static ProbeDescribeFn s_pfnProbeDescribe;
void SetProbeDescriber(ProbeDescribeFn pfn) { s_pfnProbeDescribe = pfn; }
ProbeDescribeFn GetProbeDescriber() { return s_pfnProbeDescribe; }

static char s_acScreenshot[MAX_PATH];
static ShotRegion s_kScreenshotRegion;
static volatile LONG s_lScreenshotPending;
static volatile LONG s_lScreenshotsDone;
static bool s_bScreenshotOk;
static int s_iScreenshotW, s_iScreenshotH;

void RequestScreenshot(const char* pPath, const ShotRegion* pRegion)
{
    EnterCriticalSection(LogLock());
    strncpy(s_acScreenshot, pPath, sizeof(s_acScreenshot) - 1);
    s_acScreenshot[sizeof(s_acScreenshot) - 1] = 0;
    s_kScreenshotRegion = pRegion ? *pRegion : ShotRegion{0, 0, 0, 0, 1.0f};
    InterlockedExchange(&s_lScreenshotPending, 1);
    LeaveCriticalSection(LogLock());
}

const char* TakeScreenshotRequest(ShotRegion* pRegion)
{
    static char s_acTaken[MAX_PATH];
    if (!s_lScreenshotPending)
        return 0;
    EnterCriticalSection(LogLock());
    strcpy(s_acTaken, s_acScreenshot);
    if (pRegion)
        *pRegion = s_kScreenshotRegion;
    InterlockedExchange(&s_lScreenshotPending, 0);
    LeaveCriticalSection(LogLock());
    return s_acTaken;
}

static ShaderReloadReport s_kReload;
static volatile LONG s_lReloadsDone;

void ShaderReloadDone(const ShaderReloadReport& akReport)
{
    EnterCriticalSection(LogLock());
    s_kReload = akReport;
    InterlockedIncrement(&s_lReloadsDone);
    LeaveCriticalSection(LogLock());
}

uint32_t ShaderReloadsDone(ShaderReloadReport* apReport)
{
    EnterCriticalSection(LogLock());
    uint32_t n = (uint32_t)s_lReloadsDone;
    if (apReport)
        *apReport = s_kReload;
    LeaveCriticalSection(LogLock());
    return n;
}

void ScreenshotWritten(bool abOk, int aiWidth, int aiHeight)
{
    EnterCriticalSection(LogLock());
    s_bScreenshotOk = abOk;
    s_iScreenshotW = aiWidth;
    s_iScreenshotH = aiHeight;
    InterlockedIncrement(&s_lScreenshotsDone);
    LeaveCriticalSection(LogLock());
}

uint32_t ScreenshotsDone(bool* apOk, int* apWidth, int* apHeight)
{
    EnterCriticalSection(LogLock());
    uint32_t n = (uint32_t)s_lScreenshotsDone;
    if (apOk)
        *apOk = s_bScreenshotOk;
    if (apWidth)
        *apWidth = s_iScreenshotW;
    if (apHeight)
        *apHeight = s_iScreenshotH;
    LeaveCriticalSection(LogLock());
    return n;
}

static volatile LONG s_lVSync = -1, s_lVSyncSerial;

void SetVSync(int aiVSync)
{
    if (InterlockedExchange(&s_lVSync, aiVSync) != aiVSync)
        InterlockedIncrement(&s_lVSyncSerial);
}

int GetVSync(uint32_t* apuiSerial)
{
    if (apuiSerial)
        *apuiSerial = (uint32_t)s_lVSyncSerial;
    return (int)s_lVSync;
}

static volatile LONG s_lAnisotropy, s_lBackBufferFormat;

void SetBackBufferFormat(DWORD auiFormat)
{
    InterlockedExchange(&s_lBackBufferFormat, (LONG)auiFormat);
}

DWORD GetBackBufferFormat()
{
    return (DWORD)s_lBackBufferFormat;
}

void SetAnisotropy(int aiSamples)
{
    InterlockedExchange(&s_lAnisotropy, aiSamples);
}

int GetAnisotropy()
{
    return (int)s_lAnisotropy;
}

}  // namespace rhi
