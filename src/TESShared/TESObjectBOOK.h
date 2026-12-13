// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectBook.h).
#ifndef TESSHARED_TESOBJECTBOOK_H
#define TESSHARED_TESOBJECTBOOK_H

#include "TESShared/TESDescription.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"

// DATA subrecord.
// Type location src: FNV PDB.
// CLASS OBJ_BOOK. Name src: OR PDB
struct OBJ_BOOK
{
UInt8 cFlags;               // 00. Name src: OR PDB
char eTeaches;  // 01. skill group index, -1 = none. Name src: OR PDB
};

// Book or scroll (BOOK). Names follow xOBSE.
class TESObjectBOOK : public TESBoundObject,
      public TESFullName,
      public TESModel,
      public TESIcon,
      public TESScriptableForm,
      public TESEnchantableForm,
      public TESValueForm,
      public TESWeightForm,
      public TESDescription
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class BookMenu;
    friend class LowProcess;
public:
    TESObjectBOOK();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetText() { return GetDescription(0, DESC_ID); }
    virtual void Copy(TESForm* apCopy);
    virtual bool Compare(TESForm* form);
    virtual void Save();
    virtual void InitializeData();
    virtual bool Load(TESFile* file);
    virtual void InitItem();
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    virtual UInt16 GetSaveSize(UInt32 mask);
    virtual void SaveGame(UInt32 mask);
    virtual bool Activate(TESObjectREFR* target, TESObjectREFR* activator,
                          bool abIdFlag, TESBoundObject* apObjectToGet, SInt32 aiCount);
    // Actor value code of the taught skill, -1 for none.
    ActorValue::Index GetTeaches();
    // Name src: OR PDB; takes an actor value, -1 for none.
    void SetTeaches(ActorValue::Index aeVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetScroll() { return (Data.cFlags & 1) != 0; }
    virtual ~TESObjectBOOK();

private:
    OBJ_BOOK Data;                  // 88. Name src: OR PDB
public:
    UInt8 pad8A[2];                 // 8A. Name src: inferred
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    OBJ_BOOK* GetData() { return &Data; }
};

#endif
