// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/EffectItem.h).
#ifndef TESSHARED_MAGIC_EFFECTITEM_H
#define TESSHARED_MAGIC_EFFECTITEM_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/TESFullName.h"

class Actor;
class EffectSetting;

// One effect of a magic item (EFID/EFIT). Names follow xOBSE (obse/GameForms.h).
// Script effect data of an effect item (SCIT).
// Type location src: inferred.
// CLASS ScriptEffectItemData. Name src: OR PDB
struct ScriptEffectItemData
{
    UInt32 iScriptID;             // 00. Name src: OR PDB
    MagicSystem::School iMagicSchool;                  // 04. Name src: OR PDB
    BSStringT<char> cEffectName;           // 08. Name src: OR PDB
    MagicSystem::EffectID iVisualsEffectID;        // 10. Name src: OR PDB
    bool bHostile;                 // 14. Name src: OR PDB
};

// Save form of an effect item's script effect data (SCIT): the item data without the name.
// Type location src: inferred.
// CLASS ScriptEffectSaveData. Name src: OR PDB
struct ScriptEffectSaveData
{
    UInt32 iScriptID;                         // 00. Name src: OR PDB
    MagicSystem::School iMagicSchool;         // 04. Name src: OR PDB
    MagicSystem::EffectID iVisualsEffectID;   // 08. Name src: OR PDB
    bool bHostile;                            // 0C. Name src: OR PDB
};

class Script;

// EFIT subrecord of an effect item.
// Type location src: FNV PDB.
// CLASS EffectItemData. Name src: OR PDB
struct EffectItemData
{
    MagicSystem::EffectID iEffectID; // 00. Name src: OR PDB
    SInt32 iMagnitude;              // 04. Name src: OR PDB
    SInt32 iArea;                   // 08. Name src: OR PDB
    SInt32 iDuration;               // 0C. Name src: OR PDB
    MagicSystem::Range iRange;      // 10. Name src: OR PDB
    ActorValue::Index iActorValue;  // 14. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS EffectItem. Name src: OR PDB
class EffectItem
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class Actor;
    friend class CombatController;
    friend class AlchemyMenu;
    friend class BoundItemEffect;
    friend class DispelEffect;
    friend class EffectItemList;
    friend class EffectSettingMenu;
    friend class EnchantmentMenu;
    friend class HighProcess;
    friend class LowProcess;
    friend class MagicCaster;
    friend class MagicItem;
    friend class MagicPopupMenu;
    friend class MagicSystem;
    friend class MagicTarget;
    friend class MiddleHighProcess;
    friend class PlayerCharacter;
    friend class ShieldEffect;
    friend class SigilStoneMenu;
    friend class SkillsMenu;
    friend class SpellMakingMenu;
    friend class TESNPC;
    friend class ValueModifierEffect;
public:
    // FUNCTION PC1.2.1 0x00413BB0 XB1.2.1 ? PC1.2 0x00413BB0 PC1.1 0x00413AB0 PC1.0 0x00413CC0 XB1.0 ?.
    ~EffectItem();
    // Copy of another effect item.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004149A0 XB1.2.1 0x82125040 PC1.2 0x00414970 PC1.1 0x00414040 PC1.0 0x00414270 XB1.0 ?.
    EffectItem(EffectItem* other);
    // New effect item for an effect setting.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004149D0 XB1.2.1 0x82573920 PC1.2 0x004149A0 PC1.1 0x00414070 PC1.0 0x004142A0 XB1.0 ?.
    EffectItem(EffectSetting* apSetting);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00413710 XB1.2.1 0x82125628 PC1.2 0x00413710 PC1.1 0x004135B0 PC1.0 0x004137C0 XB1.0 ?.
    void SetEffect(EffectSetting* apEffectSetting);
private:
    // Initializes the effect item for an effect setting.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00414790 XB1.2.1 0x82126380 PC1.2 0x00414760 PC1.1 0x00413E60 PC1.0 0x00414090 XB1.0 ?.
    void Initialize(EffectSetting* apEffectSetting);
public:
    // Copies the data of another effect item.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00413FC0 XB1.2.1 0x82125D10 PC1.2 0x00413FC0 PC1.1 0x00413B70 PC1.0 0x00413D80 XB1.0 ?.
    void Copy(EffectItem* apCopy);
    // Inlined; no PC body. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetScriptID();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetScriptID(UInt32 auiScriptID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMagicSchool(MagicSystem::School aeSchool);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetScriptEffectVisualsEffectID(MagicSystem::EffectID aeEffectID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetHostile(bool abHostile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MagicSystem::EffectID GetScriptEffectVisualsEffectID();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEffectID(MagicSystem::EffectID aeEffectID);
public:
    // Bound or summoned form of the effect, if any.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00418F30 XB1.2.1 ? PC1.2 0x00418DD0 PC1.1 0x00417C70 PC1.0 0x00417EA0 XB1.0 ?.
    UInt32 GetAssociatedItemID();
    // Magicka cost of the effect when cast by an actor.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00413890 XB1.2.1 0x82125800 PC1.2 0x00413890 PC1.1 0x004129F0 PC1.0 0x00412C10 XB1.0 ?.
    float GetCost(Actor* apCaster);
    // Base magicka cost of the effect.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00413810 XB1.2.1 0x82125750 PC1.2 0x00413810 PC1.1 0x00412980 PC1.0 0x00412BA0 XB1.0 ?.
    float GetRawCost();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    EffectSetting* GetEffectSetting() { return pEffectSetting; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MagicSystem::Range GetRange() { return data.iRange; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ActorValue::Index GetActorValueIndex() { return data.iActorValue; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MagicSystem::EffectID GetEffectID() { return data.iEffectID; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsDisabled();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsScriptEffect();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsActorValueUsed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00413470 XB1.2.1 ? PC1.2 0x00413470 PC1.1 0x00412840 PC1.0 0x00412A60 XB1.0 ?.
    bool IsHostile();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00412F20 XB1.2.1 ? PC1.2 0x00412F20 PC1.1 0x00412640 PC1.0 0x00412840 XB1.0 ?.
    MagicSystem::School GetMagicSchool();
    // Magnitude, or 0 when the effect has none.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00413320 XB1.2.1 ? PC1.2 0x00413320 PC1.1 0x00412700 PC1.0 0x00412920 XB1.0 ?.
    SInt32 GetMagnitude();
    // Duration, or 0 when the effect has none.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004133C0 XB1.2.1 ? PC1.2 0x004133C0 PC1.1 0x004127A0 PC1.0 0x004129C0 XB1.0 ?.
    SInt32 GetDuration();
    // Area, or 0 when the effect has none.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00413370 XB1.2.1 0x821262D0 PC1.2 0x00413370 PC1.1 0x00412750 PC1.0 0x00412970 XB1.0 ?.
    SInt32 GetArea();
    // Sets the area, failing for effects without one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00413390 XB1.2.1 ? PC1.2 0x00413390 PC1.1 0x00412770 PC1.0 0x00412990 XB1.0 ?.
    bool SetArea(SInt32 value);
    // Sets the duration, failing for effects without one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004133E0 XB1.2.1 ? PC1.2 0x004133E0 PC1.1 0x004127C0 PC1.0 0x004129E0 XB1.0 ?.
    bool SetDuration(SInt32 value);
    // Reads the EFIT/SCIT/FULL subrecords.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00413130 XB1.2.1 0x82125A50 PC1.2 0x00413130 PC1.1 0x00412DB0 PC1.0 0x00412FD0 XB1.0 ?.
    bool Load(class TESFile* apFile, const char* apSpellName);
    // Writes the EFIT/SCIT subrecords.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00413070 XB1.2.1 0x821258F8 PC1.2 0x00413070 PC1.1 0x00412660 PC1.0 0x00412860 XB1.0 ?.
    void Save();
    // Whether the two effect items differ.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00414190 XB1.2.1 0x82125F90 PC1.2 0x00414190 PC1.1 0x004136A0 PC1.0 0x004138B0 XB1.0 ?.
    bool Compare(EffectItem* apCompare);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00412CC0 XB1.2.1 0x82126400 PC1.2 0x00412D50 PC1.1 0x00412610 PC1.0 0x00412810 XB1.0 ?.
    Script* GetScript();
    // Visual effect code of a script effect, or 0.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00412CB0 XB1.2.1 ? PC1.2 0x00412D40 PC1.1 0x00412600 PC1.0 0x00412800 XB1.0 ?.
    UInt32 GetScriptVisualEffectCode();
    // Sets the magnitude, failing for effects without one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00413340 XB1.2.1 ? PC1.2 0x00413340 PC1.1 0x00412720 PC1.0 0x00412940 XB1.0 ?.
    bool SetMagnitude(SInt32 value);
    // Sets the range, failing when the effect doesn't allow it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00413410 XB1.2.1 ? PC1.2 0x00413410 PC1.1 0x004127F0 PC1.0 0x00412A10 XB1.0 ?.
    bool SetRange(MagicSystem::Range range);
    // Display name of a range.
    // Display name of the effect.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004139F0 XB1.2.1 0x82126478 PC1.2 0x004139F0 PC1.1 0x00413030 PC1.0 0x00413250 XB1.0 ?.
    BSStringT<char> GetEffectName() const;
    // Display text of the effect for a spell type and cost multiplier.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00413BE0 XB1.2.1 0x821251F8 PC1.2 0x00413BE0 PC1.1 0x004131F0 PC1.0 0x00413400 XB1.0 ?.
    BSStringT<char> GetEffectString(MagicSystem::SpellType aeSpellType, float afEffectiveness, bool abWornEnchantment, bool abPoisonPotion, bool abWeaponEnchantment);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004145D0 XB1.2.1 0x821250F0 PC1.2 0x004145A0 PC1.1 0x00413AD0 PC1.0 0x00413CE0 XB1.0 ?.
    BSStringT<char> GetEffectString(class MagicItem* apSpell, float afEffectiveness);
    // Renames the script effect when the name differs, ignoring case.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00413960 XB1.2.1 ? PC1.2 0x00413960 PC1.1 0x00412FB0 PC1.0 0x004131D0 XB1.0 ?.
    void SetEffectName(BSStringT<char> asName);
    // Writes the effect name qualified with its skill or attribute.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00413A90 XB1.2.1 0x82126518 PC1.2 0x00413A90 PC1.1 0x004130D0 PC1.0 0x004132F0 XB1.0 ?.
    void GetEffectName(char* apOut);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00412EF0 XB1.2.1 ? PC1.2 0x00412EF0 PC1.1 0x004125D0 PC1.0 0x004127D0 XB1.0 ?.
    bool MatchesEffect(EffectItem* apOther);

private:
    EffectItemData data;              // 00. Name src: OR PDB
    ScriptEffectItemData* pScriptEffectData; // 18. Name src: OR PDB
    EffectSetting* pEffectSetting;         // 1C. Name src: OR PDB
    float fRawCost;                     // 20. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool EffectItem::IsScriptEffect() { return pEffectSetting->IsScriptEffect(); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool EffectItem::IsActorValueUsed() { return pEffectSetting->IsActorValueUsed(); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool EffectItem::IsDisabled() { return pEffectSetting && pEffectSetting->IsDisabled(); }

#endif
