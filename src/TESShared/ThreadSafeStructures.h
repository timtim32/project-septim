// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ThreadSafeStructures.h).
#ifndef TESSHARED_THREADSAFESTRUCTURES_H
#define TESSHARED_THREADSAFESTRUCTURES_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Types.h"

// Itanium emits a vtable with its key function. These classes' key functions are folded (LinkFixes.cpp,
// elf_aliases.rsp), so as inline the vtable comes with every unit that needs it.
#if defined(__clang__) && !defined(_WIN32)
#define FOLDED_KEY inline
#else
#define FOLDED_KEY
#endif

// Type location src: OR PDB.
// CLASS InterfacedClass. Name src: OR PDB
class InterfacedClass
{
public:
    // The x86 vtable has no destructor slot; AllocateInterface is slot 0.
    virtual void* AllocateInterface(UInt32 auiThread) = 0;
};

// Per-thread interfaces of a lock-free container, found through a TLS slot.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool CompareAndSwapEx(volatile LONG* apDest, LONG aiExchange, LONG aiComparand)
{
    return InterlockedCompareExchange(apDest, aiExchange, aiComparand) == aiComparand;
}
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool CompareAndSwapPtrEx(void* volatile* appDest, void* apExchange, void* apComparand)
{
    return InterlockedCompareExchangePointer(appDest, apExchange, apComparand) == apComparand;
}

// Type location src: inferred.
// CLASS ThreadSpecificInterfaceManager. Name src: OR PDB
struct ThreadSpecificInterfaceManager
{
    // Type location src: FNV PDB.
    // CLASS ThreadSpecificInterfaceManager::ThreadSpecificInterface. Name src: OR PDB
    struct ThreadSpecificInterface
    {
        UInt32 uiThreadID;      // 00. Name src: inferred
        void* pInterface;       // 04. Name src: OR PDB

        // FUNCTION PC1.2.1 F0x00434920 XB1.2.1 ? PC1.2 F0x00568E90 PC1.1 F0x0055C6E0 PC1.0 F0x0055CD30 XB1.0 ?.
        ThreadSpecificInterface() : uiThreadID(0), pInterface(0) {}
    };

    // FUNCTION PC1.2.1 0x00435E70 XB1.2.1 ? PC1.2 0x00435C00 PC1.1 - PC1.0 - XB1.0 ?.
    ThreadSpecificInterfaceManager(UInt32 auiMaxThreads);
    // Name src: OR PDB. Deletes every thread interface after draining its parked nodes
    // FUNCTION PC1.2.1 0x004330A0 XB1.2.1 0x8214B6F8 PC1.2 0x0043AAC0 PC1.1 - PC1.0 - XB1.0 ?.
    ~ThreadSpecificInterfaceManager();
    // The destructor body for the ModelMap interfaces.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0055F0B0 XB1.2.1 0x82159300 PC1.2 0x0043A990 PC1.1 - PC1.0 - XB1.0 ?.
    void DestroyModelMapInterfaces();

    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00431D60 XB1.2.1 0x82156A80 PC1.2 0x004BDD40 PC1.1 - PC1.0 - XB1.0 ?.
    void* AddInterface(InterfacedClass* apOwner);

    UInt32 uiMaxThreads;        // 00. Name src: inferred
    DWORD dwTlsIndex;         // 04. Name src: inferred
    ThreadSpecificInterface* pEntries; // 08. Name src: inferred
    volatile LONG iCount;       // 0C. Name src: inferred
};

class AnimIdle;
class Actor;
class AttachDistant3DTask;
class BSTreeNode;
class DistantLODLoaderTask;
class ExteriorCellLoaderTask;
class IOTask;
class LipTask;
class Model;
class TESObjectREFR;
template <class T0> class BSTask;
class KFModel;
template <class T0, class T1> class LockFreeMap;
template <class T0> class LockFreeCaseInsensitiveStringMap;
template <class T0> class LockFreeQueue;
template <class T0> class LockFreeStringMap;
class QueuedReference;
class QueuedAnimIdle;
class QueuedHelmet;

// Type location src: OR PDB.
// CLASS LockFreeMap. Name src: EXE
template <>
class LockFreeMap<__int64, NiPointer<BSTask<__int64 > > > : public InterfacedClass
{
public:
    // Node pointer whose low bit marks the node as deleted. Name src: OR PDB
    // Type location src: inferred.
    template <class T> struct MarkedPointer
    {
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer() {}
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer(T* apPointer) : pPointer(apPointer) {}
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pPointer & 1) != 0; }
        // The pointer is read and rewritten in memory: other threads see the cell.
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetMark(bool abMark)
        {
            volatile uintptr_t* puiCell = (volatile uintptr_t*)&pPointer;
            uintptr_t uiValue = abMark ? (*puiCell | 1) : (*puiCell & ~1);
            *puiCell = uiValue;
        }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* GetPointer() const { return (T*)((uintptr_t)pPointer & ~1); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* operator->() const { return GetPointer(); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        operator intptr_t() const { return (intptr_t)pPointer; }

        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void Clear() { pPointer = 0; }

        T* volatile pPointer;  // Name src: OR PDB
    };
    class LockFreeMapIterator;

    // Head of a bucket list.
    // Type location src: inferred.
    struct Bucket
    {
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Bucket() : pHead(0) {}

        void* pHead;                    // 00. Name src: inferred
    };
    // Bucket chain node; the low bit of pNext marks the node as deleted.
    // Type location src: FNV PDB.
    struct HashListNode
    {
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pNext & 1) != 0; }
        HashListNode(__int64 aKey, const NiPointer<BSTask<__int64 > >& aspValue);

        __int64 Key;                                // 00. Name src: OR PDB
        NiPointer<BSTask<__int64 > > Data;       // 08 Links the node into the deleted list once unlinked. Name src: inferred
        MarkedPointer<HashListNode> pNext;          // 0C. Name src: OR PDB
#ifdef VIBLIVION
        // Link in the parking thread's deleted list. Retail stored it in Data, which other threads may still read.
        HashListNode* pDeletedNext;
#endif
    };

    // Per-thread state; the same layout as every other map's interface.
    // Type location src: OR PDB.
    struct LockFreeMapInterface
    {
        bool Find(UInt32 aiBucket, __int64 aKey);
        bool FindValue(UInt32 aiBucket, const NiPointer<BSTask<__int64 > >& arData);
        bool GetAt(UInt32 aiBucket, __int64 aKey, NiPointer<BSTask<__int64 > >& arData);
        bool SetAt(UInt32 aiBucket, __int64 aKey, const NiPointer<BSTask<__int64 > >& arData, bool abReplace);
        bool RemoveAt(UInt32 aiBucket, __int64 aKey);
        bool Remove(UInt32 aiBucket, const NiPointer<BSTask<__int64 > >& arData);
        bool GetFirst(UInt32 aiBucket, __int64& arKey, NiPointer<BSTask<__int64 > >& arData);
        bool GetNext(UInt32 aiBucket, __int64& arKey, NiPointer<BSTask<__int64 > >& arData);
        void DeleteNode(HashListNode* apNode);
        void ScanForDeletedNodes();
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void ClearReferencedNodes()
        {
            *pReferencedNodes[0] = 0;
            *pReferencedNodes[1] = 0;
            *pReferencedNodes[2] = 0;
        }

        LockFreeMap* pOwner;                      // 00. Name src: OR PDB
        HashListNode** pReferencedNodes[3];      // 04 Next, Cur, Prev. Name src: OR PDB
        MarkedPointer<HashListNode>* volatile pPrev;           // 10. Name src: OR PDB
        MarkedPointer<HashListNode> Current;       // 14. Name src: OR PDB
        MarkedPointer<HashListNode> Next;      // 18. Name src: OR PDB
        HashListNode* pDeleteHead;             // 1C. Name src: OR PDB
        UInt32 iDeleteCount;                  // 20. Name src: OR PDB
    };

    UInt32 GetMaxThreads();
    Bucket* GetBucket(UInt32 aiBucket) const;
    LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize);
    ~LockFreeMap();
    // Frees every node; abFinal skips recreating the interface manager.
    void RemoveAll(bool abCalledByDestructor);

    // Folded with LockFreeMap<char const *, Model *>::AllocateInterface.
    FOLDED_KEY virtual void* AllocateInterface(UInt32 auiThread);
    virtual bool GetAt(__int64 aKey, NiPointer<BSTask<__int64 > >& arData);
    virtual bool SetAt(__int64 aKey, NiPointer<BSTask<__int64 > > aValue, bool abReplace);
    virtual bool SetAt(UInt32 aiBucket, __int64 aKey, NiPointer<BSTask<__int64 > > aValue, bool abReplace);
    virtual bool RemoveAt(__int64 aKey);
    virtual bool Remove(NiPointer<BSTask<__int64 > > aValue);
    virtual bool Remove(UInt32 aiBucket, NiPointer<BSTask<__int64 > > aValue);
    virtual UInt32 GetBucketForKey(__int64 aKey);
    virtual void DeleteKey(__int64 aKey);
    virtual __int64 CopyKey(__int64 aKey);
    virtual bool IsKeyGreaterOrEqual(__int64 aKey1, __int64 aKey2);
    virtual bool IsKeyEqual(__int64 aKey1, __int64 aKey2);
    virtual void IncrementCount();
    virtual void DecrementCount();
    virtual UInt32 GetCount();

    // Interface of the calling thread, registered on first use. Name src: OR PDB
    LockFreeMapInterface* GetInterface();

    bool GetNext(LockFreeMapIterator& arIterator, __int64& arKey, NiPointer<BSTask<__int64 > >& arData, bool abSwitchBuckets);

    HashListNode** volatile pReferencedNodes;   // 04 Three hazard cells per thread. Name src: OR PDB
    UInt32 iNumBuckets;                         // 08. Name src: OR PDB
    MarkedPointer<HashListNode>* pBuckets;      // 0C. Name src: OR PDB
    UInt32 iDeleteBatchSize;                    // 10. Name src: OR PDB
    void* pInterfaceManager;                    // 14. Name src: OR PDB
    volatile LONG iCount;               // 18. Name src: OR PDB
};

// The iterator GetNext walks the map with. Only the layout is known.
// CLASS LockFreeMap<__int64,NiPointer<BSTask<__int64> > >::LockFreeMapIterator. Name src: OR PDB
class LockFreeMap<__int64, NiPointer<BSTask<__int64 > > >::LockFreeMapIterator
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetStartedBucket() { return (cFlags & 1) != 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStartedBucket(bool abSet) { if (abSet) cFlags |= 1; else cFlags &= ~1; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetFinished() { return (cFlags & 2) != 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFinished(bool abSet) { if (abSet) cFlags |= 2; else cFlags &= ~2; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8214A150 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBucket(UInt32 auiBucket)
    {
        DeleteKey(LastKey);
        LastKey = 0;
        iBucket = auiBucket;
        SetStartedBucket(false);
        SetFinished(false);
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    LockFreeMapIterator() : iBucket(0), LastKey(0), cFlags(0) {}
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~LockFreeMapIterator() {}

    // Releases the node the iterator points at.
    virtual void DeleteKey(__int64 aKey);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Reset() { SetBucket(0); }

    UInt32 iBucket;                    // 08
    __int64 LastKey;                        // 10
    UInt8 cFlags;                      // 18
};

// Type location src: OR PDB.
// CLASS LockFreeMap. Name src: EXE
template <>
class LockFreeMap<char const *, KFModel * > : public InterfacedClass
{
public:
    // Node pointer whose low bit marks the node as deleted. Name src: OR PDB
    // Type location src: inferred.
    template <class T> struct MarkedPointer
    {
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer() {}
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer(T* apPointer) : pPointer(apPointer) {}
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pPointer & 1) != 0; }
        // The pointer is read and rewritten in memory: other threads see the cell.
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetMark(bool abMark)
        {
            volatile uintptr_t* puiCell = (volatile uintptr_t*)&pPointer;
            uintptr_t uiValue = abMark ? (*puiCell | 1) : (*puiCell & ~1);
            *puiCell = uiValue;
        }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* GetPointer() const { return (T*)((uintptr_t)pPointer & ~1); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* operator->() const { return GetPointer(); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        operator intptr_t() const { return (intptr_t)pPointer; }

        T* pPointer;  // Name src: OR PDB
    };
    // Head of a bucket list.
    // Type location src: inferred.
    struct Bucket
    {
        // FUNCTION PC1.2.1 F0x004BDDB0 XB1.2.1 ? PC1.2 F0x0055E510 PC1.1 - PC1.0 - XB1.0 ?.
        Bucket() : pHead(0) {}

        void* pHead;                    // 00. Name src: inferred
    };

    UInt32 GetMaxThreads();
    Bucket* GetBucket(UInt32 aiBucket) const;
    LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize);
    // Type location src: OR PDB.
    class LockFreeMapIterator
    {
    public:
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        LockFreeMapIterator() { Reset(); }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void Reset() { iBucket = 0; LastKey = 0; cFlags = 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetStartedBucket() { return (cFlags & 1) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetStartedBucket(bool abSet) { if (abSet) cFlags |= 1; else cFlags &= ~1; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetFinished() { return (cFlags & 2) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetFinished(bool abSet) { if (abSet) cFlags |= 2; else cFlags &= ~2; }
        // Releases a key copy; string maps override it.
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual void DeleteKey(const char* apKey) {}
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ~LockFreeMapIterator() {}

        UInt32 iBucket;                // 04. Name src: OR PDB
        const char* LastKey;               // 08. Name src: OR PDB
        UInt8 cFlags;                  // 0C 1 = started bucket, 2 = done. Name src: OR PDB
    };

    FOLDED_KEY virtual void* AllocateInterface(UInt32 auiThread);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043C580 XB1.2.1 0x82159770 PC1.2 F0x0043C5B0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetAt(const char* aKey, KFModel*& arData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0055F4C0 XB1.2.1 0x822B7E00 PC1.2 F0x0043C600 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool SetAt(const char* aKey, KFModel* aValue, bool abReplace);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0055F380 XB1.2.1 0x822B7ED0 PC1.2 F0x0043ABD0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool SetAt(UInt32 auiThread, const char* aKey, KFModel* aValue, bool abReplace);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0055F510 XB1.2.1 0x82159538 PC1.2 F0x0043C570 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool RemoveAt(const char* aKey);
    // Slots 5-14.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0055E810 XB1.2.1 0x82158620 PC1.2 F0x00438C70 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool Remove(KFModel* aValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043ACA0 XB1.2.1 0x822B7E80 PC1.2 F0x0043AB90 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool Remove(UInt32 aiBucket, KFModel* aValue);
    virtual UInt32 GetBucketForKey(const char* aKey);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void DeleteKey(const char* aKey);
    virtual const char* CopyKey(const char* aKey);
    virtual bool IsKeyGreaterOrEqual(const char* aKey1, const char* aKey2);
    virtual bool IsKeyEqual(const char* aKey1, const char* aKey2);
    virtual void IncrementCount();
    virtual void DecrementCount();
    virtual UInt32 GetCount();

    ~LockFreeMap();
    // Frees the map's nodes. Name src: OR PDB
    void RemoveAll(bool abArg);

    void** volatile pReferencedNodes;  // Name src: OR PDB
    UInt32 iNumBuckets;  // Name src: OR PDB
    void* pBuckets;  // Name src: OR PDB
    UInt32 iDeleteBatchSize;  // Name src: OR PDB
    void* pInterfaceManager;  // Name src: OR PDB
    UInt32 iCount;  // Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS LockFreeMap. Name src: EXE
template <>
class LockFreeMap<unsigned int, NiPointer<ExteriorCellLoaderTask > > : public InterfacedClass
{
public:
    // Node pointer whose low bit marks the node as deleted. Name src: OR PDB
    // Type location src: inferred.
    template <class T> struct MarkedPointer
    {
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer() {}
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer(T* apPointer) : pPointer(apPointer) {}
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pPointer & 1) != 0; }
        // The pointer is read and rewritten in memory: other threads see the cell.
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetMark(bool abMark)
        {
            volatile uintptr_t* puiCell = (volatile uintptr_t*)&pPointer;
            uintptr_t uiValue = abMark ? (*puiCell | 1) : (*puiCell & ~1);
            *puiCell = uiValue;
        }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* GetPointer() const { return (T*)((uintptr_t)pPointer & ~1); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* operator->() const { return GetPointer(); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        operator intptr_t() const { return (intptr_t)pPointer; }

        T* pPointer;  // Name src: OR PDB
    };
    // Head of a bucket list.
    // Type location src: inferred.
    struct Bucket
    {
        // FUNCTION PC1.2.1 F0x004BDDB0 XB1.2.1 ? PC1.2 F0x0055E510 PC1.1 - PC1.0 - XB1.0 ?.
        Bucket() : pHead(0) {}

        void* pHead;                    // 00. Name src: inferred
    };
    // Bucket chain node; the low bit of pNext marks the node as deleted.
    // Type location src: FNV PDB.
    struct HashListNode
    {
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pNext & 1) != 0; }

        unsigned int Key;                               // 00. Name src: OR PDB
        NiPointer<ExteriorCellLoaderTask> Data;         // 04. Name src: OR PDB
        MarkedPointer<HashListNode> pNext;              // 08. Name src: OR PDB
    };

    // Per-thread state; the same layout as every other map's interface.
    // Type location src: OR PDB.
    struct LockFreeMapInterface
    {
        bool Find(UInt32 aiBucket, unsigned int aKey);
        bool GetFirst(UInt32 aiBucket, unsigned int& arKey, NiPointer<ExteriorCellLoaderTask>& arData);
        bool GetNext(UInt32 aiBucket, unsigned int& arKey, NiPointer<ExteriorCellLoaderTask>& arData);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void ClearReferencedNodes()
        {
            *pReferencedNodes[0] = 0;
            *pReferencedNodes[1] = 0;
            *pReferencedNodes[2] = 0;
        }

        LockFreeMap* pOwner;                                // 00. Name src: OR PDB
        HashListNode** pReferencedNodes[3];                 // 04 Next, Cur, Prev. Name src: OR PDB
        MarkedPointer<HashListNode>* volatile pPrev;        // 10. Name src: OR PDB
        MarkedPointer<HashListNode> Current;                // 14. Name src: OR PDB
        MarkedPointer<HashListNode> Next;                   // 18. Name src: OR PDB
        HashListNode* pDeleteHead;                          // 1C. Name src: OR PDB
        UInt32 iDeleteCount;                                // 20. Name src: OR PDB
    };
    // Interface of the calling thread, registered on first use. Name src: OR PDB
    LockFreeMapInterface* GetInterface();

    UInt32 GetMaxThreads();
    Bucket* GetBucket(UInt32 aiBucket) const;
    LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize);
    // The iterator GetNext walks the map with.
    // Type location src: OR PDB.
    class LockFreeMapIterator
    {
    public:
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetStartedBucket() { return (cFlags & 1) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetStartedBucket(bool abSet) { if (abSet) cFlags |= 1; else cFlags &= ~1; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetFinished() { return (cFlags & 2) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetFinished(bool abSet) { if (abSet) cFlags |= 2; else cFlags &= ~2; }
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        LockFreeMapIterator() : iBucket(0), LastKey(0), cFlags(0) {}
        // FUNCTION PC1.2.1 0x004BE030 XB1.2.1 ? PC1.2 0x004BDD30 PC1.1 - PC1.0 - XB1.0 ?.
        ~LockFreeMapIterator() {}

        // Releases the node the iterator points at.
        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 - PC1.0 - XB1.0 -.
        FOLDED_KEY virtual void DeleteKey(unsigned int aKey);

        UInt32 iBucket;                    // 04. Name src: OR PDB
        unsigned int LastKey;               // 08. Name src: OR PDB
        UInt8 cFlags;                  // 0C. Name src: OR PDB
    };

    // Returns the next entry of the map. Name src: inferred
    // Folded with the QueuedReference map's GetNext at 0x00642D90.
    bool GetNext(LockFreeMapIterator& arIterator, unsigned int& arKey, NiPointer<ExteriorCellLoaderTask>& arData, bool abFirst);
    ~LockFreeMap();
    // Name src: OR PDB
    void RemoveAll(bool abCalledByDestructor);

    FOLDED_KEY virtual void* AllocateInterface(UInt32 auiThread);
    // Slot 1 of the map interface.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043E3E0 XB1.2.1 0x821584C0 PC1.2 F0x0043E730 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool GetAt(unsigned int aKey, NiPointer<ExteriorCellLoaderTask>& arData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043E430 XB1.2.1 0x82158428 PC1.2 F0x0043E680 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool SetAt(unsigned int aKey, NiPointer<ExteriorCellLoaderTask> aValue, bool abReplace);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00643180 XB1.2.1 0x823E5150 PC1.2 F0x00642D90 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool SetAt(UInt32 aiBucket, unsigned int aKey, NiPointer<ExteriorCellLoaderTask> aValue, bool abReplace);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BDBD0 XB1.2.1 0x82159538 PC1.2 0x004BE710 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool RemoveAt(unsigned int aKey);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00438C20 XB1.2.1 0x82158160 PC1.2 F0x00432330 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool Remove(NiPointer<ExteriorCellLoaderTask> aValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043D630 XB1.2.1 0x82157EA0 PC1.2 F0x0043D790 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool Remove(UInt32 aiBucket, NiPointer<ExteriorCellLoaderTask> aValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00438C10 XB1.2.1 0x82158A68 PC1.2 F0x00438C60 PC1.1 - PC1.0 - XB1.0 -.
    virtual UInt32 GetBucketForKey(unsigned int aKey);
    virtual void DeleteKey(unsigned int aKey);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BD140 XB1.2.1 0x8214C200 PC1.2 F0x004BCE60 PC1.1 - PC1.0 - XB1.0 -.
    virtual unsigned int CopyKey(unsigned int aKey);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00642FF0 XB1.2.1 0x82158148 PC1.2 F0x00438AA0 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool IsKeyGreaterOrEqual(unsigned int aKey1, unsigned int aKey2);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00763E80 XB1.2.1 0x825E2850 PC1.2 F0x008F8640 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool IsKeyEqual(unsigned int aKey1, unsigned int aKey2);
    virtual void IncrementCount();
    virtual void DecrementCount();
    virtual UInt32 GetCount();

    void** volatile pReferencedNodes;             // 04. Name src: OR PDB
    UInt32 iNumBuckets;                 // 08. Name src: OR PDB
    MarkedPointer<HashListNode>* pBuckets;      // 0C. Name src: OR PDB
    UInt32 iDeleteBatchSize;            // 10. Name src: OR PDB
    void* pInterfaceManager;            // 14. Name src: OR PDB
    volatile LONG iCount;               // 18. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS LockFreeMap. Name src: EXE
template <>
class LockFreeMap<unsigned int, NiPointer<DistantLODLoaderTask > > : public InterfacedClass
{
public:
    // Node pointer whose low bit marks the node as deleted. Name src: OR PDB
    // Type location src: inferred.
    template <class T> struct MarkedPointer
    {
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer() {}
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer(T* apPointer) : pPointer(apPointer) {}
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pPointer & 1) != 0; }
        // The pointer is read and rewritten in memory: other threads see the cell.
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetMark(bool abMark)
        {
            volatile uintptr_t* puiCell = (volatile uintptr_t*)&pPointer;
            uintptr_t uiValue = abMark ? (*puiCell | 1) : (*puiCell & ~1);
            *puiCell = uiValue;
        }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* GetPointer() const { return (T*)((uintptr_t)pPointer & ~1); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* operator->() const { return GetPointer(); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        operator intptr_t() const { return (intptr_t)pPointer; }

        T* pPointer;  // Name src: OR PDB
    };
    // Head of a bucket list.
    // Type location src: inferred.
    struct Bucket
    {
        // FUNCTION PC1.2.1 0x004BDDB0 XB1.2.1 ? PC1.2 0x0055E510 PC1.1 F0x0084B5C0 PC1.0 F0x0084B4A0 XB1.0 ?.
        Bucket() : pHead(0) {}

        void* pHead;                    // 00. Name src: inferred
    };
    UInt32 GetMaxThreads();
    Bucket* GetBucket(UInt32 aiBucket) const;
    LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize);
    // The iterator GetNext walks the map with.
    // Type location src: OR PDB.
    class LockFreeMapIterator
    {
    public:
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetStartedBucket() { return (cFlags & 1) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetStartedBucket(bool abSet) { if (abSet) cFlags |= 1; else cFlags &= ~1; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetFinished() { return (cFlags & 2) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetFinished(bool abSet) { if (abSet) cFlags |= 2; else cFlags &= ~2; }
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        LockFreeMapIterator() : iBucket(0), LastKey(0), cFlags(0) {}
        // FUNCTION PC1.2.1 0x004BCD60 XB1.2.1 ? PC1.2 0x004BCA80 PC1.1 - PC1.0 - XB1.0 ?.
        ~LockFreeMapIterator() {}

        // Releases the node the iterator points at.
        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 - PC1.0 - XB1.0 -.
        virtual void DeleteKey(unsigned int aKey);

        UInt32 iBucket;                    // 04. Name src: OR PDB
        unsigned int LastKey;               // 08. Name src: OR PDB
        UInt8 cFlags;                  // 0C. Name src: OR PDB
    };

    // Returns the next entry of the map. Name src: inferred
    // Folded with the QueuedReference map's GetNext at 0x00642D90.
    bool GetNext(LockFreeMapIterator& arIterator, unsigned int& arKey, NiPointer<DistantLODLoaderTask>& arData, bool abFirst);
    ~LockFreeMap();
    // Name src: OR PDB
    void RemoveAll(bool abCalledByDestructor);

    // Bucket chain node; the low bit of pNext marks the node as deleted.
    // Type location src: FNV PDB.
    struct HashListNode
    {
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pNext & 1) != 0; }

        unsigned int Key;                               // 00. Name src: OR PDB
        NiPointer<DistantLODLoaderTask> Data;           // 04. Name src: OR PDB
        MarkedPointer<HashListNode> pNext;              // 08. Name src: OR PDB
    };

    // Per-thread state; the same layout as every other map's interface.
    // Type location src: OR PDB.
    struct LockFreeMapInterface
    {
        void ScanForDeletedNodes();
        // Frees the parked nodes before the interface goes.
        ~LockFreeMapInterface();
        bool Find(UInt32 aiBucket, unsigned int aKey);
        bool GetFirst(UInt32 aiBucket, unsigned int& arKey, NiPointer<DistantLODLoaderTask>& arData);
        bool GetNext(UInt32 aiBucket, unsigned int& arKey, NiPointer<DistantLODLoaderTask>& arData);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void ClearReferencedNodes()
        {
            *pReferencedNodes[0] = 0;
            *pReferencedNodes[1] = 0;
            *pReferencedNodes[2] = 0;
        }

        LockFreeMap* pOwner;                                // 00. Name src: OR PDB
        HashListNode** pReferencedNodes[3];                 // 04 Next, Cur, Prev. Name src: OR PDB
        MarkedPointer<HashListNode>* volatile pPrev;        // 10. Name src: OR PDB
        MarkedPointer<HashListNode> Current;                // 14. Name src: OR PDB
        MarkedPointer<HashListNode> Next;                   // 18. Name src: OR PDB
        HashListNode* pDeleteHead;                          // 1C. Name src: OR PDB
        UInt32 iDeleteCount;                                // 20. Name src: OR PDB
    };
    // Interface of the calling thread, registered on first use. Name src: OR PDB
    LockFreeMapInterface* GetInterface();

    FOLDED_KEY virtual void* AllocateInterface(UInt32 auiThread);
    // Slot 1 of the map interface.
    virtual bool GetAt(unsigned int aKey, NiPointer<DistantLODLoaderTask>& arData);
    virtual bool SetAt(unsigned int aKey, NiPointer<DistantLODLoaderTask> aValue, bool abReplace);
    virtual bool SetAt(UInt32 auiThread, unsigned int aKey, NiPointer<DistantLODLoaderTask> aValue, bool abReplace);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BDBD0 XB1.2.1 0x82159538 PC1.2 0x004BE710 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool RemoveAt(unsigned int aKey);
    virtual bool Remove(NiPointer<DistantLODLoaderTask> aValue);
    virtual bool Remove(UInt32 aiBucket, NiPointer<DistantLODLoaderTask> aValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00438C10 XB1.2.1 0x82158A68 PC1.2 F0x00438C60 PC1.1 - PC1.0 - XB1.0 -.
    virtual UInt32 GetBucketForKey(unsigned int aKey);
    virtual void DeleteKey(unsigned int aKey);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BD140 XB1.2.1 0x8214C200 PC1.2 F0x004BCE60 PC1.1 - PC1.0 - XB1.0 -.
    virtual unsigned int CopyKey(unsigned int aKey);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00642FF0 XB1.2.1 0x82158148 PC1.2 F0x00438AA0 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool IsKeyGreaterOrEqual(unsigned int aKey1, unsigned int aKey2);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00763E80 XB1.2.1 0x825E2850 PC1.2 F0x008F8640 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool IsKeyEqual(unsigned int aKey1, unsigned int aKey2);
    virtual void IncrementCount();
    virtual void DecrementCount();
    virtual UInt32 GetCount();

    void** volatile pReferencedNodes;             // 04. Name src: OR PDB
    UInt32 iNumBuckets;                 // 08. Name src: OR PDB
    MarkedPointer<HashListNode>* pBuckets;      // 0C. Name src: OR PDB
    UInt32 iDeleteBatchSize;            // 10. Name src: OR PDB
    void* pInterfaceManager;            // 14. Name src: OR PDB
    volatile LONG iCount;               // 18. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS LockFreeMap. Name src: EXE
template <>
class LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > > : public InterfacedClass
{
public:
    // Node pointer whose low bit marks the node as deleted. Name src: OR PDB
    // Type location src: inferred.
    template <class T> struct MarkedPointer
    {
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer() {}
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer(T* apPointer) : pPointer(apPointer) {}
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pPointer & 1) != 0; }
        // The pointer is read and rewritten in memory: other threads see the cell.
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetMark(bool abMark)
        {
            volatile uintptr_t* puiCell = (volatile uintptr_t*)&pPointer;
            uintptr_t uiValue = abMark ? (*puiCell | 1) : (*puiCell & ~1);
            *puiCell = uiValue;
        }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* GetPointer() const { return (T*)((uintptr_t)pPointer & ~1); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* operator->() const { return GetPointer(); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        operator intptr_t() const { return (intptr_t)pPointer; }

        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void Clear() { pPointer = 0; }

        T* volatile pPointer;  // Name src: OR PDB
    };
    // Head of a bucket list.
    // Type location src: inferred.
    struct Bucket
    {
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Bucket() : pHead(0) {}

        void* pHead;                    // 00. Name src: inferred
    };
    // Type location src: OR PDB.
    class LockFreeMapIterator
    {
    public:
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetStartedBucket() { return (cFlags & 1) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetStartedBucket(bool abSet) { if (abSet) cFlags |= 1; else cFlags &= ~1; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetFinished() { return (cFlags & 2) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetFinished(bool abSet) { if (abSet) cFlags |= 2; else cFlags &= ~2; }
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        LockFreeMapIterator() : iBucket(0), LastKey(0), cFlags(0) {}
        // Releases a key copy; string maps override it.
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual void DeleteKey(TESObjectREFR* apKey) {}
        // Name src: EXE.
        // FUNCTION PC1.2.1 0x00435A60 XB1.2.1 ? PC1.2 0x00435930 PC1.1 - PC1.0 - XB1.0 ?.
        ~LockFreeMapIterator() {}

        UInt32 iBucket;                // 04. Name src: OR PDB
        TESObjectREFR* LastKey;            // 08. Name src: OR PDB
        UInt8 cFlags;                  // 0C 1 = started bucket, 2 = done. Name src: OR PDB
    };
    UInt32 GetMaxThreads();
    Bucket* GetBucket(UInt32 aiBucket) const;
    LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize);
    // Bucket chain node; the low bit of pNext marks the node as deleted.
    // Type location src: FNV PDB.
    struct HashListNode
    {
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pNext & 1) != 0; }
        HashListNode(TESObjectREFR* apKey, const NiPointer<QueuedReference>& aspValue);

        TESObjectREFR* Key;                    // 00. Name src: OR PDB
        NiPointer<QueuedReference> Data;     // 04 Links the node into the deleted list once unlinked. Name src: inferred
        MarkedPointer<HashListNode> pNext;          // 08. Name src: OR PDB
    };

    // Per-thread state; the same layout as every other map's interface.
    // Code shared by every map with 4-byte keys and NiPointer values.
    // Type location src: OR PDB.
    struct LockFreeMapInterface
    {
        // Drains the parked nodes. Name src: OR PDB
        ~LockFreeMapInterface();
        bool Find(UInt32 aiBucket, TESObjectREFR* aKey);
        bool FindValue(UInt32 aiBucket, const NiPointer<QueuedReference>& arData);
        bool GetAt(UInt32 aiBucket, TESObjectREFR* aKey, NiPointer<QueuedReference>& arData);
        bool SetAt(UInt32 aiBucket, TESObjectREFR* aKey, const NiPointer<QueuedReference>& arData, bool abReplace);
        bool RemoveAt(UInt32 aiBucket, TESObjectREFR* aKey);
        bool Remove(UInt32 aiBucket, const NiPointer<QueuedReference>& arData);
        bool GetFirst(UInt32 aiBucket, TESObjectREFR*& arKey, NiPointer<QueuedReference>& arData);
        bool GetNext(UInt32 aiBucket, TESObjectREFR*& arKey, NiPointer<QueuedReference>& arData);
        void DeleteNode(HashListNode* apNode);
        void ScanForDeletedNodes();
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void ClearReferencedNodes()
        {
            *pReferencedNodes[0] = 0;
            *pReferencedNodes[1] = 0;
            *pReferencedNodes[2] = 0;
        }

        LockFreeMap* pOwner;                      // 00. Name src: OR PDB
        HashListNode** pReferencedNodes[3];      // 04 Next, Cur, Prev. Name src: OR PDB
        MarkedPointer<HashListNode>* volatile pPrev;           // 10. Name src: OR PDB
        MarkedPointer<HashListNode> Current;       // 14. Name src: OR PDB
        MarkedPointer<HashListNode> Next;      // 18. Name src: OR PDB
        HashListNode* pDeleteHead;             // 1C. Name src: OR PDB
        UInt32 iDeleteCount;                  // 20. Name src: OR PDB
    };

    // Folded with LockFreeMap<char const *, Model *>::AllocateInterface.
    FOLDED_KEY virtual void* AllocateInterface(UInt32 auiThread);
    virtual bool GetAt(TESObjectREFR* aKey, NiPointer<QueuedReference>& arData);
    virtual bool SetAt(TESObjectREFR* aKey, NiPointer<QueuedReference> aValue, bool abReplace);
    virtual bool SetAt(UInt32 aiBucket, TESObjectREFR* aKey, NiPointer<QueuedReference> aValue, bool abReplace);
    virtual bool RemoveAt(TESObjectREFR* aKey);
    virtual bool Remove(NiPointer<QueuedReference> aValue);
    virtual bool Remove(UInt32 aiBucket, NiPointer<QueuedReference> aValue);
    // Folded with the same function of every pointer-keyed map.
    virtual UInt32 GetBucketForKey(TESObjectREFR* aKey);
    virtual void DeleteKey(TESObjectREFR* aKey);
    // Folded with the same function of every pointer- and integer-keyed map.
    virtual TESObjectREFR* CopyKey(TESObjectREFR* aKey);
    // Folded with the same function of every pointer-keyed map.
    virtual bool IsKeyGreaterOrEqual(TESObjectREFR* aKey1, TESObjectREFR* aKey2);
    virtual bool IsKeyEqual(TESObjectREFR* aKey1, TESObjectREFR* aKey2);
    virtual void IncrementCount();
    virtual void DecrementCount();
    virtual UInt32 GetCount();

    // Frees every node; a new interface manager is made unless abFinal is set.
    void RemoveAll(bool abCalledByDestructor);
    // Not virtual in the x86 build (no destructor slot).
    ~LockFreeMap();
    // Steps the iterator to the next entry, moving on to later buckets when abNextBucket is set. Name src: OR PDB
    bool GetNext(LockFreeMapIterator& arIterator, TESObjectREFR*& arKey, NiPointer<QueuedReference>& arData, bool abSwitchBuckets);
    // Interface of the calling thread, registered on first use. Name src: OR PDB
    LockFreeMapInterface* GetInterface();

    HashListNode** volatile pReferencedNodes;   // 04 Three hazard cells per thread. Name src: OR PDB
    UInt32 iNumBuckets;                         // 08. Name src: OR PDB
    MarkedPointer<HashListNode>* pBuckets;      // 0C. Name src: OR PDB
    UInt32 iDeleteBatchSize;                    // 10. Name src: OR PDB
    void* pInterfaceManager;                    // 14. Name src: OR PDB
    UInt32 iCount;                              // 18. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS LockFreeMap. Name src: EXE
template <>
class LockFreeMap<TESObjectREFR *, NiPointer<QueuedHelmet > > : public InterfacedClass
{
public:
    // Node pointer whose low bit marks the node as deleted. Name src: OR PDB
    // Type location src: inferred.
    template <class T> struct MarkedPointer
    {
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer() {}
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer(T* apPointer) : pPointer(apPointer) {}
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pPointer & 1) != 0; }
        // The pointer is read and rewritten in memory: other threads see the cell.
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetMark(bool abMark)
        {
            volatile uintptr_t* puiCell = (volatile uintptr_t*)&pPointer;
            uintptr_t uiValue = abMark ? (*puiCell | 1) : (*puiCell & ~1);
            *puiCell = uiValue;
        }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* GetPointer() const { return (T*)((uintptr_t)pPointer & ~1); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* operator->() const { return GetPointer(); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        operator intptr_t() const { return (intptr_t)pPointer; }

        T* pPointer;  // Name src: OR PDB
    };
    // Head of a bucket list.
    // Type location src: inferred.
    struct Bucket
    {
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Bucket() : pHead(0) {}

        void* pHead;                    // 00. Name src: inferred
    };
    // The iterator GetNext walks the map with.
    // Type location src: OR PDB.
    class LockFreeMapIterator
    {
    public:
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetStartedBucket() { return (cFlags & 1) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetStartedBucket(bool abSet) { if (abSet) cFlags |= 1; else cFlags &= ~1; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetFinished() { return (cFlags & 2) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetFinished(bool abSet) { if (abSet) cFlags |= 2; else cFlags &= ~2; }
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        LockFreeMapIterator() : iBucket(0), LastKey(0), cFlags(0) {}
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual void DeleteKey(TESObjectREFR* apKey) {}
        // Name src: EXE.
        // FUNCTION PC1.2.1 0x00435A80 XB1.2.1 ? PC1.2 0x00435950 PC1.1 - PC1.0 - XB1.0 ?.
        ~LockFreeMapIterator() {}

        UInt32 iBucket;                // 04. Name src: OR PDB
        TESObjectREFR* LastKey;          // 08. Name src: OR PDB
        UInt8 cFlags;                  // 0C 1 = started bucket, 2 = done. Name src: OR PDB
    };
    bool GetNext(LockFreeMapIterator& arIterator, TESObjectREFR*& arKey, NiPointer<QueuedHelmet>& arData, bool abSwitchBuckets);
    UInt32 GetMaxThreads();
    Bucket* GetBucket(UInt32 aiBucket) const;
    LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize);
    FOLDED_KEY virtual void* AllocateInterface(UInt32 auiThread);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043E3E0 XB1.2.1 0x821584C0 PC1.2 F0x0043E730 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetAt(TESObjectREFR* aKey, NiPointer<QueuedHelmet>& arData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043E430 XB1.2.1 0x82158428 PC1.2 F0x0043E680 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool SetAt(TESObjectREFR* aKey, NiPointer<QueuedHelmet> aValue, bool abReplace);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00643180 XB1.2.1 0x823E5150 PC1.2 F0x00642D90 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool SetAt(UInt32 auiThread, TESObjectREFR* aKey, NiPointer<QueuedHelmet> aValue, bool abReplace);
    virtual bool RemoveAt(TESObjectREFR* aKey);
    // Slots 5-14.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00438C20 XB1.2.1 0x82158160 PC1.2 F0x00432330 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool Remove(NiPointer<QueuedHelmet> aValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043D630 XB1.2.1 0x82157EA0 PC1.2 F0x0043D790 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool Remove(UInt32 aiBucket, NiPointer<QueuedHelmet> aValue);
    virtual UInt32 GetBucketForKey(TESObjectREFR* aKey);
    virtual void DeleteKey(TESObjectREFR* aKey);
    virtual TESObjectREFR* CopyKey(TESObjectREFR* aKey);
    virtual bool IsKeyGreaterOrEqual(TESObjectREFR* aKey1, TESObjectREFR* aKey2);
    virtual bool IsKeyEqual(TESObjectREFR* aKey1, TESObjectREFR* aKey2);
    virtual void IncrementCount();
    virtual void DecrementCount();
    virtual UInt32 GetCount();

    void RemoveAll(bool abCalledByDestructor);
    // Not virtual in the x86 build (no destructor slot).
    ~LockFreeMap();

    void** volatile pReferencedNodes;             // 04             // 04. Name src: OR PDB
    UInt32 iNumBuckets;                 // 08. Name src: OR PDB
    void* pBuckets;                     // 0C. Name src: OR PDB
    UInt32 iDeleteBatchSize;            // 10. Name src: OR PDB
    void* pInterfaceManager;            // 14. Name src: OR PDB
    volatile LONG iCount;               // 18. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS LockFreeMap. Name src: EXE
template <>
class LockFreeMap<TESObjectREFR *, BSTreeNode * > : public InterfacedClass
{
public:
    // Node pointer whose low bit marks the node as deleted. Name src: OR PDB
    // Type location src: inferred.
    template <class T> struct MarkedPointer
    {
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer() {}
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer(T* apPointer) : pPointer(apPointer) {}
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pPointer & 1) != 0; }
        // The pointer is read and rewritten in memory: other threads see the cell.
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetMark(bool abMark)
        {
            volatile uintptr_t* puiCell = (volatile uintptr_t*)&pPointer;
            uintptr_t uiValue = abMark ? (*puiCell | 1) : (*puiCell & ~1);
            *puiCell = uiValue;
        }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* GetPointer() const { return (T*)((uintptr_t)pPointer & ~1); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* operator->() const { return GetPointer(); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        operator intptr_t() const { return (intptr_t)pPointer; }

        T* pPointer;  // Name src: OR PDB
    };
    // Head of a bucket list.
    // Type location src: inferred.
    struct Bucket
    {
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Bucket() : pHead(0) {}

        void* pHead;                    // 00. Name src: inferred
    };
    UInt32 GetMaxThreads();
    Bucket* GetBucket(UInt32 aiBucket) const;
    LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize);
    FOLDED_KEY virtual void* AllocateInterface(UInt32 auiThread);
    // Slots 1-14.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043C580 XB1.2.1 0x82159770 PC1.2 F0x0043C5B0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetAt(TESObjectREFR* aKey, BSTreeNode*& arData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0055F4C0 XB1.2.1 0x822B7E00 PC1.2 F0x0043C600 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool SetAt(TESObjectREFR* aKey, BSTreeNode* aValue, bool abReplace);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0055F380 XB1.2.1 0x822B7ED0 PC1.2 F0x0043ABD0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool SetAt(UInt32 auiThread, TESObjectREFR* aKey, BSTreeNode* aValue, bool abReplace);
    virtual bool RemoveAt(TESObjectREFR* aKey);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0055E810 XB1.2.1 0x82158620 PC1.2 F0x00438C70 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool Remove(BSTreeNode* aValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043ACA0 XB1.2.1 0x822B7E80 PC1.2 F0x0043AB90 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool Remove(UInt32 aiBucket, BSTreeNode* aValue);
    virtual UInt32 GetBucketForKey(TESObjectREFR* aKey);
    virtual void DeleteKey(TESObjectREFR* aKey);
    virtual TESObjectREFR* CopyKey(TESObjectREFR* aKey);
    virtual bool IsKeyGreaterOrEqual(TESObjectREFR* aKey1, TESObjectREFR* aKey2);
    virtual bool IsKeyEqual(TESObjectREFR* aKey1, TESObjectREFR* aKey2);
    virtual void IncrementCount();
    virtual void DecrementCount();
    virtual UInt32 GetCount();
    ~LockFreeMap();
    // Frees the map's nodes. Name src: OR PDB
    void RemoveAll(bool abArg);

    void** volatile pReferencedNodes;             // 04. Name src: OR PDB
    UInt32 iNumBuckets;                 // 08. Name src: OR PDB
    void* pBuckets;                     // 0C. Name src: OR PDB
    UInt32 iDeleteBatchSize;            // 10. Name src: OR PDB
    void* pInterfaceManager;            // 14. Name src: OR PDB
    volatile LONG iCount;               // 18. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS LockFreeMap. Name src: EXE
template <>
class LockFreeMap<AnimIdle *, NiPointer<QueuedAnimIdle > > : public InterfacedClass
{
public:
    // Node pointer whose low bit marks the node as deleted. Name src: OR PDB
    // Type location src: inferred.
    template <class T> struct MarkedPointer
    {
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer() {}
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer(T* apPointer) : pPointer(apPointer) {}
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pPointer & 1) != 0; }
        // The pointer is read and rewritten in memory: other threads see the cell.
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetMark(bool abMark)
        {
            volatile uintptr_t* puiCell = (volatile uintptr_t*)&pPointer;
            uintptr_t uiValue = abMark ? (*puiCell | 1) : (*puiCell & ~1);
            *puiCell = uiValue;
        }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* GetPointer() const { return (T*)((uintptr_t)pPointer & ~1); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* operator->() const { return GetPointer(); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        operator intptr_t() const { return (intptr_t)pPointer; }

        T* pPointer;  // Name src: OR PDB
    };
    // Head of a bucket list.
    // Type location src: inferred.
    struct Bucket
    {
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Bucket() : pHead(0) {}

        void* pHead;                    // 00. Name src: inferred
    };
    // The iterator GetNext walks the map with.
    // Type location src: OR PDB.
    class LockFreeMapIterator
    {
    public:
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetStartedBucket() { return (cFlags & 1) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetStartedBucket(bool abSet) { if (abSet) cFlags |= 1; else cFlags &= ~1; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetFinished() { return (cFlags & 2) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetFinished(bool abSet) { if (abSet) cFlags |= 2; else cFlags &= ~2; }
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        LockFreeMapIterator() : iBucket(0), LastKey(0), cFlags(0) {}
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual void DeleteKey(AnimIdle* apKey) {}
        // Name src: EXE.
        // FUNCTION PC1.2.1 0x00435A70 XB1.2.1 ? PC1.2 0x00435940 PC1.1 - PC1.0 - XB1.0 ?.
        ~LockFreeMapIterator() {}

        UInt32 iBucket;                // 04. Name src: OR PDB
        AnimIdle* LastKey;               // 08. Name src: OR PDB
        UInt8 cFlags;                  // 0C 1 = started bucket, 2 = done. Name src: OR PDB
    };
    bool GetNext(LockFreeMapIterator& arIterator, AnimIdle*& arKey, NiPointer<QueuedAnimIdle>& arData, bool abSwitchBuckets);
    UInt32 GetMaxThreads();
    Bucket* GetBucket(UInt32 aiBucket) const;
    LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize);
    FOLDED_KEY virtual void* AllocateInterface(UInt32 auiThread);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043E3E0 XB1.2.1 0x821584C0 PC1.2 F0x0043E730 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetAt(AnimIdle* aKey, NiPointer<QueuedAnimIdle>& arData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043E430 XB1.2.1 0x82158428 PC1.2 F0x0043E680 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool SetAt(AnimIdle* aKey, NiPointer<QueuedAnimIdle> aValue, bool abReplace);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00643180 XB1.2.1 0x823E5150 PC1.2 F0x00642D90 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool SetAt(UInt32 auiThread, AnimIdle* aKey, NiPointer<QueuedAnimIdle> aValue, bool abReplace);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BDBD0 XB1.2.1 0x82159538 PC1.2 0x004BE710 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool RemoveAt(AnimIdle* aKey);
    // Slots 5-14.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00438C20 XB1.2.1 0x82158160 PC1.2 F0x00432330 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool Remove(NiPointer<QueuedAnimIdle> aValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043D630 XB1.2.1 0x82157EA0 PC1.2 F0x0043D790 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool Remove(UInt32 aiBucket, NiPointer<QueuedAnimIdle> aValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00438C10 XB1.2.1 0x82158A68 PC1.2 F0x00438C60 PC1.1 - PC1.0 - XB1.0 ?.
    virtual UInt32 GetBucketForKey(AnimIdle* aKey);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void DeleteKey(AnimIdle* aKey);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BD140 XB1.2.1 0x8214C200 PC1.2 F0x004BCE60 PC1.1 - PC1.0 - XB1.0 ?.
    virtual AnimIdle* CopyKey(AnimIdle* aKey);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00642FF0 XB1.2.1 0x82158148 PC1.2 F0x00438AA0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool IsKeyGreaterOrEqual(AnimIdle* aKey1, AnimIdle* aKey2);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00763E80 XB1.2.1 0x825E2850 PC1.2 F0x008F8640 PC1.1 F0x00499EE0 PC1.0 F0x00552C80 XB1.0 ?.
    virtual bool IsKeyEqual(AnimIdle* aKey1, AnimIdle* aKey2);
    virtual void IncrementCount();
    virtual void DecrementCount();
    virtual UInt32 GetCount();

    void RemoveAll(bool abCalledByDestructor);
    // Not virtual in the x86 build (no destructor slot).
    ~LockFreeMap();

    void** volatile pReferencedNodes;             // 04             // 04. Name src: OR PDB
    UInt32 iNumBuckets;                 // 08. Name src: OR PDB
    void* pBuckets;                     // 0C. Name src: OR PDB
    UInt32 iDeleteBatchSize;            // 10. Name src: OR PDB
    void* pInterfaceManager;            // 14. Name src: OR PDB
    volatile LONG iCount;               // 18. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS LockFreeMap. Name src: EXE
template <>
class LockFreeMap<Actor *, NiPointer<LipTask > > : public InterfacedClass
{
public:
    // Node pointer whose low bit marks the node as deleted. Name src: OR PDB
    // Type location src: inferred.
    template <class T> struct MarkedPointer
    {
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer() {}
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer(T* apPointer) : pPointer(apPointer) {}
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pPointer & 1) != 0; }
        // The pointer is read and rewritten in memory: other threads see the cell.
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetMark(bool abMark)
        {
            volatile uintptr_t* puiCell = (volatile uintptr_t*)&pPointer;
            uintptr_t uiValue = abMark ? (*puiCell | 1) : (*puiCell & ~1);
            *puiCell = uiValue;
        }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* GetPointer() const { return (T*)((uintptr_t)pPointer & ~1); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* operator->() const { return GetPointer(); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        operator intptr_t() const { return (intptr_t)pPointer; }

        T* pPointer;  // Name src: OR PDB
    };
    // Head of a bucket list.
    // Type location src: inferred.
    struct Bucket
    {
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Bucket() : pHead(0) {}

        void* pHead;                    // 00. Name src: inferred
    };
    // Type location src: OR PDB.
    class LockFreeMapIterator
    {
    public:
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetStartedBucket() { return (cFlags & 1) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetStartedBucket(bool abSet) { if (abSet) cFlags |= 1; else cFlags &= ~1; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetFinished() { return (cFlags & 2) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetFinished(bool abSet) { if (abSet) cFlags |= 2; else cFlags &= ~2; }
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        LockFreeMapIterator() : iBucket(0), LastKey(0), cFlags(0) {}
        // Releases a key copy; string maps override it.
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual void DeleteKey(Actor* apKey) {}
        // FUNCTION PC1.2.1 0x00642B30 XB1.2.1 ? PC1.2 0x006429F0 PC1.1 - PC1.0 - XB1.0 ?.
        ~LockFreeMapIterator() {}

        UInt32 iBucket;                // 04. Name src: OR PDB
        Actor* LastKey;            // 08. Name src: OR PDB
        UInt8 cFlags;                  // 0C 1 = started bucket, 2 = done. Name src: OR PDB
    };
    UInt32 GetMaxThreads();
    Bucket* GetBucket(UInt32 aiBucket) const;
    LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize);
    // Bucket chain node; the low bit of pNext marks the node as deleted.
    // Type location src: FNV PDB.
    struct HashListNode
    {
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pNext & 1) != 0; }
        HashListNode(Actor* apKey, const NiPointer<LipTask>& aspValue);

        Actor* Key;                    // 00. Name src: OR PDB
        NiPointer<LipTask> Data;     // 04 Links the node into the deleted list once unlinked. Name src: inferred
        HashListNode* volatile pNext;           // 08. Name src: OR PDB
    };

    // Per-thread state; the same layout as every other map's interface.
    // Code shared by every map with 4-byte keys and NiPointer values.
    // Type location src: OR PDB.
    struct LockFreeMapInterface
    {
        bool Find(UInt32 aiBucket, Actor* aKey);
        bool FindValue(UInt32 aiBucket, const NiPointer<LipTask>& arData);
        bool GetAt(UInt32 aiBucket, Actor* aKey, NiPointer<LipTask>& arData);
        bool SetAt(UInt32 aiBucket, Actor* aKey, const NiPointer<LipTask>& arData, bool abReplace);
        bool RemoveAt(UInt32 aiBucket, Actor* aKey);
        bool Remove(UInt32 aiBucket, const NiPointer<LipTask>& arData);
        bool GetFirst(UInt32 aiBucket, Actor*& arKey, NiPointer<LipTask>& arData);
        bool GetNext(UInt32 aiBucket, Actor*& arKey, NiPointer<LipTask>& arData);
        void DeleteNode(HashListNode* apNode);
        void ScanForDeletedNodes();
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void ClearReferencedNodes()
        {
            *pReferencedNodes[0] = 0;
            *pReferencedNodes[1] = 0;
            *pReferencedNodes[2] = 0;
        }

        LockFreeMap* pOwner;                      // 00. Name src: OR PDB
        HashListNode** pReferencedNodes[3];      // 04 Next, Cur, Prev. Name src: OR PDB
        HashListNode* volatile* volatile pPrev;       // 10. Name src: OR PDB
        HashListNode* volatile Current;            // 14. Name src: OR PDB
        HashListNode* volatile Next;           // 18. Name src: OR PDB
        HashListNode* pDeleteHead;             // 1C. Name src: OR PDB
        UInt32 iDeleteCount;                  // 20. Name src: OR PDB
    };

    // Folded with LockFreeMap<char const *, Model *>::AllocateInterface.
    FOLDED_KEY virtual void* AllocateInterface(UInt32 auiThread);
    // Name src: FNV PDB. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043E3E0 XB1.2.1 0x821584C0 PC1.2 F0x0043E730 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool GetAt(Actor* aKey, NiPointer<LipTask>& arData);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0043E430 XB1.2.1 0x82158428 PC1.2 F0x0043E680 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool SetAt(Actor* aKey, NiPointer<LipTask> aValue, bool abReplace);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00643180 XB1.2.1 0x823E5150 PC1.2 F0x00642D90 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool SetAt(UInt32 aiBucket, Actor* aKey, NiPointer<LipTask> aValue, bool abReplace);
    // Name src: FNV PDB. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BDBD0 XB1.2.1 0x82159538 PC1.2 0x004BE710 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool RemoveAt(Actor* aKey);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00438C20 XB1.2.1 0x82158160 PC1.2 F0x00432330 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool Remove(NiPointer<LipTask> aValue);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0043D630 XB1.2.1 0x82157EA0 PC1.2 F0x0043D790 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool Remove(UInt32 aiBucket, NiPointer<LipTask> aValue);
    // Folded with the same function of every pointer-keyed map.
    // Name src: FNV PDB. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00438C10 XB1.2.1 0x82158A68 PC1.2 F0x00438C60 PC1.1 - PC1.0 - XB1.0 -.
    virtual UInt32 GetBucketForKey(Actor* aKey);
    // Name src: FNV PDB. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 - PC1.0 - XB1.0 -.
    virtual void DeleteKey(Actor* aKey);
    // Folded with the same function of every pointer- and integer-keyed map.
    // Name src: FNV PDB. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BD140 XB1.2.1 0x8214C200 PC1.2 F0x004BCE60 PC1.1 - PC1.0 - XB1.0 -.
    virtual Actor* CopyKey(Actor* aKey);
    // Folded with the same function of every pointer-keyed map.
    // Name src: FNV PDB. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00642FF0 XB1.2.1 0x82158148 PC1.2 F0x00438AA0 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool IsKeyGreaterOrEqual(Actor* aKey1, Actor* aKey2);
    // Name src: FNV PDB. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00763E80 XB1.2.1 0x825E2850 PC1.2 F0x008F8640 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool IsKeyEqual(Actor* aKey1, Actor* aKey2);
    virtual void IncrementCount();
    virtual void DecrementCount();
    virtual UInt32 GetCount();

    // Frees every node; a new interface manager is made unless abFinal is set.
    void RemoveAll(bool abCalledByDestructor);
    // Not virtual in the x86 build (no destructor slot).
    ~LockFreeMap();
    // Steps the iterator to the next entry, moving on to later buckets when abNextBucket is set. Name src: OR PDB
    bool GetNext(LockFreeMapIterator& arIterator, Actor*& arKey, NiPointer<LipTask>& arData, bool abSwitchBuckets);
    // Interface of the calling thread, registered on first use. Name src: OR PDB
    LockFreeMapInterface* GetInterface();

    HashListNode** volatile pReferencedNodes;   // 04 Three hazard cells per thread. Name src: OR PDB
    UInt32 iNumBuckets;                         // 08. Name src: OR PDB
    HashListNode* volatile* pBuckets;           // 0C. Name src: OR PDB
    UInt32 iDeleteBatchSize;                    // 10. Name src: OR PDB
    void* pInterfaceManager;                    // 14. Name src: OR PDB
    UInt32 iCount;                              // 18. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS LockFreeMap. Name src: EXE
template <>
class LockFreeMap<char const *, Model * > : public InterfacedClass
{
public:
    // Node pointer whose low bit marks the node as deleted. Name src: OR PDB
    // Type location src: inferred.
    template <class T> struct MarkedPointer
    {
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer() {}
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MarkedPointer(T* apPointer) : pPointer(apPointer) {}
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pPointer & 1) != 0; }
        // The pointer is read and rewritten in memory: other threads see the cell.
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetMark(bool abMark)
        {
            volatile uintptr_t* puiCell = (volatile uintptr_t*)&pPointer;
            uintptr_t uiValue = abMark ? (*puiCell | 1) : (*puiCell & ~1);
            *puiCell = uiValue;
        }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* GetPointer() const { return (T*)((uintptr_t)pPointer & ~1); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        T* operator->() const { return GetPointer(); }
        // Name src: inferred.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        operator intptr_t() const { return (intptr_t)pPointer; }

        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void Clear() { pPointer = 0; }

        T* volatile pPointer;  // Name src: OR PDB
    };
    // Head of a bucket list.
    // Type location src: inferred.
    struct Bucket
    {
        // FUNCTION PC1.2.1 F0x004BDDB0 XB1.2.1 ? PC1.2 F0x0055E510 PC1.1 - PC1.0 - XB1.0 ?.
        Bucket() : pHead(0) {}

        void* pHead;                    // 00. Name src: inferred
    };

    UInt32 GetMaxThreads();
    Bucket* GetBucket(UInt32 aiBucket) const;
    LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize);
    // Type location src: OR PDB.
    class LockFreeMapIterator
    {
    public:
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        LockFreeMapIterator() { Reset(); }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void Reset() { iBucket = 0; LastKey = 0; cFlags = 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetStartedBucket() { return (cFlags & 1) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetStartedBucket(bool abSet) { if (abSet) cFlags |= 1; else cFlags &= ~1; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetFinished() { return (cFlags & 2) != 0; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetFinished(bool abSet) { if (abSet) cFlags |= 2; else cFlags &= ~2; }
        // Releases a key copy; string maps override it.
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual void DeleteKey(const char* apKey) {}
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ~LockFreeMapIterator() {}

        UInt32 iBucket;                // 04. Name src: OR PDB
        const char* LastKey;               // 08. Name src: OR PDB
        UInt8 cFlags;                  // 0C 1 = started bucket, 2 = done. Name src: OR PDB
    };

    // Bucket chain node; the low bit of pNext marks the node as deleted.
    // Type location src: FNV PDB.
    struct HashListNode
    {
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetMark() { return ((uintptr_t)pNext & 1) != 0; }
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HashListNode(const char* apKey, Model* const& apValue)
        {
            pNext.Clear();
            Key = apKey;
            Data = apValue;
        }

        const char* Key;               // 00. Name src: OR PDB
        Model* Data;                  // 04 Links the node into the deleted list once unlinked. Name src: inferred
        MarkedPointer<HashListNode> pNext;   // 08. Name src: OR PDB
    };

    // Per-thread state: three hazard cells, the search window and the deleted-node list.
    // Code shared by every map with 4-byte keys and plain pointer values.
    // Type location src: OR PDB.
    struct LockFreeMapInterface
    {
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        LockFreeMapInterface(LockFreeMap* apMap, HashListNode** apHazardNext, HashListNode** apHazardCur, HashListNode** apHazardPrev)
        {
            Current.Clear();
            Next.Clear();
            pReferencedNodes[1] = apHazardCur;
            pReferencedNodes[2] = apHazardPrev;
            pOwner = apMap;
            pReferencedNodes[0] = apHazardNext;
            pPrev = 0;
            pDeleteHead = 0;
            iDeleteCount = 0;
        }

        bool Find(UInt32 aiBucket, const char* aKey);
        bool FindValue(UInt32 aiBucket, Model* const& arData);
        bool GetAt(UInt32 aiBucket, const char* aKey, Model*& arData);
        bool SetAt(UInt32 aiBucket, const char* aKey, Model* const& arData, bool abReplace);
        bool RemoveAt(UInt32 aiBucket, const char* aKey);
        bool Remove(UInt32 aiBucket, Model* const& arData);
        bool GetFirst(UInt32 aiBucket, const char*& arKey, Model*& arData);
        bool GetNext(UInt32 aiBucket, const char*& arKey, Model*& arData);
        void ScanForDeletedNodes();
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void DeleteNode(HashListNode* apNode)
        {
            apNode->Data = 0;
            apNode->Data = (Model*)pDeleteHead;
            pDeleteHead = apNode;
            iDeleteCount++;
            if (iDeleteCount == pOwner->iDeleteBatchSize)
                ScanForDeletedNodes();
        }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void ClearReferencedNodes()
        {
            *pReferencedNodes[0] = 0;
            *pReferencedNodes[1] = 0;
            *pReferencedNodes[2] = 0;
        }

        LockFreeMap* pOwner;                      // 00. Name src: OR PDB
        HashListNode** pReferencedNodes[3];      // 04 Next, Cur, Prev. Name src: OR PDB
        MarkedPointer<HashListNode>* volatile pPrev;       // 10. Name src: OR PDB
        MarkedPointer<HashListNode> Current;            // 14. Name src: OR PDB
        MarkedPointer<HashListNode> Next;           // 18. Name src: OR PDB
        HashListNode* pDeleteHead;             // 1C. Name src: OR PDB
        UInt32 iDeleteCount;                  // 20. Name src: OR PDB
    };

    virtual void* AllocateInterface(UInt32 auiThread);
    virtual bool GetAt(const char* aKey, Model*& arData);
    virtual bool SetAt(const char* aKey, Model* aValue, bool abReplace);
    virtual bool SetAt(UInt32 aiBucket, const char* aKey, Model* aValue, bool abReplace);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0055F510 XB1.2.1 0x82159538 PC1.2 F0x0043C570 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool RemoveAt(const char* aKey);
    virtual bool Remove(Model* aValue);
    virtual bool Remove(UInt32 aiBucket, Model* aValue);
    virtual UInt32 GetBucketForKey(const char* aKey);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void DeleteKey(const char* aKey);
    virtual const char* CopyKey(const char* aKey);
    virtual bool IsKeyGreaterOrEqual(const char* aKey1, const char* aKey2);
    virtual bool IsKeyEqual(const char* aKey1, const char* aKey2);
    virtual void IncrementCount();
    virtual void DecrementCount();
    virtual UInt32 GetCount();

    ~LockFreeMap();
    // Frees the map's nodes. Name src: OR PDB
    void RemoveAll(bool abArg);
    // Steps the iterator to the next entry, moving on to later buckets when abNextBucket is set. Name src: OR PDB
    bool GetNext(LockFreeMapIterator& arIterator, const char*& arKey, Model*& arData, bool abSwitchBuckets);

    // Interface of the calling thread, registered on first use. Name src: OR PDB
    LockFreeMapInterface* GetInterface();

    HashListNode** volatile pReferencedNodes; // 04 Three hazard cells per thread. Name src: OR PDB
    UInt32 iNumBuckets;                 // 08. Name src: OR PDB
    MarkedPointer<HashListNode>* pBuckets;   // 0C. Name src: OR PDB
    UInt32 iDeleteBatchSize;            // 10. Name src: OR PDB
    void* pInterfaceManager;            // 14. Name src: OR PDB
    UInt32 iCount;                      // 18. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS LockFreeStringMap. Name src: EXE
template <>
class LockFreeStringMap<KFModel * > : public LockFreeMap<char const *, KFModel * >
{
public:
    LockFreeStringMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize);
    // Type location src: OR PDB.
    class LockFreeStringMapIterator : public LockFreeMapIterator
    {
    public:
        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 0x004348A0 XB1.2.1 0x821585C8 PC1.2 0x004347A0 PC1.1 0x006C8B00 PC1.0 0x0057AFA0 XB1.0 ?.
        FOLDED_KEY virtual void DeleteKey(const char* apKey);
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual ~LockFreeStringMapIterator()
        {
            operator delete((void*)LastKey);
            LastKey = 0;
        }
    };

    virtual ~LockFreeStringMap();
    virtual void DeleteKey(const char* aKey);
    virtual UInt32 GetBucketForKey(const char* aKey);
    virtual const char* CopyKey(const char* aKey);
    virtual bool IsKeyGreaterOrEqual(const char* aKey1, const char* aKey2);
    virtual bool IsKeyEqual(const char* aKey1, const char* aKey2);
};

// Type location src: OR PDB.
// CLASS LockFreeStringMap. Name src: EXE
template <>
class LockFreeStringMap<Model * > : public LockFreeMap<char const *, Model * >
{
public:
    LockFreeStringMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize);
    // Type location src: OR PDB.
    class LockFreeStringMapIterator : public LockFreeMapIterator
    {
    public:
        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 0x004348A0 XB1.2.1 0x821585C8 PC1.2 0x004347A0 PC1.1 0x006C8B00 PC1.0 0x0057AFA0 XB1.0 ?.
        virtual void DeleteKey(const char* apKey);
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual ~LockFreeStringMapIterator()
        {
            operator delete((void*)LastKey);
            LastKey = 0;
        }
    };

    virtual ~LockFreeStringMap();
    virtual void DeleteKey(const char* aKey);
    virtual UInt32 GetBucketForKey(const char* aKey);
    virtual const char* CopyKey(const char* aKey);
    virtual bool IsKeyGreaterOrEqual(const char* aKey1, const char* aKey2);
    virtual bool IsKeyEqual(const char* aKey1, const char* aKey2);
};

// Type location src: OR PDB.
// CLASS LockFreeCaseInsensitiveStringMap. Name src: EXE
template <>
class LockFreeCaseInsensitiveStringMap<KFModel * > : public LockFreeStringMap<KFModel * >
{
public:
    LockFreeCaseInsensitiveStringMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043E680 XB1.2.1 ? PC1.2 F0x0043E900 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetAt(const char* aKey, KFModel*& arData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0043E760 XB1.2.1 ? PC1.2 F0x0043E9A0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool SetAt(const char* aKey, KFModel* aValue, bool abReplace);
    virtual bool RemoveAt(const char* aKey);
    virtual UInt32 GetBucketForKey(const char* aKey);
    virtual const char* CopyKey(const char* aKey);
};

// Type location src: OR PDB.
// CLASS LockFreeCaseInsensitiveStringMap. Name src: EXE
template <>
class LockFreeCaseInsensitiveStringMap<Model * > : public LockFreeStringMap<Model * >
{
public:
    LockFreeCaseInsensitiveStringMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0043E680 XB1.2.1 0x82155CA8 PC1.2 0x0043E900 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool GetAt(const char* aKey, Model*& arData);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0043E760 XB1.2.1 0x82155E18 PC1.2 F0x0043E9A0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool SetAt(const char* aKey, Model* aValue, bool abReplace);
    virtual bool RemoveAt(const char* aKey);
    virtual UInt32 GetBucketForKey(const char* aKey);
    virtual const char* CopyKey(const char* aKey);
};

// Michael-Scott lock-free FIFO with per-thread hazard cells; one instantiation per task type
// (IOTask, QueuedReference, AttachDistant3DTask).
// Type location src: FNV PDB.
// CLASS LockFreeQueue. Name src: OR PDB
template <class T>
class LockFreeQueue : public InterfacedClass
{
public:
    // Type location src: FNV PDB.
    // CLASS LockFreeQueue::LockFreeQueueNode. Name src: OR PDB
    struct LockFreeQueueNode
    {
        LockFreeQueueNode();

        LockFreeQueueNode* pNext;   // 00. Name src: OR PDB
        T Data;                   // 04. Name src: OR PDB
    };

    // The per-thread view of the queue; the Michael-Scott algorithm lives here.
    // Type location src: OR PDB.
    // CLASS LockFreeQueue::LockFreeQueueInterface. Name src: OR PDB
    struct LockFreeQueueInterface
    {
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        LockFreeQueueInterface(LockFreeQueue* queue, LockFreeQueueNode** head, LockFreeQueueNode** next)
            : pQueue(queue), ppHazardHead(head), ppHazardNext(next),
              uiDeletedCount(0), pDeletedList(0) {}
        // Frees the parked nodes before the interface goes.
        ~LockFreeQueueInterface();

        void Push(T* apItem);
        T Pop();
        // Parks a dequeued node for deferred deletion.
        void DeleteNode(LockFreeQueueNode* apNode);
        // Frees the parked nodes that no thread currently protects with a hazard cell.
        void ScanForDeletedNodes();

        LockFreeQueue* pQueue;              // 00. Name src: inferred
        LockFreeQueueNode** ppHazardHead;   // 04. Name src: inferred
        LockFreeQueueNode** ppHazardNext;   // 08. Name src: inferred
        UInt32 uiDeletedCount;              // 0C. Name src: inferred
        LockFreeQueueNode* pDeletedList;    // 10. Name src: inferred
    };

    UInt32 GetMaxThreads();
    LockFreeQueue(UInt32 auiMaxThreads, UInt32 auiDeleteBatchSize);
    ~LockFreeQueue();

    virtual void* AllocateInterface(UInt32 auiThread);
    virtual void IncrementCount();
    virtual void DecrementCount();
    virtual UInt32 GetCount();

    LockFreeQueueInterface* GetInterface();
    void Push(T aData);
    T Pop();
    // Destroys every node and the thread interfaces; unless abShutdown, rebuilds an empty queue.
    void RemoveAll(bool abShutdown);

    LockFreeQueueNode* pHead;                    // 04. Name src: OR PDB
    LockFreeQueueNode* pTail;                    // 08. Name src: OR PDB
    UInt32 iDeleteBatchSize;                    // 0C. Name src: OR PDB
    LockFreeQueueNode** volatile pReferencedNodes;   // 10 two hazard cells per thread. Name src: OR PDB
    void* pInterfaceManager;                     // 14. Name src: OR PDB
    volatile LONG iCount;                        // 18. Name src: OR PDB
};

// Deletion-mark helpers of the lock-free list nodes: bit 0 of a next pointer marks the node as removed.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Node> inline Node* Unmark(Node* apNode)
{
    return (Node*)((uintptr_t)apNode & ~1);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Node> inline bool IsMarked(Node* apNode)
{
    return ((uintptr_t)apNode & 1) != 0;
}

#include "TESShared/ThreadSafeStructures.inl"

#endif
