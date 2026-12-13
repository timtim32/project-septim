// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESQuest.h).
#ifndef TESSHARED_TESQUEST_H
#define TESSHARED_TESQUEST_H

#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/TESCalendarDef.h"

class TESQuestTarget;

class TESQuestStageItem;

class TESQuest;
class TESFile;
class TESObjectREFR;

// Runtime data of a stage log entry (the date it was logged).
class TESQuestStage;

// Month index in eax and day of the month in edx (complete here so it returns in registers).
// STRUCT FullDate. Name src: OR PDB
// Type location src: inferred.
struct FullDate
{
    CALENDAR_MONTH month; // 0. Name src: OR PDB
    UInt16 sDay;          // 4. Name src: OR PDB
};

#include "TESShared/Date.h"

// Type location src: FNV PDB.
// CLASS QUEST_DATA. Name src: OR PDB
struct QUEST_DATA
{
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    QUEST_DATA() : ucFlags(0), ucPriority(0) {}
    UInt8 ucFlags;           // 00. Name src: OR PDB
    UInt8 ucPriority;             // 01. Name src: OR PDB
};

// Quest (QUST).
// Type location src: OR PDB.
// CLASS TESQuest. Name src: EXE
class TESQuest : public TESForm,
      public TESScriptableForm,
      public TESIcon,
      public TESFullName
{
public:
    static void GetQuestLog(BSSimpleList<TESQuestStageItem*>* apListToFill, TESQuest* apQuest, bool abShowCompleted, bool abNewestFirst);
    TESQuest();
    // Starts or stops the quest.
    void SetEnabled(bool abEnabled);
    // Sets or clears quest flag 2.
    void SetCompleted(bool abCompleted);
    virtual const char* GetFormEditorID();
    virtual bool SetFormEditorID(const char* apEditorID);
    virtual ~TESQuest();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Save();
    virtual bool Load(TESFile* apFile);
    virtual UInt16 GetSaveSize(UInt32 aiFlags);
    virtual void SaveGame(UInt32 aiFlags);
    virtual void LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags);
    virtual void Revert(UInt32 aiFlags);
    virtual void InitItem();

    void RunScript();
protected:
    void ClearStageList();
    void ClearTargetList();
public:
    void FindCurrentStage();
    void UpdateCurrentTargetList(BSSimpleList<TESQuestTarget*>* apListToFill);
    // Whether the list still holds the current targets.
    bool ValidateTargetList(BSSimpleList<TESQuestTarget*>* apListToValidate);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetEnabled() { return (data.ucFlags & 0x1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetCompleted() { return (data.ucFlags & 0x2) ? true : false; }
    bool GetAllowRepeats();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAllowRepeatStages() { return (data.ucFlags & 0x8) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetPriority() { return data.ucPriority; }
    TESQuestStage* GetStage(UInt8 acIndex);
    UInt32 GetCurrentStage();
    // Marks a stage of the quest as reached.
    bool SetStageDone(UInt8 aucIndex);
    bool IsStageDone(UInt8 aucIndex);

private:
    QUEST_DATA data;                // 3C. Name src: OR PDB
public:
    UInt8 pad3E[2];                 // 3E. Name src: inferred
private:
    BSSimpleList<TESQuestStage*> m_listStages;          // 40. Name src: OR PDB
    BSSimpleList<TESQuestTarget*> m_listTargets;        // 48. Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESQuestStage*>* GetStageList() { return &m_listStages; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESQuestTarget*>* GetTargetList() { return &m_listTargets; }
private:
    TESCondition objConditions;        // 50. Name src: OR PDB
    ScriptLocals* pScriptLocals; // 58. Name src: OR PDB
    UInt8 cCurrentStage;                    // 5C. Name src: OR PDB
public:
    UInt8 pad5D[3];                 // 5D. Name src: inferred
private:
    BSStringT<char> cFormEditorID;             // 60. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESCondition* GetConditions() { return &this->objConditions; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    QUEST_DATA* GetData() { return &data; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ScriptLocals* GetScriptLocals() { return pScriptLocals; }
#ifdef VIBLIVION_OBSE
    // OBSE's SetScript replaces the quest's locals.
    void SetScriptLocals(ScriptLocals* apLocals) { pScriptLocals = apLocals; }
#endif
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052AAF0 XB1.2.1 0x8227D498 PC1.2 0x0052A820 PC1.1 0x0051F620 PC1.0 0x0051FA40 XB1.0 ?.
inline const char* TESQuest::GetFormEditorID()
{
    return cFormEditorID.c_str();
}

#endif
