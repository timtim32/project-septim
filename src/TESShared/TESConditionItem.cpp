// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESConditionItem.cpp).
#include <float.h>
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
// OBSE's commands extend the function table past the game's own
#define SCRIPT_FUNCTION_AT(i) (*OBSEHooks::ConditionFunction(i))
#define SCRIPT_FUNCTION_TOTAL OBSEHooks::ConditionFunctionCount()
#else
#define SCRIPT_FUNCTION_AT(i) SCRIPT_FUNCTION_AT(i)
#define SCRIPT_FUNCTION_TOTAL SCRIPT_FUNCTION_COUNT
#endif
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/BSString.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESConditionItem.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include <time.h>
#include "TESShared/TESScriptShared.h"
#include "TESShared/DiskLayout.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESConditionItem::GetValueIsGlobal()
{
    if (Data.iFlags & 4)
        return true;
    return false;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline ENUM_COMPARISON_CONDITION TESConditionItem::GetComparisonCondition()
{
    return (ENUM_COMPARISON_CONDITION)((UInt8)Data.iFlags >> 5);
}



// Number of parameters of a condition function.

// Whether a parameter of a condition function is a form.

// FUNCTION PC1.2.1 0x0056AE00 XB1.2.1 ? PC1.2 0x0056AD80 PC1.1 0x0055E560 PC1.0 0x0055EBB0 XB1.0 ?.
TESConditionItem::TESConditionItem() : Data()
{
    SetConditionFunction(FUNCTION_GET_DISPOSITION);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0056AB80 XB1.2.1 ? PC1.2 0x0056AB00 PC1.1 0x0055E0F0 PC1.0 0x0055E740 XB1.0 ?.
void TESConditionItem::Copy(TESConditionItem* apCopy)
{
    Data = apCopy->Data;
}

// Sets the condition function (an index, or the 0x1000-based opcode) and the
// default comparison for the functions that have one.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056A9C0 XB1.2.1 ? PC1.2 0x0056A940 PC1.1 0x0055E330 PC1.0 0x0055E980 XB1.0 ?.
void TESConditionItem::SetConditionFunction(SCRIPT_OUTPUT aiFunc)
{
    UInt32 index = aiFunc;
    if (aiFunc >= 0x1000 && aiFunc <= 0x1000 + SCRIPT_FUNCTION_TOTAL - 1)
        index = aiFunc - 0x1000;
    else if (aiFunc >= 0 && aiFunc <= SCRIPT_FUNCTION_TOTAL - 1)
        aiFunc = (SCRIPT_OUTPUT)(aiFunc + 0x1000);
    if ((UInt32)index > SCRIPT_FUNCTION_TOTAL - 1)
        return;
    Data.FunctionData = FUNCTION_DATA();

    Data.FunctionData.iFunction = (UInt16)index;
    // SetDefaultDataForFunction
    switch ((SInt32)aiFunc)
    {
    case FUNCTION_GET_DISTANCE:
        Data.iFlags = (Data.iFlags & 0x1F) | 0x80;
        if (!(Data.iFlags & 4))
            Data.fValue = 100.0f;
        break;
    case FUNCTION_GET_KNOCKED_STATE:
        Data.iFlags = (Data.iFlags & 0x1F) | 0x20;
        if (!(Data.iFlags & 4))
            Data.fValue = 0.0f;
        break;
    case FUNCTION_GET_IS_USED_ITEM_TYPE:
        Data.FunctionData.pParam[0] = (TESForm*)0x21;
    case FUNCTION_IS_RAINING:
    case FUNCTION_GET_IS_CREATURE:
    case FUNCTION_GET_IN_CELL:
    case FUNCTION_GET_IS_CLASS:
    case FUNCTION_GET_IS_RACE:
    case FUNCTION_GET_IS_SEX:
    case FUNCTION_GET_IN_FACTION:
    case FUNCTION_GET_IS_ID:
    case FUNCTION_GET_ALERT:
    case FUNCTION_IS_WEAPON_OUT:
    case FUNCTION_IS_TORCH_OUT:
    case FUNCTION_IS_SHIELD_OUT:
    case FUNCTION_IS_YIELDING:
    case FUNCTION_IS_FACING_UP:
    case FUNCTION_IS_WAITING:
    case FUNCTION_IS_IDLE_PLAYING:
    case FUNCTION_GET_IN_WORLDSPACE:
        Data.iFlags &= 0x1F;
        if (!(Data.iFlags & 4))
            Data.fValue = 1.0f;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0056ABB0 XB1.2.1 ? PC1.2 0x0056AB30 PC1.1 0x0055E120 PC1.0 0x0055E770 XB1.0 ?.
bool TESConditionItem::Compare(TESConditionItem* apCompare)
{
    return memcmp(&apCompare->Data, &Data, sizeof(Data)) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0056AC50 XB1.2.1 0x822C44B8 PC1.2 0x0056ABD0 PC1.1 0x0055E140 PC1.0 0x0055E790 XB1.0 ?.
bool TESConditionItem::IsTrue(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, bool& abDispositionFailure)
{
    double fval = 0.0;
    TESObjectREFR* pSubject = apActionRef;
    TESObjectREFR* pOther = apTargetRef;
    abDispositionFailure = false;
    if (GetTargetCheck())
    {
        pSubject = apTargetRef;
        pOther = apActionRef;
    }
    TESObjectREFR* pParam2 = (TESObjectREFR*)Data.FunctionData.pParam[0];
    if (!pParam2 && TESParameters::GetParamIsReference(Data.FunctionData.iFunction, 0))
        pParam2 = pOther;
    typedef bool (__cdecl *ConditionFn)(TESObjectREFR*, void*, void*, double&);
    ConditionFn pCondition = SCRIPT_FUNCTION_AT(Data.FunctionData.iFunction).pConditionFunction;
    if (pCondition && (!SCRIPT_FUNCTION_AT(Data.FunctionData.iFunction).bReferenceFunction || pSubject)
        && pCondition(pSubject, pParam2, Data.FunctionData.pParam[1], fval))
    {
        bool bretval;
        float fCompare;
        if ((Data.iFlags & 4) && Data.pGlobal)
            fCompare = ((TESGlobal*)Data.pGlobal)->GetValue();
        else
            fCompare = Data.fValue;
        bretval = TESCondition::CheckValue(GetComparisonCondition(), (float)fval, fCompare);
        if (!bretval && Data.FunctionData.iFunction == 0x4C && (GetComparisonCondition() == CC_GREATER_THAN || GetComparisonCondition() == CC_GREATER_THAN_EQUAL))
            abDispositionFailure = true;
        return bretval;
    }
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056AD60 XB1.2.1 0x822C46D8 PC1.2 0x0056ACE0 PC1.1 0x0055E240 PC1.0 0x0055E890 XB1.0 ?.
void TESConditionItem::Save()
{
    CONDITION_ITEM_DATA saveData = Data;
    SInt32 iparamcount = TESParameters::GetParamCount(Data.FunctionData.iFunction);
    for (SInt32 i = 0; i < iparamcount; i++)
    {
        if (TESParameters::GetParamIsTESForm(Data.FunctionData.iFunction, i))
        {
            TESForm* pform = (TESForm*)saveData.FunctionData.pParam[i];
            if (pform)
                saveData.FunctionData.pParam[i] = (void*)(uintptr_t)pform->GetFormID();
        }
    }
    if ((Data.iFlags & 4) && Data.pGlobal)
        saveData.pGlobal = (TESGlobal*)(uintptr_t)Data.pGlobal->GetFormID();
    TESForm::AddChunk(CIDA_ID, &saveData, sizeof(saveData));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056A970 XB1.2.1 ? PC1.2 0x0056A8F0 PC1.1 0x0055E2E0 PC1.0 0x0055E930 XB1.0 ?.
void TESConditionItem::Load(TESFile* apFile)
{
    if (apFile && (apFile->GetTESChunk() == 'TDTC' || apFile->GetTESChunk() == 'ADTC'))
    {
        // The old CTDT layout is flagged in the low byte of bOldVariableData.
        bool bOldVariableData = apFile->GetTESChunk() == 'TDTC';
#ifdef VIBLIVION  // file layout (24 bytes): flags, value or global ID, function, param 1, param 2, unused
        {
            typedef CONDITION_ITEM_DATA D;
            static const DiskField kFields[] = {
                VIBLIVION_DISK_FIELD(D, iFlags, 0), VIBLIVION_DISK_FIELD(D, pGlobal, 4),
                VIBLIVION_DISK_FIELD(D, FunctionData.iFunction, 8), VIBLIVION_DISK_FIELD(D, FunctionData.pad02, 10),
                VIBLIVION_DISK_FIELD(D, FunctionData.pParam[0], 12),
                VIBLIVION_DISK_FIELD(D, FunctionData.pParam[1], 16) };
            UInt8 aucDisk[0x18];
            memset(aucDisk, 0, sizeof(aucDisk));
            UInt32 uiSize = apFile->GetChunkSize();
            apFile->GetChunkData(aucDisk, sizeof(aucDisk));
            DiskToMem(&Data, aucDisk, uiSize < sizeof(aucDisk) ? uiSize : sizeof(aucDisk), kFields,
                VIBLIVION_DISK_COUNT(kFields));
        }
#else
        apFile->GetChunkData(&Data, 0x18);
#endif
        Data.bOldVariableData = bOldVariableData;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0056AE20 XB1.2.1 0x822C4820 PC1.2 0x0056ADA0 PC1.1 0x0055E590 PC1.0 0x0055EBE0 XB1.0 ?.
void TESConditionItem::InitItem(TESForm* apOwner)
{
    TESParameters::InitItem(apOwner, &Data.FunctionData, Data.bOldVariableData);
    if (!SCRIPT_FUNCTION_AT(Data.FunctionData.iFunction).pConditionFunction)
    {
        char formstring[0x410];
        if (apOwner->GetFormType() == INFO_ID)
        {
            TESTopicInfo* pinfo = dynamic_cast<TESTopicInfo*>(apOwner);
            TESTopic* ptopic = TESTopic::GetOwnerTopic(pinfo);
            TESQuest* pquest = ptopic->GetOwnerQuest(pinfo);
            BSStringT<char> infotext;
            pinfo->GetInfoDisplayText(infotext, false);
            sprintf(formstring, "TopicInfo %08X \"%s\" in Quest %s (%08x) Topic %s (%08x)", pinfo->GetFormID(), infotext.String(),
                pquest->GetFormEditorID(), pquest->GetFormID(), ptopic->GetFormEditorID(), ptopic->GetFormID());
        }
        else
        {
            sprintf(formstring, "Form %s %s (%08X)", apOwner->GetFormTypeString(), apOwner->GetFormEditorID(), apOwner->GetFormID());
        }
        Warning("%s in file %s contains bad condition item data. Function \"%s\" is not a condition function.", formstring, apOwner->GetFile(-1)->GetFilename(), SCRIPT_FUNCTION_AT(GetConditionFunction()).pFunctionName);
    }
    if (GetValueIsGlobal() && Data.pGlobal)
    {
        UInt32 formID = (UInt32)(uintptr_t)Data.pGlobal;
        TESForm::AddCompileIndex(formID, apOwner->GetFile(-1));
        Data.pGlobal = dynamic_cast<TESGlobal*>(TESForm::GetFormByNumericID(formID));
        if (!Data.pGlobal)
        {
            char formstring[0x410];
            if (apOwner->GetFormType() == INFO_ID)
            {
                TESTopicInfo* pinfo = dynamic_cast<TESTopicInfo*>(apOwner);
                TESTopic* ptopic = TESTopic::GetOwnerTopic(pinfo);
                TESQuest* pquest = ptopic->GetOwnerQuest(pinfo);
                BSStringT<char> infotext;
                pinfo->GetInfoDisplayText(infotext, false);
                UInt32 uiTopicID = ptopic->GetFormID();
                UInt32 uiQuestID = ((TESForm*)pquest)->GetFormID();
                const char* pText = infotext.m_data;
                UInt32 uiInfoID = pinfo->GetFormID();
                if (true)
                    _snprintf(formstring, sizeof(formstring), "TopicInfo %08X \"%s\" in Quest %s (%08x) Topic %s (%08x)", uiInfoID, pText, ((TESForm*)pquest)->GetFormEditorID(), uiQuestID, ptopic->GetFormEditorID(), uiTopicID);
                else
                    sprintf(formstring, "TopicInfo %08X \"%s\" in Quest %s (%08x) Topic %s (%08x)", uiInfoID, pText, ((TESForm*)pquest)->GetFormEditorID(), uiQuestID, ptopic->GetFormEditorID(), uiTopicID);
            }
            else
            {
                UInt32 uiID = apOwner->GetFormID();
                const char* pTypeName = apOwner->GetFormTypeString();
                if (true)
                    _snprintf(formstring, sizeof(formstring), "Form %s %s (%08X)", pTypeName, apOwner->GetFormEditorID(), uiID);
                else
                    sprintf(formstring, "Form %s %s (%08X)", pTypeName, apOwner->GetFormEditorID(), uiID);
            }
            Warning("Unable to find Value TESGlobal (%08X) in TESConditionItem Init for form:\n\n%s.", formID, formstring);
        }
    }
}

// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
TESConditionItem::~TESConditionItem()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESConditionItem::GetTargetCheck()
{
    return (Data.iFlags & 2) ? true : false;
}
