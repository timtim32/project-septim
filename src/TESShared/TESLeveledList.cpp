// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLeveledList.cpp).
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/BSSimpleList.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectTREE.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESLeveledList::SetUseAll(bool abVal)
{
    if (abVal)
        cLLFlags |= 4;
    else
        cLLFlags &= ~4;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifdef VIBLIVION_OBSE
bool TESLeveledList::GetMultCalc()   // out of line: OBSE calls it from other units
#else
inline bool TESLeveledList::GetMultCalc()
#endif
{
    return (cLLFlags & 2) != 0;
}

// FUNCTION PC1.2.1 0x0046CB80 XB1.2.1 ? PC1.2 0x0046CA60 PC1.1 0x00466620 PC1.0 0x00466660 XB1.0 ?.
TESLeveledList::TESLeveledList()
{
    cChanceNone = 0;
    cLLFlags = 0;
}

// FUNCTION PC1.2.1 0x0046CAC0 XB1.2.1 ? PC1.2 0x0046C9C0 PC1.1 0x00466580 PC1.0 0x004665D0 XB1.0 ?.
TESLeveledList::~TESLeveledList()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046CAD0 XB1.2.1 0x82195020 PC1.2 0x0046C9D0 PC1.1 0x00466590 PC1.0 0x004665E0 XB1.0 ?.
void TESLeveledList::InitializeDataComponent()
{
    cChanceNone = 0;
    cLLFlags = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046D3C0 XB1.2.1 0x82195030 PC1.2 0x0046D2A0 PC1.1 0x00466DE0 PC1.0 0x00466E20 XB1.0 ?.
void TESLeveledList::ClearDataComponent()
{
    FreeLeveledList();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046CB00 XB1.2.1 ? PC1.2 0x0046CA00 PC1.1 0x004665C0 PC1.0 0x00466600 XB1.0 ?.
bool TESLeveledList::GetCalcAllBelow()
{
    return (cLLFlags & 1) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046CB10 XB1.2.1 ? PC1.2 0x0046CA10 PC1.1 0x004665D0 PC1.0 0x00466610 XB1.0 ?.
void TESLeveledList::SetCalcAllBelow(bool abAllBelow)
{
    if (abAllBelow)
        cLLFlags |= 1;
    else
        cLLFlags &= ~1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046CB30 XB1.2.1 ? PC1.2 0x0046CA30 PC1.1 0x004665F0 PC1.0 0x00466630 XB1.0 ?.
void TESLeveledList::SetMultCalc(bool abVal)
{
    if (abVal)
        cLLFlags |= 2;
    else
        cLLFlags &= ~2;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046CB50 XB1.2.1 ? PC1.2 0x0046CA50 PC1.1 0x00466610 PC1.0 0x00466650 XB1.0 ?.
bool TESLeveledList::GetUseAll()
{
    UInt8 result = cLLFlags;
    result >>= 2;
    result &= 1;
    return result;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046CBA0 XB1.2.1 0x82195038 PC1.2 0x0046CA80 PC1.1 0x00466640 PC1.0 0x00466680 XB1.0 ?.
void TESLeveledList::FreeLeveledList()
{
    for (BSSimpleList<LEVELED_OBJECT*>* pList = &leveledList; pList; )
    {
        LEVELED_OBJECT* pObj = pList->m_item;
        if (pObj)
        {
            delete pObj;
            pList->RemoveHead();
        }
        else
            pList = pList->m_pkNext;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046CBF0 XB1.2.1 0x821950B8 PC1.2 0x0046CAD0 PC1.1 0x00466690 PC1.0 0x004666D0 XB1.0 ?.
LEVELED_OBJECT* TESLeveledList::AddLeveledObject(UInt16 asLevel, UInt16 asCount, TESForm* apForm)
{
    BSSimpleList<LEVELED_OBJECT*>* plastlist = 0;
    BSSimpleList<LEVELED_OBJECT*>* plist;
    plist = &leveledList;
    while (plist)
    {
        LEVELED_OBJECT* pdata = plist->m_item;
        if (pdata)
        {
            if (pdata->sLevel > asLevel)
                break;
            plastlist = plist;
        }
        plist = plist->m_pkNext;
    }
    LEVELED_OBJECT* pdata = new LEVELED_OBJECT;
    pdata->pForm = apForm;
    pdata->sLevel = asLevel;
    pdata->sCount = asCount;
    if (plist)
    {
        plist->AddHead(pdata);
    }
    else
    {
        if (plastlist)
            plastlist->Append(pdata);
        else
            leveledList.Append(pdata);
    }
    return pdata;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046CC70 XB1.2.1 0x82195178 PC1.2 0x0046CB50 PC1.1 0x00466710 PC1.0 0x00466750 XB1.0 ?.
void TESLeveledList::CalculateCurrentForm(UInt16 asLevel, TESForm*& apOutForm, UInt16& asOutCount, bool abRecurse)
{
    apOutForm = 0;
    asOutCount = 0;
    UInt8 chancenone = cChanceNone;
    if (chancenone > 0)
    {
        int rnone = Random();
        if (rnone % 100 < chancenone)
            return;
    }
    int iminlevel = asLevel;
    if (cLLFlags & kFlags_CalcAllBelow)
    {
        SInt32 imaxdiff = GetMaxLevelDifference();
        if (imaxdiff)
            iminlevel = asLevel - imaxdiff;
        else
            iminlevel = -1;
    }
    int ivalidcount = 1;
    int bestLevel = 0;
    BSSimpleList<LEVELED_OBJECT*>* pfirstvalid = 0;
    bool bminreached = false;
    for (BSSimpleList<LEVELED_OBJECT*>* plist = &leveledList; plist; plist = plist->m_pkNext)
    {
        if (!plist->m_item)
            continue;
        int ithislevel = plist->m_item->sLevel;
        if (ithislevel > asLevel)
            break;
        if (ithislevel > bestLevel && (!bestLevel || !bminreached))
        {
            if (ithislevel >= iminlevel)
                bminreached = true;
            ivalidcount = 1;
            pfirstvalid = plist;
            bestLevel = ithislevel;
        }
        else
            ivalidcount++;
    }
    if (!pfirstvalid)
        return;
    int ishift = Random() % ivalidcount;
    BSSimpleList<LEVELED_OBJECT*>* plist = pfirstvalid;
    while (ishift)
    {
        plist = plist->m_pkNext;
        ishift--;
        if (!plist)
            return;
    }
    TESForm* poutform = plist->m_item->pForm;
    UInt16 soutcount = plist->m_item->sCount;
    TESLeveledList* plevlist = dynamic_cast<TESLeveledList*>(poutform);
    if (plevlist && abRecurse)
    {
        TESForm* psubform = 0;
        UInt16 ssubcount = 0;
        plevlist->CalculateCurrentForm(asLevel, psubform, ssubcount, abRecurse);
        poutform = psubform;
        soutcount = ssubcount * soutcount;
    }
    apOutForm = poutform;
    asOutCount = soutcount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046CDE0 XB1.2.1 0x82195370 PC1.2 0x0046CCC0 PC1.1 0x00466860 PC1.0 0x004668A0 XB1.0 ?.
void TESLeveledList::CalculateCurrentFormList(UInt16 asLevel, UInt16 asCount, TESContainer* apOutCont)
{
    if (!apOutCont || !(asCount > 0))
        return;
    UInt32 icalclevel = asLevel;
    if (GetCalcAllBelow())
    {
        UInt16 imaxlevel = 0;
        for (BSSimpleList<LEVELED_OBJECT*>* pllist = &leveledList; pllist; pllist = pllist->m_pkNext)
        {
            if (pllist->IsEmpty())
                break;
            LEVELED_OBJECT* pObj = pllist->m_item;
            if (pObj->sLevel > imaxlevel)
                imaxlevel = pObj->sLevel;
        }
        if (imaxlevel < icalclevel)
            icalclevel = imaxlevel;
    }
    TESContainer tempcont;
    if (GetMultCalc())
    {
        for (int i = 0; i < asCount; i++)
        {
            TESForm* pcalcform = 0;
            UInt16 icalccount = 0;
            CalculateCurrentForm(icalclevel, pcalcform, icalccount, false);
            if (!pcalcform || !icalccount)
                continue;
            if (TESLeveledList* plev = dynamic_cast<TESLeveledList*>(pcalcform))
                plev->CalculateCurrentFormList(asLevel, icalccount, &tempcont);
            else if (TESBoundObject* pcalcobj = dynamic_cast<TESBoundObject*>(pcalcform))
                tempcont.AddObject(pcalcobj, icalccount, false);
        }
    }
    else
    {
        TESForm* pcalcform = 0;
        UInt16 icalccount = 0;
        CalculateCurrentForm(icalclevel, pcalcform, icalccount, false);
        if (pcalcform && icalccount)
        {
            if (TESLeveledList* plev = dynamic_cast<TESLeveledList*>(pcalcform))
                plev->CalculateCurrentFormList(asLevel, icalccount, &tempcont);
            else if (TESBoundObject* pcalcobj = dynamic_cast<TESBoundObject*>(pcalcform))
                tempcont.AddObject(pcalcobj, icalccount, false);
            tempcont.MultiplyContainerCounts(asCount);
        }
    }
    apOutCont->AddContainerContents(&tempcont);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046CFF0 XB1.2.1 0x82195648 PC1.2 0x0046CED0 PC1.1 0x00466A60 PC1.0 0x00466AA0 XB1.0 ?.
void TESLeveledList::Save()
{
    TESForm::AddChunk(LVLD_ID, &cChanceNone, 1);
    TESForm::AddChunk(LVLF_ID, &cLLFlags, 1);
    BSSimpleList<LEVELED_OBJECT*>* pList = &leveledList;
    LEVELED_OBJECT* pdata;
    while (pList && (pdata = pList->m_item) != 0)
    {
        // CLASS Entry. Name src: Gamebryo 2.6.0.0
        LEVELED_OBJECT::ReadWriteData fileLevObj;
        fileLevObj.pForm = pdata->pForm->GetFormID();
        fileLevObj.sLevel = pdata->sLevel;
        fileLevObj.sCount = pdata->sCount;
        TESForm::AddChunk(LVLO_ID, &fileLevObj, sizeof(fileLevObj));
        pList = pList->m_pkNext;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046D070 XB1.2.1 0x821956F0 PC1.2 0x0046CF50 PC1.1 0x00466AE0 PC1.0 0x00466B20 XB1.0 ?.
void TESLeveledList::InitItem(TESForm* apOwner)
{
    BSSimpleList<LEVELED_OBJECT*>* pList = &leveledList;
    TESFile* pownerFile = apOwner ? apOwner->GetFile(-1) : 0;
    for (; pList; )
    {
        LEVELED_OBJECT* pdata = pList->m_item;
        if (!pdata)
            break;
        UInt32 tempint = (UInt32)(uintptr_t)pdata->pForm;
        TESForm::AddCompileIndex(tempint, pownerFile);
        pdata->pForm = TESForm::GetFormByNumericID(tempint);
        if (!pdata->pForm)
        {
            pList->RemoveHead();
            delete pdata;
            if (apOwner)
            {
                if (apOwner->GetFormEditorIDLength())
                    Warning("Unable to find Leveled Object Form (%08X) for owner object \"%s\".", tempint, apOwner->GetFormEditorID());
                else
                    Warning("Unable to find Leveled Object Form (%08X) for owner object (%08X).", tempint, apOwner->GetFormID());
            }
            else
                Warning("Unable to find Leveled Object Form (%08X) for unknown owner.", tempint);
        }
        else
            pList = pList->m_pkNext;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046D1B0 XB1.2.1 0x82195818 PC1.2 0x0046D090 PC1.1 0x00466C10 PC1.0 0x00466C50 XB1.0 ?.
void TESLeveledList::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESLeveledList* pCopy = dynamic_cast<TESLeveledList*>(apCopyFC);
    if (!pCopy)
        return;
    FreeLeveledList();
    BSSimpleList<LEVELED_OBJECT*>* pList = &leveledList;
    BSSimpleList<LEVELED_OBJECT*>* pCopyList = &pCopy->leveledList;
    while (pCopyList && pCopyList->m_item)
    {
        LEVELED_OBJECT* pdata = pCopyList->m_item;
        LEVELED_OBJECT* pcopydata = new LEVELED_OBJECT;
        pcopydata->pForm = pdata->pForm;
        pcopydata->sLevel = pdata->sLevel;
        pcopydata->sCount = pdata->sCount;
        if (leveledList.IsEmpty())
            pList->AddHead(pcopydata);
        else
        {
            pList->Append(pcopydata);
            pList = pList->m_pkNext;
        }
        pCopyList = pCopyList->m_pkNext;
    }
    cChanceNone = pCopy->cChanceNone;
    if (pCopy->cLLFlags & 1) cLLFlags |= 1; else cLLFlags &= ~1;
    if (pCopy->GetMultCalc()) cLLFlags |= 2; else cLLFlags &= ~2;
    SetUseAll((pCopy->cLLFlags & 4) != 0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046D2E0 XB1.2.1 0x82195998 PC1.2 0x0046D1C0 PC1.1 0x00466D00 PC1.0 0x00466D40 XB1.0 ?.
bool TESLeveledList::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESLeveledList* pCompare = dynamic_cast<TESLeveledList*>(apCompareFC);
    if (!pCompare)
        return true;
    if (GetCalcAllBelow() != pCompare->GetCalcAllBelow())
        return true;
    if (GetMultCalc() != pCompare->GetMultCalc())
        return true;
    if (cChanceNone != pCompare->cChanceNone)
        return true;
    if (GetUseAll() != pCompare->GetUseAll())
        return true;
    BSSimpleList<LEVELED_OBJECT*>* pCompareList = &pCompare->leveledList;
    BSSimpleList<LEVELED_OBJECT*>* pList = &leveledList;
    if (pList->IsEmpty())
    {
        if (!pCompareList->IsEmpty())
            return true;
        return false;
    }
    while (pList && pCompareList) {
        LEVELED_OBJECT* pLevO = pList->m_item;
        LEVELED_OBJECT* pCompareLevO = pCompareList->m_item;
        if (pLevO && pCompareLevO &&
            (pLevO->pForm != pCompareLevO->pForm || pLevO->sLevel != pCompareLevO->sLevel ||
             pLevO->sCount != pCompareLevO->sCount))
            return true;
        pList = pList->m_pkNext;
        pCompareList = pCompareList->m_pkNext;
    }
    if (pList || pCompareList)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046CAF0 XB1.2.1 ? PC1.2 0x0046C9F0 PC1.1 0x004665B0 PC1.0 0x0066AC80 XB1.0 ?.
void TESLeveledList::SetChanceNone(UInt8 acChance)
{
    cChanceNone = acChance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046CAE0 XB1.2.1 ? PC1.2 0x0046C9E0 PC1.1 0x004665A0 PC1.0 0x004665F0 XB1.0 ?.
UInt8 TESLeveledList::GetChanceNone()
{
    return cChanceNone;
}

template void BSSimpleList<void*>::RemoveAll();
template bool BSSimpleList<void*>::IsEmpty() const;
#ifndef __clang__  // defined in another unit; clang rejects instantiating it here
template UInt32 BSSimpleList<void*>::CountItems() const;
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046CB60 XB1.2.1 0x821702E8 PC1.2 0x004FA080 PC1.1 0x00461100 PC1.0 0x00668F40 XB1.0 ?.
template bool BSSimpleList<void*>::IsEmpty() const;

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 ? PC1.0 0x00668F60 XB1.0 ?.
