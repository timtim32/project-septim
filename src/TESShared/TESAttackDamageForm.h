// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESAttackDamageForm.h).
#ifndef TESSHARED_TESATTACKDAMAGEFORM_H
#define TESSHARED_TESATTACKDAMAGEFORM_H

#include "TESShared/BaseFormComponent.h"

// Type location src: OR PDB.
// CLASS TESAttackDamageForm. Name src: EXE
class TESAttackDamageForm : public BaseFormComponent
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // FUNCTION PC1.2.1 0x00468A60 XB1.2.1 ? PC1.2 0x00468910 PC1.1 0x004626C0 PC1.0 0x00462700 XB1.0 ?.
    TESAttackDamageForm();
    // FUNCTION PC1.2.1 0x004689A0 XB1.2.1 ? PC1.2 0x00468850 PC1.1 0x00462600 PC1.0 0x00462640 XB1.0 ?.
    ~TESAttackDamageForm();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004689B0 XB1.2.1 0x8218F900 PC1.2 0x00468860 PC1.1 0x00462610 PC1.0 0x00462650 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00468A70 XB1.2.1 0x8218F910 PC1.2 0x00468920 PC1.1 0x004626D0 PC1.0 0x00462710 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004689C0 XB1.2.1 0x8218F978 PC1.2 0x00468870 PC1.1 0x00462620 PC1.0 0x00462660 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00468A40 XB1.2.1 0x8218FA20 PC1.2 0x004688F0 PC1.1 0x004626A0 PC1.0 0x004626E0 XB1.0 ?.
    virtual UInt16 GetAttackDamage();                                   // 04

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468A50 XB1.2.1 ? PC1.2 0x00468900 PC1.1 0x004626B0 PC1.0 0x004626F0 XB1.0 ?.
    void SetAttackDamage(UInt16 ausDamage);

private:
    UInt16 sAttackDamage;      // 04. Name src: OR PDB
public:
    UInt16 pad06;       // 06. Name src: inferred
};

#endif
