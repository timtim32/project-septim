// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/ValueModifierEffect.h).
#ifndef TESSHARED_VALUEMODIFIEREFFECT_H
#define TESSHARED_VALUEMODIFIEREFFECT_H

#include "Oblivion/Magic/ActiveEffect.h"
#include "TESShared/ActorValue.h"

// An effect that modifies an actor value.
class Actor;

// Type location src: OR PDB.
// CLASS ValueModifierEffect. Name src: EXE
class ValueModifierEffect : public ActiveEffect
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class AbsorbEffect;
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A82F0 XB1.2.1 0x824664A8 PC1.2 0x006A7EA0 PC1.1 0x0068FBB0 PC1.0 0x0068FDE0 XB1.0 ?.
    ValueModifierEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8350 XB1.2.1 0x82466538 PC1.2 0x006A7F00 PC1.1 0x0068FC10 PC1.0 0x0068FE40 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8800 XB1.2.1 0x82466A60 PC1.2 0x006A83B0 PC1.1 0x00690040 PC1.0 0x00690270 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8620 XB1.2.1 0x82466F48 PC1.2 0x006A81D0 PC1.1 0x0068FE80 PC1.0 0x006900B0 XB1.0 ?.
    virtual void FinishInitLoadGame(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void Revert(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A85F0 XB1.2.1 0x82466F08 PC1.2 0x006A81A0 PC1.1 0x0068FE60 PC1.0 0x00690090 XB1.0 ?.
    virtual bool IsCausingDamage();
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A81B0 XB1.2.1 0x824665C0 PC1.2 0x006A7D60 PC1.1 0x0068FA80 PC1.0 0x0068FCB0 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A81F0 XB1.2.1 0x82466688 PC1.2 0x006A7DA0 PC1.1 0x0068FAC0 PC1.0 0x0068FCF0 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A86F0 XB1.2.1 0x82466880 PC1.2 0x006A82A0 PC1.1 0x0068FF40 PC1.0 0x00690170 XB1.0 ?.
    virtual void Start();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A88D0 XB1.2.1 0x82466BD0 PC1.2 0x006A8480 PC1.1 0x00690100 PC1.0 0x00690330 XB1.0 ?.
    virtual void Finish();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006292C0 XB1.2.1 0x824451D8 PC1.2 0x00629090 PC1.1 0x00676270 PC1.0 0x00676590 XB1.0 ?.
    virtual void SetActorValue(ActorValue::Index actorValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00780F70 XB1.2.1 0x825DCE00 PC1.2 0x0093BAE0 PC1.1 0x0061B910 PC1.0 0x00948F80 XB1.0 ?.
    virtual ActorValue::Index GetActorValue();

protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8220 XB1.2.1 0x824670A0 PC1.2 0x006A7DD0 PC1.1 0x0068FAF0 PC1.0 0x0068FD20 XB1.0 ?.
    float CheckAdjustNoNegativeMagnitude(float afMagnitude);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A83D0 XB1.2.1 0x824666E8 PC1.2 0x006A7F80 PC1.1 0x0068FC80 PC1.0 0x0068FEB0 XB1.0 ?.
    void ShowAttributeReductionMessage();
private:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A84D0 XB1.2.1 0x82466D88 PC1.2 0x006A8080 PC1.1 0x0068FD70 PC1.0 0x0068FFA0 XB1.0 ?.
    void ModifyActorValue(Actor* actor, float amount);

protected:
    ActorValue::Index eWhichActorValue;              // 38. Name src: OR PDB
};

#endif
