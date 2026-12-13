// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESFullName.h).
#ifndef TESSHARED_TESFULLNAME_H
#define TESSHARED_TESFULLNAME_H

#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSString.h"

class TESFile;
class TESForm;

// Type location src: OR PDB.
// CLASS TESFullName. Name src: EXE
class TESFullName : public BaseFormComponent
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class EffectSetting;
    friend class Main;
    friend class TESObjectCELL;
public:
    // Writes the FULL subrecord.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046C730 XB1.2.1 0x82194B70 PC1.2 0x0046C630 PC1.1 0x00466260 PC1.0 0x004662B0 XB1.0 ?.
    void TESFullName::Save();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00413490 XB1.2.1 ? PC1.2 0x00413490 PC1.1 0x00412D60 PC1.0 0x00412F80 XB1.0 ?.
    BSStringT<char> GetFullNameString() const;
public:
    // Reads the FULL subrecord.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046C7A0 XB1.2.1 0x82194C00 PC1.2 0x0046C6A0 PC1.1 0x004663D0 PC1.0 0x00466420 XB1.0 ?.
    static void LoadFullNameChunk(TESFullName* apFullName, TESFile* apFile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00469CD0 XB1.2.1 0x82191720 PC1.2 0x00469B90 PC1.1 0x00463250 PC1.0 0x00463290 XB1.0 ?.
    static const char* GetFullName(TESForm* apForm);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetFullName() { return cFullName.String() ? cFullName.String() : ""; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFullName(const char* apName) { this->cFullName.Set(apName, 0); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFullNameLength() { return cFullName.Length(); }
    // Length of a form's full name, 0 when it has none.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004D9890 XB1.2.1 ? PC1.2 0x004D9890 PC1.1 0x004CF410 PC1.0 0x004CF610 XB1.0 ?.
    static UInt32 GetFullNameLength(TESForm* apForm);
    
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A6A20 XB1.2.1 ? PC1.2 0x005A68F0 PC1.1 F0x00429B60 PC1.0 0x0050D630 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046C840 XB1.2.1 0x82194CA8 PC1.2 0x0046C740 PC1.1 0x00466450 PC1.0 0x004664A0 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046C880 XB1.2.1 0x82194D18 PC1.2 0x0046C780 PC1.1 0x004662C0 PC1.0 0x00466310 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* apCompareFC);

private:
    BSStringT<char> cFullName; // 04. Name src: OR PDB
};

#include "TESShared/TESForm.h"

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00469CD0 XB1.2.1 0x82191720 PC1.2 0x00469B90 PC1.1 0x00463250 PC1.0 0x00463290 XB1.0 ?.
inline const char* TESFullName::GetFullName(TESForm* apObj)
{
    TESFullName* pFullName = dynamic_cast<TESFullName*>(apObj);
    if (pFullName)
        return pFullName->GetFullName();
    return "";
}

#endif
