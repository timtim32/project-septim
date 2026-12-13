// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSound.h).
#ifndef TESSHARED_TESSOUND_H
#define TESSHARED_TESSOUND_H

#include "TESShared/TESActorBase.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESSoundFile.h"

// Sound (SOUN). Names follow xOBSE.
// Type location src: OR PDB.
// CLASS TESSound. Name src: EXE
class TESSound : public TESBoundAnimObject, public TESSoundFile
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // GLOBAL PC1.2.1 0x00B36218 XB1.2.1 ? PC1.2 0x00B36218 PC1.1 0x00AF41B0 PC1.0 0x00ADBA70 XB1.0 ?. Name src: OR PDB
    static TESSound* pFootSounds[25];
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual NiAVObject* Clone3D(TESObjectREFR* apRequester);
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum FOOT_SOUNDS
    {
        FT_DIRT = 0,
        FT_GRASS = 1,
        FT_METAL = 2,
        FT_STONE = 3,
        FT_WATER = 4,
        FT_WOOD = 5,
        FT_SNOW = 6,
        FT_HEAVY = 7,
        FT_LIGHT = 8,
        FT_EARTH_JUMP = 9,
        FT_GRASS_JUMP = 10,
        FT_METAL_JUMP = 11,
        FT_STONE_JUMP = 12,
        FT_WATER_JUMP = 13,
        FT_WOOD_JUMP = 14,
        FT_SNOW_JUMP = 15,
        FT_EARTH_SNEAK = 16,
        FT_GRASS_SNEAK = 17,
        FT_METAL_SNEAK = 18,
        FT_STONE_SNEAK = 19,
        FT_WATER_SNEAK = 20,
        FT_WOOD_SNEAK = 21,
        FT_SNOW_SNEAK = 22,
        FT_HEAVY_SNEAK = 23,
        FT_LIGHT_SNEAK = 24,
        FOOT_SOUND_COUNT = 25,
    };
    // FUNCTION PC1.2.1 0x00517F40 XB1.2.1 0x82265928 PC1.2 0x005181A0 PC1.1 0x0050D250 PC1.0 0x0050D710 XB1.0 ?.
    TESSound();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00517C60 XB1.2.1 0x82265A80 PC1.2 0x00517EC0 PC1.1 0x0050CEC0 PC1.0 0x0050D360 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00517BA0 XB1.2.1 0x82265AF8 PC1.2 0x00517E00 PC1.1 0x0050CF10 PC1.0 0x0050D3B0 XB1.0 ?.
    virtual bool Compare(TESForm* apCompare);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00517C30 XB1.2.1 0x82265C08 PC1.2 0x00517E90 PC1.1 0x0050CFA0 PC1.0 0x0050D440 XB1.0 ?.
    virtual void Save();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00517C10 XB1.2.1 0x82265BE0 PC1.2 0x00517E70 PC1.1 0x0050CF80 PC1.0 0x0050D420 XB1.0 ?.
    virtual void InitializeData();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00517EA0 XB1.2.1 0x82267610 PC1.2 0x00518100 PC1.1 0x0050D230 PC1.0 0x0050D6F0 XB1.0 ?.
    virtual bool SetFormEditorID(const char* apEditorID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00517EC0 XB1.2.1 0x82267640 PC1.2 0x00518120 PC1.1 0x0050D220 PC1.0 0x0050D6E0 XB1.0 ?.
    virtual const char* GetFormEditorID();
    // FUNCTION PC1.2.1 0x00517E00 XB1.2.1 ? PC1.2 0x00518060 PC1.1 0x0050D190 PC1.0 0x0050D650 XB1.0 ?.
    virtual ~TESSound();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00517CB0 XB1.2.1 0x82265CE0 PC1.2 0x00517F10 PC1.1 0x0050CFD0 PC1.0 0x0050D470 XB1.0 ?.
    virtual bool Load(TESFile* apFile);

private:
    BSStringT<char> cFormEditorID;             // 30. Name src: OR PDB
public:
    // SNDD subrecord of older files.
    // Type location src: FNV PDB.
    // CLASS TESSound::SOUND_DATA. Name src: OR PDB
    struct SOUND_DATA
    {
        UInt8 iMin;                 // 00. Name src: OR PDB
        UInt8 iMax;                 // 01. Name src: OR PDB
        char iPitch;                // 02. Name src: OR PDB
        UInt8 iPadding1;                // 03. Name src: FNV PDB
        UInt32 iFlags;              // 04. Name src: OR PDB
    };
    // SNDX subrecord.
    // Type location src: FNV PDB.
    // CLASS TESSound::SOUND_DATA2. Name src: OR PDB
    struct SOUND_DATA2
    {
        UInt8 iMin;                 // 00. Name src: OR PDB
        UInt8 iMax;                 // 01. Name src: OR PDB
        char iPitch;                // 02. Name src: OR PDB
        UInt8 iPadding1;            // 03. Name src: inferred
        UInt32 iFlags;              // 04. Name src: OR PDB
        UInt16 iAttenuation;        // 08. Name src: OR PDB
        UInt16 iTimeConstraints;    // 0A start time in the low byte, end time in the high byte. Name src: OR PDB
    };

private:
    SOUND_DATA2 data;               // 38. Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetFilename() { return cSoundFile.m_data; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetStartTime() { return (UInt8)data.iTimeConstraints; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetEndTime() { return (UInt8)(data.iTimeConstraints >> 8); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const SOUND_DATA2& GetData() const { return data; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00518000 XB1.2.1 0x82265EE8 PC1.2 0x00518260 PC1.1 0x0050D300 PC1.0 0x0050D7C0 XB1.0 ?.
    static void GenerateDefaultObjects();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void UnClone3D(TESObjectREFR* pRequester);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00517ED0 XB1.2.1 ? PC1.2 0x00518130 PC1.1 0x0050D120 PC1.0 0x0050D5C0 XB1.0 ?.
    static TESSound* FindSoundByFilename(const char* apFilename);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00517EC0 XB1.2.1 0x82267640 PC1.2 0x00518120 PC1.1 0x0050D220 PC1.0 0x0050D6E0 XB1.0 ?.
inline const char* TESSound::GetFormEditorID()
{
    return cFormEditorID.c_str();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00517EA0 XB1.2.1 0x82267610 PC1.2 0x00518100 PC1.1 0x0050D230 PC1.0 0x0050D6F0 XB1.0 ?.
inline bool TESSound::SetFormEditorID(const char* apEditorID)
{
    cFormEditorID.Set(apEditorID, 0);
    return true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00517DD0 XB1.2.1 ? PC1.2 0x00518030 PC1.1 0x0050D0F0 PC1.0 0x0050D590 XB1.0 ?.
float GetCombatSoundWeaponPct();
// Name src: inferred.
// FUNCTION PC1.2.1 0x00517DE0 XB1.2.1 ? PC1.2 0x00518040 PC1.1 0x0050D100 PC1.0 0x0050D5A0 XB1.0 ?.
float GetCombatSoundArmorPct();
// Name src: inferred.
// FUNCTION PC1.2.1 0x00517DF0 XB1.2.1 ? PC1.2 0x00518050 PC1.1 0x0050D110 PC1.0 0x0050D5B0 XB1.0 ?.
float GetCombatSoundFleshPct();

#endif
