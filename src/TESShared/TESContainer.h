// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESContainer.h).
#ifndef TESSHARED_TESCONTAINER_H
#define TESSHARED_TESCONTAINER_H

#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSSimpleList.h"
#include "Oblivion/AI/Actor.h"

class InventoryChanges;
class TESForm;
class TESObject;
class TESActorBase;
class TESObjectREFR;
class TESObjectWEAP;
class TESObjectARMO;
class TESObjectCLOT;

// Whether a form type can be carried in an inventory.

// One (count, form) entry of a container.
// Type location src: FNV PDB.
// CLASS ContainerObject. Name src: OR PDB
class ContainerObject
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ContainerObject() : i_count(1), pObj(0) {}
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    ~ContainerObject();

    // Resolves the item form ID.
    // Name src: OR PDB. Args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x004695D0 XB1.2.1 0x82190698 PC1.2 0x00469490 PC1.1 0x004630D0 PC1.0 0x00463120 XB1.0 ?.
    void InitItem(TESForm* owner);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Compare(ContainerObject* apOther);

    SInt32 i_count;   // 00. Name src: OR PDB
    TESBoundObject* pObj;  // 04. Name src: OR PDB
};

// Base inventory of an actor or container: (count, form) entries.
// A CNTO subrecord as stored in the file.
// Type location src: FNV PDB.
// CLASS CONTAINER_OBJECT_FILE. Name src: OR PDB
struct CONTAINER_OBJECT_FILE
{
    UInt32 iObjectID;  // 00. Name src: OR PDB
    SInt32 iCount;     // 04. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS TESContainer. Name src: EXE
class TESContainer : public BaseFormComponent
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class Actor;
    friend class InventoryChanges;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004698B0 XB1.2.1 0x82190E88 PC1.2 0x00469770 PC1.1 0x004636B0 PC1.0 0x00463700 XB1.0 ?.
    float GetContainerWeight();
    // Writes the CNTO subrecords.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004697D0 XB1.2.1 ? PC1.2 0x00469690 PC1.1 0x00463570 PC1.0 0x004635C0 XB1.0 ?.
    void Save();
    // Resolves the item form IDs.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00469E90 XB1.2.1 0x82190B48 PC1.2 0x00469D50 PC1.1 0x004635C0 PC1.0 0x00463610 XB1.0 ?.
    void InitItem(TESForm* owner);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00469500 XB1.2.1 ? PC1.2 0x004693C0 PC1.1 0x004631D0 PC1.0 0x00463210 XB1.0 ?.
    void SetContainerInitialized(bool flag);
    // Adds a CNTO entry whose form ID is not resolved yet.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00469750 XB1.2.1 0x821907E8 PC1.2 0x00469610 PC1.1 0x00463340 PC1.0 0x00463380 XB1.0 ?.
    void AddObject(CONTAINER_OBJECT_FILE* apCOFile);

    // FUNCTION PC1.2.1 0x00469690 XB1.2.1 ? PC1.2 0x00469550 PC1.1 0x00463280 PC1.0 0x004632C0 XB1.0 ?.
    TESContainer();
protected:
    // Finds the entry of an item; only when entries are copied (type bit 0).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00469950 XB1.2.1 ? PC1.2 0x00469810 PC1.1 0x00463750 PC1.0 0x004637A0 XB1.0 ?.
    ContainerObject* GetContainerObject(TESObject* form);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00463530 PC1.0 0x00463580 XB1.0 ?.
    void AddDuplicateObject(ContainerObject* pCObj);
    // Adds every entry to inventory changes, each with its own extra list.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004699C0 XB1.2.1 0x821913C0 PC1.2 0x00469880 PC1.1 0x004637F0 PC1.0 0x00463840 XB1.0 ?.
    void AddLevItemContainerToChanges(SInt32 aiLevItemIndex, InventoryChanges* apChanges);
    // Highest scoring weapon for the actor.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00469AB0 XB1.2.1 ? PC1.2 0x00469970 PC1.1 0x004638E0 PC1.0 0x00463930 XB1.0 ?.
    TESObjectWEAP* GetBestWeapon(TESActorBase* actor);
    // Highest scoring armor covering the biped slot.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00469B30 XB1.2.1 0x821914E8 PC1.2 0x004699F0 PC1.1 0x00463960 PC1.0 0x004639B0 XB1.0 ?.
    TESObjectARMO* GetBestArmor(TESActorBase* actor, BIPED_OBJECT slot);
    // Highest scoring clothing covering the biped slot.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00469BD0 XB1.2.1 0x821915A8 PC1.2 0x00469A90 PC1.1 0x004639F0 PC1.0 0x00463A40 XB1.0 ?.
    TESObjectCLOT* GetBestClothing(TESActorBase* actor, BIPED_OBJECT slot);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00469990 XB1.2.1 ? PC1.2 0x00469850 PC1.1 0x004637C0 PC1.0 0x00463810 XB1.0 ?.
    void MultiplyContainerCounts(SInt32 factor);
    // Whether an item is listed; only when entries are copied.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00469920 XB1.2.1 0x82190F20 PC1.2 0x004697E0 PC1.1 0x00463720 PC1.0 0x00463770 XB1.0 ?.
    bool HasObject(TESObject* apObject);
    // Count of an item, or 0.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00469CA0 XB1.2.1 ? PC1.2 0x00469B60 PC1.1 0x00463AB0 PC1.0 0x00463B00 XB1.0 ?.
    SInt32 GetObjectCount(TESObject* form);
    // Item at an index, or null.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00469C70 XB1.2.1 ? PC1.2 0x00469B30 PC1.1 0x00463A80 PC1.0 0x00463AD0 XB1.0 ?.
    TESObject* GetObjectbyIndex(SInt32 index);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00469D10 XB1.2.1 0x821908C8 PC1.2 0x00469BD0 PC1.1 0x004633C0 PC1.0 0x00463400 XB1.0 ?.
    SInt32 AddObject(TESObject* form, SInt32 count, bool replace);
    // Adds every item of another container.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00469FD0 XB1.2.1 ? PC1.2 0x00469E90 PC1.1 0x00463780 PC1.0 0x004637D0 XB1.0 ?.
    void AddContainerContents(TESContainer* other);
    // Gives every entry to a reference, running item scripts once per item.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046A020 XB1.2.1 0x82191010 PC1.2 0x00469EE0 PC1.1 0x00463BA0 PC1.0 0x00463BF0 XB1.0 ?.
    void AddContainerToReference(TESObjectREFR* apRef);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004696F0 XB1.2.1 ? PC1.2 0x004695B0 PC1.1 0x004632E0 PC1.0 0x00463320 XB1.0 ?.
    void RemoveObjectIndex(UInt32 index);
    // FUNCTION PC1.2.1 0x0046A010 XB1.2.1 0x82190778 PC1.2 0x00469ED0 PC1.1 0x00463B90 PC1.0 0x00463BE0 XB1.0 ?.
    ~TESContainer();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00470320 XB1.2.1 ? PC1.2 F0x004693B0 PC1.1 0x004631C0 PC1.0 F0x004698C0 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00469D00 XB1.2.1 0x82190770 PC1.2 0x00469BC0 PC1.1 0x00463AE0 PC1.0 0x00463B30 XB1.0 ?.
    virtual void ClearDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00469820 XB1.2.1 0x82190C40 PC1.2 0x004696E0 PC1.1 0x00463640 PC1.0 0x00463690 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00469F30 XB1.2.1 0x82190D38 PC1.2 0x00469DF0 PC1.1 0x00463AF0 PC1.0 0x00463B40 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);

    // Deletes every entry.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004696B0 XB1.2.1 ? PC1.2 0x00469570 PC1.1 0x004632A0 PC1.0 0x004632E0 XB1.0 ?.
    void FreeObjectList();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetContainerInitialized();
protected:
    char contFlag;             // 04 bit 0: initialized. Name src: OR PDB
public:
    UInt8 pad05;                // 05. Name src: inferred
    UInt16 pad06;               // 06. Name src: inferred
protected:
    BSSimpleList<ContainerObject*> objectList;   // 08. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00469520 XB1.2.1 0x82190F70 PC1.2 0x004693E0 PC1.1 0x00463200 PC1.0 0x00463240 XB1.0 ?.
    static bool ContainerCanHoldType(UInt8 formType);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00469980 XB1.2.1 ? PC1.2 0x00469840 PC1.1 0x004631F0 PC1.0 0x00463230 XB1.0 ?.
    static bool IsGold(TESObject* pObj);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<ContainerObject*>* GetObjectList() { return &objectList; }
};

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool ContainerObject::Compare(ContainerObject* apCompare)
{
    return i_count == apCompare->i_count && pObj == apCompare->pObj;
}

#endif
