// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/htl/hkstringmap.h).
// Typed front end over one hkStringMapBase member. Name src: TDU PDB.
#ifndef HK_SDK_COMMON_HKBASE_HTL_HKSTRINGMAP_H
#define HK_SDK_COMMON_HKBASE_HTL_HKSTRINGMAP_H
#include <hkbase/hkBase.h>
#include <hkbase/htl/hkStringMapBase.h>

// Type location src: FNV PDB.
// CLASS hkStringMap. Name src: TDU PDB
template <typename V>
class hkStringMap
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_BASE_CLASS, hkStringMap)
    HK_FORCE_INLINE hkStringMap() {}
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE ~hkStringMap() {}
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void insert(const char* key, V val) { m_map.insert(key, (hkUlong)val); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE Dummy* findKey(const char* key) const { return m_map.findKey(key); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool hasKey(const char* key) const { return m_map.hasKey(key); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE V getWithDefault(const char* key, V def) const { return (V)m_map.getWithDefault(key, (hkUlong)def); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifdef VIBLIVION  // V may be narrower than the 64-bit slot
    HK_FORCE_INLINE hkResult get(const char* key, V* out) const { hkUlong v; hkResult r = m_map.get(key, &v); if (r == HK_SUCCESS) *out = (V)v; return r; }
#else
    HK_FORCE_INLINE hkResult get(const char* key, V* out) const { return m_map.get(key, reinterpret_cast<hkUlong*>(out)); }
#endif
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkResult remove(const char* key) { return m_map.remove(key); }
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
    HK_FORCE_INLINE char* getKey(Dummy* it) const { return m_map.getKey(it); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE V getValue(Dummy* it) const { return (V)m_map.getValue(it); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setValue(Dummy* it, V val) { m_map.setValue(it, (hkUlong)val); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE Dummy* getNext(Dummy* it) const { return m_map.getNext(it); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool isValid(Dummy* it) const { return m_map.isValid(it); }

    hkStringMapBase m_map;  // +0x0. Name src: TDU PDB
};

#endif
