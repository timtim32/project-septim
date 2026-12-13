// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/ScriptEffect.h).
#ifndef OBLIVION_SCRIPTEFFECT_H
#define OBLIVION_SCRIPTEFFECT_H

#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

class ScriptLocals;
class Script;

// Type location src: OR PDB.
// CLASS ScriptEffect. Name src: EXE
class ScriptEffect : public ActiveEffect
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // FUNCTION PC1.2.1 0x006A4580 XB1.2.1 0x825EDC30 PC1.2 0x006A4120 PC1.1 0x0068C820 PC1.0 0x0068CA50 XB1.0 ?.
    virtual ~ScriptEffect();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4420 XB1.2.1 ? PC1.2 0x006A3FC0 PC1.1 0x0068C4D0 PC1.0 0x0068C700 XB1.0 ?.
    ScriptEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A44A0 XB1.2.1 0x82461B00 PC1.2 0x006A4040 PC1.1 0x0068C540 PC1.0 0x0068C770 XB1.0 ?.
    virtual ActiveEffect* Copy();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A46B0 XB1.2.1 0x82461E20 PC1.2 0x006A4250 PC1.1 0x0068C6B0 PC1.0 0x0068C8E0 XB1.0 ?.
    virtual UInt16 GetSaveSize(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4810 XB1.2.1 0x82461A80 PC1.2 0x006A43B0 PC1.1 0x0068C890 PC1.0 0x0068CAC0 XB1.0 ?.
    virtual void Revert(Actor* apActor);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4520 XB1.2.1 0x82461B90 PC1.2 0x006A40C0 PC1.1 0x0068C5B0 PC1.0 0x0068C7E0 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4680 XB1.2.1 0x82461DA8 PC1.2 0x006A4220 PC1.1 0x0068C680 PC1.0 0x0068C8B0 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A45F0 XB1.2.1 0x82461C60 PC1.2 0x006A4190 PC1.1 0x0068C5F0 PC1.0 0x0068C820 XB1.0 ?.
    virtual void Start();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4620 XB1.2.1 0x82461CE8 PC1.2 0x006A41C0 PC1.1 0x0068C620 PC1.0 0x0068C850 XB1.0 ?.
    virtual void Finish();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4700 XB1.2.1 0x82461EA0 PC1.2 0x006A42A0 PC1.1 0x0068C6F0 PC1.0 0x0068C920 XB1.0 ?.
    virtual void SaveGame(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A4780 XB1.2.1 0x82461F48 PC1.2 0x006A4320 PC1.1 0x0068C770 PC1.0 0x0068C9A0 XB1.0 ?.
    virtual void LoadGame(Actor* apActor);

private:
    Script* pScript;                  // 38. Name src: OR PDB
    ScriptLocals* pEffectLocals;    // 3C. Name src: OR PDB
};

#endif
