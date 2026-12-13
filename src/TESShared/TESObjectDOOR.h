// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectDOOR.h).
#ifndef TESSHARED_TESOBJECTDOOR_H
#define TESSHARED_TESOBJECTDOOR_H

#include "TESShared/TESActorBase.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESObject.h"

class Actor;
class TESSound;
class TESObjectREFR;

// Door (DOOR). Names follow xOBSE.
class TESObjectDOOR : public TESBoundAnimObject,
      public TESFullName,
      public TESModel,
      public TESScriptableForm,
      public TESMagicCasterForm,
      public TESMagicTargetForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // Message box callback that unlocks the door with its key.
    static void MessageActivateDoor();
    // Removes both ends of a load door link.
    static void BreakTeleportLink(TESObjectREFR* apDoor);
    // Plays the "Unequip" sequence of a load door, then updates its sound.
    static void DestroyOblivionGate(TESObjectREFR* apGate, bool abImmediate);
    TESObjectDOOR();
    virtual void InitializeData();
    virtual bool Compare(TESForm* apCompare);
    virtual void Copy(TESForm* apCopy);
    virtual void Save();
    virtual bool Load(TESFile* file);
    virtual void InitItem();
    virtual NiAVObject* Clone3D(TESObjectREFR* ref);
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                          bool abIdFlag, TESBoundObject* apObjecttoGet, SInt32 aicount);

    // Picks a random teleport door.
    TESObjectREFR* FindRandomTeleportTarget(TESObjectREFR* apStartDoor, TESObjectREFR* apActionRef);
    // Makes the player's nearby door the reference of the target.
    static void AutoDoorCallback(NiAVObject* target);
    static bool CanActorIgnoreLock(TESObjectREFR* apDoorRef, Actor* apActor, bool abactivate, bool abmovement);
    void PlayerPullFollower();
    static bool CanActorOpenDoor(TESObjectREFR* apDoorRef, Actor* apActor, bool& abOutMustPick);
    bool IsMinimalUse();
    // Oblivion gate flag (bit 0). Name src: inferred
    bool IsOblivionGate();
    // Hidden flag (bit 2). Name src: inferred
    bool IsHidden();
    // Name src: OR PDB
    bool IsAutomaticDoor();
    // Player teleport through the door.
    void HandlePlayerTeleport(TESObjectREFR* apActivatedDoor);

    void ClearRandomTeleportList();
    // Whether the door has random teleport targets.
    bool IsRandomDoor();
    static bool CanBeRandomTeleport(TESForm* apForm);
    bool RandomlyTeleportsTo(TESForm* apForm);
    virtual void ClearData();                               // 06
    virtual ~TESObjectDOOR();

private:
    TESSound* pOpenSound;            // 58. Name src: OR PDB
    TESSound* pCloseSound;           // 5C. Name src: OR PDB
    TESSound* pLoopSound;            // 60. Name src: OR PDB
    UInt8 cFlags;                // 64. Name src: OR PDB
public:
    UInt8 pad65[3];                 // 65. Name src: inferred
private:
    BSSimpleList<TESForm*> RandomTeleports;    // 68 TNAM. Name src: OR PDB
public:
    static void LinkRandomTeleportDoors(TESObjectREFR* apDoor1, TESObjectREFR* apDoor2);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESSound* GetLoopSound() { return this->pLoopSound; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESSound* GetOpenSound() { return this->pOpenSound; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESSound* GetCloseSound() { return this->pCloseSound; }
};

#endif
