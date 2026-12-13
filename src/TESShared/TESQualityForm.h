// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESQualityForm.h).
#ifndef TESSHARED_TESQUALITYFORM_H
#define TESSHARED_TESQUALITYFORM_H

#include "TESShared/BaseFormComponent.h"

// CLASS TESQualityForm. Name src: EXE
class TESForm;

// Type location src: OR PDB.
class TESQualityForm : public BaseFormComponent
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class ItemChange;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E300 XB1.2.1 ? PC1.2 0x0046E200 PC1.1 0x00467A40 PC1.0 0x00467AA0 XB1.0 ?.
    TESQualityForm();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E2F0 XB1.2.1 ? PC1.2 0x0046E1E0 PC1.1 0x00467970 PC1.0 0x004679D0 XB1.0 ?.
    ~TESQualityForm();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00470590 XB1.2.1 0x82196EA8 PC1.2 0x0046E1F0 PC1.1 F0x00469A20 PC1.0 F0x00469B30 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E310 XB1.2.1 0x82196EB8 PC1.2 0x0046E210 PC1.1 0x00467980 PC1.0 0x004679E0 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E370 XB1.2.1 0x82196F30 PC1.2 0x0046E270 PC1.1 0x004679C0 PC1.0 0x00467A20 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);

    // The quality rounded down to a byte, as saved and compared.
    UInt8 GetFormQuality();
    // Quality of a form as a byte, 0xFF without a quality component.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E3F0 XB1.2.1 0x82196FC8 PC1.2 0x0046E2F0 PC1.1 0x00467A10 PC1.0 0x00467A70 XB1.0 ?.
    static UInt8 GetFormQuality(TESForm* apForm);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFormQuality(UInt8 aucQuality) { cQuality = aucQuality; }

private:
    float cQuality; // 04 stored as float, but copied and compared as a byte. Name src: OR PDB
};

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt8 TESQualityForm::GetFormQuality()
{
    return (UInt8)cQuality;
}
#endif


#endif
