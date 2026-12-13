// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h).
#ifndef GAMEBRYO_NITSTRINGMAP_H
#define GAMEBRYO_NITSTRINGMAP_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include <string.h>
#include "Types.h"

// Type location src: inferred.
// CLASS NiTStringTemplateMap. Name src: EXE
template <class Parent, class Value>
class NiTStringTemplateMap : public Parent
{
public:
    NiTStringTemplateMap(UInt32 hashSize = 37);
    NiTStringTemplateMap(UInt32 hashSize, bool copy);
    virtual ~NiTStringTemplateMap();

    void SetAt(const char* pcKey, Value val);
protected:
    virtual UInt32 KeyToHashIndex(const char* key) const;
    virtual bool IsKeysEqual(const char* lhs, const char* rhs) const;
    virtual void SetValue(NiTMapItem<const char*, Value>* item, const char* key, Value value);
    virtual void ClearValue(NiTMapItem<const char*, Value>* item);

public:
#if defined(VIBLIVION) && !defined(_WIN32)
    alignas(8)   // past the base's tail padding, which the Itanium ABI reuses: IsCopy reads it at sizeof(base)
#endif
    bool m_bCopy;  // Name src: Gamebryo 1.2.2.6
};

// CLASS NiTStringPointerMap. Name src: EXE
template <class Value>
class NiTStringPointerMap : public NiTStringTemplateMap<
    NiTPointerMap<const char*, Value>, Value>
{
public:
    NiTStringPointerMap(UInt32 hashSize = 37, bool copy = true);
};

// CLASS NiTStringMap. Name src: Gamebryo 1.2.2.6
template <class Value>
class NiTStringMap : public NiTStringTemplateMap<
    NiTMap<const char*, Value>, Value>
{
public:
    NiTStringMap(UInt32 hashSize = 37, bool copy = true);
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.inl"

#endif
