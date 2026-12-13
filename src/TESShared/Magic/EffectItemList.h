// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/EffectItemList.h).
#ifndef TESSHARED_MAGIC_EFFECTITEMLIST_H
#define TESSHARED_MAGIC_EFFECTITEMLIST_H

#include "TESShared/ActorValue.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/TESFullName.h"

// List of the effects of a spell, enchantment, potion or ingredient. Names
// follow xOBSE (obse/GameForms.h).
class TESFile;

// Rounds a value down.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00404F70 XB1.2.1 ? PC1.2 0x00404FA0 PC1.1 0x004047C0 PC1.0 0x00404610 XB1.0 ?.
inline float FloorValue(float value)
{
    float result = (float)(SInt32)value;
    return value - result >= 0.0f ? result : result - 1.0f;
}

// Magicka cost scaled by the caster's skill and luck.

// Skill actor value of a magic school.

class EffectItemList;
// Name src: inferred.
// FUNCTION PC1.2.1 0x00414C00 XB1.2.1 0x82127110 PC1.2 0x00414BD0 PC1.1 0x00414360 PC1.0 0x00414590 XB1.0 ?.
bool HasAnyEffectID(EffectItemList* apList, SInt32 aiCount, ...);

// Type location src: OR PDB.
// CLASS EffectItemList. Name src: EXE
class EffectItemList : public BSSimpleList<EffectItem*>
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // FUNCTION PC1.2.1 0x00414A00 XB1.2.1 ? PC1.2 0x004149D0 PC1.1 0x004140A0 PC1.0 0x004142D0 XB1.0 ?.
    EffectItemList();
    // Effect with the highest cost in a range.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004152C0 XB1.2.1 0x82127668 PC1.2 0x00415290 PC1.1 0x00414850 PC1.0 0x00414A80 XB1.0 ?.
    EffectItem* GetCostliestEffect(MagicSystem::Range aeRange, bool abAreaOnly);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00414B10 XB1.2.1 0x82126C90 PC1.2 0x00414AE0 PC1.1 0x004141B0 PC1.0 0x004143E0 XB1.0 ?.
    EffectItem* GetEffectItem(SInt32 aiIndex);
    // Whether an effect with the code and range is in the list.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00414F00 XB1.2.1 ? PC1.2 0x00414ED0 PC1.1 0x004142F0 PC1.0 0x00414520 XB1.0 ?.
    bool HasEffect(MagicSystem::EffectID aiEffectID, ActorValue::Index aiActorValue);
    // Name src: OR PDB
    bool HasEffect(EffectItem*);
    // Compares the effects with another list.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00414A70 XB1.2.1 0x82126AB8 PC1.2 0x00414A40 PC1.1 0x00414110 PC1.0 0x00414340 XB1.0 ?.
    bool Compare(EffectItemList* apOther);
    // Whether any effect is hostile.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004149F0 XB1.2.1 ? PC1.2 0x004149C0 PC1.1 0x00414090 PC1.0 0x004142C0 XB1.0 ?.
    bool IsHostile();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00414EB0 XB1.2.1 0x82126F80 PC1.2 0x00414E80 PC1.1 0x004142A0 PC1.0 0x004144D0 XB1.0 ?.
    bool CanBePoison();
    // Index of the effect in the list, or 0 with a warning.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00414D50 XB1.2.1 ? PC1.2 0x00414D20 PC1.1 0x00414920 PC1.0 0x00414B60 XB1.0 ?.
    UInt8 GetEffectItemIndex(EffectItem* apEffect);
    // Effect at an index, or 0 with a warning.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00414D80 XB1.2.1 ? PC1.2 0x00414D50 PC1.1 0x00414950 PC1.0 0x00414B90 XB1.0 ?.
    EffectItem* GetEffectItemByIndex(UInt8 index);
    
    // Writes the effect subrecords.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00414A20 XB1.2.1 0x821268D0 PC1.2 0x004149F0 PC1.1 0x004140C0 PC1.0 0x004142F0 XB1.0 ?.
    void Save();
    
    // Replaces the effects with copies of the other list's.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00414DC0 XB1.2.1 0x82126BE8 PC1.2 0x00414D90 PC1.1 0x00414990 PC1.0 0x00414BD0 XB1.0 ?.
    void Copy(EffectItemList* other);
    
    // Deletes every effect item and empties the list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00414C70 XB1.2.1 0x821273E0 PC1.2 0x00414C40 PC1.1 0x00414610 PC1.0 0x00414840 XB1.0 ?.
    void RemoveAllEffects();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddEffect(EffectItem* apEffect)
    {
        AddTail(apEffect);
        if (apEffect->IsHostile())
            iHostileCount++;
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00414BC0 XB1.2.1 0x82126E28 PC1.2 0x00414B90 PC1.1 0x00414260 PC1.0 0x00414490 XB1.0 ?.
    void RemoveEffect(EffectItem* apEffect);
    // Reads an effect item starting at the EFID subrecord.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004154B0 XB1.2.1 0x82126968 PC1.2 0x00415480 PC1.1 0x00414A70 PC1.0 0x00414CB0 XB1.0 ?.
    void Load(TESFile* apFile, const char* apSpellName);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00415360 XB1.2.1 0x821277C0 PC1.2 0x00415330 PC1.1 0x004148F0 PC1.0 0x00414B20 XB1.0 ?.
    ActorValue::Index GetAssociatedSkill();
    // Summed base cost of the enabled effects, rounded down.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00415240 XB1.2.1 0x82127580 PC1.2 0x00415210 PC1.1 0x00414720 PC1.0 0x00414950 XB1.0 ?.
    float GetRawCost();
    // Range checks used to pick the casting animation. Names unknown.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00414FE0 XB1.2.1 0x82127208 PC1.2 0x00414FB0 PC1.1 0x00414430 PC1.0 0x00414660 XB1.0 ?.
    bool HasTargetEffect();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00415030 XB1.2.1 0x821272A0 PC1.2 0x00415000 PC1.1 0x00414480 PC1.0 0x004146B0 XB1.0 ?.
    bool HasTouchEffect();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004150D0 XB1.2.1 ? PC1.2 0x004150A0 PC1.1 0x00414520 PC1.0 0x00414750 XB1.0 ?.
    bool HasAreaEffect();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004156B0 XB1.2.1 ? PC1.2 0x00415680 PC1.1 0x00414C90 PC1.0 0x00414ED0 XB1.0 ?.
    BSStringT<char> GetMagicSchoolString();
    // Text of the mastery level needed for the costliest effect.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00415390 XB1.2.1 0x82127848 PC1.2 0x00415360 PC1.1 0x00414D40 PC1.0 0x00414F80 XB1.0 ?.
    BSStringT<char> GetCostliestEffectString();
    // Whether any effect has a disabled effect setting.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00415180 XB1.2.1 ? PC1.2 0x00415150 PC1.1 0x004145D0 PC1.0 0x00414800 XB1.0 ?.
    bool IsDisabled();
    // Whether any enabled effect targets the caster.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00415080 XB1.2.1 ? PC1.2 0x00415050 PC1.1 0x004144D0 PC1.0 0x00414700 XB1.0 ?.
    bool HasSelfEffect();
    // Whether any effect setting has one of the flags.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00415130 XB1.2.1 ? PC1.2 0x00415100 PC1.1 0x00414580 PC1.0 0x004147B0 XB1.0 ?.
    bool HasEffect(EffectSetting::EffectFlag auiFlags);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00414B90 XB1.2.1 0x82126D58 PC1.2 0x00414B60 PC1.1 0x00414230 PC1.0 0x00414460 XB1.0 ?.
    bool AddItem(EffectItem* apEffect);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00414CD0 XB1.2.1 ? PC1.2 0x00414CA0 PC1.1 0x004147D0 PC1.0 0x00414A00 XB1.0 ?.
    bool HasSummonedActorEffect();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00414F80 XB1.2.1 ? PC1.2 0x00414F50 PC1.1 0x004143D0 PC1.0 0x00414600 XB1.0 ?.
    bool HasScript(Script* apScript);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00414D10 XB1.2.1 ? PC1.2 0x00414CE0 PC1.1 0x00414810 PC1.0 0x00414A40 XB1.0 ?.
    bool HasAssociatedItemEffect();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004151C0 XB1.2.1 0x82127488 PC1.2 0x00415190 PC1.1 0x00414670 PC1.0 0x004148A0 XB1.0 ?.
    virtual float GetCost(Actor* apActor);                 // 00
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetMaxEffectCount() { return 0; } // 01
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00924E30 XB1.2.1 ? PC1.2 F0x006C07F0 PC1.1 F0x00686C40 PC1.0 F0x007A3C10 XB1.0 ?.
    virtual SkillLevel::Value GetLevel() { return SkillLevel::SKILL_LEVEL_COUNT; } // 02

private:
    SInt32 iHostileCount;      // 0C. Name src: OR PDB
};

#endif
