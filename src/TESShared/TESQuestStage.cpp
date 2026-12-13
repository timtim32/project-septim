// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESQuestStage.cpp).
#include "BSShared/BSAssert.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include <float.h>
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/calendar.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/MessageHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include <time.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052B190 XB1.2.1 0x8227BD90 PC1.2 0x0052AEC0 PC1.1 0x0051FDC0 PC1.0 0x00520220 XB1.0 ?.
void TESQuestStage::ClearStageItemList()
{
    BSSimpleList<TESQuestStageItem*>* list = &listStageItems;
    while (list && !list->IsEmpty())
    {
        TESQuestStageItem* item = list->m_item;
        if (item)
            delete item;
        if (list->m_pkNext)
        {
            BSSimpleList<TESQuestStageItem*>* node = list->m_pkNext;
            list->m_pkNext = node->m_pkNext;
            list->m_item = node->m_item;
            delete node;
        }
        else
            list->m_item = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052ADF0 XB1.2.1 0x8227D7B0 PC1.2 0x0052AB20 PC1.1 0x0051F810 PC1.0 0x0051FC30 XB1.0 ?.
void TESQuestStageItem::Resolve()
{
    if (m_pLogDate && m_pOwner && !(m_pOwner->GetData()->ucFlags & 8))
    {
        Warning("Trying to resolve a quest stage item that already has a log date.");
        return;
    }
    if (!objConditions.IsTrue(pPlayer, 0))
        return;
    this->m_pLogDate = new Date(appCalendar.GetDay(), appCalendar.GetMonth(), appCalendar.GetYear());
    if (GetEndQuest() && GetOwner())
    {
        this->m_pOwner->SetCompleted(true);
        if (m_pOwner == pPlayer->GetActiveQuest())
            pPlayer->SetActiveQuest(0);
    }
    if (m_bHasLogEntry)
        pPlayer->AddQuestStageItem(this);
    Script* pScript = &cResultScript;
    if (Script::GetProcessScripts() && pScript && pScript->GetHeader()->dataSize)
    {
        pScript->GetHeader()->bIsQuestScript = 0;
        pScript->Run(pPlayer, pPlayer->GetExtra()->GetScriptLocals(), 0, true);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052B0C0 XB1.2.1 ? PC1.2 0x0052ADF0 PC1.1 0x0051F9E0 PC1.0 0x0051FE00 XB1.0 ?.
void TESQuestStageItem::InitItem(TESForm* apOwner, TESQuestStage* apItem)
{
    TESCondition* pConditions = &objConditions;
    if (pConditions)
        pConditions->InitItem(apOwner);
    bool saved = MessageHandler::QDisableWarningMessageBox();
    SInt32 warnings = MessageHandler::QWarningCount();
    MessageHandler::SetDisableWarningMessageBox(true);
    MessageHandler::SetWarningCount(0);
    cResultScript.InitItem(apOwner);
    SInt32 iErrors = MessageHandler::QWarningCount();
    MessageHandler::SetDisableWarningMessageBox(saved);
    MessageHandler::SetWarningCount(warnings);
    if (iErrors)
    {
        UInt32 uiFormID = apOwner->GetFormID();
        UInt8 ucIndex = apItem->GetIndex();
        Warning("Errors were encountered during InitItem for result script on quest stage %d, quest '%s' (%08X)\n\nSee Warnings file for more information.", ucIndex, apOwner->GetFormEditorID(), uiFormID);
    }
    m_pOwner = dynamic_cast<TESQuest*>(apOwner);
}

// FUNCTION PC1.2.1 0x0052B300 XB1.2.1 ? PC1.2 0x0052B030 PC1.1 0x0051FE20 PC1.0 0x00520280 XB1.0 ?.
TESQuestStage::~TESQuestStage()
{
    ClearStageItemList();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052AC30 XB1.2.1 ? PC1.2 0x0052A960 PC1.1 0x0051F970 PC1.0 0x0051FD90 XB1.0 ?.
TESQuestStageItem* TESQuestStage::GetStageItem(UInt8 acIndex)
{
    for (BSSimpleList<TESQuestStageItem*>* pstageitems = &listStageItems; pstageitems; pstageitems = pstageitems->m_pkNext)
    {
        TESQuestStageItem* pstageitem = pstageitems->m_item;
        if (pstageitem && pstageitem->GetIndex() == acIndex)
            return pstageitem;
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052B160 XB1.2.1 ? PC1.2 0x0052AE90 PC1.1 0x0051FA80 PC1.0 0x0051FEA0 XB1.0 ?.
void TESQuestStage::InitItem(TESForm* apOwner)
{
    BSSimpleList<TESQuestStageItem*>* pList = &listStageItems;
    if (pList)
    {
        do
        {
            TESQuestStageItem* pitem = pList->m_item;
            if (pitem)
                pitem->InitItem(apOwner, this);
            pList = pList->m_pkNext;
        } while (pList);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052AC60 XB1.2.1 ? PC1.2 0x0052A990 PC1.1 0x0051F730 PC1.0 0x0051FB50 XB1.0 ?.
void TESQuestStage::Load(TESFile* apFile)
{
    if (apFile && apFile->GetTESChunk() == 'XDNI')
    {
        if (apFile->GetChunkSize() == 8)
        {
            struct
            {
                UInt8 index;
                bool done ;
                UInt16 pad02;
                UInt32 pad04;
            } m_DataOld;
            apFile->GetChunkData(&m_DataOld, 8);
            m_Data.bIsDone = m_DataOld.done;
            m_Data.ucIndex = m_DataOld.index;
        }
        else
        {
            apFile->GetChunkData(&m_Data, 2);
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052B080 XB1.2.1 0x8227D580 PC1.2 0x0052ADB0 PC1.1 0x0051F9A0 PC1.0 0x0051FDC0 XB1.0 ?.
void TESQuestStage::SetDone(TESQuest* apQuest)
{
    if (!GetDone() || (apQuest && (apQuest->GetData()->ucFlags & 8)))
    {
        SetDone(true);
        for (BSSimpleList<TESQuestStageItem*>* pList = &listStageItems; pList; )
        {
            TESQuestStageItem* pItem = pList->m_item;
            pList = pList->m_pkNext;
            if (pItem)
                pItem->Resolve();
        }
    }
}

// FUNCTION PC1.2.1 0x0052ACC0 XB1.2.1 ? PC1.2 0x0052A9F0 PC1.1 0x0051F790 PC1.0 0x0051FBB0 XB1.0 ?.
TESQuestStageItem::TESQuestStageItem()
{
    m_Data.iFlags = 0;
    cResultScript.SetInitialized(0);
    this->cResultScript.SetTemporary();
    cResultScript.GetHeader()->bIsQuestScript = true;
    m_fileOffset = 0;
    m_pLogDate = 0;
    m_pOwner = 0;
    ucIndex = 0;
    m_bHasLogEntry = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052B1F0 XB1.2.1 0x8227D5F8 PC1.2 0x0052AF20 PC1.1 0x0051FC80 PC1.0 0x005200E0 XB1.0 ?.
bool TESQuestStageItem::Load(TESFile* apFile)
{
    if (!apFile)
        return false;
    switch ((SInt32)apFile->GetTESChunk())
    {
    case 'ORCS':
        {
            SCRIPT_REFERENCED_OBJECT* pNewItem = new SCRIPT_REFERENCED_OBJECT;
            UInt32 tempID;
            apFile->GetChunkData(tempID);
            pNewItem->pForm = (TESForm*)(uintptr_t)tempID;
            cResultScript.GetReferencedObjectList()->Append(pNewItem);
        }
        break;
    case 'ADCS':
        {
            SInt32 n = apFile->GetChunkSize();
            char* tmpdata = (char*)_alloca(n);
            memset(tmpdata, 0, n);
            apFile->GetChunkData(tmpdata, 0);
            this->cResultScript.SetCompileData(n, tmpdata);
        }
        break;
    case 'RHCS':
        apFile->GetChunkData(cResultScript.GetHeader(), 0);
        cResultScript.GetHeader()->Endian();
        break;
    case 'TDSQ':
        m_fileOffset = apFile->GetOffset();
        apFile->GetChunkData(&m_Data, 1);
        break;
    }
    return true;
}

// GLOBAL PC1.2.1 0x00B362FC XB1.2.1 ? PC1.2 0x00B362FC PC1.1 0x00AF47C4 PC1.0 0x00ADBD6C XB1.0 ?. Name src: OR PDB
TESQuestStageItem* pCurrentItem;
// Text of the last displayed log entry.
// INIT PC1.2.1 0x009E3CE0 XB1.2.1 0x829E5670 PC1.2 0x009E3A00 PC1.1 0x009B0FD0 PC1.0 0x009A3FB0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C230 XB1.2.1 0x82A197B0 PC1.2 0x00A1BF50 PC1.1 0x009F2200 PC1.0 0x009E0B80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36300 XB1.2.1 ? PC1.2 0x00B36300 PC1.1 0x00AF4800 PC1.0 0x00ADBDA8 XB1.0 ?. Name src: OR PDB
static BSStringT<char> cLogEntry;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052AF40 XB1.2.1 0x8227D9D8 PC1.2 0x0052AC70 PC1.1 0x0051FB50 PC1.0 0x0051FF70 XB1.0 ?.
char* TESQuestStageItem::GetLogEntry(TESForm* apOwner)
{
#ifdef VIBLIVION_OBSE
    if (const char* ptext = OBSEHooks::QuestStageText(this))    // SetStageText
        return (char*)ptext;
#endif
    if (apOwner)
    {
        if (this != pCurrentItem)
        {
            pCurrentItem = this;
            cLogEntry.Set(0, 0);
            TESFile* pFile = apOwner->GetFile(-1);
            if (!pFile || !m_fileOffset)
                return 0;
            TESFile* source = pFile->GetThreadSafeFile();
            if (!source->SetOffset(m_fileOffset))
            {
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESQuestStage.cpp", 743);
                return 0;
            }
            ENUM_FORM_ID eForm = source->GetTESForm();
            if ((UInt8)eForm != formEnumString[apOwner->GetFormType()].cFormID)
            {
                BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESQuestStage.cpp", 749);
                return 0;
            }
            bool bFound = false;
            UInt8 stageCount = 0;
            UInt32 chunkid = source->GetTESChunk();
            while (chunkid)
            {
                switch (chunkid)
                {
                case 'MANC':
                    if (bFound)
                    {
                        UInt32 isize = source->GetChunkSize();
                        char* pMessage = (char*)_alloca(isize);
                        source->GetChunkData(pMessage, isize);
                        cLogEntry.Set(pMessage, 0);
                    }
                    break;
                case 'TDSQ':
                    if (stageCount == this->ucIndex)
                        bFound = true;
                    stageCount++;
                    break;
                }
                if (cLogEntry.m_data)
                    return cLogEntry.m_data;
                if (!source->NextChunk())
                    break;
                chunkid = source->GetTESChunk();
            }
        }
        if (cLogEntry.m_data)
            return cLogEntry.m_data;
    }
    return 0;
}

// FUNCTION PC1.2.1 0x0052AD40 XB1.2.1 0x8227D4F0 PC1.2 0x0052AA70 PC1.1 0x0051FAB0 PC1.0 0x0051FED0 XB1.0 ?.
TESQuestStageItem::~TESQuestStageItem()
{
    pCurrentItem = 0;
    cLogEntry.Free();
    if (m_pLogDate)
        delete this->m_pLogDate;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void TESQuestStage::Save()
{
}


// FUNCTION PC1.2.1 0x0052AC20 XB1.2.1 ? PC1.2 0x0052A950 PC1.1 0x0051F960 PC1.0 0x0051FD80 XB1.0 ?.
TESQuestStage::TESQuestStage()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // 1.0/1.1 rely on the list ctor alone
    listStageItems.m_item = 0;
    listStageItems.m_pkNext = 0;
#endif
}
