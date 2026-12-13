// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/NonActorMagicCaster.h).
#ifndef GAME_NONACTORMAGICCASTER_H
#define GAME_NONACTORMAGICCASTER_H

#include "Oblivion/Magic/MagicCaster.h"
#include "TESShared/ExtraDataList.h"

class MagicTarget;

class TESObjectREFR;

// Magic caster of a reference that is not an actor, kept as extra data.
// Type location src: OR PDB.
// CLASS NonActorMagicCaster. Name src: EXE
class NonActorMagicCaster : public BSExtraData, public MagicCaster
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class ExtraDataList;
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2FE0 XB1.2.1 ? PC1.2 0x006A2BA0 PC1.1 0x0068B2D0 PC1.0 0x0068B570 XB1.0 ?.
    NonActorMagicCaster(TESObjectREFR* apCasterObject);
    // FUNCTION PC1.2.1 0x006A3210 XB1.2.1 ? PC1.2 0x006A2DD0 PC1.1 0x0068B510 PC1.0 0x0068B780 XB1.0 ?.
    virtual ~NonActorMagicCaster();
private:
    // Stops the caster's spell effects on its reference.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A3060 XB1.2.1 0x82460310 PC1.2 0x006A2C20 PC1.1 0x0068B370 PC1.0 0x0068B5E0 XB1.0 ?.
    void CleanUpOtherMobileObjects();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A6D70 XB1.2.1 ? PC1.2 F0x006A2B90 PC1.1 0x0068B340 PC1.0 F0x0066ACA0 XB1.0 ?.
    void SetCasterStatsObject(TESObjectREFR* apCaster);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0095F870 XB1.2.1 0x82838670 PC1.2 0x0053AEC0 PC1.1 F0x007B5FA0 PC1.0 F0x005300C0 XB1.0 ?.
    virtual TESObjectREFR* GetCasterStatsObject();                         // C:08
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
    virtual MagicItem* GetCurrentSpell();                // C:0C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2FC0 XB1.2.1 0x82629548 PC1.2 F0x009008D0 PC1.1 0x0068B350 PC1.0 0x00668AE0 XB1.0 ?.
    virtual void SetCurrentSpell(MagicItem* apCurrentSpell);       // C:0D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00780D10 XB1.2.1 ? PC1.2 F0x00810390 PC1.1 F0x00669FC0 PC1.0 F0x0049EA40 XB1.0 ?.
    virtual MagicTarget* GetDesiredTarget();                      // C:0E
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A2FD0 XB1.2.1 0x82460308 PC1.2 0x0068C3F0 PC1.1 0x0068B360 PC1.0 F0x0066AD30 XB1.0 ?.
    virtual void SetDesiredTarget(MagicTarget* apDesiredTarget);              // C:0F

private:
    MagicItem* pCurrentSpell;          // 18. Name src: OR PDB
    MagicTarget* pDesiredTarget;     // 1C. Name src: OR PDB
    TESObjectREFR* pCasterObject;             // 20. Name src: OR PDB
};

#endif
