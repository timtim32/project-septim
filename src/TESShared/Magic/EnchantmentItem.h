// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/EnchantmentItem.h).
#ifndef TESSHARED_ENCHANTMENTITEM_H
#define TESSHARED_ENCHANTMENTITEM_H

#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"

class TESForm;
class TESBoundObject;
class ExtraDataList;
class EffectSetting;
class ItemChange;

class Actor;

// ENIT subrecord of an enchantment.
// Type location src: FNV PDB.
// CLASS EnchantmentItemData. Name src: OR PDB
struct EnchantmentItemData
{
    MagicSystem::CastingType eCastingType; // 00. Name src: OR PDB
    SInt32 iChargeOverride;         // 04. Name src: OR PDB
    SInt32 iCostOverride;           // 08. Name src: OR PDB
    UInt8 iFlags;                   // 0C. Name src: OR PDB
};

// Enchantment (ENCH).
// Type location src: OR PDB.
// CLASS EnchantmentItem. Name src: EXE
class EnchantmentItem : public MagicItemForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class MagicItemForm; // the Xbox Save byte-swaps the data block in place (PDBs record no friends)
    friend class ItemChange;
    friend class PlayerCharacter;
    friend class Actor;
    friend class EffectItem;
    friend class MagicTarget;
    friend class RepairMenu;
    friend class SigilStoneMenu;
public:
    // FUNCTION PC1.2.1 0x00419570 XB1.2.1 0x8212C470 PC1.2 0x004193F0 PC1.1 0x00418310 PC1.0 0x004184D0 XB1.0 ?.
    EnchantmentItem();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004190A0 XB1.2.1 0x8212C7F8 PC1.2 0x00418F20 PC1.1 0x00417DB0 PC1.0 0x00417FC0 XB1.0 ?.
    virtual float GetCost(Actor* apCaster);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00418FD0 XB1.2.1 0x8212CF28 PC1.2 0x0041D030 PC1.1 0x0041BE90 PC1.0 0x0041C000 XB1.0 ?.
    virtual bool IsAutoCalc();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00418FE0 XB1.2.1 ? PC1.2 0x0041D040 PC1.1 0x00417F90 PC1.0 0x0041C010 XB1.0 ?.
    virtual void SetAutoCalc(bool set);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00418EF0 XB1.2.1 0x8212C698 PC1.2 0x00418DB0 PC1.1 0x00417CE0 PC1.0 0x00417F10 XB1.0 ?.
    virtual void InitializeData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00418F10 XB1.2.1 0x8212C6B8 PC1.2 F0x0041CF90 PC1.1 0x00417D00 PC1.0 F0x0041BDE0 XB1.0 ?.
    virtual void ClearData();
    // Checks the cast type and effects against the owner object.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004190C0 XB1.2.1 0x8212C858 PC1.2 0x00418F40 PC1.1 0x00417DD0 PC1.0 0x00417FE0 XB1.0 ?.
    bool IsValidEnchantForObject(TESForm* apOwner);
    // Whether an effect can be added next to the effects already in the list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00419220 XB1.2.1 0x8212CA70 PC1.2 0x004190A0 PC1.1 0x00417FE0 PC1.0 0x004181A0 XB1.0 ?.
    bool CanAddEffect(EffectSetting* apEffect);
    // Whether an effect may be put on an item. Static.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00419350 XB1.2.1 0x8212CC28 PC1.2 0x004191D0 PC1.1 0x00418100 PC1.0 0x004182C0 XB1.0 ?.
    static bool IsValidEffectForEnchantment(TESBoundObject* apEnchantableItem, ExtraDataList* apExtra, EffectSetting* apEffectSetting, bool abFromMenus);
    // Same test on an item stack.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004194B0 XB1.2.1 ? PC1.2 0x00419330 PC1.1 0x00418260 PC1.0 0x00418420 XB1.0 ?.
    static bool IsValidEffectForEnchantment(ItemChange* apEnchantableItem, EffectSetting* apEffectSetting, bool abFromMenus);
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum EnchantmentFlag
    {
        COST_OVERRIDE = 1,
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFlagSet(EnchantmentFlag aeFlag) { return (data.iFlags & aeFlag) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlag(EnchantmentFlag aeFlag, bool abSet)
    {
        if (abSet)
            data.iFlags |= aeFlag;
        else
            data.iFlags &= ~aeFlag;
    }

    // FUNCTION PC1.2.1 0x00418F50 XB1.2.1 ? PC1.2 0x00418DF0 PC1.1 0x00417F20 PC1.0 0x00418130 XB1.0 ?.
    virtual ~EnchantmentItem();
    MAGICITEM_OVERRIDES
private:

    EnchantmentItemData data;         // 34. Name src: OR PDB
public:
#ifdef XENON
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8212CEC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Endian();
#endif
};

#endif
