// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESValueForm.h).
#ifndef TESSHARED_TESVALUEFORM_H
#define TESSHARED_TESVALUEFORM_H

#include "TESShared/BaseFormComponent.h"

// CLASS TESValueForm. Name src: EXE
class TESForm;
// Type location src: OR PDB.
class TESValueForm : public BaseFormComponent
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    enum
    {
        kModified_GoldValue = 0x00000008,
    };

    // FUNCTION PC1.2.1 0x00470470 XB1.2.1 ? PC1.2 0x00470370 PC1.1 0x004699A0 PC1.0 0x00469AB0 XB1.0 ?.
    TESValueForm();
    // FUNCTION PC1.2.1 0x004703B0 XB1.2.1 ? PC1.2 0x004702A0 PC1.1 0x00469840 PC1.0 0x00469950 XB1.0 ?.
    ~TESValueForm();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004703C0 XB1.2.1 0x821995F8 PC1.2 0x004702C0 PC1.1 0x004698F0 PC1.0 0x00469A00 XB1.0 ?.
    void SetFormValue(SInt32 newValue);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0046C9C0 XB1.2.1 ? PC1.2 0x004702B0 PC1.1 F0x00469A20 PC1.0 F0x00469B30 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00470480 XB1.2.1 0x82199460 PC1.2 0x00470380 PC1.1 0x004699B0 PC1.0 0x00469AC0 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004704E0 XB1.2.1 0x821994C0 PC1.2 0x004703E0 PC1.1 0x00469850 PC1.0 0x00469960 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00470400 XB1.2.1 0x82199650 PC1.2 0x00470300 PC1.1 0x00469930 PC1.0 0x00469A40 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);                      // 04
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00470420 XB1.2.1 0x82199668 PC1.2 0x00470320 PC1.1 0x00469950 PC1.0 0x00469A60 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);                           // 05
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00470440 XB1.2.1 0x82199690 PC1.2 0x00470340 PC1.1 0x00469970 PC1.0 0x00469A80 XB1.0 ?.
    virtual void LoadGame(UInt32 mask, UInt32 unk);               // 06

private:
    UInt32 iValue; // 04. Name src: OR PDB
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00470520 XB1.2.1 0x82199540 PC1.2 0x00470420 PC1.1 0x00469890 PC1.0 0x004699A0 XB1.0 ?.
    static SInt32 GetFormValue(TESForm* apForm);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetFormValue() { return iValue; }
};

#endif
