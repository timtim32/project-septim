// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/AlchemyItem.h).
#ifndef TESSHARED_ALCHEMYITEM_H
#define TESSHARED_ALCHEMYITEM_H

#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESWeightForm.h"

// ENIT subrecord of a potion.
// Type location src: FNV PDB.
// CLASS AlchemyItemData. Name src: OR PDB
struct AlchemyItemData
{
    SInt32 iCostOverride;           // 00. Name src: OR PDB
    UInt8 iFlags;                   // 04. Name src: OR PDB
};

// Potion (ALCH). Names follow xOBSE.
// Type location src: OR PDB.
// CLASS AlchemyItem. Name src: EXE
class AlchemyItem : public MagicItemObject, public TESModel, public TESIcon,
                    public TESScriptableForm, public TESWeightForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class MagicItemObject; // the Xbox Save byte-swaps the data block in place (PDBs record no friends)
    friend class AlchemyMenu;
    friend class IngredientItem;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum AlchemyFlag
    {
        COST_OVERRIDE = 1,
        FOOD_ITEM = 2,
    };
    AlchemyItem();
    virtual float GetCost(Actor* apCaster);
    virtual void InitializeData();
    virtual void ClearData();
    virtual void InitItem();
    virtual bool IsAutoCalc();
    virtual void SetAutoCalc(bool set);
    enum
    {
        kFlag_NoAutoCalc = 0x01,
        kFlag_IsFood     = 0x02,
    };

    virtual ~AlchemyItem();
    MAGICITEM_OVERRIDES
protected:
    virtual void SaveMagicItemComponents();
    virtual void LoadMagicItemChunk(TESFile* file, CHUNK_ID chunkType);

public:
    virtual void SetAltered(bool set);               // 24
    virtual bool IsBoundObject();                           // 29

    bool IsFood();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFlagSet(AlchemyFlag aeFlag) { return (data.iFlags & aeFlag) ? true : false; }
private:
    AlchemyItemData data;             // 78. Name src: OR PDB
public:
#ifdef XENON
    virtual void Endian();
#endif
};

// ENIT subrecord of an ingredient.
// Type location src: inferred.
// CLASS IngredientItemData. Name src: OR PDB
struct IngredientItemData
{
    SInt32 iCostOverride;           // 00. Name src: OR PDB
    UInt8 iFlags;                   // 04. Name src: OR PDB
};

// Ingredient (INGR). Names follow xOBSE.
// Type location src: OR PDB.
// CLASS IngredientItem. Name src: EXE
class IngredientItem : public MagicItemObject, public TESModel, public TESIcon,
                       public TESScriptableForm, public TESWeightForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class MagicItemObject; // the Xbox Save byte-swaps the data block in place (PDBs record no friends)
    friend class InventoryChanges;
    friend class ActiveEffect;
    friend class Actor;
    friend class MagicCaster;
    friend class TESPackage;
public:
    virtual void InitializeData();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum IngredientFlag
    {
        COST_OVERRIDE = 1,
        FOOD_ITEM = 2,
    };
    IngredientItem();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00419720 XB1.2.1 ? PC1.2 F0x004195B0 PC1.1 F0x004185C0 PC1.0 F0x00412500 XB1.0 ?.
    virtual bool IsAutoCalc() { return !((data.iFlags & kFlag_NoAutoCalc) ? true : false); }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004129C0 XB1.2.1 ? PC1.2 F0x00412980 PC1.1 F0x004185D0 PC1.0 F0x00412510 XB1.0 ?.
    virtual void SetAutoCalc(bool abValue)
    {
    if (!abValue)
        data.iFlags |= kFlag_NoAutoCalc;
    else
        data.iFlags &= ~kFlag_NoAutoCalc;
    }
    enum
    {
        kFlag_NoAutoCalc = 0x01,
        kFlag_IsFood     = 0x02,
    };

    virtual ~IngredientItem();
    MAGICITEM_OVERRIDES
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFlagSet(IngredientFlag aeFlag) { return (data.iFlags & aeFlag) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFood() { return IsFlagSet(FOOD_ITEM); }

private:
    IngredientItemData data;          // 78. Name src: OR PDB
public:
    virtual void ClearData();
    virtual void InitItem();
    virtual float GetCost(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0073DAA0 XB1.2.1 ? PC1.2 F0x00909940 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
    virtual SInt32 GetMaxEffectCount() { return 4; }
protected:
    virtual void SaveMagicItemComponents();
    virtual void LoadMagicItemChunk(TESFile* apFile, CHUNK_ID apChunkID);
public:
#ifdef XENON
    virtual void Endian();
#endif
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00484320 XB1.2.1 0x821C4538 PC1.2 0x00484150 PC1.1 0x0047D130 PC1.0 0x0047D370 XB1.0 ?.
inline bool AlchemyItem::IsFood()
{
    return IsFlagSet(FOOD_ITEM) && !CanBePoison();
}

#endif
