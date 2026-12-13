// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectCONT.h).
#ifndef TESSHARED_TESOBJECTCONT_H
#define TESSHARED_TESOBJECTCONT_H

#include "TESShared/TESActorBase.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESWeightForm.h"

class TESSound;

// Container (CONT). Names follow xOBSE.
class TESObjectCONT : public TESBoundAnimObject,
      public TESContainer,
      public TESFullName,
      public TESModel,
      public TESScriptableForm,
      public TESWeightForm,
      public TESMagicCasterForm,
      public TESMagicTargetForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    static void MessageActivateContainer();
    TESObjectCONT();
    virtual void Copy(TESForm* apCopy);
    virtual bool Compare(TESForm* form);
    virtual void InitializeData();
    virtual void Save();
    virtual void InitItem();
    virtual bool Load(TESFile* file);
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                          bool abIdFlag, TESBoundObject* apObjecttoGet, SInt32 aicount);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetRespawn() { return ((SInt8)cContFlags & (1 << 1)) ? true : false; }
    virtual ~TESObjectCONT();

private:
    TESSound* pOpenSound;            // 70. Name src: OR PDB
    TESSound* pCloseSound;           // 74. Name src: OR PDB
    char cContFlags;           // 78. Name src: OR PDB
public:
    UInt8 pad79[3];                 // 79. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESSound* GetOpenSound() { return this->pOpenSound; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESSound* GetCloseSound() { return this->pCloseSound; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetOpenSound(TESSound* aOpenSound) { pOpenSound = aOpenSound; }
};

#endif
