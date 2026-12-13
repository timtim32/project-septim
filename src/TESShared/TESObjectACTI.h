// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectACTI.h).
#ifndef TESSHARED_TESOBJECTACTI_H
#define TESSHARED_TESOBJECTACTI_H

#include "TESShared/TESActorBase.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESProduceForm.h"

class TESSound;

// Activator (ACTI). Names follow xOBSE.
// Type location src: OR PDB.
class TESObjectACTI : public TESBoundAnimObject,
      public TESFullName,
      public TESModel,
      public TESScriptableForm,
      public TESMagicTargetForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class TESObjectREFR;
public:
    TESObjectACTI();
    virtual void Save();
    virtual void Copy(TESForm* apCopy);
    virtual bool Compare(TESForm* form);
    virtual void InitializeData();
    virtual void InitItem();
    virtual bool Load(TESFile* file);
    virtual bool Activate(TESObjectREFR* target, TESObjectREFR* activator,
                          bool abIdFlag, TESBoundObject* apObjectToGet, SInt32 aiCount);
    virtual ~TESObjectACTI();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESSound* GetLoopingSound() { return pSoundLoop; }

private:
    TESSound* pSoundLoop;            // 54. Name src: OR PDB
};

#endif
