// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESQuest.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include <intrin.h>
#include <malloc.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/BSScissorTriShape.h"
#include "TESShared/GridCell.h"
#include "TESShared/MapMarkerData.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TES.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESWorldSpace.h"
#include <time.h>
#include "Types.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif

// INIT PC1.2.1 0x009E3C80 XB1.2.1 0x829E5630 PC1.2 0x009E39A0 PC1.1 0x009B0E50 PC1.0 0x009A3E30 XB1.0 ?.
// DEST PC1.2.1 0x00A1C200 XB1.2.1 0x82A197A0 PC1.2 0x00A1BF20 PC1.1 0x009F21F0 PC1.0 0x009E0B70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B10CA0 XB1.2.1 ? PC1.2 0x00B10CA0 PC1.1 0x00AF479C PC1.0 0x00ADBD44 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bActivateAllQuestScripts("bActivateAllQuestScripts:General", false);

// FUNCTION PC1.2.1 0x0052AC00 XB1.2.1 0x8227BB50 PC1.2 0x0052A930 PC1.1 0x0051F710 PC1.0 0x0051FB30 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052A500 XB1.2.1 0x8227BC18 PC1.2 0x0052A230 PC1.1 0x0051E350 PC1.0 0x0051E770 XB1.0 ?.
void TESQuest::InitializeData()
{
    SetEnabled(true);
    cCurrentStage = 0;
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052A520 XB1.2.1 0x8227BC70 PC1.2 0x0052A250 PC1.1 0x0051F080 PC1.0 0x0051F4A0 XB1.0 ?.
void TESQuest::ClearData()
{
    objConditions.ClearAllConditionItems();
    ClearStageList();
    ClearTargetList();
    if (pScriptLocals)
    {
        delete this->pScriptLocals;
        pScriptLocals = 0;
    }
    TESForm::ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00529920 XB1.2.1 0x8227C0B8 PC1.2 0x00529650 PC1.1 0x0051E4E0 PC1.0 0x0051E900 XB1.0 ?.
void TESQuest::Save()
{
    StartForm();
    TESScriptableForm::Save();
    TESFullName::Save();
    TESTexture::Save(ICON_ID);
    SaveData(&data.ucFlags, 2);
    TESCondition* conditionList = &objConditions;
    if (conditionList)
        conditionList->Save();
    for (BSSimpleList<TESQuestStage*>* pList = &m_listStages; pList && (!pList->IsEmpty()); pList = pList->m_pkNext)
        pList->m_item->Save();
    for (BSSimpleList<TESQuestTarget*>* pList = &m_listTargets; pList && (!pList->IsEmpty()); pList = pList->m_pkNext)
        pList->m_item->Save();
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052A960 XB1.2.1 0x8227CA68 PC1.2 0x0052A690 PC1.1 0x0051F4A0 PC1.0 0x0051F8C0 XB1.0 ?.
bool TESQuest::SetFormEditorID(const char* apEditorID)
{
    char* pEditorID = (char*)_alloca(strlen(apEditorID) + 1);
    strcpy(pEditorID, apEditorID);
    if (!cFormEditorID.CompareI(pEditorID))
        return false;
    this->cFormEditorID.Set(pEditorID, 0);
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052A470 XB1.2.1 0x8227D3D8 PC1.2 0x0052A1A0 PC1.1 0x0051EFF0 PC1.0 0x0051F410 XB1.0 ?.
void TESQuest::Revert(UInt32 aiFlags)
{
    TESForm::Revert(aiFlags);
    if (aiFlags & CHANGE_QUEST_STAGES)
    {
        for (BSSimpleList<TESQuestStage*>* pstages = &m_listStages; pstages; pstages = pstages->m_pkNext)
        {
            TESQuestStage* pstage = pstages->m_item;
            if (!pstage)
                continue;
            pstage->SetDone(false);
            for (BSSimpleList<TESQuestStageItem*>* pstageitems = pstage->GetStageItemList(); pstageitems; pstageitems = pstageitems->m_pkNext)
            {
                TESQuestStageItem* pstageitem = pstageitems->m_item;
                Date* pdate = pstageitem ? pstageitem->GetLogDate() : 0;
                if (pdate)
                {
                    pstageitem->SetLogDate(0);
                    delete pdate;
                }
            }
        }
        cCurrentStage = 0;
    }
    if ((aiFlags & CHANGE_QUEST_SCRIPT) && pScriptLocals)
        this->pScriptLocals->Revert();
}

// Set while a new game is being started.

// FUNCTION PC1.2.1 0x0052AA00 XB1.2.1 0x8227BA70 PC1.2 0x0052A730 PC1.1 0x0051F630 PC1.0 0x0051FA50 XB1.0 ?.
TESQuest::TESQuest()
{
    SetFormType(QUST_ID);
    pScriptLocals = 0;
    InitializeData();
}

// FUNCTION PC1.2.1 0x0052AB00 XB1.2.1 ? PC1.2 0x0052A830 PC1.1 0x0051F530 PC1.0 0x0051F950 XB1.0 ?.
TESQuest::~TESQuest()
{
    objConditions.ClearAllConditionItems();
    ClearStageList();
    ClearTargetList();
    if (pScriptLocals)
    {
        delete this->pScriptLocals;
        pScriptLocals = 0;
    }
    TESForm::ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00529760 XB1.2.1 ? PC1.2 0x00529490 PC1.1 0x0051E370 PC1.0 0x0051E790 XB1.0 ?.
void TESQuest::ClearStageList()
{
    for (BSSimpleList<TESQuestStage*>* node = &m_listStages; node && !node->IsEmpty(); )
    {
        delete node->m_item;
        BSSimpleList<TESQuestStage*>* next = node->m_pkNext;
        if (next)
        {
            node->m_pkNext = next->m_pkNext;
            node->m_item = next->m_item;
            delete next;
        }
        else
            node->m_item = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005297C0 XB1.2.1 ? PC1.2 0x005294F0 PC1.1 0x0051E3D0 PC1.0 0x0051E7F0 XB1.0 ?.
void TESQuest::ClearTargetList()
{
    for (BSSimpleList<TESQuestTarget*>* node = &m_listTargets; node && !node->IsEmpty(); )
    {
        delete node->m_item;
        BSSimpleList<TESQuestTarget*>* next = node->m_pkNext;
        if (next)
        {
            node->m_pkNext = next->m_pkNext;
            node->m_item = next->m_item;
            delete next;
        }
        else
            node->m_item = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00529820 XB1.2.1 ? PC1.2 0x00529550 PC1.1 0x0051E2C0 PC1.0 0x0051E6E0 XB1.0 ?.
void TESQuest::SetEnabled(bool abEnabled)
{
    UInt8& rFlags = data.ucFlags;
    if (abEnabled)
        rFlags |= 1;
    else
        rFlags &= ~1;
    AddChange(CHANGE_QUEST_FLAGS);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00529840 XB1.2.1 ? PC1.2 0x00529570 PC1.1 0x0051E2F0 PC1.0 0x0051E710 XB1.0 ?.
void TESQuest::SetCompleted(bool abCompleted)
{
    if (abCompleted)
    {
        data.ucFlags |= 2;
#ifdef VIBLIVION_OBSE
        OBSEHooks::QuestComplete(this);  // OBSE's OnQuestComplete event
#endif
    }
    else
        data.ucFlags &= ~2;
    AddChange(CHANGE_QUEST_FLAGS);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00529860 XB1.2.1 0x8227BE30 PC1.2 0x00529590 PC1.1 0x0051E430 PC1.0 0x0051E850 XB1.0 ?.
void TESQuest::InitItem()
{
    if (GetInitialized())
        return;
    TESScriptableForm::InitItem(this);
    if (GetFormScript())
    {
        pScriptLocals = this->GetFormScript()->CloneLocals();
        if (this->pScriptLocals)
            ForceChange(0x8000000);
        if (bActivateAllQuestScripts.uValue.b)
        {
            UInt8* pFlags = &data.ucFlags;
            *pFlags |= 1;
            AddChange(CHANGE_QUEST_FLAGS);
        }
    }
    TESCondition* conditionList = &objConditions;
    if (conditionList)
        conditionList->InitItem(this);
    for (BSSimpleList<TESQuestStage*>* pList = &m_listStages; pList && (!pList->IsEmpty()); pList = pList->m_pkNext)
        pList->m_item->InitItem(this);
    for (BSSimpleList<TESQuestTarget*>* pList = &m_listTargets; pList && (!pList->IsEmpty()); pList = pList->m_pkNext)
        pList->m_item->InitItem(this);
    SetInitialized(1);
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052A570 XB1.2.1 0x8227C1E0 PC1.2 0x0052A2A0 PC1.1 0x0051F0D0 PC1.0 0x0051F4F0 XB1.0 ?.
bool TESQuest::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != QUST_ID)
        return false;
    TESQuestStage* pNewStage = 0;
    TESQuestStageItem* pNewStageItem = 0;
    TESQuestTarget* pNewTarget = 0;
    LoadForm(apFile);
    SetInitialized(0);
    UInt8 ucStageItemIndex = 0;
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'ATAD':
            LoadData(apFile, &data.ucFlags, 2);
            break;
        case 'ATSQ':
            pNewStage = 0;
            pNewStageItem = 0;
            pNewTarget = new TESQuestTarget;
            pNewTarget->Load(apFile);
            GetTargetList()->Append(pNewTarget);
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'IRCS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                TESScriptableForm::pFormScript = (Script*)(uintptr_t)tempint;
                TESScriptableForm::InitItem(this);
            }
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'MANC':
            if (pNewStageItem)
                pNewStageItem->m_bHasLogEntry = 1;
            break;
        case 'ADCS':
        case 'ORCS':
        case 'RHCS':
            if (pNewStageItem)
                pNewStageItem->Load(apFile);
            break;
        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
            break;
        case 'XDNI':
            pNewStage = new TESQuestStage;
            pNewStage->Load(apFile);
            GetStageList()->Append(pNewStage);
            break;
        case 'TDSQ':
            if (pNewStage)
            {
                pNewStageItem = new TESQuestStageItem;
                pNewStageItem->Load(apFile);
                pNewStageItem->SetIndex(ucStageItemIndex++);
                pNewStage->GetStageItemList()->Append(pNewStageItem);
            }
            break;
        case 'ADTC':
        case 'TDTC':
            if (pNewStageItem)
                pNewStageItem->GetConditions()->Load(apFile);
            else if (pNewTarget)
                pNewTarget->GetConditions()->Load(apFile);
            else
                this->objConditions.Load(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Stage of a quest by index, or null.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline TESQuestStage* FindStage(TESQuest* quest, UInt8 index)
{
    for (BSSimpleList<TESQuestStage*>* node = quest->GetStageList(); node; node = node->m_pkNext)
    {
        TESQuestStage* stage = node->m_item;
        if (stage && stage->GetIndex() == index)
            return stage;
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005299B0 XB1.2.1 0x8227C650 PC1.2 0x005296E0 PC1.1 0x0051E570 PC1.0 0x0051E990 XB1.0 ?.
bool TESQuest::ValidateTargetList(BSSimpleList<TESQuestTarget*>* apListToValidate)
{
    BSSimpleList<TESQuestTarget*>* pSuppliedList = apListToValidate;
    TESQuestTarget* ptarget;
    BSSimpleList<TESQuestTarget*>* pMasterList = &m_listTargets;
    if (pSuppliedList)
    {
        for (; pMasterList; pMasterList = pMasterList->m_pkNext)
        {
            ptarget = pMasterList->m_item;
            if (ptarget && ptarget->GetConditions()->IsTrue(pPlayer, 0))
            {
                if (!pSuppliedList || !pSuppliedList->GetItem() || pSuppliedList->m_item != ptarget)
                    return false;
                pSuppliedList = pSuppliedList->m_pkNext;
            }
        }
        if (pSuppliedList && (!pSuppliedList->IsEmpty()))
            return false;
    }
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00529A20 XB1.2.1 0x8227C728 PC1.2 0x00529750 PC1.1 0x0051E5E0 PC1.0 0x0051EA00 XB1.0 ?.
void TESQuest::UpdateCurrentTargetList(BSSimpleList<TESQuestTarget*>* apListToFill)
{
    if (!apListToFill)
        return;
    apListToFill->RemoveAll();
    if (data.ucFlags & 2)
        return;
    for (BSSimpleList<TESQuestTarget*>* pMasterList = &m_listTargets; pMasterList; )
    {
        if (!pMasterList->GetItem())
            break;
        TESQuestTarget* pTarget = pMasterList->m_item;
        pMasterList = pMasterList->m_pkNext;
        if (pTarget->GetConditions()->IsTrue(pPlayer, 0))
        {
            TESObjectREFR* pClosestDoor = pPlayer->GetTrackingReference(pTarget);
            pTarget->SetClosestLoadDoor(pClosestDoor != pTarget->GetReference(false) ? pClosestDoor : 0);
            apListToFill->Append(pTarget);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00529AA0 XB1.2.1 ? PC1.2 0x005297D0 PC1.1 0x0051E320 PC1.0 0x0051E740 XB1.0 ?.
void TESQuest::RunScript()
{
    if (GetFormScript())
        this->GetFormScript()->Run(0, pScriptLocals, 0, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00529AC0 XB1.2.1 0x8227C7F0 PC1.2 0x005297F0 PC1.1 0x0051E660 PC1.0 0x0051EA80 XB1.0 ?.
bool TESQuest::SetStageDone(UInt8 aucIndex)
{
    UInt8 cStage = (UInt8)aucIndex;
    for (BSSimpleList<TESQuestStage*>* pList = &m_listStages; pList; pList = pList->m_pkNext)
    {
        if (pList->IsEmpty())
            break;
        if (pList->m_item->m_Data.ucIndex == cStage)
        {
            if (!GetCompleted() || GetAllowRepeatStages())
            {
                UInt8& rFlags = data.ucFlags;
                rFlags |= 1;
                AddChange(CHANGE_QUEST_FLAGS);
            }
            if (cStage > cCurrentStage)
                this->cCurrentStage = cStage;
            pList->m_item->SetDone(this);
            AddChange(CHANGE_QUEST_STAGES);
            return true;
        }
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00529B30 XB1.2.1 ? PC1.2 0x00529860 PC1.1 0x0051E6D0 PC1.0 0x0051EAF0 XB1.0 ?.
bool TESQuest::IsStageDone(UInt8 aucIndex)
{
    for (BSSimpleList<TESQuestStage*>* pList = &m_listStages; pList; pList = pList->m_pkNext)
    {
        if (pList->IsEmpty())
            break;
        if (pList->m_item->m_Data.ucIndex == aucIndex)
            return pList->m_item->GetDone();
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00529750 XB1.2.1 ? PC1.2 0x00529480 PC1.1 0x0051E340 PC1.0 0x0051E760 XB1.0 ?.
UInt32 TESQuest::GetCurrentStage()
{
    return cCurrentStage;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00529BB0 XB1.2.1 ? PC1.2 0x005298E0 PC1.1 0x0051E750 PC1.0 0x0051EB70 XB1.0 ?.
TESQuestStage* TESQuest::GetStage(UInt8 acIndex)
{
    for (BSSimpleList<TESQuestStage*>* pstages = &m_listStages; pstages; pstages = pstages->m_pkNext)
    {
        TESQuestStage* pstage = pstages->m_item;
        if (pstage && pstage->m_Data.ucIndex == acIndex)
            return pstage;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00529B70 XB1.2.1 ? PC1.2 0x005298A0 PC1.1 0x0051E710 PC1.0 0x0051EB30 XB1.0 ?.
void TESQuest::FindCurrentStage()
{
    UInt8 maxIndex = 0;
    for (BSSimpleList<TESQuestStage*>* node = &m_listStages; node && (node->m_pkNext || node->m_item); node = node->m_pkNext)
    {
        TESQuestStage* stage = node->m_item;
        if (stage->GetDone() && stage->GetIndex() > maxIndex)
            maxIndex = stage->m_Data.ucIndex;
    }
    if (maxIndex > cCurrentStage)
        this->cCurrentStage = maxIndex;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00529BE0 XB1.2.1 0x8227CB58 PC1.2 0x00529910 PC1.1 0x0051E780 PC1.0 0x0051EBA0 XB1.0 ?.
UInt16 TESQuest::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = TESForm::GetSaveSize(aiFlags);
    UInt16 base = isize;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    if (aiFlags & CHANGE_QUEST_FLAGS)
        isize += 1;
    if (aiFlags & CHANGE_QUEST_STAGES)
    {
        BSSimpleList<TESQuestStage*>* pstages = &m_listStages;
        isize += 1;
        for (; pstages; pstages = pstages->m_pkNext)
        {
            if (pstages->m_item)
            {
                isize += 2;
                TESQuestStage* pstage = pstages->m_item;
                UInt32 count = pstage->GetStageItemList()->ItemsInList();
                isize += count * 5 + 1;
            }
        }
    }
    if (aiFlags & CHANGE_QUEST_SCRIPT)
        isize += pScriptLocals->GetSaveSize();
    LOG_SAVE_SIZE(isize - base, OBLIVION_SRC_LINE(0xC07, 0xC05, 0xC05), "..\\TES Shared\\TESQuest.cpp");
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00529D20 XB1.2.1 0x8227CCC8 PC1.2 0x00529A50 PC1.1 0x0051E890 PC1.0 0x0051ECB0 XB1.0 ?.
void TESQuest::SaveGame(UInt32 aiFlags)
{
    TESForm::SaveGame(aiFlags);
    SAVE_BLOCK_BEGIN_LOG();
    if (aiFlags & CHANGE_QUEST_FLAGS)
    {
        UInt8 cflags = data.ucFlags;
        SaveGameData(&cflags, 1);
    }
    if (aiFlags & CHANGE_QUEST_STAGES)
    {
        UInt8 ccount = 0;
        UInt8* pcount = (UInt8*)pSaveLoadGame->GetBufferPointer();
        SaveGameData(&ccount, 1);
        for (BSSimpleList<TESQuestStage*>* pstages = &m_listStages; pstages; pstages = pstages->m_pkNext)
        {
            TESQuestStage* pstage = pstages->GetItem();
            if (pstage)
            {
                UInt8 cindex = pstage->GetIndex();
                bool bdone = pstage->GetDone();
                SaveGameData(&cindex, 1);
                SaveGameData(&bdone, 1);
                UInt8 ccount2 = 0;
                UInt8* pcount2 = (UInt8*)pSaveLoadGame->GetBufferPointer();
                SaveGameData(&ccount2, 1);
                for (BSSimpleList<TESQuestStageItem*>* pstageitems = pstage->GetStageItemList(); pstageitems; pstageitems = pstageitems->m_pkNext)
                {
                    TESQuestStageItem* pstageitem = pstageitems->GetItem();
                    if (pstageitem)
                    {
                        UInt8 cindex2 = pstageitem->GetIndex();
                        Date* pdate = pstageitem->GetLogDate();
                        SaveGameData(&cindex2, 1);
                        if (pdate)
                            pSaveLoadGame->SaveGameData(pdate, 4);
                        else
                        {
                            Date date;
                            pSaveLoadGame->SaveGameData(&date, 4);
                        }
                        ccount2++;
                    }
                }
                *pcount2 = ccount2;
                ccount++;
            }
        }
        *pcount = ccount;
    }
    if (aiFlags & CHANGE_QUEST_SCRIPT)
        pScriptLocals->SaveGame();
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0xC5A, 0xC58, 0xC58), "..\\TES Shared\\TESQuest.cpp");
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00529FF0 XB1.2.1 0x8227CF98 PC1.2 0x00529D20 PC1.1 0x0051EB50 PC1.0 0x0051EF70 XB1.0 ?.
void TESQuest::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    TESForm::LoadGame(aiFlags, aiCurrentFlags);
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0xC66, 0xC64, 0xC64), "..\\TES Shared\\TESQuest.cpp");
    if (aiFlags & CHANGE_QUEST_FLAGS)
    {
        UInt8 cflags;
        LoadGameData(&cflags, 1);
        data.ucFlags = cflags;
    }
    if (aiFlags & CHANGE_QUEST_STAGES)
    {
        UInt8 ccount;
        LoadGameData(&ccount, 1);
        for (SInt32 i = 0; i < ccount; i++)
        {
            // The stage index is read over the second argument.
            UInt8 cindex;
            LoadGameData(&cindex, 1);
            bool bdone;
            LoadGameData(&bdone, 1);
            TESQuestStage* pstage = FindStage(this, cindex);
            if (pstage)
                pstage->SetDone(bdone);
            else
            {
                Warning("Could not find stage %i in quest %s during load.", cindex, GetFormEditorID());
            }
            UInt8 ccount2;
            LoadGameData(&ccount2, 1);
            for (SInt32 j = 0; j < ccount2; j++)
            {
                Date date;
                UInt8 cindex2;
                LoadGameData(&cindex2, 1);
                pSaveLoadGame->LoadGameData(&date, 4);
                if (pstage)
                {
                    TESQuestStageItem* pstageitem = pstage->GetStageItem(cindex2);
                    if (pstageitem)
                    {
                        if (date.GetDate() || date.GetYear())
                        {
                            if (pstageitem->GetLogDate())
                                *pstageitem->m_pLogDate = date;
                            else
                            {
                                Date* pdate = new Date(date);
                                pstageitem->SetLogDate(pdate);
                            }
                        }
                        else if (pstageitem->GetLogDate())
                        {
                            delete pstageitem->GetLogDate();
                            pstageitem->SetLogDate(0);
                        }
                    }
                }
            }
        }
        cCurrentStage = 0;
        FindCurrentStage();
    }
    if (aiFlags & CHANGE_QUEST_SCRIPT)
    {
        if (!pScriptLocals)
        {
            ScriptLocals* plocals = new ScriptLocals;
            plocals->LoadGame();
            delete plocals;
            pSaveLoadGame->QueueRemoveChange(0x8000000);
        }
        else
            this->pScriptLocals->LoadGame();
    }
    LOAD_BLOCK_END(OBLIVION_SRC_LINE(0xCC7, 0xCC5, 0xCC5), "..\\TES Shared\\TESQuest.cpp");
}


// Collects the log entries of the player's quests.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052A8A0 XB1.2.1 0x8227C8F0 PC1.2 0x0052A5D0 PC1.1 0x0051F3E0 PC1.0 0x0051F800 XB1.0 ?.
void TESQuest::GetQuestLog(BSSimpleList<TESQuestStageItem*>* apListToFill, TESQuest* apQuest, bool abShowCompleted, bool abNewestFirst)
{
    if (!apListToFill)
        return;
    apListToFill->RemoveAll();
    BSSimpleList<TESQuest*> foundList;
    BSSimpleList<TESQuestStageItem*>* pList = pPlayer->GetQuestLog();
    while (pList)
    {
        TESQuestStageItem* pItem = (TESQuestStageItem*)pList->m_item;
        if (!pItem)
            break;
        TESQuest* pOwner = (TESQuest*)pItem->GetOwner();
        pList = pList->m_pkNext;
        if (!pOwner)
            continue;
        if (apQuest)
        {
            if (pOwner != apQuest)
                continue;
        }
        else
        {
            if (abShowCompleted != pOwner->GetCompleted())
                continue;
            if (foundList.IsInList(pOwner))
                continue;
            foundList.AddHead(pOwner);
        }
        if (pItem->GetLogDate() && pItem->GetLogEntry(pOwner))
        {
            if (abNewestFirst)
                apListToFill->Append(pItem);
            else
                apListToFill->AddHead(pItem);
        }
    }
    foundList.RemoveAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESQuestStageItem::SetLogDate(Date* aLogDate)
{
    m_pLogDate = aLogDate;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESQuestTarget::SetClosestLoadDoor(TESObjectREFR* a)
{
    m_pClosestLoadDoor = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::QueueRemoveChange(UInt32 aiChange)
{
    m_iQueuedRemoveChanges |= aiChange;
}
