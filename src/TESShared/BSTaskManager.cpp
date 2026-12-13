// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSTaskManager.cpp).
#include "TESShared/BSTaskManager.h"
#ifdef VIBLIVION
#include <mutex>
#include <vector>
#include <algorithm>
#include <stdio.h>

// Live task threads, so StopAll reaches them (the port's SuspendThread cannot stop one).
static std::mutex s_kTaskThreadsLock;
static std::vector<BSTaskThread*> s_kTaskThreads;
#endif

// Thread entry point of every BSTaskThread.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00430DE0 XB1.2.1 0x82148480 PC1.2 0x00430B20 PC1.1 - PC1.0 - XB1.0 ?.
static DWORD WINAPI BSTaskThreadProc(LPVOID apTaskThread)
{
    ((BSTaskThread*)apTaskThread)->ThreadUpdate();
    return 0;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00430E00 XB1.2.1 0x821484B0 PC1.2 0x00430B40 PC1.1 - PC1.0 - XB1.0 ?.
BSTaskThread::BSTaskThread(UInt32 aiProcessor, const char* apThreadName)
    : Semaphore(0), PauseSemaphore(1)
{
    hThreadHandle = CreateThread(0, 0, BSTaskThreadProc, this, CREATE_SUSPENDED, &iThreadID);
#ifdef VIBLIVION
    bStopRequested = false;
    std::lock_guard<std::mutex> kLock(s_kTaskThreadsLock);
    s_kTaskThreads.push_back(this);
#endif
}

// FUNCTION PC1.2.1 0x00430E70 XB1.2.1 INLINEE PC1.2 0x00430BB0 PC1.1 - PC1.0 - XB1.0 ?.
BSTaskThread::~BSTaskThread()
{
#ifdef VIBLIVION
    {
        std::lock_guard<std::mutex> kLock(s_kTaskThreadsLock);
        s_kTaskThreads.erase(std::remove(s_kTaskThreads.begin(), s_kTaskThreads.end(), this), s_kTaskThreads.end());
    }
#endif
    SuspendThread(hThreadHandle);
    CloseHandle(hThreadHandle);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00430DF0 XB1.2.1 0x82152018 PC1.2 0x00430B30 PC1.1 - PC1.0 - XB1.0 ?.
void BSTaskThread::StartThread()
{
    ResumeThread(hThreadHandle);
}

#ifdef VIBLIVION
void BSTaskThread::StopAll()
{
    std::vector<BSTaskThread*> kThreads;
    {
        std::lock_guard<std::mutex> kLock(s_kTaskThreadsLock);
        kThreads = s_kTaskThreads;
    }
    for (BSTaskThread* p : kThreads)
    {
        p->bStopRequested = true;
        p->SignalSemaphore();
        p->SignalPauseSemaphore();
        ResumeThread(p->hThreadHandle);   // one never started still has to run to its exit
    }
    for (BSTaskThread* p : kThreads)
        if (WaitForSingleObject(p->hThreadHandle, 3000) != WAIT_OBJECT_0)
            fprintf(stderr, "BSTaskThread %u did not stop (paused or in a task)\n", (unsigned)p->iThreadID);
}
#endif

// FUNCTION PC1.2.1 0x00430EA0 XB1.2.1 0x82148550 PC1.2 0x00430BE0 PC1.1 0x00423590 PC1.0 0x004291C0 XB1.0 ?.
// (emitted with the vtable by the constructor above)
