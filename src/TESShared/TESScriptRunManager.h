// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESScriptRunManager.h).
#ifndef TESSHARED_TESSCRIPTRUNMANAGER_H
#define TESSHARED_TESSCRIPTRUNMANAGER_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/GenericStack.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESScript.h"
#include "Types.h"
#include "TESShared/TESConditionItem.h"
#include "TESShared/TESScriptVariable.h"
#include "TESShared/Expression.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"

// CLASS ScriptRunManager. Name src: OR PDB
// Static owner of the cached script runner; hands nested runs to a temporary runner.
// Type location src: OR PDB.
class ScriptRunManager
{
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ScriptRunManager() : m_pScriptRunner(0) {}
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~ScriptRunManager()
    {
        if (m_pScriptRunner)
            ::operator delete(m_pScriptRunner);
    }
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00516970 XB1.2.1 0x82265430 PC1.2 0x00516BD0 PC1.1 0x0050BDA0 PC1.0 0x0050C220 XB1.0 ?.
    static ScriptRunManager* Instance();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00517810 XB1.2.1 0x822654B0 PC1.2 0x00517A70 PC1.1 0x0050CC30 PC1.0 0x0050D0D0 XB1.0 ?.
    bool Run(Script* apScript, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerVars, TESObjectREFR* apOwnerContainer, bool abIsPartialScript,
             bool abScriptEffectStart, bool abScriptEffectFinish, float afSecondsElapsed);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00517950 XB1.2.1 0x82265668 PC1.2 0x00517BB0 PC1.1 0x0050CCD0 PC1.0 0x0050D170 XB1.0 ?.
    bool InitActionList(Script* apScript, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerVars);
#ifdef XENON
    // Byte-swaps the compiled data of a script on the cached runner, or on a temporary one when it is busy.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822657D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Endian(Script* apScript);
#endif

private:
    ScriptRunner* m_pScriptRunner;  // Name src: OR PDB
};

// Runs compiled script code.
// Type location src: OR PDB.
// CLASS ScriptRunner. Name src: OR PDB
class ScriptRunner
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0050BB80 PC1.0 0x0050C000 XB1.0 ?.
    ScriptRunner();
public:
protected:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00516830 XB1.2.1 0x82264330 PC1.2 0x00516A90 PC1.1 0x0050BC50 PC1.0 0x0050C0D0 XB1.0 ?.
    bool GetNextLine(Script* apScript, SCRIPT_OUTPUT& aeNextExp, UInt32& auiDataOffset, SInt32& aiLineSize,
                     TESObjectREFR** appRefObject, bool abSkip);
public:
protected:
    // Executes one script line.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005169A0 XB1.2.1 0x822644D0 PC1.2 0x00516C00 PC1.1 0x0050BDE0 PC1.0 0x0050C260 XB1.0 ?.
    bool EvaluateLine(Script* apScript, SCRIPT_OUTPUT aeExp, TESObjectREFR* apFunctionOwner, SInt32& aiLineSize, UInt32 auiDataOffset,
                      UInt32& aiSkipLines, UInt32 auiCurrentLine, bool abEndian, bool abActionInit);
public:
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00517330 XB1.2.1 0x82263E78 PC1.2 0x00517590 PC1.1 0x0050C770 PC1.0 0x0050CC10 XB1.0 ?.
    bool Run(Script* apScript, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerVars, TESObjectREFR* apOwnerContainer, bool abIsPartialScript,
             bool abScriptEffectStart, bool abScriptEffectFinish, float afSecondsElapsed);
    // Runs a script body on a base form without a reference (event-block init).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00517640 XB1.2.1 0x822641A0 PC1.2 0x005178A0 PC1.1 0x0050CA70 PC1.0 0x0050CF10 XB1.0 ?.
    bool InitActionList(Script* apScript, TESObjectREFR* apRef, ScriptLocals* apOwnerVars);
#ifdef XENON
    // Walks the compiled lines of a script, byte-swapping each one in place.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82265120 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Endian(Script* apScript);
protected:
    // GetNextLine that byte-swaps each value of the line header before reading it.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82265270 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool EndianGetNextLine(Script* apScript, SCRIPT_OUTPUT& aeNextExp, UInt32& auiDataOffset, SInt32& aiLineSize,
                           TESObjectREFR** appRefObject);
public:
#endif

    // Whether a script is executing on this runner.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsRunning() { return this->m_scriptRunning != 0; }
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005167A0 XB1.2.1 0x82265090 PC1.2 0x00516A00 PC1.1 0x0050BBD0 PC1.0 0x0050C050 XB1.0 ?.
    void ScriptError(Script* apScript, char* apFormat, ...);

private:
    TESObjectREFR* m_currentContainer;                   // 00. Name src: OR PDB
    TESObject* m_currentObject;  // 04. base form of the reference. Name src: OR PDB
    ScriptLocals* m_currentVars;  // 08. Name src: OR PDB
    TESTopicInfo* m_currentInfo;                 // 0C. Name src: OR PDB
    TESGlobal* m_global;                   // 10. Name src: OR PDB
    Script* m_scriptRunning;  // 14. Name src: OR PDB
    SCRIPT_ERROR m_error;           // 18. Name src: OR PDB
    EXPRESSION_ERROR m_expError;    // 1C. Name src: OR PDB
    SInt32 m_ifNested;              // 20. Name src: OR PDB
    SInt32 m_ifFlags[10];               // 24. Name src: OR PDB
    SInt32 m_whileNested;           // 4C. Name src: OR PDB
    SInt32 m_whileFlags[10];        // 50. Name src: OR PDB
    SInt32 m_whileOffset[10];       // 78. Name src: OR PDB
    bool m_bScriptErrorFound;  // A0. Name src: OR PDB
    bool m_bStopObjectScriptExecution;  // A1. Name src: OR PDB
#ifdef VIBLIVION_OBSE
public:
    // OBSE flow control (loops, SaveIP/RestoreIP): the runner executing the current line, its if stack, and a
    // delta added to the offset of the next line (OBSE patched the runner's local for this).
    static ScriptRunner* GetActive() { return s_pActive; }
    SInt32* GetIfDepth() { return &m_ifNested; }
    SInt32* GetIfStack() { return m_ifFlags; }
    void AddDataDelta(SInt32 aiDelta) { m_iDataDelta += aiDelta; }
    Script* GetRunningScript() { return m_scriptRunning; }
    ScriptLocals* GetCurrentLocals() { return m_currentVars; }
private:
    SInt32 m_iDataDelta;
    static ScriptRunner* s_pActive;
#endif
};

#endif // TESSHARED_TESSCRIPTRUNMANAGER_H
