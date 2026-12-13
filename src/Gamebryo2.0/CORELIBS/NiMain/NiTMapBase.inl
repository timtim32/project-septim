// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.inl).
// Inline functions of NiTMapBase.h; included at its end, like Gamebryo's NiTMapBase.inl.

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Key> inline
bool NiTMapReplaceExistingKey<Key>::IsCopy(const void*, size_t)
{
    return true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiTMapReplaceExistingKey<const char*>::IsCopy(const void* map, size_t uiBaseSize)
{
    // fixed 0x10 was the x86 layout; on x64 it read the hash table pointer
    return *(reinterpret_cast<const bool*>(map) + uiBaseSize);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class Key, class Value> inline
NiTMapBase<Allocator, Key, Value>::NiTMapBase(UInt32 hashSize)
    : m_uiHashSize(hashSize), m_uiCount(0)
{
    m_ppkHashTable = new NiTMapItem<Key, Value>*[m_uiHashSize];
    memset(m_ppkHashTable, 0,
        m_uiHashSize * sizeof(NiTMapItem<Key, Value>*));
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class Key, class Value> inline
NiTMapBase<Allocator, Key, Value>::~NiTMapBase()
{
    RemoveAll();
    delete[] m_ppkHashTable;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class Key, class Value> inline
UInt32 NiTMapBase<Allocator, Key, Value>::GetCount() const
{
    return m_uiCount;
}

// Gamebryo keeps the count inside the allocator (m_kAllocator.m_uiCount); same storage.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class Key, class Value> inline
Allocator& NiTMapBase<Allocator, Key, Value>::PoolAllocator()
{
    return *reinterpret_cast<Allocator*>(&m_uiCount);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class Key, class Value> inline
bool NiTMapBase<Allocator, Key, Value>::IsEmpty() const
{
    return m_uiCount == 0;
}

// Name src: inferred. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82624AC0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template <class Allocator, class Key, class Value> inline
bool NiTMapBase<Allocator, Key, Value>::GetAt(Key key, Value& val) const
{
    const UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<Key, Value>* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            val = pkItem->m_val;
            return true;
        }
        pkItem = pkItem->m_pkNext;
    }
    return false;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class Key, class Value> inline
NiTMapIterator NiTMapBase<Allocator, Key, Value>::GetFirstPos() const
{
    for (UInt32 i = 0; i < m_uiHashSize; ++i)
        if (m_ppkHashTable[i])
            return m_ppkHashTable[i];
    return 0;
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82602F78 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 0x8246D690 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template <class Allocator, class Key, class Value> inline
void NiTMapBase<Allocator, Key, Value>::GetNext(NiTMapIterator& pos, Key& key, Value& val) const
{
    NiTMapItem<Key, Value>* item =
        static_cast<NiTMapItem<Key, Value>*>(pos);
    key = item->m_key;
    val = item->m_val;
    if (item->m_pkNext)
    {
        pos = item->m_pkNext;
        return;
    }
    UInt32 bucket = KeyToHashIndex(item->m_key) + 1;
    while (bucket < m_uiHashSize)
    {
        NiTMapItem<Key, Value>* next = m_ppkHashTable[bucket];
        if (next)
        {
            pos = next;
            return;
        }
        ++bucket;
    }
    pos = 0;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00412D30 XB1.2.1 0x8260A700 PC1.2 0x00584350 PC1.1 F0x00676DF0 PC1.0 F0x006E3B90 XB1.0 ?.
template <class Allocator, class Key, class Value> inline
void NiTMapBase<Allocator, Key, Value>::SetAt(Key key, Value val)
{
    const UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<Key, Value>* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            if (NiTMapReplaceExistingKey<Key>::IN_PLACE)
            {
                if (!NiTMapReplaceExistingKey<Key>::IsCopy(this, sizeof(*this)))
                    pkItem->m_key = key;
                pkItem->m_val = val;
            }
            else
            {
                ClearValue(pkItem);
                SetValue(pkItem, key, val);
            }
            return;
        }
        pkItem = pkItem->m_pkNext;
    }
    pkItem = NewItem();
    SetValue(pkItem, key, val);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    ++m_uiCount;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class Key, class Value> inline
void NiTMapBase<Allocator, Key, Value>::RemoveAll()
{
    for (UInt32 i = 0; i < m_uiHashSize; i++)
    {
        while (m_ppkHashTable[i])
        {
            NiTMapItem<Key, Value>* pkSave = m_ppkHashTable[i];
            m_ppkHashTable[i] = m_ppkHashTable[i]->m_pkNext;
            ClearValue(pkSave);
            DeleteItem(pkSave);
        }
    }
    m_uiCount = 0;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class Key, class Value> inline
bool NiTMapBase<Allocator, Key, Value>::RemoveAt(Key key)
{
    UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<Key, Value>* pkItem = m_ppkHashTable[uiIndex];
    if (pkItem) {
        if (IsKeysEqual(key, pkItem->m_key)) {
            m_ppkHashTable[uiIndex] = pkItem->m_pkNext;
            ClearValue(pkItem);
            DeleteItem(pkItem);
            --m_uiCount;
            return true;
        }
        NiTMapItem<Key, Value>* pkPrev = pkItem;
        pkItem = pkItem->m_pkNext;
        while (pkItem) {
            if (IsKeysEqual(key, pkItem->m_key)) {
                pkPrev->m_pkNext = pkItem->m_pkNext;
                ClearValue(pkItem);
                DeleteItem(pkItem);
                --m_uiCount;
                return true;
            }
            pkPrev = pkItem;
            pkItem = pkItem->m_pkNext;
        }
    }
    return false;
}

#ifdef VIBLIVION
template <bool Wide>
struct NiTMapHashWord
{
    template <class K>
    static inline UInt32 Mod(K key, UInt32 uiHashSize)
    {
        return (UInt32)key % uiHashSize;
    }
};
template <>
struct NiTMapHashWord<true>
{
    template <class K>
    static inline UInt32 Mod(K key, UInt32 uiHashSize)
    {
        return (UInt32)((uintptr_t)key % uiHashSize);
    }
};
#endif

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
// FUNCTION PC1.2.1 F0x006A9060 XB1.2.1 ? PC1.2 F0x008BCB00 PC1.1 F0x0084CC20 PC1.0 F0x00552C70 XB1.0 ?.
template <class Allocator, class Key, class Value> inline
UInt32 NiTMapBase<Allocator, Key, Value>::KeyToHashIndex(Key key) const
{
#ifdef VIBLIVION
    // Retail 1.2.0416 (0x006A9060) divides 32-bit keys unsigned (xor edx, edx; div dword ptr [ecx+4]).
    // Casting signed 32-bit int or enum keys through 64-bit uintptr_t sign-extends negative keys
    // (such as negative exterior cell grid coordinates), changing bucket placement and iteration order.
    return NiTMapHashWord<(sizeof(Key) > sizeof(UInt32))>::Mod(key, m_uiHashSize);
#else
    return (uintptr_t)key % m_uiHashSize;
#endif
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00763E80 XB1.2.1 ? PC1.2 F0x008F8640 PC1.1 F0x00499EE0 PC1.0 F0x00552C80 XB1.0 ?.
template <class Allocator, class Key, class Value> inline
bool NiTMapBase<Allocator, Key, Value>::IsKeysEqual(Key key1, Key key2) const
{
    return key1 == key2;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class Key, class Value> inline
void NiTMapBase<Allocator, Key, Value>::SetValue(NiTMapItem<Key, Value>* pkItem, Key key, Value val)
{
    pkItem->m_key = key;
    pkItem->m_val = val;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class Key, class Value> inline
void NiTMapBase<Allocator, Key, Value>::ClearValue(NiTMapItem<Key, Value>* pkItem)
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTMapBase<NiTPointerAllocator<unsigned int>, NiObject*, NiObject*>::NiTMapBase(UInt32 hashSize)
{
    m_kAllocator.m_uiCount = 0;
    m_uiHashSize = hashSize;
    m_ppkHashTable = new NiTMapItem<NiObject*, NiObject*>*[m_uiHashSize];
    memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(NiTMapItem<NiObject*, NiObject*>*));
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTMapBase<NiTPointerAllocator<unsigned int>, NiObject*, NiObject*>::~NiTMapBase()
{
    RemoveAll();
    operator delete(m_ppkHashTable);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0055E000 XB1.2.1 0x82236008 PC1.2 0x004E8670 PC1.1 0x00469F90 PC1.0 0x006E0F60 XB1.0 ?.
inline bool NiTMapBase<NiTPointerAllocator<unsigned int>, NiObject*, NiObject*>::GetAt(NiObject* key, NiObject*& val) const
{
    UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<NiObject*, NiObject*>* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            val = pkItem->m_val;
            return true;
        }
        pkItem = pkItem->m_pkNext;
    }
    return false;
}

// Gamebryo 2.3.0.1 NiTMapBase(hashSize).
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTMapBase<NiTPointerAllocator<unsigned int>, const NiObject*, unsigned int>::NiTMapBase(UInt32 hashSize)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    m_uiHashSize = hashSize;
    m_kAllocator.m_uiCount = 0;
#else
    m_kAllocator.m_uiCount = 0;
    m_uiHashSize = hashSize;
#endif
    m_ppkHashTable = new NiTMapItem<const NiObject*, unsigned int>*[m_uiHashSize];
    memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(NiTMapItem<const NiObject*, unsigned int>*));
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTMapBase<NiTPointerAllocator<unsigned int>, const NiObject*, unsigned int>::~NiTMapBase()
{
    RemoveAll();
    operator delete(m_ppkHashTable);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0055E000 XB1.2.1 0x82236008 PC1.2 0x004E8670 PC1.1 0x00469F90 PC1.0 0x006E0F60 XB1.0 ?.
inline bool NiTMapBase<NiTPointerAllocator<unsigned int>, const NiObject*, unsigned int>::GetAt(
    const NiObject* key, UInt32& value) const
{
    UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<const NiObject*, unsigned int>* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            value = pkItem->m_val;
            return true;
        }
        pkItem = pkItem->m_pkNext;
    }
    return false;
}
