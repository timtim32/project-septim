// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/memory/hkmemory.h).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkbase/stream/hkOstream.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A70C0 XB1.2.1 0x827B12F0 PC1.2 0x006FF450 PC1.1 0x00744D20 PC1.0 0x00744E10 XB1.0 ?.
int hkMemory::getAllocatedSize(int nbytes)
{
    if (nbytes > 16)
        return ((nbytes + 15) & ~15) + 16;

    return nbytes + 8;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
hkBool hkMemory::isOk() const
{
    return true;
}

// FUNCTION PC1.2.1 0x00889450 XB1.2.1 ? PC1.2 F0x006E2920 PC1.1 0x006F41D0 PC1.0 0x006F43F0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A7060 XB1.2.1 ? PC1.2 0x006FF3F0 PC1.1 0x00744CC0 PC1.0 0x00744DB0 XB1.0 ?.
hkMemory::hkMemory()
{
    m_referenceCount = 1;
    m_memoryStatistics.m_numSysAllocs = 0;
    m_memoryStatistics.m_sysAllocsSize = 0;
    m_memoryStatistics.m_sysAllocsHighMark = 0;
    m_memoryStatistics.m_numPages = 0;
    m_memoryStatistics.m_sizeOfPage = 0;
    m_memoryStatistics.m_pageOverhead = 0;
    m_memoryStatistics.m_pageMemoryUsed = 0;
    m_memoryState = MEMORY_STATE_OK;
    m_criticalMemoryLimit = 0x7fffffff;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A7130 XB1.2.1 ? PC1.2 0x006FF4C0 PC1.1 0x00744D80 PC1.0 0x00744E70 XB1.0 ?.
void* hkMemory::allocateChunkByRow(int row, HK_MEMORY_CLASS cl)
{
	return allocateChunk(hkThreadMemory::getInstance().rowToSize(row), cl);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A7170 XB1.2.1 0x827B13E0 PC1.2 0x006FF500 PC1.1 0x00744DC0 PC1.0 0x00744EB0 XB1.0 ?.
void hkMemory::deallocateChunkByRow(void* p, int row, HK_MEMORY_CLASS cl)
{
	deallocateChunk(p, hkThreadMemory::getInstance().rowToSize(row), cl);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A70E0 XB1.2.1 ? PC1.2 0x006FF470 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool hkMemory::isAllocateChunkByRowSupported()
{
    return false;
}

// GLOBAL PC1.2.1 0x00BA7D98 XB1.2.1 0x82AEC234 PC1.2 0x00B9C798 PC1.1 0x00B630E8 PC1.0 0x00B49468 XB1.0 ?. Name src: OR PDB
hkMemory* hkMemory::s_instance;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A70F0 XB1.2.1 0x827B1310 PC1.2 0x006FF480 PC1.1 0x00744D40 PC1.0 0x00744E30 XB1.0 ?.
void HK_CALL hkMemory::replaceInstance(hkMemory* m)
{
    if (m)
    {
        m->addReference();
    }
    if (s_instance)
    {
        s_instance->removeReference();
    }
    s_instance = m;
}

#ifdef VIBLIVION
#include <malloc.h>
#else
extern "C" void* HK_CALL _aligned_malloc(unsigned int size, unsigned int alignment);
extern "C" void HK_CALL _aligned_free(void* p);
#endif

// Default system allocation hooks.
// Name src: TDU map.
// FUNCTION PC1.2.1 0x008A70A0 XB1.2.1 ? PC1.2 0x006FF430 PC1.1 0x00744D00 PC1.0 0x00744DF0 XB1.0 ?.
void* HK_CALL hkWindowsMalloc(int size, int align)
{
	return _aligned_malloc(size, align);
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008A70B0 XB1.2.1 ? PC1.2 0x006FF440 PC1.1 0x00744D10 PC1.0 0x00744E00 XB1.0 ?.
void HK_CALL hkWindowsFree(void* p)
{
	_aligned_free(p);
}

typedef void* (HK_CALL* hkWindowsAllocFunc)(int, int);

// GLOBAL PC1.2.1 0x00B2EB04 XB1.2.1 ? PC1.2 0x00B2491C PC1.1 0x00AE6464 PC1.0 0x00AD0E54 XB1.0 ?. Name src: inferred
hkWindowsAllocFunc g_pfHavokAlloc = hkWindowsMalloc;
// GLOBAL PC1.2.1 0x00B2EB08 XB1.2.1 ? PC1.2 0x00B24920 PC1.1 0x00AE6468 PC1.0 0x00AD0E58 XB1.0 ?. Name src: inferred
void (HK_CALL* g_pfHavokFree)(void*) = hkWindowsFree;
