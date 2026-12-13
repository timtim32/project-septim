// libnx side of the Switch port (see SwitchPort.h): start-up checks, the SD card home, logging, thread placement and
// stacks, memory statistics, CPU boost and the dock state.
#ifdef __SWITCH__

#include "Port/Switch/SwitchPort.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>   // before malloc.h, whose calloc lacks stdlib's exception specification
#include <string.h>
#include <switch.h>
#include <zlib.h>
#include <sys/socket.h>
#include <poll.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <malloc.h>
#include <pthread.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <atomic>
#include <string>
#include <mutex>

extern "C" char* fake_heap_start;
extern "C" char* fake_heap_end;

namespace
{
    // The user's Oblivion folder: Data, Oblivion.ini, plugins.txt and Saves. Nothing of the game ships in the .nro.
    const char kHome[] = "sdmc:/switch/oblivion";

    int g_iNxlink = -1;
    std::atomic<unsigned long long> g_uiPeak{0};
    std::atomic<unsigned> g_uiNextCore{0};
    bool g_bDocked;
    bool g_bDockChanged;   // read and cleared by TakeDockChange on the main thread
    unsigned long long g_uiLastMemLog;
}

extern "C" void userAppInit(void)
{
    // Album (applet) mode leaves homebrew a few hundred MB; the game needs title takeover (~3.2 GB).
    AppletType eType = appletGetAppletType();
    if (eType != AppletType_Application && eType != AppletType_SystemApplication)
    {
        ErrorApplicationConfig kError;
        if (R_SUCCEEDED(errorApplicationCreate(&kError, "Oblivion needs the full memory of title mode.",
                "Started from the album, homebrew gets only a few hundred MB, too little for Oblivion.\n\n"
                "Start it through an installed game instead: hold R while launching any game, then pick "
                "Oblivion in the homebrew menu.")))
            errorApplicationShow(&kError);
        exit(1);
    }
    // HOME > Close ends appletMainLoop instead of killing the process, so the game can quit cleanly.
    appletLockExit();
    romfsInit();
    if (__nxlink_host.s_addr && R_SUCCEEDED(socketInitializeDefault()))
    {
        g_iNxlink = nxlinkStdio();
        if (g_iNxlink < 0)
            socketExit();
    }
    mkdir(kHome, 0777);
    chdir(kHome);
    if (g_iNxlink < 0)
    {
        // Unbuffered: a process that dies takes its stdio buffers with it.
        // open, not fopen: the link wraps fopen into the engine's path resolver, which static init has not set up yet.
        int fd = open("viblivion.log", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd >= 0)
        {
            dup2(fd, STDOUT_FILENO);
            dup2(fd, STDERR_FILENO);
            close(fd);
            setvbuf(stdout, 0, _IONBF, 0);
            setvbuf(stderr, 0, _IONBF, 0);
        }
    }
    // Shell folders fall back here if the ini asks for My Games (SHGetFolderPathA in FilesPosix.cpp).
    setenv("VIBLIVION_USER_DIR", "/switch/oblivion", 0);
    g_bDocked = port::nx::IsDocked();
    port::nx::HeapStats s = port::nx::GetHeapStats();
    fprintf(stderr, "Switch: %s, heap %llu MB, home %s\n", g_bDocked ? "docked" : "handheld", s.uiTotal >> 20, kHome);
}

// Sampling profiler (SWITCH_PROFILE=1): pauses the main thread each ms, lock-free; SwitchProfile.bin holds module offsets.
namespace
{
    const unsigned kProfSamples = 1u << 16, kProfDepth = 40;   // pc, lr, then frame-pointer return addresses
    unsigned long long* g_puiProf;   // kProfDepth per sample
    unsigned long long g_uiStackLo, g_uiStackHi;
    std::atomic<unsigned> g_uiProfCount{0};
    std::atomic<bool> g_bProfStop{false};
    std::atomic<bool> g_bProfGate{true};   // the harness "Profile 0|1" command limits sampling to a scene
    Handle g_hProfMain;
    Thread g_kProfThread;
    bool g_bProfOn;

    void ProfThreadMain(void*)
    {
        while (!g_bProfStop.load())
        {
            svcSleepThread(1000000);
            unsigned n = g_uiProfCount.load();
            if (n >= kProfSamples || !g_bProfGate.load())
                continue;
            if (R_FAILED(svcSetThreadActivity(g_hProfMain, ThreadActivity_Paused)))
                continue;
            ThreadContext k;
            if (R_SUCCEEDED(svcGetThreadContext3(&k, g_hProfMain)))
            {
                unsigned long long* p = g_puiProf + (size_t)n * kProfDepth;
                p[0] = k.pc.x;
                p[1] = k.lr;
                unsigned d = 2;
                unsigned long long fp = k.fp;
                while (d < kProfDepth && fp >= g_uiStackLo && fp + 16 <= g_uiStackHi && !(fp & 7))
                {
                    const unsigned long long* pFrame = (const unsigned long long*)fp;
                    unsigned long long uiNext = pFrame[0];
                    p[d++] = pFrame[1];
                    if (uiNext <= fp)
                        break;
                    fp = uiNext;
                }
                for (; d < kProfDepth; d++)
                    p[d] = 0;
                g_uiProfCount = n + 1;
            }
            svcSetThreadActivity(g_hProfMain, ThreadActivity_Runnable);
        }
    }
}

namespace port
{
namespace nx
{
    void ProfilerGate(bool abOn)
    {
        g_bProfGate = abOn;
        if (g_bProfOn)
            fprintf(stderr, "Switch: profiler %s at %u samples\n", abOn ? "sampling" : "paused", g_uiProfCount.load());
    }

    void ProfilerStart()
    {
        {
            MemoryInfo kText;
            u32 uiPage;
            svcQueryMemory(&kText, &uiPage, (u64)(void*)&ProfilerStart);
            fprintf(stderr, "Switch: code at %#llx (crash report addresses minus this, for addr2line)\n", (unsigned long long)kText.addr);
        }
        const char* p = getenv("SWITCH_PROFILE");
        if (!p || *p != '1' || g_bProfOn)
            return;
        g_puiProf = (unsigned long long*)malloc((size_t)kProfSamples * kProfDepth * sizeof(unsigned long long));
        g_hProfMain = threadGetCurHandle();
        MemoryInfo kStack;
        u32 uiPage;
        int iLocal;
        svcQueryMemory(&kStack, &uiPage, (u64)&iLocal);   // the main thread's stack bounds the frame walk
        g_uiStackLo = kStack.addr;
        g_uiStackHi = kStack.addr + kStack.size;
        if (!g_puiProf
            || R_FAILED(threadCreate(&g_kProfThread, ProfThreadMain, 0, 0, 0x10000, 0x2B, 2))
            || R_FAILED(threadStart(&g_kProfThread)))
        {
            fprintf(stderr, "Switch: profiler failed to start\n");
            return;
        }
        g_bProfOn = true;
        fprintf(stderr, "Switch: sampling profiler on\n");
    }

    void ProfilerDump()
    {
        if (!g_bProfOn)
            return;
        unsigned n = g_uiProfCount.load();
        // the module base: start of the executable region holding this code (the ELF is linked at 0)
        MemoryInfo kMem;
        u32 uiPage;
        svcQueryMemory(&kMem, &uiPage, (u64)(void*)&ProfilerDump);
        // open, not fopen: the link wraps fopen into the engine's path resolver, which may be torn down by now
        int fd = open("sdmc:/switch/oblivion/SwitchProfile.bin", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0)
            return;
        unsigned long long auiHeader[3] = {n, kProfDepth, kMem.addr};   // samples, depth, base; then the samples raw
        write(fd, auiHeader, sizeof(auiHeader));
        write(fd, g_puiProf, (size_t)n * kProfDepth * sizeof(unsigned long long));
        close(fd);
        fprintf(stderr, "Switch: profile written, %u samples\n", n);
    }

    // Stops the sampler and writes the profile; once. The game quits through TerminateProcess, which skips atexit.
    void ProfilerFinish()
    {
        if (!g_bProfOn)
            return;
        g_bProfStop = true;
        threadWaitForExit(&g_kProfThread);
        threadClose(&g_kProfThread);
        ProfilerDump();
        g_bProfOn = false;
    }
}
}

namespace port
{
namespace nx
{
    // GPU clock (Switch:iHandheldGpuMHz handheld, SWITCH_GPU_MHZ any mode): re-applied each second, restored at exit.
    u32 g_uiGpuHzBefore, g_uiGpuHzWanted;
    bool g_bGpuHandheldOnly, g_bClkrst;
    bool g_bCpuBoost;   // SetCpuBoost
    u32 g_uiCpuHzBefore, g_uiCpuHzWanted;   // SetCpuClock or SWITCH_CPU_MHZ, re-applied with the GPU's

    void SetCpuClock(unsigned auiMHz)
    {
        g_uiCpuHzWanted = auiMHz * 1000000u;
        fprintf(stderr, "Switch: CPU clock %u MHz\n", auiMHz);
        GpuClockOverride();
    }

    void SetGpuClock(unsigned auiMHz, bool abHandheldOnly)
    {
        g_uiGpuHzWanted = auiMHz * 1000000u;
        g_bGpuHandheldOnly = abHandheldOnly;
        fprintf(stderr, "Switch: GPU clock %u MHz%s\n", auiMHz, abHandheldOnly ? " in handheld" : "");
        GpuClockOverride();
    }

    void GpuClockOverride()
    {
        if (!g_uiCpuHzWanted)
            if (const char* p = getenv("SWITCH_CPU_MHZ"))
                g_uiCpuHzWanted = (u32)atoi(p) * 1000000u;
        if (!g_uiGpuHzWanted)
        {
            const char* p = getenv("SWITCH_GPU_MHZ");
            if (p && atoi(p))
                g_uiGpuHzWanted = (u32)atoi(p) * 1000000u;
        }
        if (!g_uiGpuHzWanted && !g_uiCpuHzWanted)
            return;
        if (!g_bClkrst)
        {
            if (!hosversionAtLeast(8, 0, 0) || R_FAILED(clkrstInitialize()))
                return;
            g_bClkrst = true;
        }
        if (g_bCpuBoost)
            return;   // the loading boost pairs its CPU clock with a low GPU clock, within the power budget
        ClkrstSession k;
        if (g_uiCpuHzWanted && R_SUCCEEDED(clkrstOpenSession(&k, PcvModuleId_CpuBus, 3)))
        {
            u32 uiCpu = 0;
            clkrstGetClockRate(&k, &uiCpu);
            if (!g_uiCpuHzBefore)
                g_uiCpuHzBefore = uiCpu;
            if (uiCpu != g_uiCpuHzWanted)
                clkrstSetClockRate(&k, g_uiCpuHzWanted);
            clkrstCloseSession(&k);
        }
        if (!g_uiGpuHzWanted || (g_bGpuHandheldOnly && IsDocked()))
            return;   // docked: the system's own GPU clock
        if (R_FAILED(clkrstOpenSession(&k, PcvModuleId_GPU, 3)))
            return;
        u32 uiNow = 0;
        clkrstGetClockRate(&k, &uiNow);
        if (!g_uiGpuHzBefore)
            g_uiGpuHzBefore = uiNow;
        if (uiNow != g_uiGpuHzWanted)
            clkrstSetClockRate(&k, g_uiGpuHzWanted);
        clkrstCloseSession(&k);
    }

    // Memory clock for testing: SWITCH_EMC_MHZ, from SWITCH_EMC_AFTER seconds into the run (an A/B in one run).
    u32 g_uiEmcHzBefore, g_uiEmcHzWanted;
    unsigned long long g_uiEmcAfterNs;

    void EmcClockOverride()
    {
        if (!g_uiEmcHzWanted)
        {
            const char* p = getenv("SWITCH_EMC_MHZ");
            if (!p || !atoi(p))
                return;
            g_uiEmcHzWanted = (u32)atoi(p) * 1000000u;
            const char* pAfter = getenv("SWITCH_EMC_AFTER");
            g_uiEmcAfterNs = armTicksToNs(armGetSystemTick()) + (pAfter ? (unsigned long long)atoi(pAfter) : 0) * 1000000000ull;
            fprintf(stderr, "Switch: memory clock %u MHz after %s s\n", g_uiEmcHzWanted / 1000000, pAfter ? pAfter : "0");
        }
        unsigned long long uiNowNs = armTicksToNs(armGetSystemTick());
        if (uiNowNs < g_uiEmcAfterNs || g_bCpuBoost)
            return;
        // SWITCH_EMC_TOGGLE=n: alternate with the original clock every n seconds, so drift in the scene lands on both.
        static const char* s_pToggle = getenv("SWITCH_EMC_TOGGLE");
        u32 uiWant = g_uiEmcHzWanted;
        if (s_pToggle && atoi(s_pToggle) > 0 && g_uiEmcHzBefore
            && ((uiNowNs - g_uiEmcAfterNs) / 1000000000ull / (unsigned long long)atoi(s_pToggle)) % 2)
            uiWant = g_uiEmcHzBefore;
        if (!g_bClkrst)
        {
            if (!hosversionAtLeast(8, 0, 0) || R_FAILED(clkrstInitialize()))
                return;
            g_bClkrst = true;
        }
        ClkrstSession k;
        if (R_FAILED(clkrstOpenSession(&k, PcvModuleId_EMC, 3)))
            return;
        u32 uiNow = 0;
        clkrstGetClockRate(&k, &uiNow);
        if (!g_uiEmcHzBefore)
            g_uiEmcHzBefore = uiNow;
        if (uiNow != uiWant)
        {
            fprintf(stderr, "stats: memory clock %u -> %u MHz\n", uiNow / 1000000, uiWant / 1000000);
            clkrstSetClockRate(&k, uiWant);
        }
        clkrstCloseSession(&k);
    }

    void GpuClockRestore()
    {
        if (g_uiCpuHzBefore && g_bClkrst)
        {
            ClkrstSession k;
            if (R_SUCCEEDED(clkrstOpenSession(&k, PcvModuleId_CpuBus, 3)))
            {
                clkrstSetClockRate(&k, g_uiCpuHzBefore);
                clkrstCloseSession(&k);
            }
            g_uiCpuHzBefore = g_uiCpuHzWanted = 0;
        }
        if (g_uiEmcHzBefore && g_bClkrst)
        {
            ClkrstSession k;
            if (R_SUCCEEDED(clkrstOpenSession(&k, PcvModuleId_EMC, 3)))
            {
                clkrstSetClockRate(&k, g_uiEmcHzBefore);
                clkrstCloseSession(&k);
            }
            g_uiEmcHzBefore = g_uiEmcHzWanted = 0;
        }
        if (!g_uiGpuHzBefore || !g_bClkrst || (g_bGpuHandheldOnly && IsDocked()))
            return;
        ClkrstSession k;
        if (R_SUCCEEDED(clkrstOpenSession(&k, PcvModuleId_GPU, 3)))
        {
            clkrstSetClockRate(&k, g_uiGpuHzBefore);
            clkrstCloseSession(&k);
        }
        g_uiGpuHzBefore = g_uiGpuHzWanted = 0;
    }
}
}

extern "C" void userAppExit(void)
{
    port::nx::ProfilerFinish();
    port::nx::GpuClockRestore();
    port::nx::SetCpuBoost(false);
    port::nx::CloseClockServices();
    appletUnlockExit();
    romfsExit();
    if (g_iNxlink >= 0)
        socketExit();
}

// Every thread (the engine's, SDL's, OpenAL's, the driver's) gets a usable stack and a core of its own: libnx starts
// them on the main thread's core 0 otherwise, which leaves cores 1 and 2 idle.
extern "C" int __real_pthread_create(pthread_t*, const pthread_attr_t*, void* (*)(void*), void*);

namespace
{
    struct ThreadStart
    {
        void* (*pfnStart)(void*);
        void* pArg;
        int iCore;
    };

    void* ThreadTrampoline(void* p)
    {
        ThreadStart k = *(ThreadStart*)p;
        free(p);
        svcSetThreadCoreMask(CUR_THREAD_HANDLE, k.iCore, 0x7);
        return k.pfnStart(k.pArg);
    }
}

extern "C" int __wrap_pthread_create(pthread_t* pThread, const pthread_attr_t* pAttr, void* (*pfnStart)(void*),
                                     void* pArg)
{
    pthread_attr_t kAttr;
    if (pAttr)
        kAttr = *pAttr;
    else
        pthread_attr_init(&kAttr);
    size_t uiStack = 0;
    if (pthread_attr_getstacksize(&kAttr, &uiStack) || uiStack < (1u << 20))
        pthread_attr_setstacksize(&kAttr, 1u << 20);
    ThreadStart* p = (ThreadStart*)malloc(sizeof(ThreadStart));
    if (!p)
        return EAGAIN;
    p->pfnStart = pfnStart;
    p->pArg = pArg;
    p->iCore = 1 + (int)(g_uiNextCore++ % 2);
    int r = __real_pthread_create(pThread, &kAttr, ThreadTrampoline, p);
    if (r)
        free(p);
    return r;
}

namespace port
{
namespace nx
{
    HeapStats GetHeapStats()
    {
        // The heap's top (sbrk) as the used figure: mallinfo walks every free chunk, tens of ms once fragmented.
        HeapStats s;
        s.uiTotal = (unsigned long long)(fake_heap_end - fake_heap_start);
        s.uiUsed = (unsigned long long)((char*)sbrk(0) - fake_heap_start);
        unsigned long long uiPeak = g_uiPeak.load();
        while (s.uiUsed > uiPeak && !g_uiPeak.compare_exchange_weak(uiPeak, s.uiUsed))
            ;
        s.uiPeak = s.uiUsed > uiPeak ? s.uiUsed : uiPeak;
        return s;
    }

    void LogMemory(const char* apTag)
    {
        HeapStats s = GetHeapStats();
        fprintf(stderr, "%s: heap used %llu MB, peak %llu MB, total %llu MB\n", apTag, s.uiUsed >> 20, s.uiPeak >> 20,
                s.uiTotal >> 20);
    }

    unsigned long long CurrentThreadId()
    {
        u64 uiId = 0;
        svcGetThreadId(&uiId, CUR_THREAD_HANDLE);
        return uiId;
    }

    // The overlay's sessions stay open while it runs; CloseStatsServices ends them, since the loader keeps the process.
    bool s_bStatsInit, s_bClkInit, s_bClk, s_bTsInit, s_bTs, s_bPsm;
    ClkrstSession s_kCpu, s_kGpu, s_kEmc;
    bool s_abClkOpen[3];
    TsSession s_kTs;

    void CloseStatsServices()
    {
        ClkrstSession* akSession[3] = {&s_kCpu, &s_kGpu, &s_kEmc};
        for (int i = 0; i < 3; i++)
            if (s_abClkOpen[i])
                clkrstCloseSession(akSession[i]);
        if (s_bClkInit)
            clkrstExit();
        if (s_bTs)
            tsSessionClose(&s_kTs);
        if (s_bTsInit)
            tsExit();
        if (s_bPsm)
            psmExit();
        s_bStatsInit = s_bClkInit = s_bClk = s_bTsInit = s_bTs = s_bPsm = false;
        s_abClkOpen[0] = s_abClkOpen[1] = s_abClkOpen[2] = false;
    }

    void CloseClockServices()
    {
        CloseStatsServices();
        if (g_bClkrst)
            clkrstExit();
        g_bClkrst = false;
    }

    void StatsLine(char* apBuf, unsigned long auiSize)
    {
        if (!s_bStatsInit)
        {
            s_bStatsInit = true;
            s_bClkInit = hosversionAtLeast(8, 0, 0) && R_SUCCEEDED(clkrstInitialize());
            if (s_bClkInit)
            {
                s_abClkOpen[0] = R_SUCCEEDED(clkrstOpenSession(&s_kCpu, PcvModuleId_CpuBus, 3));
                s_abClkOpen[1] = R_SUCCEEDED(clkrstOpenSession(&s_kGpu, PcvModuleId_GPU, 3));
                s_abClkOpen[2] = R_SUCCEEDED(clkrstOpenSession(&s_kEmc, PcvModuleId_EMC, 3));
                s_bClk = s_abClkOpen[0] && s_abClkOpen[1] && s_abClkOpen[2];
            }
            s_bTsInit = hosversionAtLeast(10, 0, 0) && R_SUCCEEDED(tsInitialize());
            if (s_bTsInit)
                s_bTs = R_SUCCEEDED(tsOpenSession(&s_kTs, TsDeviceCode_LocationInternal));
            s_bPsm = R_SUCCEEDED(psmInitialize());
        }
        HeapStats h = GetHeapStats();
        int n = snprintf(apBuf, auiSize, "heap %llu/%llu MB", h.uiUsed >> 20, h.uiTotal >> 20);
        static u64 s_uiLastTick, s_uiLastBusy;
        u64 uiBusy = 0;
        svcGetInfo(&uiBusy, hosversionAtLeast(13, 0, 0) ? InfoType_ThreadTickCount : InfoType_ThreadTickCountDeprecated,
            CUR_THREAD_HANDLE, (u64)-1);
        u64 uiTick = armGetSystemTick();
        if (s_uiLastTick && uiTick > s_uiLastTick && n > 0 && (unsigned long)n < auiSize)
            n += snprintf(apBuf + n, auiSize - n, "  main thread %llu%%",
                (unsigned long long)((uiBusy - s_uiLastBusy) * 100 / (uiTick - s_uiLastTick)));
        s_uiLastTick = uiTick;
        s_uiLastBusy = uiBusy;
        u32 c = 0, g = 0, e = 0;
        if (s_bClk && R_SUCCEEDED(clkrstGetClockRate(&s_kCpu, &c)) && R_SUCCEEDED(clkrstGetClockRate(&s_kGpu, &g))
            && R_SUCCEEDED(clkrstGetClockRate(&s_kEmc, &e)) && n > 0 && (unsigned long)n < auiSize)
            n += snprintf(apBuf + n, auiSize - n, "  cpu %u gpu %u mem %u MHz", c / 1000000, g / 1000000, e / 1000000);
        float t = 0;
        if (s_bTs && R_SUCCEEDED(tsSessionGetTemperature(&s_kTs, &t)) && n > 0 && (unsigned long)n < auiSize)
            n += snprintf(apBuf + n, auiSize - n, "  soc %.0fC", t);
        u32 p = 0;
        if (s_bPsm && R_SUCCEEDED(psmGetBatteryChargePercentage(&p)) && n > 0 && (unsigned long)n < auiSize)
            snprintf(apBuf + n, auiSize - n, "  battery %u%%", p);
    }

    bool IsDocked() { return appletGetOperationMode() == AppletOperationMode_Console; }

    bool TakeDockChange(bool& abDocked)
    {
        abDocked = g_bDocked;
        if (!g_bDockChanged || DockForced())
            return false;
        g_bDockChanged = false;
        return true;
    }

    void SetCpuBoost(bool abOn)
    {
        g_bCpuBoost = abOn;
        appletSetCpuBoostMode(abOn ? ApmCpuBoostMode_FastLoad : ApmCpuBoostMode_Normal);
    }

    void* DefaultWindow() { return nwindowGetDefault(); }

    bool IsInFocus() { return appletGetFocusState() == AppletFocusState_InFocus; }

    void ClaimDefaultWindow()
    {
        NWindow* nw = nwindowGetDefault();
        fprintf(stderr, "Switch: NWindow %ux%u, slots 0x%llx, connected %d\n", nw->width, nw->height,
            (unsigned long long)nw->slots_configured, nw->is_connected);
        if (nw->slots_configured)
        {
            Result rc = nwindowReleaseBuffers(nw);
            fprintf(stderr, "Switch: released NWindow buffers: 0x%x\n", rc);
        }
    }

    void ShowError(const char* apTitle, const char* apText)
    {
        ErrorApplicationConfig kError;
        if (R_SUCCEEDED(errorApplicationCreate(&kError, apTitle, apText)))
            errorApplicationShow(&kError);
    }

    void Tick()
    {
        unsigned long long uiNow = armTicksToNs(armGetSystemTick()) / 1000000000ull;
        static unsigned long long s_uiLastDump;
        if (g_bProfOn && uiNow >= s_uiLastDump + 30)   // a run killed before its exit still leaves a profile
        {
            if (s_uiLastDump)
                ProfilerDump();
            s_uiLastDump = uiNow;
        }
        static unsigned long long s_uiLastClock;
        if ((g_uiGpuHzWanted || g_uiCpuHzWanted || getenv("SWITCH_EMC_MHZ")) && uiNow != s_uiLastClock)
        {
            s_uiLastClock = uiNow;
            GpuClockOverride();
            EmcClockOverride();
        }
        if (uiNow >= g_uiLastMemLog + 30)
        {
            g_uiLastMemLog = uiNow;
            LogMemory("Switch");
        }
        bool bDocked = IsDocked();
        if (bDocked != g_bDocked)
        {
            // The game swaps the graphics profile (TakeDockChange); until then the compositor scales the image.
            g_bDocked = bDocked;
            g_bDockChanged = true;
            fprintf(stderr, "Switch: now %s\n", bDocked ? "docked" : "handheld");
        }
    }
}
}

#endif
