// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicCaster.h).
#ifndef TESSHARED_MAGICCASTER_H
#define TESSHARED_MAGICCASTER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/Magic/MagicLight.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/MagicItem.h"
#include "Types.h"

class MagicItem;
class NiAVObject;
class SpellItem;
class MagicTarget;
class ActiveEffect;
class NiNode;
class Actor;
class TESObjectLIGH;
class TESObjectCELL;
class TESObjectREFR;
class NiLight;
class EffectItem;
class TESBoundObject;

class MagicCaster;

// Something that can cast spells (actors and non-actor casters).
// CLASS MagicCaster. Name src: EXE
class hkRigidBody;
// Type location src: OR PDB.
class MagicCaster
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class ExtraDataList;
    friend class Actor;
    friend class MagicSystem;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMagicLight(MagicLight* a) { pLight = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MagicLight* GetMagicLight();
    // FUNCTION PC1.2.1 0x00699140 XB1.2.1 ? PC1.2 0x00698AA0 PC1.1 0x00681B20 PC1.0 0x00681E40 XB1.0 ?.
    MagicCaster();
private:
    // Adds a target of the cast. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006990B0 XB1.2.1 ? PC1.2 0x00698A10 PC1.1 0x00681BA0 PC1.0 0x00681EC0 XB1.0 ?.
    bool AddTarget(MagicTarget* apTarget, NiPoint3 aSourceLoc, MagicItem* apSpell, ActiveEffect* apActiveEffect, bool abAreaTarget);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x006992F0 XB1.2.1 0x82454A08 PC1.2 0x00698C50 PC1.1 0x00682340 PC1.0 0x00682650 XB1.0 ?.
    void FindTargetsInArea(class MagicItem* apItem, class ActiveEffect* apEffect, class TESObjectCELL* apCell, NiPoint3 aPos,
        class MagicTarget* apExclude, class MagicProjectile* apProjectile, BSSimpleList<class MobileObject*>* apRefs,
        bool& apbSkillUsed, float afScale);
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum State
    {
        NO_SPELL = 0,
        AIM = 1,
        CAST = 2,
        RELEASE = 3,
        FIND_TARGETS = 4,
        ERR_SPELL_DISABLED = 5,
        ERR_ALREADY_CASTING = 6,
        ERR_CANNOT_CAST = 7,
    };
    // Looks up the caster saved as a form ID.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006990E0 XB1.2.1 0x82456780 PC1.2 0x00698A40 PC1.1 0x006820A0 PC1.0 0x006823C0 XB1.0 ?.
    static MagicCaster* GetMagicCasterByNumericID(UInt32 formID);
    // Casts a spell at a point in a cell.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069BA90 XB1.2.1 0x82454D10 PC1.2 0x0069B3F0 PC1.1 0x006840B0 PC1.0 0x006843C0 XB1.0 ?.
    void FindTargets(MagicItem* apSpell, TESObjectCELL* apCell, NiPoint3 aLocation, MagicProjectile* apProjectile, TESObjectREFR* apCollidee, bool abLoadCast, float afPowerScale, float afAreaScale);
    // Name src: OR PDB
    void FindTargets(MagicItem*, MagicProjectile*, TESObjectREFR*, bool, float, float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00699C70 XB1.2.1 0x824566D0 PC1.2 0x006995D0 PC1.1 0x00682030 PC1.0 0x00682350 XB1.0 ?.
    UInt32 GetMagicCasterFormID();
    // Returns the caster as an actor, if it is one.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00699050 XB1.2.1 0x824532B0 PC1.2 0x006989B0 PC1.1 0x00681B40 PC1.0 0x00681E60 XB1.0 ?.
    Actor* GetCasterAsActor();
    // Whether the item's active health damage on the target would kill it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00699EB0 XB1.2.1 0x82455448 PC1.2 0x00699810 PC1.1 0x00682780 PC1.0 0x00682A90 XB1.0 ?.
    bool CheckWillKill(MagicTarget* apTarget, MagicItem* apSpell);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00699900 XB1.2.1 0x82455E08 PC1.2 0x00699260 PC1.1 0x00681D10 PC1.0 0x00682030 XB1.0 ?.
    void ExplodeActor(Actor* apTargetActor, NiPoint3 aSourceLoc, EffectItem* apDominantEffect, float afSpellCost);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069A750 XB1.2.1 0x82455660 PC1.2 0x0069A0B0 PC1.1 0x00683370 PC1.0 0x00683680 XB1.0 ?.
    void DoExplosion(NiPoint3 aSourceLoc, TESObjectCELL* apCell, MagicItem* apSpell, EffectItem* apDominantEffect,
        BSSimpleList<MobileObject*>* aTargetList, float afPowerScale, float afAreaScale);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00699DA0 XB1.2.1 0x82453940 PC1.2 0x00699700 PC1.1 0x00682CD0 PC1.0 0x00682FE0 XB1.0 ?.
    void InterruptCast();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069BEC0 XB1.2.1 0x82453690 PC1.2 0x0069B820 PC1.1 0x006844A0 PC1.0 0x006847B0 XB1.0 ?.
    void ReleaseCast(TESBoundObject* apSource);
    // Casts a magic item.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00699190 XB1.2.1 0x82453318 PC1.2 0x00698AF0 PC1.1 0x00682200 PC1.0 0x00682510 XB1.0 ?.
    bool CastSpell(MagicItem* apSpell, MagicTarget* apDesiredTarget, bool abLoadCast);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00699C10 XB1.2.1 0x82459B70 PC1.2 0x00699570 PC1.1 0x00681FD0 PC1.0 0x006822F0 XB1.0 ?.
    void UpdateLight(float timeDelta);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00699080 XB1.2.1 ? PC1.2 0x006989E0 PC1.1 0x00681B70 PC1.0 0x00681E90 XB1.0 ?.
    void UpdateCaster(float afTimeDelta);
    // Casts the current magic item.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069AF30 XB1.2.1 0x82453B78 PC1.2 0x0069A890 PC1.1 0x006837C0 PC1.0 0x00683AD0 XB1.0 ?.
    void FindTargets(float afEffectStrength, TESBoundObject* apSource, bool abLoadCast);
private:
    // Adds the actors an area effect at a point reaches.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069AC50 XB1.2.1 0x82456848 PC1.2 0x0069A5B0 PC1.1 0x00683090 PC1.0 0x006833A0 XB1.0 ?.
    void FindExplosionLOS(MagicItem* apSpell, MagicSystem::Range aeRange, NiPoint3 aSpellLocation, BSSimpleList<MobileObject*>* apActorList);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0069A060 XB1.2.1 0x82456168 PC1.2 0x006999C0 PC1.1 0x00682900 PC1.0 0x00682C10 XB1.0 ?.
    void FireProjectile();
private:
    // Whether an actor is in line of sight of a point.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069A490 XB1.2.1 0x82456CB0 PC1.2 0x00699DF0 PC1.1 0x00682DD0 PC1.0 0x006830E0 XB1.0 ?.
    bool RunExplosionLOSPick(NiPoint3 aLocation, Actor* apTarget);
public:
    // FUNCTION PC1.2.1 0x00699160 XB1.2.1 0x82453248 PC1.2 0x00698AC0 PC1.1 0x006821D0 PC1.0 0x006824E0 XB1.0 ?.
    ~MagicCaster();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void EndAim();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069BE00 XB1.2.1 0x82453558 PC1.2 0x0069B760 PC1.1 0x006843F0 PC1.0 0x00684700 XB1.0 ?.
    virtual void CastAbility(SpellItem* spell, bool arg);  // 00
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069BE40 XB1.2.1 0x824535C8 PC1.2 0x0069B7A0 PC1.1 0x00684430 PC1.0 0x00684740 XB1.0 ?.
    virtual void TransferDisease(SpellItem* spell, MagicTarget* target, bool abLoadCast); // 01
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069BE90 XB1.2.1 0x82453640 PC1.2 0x0069B7F0 PC1.1 0x00684470 PC1.0 0x00684780 XB1.0 ?.
    virtual void CastWornEnchantment(MagicItem* apMagicItem, TESBoundObject* apSource, bool abLoadCast);  // 02
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00699500 XB1.2.1 0x82455168 PC1.2 0x00698E60 PC1.1 0x00682540 PC1.0 0x00682850 XB1.0 ?.
    virtual MagicTarget* GetTouchTarget();                 // 03
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005EA2E0 XB1.2.1 ? PC1.2 0x0066AB60 PC1.1 F0x006542A0 PC1.0 F0x00401600 XB1.0 ?.
    virtual void StartAim();                                // 04
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0069C0C0 XB1.2.1 0x82457060 PC1.2 0x0069BA20 PC1.1 0x00684670 PC1.0 0x00684980 XB1.0 ?.
    virtual void StartCast();                    // 05
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void SpellCast(class MagicItem * apSpellCast,bool abSuccess) // 06 pays the cost of a cast
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00699120 XB1.2.1 0x82456818 PC1.2 0x00698A80 PC1.1 0x006820E0 PC1.0 0x00682400 XB1.0 ?.
    virtual bool CheckCast(MagicItem* apSpell, float* afEffectStrength, MagicItem::CannotCastReason* apReason, bool abUseBaseMagicka); // 07
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TESObjectREFR* GetCasterStatsObject(void) { return 0; } // 08
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiNode* GetMagicNode(void) { return 0; } // 09
private:
    // Name src: OR PDB
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006992A0 XB1.2.1 0x82453AE0 PC1.2 0x00698C00 PC1.1 0x006822F0 PC1.0 0x00682600 XB1.0 ?.
    virtual bool TargetSelf(ActiveEffect* effect);          // 0A
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005E5630 XB1.2.1 ? PC1.2 0x005E1340 PC1.1 0x005D3C40 PC1.0 0x005D1C40 XB1.0 ?.
    virtual float GetMagicEffectivenessModifier(bool ignoreFatigue, float fatigue); // 0B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual MagicItem* GetCurrentSpell(void) { return 0; } // 0C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetCurrentSpell(class MagicItem * apCurrentSpell) // 0D
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual MagicTarget* GetDesiredTarget(void) { return 0; } // 0E
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetDesiredTarget(MagicTarget* apDesiredTarget) // 0F
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00699090 XB1.2.1 0x82453B70 PC1.2 0x006989F0 PC1.1 0x00681B80 PC1.0 0x00681EA0 XB1.0 ?.
    virtual ActiveEffect* CreateActiveEffect(MagicItem* apSpell, EffectItem* apEffectItem, TESBoundObject* apSource);  // 10

public:
    // Casting state: 0 none, 1 aim, 2 cast, 4 find targets, 5 to 7 errors.
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    UInt32 GetCastingState() const;

protected:
    MagicLight* pLight;     // 04. Name src: OR PDB
private:
    MagicCaster::State eState;       // 08. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00699760 XB1.2.1 0x82455BE8 PC1.2 0x006990C0 PC1.1 0x00681BC0 PC1.0 0x00681EE0 XB1.0 ?.
    void ExplodeRigidBody(hkRigidBody* apRigidBody, NiPoint3 aSourceLoc, EffectItem* apDominantEffect, float afSpellCost);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MagicCaster::State GetState() { return eState; }
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069C0C0 XB1.2.1 0x82457060 PC1.2 0x0069BA20 PC1.1 0x00684670 PC1.0 0x00684980 XB1.0 ?.
inline void MagicCaster::StartCast()
{
    ReleaseCast(0);
}

#endif
