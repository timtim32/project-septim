// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/LowProcess.h).
#ifndef OBLIVION_LOWPROCESS_H
#define OBLIVION_LOWPROCESS_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/ModifierList.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "TESShared/ActorValue.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"


#include "Types.h"

// CLASS LP_LOCK_DATA. Name src: EXE
// Owner thread and recursion count of a locked low process. Member names src: OR PDB.
// Type location src: FNV PDB.
struct LP_LOCK_DATA
{
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    LP_LOCK_DATA() : iThreadID(0), iLockCount(0) {}
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    LP_LOCK_DATA(SInt32 aiThreadID) : iThreadID(aiThreadID), iLockCount(0) {}

    UInt32 iThreadID;               // 00. Name src: OR PDB
    UInt32 iLockCount;              // 04. Name src: OR PDB
};

// Enum src: OR PDB
// Type location src: inferred.
enum AQUIRE_TYPE
{
    AQUIRE_TYPE_NONE = -1,
    AQUIRE_TYPE_NOOWNED_GROUND = 0,
    AQUIRE_TYPE_NOOWNED_CONTAINER = 1,
    AQUIRE_TYPE_BUY_NPC = 2,
    AQUIRE_TYPE_STEALGROUND = 3,
    AQUIRE_TYPE_PICKPOCKET = 4,
    AQUIRE_TYPE_KILL = 5,
    AQUIRE_TYPE_COUNT = 6,
};

struct ObjectstoAquire;

class TESBoundObject;

// Entry of the queued reference lists at 3C, 44 and 48.
class ExtraDataList;
// Type location src: inferred.
// CLASS ObjectstoAquire. Name src: OR PDB
struct ObjectstoAquire
{
    // FUNCTION PC1.2.1 0x00628EB0 XB1.2.1 ? PC1.2 0x00628C70 PC1.1 0x00616CD0 PC1.0 0x00616E20 XB1.0 ?.
    ObjectstoAquire() throw();

    TESObjectREFR* pRef;    // 00. Name src: OR PDB
    TESBoundObject* pObject;  // 04. Name src: OR PDB
    SInt32 istealvalue;           // 08. Name src: OR PDB
    SInt32 ikillvalue;           // 0C. Name src: OR PDB
    SInt32 iamount;         // 10. Name src: OR PDB
    SInt32 iWantValue;           // 14. Name src: OR PDB
    ExtraDataList* pExtra;  // 18. Name src: OR PDB
    AQUIRE_TYPE eType;           // 1C. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS LowProcess. Name src: EXE
class LowProcess : public BaseProcess
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class Actor;
    friend class HighProcess;
public:
protected:
    // Virtuals LowProcess introduces (slots 142-15A), in vtable order.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00644390 XB1.2.1 0x823E7488 PC1.2 0x00643FB0 PC1.1 0x006331A0 PC1.0 0x006333F0 XB1.0 ?.
    virtual void ProcessEscort(Actor* apActor);   // 142
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ProcessSleep(Actor* apActor);   // 143
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ProcessEat(Actor* actor);   // 144
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00645710 XB1.2.1 0x823EB6D0 PC1.2 0x00645330 PC1.1 0x00631130 PC1.0 0x00631350 XB1.0 ?.
    virtual void ProcessCombat(Actor* apActor);   // 145
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006458A0 XB1.2.1 0x823EB978 PC1.2 0x006454C0 PC1.1 0x00634D40 PC1.0 0x00634F90 XB1.0 ?.
    virtual void ProcessAlarm(Actor* apActor);   // 146
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00645BC0 XB1.2.1 0x823EBE00 PC1.2 0x006457E0 PC1.1 0x00631420 PC1.0 0x00631640 XB1.0 ?.
    virtual bool ProcessActivate(Actor* apActor, bool abInterateindex);   // 147
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006436C0 XB1.2.1 0x823E7C30 PC1.2 0x006432D0 PC1.1 0x00637330 PC1.0 0x006375A0 XB1.0 ?.
    virtual void ProcessAccompany(Actor* apActor);   // 148
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006440B0 XB1.2.1 0x823E7000 PC1.2 0x00643CD0 PC1.1 0x00630260 PC1.0 0x00630480 XB1.0 ?.
    virtual void ProcessAquire(Actor* apActor);   // 149
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ProcessVampireFeed(Actor* actor);   // 14A
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00647A80 XB1.2.1 0x823EF168 PC1.2 0x006476A0 PC1.1 0x00632930 PC1.0 0x00632B70 XB1.0 ?.
    virtual void ProcessAmbushWait(Actor* apActor);   // 14B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00644050 XB1.2.1 0x823E6F68 PC1.2 0x00643C70 PC1.1 0x006301E0 PC1.0 0x00630420 XB1.0 ?.
    virtual bool ProcessUseItemAt(Actor* apActor);   // 14C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ProcessChooseSpell(Actor* apActor);   // 14D
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00644A70 XB1.2.1 0x823E7E50 PC1.2 0x00644690 PC1.1 0x00630660 PC1.0 0x00630880 XB1.0 ?.
    virtual void ProcessFleeNonCombat(Actor* apActor);   // 14E
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006437F0 XB1.2.1 0x823ED438 PC1.2 0x00643410 PC1.1 0x00630240 PC1.0 0x00631E60 XB1.0 ?.
    virtual void ProcessMovementBlockedWait(Actor* apActor);   // 14F
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006438B0 XB1.2.1 0x823F0B58 PC1.2 0x006434D0 PC1.1 0x00632AF0 PC1.0 0x00632D30 XB1.0 ?.
    virtual void ProcessSummonCreatureDefend(Actor* apActor);   // 150
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ProcessClearMountPosition(class Actor * apActor) // 151
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006437F0 XB1.2.1 ? PC1.2 F0x00643410 PC1.1 F0x00630240 PC1.0 F0x00631E60 XB1.0 ?.
    virtual void ProcessAim(Actor* actor);   // 152
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006437F0 XB1.2.1 ? PC1.2 F0x00643410 PC1.1 F0x00630240 PC1.0 F0x00631E60 XB1.0 ?.
    virtual void ProcessCast(Actor* actor);   // 153
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006437F0 XB1.2.1 ? PC1.2 F0x00643410 PC1.1 F0x00630240 PC1.0 F0x00631E60 XB1.0 ?.
    virtual void ProcessNotify(Actor* apActor);   // 154
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00644D30 XB1.2.1 0x823E8B60 PC1.2 0x00644950 PC1.1 0x006308E0 PC1.0 0x00630B00 XB1.0 ?.
    virtual bool CheckIfHasObject(Actor* apActor, SInt32 ainumb);   // 155
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00648ED0 XB1.2.1 0x823E64D8 PC1.2 0x00648AF0 PC1.1 0x00636C10 PC1.0 0x00636E80 XB1.0 ?.
    virtual void SetTargetForPackage(Actor* apActor);   // 156
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00649190 XB1.2.1 0x823E6950 PC1.2 0x00648DB0 PC1.1 0x00636EF0 PC1.0 0x00637160 XB1.0 ?.
    virtual void SetLocationForPackage(Actor* apActor);   // 157
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006437B0 XB1.2.1 0x823ED0E0 PC1.2 0x006433D0 PC1.1 0x00631AA0 PC1.0 0x00631CC0 XB1.0 ?.
    virtual bool MountTheHorse(Actor* apActor);   // 158
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0064ABD0 XB1.2.1 0x823ED150 PC1.2 0x0064A7F0 PC1.1 0x00635360 PC1.0 0x006355B0 XB1.0 ?.
    virtual bool DismountTheHorse(Actor* apActor);   // 159
    // Rates the owned objects the actor has noticed.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006439E0 XB1.2.1 0x823E5DC0 PC1.2 0x00643600 PC1.1 0x00632DD0 PC1.0 0x00633020 XB1.0 ?.
    virtual void EvaluateOrderAquireList(Actor* apActor);   // 15A

    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006436E0 XB1.2.1 0x823E9CE0 PC1.2 0x006432F0 PC1.1 0x00630990 PC1.0 0x00630BB0 XB1.0 ?.
    virtual void Update(MobileObject* apRef, float afTimeDelta);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006497F0 XB1.2.1 0x823E8C38 PC1.2 0x00649410 PC1.1 0x00633B30 PC1.0 0x00633D80 XB1.0 ?.
    virtual void Update(MobileObject* apRef);
    // Runs the packages the actor missed while unloaded.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0064A380 XB1.2.1 0x823E9D88 PC1.2 0x00649FA0 PC1.1 0x00634600 PC1.0 0x00634850 XB1.0 ?.
    virtual void UpdateMissedPackages(MobileObject* apRef, bool abActionflag);
protected:
    // Processes the actor's followers.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006489E0 XB1.2.1 0x823F07B8 PC1.2 0x00648600 PC1.1 0x006368A0 PC1.0 0x00636AF0 XB1.0 ?.
    virtual void UpdateFollowers(Actor* apActor, float afDelta);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00643810 XB1.2.1 0x823EEE70 PC1.2 0x00643430 PC1.1 0x006328B0 PC1.0 0x00632AF0 XB1.0 ?.
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, MobileObject* pmob);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00648120 XB1.2.1 0x823EFB18 PC1.2 0x00647D40 PC1.1 0x00632A50 PC1.0 0x00632C90 XB1.0 ?.
    virtual void AddToProcedureIndexRunning(Actor* apActor, SInt32 ainumb);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00649340 XB1.2.1 0x823E8280 PC1.2 0x00648F60 PC1.1 0x006336D0 PC1.0 0x00633920 XB1.0 ?.
    virtual bool CheckforNewPackage(Actor* apActor, bool abFlag);
    // Picks the next package to run.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00648E40 XB1.2.1 0x823E5C58 PC1.2 0x00648A60 PC1.1 0x00632D40 PC1.0 0x00632F90 XB1.0 ?.
    void SetCurrentPackage(Actor* apActor);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00643640 XB1.2.1 0x823E5B68 PC1.2 0x00643250 PC1.1 0x0062FF60 PC1.0 0x006301A0 XB1.0 ?.
    virtual void ComputeLastTimeProcessed();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00644B10 XB1.2.1 0x823E7F38 PC1.2 0x00644730 PC1.1 0x006306F0 PC1.0 0x00630910 XB1.0 ?.
    virtual void ProcessFollow(Actor* apActor, bool abflag, SInt32 emovemode, bool abpursuit);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00646200 XB1.2.1 0x823EC7C0 PC1.2 0x00645E20 PC1.1 0x00631860 PC1.0 0x00631A80 XB1.0 ?.
    virtual void ProcessPursue(Actor* apActor, bool abNewpackage, bool abInterateIndex, SInt32 emovemode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00644910 XB1.2.1 0x823E7C50 PC1.2 0x00644530 PC1.1 0x00630520 PC1.0 0x00630740 XB1.0 ?.
    virtual void ProcessFlee(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00643E30 XB1.2.1 0x823E6C10 PC1.2 0x00643A50 PC1.1 0x0062FFE0 PC1.0 0x00630220 XB1.0 ?.
    virtual void CreateFollowforEscort(Actor* apActor, TESPackage* apEscort, bool abCheck);
public:
    // Copies the state of another process.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00643520 XB1.2.1 0x823E59A0 PC1.2 0x00643130 PC1.1 0x0062FE40 PC1.0 0x00630080 XB1.0 ?.
    void LowCopy(LowProcess* apProcess);
    // Collects the package location objects near the actor.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00646A80 XB1.2.1 0x823EDB10 PC1.2 0x006466A0 PC1.1 0x00635860 PC1.0 0x00635AB0 XB1.0 ?.
    static bool EvaluateGenericLocation(TESObjectREFR* apRef, intptr_t aiFilterData);
    // Collects the package target objects near the actor.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00646600 XB1.2.1 0x823ED450 PC1.2 0x00646220 PC1.1 0x006353E0 PC1.0 0x00635630 XB1.0 ?.
    static bool EvaluateReferenceforAquire(TESObjectREFR* apRef, intptr_t aiFilterData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00646490 XB1.2.1 0x823ED230 PC1.2 0x006460B0 PC1.1 0x00631AE0 PC1.0 0x00631D00 XB1.0 ?.
    virtual bool SetupPathFinding(Actor* apActor, NiPoint3 aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00646020 XB1.2.1 0x823EC528 PC1.2 0x00645C40 PC1.1 0x00634EC0 PC1.0 0x00635110 XB1.0 ?.
    virtual bool EnterCombat(Actor* apActor, Actor* apTarget, bool absendalarm, bool abfleeing, bool abForceFlee, bool abIsAggressor, char acTeam, bool bforcecombat, bool bIgnoreDefensivepackage, bool abCastSpell);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00645500 XB1.2.1 0x823EB3D0 PC1.2 0x00645120 PC1.1 0x00634B50 PC1.0 0x00634DA0 XB1.0 ?.
    virtual void ClearObjectFromAquireList(TESObjectREFR* ref);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006481B0 XB1.2.1 0x823EFBE0 PC1.2 0x00647DD0 PC1.1 0x006360D0 PC1.0 0x00636320 XB1.0 ?.
    virtual float GetPotentialThreatDamage(Actor* apActor, Actor* apTarget);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006455F0 XB1.2.1 0x823EB520 PC1.2 0x00645210 PC1.1 0x00634C40 PC1.0 0x00634E90 XB1.0 ?.
    virtual void ClearObjectFromAquireList(UInt32 formID);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00647060 XB1.2.1 0x823EE548 PC1.2 0x00646C80 PC1.1 0x00632090 PC1.0 0x006322D0 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 aiFlags, MobileObject* pmob);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006471A0 XB1.2.1 0x823EE6B0 PC1.2 0x00646DC0 PC1.1 0x006321A0 PC1.0 0x006323E0 XB1.0 ?.
    virtual void SaveGame(UInt32 aiFlags, MobileObject* pmob);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00647450 XB1.2.1 0x823EE970 PC1.2 0x00647070 PC1.1 0x00632460 PC1.0 0x006326A0 XB1.0 ?.
    virtual void LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags, MobileObject* pmob);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006479C0 XB1.2.1 0x823EF058 PC1.2 0x006475E0 PC1.1 0x00635AE0 PC1.0 0x00635D30 XB1.0 ?.
    virtual void ClearCurrentDataforProcess(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006456F0 XB1.2.1 0x823EB690 PC1.2 0x00645310 PC1.1 0x00631110 PC1.0 0x00631330 XB1.0 ?.
    virtual bool IsWandering();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00643340 XB1.2.1 0x823E56C8 PC1.2 0x00642F50 PC1.1 0x0062FC80 PC1.0 0x0062FEC0 XB1.0 ?.
    virtual SInt32 GetActorValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006433E0 XB1.2.1 0x823E57F8 PC1.2 0x00642FF0 PC1.1 0x0062FD20 PC1.0 0x0062FF60 XB1.0 ?.
    virtual float GetActorFloatValue(TESActorBase* apActorBase, ActorValue::Index aiWhich, Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006434C0 XB1.2.1 0x823E5928 PC1.2 0x006430D0 PC1.1 0x0062FDE0 PC1.0 0x00630020 XB1.0 ?.
    virtual void GameModActorValue(TESActorBase* apActorBase, ActorValue::Index avCode, SInt32 amount);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00646C30 XB1.2.1 0x823EDDA8 PC1.2 0x00646850 PC1.1 0x00631C40 PC1.0 0x00631E80 XB1.0 ?.
    virtual NiPoint3 GetCurrentDestinationCoordinate(Actor* apActor, bool abInterrupt);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00646E60 XB1.2.1 0x823EE120 PC1.2 0x00646A80 PC1.1 0x00631E90 PC1.0 0x006320D0 XB1.0 ?.
    virtual TESObjectCELL* GetCurrentDestinationCell(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00646F00 XB1.2.1 0x823EE2A8 PC1.2 0x00646B20 PC1.1 0x00631F30 PC1.0 0x00632170 XB1.0 ?.
    virtual TESWorldSpace* GetCurrentDestinationWorldSpace(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00646FA0 XB1.2.1 0x823EE418 PC1.2 0x00646BC0 PC1.1 0x00631FD0 PC1.0 0x00632210 XB1.0 ?.
    virtual float GetCurrentDestinationRadius(Actor* apActor);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006434A0 XB1.2.1 0x823E5910 PC1.2 0x006430B0 PC1.1 0x0062FDC0 PC1.0 0x00630000 XB1.0 ?.
    virtual void SetActorValue(TESActorBase* base, ActorValue::Index avCode, float value);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00643480 XB1.2.1 0x823E58F0 PC1.2 0x00643090 PC1.1 0x0062FDA0 PC1.0 0x0062FFE0 XB1.0 ?.
    virtual void SetActorValue(TESActorBase* base, ActorValue::Index avCode, SInt32 value);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629240 XB1.2.1 0x823E4BA0 PC1.2 0x00629020 PC1.1 F0x0068B5B0 PC1.0 F0x0061BB00 XB1.0 ?.
    virtual void SetLastTimeProcessed(float afTime);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629250 XB1.2.1 0x823E4B98 PC1.2 0x00629030 PC1.1 0x0061B8A0 PC1.0 0x0061BB10 XB1.0 ?.
    virtual float GetLastTimeProcessed();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006292A0 XB1.2.1 0x823E4B30 PC1.2 0x00629060 PC1.1 0x0061B900 PC1.0 0x0061BB70 XB1.0 ?.
    virtual void SetEssentialDownTimer(float afvalue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006292E0 XB1.2.1 0x823E4AD8 PC1.2 0x006290C0 PC1.1 0x0061B950 PC1.0 0x0061BBE0 XB1.0 ?.
    virtual bool GetLockedLocation();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006292F0 XB1.2.1 0x823E4AD0 PC1.2 0x006290D0 PC1.1 0x0061B960 PC1.0 0x0061BBF0 XB1.0 ?.
    virtual void SetLockedLocation(bool bflag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629270 XB1.2.1 0x823E4AC8 PC1.2 0x00629040 PC1.1 0x0061B8D0 PC1.0 0x0061BB50 XB1.0 ?.
    virtual bool GetIsAggressor();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629280 XB1.2.1 0x823E4AC0 PC1.2 0x00629050 PC1.1 0x0061B8E0 PC1.0 0x0061BB60 XB1.0 ?.
    virtual void SetIsAggressor(bool abFlag);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629220 XB1.2.1 0x823E4AB8 PC1.2 0x00628FE0 PC1.1 F0x0066A930 PC1.0 F0x0066ACB0 XB1.0 ?.
    virtual void SetItemBeingUsed(TESBoundObject* apobject);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006292B0 XB1.2.1 0x823E4A98 PC1.2 0x00629070 PC1.1 0x006E5C00 PC1.0 0x0061BB80 XB1.0 ?.
    virtual void SetCombatDelayFadeTimer(float afvalue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00629300 XB1.2.1 0x823E49A8 PC1.2 0x006290E0 PC1.1 0x0061B970 PC1.0 0x0061BC00 XB1.0 ?.
    virtual bool GetAlert();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629310 XB1.2.1 0x823E49A0 PC1.2 0x006290F0 PC1.1 0x0061B980 PC1.0 0x0061BC10 XB1.0 ?.
    virtual void SetAlert(bool abFlag);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051AAD0 XB1.2.1 0x823E4968 PC1.2 0x00629000 PC1.1 0x0061B880 PC1.0 0x0061BAE0 XB1.0 ?.
    virtual bool IsAFollower();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629230 XB1.2.1 0x823E4960 PC1.2 0x00629010 PC1.1 0x0061B890 PC1.0 0x0061BAF0 XB1.0 ?.
    virtual void SetFollower(bool abFlag);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006292D0 XB1.2.1 0x823E47E8 PC1.2 0x006290A0 PC1.1 0x0061B930 PC1.0 0x0061BBB0 XB1.0 ?.
    virtual void SetTargetActivated(bool abFlag);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006434F0 XB1.2.1 0x823E5978 PC1.2 0x00643100 PC1.1 0x0062FE10 PC1.0 0x00630050 XB1.0 ?.
    virtual void GameModActorValue(TESActorBase* actorBase, ActorValue::Index avCode, float amount);
    // FUNCTION PC1.2.1 0x006438F0 XB1.2.1 0x823E5398 PC1.2 0x00643510 PC1.1 0x00632B30 PC1.0 0x00632D70 XB1.0 ?.
    LowProcess();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006485B0 XB1.2.1 0x823F01E0 PC1.2 0x006481D0 PC1.1 0x006364A0 PC1.0 0x006366F0 XB1.0 ?.
    virtual void PerformOneRoundofCombat(Actor* apAttacker, SInt32 iaRounds);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006442B0 XB1.2.1 0x823E7350 PC1.2 0x00643ED0 PC1.1 0x00630440 PC1.0 0x00630660 XB1.0 ?.
    virtual void ProcessRemoveWorn(Actor* apActor, bool abInterateIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00643780 XB1.2.1 0x823EA6E0 PC1.2 0x006433A0 PC1.1 0x00630AA0 PC1.0 0x00630CC0 XB1.0 ?.
    virtual PathHigh* GetPathSystemHigh();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00644E50 XB1.2.1 0x823EA750 PC1.2 0x00644A70 PC1.1 0x00630AC0 PC1.0 0x00630CE0 XB1.0 ?.
    virtual bool MoveActorTowardsGoal(Actor* apActor, const NiPoint3& aDestPt, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld, float afDestRadius);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004EF1E0 XB1.2.1 0x825DCD30 PC1.2 0x00643390 PC1.1 0x00630A90 PC1.0 0x00630CB0 XB1.0 ?.
    virtual PathLow* GetPathSystem();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00643690 XB1.2.1 0x823E5C28 PC1.2 0x006432A0 PC1.1 0x0062FFB0 PC1.0 0x006301F0 XB1.0 ?.
    virtual SInt32 GetProcessedDay();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006436A0 XB1.2.1 0x823E5C38 PC1.2 0x006432B0 PC1.1 0x0062FFC0 PC1.0 0x00630200 XB1.0 ?.
    virtual SInt32 GetProcessedMonth();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006436B0 XB1.2.1 0x823E5C48 PC1.2 0x006432C0 PC1.1 0x0062FFD0 PC1.0 0x00630210 XB1.0 ?.
    virtual SInt32 GetProcessedYear();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629260 XB1.2.1 0x825DCA88 PC1.2 0x004B20D0 PC1.1 0x006E5BC0 PC1.0 0x0061BB30 XB1.0 ?.
    virtual void SetLastDateProcessed(UInt32 aiDate);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006439C0 XB1.2.1 0x823E5B48 PC1.2 0x006435E0 PC1.1 0x0062FF40 PC1.0 0x00630180 XB1.0 ?.
    virtual void ModEssentialDownTimer();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00643890 XB1.2.1 0x823F0B38 PC1.2 0x006434B0 PC1.1 0x00632AD0 PC1.0 0x00632D10 XB1.0 ?.
    virtual void SetTarget(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00629320 XB1.2.1 0x823E46E0 PC1.2 0x00629110 PC1.1 0x0061B9A0 PC1.0 0x0061BC20 XB1.0 ?.
    virtual void SetDeathTime(float afDeathTime);
    // FUNCTION PC1.2.1 0x00648CB0 XB1.2.1 0x823E54D8 PC1.2 0x006488D0 PC1.1 0x00632BF0 PC1.0 0x00632E40 XB1.0 ?.
    virtual ~LowProcess();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00643740 XB1.2.1 0x823EA670 PC1.2 0x00643350 PC1.1 0x00630A50 PC1.0 0x00630C70 XB1.0 ?.
    virtual void ClearPathSystem(Actor* apActor);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006478E0 XB1.2.1 0x823EEF00 PC1.2 0x00647500 PC1.1 0x00635A10 PC1.0 0x00635C60 XB1.0 ?.
    virtual void Revert(UInt32 aiFlags, MobileObject* pmob);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00644DE0 XB1.2.1 0x823EA5D8 PC1.2 0x00644A00 PC1.1 0x006309F0 PC1.0 0x00630C10 XB1.0 ?.
    virtual void CreatePathSystem();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0064A8B0 XB1.2.1 0x823ECB10 PC1.2 0x0064A4D0 PC1.1 0x00635090 PC1.0 0x006352E0 XB1.0 ?.
    virtual bool ShouldActorRideHorse(Actor* apActor, bool bIngoreDistance);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00645280 XB1.2.1 0x823EAEE8 PC1.2 0x00644EA0 PC1.1 0x00630EA0 PC1.0 0x006310C0 XB1.0 ?.
    virtual bool MoveActorTowardsGoalTimeDelta(Actor* apActor, const NiPoint3& aDestPt, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld, float afTimeDelta, float afDestRadius);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00647BD0 XB1.2.1 0x823EF340 PC1.2 0x006477F0 PC1.1 0x00635B90 PC1.0 0x00635DE0 XB1.0 ?.
    void BuildMulitTargetObjectList(Actor* apActor, TESObjectREFR* pref, PACKAGE_OBJECT_TYPE eType);

    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00644CE0 XB1.2.1 0x823E8208 PC1.2 0x00644900 PC1.1 0x00630890 PC1.0 0x00630AB0 XB1.0 ?.
    void ResetTarget();

private:
    float fHourLastProcessed;                        // 14. Name src: OR PDB
    UInt32 iDateLastProcessed;                       // 18. Name src: OR PDB
    bool bActivatedPackTarget;                        // 1C. Name src: OR PDB
    bool bCompleteAction;                        // 1D. Name src: OR PDB
    bool bCombatAggresson;                        // 1E. Name src: OR PDB
protected:
    bool bAlert;                        // 1F. Name src: OR PDB
    bool bFollower;                        // 20. Name src: OR PDB
public:
    UInt8 pad21[0x3];                   // 21. Name src: inferred
protected:
    TESBoundObject* pItemBeingUsed;     // 24. Name src: OR PDB
    float fFadeDelayTimer;                        // 28. Name src: OR PDB
    TESObjectREFR* pTarget;             // 2C. Name src: OR PDB
    TESObjectREFR* pGenericLocation;                       // 30. Name src: OR PDB
    PathLow* pPathSystem;               // 34. Name src: OR PDB
public:
    SInt32 iNumberItemsActivate;                       // 38. Name src: OR PDB
    BSSimpleList<ObjectstoAquire*> ObjectList;          // 3C. Name src: OR PDB
    ObjectstoAquire* pAquireObject;     // 44. Name src: OR PDB
    ObjectstoAquire* pSavedAquireObject; // 48. Name src: OR PDB
    BSSimpleList<TESObjectREFR*> GenericLocationsList;          // 4C. Name src: OR PDB
    BSSimpleList<ObjectstoAquire*> TempObjectList;          // 54. Name src: OR PDB
    BSSimpleList<TESObjectREFR*> TempLocList;          // 5C. Name src: OR PDB
    TESBoundObject* pObjecttoAquire;                       // 64. Name src: OR PDB
    TESBoundObject* pObjectForLocation;                       // 68. Name src: OR PDB
    PACKAGE_OBJECT_TYPE eFormType;                       // 6C. Name src: OR PDB
protected:
    ModifierList pGameModifiers;        // 70. Name src: OR PDB
    bool bLockedLocation;              // 84. Name src: OR PDB
public:
    UInt8 pad85[0x3];                   // 85. Name src: inferred
protected:
    float fEssentialDownTimer;          // 88. Name src: OR PDB
    float fDeathTime;                   // 8C. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0073FD50 XB1.2.1 ? PC1.2 F0x004A5520 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
    virtual PROCESS_TYPE GetProcessLevel() { return PROCESS_TYPE_LOW; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00438DB0 XB1.2.1 ? PC1.2 F0x004BCE80 PC1.1 F0x0061B8B0 PC1.0 F0x0061BB20 XB1.0 ?.
    virtual UInt32 GetLastDateProcessed() { return iDateLastProcessed; }
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x007790C0 XB1.2.1 ? PC1.2 F0x00628FF0 PC1.1 F0x006DDD40 PC1.0 F0x0061BAC0 XB1.0 ?.
    virtual void SetCurrentActionComplete(bool abValue) { bCompleteAction = (UInt8)abValue; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0076C780 XB1.2.1 ? PC1.2 F0x008AD3C0 PC1.1 F0x0061B870 PC1.0 F0x0061BAD0 XB1.0 ?.
    virtual bool GetCurrentActionComplete() { return bCompleteAction; }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00780E50 XB1.2.1 ? PC1.2 F0x00810450 PC1.1 F0x0061B8C0 PC1.0 F0x0061BB40 XB1.0 ?.
    virtual TESObjectREFR* GetTarget() { return pTarget; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00780F70 XB1.2.1 ? PC1.2 F0x0093BAE0 PC1.1 F0x0061B910 PC1.0 F0x00948F80 XB1.0 ?.
    virtual SInt32 GetNumberOfItemsActivated() { return iNumberItemsActivate; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006292C0 XB1.2.1 ? PC1.2 F0x00629090 PC1.1 F0x00676270 PC1.0 F0x00676590 XB1.0 ?.
    virtual void SetNumberOfItemsActivated(SInt32 aiNumber) { iNumberItemsActivate = aiNumber; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0065ABB0 XB1.2.1 ? PC1.2 F0x00629080 PC1.1 F0x00646100 PC1.0 F0x0061BB90 XB1.0 ?.
    virtual float GetCombatDelayFadeTimer() { return fFadeDelayTimer; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00780DE0 XB1.2.1 ? PC1.2 F0x008F64A0 PC1.1 F0x0061B940 PC1.0 F0x0061BBC0 XB1.0 ?.
    virtual TESObjectREFR* GetGenericLocation() { return (TESObjectREFR*)pGenericLocation; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00780DF0 XB1.2.1 ? PC1.2 F0x006290B0 PC1.1 F0x006E5C70 PC1.0 F0x0061BBD0 XB1.0 ?.
    virtual void SetGenericLocation(TESObjectREFR* apLoc) { pGenericLocation = apLoc; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A9890 XB1.2.1 ? PC1.2 F0x00629100 PC1.1 F0x0061B990 PC1.0 F0x004A2290 XB1.0 ?.
    virtual float GetDeathTime() { return fDeathTime; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00629290 XB1.2.1 ? PC1.2 F0x008BA720 PC1.1 F0x0061B8F0 PC1.0 F0x006DFDA0 XB1.0 ?.
    virtual float GetEssentialDownTimer() { return fEssentialDownTimer; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007790B0 XB1.2.1 ? PC1.2 F0x007BDA20 PC1.1 F0x0061B920 PC1.0 F0x0061BBA0 XB1.0 ?.
    virtual bool IsTargetActivated() { return bActivatedPackTarget; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00645A30 XB1.2.1 0x823EBBD0 PC1.2 0x00645650 PC1.1 0x006312A0 PC1.0 0x006314C0 XB1.0 ?.
    static bool LockDoorsatLocation(TESObjectREFR* apRef, intptr_t aiFilterData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00645AF0 XB1.2.1 0x823EBCF8 PC1.2 0x00645710 PC1.1 0x00631360 PC1.0 0x00631580 XB1.0 ?.
    static bool UnLockDoorsatLocation(TESObjectREFR* apRef, intptr_t aiFilterData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00646400 XB1.2.1 0x823ECFE0 PC1.2 0x00646020 PC1.1 0x00631A20 PC1.0 0x00631C40 XB1.0 ?.
    static bool EvaluateReferenceforHorse(TESObjectREFR* apRef, intptr_t aiFilterData);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESBoundObject* GetItemBeingUsed() { return pItemBeingUsed; }
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051AAD0 XB1.2.1 0x823E4968 PC1.2 0x00629000 PC1.1 0x0061B880 PC1.0 0x0061BAE0 XB1.0 ?.
inline bool LowProcess::IsAFollower()
{
    return bFollower;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00629230 XB1.2.1 0x823E4960 PC1.2 0x00629010 PC1.1 0x0061B890 PC1.0 0x0061BAF0 XB1.0 ?.
inline void LowProcess::SetFollower(bool abflag)
{
    bFollower = abflag;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006292A0 XB1.2.1 0x823E4B30 PC1.2 0x00629060 PC1.1 0x0061B900 PC1.0 0x0061BB70 XB1.0 ?.
inline void LowProcess::SetEssentialDownTimer(float afvalue)
{
    fEssentialDownTimer = afvalue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006292B0 XB1.2.1 0x823E4A98 PC1.2 0x00629070 PC1.1 0x006E5C00 PC1.0 0x0061BB80 XB1.0 ?.
inline void LowProcess::SetCombatDelayFadeTimer(float afvalue)
{
    fFadeDelayTimer = afvalue;
}

#endif
