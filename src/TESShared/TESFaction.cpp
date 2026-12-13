// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESFaction.cpp).
#include <malloc.h>
#include <string.h>
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/DiskLayout.h"

// FUNCTION PC1.2.1 0x0051FCD0 XB1.2.1 ? PC1.2 0x0051FF10 PC1.1 0x00514BA0 PC1.0 0x00515120 XB1.0 ?.
TESFaction::~TESFaction()
{
    ClearRankDataList();
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x0051FD70 XB1.2.1 0x8226E9F8 PC1.2 0x0051FFB0 PC1.1 0x00514C30 PC1.0 0x005151B0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051F090 XB1.2.1 0x8226EA90 PC1.2 0x0051F2E0 PC1.1 0x00513F00 PC1.0 0x00514480 XB1.0 ?.
void TESFaction::InitializeData()
{
    data.cFlags = 0;
    fCrimeGoldMult = 1.0f;
    TESForm::InitializeData();
}

// FUNCTION PC1.2.1 0x0051F820 XB1.2.1 0x8226E938 PC1.2 0x0051FA60 PC1.1 0x005146F0 PC1.0 0x00514C70 XB1.0 ?.
TESFaction::TESFaction()
{
    memset(&data, 0, sizeof(data));
    fCrimeGoldMult = 1.0f;
    TESForm::InitializeData();
    SetFormType(FACT_ID);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051FCC0 XB1.2.1 0x8226EAA8 PC1.2 0x0051FF00 PC1.1 0x00514B90 PC1.0 0x00515110 XB1.0 ?.
void TESFaction::ClearData()
{
    ClearRankDataList();
    TESForm::ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051FB00 XB1.2.1 0x8226EAE0 PC1.2 0x0051FD40 PC1.1 0x005149C0 PC1.0 0x00514F40 XB1.0 ?.
void TESFaction::ClearRankDataList()
{
    while (!m_rankDataList.IsEmpty())
    {
        RANK_DATA* rankData = m_rankDataList.m_item;
        delete rankData;
        if (m_rankDataList.m_pkNext)
        {
            BSSimpleList<RANK_DATA*>* pkNext = m_rankDataList.m_pkNext;
            m_rankDataList.m_pkNext = pkNext->m_pkNext;
            m_rankDataList.m_item = pkNext->m_item;
            delete pkNext;
        }
        else
            m_rankDataList.m_item = 0;
    }
}

// FUNCTION PC1.2.1 0x0051F570 XB1.2.1 ? PC1.2 0x0051F7B0 PC1.1 0x005145F0 PC1.0 0x00514B70 XB1.0 ?.
RANK_DATA::RANK_DATA()
{
}

// FUNCTION PC1.2.1 0x0051F2D0 XB1.2.1 ? PC1.2 0x0051F510 PC1.1 0x00514580 PC1.0 0x00514B00 XB1.0 ?.
RANK_DATA::~RANK_DATA()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051F350 XB1.2.1 ? PC1.2 0x0051F590 PC1.1 0x00514560 PC1.0 0x00514AE0 XB1.0 ?.
const char* TESFaction::GetRankName(SInt32 aiRank, SEX aiSex)
{
    return GetRankName(aiSex, GetRankData(aiRank));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051F210 XB1.2.1 0x8226EC20 PC1.2 0x0051F450 PC1.1 0x005140A0 PC1.0 0x00514620 XB1.0 ?.
const char* TESFaction::GetRankName(SEX aiSex, RANK_DATA* apRankData)
{
    const char* pcName = "DUMMY";
    if (apRankData)
    {
        switch (aiSex)
        {
        case SEX_FEMALE:
            if (apRankData->cFemaleRankTitle.Length())
            {
                pcName = apRankData->cFemaleRankTitle.m_data;
                break;
            }
        case SEX_MALE:
            if (apRankData->cMaleRankTitle.Length())
                pcName = apRankData->cMaleRankTitle.m_data;
            break;
        }
    }
    return pcName;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051F370 XB1.2.1 ? PC1.2 0x0051F5B0 PC1.1 0x00514120 PC1.0 0x005146A0 XB1.0 ?.
const char* TESFaction::GetRankInsignia(SInt32 aiRank)
{
    RANK_DATA* pData = GetRankData(aiRank);
    if (pData && pData->TextureInsignia.GetTextureNameLength())
    {
        const char* pPath = pData->TextureInsignia.GetTextureName();
        return pPath;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051F1D0 XB1.2.1 ? PC1.2 0x0051F410 PC1.1 0x00514060 PC1.0 0x005145E0 XB1.0 ?.
RANK_DATA* TESFaction::GetRankData(SInt32 aiRank)
{
    SInt32 iIndex = 0;
    RANK_DATA* pRank = 0;
    for (BSSimpleList<RANK_DATA*>* pNode = &m_rankDataList; pNode; pNode = pNode->m_pkNext, ++iIndex)
    {
        if (pNode->IsEmpty())
            break;
        if (pRank)
            break;
        if (iIndex == aiRank)
            pRank = pNode->m_item;
    }
    return pRank;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051F3C0 XB1.2.1 0x8226ECE8 PC1.2 0x0051F600 PC1.1 0x00514170 PC1.0 0x005146F0 XB1.0 ?.
void TESFaction::Save()
{
    StartForm();
    TESFullName::Save();
    TESReactionForm::Save();
    SaveData(&data.cFlags, 1);
    AddChunk(CNAM_ID, &fCrimeGoldMult, 4);
    SInt32 iRank = 0;
    for (BSSimpleList<RANK_DATA*>* pRankList = &m_rankDataList; pRankList; pRankList = pRankList->m_pkNext)
    {
        if (pRankList->IsEmpty())
            break;
        RANK_DATA* pdata = pRankList->m_item;
        AddChunk(RNAM_ID, &iRank, 4);
        if (pdata->cMaleRankTitle.Length())
            AddChunk(MNAM_ID, pdata->cMaleRankTitle.m_data, pdata->cMaleRankTitle.Length() + 1);
        if (pdata->cFemaleRankTitle.Length())
            AddChunk(FNAM_ID, pdata->cFemaleRankTitle.m_data, pdata->cFemaleRankTitle.Length() + 1);
        if (pdata->TextureInsignia.GetTextureNameLength())
            AddChunk(INAM_ID, pdata->TextureInsignia.GetTextureName(), pdata->TextureInsignia.GetTextureNameLength() + 1);
        iRank++;
    }
    CloseForm();
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float TESFaction_CrimeGoldMult(TESFaction* apFaction)
{
    return apFaction->GetCrimeGoldMultiplier();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051F8C0 XB1.2.1 0x8226EF48 PC1.2 0x0051FB00 PC1.1 0x00514790 PC1.0 0x00514D10 XB1.0 ?.
bool TESFaction::Load(TESFile* apFile)
{
    RANK_DATA* pRankData = 0;
    LoadForm(apFile);
    do
    {
        switch ((SInt32)apFile->GetTESChunk())
        {
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'ATAD':
            LoadData(apFile, &data.cFlags, 1);
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'MANC':
            apFile->GetChunkData(fCrimeGoldMult);
            break;
        case 'MANX':
            {
                GROUP_REACTION* pdata = new GROUP_REACTION;
#ifdef VIBLIVION  // file layout: form ID, reaction
                {
                    UInt32 auiDisk[2] = { 0, 0 };
                    apFile->GetChunkData(auiDisk, 8);
                    pdata->pForm = (TESForm*)(uintptr_t)auiDisk[0];
                    pdata->iReaction = (SInt32)auiDisk[1];
                }
#else
                apFile->GetChunkData(pdata, sizeof(GROUP_REACTION));
#endif
                m_reactionList.Append(pdata);
            }
            break;
        case 'MANR':
            pRankData = new RANK_DATA;
            m_rankDataList.Append(pRankData);
            break;
        case 'MANM':
            if (pRankData)
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0);
                pRankData->cMaleRankTitle.Set(pMessage, 0);
            }
            break;
        case 'MANF':
            if (pRankData)
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0);
                pRankData->cFemaleRankTitle.Set(pMessage, 0);
            }
            break;
        case 'MANI':
            if (pRankData)
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0);
                pRankData->TextureInsignia.SetTextureName(pMessage);
            }
            break;
        }
    } while (apFile->NextChunk());
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float TESFaction::GetCrimeGoldMultiplier()
{
    return fCrimeGoldMult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051F290 XB1.2.1 0x8226F288 PC1.2 0x0051F4D0 PC1.1 0x00513F10 PC1.0 0x00514490 XB1.0 ?.
void TESFaction::InitItem()
{
    if (!GetInitialized())
    {
        TESReactionForm::InitItem(this);
        SetInitialized(1);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051F5E0 XB1.2.1 0x8226F2D8 PC1.2 0x0051F820 PC1.1 0x00514310 PC1.0 0x00514890 XB1.0 ?.
bool TESFaction::Compare(TESForm* apCompare)
{
    TESFaction* pComp = dynamic_cast<TESFaction*>(apCompare);
    if (!pComp)
        return true;
    if (CompareAllComponents(pComp))
        return true;
    if (memcmp(&data, &pComp->data, 1))
        return true;
    if (fCrimeGoldMult != pComp->fCrimeGoldMult)
        return true;
    BSSimpleList<RANK_DATA*>* pRankList = &m_rankDataList;
    BSSimpleList<RANK_DATA*>* pCompRankList = &pComp->m_rankDataList;
    while (pRankList && !pRankList->IsEmpty())
    {
        if (!pCompRankList)
            return true;
        if (!pCompRankList->GetItem())
            return true;
        RANK_DATA* pdata = pRankList->m_item;
        RANK_DATA* pcompdata = pCompRankList->m_item;
        if (pdata->cMaleRankTitle.Length() || pcompdata->cMaleRankTitle.Length())
        {
            if (pdata->cMaleRankTitle.Length() != pcompdata->cMaleRankTitle.Length())
                return true;
            if (pdata->cMaleRankTitle.Compare(pcompdata->cMaleRankTitle.String(), false))
                return true;
        }
        if (pdata->cFemaleRankTitle.Length() || pcompdata->cFemaleRankTitle.Length())
        {
            if (pdata->cFemaleRankTitle.Length() != pcompdata->cFemaleRankTitle.Length())
                return true;
            if (pdata->cFemaleRankTitle.Compare(pcompdata->cFemaleRankTitle.String(), false))
                return true;
        }
        if (pdata->TextureInsignia.CompareComponent(&pcompdata->TextureInsignia))
            return true;
        pRankList = pRankList->m_pkNext;
        pCompRankList = pCompRankList->m_pkNext;
    }
    if (pCompRankList && !pCompRankList->IsEmpty())
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051FB50 XB1.2.1 0x8226F638 PC1.2 0x0051FD90 PC1.1 0x00514A20 PC1.0 0x00514FA0 XB1.0 ?.
void TESFaction::Copy(TESForm* apCopy)
{
    TESFaction* faction = dynamic_cast<TESFaction*>(apCopy);
    if (!faction)
        return;
    CopyAllComponents(apCopy);
    data = *faction->GetData();
    fCrimeGoldMult = TESFaction_CrimeGoldMult(faction);
    ClearRankDataList();
    faction = (TESFaction*)&faction->m_rankDataList;
    BSSimpleList<RANK_DATA*>* pRankList = &this->m_rankDataList;
    for (; faction && (((BSSimpleList<RANK_DATA*>*)faction)->m_pkNext || ((BSSimpleList<RANK_DATA*>*)faction)->m_item);
         faction = (TESFaction*)((BSSimpleList<RANK_DATA*>*)faction)->m_pkNext)
    {
        BSSimpleList<RANK_DATA*>* pCopyRankList = (BSSimpleList<RANK_DATA*>*)faction;
        RANK_DATA* pdata = new RANK_DATA;
        pdata->cMaleRankTitle = pCopyRankList->m_item->cMaleRankTitle;
        pdata->cFemaleRankTitle = pCopyRankList->m_item->cFemaleRankTitle;
        pdata->TextureInsignia.CopyComponent(&pCopyRankList->m_item->TextureInsignia);
        BSSimpleList<RANK_DATA*>* last = pRankList;
        while (last->m_pkNext)
            last = last->m_pkNext;
        if (last->m_item)
            last->m_pkNext = new BSSimpleList<RANK_DATA*>(pdata);
        else
            last->m_item = pdata;
        if (pRankList->m_pkNext)
            pRankList = pRankList->m_pkNext;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051F0B0 XB1.2.1 ? PC1.2 0x0051F2F0 PC1.1 0x00513F40 PC1.0 0x005144C0 XB1.0 ?.
SInt32 TESFaction::GetFactionReaction(TESFaction* pFaction)
{
    return GetReaction(pFaction);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051F0C0 XB1.2.1 ? PC1.2 0x0051F300 PC1.1 0x00513F50 PC1.0 0x005144D0 XB1.0 ?.
void TESFaction::SetFactionReaction(TESFaction* pFaction, SInt32 reaction)
{
    SetReaction(pFaction, reaction);
    AddChange(CHANGE_FACTION_REACTIONS);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051F0F0 XB1.2.1 ? PC1.2 0x0051F330 PC1.1 0x00513F80 PC1.0 0x00514500 XB1.0 ?.
void TESFaction::ModFactionReaction(TESFaction* pFaction, SInt32 reaction)
{
    ModReaction(pFaction, reaction);
    AddChange(CHANGE_FACTION_REACTIONS);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051F760 XB1.2.1 0x8226F7C0 PC1.2 0x0051F9A0 PC1.1 0x00514650 PC1.0 0x00514BD0 XB1.0 ?.
SInt32 TESFaction::AddRankData()
{
    SInt32 iindex = 0;
    RANK_DATA* pdata = new RANK_DATA;
    BSSimpleList<RANK_DATA*>* plastlist = 0;
    BSSimpleList<RANK_DATA*>* plist = &m_rankDataList;
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        plastlist = plist;
        iindex++;
        plist = plist->m_pkNext;
    }
    if (plastlist)
        plastlist->Append(pdata);
    else
        this->m_rankDataList.AddHead(pdata);
    return iindex;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051F120 XB1.2.1 0x8226F8B0 PC1.2 0x0051F360 PC1.1 0x00513FB0 PC1.0 0x00514530 XB1.0 ?.
UInt16 TESFaction::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = TESForm::GetSaveSize(aiFlags);
    isize += TESReactionForm::GetSaveSize(aiFlags);
    if (aiFlags & CHANGE_FACTION_FLAGS)
        isize++;
    return isize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051F160 XB1.2.1 0x8226F938 PC1.2 0x0051F3A0 PC1.1 0x00513FE0 PC1.0 0x00514560 XB1.0 ?.
void TESFaction::SaveGame(UInt32 aiFlags)
{
    TESForm::SaveGame(aiFlags);
    TESReactionForm::SaveGame(aiFlags);
    if (aiFlags & CHANGE_FACTION_FLAGS)
        SaveGameData(&data.cFlags, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051F190 XB1.2.1 0x8226F9A8 PC1.2 0x0051F3D0 PC1.1 0x00514010 PC1.0 0x00514590 XB1.0 ?.
void TESFaction::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    TESForm::LoadGame(aiFlags, aiCurrentFlags);
    TESReactionForm::LoadGame(aiFlags, aiCurrentFlags);
    if (aiFlags & CHANGE_FACTION_FLAGS)
        LoadGameData(&data.cFlags, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051F2C0 XB1.2.1 0x8226FA20 PC1.2 0x0051F500 PC1.1 0x00514050 PC1.0 0x005145D0 XB1.0 ?.
void TESFaction::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    TESReactionForm::InitLoadGame(aiFlags, aiOldFlags);
}
