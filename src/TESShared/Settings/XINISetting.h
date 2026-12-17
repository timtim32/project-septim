// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Settings/XINISetting.h).
#ifndef TESSHARED_XINISETTING_H
#define TESSHARED_XINISETTING_H

#include "TESShared/Settings/Setting.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS INISettingCollection. Name src: EXE
class INISettingCollection : public SettingCollectionList<Setting >
{
public:
    // Name & args src: OR PDB.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004A1250 PC1.0 0x004A13A0 XB1.0 ? INISettingCollection::INISettingCollection.
    // FUNCTION PC1.2.1 F0x004A7CB0 XB1.2.1 ? PC1.2 F0x004A7AD0 PC1.1 F0x004A0600 PC1.0 F0x004A0760 XB1.0 ?.
    virtual bool Close();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A8B10 XB1.2.1 0x821D7A48 PC1.2 0x004A8880 PC1.1 0x004A1350 PC1.0 0x004A14A0 XB1.0 ?.
    virtual UInt32 GetViewerStrings(NiViewerStringsArray* apStringsA);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A85F0 XB1.2.1 0x821D7B18 PC1.2 0x004A8360 PC1.1 0x004A0D50 PC1.0 0x004A0EA0 XB1.0 ?.
    virtual bool WriteSetting(Setting& arSetting);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A8800 XB1.2.1 0x821D7CB8 PC1.2 0x004A8570 PC1.1 0x004A0F50 PC1.0 0x004A10A0 XB1.0 ?.
    virtual bool ReadSetting(Setting& arSetting);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A83B0 XB1.2.1 0x821D7F90 PC1.2 0x004A8120 PC1.1 0x004A0CB0 PC1.0 0x004A0E00 XB1.0 ?.
    virtual bool Open(bool create);
#ifdef VIBLIVION
    virtual bool WriteSettings();   // OBSE's SaveIni event and Original Oblivion's stored values around the write
#endif

    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004A8430 XB1.2.1 0x821D7FA0 PC1.2 0x004A81A0 PC1.1 0x004A0CC0 PC1.0 0x004A0E10 XB1.0 ?.
    static void MainKey(Setting& arSetting, char* apMainKey);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004A8480 XB1.2.1 0x821D8020 PC1.2 0x004A81F0 PC1.1 0x004A0D00 PC1.0 0x004A0E50 XB1.0 ?.
    static void SubKey(Setting& arSetting, char* apSubKey);
};

// Splits a packed color into its four channels.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A83F0 XB1.2.1 ? PC1.2 0x004A8160 PC1.1 0x004A0C70 PC1.0 0x004A0DC0 XB1.0 ?.
void GetRGBA(UInt32 color, UInt32* r, UInt32* g, UInt32* b, UInt32* a);
// Packs four color channels.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A83C0 XB1.2.1 ? PC1.2 0x004A8130 PC1.1 0x004A0C30 PC1.0 0x004A0D80 XB1.0 ?.
UInt32 MakeRGBA(UInt32 r, UInt32 g, UInt32 b, UInt32 a);

// Name src: OR PDB
// FUNCTION PC1.2.1 0x00404850 XB1.2.1 ? PC1.2 0x00404860 PC1.1 0x00404330 PC1.0 0x00404290 XB1.0 ?.
template <>
inline SettingT<INISettingCollection>::SettingT(const char* apName, float afValue)
    : Setting(apName, afValue)
{
    (&SettingT<INISettingCollection>::stCollection)->SettingCollectionList<Setting>::Add(this);
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00404390 PC1.0 0x004042F0 XB1.0 ?.
template <>
inline SettingT<INISettingCollection>::SettingT(const char* apName, bool abValue)
    : Setting(apName, abValue)
{
    (&SettingT<INISettingCollection>::stCollection)->SettingCollectionList<Setting>::Add(this);
}
#endif

// FUNCTION PC1.2.1 0x00444060 XB1.2.1 ? PC1.2 0x00444300 PC1.1 0x004415A0 PC1.0 0x00441630 XB1.0 ?.
template <>
inline SettingT<INISettingCollection>::SettingT(const char* apName, SInt32 aiValue)
    : Setting(apName, (UInt32)aiValue)
{
    (&SettingT<INISettingCollection>::stCollection)->SettingCollectionList<Setting>::Add(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0040D010 PC1.0 0x0040D140 XB1.0 ?.
template <>
inline SettingT<INISettingCollection>::SettingT(const char* apName, const char* apValue)
#ifdef VIBLIVION
    : Setting(apName, apValue)
#else
    : Setting(apName, (UInt32)(uintptr_t)apValue)
#endif
{
    (&SettingT<INISettingCollection>::stCollection)->SettingCollectionList<Setting>::Add(this);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00404290 PC1.0 0x004041F0 XB1.0 ?.
template <>
inline SettingT<INISettingCollection>::~SettingT() throw()
{
    (&SettingT<INISettingCollection>::stCollection)->SettingCollectionList<Setting>::Remove(this);
}

// Collection of the HIT, QUADHIT and DEFAULT blend settings. Declared as raw storage.
// Settings read from the registry key. Declared as raw storage.

#include "TESShared/Settings/XINISetting.h"
#include "Types.h"

#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
// Type location src: OR PDB.
// CLASS LipSynchroSettingCollection. Name src: EXE
class LipSynchroSettingCollection : public INISettingCollection
{
};
#endif

// Name src: inferred.
// FUNCTION PC1.2.1 0x00404940 XB1.2.1 - PC1.2 0x0040495E PC1.1 0x00404AE0 PC1.0 0x00404AC0 XB1.0 -.
bool FindGameDisc();

#endif
