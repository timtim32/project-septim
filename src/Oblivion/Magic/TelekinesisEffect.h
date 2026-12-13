// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/TelekinesisEffect.h).
#ifndef OBLIVION_TELEKINESISEFFECT_H
#define OBLIVION_TELEKINESISEFFECT_H

#include "BSHavok/bhkMouseSpringAction.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Types.h"

// Interface lookup used by telekinesis.

class bhkMouseSpringAction;
// Type location src: OR PDB.
// CLASS TelekinesisEffect. Name src: EXE
class TelekinesisEffect : public ValueModifierEffect
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A72B0 XB1.2.1 0x82465E20 PC1.2 0x006A6E60 PC1.1 0x0068ED80 PC1.0 0x0068EFD0 XB1.0 ?.
    virtual UInt16 GetSaveSize(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A7A80 XB1.2.1 0x82465370 PC1.2 0x006A7630 PC1.1 0x0068F420 PC1.0 0x0068F680 XB1.0 ?.
    virtual void Revert(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A72E0 XB1.2.1 0x82465E70 PC1.2 0x006A6E90 PC1.1 0x0068EDB0 PC1.0 0x0068F000 XB1.0 ?.
    virtual void SaveGame(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A7350 XB1.2.1 0x82465F08 PC1.2 0x006A6F00 PC1.1 0x0068EE20 PC1.0 0x0068F070 XB1.0 ?.
    virtual void LoadGame(Actor* apActor);
public:
    // The destructor is compiler-generated; see TelekinesisEffect.cpp.
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x006A73B0 XB1.2.1 0x824652F0 PC1.2 0x006A6F60 PC1.1 0x0068EE80 PC1.0 0x0068F0E0 XB1.0 ?.
    TelekinesisEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A79B0 XB1.2.1 0x82465DC8 PC1.2 0x006A7560 PC1.1 0x0068F360 PC1.0 0x0068F5C0 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A74E0 XB1.2.1 0x824653E8 PC1.2 0x006A7090 PC1.1 0x0068EF20 PC1.0 0x0068F180 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A7AC0 XB1.2.1 0x82465870 PC1.2 0x006A7670 PC1.1 0x0068F4D0 PC1.0 0x0068F730 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A7AA0 XB1.2.1 0x82465470 PC1.2 0x006A7650 PC1.1 0x0068F4B0 PC1.0 0x0068F710 XB1.0 ?.
    virtual void Start();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A7E70 XB1.2.1 0x82465BF0 PC1.2 0x006A7A20 PC1.1 0x0068F780 PC1.0 0x0068F9E0 XB1.0 ?.
    virtual void Finish();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A7A30 XB1.2.1 0x82465FE0 PC1.2 0x006A75E0 PC1.1 0x0068F3D0 PC1.0 0x0068F630 XB1.0 ?.
    virtual void FinishInitLoadGame(Actor* apActor);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A7560 XB1.2.1 0x824654B8 PC1.2 0x006A7110 PC1.1 0x0068EF90 PC1.0 0x0068F1F0 XB1.0 ?.
    void CreateSpring();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A7830 XB1.2.1 0x82465C40 PC1.2 0x006A73E0 PC1.1 0x0068F230 PC1.0 0x0068F490 XB1.0 ?.
    void RemoveSpring();

private:
    NiPointer<bhkMouseSpringAction> spSpring;      // 3C. Name src: OR PDB
    float fHoldDistance;                    // 40. Name src: OR PDB
    float fMoveVelocity;                    // 44. Name src: OR PDB
    TESObjectREFR* pRef;                   // 48. Name src: OR PDB
    bool bThrow;                    // 4C. Name src: OR PDB
    bool bFirstUpdate;                    // 4D. Name src: OR PDB
public:
    UInt8 pad4E[2];                 // 4E. Name src: inferred
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
    virtual bool CheckDeletedCaster(MagicCaster* apCaster);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00693E60 XB1.2.1 ? PC1.2 F0x0068C630 PC1.1 0x0068ED70 PC1.0 F0x0067B340 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
};

#endif
