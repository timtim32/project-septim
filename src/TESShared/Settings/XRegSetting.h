// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Settings/XRegSetting.h).
#ifndef TESSHARED_SETTINGS_XREGSETTING_H
#define TESSHARED_SETTINGS_XREGSETTING_H

#include "TESShared/Settings/Setting.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS RegSettingCollection. Name src: EXE
class RegSettingCollection : public SettingCollectionList<Setting >
{
public:
    // Name & args src: OR PDB.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004A1670 PC1.0 0x004A17C0 XB1.0 ? RegSettingCollection::RegSettingCollection.
    // FUNCTION PC1.2.1 0x004A8E50 XB1.2.1 0x821D8260 PC1.2 0x004A8BC0 PC1.1 0x004A1690 PC1.0 0x004A17E0 XB1.0 ?.
    virtual UInt32 GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004A8BC0 XB1.2.1 - PC1.2 0x004A8930 PC1.1 0x004A1400 PC1.0 0x004A1550 XB1.0 -.
    virtual bool WriteSetting(Setting& apSetting);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004A8D20 XB1.2.1 - PC1.2 0x004A8A90 PC1.1 0x004A14F0 PC1.0 0x004A1640 XB1.0 -.
    virtual bool ReadSetting(Setting& apSetting);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004A8C90 XB1.2.1 - PC1.2 0x004A8A00 PC1.1 0x004A1610 PC1.0 0x004A1760 XB1.0 -.
    virtual bool Open(bool create);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A8CF0 XB1.2.1 - PC1.2 0x004A8A60 PC1.1 0x004A14C0 PC1.0 0x004A1610 XB1.0 -.
    virtual bool Close();
};

// GLOBAL PC1.2.1 0x00B07D28 XB1.2.1 ? PC1.2 0x00B07D28 PC1.1 0x00AF1A08 PC1.0 0x00AD9ED8 XB1.0 ?. Name src: inferred
extern RegSettingCollection g_kRegSettingCollection;

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <>
inline SettingT<RegSettingCollection>::SettingT(const char* apName, float afValue)
    : Setting(apName, afValue)
{
    (&g_kRegSettingCollection)->SettingCollectionList<Setting>::Add(this);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <>
inline SettingT<RegSettingCollection>::SettingT(const char* apName, SInt32 aiValue)
    : Setting(apName, (UInt32)aiValue)
{
    (&g_kRegSettingCollection)->SettingCollectionList<Setting>::Add(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004320F0 PC1.0 0x004321A0 XB1.0 ?.
template <>
inline SettingT<RegSettingCollection>::SettingT(const char* apName, const char* apValue)
#ifdef VIBLIVION
    : Setting(apName, apValue)
#else
    : Setting(apName, (UInt32)(uintptr_t)apValue)
#endif
{
    (&g_kRegSettingCollection)->SettingCollectionList<Setting>::Add(this);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00431F20 PC1.0 0x00431FD0 XB1.0 ?.
template <>
inline SettingT<RegSettingCollection>::~SettingT() throw()
{
    (&g_kRegSettingCollection)->SettingCollectionList<Setting>::Remove(this);
}

#endif
