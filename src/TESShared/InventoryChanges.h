// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/InventoryChanges.h).
#ifndef GAME_INVENTORYCHANGES_H
#define GAME_INVENTORYCHANGES_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/Magic/MagicSystem.h"
#include "Types.h"
#include "Oblivion/AI/Actor.h"
#include "TESShared/TESObjectDef.h"
class ExtraLeveledItem;

class TESForm;
class TESBoundObject;
class TESActorBase;
class TESObjectREFR;
class TESContainer;
class ExtraDataList;
class BSExtraData;
class AlchemyItem;
class Actor;
class Script;
struct InventoryChanges;

// One item stack of an inventory (ExtraContainerChanges::EntryData in xOBSE).
// CLASS ItemChange. Name src: OR PDB
class ScriptLocals;

// Type location src: OR PDB.
class ItemChange
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend void PrintActorInfo(Actor* apActor, SInt32 aiLineHeight, SInt32* apY, SInt32* apY2);
    friend class PlayerCharacter;
    friend class Actor;
    friend class CombatController;
    friend class ContainerMenu;
    friend class HighProcess;
    friend class InventoryChanges;
    friend class InventoryMenu;
    friend class MiddleHighProcess;
    friend class QuickKeysMenu;
    friend class RepairMenu;
    friend class TESObjectREFR;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum StatusFlags
    {
        SF_STOLEN = 1,
        SF_ENCHANTED = 2,
        SF_POISONED = 4,
        SF_BROKEN = 8,
    };
    // FUNCTION PC1.2.1 0x004842D0 XB1.2.1 ? PC1.2 0x0097A5F0 PC1.1 0x0077DEB0 PC1.0 0x0077E080 XB1.0 ?.
    ItemChange();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00484420 XB1.2.1 0x821B0178 PC1.2 0x00484250 PC1.1 0x0047D2E0 PC1.0 0x0047D470 XB1.0 ?.
    ItemChange(TESBoundObject* apObject, SInt32 aiNumber);
    // Name src: OR PDB
    void SetCount(SInt32 ainumber);
    // Copy of another item change.
    // Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004844A0 XB1.2.1 0x821B01F8 PC1.2 0x004842D0 PC1.1 0x0047D360 PC1.0 0x0047D4F0 XB1.0 ?.
    ItemChange(const ItemChange& apCopy);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484F50 XB1.2.1 0x821B1838 PC1.2 0x00484D80 PC1.1 0x0047DDD0 PC1.0 0x0047DF60 XB1.0 ?.
    ScriptLocals* GetScriptLocals();
    // FUNCTION PC1.2.1 0x00484470 XB1.2.1 ? PC1.2 0x004842A0 PC1.1 0x0047D330 PC1.0 0x0047D4C0 XB1.0 ?.
    ~ItemChange();
    // Frees the extra data lists of the stack.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004845A0 XB1.2.1 0x821B02E0 PC1.2 0x004843D0 PC1.1 0x0047D450 PC1.0 0x0047D5E0 XB1.0 ?.
    void DeleteAllExtra();
    // Display name of the item.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00488DF0 XB1.2.1 0x821B1DF8 PC1.2 0x00488C20 PC1.1 0x0047E170 PC1.0 0x0047E300 XB1.0 ?.
    const char* GetFullName();
    // Icon path of the item for an actor.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004851B0 XB1.2.1 0x821B1D10 PC1.2 0x00484FE0 PC1.1 0x0047E0C0 PC1.0 0x0047E250 XB1.0 ?.
    const char* GetIconOne(TESObjectREFR* apRef);
    // Condition status of the item (broken, damaged). Name src: OR PDB.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00485C00 XB1.2.1 0x821B3490 PC1.2 0x00485A30 PC1.1 0x0047F0B0 PC1.0 0x0047F240 XB1.0 ?.
    SInt32 GetStatusFlags();
    // Icon path of a condition status. Name src: OR PDB.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0048F6A0 XB1.2.1 0x821B3538 PC1.2 0x0048F4D0 PC1.1 0x0048C310 PC1.0 0x0048C440 XB1.0 ?.
    const char* GetStatusIcon(SInt32 aiStatusFlags);

    BSSimpleList<ExtraDataList*>* pExtraObjectList; // 00. Name src: OR PDB
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484B70 XB1.2.1 0x821B1118 PC1.2 0x004849A0 PC1.1 0x0047DA00 PC1.0 0x0047DB90 XB1.0 ?.
    TESForm* GetItemOwnership();
    // Whether any extra data list passes HasLeveledItem.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004846D0 XB1.2.1 ? PC1.2 0x00484500 PC1.1 0x0047D580 PC1.0 0x0047D710 XB1.0 ?.
    bool IsEnChanted();
    // Value of the item type.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004842E0 XB1.2.1 ? PC1.2 0x004840F0 PC1.1 0x0047D200 PC1.0 0x0047D390 XB1.0 ?.
    SInt32 GetItemValue();
protected:
    // Items in the extra lists that are default for a container.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484620 XB1.2.1 0x821B03F8 PC1.2 0x00484450 PC1.1 0x0047D4D0 PC1.0 0x0047D660 XB1.0 ?.
    SInt32 GetExtraTotalDefaultCount();
public:
    // Whether an owned extra list is worn.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00484700 XB1.2.1 0x821B05B0 PC1.2 0x00484530 PC1.1 0x0047D5B0 PC1.0 0x0047D740 XB1.0 ?.
    bool IsWornStolen();
    // Items in the extra lists that pass HasLeveledItem.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00484740 XB1.2.1 ? PC1.2 0x00484570 PC1.1 0x0047D5F0 PC1.0 0x0047D780 XB1.0 ?.
    SInt32 NumberLeveledExtra();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveOriginalChanges();
protected:
    // Items in extra lists that are neither container defaults nor worn.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004845D0 XB1.2.1 0x821B0360 PC1.2 0x00484400 PC1.1 0x0047D480 PC1.0 0x0047D610 XB1.0 ?.
    SInt32 GetExtraTotalCount();
    // Extra lists that are not container defaults; splits off lists that only hold a count.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484660 XB1.2.1 0x821B0478 PC1.2 0x00484490 PC1.1 0x0047D510 PC1.0 0x0047D6A0 XB1.0 ?.
    SInt32 GetAmountNonDefaultExtra();
    // Extra lists that are container defaults.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetAmountDefaultExtra();
public:
    // Inventory menu tab of the item type.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00485150 XB1.2.1 0x82353A28 PC1.2 0x00484F80 PC1.1 0x0047D210 PC1.0 0x0047D3A0 XB1.0 ?.
    SInt32 GetTypeforMenu();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484780 XB1.2.1 0x821B0648 PC1.2 0x004845B0 PC1.1 0x0047D630 PC1.0 0x0047D7C0 XB1.0 ?.
    SInt32 NumberStolenData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484EC0 XB1.2.1 0x821B16F0 PC1.2 0x00484CF0 PC1.1 0x0047DD40 PC1.0 0x0047DED0 XB1.0 ?.
    bool IsWornDefault(bool abLeft);
    // Shares its code with TESHealthForm::GetHealth.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
    SInt32 GetCount();
    // Shares its code with BaseProcess::SetProcedureIndexRunning. Name inferred.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D020 XB1.2.1 ? PC1.2 F0x006125C0 PC1.1 F0x006E0950 PC1.0 F0x00668B20 XB1.0 ?.
    void SetCountDelta(SInt32 count);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004847C0 XB1.2.1 0x821B06C8 PC1.2 0x004845F0 PC1.1 0x0047D670 PC1.0 0x0047D800 XB1.0 ?.
    bool HasStolenData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484E80 XB1.2.1 0x821B1680 PC1.2 0x00484CB0 PC1.1 0x0047DD00 PC1.0 0x0047DE90 XB1.0 ?.
    bool GetWorn(bool ableft) const;
    // Sets the owner of the item, or removes the first extra data list when null.
    // Name src: OR PDB. Args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00484A40 XB1.2.1 0x821B0FD8 PC1.2 0x00484870 PC1.1 0x0047D8E0 PC1.0 0x0047DA70 XB1.0 ?.
    void SetItemOwnership(TESForm* apOwner);
    // Whether the item can be offered in barter by an actor.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004854F0 XB1.2.1 0x821B2C20 PC1.2 0x00485320 PC1.1 0x0047E9C0 PC1.0 0x0047EB50 XB1.0 ?.
    bool ShouldDisplayItem(Actor* apActor, bool abBarter, SInt32 aiRandNumber, bool bOnlyPlayCheck, bool abPickpocket);
    // Quick key of the item, or -1.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484BA0 XB1.2.1 ? PC1.2 0x004849D0 PC1.1 0x0047DA30 PC1.0 0x0047DBC0 XB1.0 ?.
    SInt32 GetQuickKey();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484BC0 XB1.2.1 0x821B11A8 PC1.2 0x004849F0 PC1.1 0x0047DA50 PC1.0 0x0047DBE0 XB1.0 ?.
    void SetQuickKey(SInt32 aicount);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484970 XB1.2.1 0x821B0B80 PC1.2 0x004847A0 PC1.1 0x0047D810 PC1.0 0x0047D9A0 XB1.0 ?.
    SInt32 GetItemUses();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00485260 XB1.2.1 0x821B22F0 PC1.2 0x00485090 PC1.1 0x0047D270 PC1.0 0x0047D400 XB1.0 ?.
    float GetValueforMenuCol2(bool abBarter, Actor* apActor, bool abBuy);
    // Sort values of the item for the menu columns.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00488E50 XB1.2.1 0x821B1EA8 PC1.2 0x00488C80 PC1.1 0x0047E1D0 PC1.0 0x0047E360 XB1.0 ?.
    float GetValueforMenuCol1(bool abBarter, Actor* apActor, bool abBuy);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004891C0 XB1.2.1 0x821B2388 PC1.2 0x00488FF0 PC1.1 0x0047E510 PC1.0 0x0047E6A0 XB1.0 ?.
    float GetValueforMenuCol3(bool abBarter, Actor* apActor, bool abBuy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004852B0 XB1.2.1 0x821B2730 PC1.2 0x004850E0 PC1.1 0x0047E7A0 PC1.0 0x0047E930 XB1.0 ?.
    float GetValueforMenuCol4(bool abCurrent, bool abBarter, Actor* apActor, bool abBuy);
    // Text of a menu column of the item.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0048F450 XB1.2.1 0x821B2868 PC1.2 0x0048F280 PC1.1 0x0048C0F0 PC1.0 0x0048C220 XB1.0 ?.
    const char* GetValueforMenu(SInt32 aiCol, bool abCurrent, bool abBarter, Actor* apActor, bool abBuy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004853B0 XB1.2.1 0x821B2AA8 PC1.2 0x004851E0 PC1.1 0x0047E890 PC1.0 0x0047EA20 XB1.0 ?.
    void SetWorn(bool abflag, bool ableft, bool abdelete);
    // Script of the first scripted extra list of the stack.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004847F0 XB1.2.1 ? PC1.2 0x00484620 PC1.1 0x0047D6A0 PC1.0 0x0047D830 XB1.0 ?.
    ExtraLeveledItem* RemoveLeveledItemExtra();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484F20 XB1.2.1 0x821B17A8 PC1.2 0x00484D50 PC1.1 0x0047DDA0 PC1.0 0x0047DF30 XB1.0 ?.
    Script* GetScript();

    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00485660 XB1.2.1 0x821B2EA0 PC1.2 0x00485490 PC1.1 0x0047EB30 PC1.0 0x0047ECC0 XB1.0 ?.
    UInt16 GetSaveSize();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00485730 XB1.2.1 0x821B2F88 PC1.2 0x00485560 PC1.1 0x0047EBF0 PC1.0 0x0047ED80 XB1.0 ?.
    void SaveGame();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004858D0 XB1.2.1 0x821B3138 PC1.2 0x00485700 PC1.1 0x0047ED90 PC1.0 0x0047EF20 XB1.0 ?.
    void LoadGame();
    // Resolves form IDs after loading.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00485BC0 XB1.2.1 0x821B33F8 PC1.2 0x004859F0 PC1.1 0x0047F070 PC1.0 0x0047F200 XB1.0 ?.
    void InitLoadGame();
    // Poison and enchantment charge of a weapon stack.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00484DF0 XB1.2.1 0x821B1508 PC1.2 0x00484C20 PC1.1 0x0047DC70 PC1.0 0x0047DE00 XB1.0 ?.
    AlchemyItem* GetPoison();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484E20 XB1.2.1 0x821B1598 PC1.2 0x00484C50 PC1.1 0x0047DCA0 PC1.0 0x0047DE30 XB1.0 ?.
    void SetPoison(AlchemyItem* apPoison);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484E50 XB1.2.1 0x821B1610 PC1.2 0x00484C80 PC1.1 0x0047DCD0 PC1.0 0x0047DE60 XB1.0 ?.
    void RemovePoison();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004849C0 XB1.2.1 0x821B0C80 PC1.2 0x004847F0 PC1.1 0x0047D860 PC1.0 0x0047D9F0 XB1.0 ?.
    float GetItemCharge();
    // Damage of a weapon stack.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00484F80 XB1.2.1 0x821B18C8 PC1.2 0x00484DB0 PC1.1 0x0047DE00 PC1.0 0x0047DF90 XB1.0 ?.
    float GetModifiedAttackDamage(Actor* apActor, float afDamageMultiplier);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484850 XB1.2.1 0x821B0740 PC1.2 0x00484680 PC1.1 0x0047D700 PC1.0 0x0047D890 XB1.0 ?.
    float GetItemHealth(bool abPercentage);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00488830 XB1.2.1 0x821B08D0 PC1.2 0x00488660 PC1.1 0x00485330 PC1.0 0x004854C0 XB1.0 ?.
    void SetItemHealth(float afHealth, InventoryChanges* pchange, ExtraDataList* apextra, bool abdelete);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00488AA0 XB1.2.1 0x821B0D88 PC1.2 0x004888D0 PC1.1 0x004855D0 PC1.0 0x00485760 XB1.0 ?.
    void SetItemCharge(float afNewCharge, InventoryChanges* pchange, ExtraDataList* apextra);
    // Armor rating of the stack for an actor.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00488CB0 XB1.2.1 0x821B1B20 PC1.2 0x00488AE0 PC1.1 0x0047DFB0 PC1.0 0x0047E140 XB1.0 ?.
    float GetModifiedArmorRating(Actor* apActor);
    // Stores a soul in the stack.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484C50 XB1.2.1 0x821B12D0 PC1.2 0x00484A80 PC1.1 0x0047DAE0 PC1.0 0x0047DC70 XB1.0 ?.
    void SetSoul(SOUL_LEVEL aeSoul);
    // Soul level held by the stack.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484BF0 XB1.2.1 0x821B1210 PC1.2 0x00484A20 PC1.1 0x0047DA80 PC1.0 0x0047DC10 XB1.0 ?.
    SOUL_LEVEL GetSoul();
    // Soul capacity of the stack.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00484D70 XB1.2.1 0x821B1418 PC1.2 0x00484BA0 PC1.1 0x0047DBF0 PC1.0 0x0047DD80 XB1.0 ?.
    SInt32 GetSoulValue();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESBoundObject* GetContainerObject() { return pContainerObj; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<ExtraDataList*>* GetExtraDataList() { return this->pExtraObjectList; }
    // True when one of the extra lists has a leveled item.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool HasLeveledExtra();
    // Leveled-creature flag of the first extra list. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFirstExtraLeveledCreature();

protected:
    SInt32 iNumber;              // 04. Name src: OR PDB
private:
    TESBoundObject* pContainerObj;           // 08. Name src: OR PDB
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESBoundObject* GetItemChangeObject() { return pContainerObj; }
};

// Inventory changes of a reference (ExtraContainerChanges::Data in xOBSE). Only the
// members used so far are declared.
// Type location src: OR PDB.
// CLASS InventoryChanges. Name src: OR PDB
class InventoryChanges
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // Returns the inventory changes of a reference, creating them when there are none.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00485E00 XB1.2.1 0x821B37F8 PC1.2 0x00485C30 PC1.1 0x0047F2B0 PC1.0 0x0047F440 XB1.0 ?.
    static InventoryChanges* GetInventoryChanges(TESObjectREFR* apRef, TESContainer* apObject);
    // Deletes the scratch reference used to run item scripts.
    // Name src: OR PDB
    static void KillTempRef();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004895B0 XB1.2.1 0x821B38F8 PC1.2 0x004893E0 PC1.1 0x00485870 PC1.0 0x00485A00 XB1.0 ?.
    void RemoveQuickKeyItem(TESBoundObject* pobject, SInt32 aikey);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0048F180 XB1.2.1 0x821C3CE8 PC1.2 0x0048EFB0 PC1.1 0x00484EC0 PC1.0 0x00485050 XB1.0 ?.
    void ClearAllChangeItems();
    // Total value of the items held, skipping quest items and gold unless asked for.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00488100 XB1.2.1 0x821C1F70 PC1.2 0x00487F30 PC1.1 0x004837F0 PC1.0 0x00483980 XB1.0 ?.
    UInt32 GetInventoryValue(bool abCountQuest, bool abCountGold);
    // Whether the change item list is empty.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004491B0 XB1.2.1 ? PC1.2 0x00449390 PC1.1 0x004432E0 PC1.0 0x004433F0 XB1.0 ?.
    bool IsEmpty() { return pListofChanges->IsEmpty(); }
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00486330 XB1.2.1 0x821B9970 PC1.2 0x00486160 PC1.1 0x00481190 PC1.0 0x00481320 XB1.0 ?.
    ItemChange* GetBestApparatus(APPARATUS_TYPE_ENUM aeType);
    // Best stack of an item with the given effect.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004865F0 XB1.2.1 0x821BB028 PC1.2 0x00486420 PC1.1 0x00481430 PC1.0 0x004815C0 XB1.0 ?.
    ItemChange* GetPotion(MagicSystem::EffectID aeEffect);
    // Equips an item from the inventory.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00489820 XB1.2.1 0x821B3B88 PC1.2 0x00489650 PC1.1 0x00485AF0 PC1.0 0x00485C80 XB1.0 ?.
    void SetQuickKeyItem(TESBoundObject* apObject, ExtraDataList* apextra, SInt32 aikey);
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00485D50 XB1.2.1 0x821B3670 PC1.2 0x00485B80 PC1.1 0x0047F200 PC1.0 0x0047F390 XB1.0 ?.
    InventoryChanges(TESObjectREFR* apRef);
    // FUNCTION PC1.2.1 0x004894D0 XB1.2.1 0x821B3720 PC1.2 0x00489300 PC1.1 0x004857B0 PC1.0 0x00485940 XB1.0 ?.
    ~InventoryChanges();
    // Called when the owning actor dies.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004876C0 XB1.2.1 0x821BE280 PC1.2 0x004874F0 PC1.1 0x00482850 PC1.0 0x004829E0 XB1.0 ?.
    void CleanUpBoundItems(Actor* apActor);
    // New entry with the stack of an item, if the inventory has it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004896B0 XB1.2.1 0x821B3A50 PC1.2 0x004894E0 PC1.1 0x00485970 PC1.0 0x00485B00 XB1.0 ?.
    ItemChange* GetQuickKeyItem(TESBoundObject* apObject, SInt32 aiKey);
    // Runs the item scripts of the inventory.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0048E740 XB1.2.1 0x821C3058 PC1.2 0x0048E570 PC1.1 0x00484460 PC1.0 0x004845F0 XB1.0 ?.
    bool RunScripts(TESObjectREFR* pOwner);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004873A0 XB1.2.1 0x821BD440 PC1.2 0x004871D0 PC1.1 0x00482440 PC1.0 0x004825D0 XB1.0 ?.
    ItemChange* GetBestFood();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004875C0 XB1.2.1 0x821BD750 PC1.2 0x004873F0 PC1.1 0x00482650 PC1.0 0x004827E0 XB1.0 ?.
    SInt32 GetGoldAmount();
    // Moves an item reference into the inventory.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0048AA10 XB1.2.1 0x821B5900 PC1.2 0x0048A840 PC1.1 0x004803A0 PC1.0 0x00480530 XB1.0 ?.
    void AddItem(TESObjectREFR* apObject, SInt32 ainumber, bool abAddRefId, bool abWearit);
    // Whether the container has an item, with its count.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00487930 XB1.2.1 0x821C14E0 PC1.2 0x00487760 PC1.1 0x00483040 PC1.0 0x004831D0 XB1.0 ?.
    bool ContainerHasObjects(TESBoundObject* apObj, PACKAGE_OBJECT_TYPE aeObjectType, SInt32 ainumber, PACKAGE_OBJECT_TYPE& aeMatchId, UInt32 aId, TESObjectREFR* apRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00487E40 XB1.2.1 0x821C1BD0 PC1.2 0x00487C70 PC1.1 0x00483550 PC1.0 0x004836E0 XB1.0 ?.
    float GetInventoryWeight();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0048D6C0 XB1.2.1 0x821BC5A0 PC1.2 0x0048D4F0 PC1.1 0x00481890 PC1.0 0x00481A20 XB1.0 ?.
    SInt32 GetCount();
    // Worn stack of an item; with mark set, a flagged unworn stack becomes worn.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00485FA0 XB1.2.1 0x821B4320 PC1.2 0x00485DD0 PC1.1 0x0047F450 PC1.0 0x0047F5E0 XB1.0 ?.
    ExtraDataList* WearingObject(TESBoundObject* apObj, bool bshouldwear);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00484310 XB1.2.1 ? PC1.2 0x00484120 PC1.1 0x0047D2D0 PC1.0 0x0047D460 XB1.0 ?.
    void ForceWeightRecalculation();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00486240 XB1.2.1 0x821B8FD8 PC1.2 0x00486070 PC1.1 0x00480B10 PC1.0 0x00480CA0 XB1.0 ?.
    TESBoundObject* GetObjectbyType(ENUM_FORM_ID aeFormID, SInt32& ainumb);
    // Builds a copy of the stack of an item.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00487D20 XB1.2.1 0x821C1A60 PC1.2 0x00487B50 PC1.1 0x00483440 PC1.0 0x004835D0 XB1.0 ?.
    ItemChange* GetInventoryItem(TESBoundObject* apObject, UInt32 aId);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004887C0 XB1.2.1 0x821B33F8 PC1.2 0x004885F0 PC1.1 0x00485300 PC1.0 0x00485490 XB1.0 ?.
    void InitLoadGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0048E060 XB1.2.1 0x821C2778 PC1.2 0x0048DE90 PC1.1 0x00483D70 PC1.0 0x00483F00 XB1.0 ?.
    void InitScripts();
    // Whether the container should be reset.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00487B60 XB1.2.1 0x821C1810 PC1.2 0x00487990 PC1.1 0x00483290 PC1.0 0x00483420 XB1.0 ?.
    bool HasQuestObject();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0048DF80 XB1.2.1 0x821C25F0 PC1.2 0x0048DDB0 PC1.1 0x00483C90 PC1.0 0x00483E20 XB1.0 ?.
    void RemoveDefaultLeveledItems();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00488420 XB1.2.1 0x821C2380 PC1.2 0x00488250 PC1.1 0x00483B30 PC1.0 0x00483CC0 XB1.0 ?.
    void InitLeveledItems();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004869C0 XB1.2.1 0x821BC4D0 PC1.2 0x004867F0 PC1.1 0x00481810 PC1.0 0x004819A0 XB1.0 ?.
    SInt32 GetObjectCount(TESBoundObject* apObject);
    // Name src: OR PDB
    SInt32 GetObjectCount(ENUM_FORM_ID);
    // Item change at an index of the merged inventory.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00486A40 XB1.2.1 0x821BC848 PC1.2 0x00486870 PC1.1 0x00481AF0 PC1.0 0x00481C80 XB1.0 ?.
    ItemChange* GetItembyIndex(SInt32 aiIndex);
    // Item the leveled list was resolved to, found through the level item index of the extra data.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00487760 XB1.2.1 0x821BE3C8 PC1.2 0x00487590 PC1.1 0x004828F0 PC1.0 0x00482A80 XB1.0 ?.
    TESBoundObject* GetLeveledCalculatedBaseObject(class TESLevItem* apLevelItem);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00487350 XB1.2.1 0x821B4110 PC1.2 0x00487180 PC1.1 0x004823F0 PC1.0 0x00482580 XB1.0 ?.
    void AddAmountToItemChange(TESBoundObject* apObj, SInt32 iAmount);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00491700 XB1.2.1 0x821BD908 PC1.2 0x00491530 PC1.1 0x00489C80 PC1.0 0x00489DB0 XB1.0 ?.
    void RemoveGold(TESObjectREFR* apRef, SInt32 aiamount, TESObjectREFR* apCont);
    // Moves the owner's items to a container.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004919E0 XB1.2.1 0x821BDD60 PC1.2 0x00491810 PC1.1 0x0048BE10 PC1.0 0x0048BF40 XB1.0 ?.
    void RemoveStolenItems(TESObjectREFR* apRef, TESObjectREFR* apStolenContainer, TESForm* apOwner);
    //
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00488580 XB1.2.1 0x821C3FB0 PC1.2 0x004883B0 PC1.1 0x004850D0 PC1.0 0x00485260 XB1.0 ?.
    UInt16 GetSaveSize();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00488650 XB1.2.1 0x821C4098 PC1.2 0x00488480 PC1.1 0x00485190 PC1.0 0x00485320 XB1.0 ?.
    void SaveGame();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004937E0 XB1.2.1 0x821C4220 PC1.2 0x00493610 PC1.1 0x0048BA40 PC1.0 0x0048BB70 XB1.0 ?.
    void LoadGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00491CE0 XB1.2.1 0x821BE538 PC1.2 0x00491B10 PC1.1 0x00489F50 PC1.0 0x0048A080 XB1.0 ?.
    void CleanUpBadData();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00491690 XB1.2.1 ? PC1.2 0x004914C0 PC1.1 0x00487D80 PC1.0 0x00487EB0 XB1.0 ?.
    void RemoveItemByType(UInt32 formType, bool useOwnership, UInt32 count);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0048F7C0 XB1.2.1 0x821B5EA8 PC1.2 0x0048F5F0 PC1.1 0x00485ED0 PC1.0 0x00486060 XB1.0 ?.
    void AddItem(TESBoundObject* apObject, ExtraDataList* pextra, SInt32 ainumber);
    // Returns the dropped reference, if any.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0048FBC0 XB1.2.1 0x821B67D0 PC1.2 0x0048F9F0 PC1.1 0x004862D0 PC1.0 0x00486460 XB1.0 ?.
    TESObjectREFR* RemoveItem(TESObjectREFR* apRef, TESBoundObject* apObject, bool abstealing, SInt32 ainumber,
                              ExtraDataList* apExtra, bool abDropWorld, TESObjectREFR* apOtherContainer, NiPoint3* apPoint,
                              NiPoint3* apRotate, bool abdelete, bool abPreferStolen);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0048A540 XB1.2.1 0x821B5258 PC1.2 0x0048A370 PC1.1 0x0047FED0 PC1.0 0x00480060 XB1.0 ?.
    bool RemoveWorn(bool& abRemoved, TESBoundObject* apObject, SInt32 aiNumber, Actor* apActor,
                     ExtraDataList* apExtra, bool ableft, bool abforce);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0048B9C0 XB1.2.1 0x821BA090 PC1.2 0x0048B7F0 PC1.1 0x00488160 PC1.0 0x00488290 XB1.0 ?.
    ItemChange* GetBestAmmo(TESActorBase* apActorBase, bool abUseCanNotWear);
    // Copy of the entry of the best light the actor can carry; with abWorn the worn light
    // is returned when it is flagged as worn.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0048B660 XB1.2.1 0x821B9CD0 PC1.2 0x0048B490 PC1.1 0x00487DF0 PC1.0 0x00487F20 XB1.0 ?.
    ItemChange* GetBestLight(TESActorBase* apActorBase, bool abUseCanNotWear);
    // Returns a new entry for the best item of a slot.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0048C870 XB1.2.1 0x821BB2F0 PC1.2 0x0048C6A0 PC1.1 0x00488F20 PC1.0 0x00489050 XB1.0 ?.
    ItemChange* GetBestArmor(TESActorBase* apActorBase, BIPED_OBJECT aeBodySlot, bool abUseCanNotWear);
    // Returns a new entry for the best clothing of a slot.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0048D110 XB1.2.1 0x821BBBE0 PC1.2 0x0048CF40 PC1.1 0x004896F0 PC1.0 0x00489820 XB1.0 ?.
    ItemChange* GetBestClothing(TESActorBase* apActorBase, BIPED_OBJECT aeBodySlot, bool abUseCanNotWear);
    // Returns a new entry for the item worn in an equipment slot.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00486790 XB1.2.1 0x821BC198 PC1.2 0x004865C0 PC1.1 0x004815E0 PC1.0 0x00481770 XB1.0 ?.
    ItemChange* GetWornItem(BIPED_OBJECT aeBodyPart, bool bOnlyArmor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00485F10 XB1.2.1 0x821B4218 PC1.2 0x00485D40 PC1.1 0x0047F3C0 PC1.0 0x0047F550 XB1.0 ?.
    ItemChange* WearingRing(bool ableft);
    // Entry of an item, created from the container when the inventory has no changes for it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00487C30 XB1.2.1 0x821C1968 PC1.2 0x00487A60 PC1.1 0x00483360 PC1.0 0x004834F0 XB1.0 ?.
    ItemChange* GetInventoryObject(TESBoundObject* apObj, UInt32 aId);
    // Finds the entry of an item.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00485E80 XB1.2.1 0x821B4110 PC1.2 0x00485CB0 PC1.1 0x0047F330 PC1.0 0x0047F4C0 XB1.0 ?.
    ItemChange* GetObjectInList(TESBoundObject* apObj, bool ableveled, UInt32 aId);
    // Takes everything from the container.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00492E70 XB1.2.1 0x821C0538 PC1.2 0x00492CA0 PC1.1 0x0048B0F0 PC1.0 0x0048B220 XB1.0 ?.
    float RemoveAllItems(TESObjectREFR* apRef, TESObjectREFR* apStolenContainer, bool abStealing, bool abowner, bool abRemoveOwnership);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0048AE30 XB1.2.1 0x821B64B8 PC1.2 0x0048AC60 PC1.1 0x004807C0 PC1.0 0x00480950 XB1.0 ?.
    void AddChangeItem(ItemChange* apChange, bool abDelete);
    // Gives a target copies of every item; scripted items get unscripted copies of their forms.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0048DA00 XB1.2.1 0x821BFDE8 PC1.2 0x0048D830 PC1.1 0x004829B0 PC1.0 0x00482B40 XB1.0 ?.
    void DuplicateAllItems(TESObjectREFR* apRef, TESObjectREFR* apDupContainer);
    // Resets weapons and armor to full health.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0048F390 XB1.2.1 0x821C43E8 PC1.2 0x0048F1C0 PC1.1 0x0048BD30 PC1.0 0x0048BE60 XB1.0 ?.
    void RemoveAllHealth();
    // Soul trap: fills the best soul gem with the soul of an actor.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0048B1D0 XB1.2.1 0x821B9340 PC1.2 0x0048B000 PC1.1 0x00480D30 PC1.0 0x00480EC0 XB1.0 ?.
    bool SetBestSoulGem(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0048BDA0 XB1.2.1 0x821BA4E8 PC1.2 0x0048BBD0 PC1.1 0x00488540 PC1.0 0x00488670 XB1.0 ?.
    ItemChange* GetBestWeapon(TESActorBase* apActorBase, float& afvalue, WEAPON_TYPE aeType, bool abUseCanNotWear);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00489C30 XB1.2.1 0x821B45B8 PC1.2 0x00489A60 PC1.1 0x0047F600 PC1.0 0x0047F790 XB1.0 ?.
    void AddWorn(TESBoundObject* apObject, SInt32 aiNumber, Actor* apActor, ExtraDataList* apExtra,
                   bool ableft, bool abForceEquip);

    // Whether any item came from the given leveled-list entry.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004883D0 XB1.2.1 ? PC1.2 0x00488200 PC1.1 0x00483AD0 PC1.0 0x00483C60 XB1.0 ?.
    bool IsLevelItemInited(SInt32 aiIndex);

    // Weight of the worn items, cached.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00488280 XB1.2.1 0x821C21B8 PC1.2 0x004880B0 PC1.1 0x00483970 PC1.0 0x00483B00 XB1.0 ?.
    float GetEquippedWeight(Actor* apOwner);
    // First item of a package object type, from the container or the changes, and its count.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00486150 XB1.2.1 0x821B8E40 PC1.2 0x00485F80 PC1.1 0x00480A10 PC1.0 0x00480BA0 XB1.0 ?.
    TESBoundObject* GetObjectbyPackObjType(PACKAGE_OBJECT_TYPE aeObjectType, SInt32& ainumb);
    // Whether the inventory holds an item or a reference with the form ID.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00487820 XB1.2.1 0x821C1338 PC1.2 0x00487650 PC1.1 0x00482F30 PC1.0 0x004830C0 XB1.0 ?.
    bool HasObjectId(UInt32 aId);
    // Copies the items into another inventory.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0048E9A0 XB1.2.1 0x821C3378 PC1.2 0x0048E7D0 PC1.1 0x004846D0 PC1.0 0x00484860 XB1.0 ?.
    void CreateCopyofList(InventoryChanges* apCopy, TESObjectREFR* apRef, bool bdontcopyquestitems);

    // Unequips every worn stack, optionally keeping leveled creature items, and drops stacks left empty.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00486030 XB1.2.1 0x821B43F8 PC1.2 0x00485E60 PC1.1 0x0047F4E0 PC1.0 0x0047F670 XB1.0 ?.
    void RemoveAllObjectsWorn(bool abSkipCanNotWear);

    // Removes the charge of every stack and drops stacks left empty.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0048D910 XB1.2.1 0x821BE0F0 PC1.2 0x0048D740 PC1.1 0x00482750 PC1.0 0x004828E0 XB1.0 ?.
    bool RechargeAll();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline TESContainer* GetOriginalContainer();

    BSSimpleList<ItemChange*>* pListofChanges; // 00. Name src: OR PDB
private:
    TESObjectREFR* pRef;           // 04. Name src: OR PDB
    // Dummy reference the inventory item scripts run on.
    // GLOBAL PC1.2.1 0x00B34428 XB1.2.1 0x82AF12B4 PC1.2 0x00B34428 PC1.1 0x00AEF2B8 PC1.0 0x00AD8588 XB1.0 ?. Name src: OR PDB
    static TESObjectREFR* pTempRef;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ResetCachedWeights();

private:
    float fcontainerweight;             // 08. Name src: OR PDB
    float fequippedweight;             // 0C. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004917E0 XB1.2.1 0x821BDA98 PC1.2 0x00491610 PC1.1 0x00489D60 PC1.0 0x00489E90 XB1.0 ?.
    void RemoveNonStolenItems(TESObjectREFR* apRef, TESObjectREFR* apNewContainer);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0048B080 XB1.2.1 0x821B9178 PC1.2 0x0048AEB0 PC1.1 0x00480C00 PC1.0 0x00480D90 XB1.0 ?.
    static TESObjectREFR* __stdcall DropItemIntoWorld(TESObjectREFR* apRef, TESBoundObject* apObject, SInt32 ainumber, TESObjectREFR* apCreatedRef, NiPoint3* apPoint, NiPoint3* apRotate);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetRef() { return pRef; }
};

// Runs the script event (1 equip, 4 drop, 8 unequip) of the item in an extra
// list.

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool ItemChange::HasLeveledExtra()
{
    for (BSSimpleList<ExtraDataList*>* pList = pExtraObjectList; pList && pList->GetItem(); pList = pList->GetNext())
    {
        ExtraDataList* pExtra = pList->GetItem();
        if (pExtra && pExtra->HasLeveledItem())
            return true;
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool ItemChange::IsFirstExtraLeveledCreature()
{
    return pExtraObjectList->m_item->GetLeveledCreature();
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004843B0 XB1.2.1 ? PC1.2 0x004841E0 PC1.1 0x0047D1B0 PC1.0 0x0047D320 XB1.0 ?.
float RoundToMultiple(float value, float divisor);

#endif
