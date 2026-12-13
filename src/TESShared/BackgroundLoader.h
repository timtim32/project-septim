// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BackgroundLoader.h).
#ifndef GAMEBRYO_BACKGROUNDLOADER_H
#define GAMEBRYO_BACKGROUNDLOADER_H

#include "TESShared/BSThread.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSemaphore.h"

class BackgroundLoader;

// Type location src: OR PDB.
// CLASS BackgroundLoaderThread. Name src: EXE
class BackgroundLoaderThread : public BSThread
{
public:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0042FA50 XB1.2.1 0x821467F0 PC1.2 0x0042F7B0 PC1.1 0x0042E1A0 PC1.0 0x0042E250 XB1.0 ?.
    BackgroundLoaderThread(BackgroundLoader* owner, UInt32 producerInitial,
        UInt32 producerMaximum, UInt32 consumerInitial, UInt32 consumerMaximum);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0042E220 PC1.0 0x0042E2D0 XB1.0 ?.
#ifdef VIBLIVION
    virtual ~BackgroundLoaderThread();
    // Ends every loader thread between loads and detaches it, so later loads run inline; TES teardown runs it.
    static void StopAll();
    bool Stop();   // ends the idle thread and waits for it; the destructor runs it too
    volatile bool bStopRequested;
#else
    virtual inline ~BackgroundLoaderThread() { m_pkBackgroundLoader = 0; }
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042FAD0 XB1.2.1 0x821466F8 PC1.2 0x0042F830 PC1.1 0x0042E260 PC1.0 0x0042E310 XB1.0 ?.
    virtual UInt32 __stdcall BSThreadProc(void* lpParameter);

    BackgroundLoader* m_pkBackgroundLoader;          // 1C. Name src: OR PDB
    NiSemaphore m_kLoadStartSema;    // 20 work queued. Name src: OR PDB
    NiSemaphore m_kLoadEndSema;    // 2C work finished. Name src: OR PDB
    NiSemaphore m_kPauseSema;      // 38 worker busy. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS BackgroundLoader. Name src: EXE
class BackgroundLoader
{
    friend class BackgroundLoaderThread;
    friend class PathBuilder;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum LoadStatus
    {
        IDLE = 0,
        LOADING = 1,
        CANCELLING = 2,
        PAUSED = 3,
    };
protected:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042FB60 XB1.2.1 0x829DB8C8 PC1.2 0x0042F8C0 PC1.1 0x0042E2F0 PC1.0 0x0042E3A0 XB1.0 ?.
    BackgroundLoader(bool threaded = false, UInt32 producerInitial = 0,
        UInt32 producerMaximum = 1, UInt32 consumerInitial = 0,
        UInt32 consumerMaximum = 1);
public:
    // FUNCTION PC1.2.1 0x0042FDA0 XB1.2.1 0x82146928 PC1.2 0x0042FB00 PC1.1 0x0042E600 PC1.0 0x0042E6D0 XB1.0 ?.
    virtual ~BackgroundLoader();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void BackgroundLoad();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void DoBackgroundLoadCleanup();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void DoBackgroundLoadFinish();

protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042FA10 XB1.2.1 0x82146BC0 PC1.2 0x0042F770 PC1.1 0x0042E4F0 PC1.0 0x0042E5C0 XB1.0 ?.
    void BackgroundLoadActivate(const char* apName, UInt32 aiThread);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void WaitEndSemaphore();
public:
    // Waits for the loader thread's completed work. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0042FBF0 XB1.2.1 ? PC1.2 0x0042F950 PC1.1 0x0042E3A0 PC1.0 0x0042E470 XB1.0 ?.
    void AcquireCompletedWork();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042FC20 XB1.2.1 0x82146998 PC1.2 0x0042F980 PC1.1 0x0042E3D0 PC1.0 0x0042E4A0 XB1.0 ?.
    BackgroundLoader::LoadStatus BackgroundLoadPoll(bool abAtomic);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042FC90 XB1.2.1 0x82146A38 PC1.2 0x0042F9F0 PC1.1 0x0042E440 PC1.0 0x0042E510 XB1.0 ?.
    void BackgroundLoadWait(bool abAtomic);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void BackgroundLoadCleanup();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042FD10 XB1.2.1 ? PC1.2 0x0042FA70 PC1.1 0x0042E4C0 PC1.0 0x0042E590 XB1.0 ?.
    void BackgroundLoadBegin();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0042E370 PC1.0 0x0042E440 XB1.0 ?.
    void EnterCriticalSection(char* apDescription);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0042E390 PC1.0 0x0042E460 XB1.0 ?.
    void LeaveCriticalSection();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SignalStartSemaphore();
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void BackgroundLoadCancel(bool abAtomic);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void BackgroundLoadFinish(bool abAtomic);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042E540 PC1.0 0x0042E610 XB1.0 ?.
    void SetPaused(bool abPause);
    // Id of the loader thread, 0 when it has none.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042E530 PC1.0 0x0042E600 XB1.0 ?.
    UInt32 GetThreadID();
    // Returns whether the loader is paused.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042E5C0 PC1.0 0x0042E690 XB1.0 ?.
    bool IsPaused();
    // Count of the loader thread's end semaphore, 0 when it has none.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042E5D0 PC1.0 0x0042E6A0 XB1.0 ?.
    UInt32 IsThreadIdle();
#endif

private:
    bool m_bActive;                     // 04. Name src: OR PDB
public:
    UInt8 m_aucPad05[3];                 // 05. Name src: inferred
private:
    BackgroundLoader::LoadStatus m_eStatus;                     // 08. Name src: OR PDB
    BackgroundLoaderThread* m_pkThread;   // 0C. Name src: OR PDB
};

#endif
