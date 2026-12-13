// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSTaskManager.h).
#ifndef GAMEBRYO_SUPPORT_BSTASKTHREAD_H
#define GAMEBRYO_SUPPORT_BSTASKTHREAD_H

#ifndef VIBLIVION
#define _WIN32_WINNT 0x0400
#endif
#include "Types.h"
#include "Port/Win32.h"

template <class T0> class BSTask;
// GLOBAL PC1.2.1 0x00B33A20 XB1.2.1 ? PC1.2 0x00B33A20 PC1.1 0x00AECFE4 PC1.0 0x00AD6F8C XB1.0 ?. Name src: OR PDB
extern volatile LONG iTotalBSTaskCount;

#ifndef BSTASK_TOTAL_COUNT
#define BSTASK_TOTAL_COUNT iTotalBSTaskCount
#endif

// Task states; values from BSTaskManager.
// Type location src: inferred.
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING     = 0,
    BS_TASK_STATE_QUEUED      = 1,
    BS_TASK_STATE_MOVING      = 2,
    BS_TASK_STATE_RUNNING     = 3,
    BS_TASK_STATE_FINISHED    = 4,
    BS_TASK_STATE_COMPLETED   = 5,
    BS_TASK_STATE_CANCELED    = 6,
    BS_TASK_STATE_FORCE_DWORD = 0x7FFFFFFF
};

// Type location src: FNV PDB.
// CLASS BSTask. Name src: EXE
template <>
class BSTask<__int64 >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSTask() : iRefCount(0), eState(BS_TASK_STATE_PENDING), Key(0)
    {
        InterlockedIncrement(&BSTASK_TOTAL_COUNT);
    }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~BSTask()
    {
        InterlockedDecrement(&BSTASK_TOTAL_COUNT);
    }
    virtual void Run() = 0;
    virtual void Finish() = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void Cancel(bool abFinished) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool GetDescription(char* apDescription) { return false; }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BS_TASK_STATE GetState() { return (BS_TASK_STATE)eState; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetTaskPending() { return eState == BS_TASK_STATE_PENDING; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetTaskFinished() { return eState == BS_TASK_STATE_COMPLETED; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetTaskCanceled() { return eState == BS_TASK_STATE_CANCELED; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTaskFinished() { eState = BS_TASK_STATE_COMPLETED; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTaskCanceled() { eState = BS_TASK_STATE_CANCELED; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    LONG GetRefCount() const { return iRefCount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SwitchState(BS_TASK_STATE aeFrom, BS_TASK_STATE aeTo)
    {
        return InterlockedCompareExchangeAcquire(&eState, aeTo, aeFrom) == aeFrom;
    }

    // Reference counting used by NiPointer<QueuedFile>.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncRefCount() { InterlockedIncrement(&iRefCount); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8214A100 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DecRefCount()
    {
        if (!InterlockedDecrement(&iRefCount))
            delete this;
    }

    volatile LONG iRefCount;        // 08. Name src: OR PDB
    LONG eState;                    // 0C BS_TASK_STATE. Name src: OR PDB
    __int64 Key;                    // 10. Name src: OR PDB

};

#include "Gamebryo2.0/CORELIBS/NiSystem/NiSemaphore.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#include "Port/Win32.h"

template <class T0> class BSTaskManager;
template <class T0> class BSTaskManagerThread;

// Type location src: OR PDB.
// CLASS BSTaskThread. Name src: EXE
class BSTaskThread
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00430E00 XB1.2.1 0x821484B0 PC1.2 0x00430B40 PC1.1 - PC1.0 - XB1.0 ?.
    BSTaskThread(UInt32 auiStackSize = 0, const char* apName = 0);
    // FUNCTION PC1.2.1 0x00430E70 XB1.2.1 INLINEE PC1.2 0x00430BB0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~BSTaskThread();

    virtual void ThreadUpdate() = 0;

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00430DF0 XB1.2.1 0x828C5838 PC1.2 0x00430B30 PC1.1 - PC1.0 - XB1.0 ?.
    void StartThread();

    // Wakes the thread, then blocks until the pause semaphore is signalled.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00431F50 XB1.2.1 ? PC1.2 0x00431C50 PC1.1 - PC1.0 - XB1.0 ?.
    void Pause();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Resume();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SignalPauseSemaphore();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void WaitSemaphore();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void WaitPauseSemaphore();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestPauseSemaphore();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SignalSemaphore();
#ifdef VIBLIVION
    // Ends every ThreadUpdate at its next wake and waits for the threads; TES teardown runs it before freeing owners.
    static void StopAll();
    volatile bool bStopRequested;
#endif

protected:
    HANDLE hThreadHandle;               // 04. Name src: OR PDB
    DWORD iThreadID;                    // 08. Name src: OR PDB
    NiSemaphore Semaphore;              // 0C. Name src: OR PDB
    NiSemaphore PauseSemaphore;         // 18. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetThreadID() { return iThreadID; }
};

// Type location src: OR PDB.
// CLASS BSTaskManager. Name src: EXE
template <class T>
class BSTaskManager : public LockFreeMap<T, NiPointer<BSTask<T > > >
{
public:
    // FUNCTION PC1.2.1 0x00434230 XB1.2.1 0x8214A1B0 PC1.2 0x00434130 PC1.1 - PC1.0 - XB1.0 ?.
    BSTaskManager(UInt32 auiMaxThreads, UInt32 auiNumTaskThreads, UInt32 auiNumBuckets);
    // Not virtual: IOManager adds the destructor slot.
    // FUNCTION PC1.2.1 0x004343C0 XB1.2.1 0x8214A2E0 PC1.2 0x004342C0 PC1.1 - PC1.0 - XB1.0 ?.
    ~BSTaskManager();

    virtual bool AddTask(BSTask<T >* apTask);
    virtual void RunTask(BSTask<T >* apTask);
    virtual void FinishTask(BSTask<T >* apTask);
    virtual void CancelAllTasks();
    virtual UInt32 GetThreadForTask(BSTask<T >* apTask);

    // Cancels a task: waits while it runs or finishes, then switches it to canceled.
    void CancelTask(BSTask<T >* apTask);
    // Removes the task's key from the map and drops its bucket count.
    bool RemoveTask(BSTask<T >* apTask);
    bool RequeueTask(BSTask<T >* apTask, T aKey);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x004322B0 XB1.2.1 0x8214A718 PC1.2 0x00431FB0 PC1.1 - PC1.0 - XB1.0 ?.
    bool Pause();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00432350 XB1.2.1 0x8214A830 PC1.2 0x00432050 PC1.1 - PC1.0 - XB1.0 ?.
    bool Resume();

    // Name src: OR PDB
    DWORD GetThreadID(UInt32 auiThread) const;
    LONG GetBucketCount(UInt32 auiBucket) const;
    UInt32 GetCumulativeBucketCount(UInt32 auiLastBucket);

    UInt32 GetQueuedCount(UInt32 aePriority);

    volatile LONG iNumThreadsPaused;    // 1C. Name src: OR PDB
    volatile LONG iPauseCount;          // 20. Name src: OR PDB
    UInt32 iNumTaskThreads;             // 24. Name src: OR PDB
    BSTaskManagerThread<T >** pThreads;   // 28. Name src: OR PDB
    volatile LONG* pBucketCounts;       // 2C. Name src: OR PDB
};

// Type location src: inferred.
// CLASS BSTaskManagerIterator. Name src: EXE
template <class T>
class BSTaskManagerIterator : public LockFreeMap<T, NiPointer<BSTask<T > > >::LockFreeMapIterator
{
public:
    virtual void DeleteKey(T aKey);
};

// Type location src: OR PDB.
// CLASS BSTaskManagerThread. Name src: EXE
template <class T>
class BSTaskManagerThread : public BSTaskThread
{
public:
    BSTaskManagerThread(BSTaskManager<T >* apOwner, UInt32 auiStackSize);

    virtual void ThreadUpdate();
    virtual ~BSTaskManagerThread();

    BSTaskManager<T >* pOwner;    // 24. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline DWORD BSTaskManager<T >::GetThreadID(UInt32 auiThread) const
{
    return pThreads[auiThread]->GetThreadID();
}

#include "TESShared/BSTaskManager.inl"

#include "TESShared/BSTaskManager.h"
#include "Types.h"

#endif
