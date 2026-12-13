// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/multithreaded/hkCriticalSection.h).
#ifndef HK_SDK_COMMON_HKBASE_MULTITHREADED_HKCRITICALSECTION_H
#define HK_SDK_COMMON_HKBASE_MULTITHREADED_HKCRITICALSECTION_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef _WIN32_WINNT
#ifndef VIBLIVION
#define _WIN32_WINNT 0x0403  /* InitializeCriticalSectionAndSpinCount (the VC8 SDK headers gate it) */
#endif
#endif
#include <windows.h>
#include <hkbase/baseobject/hkReferencedObject.h>

// Type location src: FNV PDB.
// CLASS hkCriticalSection. Name src: TDU PDB
class hkCriticalSection
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_BASE_CLASS, hkCriticalSection)
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCriticalSection(int spinCount = 0);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE ~hkCriticalSection();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A7720 XB1.2.1 0x827B30B8 PC1.2 0x006FFAB0 PC1.1 0x0074B880 PC1.0 0x0074B920 XB1.0 ?.
    inline void enter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void leave();
    // Thread-local: time contended enters with a "CriticalLock" timer.
    static __declspec(thread) int m_timeLocks;
    CRITICAL_SECTION m_section;  // +0x0. Name src: OR PDB
};


#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/multithreaded/hkCriticalSection.inl>

#endif
