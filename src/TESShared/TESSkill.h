// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSkill.h).
#ifndef TESSHARED_TESSKILL_H
#define TESSHARED_TESSKILL_H

#include "Oblivion/AI/Actor.h"
#include "TESShared/ActorValue.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESSkillDef.h"
#include "TESShared/TESTexture.h"

#include "TESShared/TESAttribute.h"

// Type location src: OR PDB.
class GSSkillNames
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052E800 XB1.2.1 ? PC1.2 0x0052E510 PC1.1 0x00523210 PC1.0 0x00523670 XB1.0 ?.
    static const char* GetSkillName(ActorValue::Index aIndex);
    // Name src: OR PDB
    static const char* GetSkillName(char);
};

// Saved as INDX (skill) and DATA (the whole struct).
// Type location src: FNV PDB.
// CLASS SKILL_DATA. Name src: OR PDB
struct SKILL_DATA
{
    ActorValue::Index eIndex;          // 00. Name src: OR PDB
    ActorValue::Index eAttribute;      // 04. Name src: OR PDB
    SPECIALIZATION eSpecialization;    // 08. Name src: OR PDB
    float fActionValue[2];             // 0C. Name src: OR PDB
};

// Type location src: OR PDB.
class TESSkill : public TESForm, public TESDescription, public TESTexture
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class Script;
    friend class TESDataHandler;
    friend class TrainingMenu;
public:
    // FUNCTION PC1.2.1 0x0052EB80 XB1.2.1 0x82281A40 PC1.2 0x0052E890 PC1.1 0x00523670 PC1.0 0x00523AD0 XB1.0 ?.
    TESSkill();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0052EAF0 XB1.2.1 0x82281BA0 PC1.2 0x0052E800 PC1.1 0x005235E0 PC1.0 0x00523A40 XB1.0 ?.
    void ResetData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0052EA90 XB1.2.1 ? PC1.2 0x0052E7A0 PC1.1 0x00523560 PC1.0 0x005239C0 XB1.0 ?.
    const char* GetSkillName();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ActorValue::Index GetIndex() { return data.eIndex; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ActorValue::Index GetAttribute() { return data.eAttribute; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SPECIALIZATION GetSpecialization() { return data.eSpecialization; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetActionValue(SKILL_ACTION aeAction);
    // Description text for a mastery level; 0 is the skill description.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052EAB0 XB1.2.1 ? PC1.2 0x0052E7C0 PC1.1 0x00523580 PC1.0 0x005239E0 XB1.0 ?.
    const char* GetLevelText(SkillLevel::Value aeValue);
    
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0052EB70 XB1.2.1 0x82281B68 PC1.2 0x0052E880 PC1.1 0x00523660 PC1.0 0x00523AC0 XB1.0 ?.
    virtual void InitializeData();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052E760 XB1.2.1 0x82281FC8 PC1.2 0x0052E470 PC1.1 0x00523460 PC1.0 0x005238C0 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052E990 XB1.2.1 0x82282078 PC1.2 0x0052E6A0 PC1.1 0x005234E0 PC1.0 0x00523940 XB1.0 ?.
    virtual bool Compare(TESForm* apCompare);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0052E6E0 XB1.2.1 0x82281CA8 PC1.2 0x0052E3F0 PC1.1 0x005232A0 PC1.0 0x00523700 XB1.0 ?.
    virtual void Save();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0052E840 XB1.2.1 0x82281D70 PC1.2 0x0052E550 PC1.1 0x00523320 PC1.0 0x00523780 XB1.0 ?.
    virtual bool Load(TESFile* apFile);
    // FUNCTION PC1.2.1 0x0052E660 XB1.2.1 0x82281C28 PC1.2 0x0052E370 PC1.1 0x00523230 PC1.0 0x00523690 XB1.0 ?.
    virtual ~TESSkill();

private:
    SKILL_DATA data;                 // 2C. Name src: OR PDB
    TESDescription SkillLevelText[4];  // 40. Name src: OR PDB
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SKILL_DATA* GetData() { return &data; }
};

#endif
