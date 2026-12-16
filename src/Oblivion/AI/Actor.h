// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/Actor.h).
#ifndef TESSHARED_ACTOR_H
#define TESSHARED_ACTOR_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/ActorValue.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/CombatFormulas.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Magic/MagicSystem.h"
#include "Oblivion/AI/ModifierList.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/BipedAnimDef.h"
#include "TESShared/TESobjectweapdef.h"
#include "TESShared/TESNPCDef.h"
#include "TESShared/TESSkillDef.h"

// Enum src: OR PDB
// Type location src: inferred.
enum ACTOR_TYPE
{
    ACTOR_TYPE_CREATURE = 0,
    ACTOR_TYPE_NPC = 1,
    ACTOR_TYPE_PC = 2,
};

// Enum src: OR PDB
// Type location src: inferred.
enum ACTOR_SEGMENT_INVIEW
{
    ACTOR_SEGMENT_INVIEW_BOTTOM = 0,
    ACTOR_SEGMENT_INVIEW_MIDDLE = 1,
    ACTOR_SEGMENT_INVIEW_TOP = 2,
    ACTOR_SEGMENT_INVIEW_NONE = 3,
};

// Enum src: OR PDB
// Type location src: inferred.
enum ACTION_FLAGS
{
    ACTION_NORMAL = 0,
    ACTION_START = 1,
};

enum MATERIAL_TYPE : int;
class TESSkill;
class TESClass;
class ArrowProjectile;
class TESObjectBOOK;
class SpellItem;
class TESGameSoundHandle;
class AlchemyItem;
class Actor;
class TESCombatStyle;
class Creature;
class BirthSign;
class Character;
class TESBoundObject;
class TESPackage;
class TrespassPackage;
class BSFaceGenAnimationData;

class FurnitureMark;

class DialogueResponse;
class Crime;
class TESRace;

// Returns the level of a base form (TESActorBaseData).
// Name src: inferred.
// FUNCTION PC1.2.1 0x00468A10 XB1.2.1 ? PC1.2 0x004688C0 PC1.1 0x00462670 PC1.0 0x004626B0 XB1.0 ?.
UInt16 GetBaseLevel(TESForm* form);
// Clears the hotkeys whose item or spell the player no longer has.

// Starts combat between two actors.

// Name src: inferred.
// FUNCTION PC1.2.1 0x00616530 XB1.2.1 0x823B6500 PC1.2 0x006162B0 PC1.1 0x0060B470 PC1.0 0x0060B600 XB1.0 ?.
void SpeakCombatTopic(TESGameSoundHandle** appHandle, Actor* apActor, Actor* apTarget, UInt32 aiDialogueTopic, bool abInterrupt);

// Fades the geometry under a node.

// Shows a message in the HUD message queue.

// Scales a value by a level.
// Computes two values from three actor values.

class Actor;
class CombatController;
class SpectatorEvent;
class PlayerCharacter;
class TESActorBase;

// Returns the reach for the given base distance.
// GLOBAL PC1.2.1 0x00B36F20 XB1.2.1 ? PC1.2 0x00B36F20 PC1.1 0x00AF61B0 PC1.0 0x00ADD338 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatDistance;
// GLOBAL PC1.2.1 0x00A31E2C XB1.2.1 0x820BD5A0 PC1.2 0x00A31E54 PC1.1 0x00A12D40 PC1.0 0x00A01EF8 XB1.0 ?. Name src: inferred
extern const float g_fTriPointDrawSize;
class Setting;
template <class T> class SettingT;
class GameSettingCollection;
// GLOBAL PC1.2.1 0x00B3A4F8 XB1.2.1 ? PC1.2 0x00B3A4F8 PC1.1 0x00AFA384 PC1.0 0x00AE1058 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iSkillApprenticeMin;
// GLOBAL PC1.2.1 0x00B3A500 XB1.2.1 ? PC1.2 0x00B3A500 PC1.1 0x00AFA338 PC1.0 0x00AE1098 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iSkillJourneymanMin;
// GLOBAL PC1.2.1 0x00B3A508 XB1.2.1 ? PC1.2 0x00B3A508 PC1.1 0x00AFA394 PC1.0 0x00AE1078 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iSkillExpertMin;
// GLOBAL PC1.2.1 0x00B3A510 XB1.2.1 ? PC1.2 0x00B3A510 PC1.1 0x00AFA3AC PC1.0 0x00AE1090 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iSkillMasterMin;
// Percent chance checked by Actor::CheckBlockStagger.
// GLOBAL PC1.2.1 0x00B37238 XB1.2.1 0x82A72204 PC1.2 0x00B37238 PC1.1 0x00AF6010 PC1.0 0x00ADD198 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iPerkBlockStaggerChance;
// Returns the mastery level (0 novice to 4 master) of a skill value.
namespace SkillLevel
{
    // GLOBAL PC1.2.1 0x00B12B38 XB1.2.1 ? PC1.2 0x00B12B38 PC1.1 0x00AD3780 PC1.0 0x00ABE190 XB1.0 ?. Name src: OR PDB
    extern SettingT<GameSettingCollection>* pGameSettings[5];
    Value GetSkillLevel(SInt32 value);
    const char* GetSkillLevelName(Value aeLevel);
}

// Fatigue drain factor for an encumbrance ratio.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00547F40 XB1.2.1 ? PC1.2 0x00548000 PC1.1 0x0053BDC0 PC1.0 0x0053C440 XB1.0 ?.
float CalcFatigueRun(float afRatio);

// Magicka regeneration rate.

// GLOBAL PC1.2.1 0x00B36E90 XB1.2.1 ? PC1.2 0x00B36E90 PC1.1 0x00AF6400 PC1.0 0x00ADD588 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fHandReachMult;

// Names of the actor values past the attributes and skills.
extern const char* g_actorValueNames[0x20];

// Name of an actor value.

// GLOBAL PC1.2.1 0x00B333C4 XB1.2.1 0x82AF112C PC1.2 0x00B333C4 PC1.1 0x00AEAAE4 PC1.0 0x00AD51D4 XB1.0 ?. Name src: OR PDB
extern PlayerCharacter* pPlayer;

// Disposition change towards another actor.
// Type location src: inferred.
// CLASS DispositionModifier. Name src: OR PDB
struct DispositionModifier
{
    SInt32 modifieramount;                   // 00. Name src: OR PDB
    Actor* pactormodified;                  // 04. Name src: OR PDB
};

// Base of characters and creatures. Slot names follow xOBSE (obse/GameObjects.h).

// Greater power on cooldown.
// Type location src: inferred.
// CLASS CastPowerItem. Name src: OR PDB
struct CastPowerItem
{
    class SpellItem* pPower;            // 00. Name src: OR PDB
    float fTimeRemaining;               // 04. Name src: OR PDB
};

// CLASS Actor. Name src: EXE
// Enum src: OR PDB.
// Type location src: inferred.
enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2,
    ACTOR_LIFE_STATE_UNCONSCIOUS = 3,
    ACTOR_LIFE_STATE_REANIMATE = 4,
    ACTOR_LIFE_STATE_RESTRAINED = 5,
    ACTOR_LIFE_STATE_ESSENTIAL_DOWN = 6,
};

// Type location src: OR PDB.
class Actor : public MobileObject, public MagicCaster, public MagicTarget
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class CombatController;
    friend class HighProcess;
    friend class ArrowProjectile;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005FA0A0 XB1.2.1 0x82394A60 PC1.2 0x005F9EE0 PC1.1 0x005E4AA0 PC1.0 0x005E4C00 XB1.0 ?.
    bool IsLocationSafe(NiPoint3& aLocation);
    // GLOBAL PC1.2.1 0x00B3B77C XB1.2.1 0x82AF15D4 PC1.2 0x00B3B77C PC1.1 0x00AFD308 PC1.0 0x00AE3D08 XB1.0 ?. Name src: OR PDB
    static bool bAllPointsVisible;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E04E0 XB1.2.1 ? PC1.2 0x005E02D0 PC1.1 0x005D2270 PC1.0 0x005D2400 XB1.0 ?.
    bool IsPc();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0260 XB1.2.1 ? PC1.2 0x005E0050 PC1.1 0x005D1D10 PC1.0 0x005D1EA0 XB1.0 ?.
    bool HasEditorLocation();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F9200 XB1.2.1 0x823919B0 PC1.2 0x005F9040 PC1.1 0x005E44D0 PC1.0 0x005E4630 XB1.0 ?.
    void MoveActorAndFollowers(TESObjectREFR* apMarker);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1860 XB1.2.1 0x82395600 PC1.2 0x005E16C0 PC1.1 0x005D6260 PC1.0 0x005D6380 XB1.0 ?.
    virtual TESObjectREFR* GetCasterStatsObject();                                            // 5C:08 caster reference
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F3E00 XB1.2.1 0x82378598 PC1.2 0x005F3C40 PC1.1 0x005E7F40 PC1.0 0x005E8030 XB1.0 ?.
    virtual void StartCast();                                // 5C:05
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F44A0 XB1.2.1 0x82379640 PC1.2 0x005F42E0 PC1.1 0x005E8580 PC1.0 0x005E8670 XB1.0 ?.
    virtual bool CheckCast(MagicItem* apSpell, float* afEffectStrength, MagicItem::CannotCastReason* apReason, bool abUseBaseMagicka); // 5C:07
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E51B0 XB1.2.1 0x823791F8 PC1.2 0x005E5010 PC1.1 0x005D37F0 PC1.0 0x005D3980 XB1.0 ?.
    virtual void CastAbility(SpellItem* spell, bool arg);              // 5C:00
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E51E0 XB1.2.1 0x82379238 PC1.2 0x005E5040 PC1.1 0x005D3820 PC1.0 0x005D39B0 XB1.0 ?.
    virtual void TransferDisease(SpellItem* spell, MagicTarget* target, bool abLoadCast); // 5C:01
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5400 XB1.2.1 0x823795B0 PC1.2 0x005E5260 PC1.1 0x005D3A20 PC1.0 0x005D3BB0 XB1.0 ?.
    virtual MagicItem* GetCurrentSpell();                            // 5C:0C
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5420 XB1.2.1 0x823795D8 PC1.2 0x005E5280 PC1.1 0x005D3A40 PC1.0 0x005D3BD0 XB1.0 ?.
    virtual void SetCurrentSpell(MagicItem* item);                   // 5C:0D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5440 XB1.2.1 0x823795F8 PC1.2 0x005E52A0 PC1.1 0x005D3A60 PC1.0 0x005D3BF0 XB1.0 ?.
    virtual MagicTarget* GetDesiredTarget();                                  // 5C:0E
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5460 XB1.2.1 0x82379620 PC1.2 0x005E52C0 PC1.1 0x005D3A80 PC1.0 0x005D3C10 XB1.0 ?.
    virtual void SetDesiredTarget(MagicTarget* target);                       // 5C:0F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5220 XB1.2.1 0x82379278 PC1.2 0x005E5080 PC1.1 0x005D3850 PC1.0 0x005D39E0 XB1.0 ?.
    virtual BSSimpleList<ActiveEffect*>* GetActiveEffectList();          // 68:02
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1870 XB1.2.1 0x823955F8 PC1.2 0x005E16D0 PC1.1 0x005D6270 PC1.0 0x005D6390 XB1.0 ?.
    virtual TESObjectREFR* GetTargetStatsObject();                       // 68:01 target reference
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005EDC40 XB1.2.1 0x823789C8 PC1.2 0x005EDA80 PC1.1 0x005D9D90 PC1.0 0x005D9EB0 XB1.0 ?.
    virtual NiNode* GetMagicNode();                         // 5C:09
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5240 XB1.2.1 0x823792A0 PC1.2 0x005E50A0 PC1.1 0x005D3870 PC1.0 0x005D3A00 XB1.0 ?.
    virtual float CheckResistance(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect); // 68:08
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E54A0 XB1.2.1 0x82379F38 PC1.2 0x005E5300 PC1.1 0x005D3AC0 PC1.0 0x005D3C50 XB1.0 ?.
    virtual bool CheckAbsorb(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect, bool abReducedChance); // 68:09
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5520 XB1.2.1 0x8237A058 PC1.2 0x005E5380 PC1.1 0x005D3B40 PC1.0 0x005D3CD0 XB1.0 ?.
    virtual bool CheckReflect(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect); // 68:0A
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005EE3A0 XB1.2.1 0x823852B0 PC1.2 0x005EE1E0 PC1.1 0x005DA7A0 PC1.0 0x005DA8C0 XB1.0 ?.
    virtual bool AddTarget(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect, bool abAreaTarget); // 68:00
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005EE510 XB1.2.1 0x823854F8 PC1.2 0x005EE350 PC1.1 0x005E2490 PC1.0 0x005E25B0 XB1.0 ?.
    virtual void EffectAdded(ActiveEffect* apEffect);                    // 68:04
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6570 XB1.2.1 0x82385720 PC1.2 0x005E63C0 PC1.1 0x005D4370 PC1.0 0x005D44F0 XB1.0 ?.
    virtual void EffectRemoved(ActiveEffect* apEffect);                  // 68:05
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0C20 XB1.2.1 0x82385840 PC1.2 0x005E0A10 PC1.1 0x005D4450 PC1.0 0x005D45D0 XB1.0 ?.
    virtual void EffectReflected(MagicCaster* apCaster, ActiveEffect* apEffect); // 68:06
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0B70 XB1.2.1 0x82385780 PC1.2 0x005E0960 PC1.1 0x005D43B0 PC1.0 0x005D4530 XB1.0 ?.
    virtual void EffectAbsorbed(MagicCaster* apCaster, ActiveEffect* apEffect);  // 68:07
    // Tests the NPC class.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6C60 XB1.2.1 0x8238A440 PC1.2 0x005E6AB0 PC1.1 0x005D4A20 PC1.0 0x005D4BA0 XB1.0 ?.
    bool IsActoraGuard();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E7C30 XB1.2.1 0x8238DDA8 PC1.2 0x005E7A80 PC1.1 0x005D5190 PC1.0 0x005D52E0 XB1.0 ?.
    void WaitforPlayerAtJailMarker(TESObjectREFR* apMarker, bool abResetPackage);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4920 XB1.2.1 0x823757C8 PC1.2 0x005E4780 PC1.1 0x005D92C0 PC1.0 0x005D93E0 XB1.0 ?.
    void CheckStaffEnchantment(ItemChange* apStaffItem);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F5050 XB1.2.1 0x8237AE38 PC1.2 0x005F4E90 PC1.1 0x005E9310 PC1.0 0x005E9400 XB1.0 ?.
    ANIM_GROUP_ENUM Dodge(UInt8 aeDirection);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F11F0 XB1.2.1 0x823944F0 PC1.2 0x005F1030 PC1.1 0x005DDE20 PC1.0 0x005DDF40 XB1.0 ?.
    void GetEyeVector(NiPoint3& aOrigin, NiPoint3& aDirection);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E3590 XB1.2.1 0x8236C328 PC1.2 0x005E33F0 PC1.1 0x005D25E0 PC1.0 0x005D2770 XB1.0 ?.
    float GetWalkSpeed();
    // Remaining carry capacity, clamped at zero.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E3500 XB1.2.1 0x8236C280 PC1.2 0x005E3360 PC1.1 0x005D2560 PC1.0 0x005D26F0 XB1.0 ?.
    float GetEquippedEncumbrance();
    // Movement speed rate, capped by the followed leader.
    // Swim speed, capped by the followed leader.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E3AD0 XB1.2.1 0x8236CA58 PC1.2 0x005E3930 PC1.1 0x005D2AE0 PC1.0 0x005D2C70 XB1.0 ?.
    float Actor::GetSwimRunSpeed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6BC0 XB1.2.1 0x82389D50 PC1.2 0x005E6A10 PC1.1 0x005D4970 PC1.0 0x005D4AF0 XB1.0 ?.
    bool IsWaiting();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E7BE0 XB1.2.1 0x8238DCF8 PC1.2 0x005E7A30 PC1.1 0x005DBA10 PC1.0 0x005DBB30 XB1.0 ?.
    void AlertAccompanyToPackageChange();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F70F0 XB1.2.1 0x82386218 PC1.2 0x005F6F30 PC1.1 0x005EB670 PC1.0 0x005EB760 XB1.0 ?.
    virtual float VoiceSoundFunction(TESTopic* apTopic, Actor* apTarget, bool abPlayerhead,
                                     bool abNeverSubtitle, bool abForceCorrectDuration);
    // Applies health damage.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006005F0 XB1.2.1 0x82382308 PC1.2 0x00600430 PC1.1 0x005E9610 PC1.0 0x005E9700 XB1.0 ?.
    void Kill(Actor* apAttacker, float afDamage);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E8EC0 XB1.2.1 ? PC1.2 0x005E8D10 PC1.1 0x005D56E0 PC1.0 0x005D5830 XB1.0 ?.
    void SetGhost(bool abGhost);
    // Used by TESNPC::Activate. Names unknown.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6BA0 XB1.2.1 0x82389D28 PC1.2 0x005E69F0 PC1.1 0x005D4950 PC1.0 0x005D4AD0 XB1.0 ?.
    bool IsAlarmed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFightingOrAlarmed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0DC0 XB1.2.1 ? PC1.2 0x005E0BB0 PC1.1 0x005D4660 PC1.0 0x005D47E0 XB1.0 ?.
    ACTOR_LIFE_STATE GetLifeState();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsUnConscious() { return GetLifeState() == ACTOR_LIFE_STATE_UNCONSCIOUS; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsReanimated() { return GetLifeState() == ACTOR_LIFE_STATE_REANIMATE; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsRestrained() { return GetLifeState() == ACTOR_LIFE_STATE_RESTRAINED; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005ED5A0 XB1.2.1 0x82375928 PC1.2 0x005ED3E0 PC1.1 0x005D9390 PC1.0 0x005D94B0 XB1.0 ?.
    void StartStaffCast(ItemChange* apStaffItem);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F7900 XB1.2.1 0x82387C88 PC1.2 0x005F7740 PC1.1 0x005EBD80 PC1.0 0x005EBE70 XB1.0 ?.
    bool ShouldRotateToTrack(TESObjectREFR* pRef);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6CD0 XB1.2.1 0x8238A4B0 PC1.2 0x005E6B20 PC1.1 0x005D4A90 PC1.0 0x005D4C10 XB1.0 ?.
    bool IsFleeing(bool abFleePack);
protected:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5640 XB1.2.1 0x8237A660 PC1.2 0x005E5490 PC1.1 0x005D9E20 PC1.0 0x005D9F40 XB1.0 ?.
    bool IsAttacking();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5670 XB1.2.1 0x8237AA70 PC1.2 0x005E54C0 PC1.1 0x005D9E50 PC1.0 0x005D9F70 XB1.0 ?.
    bool GetBlocked();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F9620 XB1.2.1 0x82393978 PC1.2 0x005F9460 PC1.1 0x005EDBC0 PC1.0 0x005EDCB0 XB1.0 ?.
    bool ObjectHit();
    // Swing feedback for a hit on an object.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x005F05F0 XB1.2.1 0x823916E0 PC1.2 0x005F0430 PC1.1 0x005DD030 PC1.0 0x005DD150 XB1.0 ?.
    void FakeWeaponHitSound(NiPoint3 akPos, TESObjectREFR* apTarget, class bhkRigidBody* apObject, enum MATERIAL_TYPE aeMaterial);
public:
    // Point at weapon reach in front of the weapon node.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6A40 XB1.2.1 0x82389288 PC1.2 0x005E6890 PC1.1 0x005DAB60 PC1.0 0x005DAC80 XB1.0 ?.
    NiPoint3 GetWeaponPosition();
    // Equipped armor hit by an attack.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5A00 XB1.2.1 0x82381CF8 PC1.2 0x005E5850 PC1.1 0x005D9F50 PC1.0 0x005DA070 XB1.0 ?.
    ItemChange* GetRandomWornArmor();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4330 XB1.2.1 0x82374BA8 PC1.2 0x005E4190 PC1.1 0x005D31F0 PC1.0 0x005D3380 XB1.0 ?.
    ItemChange* GetArmorBeingWorn(BIPED_OBJECT auiSlot);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F0EE0 XB1.2.1 0x82393030 PC1.2 0x005F0D20 PC1.1 0x005DD8B0 PC1.0 0x005DD9D0 XB1.0 ?.
    void DoWeaponKillForce(Actor* target, float damage);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F4FD0 XB1.2.1 0x8237AD80 PC1.2 0x005F4E10 PC1.1 0x005E92A0 PC1.0 0x005E9390 XB1.0 ?.
    void Stagger();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4A80 XB1.2.1 0x823764C0 PC1.2 0x005E48E0 PC1.1 0x005D94F0 PC1.0 0x005D9610 XB1.0 ?.
    ItemChange* CanBeDisarmed();
    // Sets the base's combat style, clearing it for the default style.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0FB0 XB1.2.1 ? PC1.2 0x005E0DA0 PC1.1 0x005D4EB0 PC1.0 0x005D5030 XB1.0 ?.
    void SetCombatStyle(TESCombatStyle* apCombatStyle);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F3C30 XB1.2.1 0x82376BA0 PC1.2 0x005F3A70 PC1.1 0x005E7880 PC1.0 0x005E7970 XB1.0 ?.
    bool CheckBlockStagger();
protected:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x005F4E10 XB1.2.1 0x8237AAD0 PC1.2 0x005F4C50 PC1.1 0x005E90F0 PC1.0 0x005E91E0 XB1.0 ?.
    void BlockHit(bool arg);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005FC2B0 XB1.2.1 0x823768D0 PC1.2 0x005FC0F0 PC1.1 0x005EEEB0 PC1.0 0x005EEFA0 XB1.0 ?.
    bool CheckBlockDisarm(Actor* apAttacker);
    // Barter price multipliers against a vendor.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E11A0 XB1.2.1 0x8238D4C0 PC1.2 0x005E0F90 PC1.1 0x005D50E0 PC1.0 0x005D5230 XB1.0 ?.
    float GetSellValuePercentage(Actor* apVendor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1200 XB1.2.1 0x8238D600 PC1.2 0x005E0FF0 PC1.1 0x005D5130 PC1.0 0x005D5280 XB1.0 ?.
    float GetBuyValuePercentage(Actor* apVendor);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F4F00 XB1.2.1 0x8237AC58 PC1.2 0x005F4D40 PC1.1 0x005E91E0 PC1.0 0x005E92D0 XB1.0 ?.
    void Recoil();
public:
    // Game feel: the weapon sweep recoils a blade that hit a wall.
    void GameFeelRecoil() { Recoil(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0F30 XB1.2.1 0x8238B9D0 PC1.2 0x005E0D20 PC1.1 0x005D4DD0 PC1.0 0x005D4F50 XB1.0 ?.
    bool IsSleeping();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E04C0 XB1.2.1 ? PC1.2 0x005E02B0 PC1.1 0x005D21A0 PC1.0 0x005D2330 XB1.0 ?.
    bool IsVampire();
    // Whether the base form is a creature.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E3270 XB1.2.1 ? PC1.2 0x005E30D0 PC1.1 0x005D21C0 PC1.0 0x005D2350 XB1.0 ?.
    bool IsCreature();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0380 XB1.2.1 ? PC1.2 0x005E0170 PC1.1 0x005D1EA0 PC1.0 0x005D2030 XB1.0 ?.
    TESPackage* GetCurrentPackage();
    // Package the actor's AI picks.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0330 XB1.2.1 ? PC1.2 0x005E0120 PC1.1 0x005D1E30 PC1.0 0x005D1FC0 XB1.0 ?.
    TESPackage* GetPackage();
    // The process's current package, without the running-package override.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E03A0 XB1.2.1 0x82367880 PC1.2 0x005E0190 PC1.1 0x005D1EC0 PC1.0 0x005D2050 XB1.0 ?.
    TESPackage* GetPackageSetAsPcurrent();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2DD0 XB1.2.1 ? PC1.2 0x005E2C30 PC1.1 0x005D1E70 PC1.0 0x005D2000 XB1.0 ?.
    TESPackage* GetCurrentEditorPackage();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4010 XB1.2.1 0x82370CD8 PC1.2 0x005E3E70 PC1.1 0x005D2EB0 PC1.0 0x005D3040 XB1.0 ?.
    void CheckDrainFatigueAttacking(bool abPowerAttack);
    // Whether the current package allows services and the base actor offers 0x10000.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E8890 XB1.2.1 ? PC1.2 0x005E86E0 PC1.1 0x005D5280 PC1.0 0x005D53D0 XB1.0 ?.
    bool GetOfferRecharge();
    // Whether the actor's combat target is in another worldspace or cell.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E12E0 XB1.2.1 ? PC1.2 0x005E10E0 PC1.1 0x005D5C00 PC1.0 0x005D5D50 XB1.0 ?.
    bool PathFindImmediate();
    // Whether the actor cannot path between two road points.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0710 XB1.2.1 ? PC1.2 0x005E0500 PC1.1 0x005D24E0 PC1.0 0x005D2670 XB1.0 ?.
    bool IsBadConnection(class TESPathGridPoint* apPoint1, class TESPathGridPoint* apPoint2);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6C10 XB1.2.1 0x8238A378 PC1.2 0x005E6A60 PC1.1 0x005D49C0 PC1.0 0x005D4B40 XB1.0 ?.
    bool IsInDialoguewithPlayer();
    // Whether the base form is an NPC.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E32D0 XB1.2.1 ? PC1.2 0x005E3130 PC1.1 0x005D2200 PC1.0 0x005D2390 XB1.0 ?.
    bool IsNpc();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6B40 XB1.2.1 0x82389C78 PC1.2 0x005E6990 PC1.1 0x005D48F0 PC1.0 0x005D4A70 XB1.0 ?.
    bool IsinDialogue();
    // Gives the actor a created package of type 0x1F at apTarget.
    // Whether the actor and the other actor are on the same side.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E9D40 XB1.2.1 0x82394678 PC1.2 0x005E9B90 PC1.1 0x005D5C90 PC1.0 0x005D5DE0 XB1.0 ?.
    bool ShouldHelpInAFight(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1D30 XB1.2.1 ? PC1.2 0x005E1B90 PC1.1 0x005D66C0 PC1.0 0x005D67E0 XB1.0 ?.
    bool GetEssential();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E8EB0 XB1.2.1 ? PC1.2 0x005E8D00 PC1.1 0x005D56D0 PC1.0 0x005D5820 XB1.0 ?.
    bool GetGhost();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F8460 XB1.2.1 0x8238DB18 PC1.2 0x005F82A0 PC1.1 0x005EC730 PC1.0 0x005EC820 XB1.0 ?.
    void StopAttack();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005EAE10 XB1.2.1 0x823678A0 PC1.2 0x005EAC50 PC1.1 0x005D7B80 PC1.0 0x005D7CA0 XB1.0 ?.
    TESObjectREFR* GetCurrentTarget();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F01B0 XB1.2.1 0x8238BB30 PC1.2 0x005EFFF0 PC1.1 0x005E3F00 PC1.0 0x005E4060 XB1.0 ?.
    void ForceIdleAnimation();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005EDA20 XB1.2.1 0x82377860 PC1.2 0x005ED860 PC1.1 0x005E1150 PC1.0 0x005E1270 XB1.0 ?.
    void CastPermanentMagic(bool abWornEnchantmentsOnly);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F1590 XB1.2.1 0x82364DD8 PC1.2 0x005F13D0 PC1.1 0x005DE580 PC1.0 0x005DE6A0 XB1.0 ?.
    void PutCreatedPackage(TESPackage* apPack, bool abTempPack, bool abIsaCreatedPackage);
    // Checks an actor value of the actor.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E01B0 XB1.2.1 ? PC1.2 0x005DFFA0 PC1.1 0x005D1C10 PC1.0 0x005D1DA0 XB1.0 ?.
    bool CheckBreathTimer();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F85E0 XB1.2.1 0x8238EE40 PC1.2 0x005F8420 PC1.1 0x005E4240 PC1.0 0x005E43A0 XB1.0 ?.
    virtual void Revert(UInt32 arg);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E83A0 XB1.2.1 0x8238F140 PC1.2 0x005E81F0 PC1.1 0x005DC0D0 PC1.0 0x005DC1F0 XB1.0 ?.
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F0410 XB1.2.1 0x823901E0 PC1.2 0x005F0250 PC1.1 0x005DC6C0 PC1.0 0x005DC7E0 XB1.0 ?.
    void GetOffHorseQuick();
    // Brings the actor's horse along to a target behind doors.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F0810 XB1.2.1 0x82392258 PC1.2 0x005F0650 PC1.1 0x005DD230 PC1.0 0x005DD350 XB1.0 ?.
    void PlaceHorseAtMarker(TESObjectREFR* apRef, float& ftotaldist, NiPoint3 point);
    // Cell the actor is persistent in, when it is a worldspace cell.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1FD0 XB1.2.1 ? PC1.2 0x005E1E30 PC1.1 0x005D6AA0 PC1.0 0x005D6BC0 XB1.0 ?.
    UInt16 GetLevel();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1F60 XB1.2.1 ? PC1.2 0x005E1DC0 PC1.1 0x005D1C80 PC1.0 0x005D1E10 XB1.0 ?.
    TESObjectCELL* GetEditorLocationInteriorCell();
protected:
    // Clears the greater power cooldowns.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E7B90 XB1.2.1 ? PC1.2 0x005E79E0 PC1.1 0x005DB940 PC1.0 0x005DBA60 XB1.0 ?.
    void DeleteCastPowers();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1DB0 XB1.2.1 0x823657B8 PC1.2 0x005E1C10 PC1.1 0x005D6730 PC1.0 0x005D6850 XB1.0 ?.
    virtual bool GetRunsInLow();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005EB520 XB1.2.1 0x82369218 PC1.2 0x005EB360 PC1.1 0x005DED90 PC1.0 0x005DEEB0 XB1.0 ?.
    virtual bool MovetoLow();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005EBB30 XB1.2.1 0x82369BE8 PC1.2 0x005EB970 PC1.1 0x005DF320 PC1.0 0x005DF440 XB1.0 ?.
    virtual bool MovetoMiddleLow();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F1B50 XB1.2.1 0x8236A5C8 PC1.2 0x005F1990 PC1.1 0x005E5610 PC1.0 0x005E5750 XB1.0 ?.
    virtual bool MovetoMiddleHigh();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00605770 XB1.2.1 0x8236D148 PC1.2 0x006055B0 PC1.1 0x005F5D30 PC1.0 0x005F5E20 XB1.0 ?.
    virtual void Process(float delta);
    // Returns the base actor form, or the leveled template when asked.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E02E0 XB1.2.1 0x82367760 PC1.2 0x005E00D0 PC1.1 0x005D1DE0 PC1.0 0x005D1F70 XB1.0 ?.
    TESActorBase* GetActorBase(bool useTemplate);
    // Returns two factors of an actor value.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2210 XB1.2.1 0x82366778 PC1.2 0x005E2070 PC1.1 0x005D70C0 PC1.0 0x005D71E0 XB1.0 ?.
    void GetDerivedAttributeValues(ActorValue::Index aiWhich, float& afModifier, float& afMult);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E7230 XB1.2.1 0x8238BF40 PC1.2 0x005E7080 PC1.1 0x005DB020 PC1.0 0x005DB140 XB1.0 ?.
    void CheckShieldTorch(TESBoundObject* apObject, bool abflag);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6E00 XB1.2.1 0x8238A7D8 PC1.2 0x005E6C50 PC1.1 0x005D4BF0 PC1.0 0x005D4D70 XB1.0 ?.
    void UnlockLockDoorsProcedure();
    // List of the spells the actor can cast.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E8ED0 XB1.2.1 0x82390E80 PC1.2 0x005E8D20 PC1.1 0x005DC9E0 PC1.0 0x005DCB00 XB1.0 ?.
    BSSimpleList<SpellItem*>* FindSpells(bool abIsHostile);
    // Item change of the package target object.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6780 XB1.2.1 0x82386BB0 PC1.2 0x005E65D0 PC1.1 0x005D4670 PC1.0 0x005D47F0 XB1.0 ?.
    ItemChange* GetItemBeingEscorted();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005FC6D0 XB1.2.1 0x82377100 PC1.2 0x005FC510 PC1.1 0x005E7C50 PC1.0 0x005E7D40 XB1.0 ?.
    bool PutItemInReference(TESBoundObject* apObject, ExtraDataList* apExtra, TESObjectREFR* apRef, SInt32 aiNumber, UInt32 aId);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005EB370 XB1.2.1 0x82368478 PC1.2 0x005EB1B0 PC1.1 0x005DEC00 PC1.0 0x005DED20 XB1.0 ?.
    void HandleInvalidPosition();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E3350 XB1.2.1 0x8236B8C0 PC1.2 0x005E31B0 PC1.1 0x005D82F0 PC1.0 0x005D8410 XB1.0 ?.
    bool CanMove();
    // Moves the actor to its package location after loading.
    // Defined in Actor.cpp.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005ED860 XB1.2.1 0x823775B8 PC1.2 0x005ED6A0 PC1.1 0x005D9670 PC1.0 0x005D9790 XB1.0 ?.
    void InitPackageLocations();
    // Creates a combat package with a target object type and count.
    // Defined in Actor.cpp.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F5170 XB1.2.1 0x8237D628 PC1.2 0x005F4FB0 PC1.1 0x005E1510 PC1.0 0x005E1630 XB1.0 ?.
    void InitiateFindWeaponorArrow(bool baArrow, SInt32 aiNumber);
    // Movement speed.
    // Defined in Actor.cpp.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E3750 XB1.2.1 0x8236C548 PC1.2 0x005E35B0 PC1.1 0x005D2780 PC1.0 0x005D2910 XB1.0 ?.
    float GetRunSpeed();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005EB150 XB1.2.1 0x82368200 PC1.2 0x005EAF90 PC1.1 0x005D80E0 PC1.0 0x005D8200 XB1.0 ?.
    bool IsInvalidPosition(const NiPoint3& aPoint, bool abCheckInsideObjects);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2E20 XB1.2.1 0x82367EA0 PC1.2 0x005E2C80 PC1.1 0x005D7E80 PC1.0 0x005D7FA0 XB1.0 ?.
    NiPoint3 GetaPointOnThePathGrid(NiPoint3 apCurrentPoint, TESObjectCELL* apCell, bool abSetZ, bool absameZ, bool abCheckPickToPoint);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005FA320 XB1.2.1 0x823686F0 PC1.2 0x005FA160 PC1.1 0x005E4F90 PC1.0 0x005E50D0 XB1.0 ?.
    virtual bool MovetoHigh();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F3140 XB1.2.1 0x82372C80 PC1.2 0x005F2F80 PC1.1 0x005E01A0 PC1.0 0x005E02C0 XB1.0 ?.
    virtual bool AddWornItem(TESBoundObject* apObject, SInt32 aiNumber, ExtraDataList* apExtra, bool abForceEquip);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005EF9B0 XB1.2.1 0x82389B38 PC1.2 0x005EF7F0 PC1.1 0x005DACA0 PC1.0 0x005DADC0 XB1.0 ?.
    class WeaponObject* SetHavokWeapon(bool abConstraintActive);
    // Stands the rider up from its horse.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00602050 XB1.2.1 0x8238CF28 PC1.2 0x00601E90 PC1.1 0x005F3470 PC1.0 0x005F3560 XB1.0 ?.
    void PlaceActorOnHorse(Creature* apHorse);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0F00 XB1.2.1 0x8238B978 PC1.2 0x005E0CF0 PC1.1 0x005D4DA0 PC1.0 0x005D4F20 XB1.0 ?.
    SInt32 GetItemCountinContainer(TESBoundObject* item);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005EE1B0 XB1.2.1 0x823839F8 PC1.2 0x005EDFF0 PC1.1 0x005DA1C0 PC1.0 0x005DA2E0 XB1.0 ?.
    void UpdateAlpha();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00602A70 XB1.2.1 0x8238F7C0 PC1.2 0x006028B0 PC1.1 0x005F36D0 PC1.0 0x005F37C0 XB1.0 ?.
    virtual void FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0660 XB1.2.1 0x8236BE80 PC1.2 0x005E0450 PC1.1 0x005D2450 PC1.0 0x005D25E0 XB1.0 ?.
    float GetHeight();
    // Blood data. Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1B30 XB1.2.1 0x823655A0 PC1.2 0x005E1990 PC1.1 0x005D6510 PC1.0 0x005D6630 XB1.0 ?.
    bool HasBlood();
    // Sprays blood at a hit.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005EC400 XB1.2.1 0x82373758 PC1.2 0x005EC240 PC1.1 0x005D8910 PC1.0 0x005D8A30 XB1.0 ?.
    void CreateBlood(float afDamage, NiPoint3 aDamageSourcePoint, NiPoint3 aDamageTargetPoint, NiPoint3 aDirectionBias, Actor* apAttacker);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1BB0 XB1.2.1 ? PC1.2 0x005E1A10 PC1.1 0x005D6580 PC1.0 0x005D66A0 XB1.0 ?.
    const char* GetBloodDecalTexture();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1BF0 XB1.2.1 ? PC1.2 0x005E1A50 PC1.1 0x005D65C0 PC1.0 0x005D66E0 XB1.0 ?.
    const char* GetBloodSprayModel();
    // Forward the base actor flag getters at TESActorBaseData slots 04 and 05. Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1AB0 XB1.2.1 ? PC1.2 0x005E1910 PC1.1 0x005D6440 PC1.0 0x005D6560 XB1.0 ?.
    bool GetNoPersuasion();
    // Forwards to the process.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0A90 XB1.2.1 ? PC1.2 0x005E0880 PC1.1 0x005D3EA0 PC1.0 0x005D4020 XB1.0 ?.
    ItemChange* CreateWeaponAmmoAquireList(PACKAGE_OBJECT_TYPE eType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1AF0 XB1.2.1 ? PC1.2 0x005E1950 PC1.1 0x005D64D0 PC1.0 0x005D65F0 XB1.0 ?.
    bool CanCheckCorpses();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005EA5E0 XB1.2.1 ? PC1.2 0x005EA420 PC1.1 0x005D6480 PC1.0 0x005D65A0 XB1.0 ?.
    bool HasShadow();
    // Adds the base form's death item to the inventory.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005EA380 XB1.2.1 0x82365360 PC1.2 0x005EA1C0 PC1.1 0x005DE8B0 PC1.0 0x005DE9D0 XB1.0 ?.
    void AddDeathItems();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E69E0 XB1.2.1 0x82388368 PC1.2 0x005E6830 PC1.1 0x005DAB00 PC1.0 0x005DAC20 XB1.0 ?.
    void CheckDeletedCaster(MagicCaster* apMagicCaster);
protected:
    // Tests whether another actor is a tracking candidate.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F7A80 XB1.2.1 0x82388068 PC1.2 0x005F78C0 PC1.1 0x005EBEF0 PC1.0 0x005EBFE0 XB1.0 ?.
    bool CanHeadTrack(TESObjectREFR* pRef, bool abCheckLineOfSight);
    // Rates another actor for tracking.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x005E68A0 XB1.2.1 0x82387EC8 PC1.2 0x005E66F0 PC1.1 0x005D47A0 PC1.0 0x005D4920 XB1.0 ?.
    float ComputeTargetDesirability(TESObjectREFR* apRef);
    // Picks the best rated actor among the high process actors and the player.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00601670 XB1.2.1 0x82387B48 PC1.2 0x006014B0 PC1.1 0x005F2FB0 PC1.0 0x005F30A0 XB1.0 ?.
    TESObjectREFR* GetBestDefaultHeadTrackTarget();
public:
    // Sets or clears bits of the flags at C4.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1370 XB1.2.1 ? PC1.2 0x005E1170 PC1.1 0x005D5DC0 PC1.0 0x005D5F10 XB1.0 ?.
    void SetVisibilityMask(bool abVal, SInt32 aiVisMask);
    // Scales incoming health damage.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2560 XB1.2.1 ? PC1.2 0x005E23C0 PC1.1 0x005D73E0 PC1.0 0x005D7500 XB1.0 ?.
    float DifficultyLevelAdjustHealthModifier(float afValue, Actor* apAttacker);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005FAEA0 XB1.2.1 0x82371688 PC1.2 0x005FACE0 PC1.1 0x005E6380 PC1.0 0x005E64C0 XB1.0 ?.
    void EquipObject(TESBoundObject* apObject, SInt32 aiNumber, ExtraDataList* apExtra, bool abNow, bool abForceEquip);
    // Returns the carry capacity of the actor.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0D20 XB1.2.1 0x82385A68 PC1.2 0x005E0B10 PC1.1 0x005D45D0 PC1.0 0x005D4750 XB1.0 ?.
    float GetMaxEncumbrance();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1030 XB1.2.1 0x8238CE30 PC1.2 0x005E0E20 PC1.1 0x005D4F30 PC1.0 0x005D50B0 XB1.0 ?.
    bool ParentIsHorse();
    // Whether the actor turns faster.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0590 XB1.2.1 0x8236BC10 PC1.2 0x005E0380 PC1.1 0x005D2330 PC1.0 0x005D24C0 XB1.0 ?.
    bool IsTurning();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0CE0 XB1.2.1 ? PC1.2 0x005E0AD0 PC1.1 0x005D4500 PC1.0 0x005D4680 XB1.0 ?.
    void EndMovement(Actor* actor);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00603500 XB1.2.1 0x82386F88 PC1.2 0x00603340 PC1.1 0x005F3D50 PC1.0 0x005F3E40 XB1.0 ?.
    void ProcessTracking(float afDelta);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E06C0 XB1.2.1 0x8236BF18 PC1.2 0x005E04B0 PC1.1 0x005D24A0 PC1.0 0x005D2630 XB1.0 ?.
    bool IsPointDeepUnderwater(const NiPoint3& aPoint, TESObjectCELL* apCell, float afHeight);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005EA680 XB1.2.1 ? PC1.2 0x005EA4C0 PC1.1 0x005D68E0 PC1.0 0x005D6A00 XB1.0 ?.
    bool BreathesAboveWater();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E3920 XB1.2.1 0x8236C7B8 PC1.2 0x005E3780 PC1.1 0x005D2940 PC1.0 0x005D2AD0 XB1.0 ?.
    float GetSwimWalkSpeed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F5730 XB1.2.1 0x8237DE18 PC1.2 0x005F5570 PC1.1 0x005E1AC0 PC1.0 0x005E1BE0 XB1.0 ?.
    void InitiateSurfacePackage();
    // Casts a spell at a target. Names unknown.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F59E0 XB1.2.1 0x8237E118 PC1.2 0x005F5820 PC1.1 0x005E1D60 PC1.0 0x005E1E80 XB1.0 ?.
    void InitiateCastTargetSpellPackage(MagicItem* apSpell, TESObjectREFR* apTarget, bool abAddIndex);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F5870 XB1.2.1 0x8237DF60 PC1.2 0x005F56B0 PC1.1 0x005E1BF0 PC1.0 0x005E1D10 XB1.0 ?.
    void InitiateCastTouchSpellPackage(MagicItem* apSpell, TESObjectREFR* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4140 XB1.2.1 0x823726C8 PC1.2 0x005E3FA0 PC1.1 0x005D2FC0 PC1.0 0x005D3150 XB1.0 ?.
    void GetOutofFurnitureQuick();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00603320 XB1.2.1 0x82393280 PC1.2 0x00603160 PC1.1 0x005EDA30 PC1.0 0x005EDB20 XB1.0 ?.
    void Heal();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4260 XB1.2.1 0x82373650 PC1.2 0x005E40C0 PC1.1 0x005D3120 PC1.0 0x005D32B0 XB1.0 ?.
    bool RemoveWornItem(TESBoundObject* apObject, SInt32 aiNumber, ExtraDataList* apExtra, bool ableft, bool abforce);
    // Whether there is room for the actor to get up.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F0270 XB1.2.1 ? PC1.2 0x005F00B0 PC1.1 0x005DB970 PC1.0 0x005DBA90 XB1.0 ?.
    bool IsCloseToGround(float afDistance);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F0D60 XB1.2.1 0x82392990 PC1.2 0x005F0BA0 PC1.1 0x005DD750 PC1.0 0x005DD870 XB1.0 ?.
    bool GetShowHealthBar();
    // Whether the actor can talk to another actor.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005ED730 XB1.2.1 0x823773D0 PC1.2 0x005ED570 PC1.1 0x005D9560 PC1.0 0x005D9680 XB1.0 ?.
    bool ShouldTalkTo(TESObjectREFR* apRef);
    // Whether the actor runs a sit package procedure.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6FA0 XB1.2.1 0x8238BA30 PC1.2 0x005E6DF0 PC1.1 0x005D4DF0 PC1.0 0x005D4F70 XB1.0 ?.
    bool IsEating();
    // Removes gold and gives it to an actor.
    // Whether the current package is of type 0xF.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E44C0 XB1.2.1 0x823750E0 PC1.2 0x005E4320 PC1.1 0x005D3370 PC1.0 0x005D3500 XB1.0 ?.
    void Eat(TESBoundObject* apfood, ExtraDataList* pextra, bool abNow);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E08C0 XB1.2.1 0x823752C0 PC1.2 0x005E06B0 PC1.1 0x005D3490 PC1.0 0x005D3620 XB1.0 ?.
    bool DrinkPotion(AlchemyItem* apPotion, ExtraDataList* pextra, bool abNow);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E45F0 XB1.2.1 0x82375400 PC1.2 0x005E4450 PC1.1 0x005D3520 PC1.0 0x005D36B0 XB1.0 ?.
    void CastAlchemy(MagicItem* apPotionIngredient, bool abLast);
    // Name src: OR PDB
    void CastAlchemy(BSSimpleList<MagicItem*>*);
    // Best torch in the inventory.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E43B0 XB1.2.1 ? PC1.2 0x005E4210 PC1.1 0x005D3270 PC1.0 0x005D3400 XB1.0 ?.
    ItemChange* GetBestLight();
    // Casts the worn enchantment of an equipped armor or clothing item.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x005E48D0 XB1.2.1 ? PC1.2 0x005E4730 PC1.1 0x005D3640 PC1.0 0x005D37D0 XB1.0 ?.
    void CheckEquipWornEnchantment(TESBoundObject* apItem, ExtraDataList* auiArg);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0860 XB1.2.1 ? PC1.2 0x005E0650 PC1.1 0x005D30C0 PC1.0 0x005D3250 XB1.0 ?.
    bool RechargeAllEnchanted();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00603160 XB1.2.1 0x823909E8 PC1.2 0x00602FA0 PC1.1 0x005ECFD0 PC1.0 0x005ED0C0 XB1.0 ?.
    void UseTorch();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1DF0 XB1.2.1 0x823657E8 PC1.2 0x005E1C50 PC1.1 0x005D6770 PC1.0 0x005D6890 XB1.0 ?.
    SEX GetSex();
    // Weight of the actor's feet for the footstep sounds: the creature value or the worn boots.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F3B50 XB1.2.1 0x82374C10 PC1.2 0x005F3990 PC1.1 0x005E7460 PC1.0 0x005E7550 XB1.0 ?.
    SInt32 GetBootWeight();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F0310 XB1.2.1 0x82390050 PC1.2 0x005F0150 PC1.1 0x005DC5D0 PC1.0 0x005DC6F0 XB1.0 ?.
    bool CheckShouldSaveHavokData(UInt32 aiFlags);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1C70 XB1.2.1 0x82365680 PC1.2 0x005E1AD0 PC1.1 0x005D6630 PC1.0 0x005D6750 XB1.0 ?.
    bool DoesFly();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0530 XB1.2.1 0x8236BA90 PC1.2 0x005E0320 PC1.1 0x005D22C0 PC1.0 0x005D2450 XB1.0 ?.
    bool IsSwimming();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005EC180 XB1.2.1 0x8236BAE0 PC1.2 0x005EBFC0 PC1.1 0x005D83A0 PC1.0 0x005D84C0 XB1.0 ?.
    bool IsJumping();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E8900 XB1.2.1 0x82390498 PC1.2 0x005E8750 PC1.1 0x005D52F0 PC1.0 0x005D5440 XB1.0 ?.
    bool GetOfferBarter();
    // Whether the current package lets the actor offer training (0x4000) or repair (0x20000). Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E89B0 XB1.2.1 ? PC1.2 0x005E8800 PC1.1 0x005D5390 PC1.0 0x005D54E0 XB1.0 ?.
    bool GetOfferTraining();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E8A20 XB1.2.1 ? PC1.2 0x005E8870 PC1.1 0x005D5400 PC1.0 0x005D5550 XB1.0 ?.
    bool GetOfferRepair();
    // Whether the HUD is shown during dialogue.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1CB0 XB1.2.1 0x823656D0 PC1.2 0x005E1B10 PC1.1 0x005D6660 PC1.0 0x005D6780 XB1.0 ?.
    bool FightsInWater();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0E80 XB1.2.1 ? PC1.2 0x005E0C70 PC1.1 0x005D4BB0 PC1.0 0x005D4D30 XB1.0 ?.
    bool IsContinuingPackageforPC();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E05B0 XB1.2.1 0x8236BC60 PC1.2 0x005E03A0 PC1.1 0x005D2350 PC1.0 0x005D24E0 XB1.0 ?.
    bool IsMoving();
    // Line-of-sight style check against a reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F2820 XB1.2.1 0x82370E88 PC1.2 0x005F2660 PC1.1 0x005DF8E0 PC1.0 0x005DFA00 XB1.0 ?.
    bool LineOfSight(bool abRunFormula, TESObjectREFR* pTarget, bool abUseEyeLevel, ACTOR_SEGMENT_INVIEW* aeInView, bool abfull360);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5850 XB1.2.1 0x8237D530 PC1.2 0x005E56A0 PC1.1 0x005D3E00 PC1.0 0x005D3F80 XB1.0 ?.
    float GetAnimGroupDuration(ANIM_GROUP_ENUM aeGroup);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0A70 XB1.2.1 ? PC1.2 0x005E0860 PC1.1 0x005D3E80 PC1.0 0x005D4000 XB1.0 ?.
    void ClearProcessAquireList();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4A40 XB1.2.1 0x82376128 PC1.2 0x005E48A0 PC1.1 0x005D36D0 PC1.0 0x005D3860 XB1.0 ?.
    void PayGoldToActor(Actor* apTarget, SInt32 aiAmount);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0340 XB1.2.1 ? PC1.2 0x005E0130 PC1.1 0x005D1E40 PC1.0 0x005D1FD0 XB1.0 ?.
    void GetMissedPacks(BSSimpleList<TESPackage*>* apPackages, float afHours);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E05D0 XB1.2.1 ? PC1.2 0x005E03C0 PC1.1 0x005D23C0 PC1.0 0x005D2550 XB1.0 ?.
    void ClearMoveModeAll();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E02B0 XB1.2.1 ? PC1.2 0x005E00A0 PC1.1 0x005D1DB0 PC1.0 0x005D1F40 XB1.0 ?.
    void EndMovement();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E8E60 XB1.2.1 0x82390DF0 PC1.2 0x005E8CB0 PC1.1 0x005DC990 PC1.0 0x005DCAB0 XB1.0 ?.
    void SetRestrained(bool abFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F12D0 XB1.2.1 ? PC1.2 0x005F1110 PC1.1 0x005DDF00 PC1.0 0x005DE020 XB1.0 ?.
    void CheckInCombat();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F1330 XB1.2.1 0x82394FF0 PC1.2 0x005F1170 PC1.1 0x005DE120 PC1.0 0x005DE240 XB1.0 ?.
    bool CanSkipActorUpdate();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E40C0 XB1.2.1 0x82370DC0 PC1.2 0x005E3F20 PC1.1 0x005D2F50 PC1.0 0x005D30E0 XB1.0 ?.
    float GetEyeLevel();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065A970 XB1.2.1 0x82407E50 PC1.2 0x0065A4A0 PC1.1 0x00645B90 PC1.0 0x00645DD0 XB1.0 ?.
    TESGameSoundHandle* PlaySoundByEditorName(const char* editorID, bool abLoop, UInt32 flags, bool abAllowCopy);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6680 XB1.2.1 0x823860A8 PC1.2 0x005E64D0 PC1.1 0x005DA900 PC1.0 0x005DAA20 XB1.0 ?.
    void SetLifeState(ACTOR_LIFE_STATE aeLifeState);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E8E30 XB1.2.1 ? PC1.2 0x005E8C80 PC1.1 0x005DC960 PC1.0 0x005DCA80 XB1.0 ?.
    void SetUnConscious(bool abUnconscious);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F87F0 XB1.2.1 0x82390CC8 PC1.2 0x005F8630 PC1.1 0x005E4430 PC1.0 0x005E4590 XB1.0 ?.
    void ClearDeathState();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F6540 XB1.2.1 0x82385B60 PC1.2 0x005F6380 PC1.1 0x005EA9C0 PC1.0 0x005EAAB0 XB1.0 ?.
    SInt32 GetDetectionLevelAgainstActor(bool mode, Actor* target, bool& seen, bool abInCombat, bool abAttacked, bool abCombat);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F1910 XB1.2.1 0x82366578 PC1.2 0x005F1750 PC1.1 0x005E4D30 PC1.0 0x005E4E70 XB1.0 ?.
    SInt32 GetBaseActorValue(ActorValue::Index avCode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F23B0 XB1.2.1 0x8236B688 PC1.2 0x005F21F0 PC1.1 0x005E5D30 PC1.0 0x005E5E70 XB1.0 ?.
    SkillLevel::Value GetSkillLevel(ActorValue::Index aiWhich);
    // Per-frame updates. Names unknown.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F2720 XB1.2.1 0x82370A08 PC1.2 0x005F2560 PC1.1 0x005E61E0 PC1.0 0x005E6320 XB1.0 ?.
    void RestoreFatigue(float delta);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E07D0 XB1.2.1 0x82370C18 PC1.2 0x005E05C0 PC1.1 0x005D2E20 PC1.0 0x005D2FB0 XB1.0 ?.
    void DrainFatigue(float amount);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F82B0 XB1.2.1 0x8238D740 PC1.2 0x005F80F0 PC1.1 0x005EC590 PC1.0 0x005EC680 XB1.0 ?.
    void AddCastPower(SpellItem* apPower);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005FC890 XB1.2.1 0x82379CA8 PC1.2 0x005FC6D0 PC1.1 0x005EF110 PC1.0 0x005EF200 XB1.0 ?.
    virtual void SpellCast(MagicItem* item, bool abSuccess);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5C80 XB1.2.1 0x82382020 PC1.2 0x005E5AD0 PC1.1 0x005D3EF0 PC1.0 0x005D4070 XB1.0 ?.
    SInt32 GetWornArmorSum(ENUM_ARMOR_WEIGHT aeArmorWeight);
    // Unequips an item.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F2E70 XB1.2.1 0x82372878 PC1.2 0x005F2CB0 PC1.1 0x005DFEF0 PC1.0 0x005E0010 XB1.0 ?.
    bool UnEquipObject(TESBoundObject* apObject, SInt32 aiNumber, ExtraDataList* apExtra, bool abFromMenus, bool abForceUnequip, bool abEquipCalling);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E9A60 XB1.2.1 0x823934E8 PC1.2 0x005E98B0 PC1.1 0x005DDA90 PC1.0 0x005DDBB0 XB1.0 ?.
    bool IsMountPointClear();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E03E0 XB1.2.1 0x82368190 PC1.2 0x005E01D0 PC1.1 0x005D1F20 PC1.0 0x005D20B0 XB1.0 ?.
    NiPoint3 GetRandomPointOnThePathGrid(const NiPoint3& aPoint);
    // Updates the ammo shown on a skeleton.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F8300 XB1.2.1 0x8238D998 PC1.2 0x005F8140 PC1.1 0x005EC5E0 PC1.0 0x005EC6D0 XB1.0 ?.
    void AdjustArrowsInQuiver(BipedAnim* apBiped, NiNode* apQuiverBone);
protected:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x005E7B50 XB1.2.1 0x8238D938 PC1.2 0x005E79A0 PC1.1 0x005DB900 PC1.0 0x005DBA20 XB1.0 ?.
    CastPowerItem* GetCastPowerItem(SpellItem* spell);
    // Name src: OR PDB
    bool IsInCastPowerList(SpellItem* apPower);
public:
    // Name src: OR PDB. Args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveCastPower(SpellItem* apPower);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0430 XB1.2.1 0x8236B6E0 PC1.2 0x005E0220 PC1.1 0x005D2120 PC1.0 0x005D22B0 XB1.0 ?.
    float GetLuckModifiedSkillValue(ActorValue::Index avCode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F4190 XB1.2.1 0x82378AC8 PC1.2 0x005F3FD0 PC1.1 0x005E8290 PC1.0 0x005E8380 XB1.0 ?.
    void CheckMagicNode();
    // Attaches the model of a spell to the magic node.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005EDCE0 XB1.2.1 0x82378DC0 PC1.2 0x005EDB20 PC1.1 0x005E1360 PC1.0 0x005E1480 XB1.0 ?.
    void AttachCastingArt(MagicItem* apSpell);
    // Whether an enchanted item can be equipped without a bound item conflict.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E3DE0 XB1.2.1 0x8236DEE8 PC1.2 0x005E3C40 PC1.1 0x005D86D0 PC1.0 0x005D87F0 XB1.0 ?.
    bool CanCastWornEnchantment(TESBoundObject* apObject, ExtraDataList* apExtra);
    // Name src: OR PDB
    bool CanCastWornEnchantment(ItemChange*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2E00 XB1.2.1 ? PC1.2 0x005E2C60 PC1.1 0x005D1F00 PC1.0 0x005D2090 XB1.0 ?.
    TESObjectREFR* GetCurrentPackageTarget();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0DA0 XB1.2.1 ? PC1.2 0x005E0B90 PC1.1 0x005D4640 PC1.0 0x005D47C0 XB1.0 ?.
    bool IsWeaponDrawn();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5690 XB1.2.1 0x8237D268 PC1.2 0x005E54E0 PC1.1 0x005D3C60 PC1.0 0x005D3DE0 XB1.0 ?.
    UInt16 GetAnimGroup(ANIM_GROUP_ENUM aeGroup, ItemChange* apWeaponItem, bool abCheckHandToHand);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005EFFD0 XB1.2.1 0x8238B348 PC1.2 0x005EFE10 PC1.1 0x005E3A30 PC1.0 0x005E3B90 XB1.0 ?.
    void SetAnimAction(ANIMATION_ACTION aeAction, BSAnimGroupSequence* apAnimSeq);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005FBEC0 XB1.2.1 0x82376190 PC1.2 0x005FBD00 PC1.1 0x005E76C0 PC1.0 0x005E77B0 XB1.0 ?.
    virtual void AddObjecttoContainer(TESBoundObject* apObj, ExtraDataList* apExtra, SInt32 aicount);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E03C0 XB1.2.1 ? PC1.2 0x005E01B0 PC1.1 0x005D1EE0 PC1.0 0x005D2070 XB1.0 ?.
    void SetCurrentTarget(TESObjectREFR* ref);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005EFF30 XB1.2.1 0x8238A5D0 PC1.2 0x005EFD70 PC1.1 0x005DADC0 PC1.0 0x005DAEE0 XB1.0 ?.
    void RemoveFleeTarget(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4FC0 XB1.2.1 0x823780A0 PC1.2 0x005E4E20 PC1.1 0x005D9BC0 PC1.0 0x005D9CE0 XB1.0 ?.
    void UnloadPermanentMagic();
protected:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E9E70 XB1.2.1 0x82394D48 PC1.2 0x005E9CC0 PC1.1 0x005DDF50 PC1.0 0x005DE070 XB1.0 ?.
    void DoDeathStuff();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E3220 XB1.2.1 0x8236B550 PC1.2 0x005E3080 PC1.1 0x005D20E0 PC1.0 0x005D2270 XB1.0 ?.
    bool IsFollowing();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E30A0 XB1.2.1 0x8236B368 PC1.2 0x005E2F00 PC1.1 0x005D1F70 PC1.0 0x005D2100 XB1.0 ?.
    bool IsEscorterBehind();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F7CF0 XB1.2.1 0x8238B5C8 PC1.2 0x005F7B30 PC1.1 0x005E3BF0 PC1.0 0x005E3D50 XB1.0 ?.
    void InitiateMovementBlockedPackage(TESObjectREFR* pBlocker, bool abAddpackage);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1D70 XB1.2.1 ? PC1.2 0x005E1BD0 PC1.1 0x005D66F0 PC1.0 0x005D6810 XB1.0 ?.
    bool GetRespawn();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0510 XB1.2.1 0x8236BA40 PC1.2 0x005E0300 PC1.1 0x005D22A0 PC1.0 0x005D2430 XB1.0 ?.
    bool IsRunning();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F5D10 XB1.2.1 0x82383008 PC1.2 0x005F5B50 PC1.1 0x005E21B0 PC1.0 0x005E22D0 XB1.0 ?.
    void DropAddOnObjects();
    // Sets the flag that keeps a quest actor updating.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1360 XB1.2.1 ? PC1.2 0x005E1160 PC1.1 0x005D5C80 PC1.0 0x005D5DD0 XB1.0 ?.
    void SetForceUpdateQuest(bool arg);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E70F0 XB1.2.1 0x8238BD78 PC1.2 0x005E6F40 PC1.1 0x005DAF20 PC1.0 0x005DB040 XB1.0 ?.
    void TriggerPain(bool abVoice, bool abBlur);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0550 XB1.2.1 0x8236BB90 PC1.2 0x005E0340 PC1.1 0x005D22F0 PC1.0 0x005D2480 XB1.0 ?.
    bool IsSneaking();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E8A90 XB1.2.1 0x82390590 PC1.2 0x005E88E0 PC1.1 0x005DC880 PC1.0 0x005DC9A0 XB1.0 ?.
    bool IsInCombatantFaction();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E10F0 XB1.2.1 0x8238D3B0 PC1.2 0x005E0EE0 PC1.1 0x005D5040 PC1.0 0x005D5190 XB1.0 ?.
    bool WillBuyObject(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x005E10F0 XB1.2.1 ? PC1.2 F0x005E0EE0 PC1.1 F0x005D5040 PC1.0 F0x005D5190 XB1.0 ?.
    bool WillSellObject(Actor* apActor);
    // Dispels the effects of an effect code.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E91E0 XB1.2.1 0x823911A0 PC1.2 0x005E9030 PC1.1 0x005DCCA0 PC1.0 0x005DCDC0 XB1.0 ?.
    void FindASpellToUse(PACKAGE_OBJECT_TYPE eSpellType, MagicSystem::EffectID aeEffect, bool abCheckCast);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F7310 XB1.2.1 0x82386448 PC1.2 0x005F7150 PC1.1 0x005EB850 PC1.0 0x005EB940 XB1.0 ?.
    float SpeakSoundFunction(const char* apSoundFile, TESGameSoundHandle*& apSoundHand, DIALOGUE_EMOTION aeEmotionType, UInt32 aiEmotionValue, SInt32 length, bool abSetEmotion, bool ab2D, bool abQueue, bool abLip);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005FCAB0 XB1.2.1 0x8237AFB0 PC1.2 0x005FC8F0 PC1.1 0x005EF330 PC1.0 0x005EF420 XB1.0 ?.
    void PickAnimations(float afMoveScale, float afTurnScale);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E12B0 XB1.2.1 ? PC1.2 0x005E10A0 PC1.1 0x005D5840 PC1.0 0x005D5990 XB1.0 ?.
    BSFaceGenAnimationData* GetFaceAnimationData();
    // Reference the actor is talking to.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6830 XB1.2.1 0x82386C90 PC1.2 0x005E6680 PC1.1 0x005D4710 PC1.0 0x005D4890 XB1.0 ?.
    TESObjectREFR* GetHeadingTarget();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0E60 XB1.2.1 ? PC1.2 0x005E0C50 PC1.1 0x005D4B20 PC1.0 0x005D4CA0 XB1.0 ?.
    bool IsTalking();
    // Base value of an actor value.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005EAD00 XB1.2.1 0x823665C8 PC1.2 0x005EAB40 PC1.1 0x005DEAF0 PC1.0 0x005DEC10 XB1.0 ?.
    float GetBaseActorFloatValue(ActorValue::Index avCode);
    // Applies a change to a maximum actor value and returns the applied amount.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2510 XB1.2.1 ? PC1.2 0x005E2370 PC1.1 0x005D73A0 PC1.0 0x005D74C0 XB1.0 ?.
    SInt32 DifficultyLevelCheckModHealth(ActorValue::Index aiWhich, SInt32 afValue, Actor* apAttacker);
    // Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0EE0 XB1.2.1 ? PC1.2 0x005E0CD0 PC1.1 0x005D4D80 PC1.0 0x005D4F00 XB1.0 ?.
    ANIMATION_ACTION GetAnimAction();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E32F0 XB1.2.1 0x8236B7D8 PC1.2 0x005E3150 PC1.1 0x005D2210 PC1.0 0x005D23A0 XB1.0 ?.
    TESRace* GetRace();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E3320 XB1.2.1 0x8236B848 PC1.2 0x005E3180 PC1.1 0x005D2240 PC1.0 0x005D23D0 XB1.0 ?.
    TESClass* GetClass();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005EA050 XB1.2.1 0x823951B0 PC1.2 0x005E9EA0 PC1.1 0x005DE1B0 PC1.0 0x005DE2D0 XB1.0 ?.
    bool GetShouldAttackActor(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0F50 XB1.2.1 ? PC1.2 0x005E0D40 PC1.1 0x005D4E60 PC1.0 0x005D4FE0 XB1.0 ?.
    TESCombatStyle* GetCombatStyle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E02D0 XB1.2.1 ? PC1.2 0x005E00C0 PC1.1 0x005D1DD0 PC1.0 0x005D1F60 XB1.0 ?.
    float DifficultyLevelCheckModHealth(ActorValue::Index aiWhich, float afValue, Actor* apAttacker);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F4880 XB1.2.1 0x8237A1D0 PC1.2 0x005F46C0 PC1.1 0x005E8A70 PC1.0 0x005E8B60 XB1.0 ?.
    float GetFatiguePercentage();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2670 XB1.2.1 0x82366F80 PC1.2 0x005E24D0 PC1.1 0x005D74D0 PC1.0 0x005D75F0 XB1.0 ?.
    void CheckSkillLevelChange(ActorValue::Index aiWhich, bool abBaseValueModified);
    
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E33B0 XB1.2.1 0x8236B990 PC1.2 0x005E3210 PC1.1 0x005D8350 PC1.0 0x005D8470 XB1.0 ?.
    virtual bool IsDead(bool arg);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0790 XB1.2.1 0x8236E220 PC1.2 0x005E0580 PC1.1 0x005D2DE0 PC1.0 0x005D2F70 XB1.0 ?.
    virtual void EvaluateDetection(float value);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0EA0 XB1.2.1 0x8238A7B8 PC1.2 0x005E0C90 PC1.1 0x005D4BD0 PC1.0 0x005D4D50 XB1.0 ?.
    virtual void SetHeading(float afAngle);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E10D0 XB1.2.1 0x8238D2C0 PC1.2 0x005E0EC0 PC1.1 0x005D4FD0 PC1.0 0x005D5150 XB1.0 ?.
    virtual NiPoint3 GetStartingAngle();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E04F0 XB1.2.1 0x8236B9F0 PC1.2 0x005E02E0 PC1.1 0x005D2280 PC1.0 0x005D2410 XB1.0 ?.
    virtual bool IsKnockedOut();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E07B0 XB1.2.1 0x8236E238 PC1.2 0x005E05A0 PC1.1 0x005D2E00 PC1.0 0x005D2F90 XB1.0 ?.
    virtual float GetDetectionTimer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E07C0 XB1.2.1 0x8236E250 PC1.2 0x005E05B0 PC1.1 0x005D2E10 PC1.0 0x005D2FA0 XB1.0 ?.
    virtual void ReduceDetectionTimer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0EC0 XB1.2.1 0x8238B320 PC1.2 0x005E0CB0 PC1.1 0x005D4D60 PC1.0 0x005D4EE0 XB1.0 ?.
    virtual SIT_SLEEP_STATE GetSitSleepState();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsActor() { return true; }                  // 64
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1800 XB1.2.1 0x82395620 PC1.2 0x005E1670 PC1.1 0x005D6210 PC1.0 0x005D6340 XB1.0 ?.
    virtual float GetAcrobatics();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00628E40 XB1.2.1 0x8238D2E0 PC1.2 0x00628C00 PC1.1 0x005D5010 PC1.0 0x00616DF0 XB1.0 ?.
    virtual NiPoint3 GetStartingLocation();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E17E0 XB1.2.1 0x82395678 PC1.2 0x005E1650 PC1.1 0x005D6200 PC1.0 0x005D6330 XB1.0 ?.
    virtual bool IsParalyzed();                              // 68
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F23E0 XB1.2.1 0x8236CF18 PC1.2 0x005F2220 PC1.1 0x005E5D90 PC1.0 0x005E5ED0 XB1.0 ?.
    virtual bool ChangeProcessLevel();                       // 71
    // Records the starting position, angle and cell or worldspace.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005EA790 XB1.2.1 ? PC1.2 0x005EA5D0 PC1.1 0x005D69F0 PC1.0 0x005D6B10 XB1.0 ?.
    void SetEditorLocation();
    // Name of the NPC class, or null when empty.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005EA6B0 XB1.2.1 0x82365968 PC1.2 0x005EA4F0 PC1.1 0x005D6910 PC1.0 0x005D6A30 XB1.0 ?.
    const char* GetClassFullName();
    // Name of the NPC race, or null when empty.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005EA720 XB1.2.1 0x82365A48 PC1.2 0x005EA560 PC1.1 0x005D6980 PC1.0 0x005D6AA0 XB1.0 ?.
    const char* GetRaceFullName();
    
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005ECCD0 XB1.2.1 0x82373E08 PC1.2 0x005ECB10 PC1.1 0x005E08C0 PC1.0 0x005E09E0 XB1.0 ?.
    virtual void DoTrap(class TrapEntry* apTrap, class TargetEntry* apTarget);            // 44 trap hit
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1830 XB1.2.1 0x823956D0 PC1.2 0x005E16A0 PC1.1 0x005D6230 PC1.0 0x005D6360 XB1.0 ?.
    virtual MagicCaster* GetMagicCaster();                  // 48
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1840 XB1.2.1 0x823956B8 PC1.2 0x005E16B0 PC1.1 0x005D6240 PC1.0 0x005D6370 XB1.0 ?.
    virtual MagicTarget* GetMagicTarget();                  // 49
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E33E0 XB1.2.1 0x8236B9D8 PC1.2 0x005E3240 PC1.1 0x005D8390 PC1.0 0x005D84B0 XB1.0 ?.
    virtual bool IsDying();                                  // 7E
    // FUNCTION PC1.2.1 0x005F13D0 XB1.2.1 0x82364A08 PC1.2 0x005F1210 PC1.1 0x005DE3D0 PC1.0 0x005DE4F0 XB1.0 ?.
    virtual ~Actor();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E7D00 XB1.2.1 0x8238DF00 PC1.2 0x005E7B50 PC1.1 0x005DBA60 PC1.0 0x005DBB80 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);                       // 13
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E7EF0 XB1.2.1 0x8238E190 PC1.2 0x005E7D40 PC1.1 0x005DBC10 PC1.0 0x005DBD30 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);                            // 14
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006022F0 XB1.2.1 0x8238E6D8 PC1.2 0x00602130 PC1.1 0x005EC890 PC1.0 0x005EC980 XB1.0 ?.
    virtual void LoadGame(UInt32 mask, UInt32 unk);                // 15
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00447550 XB1.2.1 0x82393968 PC1.2 0x005E10C0 PC1.1 0x005D5BE0 PC1.0 0x005D5D30 XB1.0 ?.
    virtual TESActorBase* GetTemplateActorBase();                            // 4A
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E12D0 XB1.2.1 0x82393970 PC1.2 0x005E10D0 PC1.1 0x005D5BF0 PC1.0 0x005D5D40 XB1.0 ?.
    virtual void SetTemplateActorBase(TESActorBase* apTemplate);                   // 4B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E33F0 XB1.2.1 0x8236BB88 PC1.2 0x005E3250 PC1.1 0x005D22E0 PC1.0 0x005D2470 XB1.0 ?.
    virtual bhkCharacterController* Jump();                  // 6E
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x005EFAE0 XB1.2.1 0x82389E08 PC1.2 0x005EF920 PC1.1 0x005E3630 PC1.0 0x005E3790 XB1.0 ?.
    virtual bhkCharacterController* Move(float afDeltaTime, NiPoint3& arDeltaMove, UInt32 aiMoveDir); // 6D
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E17A0 XB1.2.1 0x82395670 PC1.2 0x005E1630 PC1.1 0x005D61C0 PC1.0 0x005D6310 XB1.0 ?.
    virtual void SetHeading(TESObjectREFR* apTargetObject);                     // 79
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetFame() { return 0; } // 81
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetInfamy() { return 0; } // 82
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F6020 XB1.2.1 0x82383460 PC1.2 0x005F5E60 PC1.1 0x005E9FC0 PC1.0 0x005EA0B0 XB1.0 ?.
    virtual void Resurrect(bool resetProcess, bool loadModel, bool keepNode);    // 83
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetAdvanceNumber(SInt32 inumber) // 84
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetAdvanceNumber() { return 0; } // 85
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetSkillAdvanceDelayed(ActorValue::Index aeskill) // 86
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E17B0 XB1.2.1 0x82395618 PC1.2 0x005E1640 PC1.1 0x005D61D0 PC1.0 0x005D6320 XB1.0 ?.
    virtual ActorValue::Index GetSkillAdvanceDelayed();                       // 87
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E58F0 XB1.2.1 0x82381B88 PC1.2 0x005E5740 PC1.1 0x005D9E70 PC1.0 0x005D9F90 XB1.0 ?.
    virtual bool DoDamage(float healthDamage, float fatigueDamage, Actor* attacker);                    // 88
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005EA800 XB1.2.1 0x82365E10 PC1.2 0x005EA640 PC1.1 0x005D6C00 PC1.0 0x005D6D20 XB1.0 ?.
    virtual SInt32 GetDisposition(Actor* apTargetActor);                     // 89
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00603CA0 XB1.2.1 0x8236E268 PC1.2 0x00603AE0 PC1.1 0x005F4460 PC1.0 0x005F4550 XB1.0 ?.
    virtual void Update(float afDelta);                      // 8A
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void InitiateMountHorsePackage(Creature* apHorse) // 8B
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void InitiateDisMountHorsePackage() // 8C
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0E50 XB1.2.1 0x8238A428 PC1.2 0x005E0C40 PC1.1 0x005D4A10 PC1.0 0x005D4B90 XB1.0 ?.
    virtual void SetDialoguewithPlayer(bool abSet);               // 8D
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E17C0 XB1.2.1 ? PC1.2 0x0060CEA0 PC1.1 0x005D61E0 PC1.0 0x007C8D30 XB1.0 ?.
    virtual void StealAlarm(TESObjectREFR* apRef, TESBoundObject* apItem, SInt32 aiQuantity, SInt32 aiValue, TESForm* apOwner); // 8E
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void PickpocketAlarm(TESObjectREFR* apRef, TESBoundObject* apObj, SInt32 ainumb) // 8F
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void AttackAlarm(TESObjectREFR* apRef, bool bModdispthis) // 90
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void MurderAlarm(TESObjectREFR* apRef) // 91
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E17D0 XB1.2.1 ? PC1.2 0x0060CE70 PC1.1 0x005D61F0 PC1.0 0x005FCB30 XB1.0 ?.
    virtual SInt32 TrespassAlarm(TESObjectREFR* apTarget, TESForm* apOwner, SInt32 aiCrimeID); // 92
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void StealHorseAlarm(TESObjectREFR* apRef) // 93
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetCrimeGold() { return 0.0f; } // 94
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ModCrimeGold(float afamount) // 95
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual float GetTurningSpeed();                               // 96
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0D40 XB1.2.1 0x82385AB8 PC1.2 0x005E0B30 PC1.1 0x005D45F0 PC1.0 0x005D4770 XB1.0 ?.
    virtual bool IsOverEncumbered();                               // 97
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetVampireFed() { return false; } // 98
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetVampireFed(bool fed) // 99
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual BirthSign* GetBirthSign();                               // 9A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E40A0 XB1.2.1 0x82370DA8 PC1.2 0x005E3F00 PC1.1 0x005D2F40 PC1.0 0x005D30D0 XB1.0 ?.
    virtual float GetReach();                          // 9B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E95D0 XB1.2.1 0x823918E0 PC1.2 0x005E9420 PC1.1 0x005D56F0 PC1.0 0x005D5840 XB1.0 ?.
    virtual void SetRefraction(bool on, float amount);           // 9C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetRagDoll(bool abFound) // 9D
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool HasRagDoll() { return 1; } // 9E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ACTOR_TYPE GetActorType();                                 // 9F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005EE660 XB1.2.1 0x82386E10 PC1.2 0x005EE4A0 PC1.1 0x005DA9F0 PC1.0 0x005DAB10 XB1.0 ?.
    virtual NiPoint3 GetLookingAtLocation();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E3FC0 XB1.2.1 0x82370510 PC1.2 0x005E3E20 PC1.1 0x005D88C0 PC1.0 0x005D89E0 XB1.0 ?.
    virtual void UpdateRefLight();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TESSkill* GetHighestSkill() { return 0; } // A0
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F1970 XB1.2.1 0x82366A50 PC1.2 0x005F17B0 PC1.1 0x005E4D70 PC1.0 0x005E4EB0 XB1.0 ?.
    virtual SInt32 GetActorValue(ActorValue::Index avCode);                   // A1
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F1A60 XB1.2.1 0x82366B60 PC1.2 0x005F18A0 PC1.1 0x005E4E80 PC1.0 0x005E4FC0 XB1.0 ?.
    virtual float GetActorFloatValue(ActorValue::Index avCode);                          // A2
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2360 XB1.2.1 0x82366C60 PC1.2 0x005E21C0 PC1.1 0x005D7200 PC1.0 0x005D7320 XB1.0 ?.
    virtual void SetActorValue(ActorValue::Index aiWhich, SInt32 afValue);       // A4
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2430 XB1.2.1 0x82366D78 PC1.2 0x005E2290 PC1.1 0x005D72D0 PC1.0 0x005D73F0 XB1.0 ?.
    virtual void SetActorValue(ActorValue::Index aiWhich, float afValue);              // A3
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E26D0 XB1.2.1 0x82367050 PC1.2 0x005E2530 PC1.1 0x005D7530 PC1.0 0x005D7650 XB1.0 ?.
    virtual void MagicModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker);  // A6
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2800 XB1.2.1 0x82367188 PC1.2 0x005E2660 PC1.1 0x005D7640 PC1.0 0x005D7760 XB1.0 ?.
    virtual void MagicModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker);   // A5
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E28F0 XB1.2.1 0x82367280 PC1.2 0x005E2750 PC1.1 0x005D7720 PC1.0 0x005D7840 XB1.0 ?.
    virtual void ScriptModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker);          // A8
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E29F0 XB1.2.1 0x823673A0 PC1.2 0x005E2850 PC1.1 0x005D7800 PC1.0 0x005D7920 XB1.0 ?.
    virtual void ScriptModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker);         // A7
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2AB0 XB1.2.1 0x82367470 PC1.2 0x005E2910 PC1.1 0x005D78B0 PC1.0 0x005D79D0 XB1.0 ?.
    virtual void GameModActorValue(ActorValue::Index aiWhich, SInt32 aiValue, Actor* apAttacker);  // AA
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2BE0 XB1.2.1 0x823675A8 PC1.2 0x005E2A40 PC1.1 0x005D79C0 PC1.0 0x005D7AE0 XB1.0 ?.
    virtual void GameModActorValue(ActorValue::Index aiWhich, float afValue, Actor* apAttacker);   // A9
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2CD0 XB1.2.1 0x823676A0 PC1.2 0x005E2B30 PC1.1 0x005D7AA0 PC1.0 0x005D7BC0 XB1.0 ?.
    virtual void ModActorBaseValue(ActorValue::Index aiWhich, SInt32 afValue);          // AC
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2D50 XB1.2.1 0x823676F0 PC1.2 0x005E2BB0 PC1.1 0x005D7B10 PC1.0 0x005D7C30 XB1.0 ?.
    virtual void ModActorBaseValue(ActorValue::Index aiWhich, float afValue);         // AB
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6D90 XB1.2.1 0x8238A6F8 PC1.2 0x005E6BE0 PC1.1 0x005D4B50 PC1.0 0x005D4CD0 XB1.0 ?.
    virtual void PayFine();                                        // AD
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005FB9F0 XB1.2.1 0x82374D68 PC1.2 0x005FB830 PC1.1 0x005E75B0 PC1.0 0x005E76A0 XB1.0 ?.
    virtual ItemChange* GetBestWeapon(WEAPON_TYPE aeType);             // AE
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4360 XB1.2.1 0x82374EC8 PC1.2 0x005E41C0 PC1.1 0x005D3220 PC1.0 0x005D33B0 XB1.0 ?.
    virtual ItemChange* GetBestAmmo();                          // AF
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ResetArmorRating() // B0
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F3870 XB1.2.1 0x82374778 PC1.2 0x005F36B0 PC1.1 0x005E6FB0 PC1.0 0x005E70A0 XB1.0 ?.
    virtual bool DamageEquipment(ItemChange* apEquipment, float afDamage, bool abIgnoreArmorSkill); // B1
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005FC440 XB1.2.1 0x82376CB0 PC1.2 0x005FC280 PC1.1 0x005E79E0 PC1.0 0x005E7AD0 XB1.0 ?.
    virtual TESObjectREFR* DropObject(TESObject* apObject, ExtraDataList* apExtra, SInt32 aiNumber,
                                      NiPoint3* apPoint, NiPoint3* apRotate); // B2
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005FBB10 XB1.2.1 0x82375BA8 PC1.2 0x005FB950 PC1.1 0x005EE950 PC1.0 0x005EEA40 XB1.0 ?.
    virtual void PickUpObject(TESObjectREFR* apobjREFR, SInt32 aicount, bool abflag); // B3
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4440 XB1.2.1 0x82375000 PC1.2 0x005E42A0 PC1.1 0x005D3300 PC1.0 0x005D3490 XB1.0 ?.
    virtual void CastScroll(TESObjectBOOK* apScroll, MagicTarget* apTarget);  // B4
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E46C0 XB1.2.1 0x823754E8 PC1.2 0x005E4520 PC1.1 0x005D90D0 PC1.0 0x005D91F0 XB1.0 ?.
    virtual bool CheckCastWhenStrikesEnchantment(ItemChange* apWeapon, Actor* apTarget,
                                                  ArrowProjectile* apArrow, bool& abInsufficientCharge); // B5
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void UpdateWornEnchantments(float afElapsedTime) // B6
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0990 XB1.2.1 0x82378310 PC1.2 0x005E0780 PC1.1 0x005D3730 PC1.0 0x005D38C0 XB1.0 ?.
    virtual bool AddSpell(SpellItem* apSpellIn);                       // B7
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F3CC0 XB1.2.1 0x82378410 PC1.2 0x005F3B00 PC1.1 0x005E7E10 PC1.0 0x005E7F00 XB1.0 ?.
    virtual bool RemoveSpell(SpellItem* spell);                    // B8
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F43E0 XB1.2.1 0x82379008 PC1.2 0x005F4220 PC1.1 0x005E84D0 PC1.0 0x005E85C0 XB1.0 ?.
    virtual void UpdateMagic(float abSleeping);                     // B9
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void UseAmmo();                                        // BA
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void CleanOrphanedMagicModifiers() // BB
    {
    }
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E8B10 XB1.2.1 0x82390678 PC1.2 0x005E8960 PC1.1 0x005DC900 PC1.0 0x005DCA20 XB1.0 ?.
    virtual bool IsInCombatWithGuard();                                         // BC
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D060 XB1.2.1 ? PC1.2 F0x00986320 PC1.1 0x006E7C40 PC1.0 0x006E7DA0 XB1.0 ?.
    virtual bool InitiateDialogue(Actor* apTarget, bool abFlag, TESTopic* apTopic); // BD
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F9EB0 XB1.2.1 0x823947C8 PC1.2 0x005F9CF0 PC1.1 0x005E48C0 PC1.0 0x005E4A20 XB1.0 ?.
    virtual void InitiateDeadReaction(Actor* apTarget);                // BE
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void InitiateTresPassPackage(TrespassPackage* apPack) // BF
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1850 XB1.2.1 ? PC1.2 0x0060CEE0 PC1.1 0x005D6250 PC1.0 0x007C8D20 XB1.0 ?.
    virtual void InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apfurniture, FurnitureMark* aMarker, UInt8 auiIndex); // C0
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00601790 XB1.2.1 0x823894F8 PC1.2 0x006015D0 PC1.1 0x005F3090 PC1.0 0x005F3180 XB1.0 ?.
    virtual void UpdateActorInDialogue(float afElapsedTime, DialogueResponse* pResponse); // C1
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E7010 XB1.2.1 0x8238BC58 PC1.2 0x005E6E60 PC1.1 0x005DAE50 PC1.0 0x005DAF70 XB1.0 ?.
    virtual void CombatVocalization(Actor* apTarget, SInt32 aiDialogueTopic, bool abInterrupt); // C2
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void EndDialogue(void) // C3
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    virtual void InitiateAlarm(Crime* apcrime, SInt32 aiProcedureIndex, bool asSendalarm, Actor* apActor) // C4
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void InitiateSpectator(SpectatorEvent* pEvent) // C5
    {
    }
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F5320 XB1.2.1 0x8237D8A8 PC1.2 0x005F5160 PC1.1 0x005E16C0 PC1.0 0x005E17E0 XB1.0 ?.
    virtual void InitiateFlee(Actor* apActor, bool abrunonce, bool abknows,
                              TESObjectCELL* apcell, TESObjectREFR* apRef); // C6
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F94B0 XB1.2.1 0x82391E08 PC1.2 0x005F92F0 PC1.1 0x005E4750 PC1.0 0x005E48B0 XB1.0 ?.
    virtual void InitiateSearchForAttacker(Actor* apAttacker); // C7
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F7EC0 XB1.2.1 0x8238B818 PC1.2 0x005F7D00 PC1.1 0x005E3DD0 PC1.0 0x005E3F30 XB1.0 ?.
    virtual void InitiateGetUpPackage();                           // C8
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F10E0 XB1.2.1 0x82393820 PC1.2 0x005F0F20 PC1.1 0x005DDD30 PC1.0 0x005DDE50 XB1.0 ?.
    virtual const NiPoint3& GetLocationOnReference();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5EC0 XB1.2.1 0x82383850 PC1.2 0x005E5D10 PC1.1 0x005D4130 PC1.0 0x005D42B0 XB1.0 ?.
    virtual void ResetInventory(bool abLeveledOnly);               // 61
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5FC0 XB1.2.1 0x82383CB8 PC1.2 0x005E5E10 PC1.1 0x005DA3C0 PC1.0 0x005DA4E0 XB1.0 ?.
    virtual void SetAlpha(float afNewAlpha);                         // C9
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E60B0 XB1.2.1 0x82383DB8 PC1.2 0x005E5F00 PC1.1 0x005DA4A0 PC1.0 0x005DA5C0 XB1.0 ?.
    virtual float GetAlpha();                                        // CA
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006010B0 XB1.2.1 0x82383E40 PC1.2 0x00600EF0 PC1.1 0x005EA280 PC1.0 0x005EA370 XB1.0 ?.
    virtual void StartCombat(Actor* apTarget, bool abForceCombat, bool abIsAggressor,
                             bool abfleeing, SInt32 iPriority, bool bCastSpell); // CB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6190 XB1.2.1 0x82384820 PC1.2 0x005E5FE0 PC1.1 0x005D42D0 PC1.0 0x005D4450 XB1.0 ?.
    virtual CombatController* GetCombatController();               // CC
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6110 XB1.2.1 0x82384700 PC1.2 0x005E5F60 PC1.1 0x005D4250 PC1.0 0x005D43D0 XB1.0 ?.
    virtual bool IsInCombat(bool abSearching);                             // CD
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0AF0 XB1.2.1 0x82384850 PC1.2 0x005E08E0 PC1.1 0x005D42F0 PC1.0 0x005D4470 XB1.0 ?.
    virtual Actor* GetCombatTarget();                            // CE
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E61B0 XB1.2.1 0x823848A0 PC1.2 0x005E6000 PC1.1 0x005DA4F0 PC1.0 0x005DA610 XB1.0 ?.
    virtual void UpdateCombat(float afElapsedTime);                    // CF
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F6330 XB1.2.1 0x82384FA0 PC1.2 0x005F6170 PC1.1 0x005EA7F0 PC1.0 0x005EA8E0 XB1.0 ?.
    virtual void StopCombat(Actor* apAttacker);                       // D0
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0B10 XB1.2.1 0x82384EE0 PC1.2 0x005E0900 PC1.1 0x005D4310 PC1.0 0x005D4490 XB1.0 ?.
    virtual void PerformOneRoundofCombat();                        // D1
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0CD0 XB1.2.1 0x82385900 PC1.2 0x005E0AC0 PC1.1 0x005D44F0 PC1.0 0x005D4670 XB1.0 ?.
    virtual float GetArmorRating();                                // D2
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetAttackDamage();                              // D3
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6160 XB1.2.1 0x823847B8 PC1.2 0x005E5FB0 PC1.1 0x005D42A0 PC1.0 0x005D4420 XB1.0 ?.
    virtual UInt32 IsYielding();                                   // D4
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsTresPassing() { return false; } // D5
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsFeeding() { return false; } // D6
    // True while running a feed package (type 0x1C); called non-virtually.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6FE0 XB1.2.1 0x8238BAC8 PC1.2 0x005E6E30 PC1.1 0x005D4E30 PC1.0 0x005D4FB0 XB1.0 ?.
    bool IsSurfacing();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsProcessingTresPassAlarm() { return false; } // D7
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetUsesAttackPercents() { return false; } // D8
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool Unk_D9(UInt32 auiArg);                            // D9
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool CanRunNaturalMagickaRegen() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool CanRunNaturalHealthRegen() const;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005FAAE0 XB1.2.1 0x8236DB40 PC1.2 0x005FA920 PC1.1 0x005EE450 PC1.0 0x005EE540 XB1.0 ?.
    virtual void UpdateTimedSystems(float afClockTime);               // DA
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void OpponentYields(class Actor * apOpponent) // DB
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool WouldAcceptYield(Actor* apYieldingOpponent) { return false; } // DC
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2070 XB1.2.1 0x82365C58 PC1.2 0x005E1ED0 PC1.1 0x005D6AD0 PC1.0 0x005D6BF0 XB1.0 ?.
    virtual void ModifyDispositionTowardActor(Actor* apActor, float afamount); // DD
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E21A0 XB1.2.1 0x82365DB8 PC1.2 0x005E2000 PC1.1 0x005D6BD0 PC1.0 0x005D6CF0 XB1.0 ?.
    virtual float GetDispositionModifierTowardActor(Actor* apTarget); // DE
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E21D0 XB1.2.1 ? PC1.2 0x005E2030 PC1.1 - PC1.0 - XB1.0 ?.
    void RemoveDispostionModifierForActor(Actor* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005F0260 XB1.2.1 0x8238D300 PC1.2 0x005F00A0 PC1.1 0x005DB820 PC1.0 0x005DB940 XB1.0 ?.
    virtual void SetStartingPosition();                                         // DF
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual Creature* GetHorse() { return 0; } // E0
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetHorse(Creature* apHorse) // E1
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual Character* GetRider() { return 0; } // E2
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetRider(Character* apRider) // E3
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E58C0 XB1.2.1 0x8237F208 PC1.2 0x005E5710 PC1.1 0x005D3EC0 PC1.0 0x005D4040 XB1.0 ?.
    virtual bool HasBeenAttacked();                                         // E4
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E58D0 XB1.2.1 0x8237F220 PC1.2 0x005E5720 PC1.1 0x005D3ED0 PC1.0 0x005D4050 XB1.0 ?.
    virtual void SetBeenAttacked(bool abFlag);                              // E5
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005EE760 XB1.2.1 0x82388420 PC1.2 0x005EE5A0 PC1.1 0x005E25E0 PC1.0 0x005E2700 XB1.0 ?.
    virtual void HitMe(Actor* apAttacker, float afDamage, float afBlockMult, const NiPoint3& arHitFrom, const NiPoint3& arHitTo); // E6
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void UseSkill(ActorValue::Index aiWhichSkill, float afUsage, TESSkill* apSkill); // E8
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void UseSkill(ActorValue::Index aiWhichSkill, SKILL_ACTION aeSkillAction, float afModifier); // E7
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void StartAnimOn1stPerson(UInt16 asAnimGroup, ACTION_FLAGS aeFlags) // E9
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005FE380 XB1.2.1 0x8237E3B0 PC1.2 0x005FE1C0 PC1.1 0x005F0B70 PC1.0 0x005F0C60 XB1.0 ?.
    virtual void AttackedBy(Actor* apAttacker, ActiveEffect* apHostileEffect);      // EA
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x005FEBF0 XB1.2.1 0x8237F7B8 PC1.2 0x005FEA30 PC1.1 0x005F1410 PC1.0 0x005F1500 XB1.0 ?.
    virtual void AttackHandling(bool useAnimMult, ArrowProjectile* arrow, Actor* target);                         // EB
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005EDEC0 XB1.2.1 0x8237F4B0 PC1.2 0x005EDD00 PC1.1 0x005E1EE0 PC1.0 0x005E2000 XB1.0 ?.
    virtual void NonCombatHit(bool abPowerAttack, ArrowProjectile* apArrow, Actor* apTarget); // EC
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F5B70 XB1.2.1 0x8237F240 PC1.2 0x005F59B0 PC1.1 0x005E9430 PC1.0 0x005E9520 XB1.0 ?.
    virtual void HandleBlockedAttack(float afFullDamage, float afPercentageBlocked,
                                     Actor* apBlockingActor, ArrowProjectile* apArrow); // ED
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006034B0 XB1.2.1 0x8237E300 PC1.2 0x006032F0 PC1.1 0x005F0B30 PC1.0 0x005F0C20 XB1.0 ?.
    virtual void HandleHealthDamage(Actor* apAttacker, float afDamage); // EE

public:
    DIALOGUE_EMOTION ePersuasionEmotion;                   // 70. Name src: OR PDB
    float fEmotionValue;                    // 74. Name src: OR PDB
    bool bProcessMe;                    // 78. Name src: OR PDB
    UInt8 pad79[3];                 // 79. Name src: inferred
    Actor* pMyKiller;                   // 7C. Name src: OR PDB
    bool bMurderAlarm;                    // 80. Name src: OR PDB
    UInt8 pad81[3];                 // 81. Name src: inferred
    float fCheckMyDeadBodyTimer;                    // 84. Name src: OR PDB
    ModifierList pScriptModifiers; // 88. Name src: OR PDB
protected:
    BSSimpleList<CastPowerItem*> CastPowers; // 9C. Name src: OR PDB
    BSSimpleList<DispositionModifier*> DispModifierList; // A4. Name src: OR PDB
    float fTargetPriorityTimer;                    // AC. Name src: OR PDB
    ACTOR_LIFE_STATE eLifeState;               // B0 Name src: OR PDB. Name src: OR PDB
    BSSimpleList<TESPackage*> DonePackageList;      // B4. Name src: OR PDB
    float fLastUpdate;           // BC. Name src: OR PDB
    bool bDeadFlag;                    // C0. Name src: OR PDB
public:
    UInt8 padC1[3];                 // C1. Name src: inferred
protected:
    SInt32 iVisFlags;                   // C4. Name src: OR PDB
    bool bForceRun;                    // C8. Name src: OR PDB
    bool bForceSneak;                    // C9. Name src: OR PDB
    bool bForceUpdateQuestTarget;                     // CA. Name src: OR PDB
public:
    UInt8 padCB;                    // CB. Name src: inferred
protected:
    TESObjectREFR* pAddMovementBlocked;           // CC. Name src: OR PDB
    TESActorBase* pTemplateActorBase;          // D0. Name src: OR PDB
    Actor* pHorseRider;            // D4 ridden horse, or the rider of a horse. Name src: OR PDB
    bool bInWater;                    // D8. Name src: OR PDB
    bool bIsInLowFatigueState;      // D9. Name src: OR PDB
    bool bHasEnteredWaterSurface;   // DA. Name src: OR PDB
    bool bHasEnteredUnderWater;     // DB. Name src: OR PDB
    float fHeadTrackTimer;                    // DC. Name src: OR PDB
    bool bWasInFrustum;                    // E0. Name src: OR PDB
public:
    UInt8 padE1[3];                 // E1. Name src: inferred
protected:
    Actor* pDialogueItemTarget;                   // E4. Name src: OR PDB
    NiPoint3 EditorLocCoord;           // E8. Name src: OR PDB
    float fEditorLocZRot;           // F4. Name src: OR PDB
    TESForm* pEditorLocForm;          // F8 cell, or worldspace for exteriors. Name src: OR PDB
    bool bSetOnDeath;                    // FC. Name src: OR PDB
    bool bContainerReset;                    // FD. Name src: OR PDB
    bool bHasTakenFallDamage;       // FE. Name src: OR PDB
public:
    UInt8 padFF;                    // FF. Name src: inferred
    float fUpdateTargetTimer;                   // 100. Name src: OR PDB
    // FUNCTION PC1.2.1 F0x0065BE10 XB1.2.1 ? PC1.2 F0x0065B940 PC1.1 F0x006474F0 PC1.0 F0x00647700 XB1.0 ?.
    Actor();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1880 XB1.2.1 0x82364840 PC1.2 0x005E16E0 PC1.1 0x005D6280 PC1.0 0x005D63A0 XB1.0 ?.
    Actor(bool abAddToProcessList);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0270 XB1.2.1 0x82365B28 PC1.2 0x005E0060 PC1.1 0x005D1D20 PC1.0 0x005D1EB0 XB1.0 ?.
    virtual void SetActionComplete(bool abValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E2010 XB1.2.1 0x82365BA0 PC1.2 0x005E1E70 PC1.1 0x005D1D60 PC1.0 0x005D1EF0 XB1.0 ?.
    virtual void SetMovementComplete(bool abValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E03B0 XB1.2.1 ? PC1.2 0x005E01A0 PC1.1 0x005D1ED0 PC1.0 0x005D2060 XB1.0 ?.
    bool IsRunningRunOnce();
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E7A60 XB1.2.1 0x8238D840 PC1.2 0x005E78B0 PC1.1 0x005DB830 PC1.0 0x005DB950 XB1.0 ?.
    void UpdateCastPowers(float afElapsedTime);
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005EF930 XB1.2.1 0x823893D0 PC1.2 0x005EF770 PC1.1 0x005E35C0 PC1.0 0x005E3720 XB1.0 ?.
    void StopCurrentDialogue();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82389480 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void ResetFaceData();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E96E0 XB1.2.1 0x82392B60 PC1.2 0x005E9530 PC1.1 0x005D5860 PC1.0 0x005D59B0 XB1.0 ?.
    const char* GetPickUpSoundName(TESBoundObject* apobjREFR, bool abPickUp, bool abUse);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E99C0 XB1.2.1 0x82392F50 PC1.2 0x005E9810 PC1.1 0x005D5B50 PC1.0 0x005D5CA0 XB1.0 ?.
    void PlayPickUpSound(TESBoundObject* apobjREFR, bool abPickUp, bool abUse);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F80D0 XB1.2.1 0x8238CBD0 PC1.2 0x005F7F10 PC1.1 0x005E4060 PC1.0 0x005E41C0 XB1.0 ?.
    void InitiateClearMountPositionPackage();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F2530 XB1.2.1 0x823705C0 PC1.2 0x005F2370 PC1.1 0x005E5EB0 PC1.0 0x005E5FF0 XB1.0 ?.
    void RestoreHealth(float afSecondsElapsed);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005EA1A0 XB1.2.1 0x823954D0 PC1.2 0x005E9FF0 PC1.1 0x005DE300 PC1.0 0x005DE420 XB1.0 ?.
    void InitLightingPropertyPtr(NiAVObject* apObject);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E9670 XB1.2.1 ? PC1.2 0x005E94C0 PC1.1 0x005D5790 PC1.0 0x005D58E0 XB1.0 ?.
    bool IsRefractive();
    // Alpha multiplier of the process, 1 without one.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0AC0 XB1.2.1 ? PC1.2 0x005E08B0 PC1.1 0x005D4230 PC1.0 0x005D43B0 XB1.0 ?.
    float GetAlphaMult();
    // Process value against its current target, 50 without a process.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0DD0 XB1.2.1 0x82386D90 PC1.2 0x005E0BC0 PC1.1 0x005D4770 PC1.0 0x005D48F0 XB1.0 ?.
    float GetDispositionForEmotions();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F8000 XB1.2.1 0x8238CAF8 PC1.2 0x005F7E40 PC1.1 0x005E3FA0 PC1.0 0x005E4100 XB1.0 ?.
    void InitiateDoNothingPackage();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E13D0 XB1.2.1 0x823953B8 PC1.2 0x005E11D0 PC1.1 0x005D5E30 PC1.0 0x005D5F80 XB1.0 ?.
    void ReloadTargets(bool abReload);
protected:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F0750 XB1.2.1 0x82392060 PC1.2 0x005F0590 PC1.1 0x005DD170 PC1.0 0x005DD290 XB1.0 ?.
    bool CheckSummonedActor();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E34B0 XB1.2.1 0x823677F0 PC1.2 0x005E3310 PC1.1 0x005D2370 PC1.0 0x005D2500 XB1.0 ?.
    bool IsAllowedToFall();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6D70 XB1.2.1 ? PC1.2 0x005E6BC0 PC1.1 0x005D4B30 PC1.0 0x005D4CB0 XB1.0 ?.
    void SetWantWeaponDrawn(bool abTF);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E14A0 XB1.2.1 ? PC1.2 0x005E12A0 PC1.1 0x005D5F00 PC1.0 0x005D6050 XB1.0 ?.
    Actor* GetCommandingActor();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E05F0 XB1.2.1 ? PC1.2 0x005E03E0 PC1.1 0x005D23E0 PC1.0 0x005D2570 XB1.0 ?.
    void ClearMoveMode(UInt16 auiMoveMode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0610 XB1.2.1 ? PC1.2 0x005E0400 PC1.1 0x005D2400 PC1.0 0x005D2590 XB1.0 ?.
    void SetMoveMode(UInt16 auiMoveMode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E13A0 XB1.2.1 ? PC1.2 0x005E11A0 PC1.1 0x005D5E00 PC1.0 0x005D5F50 XB1.0 ?.
    bool QDoubleGravity();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4A00 XB1.2.1 0x82375B30 PC1.2 0x005E4860 PC1.1 0x005D3690 PC1.0 0x005D3820 XB1.0 ?.
    bool HasObjects(TESBoundObject* apObj, PACKAGE_OBJECT_TYPE aeFormID, SInt32 ainumber, UInt32 aId, PACKAGE_OBJECT_TYPE& aeMatchId);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E8DE0 XB1.2.1 ? PC1.2 0x005E8C30 PC1.1 0x005D5680 PC1.0 0x005D57D0 XB1.0 ?.
    void AddChangeFlagsForPackage(TESPackage* apPackage);
    // Change flags a created package needs saved with the actor.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E8D90 XB1.2.1 ? PC1.2 0x005E8BE0 PC1.1 0x005D5630 PC1.0 0x005D5780 XB1.0 ?.
    UInt32 GetChangeFlagsForPackage(TESPackage* apPackage);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E9690 XB1.2.1 0x82391FC8 PC1.2 0x005E94E0 PC1.1 0x005D57B0 PC1.0 0x005D5900 XB1.0 ?.
    void ClearProcessItems();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005EB400 XB1.2.1 0x82368550 PC1.2 0x005EB240 PC1.1 0x005DEC80 PC1.0 0x005DEDA0 XB1.0 ?.
    bool MoveToSafePoint();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1E90 XB1.2.1 0x823658C8 PC1.2 0x005E1CF0 PC1.1 0x005D6800 PC1.0 0x005D6920 XB1.0 ?.
    bool SwimsOnly();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0E10 XB1.2.1 ? PC1.2 0x005E0C00 PC1.1 0x005D48B0 PC1.0 0x005D4A30 XB1.0 ?.
    void SetAlert(bool abflag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0E30 XB1.2.1 ? PC1.2 0x005E0C20 PC1.1 0x005D48D0 PC1.0 0x005D4A50 XB1.0 ?.
    bool GetAlert();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5480 XB1.2.1 ? PC1.2 0x005E52E0 PC1.1 0x005D3AA0 PC1.0 0x005D3C30 XB1.0 ?.
    bool GetShouldCheckMagicNode();
    // Defined in Actor.cpp. Name src: OR PDB
    void SetShouldCheckMagicNode(bool abCheck);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0A60 XB1.2.1 ? PC1.2 0x005E0850 PC1.1 0x005D3C50 PC1.0 0x005D3DD0 XB1.0 ?.
    float GetFatigue();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1F40 XB1.2.1 ? PC1.2 0x005E1DA0 PC1.1 0x005D1C60 PC1.0 0x005D1DF0 XB1.0 ?.
    TESWorldSpace* GetEditorLocationWorld();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0200 XB1.2.1 ? PC1.2 0x005DFFF0 PC1.1 0x005D1CB0 PC1.0 0x005D1E40 XB1.0 ?.
    void SetEditorLocation(TESWorldSpace* apWorldSpace, TESObjectCELL* apCell, const NiPoint3& apPos, float afAngleZ);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0630 XB1.2.1 0x8236BE10 PC1.2 0x005E0420 PC1.1 0x005D2420 PC1.0 0x005D25B0 XB1.0 ?.
    bool CheckMoveMode(UInt16 asMovementFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E0970 XB1.2.1 ? PC1.2 0x005E0760 PC1.1 0x005D3710 PC1.0 0x005D38A0 XB1.0 ?.
    float GetSpellCost(MagicItem* apSpell);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E10A0 XB1.2.1 0x8238D250 PC1.2 0x005E0E90 PC1.1 0x005D4FA0 PC1.0 0x005D5120 XB1.0 ?.
    DETECTION_LEVEL GetDetectionLevelValue(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1A50 XB1.2.1 0x82364CF0 PC1.2 0x005E18B0 PC1.1 0x005D1BB0 PC1.0 0x005D1D40 XB1.0 ?.
    char GetLastTurn();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1A80 XB1.2.1 0x82364D68 PC1.2 0x005E18E0 PC1.1 0x005D1BE0 PC1.0 0x005D1D70 XB1.0 ?.
    void SetLastTurn(char acVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1C30 XB1.2.1 0x82365628 PC1.2 0x005E1A90 PC1.1 0x005D6600 PC1.0 0x005D6720 XB1.0 ?.
    bool DoesSwim();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool DoesWalk();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E3400 XB1.2.1 0x8236BCB0 PC1.2 0x005E3260 PC1.1 0x005D8410 PC1.0 0x005D8530 XB1.0 ?.
    bool IsAllowedToSwim();
    // Whether the actor may enter deep water.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005EA640 XB1.2.1 ? PC1.2 0x005EA480 PC1.1 0x005D68A0 PC1.0 0x005D69C0 XB1.0 ?.
    bool BreathesUnderwater();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005EC1F0 XB1.2.1 0x8236BF78 PC1.2 0x005EC030 PC1.1 0x005D84C0 PC1.0 0x005D85E0 XB1.0 ?.
    float CalcPointDesirability(class TESPathGridPoint* apPoint);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E3290 XB1.2.1 0x8236B758 PC1.2 0x005E30F0 PC1.1 0x005D21D0 PC1.0 0x005D2360 XB1.0 ?.
    bool IsHorse();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1E30 XB1.2.1 0x82365838 PC1.2 0x005E1C90 PC1.1 0x005D67A0 PC1.0 0x005D68C0 XB1.0 ?.
    bool HasNoRumors();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4080 XB1.2.1 ? PC1.2 0x005E3EE0 PC1.1 0x005D2F20 PC1.0 0x005D30B0 XB1.0 ?.
    const char* GetCurrentPackageType();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E6B70 XB1.2.1 0x82389CD0 PC1.2 0x005E69C0 PC1.1 0x005D4920 PC1.0 0x005D4AA0 XB1.0 ?.
    bool IsinSpectator();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1F90 XB1.2.1 ? PC1.2 0x005E1DF0 PC1.1 0x005D6A60 PC1.0 0x005D6B80 XB1.0 ?.
    SInt32 GetActorBaseEnergyLevel();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E8870 XB1.2.1 ? PC1.2 0x005E86C0 PC1.1 0x005D5260 PC1.0 0x005D53B0 XB1.0 ?.
    bool OffersServicesPackage();
    // Barter gold of the actor.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1CF0 XB1.2.1 0x82365768 PC1.2 0x005E1B50 PC1.1 0x005D6690 PC1.0 0x005D67B0 XB1.0 ?.
    bool GetUseWeaponShield();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4400 XB1.2.1 0x82374F30 PC1.2 0x005E4260 PC1.1 0x005D32C0 PC1.0 0x005D3450 XB1.0 ?.
    ItemChange* GetBestFoodItem();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4420 XB1.2.1 0x82374F98 PC1.2 0x005E4280 PC1.1 0x005D32E0 PC1.0 0x005D3470 XB1.0 ?.
    SInt32 GetGoldAmount();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E3DC0 XB1.2.1 ? PC1.2 0x005E3C20 PC1.1 0x005D2DC0 PC1.0 0x005D2F50 XB1.0 ?.
    class PackageLocation* GetCurrentPackageLocation();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool MagicTargetIsActor() { return true; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00601B80 XB1.2.1 0x8238AB88 PC1.2 0x006019C0 PC1.1 0x005EC120 PC1.0 0x005EC210 XB1.0 ?.
    void EvaluatePackage();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E3C80 XB1.2.1 0x8236CD10 PC1.2 0x005E3AE0 PC1.1 0x005D2C80 PC1.0 0x005D2E10 XB1.0 ?.
    float GetFlySpeed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4B00 XB1.2.1 0x82377B08 PC1.2 0x005E4960 PC1.1 0x005D9810 PC1.0 0x005D9930 XB1.0 ?.
    void DispelPermanentMagic();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E4DD0 XB1.2.1 0x82377E30 PC1.2 0x005E4C30 PC1.1 0x005D99F0 PC1.0 0x005D9B10 XB1.0 ?.
    void PreloadPermanentMagic();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E65B0 XB1.2.1 0x82385918 PC1.2 0x005E6400 PC1.1 0x005D4540 PC1.0 0x005D46C0 XB1.0 ?.
    float GetCurrentSpeed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E8B80 XB1.2.1 0x82390750 PC1.2 0x005E89D0 PC1.1 0x005D5470 PC1.0 0x005D55C0 XB1.0 ?.
    bool GetShouldUseTorch();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005EAE70 XB1.2.1 0x82367978 PC1.2 0x005EACB0 PC1.1 0x005D7BE0 PC1.0 0x005D7D00 XB1.0 ?.
    void EndInterruptPackage();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F25F0 XB1.2.1 0x82370790 PC1.2 0x005F2430 PC1.1 0x005E6000 PC1.0 0x005E6140 XB1.0 ?.
    void RestoreMagicka(float afSecondsElapsed, bool bIgnoreSpell);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F48D0 XB1.2.1 0x8237A318 PC1.2 0x005F4710 PC1.1 0x005E8B80 PC1.0 0x005E8C70 XB1.0 ?.
    bool StartAttack(ANIM_GROUP_ENUM aeAttack);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005F4AE0 XB1.2.1 0x8237A6B8 PC1.2 0x005F4920 PC1.1 0x005E8DE0 PC1.0 0x005E8ED0 XB1.0 ?.
    bool SetBlock(bool abBlock);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005F8170 XB1.2.1 0x8238CC98 PC1.2 0x005F7FB0 PC1.1 0x005E4100 PC1.0 0x005E4260 XB1.0 ?.
    void InitiateSummonCreatureDefendPackage(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005FAA70 XB1.2.1 0x8236B5E8 PC1.2 0x005FA8B0 PC1.1 0x005EE380 PC1.0 0x005EE470 XB1.0 ?.
    UInt32 GetBarterGoldBase();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005FC090 XB1.2.1 0x823765A8 PC1.2 0x005FBED0 PC1.1 0x005EECC0 PC1.0 0x005EEDB0 XB1.0 ?.
    bool CheckAttackDisarm(Actor* apTarget, ActorValue::Index aeWeaponSkill);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetInWater();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetForceSneak() { return bForceSneak ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetForceRun() { return bForceRun ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetForceRun(bool abForceRun) { bForceRun = abForceRun; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetForceSneak(bool abForceSneak) { bForceSneak = abForceSneak; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Actor* GetDialogueItemTarget() { return pDialogueItemTarget; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDialogueItemTarget(Actor* apTarget) { pDialogueItemTarget = apTarget; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1260 XB1.2.1 0x823921C0 PC1.2 0x005E1050 PC1.1 0x005D57F0 PC1.0 0x005D5940 XB1.0 ?.
    static bool EvaluateReferenceforHorseMarker(TESObjectREFR* apRef, intptr_t aiFilterData);
};

// Lockpick item.
// GLOBAL PC1.2.1 0x00B35EC8 XB1.2.1 ? PC1.2 0x00B35EC8 PC1.1 0x00AF3718 PC1.0 0x00ADB498 XB1.0 ?. Name src: OR PDB
extern TESForm* pLockpick;
// Skeleton key item.
// GLOBAL PC1.2.1 0x00B35ECC XB1.2.1 ? PC1.2 0x00B35ECC PC1.1 0x00AF371C PC1.0 0x00ADB49C XB1.0 ?. Name src: OR PDB
extern TESForm* pSkeletonKey;
// Setters of the lockpicking globals. Names unknown.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1830 XB1.2.1 0x823956D0 PC1.2 0x005E16A0 PC1.1 0x005D6230 PC1.0 0x005D6360 XB1.0 ?.
inline MagicCaster* Actor::GetMagicCaster()
{
    return this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E17E0 XB1.2.1 0x82395678 PC1.2 0x005E1650 PC1.1 0x005D6200 PC1.0 0x005D6330 XB1.0 ?.
inline bool Actor::IsParalyzed()
{
    return GetActorValue(ActorValue::PARALYSIS) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1800 XB1.2.1 0x82395620 PC1.2 0x005E1670 PC1.1 0x005D6210 PC1.0 0x005D6340 XB1.0 ?.
inline float Actor::GetAcrobatics()
{
    return GetActorValue(ActorValue::ACROBATICS) / 100.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1840 XB1.2.1 0x823956B8 PC1.2 0x005E16B0 PC1.1 0x005D6240 PC1.0 0x005D6370 XB1.0 ?.
inline MagicTarget* Actor::GetMagicTarget()
{
    return this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1860 XB1.2.1 0x82395600 PC1.2 0x005E16C0 PC1.1 0x005D6260 PC1.0 0x005D6380 XB1.0 ?.
inline TESObjectREFR* Actor::GetCasterStatsObject()
{
    return this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E1870 XB1.2.1 0x823955F8 PC1.2 0x005E16D0 PC1.1 0x005D6270 PC1.0 0x005D6390 XB1.0 ?.
inline TESObjectREFR* Actor::GetTargetStatsObject()
{
    return this;
}

extern TESObjectCELL* pLastCheckedPointCell;

// Name src: inferred.
// FUNCTION PC1.2.1 0x005F8890 XB1.2.1 ? PC1.2 0x005F86D0 PC1.1 0x005ED180 PC1.0 0x005ED270 XB1.0 ?.
void PrintActorInfo(Actor* apActor, SInt32 aiLineHeight, SInt32* apY, SInt32* apY2);

extern bool g_bGethitEnabled;

#endif
