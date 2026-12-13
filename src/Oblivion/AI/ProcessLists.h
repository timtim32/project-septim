// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/ProcessLists.h).
#ifndef GAME_PROCESSMANAGER_H
#define GAME_PROCESSMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Oblivion/AI/LipSyncBackgroundManager.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Package.h"
#include "Types.h"

class SpectatorPackage;
class TESEffectShader;
class BSShaderLightingProperty;

class Actor;
class Crime;
class MobileObject;
class TESPackage;
class BSTempEffect;
class TESObjectREFR;
class TESForm;
class TESNPC;
class TESFaction;

template <class T> class BSSimpleList;

// Keeps the lists of actors by AI process level. Only the members used so far
// are declared.
class ReferenceProcessList;

#include "Oblivion/AI/ReferenceProcessList.h"

// CLASS ProcessLists. Name src: OR PDB
class BSShaderProperty;

class TESObjectCELL;
// Type location src: OR PDB.
class ProcessLists
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
friend class MagicBoltProjectile;
    friend class ArrowProjectile;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00679060 XB1.2.1 0x8242C7B0 PC1.2 0x00678C00 PC1.1 0x00663950 PC1.0 0x00663AC0 XB1.0 ?.
    void FinishGeometryDecalEffects();
    // FUNCTION PC1.2.1 0x0067AF60 XB1.2.1 0x82426ED0 PC1.2 0x0067A9A0 PC1.1 0x00663310 PC1.0 0x00663480 XB1.0 ?.
    ProcessLists();
    // FUNCTION PC1.2.1 0x00678390 XB1.2.1 0x82427008 PC1.2 0x00677F30 PC1.1 0x0065E940 PC1.0 0x0065EB90 XB1.0 ?.
    ~ProcessLists();
    // Registers a shader property of a removed part.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0067AB40 XB1.2.1 0x8242C088 PC1.2 0x0067A580 PC1.1 0x00664BE0 PC1.0 0x00664D50 XB1.0 ?.
    void RemoveTempEffectsForShaderLightingProperty(BSShaderLightingProperty* apProperty);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00674500 XB1.2.1 0x82426E08 PC1.2 0x00673FC0 PC1.1 0x0065E8F0 PC1.0 0x0065EB40 XB1.0 ?.
    void SkipHighListFadeIn();
    // Removes the non-persistent actors from high process.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 0x00661E80 PC1.0 0x006620D0 XB1.0 ?.
    void FlushNonPersistentActors(SInt32 aiCount);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00676D30 XB1.2.1 0x8242CC78 PC1.2 0x006767F0 PC1.1 0x00661670 PC1.0 0x006618C0 XB1.0 ?.
    void StopAllActorsInDialog();
    // Prints the detection lists (true) or the AI lists (false).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00676B40 XB1.2.1 ? PC1.2 0x00676600 PC1.1 - PC1.0 - XB1.0 ?.
    void PrintLists(bool abDetection);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00676D90 XB1.2.1 ? PC1.2 0x00676850 PC1.1 0x006616D0 PC1.0 0x00661920 XB1.0 ?.
    void PrintActorsInDialog();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00675880 XB1.2.1 0x82429770 PC1.2 0x00675340 PC1.1 0x0065FCE0 PC1.0 0x0065FF30 XB1.0 ?.
    void TurnOffMovementinHigh();
    // Called after a save is loaded.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00675F40 XB1.2.1 0x8242A0B8 PC1.2 0x00675A00 PC1.1 0x00660360 PC1.0 0x006605B0 XB1.0 ?.
    void AnimateDeadActors();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00675310 XB1.2.1 0x82428978 PC1.2 0x00674DD0 PC1.1 0x0065F7A0 PC1.0 0x0065F9F0 XB1.0 ?.
    void InitPackageLocations();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00678750 XB1.2.1 0x8242A1B8 PC1.2 0x006782F0 PC1.1 0x006603D0 PC1.0 0x00660620 XB1.0 ?.
    void PlaceActorsinBedsOrChairs();
    // Ends the wait for every actor: unloads the 3D of actors whose cell is gone and re-adds the others.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00679A70 XB1.2.1 0x8242DA70 PC1.2 0x00679610 PC1.1 0x00661C20 PC1.0 0x00661E70 XB1.0 ?.
    void Update3DAfterResting();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00675FC0 XB1.2.1 0x8242AB60 PC1.2 0x00675A80 PC1.1 0x006609C0 PC1.0 0x00660C10 XB1.0 ?.
    void PutActorsonHorsesIfRiding();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00673BD0 XB1.2.1 ? PC1.2 0x00673690 PC1.1 0x0065E080 PC1.0 0x0065E2D0 XB1.0 ?.
    void SortProcessList(PROCESS_TYPE aWhichList);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00677360 XB1.2.1 0x8242DE38 PC1.2 0x00676E20 PC1.1 0x00661E30 PC1.0 0x00662080 XB1.0 ?.
    void HandleInvalidPositions();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00676A40 XB1.2.1 0x8242BC70 PC1.2 0x00676500 PC1.1 0x006613A0 PC1.0 0x006615F0 XB1.0 ?.
    void HandleInvalidPostionAfterFastTravel();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00677A90 XB1.2.1 0x8242F420 PC1.2 0x00677550 PC1.1 0x00662B80 PC1.0 0x00662DD0 XB1.0 ?.
    void RebuildActorsCloseToPlayer();
    // Actors whose alarm package lists apCrime; with abRemove the crime is passed to those packages instead.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00675740 XB1.2.1 0x82429570 PC1.2 0x00675200 PC1.1 0x0065FBA0 PC1.0 0x0065FDF0 XB1.0 ?.
    BSSimpleList<Actor*>* GetActorsProcessCrimeAlarm(Crime* apCrime, bool bdelete);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00673A50 XB1.2.1 0x82425AA0 PC1.2 0x00673510 PC1.1 0x0065DEF0 PC1.0 0x0065E140 XB1.0 ?.
    ReferenceProcessList* GetReferenceProcessList(PROCESS_TYPE aeWhichList);
    // Resets the inventory of the living low and middle-low process actors.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006772E0 XB1.2.1 0x8242DD68 PC1.2 0x00676DA0 PC1.1 0x00661DB0 PC1.0 0x00662000 XB1.0 ?.
    void InitActorLeveledItems();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006773B0 XB1.2.1 0x8242DED8 PC1.2 0x00676E70 PC1.1 0x006620F0 PC1.0 0x00662340 XB1.0 ?.
    bool AreHostilActorsNear(bool abInterior);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00676EE0 XB1.2.1 0x8242CE80 PC1.2 0x006769A0 PC1.1 0x00661820 PC1.0 0x00661A70 XB1.0 ?.
    void KillAllProjectiles();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00676E40 XB1.2.1 0x8242CD50 PC1.2 0x00676900 PC1.1 0x00661780 PC1.0 0x006619D0 XB1.0 ?.
    void PostProcessProjectiles();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00675D50 XB1.2.1 0x82429DF8 PC1.2 0x00675810 PC1.1 0x00660180 PC1.0 0x006603D0 XB1.0 ?.
    void StopCombatandAlarmonActor(Actor* apActor, bool bNotAlarm);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00675E90 XB1.2.1 0x8242A028 PC1.2 0x00675950 PC1.1 0x006602B0 PC1.0 0x00660500 XB1.0 ?.
    void ProcessLists::RemoveAllCrimesforAnActor(Actor* actor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006748B0 XB1.2.1 0x82427A28 PC1.2 0x00674370 PC1.1 0x0065EDF0 PC1.0 0x0065F040 XB1.0 ?.
    void AddActorToTempChangeList(MobileObject* apActor);
    // Drops the farthest actors from the close-to-player list until it fits its limit.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067A230 XB1.2.1 ? PC1.2 0x00679DD0 PC1.1 0x00664440 PC1.0 0x006645B0 XB1.0 ?.
    void SortActorsCloseToPlayer();
    // Drops the farthest close actors until the list fits the limit.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006747C0 XB1.2.1 ? PC1.2 0x00674280 PC1.1 0x0065ED00 PC1.0 0x0065EF50 XB1.0 ?.
    BSSimpleList<TESObjectREFR*>* GetActorsCloseToPlayer();
    // Adds an actor to the close-to-player list once; the distance is passed but not used.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00674820 XB1.2.1 ? PC1.2 0x006742E0 PC1.1 0x0065ED60 PC1.0 0x0065EFB0 XB1.0 ?.
    void InsertActorCloseToPlayer(class Actor* apActor, float afDistance);
    // Writes the six crime lists.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00677060 XB1.2.1 0x8242D030 PC1.2 0x00676B20 PC1.1 0x006619B0 PC1.0 0x00661C00 XB1.0 ?.
    void SaveGame();
    // Reads the six crime lists.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006770F0 XB1.2.1 0x8242D108 PC1.2 0x00676BB0 PC1.1 0x00661A40 PC1.0 0x00661C90 XB1.0 ?.
    void LoadGame();
    // Stops the actors running the spectator package of an event.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00674FD0 XB1.2.1 0x82428408 PC1.2 0x00674A90 PC1.1 0x0065F460 PC1.0 0x0065F6B0 XB1.0 ?.
    void NullOutSpectatorPackage(class SpectatorEvent* apEvent);
    // Drops a package that is about to be deleted from the processes.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00675090 XB1.2.1 0x82428528 PC1.2 0x00674B50 PC1.1 0x0065F520 PC1.0 0x0065F770 XB1.0 ?.
    void NullOutActorsPackage(TESPackage* apPackage);
    // Removes an object from the processes, before it is deleted.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00674E10 XB1.2.1 ? PC1.2 0x006748D0 PC1.1 0x0065F310 PC1.0 0x0065F560 XB1.0 ?.
    void RemoveActorFromTempChangeList(MobileObject* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00675BB0 XB1.2.1 ? PC1.2 0x00675670 PC1.1 0x0065FFD0 PC1.0 0x00660220 XB1.0 ?.
    Crime* GetCrimeinGlobalCrimeList(TESPackage::CRIME_TYPE aeType, SInt32 aiCrime);
    // Crime of a type reported by a criminal against a victim.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00675BF0 XB1.2.1 ? PC1.2 0x006756B0 PC1.1 0x00660020 PC1.0 0x00660270 XB1.0 ?.
    Crime* GetCrimeinGlobalCrimeList(Actor* apCriminal, TESObjectREFR* apVictim, TESPackage::CRIME_TYPE aeType);
    // Returns a new list of the actors who can witness a crime, which the caller deletes.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00675220 XB1.2.1 0x824287C8 PC1.2 0x00674CE0 PC1.1 0x0065F6A0 PC1.0 0x0065F8F0 XB1.0 ?.
    Actor* GetActorRefInHigh(TESNPC* apNpc);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006758E0 XB1.2.1 0x82429820 PC1.2 0x006753A0 PC1.1 0x0065FD30 PC1.0 0x0065FF80 XB1.0 ?.
    BSSimpleList<TESObjectREFR*>* IsActorTargetingREFinPackage(TESObjectREFR* apActor, PTYPE apType, bool bOnlyHigh);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00675290 XB1.2.1 0x824288A0 PC1.2 0x00674D50 PC1.1 0x0065F720 PC1.0 0x0065F970 XB1.0 ?.
    Actor* GetActorRefInHigh(TESFaction* apFaction);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00675B30 XB1.2.1 0x82429BE0 PC1.2 0x006755F0 PC1.1 0x0065FF70 PC1.0 0x006601C0 XB1.0 ?.
    void ProcessLists::AddtoGlobalCrimeList(Crime* crime);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00676480 XB1.2.1 0x8242B380 PC1.2 0x00675F40 PC1.1 0x00660E30 PC1.0 0x00661080 XB1.0 ?.
    Actor* FindOwnerSellsObject(TESObjectREFR* pRef);
    // Returns a new list of the actors related to a form, which the caller deletes.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00674E40 XB1.2.1 0x82428288 PC1.2 0x00674900 PC1.1 0x0065F340 PC1.0 0x0065F590 XB1.0 ?.
    BSSimpleList<TESObjectREFR*>* GetActorTargetinganObject(UInt32 aId, Actor* apActorPickup);
    // Removes an object from the list of its process level.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00674550 XB1.2.1 0x82427260 PC1.2 0x00674010 PC1.1 0x0065EAD0 PC1.0 0x0065ED20 XB1.0 ?.
    void RemoveReference(MobileObject* apActor, PROCESS_TYPE aWhichList);
    // Moves the mobile objects of a reference list to their process levels, or queues them.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006786A0 XB1.2.1 0x824278E0 PC1.2 0x00678240 PC1.1 0x00663580 PC1.0 0x006636F0 XB1.0 ?.
    void ChangeProcessLevel(BSSimpleList<TESObjectREFR*>* apList, bool abChangeLevel);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00673A90 XB1.2.1 0x82427180 PC1.2 0x00673550 PC1.1 0x0065DF30 PC1.0 0x0065E180 XB1.0 ?.
    void AddReference(MobileObject* apActor, PROCESS_TYPE aWhichList, bool aiWhere, bool abinsert, MobileObject* apInsertActor);
    // Filters a list of references.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006753F0 XB1.2.1 0x82429138 PC1.2 0x00674EB0 PC1.1 0x0065F880 PC1.0 0x0065FAD0 XB1.0 ?.
    BSSimpleList<TESObjectREFR*>* SendResistArresttoGuards(Actor* apActor, BSSimpleList<TESObjectREFR*>* apDoorList);
    // Witnesses of a crime among the collected references.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067A420 XB1.2.1 0x82428DB8 PC1.2 0x00679FC0 PC1.1 0x00664620 PC1.0 0x00664790 XB1.0 ?.
    BSSimpleList<TESObjectREFR*>* SendActorsYellAlarm(Crime* apCrime, BSSimpleList<TESObjectREFR*>* apDoorList);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00678D30 XB1.2.1 0x8242BDA8 PC1.2 0x006788D0 PC1.1 0x00663630 PC1.0 0x006637A0 XB1.0 ?.
    void AddTempEffect(BSTempEffect* apTempEffect);
    // Number of crimes of a type, optionally only those of one criminal.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00675EF0 XB1.2.1 ? PC1.2 0x006759B0 PC1.1 0x00660310 PC1.0 0x00660560 XB1.0 ?.
    SInt32 ProcessLists::GetNumberofCrimes(TESPackage::CRIME_TYPE auiType, Actor* apCriminal);
    // Finds the temp effect playing on a reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00679120 XB1.2.1 0x8242C888 PC1.2 0x00678CC0 PC1.1 0x00663A10 PC1.0 0x00663B80 XB1.0 ?.
    MagicShaderHitEffect* FindActiveShaderHitEffect(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00679240 XB1.2.1 0x8242C9D0 PC1.2 0x00678DE0 PC1.1 0x00663B20 PC1.0 0x00663C90 XB1.0 ?.
    class MagicShaderHitEffect* FindAndCleanupWeaponShaderHitEffect(TESObjectREFR* apRef, TESEffectShader* apShader);
    // Index of an object in the list of a process level.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00675CC0 XB1.2.1 ? PC1.2 0x00675780 PC1.1 0x006600F0 PC1.0 0x00660340 XB1.0 ?.
    UInt16 GetCrimeIndex(TESPackage::CRIME_TYPE aeType, Crime* apCrime);
    // Object at an index in the list of a process level.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00675D00 XB1.2.1 ? PC1.2 0x006757C0 PC1.1 0x00660130 PC1.0 0x00660380 XB1.0 ?.
    Crime* GetCrimeByIndex(TESPackage::CRIME_TYPE aeType, UInt16 aiCrimeIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00679340 XB1.2.1 0x8242CAF8 PC1.2 0x00678EE0 PC1.1 0x00663C20 PC1.0 0x00663D90 XB1.0 ?.
    bool FlareHitEffect(TESObjectREFR* apEffectTarget, MagicSystem::FlareType aeFlareType);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00674850 XB1.2.1 ? PC1.2 0x00674310 PC1.1 0x0065ED90 PC1.0 0x0065EFE0 XB1.0 ?.
    void RemoveActorCloseToPlayer(Actor* pactor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006765A0 XB1.2.1 0x8242B520 PC1.2 0x00676060 PC1.1 0x00660F60 PC1.0 0x006611B0 XB1.0 ?.
    void RemoveActorInDetectionLists(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006765F0 XB1.2.1 0x8242B5B8 PC1.2 0x006760B0 PC1.1 0x00660FB0 PC1.0 0x00661200 XB1.0 ?.
    void MoveActorsToJailMarker(TESObjectREFR* apDoor, TESObjectREFR* apMarkercheck, bool abSetWaiting);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00678D90 XB1.2.1 0x8242C4A0 PC1.2 0x00678930 PC1.1 0x00663690 PC1.0 0x00663800 XB1.0 ?.
    void FinishMagicHitEffect(TESObjectREFR* apEffectTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00674F70 XB1.2.1 ? PC1.2 0x00674A30 PC1.1 - PC1.0 - XB1.0 ?.
    void ProcessLists::NullOutReferenceInCrimeList(TESObjectREFR* ref);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00679C10 XB1.2.1 0x8242E0B8 PC1.2 0x006797B0 PC1.1 0x00662230 PC1.0 0x00662480 XB1.0 ?.
    void ReferDestructorNullOut(TESObjectREFR* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00676F90 XB1.2.1 0x8242CF60 PC1.2 0x00676A50 PC1.1 0x006618D0 PC1.0 0x00661B20 XB1.0 ?.
    void ProcessLists::NullOutActorInCrimeList(Actor* apActor);
    // Adds the actors of a reference list to the process lists.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006745D0 XB1.2.1 0x82427670 PC1.2 0x00674090 PC1.1 0x0065EB50 PC1.0 0x0065EDA0 XB1.0 ?.
    void ProcessActors(BSSimpleList<TESObjectREFR*>* apList);
    // Resolves the crimes after a load.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00677240 XB1.2.1 0x823964E8 PC1.2 0x00676D00 PC1.1 0x00661B80 PC1.0 0x00661DD0 XB1.0 ?.
    void InitLoadGame();
    // Stops the model hit effects of an owner that play a model.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00678F50 XB1.2.1 0x8242C690 PC1.2 0x00678AF0 PC1.1 0x00663840 PC1.0 0x006639B0 XB1.0 ?.
    void FinishMagicModelHitEffect(TESObjectREFR* apEffectTarget, char* apFilename);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00678E70 XB1.2.1 0x8242C598 PC1.2 0x00678A10 PC1.1 0x00663760 PC1.0 0x006638D0 XB1.0 ?.
    void FinishMagicShaderHitEffect(TESObjectREFR* apEffectTarget, TESEffectShader* apShader);
    // Current game time.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00673B00 XB1.2.1 ? PC1.2 0x006735C0 PC1.1 0x0065DFA0 PC1.0 0x0065E1F0 XB1.0 ?.
    float GetSystemTimeClock();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00673B10 XB1.2.1 0x82427348 PC1.2 0x006735D0 PC1.1 0x0065DFB0 PC1.0 0x0065E200 XB1.0 ?.
    void SetSystemTimeClock(float afTime);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006768C0 XB1.2.1 0x8242B9D0 PC1.2 0x00676380 PC1.1 0x00661240 PC1.0 0x00661490 XB1.0 ?.
    void MoveFollowersOnToPlayer();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00677A00 XB1.2.1 0x8242F300 PC1.2 0x006774C0 PC1.1 0x00662AF0 PC1.0 0x00662D40 XB1.0 ?.
    void UnloadAllActorPermanentMagic();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00676940 XB1.2.1 0x8242BAD0 PC1.2 0x00676400 PC1.1 0x006612C0 PC1.0 0x00661510 XB1.0 ?.
    void MoveActorsToReference(TESObjectREFR* apMarker);
    // Removes the actors of a cell from the process lists.
    // Per-frame update of the process lists.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00678510 XB1.2.1 0x824273C0 PC1.2 0x006780B0 PC1.1 0x00663420 PC1.0 0x00663590 XB1.0 ?.
    void UpdateProcessLists();
    // Updates of the low, middle low, middle high and high actors.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00673C10 XB1.2.1 0x82425AF0 PC1.2 0x006736D0 PC1.1 0x0065E0C0 PC1.0 0x0065E310 XB1.0 ?.
    void UpdateLowList(float afDelta, bool abSleeping);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00673E90 XB1.2.1 0x82425E80 PC1.2 0x00673950 PC1.1 0x0065E320 PC1.0 0x0065E570 XB1.0 ?.
    void UpdateMiddleLowList(float afDelta, bool abSleeping);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00674200 XB1.2.1 0x824262C8 PC1.2 0x00673CC0 PC1.1 0x0065E670 PC1.0 0x0065E8C0 XB1.0 ?.
    void UpdateMiddleHighList(float afDelta, bool abSleeping);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00677EC0 XB1.2.1 0x824266B8 PC1.2 0x00677A60 PC1.1 0x00662EC0 PC1.0 0x00663030 XB1.0 ?.
    void UpdateHighList(float afDelta, bool abSleeping);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00677500 XB1.2.1 0x8242EB18 PC1.2 0x00676FC0 PC1.1 0x00662630 PC1.0 0x00662880 XB1.0 ?.
    void DisableExcessDeadActors(float afDeltaTime);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006761A0 XB1.2.1 0x8242AE40 PC1.2 0x00675C60 PC1.1 0x00660B80 PC1.0 0x00660DD0 XB1.0 ?.
    void BuildFollowerListRecursive(class Actor* apActor, BSSimpleList<class Actor*>& aReturnList);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006762B0 XB1.2.1 0x8242B080 PC1.2 0x00675D70 PC1.1 0x00660C70 PC1.0 0x00660EC0 XB1.0 ?.
    DETECTION_LEVEL GetHighestDetectionLevelForActor(class Actor* apActor, bool abIncludeFollowers);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00677010 XB1.2.1 ? PC1.2 0x00676AD0 PC1.1 0x00661960 PC1.0 0x00661BB0 XB1.0 ?.
    UInt16 GetSaveSize();
    // Deletes the crimes of the crime lists.
    // Resets the process lists.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067AE90 XB1.2.1 0x8242DA00 PC1.2 0x0067A8D0 PC1.1 0x00664F40 PC1.0 0x006650B0 XB1.0 ?.
    void RevertTempEffects();
    // Updates the temporary effects and drops the finished ones.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067ACA0 XB1.2.1 0x8242C258 PC1.2 0x0067A6E0 PC1.1 0x00664D50 PC1.0 0x00664EC0 XB1.0 ?.
    void UpdateTempEffects(float afDelta);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00679480 XB1.2.1 0x8242D380 PC1.2 0x00679020 PC1.1 0x00663D50 PC1.0 0x00663EC0 XB1.0 ?.
    UInt32 GetTempEffectsListSaveSize();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00679630 XB1.2.1 0x8242D540 PC1.2 0x006791D0 PC1.1 0x00663F20 PC1.0 0x00664090 XB1.0 ?.
    void SaveTempEffectsList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00679850 XB1.2.1 0x8242D790 PC1.2 0x006793F0 PC1.1 0x00664150 PC1.0 0x006642C0 XB1.0 ?.
    void LoadTempEffectsList();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006760D0 XB1.2.1 0x8242AD00 PC1.2 0x00675B90 PC1.1 0x00660AC0 PC1.0 0x00660D10 XB1.0 ?.
    bool IsActorDetected(class Actor* apActor);
    // Whether the actor is the player, none, or in the list of actors close to the player.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00674860 XB1.2.1 ? PC1.2 0x00674320 PC1.1 0x0065EDA0 PC1.0 0x0065EFF0 XB1.0 ?.
    bool IsActorNCloseToPlayer(Actor* apActor, SInt32 aiNumber);
    // Moves, respawns or drops the objects of the temp change list.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00674A20 XB1.2.1 0x82427CF0 PC1.2 0x006744E0 PC1.1 0x0065EF40 PC1.0 0x0065F190 XB1.0 ?.
    void ChangeProcessLevelTempList();
    // Restores the escort and follow links of the actors.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00674950 XB1.2.1 0x82427B50 PC1.2 0x00674410 PC1.1 0x0065EE80 PC1.0 0x0065F0D0 XB1.0 ?.
    void UpdateFollowerTempList();
    // Clears the magic links of the other mobile objects to a deleted one.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00677B50 XB1.2.1 0x8242F510 PC1.2 0x00677610 PC1.1 0x00662C10 PC1.0 - XB1.0 ?.
    void CleanupMobileObjectsInTempChangeList(class MobileObject* apMob, bool abMagicCaster);
    // Reports an arrow impact near actors.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00677760 XB1.2.1 0x8242EEA8 PC1.2 0x00677220 PC1.1 0x00662870 PC1.0 0x00662AC0 XB1.0 ?.
    void GiveDetectionBoostFromMagicArrowHit(class Actor* apActor, NiPoint3 aLocation, bool abPersonal, class Actor* apTarget);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00675C40 XB1.2.1 0x82429D40 PC1.2 0x00675700 PC1.1 0x00660070 PC1.0 0x006602C0 XB1.0 ?.
    bool IsCrimeinGlobalCrimeList(class Actor* apTarget, class Actor* apCriminal, class Actor* apAwareCrime, TESPackage::CRIME_TYPE aeType, class TESForm* apform, SInt32 aiCrimeNumber);
    // Name src: OR PDB
    bool IsCrimeinGlobalCrimeList(Crime*);

private:
    ReferenceProcessList MiddleHighReferenceProcessList; // 00. Name src: OR PDB
    ReferenceProcessList MiddleLowReferenceProcessList; // 0C. Name src: OR PDB
    ReferenceProcessList LowReferenceProcessList; // 18. Name src: OR PDB
    float fSecondsPassedNoProcess; // 24. Name src: OR PDB
    BSSimpleList<Crime*>* GlobalCrimeListArray[6]; // 28 one per crime type. Name src: OR PDB
    BSSimpleList<NiPointer<BSTempEffect> > GlobalTempEffectList; // 40. Name src: OR PDB
    BSSimpleList<NiPointer<BSTempEffect> > MagicEffectList; // 48. Name src: OR PDB
    BSSimpleList<class MobileObject*> ProjectilePostProcessList;  // 50. active magic projectiles. Name src: OR PDB
    BSSimpleList<TESObjectREFR*> TempShouldMoveList; // 58. Name src: OR PDB
    BSSimpleList<TESObjectREFR*> ActorsCloseToPlayer;  // 60. actors close to the player. Name src: OR PDB
public:
    ReferenceProcessList HighReferenceProcessList; // 68. Name src: OR PDB
    BSSimpleList<MobileObject*>* pprevmoblist; // 74. Name src: OR PDB
    BSSimpleList<MobileObject*>* pmoblist; // 78. Name src: OR PDB
    LipSyncBackgroundManager LipBackgroundManager; // 7C. Name src: OR PDB
    bool bRunScheduals;                    // 98. Name src: OR PDB
    bool bRunDetection;                    // 99 AI detection on. Name src: OR PDB
    bool bShowDetectionStats;       // 9A. Name src: OR PDB
    UInt8 pad9B;                    // 9B. Name src: inferred
    Actor* pStatdetect;             // 9C. Name src: OR PDB
    bool bProcessHigh;                    // A0 high actors processed. Name src: OR PDB
    bool bProcessLow;                    // A1 low actors processed. Name src: OR PDB
    bool bProcessMHigh;                    // A2 middle high actors processed. Name src: OR PDB
    bool bProcessMLow;                    // A3 middle low actors processed. Name src: OR PDB
    bool bProcessSche;                    // A4. Name src: OR PDB
    bool bShowSubtitle;                     // A5. Name src: OR PDB
    bool bUpdatingLowList;          // A6. Name src: OR PDB
    UInt8 padA7;                    // A7. Name src: inferred
    SInt32 iNumberHighActors;       // A8. Name src: OR PDB
    float fRemoveExcessDeadTimer;   // AC. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00677280 XB1.2.1 0x8242D2F0 PC1.2 0x00676D40 PC1.1 0x00661BC0 PC1.0 0x00661E10 XB1.0 ?.
    void Revert();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067A290 XB1.2.1 0x82428B68 PC1.2 0x00679E30 PC1.1 0x006644A0 PC1.0 0x00664610 XB1.0 ?.
    BSSimpleList<TESObjectREFR*>* SendCrimetoHighList(Crime* apCrime);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067A8C0 XB1.2.1 0x8242BE60 PC1.2 0x0067A300 PC1.1 0x00664930 PC1.0 0x00664AA0 XB1.0 ?.
    void RemoveTempEffectsForCell(TESObjectCELL* apCell);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<class MobileObject*>* GetProjectilePostProcessList();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESObjectREFR*>* QActorsCloseToPlayer() { return &ActorsCloseToPlayer; }
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00673B70 XB1.2.1 0x82428AE8 PC1.2 0x00673630 PC1.1 0x0065E020 PC1.0 0x0065E270 XB1.0 ?.
    static int DistanceListCompareFn(TESObjectREFR* apCompare1, TESObjectREFR* apCompare2);
};

// GLOBAL PC1.2.1 0x00B3BD00 XB1.2.1 0x82AF34FC PC1.2 0x00B3BD00 PC1.1 0x00AFE438 PC1.0 0x00AE4C60 XB1.0 ?. Name src: inferred
extern ProcessLists g_processManager;


#include "Oblivion/AI/SpectatorPackage.h"

// ProcessLists member at 0xB0.
// GLOBAL PC1.2.1 0x00B3BDB0 XB1.2.1 0x82AF35AC PC1.2 0x00B3BDB0 PC1.1 0x00AFE59C PC1.0 0x00AE4DC4 XB1.0 ?. Name src: OR PDB
extern AllSpectatorEvents SpectatorEventsRunning;

extern SInt32 iAiStage;

#endif
