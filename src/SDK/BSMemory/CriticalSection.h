// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/BSMemory/CriticalSection.h).
#ifndef UNSORTED_CRITICALSECTION_H
#define UNSORTED_CRITICALSECTION_H

#ifndef VIBLIVION
#define _WIN32_WINNT 0x0400
#endif
#include "SDK/BSMemory/MemoryHeap.h"
#include <windows.h>

// Thin wrapper over a Win32 critical section.
// Enter/TryEnter take an unused argument (probably a debug owner name compiled out
// of release builds): both return with `ret 4`.
// CLASS BSCriticalSection. Name src: OR PDB
class __declspec(align(128)) BSCriticalSection
{
friend class MemoryHeap;
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void* operator new(size_t aSize) { return FormHeap_Allocate(aSize); }
    BSCriticalSection();
    ~BSCriticalSection();
    void Enter(const char* apDescription);
    bool TryEnter(const char* apDescription);
    void Leave();

#ifdef VIBLIVION
public:   // MemoryHeap reads the recursion count; clang does not apply the friend declaration here
#else
private:
#endif
    CRITICAL_SECTION CriticalSectionO; // 0x00. Name src: OR PDB
#ifdef XENON
    UInt8 dummyData[0x80 - sizeof(CRITICAL_SECTION)]; // pads the section to 0x80. Name src: OR PDB
#else
    UInt8 dummyData[0x68];             // 0x18 pads the section to 0x80. Name src: OR PDB
#endif
};

#endif
