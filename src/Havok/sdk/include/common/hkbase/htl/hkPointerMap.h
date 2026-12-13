// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/htl/hkPointerMap.h).
// Typed front end over one hkPointerMapBase<hkUlong> member. Name src: EXE.
#ifndef HK_SDK_COMMON_HKBASE_HTL_HKPOINTERMAP_H
#define HK_SDK_COMMON_HKBASE_HTL_HKPOINTERMAP_H
#include <hkbase/hkBase.h>
#include <hkbase/htl/hkPointerMapBase.h>

// Type location src: FNV PDB.
// CLASS hkPointerMap. Name src: EXE
template <typename K, typename V>
class hkPointerMap
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_BASE_CLASS, hkPointerMap)
    HK_FORCE_INLINE hkPointerMap() {}
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE ~hkPointerMap() {}
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void insert(K key, V val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE Dummy* findKey(K key) const { return m_map.findKey(hkUlong(key)); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool hasKey(K key) const { return m_map.hasKey(hkUlong(key)); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE V getWithDefault(K key, V def) const { return (V)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifdef VIBLIVION  // V may be narrower than the 64-bit slot
    HK_FORCE_INLINE hkResult get(K key, V* out) const { hkUlong v; hkResult r = m_map.get(hkUlong(key), &v); if (r == HK_SUCCESS) *out = (V)v; return r; }
#else
    HK_FORCE_INLINE hkResult get(K key, V* out) const { return m_map.get(hkUlong(key), reinterpret_cast<hkUlong*>(out)); }
#endif
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkResult remove(K key) { return m_map.remove(hkUlong(key)); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void remove(Dummy* it) { m_map.remove(it); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getSize() const { return m_map.getSize(); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool isOk() const { return m_map.isOk(); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE Dummy* getIterator() const { return m_map.getIterator(); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE K getKey(Dummy* it) const { return (K)m_map.getKey(it); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE V getValue(Dummy* it) const { return (V)m_map.getValue(it); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setValue(Dummy* it, V val) { m_map.setValue(it, hkUlong(val)); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE Dummy* getNext(Dummy* it) const { return m_map.getNext(it); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool isValid(Dummy* it) const { return m_map.isValid(it); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void clear() { m_map.clear(); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void reserve(int n) { m_map.reserve(n); }

    hkPointerMapBase<hkUlong> m_map;  // +0x0. Name src: OR PDB
};

#endif
