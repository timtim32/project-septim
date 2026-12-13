// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESScript.h).
#ifndef TESSHARED_SCRIPT_H
#define TESSHARED_SCRIPT_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/GenericStack.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESParameters.h"
#include "Types.h"
#include "TESShared/TESConditionItem.h"

// Enum src: OR PDB
// Type location src: inferred.
enum SCRIPT_PARAM_TYPE : SInt32   // fixed: OBSE's parameter bit masks are values outside the listed range
{
    SCRIPT_PARAM_CHAR = 0,
    SCRIPT_PARAM_INT = 1,
    SCRIPT_PARAM_FLOAT = 2,
    SCRIPT_PARAM_INVENTORY_OBJECT = 3,
    SCRIPT_PARAM_OBJECTREF = 4,
    SCRIPT_PARAM_ACTOR_VALUE = 5,
    SCRIPT_PARAM_ACTOR = 6,
    SCRIPT_PARAM_SPELL_ITEM = 7,
    SCRIPT_PARAM_AXIS = 8,
    SCRIPT_PARAM_CELL = 9,
    SCRIPT_PARAM_ANIM_GROUP = 10,
    SCRIPT_PARAM_MAGIC_ITEM = 11,
    SCRIPT_PARAM_SOUND = 12,
    SCRIPT_PARAM_TOPIC = 13,
    SCRIPT_PARAM_QUEST = 14,
    SCRIPT_PARAM_RACE = 15,
    SCRIPT_PARAM_CLASS = 16,
    SCRIPT_PARAM_FACTION = 17,
    SCRIPT_PARAM_SEX = 18,
    SCRIPT_PARAM_GLOBAL = 19,
    SCRIPT_PARAM_FURNITURE = 20,
    SCRIPT_PARAM_OBJECT = 21,
    SCRIPT_PARAM_SCRIPT_VAR = 22,
    SCRIPT_PARAM_STAGE = 23,
    SCRIPT_PARAM_MAP_MARKER = 24,
    SCRIPT_PARAM_ACTOR_BASE = 25,
    SCRIPT_PARAM_CONTAINER_REF = 26,
    SCRIPT_PARAM_WORLD = 27,
    SCRIPT_PARAM_CRIME_TYPE = 28,
    SCRIPT_PARAM_PACKAGE = 29,
    SCRIPT_PARAM_COMBAT_STYLE = 30,
    SCRIPT_PARAM_MAGIC_EFFECT = 31,
    SCRIPT_PARAM_BIRTH = 32,
    SCRIPT_PARAM_FORM_TYPE = 33,
    SCRIPT_PARAM_WEATHER = 34,
    SCRIPT_PARAM_NPC = 35,
    SCRIPT_PARAM_OWNER = 36,
    SCRIPT_PARAM_SHADER_EFFECT = 37,
    SCRIPT_PARAM_COUNT = 38,
};

// Enum src: OR PDB
// Type location src: inferred.
enum COMPILER_NAME
{
    DEFAULT_COMPILER = 0,
    SYSTEM_WINDOW_COMPILER = 1,
    DIALOGUE_COMPILER = 2,
    COMPILER_NAME_COUNT = 3,
};

class TESObjectREFR;
struct ScriptVariable;
struct SCRIPT_LINE;
struct SCRIPT_LOCAL;
class ScriptCompileData;
class Script;

class TESFile;

class ScriptLocals;

class TESObjectREFR;

// CLASS SCRIPT_PARAMETER. Name src: OR PDB
class ExtraDataList;
// Type location src: inferred.
struct SCRIPT_PARAMETER
{
    char* pParamName;              // 00. Name src: OR PDB
    SCRIPT_PARAM_TYPE eParamType;                  // 04. Name src: OR PDB
    bool bOptional;                // 08. Name src: OR PDB
};

// One console or script command (40 bytes). Layout from OBSE's CommandInfo.
// Type location src: inferred.
// CLASS SCRIPT_FUNCTION. Name src: OR PDB
struct SCRIPT_FUNCTION
{
    const char* pFunctionName;      // 00. Name src: OR PDB
    const char* pShortName;         // 04. Name src: OR PDB
    SCRIPT_OUTPUT eOutput;                // 08 opcode. Name src: OR PDB
    const char* pHelpString;        // 0C. Name src: OR PDB
    bool bReferenceFunction;       // 10. Name src: OR PDB
    UInt8 pad11;                    // 11. Name src: inferred
    UInt16 sParamCount;            // 12. Name src: OR PDB
    SCRIPT_PARAMETER* pParameters;  // 14. Name src: OR PDB
    bool (*pExecuteFunction)(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, double& afReturnValue,
        UInt32& auiOffset);         // 18. Name src: OR PDB
    bool (*pCompileFunction)(UInt16 ausParamCount, const SCRIPT_PARAMETER* apParameters, SCRIPT_LINE* apScriptLine,
        ScriptCompileData* apCompileData); // 1C. Name src: OR PDB
    bool (*pConditionFunction)(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue); // 20. Name src: OR PDB
    bool bEditorFilter;             // 24. Name src: OR PDB
    bool bInvalidatesCellList;      // 25. Name src: OR PDB
    UInt8 pad26[2];                 // 26. Name src: inferred
};

class Script;
class TESForm;


// Command handler and condition function parameter lists.
#define SCRIPT_FUNCTION_ARGS const SCRIPT_PARAMETER* apParameters,     const char* apCompiledParams, TESObjectREFR* apRefObject,     TESObjectREFR* apContainer, Script* apScript,     ScriptLocals* apScriptLocals, double& afReturnValue, UInt32& auiOffset
#define CONDITION_FUNCTION_ARGS TESObjectREFR* apRefObject, void* apParam1,     void* apParam2, double& afReturnValue

// CLASS Script. Name src: EXE
struct SCRIPT_REFERENCED_OBJECT;
// SCHR subrecord.
// Type location src: inferred.
// CLASS SCRIPT_HEADER. Name src: OR PDB
struct SCRIPT_HEADER
{
    UInt32 variableCount;           // 00. Name src: OR PDB
    UInt32 refObjectCount;          // 04. Name src: OR PDB
    UInt32 dataSize;                // 08. Name src: OR PDB
    UInt32 m_uiLastID;              // 0C. Name src: OR PDB
    union
    {
        UInt32 type;                // 10 the 2006 code stores it as one dword. Name src: inferred
        struct
        {
            bool bIsQuestScript;        // 10. Name src: OR PDB
            bool bIsMagicEffectScript;  // 11. Name src: OR PDB
        };
    };

    // Empty in the game.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    void Endian();
};

// Type location src: OR PDB.
class Script : public TESForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend void ClearLastRefSearch();
    friend class HighProcess;
    friend class ScriptCompiler;
    friend class ScriptRunner;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006AA320 XB1.2.1 ? PC1.2 F0x004FB570 PC1.1 F0x00859B00 PC1.0 F0x00856300 XB1.0 ?.
    static void DisplayDebugText(SInt32 aiLineHeight, SInt32* apLeftY, SInt32* apRightY);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetCrimeVictim(TESForm* a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9FA0 XB1.2.1 ? PC1.2 0x004FA030 PC1.1 0x004EFBC0 PC1.0 0x004F00A0 XB1.0 ?.
    static bool GetProcessScripts();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9F90 XB1.2.1 ? PC1.2 0x004FA020 PC1.1 0x004EFBB0 PC1.0 0x004F0090 XB1.0 ?.
    static void SetProcessScripts(bool abProcessScripts);
private:
    // GLOBAL PC1.2.1 0x00B09E24 XB1.2.1 0x82A66C36 PC1.2 0x00B09E24 PC1.1 0x00ACAF04 PC1.0 0x00AB5904 XB1.0 ?. Name src: OR PDB
    static char m_cButtonValue;
    // GLOBAL PC1.2.1 0x00B361C8 XB1.2.1 ? PC1.2 0x00B361C8 PC1.1 0x00AF3F40 PC1.0 0x00ADB8B0 XB1.0 ?. Name src: OR PDB
    static UInt32 m_iButtonOwner;
    // GLOBAL PC1.2.1 0x00B361B0 XB1.2.1 ? PC1.2 0x00B361B0 PC1.1 0x00AF3F28 PC1.0 0x00ADB898 XB1.0 ?. Name src: OR PDB
    static Script* pLastRefSearchScript;
    // GLOBAL PC1.2.1 0x00B361B8 XB1.2.1 ? PC1.2 0x00B361B8 PC1.1 0x00AF3F30 PC1.0 0x00ADB8A0 XB1.0 ?. Name src: OR PDB
    static SCRIPT_REFERENCED_OBJECT* pLastRefObject;
public:
    // Reference variables keep the form ID in the low dword of the double.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9FC0 XB1.2.1 ? PC1.2 0x004FA050 PC1.1 0x004EFBE0 PC1.0 0x004F00C0 XB1.0 ?.
    static void GetNumericIDFromDouble(UInt32& aiID, const double& adVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9FB0 XB1.2.1 ? PC1.2 0x004FA040 PC1.1 0x004EFBD0 PC1.0 0x004F00B0 XB1.0 ?.
    static void PutNumericIDInDouble(const UInt32& aiID, double& adVal);
private:
    // GLOBAL PC1.2.1 0x00B361B4 XB1.2.1 ? PC1.2 0x00B361B4 PC1.1 0x00AF3F2C PC1.0 0x00ADB89C XB1.0 ?. Name src: OR PDB
    static ScriptLocals* pLastScriptLocals;
    // GLOBAL PC1.2.1 0x00B09E1C XB1.2.1 ? PC1.2 0x00B09E1C PC1.1 0x00ACAEFC PC1.0 0x00AB58FC XB1.0 ?. Name src: OR PDB
    static UInt32 iLastRefSearchIndex;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5DB0 XB1.2.1 ? PC1.2 0x004F5E10 PC1.1 0x004EDDD0 PC1.0 0x004EE290 XB1.0 ?.
    static void ClearCachedValues();
    // FUNCTION PC1.2.1 0x004FBAA0 XB1.2.1 0x822412C0 PC1.2 0x004FBBF0 PC1.1 0x004F05D0 PC1.0 0x004F0A60 XB1.0 ?.
    Script();
    // Inline constructor used only to emit the vtable (EmitScriptVtable).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FC7A0 XB1.2.1 0x822415B8 PC1.2 0x004FC8F0 PC1.1 0x004F22D0 PC1.0 0x004F27A0 XB1.0 ?.
    void CopyResultScript(Script* apCopy);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA540 XB1.2.1 ? PC1.2 0x004FA5F0 PC1.1 0x004F0650 PC1.0 0x004F0AE0 XB1.0 ?.
    static void RemovePendingDisabledReference(TESObjectREFR* apReference);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FC040 XB1.2.1 0x82241E80 PC1.2 0x004FC190 PC1.1 0x004F1BA0 PC1.0 0x004F2070 XB1.0 ?.
    static void CopyReferencedObjectList(BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pCopyFromList,
                                         BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pCopyToList,
                                         Script* apOwner);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9DF0 XB1.2.1 0x822416A0 PC1.2 0x004F9E80 PC1.1 0x004EF9C0 PC1.0 0x004EFEA0 XB1.0 ?.
    void SetCompileData(UInt32 auiDataSize, char* apCompileData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9E50 XB1.2.1 0x822424A8 PC1.2 0x004F9EE0 PC1.1 0x004EFA60 PC1.0 0x004EFF40 XB1.0 ?.
    void SetText(const char* newText);
    // Runs the script on a reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FBE00 XB1.2.1 0x82242770 PC1.2 0x004FBF50 PC1.1 0x004F1920 PC1.0 0x004F1E00 XB1.0 ?.
    bool Run(TESObjectREFR* ownerObject, ScriptLocals* ownerVars, TESObjectREFR* ownerContainer, bool abIsPartialScript);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004FBF00 XB1.2.1 0x82242928 PC1.2 0x004FC050 PC1.1 0x004F1A20 PC1.0 0x004F1F00 XB1.0 ?.
    void CompileAndRun(class ScriptCompiler* compiler, COMPILER_NAME compilerIndex, TESObjectREFR* ownerObject);
    // Reference variable of an index; 0 when out of range.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA9C0 XB1.2.1 0x822429C8 PC1.2 0x004FAA70 PC1.1 0x004F0A60 PC1.0 0x004F0EF0 XB1.0 ?.
    struct SCRIPT_REFERENCED_OBJECT* GetReferencedObject(UInt32 aiIndex, class ScriptLocals* apScriptLocals);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FAA90 XB1.2.1 0x82242AB0 PC1.2 0x004FAB40 PC1.1 0x004F0B30 PC1.0 0x004F0FC0 XB1.0 ?.
    char FindVariable(const char* varName, UInt32* auiID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FB430 XB1.2.1 ? PC1.2 0x004FB4E0 PC1.1 0x004F14D0 PC1.0 0x004F19B0 XB1.0 ?.
    void ClearOptimizations();
protected:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004FC6C0 XB1.2.1 0x82241488 PC1.2 0x004FC810 PC1.1 0x004F2200 PC1.0 0x004F26D0 XB1.0 ?.
    void ClearVariableList();
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004FA780 XB1.2.1 0x82241F48 PC1.2 0x004FA830 PC1.1 0x004F0850 PC1.0 0x004F0CE0 XB1.0 ?.
    static void CopyVariableList(BSSimpleList<ScriptVariable*>* apSource, BSSimpleList<ScriptVariable*>* apDest, Script* apOwner);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA910 XB1.2.1 0x822425C8 PC1.2 0x004FA9C0 PC1.1 0x004F09B0 PC1.0 0x004F0E40 XB1.0 ?.
    BSSimpleList<SCRIPT_LOCAL*>* CreateLocalList();
    // Index of the Nth variable; reference variables come after the others.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA890 XB1.2.1 ? PC1.2 0x004FA940 PC1.1 0x004F0930 PC1.0 0x004F0DC0 XB1.0 ?.
    UInt32 ConvertIndexToID(UInt32 auiIndex);
    // Creates an event list for the script's variables.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FBDC0 XB1.2.1 0x82242538 PC1.2 0x004FBF10 PC1.1 0x004F18E0 PC1.0 0x004F1DC0 XB1.0 ?.
    ScriptLocals* CloneLocals();
protected:
    // Frees the reference list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004FC730 XB1.2.1 0x82241520 PC1.2 0x004FC880 PC1.1 0x004F2260 PC1.0 0x004F2730 XB1.0 ?.
    void ClearAllReferenceObjects();
public:
    // Checks the compiled script name against the current one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA5E0 XB1.2.1 0x82241868 PC1.2 0x004FA690 PC1.1 0x004F06C0 PC1.0 0x004F0B50 XB1.0 ?.
    bool NeedsUpdate(class ScriptCompileData* apCompileData);
    // Takes over the result of a compile.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FC850 XB1.2.1 0x82241708 PC1.2 0x004FC9A0 PC1.1 0x004F2380 PC1.0 0x004F2850 XB1.0 ?.
    void Init(class ScriptCompileData* apCompileData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9F00 XB1.2.1 ? PC1.2 0x004F9F90 PC1.1 0x004EFB20 PC1.0 0x004F0000 XB1.0 ?.
    void RunScriptEffectStart(TESObjectREFR* apTargetRef, ScriptLocals* apEffectLocals);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9F60 XB1.2.1 ? PC1.2 0x004F9FF0 PC1.1 0x004EFB80 PC1.0 0x004F0060 XB1.0 ?.
    void RunScriptEffectUpdate(TESObjectREFR* apTargetRef, ScriptLocals* apEffectLocals, float afSecondsElapsed);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9F30 XB1.2.1 ? PC1.2 0x004F9FC0 PC1.1 0x004EFB50 PC1.0 0x004F0030 XB1.0 ?.
    void RunScriptEffectFinish(TESObjectREFR* apTargetRef, ScriptLocals* apEffectLocals);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FBB60 XB1.2.1 0x82241B20 PC1.2 0x004FBCB0 PC1.1 0x004F16D0 PC1.0 0x004F1BB0 XB1.0 ?.
    void InitItem(TESForm* apOwner);
    
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA510 XB1.2.1 0x822413C8 PC1.2 0x004FA5C0 PC1.1 0x004EF990 PC1.0 0x004EFE70 XB1.0 ?.
    virtual void InitializeData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FC940 XB1.2.1 0x82241410 PC1.2 0x004FCA90 PC1.1 0x004F2470 PC1.0 0x004F2940 XB1.0 ?.
    virtual void ClearData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA810 XB1.2.1 0x82242460 PC1.2 0x004FA8C0 PC1.1 0x004EFA30 PC1.0 0x004EFF10 XB1.0 ?.
    virtual void Save();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FC0D0 XB1.2.1 0x82242038 PC1.2 0x004FC220 PC1.1 0x004F1C30 PC1.0 0x004F2100 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00519320 XB1.2.1 0x82242458 PC1.2 0x00519580 PC1.1 0x0050E5B0 PC1.0 0x0050EA70 XB1.0 ?.
    virtual bool SaveEdit(TESFile* file);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FBDB0 XB1.2.1 0x82241E78 PC1.2 0x004FBF00 PC1.1 0x004F18D0 PC1.0 0x004F1DB0 XB1.0 ?.
    virtual void InitItem();
    // FUNCTION PC1.2.1 0x004FC980 XB1.2.1 ? PC1.2 0x004FCAD0 PC1.1 0x004F24B0 PC1.0 0x004F2980 XB1.0 ?.
    virtual ~Script();

private:
    SCRIPT_HEADER m_header;             // 18. Name + type src: OR PDB. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SCRIPT_HEADER* GetHeader() { return &m_header; }
private:
    char* m_text;                     // 2C source text. Name src: OR PDB
    char* m_data;                    // 30 compiled data. Name src: OR PDB
    float fProfilerTimer;                    // 34. Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* GetText() { return m_text; }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddProfilerTime(float afSeconds);
private:
    float fQuestScriptDelay;          // 38. Name src: OR PDB
    float fQuestScriptGetSecondsBuffer;            // 3C. Name src: OR PDB
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;    // 40. Name src: OR PDB
    BSSimpleList<ScriptVariable*> listVariables;   // 48. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<ScriptVariable*>* GetVariableList() { return &this->listVariables; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* GetReferencedObjectList() { return &this->listRefObjects; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FAE80 XB1.2.1 0x822431D8 PC1.2 0x004FAF30 PC1.1 0x004F0F10 PC1.0 0x004F13F0 XB1.0 ?.
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters,
        const char* apCompiledParams, UInt32& auiOffset, TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer, Script* apScript,
        ScriptLocals* apScriptLocals, ...);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4B10 XB1.2.1 0x822394E0 PC1.2 0x004F4B70 PC1.1 0x004EAC90 PC1.0 0x004EB150 XB1.0 ?.
    static bool GetTalkedToPCConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F83D0 XB1.2.1 0x8223E050 PC1.2 0x004F8460 PC1.1 0x004ED460 PC1.0 0x004ED920 XB1.0 ?.
    static bool GetIsClassDefaultConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F45D0 XB1.2.1 0x82237CD8 PC1.2 0x004F4630 PC1.1 0x004EA1D0 PC1.0 0x004EA690 XB1.0 ?.
    static bool GetBaseActorValueConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6FC0 XB1.2.1 0x8223A868 PC1.2 0x004F7050 PC1.1 0x004EB4F0 PC1.0 0x004EB9B0 XB1.0 ?.
    static bool GetIsSexConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6F40 XB1.2.1 0x8223A788 PC1.2 0x004F6FD0 PC1.1 0x004EB460 PC1.0 0x004EB920 XB1.0 ?.
    static bool GetIsRaceConditionFunction(CONDITION_FUNCTION_ARGS);
    // Only reports that the memory debugger is not built in.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005009E0 XB1.2.1 0x82249510 PC1.2 0x00500B30 PC1.1 0x004F6F60 PC1.0 0x004F7450 XB1.0 ?.
    static bool OutputMemStats(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501890 XB1.2.1 0x8224D9C8 PC1.2 0x005019E0 PC1.1 0x004F8990 PC1.0 0x004F8E80 XB1.0 ?.
    static bool ForceActorValueFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00500C90 XB1.2.1 0x82249758 PC1.2 0x00500DE0 PC1.1 0x004F7200 PC1.0 0x004F76F0 XB1.0 ?.
    static bool RevertWorld(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050E600 XB1.2.1 0x82262BD0 PC1.2 0x0050E750 PC1.1 0x00506890 PC1.0 0x00506CB0 XB1.0 ?.
    static bool CompleteAllQuestStages(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00508240 XB1.2.1 0x8224C450 PC1.2 0x00508390 PC1.1 0x00503B10 PC1.0 0x00503F80 XB1.0 ?.
    static bool ToggleLODLandFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005074F0 XB1.2.1 0x82248AC8 PC1.2 0x00507640 PC1.1 0x004F68E0 PC1.0 0x004F6DD0 XB1.0 ?.
    static bool RemoveAllItemsFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050E250 XB1.2.1 0x82262210 PC1.2 0x0050E3A0 PC1.1 0x00502760 PC1.0 0x00502C50 XB1.0 ?.
    static bool ModifyWaterShaderShallowColor(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00506B80 XB1.2.1 0x822630A8 PC1.2 0x00506CD0 PC1.1 0x00502F50 PC1.0 0x00503440 XB1.0 ?.
    static bool ToggleCastShadows(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050A340 XB1.2.1 0x82253DF8 PC1.2 0x0050A490 PC1.1 0x004FA990 PC1.0 0x004FAE80 XB1.0 ?.
    static bool DeleteFullCopyFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005065B0 XB1.2.1 0x82261F80 PC1.2 0x00506700 PC1.1 0x005025A0 PC1.0 0x00502A90 XB1.0 ?.
    static bool ModifyWaterShaderDeepColor(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00506680 XB1.2.1 0x822620C8 PC1.2 0x005067D0 PC1.1 0x00502680 PC1.0 0x00502B70 XB1.0 ?.
    static bool ModifyWaterShaderReflectionColor(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005071D0 XB1.2.1 0x82247C30 PC1.2 0x00507320 PC1.1 0x004F6450 PC1.0 0x004F6940 XB1.0 ?.
    static bool EssentailDeathReloadFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00509220 XB1.2.1 0x8224FBB0 PC1.2 0x00509370 PC1.1 0x004F9740 PC1.0 0x004F9C30 XB1.0 ?.
    static bool SetAtStartFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00507C00 XB1.2.1 0x8224B3D8 PC1.2 0x00507D50 PC1.1 0x004F76B0 PC1.0 0x004F7BA0 XB1.0 ?.
    static bool ToggleCharControllerShapeFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501EF0 XB1.2.1 0x82250CC8 PC1.2 0x00502040 PC1.1 0x004F9C60 PC1.0 0x004FA150 XB1.0 ?.
    static bool GetLOSFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00507A90 XB1.2.1 0x82249E40 PC1.2 0x00507BE0 PC1.1 0x004F7460 PC1.0 0x004F7950 XB1.0 ?.
    static bool ReloadCurrentWeather(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00507A30 XB1.2.1 0x82249D68 PC1.2 0x00507B80 PC1.1 0x004F7400 PC1.0 0x004F78F0 XB1.0 ?.
    static bool ReloadCurrentClimate(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050B620 XB1.2.1 0x8225A868 PC1.2 0x0050B770 PC1.1 0x004FE380 PC1.0 0x004FE870 XB1.0 ?.
    static bool GoToJail(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050B590 XB1.2.1 0x8225A6D0 PC1.2 0x0050B6E0 PC1.1 0x004FE280 PC1.0 0x004FE770 XB1.0 ?.
    static bool PayFine(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050C290 XB1.2.1 0x8225D568 PC1.2 0x0050C3E0 PC1.1 0x004FF910 PC1.0 0x004FFE00 XB1.0 ?.
    static bool SetForceRun(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050C390 XB1.2.1 0x8225D6F8 PC1.2 0x0050C4E0 PC1.1 0x004FFA10 PC1.0 0x004FFF00 XB1.0 ?.
    static bool SetForceSneak(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00510150 XB1.2.1 0x8224DC98 PC1.2 0x005102A0 PC1.1 0x00503DA0 PC1.0 0x00504210 XB1.0 ?.
    static bool ResurrectActorFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502CB0 XB1.2.1 0x82255B90 PC1.2 0x00502E00 PC1.1 0x004FBA80 PC1.0 0x004FBF70 XB1.0 ?.
    static bool SetStageFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00507470 XB1.2.1 0x82248A10 PC1.2 0x005075C0 PC1.1 0x004F6860 PC1.0 0x004F6D50 XB1.0 ?.
    static bool DuplicateAllItemsFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00507D30 XB1.2.1 0x8224B7C8 PC1.2 0x00507E80 PC1.1 0x004F78E0 PC1.0 0x004F7DD0 XB1.0 ?.
    static bool ToggleCollisionFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050CB20 XB1.2.1 0x8225EEF0 PC1.2 0x0050CC70 PC1.1 0x005006D0 PC1.0 0x00500BC0 XB1.0 ?.
    static bool SetInfamyFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050E950 XB1.2.1 0x82262DC8 PC1.2 0x0050EAA0 PC1.1 0x00502D40 PC1.0 0x00503230 XB1.0 ?.
    static bool SetGamma(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00500E60 XB1.2.1 ? PC1.2 0x00500FB0 PC1.1 0x004F7710 PC1.0 0x004F7C00 XB1.0 ?.
    static bool SaveWorldFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050C0F0 XB1.2.1 0x8225D310 PC1.2 0x0050C240 PC1.1 0x004FF760 PC1.0 0x004FFC50 XB1.0 ?.
    static bool GetPackageTargetFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050C070 XB1.2.1 0x8225D260 PC1.2 0x0050C1C0 PC1.1 0x004FF6E0 PC1.0 0x004FFBD0 XB1.0 ?.
    static bool GetCombatTargetFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00508340 XB1.2.1 0x8224CB10 PC1.2 0x00508490 PC1.1 0x004F8270 PC1.0 0x004F8760 XB1.0 ?.
    static bool ShowHeadTrackTarget(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050BFF0 XB1.2.1 0x8225D1C0 PC1.2 0x0050C140 PC1.1 0x004FF660 PC1.0 0x004FFB50 XB1.0 ?.
    static bool GetSelfFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050C980 XB1.2.1 0x8225EC90 PC1.2 0x0050CAD0 PC1.1 0x00500520 PC1.0 0x00500A10 XB1.0 ?.
    static bool ModFameFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050D3E0 XB1.2.1 0x8225FD50 PC1.2 0x0050D530 PC1.1 0x00501060 PC1.0 0x00501550 XB1.0 ?.
    static bool ModPCAttributeFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00507DC0 XB1.2.1 0x8224B910 PC1.2 0x00507F10 PC1.1 0x004F7970 PC1.0 0x004F7E60 XB1.0 ?.
    static bool ToggleLeavesFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00509D10 XB1.2.1 0x82252950 PC1.2 0x00509E60 PC1.1 0x00504EA0 PC1.0 0x00505310 XB1.0 ?.
    static bool ShowQuestsFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050A9A0 XB1.2.1 0x822548F8 PC1.2 0x0050AAF0 PC1.1 0x004FB230 PC1.0 0x004FB720 XB1.0 ?.
    static bool ToggleTrees(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050B6A0 XB1.2.1 0x8225AC98 PC1.2 0x0050B7F0 PC1.1 0x004FE500 PC1.0 0x004FE9F0 XB1.0 ?.
    static bool RemoveScriptPackageFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050BF80 XB1.2.1 0x8225D120 PC1.2 0x0050C0D0 PC1.1 0x004FF5F0 PC1.0 0x004FFAE0 XB1.0 ?.
    static bool GetActionRefFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050C1C0 XB1.2.1 0x8225D440 PC1.2 0x0050C310 PC1.1 0x004FF840 PC1.0 0x004FFD30 XB1.0 ?.
    static bool GetParentRefFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050CFB0 XB1.2.1 0x8225F680 PC1.2 0x0050D100 PC1.1 0x00500BC0 PC1.0 0x005010B0 XB1.0 ?.
    static bool ResetFallDamageTimerFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050D740 XB1.2.1 0x82261128 PC1.2 0x0050D890 PC1.1 0x00501910 PC1.0 0x00501E00 XB1.0 ?.
    static bool ModPCMiscStat(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050E9D0 XB1.2.1 0x822632A0 PC1.2 0x0050EB20 PC1.1 0x00503090 PC1.0 0x00503580 XB1.0 ?.
    static bool SetSceneIsComplex(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00507CB0 XB1.2.1 0x8224B678 PC1.2 0x00507E00 PC1.1 0x004F7860 PC1.0 0x004F7D50 XB1.0 ?.
    static bool ToggleSkyFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050FCA0 XB1.2.1 0x8224B9B0 PC1.2 0x0050FDF0 PC1.1 0x005035E0 PC1.0 0x00503A50 XB1.0 ?.
    static bool ToggleWireframeFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005081F0 XB1.2.1 0x8224C080 PC1.2 0x00508340 PC1.1 0x00503660 PC1.0 0x00503AD0 XB1.0 ?.
    static bool SetDebugTextFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050BB20 XB1.2.1 0x8225C0C8 PC1.2 0x0050BC70 PC1.1 0x004FEED0 PC1.0 0x004FF3C0 XB1.0 ?.
    static bool ModAmountStolenSoldFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050AA40 XB1.2.1 0x822554E8 PC1.2 0x0050AB90 PC1.1 0x004FB590 PC1.0 0x004FBA80 XB1.0 ?.
    static bool SetShowQuestItemsFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050BAC0 XB1.2.1 0x8225C010 PC1.2 0x0050BC10 PC1.1 0x004FEE50 PC1.0 0x004FF340 XB1.0 ?.
    static bool SetPlayerSleepHours(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050D460 XB1.2.1 0x8225FE10 PC1.2 0x0050D5B0 PC1.1 0x005010F0 PC1.0 0x005015E0 XB1.0 ?.
    static bool SetCanPCFastTravelFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050C230 XB1.2.1 0x8225D4C8 PC1.2 0x0050C380 PC1.1 0x004FF8B0 PC1.0 0x004FFDA0 XB1.0 ?.
    static bool GetForceRun(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050C330 XB1.2.1 0x8225D658 PC1.2 0x0050C480 PC1.1 0x004FF9B0 PC1.0 0x004FFEA0 XB1.0 ?.
    static bool GetForceSneak(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00507C60 XB1.2.1 0x8224B548 PC1.2 0x00507DB0 PC1.1 0x004F77B0 PC1.0 0x004F7CA0 XB1.0 ?.
    static bool ToggleBordersFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050AF90 XB1.2.1 0x82257AB0 PC1.2 0x0050B0E0 PC1.1 0x004FCBB0 PC1.0 0x004FD0A0 XB1.0 ?.
    static bool EvaluatePackageFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050D860 XB1.2.1 0x82261720 PC1.2 0x0050D9B0 PC1.1 0x00501CE0 PC1.0 0x005021D0 XB1.0 ?.
    static bool ToggleWaterSystem(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00506530 XB1.2.1 0x82261638 PC1.2 0x00506680 PC1.1 0x00501C60 PC1.0 0x00502150 XB1.0 ?.
    static bool IsInDangerousWaterFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050A120 XB1.2.1 ? PC1.2 0x0050A270 PC1.1 0x004FA700 PC1.0 0x004FABF0 XB1.0 ?.
    static bool ScriptEffectUpdateFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050C160 XB1.2.1 0x8225D3D8 PC1.2 0x0050C2B0 PC1.1 0x004FF7E0 PC1.0 0x004FFCD0 XB1.0 ?.
    static bool GetContainerFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005087A0 XB1.2.1 ? PC1.2 0x005088F0 PC1.1 0x004F8B70 PC1.0 0x004F9060 XB1.0 ?.
    static bool ToggleShadowVolumesFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00506990 XB1.2.1 0x82262D50 PC1.2 0x00506AE0 PC1.1 0x00502D00 PC1.0 0x005031F0 XB1.0 ?.
    static bool ToggleFogOfWar(SCRIPT_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x0050AA20 XB1.2.1 0x82254A88 PC1.2 0x0050AB70 PC1.1 0x004FB2B0 PC1.0 0x004FB7A0 XB1.0 ?.
    static bool RefreshShadersFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050AE10 XB1.2.1 0x82257478 PC1.2 0x0050AF60 PC1.1 0x004FCA50 PC1.0 0x004FCF40 XB1.0 ?.
    static bool StartConversation(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050AD00 XB1.2.1 0x82257320 PC1.2 0x0050AE50 PC1.1 0x004FC940 PC1.0 0x004FCE30 XB1.0 ?.
    static bool ShowMap(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050A8A0 XB1.2.1 0x82254780 PC1.2 0x0050A9F0 PC1.1 0x004FB130 PC1.0 0x004FB620 XB1.0 ?.
    static bool ToggleCellNode(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00508860 XB1.2.1 0x8224E838 PC1.2 0x005089B0 PC1.1 0x004F8C30 PC1.0 0x004F9120 XB1.0 ?.
    static bool SetImageSpaceGlowParamFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00508A20 XB1.2.1 0x8224EB80 PC1.2 0x00508B70 PC1.1 0x004F8DE0 PC1.0 0x004F92D0 XB1.0 ?.
    static bool ForceCloseFile(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00509610 XB1.2.1 0x82251668 PC1.2 0x00509760 PC1.1 0x004FA040 PC1.0 0x004FA530 XB1.0 ?.
    static bool StreamMusicFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005084A0 XB1.2.1 0x8224D400 PC1.2 0x005085F0 PC1.1 0x00503BD0 PC1.0 0x00504040 XB1.0 ?.
    static bool CenterOnExteriorFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005085D0 XB1.2.1 0x8224D580 PC1.2 0x00508720 PC1.1 0x004F8650 PC1.0 0x004F8B40 XB1.0 ?.
    static bool CenterOnWorldFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00508FC0 XB1.2.1 0x8224F730 PC1.2 0x00509110 PC1.1 0x004F93D0 PC1.0 0x004F98C0 XB1.0 ?.
    static bool SetPosFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00509110 XB1.2.1 0x8224FA58 PC1.2 0x00509260 PC1.1 0x004F9640 PC1.0 0x004F9B30 XB1.0 ?.
    static bool SetAngleFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005093B0 XB1.2.1 0x82250AC8 PC1.2 0x00509500 PC1.1 0x004F9AD0 PC1.0 0x004F9FC0 XB1.0 ?.
    static bool SetScaleFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00508B80 XB1.2.1 0x8224ED08 PC1.2 0x00508CD0 PC1.1 0x004F8F20 PC1.0 0x004F9410 XB1.0 ?.
    static bool HairTint(SCRIPT_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00508980 XB1.2.1 0x8224E990 PC1.2 0x00508AD0 PC1.1 0x004F8D40 PC1.0 0x004F9230 XB1.0 ?.
    static bool SetSTBBColorConstantsFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050C790 XB1.2.1 0x8225E9D0 PC1.2 0x0050C8E0 PC1.1 0x00500330 PC1.0 0x00500820 XB1.0 ?.
    static bool ForceFleeFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050C430 XB1.2.1 0x8225D9B0 PC1.2 0x0050C580 PC1.1 0x004FFBD0 PC1.0 0x005000C0 XB1.0 ?.
    static bool SetDoorDefaultOpenFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050AC40 XB1.2.1 0x82256C68 PC1.2 0x0050AD90 PC1.1 0x00505280 PC1.0 0x005056A0 XB1.0 ?.
    static bool ModFactionRank(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050AAA0 XB1.2.1 0x82255638 PC1.2 0x0050ABF0 PC1.1 0x004FB650 PC1.0 0x004FBB40 XB1.0 ?.
    static bool DuplicateNPCStatsFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050D680 XB1.2.1 0x82260EC0 PC1.2 0x0050D7D0 PC1.1 0x005017A0 PC1.0 0x00501C90 XB1.0 ?.
    static bool SetActorAlpha(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050D7B0 XB1.2.1 0x82261310 PC1.2 0x0050D900 PC1.1 0x00501A80 PC1.0 0x00501F70 XB1.0 ?.
    static bool SetNoRumorsFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050C8D0 XB1.2.1 0x8225EB88 PC1.2 0x0050CA20 PC1.1 0x00500470 PC1.0 0x00500960 XB1.0 ?.
    static bool ForceTakeCoverFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050C620 XB1.2.1 0x8225DEC0 PC1.2 0x0050C770 PC1.1 0x004FFF20 PC1.0 0x00500410 XB1.0 ?.
    static bool VampireFeedFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050A240 XB1.2.1 0x82253338 PC1.2 0x0050A390 PC1.1 0x004FA840 PC1.0 0x004FAD30 XB1.0 ?.
    static bool DisableFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050A150 XB1.2.1 0x822532A0 PC1.2 0x0050A2A0 PC1.1 0x004FA760 PC1.0 0x004FAC50 XB1.0 ?.
    static bool EnableFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00510B90 XB1.2.1 0x82250F50 PC1.2 0x00510CE0 PC1.1 0x005047A0 PC1.0 0x00504C10 XB1.0 ?.
    static bool RemoveSpellFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00511800 XB1.2.1 0x82256DA8 PC1.2 0x00511950 PC1.1 0x00505350 PC1.0 0x00505770 XB1.0 ?.
    static bool GetFactionReaction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00512870 XB1.2.1 0x8225B390 PC1.2 0x005129C0 PC1.1 0x00506050 PC1.0 0x00506470 XB1.0 ?.
    static bool MoveToFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00512910 XB1.2.1 0x8225B448 PC1.2 0x00512A60 PC1.1 0x005060F0 PC1.0 0x00506510 XB1.0 ?.
    static bool MoveToQuestTargetFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050CBC0 XB1.2.1 0x8225F0C8 PC1.2 0x0050CD10 PC1.1 0x00500830 PC1.0 0x00500D20 XB1.0 ?.
    static bool SetBarterGoldFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050CC80 XB1.2.1 0x8225F200 PC1.2 0x0050CDD0 PC1.1 0x00500910 PC1.0 0x00500E00 XB1.0 ?.
    static bool SetInvestmentGoldFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050D5E0 XB1.2.1 0x822604F0 PC1.2 0x0050D730 PC1.1 0x005014A0 PC1.0 0x00501990 XB1.0 ?.
    static bool SetPackageDurationFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050A050 XB1.2.1 0x82252FE0 PC1.2 0x0050A1A0 PC1.1 0x004FA540 PC1.0 0x004FAA30 XB1.0 ?.
    static bool Show1stPersonFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050C560 XB1.2.1 0x8225DB50 PC1.2 0x0050C6B0 PC1.1 0x004FFD00 PC1.0 0x005001F0 XB1.0 ?.
    static bool SetDoorOpenStateFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00507960 XB1.2.1 0x82249C20 PC1.2 0x00507AB0 PC1.1 0x004F7330 PC1.0 0x004F7820 XB1.0 ?.
    static bool TestAllCellsFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005061B0 XB1.2.1 0x82260B60 PC1.2 0x00506300 PC1.1 0x005016F0 PC1.0 0x00501BE0 XB1.0 ?.
    static bool StopMagicShader(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00507740 XB1.2.1 0x82249150 PC1.2 0x00507890 PC1.1 0x00503350 PC1.0 0x005037C0 XB1.0 ?.
    static bool PlayerSpellBook(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00504A10 XB1.2.1 0x8225A060 PC1.2 0x00504B60 PC1.1 0x004FDE20 PC1.0 0x004FE310 XB1.0 ?.
    static bool LockFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00506810 XB1.2.1 0x822626D8 PC1.2 0x00506960 PC1.1 0x00502930 PC1.0 0x00502E20 XB1.0 ?.
    static bool SetItemValueFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501E40 XB1.2.1 0x82250BE0 PC1.2 0x00501F90 PC1.1 0x004F9BB0 PC1.0 0x004FA0A0 XB1.0 ?.
    static bool ModScaleFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005016D0 XB1.2.1 0x8224D770 PC1.2 0x00501820 PC1.1 0x004F87E0 PC1.0 0x004F8CD0 XB1.0 ?.
    static bool SetActorValueFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501760 XB1.2.1 0x8224D830 PC1.2 0x005018B0 PC1.1 0x004F8870 PC1.0 0x004F8D60 XB1.0 ?.
    static bool SetSizeFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005017E0 XB1.2.1 0x8224D8E8 PC1.2 0x00501930 PC1.1 0x004F88F0 PC1.0 0x004F8DE0 XB1.0 ?.
    static bool ModActorValueFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00500F70 XB1.2.1 0x8224BA80 PC1.2 0x005010C0 PC1.1 0x004F7A10 PC1.0 0x004F7F00 XB1.0 ?.
    static bool ToggleDetectionStats(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00501040 XB1.2.1 0x8224C0F8 PC1.2 0x00501190 PC1.1 0x004F7E70 PC1.0 0x004F8360 XB1.0 ?.
    static bool RunMemoryPass(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502210 XB1.2.1 0x822529F8 PC1.2 0x00502360 PC1.1 0x004FA220 PC1.0 0x004FA710 XB1.0 ?.
    static bool ShowFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00500D90 XB1.2.1 0x82249FF0 PC1.2 0x00500EE0 PC1.1 0x004F7570 PC1.0 0x004F7A60 XB1.0 ?.
    static bool ForceWeather(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005003F0 XB1.2.1 0x82248318 PC1.2 0x00500540 PC1.1 0x004F65A0 PC1.0 0x004F6A90 XB1.0 ?.
    static bool GetDistanceFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00500570 XB1.2.1 0x82248BA8 PC1.2 0x005006C0 PC1.1 0x004F6990 PC1.0 0x004F6E80 XB1.0 ?.
    static bool GetOwnershipFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005005F0 XB1.2.1 0x82248D80 PC1.2 0x00500740 PC1.1 0x004F6A90 PC1.0 0x004F6F80 XB1.0 ?.
    static bool DropMeFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00500650 XB1.2.1 0x82248E28 PC1.2 0x005007A0 PC1.1 0x004F6AF0 PC1.0 0x004F6FE0 XB1.0 ?.
    static bool DropItemFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505E60 XB1.2.1 0x822600F8 PC1.2 0x00505FB0 PC1.1 0x00501320 PC1.0 0x00501810 XB1.0 ?.
    static bool SetCellOwnershipFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00506310 XB1.2.1 0x822611D0 PC1.2 0x00506460 PC1.1 0x00501980 PC1.0 0x00501E70 XB1.0 ?.
    static bool GetPCMiscStat(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00506750 XB1.2.1 0x82262598 PC1.2 0x005068A0 PC1.1 0x00502860 PC1.0 0x00502D50 XB1.0 ?.
    static bool SetIgnoreFriendlyHitsFunction(SCRIPT_FUNCTION_ARGS);
    // Knocks a target actor back from the calling actor.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050EAB0 XB1.2.1 0x82263780 PC1.2 0x0050EC00 PC1.1 - PC1.0 - XB1.0 ?.
    static bool PushActorAwayFunction(SCRIPT_FUNCTION_ARGS);
    // Prints the memory context output file name (MEM_DEBUG only).
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00500890 XB1.2.1 0x82249428 PC1.2 0x005009E0 PC1.1 0x004F6E30 PC1.0 0x004F7320 XB1.0 ?.
    static bool OutputMemContexts(SCRIPT_FUNCTION_ARGS);
    // Archive profiling output command (profiling is compiled out).
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00500AE0 XB1.2.1 0x82249588 PC1.2 0x00500C30 PC1.1 0x004F7040 PC1.0 0x004F7530 XB1.0 ?.
    static bool OutputArchiveProfile(SCRIPT_FUNCTION_ARGS);
    // Sets the refraction power of the reference (the console command).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00507E60 XB1.2.1 0x8224BB48 PC1.2 0x00507FB0 PC1.1 0x004F7AA0 PC1.0 0x004F7F90 XB1.0 ?.
    static bool SetActorRefractionFunction(SCRIPT_FUNCTION_ARGS);
    // Sets the refraction fire power and period of a non-actor reference.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00507FF0 XB1.2.1 0x8224BD30 PC1.2 0x00508140 PC1.1 0x004F7C30 PC1.0 0x004F8120 XB1.0 ?.
    static bool SetTargetRefractionFire(SCRIPT_FUNCTION_ARGS);
    // Prints the value of an INI setting (GetINISetting).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00514230 XB1.2.1 0x8224E050 PC1.2 0x00514490 PC1.1 0x00509780 PC1.0 0x00509C00 XB1.0 ?.
    static bool GetINISettingFunction(SCRIPT_FUNCTION_ARGS);
    // Sets the value of an INI setting (SetINISetting).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005143C0 XB1.2.1 0x8224E180 PC1.2 0x00514620 PC1.1 0x00509960 PC1.0 0x00509DE0 XB1.0 ?.
    static bool SetINISettingFunction(SCRIPT_FUNCTION_ARGS);
    // Sets the local and LOD tree mipmap LOD biases and prints the old and new values.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00514500 XB1.2.1 0x8224EA48 PC1.2 0x00514760 PC1.1 0x00509AE0 PC1.0 0x00509F60 XB1.0 ?.
    static bool SetTreeMipmapBias(SCRIPT_FUNCTION_ARGS);
    // Rotates the reference about an axis by an amount in degrees.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00510620 XB1.2.1 0x8224EE30 PC1.2 0x00510770 PC1.1 0x00504250 PC1.0 0x005046C0 XB1.0 ?.
    static bool RotateFunction(SCRIPT_FUNCTION_ARGS);
    // Applies an effect shader to the reference.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505FE0 XB1.2.1 0x822605E0 PC1.2 0x00506130 PC1.1 0x00501540 PC1.0 0x00501A30 XB1.0 ?.
    static bool PlayMagicShader(SCRIPT_FUNCTION_ARGS);
    // Prints the script variables and state of a quest.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00509B30 XB1.2.1 0x822526B0 PC1.2 0x00509C80 PC1.1 0x00504CB0 PC1.0 0x00505120 XB1.0 ?.
    static bool ShowQuestVarsFunction(SCRIPT_FUNCTION_ARGS);
    // Lists the console commands and script functions with their help text.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00501540 XB1.2.1 0x8224D068 PC1.2 0x00501690 PC1.1 0x004F8440 PC1.0 0x004F8930 XB1.0 ?.
    static bool HelpFunction(SCRIPT_FUNCTION_ARGS);
    // Allocates memory and reports the free memory.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005069D0 XB1.2.1 0x82262E70 PC1.2 0x00506B20 PC1.1 0x00502DC0 PC1.0 0x005032B0 XB1.0 ?.
    static bool WasteMemory(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505A30 XB1.2.1 0x8225E098 PC1.2 0x00505B80 PC1.1 0x00500090 PC1.0 0x00500580 XB1.0 ?.
    static bool SetGhostFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505AC0 XB1.2.1 0x8225E7B0 PC1.2 0x00505C10 PC1.1 0x005001D0 PC1.0 0x005006C0 XB1.0 ?.
    static bool SetUnconsciousFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505C80 XB1.2.1 0x8225EFF8 PC1.2 0x00505DD0 PC1.1 0x005007A0 PC1.0 0x00500C90 XB1.0 ?.
    static bool ModBarterGoldFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505250 XB1.2.1 0x8225B7A0 PC1.2 0x005053A0 PC1.1 0x004FE900 PC1.0 0x004FEDF0 XB1.0 ?.
    static bool SetCombatStyleFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005052D0 XB1.2.1 0x8225BAA0 PC1.2 0x00505420 PC1.1 0x004FEA10 PC1.0 0x004FEF00 XB1.0 ?.
    static bool SetQuestObjectFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005053D0 XB1.2.1 0x8225BC00 PC1.2 0x00505520 PC1.1 0x004FEB10 PC1.0 0x004FF000 XB1.0 ?.
    static bool IsActorDetected(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505020 XB1.2.1 0x8225AE90 PC1.2 0x00505170 PC1.1 0x004FE650 PC1.0 0x004FEB40 XB1.0 ?.
    static bool RemoveFlamesFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005050B0 XB1.2.1 0x8225B550 PC1.2 0x00505200 PC1.1 0x004FE6E0 PC1.0 0x004FEBD0 XB1.0 ?.
    static bool GetIsCurrentPackageFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00504B00 XB1.2.1 0x8225A1C0 PC1.2 0x00504C50 PC1.1 0x004FDF10 PC1.0 0x004FE400 XB1.0 ?.
    static bool UnlockFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00504F70 XB1.2.1 0x8225AD88 PC1.2 0x005050C0 PC1.1 0x004FE5A0 PC1.0 0x004FEA90 XB1.0 ?.
    static bool AddFlamesFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503A50 XB1.2.1 0x822571B8 PC1.2 0x00503BA0 PC1.1 0x004FC830 PC1.0 0x004FCD20 XB1.0 ?.
    static bool ModDisposition(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504C60 XB1.2.1 0x8225A3B8 PC1.2 0x00504DB0 PC1.1 0x004FE080 PC1.0 0x004FE570 XB1.0 ?.
    static bool GetCrimeFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00504DB0 XB1.2.1 0x8225A7B8 PC1.2 0x00504F00 PC1.1 0x004FE310 PC1.0 0x004FE800 XB1.0 ?.
    static bool PayFineThiefFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005031A0 XB1.2.1 0x82256250 PC1.2 0x005032F0 PC1.1 0x004FBF70 PC1.0 0x004FC460 XB1.0 ?.
    static bool SetCellPublicFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005032D0 XB1.2.1 0x82256428 PC1.2 0x00503420 PC1.1 0x004FC0A0 PC1.0 0x004FC590 XB1.0 ?.
    static bool SetChargenValue(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503810 XB1.2.1 0x82256EF0 PC1.2 0x00503960 PC1.1 0x004FC5F0 PC1.0 0x004FCAE0 XB1.0 ?.
    static bool SetFactionReaction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005038A0 XB1.2.1 0x82256FB0 PC1.2 0x005039F0 PC1.1 0x004FC680 PC1.0 0x004FCB70 XB1.0 ?.
    static bool ModFactionReaction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501D30 XB1.2.1 0x82250900 PC1.2 0x00501E80 PC1.1 0x004F99C0 PC1.0 0x004F9EB0 XB1.0 ?.
    static bool StopCombatFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005028F0 XB1.2.1 0x82255580 PC1.2 0x00502A40 PC1.1 0x004FB5F0 PC1.0 0x004FBAE0 XB1.0 ?.
    static bool ResetHealthFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502810 XB1.2.1 0x822553D0 PC1.2 0x00502960 PC1.1 0x004FB4B0 PC1.0 0x004FB9A0 XB1.0 ?.
    static bool GetDetected(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503010 XB1.2.1 0x82256040 PC1.2 0x00503160 PC1.1 0x004FBDE0 PC1.0 0x004FC2D0 XB1.0 ?.
    static bool GetShouldAttack(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503990 XB1.2.1 0x822570F0 PC1.2 0x00503AE0 PC1.1 0x004FC770 PC1.0 0x004FCC60 XB1.0 ?.
    static bool GetDisposition(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503B60 XB1.2.1 0x82257B18 PC1.2 0x00503CB0 PC1.1 0x004FCBF0 PC1.0 0x004FD0E0 XB1.0 ?.
    static bool AddTopicFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502D30 XB1.2.1 0x82255C48 PC1.2 0x00502E80 PC1.1 0x004FBB00 PC1.0 0x004FBFF0 XB1.0 ?.
    static bool StartQuestFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502D80 XB1.2.1 0x82255CE0 PC1.2 0x00502ED0 PC1.1 0x004FBB50 PC1.0 0x004FC040 XB1.0 ?.
    static bool StopQuestFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502DD0 XB1.2.1 0x82255D78 PC1.2 0x00502F20 PC1.1 0x004FBBA0 PC1.0 0x004FC090 XB1.0 ?.
    static bool CompleteQuestFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501340 XB1.2.1 0x8224C958 PC1.2 0x00501490 PC1.1 0x004F81C0 PC1.0 0x004F86B0 XB1.0 ?.
    static bool SetAllVisible(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501390 XB1.2.1 0x8224C9D8 PC1.2 0x005014E0 PC1.1 0x004F8210 PC1.0 0x004F8700 XB1.0 ?.
    static bool SetNoAvoidance(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00501CF0 XB1.2.1 0x822503F8 PC1.2 0x00501E40 PC1.1 0x004F9990 PC1.0 0x004F9E80 XB1.0 ?.
    static bool SkipAnimFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505DB0 XB1.2.1 0x8225FEA8 PC1.2 0x00505F00 PC1.1 0x00501150 PC1.0 0x00501640 XB1.0 ?.
    static bool GetArmorRatingUpperFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005049B0 XB1.2.1 0x82259A88 PC1.2 0x00504B00 PC1.1 0x004FDDC0 PC1.0 0x004FE2B0 XB1.0 ?.
    static bool GetCurrentAIPackageFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504E90 XB1.2.1 0x8225A990 PC1.2 0x00504FE0 PC1.1 0x004FE460 PC1.0 0x004FE950 XB1.0 ?.
    static bool GetCurrentAIProcedureFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502B00 XB1.2.1 0x82255960 PC1.2 0x00502C50 PC1.1 0x004FB8D0 PC1.0 0x004FBDC0 XB1.0 ?.
    static bool GetTalkedToPC(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005022F0 XB1.2.1 0x822531B0 PC1.2 0x00502440 PC1.1 0x004FA6A0 PC1.0 0x004FAB90 XB1.0 ?.
    static bool ScriptEffectStartFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502320 XB1.2.1 0x822531F0 PC1.2 0x00502470 PC1.1 0x004FA6D0 PC1.0 0x004FABC0 XB1.0 ?.
    static bool ScriptEffectFinishFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502350 XB1.2.1 0x82253270 PC1.2 0x005024A0 PC1.1 0x004FA730 PC1.0 0x004FAC20 XB1.0 ?.
    static bool ScriptEffectElapsedTimeFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7C00 XB1.2.1 0x8223C9A0 PC1.2 0x004F7C90 PC1.1 0x004EC6C0 PC1.0 0x004ECB80 XB1.0 ?.
    static bool GetCurrentAIProcedureConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F78B0 XB1.2.1 0x8223C120 PC1.2 0x004F7940 PC1.1 0x004EC150 PC1.0 0x004EC610 XB1.0 ?.
    static bool GetCurrentAIPackageConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6B50 XB1.2.1 0x8223A130 PC1.2 0x004F6BE0 PC1.1 0x004EE270 PC1.0 0x004EE730 XB1.0 ?.
    static bool GetShouldAttackConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6400 XB1.2.1 0x82238B90 PC1.2 0x004F6490 PC1.1 0x004EA6F0 PC1.0 0x004EABB0 XB1.0 ?.
    static bool GetDetectedConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F84F0 XB1.2.1 0x8223E750 PC1.2 0x004F8580 PC1.1 0x004ED870 PC1.0 0x004EDD30 XB1.0 ?.
    static bool GetArmorRatingUpperConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F86A0 XB1.2.1 0x8223F458 PC1.2 0x004F8730 PC1.1 0x004EDC60 PC1.0 0x004EE120 XB1.0 ?.
    static bool IsInDangerousWaterConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4E20 XB1.2.1 0x8223B078 PC1.2 0x004F4E80 PC1.1 0x004EB870 PC1.0 0x004EBD30 XB1.0 ?.
    static bool GetDispositionConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7FA0 XB1.2.1 0x8223D360 PC1.2 0x004F8030 PC1.1 0x004ECC60 PC1.0 0x004ED120 XB1.0 ?.
    static bool GetIsCurrentPackageConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7AF0 XB1.2.1 0x8223C598 PC1.2 0x004F7B80 PC1.1 0x004EC460 PC1.0 0x004EC920 XB1.0 ?.
    static bool GetCrimeConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8590 XB1.2.1 0x8223EF08 PC1.2 0x004F8620 PC1.1 0x004ED920 PC1.0 0x004EDDE0 XB1.0 ?.
    static bool GetPCMiscStatConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505680 XB1.2.1 0x8225D068 PC1.2 0x005057D0 PC1.1 0x004FF580 PC1.0 0x004FFA70 XB1.0 ?.
    static bool SetDestroyedFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F74B0 XB1.2.1 0x8223B750 PC1.2 0x004F7540 PC1.1 0x004EBC80 PC1.0 0x004EC140 XB1.0 ?.
    static bool GetHeadingAngleConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00504820 XB1.2.1 0x822596F0 PC1.2 0x00504970 PC1.1 0x004FDC30 PC1.0 0x004FE120 XB1.0 ?.
    static bool GetHeadingAngleFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8140 XB1.2.1 0x8223D908 PC1.2 0x004F81D0 PC1.1 0x004ED000 PC1.0 0x004ED4C0 XB1.0 ?.
    static bool GetPCFactionMurderConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F81A0 XB1.2.1 0x8223D990 PC1.2 0x004F8230 PC1.1 0x004ED070 PC1.0 0x004ED530 XB1.0 ?.
    static bool GetPCFactionStealConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8200 XB1.2.1 0x8223DA18 PC1.2 0x004F8290 PC1.1 0x004ED0E0 PC1.0 0x004ED5A0 XB1.0 ?.
    static bool GetPCFactionAttackConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8260 XB1.2.1 0x8223DAA0 PC1.2 0x004F82F0 PC1.1 0x004ED150 PC1.0 0x004ED610 XB1.0 ?.
    static bool GetPCFactionSubmitAuthorityConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005054E0 XB1.2.1 0x8225CB08 PC1.2 0x00505630 PC1.1 0x004FF1A0 PC1.0 0x004FF690 XB1.0 ?.
    static bool GetPCFactionMurderFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505540 XB1.2.1 0x8225CC50 PC1.2 0x00505690 PC1.1 0x004FF290 PC1.0 0x004FF780 XB1.0 ?.
    static bool GetPCFactionStealFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005055A0 XB1.2.1 0x8225CD98 PC1.2 0x005056F0 PC1.1 0x004FF380 PC1.0 0x004FF870 XB1.0 ?.
    static bool GetPCFactionAttackFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505600 XB1.2.1 0x8225CEE0 PC1.2 0x00505750 PC1.1 0x004FF470 PC1.0 0x004FF960 XB1.0 ?.
    static bool GetPCFactionSubmitAuthorityFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005067C0 XB1.2.1 0x82262650 PC1.2 0x00506910 PC1.1 0x005028D0 PC1.0 0x00502DC0 XB1.0 ?.
    static bool GetIgnoreFriendlyHitsFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00506450 XB1.2.1 0x82261450 PC1.2 0x005065A0 PC1.1 0x00501B80 PC1.0 0x00502070 XB1.0 ?.
    static bool TriggerHitShaderFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00506260 XB1.2.1 0x82260FB8 PC1.2 0x005063B0 PC1.1 0x00501860 PC1.0 0x00501D50 XB1.0 ?.
    static bool ResetCellFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005068C0 XB1.2.1 0x82262A88 PC1.2 0x00506A10 PC1.1 0x00502C30 PC1.0 0x00503120 XB1.0 ?.
    static bool RunCellTest(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005057D0 XB1.2.1 0x8225D920 PC1.2 0x00505920 PC1.1 0x004FFB90 PC1.0 0x00500080 XB1.0 ?.
    static bool GetDoorDefaultOpenFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005063D0 XB1.2.1 0x822612A0 PC1.2 0x00506520 PC1.1 0x00501A40 PC1.0 0x00501F30 XB1.0 ?.
    static bool GetNoRumorsFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00506410 XB1.2.1 0x822613F0 PC1.2 0x00506560 PC1.1 0x00501B40 PC1.0 0x00502030 XB1.0 ?.
    static bool GetWhichServiceFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005064B0 XB1.2.1 0x82261558 PC1.2 0x00506600 PC1.1 0x00501BE0 PC1.0 0x005020D0 XB1.0 ?.
    static bool IsActorRidingHorseFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005064F0 XB1.2.1 0x822615C8 PC1.2 0x00506640 PC1.1 0x00501C20 PC1.0 0x00502110 XB1.0 ?.
    static bool IsPlayersLastRiddenHorseFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00506570 XB1.2.1 0x822616A8 PC1.2 0x005066C0 PC1.1 0x00501CA0 PC1.0 0x00502190 XB1.0 ?.
    static bool IsTurnInArrestFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00508180 XB1.2.1 0x8224BF08 PC1.2 0x005082D0 PC1.1 0x004F7DC0 PC1.0 0x004F82B0 XB1.0 ?.
    static bool ToggleRefractionDebug(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050A3E0 XB1.2.1 0x82254148 PC1.2 0x0050A530 PC1.1 0x004FAC80 PC1.0 0x004FB170 XB1.0 ?.
    static bool Autosave(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050BAA0 XB1.2.1 0x8225BFE8 PC1.2 0x0050BBF0 PC1.1 0x004FEE30 PC1.0 0x004FF320 XB1.0 ?.
    static bool GetPlayerSleepHours(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050D8C0 XB1.2.1 0x822617E8 PC1.2 0x0050DA10 PC1.1 0x00501D40 PC1.0 0x00502230 XB1.0 ?.
    static bool ToggleWaterRadius(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050E320 XB1.2.1 0x82262358 PC1.2 0x0050E470 PC1.1 0x00502840 PC1.0 0x00502D30 XB1.0 ?.
    static bool Reset3DStateFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00506E90 XB1.2.1 0x822636F8 PC1.2 0x00506FE0 PC1.1 - PC1.0 - XB1.0 -.
    static bool ClearFaceGenModelData(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00507620 XB1.2.1 0x82248D28 PC1.2 0x00507770 PC1.1 - PC1.0 - XB1.0 -.
    static bool ClearOwnershipFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005077E0 XB1.2.1 0x822496C0 PC1.2 0x00507930 PC1.1 0x004F71B0 PC1.0 0x004F76A0 XB1.0 ?.
    static bool QuitGame(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00513B60 XB1.2.1 ? PC1.2 0x00513DC0 PC1.1 0x00509100 PC1.0 0x00509580 XB1.0 ?.
    static bool SaveIniFiles(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005072B0 XB1.2.1 ? PC1.2 0x00507400 PC1.1 0x004F6530 PC1.0 0x004F6A20 XB1.0 ?.
    static bool GetButtonPressedFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00507930 XB1.2.1 0x82249A10 PC1.2 0x00507A80 PC1.1 0x004F7280 PC1.0 0x004F7770 XB1.0 ?.
    static bool ToggleVerboseFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00507A00 XB1.2.1 0x82249D08 PC1.2 0x00507B50 PC1.1 0x004F73D0 PC1.0 0x004F78C0 XB1.0 ?.
    static bool ToggleEmotionsFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00507B90 XB1.2.1 0x8224A090 PC1.2 0x00507CE0 PC1.1 0x004F75E0 PC1.0 0x004F7AD0 XB1.0 ?.
    static bool ReleaseWeatherOverride(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00507BA0 XB1.2.1 0x8224B1F0 PC1.2 0x00507CF0 PC1.1 0x004F75F0 PC1.0 0x004F7AE0 XB1.0 ?.
    static bool ToggleConversationStatsFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00507BD0 XB1.2.1 0x8224B300 PC1.2 0x00507D20 PC1.1 0x004F7650 PC1.0 0x004F7B40 XB1.0 ?.
    static bool ToggleMagicStatsFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005081B0 XB1.2.1 0x8224BF68 PC1.2 0x00508300 PC1.1 0x004F7DF0 PC1.0 0x004F82E0 XB1.0 ?.
    static bool ToggleLiteBriteFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00508300 XB1.2.1 0x8224C860 PC1.2 0x00508450 PC1.1 0x004F8130 PC1.0 0x004F8620 XB1.0 ?.
    static bool ToggleCombatAI(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005056F0 XB1.2.1 0x8225D7E8 PC1.2 0x00505840 PC1.1 0x004FFAB0 PC1.0 0x004FFFA0 XB1.0 ?.
    static bool AdvanceLevelFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505850 XB1.2.1 0x8225DCA0 PC1.2 0x005059A0 PC1.1 0x004FFE00 PC1.0 0x005002F0 XB1.0 ?.
    static bool ShowRaceMenu(SCRIPT_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00505870 XB1.2.1 0x8225DCD8 PC1.2 0x005059C0 PC1.1 0x004FFE20 PC1.0 0x00500310 XB1.0 ?.
    static bool ShowBirthSignMenuFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505890 XB1.2.1 0x8225DD10 PC1.2 0x005059E0 PC1.1 0x004FFE40 PC1.0 0x00500330 XB1.0 ?.
    static bool ShowSpellmakingMenu(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005058B0 XB1.2.1 0x8225DD48 PC1.2 0x00505A00 PC1.1 0x004FFE60 PC1.0 0x00500350 XB1.0 ?.
    static bool ShowEnchantmentMenu(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005062B0 XB1.2.1 0x82261080 PC1.2 0x00506400 PC1.1 0x005018B0 PC1.0 0x00501DA0 XB1.0 ?.
    static bool EnableLinkedPathPointsFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005062D0 XB1.2.1 0x822610B8 PC1.2 0x00506420 PC1.1 0x005018D0 PC1.0 0x00501DC0 XB1.0 ?.
    static bool DisableLinkedPathPointsFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x005064A0 XB1.2.1 0x822614C8 PC1.2 0x005065F0 PC1.1 0x00501BD0 PC1.0 0x005020C0 XB1.0 ?.
    static bool RefreshTopicListFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00506AD0 XB1.2.1 0x82262F98 PC1.2 0x00506C20 PC1.1 0x00502EA0 PC1.0 0x00503390 XB1.0 ?.
    static bool ClearAdaptedLight(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00506AF0 XB1.2.1 0x82262FD0 PC1.2 0x00506C40 PC1.1 0x00502EC0 PC1.0 0x005033B0 XB1.0 ?.
    static bool SendCrimeAlarmFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005131F0 XB1.2.1 0x822624F0 PC1.2 0x00513340 PC1.1 0x005067A0 PC1.0 0x00506BC0 XB1.0 ?.
    static bool SetRigidBodyMass(SCRIPT_FUNCTION_ARGS);
    // Cast: makes the reference cast a spell at a target.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501F50 XB1.2.1 0x82251088 PC1.2 0x005020A0 PC1.1 0x004F9CC0 PC1.0 0x004FA1B0 XB1.0 ?.
    static bool CastFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504CE0 XB1.2.1 ? PC1.2 0x00504E30 PC1.1 0x004FE100 PC1.0 0x004FE5F0 XB1.0 ?.
    static bool GetCrimeGold(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504E10 XB1.2.1 ? PC1.2 0x00504F60 PC1.1 0x004FE360 PC1.0 0x004FE850 XB1.0 ?.
    static bool IsGuard(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504E30 XB1.2.1 ? PC1.2 0x00504F80 PC1.1 0x004FE400 PC1.0 0x004FE8F0 XB1.0 ?.
    static bool GetCanPayCrimeGold(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504E50 XB1.2.1 ? PC1.2 0x00504FA0 PC1.1 0x004FE420 PC1.0 0x004FE910 XB1.0 ?.
    static bool IsTalkingFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504E70 XB1.2.1 ? PC1.2 0x00504FC0 PC1.1 0x004FE440 PC1.0 0x004FE930 XB1.0 ?.
    static bool GetWalkSpeedFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005053B0 XB1.2.1 ? PC1.2 0x00505500 PC1.1 0x004FEAF0 PC1.0 0x004FEFE0 XB1.0 ?.
    static bool IsSwimming(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00506CC0 XB1.2.1 0x82263330 PC1.2 0x00506E10 PC1.1 0x005030F0 PC1.0 0x005035E0 XB1.0 ?.
    static bool IsEssentialFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00506D00 XB1.2.1 0x82263398 PC1.2 0x00506E50 PC1.1 0x00503130 PC1.0 0x00503620 XB1.0 ?.
    static bool IsActorFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00506D40 XB1.2.1 0x82263428 PC1.2 0x00506E90 PC1.1 0x00503170 PC1.0 0x00503660 XB1.0 ?.
    static bool IsPlayerMovingIntoNewSpaceFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00506D80 XB1.2.1 0x822634A0 PC1.2 0x00506ED0 PC1.1 0x005031B0 PC1.0 0x005036A0 XB1.0 ?.
    static bool GetTimeDeadFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502270 XB1.2.1 0x822530D0 PC1.2 0x005023C0 PC1.1 0x004FA620 PC1.0 0x004FAB10 XB1.0 ?.
    static bool MenuModeFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503390 XB1.2.1 0x82256530 PC1.2 0x005034E0 PC1.1 0x004FC170 PC1.0 0x004FC660 XB1.0 ?.
    static bool GetIsSex(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503470 XB1.2.1 0x82256640 PC1.2 0x005035C0 PC1.1 0x004FC250 PC1.0 0x004FC740 XB1.0 ?.
    static bool GetPCIsClass(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005034D0 XB1.2.1 0x822566D0 PC1.2 0x00503620 PC1.1 0x004FC2B0 PC1.0 0x004FC7A0 XB1.0 ?.
    static bool GetPCIsRace(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503530 XB1.2.1 0x82256760 PC1.2 0x00503680 PC1.1 0x004FC310 PC1.0 0x004FC800 XB1.0 ?.
    static bool GetPCIsSex(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503590 XB1.2.1 0x822567E8 PC1.2 0x005036E0 PC1.1 0x004FC370 PC1.0 0x004FC860 XB1.0 ?.
    static bool GetPCInFaction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005036B0 XB1.2.1 0x82256978 PC1.2 0x00503800 PC1.1 0x004FC490 PC1.0 0x004FC980 XB1.0 ?.
    static bool GetIsUsedItemType(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505DD0 XB1.2.1 0x82260048 PC1.2 0x00505F20 PC1.1 0x00501290 PC1.0 0x00501780 XB1.0 ?.
    static bool GetCellOwnershipFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502370 XB1.2.1 0x82253408 PC1.2 0x005024C0 PC1.1 0x004FA930 PC1.0 0x004FAE20 XB1.0 ?.
    static bool GetDisabledFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502390 XB1.2.1 0x82253420 PC1.2 0x005024E0 PC1.1 0x004FA950 PC1.0 0x004FAE40 XB1.0 ?.
    static bool GetLockedFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005023B0 XB1.2.1 0x82253438 PC1.2 0x00502500 PC1.1 0x004FA970 PC1.0 0x004FAE60 XB1.0 ?.
    static bool GetLockLevelFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005027B0 XB1.2.1 0x82255388 PC1.2 0x00502900 PC1.1 0x004FB450 PC1.0 0x004FB940 XB1.0 ?.
    static bool SameFactionAsPC(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005027D0 XB1.2.1 0x822553A0 PC1.2 0x00502920 PC1.1 0x004FB470 PC1.0 0x004FB960 XB1.0 ?.
    static bool SameRaceAsPC(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005027F0 XB1.2.1 0x822553B8 PC1.2 0x00502940 PC1.1 0x004FB490 PC1.0 0x004FB980 XB1.0 ?.
    static bool SameSexAsPC(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504890 XB1.2.1 0x82259920 PC1.2 0x005049E0 PC1.1 0x004FDCA0 PC1.0 0x004FE190 XB1.0 ?.
    static bool IsWeaponOutFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005048B0 XB1.2.1 0x82259948 PC1.2 0x00504A00 PC1.1 0x004FDCC0 PC1.0 0x004FE1B0 XB1.0 ?.
    static bool IsTorchOutFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005048D0 XB1.2.1 0x82259970 PC1.2 0x00504A20 PC1.1 0x004FDCE0 PC1.0 0x004FE1D0 XB1.0 ?.
    static bool IsShieldOutFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x005048F0 XB1.2.1 0x82259998 PC1.2 0x00504A40 PC1.1 0x004FDD00 PC1.0 0x004FE1F0 XB1.0 ?.
    static bool IsYieldingFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504910 XB1.2.1 0x822599C0 PC1.2 0x00504A60 PC1.1 0x004FDD20 PC1.0 0x004FE210 XB1.0 ?.
    static bool IsFacingUpFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504930 XB1.2.1 0x822599E8 PC1.2 0x00504A80 PC1.1 0x004FDD40 PC1.0 0x004FE230 XB1.0 ?.
    static bool IsLeftUpFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504950 XB1.2.1 0x82259A10 PC1.2 0x00504AA0 PC1.1 0x004FDD60 PC1.0 0x004FE250 XB1.0 ?.
    static bool GetKnockedStateFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504970 XB1.2.1 0x82259A38 PC1.2 0x00504AC0 PC1.1 0x004FDD80 PC1.0 0x004FE270 XB1.0 ?.
    static bool GetWeaponAnimTypeFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00504990 XB1.2.1 0x82259A60 PC1.2 0x00504AE0 PC1.1 0x004FDDA0 PC1.0 0x004FE290 XB1.0 ?.
    static bool GetWeaponSkillTypeFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005049D0 XB1.2.1 0x82259AB0 PC1.2 0x00504B20 PC1.1 0x004FDDE0 PC1.0 0x004FE2D0 XB1.0 ?.
    static bool IsWaitingFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005049F0 XB1.2.1 0x82259AD8 PC1.2 0x00504B40 PC1.1 0x004FDE00 PC1.0 0x004FE2F0 XB1.0 ?.
    static bool IsIdlePlayingFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504EB0 XB1.2.1 0x8225A9B8 PC1.2 0x00505000 PC1.1 0x004FE480 PC1.0 0x004FE970 XB1.0 ?.
    static bool GetTrespassWarningLevelFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504ED0 XB1.2.1 0x8225A9E0 PC1.2 0x00505020 PC1.1 0x004FE4A0 PC1.0 0x004FE990 XB1.0 ?.
    static bool IsTrespassingFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504EF0 XB1.2.1 0x8225AA08 PC1.2 0x00505040 PC1.1 0x004FE4C0 PC1.0 0x004FE9B0 XB1.0 ?.
    static bool IsInMyOwnedCellFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504F10 XB1.2.1 0x8225AA30 PC1.2 0x00505060 PC1.1 0x004FE4E0 PC1.0 0x004FE9D0 XB1.0 ?.
    static bool IsContinuingPackagePCNearFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504F30 XB1.2.1 0x8225AD38 PC1.2 0x00505080 PC1.1 0x004FE560 PC1.0 0x004FEA50 XB1.0 ?.
    static bool CanHaveFlamesFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504F50 XB1.2.1 0x8225AD60 PC1.2 0x005050A0 PC1.1 0x004FE580 PC1.0 0x004FEA70 XB1.0 ?.
    static bool HasFlamesFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505090 XB1.2.1 0x8225AF58 PC1.2 0x005051E0 PC1.1 0x004FE6C0 PC1.0 0x004FEBB0 XB1.0 ?.
    static bool GetOpenStateFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502C40 XB1.2.1 0x82255B00 PC1.2 0x00502D90 PC1.1 0x004FBA10 PC1.0 0x004FBF00 XB1.0 ?.
    static bool GetStageDone(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502E20 XB1.2.1 0x82255E10 PC1.2 0x00502F70 PC1.1 0x004FBBF0 PC1.0 0x004FC0E0 XB1.0 ?.
    static bool GetFactionRankDifference(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005030D0 XB1.2.1 0x82256140 PC1.2 0x00503220 PC1.1 0x004FBEA0 PC1.0 0x004FC390 XB1.0 ?.
    static bool GetInCellParam(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502630 XB1.2.1 0x82255188 PC1.2 0x00502780 PC1.1 0x004FB2D0 PC1.0 0x004FB7C0 XB1.0 ?.
    static bool GetDisease(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502650 XB1.2.1 0x822551D8 PC1.2 0x005027A0 PC1.1 0x004FB2F0 PC1.0 0x004FB7E0 XB1.0 ?.
    static bool GetVampire(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502670 XB1.2.1 0x822551F0 PC1.2 0x005027C0 PC1.1 0x004FB310 PC1.0 0x004FB800 XB1.0 ?.
    static bool GetClothingValue(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502690 XB1.2.1 0x82255208 PC1.2 0x005027E0 PC1.1 0x004FB330 PC1.0 0x004FB820 XB1.0 ?.
    static bool SameFaction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005026F0 XB1.2.1 0x82255288 PC1.2 0x00502840 PC1.1 0x004FB390 PC1.0 0x004FB880 XB1.0 ?.
    static bool SameRace(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502750 XB1.2.1 0x82255308 PC1.2 0x005028A0 PC1.1 0x004FB3F0 PC1.0 0x004FB8E0 XB1.0 ?.
    static bool SameSex(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502870 XB1.2.1 0x82255450 PC1.2 0x005029C0 PC1.1 0x004FB510 PC1.0 0x004FBA00 XB1.0 ?.
    static bool GetDead(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502890 XB1.2.1 0x82255468 PC1.2 0x005029E0 PC1.1 0x004FB530 PC1.0 0x004FBA20 XB1.0 ?.
    static bool GetItemCount(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502960 XB1.2.1 0x82255780 PC1.2 0x00502AB0 PC1.1 0x004FB730 PC1.0 0x004FBC20 XB1.0 ?.
    static bool GetEquippedFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005029C0 XB1.2.1 0x82255800 PC1.2 0x00502B10 PC1.1 0x004FB790 PC1.0 0x004FBC80 XB1.0 ?.
    static bool GetGold(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005029E0 XB1.2.1 0x82255818 PC1.2 0x00502B30 PC1.1 0x004FB7B0 PC1.0 0x004FBCA0 XB1.0 ?.
    static bool GetSleeping(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502A00 XB1.2.1 0x82255830 PC1.2 0x00502B50 PC1.1 0x004FB7D0 PC1.0 0x004FBCC0 XB1.0 ?.
    static bool GetSitting(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502A20 XB1.2.1 0x82255848 PC1.2 0x00502B70 PC1.1 0x004FB7F0 PC1.0 0x004FBCE0 XB1.0 ?.
    static bool GetFurnitureMarkerID(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502A40 XB1.2.1 0x82255860 PC1.2 0x00502B90 PC1.1 0x004FB810 PC1.0 0x004FBD00 XB1.0 ?.
    static bool IsCurrentFurnitureRef(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502AA0 XB1.2.1 0x822558E0 PC1.2 0x00502BF0 PC1.1 0x004FB870 PC1.0 0x004FBD60 XB1.0 ?.
    static bool IsCurrentFurnitureObj(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502B80 XB1.2.1 0x82255A00 PC1.2 0x00502CD0 PC1.1 0x004FB950 PC1.0 0x004FBE40 XB1.0 ?.
    static bool GetQuestRunning(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502BE0 XB1.2.1 0x82255A80 PC1.2 0x00502D30 PC1.1 0x004FB9B0 PC1.0 0x004FBEA0 XB1.0 ?.
    static bool GetStage(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502E90 XB1.2.1 0x82255EA0 PC1.2 0x00502FE0 PC1.1 0x004FBC60 PC1.0 0x004FC150 XB1.0 ?.
    static bool GetAlarmed(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502EB0 XB1.2.1 0x82255EB8 PC1.2 0x00503000 PC1.1 0x004FBC80 PC1.0 0x004FC170 XB1.0 ?.
    static bool GetIsPleasant(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502ED0 XB1.2.1 0x82255ED0 PC1.2 0x00503020 PC1.1 0x004FBCA0 PC1.0 0x004FC190 XB1.0 ?.
    static bool GetIsCloudy(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502EF0 XB1.2.1 0x82255EE8 PC1.2 0x00503040 PC1.1 0x004FBCC0 PC1.0 0x004FC1B0 XB1.0 ?.
    static bool GetIsRaining(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502F10 XB1.2.1 0x82255F00 PC1.2 0x00503060 PC1.1 0x004FBCE0 PC1.0 0x004FC1D0 XB1.0 ?.
    static bool GetIsSnowing(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502F30 XB1.2.1 0x82255F18 PC1.2 0x00503080 PC1.1 0x004FBD00 PC1.0 0x004FC1F0 XB1.0 ?.
    static bool GetWindSpeedFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502F50 XB1.2.1 0x82255F30 PC1.2 0x005030A0 PC1.1 0x004FBD20 PC1.0 0x004FC210 XB1.0 ?.
    static bool GetWeatherPercentFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502F70 XB1.2.1 0x82255F90 PC1.2 0x005030C0 PC1.1 0x004FBD40 PC1.0 0x004FC230 XB1.0 ?.
    static bool GetIsCurrentWeatherFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502FD0 XB1.2.1 0x82256010 PC1.2 0x00503120 PC1.1 0x004FBDA0 PC1.0 0x004FC290 XB1.0 ?.
    static bool GetAttacked(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00502FF0 XB1.2.1 0x82256028 PC1.2 0x00503140 PC1.1 0x004FBDC0 PC1.0 0x004FC2B0 XB1.0 ?.
    static bool GetIsCreature(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503070 XB1.2.1 0x822560C0 PC1.2 0x005031C0 PC1.1 0x004FBE40 PC1.0 0x004FC330 XB1.0 ?.
    static bool GetInCell(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503140 XB1.2.1 0x822561D0 PC1.2 0x00503290 PC1.1 0x004FBF10 PC1.0 0x004FC400 XB1.0 ?.
    static bool GetInWorldspace(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503210 XB1.2.1 0x82256328 PC1.2 0x00503360 PC1.1 0x004FBFE0 PC1.0 0x004FC4D0 XB1.0 ?.
    static bool GetInSameCell(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503270 XB1.2.1 0x822563A8 PC1.2 0x005033C0 PC1.1 0x004FC040 PC1.0 0x004FC530 XB1.0 ?.
    static bool GetIsClass(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503330 XB1.2.1 0x822564B0 PC1.2 0x00503480 PC1.1 0x004FC110 PC1.0 0x004FC600 XB1.0 ?.
    static bool GetIsRace(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005033F0 XB1.2.1 0x822565A8 PC1.2 0x00503540 PC1.1 0x004FC1D0 PC1.0 0x004FC6C0 XB1.0 ?.
    static bool GetIsPlayableRace(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503410 XB1.2.1 0x822565C0 PC1.2 0x00503560 PC1.1 0x004FC1F0 PC1.0 0x004FC6E0 XB1.0 ?.
    static bool GetInFaction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005035F0 XB1.2.1 0x82256878 PC1.2 0x00503740 PC1.1 0x004FC3D0 PC1.0 0x004FC8C0 XB1.0 ?.
    static bool GetIsID(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503650 XB1.2.1 0x822568F8 PC1.2 0x005037A0 PC1.1 0x004FC430 PC1.0 0x004FC920 XB1.0 ?.
    static bool GetIsUsedItem(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00503710 XB1.2.1 0x822569F0 PC1.2 0x00503860 PC1.1 0x004FC4F0 PC1.0 0x004FC9E0 XB1.0 ?.
    static bool GetUsedItemLevelFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00503730 XB1.2.1 0x82256A50 PC1.2 0x00503880 PC1.1 0x004FC510 PC1.0 0x004FCA00 XB1.0 ?.
    static bool GetUsedItemActivateFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503750 XB1.2.1 0x82256A68 PC1.2 0x005038A0 PC1.1 0x004FC530 PC1.0 0x004FCA20 XB1.0 ?.
    static bool GetIsRef(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005037B0 XB1.2.1 0x82256AE8 PC1.2 0x00503900 PC1.1 0x004FC590 PC1.0 0x004FCA80 XB1.0 ?.
    static bool GetFactionRank(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503930 XB1.2.1 0x82257070 PC1.2 0x00503A80 PC1.1 0x004FC710 PC1.0 0x004FCC00 XB1.0 ?.
    static bool GetGlobalValue(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005039F0 XB1.2.1 0x82257170 PC1.2 0x00503B40 PC1.1 0x004FC7D0 PC1.0 0x004FCCC0 XB1.0 ?.
    static bool GetRandomPercent(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00503A10 XB1.2.1 0x82257188 PC1.2 0x00503B60 PC1.1 0x004FC7F0 PC1.0 0x004FCCE0 XB1.0 ?.
    static bool GetLevel(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00503A30 XB1.2.1 0x822571A0 PC1.2 0x00503B80 PC1.1 0x004FC810 PC1.0 0x004FCD00 XB1.0 ?.
    static bool GetArmorRating(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503B00 XB1.2.1 0x822572A0 PC1.2 0x00503C50 PC1.1 0x004FC8E0 PC1.0 0x004FCDD0 XB1.0 ?.
    static bool GetDeadCount(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504800 XB1.2.1 0x822596B8 PC1.2 0x00504950 PC1.1 0x004FDC10 PC1.0 0x004FE100 XB1.0 ?.
    static bool GetPlayerControlsDisabledFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005051D0 XB1.2.1 0x8225B690 PC1.2 0x00505320 PC1.1 0x004FE800 PC1.0 0x004FECF0 XB1.0 ?.
    static bool GetDayOfWeekFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005051F0 XB1.2.1 0x8225B6A8 PC1.2 0x00505340 PC1.1 0x004FE820 PC1.0 0x004FED10 XB1.0 ?.
    static bool IsPCInJailFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505210 XB1.2.1 0x8225B6C0 PC1.2 0x00505360 PC1.1 0x004FE840 PC1.0 0x004FED30 XB1.0 ?.
    static bool IsPCSleepingFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505230 XB1.2.1 0x8225B788 PC1.2 0x00505380 PC1.1 0x004FE8E0 PC1.0 0x004FEDD0 XB1.0 ?.
    static bool IsPCAMurdererFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505350 XB1.2.1 0x8225BB60 PC1.2 0x005054A0 PC1.1 0x004FEA90 PC1.0 0x004FEF80 XB1.0 ?.
    static bool GetDetectionLevelFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505460 XB1.2.1 0x8225C090 PC1.2 0x005055B0 PC1.1 0x004FEEB0 PC1.0 0x004FF3A0 XB1.0 ?.
    static bool GetAmountStolenSoldFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505480 XB1.2.1 0x8225C868 PC1.2 0x005055D0 PC1.1 0x004FEF30 PC1.0 0x004FF420 XB1.0 ?.
    static bool GetPCExpelledFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505660 XB1.2.1 0x8225D030 PC1.2 0x005057B0 PC1.1 0x004FF560 PC1.0 0x004FFA50 XB1.0 ?.
    static bool GetDestroyedFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505710 XB1.2.1 0x8225D820 PC1.2 0x00505860 PC1.1 0x004FFAD0 PC1.0 0x004FFFC0 XB1.0 ?.
    static bool HasMagicEffectFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505770 XB1.2.1 0x8225D8A0 PC1.2 0x005058C0 PC1.1 0x004FFB30 PC1.0 0x00500020 XB1.0 ?.
    static bool IsSpellTargetFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: EXE. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005058D0 XB1.2.1 0x8225DD80 PC1.2 0x00505A20 PC1.1 0x004FFE80 PC1.0 0x00500370 XB1.0 ?.
    static bool GetIsPlayerBirthsignFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505930 XB1.2.1 0x8225DE00 PC1.2 0x00505A80 PC1.1 0x004FFEE0 PC1.0 0x005003D0 XB1.0 ?.
    static bool GetPersuasionNumberFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505950 XB1.2.1 0x8225DE60 PC1.2 0x00505AA0 PC1.1 0x004FFF00 PC1.0 0x005003F0 XB1.0 ?.
    static bool GetTotalPersuasionNumberFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00505970 XB1.2.1 0x8225DFD0 PC1.2 0x00505AC0 PC1.1 0x004FFFD0 PC1.0 0x005004C0 XB1.0 ?.
    static bool HasVampireFedFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505990 XB1.2.1 0x8225DFE8 PC1.2 0x00505AE0 PC1.1 0x004FFFF0 PC1.0 0x005004E0 XB1.0 ?.
    static bool GetIsClassDefaultFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005059F0 XB1.2.1 0x8225E068 PC1.2 0x00505B40 PC1.1 0x00500050 PC1.0 0x00500540 XB1.0 ?.
    static bool GetIsMyClassDefaultFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505A10 XB1.2.1 0x8225E080 PC1.2 0x00505B60 PC1.1 0x00500070 PC1.0 0x00500560 XB1.0 ?.
    static bool GetGhostFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505B50 XB1.2.1 0x8225E8B0 PC1.2 0x00505CA0 PC1.1 0x00500260 PC1.0 0x00500750 XB1.0 ?.
    static bool GetUnconsciousFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505C00 XB1.2.1 0x8225E9B8 PC1.2 0x00505D50 PC1.1 0x00500310 PC1.0 0x00500800 XB1.0 ?.
    static bool GetRestrainedFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505C20 XB1.2.1 0x8225EE10 PC1.2 0x00505D70 PC1.1 0x00500630 PC1.0 0x00500B20 XB1.0 ?.
    static bool GetFameFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505C40 XB1.2.1 0x8225EFC8 PC1.2 0x00505D90 PC1.1 0x00500760 PC1.0 0x00500C50 XB1.0 ?.
    static bool GetInfamyFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505C60 XB1.2.1 0x8225EFE0 PC1.2 0x00505DB0 PC1.1 0x00500780 PC1.0 0x00500C70 XB1.0 ?.
    static bool GetOffersServiceNowFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505D10 XB1.2.1 0x8225F1E8 PC1.2 0x00505E60 PC1.1 0x005008F0 PC1.0 0x00500DE0 XB1.0 ?.
    static bool GetBarterGoldFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505D30 XB1.2.1 0x8225F720 PC1.2 0x00505E80 PC1.1 0x00500C30 PC1.0 0x00501120 XB1.0 ?.
    static bool IsXBoxFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00505D50 XB1.2.1 0x8225F770 PC1.2 0x00505EA0 PC1.1 0x00500C50 PC1.0 0x00501140 XB1.0 ?.
    static bool GetInvestmentGoldFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505D70 XB1.2.1 0x8225F788 PC1.2 0x00505EC0 PC1.1 0x00500C70 PC1.0 0x00501160 XB1.0 ?.
    static bool IsActorUsingATorchFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505D90 XB1.2.1 0x8225F7A0 PC1.2 0x00505EE0 PC1.1 0x00500C90 PC1.0 0x00501180 XB1.0 ?.
    static bool IsTimePassingFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505EE0 XB1.2.1 0x822601D0 PC1.2 0x00506030 PC1.1 0x005013A0 PC1.0 0x00501890 XB1.0 ?.
    static bool IsHorseStolenFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505F00 XB1.2.1 0x82260208 PC1.2 0x00506050 PC1.1 0x005013C0 PC1.0 0x005018B0 XB1.0 ?.
    static bool GetPlayerHasLastRiddenHorseFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505F20 XB1.2.1 0x822603C0 PC1.2 0x00506070 PC1.1 0x005013E0 PC1.0 0x005018D0 XB1.0 ?.
    static bool IsSneakingFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505F40 XB1.2.1 0x822603F8 PC1.2 0x00506090 PC1.1 0x00501400 PC1.0 0x005018F0 XB1.0 ?.
    static bool IsRunningFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505F60 XB1.2.1 0x82260430 PC1.2 0x005060B0 PC1.1 0x00501420 PC1.0 0x00501910 XB1.0 ?.
    static bool GetFriendHitFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00505FC0 XB1.2.1 0x822604B8 PC1.2 0x00506110 PC1.1 0x00501480 PC1.0 0x00501970 XB1.0 ?.
    static bool IsInCombatFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005062F0 XB1.2.1 0x822610F0 PC1.2 0x00506440 PC1.1 0x005018F0 PC1.0 0x00501DE0 XB1.0 ?.
    static bool IsInInteriorFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00506370 XB1.2.1 0x82261258 PC1.2 0x005064C0 PC1.1 0x005019E0 PC1.0 0x00501ED0 XB1.0 ?.
    static bool IsActorEvilFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00506390 XB1.2.1 0x82261270 PC1.2 0x005064E0 PC1.1 0x00501A00 PC1.0 0x00501EF0 XB1.0 ?.
    static bool IsActorVictimFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005063B0 XB1.2.1 0x82261288 PC1.2 0x00506500 PC1.1 0x00501A20 PC1.0 0x00501F10 XB1.0 ?.
    static bool GetIdleDoneOnceFunction(SCRIPT_FUNCTION_ARGS);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00506DC0 XB1.2.1 0x822635C0 PC1.2 0x00506F10 PC1.1 - PC1.0 - XB1.0 -.
    static bool GetPlayerInSEFunction(SCRIPT_FUNCTION_ARGS);
#endif
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501670 XB1.2.1 0x8224D6F0 PC1.2 0x005017C0 PC1.1 0x004F8780 PC1.0 0x004F8C70 XB1.0 ?.
    static bool GetActorValueFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501A00 XB1.2.1 0x8224DD90 PC1.2 0x00501B50 PC1.1 0x004F8AF0 PC1.0 0x004F8FE0 XB1.0 ?.
    static bool GetBaseActorValueFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501A80 XB1.2.1 0x8224F008 PC1.2 0x00501BD0 PC1.1 0x004F8FD0 PC1.0 0x004F94C0 XB1.0 ?.
    static bool GetPosFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501AE0 XB1.2.1 0x8224F8D8 PC1.2 0x00501C30 PC1.1 0x004F9520 PC1.0 0x004F9A10 XB1.0 ?.
    static bool GetStartingPosFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501B40 XB1.2.1 0x8224F958 PC1.2 0x00501C90 PC1.1 0x004F9580 PC1.0 0x004F9A70 XB1.0 ?.
    static bool GetAngleFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501BA0 XB1.2.1 0x8224F9D8 PC1.2 0x00501CF0 PC1.1 0x004F95E0 PC1.0 0x004F9AD0 XB1.0 ?.
    static bool GetStartingAngleFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005019E0 XB1.2.1 0x8224DD78 PC1.2 0x00501B30 PC1.1 0x004F8AD0 PC1.0 0x004F8FC0 XB1.0 ?.
    static bool GetFatiguePercentageFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00501C00 XB1.2.1 0x8224FDB0 PC1.2 0x00501D50 PC1.1 0x004F98B0 PC1.0 0x004F9DA0 XB1.0 ?.
    static bool GetCurrentTimeFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00501E20 XB1.2.1 0x82250AB0 PC1.2 0x00501F70 PC1.1 0x004F9AB0 PC1.0 0x004F9FA0 XB1.0 ?.
    static bool GetScaleFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00501A60 XB1.2.1 ? PC1.2 0x00501BB0 PC1.1 0x004F8B50 PC1.0 0x004F9040 XB1.0 ?.
    static bool ToggleGrassUpdateFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005012F0 XB1.2.1 0x8224C8D8 PC1.2 0x00501440 PC1.1 0x004F8170 PC1.0 0x004F8660 XB1.0 ?.
    static bool SetAllReachable(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005013E0 XB1.2.1 0x8224CA58 PC1.2 0x00501530 PC1.1 0x004F8260 PC1.0 0x004F8750 XB1.0 ?.
    static bool ToggleFlyCam(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005013F0 XB1.2.1 0x8224CBF0 PC1.2 0x00501540 PC1.1 0x004F82F0 PC1.0 0x004F87E0 XB1.0 ?.
    static bool ToggleHighProcess(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00501650 XB1.2.1 0x8224D228 PC1.2 0x005017A0 PC1.1 0x004F8560 PC1.0 0x004F8A50 XB1.0 ?.
    static bool TogglePathgridFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00501660 XB1.2.1 ? PC1.2 0x005017B0 PC1.1 0x004F8570 PC1.0 0x004F8A60 XB1.0 ?.
    static bool TogglePathlinesFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00501440 XB1.2.1 0x8224CC80 PC1.2 0x00501590 PC1.1 0x004F8340 PC1.0 0x004F8830 XB1.0 ?.
    static bool ToggleLowProcess(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00501480 XB1.2.1 0x8224CCF8 PC1.2 0x005015D0 PC1.1 0x004F8380 PC1.0 0x004F8870 XB1.0 ?.
    static bool ToggleMiddleLowProcess(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005014C0 XB1.2.1 0x8224CD70 PC1.2 0x00501610 PC1.1 0x004F83C0 PC1.0 0x004F88B0 XB1.0 ?.
    static bool ToggleMiddleHighProcess(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00501500 XB1.2.1 0x8224CDE8 PC1.2 0x00501650 PC1.1 0x004F8400 PC1.0 0x004F88F0 XB1.0 ?.
    static bool ToggleAISchedules(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00500D10 XB1.2.1 0x82249A70 PC1.2 0x00500E60 PC1.1 0x004F72B0 PC1.0 0x004F77A0 XB1.0 ?.
    static bool ToggleGodModeFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00500D50 XB1.2.1 0x82249AD0 PC1.2 0x00500EA0 PC1.1 0x004F72F0 PC1.0 0x004F77E0 XB1.0 ?.
    static bool ToggleScriptsFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00500E00 XB1.2.1 0x8224B250 PC1.2 0x00500F50 PC1.1 0x004F7620 PC1.0 0x004F7B10 XB1.0 ?.
    static bool ToggleFullHelp(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00500E30 XB1.2.1 0x8224B360 PC1.2 0x00500F80 PC1.1 0x004F7680 PC1.0 0x004F7B70 XB1.0 ?.
    static bool ToggleCollisionGeometryFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00500E40 XB1.2.1 0x8224B390 PC1.2 0x00500F90 PC1.1 0x004F7690 PC1.0 0x004F7B80 XB1.0 ?.
    static bool ToggleMaterialGeometryFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00500F10 XB1.2.1 0x8224B5D8 PC1.2 0x00501060 PC1.1 0x004F7800 PC1.0 0x004F7CF0 XB1.0 ?.
    static bool ToggleMenusFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00500F60 XB1.2.1 0x8224B650 PC1.2 0x005010B0 PC1.1 0x004F7850 PC1.0 0x004F7D40 XB1.0 ?.
    static bool ToggleSafeZoneFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00501000 XB1.2.1 0x8224BFD8 PC1.2 0x00501150 PC1.1 0x004F7E30 PC1.0 0x004F8320 XB1.0 ?.
    static bool ToggleDebugTextFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005010E0 XB1.2.1 0x8224C4E8 PC1.2 0x00501230 PC1.1 0x004F7F10 PC1.0 0x004F8400 XB1.0 ?.
    static bool ToggleAiDetection(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005006E0 XB1.2.1 0x82248EE8 PC1.2 0x00500830 PC1.1 0x004F6B80 PC1.0 0x004F7070 XB1.0 ?.
    static bool IsActionRefFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00500770 XB1.2.1 0x82249120 PC1.2 0x005008C0 PC1.1 0x004F6D10 PC1.0 0x004F7200 XB1.0 ?.
    static bool ToggleCombatStatsFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00500780 XB1.2.1 0x82249268 PC1.2 0x005008D0 PC1.1 0x004F6D20 PC1.0 0x004F7210 XB1.0 ?.
    static bool ShowWhoDetectsPlayer(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005007A0 XB1.2.1 0x82249298 PC1.2 0x005008F0 PC1.1 0x004F6D40 PC1.0 0x004F7230 XB1.0 ?.
    static bool PrintAILists(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005007C0 XB1.2.1 ? PC1.2 0x00500910 PC1.1 0x004F6D60 PC1.0 0x004F7250 XB1.0 ?.
    static bool PrintNPCDialog(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005007D0 XB1.2.1 0x822492C8 PC1.2 0x00500920 PC1.1 0x004F6D70 PC1.0 0x004F7260 XB1.0 ?.
    static bool ToggleDialogSubtitle(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00500820 XB1.2.1 0x82249350 PC1.2 0x00500970 PC1.1 0x004F6DC0 PC1.0 0x004F72B0 XB1.0 ?.
    static bool ShowRenderPasses(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00500830 XB1.2.1 0x82249368 PC1.2 0x00500980 PC1.1 0x004F6DD0 PC1.0 0x004F72C0 XB1.0 ?.
    static bool FreezeRendererAccumulation(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00500860 XB1.2.1 0x822493C8 PC1.2 0x005009B0 PC1.1 0x004F6E00 PC1.0 0x004F72F0 XB1.0 ?.
    static bool ToggleOcclusion(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8E70 XB1.2.1 0x8223EC90 PC1.2 0x004F8F00 PC1.1 0x004EEAF0 PC1.0 0x004EEFB0 XB1.0 ?.
    static bool GetFriendHitConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8C20 XB1.2.1 0x8223EA00 PC1.2 0x004F8CB0 PC1.1 0x004EE880 PC1.0 0x004EED40 XB1.0 ?.
    static bool IsHorseStolenConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8DB0 XB1.2.1 0x8223EBB8 PC1.2 0x004F8E40 PC1.1 0x004EEA20 PC1.0 0x004EEEE0 XB1.0 ?.
    static bool IsRunningConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8F30 XB1.2.1 0x8223ED60 PC1.2 0x004F8FC0 PC1.1 0x004EEBB0 PC1.0 0x004EF070 XB1.0 ?.
    static bool IsInCombatConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9010 XB1.2.1 0x8223EE68 PC1.2 0x004F90A0 PC1.1 0x004EEC90 PC1.0 0x004EF150 XB1.0 ?.
    static bool IsInInteriorConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8890 XB1.2.1 0x822378C0 PC1.2 0x004F8920 PC1.1 0x004EDF90 PC1.0 0x004EE450 XB1.0 ?.
    static bool GetAngleConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8910 XB1.2.1 ? PC1.2 0x004F89A0 PC1.1 0x004EF060 PC1.0 0x004EF520 XB1.0 ?.
    static bool SameFactionAsPCConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8930 XB1.2.1 ? PC1.2 0x004F89C0 PC1.1 0x004EE010 PC1.0 0x004EE4D0 XB1.0 ?.
    static bool SameRaceAsPCConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8950 XB1.2.1 ? PC1.2 0x004F89E0 PC1.1 0x004EE030 PC1.0 0x004EE4F0 XB1.0 ?.
    static bool SameSexAsPCConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8970 XB1.2.1 0x8223BBF0 PC1.2 0x004F8A00 PC1.1 0x004EE5A0 PC1.0 0x004EEA60 XB1.0 ?.
    static bool IsFacingUpConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F89E0 XB1.2.1 0x8223BCC0 PC1.2 0x004F8A70 PC1.1 0x004EE620 PC1.0 0x004EEAE0 XB1.0 ?.
    static bool IsLeftUpConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8A50 XB1.2.1 0x8223D128 PC1.2 0x004F8AE0 PC1.1 0x004EE6A0 PC1.0 0x004EEB60 XB1.0 ?.
    static bool CanHaveFlamesConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x004F8420 XB1.2.1 0x8223E528 PC1.2 0x004F84B0 PC1.1 0x004ED730 PC1.0 0x004EDBF0 XB1.0 ?.
    static bool GetInvestmentGoldConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8480 XB1.2.1 0x8223E5F0 PC1.2 0x004F8510 PC1.1 0x004ED790 PC1.0 0x004EDC50 XB1.0 ?.
    static bool IsActorUsingATorchConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F85E0 XB1.2.1 0x8223F158 PC1.2 0x004F8670 PC1.1 0x004EDAB0 PC1.0 0x004EDF70 XB1.0 ?.
    static bool GetIdleDoneOnceConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8630 XB1.2.1 0x8223F398 PC1.2 0x004F86C0 PC1.1 0x004EDBE0 PC1.0 0x004EE0A0 XB1.0 ?.
    static bool GetPlayerHasLastRiddenHorseConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8720 XB1.2.1 ? PC1.2 0x004F87B0 PC1.1 0x004EDD60 PC1.0 0x004EE220 XB1.0 ?.
    static bool GetIgnoreFriendlyHitsConditionFunction(CONDITION_FUNCTION_ARGS);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F87F0 XB1.2.1 0x8223F8A0 PC1.2 0x004F8880 PC1.1 - PC1.0 - XB1.0 -.
    static bool GetPlayerInSEWorldConditionFunction(CONDITION_FUNCTION_ARGS);
#endif
    // Name src: EXE. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7800 XB1.2.1 0x8223BFE8 PC1.2 0x004F7890 PC1.1 0x004EC0A0 PC1.0 0x004EC560 XB1.0 ?.
    static bool GetWeaponSkillTypeConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7B90 XB1.2.1 0x8223C728 PC1.2 0x004F7C20 PC1.1 0x004EC560 PC1.0 0x004ECA20 XB1.0 ?.
    static bool IsGuardConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F82C0 XB1.2.1 0x8223DB28 PC1.2 0x004F8350 PC1.1 0x004ED1C0 PC1.0 0x004ED680 XB1.0 ?.
    static bool GetDestroyedConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8300 XB1.2.1 0x8223DBA0 PC1.2 0x004F8390 PC1.1 0x004ED210 PC1.0 0x004ED6D0 XB1.0 ?.
    static bool HasMagicEffectConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: EXE. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8370 XB1.2.1 0x8223DE08 PC1.2 0x004F8400 PC1.1 0x004ED330 PC1.0 0x004ED7F0 XB1.0 ?.
    static bool GetIsPlayerBirthsignConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7650 XB1.2.1 0x8223BA68 PC1.2 0x004F76E0 PC1.1 0x004EBE70 PC1.0 0x004EC330 XB1.0 ?.
    static bool IsShieldOutConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F76B0 XB1.2.1 0x8223BD90 PC1.2 0x004F7740 PC1.1 0x004EBF40 PC1.0 0x004EC400 XB1.0 ?.
    static bool GetKnockedStateConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7750 XB1.2.1 0x8223BEB0 PC1.2 0x004F77E0 PC1.1 0x004EBFF0 PC1.0 0x004EC4B0 XB1.0 ?.
    static bool GetWeaponAnimTypeConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7F50 XB1.2.1 0x8223CE50 PC1.2 0x004F7FE0 PC1.1 0x004ECA10 PC1.0 0x004ECED0 XB1.0 ?.
    static bool GetWindSpeedConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8050 XB1.2.1 0x8223D588 PC1.2 0x004F80E0 PC1.1 0x004ECDB0 PC1.0 0x004ED270 XB1.0 ?.
    static bool IsPCSleepingConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F80A0 XB1.2.1 0x8223D810 PC1.2 0x004F8130 PC1.1 0x004ECF50 PC1.0 0x004ED410 XB1.0 ?.
    static bool GetAmountStolenSoldConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F80E0 XB1.2.1 0x8223D880 PC1.2 0x004F8170 PC1.1 0x004ECF90 PC1.0 0x004ED450 XB1.0 ?.
    static bool GetPCExpelledConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7280 XB1.2.1 0x8223AEE8 PC1.2 0x004F7310 PC1.1 0x004EE4F0 PC1.0 0x004EE9B0 XB1.0 ?.
    static bool GetFactionRankConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7330 XB1.2.1 0x8223B008 PC1.2 0x004F73C0 PC1.1 0x004EB830 PC1.0 0x004EBCF0 XB1.0 ?.
    static bool GetGlobalValueConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7370 XB1.2.1 0x8223B1C8 PC1.2 0x004F7400 PC1.1 0x004EB940 PC1.0 0x004EBE00 XB1.0 ?.
    static bool GetUnconsciousConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F73F0 XB1.2.1 0x8223B298 PC1.2 0x004F7480 PC1.1 0x004EB9D0 PC1.0 0x004EBE90 XB1.0 ?.
    static bool GetRestrainedConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7470 XB1.2.1 0x8223B6D8 PC1.2 0x004F7500 PC1.1 0x004EBC30 PC1.0 0x004EC0F0 XB1.0 ?.
    static bool GetPlayerControlsDisabledConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F75F0 XB1.2.1 0x8223B9A0 PC1.2 0x004F7680 PC1.1 0x004EBE00 PC1.0 0x004EC2C0 XB1.0 ?.
    static bool IsTorchOutConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6E50 XB1.2.1 0x8223A5E0 PC1.2 0x004F6EE0 PC1.1 0x004EB350 PC1.0 0x004EB810 XB1.0 ?.
    static bool GetInWorldspaceConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7030 XB1.2.1 0x8223A930 PC1.2 0x004F70C0 PC1.1 0x004EB560 PC1.0 0x004EBA20 XB1.0 ?.
    static bool GetIsPlayableRaceConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7190 XB1.2.1 0x8223AB80 PC1.2 0x004F7220 PC1.1 0x004EB5F0 PC1.0 0x004EBAB0 XB1.0 ?.
    static bool GetPCIsClassConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F71A0 XB1.2.1 0x8223AB90 PC1.2 0x004F7230 PC1.1 0x004EB600 PC1.0 0x004EBAC0 XB1.0 ?.
    static bool GetPCIsRaceConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F71B0 XB1.2.1 0x8223ABA0 PC1.2 0x004F7240 PC1.1 0x004EB610 PC1.0 0x004EBAD0 XB1.0 ?.
    static bool GetPCIsSexConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F71C0 XB1.2.1 0x8223ABB0 PC1.2 0x004F7250 PC1.1 0x004EE4E0 PC1.0 0x004EE9A0 XB1.0 ?.
    static bool GetPCInFactionConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F71D0 XB1.2.1 0x8223ACF8 PC1.2 0x004F7260 PC1.1 0x004EB6E0 PC1.0 0x004EBBA0 XB1.0 ?.
    static bool GetIsUsedItemTypeConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7220 XB1.2.1 0x8223AE50 PC1.2 0x004F72B0 PC1.1 0x004EB7C0 PC1.0 0x004EBC80 XB1.0 ?.
    static bool GetIsRefConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F68F0 XB1.2.1 0x82239B30 PC1.2 0x004F6980 PC1.1 0x004EAEF0 PC1.0 0x004EB3B0 XB1.0 ?.
    static bool GetIsPleasantConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6960 XB1.2.1 0x82239BF0 PC1.2 0x004F69F0 PC1.1 0x004EAF70 PC1.0 0x004EB430 XB1.0 ?.
    static bool GetIsCloudyConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F69D0 XB1.2.1 0x82239CB0 PC1.2 0x004F6A60 PC1.1 0x004EAFF0 PC1.0 0x004EB4B0 XB1.0 ?.
    static bool GetIsRainingConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6A20 XB1.2.1 0x82239DD0 PC1.2 0x004F6AB0 PC1.1 0x004EB040 PC1.0 0x004EB500 XB1.0 ?.
    static bool GetIsSnowingConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6A70 XB1.2.1 0x82239EF0 PC1.2 0x004F6B00 PC1.1 0x004EB090 PC1.0 0x004EB550 XB1.0 ?.
    static bool GetWeatherPercentConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6AB0 XB1.2.1 0x82239F50 PC1.2 0x004F6B40 PC1.1 0x004EB0D0 PC1.0 0x004EB590 XB1.0 ?.
    static bool GetIsCurrentWeatherConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6B00 XB1.2.1 0x8223A0A0 PC1.2 0x004F6B90 PC1.1 0x004EB190 PC1.0 0x004EB650 XB1.0 ?.
    static bool GetIsCreatureConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F67E0 XB1.2.1 0x82239898 PC1.2 0x004F6870 PC1.1 0x004EE160 PC1.0 0x004EE620 XB1.0 ?.
    static bool GetFactionRankDifferenceConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6710 XB1.2.1 0x822395B0 PC1.2 0x004F67A0 PC1.1 0x004EAD00 PC1.0 0x004EB1C0 XB1.0 ?.
    static bool GetScriptVariableConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F64E0 XB1.2.1 0x82239128 PC1.2 0x004F6570 PC1.1 0x004EAA60 PC1.0 0x004EAF20 XB1.0 ?.
    static bool GetSittingConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F65B0 XB1.2.1 0x822392A0 PC1.2 0x004F6640 PC1.1 0x004EAB40 PC1.0 0x004EB000 XB1.0 ?.
    static bool GetFurnitureMarkerIDConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6150 XB1.2.1 0x822386D0 PC1.2 0x004F61E0 PC1.1 0x004EA540 PC1.0 0x004EAA00 XB1.0 ?.
    static bool GetClothingValueConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6640 XB1.2.1 0x82239378 PC1.2 0x004F66D0 PC1.1 0x004EABC0 PC1.0 0x004EB080 XB1.0 ?.
    static bool IsCurrentFurnitureRefConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F66A0 XB1.2.1 0x82239420 PC1.2 0x004F6730 PC1.1 0x004EAC20 PC1.0 0x004EB0E0 XB1.0 ?.
    static bool IsCurrentFurnitureObjConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F67A0 XB1.2.1 0x822396D0 PC1.2 0x004F6830 PC1.1 0x004EAD90 PC1.0 0x004EB250 XB1.0 ?.
    static bool GetQuestRunningConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6010 XB1.2.1 0x82237B98 PC1.2 0x004F60A0 PC1.1 0x004EA0F0 PC1.0 0x004EA5B0 XB1.0 ?.
    static bool GetSecondsPassedConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00501C20 XB1.2.1 0x8224FDC8 PC1.2 0x00501D70 PC1.1 0x004F98D0 PC1.0 0x004F9DC0 XB1.0 ?.
    static bool GetSecondsPassedFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6060 XB1.2.1 0x82237C18 PC1.2 0x004F60F0 PC1.1 0x004EA150 PC1.0 0x004EA610 XB1.0 ?.
    static bool GetActorValueConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F60E0 XB1.2.1 0x82238398 PC1.2 0x004F6170 PC1.1 0x004EA360 PC1.0 0x004EA820 XB1.0 ?.
    static bool GetDisabledConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5DF0 XB1.2.1 0x8223F668 PC1.2 0x004F5E50 PC1.1 0x004EDE10 PC1.0 0x004EE2D0 XB1.0 ?.
    static bool IsEssentialConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5E30 XB1.2.1 0x8223F6F8 PC1.2 0x004F5E90 PC1.1 0x004EDE50 PC1.0 0x004EE310 XB1.0 ?.
    static bool IsActorConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5E60 XB1.2.1 ? PC1.2 0x004F5EC0 PC1.1 0x004EDE80 PC1.0 0x004EE340 XB1.0 ?.
    static bool IsPlayerMovingIntoNewSpaceConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5D80 XB1.2.1 0x8223F618 PC1.2 0x004F5DE0 PC1.1 0x004EDD90 PC1.0 0x004EE250 XB1.0 ?.
    static bool IsXboxConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5B30 XB1.2.1 0x8223EF70 PC1.2 0x004F5B90 PC1.1 0x004ED970 PC1.0 0x004EDE30 XB1.0 ?.
    static bool IsActorEvilConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5BB0 XB1.2.1 0x8223F050 PC1.2 0x004F5C10 PC1.1 0x004EDA00 PC1.0 0x004EDEC0 XB1.0 ?.
    static bool IsActorVictimConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5C50 XB1.2.1 0x8223F200 PC1.2 0x004F5CB0 PC1.1 0x004EDB00 PC1.0 0x004EDFC0 XB1.0 ?.
    static bool GetNoRumorsConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5C90 XB1.2.1 0x8223F290 PC1.2 0x004F5CF0 PC1.1 0x004EDB50 PC1.0 0x004EE010 XB1.0 ?.
    static bool GetWhichServiceConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5CB0 XB1.2.1 0x8223F2B8 PC1.2 0x004F5D10 PC1.1 0x004EDB70 PC1.0 0x004EE030 XB1.0 ?.
    static bool IsActorRidingHorseConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5D20 XB1.2.1 0x8223F520 PC1.2 0x004F5D80 PC1.1 0x004EDCE0 PC1.0 0x004EE1A0 XB1.0 ?.
    static bool IsPlayersLastRiddenHorseConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5D60 XB1.2.1 ? PC1.2 0x004F5DC0 PC1.1 0x004EDD30 PC1.0 0x004EE1F0 XB1.0 ?.
    static bool IsTurnInArrestConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x004F5810 XB1.2.1 0x8223DF78 PC1.2 0x004F5870 PC1.1 0x004ED3F0 PC1.0 0x004ED8B0 XB1.0 ?.
    static bool HasVampireFedConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5880 XB1.2.1 0x8223E0F8 PC1.2 0x004F58E0 PC1.1 0x004ED4C0 PC1.0 0x004ED980 XB1.0 ?.
    static bool GetIsMyClassDefaultConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5900 XB1.2.1 0x8223E1A0 PC1.2 0x004F5960 PC1.1 0x004ED550 PC1.0 0x004EDA10 XB1.0 ?.
    static bool GetGhostConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5960 XB1.2.1 0x8223E270 PC1.2 0x004F59C0 PC1.1 0x004ED5B0 PC1.0 0x004EDA70 XB1.0 ?.
    static bool GetFameConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F59B0 XB1.2.1 0x8223E2F8 PC1.2 0x004F5A10 PC1.1 0x004ED600 PC1.0 0x004EDAC0 XB1.0 ?.
    static bool GetInfamyConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5A00 XB1.2.1 0x8223E380 PC1.2 0x004F5A60 PC1.1 0x004ED650 PC1.0 0x004EDB10 XB1.0 ?.
    static bool GetOffersServiceConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5A80 XB1.2.1 0x8223E478 PC1.2 0x004F5AE0 PC1.1 0x004ED6D0 PC1.0 0x004EDB90 XB1.0 ?.
    static bool GetBarterGoldConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5AE0 XB1.2.1 0x8223E6C0 PC1.2 0x004F5B40 PC1.1 0x004ED810 PC1.0 0x004EDCD0 XB1.0 ?.
    static bool IsTimePassingConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F54A0 XB1.2.1 0x8223D1F8 PC1.2 0x004F5500 PC1.1 0x004ECB90 PC1.0 0x004ED050 XB1.0 ?.
    static bool HasFlamesConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5520 XB1.2.1 0x8223D2D8 PC1.2 0x004F5580 PC1.1 0x004ECC10 PC1.0 0x004ED0D0 XB1.0 ?.
    static bool GetOpenStateConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5570 XB1.2.1 0x8223D490 PC1.2 0x004F55D0 PC1.1 0x004ECD10 PC1.0 0x004ED1D0 XB1.0 ?.
    static bool GetDayOfWeekConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F55C0 XB1.2.1 0x8223D500 PC1.2 0x004F5620 PC1.1 0x004ECD60 PC1.0 0x004ED220 XB1.0 ?.
    static bool IsPCInJailConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5600 XB1.2.1 0x8223D608 PC1.2 0x004F5660 PC1.1 0x004ECE00 PC1.0 0x004ED2C0 XB1.0 ?.
    static bool IsPCAMurdererConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5650 XB1.2.1 0x8223D698 PC1.2 0x004F56B0 PC1.1 0x004ECE60 PC1.0 0x004ED320 XB1.0 ?.
    static bool GetDetectionLevelConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F56D0 XB1.2.1 0x8223D760 PC1.2 0x004F5730 PC1.1 0x004ECEF0 PC1.0 0x004ED3B0 XB1.0 ?.
    static bool IsSwimmingConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5730 XB1.2.1 0x8223DCD8 PC1.2 0x004F5790 PC1.1 0x004ED290 PC1.0 0x004ED750 XB1.0 ?.
    static bool IsSpellTargetConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x004F57A0 XB1.2.1 0x8223DD90 PC1.2 0x004F5800 PC1.1 0x004ED300 PC1.0 0x004ED7C0 XB1.0 ?.
    static bool GetDoorDefaultOpenConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F57D0 XB1.2.1 0x8223DEB8 PC1.2 0x004F5830 PC1.1 0x004ED390 PC1.0 0x004ED850 XB1.0 ?.
    static bool GetPersuasionNumberConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F57F0 XB1.2.1 0x8223DF18 PC1.2 0x004F5850 PC1.1 0x004ED3C0 PC1.0 0x004ED880 XB1.0 ?.
    static bool GetTotalPersuasionNumberConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4EF0 XB1.2.1 0x8223B368 PC1.2 0x004F4F50 PC1.1 0x004EBA60 PC1.0 0x004EBF20 XB1.0 ?.
    static bool GetRandomPercentConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4F50 XB1.2.1 0x8223B3F8 PC1.2 0x004F4FB0 PC1.1 0x004EBAB0 PC1.0 0x004EBF70 XB1.0 ?.
    static bool GetLevelConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4FB0 XB1.2.1 0x8223B4B0 PC1.2 0x004F5010 PC1.1 0x004EBB10 PC1.0 0x004EBFD0 XB1.0 ?.
    static bool GetArmorRatingConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5010 XB1.2.1 0x8223B558 PC1.2 0x004F5070 PC1.1 0x004EBB70 PC1.0 0x004EC030 XB1.0 ?.
    static bool GetDeadCountConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F50C0 XB1.2.1 0x8223B8D0 PC1.2 0x004F5120 PC1.1 0x004EBDA0 PC1.0 0x004EC260 XB1.0 ?.
    static bool IsWeaponOutConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x004F5120 XB1.2.1 0x8223BB30 PC1.2 0x004F5180 PC1.1 0x004EBEE0 PC1.0 0x004EC3A0 XB1.0 ?.
    static bool IsYieldingConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5180 XB1.2.1 0x8223C448 PC1.2 0x004F51E0 PC1.1 0x004EC3A0 PC1.0 0x004EC860 XB1.0 ?.
    static bool IsWaitingConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F51E0 XB1.2.1 0x8223C4F8 PC1.2 0x004F5240 PC1.1 0x004EC400 PC1.0 0x004EC8C0 XB1.0 ?.
    static bool IsIdlePlayingConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x004F5230 XB1.2.1 0x8223C680 PC1.2 0x004F5290 PC1.1 0x004EC500 PC1.0 0x004EC9C0 XB1.0 ?.
    static bool GetCrimeGoldConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x004F5290 XB1.2.1 0x8223C800 PC1.2 0x004F52F0 PC1.1 0x004EC5E0 PC1.0 0x004ECAA0 XB1.0 ?.
    static bool CanPayCrimeGoldConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5310 XB1.2.1 0x8223C8E0 PC1.2 0x004F5370 PC1.1 0x004EC660 PC1.0 0x004ECB20 XB1.0 ?.
    static bool IsTalkingConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5370 XB1.2.1 0x8223CED8 PC1.2 0x004F53D0 PC1.1 0x004ECA60 PC1.0 0x004ECF20 XB1.0 ?.
    static bool IsTrespassingConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F53D0 XB1.2.1 0x8223CF98 PC1.2 0x004F5430 PC1.1 0x004ECAC0 PC1.0 0x004ECF80 XB1.0 ?.
    static bool IsInMyOwnedCellConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5440 XB1.2.1 0x8223D058 PC1.2 0x004F54A0 PC1.1 0x004ECB30 PC1.0 0x004ECFF0 XB1.0 ?.
    static bool IsContinuingPackagePCNearConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F48F0 XB1.2.1 0x82238D90 PC1.2 0x004F4950 PC1.1 0x004EA830 PC1.0 0x004EACF0 XB1.0 ?.
    static bool GetItemCountConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4980 XB1.2.1 0x82238E78 PC1.2 0x004F49E0 PC1.1 0x004EA8C0 PC1.0 0x004EAD80 XB1.0 ?.
    static bool GetEquippedConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4A00 XB1.2.1 0x82238F40 PC1.2 0x004F4A60 PC1.1 0x004EA940 PC1.0 0x004EAE00 XB1.0 ?.
    static bool GetGoldConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4A80 XB1.2.1 0x82239010 PC1.2 0x004F4AE0 PC1.1 0x004EA9C0 PC1.0 0x004EAE80 XB1.0 ?.
    static bool GetSleepingConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4B70 XB1.2.1 0x82239748 PC1.2 0x004F4BD0 PC1.1 0x004EADE0 PC1.0 0x004EB2A0 XB1.0 ?.
    static bool GetStageConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4BC0 XB1.2.1 0x822397B8 PC1.2 0x004F4C20 PC1.1 0x004EAE30 PC1.0 0x004EB2F0 XB1.0 ?.
    static bool GetStageDoneConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4C10 XB1.2.1 0x82239A48 PC1.2 0x004F4C70 PC1.1 0x004EAE80 PC1.0 0x004EB340 XB1.0 ?.
    static bool GetAlarmedConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4C80 XB1.2.1 0x82239FF0 PC1.2 0x004F4CE0 PC1.1 0x004EB130 PC1.0 0x004EB5F0 XB1.0 ?.
    static bool GetAttackedConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4CE0 XB1.2.1 0x8223ABC0 PC1.2 0x004F4D40 PC1.1 0x004EB620 PC1.0 0x004EBAE0 XB1.0 ?.
    static bool GetIsIDConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4D50 XB1.2.1 0x8223AC80 PC1.2 0x004F4DB0 PC1.1 0x004EB690 PC1.0 0x004EBB50 XB1.0 ?.
    static bool GetIsUsedItemConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4DA0 XB1.2.1 0x8223AD80 PC1.2 0x004F4E00 PC1.1 0x004EB740 PC1.0 0x004EBC00 XB1.0 ?.
    static bool GetUsedItemLevelConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4DE0 XB1.2.1 0x8223ADE0 PC1.2 0x004F4E40 PC1.1 0x004EB780 PC1.0 0x004EBC40 XB1.0 ?.
    static bool GetUsedItemActivateConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4570 XB1.2.1 0x82237AE8 PC1.2 0x004F45D0 PC1.1 0x004EA080 PC1.0 0x004EA540 XB1.0 ?.
    static bool GetMenuModeConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4640 XB1.2.1 0x82237D78 PC1.2 0x004F46A0 PC1.1 0x004EA240 PC1.0 0x004EA700 XB1.0 ?.
    static bool GetFatiguePercentageConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4690 XB1.2.1 0x82237E08 PC1.2 0x004F46F0 PC1.1 0x004EA290 PC1.0 0x004EA750 XB1.0 ?.
    static bool GetWalkSpeedConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F46E0 XB1.2.1 0x82237E98 PC1.2 0x004F4740 PC1.1 0x004EA2E0 PC1.0 0x004EA7A0 XB1.0 ?.
    static bool GetCurrentTimeConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4720 XB1.2.1 0x82237F08 PC1.2 0x004F4780 PC1.1 0x004EA320 PC1.0 0x004EA7E0 XB1.0 ?.
    static bool GetScaleConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4760 XB1.2.1 0x82238478 PC1.2 0x004F47C0 PC1.1 0x004EA3E0 PC1.0 0x004EA8A0 XB1.0 ?.
    static bool GetLockedConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F47B0 XB1.2.1 0x82238520 PC1.2 0x004F4810 PC1.1 0x004EA440 PC1.0 0x004EA900 XB1.0 ?.
    static bool GetLockLevelConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4800 XB1.2.1 0x822385B0 PC1.2 0x004F4860 PC1.1 0x004EA4A0 PC1.0 0x004EA960 XB1.0 ?.
    static bool GetDiseaseConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4830 XB1.2.1 0x82238600 PC1.2 0x004F4890 PC1.1 0x004EA4E0 PC1.0 0x004EA9A0 XB1.0 ?.
    static bool GetVampireConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4890 XB1.2.1 0x82238CD0 PC1.2 0x004F48F0 PC1.1 0x004EA7D0 PC1.0 0x004EAC90 XB1.0 ?.
    static bool GetDeadConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F43C0 XB1.2.1 0x82237788 PC1.2 0x004F4420 PC1.1 0x004E9ED0 PC1.0 0x004EA390 XB1.0 ?.
    static bool GetDistanceConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4410 XB1.2.1 0x822377F8 PC1.2 0x004F4470 PC1.1 0x004E9F20 PC1.0 0x004EA3E0 XB1.0 ?.
    static bool GetPosConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4490 XB1.2.1 0x82237970 PC1.2 0x004F44F0 PC1.1 0x004E9FA0 PC1.0 0x004EA460 XB1.0 ?.
    static bool GetStartingPosConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F4500 XB1.2.1 0x82237A28 PC1.2 0x004F4560 PC1.1 0x004EA010 PC1.0 0x004EA4D0 XB1.0 ?.
    static bool GetStartingAngleConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5060 XB1.2.1 0x8223B610 PC1.2 0x004F50C0 PC1.1 0x004EBBD0 PC1.0 0x004EC090 XB1.0 ?.
    static bool GetAlertConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8740 XB1.2.1 0x8223F790 PC1.2 0x004F87D0 PC1.1 0x004EDEB0 PC1.0 0x004EE370 XB1.0 ?.
    static bool GetTimeDeadConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F62A0 XB1.2.1 0x82238950 PC1.2 0x004F6330 PC1.1 0x004EA590 PC1.0 0x004EAA50 XB1.0 ?.
    static bool SameRaceConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6EC0 XB1.2.1 0x8223A6A8 PC1.2 0x004F6F50 PC1.1 0x004EB3D0 PC1.0 0x004EB890 XB1.0 ?.
    static bool GetIsClassConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6CF0 XB1.2.1 0x8223A3C8 PC1.2 0x004F6D80 PC1.1 0x004EB1E0 PC1.0 0x004EB6A0 XB1.0 ?.
    static bool GetInSameCellConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6350 XB1.2.1 0x82238A58 PC1.2 0x004F63E0 PC1.1 0x004EA640 PC1.0 0x004EAB00 XB1.0 ?.
    static bool SameSexConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F70C0 XB1.2.1 0x8223AA20 PC1.2 0x004F7150 PC1.1 0x004EE400 PC1.0 0x004EE8C0 XB1.0 ?.
    static bool GetInFactionConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F6D70 XB1.2.1 0x8223A488 PC1.2 0x004F6E00 PC1.1 0x004EB270 PC1.0 0x004EB730 XB1.0 ?.
    static bool GetInCellConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8B90 XB1.2.1 0x8223E940 PC1.2 0x004F8C20 PC1.1 0x004EE7E0 PC1.0 0x004EECA0 XB1.0 ?.
    static bool GetCellOwnershipConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8CF0 XB1.2.1 0x8223EAF0 PC1.2 0x004F8D80 PC1.1 0x004EE960 PC1.0 0x004EEE20 XB1.0 ?.
    static bool IsSneakingConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8AD0 XB1.2.1 0x8223E860 PC1.2 0x004F8B60 PC1.1 0x004EE720 PC1.0 0x004EEBE0 XB1.0 ?.
    static bool GetOwnershipConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F7EF0 XB1.2.1 0x8223CD70 PC1.2 0x004F7F80 PC1.1 0x004EC9B0 PC1.0 0x004ECE70 XB1.0 ?.
    static bool GetTrespassWarningLevelConditionFunction(CONDITION_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F61A0 XB1.2.1 0x82238790 PC1.2 0x004F6230 PC1.1 0x004EE050 PC1.0 0x004EE510 XB1.0 ?.
    static bool SameFactionConditionFunction(CONDITION_FUNCTION_ARGS);

    // Command handlers (TESScriptFunctions.cpp).
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005021E0 XB1.2.1 0x82251438 PC1.2 0x00502330 PC1.1 0x004F9F50 PC1.0 0x004FA440 XB1.0 ?.
    static bool DispelAllSpellsFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501120 XB1.2.1 0x8224C560 PC1.2 0x00501270 PC1.1 0x004F7F50 PC1.0 0x004F8440 XB1.0 ?.
    static bool ToggleActorAI(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005011F0 XB1.2.1 0x8224C6E0 PC1.2 0x00501340 PC1.1 0x004F8030 PC1.0 0x004F8520 XB1.0 ?.
    static bool ToggleAI(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005023D0 XB1.2.1 0x82253F18 PC1.2 0x00502520 PC1.1 0x004FAA20 PC1.0 0x004FAF10 XB1.0 ?.
    static bool SaveGame(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505120 XB1.2.1 0x8225B5E8 PC1.2 0x00505270 PC1.1 0x004FE750 PC1.0 0x004FEC40 XB1.0 ?.
    static bool AddFaceAnimNoteFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00507AE0 XB1.2.1 0x82249F08 PC1.2 0x00507C30 PC1.1 0x004F74B0 PC1.0 0x004F79A0 XB1.0 ?.
    static bool SetActiveWeather(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00511AB0 XB1.2.1 0x822578F0 PC1.2 0x00511C00 PC1.1 0x005055F0 PC1.0 0x00505A10 XB1.0 ?.
    static bool SayToFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050FD10 XB1.2.1 ? PC1.2 0x0050FE60 PC1.1 0x005036B0 PC1.0 0x00503B20 XB1.0 ?.
    static bool ShowScenegraphFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00514950 XB1.2.1 0x82250D48 PC1.2 0x00514BB0 PC1.1 0x00509F10 PC1.0 0x0050A390 XB1.0 ?.
    static bool AddSpellFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00513C90 XB1.2.1 0x8224CE60 PC1.2 0x00513EF0 PC1.1 0x005091B0 PC1.0 0x00509630 XB1.0 ?.
    static bool SpeakSoundFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050BB70 XB1.2.1 0x8225C8F0 PC1.2 0x0050BCC0 PC1.1 0x004FEF90 PC1.0 0x004FF480 XB1.0 ?.
    static bool SetPCExpelledFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00513600 XB1.2.1 0x82248070 PC1.2 0x00513860 PC1.1 0x00508C00 PC1.0 0x00509080 XB1.0 ?.
    static bool MessageFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050E340 XB1.2.1 0x822627C8 PC1.2 0x0050E490 PC1.1 0x005029E0 PC1.0 0x00502ED0 XB1.0 ?.
    static bool SetTargetRefraction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050CD30 XB1.2.1 0x8225F308 PC1.2 0x0050CE80 PC1.1 0x005009B0 PC1.0 0x00500EA0 XB1.0 ?.
    static bool SetLevelFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005101E0 XB1.2.1 0x8224E288 PC1.2 0x00510330 PC1.1 0x00503E30 PC1.0 0x005042A0 XB1.0 ?.
    static bool SetLightingPassesFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005107A0 XB1.2.1 0x8224FDE0 PC1.2 0x005108F0 PC1.1 0x005043D0 PC1.0 0x00504840 XB1.0 ?.
    static bool PlayGroupFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00514660 XB1.2.1 0x82250468 PC1.2 0x005148C0 PC1.1 0x00509C30 PC1.0 0x0050A0B0 XB1.0 ?.
    static bool StartCombatFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00512CA0 XB1.2.1 0x822607C0 PC1.2 0x00512DF0 PC1.1 0x005062C0 PC1.0 0x005066E0 XB1.0 ?.
    static bool PlayMagicEffect(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00513810 XB1.2.1 0x822484B8 PC1.2 0x00513A70 PC1.1 0x00508DF0 PC1.0 0x00509270 XB1.0 ?.
    static bool RemoveItemFunction(SCRIPT_FUNCTION_ARGS);
    // Evaluates one compiled numeric expression argument.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FAB20 XB1.2.1 0x82242C20 PC1.2 0x004FABD0 PC1.1 0x004F0BC0 PC1.0 0x004F10A0 XB1.0 ?.
    static bool GetValue(double& adValue, const char* apCompiledData, UInt32& auiDataOffset, TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, bool abEndian);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00513280 XB1.2.1 0x82247CD0 PC1.2 0x005134E0 PC1.1 0x005088D0 PC1.0 0x00508D50 XB1.0 ?.
    static bool MessageBoxFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050D020 XB1.2.1 0x8225F7B8 PC1.2 0x0050D170 PC1.1 0x00500CB0 PC1.0 0x005011A0 XB1.0 ?.
    static bool ModPCSkillFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050A400 XB1.2.1 0x82254188 PC1.2 0x0050A550 PC1.1 0x004FACA0 PC1.0 0x004FB190 XB1.0 ?.
    static bool ExportBetaComment(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007C6A20 XB1.2.1 ? PC1.2 F0x007D5500 PC1.1 F0x008655B0 PC1.0 F0x00506FE0 XB1.0 ?.
    static bool DumpTexturePalette(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00510E60 XB1.2.1 0x82251A30 PC1.2 0x00510FB0 PC1.1 0x0050A100 PC1.0 0x0050A580 XB1.0 ?.
    static bool CalcLowPathToPointFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00514B50 XB1.2.1 0x82253450 PC1.2 0x00514DB0 PC1.1 0x00507CD0 PC1.0 0x00508150 XB1.0 ?.
    static bool PlaceAtMeFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050D8E0 XB1.2.1 0x82261810 PC1.2 0x0050DA30 PC1.1 0x00501D60 PC1.0 0x00502250 XB1.0 ?.
    static bool ModifyWaterShader(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050EF90 XB1.2.1 0x8224A370 PC1.2 0x0050F0E0 PC1.1 0x00506E60 PC1.0 0x005072E0 XB1.0 ?.
    static bool TestLocalMap(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005118D0 XB1.2.1 0x82257690 PC1.2 0x00511A20 PC1.1 0x00505420 PC1.0 0x00505840 XB1.0 ?.
    static bool SayFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00515920 XB1.2.1 0x82254EF0 PC1.2 0x00515B80 PC1.1 0x0050AD70 PC1.0 0x0050B1F0 XB1.0 ?.
    static bool SexChange(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00511570 XB1.2.1 0x82253B58 PC1.2 0x005116C0 PC1.1 0x00504F00 PC1.0 0x00505370 XB1.0 ?.
    static bool CreateFullCopyFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050B780 XB1.2.1 0x8225B9C0 PC1.2 0x0050B8D0 PC1.1 0x004FE980 PC1.0 0x004FEE70 XB1.0 ?.
    static bool SetEssentialFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00508700 XB1.2.1 0x8224DB98 PC1.2 0x00508850 PC1.1 0x00503D00 PC1.0 0x00504170 XB1.0 ?.
    static bool KillAllActorsFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005087C0 XB1.2.1 0x8224E628 PC1.2 0x00508910 PC1.1 0x004F8B90 PC1.0 0x004F9080 XB1.0 ?.
    static bool SetFogDepthFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00513BB0 XB1.2.1 ? PC1.2 0x00513E10 PC1.1 0x00509120 PC1.0 0x005095A0 XB1.0 ?.
    static bool RefreshINIFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005083C0 XB1.2.1 0x8224D340 PC1.2 0x00508510 PC1.1 0x004F8580 PC1.0 0x004F8A70 XB1.0 ?.
    static bool CenterOnCellFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00507650 XB1.2.1 0x82248FD8 PC1.2 0x005077A0 PC1.1 0x004F6C20 PC1.0 0x004F7110 XB1.0 ?.
    static bool ActivateFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00512FA0 XB1.2.1 0x82260C40 PC1.2 0x005130F0 PC1.1 0x00506590 PC1.0 0x005069B0 XB1.0 ?.
    static bool StopMagicEffect(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005129E0 XB1.2.1 0x8225B888 PC1.2 0x00512B30 PC1.1 0x005061C0 PC1.0 0x005065E0 XB1.0 ?.
    static bool SelectPlayerSpellFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00510A90 XB1.2.1 0x82250238 PC1.2 0x00510BE0 PC1.1 0x00504690 PC1.0 0x00504B00 XB1.0 ?.
    static bool IsAnimPlayingFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050D4C0 XB1.2.1 0x8225FEC0 PC1.2 0x0050D610 PC1.1 0x00501170 PC1.0 0x00501660 XB1.0 ?.
    static bool PlayBinkFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00513E90 XB1.2.1 0x8224D270 PC1.2 0x005140F0 PC1.1 0x00509390 PC1.0 0x00509810 XB1.0 ?.
    static bool PickRefByIDFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00513FC0 XB1.2.1 0x8224DE10 PC1.2 0x00514220 PC1.1 0x005094A0 PC1.0 0x00509920 XB1.0 ?.
    static bool GetGameSettingFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050B0C0 XB1.2.1 0x82257E98 PC1.2 0x0050B210 PC1.1 0x004FCE40 PC1.0 0x004FD330 XB1.0 ?.
    static bool SetHDRParamFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502500 XB1.2.1 0x82254030 PC1.2 0x00502650 PC1.1 0x004FAB50 PC1.0 0x004FB040 XB1.0 ?.
    static bool LoadGame(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00507320 XB1.2.1 0x82248398 PC1.2 0x00507470 PC1.1 0x004F6600 PC1.0 0x004F6AF0 XB1.0 ?.
    static bool AddItemFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00510480 XB1.2.1 0x8224E720 PC1.2 0x005105D0 PC1.1 0x005040C0 PC1.0 0x00504530 XB1.0 ?.
    static bool SetClipDistFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00511FA0 XB1.2.1 0x82259788 PC1.2 0x005120F0 PC1.1 0x005057F0 PC1.0 0x00505C10 XB1.0 ?.
    static bool PickIdleFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00513090 XB1.2.1 0x82260D90 PC1.2 0x005131E0 PC1.1 0x00506670 PC1.0 0x00506A90 XB1.0 ?.
    static bool PreloadMagicEffect(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050EC90 XB1.2.1 0x82249B30 PC1.2 0x0050EDE0 PC1.1 0x00503520 PC1.0 0x00503990 XB1.0 ?.
    static bool ToggleGrassFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00507800 XB1.2.1 0x822497E8 PC1.2 0x00507950 PC1.1 0x005033F0 PC1.0 0x00503860 XB1.0 ?.
    static bool ToggleMapMarkersFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005120A0 XB1.2.1 0x82259D70 PC1.2 0x005121F0 PC1.1 0x005058F0 PC1.0 0x00505D10 XB1.0 ?.
    static bool ShowQuestLogFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00512220 XB1.2.1 0x82259EF0 PC1.2 0x00512370 PC1.1 0x00505A50 PC1.0 0x00505E70 XB1.0 ?.
    static bool ShowFullQuestLogFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501D80 XB1.2.1 0x82250998 PC1.2 0x00501ED0 PC1.1 0x004F9A10 PC1.0 0x004F9F00 XB1.0 ?.
    static bool StopCombatAlarmOnActorFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501DD0 XB1.2.1 0x82250A20 PC1.2 0x00501F20 PC1.1 0x004F9A60 PC1.0 0x004F9F50 XB1.0 ?.
    static bool YieldFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050B070 XB1.2.1 0x82257D68 PC1.2 0x0050B1C0 PC1.1 0x004FCD80 PC1.0 0x004FD270 XB1.0 ?.
    static bool StopLookFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503F90 XB1.2.1 0x822589E0 PC1.2 0x005040E0 PC1.1 0x004FD390 PC1.0 0x004FD880 XB1.0 ?.
    static bool OnActivateFunction(SCRIPT_FUNCTION_ARGS);
    // Sets two tuning values from their magnitudes.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503C60 XB1.2.1 0x82257DF0 PC1.2 0x00503DB0 PC1.1 0x004FCDD0 PC1.0 0x004FD2C0 XB1.0 ?.
    static bool SetSkyParamFunction(SCRIPT_FUNCTION_ARGS);
    // Toggles one of two debug flags.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00503CE0 XB1.2.1 ? PC1.2 0x00503E30 PC1.1 0x004FD0E0 PC1.0 0x004FD5D0 XB1.0 ?.
    static bool ToggleHDRDebugFunction(SCRIPT_FUNCTION_ARGS);
    // Parses one parameter and does nothing with it.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00504010 XB1.2.1 0x82258AA8 PC1.2 0x00504160 PC1.1 0x004FD410 PC1.0 0x004FD900 XB1.0 ?.
    static bool OnYieldFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00504150 XB1.2.1 0x82258C50 PC1.2 0x005042A0 PC1.1 0x004FD550 PC1.0 0x004FDA40 XB1.0 ?.
    static bool OnDeathFunction(SCRIPT_FUNCTION_ARGS);
    // Sets arResult to 1.0 when the script's event flag auiFlag is set for apForm, else 0.0.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void CheckFlagFunction(uintptr_t aiFlag, TESObjectREFR* apRefObject, TESForm* apActionForm, ScriptLocals* apScriptLocals, double& afReturnValue);
    // Message-box callback: stores the pressed button for GetButtonPressed.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005003E0 XB1.2.1 0x82248048 PC1.2 0x00500530 PC1.1 0x004F6520 PC1.0 0x004F6A10 XB1.0 ?.
    static void HandleMessageMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 0x822623A0 PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    static bool AddAchievement(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00503C40 XB1.2.1 0x82257C70 PC1.2 0x00503D90 PC1.1 0x004FCCD0 PC1.0 0x004FD1C0 XB1.0 ?.
    static bool GetAlertFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005047E0 XB1.2.1 0x82259658 PC1.2 0x00504930 PC1.1 0x004FDBF0 PC1.0 0x004FE0E0 XB1.0 ?.
    static bool EnablePlayerControlsFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005047F0 XB1.2.1 0x82259688 PC1.2 0x00504940 PC1.1 0x004FDC00 PC1.0 0x004FE0F0 XB1.0 ?.
    static bool DisablePlayerControlsFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x1 of the script event list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503D10 XB1.2.1 0x82258698 PC1.2 0x00503E60 PC1.1 0x004FD110 PC1.0 0x004FD600 XB1.0 ?.
    static bool OnAddFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB
    // Event 0x4000 of the script event list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503D90 XB1.2.1 0x82258740 PC1.2 0x00503EE0 PC1.1 0x004FD190 PC1.0 0x004FD680 XB1.0 ?.
    static bool OnSellFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x2 of the script event list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503E10 XB1.2.1 0x822587E8 PC1.2 0x00503F60 PC1.1 0x004FD210 PC1.0 0x004FD700 XB1.0 ?.
    static bool ActorOnEquipFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x8 of the script event list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503E90 XB1.2.1 0x82258890 PC1.2 0x00503FE0 PC1.1 0x004FD290 PC1.0 0x004FD780 XB1.0 ?.
    static bool OnUnequipFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x4 of the script event list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503F10 XB1.2.1 0x82258938 PC1.2 0x00504060 PC1.1 0x004FD310 PC1.0 0x004FD800 XB1.0 ?.
    static bool OnDropFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x80 of the script event list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00504050 XB1.2.1 0x82258B00 PC1.2 0x005041A0 PC1.1 0x004FD450 PC1.0 0x004FD940 XB1.0 ?.
    static bool OnHitFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x100 of the script event list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005040D0 XB1.2.1 0x82258BA8 PC1.2 0x00504220 PC1.1 0x004FD4D0 PC1.0 0x004FD9C0 XB1.0 ?.
    static bool OnHitWithFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x8000 of the script event list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005041D0 XB1.2.1 0x82258CF8 PC1.2 0x00504320 PC1.1 0x004FD5D0 PC1.0 0x004FDAC0 XB1.0 ?.
    static bool OnStartCombatFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x20 of the script event list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00504250 XB1.2.1 0x82258DA0 PC1.2 0x005043A0 PC1.1 0x004FD650 PC1.0 0x004FDB40 XB1.0 ?.
    static bool OnMurderFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x40 of the script event list.
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x005042D0 XB1.2.1 0x82258E48 PC1.2 0x00504420 PC1.1 0x004FD6D0 PC1.0 0x004FDBC0 XB1.0 ?.
    static bool OnKnockoutFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x400 of the script event list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00504460 XB1.2.1 0x82259158 PC1.2 0x005045B0 PC1.1 0x004FD870 PC1.0 0x004FDD60 XB1.0 ?.
    static bool OnPackageEndFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x800 of the script event list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005044E0 XB1.2.1 0x82259200 PC1.2 0x00504630 PC1.1 0x004FD8F0 PC1.0 0x004FDDE0 XB1.0 ?.
    static bool OnPackageChangeFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x1000 of the script event list.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00504560 XB1.2.1 0x822592A8 PC1.2 0x005046B0 PC1.1 0x004FD970 PC1.0 0x004FDE60 XB1.0 ?.
    static bool OnLoadFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005045A0 XB1.2.1 0x82259330 PC1.2 0x005046F0 PC1.1 0x004FD9B0 PC1.0 0x004FDEA0 XB1.0 ?.
    static bool OnResetFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x2000 of the script event list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005045E0 XB1.2.1 0x822593B8 PC1.2 0x00504730 PC1.1 0x004FD9F0 PC1.0 0x004FDEE0 XB1.0 ?.
    static bool OnMagicEffectHitFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x10000000 of the script event list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00504660 XB1.2.1 0x82259460 PC1.2 0x005047B0 PC1.1 0x004FDA70 PC1.0 0x004FDF60 XB1.0 ?.
    static bool OnTriggerFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x40000000 of the script event list.
    // Name src: EXE. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00504760 XB1.2.1 0x822595B0 PC1.2 0x005048B0 PC1.1 0x004FDB70 PC1.0 0x004FE060 XB1.0 ?.
    static bool OnTriggerMobFunction(SCRIPT_FUNCTION_ARGS);
    // Event 0x200 of the script event list (OnPackageStart).
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005043E0 XB1.2.1 0x822590B0 PC1.2 0x00504530 PC1.1 0x004FD7F0 PC1.0 0x004FDCE0 XB1.0 ?.
    static bool OnPackageStartFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00504310 XB1.2.1 0x82258ED0 PC1.2 0x00504460 PC1.1 0x004FD710 PC1.0 0x004FDC00 XB1.0 ?.
    static bool OnAlarmFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501C40 XB1.2.1 0x82250158 PC1.2 0x00501D90 PC1.1 0x004F98F0 PC1.0 0x004F9DE0 XB1.0 ?.
    static bool LoopGroupFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00504D00 XB1.2.1 0x8225A478 PC1.2 0x00504E50 PC1.1 0x004FE120 PC1.0 0x004FE610 XB1.0 ?.
    static bool ModCrimeGold(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501960 XB1.2.1 0x8224DAD0 PC1.2 0x00501AB0 PC1.1 0x004F8A60 PC1.0 0x004F8F50 XB1.0 ?.
    static bool KillActorFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00501180 XB1.2.1 0x8224C618 PC1.2 0x005012D0 PC1.1 0x004F7FB0 PC1.0 0x004F84A0 XB1.0 ?.
    static bool IsActorsAIOff(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00506DE0 XB1.2.1 0x822635D8 PC1.2 0x00506F30 PC1.1 - PC1.0 - XB1.0 -.
    static bool SetActorsAIFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00500C60 XB1.2.1 0x82249700 PC1.2 0x00500DB0 PC1.1 0x004F71D0 PC1.0 0x004F76C0 XB1.0 ?.
    static bool PurgeCellBuffers(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505810 XB1.2.1 0x8225DC48 PC1.2 0x00505960 PC1.1 0x004FFDC0 PC1.0 0x005002B0 XB1.0 ?.
    static bool ShowClassMenu(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00506C80 XB1.2.1 ? PC1.2 0x00506DD0 PC1.1 0x00503050 PC1.0 0x00503540 XB1.0 ?.
    static bool ShowSubSpaces(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00514100 XB1.2.1 0x8224DF60 PC1.2 0x00514360 PC1.1 0x00509610 PC1.0 0x00509A90 XB1.0 ?.
    static bool SetGameSettingFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005022D0 XB1.2.1 0x82253158 PC1.2 0x00502420 PC1.1 0x004FA680 PC1.0 0x004FAB70 XB1.0 ?.
    static bool GameModeFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00503BC0 XB1.2.1 0x82257B98 PC1.2 0x00503D10 PC1.1 0x004FCC50 PC1.0 0x004FD140 XB1.0 ?.
    static bool SetAlertFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00506920 XB1.2.1 0x82262CC8 PC1.2 0x00506A70 PC1.1 0x00502C90 PC1.0 0x00503180 XB1.0 ?.
    static bool FlushPersistantActors(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050B700 XB1.2.1 0x8225B6D8 PC1.2 0x0050B850 PC1.1 0x004FE860 PC1.0 0x004FED50 XB1.0 ?.
    static bool WakeUpPCFunction(SCRIPT_FUNCTION_ARGS);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050EA30 XB1.2.1 0x82263508 PC1.2 0x0050EB80 PC1.1 - PC1.0 - XB1.0 -.
    static bool SetPlayerInSEFunction(SCRIPT_FUNCTION_ARGS);
#endif
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050E5A0 XB1.2.1 0x82262B00 PC1.2 0x0050E6F0 PC1.1 0x00506830 PC1.0 0x00506C50 XB1.0 ?.
    static bool StartAllQuests(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050CA10 XB1.2.1 0x8225ED60 PC1.2 0x0050CB60 PC1.1 0x005005B0 PC1.0 0x00500AA0 XB1.0 ?.
    static bool SetFameFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050CA90 XB1.2.1 0x8225EE28 PC1.2 0x0050CBE0 PC1.1 0x00500650 PC1.0 0x00500B40 XB1.0 ?.
    static bool ModInfamyFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005075A0 XB1.2.1 0x82248C60 PC1.2 0x005076F0 PC1.1 0x004F6A10 PC1.0 0x004F6F00 XB1.0 ?.
    static bool SetOwnershipFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00511720 XB1.2.1 0x82254988 PC1.2 0x00511870 PC1.1 0x005050A0 PC1.0 0x00505510 XB1.0 ?.
    static bool SetCameraFOV(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00510580 XB1.2.1 0x8224EC48 PC1.2 0x005106D0 PC1.1 0x005041A0 PC1.0 0x00504610 XB1.0 ?.
    static bool AddDecal(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050B810 XB1.2.1 0x8225BCD0 PC1.2 0x0050B960 PC1.1 0x004FEBB0 PC1.0 0x004FF0A0 XB1.0 ?.
    static bool WaitFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005123A0 XB1.2.1 0x8225AA58 PC1.2 0x005124F0 PC1.1 0x00505BB0 PC1.0 0x00505FD0 XB1.0 ?.
    static bool AddScriptPackageFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050B920 XB1.2.1 0x8225BE18 PC1.2 0x0050BA70 PC1.1 0x004FECC0 PC1.0 0x004FF1B0 XB1.0 ?.
    static bool StopWaitingFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00500450 XB1.2.1 0x82248870 PC1.2 0x005005A0 PC1.1 0x004F6740 PC1.0 0x004F6C30 XB1.0 ?.
    static bool RemoveMeFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00508E20 XB1.2.1 0x8224F310 PC1.2 0x00508F70 PC1.1 0x004F9230 PC1.0 0x004F9720 XB1.0 ?.
    static bool PositionCellFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00508C30 XB1.2.1 0x8224F088 PC1.2 0x00508D80 PC1.1 0x004F9030 PC1.0 0x004F9520 XB1.0 ?.
    static bool PositionWorldFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00512AE0 XB1.2.1 0x82260240 PC1.2 0x00512C30 PC1.1 0x00508740 PC1.0 0x00508BC0 XB1.0 ?.
    static bool SetCellFullNameFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00512BB0 XB1.2.1 0x822602F0 PC1.2 0x00512D00 PC1.1 0x005087F0 PC1.0 0x00508C70 XB1.0 ?.
    static bool SetActorFullNameFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050AFD0 XB1.2.1 0x82257C88 PC1.2 0x0050B120 PC1.1 0x004FCCF0 PC1.0 0x004FD1E0 XB1.0 ?.
    static bool LookFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050C6E0 XB1.2.1 0x8225E6B8 PC1.2 0x0050C830 PC1.1 0x00500120 PC1.0 0x00500610 XB1.0 ?.
    static bool SetClassFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050B3E0 XB1.2.1 0x82258FE0 PC1.2 0x0050B530 PC1.1 0x00505750 PC1.0 0x00505B70 XB1.0 ?.
    static bool OnAlarmVictimFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050AB80 XB1.2.1 0x82256B68 PC1.2 0x0050ACD0 PC1.1 0x005051C0 PC1.0 0x005055E0 XB1.0 ?.
    static bool SetFactionRank(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00504BB0 XB1.2.1 0x8225A2D8 PC1.2 0x00504D00 PC1.1 0x004FDFC0 PC1.0 0x004FE4B0 XB1.0 ?.
    static bool GetCrimeKnownFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00509490 XB1.2.1 0x82251498 PC1.2 0x005095E0 PC1.1 0x00504890 PC1.0 0x00504D00 XB1.0 ?.
    static bool PlaySoundFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00509520 XB1.2.1 0x82251560 PC1.2 0x00509670 PC1.1 0x004F9F80 PC1.0 0x004FA470 XB1.0 ?.
    static bool PlaySound3DFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050B4A0 XB1.2.1 0x8225A588 PC1.2 0x0050B5F0 PC1.1 0x004FE1D0 PC1.0 0x004FE6C0 XB1.0 ?.
    static bool SetCrimeGold(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050BE80 XB1.2.1 0x8225CE20 PC1.2 0x0050BFD0 PC1.1 0x004FF3E0 PC1.0 0x004FF8D0 XB1.0 ?.
    static bool SetPCFactionAttackFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050BE00 XB1.2.1 0x8225CCD8 PC1.2 0x0050BF50 PC1.1 0x004FF2F0 PC1.0 0x004FF7E0 XB1.0 ?.
    static bool SetPCFactionStealFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050BD80 XB1.2.1 0x8225CB90 PC1.2 0x0050BED0 PC1.1 0x004FF200 PC1.0 0x004FF6F0 XB1.0 ?.
    static bool SetPCFactionMurderFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x0050BF00 XB1.2.1 0x8225CF68 PC1.2 0x0050C050 PC1.1 0x004FF4D0 PC1.0 0x004FF9C0 XB1.0 ?.
    static bool SetPCFactionSubmitAuthorityFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502B20 XB1.2.1 0x82255978 PC1.2 0x00502C70 PC1.1 0x004FB8F0 PC1.0 0x004FBDE0 XB1.0 ?.
    static bool GetTalkedToPCParam(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005046E0 XB1.2.1 0x82259508 PC1.2 0x00504830 PC1.1 0x004FDAF0 PC1.0 0x004FDFE0 XB1.0 ?.
    static bool OnTriggerActorFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00505B70 XB1.2.1 0x8225E8C8 PC1.2 0x00505CC0 PC1.1 0x00500280 PC1.0 0x00500770 XB1.0 ?.
    static bool SetRestrainedFunction(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00502140 XB1.2.1 0x822512E0 PC1.2 0x00502290 PC1.1 0x004F9EB0 PC1.0 0x004FA3A0 XB1.0 ?.
    static bool DispelFunction(SCRIPT_FUNCTION_ARGS);

private:
    // GLOBAL PC1.2.1 0x00B361AC XB1.2.1 0x82AF147E PC1.2 0x00B361AC PC1.1 0x00AF3F24 PC1.0 0x00ADB894 XB1.0 ?. Name src: OR PDB
    static bool m_bSystemOutput;
    // GLOBAL PC1.2.1 0x00B361C4 XB1.2.1 ? PC1.2 0x00B361C4 PC1.1 0x00AF3F3C PC1.0 0x00ADB8AC XB1.0 ?. Name src: OR PDB
    static TESForm* pCrimeVictim;
    // GLOBAL PC1.2.1 0x00B361CC XB1.2.1 ? PC1.2 0x00B361CC PC1.1 0x00AF3F64 PC1.0 0x00ADB8D4 XB1.0 ?. Name src: OR PDB
    static BSSimpleList<TESObjectREFR*> ReferencesToDisable;
public:
    // Disables the queued references and empties the queue.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA580 XB1.2.1 ? PC1.2 0x004FA630 PC1.1 0x004F0690 PC1.0 0x004F0B20 XB1.0 ?.
    static void DisablePendingDisabledReferences();
    // Command entry of an opcode, or 0 for an unknown opcode.
    // Looks a script word up in the command tables and stores its function code.
    // Whether the parentheses from an offset on are balanced.
    // Skips blanks and commas.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FBB30 XB1.2.1 ? PC1.2 0x004FBC80 PC1.1 0x004F16A0 PC1.0 0x004F1B80 XB1.0 ?.
    static void AddPendingDisabledReference(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA560 XB1.2.1 ? PC1.2 0x004FA610 PC1.1 0x004F0670 PC1.0 0x004F0B00 XB1.0 ?.
    static bool IsPendingDisabledReference(TESObjectREFR* apRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FAAF0 XB1.2.1 ? PC1.2 0x004FABA0 PC1.1 0x004F0B90 PC1.0 0x004F1020 XB1.0 ?.
    static void ClearAllProfilerTimers();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA840 XB1.2.1 ? PC1.2 0x004FA8F0 PC1.1 0x004F08E0 PC1.0 0x004F0D70 XB1.0 ?.
    const char* GetVariableName(UInt32 auiID);
    // Oblivion gate script command: resets the gate's destination.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005160D0 XB1.2.1 0x8225C680 PC1.2 0x00516330 PC1.1 0x0050B4E0 PC1.0 0x0050B960 XB1.0 ?.
    static bool CloseOblivionGate(SCRIPT_FUNCTION_ARGS);
    // Oblivion gate script command: sends the player's entry gate back to its origin.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00515D20 XB1.2.1 0x8225C148 PC1.2 0x00515F80 PC1.1 0x0050B140 PC1.0 0x0050B5C0 XB1.0 ?.
    static bool CloseCurrentOblivionGate(SCRIPT_FUNCTION_ARGS);
    // Oblivion gate script command: resets the gate's destination without playing it.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00515EF0 XB1.2.1 0x8225C3E8 PC1.2 0x00516150 PC1.1 0x0050B310 PC1.0 0x0050B790 XB1.0 ?.
    static bool ForceCloseOblivionGate(SCRIPT_FUNCTION_ARGS);
    // Equips an item on an actor and tells the player.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005162B0 XB1.2.1 0x8225E170 PC1.2 0x00516510 PC1.1 0x0050B6B0 PC1.0 0x0050BB30 XB1.0 ?.
    static bool EquipItemFunction(SCRIPT_FUNCTION_ARGS);
    // Unequips an item from an actor and tells the player.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005164C0 XB1.2.1 0x8225E398 PC1.2 0x00516720 PC1.1 0x0050B8C0 PC1.0 0x0050BD40 XB1.0 ?.
    static bool UnEquipItemFunction(SCRIPT_FUNCTION_ARGS);
    // Prints a reference's name and form ID on the debug screen.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0050FF70 XB1.2.1 0x8224C1D8 PC1.2 0x005100C0 PC1.1 0x00503930 PC1.0 0x00503DA0 XB1.0 ?.
    static bool ShowViewerStringsFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00515AF0 XB1.2.1 0x82259B00 PC1.2 0x00515D50 PC1.1 0x0050AF20 PC1.0 0x0050B3A0 XB1.0 ?.
    static bool ShowQuestTargetsFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050B210 XB1.2.1 0x82258000 PC1.2 0x0050B360 PC1.1 0x004FCF80 PC1.0 0x004FD470 XB1.0 ?.
    static bool PrintHDRParamFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00509D70 XB1.2.1 0x82252A80 PC1.2 0x00509EC0 PC1.1 0x004FA280 PC1.0 0x004FA770 XB1.0 ?.
    static bool ShowAnimFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00510C70 XB1.2.1 0x822518B0 PC1.2 0x00510DC0 PC1.1 0x00507B00 PC1.0 0x00507F80 XB1.0 ?.
    static bool CalcPathToPointFunction(SCRIPT_FUNCTION_ARGS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050ED50 XB1.2.1 0x8224A0C0 PC1.2 0x0050EEA0 PC1.1 0x00506C50 PC1.0 0x005070D0 XB1.0 ?.
    static bool TestSeenData(SCRIPT_FUNCTION_ARGS);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9EC0 XB1.2.1 0x822426E8 PC1.2 0x004F9F50 PC1.1 0x004EFAE0 PC1.0 0x004EFFC0 XB1.0 ?.
    static void InitActionList(TESObjectREFR* ownerObject, ExtraDataList* apExtra);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050E6A0 XB1.2.1 ? PC1.2 0x0050E7F0 PC1.1 0x00506930 PC1.0 0x00506D50 XB1.0 ?.
    static bool OutputLocalMapPictures(SCRIPT_FUNCTION_ARGS);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00511C10 XB1.2.1 0x82258208 PC1.2 0x00511D60 PC1.1 0x00508340 PC1.0 0x005087C0 XB1.0 ?.
    static bool ShowPivotFunction(SCRIPT_FUNCTION_ARGS);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00512540 XB1.2.1 0x8225AF80 PC1.2 0x00512690 PC1.1 0x00505D30 PC1.0 0x00506150 XB1.0 ?.
    static void MoveToFunctionBase(TESObjectREFR* apMoveRef, TESObjectREFR* apTargetRef, float afX, float afY, float afZ);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetProfilerTimer();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FBF90 XB1.2.1 0x82242B38 PC1.2 0x004FC0E0 PC1.1 0x004F1AA0 PC1.0 0x004F1F80 XB1.0 ?.
    static bool SetActionFlag(TESForm* apActionForm, ExtraDataList* apExtra, uintptr_t aiFlag);
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* GetCompiledData() { return m_data; }
#ifdef VIBLIVION_OBSE
    // OBSE runtime helpers (src/OBSE/Script.cpp), named as in OBSE.
    enum { eVarType_Float = 0, eVarType_Integer, eVarType_String, eVarType_Array, eVarType_Ref, eVarType_Invalid };
    enum { eType_Object = 0, eType_Quest = 1, eType_Magic = 0x100 };
    typedef ScriptVariable VariableInfo;
    typedef SCRIPT_REFERENCED_OBJECT RefVariable;
    typedef BSSimpleList<ScriptVariable*> VarInfoList;
    RefVariable* GetVariable(UInt32 auiIndex);              // referenced object, 1-based
    VariableInfo* GetVariableInfo(UInt32 auiID);
    VariableInfo* GetVariableByName(const char* apName);
    UInt32 GetVariableType(VariableInfo* apVar);
    UInt32 AddVariable(TESForm* apForm);
    UInt32 Type() const { return m_header.type; }
    bool IsObjectScript() const { return m_header.type == eType_Object; }
    bool IsQuestScript() const { return m_header.type == eType_Quest; }
    bool IsMagicScript() const { return m_header.type == eType_Magic; }
    UInt32 GetDataLength() const { return m_header.dataSize; }
    ScriptLocals* CreateEventList() { return CloneLocals(); }
    bool Execute(TESObjectREFR* apThis, ScriptLocals* apLocals, TESObjectREFR* apContainer, bool abPartial);
    static bool IsSystemOutput() { return m_bSystemOutput; }
#endif
public:
    // Name src: FNV PDB. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9120 XB1.2.1 0x82237F78 PC1.2 0x004F91B0 PC1.1 0x004EEDA0 PC1.0 0x004EF260 XB1.0 ?.
    static bool GetLOSConditionFunction(TESObjectREFR* apRefObject, TESForm* apParam1, UInt32 apParam2, double& afReturnValue);
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x007EB080 XB1.2.1 ? PC1.2 0x007FA290 PC1.1 0x00891110 PC1.0 0x00890E80 XB1.0 ?.
void StartGethitEffect(float afValue);
// Name src: inferred.
// FUNCTION PC1.2.1 0x007C02E0 XB1.2.1 0x826D1148 PC1.2 0x007CEE90 PC1.1 0x0086FE60 PC1.0 0x0086FC50 XB1.0 ?.
void ReleaseHDRLumTexture();
// Name src: inferred.
// FUNCTION PC1.2.1 0x005070E0 XB1.2.1 ? PC1.2 0x00507230 PC1.1 0x004F63D0 PC1.0 0x004F68C0 XB1.0 ?.
float GetHDRBlurRadius();
// Name src: inferred.
// FUNCTION PC1.2.1 0x00507110 XB1.2.1 ? PC1.2 0x00507260 PC1.1 0x004F63F0 PC1.0 0x004F68E0 XB1.0 ?.
float GetHDREyeAdaptSpeed();
// Name src: inferred.
// FUNCTION PC1.2.1 0x00507140 XB1.2.1 ? PC1.2 0x00507290 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float GetHDREmissiveMult();
// Name src: inferred.
// FUNCTION PC1.2.1 0x00507170 XB1.2.1 ? PC1.2 0x005072C0 PC1.1 0x004F6410 PC1.0 0x004F6900 XB1.0 ?.
float GetHDRUpperLUMClamp();
// Name src: inferred.
// FUNCTION PC1.2.1 0x005071A0 XB1.2.1 ? PC1.2 0x005072F0 PC1.1 0x004F6430 PC1.0 0x004F6920 XB1.0 ?.
float GetHDRTargetLUM();
// Name src: inferred.
// FUNCTION PC1.2.1 0x00507060 XB1.2.1 ? PC1.2 0x005071B0 PC1.1 0x004F6390 PC1.0 0x004F6880 XB1.0 ?.
float GetHDRBrightClamp();
// Name src: inferred.
// FUNCTION PC1.2.1 0x005070A0 XB1.2.1 ? PC1.2 0x005071F0 PC1.1 0x004F63B0 PC1.0 0x004F68A0 XB1.0 ?.
float GetHDRBrightScale();

// VS2003 has pow(int, int) (double result of _Pow_int<int>); VS2005 dropped that overload and the base became a float.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x005031F0 PC1.0 0x005036E0 XB1.0 ?.
float PowInt(SInt32 aiBase, SInt32 aiExponent);
// Name src: inferred.
// FUNCTION PC1.2.1 0x00507010 XB1.2.1 ? PC1.2 0x00507160 PC1.1 - PC1.0 - XB1.0 -.
float PowInt(float afBase, SInt32 aiExponent);

class NiColorA;
extern NiColorA g_kShadowLightSlot21;

// One entry of the parameter type table.
// Type location src: inferred.
struct PARAM_TYPE_INFO
{
    UInt32 uiFormType;              // 00. Name src: inferred
    bool bVariableAllowed;          // 04. Name src: inferred
    bool bIsForm;                   // 05. Name src: inferred
    UInt8 pad06[2];                 // 06. Name src: inferred
};

extern PARAM_TYPE_INFO g_akScriptParamTypes[38];

extern SCRIPT_FUNCTION g_akBlockTypeFunctions[];


// Enum src: OR PDB
// Type location src: inferred.
enum SCRIPT_ERROR
{
    ERROR_SCRIPT_NOERROR = 0,
    ERROR_SCRIPT_SCRIPT_NAME_MISSING = 1,
    ERROR_SCRIPT_SYNTAX = 2,
    ERROR_SCRIPT_BADVARIABLENAME = 3,
    ERROR_SCRIPT_UNKNOWN_VARIABLE = 4,
    ERROR_SCRIPT_NOCOMMANDS = 5,
    ERROR_SCRIPT_EXPRESSION = 6,
    ERROR_SCRIPT_MISSING_SETVARALIAS = 7,
    ERROR_SCRIPT_WSTACKOVERFLOW = 8,
    ERROR_SCRIPT_WSTACKUNDERFLOW = 9,
    ERROR_SCRIPT_IFSTACKOVERFLOW = 10,
    ERROR_SCRIPT_IFSTACKUNDERFLOW = 11,
    ERROR_SCRIPT_OUTOFMEMORY = 12,
    ERROR_SCRIPT_UNHANDLEDCOMMAND = 13,
    ERROR_SCRIPT_FILE_TYPE = 14,
    ERROR_SCRIPT_FILE_CORRUPT = 15,
    ERROR_SCRIPT_LINE_TOO_LONG = 16,
    ERROR_SCRIPT_UNKNOWN_OBJECT = 17,
    ERROR_SCRIPT_COUNT = 18,
};

// Enum src: OR PDB
// Type location src: inferred.
enum EXPRESSION_OPERATORS
{
    EXP_LEFTPAREN = 0,
    EXP_RIGHTPAREN = 1,
    EXP_AND = 2,
    EXP_OR = 3,
    EXP_LESSEQUAL = 4,
    EXP_LESS = 5,
    EXP_GREATEREQUAL = 6,
    EXP_GREATER = 7,
    EXP_EQUAL = 8,
    EXP_NOTEQUAL = 9,
    EXP_SUBTRACT = 10,
    EXP_ADD = 11,
    EXP_MULTIPLY = 12,
    EXP_DIVIDE = 13,
    EXP_MODULUS = 14,
    EXP_UNARYMINUS = 15,
    EXP_COUNT = 16,
};

// Expression operator table entry.
// Type location src: inferred.
// CLASS SCRIPT_OPERATOR. Name src: OR PDB
struct SCRIPT_OPERATOR
{
    EXPRESSION_OPERATORS eCode;         // 00. Name src: OR PDB
    char cPrecedence;                   // 04. Name src: OR PDB
    char pOperator[3];                  // 05. Name src: OR PDB
};

// Enum src: OR PDB
// Type location src: inferred.
enum EXPRESSION_ERROR
{
    ERROR_EXPRESSION_NOERROR = 0,
    ERROR_EXPRESSION_OUTOFMEMORY = 1,
    ERROR_EXPRESSION_STACKOVERFLOW = 2,
    ERROR_EXPRESSION_STACKUNDERFLOW = 3,
    ERROR_EXPRESSION_DIVIDEBYZERO = 4,
    ERROR_EXPRESSION_SYNTAX = 5,
    ERROR_EXPRESSION_BADOBJECTPOINTER = 6,
    ERROR_EXPRESSION_COUNT = 7,
};

class TESObject;
class Script;
class TESTopicInfo;

// Compiled script (SCPT).
// Set when a script is reset.

class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_LOCAL;

// Value part of a script variable (SLSD).
// Type location src: inferred.
// CLASS SCRIPT_LOCAL. Name src: OR PDB
struct SCRIPT_LOCAL
{
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SCRIPT_LOCAL() : uiID(0), fValue(0.0), bIsInteger(0) {}

    UInt32 uiID;                    // 00. Name src: OR PDB
    UInt32 pad04;                   // 04. Name src: inferred
    double fValue;                  // 08. Name src: OR PDB
    bool bIsInteger;               // 10 variable type. Name src: OR PDB
    UInt8 pad11[7];                 // 11. Name src: inferred
};

#include "TESShared/TESScriptVariable.h"

// A reference used by a script (SCRO/SCRV).
// Type location src: inferred.
// CLASS SCRIPT_REFERENCED_OBJECT. Name src: OR PDB
struct SCRIPT_REFERENCED_OBJECT
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SCRIPT_REFERENCED_OBJECT() : pForm(0), uiVariableID(0) {}
    // Copies the name, form and variable index.
    // FUNCTION PC1.2.1 0x004FBFD0 XB1.2.1 ? PC1.2 0x004FC120 PC1.1 0x004F1B00 PC1.0 0x004F1FF0 XB1.0 ?.
    SCRIPT_REFERENCED_OBJECT(const SCRIPT_REFERENCED_OBJECT& apCopy);

    BSStringT<char> cEditorID;            // 00. Name src: OR PDB
    TESForm* pForm;                   // 08 form ID until resolved. Name src: OR PDB
    UInt32 uiVariableID;            // 0C. Name src: OR PDB
#ifdef VIBLIVION_OBSE
    // OBSE: a ref variable takes the form whose ID its local holds (src/OBSE/Script.cpp).
    void Resolve(class ScriptLocals* apLocals);
#endif
};

// Value on the expression stack: an int or, when flagged, a double.
// Type location src: inferred.
// CLASS ExpressionOperand. Name src: OR PDB
struct ExpressionOperand
{
    char Type;                     // 00. Nonzero = double. Name src: OR PDB
    union
    {
        SInt32 eoLong;              // 08. Name src: inferred
        double eoDouble;              // 08. Name src: inferred
    };
};

template <> ExpressionOperand Stack<ExpressionOperand, 32>::pop();

#include "TESShared/Expression.h"

#include "TESShared/TESScriptRunManager.h"

#include "TESShared/TESScriptRunManager.h"

// Local variables and pending events of a running script.
// CLASS ScriptLocals. Name src: OR PDB
// Script effect state of the locals of a magic effect script.
// Type location src: FNV PDB.
// CLASS SCRIPT_EFFECT_DATA. Name src: OR PDB
struct SCRIPT_EFFECT_DATA
{
    bool m_bScriptEffectStart;      // 00. Name src: OR PDB
    bool m_bScriptEffectFinish;     // 01. Name src: OR PDB
    UInt8 pad02[2];                 // 02. Name src: inferred
    float m_fSecondsElapsed;        // 04. Name src: OR PDB
};

// Type location src: OR PDB.
class ScriptLocals
{
protected:
    // GLOBAL PC1.2.1 0x00B361C0 XB1.2.1 ? PC1.2 0x00B361C0 PC1.1 0x00AF3F38 PC1.0 0x00ADB8A8 XB1.0 ?. Name src: OR PDB
    static SCRIPT_LOCAL* pLastVar;
    // GLOBAL PC1.2.1 0x00B09E20 XB1.2.1 ? PC1.2 0x00B09E20 PC1.1 0x00ACAF00 PC1.0 0x00AB5900 XB1.0 ?. Name src: OR PDB
    static UInt32 iLastVarSearchID;
    // GLOBAL PC1.2.1 0x00B361BC XB1.2.1 ? PC1.2 0x00B361BC PC1.1 0x00AF3F34 PC1.0 0x00ADB8A4 XB1.0 ?. Name src: OR PDB
    static ScriptLocals* pLastVarSearchScriptLocals;
public:
    // FUNCTION PC1.2.1 0x004F9DB0 XB1.2.1 ? PC1.2 0x004F9E40 PC1.1 0x004EF950 PC1.0 0x004EFE30 XB1.0 ?.
    ScriptLocals();
    // FUNCTION PC1.2.1 0x004FB4E0 XB1.2.1 0x82136D80 PC1.2 0x004FB630 PC1.1 0x004F1500 PC1.0 0x004F19E0 XB1.0 ?.
    ~ScriptLocals();
    // Clears the event masks of all pending events.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA0E0 XB1.2.1 ? PC1.2 0x004FA190 PC1.1 0x004EFD50 PC1.0 0x004F01E0 XB1.0 ?.
    void ClearActionFlags();
    // Adds an event mask to the reference's pending event and to the event of no reference.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004FB580 XB1.2.1 ? PC1.2 0x004FB6D0 PC1.1 0x004F15A0 PC1.0 0x004F1A80 XB1.0 ?.
    bool SetActionFlag(TESForm* apRef, uintptr_t auiEventMask);
    // Adds an empty pending event for a form unless it has one.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004FB510 XB1.2.1 0x8246CEF0 PC1.2 0x004FB660 PC1.1 0x004F1530 PC1.0 0x004F1A10 XB1.0 ?.
    void AddActionObject(TESForm* apObject);
    // Whether the reference raised an event in the mask.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FB5F0 XB1.2.1 0x822407F8 PC1.2 0x004FB740 PC1.1 0x004F1610 PC1.0 0x004F1AF0 XB1.0 ?.
    bool CheckActionFlag(TESForm* apRef, uintptr_t auiEventMask);
    // Pending event of an object (0: the event of no reference).
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    struct ACTION_OBJECT* GetActionObject(TESForm* apActionForm, bool abReturnDefault);
    // Frees the events and the variables.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA020 XB1.2.1 0x82240698 PC1.2 0x004FA0D0 PC1.1 0x004EFC90 PC1.0 0x004F0120 XB1.0 ?.
    void ClearActionList();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA080 XB1.2.1 0x82240748 PC1.2 0x004FA130 PC1.1 0x004EFCF0 PC1.0 0x004F0180 XB1.0 ?.
    void ClearVariableList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<ACTION_OBJECT*>* GetActionList() { return m_pActionList; }
    // Sets the value of a local variable, reporting a missing one.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004FB630 XB1.2.1 0x82240998 PC1.2 0x004FB780 PC1.1 0x004EFE30 PC1.0 0x004F02C0 XB1.0 ?.
    void SetVariable(UInt32 auiID, double value);
    // Value of a variable by index.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA110 XB1.2.1 0x82240930 PC1.2 0x004FA1C0 PC1.1 0x004EFD80 PC1.0 0x004F0210 XB1.0 ?.
    double GetVariable(UInt32 auiID, Script* apScript);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<SCRIPT_LOCAL*>* GetLocalList() { return m_pLocalList; }
    // Whether the script has a reference variable with this index.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA1B0 XB1.2.1 ? PC1.2 0x004FA260 PC1.1 0x004EFF60 PC1.0 0x004F03F0 XB1.0 ?.
    bool IsReferenceVariable(UInt32 auiID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA1E0 XB1.2.1 0x82240A78 PC1.2 0x004FA290 PC1.1 0x004EFF90 PC1.0 0x004F0420 XB1.0 ?.
    UInt16 GetSaveSize();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FA2D0 XB1.2.1 ? PC1.2 0x004FA380 PC1.1 0x004F0080 PC1.0 0x004F0510 XB1.0 ?.
    void SaveGame();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004FB760 XB1.2.1 0x82240E38 PC1.2 0x004FB8B0 PC1.1 0x004F02C0 PC1.0 0x004F0750 XB1.0 ?.
    void LoadGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FBA50 XB1.2.1 0x82241230 PC1.2 0x004FBBA0 PC1.1 0x004F1650 PC1.0 0x004F1B30 XB1.0 ?.
    void Revert();

    Script* m_pMasterScript;                  // 00. Name src: OR PDB
    char m_cFlags;                     // 04. Name src: OR PDB
    BSSimpleList<ACTION_OBJECT*>* m_pActionList; // 08. Name src: OR PDB
    BSSimpleList<SCRIPT_LOCAL*>* m_pLocalList; // 0C local variables. Name src: OR PDB
    SCRIPT_EFFECT_DATA* m_pScriptEffectData;  // 10. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F9DD0 XB1.2.1 ? PC1.2 F0x004F9E60 PC1.1 0x004EF970 PC1.0 0x004EFE50 XB1.0 ?.
    static void ClearOptimizations();
#ifdef VIBLIVION_OBSE
    // OBSE's ScriptEventList::GetVariable and ResetAllVariables (src/OBSE/Script.cpp).
    SCRIPT_LOCAL* GetVariable(UInt32 auiID);
    UInt32 ResetAllVariables();
#endif
};

#include "TESShared/BSSimpleList.h"
#include "Types.h"
class Script;
class TESForm;

// Pending event of a script.
// Type location src: inferred.
// CLASS ACTION_OBJECT. Name src: OR PDB
struct ACTION_OBJECT
{
    TESForm* pForm;                 // 00. Name src: OR PDB
    uintptr_t iFlags;               // 04. Name src: OR PDB
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x004F9FD0 XB1.2.1 ? PC1.2 0x004FA060 PC1.1 0x004EFBF0 PC1.0 0x004F00D0 XB1.0 ?.
void ClearLastRefSearch();

#endif
