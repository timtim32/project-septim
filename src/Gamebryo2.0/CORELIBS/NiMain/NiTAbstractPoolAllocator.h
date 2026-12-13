// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTAbstractPoolAllocator.h).
#ifndef GAMEBRYO_NITABSTRACTPOOLALLOCATOR_H
#define GAMEBRYO_NITABSTRACTPOOLALLOCATOR_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

// Pool of T items carved from blocks; each block is an array of AllocNode.
// Type location src: OR PDB.
template <class T> class NiTAbstractPoolAllocator {
public:
    // Name src: FNV PDB
    // Type location src: inferred.
    struct AllocNode
    {
        AllocNode* m_pkNext;        // 00. Name src: Gamebryo 1.2.2.6
        void* m_pkData;             // 04. Name src: Gamebryo 1.2.2.6
        T m_element;                // 08. Name src: Gamebryo 1.2.2.6
    };

    static void _SDMShutdown();

    static AllocNode* ms_pkBlockHeader;
    static AllocNode* ms_pkFreeMem;
};

// Shared free list of map items, carved from blocks of ms_uiBlockSize.
// Type location src: OR PDB.
// CLASS NiTAbstractPoolAllocator. Name src: Gamebryo 2.3.0.1
template <>
class NiTAbstractPoolAllocator<unsigned int>
{
public:
    // Name src: FNV PDB
    // Type location src: inferred.
    struct AllocNode
    {
        AllocNode* m_pkNext;        // 00. Name src: Gamebryo 1.2.2.6
        void* m_pkData;             // 04. Name src: Gamebryo 1.2.2.6
#ifdef VIBLIVION  // the node pool also backs pointer lists and maps: the slot must fit a pointer
        uintptr_t m_element;        // 08. Name src: Gamebryo 1.2.2.6
#else
        unsigned int m_element;     // 08. Name src: Gamebryo 1.2.2.6
#endif
    };

    // Name & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0044D770 XB1.2.1 0x821701F8 PC1.2 0x0044D950 PC1.1 0x00430900 PC1.0 0x004309B0 XB1.0 ?.
    static void CreateFreeMem();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00731260 XB1.2.1 0x8262A760 PC1.2 0x009016F0 PC1.1 0x0078BA90 PC1.0 0x0078BCF0 XB1.0 ?.
    static void _SDMShutdown();

    // GLOBAL PC1.2.1 0x00B0686C XB1.2.1 ? PC1.2 0x00B0686C PC1.1 0x00AC82F4 PC1.0 0x00AB2CF4 XB1.0 ? NiTAbstractPoolAllocator<unsigned int>::ms_uiBlockSize. Name src: OR PDB
    static UInt32 ms_uiBlockSize;
    // GLOBAL PC1.2.1 0x00B33EA8 XB1.2.1 ? PC1.2 0x00B33EA8 PC1.1 0x00AEEB5C PC1.0 0x00AD7EF4 XB1.0 ? NiTAbstractPoolAllocator<unsigned int>::ms_pkBlockHeader. Name src: OR PDB
    static AllocNode* ms_pkBlockHeader;
    // GLOBAL PC1.2.1 0x00B33EAC XB1.2.1 ? PC1.2 0x00B33EAC PC1.1 0x00AEEB58 PC1.0 0x00AD7EF0 XB1.0 ? NiTAbstractPoolAllocator<unsigned int>::ms_pkFreeMem. Name src: OR PDB
    static AllocNode* ms_pkFreeMem;
    // GLOBAL PC1.2.1 0x00B33F00 XB1.2.1 ? PC1.2 0x00B33F00 PC1.1 0x00AEEB80 PC1.0 0x00AD7F00 XB1.0 ? NiTAbstractPoolAllocator<unsigned int>::ms_kCriticalSection. Name src: OR PDB
    static NiCriticalSection ms_kCriticalSection;
};

#endif
