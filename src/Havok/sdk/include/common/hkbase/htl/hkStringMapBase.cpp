// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/htl/hkstringmapbase.h).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/htl/hkStringMapBase.h>
#include <hkbase/string/hkString.h>


// 31-multiplier string hash, top bit cleared.
// Name src: Havok 5.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE hkUlong stringHash(const char* key)
{
    hkUlong hash = 0;
    for (int i = 0; key[i] != 0; ++i)
    {
        hash = 31 * hash + key[i];
    }
    return hash & (hkUlong(-1)>>1); // reserve -1 for empty
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00942960 XB1.2.1 ? PC1.2 0x0079ACD0 PC1.1 0x008358C0 PC1.0 0x00835800 XB1.0 ?.
Dummy* hkStringMapBase::getIterator() const
{
    int i = 0;
    while (i <= m_hashMod && m_elem[i] == (hkUlong)-1)
    {
        i++;
    }
    return (Dummy*)i;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00942980 XB1.2.1 ? PC1.2 0x0079AD10 PC1.1 0x00835900 PC1.0 0x00835820 XB1.0 ?.
void hkStringMapBase::setValue(Dummy* it, hkUlong value)
{
    m_elem[(int)it + m_hashMod * 2 + 2] = value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009429A0 XB1.2.1 ? PC1.2 0x0079AD30 PC1.1 0x00835920 PC1.0 0x00835840 XB1.0 ?.
Dummy* hkStringMapBase::getNext(Dummy* it) const
{
    int i = (int)it + 1;
    while (i <= m_hashMod && m_elem[i] == (hkUlong)-1)
    {
        i++;
    }
    return (Dummy*)i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00942BB0 XB1.2.1 ? PC1.2 0x0079AF40 PC1.1 0x00835B50 PC1.0 0x00835A50 XB1.0 ?.
hkStringMapBase::~hkStringMapBase()
{
#ifdef VIBLIVION
    hkMemory::getInstance().deallocateChunk(m_elem, (m_hashMod + 1) * 3 * sizeof(hkUlong), HK_MEMORY_CLASS_ARRAY);
#else
    hkMemory::getInstance().deallocateChunk(m_elem, (m_hashMod + 1) * 12, HK_MEMORY_CLASS_ARRAY);
#endif
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009429D0 XB1.2.1 0x8286D190 PC1.2 0x0079AD60 PC1.1 0x00835970 PC1.0 0x00835870 XB1.0 ?.
void hkStringMapBase::insert(const char* key, hkUlong value)
{
    hkUlong hash = stringHash(key);
    if ((m_numElems + m_numElems) > m_hashMod)
    {
        resizeTable(m_hashMod + m_hashMod + 2);
    }
    hkUlong i = hash & m_hashMod;
    while (1)
    {
        if (m_elem[i] == (hkUlong)-1)
        {
            m_numElems += 1;
            break;
        }
        else if ((m_elem[i] != hash) || (hkString::strCmp(key, reinterpret_cast<const char*>(m_elem[i + m_hashMod + 1])) != 0))
        {
            i = (i + 1) & m_hashMod;
        }
        else
        {
            break;
        }
    }
    m_elem[i] = hash;
    m_elem[i + m_hashMod + 1] = reinterpret_cast<hkUlong>(key);
    m_elem[i + m_hashMod + m_hashMod + 2] = value;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00942A80 XB1.2.1 0x8286D2B0 PC1.2 0x0079AE10 PC1.1 0x00835A20 PC1.0 0x00835920 XB1.0 ?.
Dummy* hkStringMapBase::findKey(const char* key) const
{
    hkUlong hash = stringHash(key);
    hkUlong i = hash & m_hashMod;
    while (m_elem[i] != (hkUlong)-1)
    {
        if (m_elem[i] == hash && hkString::strCmp(key, (const char*)m_elem[m_hashMod + i + 1]) == 0)
        {
            return (Dummy*)i;
        }
        i = (i + 1) & m_hashMod;
    }
    return (Dummy*)(m_hashMod + 1);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00942BD0 XB1.2.1 0x8286D4C8 PC1.2 0x0079AF60 PC1.1 0x00835B70 PC1.0 0x00835A70 XB1.0 ?.
void hkStringMapBase::resizeTable(int newCapacity)
{
    const int oldCapacity = m_hashMod + 1;
    hkUlong* oldElements = m_elem;
    m_elem = static_cast<hkUlong*>(hkMemory::getInstance().allocateChunk(newCapacity * 3 * sizeof(hkUlong), HK_MEMORY_CLASS_ARRAY));
    hkString::memSet(m_elem, 0xff, sizeof(hkUlong) * newCapacity);
    m_numElems = 0;
    m_hashMod = newCapacity - 1;
    for (int i = 0; i < oldCapacity; ++i)
    {
        if (oldElements[i] != (hkUlong)-1)
        {
            insert(reinterpret_cast<char*>(oldElements[i + oldCapacity]), oldElements[i + oldCapacity + oldCapacity]);
        }
    }
    hkMemory::getInstance().deallocateChunk(oldElements, oldCapacity * 3 * sizeof(hkUlong), HK_MEMORY_CLASS_ARRAY);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00942B40 XB1.2.1 0x8286D3F8 PC1.2 0x0079AED0 PC1.1 0x00835AE0 PC1.0 0x008359E0 XB1.0 ?.
hkUlong hkStringMapBase::getWithDefault(const char* key, hkUlong def) const
{
    hkUlong result = def;
    int i = (int)(hkUlong)findKey(key);
    if (i <= m_hashMod)
    {
        result = m_elem[2 + i + m_hashMod + m_hashMod];
    }
    return result;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00942B00 XB1.2.1 ? PC1.2 0x0079AE90 PC1.1 0x00835AA0 PC1.0 0x008359A0 XB1.0 ?.
hkResult hkStringMapBase::get(const char* key, hkUlong* out) const
{
    int i = (int)(hkUlong)findKey(key);
    if (i <= m_hashMod)
    {
        *out = m_elem[2 + i + m_hashMod + m_hashMod];
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00942B70 XB1.2.1 0x8286D428 PC1.2 0x0079AF00 PC1.1 0x00835B10 PC1.0 0x00835A10 XB1.0 ?.
hkStringMapBase::hkStringMapBase()
{
    const int initialCapacity = 16;
    m_elem = static_cast<hkUlong*>(hkMemory::getInstance().allocateChunk(initialCapacity * 3 * sizeof(hkUlong), HK_MEMORY_CLASS_ARRAY));
    hkString::memSet(m_elem, 0xff, initialCapacity * sizeof(hkUlong));
    m_numElems = 0;
    m_hashMod = initialCapacity - 1;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008B0D30 XB1.2.1 ? PC1.2 0x0079ACF0 PC1.1 0x008358E0 PC1.0 F0x00758580 XB1.0 ?.
char* hkStringMapBase::getKey(Dummy* it) const
{
	return (char*)m_elem[m_hashMod + (int)it + 1];
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008B0D80 XB1.2.1 ? PC1.2 F0x00709220 PC1.1 0x00835950 PC1.0 F0x00758640 XB1.0 ?.
hkBool hkStringMapBase::isValid(Dummy* it) const
{
	return (int)it <= m_hashMod;
}
