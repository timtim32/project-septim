// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/SpellItem.h).
#ifndef TESSHARED_SPELLITEM_H
#define TESSHARED_SPELLITEM_H

#include "Oblivion/AI/Actor.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"

// SPIT subrecord of a spell.
// Type location src: FNV PDB.
// CLASS SpellItemData. Name src: OR PDB
struct SpellItemData
{
    MagicSystem::SpellType iSpellType; // 00. Name src: OR PDB
    SInt32 iCostOverride;           // 04. Name src: OR PDB
    SkillLevel::Value eLevelOverride; // 08. Name src: OR PDB
    UInt8 iFlags;                   // 0C. Name src: OR PDB
};

// Spell, disease, power or ability (SPEL).
// Type location src: OR PDB.
// CLASS SpellItem. Name src: EXE
class SpellItem : public MagicItemForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class MagicItemForm; // the Xbox Save byte-swaps the data block in place (PDBs record no friends)
    friend class PlayerCharacter;
    friend class Actor;
    friend class MagicCaster;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum SpellFlag
    {
        COST_OVERRIDE = 1,
        ALWAYS_SUCCEEDS = 2,
        PC_STARTSPELL = 4,
        IMMUNE_TO_SILENCE = 8,
        IGNORE_LOS_CHECK = 16,
        IGNORE_RESISTANCE = 32,
        NO_ABSORB_REFLECT = 64,
        FORCE_TOUCH_EXPLODE = 128,
    };
    // FUNCTION PC1.2.1 0x0041D420 XB1.2.1 0x82131560 PC1.2 0x0041D240 PC1.1 0x0041BEE0 PC1.0 0x0041C070 XB1.0 ?.
    SpellItem();
    // Builds the spell given to the player by default.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041D4A0 XB1.2.1 0x82131950 PC1.2 0x0041D2C0 PC1.1 0x0041BF50 PC1.0 0x0041C0E0 XB1.0 ?.
    static SpellItem* CreateDefaultPlayerSpell();
    // Builds the paralysis spell of the Master Marksman perk.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041D590 XB1.2.1 0x82131A78 PC1.2 0x0041D3B0 PC1.1 0x0041C030 PC1.0 0x0041C1C0 XB1.0 ?.
    static SpellItem* CreateDefaultMarksmanParalyzeSpell();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041D3E0 XB1.2.1 0x82131BC0 PC1.2 0x0041D200 PC1.1 0x0041BE00 PC1.0 0x0041BF70 XB1.0 ?.
    virtual bool IgnoreResistance();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041D3F0 XB1.2.1 0x82131BD0 PC1.2 0x0041D210 PC1.1 0x0041BE10 PC1.0 0x0041BF80 XB1.0 ?.
    virtual bool GetNoAbsorbOrReflect();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041D320 XB1.2.1 0x821317C8 PC1.2 0x0041D140 PC1.1 0x0041BD50 PC1.0 0x0041BEC0 XB1.0 ?.
    virtual float GetCost(Actor* apCaster);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041D3C0 XB1.2.1 0x821318F8 PC1.2 0x0041D1E0 PC1.1 0x0041BDE0 PC1.0 0x0041BF50 XB1.0 ?.
    virtual SkillLevel::Value GetLevel();
    // Shared with EnchantmentItem.
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x00418FD0 XB1.2.1 ? PC1.2 F0x0041D030 PC1.1 F0x0041BE90 PC1.0 F0x0041C000 XB1.0 ?.
    virtual bool IsAutoCalc() { return !((data.iFlags & COST_OVERRIDE) ? true : false); }
    // Shared with EnchantmentItem.
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00418FE0 XB1.2.1 ? PC1.2 F0x0041D040 PC1.1 F0x00417F90 PC1.0 F0x0041C010 XB1.0 ?.
    virtual void SetAutoCalc(bool abValue)
    {
    if (!abValue)
        data.iFlags |= COST_OVERRIDE;
    else
        data.iFlags &= ~COST_OVERRIDE;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041D1B0 XB1.2.1 0x82131668 PC1.2 0x0041CF70 PC1.1 0x0041BC70 PC1.0 0x0041BDC0 XB1.0 ?.
    virtual void InitializeData();
    // FUNCTION PC1.2.1 0x0041D1D0 XB1.2.1 ? PC1.2 0x0041CFB0 PC1.1 0x0041BE20 PC1.0 0x0041BF90 XB1.0 ?.
    virtual ~SpellItem();
    MAGICITEM_OVERRIDES
private:

    SpellItemData data;               // 34. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFlagSet(SpellFlag aeFlag) { return (data.iFlags & aeFlag) != 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00418F10 XB1.2.1 ? PC1.2 0x0041CF90 PC1.1 F0x00417D00 PC1.0 0x0041BDE0 XB1.0 ?.
    virtual void ClearData();
#ifdef XENON
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8212CEC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Endian();
#endif
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041D250 XB1.2.1 0x82131BE0 PC1.2 0x0041D060 PC1.1 0x0041BEA0 PC1.0 0x0041C030 XB1.0 ?.
inline CHUNK_ID SpellItem::GetChunkID()
{
    return (CHUNK_ID)('S' | ('P' << 8) | ('I' << 16) | ('T' << 24));
}

#endif
