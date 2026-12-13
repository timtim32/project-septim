// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESAmmo.h).
#ifndef TESSHARED_TESAMMO_H
#define TESSHARED_TESAMMO_H

#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"

class TESFile;

class TESForm;

class TESObjectREFR;

// DATA subrecord.
// Type location src: FNV PDB.
// CLASS AMMO_DATA. Name src: OR PDB
struct AMMO_DATA
{
    float fSpeed;               // 00. Name src: OR PDB
    UInt8 cFlags;               // 04 bit 0 ignores normal weapon resistance. Name src: OR PDB
    UInt8 pad05[3];             // 05. Name src: inferred
};

// Arrow (AMMO). Names follow xOBSE.
class TESAmmo : public TESBoundObject,
      public TESFullName,
      public TESModel,
      public TESIcon,
      public TESEnchantableForm,
      public TESValueForm,
      public TESWeightForm,
      public TESAttackDamageForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class Actor;
    friend class CombatController;
    friend class HighProcess;
    friend class ArrowProjectile;
public:
    TESAmmo();

    virtual void Copy(TESForm* apCopy);
    virtual bool Compare(TESForm* form);
    virtual void Save();
    virtual void InitializeData();
    virtual void InitItem();
    virtual UInt16 GetSaveSize(UInt32 mask);
    virtual void SaveGame(UInt32 mask);
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    virtual ~TESAmmo();
    virtual bool Load(TESFile* file);
    virtual NiAVObject* Clone3D(TESObjectREFR* pRequester, bool deepCopy);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetIgnoreResist() { return (data.cFlags & 1) != 0; }

private:
    AMMO_DATA data;                  // 7C DATA. Name src: OR PDB
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    AMMO_DATA* GetData() { return &data; }
};

#endif
