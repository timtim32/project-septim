// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectARMO.h).
#ifndef TESSHARED_TESOBJECTARMO_H
#define TESSHARED_TESOBJECTARMO_H

#include "TESShared/ActorValue.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"

// DATA rating of an armor.
// Type location src: FNV PDB.
// CLASS OBJ_ARMO. Name src: OR PDB
struct OBJ_ARMO
{
    UInt16 sRating;                 // 00. Name src: OR PDB
};

// Armor (ARMO). Names follow xOBSE.
class TESObjectARMO : public TESBoundObject,
      public TESFullName,
      public TESScriptableForm,
      public TESEnchantableForm,
      public TESValueForm,
      public TESWeightForm,
      public TESHealthForm,
      public TESBipedModelForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    TESObjectARMO();
    bool GetArmorWeight();
    ActorValue::Index GetArmorSkill();
    virtual void InitItem();
    virtual bool Load(TESFile* file);
    virtual void Copy(TESForm* apCopy);
    virtual bool Compare(TESForm* form);
    virtual void Save();
    virtual void InitializeData();
    virtual UInt16 GetSaveSize(UInt32 mask);
    virtual void SaveGame(UInt32 mask);
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    virtual ~TESObjectARMO();

    // Armor rating in points (stored in hundredths).
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    float GetArmorRating();
#else // 1.2 change: GetArmorRating moved out of line and scales in double.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 ?.
    float GetArmorRating() { return data.sRating * 0.01f; }
#endif
    float GetCalculatedArmorRating();

protected:
    OBJ_ARMO data;                    // E4. Name src: OR PDB
};

class Setting;
extern Setting* g_apArmorWeightNames[2];

#endif
