// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLevCreature.h).
#ifndef TESSHARED_TESLEVCREATURE_H
#define TESSHARED_TESLEVCREATURE_H

#include "TESShared/Settings/Setting.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESScriptableForm.h"

class TESActorBase;
class TESContainer;

class TESForm;

class TESObjectREFR;

class TESFile;

// Leveled creature list (LVLC). Names follow xOBSE.
// Type location src: OR PDB.
// CLASS TESLevCreature. Name src: EXE
class TESLevCreature : public TESBoundAnimObject,
      public TESLeveledList,
      public TESScriptableForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    void TryToFindExistingObjectsForContainer(TESContainer* apCont);
    // GLOBAL PC1.2.1 0x00B35AB0 XB1.2.1 0x82A70FD4 PC1.2 0x00B35AB0 PC1.1 0x00AF23A0 PC1.0 0x00ADA6B8 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> iLevCreaLevelDifferenceMax;
    TESLevCreature();
    virtual void Save();
    virtual SInt32 GetMaxLevelDifference();
    virtual void Copy(TESForm* apCopy);
    virtual bool Compare(TESForm* form);
    virtual void InitializeData();
    virtual ~TESLevCreature();
    virtual void InitItem();                             // 1B
    virtual bool Load(TESFile* file);
    virtual NiAVObject* Clone3D(TESObjectREFR* apRequester);                    // 45

protected:
    TESActorBase* pTemplate;     // 40. Name src: OR PDB
public:
    TESActorBase* GetTemplateActorBase();
    virtual void UnClone3D(TESObjectREFR* apRequester);
};

#endif
