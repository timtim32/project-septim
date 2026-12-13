// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESGlobal.h).
#ifndef TESSHARED_TESGLOBAL_H
#define TESSHARED_TESGLOBAL_H

#include "TESShared/BSString.h"
#include "TESShared/TESForm.h"

// Global variable (GLOB). Names follow xOBSE.
// Type location src: OR PDB.
// CLASS TESGlobal. Name src: EXE
class TESGlobal : public TESForm
{
public:
    // FUNCTION PC1.2.1 0x004F95E0 XB1.2.1 0x8223F928 PC1.2 0x004F9670 PC1.1 0x004EF220 PC1.0 0x004EF6E0 XB1.0 ?.
    TESGlobal();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9470 XB1.2.1 0x8223FA70 PC1.2 0x004F9500 PC1.1 0x004EF0C0 PC1.0 0x004EF580 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9540 XB1.2.1 0x8223FBA8 PC1.2 0x004F95D0 PC1.1 0x004EF180 PC1.0 0x004EF640 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9580 XB1.2.1 0x8223FC10 PC1.2 0x004F9610 PC1.1 0x004EF1C0 PC1.0 0x004EF680 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9430 XB1.2.1 0x8223FA10 PC1.2 0x004F94C0 PC1.1 0x004EF080 PC1.0 0x004EF540 XB1.0 ?.
    virtual void Save();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9610 XB1.2.1 0x8223FCB8 PC1.2 0x004F96A0 PC1.1 0x004EF260 PC1.0 0x004EF720 XB1.0 ?.
    virtual bool SetFormEditorID(const char* apEditorID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9630 XB1.2.1 0x8223FCE8 PC1.2 0x004F96C0 PC1.1 0x004EF250 PC1.0 0x004EF710 XB1.0 ?.
    virtual const char* GetFormEditorID();
    // FUNCTION PC1.2.1 0x004F9640 XB1.2.1 ? PC1.2 0x004F96D0 PC1.1 0x004EF280 PC1.0 0x004EF740 XB1.0 ?.
    virtual ~TESGlobal();

private:
    BSStringT<char> cFormEditorID;                 // 18. Name src: OR PDB
    char cType;                     // 20. Name src: OR PDB
public:
    UInt8 pad21[3];                 // 21. Name src: inferred
private:
    float fValue;                    // 24. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char GetType() { return this->cType; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetValue() { return this->fValue; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetValue(float aValue) { fValue = aValue; }
#ifdef VIBLIVION_OBSE
    // OBSE's compound assignments (+= etc.) on globals.
    float& ValueRef() { return fValue; }
#endif
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F9630 XB1.2.1 0x8223FCE8 PC1.2 0x004F96C0 PC1.1 0x004EF250 PC1.0 0x004EF710 XB1.0 ?.
inline const char* TESGlobal::GetFormEditorID()
{
    return cFormEditorID.c_str();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F9610 XB1.2.1 0x8223FCB8 PC1.2 0x004F96A0 PC1.1 0x004EF260 PC1.0 0x004EF720 XB1.0 ?.
inline bool TESGlobal::SetFormEditorID(const char* apEditorID)
{
    cFormEditorID.Set(apEditorID, 0);
    return true;
}

#endif
