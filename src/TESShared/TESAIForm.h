// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESAIForm.h).
#ifndef TESSHARED_TESAIFORM_H
#define TESSHARED_TESAIFORM_H

#include "TESShared/ActorValue.h"
#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSSimpleList.h"

class TESPackage;
class TESForm;
class TESObjectREFR;
class Actor;

#include "TESShared/PackageList.h"

// AI data as stored in the AIDT subrecord.
// Type location src: FNV PDB.
// CLASS AIDATA. Name src: OR PDB
struct AIDATA
{
    UInt8 cAggression;      // 00. Name src: OR PDB
    UInt8 cConfidence;      // 01. Name src: OR PDB
    UInt8 cEnergy;          // 02. Name src: OR PDB
    UInt8 cResponsibility;  // 03. Name src: OR PDB
    UInt32 iServiceFlags;   // 04. Name src: OR PDB
    UInt8 cTrainingSkill;   // 08. Name src: OR PDB
    UInt8 cTrainingLevel;   // 09. Name src: OR PDB
};

// AI settings, merchant services and packages of an actor base.
// Type location src: OR PDB.
// CLASS TESAIForm. Name src: EXE
class TESAIForm : public BaseFormComponent
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    enum
    {
        kModified_AIData = 0x00000100,
    };

    // Resolves the package form IDs after loading.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468590 XB1.2.1 ? PC1.2 0x00468440 PC1.1 0x00462050 PC1.0 0x00462080 XB1.0 ?.
    void InitItem(TESForm* owner);
    // True when the service flags allow trading items of the form's type.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004685B0 XB1.2.1 0x8218F2A0 PC1.2 0x00468460 PC1.1 0x00462080 PC1.0 0x004620B0 XB1.0 ?.
    bool SellBuysItem(TESObject* apObject);
    // AI attribute getters. Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00538910 XB1.2.1 ? PC1.2 0x00468020 PC1.1 0x0052D270 PC1.0 0x0052D7E0 XB1.0 ?.
    UInt8 GetAggression();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004681A0 XB1.2.1 ? PC1.2 0x00468050 PC1.1 0x00461DC0 PC1.0 0x00461D60 XB1.0 ?.
    UInt8 GetConfidence();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004681D0 XB1.2.1 ? PC1.2 0x00468080 PC1.1 0x00461DF0 PC1.0 0x00461D90 XB1.0 ?.
    UInt8 GetEnergy();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00468200 XB1.2.1 ? PC1.2 0x004680B0 PC1.1 0x00461E20 PC1.0 0x00461DC0 XB1.0 ?.
    UInt8 GetResponsibility();
    // AI attribute setters. Names unknown.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468180 XB1.2.1 ? PC1.2 0x00468030 PC1.1 0x00461DA0 PC1.0 0x00461D40 XB1.0 ?.
    void SetAggression(UInt8 value);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004681B0 XB1.2.1 ? PC1.2 0x00468060 PC1.1 0x00461DD0 PC1.0 0x00461D70 XB1.0 ?.
    void SetConfidence(UInt8 value);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004681E0 XB1.2.1 ? PC1.2 0x00468090 PC1.1 0x00461E00 PC1.0 0x00461DA0 XB1.0 ?.
    void SetEnergy(UInt8 value);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468210 XB1.2.1 ? PC1.2 0x004680C0 PC1.1 0x00461E30 PC1.0 0x00461DD0 XB1.0 ?.
    void SetResponsibility(UInt8 value);
    // Sets the AI data from an AIDT subrecord.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468280 XB1.2.1 0x8218EE00 PC1.2 0x00468130 PC1.1 0x00461EC0 PC1.0 0x00461E90 XB1.0 ?.
    void SetAIData(AIDATA* pAIData);
    // Adds a package whose form ID is not resolved yet.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468380 XB1.2.1 ? PC1.2 0x00468230 PC1.1 0x00462070 PC1.0 0x004620A0 XB1.0 ?.
    void AddPackage(TESPackage* apPack);

    // FUNCTION PC1.2.1 0x004684A0 XB1.2.1 ? PC1.2 0x00468350 PC1.1 0x00462250 PC1.0 0x00462290 XB1.0 ?.
    TESAIForm();
    // FUNCTION PC1.2.1 0x00468150 XB1.2.1 ? PC1.2 0x00467FF0 PC1.1 0x00461D70 PC1.0 0x00461D10 XB1.0 ?.
    ~TESAIForm();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00468160 XB1.2.1 0x8218EDE0 PC1.2 0x00468000 PC1.1 0x00461D80 PC1.0 0x00461D20 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00468170 XB1.2.1 0x8218EDF8 PC1.2 0x00468010 PC1.1 0x00461D90 PC1.0 0x00461D30 XB1.0 ?.
    virtual void ClearDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004684E0 XB1.2.1 0x8218EED0 PC1.2 0x00468390 PC1.1 0x00461F30 PC1.0 0x00461F00 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00468300 XB1.2.1 0x8218F028 PC1.2 0x004681B0 PC1.1 0x00461FD0 PC1.0 0x00461FF0 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00468390 XB1.2.1 0x8218F3D8 PC1.2 0x00468240 PC1.1 0x00462140 PC1.0 0x00462170 XB1.0 ?.
    virtual void AddChange(UInt32 mask);                          // 04
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004683C0 XB1.2.1 0x8218F438 PC1.2 0x00468270 PC1.1 0x00462170 PC1.0 0x004621B0 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);                      // 05
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004683E0 XB1.2.1 0x8218F450 PC1.2 0x00468290 PC1.1 0x00462190 PC1.0 0x004621D0 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);                           // 06
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468440 XB1.2.1 0x8218F4D0 PC1.2 0x004682F0 PC1.1 0x004621F0 PC1.0 0x00462230 XB1.0 ?.
    virtual void LoadGame(UInt32 mask, UInt32 unk);               // 07

    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00468250 XB1.2.1 ? PC1.2 0x00468100 PC1.1 0x00461E70 PC1.0 0x00461E00 XB1.0 ?.
    ActorValue::Index GetTrainingSkill();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004684C0 XB1.2.1 ? PC1.2 0x00468370 PC1.1 0x00461E80 PC1.0 0x00461E30 XB1.0 ?.
    void SetTrainingSkill(ActorValue::Index aeSkill);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00468260 XB1.2.1 ? PC1.2 0x00468110 PC1.1 0x00461EA0 PC1.0 0x00461E70 XB1.0 ?.
    UInt8 GetTrainingSkillLevel();
    // Shared with other setters of the field at 8.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00468230 XB1.2.1 ? PC1.2 F0x004680E0 PC1.1 F0x00461E50 PC1.0 F0x00668B30 XB1.0 ?.
    void SetServiceFlags(UInt32 auiFlags);
    // Package lists of the actor base, falling back to the template's when empty.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468670 XB1.2.1 ? PC1.2 0x00468520 PC1.1 0x00462280 PC1.0 0x004622C0 XB1.0 ?.
    static TESPackage* GetCurrentPackage(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004686C0 XB1.2.1 0x8218F1C8 PC1.2 0x00468570 PC1.1 0x004622D0 PC1.0 0x00462310 XB1.0 ?.
    static void GetMissedPackages(Actor* apActor, BSSimpleList<TESPackage*>* apPacks, float afStartdate, float afhour);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468270 XB1.2.1 ? PC1.2 0x00468120 PC1.1 0x00461EB0 PC1.0 0x00461E80 XB1.0 ?.
    void SetTrainingSkillLevel(UInt8 level);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468240 XB1.2.1 ? PC1.2 0x004680F0 PC1.1 0x00461E60 PC1.0 0x00461DF0 XB1.0 ?.
    bool GetOffersService(UInt32 flag);
private:
    AIDATA AIData;                       // 04. Name src: OR PDB
    PackageList AIPackList;             // 10. Name src: OR PDB
};

#endif
