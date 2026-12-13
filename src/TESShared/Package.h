// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Package.h).
#ifndef TESSHARED_PACKAGE_H
#define TESSHARED_PACKAGE_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"

// Enum src: OR PDB
// Type location src: inferred.
enum PTYPE
{
    PTYPE_NONE = -1,
    PTYPE_EXPLORE = 0,
    PTYPE_FOLLOW = 1,
    PTYPE_ESCORT = 2,
    PTYPE_EAT = 3,
    PTYPE_SLEEP = 4,
    PTYPE_WANDER = 5,
    PTYPE_TRAVEL = 6,
    PTYPE_ACCOMPANY = 7,
    PTYPE_USEITEMAT = 8,
    PTYPE_AMBUSH = 9,
    PTYPE_FLEE_NON_COMBAT = 10,
    PTYPE_CAST_MAGIC = 11,
    PTYPE_COMBAT = 12,
    PTYPE_COMBAT_LOW = 13,
    PTYPE_ACTIVATE = 14,
    PTYPE_ALARM = 15,
    PTYPE_FLEE = 16,
    PTYPE_TRESPASS = 17,
    PTYPE_DIALOGUE = 18,
    PTYPE_SPECTATOR = 19,
    PTYPE_GREET = 20,
    PTYPE_GET_UP = 21,
    PTYPE_MOUNT_HORSE = 22,
    PTYPE_DISMOUNT_HORSE = 23,
    PTYPE_DO_NOTHING = 24,
    PTYPE_CAST_TARGET_SPELL = 25,
    PTYPE_CAST_TOUCH_SPELL = 26,
    PTYPE_VAMPIRE_FEED = 27,
    PTYPE_SURFACE = 28,
    PTYPE_SEARCH_FOR_ATTACKER = 29,
    PTYPE_CLEAR_MOUNT_POSITION = 30,
    PTYPE_SUMMON_CREATURE_DEFEND = 31,
    PTYPE_MOVEMENT_BLOCKED = 32,
    PTYPE_COUNT = 33,
};

// Enum src: OR PDB
// Type location src: inferred.
enum PACKAGE_PROCEDURE_TYPE
{
    PACKAGE_PROCEDURE_NONE = -1,
    PACKAGE_PROCEDURE_EXPLORE_TRAVEL = 0,
    PACKAGE_PROCEDURE_EXPLORE_WANDER = 1,
    PACKAGE_PROCEDURE_EXPLORE_ACTIVATE = 2,
    PACKAGE_PROCEDURE_EXPLORE_AQUIRE = 3,
    PACKAGE_PROCEDURE_SLEEP = 4,
    PACKAGE_PROCEDURE_EAT = 5,
    PACKAGE_PROCEDURE_FOLLOW_WITH_ESCORT = 6,
    PACKAGE_PROCEDURE_FOLLOW_WITHOUT_ESCORT = 7,
    PACKAGE_PROCEDURE_ESCORT_ACTOR = 8,
    PACKAGE_PROCEDURE_ESCORT_OBJECT = 9,
    PACKAGE_PROCEDURE_DIALOGUE = 10,
    PACKAGE_PROCEDURE_ALARM = 11,
    PACKAGE_PROCEDURE_COMBAT = 12,
    PACKAGE_PROCEDURE_ACTIVATE = 13,
    PACKAGE_PROCEDURE_GREET = 14,
    PACKAGE_PROCEDURE_OBSERVE_COMBAT = 15,
    PACKAGE_PROCEDURE_OBSERVE_DIALOGUE = 16,
    PACKAGE_PROCEDURE_TALK_TO_DEAD = 17,
    PACKAGE_PROCEDURE_COMBAT_NOT_IN_HIGH = 18,
    PACKAGE_PROCEDURE_FLEE = 19,
    PACKAGE_PROCEDURE_TRESPASS = 20,
    PACKAGE_PROCEDURE_GET_UP = 21,
    PACKAGE_PROCEDURE_EXPLORE_NPC = 22,
    PACKAGE_PROCEDURE_MOUNT_HORSE = 23,
    PACKAGE_PROCEDURE_DISMOUNT_HORSE = 24,
    PACKAGE_PROCEDURE_DO_NOTHING = 25,
    PACKAGE_PROCEDURE_EXPLORE_AQUIRE_GENERIC = 26,
    PACKAGE_PROCEDURE_CAST_TARGET_SPELL = 27,
    PACKAGE_PROCEDURE_CAST_TOUCH_SPELL = 28,
    PACKAGE_PROCEDURE_ACCOMPANY = 29,
    PACKAGE_PROCEDURE_USEITEMAT = 30,
    PACKAGE_PROCEDURE_FEED = 31,
    PACKAGE_PROCEDURE_AMBUSH = 32,
    PACKAGE_PROCEDURE_SURFACE = 33,
    PACKAGE_PROCEDURE_CASTING = 34,
    PACKAGE_PROCEDURE_FLEE_NON_COMBAT = 35,
    PACKAGE_PROCEDURE_SEARCH = 36,
    PACKAGE_PROCEDURE_CLEAR_MOUNT_POSITION = 37,
    PACKAGE_PROCEDURE_SUMMON_CREATURE_DEFEND = 38,
    PACKAGE_PROCEDURE_MOVEMENT_BLOCKED = 39,
    PACKAGE_PROCEDURE_COUNT = 40,
};

class PackageTarget;

class PackageLocation;
class TESObjectCELL;
class TESWorldSpace;

class SpectatorPackage;

class Actor;
class ActiveEffect;
class Crime;
class TESObjectREFR;
class NiPoint3;

// PLDT subrecord.
// Type location src: inferred.
// CLASS PACK_LOC_FILE. Name src: OR PDB
struct PACK_LOC_FILE
{
    char eLocType;                  // 00. Name src: OR PDB
    UInt32 iFormID;                 // 04. Name src: OR PDB
    UInt32 iRadius;                 // 08. Name src: OR PDB
};

// PTDT subrecord.
// Type location src: inferred.
// CLASS PACK_TARG_FILE. Name src: OR PDB
struct PACK_TARG_FILE
{
    UInt8 eTargType;                // 00. Name src: OR PDB
    UInt32 iFormID;                 // 04. Name src: OR PDB
    SInt32 iValue;                  // 08. Name src: OR PDB
};

// Name src: OR PDB
// Type location src: inferred.
enum PSMONTH
{
    PSM_NONE = -1,
    PSM_MORNINGSTAR, PSM_SUNSDAWN, PSM_FIRSTSEED, PSM_RAINSHAND, PSM_SECONDSEED, PSM_MIDYEAR,
    PSM_SUNSHEIGHT, PSM_LASTSEED, PSM_HEARTFIRE, PSM_FROSTFALL, PSM_SUNSDUSK, PSM_EVENINGSTAR,
    PSM_SPRING, PSM_SUMMER, PSM_FALL, PSM_WINTER, PSM_COUNT
};

// Name src: OR PDB
// Type location src: inferred.
enum PSDAYOFWEEK
{
    PSD_NONE = -1,
    PSD_SUNDAY, PSD_MONDAY, PSD_TUESDAY, PSD_WEDNESDAY, PSD_THURSDAY, PSD_FRIDAY, PSD_SATURDAY,
    PSD_WEEKDAY, PSD_WEEKEND, PSD_MWF, PSD_TT, PSD_COUNT
};

// PSDT subrecord.
// Type location src: inferred.
// CLASS PACK_SCHED_DATA. Name src: OR PDB
struct PACK_SCHED_DATA
{
    char eMonth;                    // 00. Name src: OR PDB
    char eDayOfWeek;                // 01. Name src: OR PDB
    char cDate;                     // 02. Name src: OR PDB
    char cTime;                     // 03. Name src: OR PDB
    SInt32 iDuration;               // 04. Name src: OR PDB
};

#include "TESShared/PackageSchedule.h"

extern char* PackageTypeNames[33];

// AI package (PACK).
// CLASS TESPackage. Name src: EXE
class Setting;
template <class T> class SettingT;
class GameSettingCollection;

// PKDT subrecord of a package.
// Type location src: FNV PDB.
// CLASS PACKAGE_DATA. Name src: OR PDB
struct PACKAGE_DATA
{
    UInt32 iPackFlags;              // 00. Name src: OR PDB
    char cPackType;                 // 04. Name src: OR PDB
};

// Pre-PACKAGE_DATA 4-byte PKDT subrecord.
// Type location src: inferred.
// CLASS OLD_PACKAGE_DATA. Name src: OR PDB
struct OLD_PACKAGE_DATA
{
    UInt16 sPackFlags;              // 00. Name src: OR PDB
    char cPackType;                 // 02. Name src: OR PDB
};

// Type location src: OR PDB.
class TESPackage : public TESForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class CommandEffect;
    friend class DialogMenu;
    friend class Character;
    friend class Actor;
    friend class HighProcess;
    friend class LowProcess;
    friend class MiddleHighProcess;
    friend class ProcessLists;
protected:
    // GLOBAL PC1.2.1 0x00B12AA0 XB1.2.1 ? PC1.2 0x00B12AA0 PC1.1 0x00AD36E8 PC1.0 0x00ABE0F8 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection>* pCrimeTypeNames[];
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum CRIME_TYPE
    {
        CRIME_TYPE_NONE = -1,
        CRIME_TYPE_STEAL = 0,
        CRIME_TYPE_PICKPOCKET = 1,
        CRIME_TYPE_TRESPASS = 2,
        CRIME_TYPE_ATTACK = 3,
        CRIME_TYPE_MURDER = 4,
        CRIME_TYPE_STEAL_HORSE = 5,
        CRIME_TYPE_COUNT = 6,
    };
    // Checks the actor against the package location.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005687D0 XB1.2.1 0x822C0150 PC1.2 0x00568740 PC1.1 0x0055BF00 PC1.0 0x0055C550 XB1.0 ?.
    bool IsActorAtRefTarget(Actor* apActor);
    // Tests package flag 0x1.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetServicesEnabled() { return (PackData.iPackFlags & 1) ? true : false; }
    // Tests package flag 0x2.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetMustReachLocation() { return ((PackData.iPackFlags >> 1) & 1) ? true : false; }
    // Tests package flag 0x4.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetMustComplete() { return ((PackData.iPackFlags >> 2) & 1) ? true : false; }
    // Tests package flag 0x200.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPCContinue() { return ((PackData.iPackFlags >> 9) & 1) ? true : false; }
    // Tests package flag 0x1000.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSkipFalloutBehavior() { return ((PackData.iPackFlags >> 12) & 1) ? true : false; }
    // Tests package flag 0x80000.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAllowFalls() { return ((PackData.iPackFlags >> 19) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetForceUnequipArmor() { return ((PackData.iPackFlags >> 20) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetForceUnequipWeapon() { return ((PackData.iPackFlags >> 21) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetDefensive();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetHorseFlag() { return ((PackData.iPackFlags >> 23) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAlwaysRun() { return ((PackData.iPackFlags >> 13) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetWaiting() { return ((PackData.iPackFlags >> 16) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAlwaysSneak() { return ((PackData.iPackFlags >> 17) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAllowsSwim();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetNoIdlesFlag();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    PTYPE GetPackType() { return (PTYPE)PackData.cPackType; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* GetPackageTypeName() { return PackageTypeNames[(SInt8)PackData.cPackType]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    PackageLocation* GetPackageLocation() { return pPackLoc; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    PackageTarget* GetPackageTarget() { return pPackTarg; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    PACKAGE_PROCEDURE_TYPE GetProcedureType() { return ePROCEDURE_TYPE; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMustReachLocation(bool abSet)
    {
        if (abSet)
            PackData.iPackFlags |= 0x2;
        else
            PackData.iPackFlags &= ~0x2;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMustComplete(bool abSet)
    {
        if (abSet)
            PackData.iPackFlags |= 0x4;
        else
            PackData.iPackFlags &= ~0x4;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0060E470 XB1.2.1 ? PC1.2 0x0060E110 PC1.1 0x005FDC20 PC1.0 0x005FDD20 XB1.0 ?.
    void SetSkipFalloutBehavior(bool abSet)
    {
        if (abSet)
            PackData.iPackFlags |= 0x1000;
        else
            PackData.iPackFlags &= ~0x1000;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAlwaysRun(bool abSet)
    {
        if (abSet)
            PackData.iPackFlags |= 0x2000;
        else
            PackData.iPackFlags &= ~0x2000;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetForceUnequipWeapon(bool abSet)
    {
        if (abSet)
            PackData.iPackFlags |= 0x200000;
        else
            PackData.iPackFlags &= ~0x200000;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0060E490 XB1.2.1 ? PC1.2 0x0060E130 PC1.1 0x005FDC50 PC1.0 0x005FDD50 XB1.0 ?.
    void SetHorseFlag(bool abSet)
    {
        if (abSet)
            PackData.iPackFlags |= 0x800000;
        else
            PackData.iPackFlags &= ~0x800000;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDefensive(bool abSet)
    {
        if (abSet)
            PackData.iPackFlags |= 0x400000;
        else
            PackData.iPackFlags &= ~0x400000;
    }
    enum
    {
        kType_Combat   = 0x0C,
        kType_Feeding    = 0x1B,
    };

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00568730 XB1.2.1 0x822BE450 PC1.2 0x005686A0 PC1.1 0x0055B9B0 PC1.0 0x0055C000 XB1.0 ?.
    virtual void InitializeData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00566190 XB1.2.1 0x822BE4B0 PC1.2 0x00566100 PC1.1 0x0055B9F0 PC1.0 0x0055C040 XB1.0 ?.
    virtual void ClearData();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00566150 XB1.2.1 0x822C1EE8 PC1.2 0x005660C0 PC1.1 0x0055B580 PC1.0 0x0055BBD0 XB1.0 ?.
    virtual void Revert(UInt32 arg);
    // Sets or clears the never-run flag when the package targets a form.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00566870 XB1.2.1 0x822BF268 PC1.2 0x005667E0 PC1.1 0x00559C10 PC1.0 0x0055A260 XB1.0 ?.
    void SetNeverRun(TESObjectREFR* pref, bool abVal);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00566530 XB1.2.1 0x822BED90 PC1.2 0x005664A0 PC1.1 0x0055BC50 PC1.0 0x0055C2A0 XB1.0 ?.
    virtual bool Load(TESFile* apFile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0060E4D0 XB1.2.1 ? PC1.2 0x0060E170 PC1.1 0x005FDCB0 PC1.0 0x005FDDB0 XB1.0 ?.
    void SetForceUnequipArmor(bool set);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0060E4B0 XB1.2.1 ? PC1.2 0x0060E150 PC1.1 0x005FDC80 PC1.0 0x005FDD80 XB1.0 ?.
    void SetAllowsSwim(bool abVal);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00567770 XB1.2.1 0x822C1130 PC1.2 0x005676E0 PC1.1 0x0055AAB0 PC1.0 0x0055B100 XB1.0 ?.
    bool IsInterruptPackage();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005660A0 XB1.2.1 ? PC1.2 0x00566010 PC1.1 0x00559B70 PC1.0 0x0055A1C0 XB1.0 ?.
    bool GetIsCreated();
    // Cell and worldspace of the package location. Names unknown.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00566A40 XB1.2.1 0x822BF4F8 PC1.2 0x005669B0 PC1.1 0x00559E00 PC1.0 0x0055A450 XB1.0 ?.
    TESObjectCELL* GetLocationCell(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00566940 XB1.2.1 0x822BF350 PC1.2 0x005668B0 PC1.1 0x00559D00 PC1.0 0x0055A350 XB1.0 ?.
    TESWorldSpace* GetLocationWorld(Actor* apActor);
    // Radius of the package location or target.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005660E0 XB1.2.1 ? PC1.2 0x00566050 PC1.1 0x00559C00 PC1.0 0x0055A250 XB1.0 ?.
    bool IsNeverToRun();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00566380 XB1.2.1 0x822BE930 PC1.2 0x005662F0 PC1.1 0x0055BBD0 PC1.0 0x0055C220 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005664D0 XB1.2.1 0x822BEC38 PC1.2 0x00566440 PC1.1 0x00559AD0 PC1.0 0x0055A120 XB1.0 ?.
    virtual void Save();                                  // 09
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005667F0 XB1.2.1 0x822BF168 PC1.2 0x00566760 PC1.1 0x00559B30 PC1.0 0x0055A180 XB1.0 ?.
    virtual void InitItem();                             // 1B
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00567D20 XB1.2.1 0x822C1938 PC1.2 0x00567C90 PC1.1 0x0055B020 PC1.0 0x0055B670 XB1.0 ?.
    virtual UInt16 GetSaveSize();                           // 37
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00567E00 XB1.2.1 0x822C1A40 PC1.2 0x00567D70 PC1.1 0x0055B0E0 PC1.0 0x0055B730 XB1.0 ?.
    virtual void SaveGame();                                // 38
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00567F70 XB1.2.1 0x822C1BD0 PC1.2 0x00567EE0 PC1.1 0x0055B260 PC1.0 0x0055B8B0 XB1.0 ?.
    virtual void LoadGame();                                // 39
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005660F0 XB1.2.1 0x822C1E00 PC1.2 0x00566060 PC1.1 0x0055B520 PC1.0 0x0055BB70 XB1.0 ?.
    virtual void InitLoadGame();                            // 3A
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00566110 XB1.2.1 0x822C1E80 PC1.2 0x00566080 PC1.1 0x0055B540 PC1.0 0x0055BB90 XB1.0 ?.
    virtual void LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00566400 XB1.2.1 0x822BEA58 PC1.2 0x00566370 PC1.1 0x005599F0 PC1.0 0x0055A040 XB1.0 ?.
    virtual bool Compare(TESForm* form);                    // 2E
    // FUNCTION PC1.2.1 0x00568E10 XB1.2.1 0x822BE2E0 PC1.2 0x00568D80 PC1.1 0x0055C4C0 PC1.0 0x0055CB10 XB1.0 ?.
    TESPackage();
    // FUNCTION PC1.2.1 0x00568640 XB1.2.1 0x822BE3B0 PC1.2 0x005685B0 PC1.1 0x0055C580 PC1.0 0x0055CBD0 XB1.0 ?.
    virtual ~TESPackage();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005672A0 XB1.2.1 0x822C0690 PC1.2 0x00567210 PC1.1 0x0055A600 PC1.0 0x0055AC50 XB1.0 ?.
    void CalculateProcedureType();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005661E0 XB1.2.1 0x822BE568 PC1.2 0x00566150 PC1.1 0x0055BA40 PC1.0 0x0055C090 XB1.0 ?.
    void SetPackType(PTYPE aeType);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00565E00 XB1.2.1 0x822BE730 PC1.2 0x00565D70 PC1.1 0x00559790 PC1.0 0x00559DE0 XB1.0 ?.
    void SetPackageLocation(PackageLocation* apPackLoc);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00565EC0 XB1.2.1 0x822BE7E8 PC1.2 0x00565E30 PC1.1 0x00559840 PC1.0 0x00559E90 XB1.0 ?.
    void SetPackageTarget(PackageTarget* apPackTarg);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00566830 XB1.2.1 ? PC1.2 0x005667A0 PC1.1 0x00559B80 PC1.0 0x0055A1D0 XB1.0 ?.
    void SetIsCreated(bool abVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005668E0 XB1.2.1 0x822BF2D8 PC1.2 0x00566850 PC1.1 0x00559C90 PC1.0 0x0055A2E0 XB1.0 ?.
    void SetWaiting(bool abVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00566DC0 XB1.2.1 0x822BFAA8 PC1.2 0x00566D30 PC1.1 0x0055A170 PC1.0 0x0055A7C0 XB1.0 ?.
    bool IsActorAtLocation(Actor* apActor, bool bignoredistance, float afOtherRadius);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00566D00 XB1.2.1 0x822BF978 PC1.2 0x00566C70 PC1.1 0x0055A0B0 PC1.0 0x0055A700 XB1.0 ?.
    TESObjectREFR* GetLocationReference(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00566DB0 XB1.2.1 0x822BFA70 PC1.2 0x00566D20 PC1.1 0x0055A160 PC1.0 0x0055A7B0 XB1.0 ?.
    UInt32 GetLocationRadius();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00567CA0 XB1.2.1 0x822C1870 PC1.2 0x00567C10 PC1.1 0x0055AFA0 PC1.0 0x0055B5F0 XB1.0 ?.
    bool IsTargetAnActor();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00568BB0 XB1.2.1 0x822C0CD0 PC1.2 0x00568B20 PC1.1 0x0055C2C0 PC1.0 0x0055C910 XB1.0 ?.
    void SetEscortTargetForPackage(Actor* apActor);
    // Position of the package location.
    // Tests package flag 10.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00565DF0 XB1.2.1 ? PC1.2 0x00565D60 PC1.1 0x00559780 PC1.0 0x00559DD0 XB1.0 ?.
    bool GetOncePerDay();
    // Tests package flag 5.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00565DD0 XB1.2.1 ? PC1.2 0x00565D40 PC1.1 0x00559760 PC1.0 0x00559DB0 XB1.0 ?.
    bool GetLockDoorsAtLocation();
    // Tests package flag 8.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00565DE0 XB1.2.1 ? PC1.2 0x00565D50 PC1.1 0x00559770 PC1.0 0x00559DC0 XB1.0 ?.
    bool GetUnlockDoorsAtLocation();
    // Package flag getters. Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00565DA0 XB1.2.1 ? PC1.2 0x00565D10 PC1.1 0x00559730 PC1.0 0x00559D80 XB1.0 ?.
    bool GetUnlockDoorsAtStart();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00565DB0 XB1.2.1 ? PC1.2 0x00565D20 PC1.1 0x00559740 PC1.0 0x00559D90 XB1.0 ?.
    bool GetLockDoorsAtEnd();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00565DC0 XB1.2.1 ? PC1.2 0x00565D30 PC1.1 0x00559750 PC1.0 0x00559DA0 XB1.0 ?.
    bool GetUnlockDoorsAtEnd();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005660B0 XB1.2.1 ? PC1.2 0x00566020 PC1.1 0x00559BC0 PC1.0 0x0055A210 XB1.0 ?.
    bool IsScriptPackage();
    // Sets or clears package flag 0x4000.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005660C0 XB1.2.1 ? PC1.2 0x00566030 PC1.1 0x00559BD0 PC1.0 0x0055A220 XB1.0 ?.
    void SetScriptPackage(bool abVal);
    // Shares its code with other bit 3 getters.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BF150 XB1.2.1 ? PC1.2 0x00565D00 PC1.1 0x00559720 PC1.0 0x00559D70 XB1.0 ?.
    bool GetLockDoorsAtStart();
    // Name src: OR PDB. Args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00565F80 XB1.2.1 ? PC1.2 0x00565EF0 PC1.1 0x005598F0 PC1.0 0x00559F40 XB1.0 ?.
    void SetPackageSchedule(PackageSchedule* newTime);
    // Whether the schedule day of the week matches today (or yesterday).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00567C00 XB1.2.1 0x822C1700 PC1.2 0x00567B70 PC1.1 0x0055AF00 PC1.0 0x0055B550 XB1.0 ?.
    bool IsitDayofTheWeek(bool bTestPreviousDay);
    // Orders two schedules field by field (month, date, day of week, time); -1 fields are wildcards sorting last.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00567B80 XB1.2.1 ? PC1.2 0x00567AF0 PC1.1 0x0055AE80 PC1.0 0x0055B4D0 XB1.0 ?.
    SInt32 ComparePackageSchedule(PackageSchedule* apSchedule);
    // Process state query of an actor: whether it has completed its package.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00567280 XB1.2.1 ? PC1.2 0x005671F0 PC1.1 0x0055A5E0 PC1.0 0x0055AC30 XB1.0 ?.
    bool HasActorCompletedPackage(Actor* apActor);
    // Name src: OR PDB. Args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00566010 XB1.2.1 ? PC1.2 0x00565F80 PC1.1 0x00559970 PC1.0 0x00559FC0 XB1.0 ?.
    void SetPackageConditions(TESCondition* newConditions);

    PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE; // 18. Name src: OR PDB
protected:
    union
    {
        PACKAGE_DATA PackData;            // 1C. Name src: OR PDB
        struct
        {
            UInt32 packageFlagBits0 : 11;  // Name src: inferred
            UInt32 bIsCreated : 1;  // Name src: inferred
            UInt32 packageFlagBits12 : 20;  // Name src: inferred
        };
    };
protected:
    PackageLocation* pPackLoc;      // 24. Name src: OR PDB
    PackageTarget* pPackTarg;          // 28. Name src: OR PDB
    PackageSchedule packSched;               // 2C. Name src: OR PDB
    TESCondition packConditions;        // 34. Name src: OR PDB
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00568370 XB1.2.1 0x822C21E8 PC1.2 0x005682E0 PC1.1 0x0055B6F0 PC1.0 0x0055BD40 XB1.0 ?.
    static bool FormMatchesPackageObjectType(TESForm* apForm, PACKAGE_OBJECT_TYPE aeType);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00568240 XB1.2.1 0x822C1F20 PC1.2 0x005681B0 PC1.1 0x0055B5C0 PC1.0 0x0055BC10 XB1.0 ?.
    static PACKAGE_OBJECT_TYPE GetObjectTypeFromForm(TESForm* apForm);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00566B30 XB1.2.1 0x822BF698 PC1.2 0x00566AA0 PC1.1 0x00559EF0 PC1.0 0x0055A540 XB1.0 ?.
    const NiPoint3 GetLocationCoord(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005677B0 XB1.2.1 0x822C11C0 PC1.2 0x00567720 PC1.1 0x0055AAF0 PC1.0 0x0055B140 XB1.0 ?.
    float GetRadiusofPackage(Actor* apActor, SInt32 aType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetPackageFlags() { return PackData.iPackFlags; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00567730 XB1.2.1 ? PC1.2 0x005676A0 PC1.1 0x0055AA70 PC1.0 0x0055B0C0 XB1.0 ?.
    static bool EvaluateEscortReference(TESObjectREFR* apRef, intptr_t aiEnumData);
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESCondition* GetPackageConditions() { return &packConditions; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    PackageSchedule* GetPackageSchedule() { return &packSched; }
};

#endif
