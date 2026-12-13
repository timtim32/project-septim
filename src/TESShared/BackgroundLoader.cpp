// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BackgroundLoader.cpp).
#include "BSShared/BSAssert.h"
#include <intrin.h>
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/BackgroundLoader.h"
#ifdef VIBLIVION
#include <algorithm>
#include <mutex>
#include <stdio.h>
#include <vector>

// Live loader threads, so StopAll reaches them (their loop never returns otherwise).
static std::mutex s_kLoaderThreadsLock;
static std::vector<BackgroundLoaderThread*> s_kLoaderThreads;
#endif

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0042FA50 XB1.2.1 0x821467F0 PC1.2 0x0042F7B0 PC1.1 0x0042E1A0 PC1.0 0x0042E250 XB1.0 ?.
BackgroundLoaderThread::BackgroundLoaderThread(BackgroundLoader* apkLoader,
    UInt32 uiCount0, UInt32 uiMaxCount0, UInt32 uiCount1,
    UInt32 uiMaxCount1)
    : m_pkBackgroundLoader(apkLoader),
      m_kLoadStartSema(uiCount0, uiMaxCount0),
      m_kLoadEndSema(uiCount1, uiMaxCount1),
      m_kPauseSema(1, 1)
{
#ifdef VIBLIVION
    bStopRequested = false;
    std::lock_guard<std::mutex> kLock(s_kLoaderThreadsLock);
    s_kLoaderThreads.push_back(this);
#endif
}

#ifdef VIBLIVION
BackgroundLoaderThread::~BackgroundLoaderThread()
{
    {
        std::lock_guard<std::mutex> kLock(s_kLoaderThreadsLock);
        s_kLoaderThreads.erase(std::remove(s_kLoaderThreads.begin(), s_kLoaderThreads.end(), this), s_kLoaderThreads.end());
    }
    Stop();   // the owner has finished its load; the thread must not outlive its semaphores
    m_pkBackgroundLoader = 0;
}

bool BackgroundLoaderThread::Stop()
{
    if (!m_ThreadHandle)
        return true;
    if (!bStopRequested)
    {
        bStopRequested = true;
        m_kLoadStartSema.Signal();
    }
    if (WaitForSingleObject(m_ThreadHandle, 3000) == WAIT_OBJECT_0)
        return true;
    fprintf(stderr, "BackgroundLoaderThread %u did not stop\n", (unsigned)m_ThreadID);
    return false;
}

void BackgroundLoaderThread::StopAll()
{
    std::vector<BackgroundLoaderThread*> kThreads;
    {
        std::lock_guard<std::mutex> kLock(s_kLoaderThreadsLock);
        kThreads = s_kLoaderThreads;
    }
    for (BackgroundLoaderThread* p : kThreads)
    {
        BackgroundLoader* pLoader = p->m_pkBackgroundLoader;
        if (!p->m_ThreadHandle || !pLoader)
            continue;
        pLoader->BackgroundLoadCancel(true);
        pLoader->BackgroundLoadFinish(true);   // waits out a load in progress
        if (!p->Stop())
            continue;
        pLoader->m_pkThread = 0;
        delete p;
    }
}
#endif

// FUNCTION PC1.2.1 0x0042FD50 XB1.2.1 0x82146670 PC1.2 0x0042FAB0 PC1.1 0x0042E5E0 PC1.0 0x0042E6B0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042FAD0 XB1.2.1 0x821466F8 PC1.2 0x0042F830 PC1.1 0x0042E260 PC1.0 0x0042E310 XB1.0 ?.
UInt32 __stdcall BackgroundLoaderThread::BSThreadProc(void* lpParameter)
{
    BackgroundLoaderThread* self = this;
    for (;;)
    {
        self->m_kLoadStartSema.Wait();
#ifdef VIBLIVION
        if (self->bStopRequested)
            return 0;
#endif
        self->m_kPauseSema.Wait();
        self->m_pkBackgroundLoader->BackgroundLoad();
        self->m_kPauseSema.Signal();
        self->m_kLoadEndSema.Signal();
    }
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042FB60 XB1.2.1 0x829DB8C8 PC1.2 0x0042F8C0 PC1.1 0x0042E2F0 PC1.0 0x0042E3A0 XB1.0 ?.
BackgroundLoader::BackgroundLoader(bool abCreateThread, UInt32 uiCount0,
    UInt32 uiMaxCount0, UInt32 uiCount1, UInt32 uiMaxCount1)
    : m_bActive(false), m_eStatus(IDLE), m_pkThread(0)
{
    if (abCreateThread)
    {
        m_pkThread = new BackgroundLoaderThread(this, uiCount0,
            uiMaxCount0, uiCount1, uiMaxCount1);
        BS_ASSERT_LINE(m_pkThread, "C:\\Projects\\tes4\\TES Shared\\BackgroundLoader.cpp", 72);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void BackgroundLoader::BackgroundLoad() {}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void BackgroundLoader::DoBackgroundLoadCleanup() {}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void BackgroundLoader::DoBackgroundLoadFinish() {}

// FUNCTION PC1.2.1 0x0042FDA0 XB1.2.1 0x82146928 PC1.2 0x0042FB00 PC1.1 0x0042E600 PC1.0 0x0042E6D0 XB1.0 ?.
BackgroundLoader::~BackgroundLoader()
{
    BackgroundLoadCancel(true);
    BackgroundLoadFinish(true);
    if (m_pkThread)
    {
        delete this->m_pkThread;
        m_pkThread = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042FC20 XB1.2.1 0x82146998 PC1.2 0x0042F980 PC1.1 0x0042E3D0 PC1.0 0x0042E4A0 XB1.0 ?.
BackgroundLoader::LoadStatus BackgroundLoader::BackgroundLoadPoll(bool abAtomic)
{
    if (!this)
        return BackgroundLoader::IDLE;
    if (m_pkThread)
    {
        if (abAtomic)
            this->m_pkThread->pCriticalSection->Enter("na");
        if (m_eStatus == BackgroundLoader::LOADING || m_eStatus == BackgroundLoader::CANCELLING)
        {
            NiSemaphore* semaphore = &m_pkThread->m_kLoadEndSema;
            SInt32 ipoll = semaphore->GetCount();
            if (ipoll > 0)
            {
                AcquireCompletedWork();
                DoBackgroundLoadCleanup();
                this->m_eStatus = BackgroundLoader::IDLE;
            }
        }
        if (abAtomic)
            m_pkThread->pCriticalSection->Leave();
    }
    return (BackgroundLoader::LoadStatus)m_eStatus;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042FC90 XB1.2.1 0x82146A38 PC1.2 0x0042F9F0 PC1.1 0x0042E440 PC1.0 0x0042E510 XB1.0 ?.
void BackgroundLoader::BackgroundLoadWait(bool abAtomic)
{
    if (!this || !m_pkThread)
        return;
    if (abAtomic)
        this->m_pkThread->pCriticalSection->Enter("na");
    if (m_eStatus == BackgroundLoader::LOADING || m_eStatus == BackgroundLoader::CANCELLING)
    {
        WaitEndSemaphore();
        BackgroundLoadCleanup();
    }
    if (abAtomic)
        m_pkThread->pCriticalSection->Leave();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0042E370 PC1.0 0x0042E440 XB1.0 ?.
inline void BackgroundLoader::EnterCriticalSection(char* apDescription)
{
    if (m_pkThread)
        this->m_pkThread->pCriticalSection->Enter(apDescription);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0042E390 PC1.0 0x0042E460 XB1.0 ?.
inline void BackgroundLoader::LeaveCriticalSection()
{
    if (m_pkThread)
        this->m_pkThread->pCriticalSection->Leave();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BackgroundLoader::SignalStartSemaphore()
{
    if (m_pkThread)
        this->m_pkThread->m_kLoadStartSema.Signal();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82146B58 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BackgroundLoader::BackgroundLoadCancel(bool abAtomic)
{
    if (abAtomic)
        EnterCriticalSection("na");
    if (m_eStatus == BackgroundLoader::LOADING)
        this->m_eStatus = BackgroundLoader::CANCELLING;
    if (abAtomic)
        LeaveCriticalSection();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82146AB0 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BackgroundLoader::BackgroundLoadFinish(bool abAtomic)
{
    if (!m_pkThread)
        return;
    if (abAtomic)
        this->m_pkThread->pCriticalSection->Enter("na");
    if (m_eStatus == BackgroundLoader::LOADING || m_eStatus == BackgroundLoader::CANCELLING)
    {
        WaitEndSemaphore();
        BackgroundLoadCleanup();
        DoBackgroundLoadFinish();
    }
    if (abAtomic)
        m_pkThread->pCriticalSection->Leave();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042FD10 XB1.2.1 ? PC1.2 0x0042FA70 PC1.1 0x0042E4C0 PC1.0 0x0042E590 XB1.0 ?.
void BackgroundLoader::BackgroundLoadBegin()
{
    if (!m_eStatus)
        this->m_eStatus = BackgroundLoader::LOADING;
    SignalStartSemaphore();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0042FA10 XB1.2.1 0x82146BC0 PC1.2 0x0042F770 PC1.1 0x0042E4F0 PC1.0 0x0042E5C0 XB1.0 ?.
void BackgroundLoader::BackgroundLoadActivate(const char* apName, UInt32 aiThread)
{
    if (!m_bActive && m_pkThread)
    {
        this->m_bActive = true;
        this->m_pkThread->BSInitializeThread();
        m_pkThread->SetThreadPriority(aiThread);
        m_pkThread->SetName(apName);
        m_pkThread->BSResumeThread();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BackgroundLoader::WaitEndSemaphore()
{
    if (m_pkThread)
        this->m_pkThread->m_kLoadEndSema.Wait();
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0042FBF0 XB1.2.1 ? PC1.2 0x0042F950 PC1.1 0x0042E3A0 PC1.0 0x0042E470 XB1.0 ?.
void BackgroundLoader::AcquireCompletedWork()
{
    WaitEndSemaphore();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BackgroundLoader::BackgroundLoadCleanup()
{
    DoBackgroundLoadCleanup();
    m_eStatus = BackgroundLoader::IDLE;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: inferred
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004043F0 PC1.0 0x00404350 XB1.0 ?.
LONG NiSemaphore::WaitDecrement(DWORD auiTimeout)
{
    if (WaitForSingleObject(m_hSemaphore, auiTimeout) == WAIT_TIMEOUT)
        return 1;
    return InterlockedDecrement(&m_iCount);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042E530 PC1.0 0x0042E600 XB1.0 ?.
UInt32 BackgroundLoader::GetThreadID()
{
    return m_pkThread ? m_pkThread->GetThreadID() : 0;
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042E540 PC1.0 0x0042E610 XB1.0 ?.
void BackgroundLoader::SetPaused(bool abPause)
{
    if (!m_pkThread)
        return;
    if (abPause)
    {
        m_pkThread->pCriticalSection->Enter("na");
        if (m_eStatus == BackgroundLoader::LOADING)
        {
            m_eStatus = BackgroundLoader::PAUSED;
            m_pkThread->m_kPauseSema.WaitDecrement(INFINITE);
        }
    }
    else
    {
        m_pkThread->pCriticalSection->Enter("na");
        if (m_eStatus == BackgroundLoader::PAUSED)
        {
            m_eStatus = BackgroundLoader::LOADING;
            m_pkThread->m_kPauseSema.Signal();
        }
    }
    LeaveCriticalSection();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042E5C0 PC1.0 0x0042E690 XB1.0 ?.
bool BackgroundLoader::IsPaused()
{
    return m_eStatus == BackgroundLoader::PAUSED;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042E5D0 PC1.0 0x0042E6A0 XB1.0 ?.
UInt32 BackgroundLoader::IsThreadIdle()
{
    return m_pkThread ? m_pkThread->m_kLoadEndSema.GetCount() : 0;
}
#endif

// FUNCTION PC1.2.1 0x0042FE60 XB1.2.1 0x821468C8 PC1.2 0x0042FBC0 PC1.1 0x0042E6C0 PC1.0 0x0042E790 XB1.0 ?.

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0042E190 PC1.0 0x0042E240 XB1.0 ?.
