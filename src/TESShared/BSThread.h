// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSThread.h).
#ifndef GAMEBRYO_SUPPORT_BSTHREAD_H
#define GAMEBRYO_SUPPORT_BSTHREAD_H

#ifndef VIBLIVION
#define _WIN32_WINNT 0x0400
#endif
#include "Types.h"
#include "Port/Win32.h"

class BSCriticalSection;

// Bethesda's Win32 worker-thread owner. The virtual entry point receives the
// thread object as its first explicit argument from the shared trampoline.
// Type location src: OR PDB.
// CLASS BSThread. Name src: EXE
class BSThread
{
public:
    // FUNCTION PC1.2.1 0x0047CEA0 XB1.2.1 0x821A8A68 PC1.2 0x0047CCE0 PC1.1 0x00475C20 PC1.0 0x00475CB0 XB1.0 ?.
    BSThread();
    // FUNCTION PC1.2.1 0x0047D0B0 XB1.2.1 ? PC1.2 0x0047CEE0 PC1.1 0x00475DD0 PC1.0 0x00475E60 XB1.0 ?.
    virtual ~BSThread();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual UInt32 __stdcall BSThreadProc(void* argument);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0047CFD0 XB1.2.1 0x821A8BD8 PC1.2 0x0047CE00 PC1.1 0x00475D20 PC1.0 0x00475DB0 XB1.0 ?.
    void BSInitializeThread();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0047CF50 XB1.2.1 0x821A8C50 PC1.2 0x0047CD90 PC1.1 0x00475CB0 PC1.0 0x00475D40 XB1.0 ?.
    void BSResumeThread();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    void SetThreadPriority(SInt32 priority);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047CFA0 XB1.2.1 ? PC1.2 0x0047CDE0 PC1.1 0x00475D00 PC1.0 0x00475D90 XB1.0 ?.
    void SetName(const char* apName);

    BSCriticalSection* pCriticalSection;          // 04. Name src: OR PDB
protected:
    HANDLE m_ThreadHandle;                   // 08. Name src: OR PDB
    HANDLE m_ParentHandle;              // 0C. Name src: OR PDB
    DWORD m_ThreadID;                 // 10. Name src: OR PDB
    DWORD m_ParentID;            // 14. Name src: OR PDB
    bool bThreadIsActive;                // 18. Name src: OR PDB
public:
    UInt8 pad19[3];  // Name src: inferred

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0047D060 XB1.2.1 0x821A8B38 PC1.2 0x0047CE90 PC1.1 0x00475D70 PC1.0 0x00475E00 XB1.0 ?.
    void BSExitThread();
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DWORD GetThreadID() { return m_ThreadID; }
};

#endif
