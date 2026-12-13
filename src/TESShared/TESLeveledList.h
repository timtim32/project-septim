// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLeveledList.h).
#ifndef TESSHARED_TESLEVELEDLIST_H
#define TESSHARED_TESLEVELEDLIST_H

#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSSimpleList.h"

class TESForm;
class TESContainer;

// One entry of a leveled list.
// Type location src: OR PDB.
// CLASS LEVELED_OBJECT. Name src: OR PDB
struct LEVELED_OBJECT
{
    UInt16 sLevel;      // 00. Name src: OR PDB
    UInt16 pad02;       // 02. Name src: inferred
    TESForm* pForm;     // 04 form ID while loading. Name src: OR PDB
    UInt16 sCount;      // 08. Name src: OR PDB
    UInt16 pad0A;       // 0A. Name src: inferred

    // LVLO subrecord.
    // Type location src: inferred.
    // CLASS LEVELED_OBJECT::ReadWriteData. Name src: OR PDB
    struct ReadWriteData
    {
        UInt16 sLevel;  // 00. Name src: OR PDB
        UInt16 pad02;   // 02. Name src: inferred
        UInt32 pForm;   // 04 form ID. Name src: OR PDB
        UInt16 sCount;  // 08. Name src: OR PDB
        UInt16 pad0A;   // 0A. Name src: inferred
    };
};

// Leveled item/creature/spell list.
// Type location src: OR PDB.
// CLASS TESLeveledList. Name src: EXE
class TESLeveledList : public BaseFormComponent
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D070 XB1.2.1 0x821956F0 PC1.2 0x0046CF50 PC1.1 0x00466AE0 PC1.0 0x00466B20 XB1.0 ?.
    void InitItem(TESForm* apOwner);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046CFF0 XB1.2.1 0x82195648 PC1.2 0x0046CED0 PC1.1 0x00466A60 PC1.0 0x00466AA0 XB1.0 ?.
    void Save();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046CB10 XB1.2.1 ? PC1.2 0x0046CA10 PC1.1 0x004665D0 PC1.0 0x00466610 XB1.0 ?.
    void SetCalcAllBelow(bool set);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046CB30 XB1.2.1 ? PC1.2 0x0046CA30 PC1.1 0x004665F0 PC1.0 0x00466630 XB1.0 ?.
    void SetMultCalc(bool set);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046CAF0 XB1.2.1 ? PC1.2 0x0046C9F0 PC1.1 0x004665B0 PC1.0 0x0066AC80 XB1.0 ?.
    void SetChanceNone(UInt8 chance);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046CAE0 XB1.2.1 ? PC1.2 0x0046C9E0 PC1.1 0x004665A0 PC1.0 0x004665F0 XB1.0 ?.
    UInt8 GetChanceNone();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046CB00 XB1.2.1 ? PC1.2 0x0046CA00 PC1.1 0x004665C0 PC1.0 0x00466600 XB1.0 ?.
    bool GetCalcAllBelow();
    // Tests flag 4.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046CB50 XB1.2.1 ? PC1.2 0x0046CA50 PC1.1 0x00466610 PC1.0 0x00466650 XB1.0 ?.
    bool GetUseAll();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetMultCalc();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetUseAll(bool abVal);
    // Adds an entry, merging it with one of the same level and form.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046CBF0 XB1.2.1 0x821950B8 PC1.2 0x0046CAD0 PC1.1 0x00466690 PC1.0 0x004666D0 XB1.0 ?.
    LEVELED_OBJECT* AddLeveledObject(UInt16 level, UInt16 count, TESForm* form);
    
    enum
    {
        kFlags_CalcAllBelow = 1,
        kFlags_MultCalc = 2,
    };

    // FUNCTION PC1.2.1 0x0046CB80 XB1.2.1 ? PC1.2 0x0046CA60 PC1.1 0x00466620 PC1.0 0x00466660 XB1.0 ?.
    TESLeveledList();
    // FUNCTION PC1.2.1 0x0046CAC0 XB1.2.1 ? PC1.2 0x0046C9C0 PC1.1 0x00466580 PC1.0 0x004665D0 XB1.0 ?.
    ~TESLeveledList();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046CAD0 XB1.2.1 0x82195020 PC1.2 0x0046C9D0 PC1.1 0x00466590 PC1.0 0x004665E0 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D3C0 XB1.2.1 0x82195030 PC1.2 0x0046D2A0 PC1.1 0x00466DE0 PC1.0 0x00466E20 XB1.0 ?.
    virtual void ClearDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D1B0 XB1.2.1 0x82195818 PC1.2 0x0046D090 PC1.1 0x00466C10 PC1.0 0x00466C50 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D2E0 XB1.2.1 0x82195998 PC1.2 0x0046D1C0 PC1.1 0x00466D00 PC1.0 0x00466D40 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* apCompareFC);
    // Maximum level difference used by CalcAllBelow lists.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetMaxLevelDifference() { return 0; }

    // Picks a random form from the entries at or below the level.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046CC70 XB1.2.1 0x82195178 PC1.2 0x0046CB50 PC1.1 0x00466710 PC1.0 0x00466750 XB1.0 ?.
    void CalculateCurrentForm(UInt16 asLevel, TESForm*& apOutForm, UInt16& asOutCount, bool abRecurse);

    // Adds the forms picked for the level to a container, count times.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046CDE0 XB1.2.1 0x82195370 PC1.2 0x0046CCC0 PC1.1 0x00466860 PC1.0 0x004668A0 XB1.0 ?.
    void CalculateCurrentFormList(UInt16 asLevel, UInt16 asCount, TESContainer* apOutCont);

    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046CBA0 XB1.2.1 0x82195038 PC1.2 0x0046CA80 PC1.1 0x00466640 PC1.0 0x00466680 XB1.0 ?.
    void FreeLeveledList();

protected:
    BSSimpleList<LEVELED_OBJECT*> leveledList; // 04. Name src: OR PDB
    UInt8 cChanceNone;              // 0C. Name src: OR PDB
    union
    {
        UInt8 cLLFlags;             // 0D. Name src: OR PDB
        struct
        {
            UInt8 bCalcAllBelow : 1;  // Name src: inferred
            UInt8 bMultCalc : 1;  // Name src: inferred
            UInt8 bUseAll : 1;  // Name src: inferred
        };
    };
public:
    UInt16 pad0E;                   // 0E. Name src: inferred
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<LEVELED_OBJECT*>* GetLeveledList();
};

#endif
