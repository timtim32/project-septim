// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/CombatController.h).
#ifndef OBLIVION_COMBATCONTROLLER_H
#define OBLIVION_COMBATCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Package.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "TESShared/TESAnimGroup.h"

// One actor a combat controller fights. Only the first field is known.
// CLASS CombatTarget. Name src: OR PDB
class TESObjectWEAP;
// Type location src: inferred.
struct CombatTarget
{
    friend class CombatController;
    // Sets the target priority (a dword setter shared with other types).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D020 XB1.2.1 ? PC1.2 0x006125C0 PC1.1 F0x006E0950 PC1.0 F0x00668B20 XB1.0 ?.
    void SetPriority(SInt32 aiPriority);
    Actor* pTargetActor;                   // 00. Name src: OR PDB
private:
    SInt32 iPriority;                   // 04. Name src: OR PDB
public:
    bool bHighPriority;               // 08. Name src: OR PDB
    UInt8 pad09[3];  // Name src: inferred
    float fDamageDone;                // 0C. Name src: OR PDB
    float fDamagetaken;               // 10. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetPriority() { return iPriority; }
};

class ItemChange;
class TESIdleForm;
class MagicItem;
class MagicTarget;

// Inventory item tracked by a combat controller.
// Type location src: OR PDB.
// CLASS CombatMagicItem. Name src: OR PDB
struct CombatMagicItem
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CombatMagicItem() : pMagicItem(0), pEnchantedItem(0) {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CombatMagicItem(MagicItem* apItem, ItemChange* apData) : pMagicItem(apItem), pEnchantedItem(apData) {}
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006128B0 XB1.2.1 0x823BC078 PC1.2 0x00612560 PC1.1 0x006032D0 PC1.0 0x00603370 XB1.0 ?.
    void SaveGame();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00614DB0 XB1.2.1 0x823BC110 PC1.2 0x00614A70 PC1.1 0x00603330 PC1.0 0x006033D0 XB1.0 ?.
    void LoadGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x823BC1D0 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void InitLoadGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetSaveSize();

    MagicItem* pMagicItem;                // 00. Name src: OR PDB
    ItemChange* pEnchantedItem;       // 04. Name src: OR PDB
};

// Combat is enabled.
// GLOBAL PC1.2.1 0x00B372F0 XB1.2.1 0x82A722BC PC1.2 0x00B372F0 PC1.1 0x00AF61C0 PC1.0 0x00ADD348 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAICombatMinDetection;
// Table searched by CombatController::SetProcedure.
// GLOBAL PC1.2.1 0x00B15198 XB1.2.1 ? PC1.2 0x00B15198 PC1.1 0x00AD58D0 PC1.0 0x00AC02E0 XB1.0 ?. Name src: OR PDB
extern PROCEDURE CombatInterrupt[2];
// Returns an entry of a static table.
// Animation group is an attack.

class TESGameSoundHandle;

// Sounds playing for a combat actor, keyed by sound form ID.
typedef NiTPointerMap<UInt32, TESGameSoundHandle*> CombatSoundMap;

class ActiveEffect;

class Actor;

class MagicItem;

class TESForm;

// Start time, duration and minimum time of a combat controller timer.
// Type location src: inferred.
// CLASS CombatTimer. Name src: OR PDB
struct CombatTimer
{
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CombatTimer() { Reset(0.0f, 0.0f, -1.0f); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Reset(float afStartTime, float afTargetTime, float afMinimumTime);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Copy(CombatTimer* apOther);
    // Whether the timer ran past its target time, also reporting when it ran past the minimum time.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612790 XB1.2.1 0x823BB0C8 PC1.2 0x00612440 PC1.1 0x00602BB0 PC1.0 0x00602C50 XB1.0 ?.
    bool Check(float afTime, bool* apbPastMinimum);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float ElapsedTime(float afTime);

    float fStartTime;               // 00 Name src: OR PDB. Name src: OR PDB
    float fTargetTime;              // 04 Name src: OR PDB. Name src: OR PDB
    float fMinimumTime;             // 08 Name src: OR PDB. Name src: OR PDB
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetTargetTime() const { return fTargetTime; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetStartTime() const { return fStartTime; }
};

// Which ways a combatant may move, and the anim/location state the checks use.
// Type location src: inferred.
// CLASS CombatMovementRestrictions. Name src: FNV PDB
struct CombatMovementRestrictions
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool CanMove(UInt16 asMoves) { return !(sRestrictedMoves & asMoves); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612910 XB1.2.1 ? PC1.2 0x006125D0 PC1.1 0x00601CC0 PC1.0 0x00601D60 XB1.0 ?.
    void SetCanMove(UInt16 asMoveMode, bool abValue);

    bool bInitialized;                  // 00. Name src: OR PDB
    bool bReset;                        // 01. Name src: OR PDB
    UInt16 sRestrictedMoves;            // 02. Name src: OR PDB
    bool bHasMoveLeftAnim;              // 04. Name src: OR PDB
    bool bHasMoveRightAnim;             // 05. Name src: OR PDB
    bool bHasMoveForwardAnim;           // 06. Name src: OR PDB
    bool bHasMoveBackwardAnim;          // 07. Name src: OR PDB
    NiPoint3 Location;                  // 08. Name src: OR PDB
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetRestrictedMoves() const { return sRestrictedMoves; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetLocation() const { return Location; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetReset() const { return bReset; }
};

// Controls an actor in combat.
// Type location src: OR PDB.
// CLASS CombatController. Name src: EXE
class CombatController : public TESPackage
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend void SpeakCombatTopic(TESGameSoundHandle** appHandle, Actor* apActor, Actor* apTarget, UInt32 aiDialogueTopic, bool abInterrupt);
    friend class Actor;
    friend class HighProcess;
    friend class Script;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061EB80 XB1.2.1 ? PC1.2 0x0061E900 PC1.1 0x0060B830 PC1.0 0x0060B9C0 XB1.0 ?.
    static void DisplayDebugText(TESObjectREFR* apRef, SInt32 aiLineHeight, SInt32* apYLeft, SInt32* apYRight);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00616840 XB1.2.1 ? PC1.2 0x006165C0 PC1.1 0x00604200 PC1.0 0x006042D0 XB1.0 ?.
    static void DisplayMagicDebugText(CombatMagicItem* apItem, char* apLabel, bool abLeft, SInt32 aiLineHeight, SInt32* apY);
public:


    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetPCTargetCount(SInt32 a) { iPCTargetCount = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetShowVerboseMessages(bool a) { bShowVerboseMessages = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SInt32 GetPCTargetCount() { return iPCTargetCount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SInt32 GetCombatantCount() { return iCombatantCount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetShowVerboseMessages() { return bShowVerboseMessages; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006199F0 XB1.2.1 0x823B3BE0 PC1.2 0x00619770 PC1.1 0x006060A0 PC1.0 0x00606230 XB1.0 ?.
    static NiPoint3 GetAngleToProjectedTarget(Actor* apActor, TESObjectREFR* apTarget, float afSpeed, float afGravity, ACTOR_SEGMENT_INVIEW auiArg);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00619B10 XB1.2.1 0x823B3D48 PC1.2 0x00619890 PC1.1 0x006061E0 PC1.0 0x00606370 XB1.0 ?.
    static NiPoint3 GetAngleToProjectedTarget(TESObjectREFR* apRef, TESObjectREFR* apTarget, float afSpeed, float afGravity, ACTOR_SEGMENT_INVIEW auiArg);
private:
    // GLOBAL PC1.2.1 0x00B14B74 XB1.2.1 ? PC1.2 0x00B14B74 PC1.1 0x00AD54AC PC1.0 0x00ABFEBC XB1.0 ?. Name src: OR PDB
    static bool bProcessCombat;
    // GLOBAL PC1.2.1 0x00B3B910 XB1.2.1 ? PC1.2 0x00B3B910 PC1.1 0x00AFD824 PC1.0 0x00AE4150 XB1.0 ?. Name src: OR PDB
    static SInt32 iStaggerPeriodicUpdateCounter;
public:
    // Highest disposition of an actor towards the combat targets, and that target.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006144D0 XB1.2.1 0x823BB128 PC1.2 0x00614190 PC1.1 0x00605140 PC1.0 0x00605210 XB1.0 ?.
    SInt32 GetHighestDispositionToTargets(Actor* apActor, Actor*& ptargetactor);
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061D4B0 XB1.2.1 0x823B0660 PC1.2 0x0061D230 PC1.1 0x0060E1F0 PC1.0 0x0060E380 XB1.0 ?.
    void StartTakeCover(Actor* apPursuer, float afDuration, bool abForce);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0061D5B0 XB1.2.1 ? PC1.2 0x0061D330 PC1.1 0x0060E2F0 PC1.0 0x0060E480 XB1.0 ?.
    void ForceTakeCover(Actor* apTarget, float afDuration);
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum Strategy
    {
        HANDTOHAND = 0,
        MELEE_WEAPON = 1,
        RANGED_WEAPON = 2,
        MELEE_MAGIC = 3,
        RANGED_MAGIC = 4,
        YIELD = 5,
        POST_YIELD = 6,
        FLEE = 7,
        BUFF = 8,
        RESTORE = 9,
        SWITCH = 10,
        CALMED = 11,
        SWIM_FLEE = 12,
        NONE = 13,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum Maneuver
    {
        ENGAGE = 0,
        IDLE = 1,
        DODGE = 2,
        CLOSE = 3,
        ADVANCE = 4,
        WITHDRAW = 5,
        TAKE_COVER = 6,
        ACQUIRE = 7,
        RUN_AWAY = 8,
        DISMOUNT = 9,
        RANGED_ALERT = 10,
        ON_STATION = 11,
        REPOSITION = 12,
        DISARMED = 13,
        STANDOFF = 14,
        MELEE_ALERT = 15,
        STANDOFF_BACKUP = 16,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum CombatState
    {
        ATTACK = 0,
        BLOCK = 1,
        HOLD = 2,
        DONE = 3,
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Actor* GetAttacker() { return pAttacker; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Maneuver GetManeuverState() { return eManeuverState; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Strategy GetStrategy() { return (Strategy)eCurrentStrategy; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CombatState GetCombatState() { return (CombatState)eCombatState; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCombatState(CombatState aeState);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsMagicStrategy(Strategy aeStrategy);
private:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00613810 XB1.2.1 0x823B6FB8 PC1.2 0x006134D0 PC1.1 0x00604330 PC1.0 0x00604400 XB1.0 ?.
    CombatMagicItem* ChooseRestorativeSpell(MagicSystem::EffectID auiActorValue);
public:
    // Yields the combat of the actor.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061DA10 XB1.2.1 0x823B1BB8 PC1.2 0x0061D790 PC1.1 0x0060E6F0 PC1.0 0x0060E880 XB1.0 ?.
    void ForceYield();
    // Makes the actor flee from (or, with abKeepTargets, yield to) an actor.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006210D0 XB1.2.1 0x823B1D08 PC1.2 0x00620E50 PC1.1 0x00610670 PC1.0 0x00610800 XB1.0 ?.
    void ForceFlee(Actor* apFleeFrom, bool abSwimFlee);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00619FA0 XB1.2.1 0x823B68B8 PC1.2 0x00619D20 PC1.1 0x0060B740 PC1.0 0x0060B8D0 XB1.0 ?.
    void PlayMagicSound(UInt32 soundID, bool arg);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006171F0 XB1.2.1 0x823B8828 PC1.2 0x00616F70 PC1.1 0x006047E0 PC1.0 0x006048B0 XB1.0 ?.
    void CheckDiseaseTransfer(Actor* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006135F0 XB1.2.1 0x823B5808 PC1.2 0x006132B0 PC1.1 0x00604060 PC1.0 0x00604130 XB1.0 ?.
    Actor* GetTarget();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006127E0 XB1.2.1 ? PC1.2 0x00612490 PC1.1 0x00602C00 PC1.0 0x00602CA0 XB1.0 ?.
    void SetMoveAwayPosition(NiPoint3 aPos);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00618120 XB1.2.1 0x823BBA68 PC1.2 0x00617EA0 PC1.1 0x00608F70 PC1.0 0x00609100 XB1.0 ?.
    void ProjectileHitObstruction(const NiPoint3& aContactPoint, bool abActor);
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00615980 XB1.2.1 0x823B3150 PC1.2 0x00615700 PC1.1 0x00606060 PC1.0 0x006061F0 XB1.0 ?.
    float GetFacingTargetDistance();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612A10 XB1.2.1 ? PC1.2 0x006126D0 PC1.1 0x00601DE0 PC1.0 0x00601E80 XB1.0 ?.
    bool IsTargetUndetectable();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612C60 XB1.2.1 ? PC1.2 0x00612920 PC1.1 0x00601EE0 PC1.0 0x00601F80 XB1.0 ?.
    bool IsCalmed();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612D60 XB1.2.1 0x823B1DC8 PC1.2 0x00612A20 PC1.1 0x00601F10 PC1.0 0x00601FB0 XB1.0 ?.
    TESObjectWEAP* GetCurrentWeapon();
    // Whether an ally stands in the way of the ranged attack or the area spell.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00615220 XB1.2.1 0x823B07A8 PC1.2 0x00614FA0 PC1.1 0x00605950 PC1.0 0x00605AE0 XB1.0 ?.
    bool FireInTheHole(CombatMagicItem* apMagicItem);
    // Uses a spell, scroll or potion on a target.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00617340 XB1.2.1 0x823B8E50 PC1.2 0x006170C0 PC1.1 0x00607D20 PC1.0 0x00607EB0 XB1.0 ?.
    bool CastCombatMagic(CombatMagicItem* apMagicItem, MagicTarget* apTarget);
    // Fills two range values for the current state.
    // Whether the spell is worth casting on the current target.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00613BB0 XB1.2.1 0x823B89F0 PC1.2 0x00613870 PC1.1 0x00604920 PC1.0 0x006049F0 XB1.0 ?.
    bool ShouldCastHostile(CombatMagicItem* apCombatMagicItem, bool abNoArea, bool abStrategySelection);
public:
    // Cached engagement range for the current state.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00615520 XB1.2.1 0x823B2918 PC1.2 0x006152A0 PC1.1 0x00603750 PC1.0 0x00603820 XB1.0 ?.
    float GetCurrentAttackReach();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00614BB0 XB1.2.1 ? PC1.2 0x00614870 PC1.1 0x00603240 PC1.0 0x006032E0 XB1.0 ?.
    void CheckResetMovementRestrictions();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0061CAA0 XB1.2.1 0x823AE698 PC1.2 0x0061C820 PC1.1 0x0060D8B0 PC1.0 0x0060DA40 XB1.0 ?.
    void StartStandoff(Actor* apTarget, float afDuration, float afStandoffDistance);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006150C0 XB1.2.1 ? PC1.2 0x00614E40 PC1.1 - PC1.0 - XB1.0 ?.
    void StopCalmed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006193D0 XB1.2.1 ? PC1.2 0x00619150 PC1.1 0x0060A3E0 PC1.0 0x0060A570 XB1.0 ?.
    void StartCalmed();
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0061C680 XB1.2.1 0x823ACE48 PC1.2 0x0061C400 PC1.1 0x0060A430 PC1.0 0x0060A5C0 XB1.0 ?.
    void StartSwitch(TESObjectWEAP* apSwitchWeapon);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006191B0 XB1.2.1 0x823AB9E0 PC1.2 0x00618F30 PC1.1 0x0060A1D0 PC1.0 0x0060A360 XB1.0 ?.
    void CheckStopBlocking();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0061E980 XB1.2.1 ? PC1.2 0x0061E700 PC1.1 0x0060EC80 PC1.0 0x0060EE10 XB1.0 ?.
    void CalculateTargetPriorities(Actor* apActor);
    // Returns the target entry of an actor, if any.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00613640 XB1.2.1 0x823B62B8 PC1.2 0x00613300 PC1.1 0x00604190 PC1.0 0x00604260 XB1.0 ?.
    CombatTarget* GetCombatTarget(Actor* apActor);
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00619C90 XB1.2.1 0x823B5D70 PC1.2 0x00619A10 PC1.1 0x0060B170 PC1.0 0x0060B300 XB1.0 ?.
    void SortTargetPriorities();
public:
    // Orders combat targets by priority.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00614190 XB1.2.1 0x823B9640 PC1.2 0x00613E50 PC1.1 0x006029A0 PC1.0 0x00602A40 XB1.0 ?.
    static SInt32 TargetListCompareFn(CombatTarget* apCompare1, CombatTarget* apCompare2);
private:
    // Orders magic items by descending raw cost.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00612740 XB1.2.1 0x823B95D0 PC1.2 0x006123F0 PC1.1 0x00602950 PC1.0 0x006029F0 XB1.0 ?.
    static SInt32 MagicItemListCompareFn(CombatMagicItem* apCompare1, CombatMagicItem* apCompare2);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006132D0 XB1.2.1 0x823B3AB0 PC1.2 0x00612F90 PC1.1 0x00602420 PC1.0 0x006024C0 XB1.0 ?.
    static float FindAngleOfProjectile(float afDeltaXY, float afDeltaZ, float afSpeed, float afGravity);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00613E10 XB1.2.1 0x823B9158 PC1.2 0x00613AD0 PC1.1 0x00604B70 PC1.0 0x00604C40 XB1.0 ?.
    void SpellCast(MagicItem* item);
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0061E5A0 XB1.2.1 0x823B4CC0 PC1.2 0x0061E320 PC1.1 0x0060ADC0 PC1.0 0x0060AF50 XB1.0 ?.
    void CheckForwardPowerAttack(float afDistance, float afReach);
public:
    // Recomputes the five power attack weights.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061E8A0 XB1.2.1 0x823B5370 PC1.2 0x0061E620 PC1.1 0x0060B090 PC1.0 0x0060B220 XB1.0 ?.
    void DeterminePowerAttackDeltas();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006134C0 XB1.2.1 0x823B54A8 PC1.2 0x00613180 PC1.1 0x00602590 PC1.0 0x00602630 XB1.0 ?.
    bool CanDoPowerAttack(ANIM_GROUP_ENUM aeAnimGroup);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00613440 XB1.2.1 0x823B4B90 PC1.2 0x00613100 PC1.1 0x00602510 PC1.0 0x006025B0 XB1.0 ?.
    bool WithinAttackRange(float afDistance, float afReach, ANIM_GROUP_ENUM* aeAttackWithinReach);
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0061E0F0 XB1.2.1 0x823B4450 PC1.2 0x0061DE70 PC1.1 0x0060A950 PC1.0 0x0060AAE0 XB1.0 ?.
    ANIM_GROUP_ENUM SelectPowerAttack(float afDistance, float afReach, bool abTargetAttacking, bool abtargetPostAttack, bool abForwardOnly);
    // Picks the melee attack type.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0061F8F0 XB1.2.1 0x823AB0E0 PC1.2 0x0061F670 PC1.1 0x0060CEB0 PC1.0 0x0060D040 XB1.0 ?.
    ANIM_GROUP_ENUM SelectAttack(bool abMidAttack, float afDistance, float afReach, bool abTargetAttacking, bool abTargetPostAttack, bool abTargetRecoiling, bool& abDoPowerAttack, bool& abSwitchAttack);
public:
    // Adds an ally of the combat actor; false if it is the actor or already known.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00614F80 XB1.2.1 0x823A6A60 PC1.2 0x00614D00 PC1.1 0x006055A0 PC1.0 0x00605730 XB1.0 ?.
    bool CheckAddAlly(Actor* apAlly);
    // Names unknown.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00615010 XB1.2.1 0x823A6B78 PC1.2 0x00614D90 PC1.1 0x006033F0 PC1.0 0x006034C0 XB1.0 ?.
    void CheckRemoveAlly(Actor* actor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0061DB00 XB1.2.1 0x823B1E60 PC1.2 0x0061D880 PC1.1 0x0060E7C0 PC1.0 0x0060E950 XB1.0 ?.
    bool StopCombat(Actor* target);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00615480 XB1.2.1 0x823B1320 PC1.2 0x00615200 PC1.1 0x00605D40 PC1.0 0x00605ED0 XB1.0 ?.
    void NotifyAlliesOfAcceptedYield(Actor* target);
private:
    // Returns the target count as a float.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612F30 XB1.2.1 - PC1.2 0x00612BF0 PC1.1 0x00602090 PC1.0 0x00602130 XB1.0 ?.
    float GetEngageDistance();
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006167F0 XB1.2.1 ? PC1.2 0x00616570 PC1.1 0x0060B6F0 PC1.0 0x0060B880 XB1.0 ?.
    void SpeakToTarget(Actor* apTarget, SInt32 aiDialogueTopic, bool abInterrupt);
    // Name src: OR PDB
    static void SpeakToTarget(TESGameSoundHandle**, Actor*, Actor*, SInt32, bool);
    
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612530 XB1.2.1 0x823A62A0 PC1.2 0x006121E0 PC1.1 0x00601D10 PC1.0 0x00601DB0 XB1.0 ?.
    virtual void Save();                                  // 09
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612540 XB1.2.1 0x823A62A8 PC1.2 0x006121F0 PC1.1 0x00601D20 PC1.0 0x00601DC0 XB1.0 ?.
    virtual void InitItem();                             // 1B
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00614ED0 XB1.2.1 0x823A6190 PC1.2 0x00614C50 PC1.1 0x00605500 PC1.0 0x00605690 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006183C0 XB1.2.1 0x823A5FC0 PC1.2 0x00618140 PC1.1 0x006094F0 PC1.0 0x00609680 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // FUNCTION PC1.2.1 0x0061C130 XB1.2.1 0x823A59A0 PC1.2 0x0061BEB0 PC1.1 0x00609100 PC1.0 0x00609290 XB1.0 ?.
    virtual ~CombatController();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061B190 XB1.2.1 0x823B7810 PC1.2 0x0061AF10 PC1.1 0x0060C550 PC1.0 0x0060C6E0 XB1.0 ?.
    void BuildMagicLists();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00616DB0 XB1.2.1 0x823B7FA0 PC1.2 0x00616B30 PC1.1 0x00607870 PC1.0 0x00607A00 XB1.0 ?.
    void AddMagicItemToLists(MagicItem* apMagicItem, ItemChange* apEnchantedItem);
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0061BB60 XB1.2.1 0x823A5420 PC1.2 0x0061B8E0 PC1.1 0x0060C8F0 PC1.0 0x0060CA80 XB1.0 ?.
    CombatController(Actor* apAttacker, Actor* apTarget, SInt32 aiPriority, bool abHighPriority);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0061EAE0 XB1.2.1 ? PC1.2 0x0061E860 PC1.1 0x0060EDB0 PC1.0 0x0060EF40 XB1.0 ?.
    void RecalculateTargetPriority(Actor* apActor);
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00619D40 XB1.2.1 0x823B5E80 PC1.2 0x00619AC0 PC1.1 0x0060B220 PC1.0 0x0060B3B0 XB1.0 ?.
    void RecalculateTargetPriority(Actor* apActor, bool abCantReachTarget, bool abSort);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00616190 XB1.2.1 0x823B58C8 PC1.2 0x00615F10 PC1.1 0x00606370 PC1.0 0x00606500 XB1.0 ?.
    void AddTarget(Actor* apTarget, SInt32 iPriority, bool abHighPriority, float afDamageDone, float afDamageTaken);
private:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00612DA0 XB1.2.1 0x823B2628 PC1.2 0x00612A60 PC1.1 0x00601F50 PC1.0 0x00601FF0 XB1.0 ?.
    void SetProcedure(PROCEDURE arg);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00612EA0 XB1.2.1 0x823B28B8 PC1.2 0x00612B60 PC1.1 0x00602040 PC1.0 0x006020E0 XB1.0 ?.
    void SetEngageDistance(float afEngageDistance);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00614BE0 XB1.2.1 0x823BBB10 PC1.2 0x006148A0 PC1.1 0x006051C0 PC1.0 0x00605290 XB1.0 ?.
    UInt16 GetCombatMagicItemListSaveSize(BSSimpleList<CombatMagicItem*>* list);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006176C0 XB1.2.1 0x823B9C68 PC1.2 0x00617440 PC1.1 0x00607F70 PC1.0 0x00608100 XB1.0 ?.
    virtual UInt16 GetSaveSize();                           // 37
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00617930 XB1.2.1 0x823B9FB0 PC1.2 0x006176B0 PC1.1 0x00608170 PC1.0 0x00608300 XB1.0 ?.
    virtual void SaveGame();                                // 38
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612860 XB1.2.1 0x823BBF00 PC1.2 0x00612510 PC1.1 0x00603280 PC1.0 0x00603320 XB1.0 ?.
    void SaveCombatMagicItemID(CombatMagicItem* item);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SaveCombatMagicItem(CombatMagicItem* apItem);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void LoadCombatMagicItemID(CombatMagicItem** apItem);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00614C30 XB1.2.1 0x823BBBC8 PC1.2 0x006148F0 PC1.1 0x00605210 PC1.0 0x006052E0 XB1.0 ?.
    void SaveCombatMagicItemList(BSSimpleList<CombatMagicItem*>* list);
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0061B550 XB1.2.1 0x823BA5E8 PC1.2 0x0061B2D0 PC1.1 0x006086D0 PC1.0 0x00608860 XB1.0 ?.
    virtual void LoadGame();                                // 39
private:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006181F0 XB1.2.1 0x823BBC78 PC1.2 0x00617F70 PC1.1 0x006052F0 PC1.0 0x006053C0 XB1.0 ?.
    void LoadCombatMagicItemList(BSSimpleList<CombatMagicItem*>** apList);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00618290 XB1.2.1 0x823BBFB8 PC1.2 0x00618010 PC1.1 0x00605430 PC1.0 0x00605500 XB1.0 ?.
    void LoadCombatMagicItem(CombatMagicItem** item);
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00617E80 XB1.2.1 0x823BAE00 PC1.2 0x00617C00 PC1.1 0x00608CD0 PC1.0 0x00608E60 XB1.0 ?.
    virtual void InitLoadGame();                            // 3A
private:
    // Resolves the items of a list after loading.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00614D10 XB1.2.1 0x823BBDC8 PC1.2 0x006149D0 PC1.1 0x00605390 PC1.0 0x00605460 XB1.0 ?.
    void InitCombatMagicItemList(BSSimpleList<CombatMagicItem*>* list);
    // Finds the item of a list with a form ID.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00614D60 XB1.2.1 0x823BBE68 PC1.2 0x00614A20 PC1.1 0x006053E0 PC1.0 0x006054B0 XB1.0 ?.
    CombatMagicItem* FindCombatMagicItem(UInt32 formID, BSSimpleList<CombatMagicItem*>* list);
public:
    // Per-frame update, returns the new state.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006245B0 XB1.2.1 0x823A6BF0 PC1.2 0x00624330 PC1.1 0x006131A0 PC1.0 0x00613330 XB1.0 ?.
    virtual CombatController::Strategy Update(float afElapsedTime);                     // 3B

    // Removes every target.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x823A5F60 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearTargetList();
    // Combat steps called by Update. Names unknown.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006162D0 XB1.2.1 0x823B5AE0 PC1.2 0x00616050 PC1.1 0x006040C0 PC1.0 0x00604190 XB1.0 ?.
    void RemoveTarget(Actor* apActor);
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00624480 XB1.2.1 0x823A62B0 PC1.2 0x00624200 PC1.1 0x00613000 PC1.0 0x00613190 XB1.0 ?.
    void FirstUpdate();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061FC30 XB1.2.1 0x823ABFB8 PC1.2 0x0061F9B0 PC1.1 0x0060D2D0 PC1.0 0x0060D460 XB1.0 ?.
    void FaceTarget();
    // Turns the actor to the target.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061FAD0 XB1.2.1 0x823ABE08 PC1.2 0x0061F850 PC1.1 0x0060D1B0 PC1.0 0x0060D340 XB1.0 ?.
    void UpdateFaceTarget();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00612810 XB1.2.1 ? PC1.2 0x006124C0 PC1.1 0x00603270 PC1.0 0x00603310 XB1.0 ?.
    void SetTargetSegmentInView(ACTOR_SEGMENT_INVIEW aeInView);
private:
    // Whether unk6C is 14 or 16.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612CD0 XB1.2.1 ? PC1.2 0x00612990 PC1.1 0x00601EF0 PC1.0 0x00601F90 XB1.0 ?.
    bool IsStandingOff();
    // Whether the actor has an animation for group 0x11 and the given variant.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00624030 XB1.2.1 0x823A6518 PC1.2 0x00623DB0 PC1.1 0x00612BC0 PC1.0 0x00612D50 XB1.0 ?.
    void UpdatePeriodicItems(bool abReset);
public:
private:
    // Runs one staged combat query; returns how many stages it advanced.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00614550 XB1.2.1 0x823BB208 PC1.2 0x00614210 PC1.1 0x00602C30 PC1.0 0x00602CD0 XB1.0 ?.
    SInt32 CheckMovementRestrictions(SInt32 aiStage);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006243D0 XB1.2.1 0x823B5C50 PC1.2 0x00624150 PC1.1 0x00612F50 PC1.0 0x006130E0 XB1.0 ?.
    void ChangeTargetPriority(Actor* apActor, SInt32 aiPriority);
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00613D60 XB1.2.1 0x823B8D50 PC1.2 0x00613A20 PC1.1 0x00604AC0 PC1.0 0x00604B90 XB1.0 ?.
    void RemoveMagicItem(CombatMagicItem* apMagicItem);
    // Best weapon of the actor for melee or ranged combat.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00612960 XB1.2.1 0x823A63E8 PC1.2 0x00612620 PC1.1 0x00601D30 PC1.0 0x00601DD0 XB1.0 ?.
    ItemChange* GetBestWeapon(bool abMelee);
    // Keeps the costlier of two spells with the given flags.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00613AF0 XB1.2.1 0x823B86F0 PC1.2 0x006137B0 PC1.1 0x006028A0 PC1.0 0x00602940 XB1.0 ?.
    bool CheckBuffMagic(CombatMagicItem* apItem, EffectSetting::EffectFlag aeFlag, CombatMagicItem** apBest);
    // Picks a restore health/magicka/fatigue spell and switches to the restore state.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00613880 XB1.2.1 0x823B7090 PC1.2 0x00613540 PC1.1 0x006043A0 PC1.0 0x00604470 XB1.0 ?.
    bool CheckWantRestore();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612D30 XB1.2.1 ? PC1.2 0x006129F0 PC1.1 0x00603720 PC1.0 0x006037F0 XB1.0 ?.
    void UpdateInTheWay();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00619920 XB1.2.1 0x823B27B0 PC1.2 0x006196A0 PC1.1 0x0060A600 PC1.0 0x0060A790 XB1.0 ?.
    void SetManeuverState(Maneuver aeManeuverState);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006163A0 XB1.2.1 0x823B6380 PC1.2 0x00616120 PC1.1 0x006064A0 PC1.0 0x00606630 XB1.0 ?.
    bool IsTargetMovingAway();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612550 XB1.2.1 ? PC1.2 0x00612200 PC1.1 0x00601E00 PC1.0 0x00601EA0 XB1.0 ?.
    bool HasLineOfSight();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00628E90 XB1.2.1 ? PC1.2 0x00628C50 PC1.1 0x00616CA0 PC1.0 0x00616E50 XB1.0 ?.
    float GetClampedCombatPosition();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006141B0 XB1.2.1 0x823B9668 PC1.2 0x00613E70 PC1.1 0x00604EF0 PC1.0 0x00604FC0 XB1.0 ?.
    float CalcCombatPosition();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetCombatPosition() { return fCombatPosition; }
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00620E50 XB1.2.1 0x823AD538 PC1.2 0x00620BD0 PC1.1 0x0060FDC0 PC1.0 0x0060FF50 XB1.0 ?.
    void StartAlert();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006160B0 XB1.2.1 0x823B56D8 PC1.2 0x00615E30 PC1.1 0x00603FA0 PC1.0 0x00604070 XB1.0 ?.
    void StopMoving();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006126B0 XB1.2.1 0x823B7E90 PC1.2 0x00612360 PC1.1 0x00602810 PC1.0 0x006028B0 XB1.0 ?.
    bool IsBuffSpell(MagicItem* apItem);
    // Inlined; no PC body. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateTimer(float afElapsedTime);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006136B0 XB1.2.1 ? PC1.2 0x00613370 PC1.1 0x006026B0 PC1.0 0x00602750 XB1.0 ?.
    static void AddPCTarget();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006136E0 XB1.2.1 0x823B6A38 PC1.2 0x006133A0 PC1.1 0x006026E0 PC1.0 0x00602780 XB1.0 ?.
    static void RemovePCTarget();
private:
    static SInt32 iPCTargetCount;
    static SInt32 iCombatantCount;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061D5D0 XB1.2.1 0x823B0B20 PC1.2 0x0061D350 PC1.1 0x0060E310 PC1.0 0x0060E4A0 XB1.0 ?.
    void HandleDismount();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00615420 XB1.2.1 ? PC1.2 0x006151A0 PC1.1 0x00605CF0 PC1.0 0x00605E80 XB1.0 ?.
    void HandlePostYield();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00619640 XB1.2.1 0x823B1088 PC1.2 0x006193C0 PC1.1 0x00605B30 PC1.0 0x00605CC0 XB1.0 ?.
    void HandleYield();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006239D0 XB1.2.1 0x823A7720 PC1.2 0x00623750 PC1.1 0x006125A0 PC1.0 0x00612730 XB1.0 ?.
    CombatController::Strategy SelectStrategy(float* afScore, bool abForceCombat);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00612DE0 XB1.2.1 0x823B2680 PC1.2 0x00612AA0 PC1.1 0x00601F80 PC1.0 0x00602020 XB1.0 ?.
    void SetStrategy(CombatController::Strategy aeStrategy);
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00622180 XB1.2.1 0x823A8F20 PC1.2 0x00621F00 PC1.1 0x00610E60 PC1.0 0x00610FF0 XB1.0 ?.
    void CheckAttackStatus();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00614290 XB1.2.1 0x823B97D8 PC1.2 0x00613F50 PC1.1 0x00604FD0 PC1.0 0x006050A0 XB1.0 ?.
    bool CanReachTarget();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00612690 XB1.2.1 ? PC1.2 0x00612340 PC1.1 0x00602100 PC1.0 0x006021A0 XB1.0 ?.
    static bool IsRangeStrategy(CombatController::Strategy aeStrategy);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00612F50 XB1.2.1 0x823B2E40 PC1.2 0x00612C10 PC1.1 0x00602120 PC1.0 0x006021C0 XB1.0 ?.
    static float GetDistanceBetweenFacingActors(TESObjectREFR* apAttacker, TESObjectREFR* apTarget, bool abMeleeCombat);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00613410 XB1.2.1 ? PC1.2 0x006130D0 PC1.1 0x00602500 PC1.0 0x006025A0 XB1.0 ?.
    static float ComputeProjectileTime(float afDeltaXY, float afAngle, float afSpeed);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0061DDF0 XB1.2.1 0x823B36E0 PC1.2 0x0061DB70 PC1.1 0x0060A6B0 PC1.0 0x0060A840 XB1.0 ?.
    static float GetAngleToTarget(Actor* apAttacker, Actor* apTarget, float& afDeltaX, ACTOR_SEGMENT_INVIEW aeTargetSegmentInView);
    // Returns apOther when it is closer than apTarget and inside its angle.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00620050 XB1.2.1 0x823B3410 PC1.2 0x0061FDD0 PC1.1 0x0060EAA0 PC1.0 0x0060EC30 XB1.0 ?.
    static Actor* CheckActorBetweenActors(Actor* apAttacker, Actor* apTarget, Actor* apOther, bool abInCombat,
        bool abDoDispositionCheck, float afSafeDistance);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00621170 XB1.2.1 0x823B32B8 PC1.2 0x00620EF0 PC1.1 0x0060FBE0 PC1.0 0x0060FD70 XB1.0 ?.
    static Actor* GetActorBetweenActors(Actor* apActor, Actor* apTarget, bool abInCombatOnly, bool abDoDispositionCheck,
        float afSafeDistance);
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612CF0 XB1.2.1 ? PC1.2 0x006129B0 PC1.1 0x006036E0 PC1.0 0x006037B0 XB1.0 ?.
    void PleaseMove();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00613670 XB1.2.1 0x823B6318 PC1.2 0x00613330 PC1.1 0x006041C0 PC1.0 0x00604290 XB1.0 ?.
    bool IsActoraCombatTarget(Actor* target);
private:
    // Picks the spell that cures a hostile effect into unk7C[3].
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00616BA0 XB1.2.1 0x823B7500 PC1.2 0x00616920 PC1.1 0x006045F0 PC1.0 0x006046C0 XB1.0 ?.
    void CheckCounterEffects(ActiveEffect* apEffect);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061C9A0 XB1.2.1 0x823AE158 PC1.2 0x0061C720 PC1.1 0x0060D7C0 PC1.0 0x0060D950 XB1.0 ?.
    void StartReposition(NiPoint3* apCoordinate);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061FE90 XB1.2.1 0x823AD2F0 PC1.2 0x0061FC10 PC1.1 0x0060F960 PC1.0 0x0060FAF0 XB1.0 ?.
    void StartRangedAlert();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061FEF0 XB1.2.1 0x823AD5B0 PC1.2 0x0061FC70 PC1.1 0x0060FA20 PC1.0 0x0060FBB0 XB1.0 ?.
    void StartMeleeAlert();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00616CA0 XB1.2.1 0x823B7668 PC1.2 0x00616A20 PC1.1 0x006046E0 PC1.0 0x006047B0 XB1.0 ?.
    void CheckPoisonWeapon();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061FF40 XB1.2.1 0x823B1828 PC1.2 0x0061FCC0 PC1.1 0x0060FAE0 PC1.0 0x0060FC70 XB1.0 ?.
    void MonitorBuffs();
    // Uses a combat spell when it can.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0061D9B0 XB1.2.1 0x823B19C8 PC1.2 0x0061D730 PC1.1 0x0060E690 PC1.0 0x0060E820 XB1.0 ?.
    bool MonitorBuff(CombatMagicItem* apCombatMagicItem);
    // Casts a combat spell.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061D6B0 XB1.2.1 0x823B13F0 PC1.2 0x0061D430 PC1.1 0x0060E3E0 PC1.0 0x0060E570 XB1.0 ?.
    void StartBuff(CombatMagicItem* apItem);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00619420 XB1.2.1 0x823ACEE8 PC1.2 0x006191A0 PC1.1 0x006056A0 PC1.0 0x00605830 XB1.0 ?.
    void HandleSwitch();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0061DD10 XB1.2.1 ? PC1.2 0x0061DA90 PC1.1 0x0060E9D0 PC1.0 0x0060EB60 XB1.0 ?.
    void Disarmed(Actor* apOpponent);
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061DDC0 XB1.2.1 ? PC1.2 0x0061DB40 PC1.1 0x0060EA70 PC1.0 0x0060EC00 XB1.0 ?.
    void HandleDisarmed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00621270 XB1.2.1 0x823A8D48 PC1.2 0x00620FF0 PC1.1 0x00610700 PC1.0 0x00610890 XB1.0 ?.
    void CheckSwimming();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006150E0 XB1.2.1 0x823AD158 PC1.2 0x00614E60 PC1.1 0x00605820 PC1.0 0x006059B0 XB1.0 ?.
    bool CheckSwitchTarget(bool abIgnoreCurrentTargetAccess);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00623C00 XB1.2.1 0x823AC2C8 PC1.2 0x00623980 PC1.1 0x006127D0 PC1.0 0x00612960 XB1.0 ?.
    void HandleEngage();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00621850 XB1.2.1 0x823AF828 PC1.2 0x006215D0 PC1.1 0x00610140 PC1.0 0x006102D0 XB1.0 ?.
    void HandleIdle();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006213D0 XB1.2.1 0x823A9708 PC1.2 0x00621150 PC1.1 0x0060FCD0 PC1.0 0x0060FE60 XB1.0 ?.
    void AttackDecision();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612C30 XB1.2.1 ? PC1.2 0x006128F0 PC1.1 0x00603630 PC1.0 0x00603700 XB1.0 ?.
    void HandleHold();
public:
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00612BD0 XB1.2.1 0x823AB3C8 PC1.2 0x00612890 PC1.1 0x006035D0 PC1.0 0x006036A0 XB1.0 ?.
    void StartAttack(ANIM_GROUP_ENUM auiAction, bool abKeepGroup);
public:
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612C70 XB1.2.1 0x823AE5C0 PC1.2 0x00612930 PC1.1 0x00603680 PC1.0 0x00603750 XB1.0 ?.
    void ClearOnStationCoordinateList();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00620290 XB1.2.1 0x823A9948 PC1.2 0x00620010 PC1.1 0x0060EE50 PC1.0 0x0060EFE0 XB1.0 ?.
    void MeleeDecision(bool abJustCheckMagic);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006189E0 XB1.2.1 0x823AA698 PC1.2 0x00618760 PC1.1 0x00609A90 PC1.0 0x00609C20 XB1.0 ?.
    void RangeDecision(bool abJustCheckMagic);
public:
    // Whether the state is a melee or ranged one.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612640 XB1.2.1 ? PC1.2 0x006122F0 PC1.1 0x006020B0 PC1.0 0x00602150 XB1.0 ?.
    static bool IsAttackStrategy(CombatController::Strategy arg);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612670 XB1.2.1 ? PC1.2 0x00612320 PC1.1 0x006020E0 PC1.0 0x00602180 XB1.0 ?.
    static bool IsMeleeStrategy(CombatController::Strategy arg);
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061CE40 XB1.2.1 0x823AEB38 PC1.2 0x0061CBC0 PC1.1 0x0060DBC0 PC1.0 0x0060DD50 XB1.0 ?.
    void ManeuverDecision();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006214B0 XB1.2.1 0x823AF320 PC1.2 0x00621230 PC1.1 0x0060FDF0 PC1.0 0x0060FF80 XB1.0 ?.
    void HandleDodge();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006218D0 XB1.2.1 0x823AF900 PC1.2 0x00621650 PC1.1 0x006101C0 PC1.0 0x00610350 XB1.0 ?.
    void HandleClose();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00623480 XB1.2.1 0x823AFE20 PC1.2 0x00623200 PC1.1 0x006120C0 PC1.0 0x00612250 XB1.0 ?.
    void HandleAdvance();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0061D410 XB1.2.1 0x823B0568 PC1.2 0x0061D190 PC1.1 0x0060E160 PC1.0 0x0060E2F0 XB1.0 ?.
    void HandleTakeCover();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00623FA0 XB1.2.1 0x823B0A28 PC1.2 0x00623D20 PC1.1 0x00612B30 PC1.0 0x00612CC0 XB1.0 ?.
    void HandleAcquire();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061D320 XB1.2.1 0x823AFCC8 PC1.2 0x0061D0A0 PC1.1 0x0060E070 PC1.0 0x0060E200 XB1.0 ?.
    void StartAdvance();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00622BD0 XB1.2.1 0x823AD380 PC1.2 0x00622950 PC1.1 0x00611840 PC1.0 0x006119D0 XB1.0 ?.
    void HandleRangedAlert();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00622E30 XB1.2.1 0x823ADB30 PC1.2 0x00622BB0 PC1.1 0x00611AB0 PC1.0 0x00611C40 XB1.0 ?.
    void HandleOnStation();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x006231E0 XB1.2.1 0x823AE228 PC1.2 0x00622F60 PC1.1 0x00611E50 PC1.0 0x00611FE0 XB1.0 ?.
    void HandleReposition();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0061CC00 XB1.2.1 0x823AE860 PC1.2 0x0061C980 PC1.1 0x0060D9F0 PC1.0 0x0060DB80 XB1.0 ?.
    void HandleStandoff();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00622D40 XB1.2.1 0x823AD638 PC1.2 0x00622AC0 PC1.1 0x006119C0 PC1.0 0x00611B50 XB1.0 ?.
    void HandleMeleeAlert();
    // Finishes a cast of the combat spell once the attack animation is done.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00619810 XB1.2.1 0x823B1A70 PC1.2 0x00619590 PC1.1 0x0060A520 PC1.0 0x0060A6B0 XB1.0 ?.
    void HandleRestore();
    // Fires the pending buff spell once its timer elapses (state 8).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061D7E0 XB1.2.1 0x823B15F8 PC1.2 0x0061D560 PC1.1 0x0060E4F0 PC1.0 0x0060E680 XB1.0 ?.
    void HandleBuff();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00622820 XB1.2.1 0x823AC8A8 PC1.2 0x006225A0 PC1.1 0x006114B0 PC1.0 0x00611640 XB1.0 ?.
    bool CheckSwitchRangeMelee();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00616980 XB1.2.1 0x823B6C98 PC1.2 0x00616700 PC1.1 0x00607650 PC1.0 0x006077E0 XB1.0 ?.
    CombatMagicItem* ChooseOffensiveSpell(float& afScore, CombatController::Strategy aeStrategy, bool abNoArea);

    Actor* pAttacker;                 // 3C. Name src: OR PDB
    BSSimpleList<CombatTarget*>* pTargetList;      // 40. Name src: OR PDB
    float fTimer;                   // 44 Name src: OR PDB. Name src: OR PDB
    bool bHasAcquired;             // 48 Name src: OR PDB. Name src: OR PDB
    bool bBlocking;                // 49 Name src: OR PDB. Name src: OR PDB
    bool bYielding;                // 4A Name src: OR PDB. Name src: OR PDB
    bool bHasEngagedPlayer;        // 4B Name src: OR PDB. Name src: OR PDB
    bool bHasHandledPlayerYield;   // 4C Name src: OR PDB. Name src: OR PDB
    bool bForceCombat;              // 4D Name src: OR PDB. Name src: OR PDB
    char cYieldHitCount;           // 4E Name src: OR PDB. Name src: OR PDB
    char cFleeHitCount;            // 4F Name src: OR PDB. Name src: OR PDB
    ANIM_GROUP_ENUM eCurrentAttack;                   // 50. Name src: OR PDB
    float fLastDistance;                    // 54. Name src: OR PDB
    bool bTimeUnchangingDistance;                    // 58. Name src: OR PDB
    bool bFirstUpdate;                    // 59. Name src: OR PDB
public:
    UInt16 pad5A;                   // 5A. Name src: inferred
private:
    BSSimpleList<CombatMagicItem*>* pRangeMagicItems;          // 5C. Name src: OR PDB
    BSSimpleList<CombatMagicItem*>* pMeleeMagicItems;          // 60. Name src: OR PDB
    BSSimpleList<CombatMagicItem*>* pRestoreMagicItems;          // 64. Name src: OR PDB
    BSSimpleList<CombatMagicItem*>* pBackupBuffItems;          // 68. Name src: OR PDB
    Maneuver eManeuverState;                   // 6C. Name src: OR PDB
    CombatController::Strategy eCurrentStrategy;                   // 70 5 and 6 = yielding. Name src: OR PDB
    CombatController::CombatState eCombatState;                   // 74. Name src: OR PDB
    CombatController::CombatState eLastCombatState;                   // 78. Name src: OR PDB
    CombatMagicItem* pMeleeMagic;          // 7C. Name src: OR PDB
    CombatMagicItem* pRangedMagic;         // 80. Name src: OR PDB
    CombatMagicItem* pRestoreMagic;        // 84. Name src: OR PDB
    CombatMagicItem* pCounterEffectMagic;  // 88. Name src: OR PDB
    CombatMagicItem* pBuffMagic;           // 8C. Name src: OR PDB
    CombatMagicItem* pChosenBuffMagic;         // 90. Name src: OR PDB
    CombatMagicItem* pChosenBoundArmorMagic;   // 94. Name src: OR PDB
    CombatMagicItem* pChosenBoundWeaponMagic;  // 98. Name src: OR PDB
    CombatMagicItem* pChosenSummoningMagic;    // 9C. Name src: OR PDB
    CombatMagicItem* pDiseaseMagic;            // A0. Name src: OR PDB
    BSSimpleList<MagicItem*>* pPoisons; // A4 owned list of poisons to apply. Name src: OR PDB
    TESObjectWEAP* pSummonableWeapon; // A8. Name src: OR PDB
    TESObjectWEAP* pSwitchWeapon;   // AC. Name src: OR PDB
    float fPowerAttackRanges[5];                 // B0. Name src: OR PDB
    bool bHasForwardAttacks;        // C4. Name src: OR PDB
public:
    UInt8 padC5[3];                 // C5. Name src: inferred
private:
    TESIdleForm* pYieldIdle;        // C8. Name src: OR PDB
    float fCombatPosition;                    // CC. Name src: OR PDB
    SInt32 iAdvanceMoveMode;                   // D0. Name src: OR PDB
    CombatTimer ManeuverTimer;      // D4 Name src: OR PDB. Name src: OR PDB
    CombatTimer MeleeTimer;         // E0 Name src: OR PDB. Name src: OR PDB
    CombatTimer AdvanceTimer;       // EC Name src: OR PDB. Name src: OR PDB
    CombatTimer CloseTimer;         // F8 Name src: OR PDB. Name src: OR PDB
    CombatTimer MagicTimer;         // 104 Name src: OR PDB. Name src: OR PDB
    float fTurnCycleDuration;       // 110 Name src: OR PDB. Name src: OR PDB
    bool bHasSwitched;             // 114 Name src: OR PDB. Name src: OR PDB
    bool bCanBeOnStation;          // 115 Name src: OR PDB. Name src: OR PDB
    bool bTargetUnreachable;       // 116 Name src: OR PDB. Name src: OR PDB
public:
    UInt8 pad117;                   // 117. Name src: inferred
private:
    BSSimpleList<NiPoint3*>* pOnStationCoordinates; // 118 Name src: OR PDB. Name src: OR PDB
    NiPoint3* pRepositionCoordinate; // 11C Name src: OR PDB. Name src: OR PDB
    NiPoint3 MoveAwayPostion;                // 120. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3 GetMoveAwayPosition() { return MoveAwayPostion; }
private:
    Actor* pTakeCoverTarget;                  // 12C. Name src: OR PDB
    bool bNoMeleeWeapon;            // 130 Name src: OR PDB. Name src: OR PDB
    bool bNoRangedWeapon;           // 131 Name src: OR PDB. Name src: OR PDB
public:
    UInt8 pad132[2];                // 132. Name src: inferred
private:
    CombatTimer MonitorBuffsTimer;  // 134 Name src: OR PDB. Name src: OR PDB
    CombatTimer LineOfSightTimer;   // 140 Name src: OR PDB. Name src: OR PDB
    CombatTimer CollectAlliesTimer; // 14C Name src: OR PDB. Name src: OR PDB
    bool bTargetLineOfSight;                    // 158. Name src: OR PDB
    bool bAlliesBlockTarget;                   // 159. Name src: OR PDB
    bool bRangedAllyWantsToShoot;                   // 15A. Name src: OR PDB
    bool bProjectileBlocked;      // 15B Name src: inferred. Name src: OR PDB
    BSSimpleList<Actor*> CurrentAllies;  // 15C allies. Name src: OR PDB
    CombatTimer InTheWayTimer;      // 164 Name src: OR PDB. Name src: OR PDB
    float fStandoffDistance;                   // 170. Name src: OR PDB
    bool bCanReachTarget;                    // 174. Name src: OR PDB
public:
    UInt8 pad175;                   // 175. Name src: inferred
    UInt16 pad176;                  // 176. Name src: inferred
private:
    SInt32 iCurrentAllyCount;                  // 178. Name src: OR PDB
    bool bUseNoAreaSpells;                    // 17C. Name src: OR PDB
    bool bTurning;                   // 17D. Name src: OR PDB
    bool bShootNow;                   // 17E. Name src: OR PDB
    bool bFirstReposition;                    // 17F. Name src: OR PDB
    ACTOR_SEGMENT_INVIEW eTargetSegmentInView;                  // 180. Name src: OR PDB
    float fFacingTargetDistance;    // 184 Name src: inferred. Name src: OR PDB
    float fCurrentAttackReach;                   // 188. Name src: OR PDB
    CombatSoundMap* pMagicSounds;         // 18C. Name src: OR PDB
    CombatMovementRestrictions MovementRestrictions; // 190 Name src: FNV PDB. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool CanMove(SInt16 asMoves);
    bool bBeingDeleted;                    // 1A4. Name src: OR PDB
public:
    UInt8 pad1A5[3];                // 1A5. Name src: inferred
private:
    SInt32 iLastDetectionLevel;                  // 1A8. Name src: OR PDB
    char cUpdateFrame;              // 1AC. Name src: OR PDB
    bool bUnableToBuffStandoff;     // 1AD. Name src: OR PDB
    bool bLastSpellRestore;  // 1AE. set when the item used was unk7C[2]. Name src: OR PDB
public:
    UInt8 pad1AF;                   // 1AF. Name src: inferred
private:
    CombatTimer StaffTimer;         // 1B0 Name src: OR PDB. Name src: OR PDB
    bool bHasHandToHandEquip;                   // 1BC. Name src: OR PDB
    bool bInitializing;                   // 1BD. Name src: OR PDB
    // GLOBAL PC1.2.1 0x00B3B908 XB1.2.1 ? PC1.2 0x00B3B908 PC1.1 0x00AFD81C PC1.0 0x00AE4148 XB1.0 ?. Name src: OR PDB
    static bool bShowVerboseMessages;
public:
    // Flips the global combat AI switch; returns the new state.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool ToggleCombatAI() { CombatController::bProcessCombat = !CombatController::bProcessCombat; return CombatController::bProcessCombat; }
#ifdef VIBLIVION
    // The global combat AI switch (ToggleCombatAI), for the debug overlay.
    static bool IsCombatAIOn() { return bProcessCombat; }
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00618590 XB1.2.1 0x823A83C8 PC1.2 0x00618310 PC1.1 0x006096B0 PC1.0 0x00609840 XB1.0 ?.
    static void PerformOneRoundofCombat(Actor* apAttacker);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00612A90 XB1.2.1 0x823A8A50 PC1.2 0x00612750 PC1.1 0x00603490 PC1.0 0x00603560 XB1.0 ?.
    static float CalcWeaponScore(Actor* actor, ItemChange* weapon);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00612560 XB1.2.1 0x823A8C18 PC1.2 0x00612210 PC1.1 0x00601E10 PC1.0 0x00601EB0 XB1.0 ?.
    static float CalcWeaponScore(Actor* apAttacker, TESObjectWEAP* apWeapon, float afCondition, MagicItem* apEnchantment);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006131D0 XB1.2.1 0x823B31B8 PC1.2 0x00612E90 PC1.1 0x00602370 PC1.0 0x00602410 XB1.0 ?.
    static bool IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget, float* afDelta);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006156C0 XB1.2.1 0x823B2AC0 PC1.2 0x00615440 PC1.1 0x00605DC0 PC1.0 0x00605F50 XB1.0 ?.
    static Actor* GetFacingTarget(Actor* apAttacker, float afRadius);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00621B40 XB1.2.1 0x823A7A60 PC1.2 0x006218C0 PC1.1 0x00610860 PC1.0 0x006109F0 XB1.0 ?.
    static CombatController::Strategy ChooseStrategy(Actor* apAttacker, ItemChange* apWeapon, Actor* apTarget, float* afScore, bool abForceCombat, bool abCanYield);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00615F70 XB1.2.1 0x823B5150 PC1.2 0x00615CF0 PC1.1 0x00603E70 PC1.0 0x00603F40 XB1.0 ?.
    static bool GetPowerAttackDelta(Actor* apActor, ANIM_GROUP_ENUM aePowerAttack, NiPoint3& aNewPos);
private:
    // Name src: OR PDB
    bool GetPowerAttackDelta(ANIM_GROUP_ENUM, NiPoint3&);
    // Name + args src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetPowerAttackForwardDistance(ANIM_GROUP_ENUM aePowerAttack);
public:
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00612A30 XB1.2.1 0x823A8348 PC1.2 0x006126F0 PC1.1 0x00603430 PC1.0 0x00603500 XB1.0 ?.
    static bool CheckHasEquip(Actor* apAttacker, ItemChange* apWeapon);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00613780 XB1.2.1 0x823B6B40 PC1.2 0x00613440 PC1.1 0x00602780 PC1.0 0x00602820 XB1.0 ?.
    SInt32 GetAttackSkill();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006142D0 XB1.2.1 0x823B9A20 PC1.2 0x00613F90 PC1.1 0x006029C0 PC1.0 0x00602A60 XB1.0 ?.
    void GetRangedDistances(float& afOptimalDistance, float& afMaximumDistance);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00615050 XB1.2.1 0x823ABD10 PC1.2 0x00614DD0 PC1.1 0x00605630 PC1.0 0x006057C0 XB1.0 ?.
    void StopFaceTarget();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006195B0 XB1.2.1 0x823AD768 PC1.2 0x00619330 PC1.1 0x0060A490 PC1.0 0x0060A620 XB1.0 ?.
    bool CheckTargetDistance();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0061C550 XB1.2.1 0x823AB7E8 PC1.2 0x0061C2D0 PC1.1 0x0060D080 PC1.0 0x0060D210 XB1.0 ?.
    void HandleBlock();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0061C6E0 XB1.2.1 0x823AD7F8 PC1.2 0x0061C460 PC1.1 0x0060D4E0 PC1.0 0x0060D670 XB1.0 ?.
    bool StartOnStation();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00620C30 XB1.2.1 0x823AB478 PC1.2 0x006209B0 PC1.1 0x0060F740 PC1.0 0x0060F8D0 XB1.0 ?.
    void HandleAttack();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00620E80 XB1.2.1 0x823B0C78 PC1.2 0x00620C00 PC1.1 0x006103D0 PC1.0 0x00610560 XB1.0 ?.
    void HandleFlee();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00624C90 XB1.2.1 0x823B2120 PC1.2 0x00624A10 PC1.1 0x00613840 PC1.0 0x006139D0 XB1.0 ?.
    void TakeHit(Actor* apAttacker, ActiveEffect* apEffect);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006159C0 XB1.2.1 0x823B3F20 PC1.2 0x00615740 PC1.1 0x006038D0 PC1.0 0x006039A0 XB1.0 ?.
    static NiPoint3 GetAngleToProjectedTarget(NiPoint3 akFrom, TESObjectREFR* apTarget, float afSpeed, float afGravity, ACTOR_SEGMENT_INVIEW aeMode);
private:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00617590 XB1.2.1 0x823B9858 PC1.2 0x00617310 PC1.1 0x00605010 PC1.0 0x006050E0 XB1.0 ?.
    static bool CanReachTarget(Actor* actor, Actor* target, bool abNear);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetForceCombat() { return bForceCombat; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ACTOR_SEGMENT_INVIEW GetTargetSegmentInView() { return eTargetSegmentInView; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<Actor*>* GetCurrentAllies() { return &CurrentAllies; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool HasForwardPowerAttacks() const { return bHasForwardAttacks; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0061A090 XB1.2.1 ? PC1.2 0x00619E10 PC1.1 0x006065C0 PC1.0 0x00606750 XB1.0 ?.
    static void DisplayAttackerDebugText(Actor* apActor, Actor* apTarget, bool abLeft, SInt32 aiLineHeight, SInt32* apYLeft, SInt32* apYRight);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool CombatController::CanMove(SInt16 asMoves)
{
    return MovementRestrictions.CanMove(asMoves);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void CombatTimer::Copy(CombatTimer* apOther)
{
    fStartTime = apOther->fStartTime;
    fTargetTime = apOther->fTargetTime;
    fMinimumTime = apOther->fMinimumTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void CombatTimer::Reset(float afStartTime, float afTargetTime, float afMinimumTime)
{
    fStartTime = afStartTime;
    fTargetTime = afTargetTime;
    fMinimumTime = afMinimumTime;
}

#endif
