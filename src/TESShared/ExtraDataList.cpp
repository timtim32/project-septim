// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ExtraDataList.cpp).
#include "TESShared/Havok/CellMopp.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/NonActorMagicCaster.h"
#include "Oblivion/Magic/NonActorMagicTarget.h"
#include "Oblivion/Misc/SeenData.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/Animation.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/ExtraDataCell.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/MapMarkerData.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Package.h"
#include "TESShared/RagDollData.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESKey.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/TESAnimGroup.h"
#include "Oblivion/Misc/Main.h"
#include "TESShared/DiskLayout.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ExtraDataList::RemoveScript()
{
    BSExtraData* pScript = GetExtraData(EXTRA_SCRIPT);
    if (pScript)
        RemoveExtra(pScript, false);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ExtraDataList::RemovePersuasionPercentageExtra()
{
    BSExtraData* data = GetExtraData(EXTRA_PERSUASIONPERCENTAGE);
    if (data)
        RemoveExtra(data, true);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ExtraDataList::RemoveInvestmentGold()
{
    RemoveExtra(EXTRA_INVESTMENT_GOLD);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ExtraDataList::RemoveGhost()
{
    RemoveExtra(EXTRA_GHOST);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ExtraDataList::RemoveFriendHitsExtra()
{
    if (GetExtraData(EXTRA_FRIEND_HIT_LIST))
        RemoveExtra(EXTRA_FRIEND_HIT_LIST);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ExtraDataList::RemoveExtraRunOncePackageList()
{
    RemoveExtra(EXTRA_RUN_ONCE_PACKAGES);
}


// GLOBAL PC1.2.1 0x00B33780 XB1.2.1 0x82AF11CC PC1.2 0x00B33780 PC1.1 0x00AEB880 PC1.0 0x00AD5A80 XB1.0 ?. Name src: OR PDB
UInt32 BaseExtraList::iDirty;
// INIT PC1.2.1 0x009DA7A0 XB1.2.1 0x829DCC08 PC1.2 0x009DA4C0 PC1.1 0x0099C990 PC1.0 0x0099A710 XB1.0 ?.
// DEST PC1.2.1 0x00A17910 XB1.2.1 0x82A172C0 PC1.2 0x00A17630 PC1.1 0x009EFB20 PC1.0 0x009DE4D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33800 XB1.2.1 ? PC1.2 0x00B33800 PC1.1 0x00AEB900 PC1.0 0x00AD5B00 XB1.0 ?. Name src: OR PDB
BSCriticalSection BaseExtraList::ExtraCritSection;

#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
#define EXTRA_TLS_INLINE inline
#else
#define EXTRA_TLS_INLINE
#endif
// GLOBAL PC1.2.1 0x00BAC008 XB1.2.1 ? PC1.2 0x00BAC008 PC1.1 0x00B7000C PC1.0 0x00B5600C XB1.0 ?. Name src: OR PDB
__declspec(thread) BaseExtraList* BaseExtraList::pLastExtraList;
// GLOBAL PC1.2.1 0x00BAC00C XB1.2.1 ? PC1.2 0x00BAC00C PC1.1 0x00B70008 PC1.0 0x00B56008 XB1.0 ?. Name src: OR PDB
__declspec(thread) UInt32 BaseExtraList::iThreadDirty;
// GLOBAL PC1.2.1 0x00BAC010 XB1.2.1 ? PC1.2 0x00BAC010 PC1.1 0x00B70010 PC1.0 0x00B56010 XB1.0 ?. Name src: OR PDB
__declspec(thread) BSExtraData* BaseExtraList::ppLastExtraData[0x5D];

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BaseExtraList::ClearLastExtra(BaseExtraList* apList, EXTRA_DATA_TYPE aeType)
{
    if (apList == pLastExtraList && aeType >= 0 && aeType < 0x5D)
        ppLastExtraData[aeType] = 0;
}

// Invalidates the caches, and clears the one of this thread when it holds the list.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0041DE50 XB1.2.1 0x821322F8 PC1.2 0x0041DC70 PC1.1 0x0041C8D0 PC1.0 0x0041CA40 XB1.0 ?.
void BaseExtraList::ClearLastExtraAll(BaseExtraList* apList)
{

    iDirty += 1;
    iThreadDirty += 1;
    if (apList == pLastExtraList)
    {
        memset(ppLastExtraData, 0, sizeof(ppLastExtraData));
        pLastExtraList = 0;
    }
}

// Clears the cache of this thread when another thread invalidated it.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041DEA0 XB1.2.1 ? PC1.2 0x0041DCC0 PC1.1 0x0041C930 PC1.0 0x0041CAA0 XB1.0 ?.
EXTRA_TLS_INLINE void BaseExtraList::CheckDirty()
{

    if (iThreadDirty != iDirty)
    {
        pLastExtraList = 0;
        memset(ppLastExtraData, 0, sizeof(ppLastExtraData));
        iThreadDirty = iDirty;
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
EXTRA_TLS_INLINE BSExtraData* BaseExtraList::GetLastExtra(BaseExtraList* apList, EXTRA_DATA_TYPE aeType)
{
    BSExtraData* data = 0;
    if (apList == pLastExtraList)
    {
        CheckDirty();
        if (aeType >= 0 && aeType < 0x5D)
            data = ppLastExtraData[aeType];
    }
    return data;
}

// Caches an extra data of the list for this thread.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0041DF90 XB1.2.1 ? PC1.2 0x0041DDB0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
EXTRA_TLS_INLINE void BaseExtraList::SetLastExtra(BaseExtraList* apList, BSExtraData* apExtra)
{
    if (apList && apExtra)
    {
    
        if (apList != pLastExtraList)
        {
            memset(ppLastExtraData, 0, sizeof(ppLastExtraData));
            pLastExtraList = apList;
        }
        ppLastExtraData[apExtra->GetExtraType()] = apExtra;
    }
}

// FUNCTION PC1.2.1 0x00422F00 XB1.2.1 ? PC1.2 0x00422D10 PC1.1 0x0041FC20 PC1.0 0x0041FD90 XB1.0 ?.
BaseExtraList::~BaseExtraList()
{
    RemoveAll(true);
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041DFF0 XB1.2.1 0x82132378 PC1.2 0x0041DE10 PC1.1 0x0041C980 PC1.0 0x0041CAF0 XB1.0 ?.
void BaseExtraList::RemoveAll(bool abDelete)
{
    BaseExtraList::ExtraCritSection.Enter("BaseExtraList::RemoveAll");
    ClearLastExtraAll(this);
    if (abDelete)
    {
        BSExtraData* pwork = pHead;
        while (pwork)
        {
            BSExtraData* ptemp = pwork;
            pwork = pwork->GetNext();
            this->pHead = pwork;
            delete ptemp;
        }
    }
    else
    {
        pHead = 0;
    }
    memset(iFlags, 0, sizeof(iFlags));
    BaseExtraList::ExtraCritSection.Leave();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool BaseExtraList::IsHighUseExtra(EXTRA_DATA_TYPE aeType)
{
    switch (aeType)
    {
    case EXTRA_PERSISTENT_CELL:
    case EXTRA_SCRIPT:
    case EXTRA_ACTION:
    case EXTRA_CONTAINER_CHANGES:
    case EXTRA_TELEPORT:
        return true;
    }
    return false;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E0A0 XB1.2.1 0x821324B8 PC1.2 0x0041DEC0 PC1.1 0x0041CA30 PC1.0 0x0041CBA0 XB1.0 ?.
void BaseExtraList::AddExtra(BSExtraData* apExtra)
{
    BaseExtraList::ExtraCritSection.Enter("BaseExtraList::AddExtra");
    switch (apExtra->GetExtraType())
    {
    case EXTRA_PERSISTENT_CELL:
    case EXTRA_SCRIPT:
    case EXTRA_ACTION:
    case EXTRA_CONTAINER_CHANGES:
    case EXTRA_TELEPORT:
        if (pHead)
            apExtra->pNext = this->pHead;
        pHead = apExtra;
        break;
    default:
        if (pHead)
        {
            BSExtraData* work = pHead;
            while (work->GetNext())
                work = work->GetNext();
            work->pNext = apExtra;
        }
        else
            pHead = apExtra;
        break;
    }
    SetHasExtra(apExtra->GetExtraType(), true);
    BaseExtraList::ExtraCritSection.Leave();
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0041E210 XB1.2.1 0x821328B0 PC1.2 0x0041E030 PC1.1 0x0041CBA0 PC1.0 0x0041CD10 XB1.0 ?.
BSExtraData* BaseExtraList::GetExtraData(UInt8 acType)
{
    if (!HasExtra(acType))
        return 0;
    int bit = acType;

    BSExtraData* pretval = GetLastExtra(this, (EXTRA_DATA_TYPE)bit);
    if (!pretval)
    {
        BaseExtraList::ExtraCritSection.Enter("BaseExtraList::GetExtraData");
        for (BSExtraData* pwork = pHead; pwork && !pretval; pwork = pwork->GetNext())
        {
            if (pwork->GetExtraType() == acType)
            {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
                if (this != pLastExtraList)
                {
                    memset(ppLastExtraData, 0, sizeof(ppLastExtraData));
                    pLastExtraList = this;
                }
                ppLastExtraData[pwork->GetExtraType()] = pwork;
#else
                SetLastExtra(this, pwork);
#endif
                pretval = pwork;
            }
        }
        BaseExtraList::ExtraCritSection.Leave();
    }
    return pretval;
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0041E2D0 XB1.2.1 ? PC1.2 0x0041E0F0 PC1.1 0x0041CC80 PC1.0 0x0041CDF0 XB1.0 ?.
BSExtraData* BaseExtraList::GetPrevExtraData(UInt8 acType)
{
    if (!HasExtra(acType))
        return 0;
    BaseExtraList::ExtraCritSection.Enter("BaseExtraList::GetPrevExtraData");
    BSExtraData* data = pHead;
    BSExtraData* prev = 0;
    while (data && data->cEtype != acType)
    {
        prev = data;
        data = data->GetNext();
    }
    BaseExtraList::ExtraCritSection.Leave();
    return prev;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E3D0 XB1.2.1 0x82133578 PC1.2 0x0041E1F0 PC1.1 0x0041CD80 PC1.0 0x0041CEF0 XB1.0 ?.
void ExtraDataList::RemoveAllCopyableExtra(bool abdelete)
{
    BaseExtraList::ExtraCritSection.Enter("ExtraDataList::RemoveAllCopyableExtra");
    BSExtraData* pwork = pHead;
    BSExtraData* plast = 0;
    while (pwork)
    {
        BSExtraData* ptemp = pwork;
        pwork = pwork->GetNext();
        if (IsCopyableExtra(ptemp))
        {
            if (ptemp == this->pHead)
                pHead = pwork;
            if (plast)
                plast->pNext = pwork;
            if (abdelete)
                delete ptemp;
        }
        else
        {
            plast = ptemp;
        }
    }
    ClearLastExtraAll(this);
    BaseExtraList::ExtraCritSection.Leave();
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0041E450 XB1.2.1 0x82133620 PC1.2 0x0041E270 PC1.1 0x0041CDF0 PC1.0 0x0041CF60 XB1.0 ?.
void ExtraDataList::RemoveNonPersistentCellData()
{
    BaseExtraList::ExtraCritSection.Enter("ExtraDataList::RemoveNonPersistentCellData");
    BSExtraData* pwork = pHead;
    BSExtraData* plast = 0;
    while (pwork)
    {
        BSExtraData* ptemp = pwork;
        UInt8 type = ptemp->GetExtraType();
        pwork = pwork->GetNext();
        switch (type)
        {
        case EXTRA_HAVOK:
        case EXTRA_CELL3D:
            if (pSaveLoadGame->GetConstructingObject())
            {
                plast = ptemp;
                continue;
            }
            break;
        case EXTRA_REGIONLIST:
            plast = ptemp;
            continue;
        }
        if (ptemp == this->pHead)
            pHead = pwork;
        if (plast)
            plast->pNext = pwork;
        delete ptemp;
    }
    ClearLastExtraAll(this);
    BaseExtraList::ExtraCritSection.Leave();
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0041E4D0 XB1.2.1 0x82133D10 PC1.2 0x0041E2F0 PC1.1 0x0041CE70 PC1.0 0x0041CFE0 XB1.0 ?.
bool ExtraDataList::CompareListForContainer(ExtraDataList* apCompare)
{
    BaseExtraList::ExtraCritSection.Enter("ExtraDataList::CompareListForContainer");
    for (BSExtraData* work = apCompare->pHead; work; work = work->GetNext())
    {
        if (work->GetExtraType() == EXTRA_SCRIPT || work->GetExtraType() == EXTRA_OWNERSHIP)
        {
            BaseExtraList::ExtraCritSection.Leave();
            return true;
        }
        if (work->GetExtraType() == EXTRA_COUNT)
            continue;
        UInt8 type = work->GetExtraType();
        BSExtraData* mine = GetExtraData(type);
        if (!mine || mine->Compare(work))
        {
            BaseExtraList::ExtraCritSection.Leave();
            return true;
        }
    }
    BaseExtraList::ExtraCritSection.Leave();
    return false;
    BaseExtraList::ExtraCritSection.Leave();
    return true;
}

// Returns the action extra data, adding one if missing.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041EB90 XB1.2.1 0x82135C88 PC1.2 0x0041E9B0 PC1.1 0x0041D4C0 PC1.0 0x0041D630 XB1.0 ?.
ExtraAction* ExtraDataList::SetActionPtr()
{
    ExtraAction* data = (ExtraAction*)GetExtraData(EXTRA_ACTION);
    if (data)
        return data;
    ExtraAction* pExtra = new ExtraAction;
    AddExtra(pExtra);
    return pExtra;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E160 XB1.2.1 0x821327B0 PC1.2 0x0041DF80 PC1.1 0x0041CAF0 PC1.0 0x0041CC60 XB1.0 ?.
void BaseExtraList::RemoveExtra(UInt8 acType)
{
    BaseExtraList::ExtraCritSection.Enter("BaseExtraList::RemoveExtra");
    BSExtraData* work = pHead;
    BSExtraData* pPrev = 0;
    while (work)
    {
        if (work->GetExtraType() == acType)
        {
            if (pPrev)
                pPrev->pNext = work->GetNext();
            else
                this->pHead = work->GetNext();
            delete work;
            break;
        }
        pPrev = work;
        work = work->GetNext();
    }
    SetHasExtra(acType, false);
    ClearLastExtra(this, (EXTRA_DATA_TYPE)acType);
    BaseExtraList::ExtraCritSection.Leave();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F5B0 XB1.2.1 ? PC1.2 0x0041F3D0 PC1.1 0x0041DE10 PC1.0 0x0041DF80 XB1.0 ?.
void ExtraDataList::RemoveLightPtr()
{
    RemoveExtra(EXTRA_LIGHT);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F6E0 XB1.2.1 ? PC1.2 0x0041F500 PC1.1 0x0041DF30 PC1.0 0x0041E0A0 XB1.0 ?.
void ExtraDataList::RemovePackageStartLocation()
{
    RemoveExtra(EXTRA_PACKAGESTARTLOC);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041F830 XB1.2.1 0x82136FE8 PC1.2 0x0041F650 PC1.1 0x0041E0A0 PC1.0 0x0041E210 XB1.0 ?.
bool ExtraDataList::GetAction(OBJECT_ACTION aeType)
{
    ExtraAction* data = (ExtraAction*)GetExtraData(EXTRA_ACTION);
    UInt32 imyAction = data ? data->eAction : 1;
    return (aeType & imyAction) ? true : false;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00421340 XB1.2.1 0x82139ED8 PC1.2 0x00421160 PC1.1 0x00421B30 PC1.0 0x00421CA0 XB1.0 ?.
UInt16 ExtraDataList::GetSaveSize(UInt32 aiFlags, TESObjectREFR* apRef)
{
    BaseExtraList::ExtraCritSection.Enter("ExtraDataList::GetSaveSize");
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += sizeof(UInt16);
    for (BSExtraData* work = pHead; work; work = work->GetNext())
    {
        UInt16 itempsize = isize;
        switch (work->GetExtraType())
        {
        case EXTRA_COUNT:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
                isize += sizeof(SInt16);
            break;
        case EXTRA_HEALTH:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
                isize += sizeof(float);
            break;
        case EXTRA_USES:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
                isize += sizeof(UInt8);
            break;
        case EXTRA_TIMELEFT:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
                isize += sizeof(float);
            break;
        case EXTRA_CHARGE:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
                isize += sizeof(float);
            break;
        case EXTRA_SOUL:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
                isize += sizeof(UInt8);
            break;
        case EXTRA_REFERENCE_POINTER:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
                isize += sizeof(UInt32);
            break;
        case EXTRA_SCALE:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
                isize += sizeof(float);
            break;
        case EXTRA_POISON:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
                isize += sizeof(UInt32);
            break;
        case EXTRA_STARTINGWORLDORCELL:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
                isize += sizeof(UInt32);
            break;
        case EXTRA_QUICK_KEY:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
                isize += sizeof(char);
            break;
        case EXTRA_ITEMDROPPER:
            isize += sizeof(UInt32);
            break;
        case EXTRA_HEAD_TRACK_TARGET:
            isize += sizeof(UInt32);
            break;
        case EXTRA_NO_RUMORS:
            isize += sizeof(bool);
            break;
        case EXTRA_HAGGLE_AMOUNT:
            isize += sizeof(float);
            break;
        case EXTRA_LOCK:
            if (aiFlags & CHANGE_OBJECT_EXTRA_LOCK)
                isize += sizeof(char) + sizeof(UInt32) + sizeof(char);
            break;
        case EXTRA_INVESTMENT_GOLD:
            if (aiFlags & CHANGE_ACTOR_EXTRA_INVESTMENTGOLD)
                isize += sizeof(UInt32);
            break;
        case EXTRA_CRIMEGOLD:
            if (aiFlags & CHANGE_CHARACTER_EXTRA_CRIMEGOLD)
                isize += sizeof(float);
            break;
        case EXTRA_OWNERSHIP:
            if (aiFlags & (CHANGE_REFR_ALL_EXTRA | CHANGE_OBJECT_EXTRA_OWNER))
                isize += sizeof(UInt32);
            break;
        case EXTRA_GLOBAL:
            if (aiFlags & (CHANGE_REFR_ALL_EXTRA | CHANGE_OBJECT_EXTRA_GLOBAL))
                isize += sizeof(UInt32);
            break;
        case EXTRA_RANK:
            if (aiFlags & (CHANGE_REFR_ALL_EXTRA | CHANGE_OBJECT_EXTRA_RANK))
                isize += sizeof(SInt32);
            break;
        case EXTRA_SCRIPT:
            if (aiFlags & (CHANGE_REFR_EXTRA_SCRIPT | CHANGE_REFR_ALL_EXTRA))
            {
                ExtraScript* pextrascript = dynamic_cast<ExtraScript*>(work);
                isize += pextrascript->pScriptVars->GetSaveSize() + sizeof(UInt32);
            }
            break;
        case EXTRA_LEVELITEM:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
                isize += sizeof(SInt32) + sizeof(bool);
            break;
        case EXTRA_PACKAGE:
        {
            ExtraPackage* ppackage = dynamic_cast<ExtraPackage*>(work);
            isize += sizeof(UInt32) + sizeof(SInt32) + sizeof(UInt32) + sizeof(bool) + sizeof(bool);
            if (pSaveLoadGame->GetCurrentVersion() >= 0x40 && pDataHandler->IsFormIDCreated(ppackage->pPack->GetFormID()))
                isize += ppackage->pPack->GetSaveSize() + sizeof(UInt8);
            break;
        }
        case EXTRA_TRESPASS_PACKAGE:
        {
            if (aiFlags & CHANGE_ACTOR_EXTRA_TRESPASS_PACKAGE)
            {
                isize += sizeof(UInt32);
                ExtraTresPassPackage* ptrespass = dynamic_cast<ExtraTresPassPackage*>(work);
                if (ptrespass->pPack)
                    isize += ptrespass->pPack->GetSaveSize();
            }
            break;
        }
        case EXTRA_RUN_ONCE_PACKAGES:
        {
            ExtraRunOncePacks* ppacks = dynamic_cast<ExtraRunOncePacks*>(work);
            isize += sizeof(UInt16);
            UInt32 count = 0;
            for (BSSimpleList<RunOncePackage*>* node = ppacks->pPackageList; node; node = node->m_pkNext)
            {
                if (node->m_item)
                    count++;
            }
            isize += count * (sizeof(UInt32) + sizeof(char));
            break;
        }
        case EXTRA_PACKAGESTARTLOC:
            dynamic_cast<ExtraPackageStartLocation*>(work);
            isize += sizeof(UInt32) + sizeof(NiPoint3) + sizeof(float);
            break;
        case EXTRA_FOLLOWER:
        {
            ExtraFollower* pfollow = dynamic_cast<ExtraFollower*>(work);
            UInt32 count = 0;
            for (BSSimpleList<Actor*>* node = pfollow->pActorlist; node; node = node->m_pkNext)
            {
                if (node->m_item)
                    count++;
            }
            isize += count * sizeof(UInt32) + sizeof(UInt16);
            break;
        }
        case EXTRA_MAGICCASTER:
            if (aiFlags & CHANGE_OBJECT_EXTRA_MAGIC)
                isize += sizeof(UInt32) + sizeof(UInt32) + sizeof(UInt32);
            break;
        case EXTRA_MAGICTARGET:
            if (aiFlags & CHANGE_OBJECT_EXTRA_MAGIC)
            {
                NonActorMagicTarget* pnonactorTarget = dynamic_cast<NonActorMagicTarget*>(work);
                isize += ActiveEffect::GetActiveEffectListSaveSize(
                    pnonactorTarget->GetActiveEffectList(), 0) + sizeof(UInt32);
            }
            break;
        case EXTRA_TELEPORT:
            if (aiFlags & CHANGE_DOOR_EXTRA_TELEPORT)
                isize += dynamic_cast<ExtraTeleport*>(work)->pTeleportData->GetSaveSize();
            break;
        case EXTRA_OBLIVIONENTRY:
            if (aiFlags & CHANGE_ACTOR_EXTRA_OBLIVION_ENTRY)
                isize += sizeof(UInt32) + sizeof(NiPoint3);
            break;
        case EXTRA_PERSUASIONPERCENTAGE:
            if (aiFlags & CHANGE_ACTOR_EXTRA_PERSUASION)
            {
                dynamic_cast<ExtraPersuasionPercent*>(work);
                isize += sizeof(float) + sizeof(float) + sizeof(char) + sizeof(CALENDAR_MONTH);
            }
            break;
        case EXTRA_LASTFINISHEDSEQUENCE:
            if (aiFlags & CHANGE_REFR_ANIMATION)
                isize += strlen(dynamic_cast<ExtraLastFinishedSequence*>(work)->pLastSequenceName) + 1;
            break;
        case EXTRA_MAPMARKER:
            if (aiFlags & CHANGE_MAPMARKER_EXTRA_FLAGS)
                isize += sizeof(UInt8);
            break;
        case EXTRA_PERSISTENT_CELL:
            if (apRef && apRef->IsActor() && apRef != pPlayer)
                isize += sizeof(UInt32);
            break;
        case EXTRA_SAVEDMOVEMENTDATA:
            if (aiFlags & CHANGE_REFR_EXTRA_SAVEDMOVEMENTDATA)
            {
                ExtraSavedMovementData* psavedMovementData = dynamic_cast<ExtraSavedMovementData*>(work);
                isize += pSaveLoadGame->GetQueuedBufferSaveSize(psavedMovementData->pAnimationBuffer) + sizeof(UInt16) * 3;
                isize += pSaveLoadGame->GetQueuedBufferSaveSize(psavedMovementData->pAttachedAnimationBuffer);
                isize += pSaveLoadGame->GetQueuedBufferSaveSize(psavedMovementData->pHavokBuffer);
            }
            break;
        case EXTRA_FRIEND_HIT_LIST:
        {
            ExtraFriendHitList* pfriendHitList = dynamic_cast<ExtraFriendHitList*>(work);
            isize += sizeof(UInt16);
            UInt32 count = 0;
            for (BSSimpleList<FriendHit*>* node = pfriendHitList->pListHits; node; node = node->m_pkNext)
            {
                if (node->m_item)
                    count++;
            }
            isize += count * (sizeof(UInt32) + sizeof(UInt16) + sizeof(float));
            break;
        }
        case EXTRA_INFO_GENERAL_TOPIC:
        {
            ExtraInfoGeneralTopic* pinfoGeneralTopic = dynamic_cast<ExtraInfoGeneralTopic*>(work);
            if (pinfoGeneralTopic->pInfoGen)
                isize += pinfoGeneralTopic->pInfoGen->GetSaveSize();
            break;
        }
        }
        if (itempsize != isize
            || ((aiFlags & CHANGE_REFR_ALL_EXTRA) && work->cEtype == EXTRA_WORN)
            || ((aiFlags & CHANGE_REFR_ALL_EXTRA) && work->cEtype == EXTRA_WORN_LEFT)
            || ((aiFlags & CHANGE_REFR_ALL_EXTRA) && work->cEtype == EXTRA_CANNOTWEAR)
            || ((aiFlags & CHANGE_REFR_ALL_EXTRA) && work->cEtype == EXTRA_BOUND_ARMOR)
            || ((aiFlags & CHANGE_REFR_EXTRA_LEVELED_CREATURE) && work->cEtype == EXTRA_LEVELEDCREATURE)
            || work->GetExtraType() == EXTRA_GHOST)
            isize += 1;
    }
    LOG_SAVE_SIZE(isize, OBLIVION_SRC_LINE(0x18CD, 0x18CD, 0x18CC), "..\\TES Shared\\ExtraDataList.cpp")
    BaseExtraList::ExtraCritSection.Leave();
    return isize;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00421A00 XB1.2.1 0x8213A870 PC1.2 0x00421820 PC1.1 0x00422110 PC1.0 0x00422270 XB1.0 ?.
void ExtraDataList::SaveGame(UInt32 aiFlags, TESObjectREFR* apRef)
{
    SAVE_BLOCK_BEGIN_LOG()
    BaseExtraList::ExtraCritSection.Enter("ExtraDataList::SaveGame");
    UInt16 icount_base = 0;
    void* ptempBuffer = pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount_base, 2);
    UInt8 cextratype;
    for (BSExtraData* work = pHead; work; work = work->GetNext())
    {
        cextratype = work->GetExtraType();
        UInt8* before = (UInt8*)pSaveLoadGame->GetBufferPointer();
        switch (work->GetExtraType())
        {
        case EXTRA_COUNT:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                SInt16 inum = ((ExtraCount*)work)->iCount;
                pSaveLoadGame->SaveGameData(&inum, 2);
            }
            break;
        case EXTRA_HEALTH:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                float fhealth = ((ExtraHealth*)work)->fHealth;
                pSaveLoadGame->SaveGameData(&fhealth, 4);
            }
            break;
        case EXTRA_USES:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                UInt8 cuses = ((ExtraUses*)work)->cUses;
                pSaveLoadGame->SaveGameData(&cuses, 1);
            }
            break;
        case EXTRA_TIMELEFT:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                float ftimeleft = ((ExtraTimeLeft*)work)->fTime;
                pSaveLoadGame->SaveGameData(&ftimeleft, 4);
            }
            break;
        case EXTRA_CHARGE:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                float fcharge = ((ExtraCharge*)work)->fCharge;
                pSaveLoadGame->SaveGameData(&fcharge, 4);
            }
            break;
        case EXTRA_SOUL:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                char csoul = ((ExtraSoul*)work)->cSoul;
                pSaveLoadGame->SaveGameData(&csoul, 1);
            }
            break;
        case EXTRA_LOCK:
            if (aiFlags & CHANGE_OBJECT_EXTRA_LOCK)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                REFR_LOCK* plock = ((ExtraLock*)work)->pLock;
                UInt32 ikeyID = 0;
                if (plock->pKey)
                    ikeyID = plock->pKey->GetFormID();
                pSaveLoadGame->SaveGameData(&plock->cBaseLevel, 1);
                pSaveLoadGame->SaveNumericID(&ikeyID, 4);
                pSaveLoadGame->SaveGameData(&plock->cFlags, 1);
            }
            break;
        case EXTRA_SCALE:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                float fscale = ((ExtraScale*)work)->fScale;
                pSaveLoadGame->SaveGameData(&fscale, 4);
            }
            break;
        case EXTRA_INVESTMENT_GOLD:
            if (aiFlags & CHANGE_ACTOR_EXTRA_INVESTMENTGOLD)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                UInt32 iinvestmentGold = ((ExtraInvestmentGold*)work)->iGold;
                pSaveLoadGame->SaveGameData(&iinvestmentGold, 4);
            }
            break;
        case EXTRA_CRIMEGOLD:
            if (aiFlags & CHANGE_CHARACTER_EXTRA_CRIMEGOLD)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                float fcrimegold = ((ExtraCrimeGold*)work)->fCrimeGold;
                pSaveLoadGame->SaveGameData(&fcrimegold, 4);
            }
            break;
        case EXTRA_OWNERSHIP:
            if (aiFlags & (CHANGE_REFR_ALL_EXTRA | CHANGE_OBJECT_EXTRA_OWNER))
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                UInt32 iownerID = ((ExtraOwnership*)work)->pOwner->GetFormID();
                pSaveLoadGame->SaveNumericID(&iownerID, 4);
            }
            break;
        case EXTRA_GLOBAL:
            if (aiFlags & (CHANGE_REFR_ALL_EXTRA | CHANGE_OBJECT_EXTRA_GLOBAL))
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                UInt32 iglobalID = ((ExtraGlobal*)work)->pGlobal->GetFormID();
                pSaveLoadGame->SaveNumericID(&iglobalID, 4);
            }
            break;
        case EXTRA_RANK:
            if (aiFlags & (CHANGE_REFR_ALL_EXTRA | CHANGE_OBJECT_EXTRA_RANK))
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                SInt32 irank = ((ExtraRank*)work)->iRank;
                pSaveLoadGame->SaveGameData(&irank, 4);
            }
            break;
        case EXTRA_WORN:
        case EXTRA_WORN_LEFT:
        case EXTRA_CANNOTWEAR:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
                pSaveLoadGame->SaveGameData(&cextratype, 1);
            break;
        case EXTRA_SCRIPT:
            if (aiFlags & (CHANGE_REFR_EXTRA_SCRIPT | CHANGE_REFR_ALL_EXTRA))
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                ExtraScript* script = (ExtraScript*)work;
                UInt32 iscriptID = script->pScript->GetFormID();
                ScriptLocals* pscriptlocals = script->pScriptVars;
                pSaveLoadGame->SaveNumericID(&iscriptID, 4);
                pscriptlocals->SaveGame();
            }
            break;
        case EXTRA_BOUND_ARMOR:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
                pSaveLoadGame->SaveGameData(&cextratype, 1);
            break;
        case EXTRA_LEVELITEM:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                ExtraLeveledItem* pleveleditem = dynamic_cast<ExtraLeveledItem*>(work);
                pSaveLoadGame->SaveGameData(&pleveleditem->iIndex, 4);
                pSaveLoadGame->SaveGameData(&pleveleditem->bdefault, 1);
            }
            break;
        case EXTRA_PACKAGE:
        {
            pSaveLoadGame->SaveGameData(&cextratype, 1);
            ExtraPackage* ppackage = dynamic_cast<ExtraPackage*>(work);
            UInt32 ipackID = ppackage->pPack->GetFormID();
            UInt32 itargetID = 0;
            if (ppackage->pTarg)
                itargetID = ppackage->pTarg->GetFormID();
            pSaveLoadGame->SaveNumericID(&ipackID, 4);
            pSaveLoadGame->SaveGameData(&ppackage->iindex, 4);
            pSaveLoadGame->SaveNumericID(&itargetID, 4);
            pSaveLoadGame->SaveGameData(&ppackage->bActionComplete, 1);
            pSaveLoadGame->SaveGameData(&ppackage->bActivated, 1);
            if (pSaveLoadGame->GetCurrentVersion() >= 0x40 && pDataHandler->IsFormIDCreated(ipackID))
            {
                UInt8 cpackType = ppackage->pPack->GetPackType();
                pSaveLoadGame->SaveGameData(&cpackType, 1);
                ppackage->pPack->SaveGame();
            }
            break;
        }
        case EXTRA_TRESPASS_PACKAGE:
            if (aiFlags & CHANGE_ACTOR_EXTRA_TRESPASS_PACKAGE)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                ExtraTresPassPackage* ptrespass = dynamic_cast<ExtraTresPassPackage*>(work);
                UInt32 ipackID = 0;
                if (ptrespass->pPack)
                    ipackID = ptrespass->pPack->GetFormID();
                pSaveLoadGame->SaveNumericID(&ipackID, 4);
                if (ptrespass->pPack)
                    ptrespass->pPack->SaveGame();
            }
            break;
        case EXTRA_REFERENCE_POINTER:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                ExtraReferencePointer* prefptr = dynamic_cast<ExtraReferencePointer*>(work);
                UInt32 irefID = prefptr->pRef->GetFormID();
                pSaveLoadGame->SaveNumericID(&irefID, 4);
            }
            break;
        case EXTRA_LEVELEDCREATURE:
            if (!(aiFlags & CHANGE_REFR_EXTRA_LEVELED_CREATURE))
                break;
            // Fall through to write the type byte.
        case EXTRA_GHOST:
            pSaveLoadGame->SaveGameData(&cextratype, 1);
            break;
        case EXTRA_RUN_ONCE_PACKAGES:
        {
            pSaveLoadGame->SaveGameData(&cextratype, 1);
            UInt16 icount = 0;
            void* packCountPos = pSaveLoadGame->GetBufferPointer();
            pSaveLoadGame->SaveGameData(&icount, 2);
            ExtraRunOncePacks* ppackages = dynamic_cast<ExtraRunOncePacks*>(work);
            for (BSSimpleList<RunOncePackage*>* plist = ppackages->pPackageList; plist && !plist->IsEmpty(); plist = plist->m_pkNext)
            {
                RunOncePackage* pack = plist->m_item;
                if (pack)
                {
                    UInt32 ipackageID = pack->pPackage->GetFormID();
                    pSaveLoadGame->SaveNumericID(&ipackageID, 4);
                    pSaveLoadGame->SaveGameData(&pack->cday, 1);
                    icount++;
                }
            }
            memcpy(packCountPos, &icount, sizeof(icount));
            break;
        }
        case EXTRA_PACKAGESTARTLOC:
        {
            pSaveLoadGame->SaveGameData(&cextratype, 1);
            ExtraPackageStartLocation* pstartLocation = dynamic_cast<ExtraPackageStartLocation*>(work);
            UInt32 ilocationID = 0;
            TESForm* location = pstartLocation->worldLoc.pLocationForm;
            if (location)
                ilocationID = location->GetFormID();
            else
            {
                Warning("Saving package start location on %08X %s, but the location is NULL.", apRef->GetFormID(), apRef->GetFormEditorID());
            }
            pSaveLoadGame->SaveNumericID(&ilocationID, 4);
            pSaveLoadGame->SaveGameData(&pstartLocation->worldLoc.locPt, 0xC);
            pSaveLoadGame->SaveGameData(&pstartLocation->worldLoc.fZRot, 4);
            break;
        }
        case EXTRA_FOLLOWER:
        {
            pSaveLoadGame->SaveGameData(&cextratype, 1);
            ExtraFollower* pfollow = dynamic_cast<ExtraFollower*>(work);
            UInt16 icount = 0;
            void* followerCountPos = pSaveLoadGame->GetBufferPointer();
            pSaveLoadGame->SaveGameData(&icount, 2);
            for (BSSimpleList<Actor*>* plist = pfollow->pActorlist; plist && !plist->IsEmpty(); plist = plist->m_pkNext)
            {
                Actor* pactor = plist->m_item;
                if (pactor)
                {
                    UInt32 iactorID = ((TESForm*)pactor)->GetFormID();
                    pSaveLoadGame->SaveNumericID(&iactorID, 4);
                    icount++;
                }
            }
            memcpy(followerCountPos, &icount, sizeof(icount));
            break;
        }
        case EXTRA_MAGICCASTER:
            if (aiFlags & CHANGE_OBJECT_EXTRA_MAGIC)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                NonActorMagicCaster* pnonactorCaster = dynamic_cast<NonActorMagicCaster*>(work);  // methods called through it: no base null check
                UInt32 icurrentSpellID = 0;
                if (pnonactorCaster->GetCurrentSpell())
                {
                    icurrentSpellID = pnonactorCaster->GetCurrentSpell()->GetMagicItemFormID();
                }
                pSaveLoadGame->SaveNumericID(&icurrentSpellID, 4);
                UInt32 idesiredTargetID = 0;
                if (pnonactorCaster->GetDesiredTarget())
                {
                    idesiredTargetID = ((MagicTarget*)pnonactorCaster->GetDesiredTarget())->GetMagicTargetFormID();
                }
                pSaveLoadGame->SaveNumericID(&idesiredTargetID, 4);
                UInt32 icasterObjectID = 0;
                if (pnonactorCaster->GetCasterStatsObject())
                    icasterObjectID = ((TESForm*)pnonactorCaster->GetCasterStatsObject())->GetFormID();
                pSaveLoadGame->SaveNumericID(&icasterObjectID, 4);
            }
            break;
        case EXTRA_MAGICTARGET:
            if (aiFlags & CHANGE_OBJECT_EXTRA_MAGIC)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                NonActorMagicTarget* pnonactorTarget = dynamic_cast<NonActorMagicTarget*>(work);  // methods called through it: no base null check
                UInt32 itargetID = 0;
                if (pnonactorTarget->GetTargetStatsObject())
                    itargetID = pnonactorTarget->GetTargetStatsObject()->GetFormID();
                pSaveLoadGame->SaveNumericID(&itargetID, 4);
                ActiveEffect::SaveActiveEffectList(pnonactorTarget->GetActiveEffectList(), 0);
            }
            break;
        case EXTRA_TELEPORT:
            if (aiFlags & CHANGE_DOOR_EXTRA_TELEPORT)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                ExtraTeleport* pteleport = dynamic_cast<ExtraTeleport*>(work);
                pteleport->pTeleportData->SaveGame();
            }
            break;
        case EXTRA_OBLIVIONENTRY:
            if (aiFlags & CHANGE_ACTOR_EXTRA_OBLIVION_ENTRY)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                ExtraOblivionEntry* poblivionEntry = dynamic_cast<ExtraOblivionEntry*>(work);
                UInt32 igateID = poblivionEntry->pOblivionEntryGate->GetFormID();
                pSaveLoadGame->SaveNumericID(&igateID, 4);
                pSaveLoadGame->SaveGameData(&poblivionEntry->OblivionEntryCoord, 0xC);
            }
            break;
        case EXTRA_PERSUASIONPERCENTAGE:
            if (aiFlags & CHANGE_ACTOR_EXTRA_PERSUASION)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                ExtraPersuasionPercent* ppersuasion = dynamic_cast<ExtraPersuasionPercent*>(work);
                pSaveLoadGame->SaveGameData(&ppersuasion->fpercent, 4);
                pSaveLoadGame->SaveGameData(&ppersuasion->fTimeStamp, 4);
                pSaveLoadGame->SaveGameData(&ppersuasion->iday, 1);
                pSaveLoadGame->SaveGameData(&ppersuasion->imonth, 4);
            }
            break;
        case EXTRA_POISON:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                ExtraPoison* ppoison = dynamic_cast<ExtraPoison*>(work);
                TESForm* pform = (TESForm*)ppoison->pPoison;
                UInt32 ipoisonID = pform->GetFormID();
                pSaveLoadGame->SaveNumericID(&ipoisonID, 4);
            }
            break;
        case EXTRA_LASTFINISHEDSEQUENCE:
            if (aiFlags & CHANGE_REFR_ANIMATION)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                ExtraLastFinishedSequence* plast = dynamic_cast<ExtraLastFinishedSequence*>(work);
                UInt8 clength = strlen(plast->pLastSequenceName);
                pSaveLoadGame->SaveGameData(&clength, 1);
                pSaveLoadGame->SaveGameData(plast->pLastSequenceName, clength);
            }
            break;
        case EXTRA_MAPMARKER:
            if (aiFlags & CHANGE_MAPMARKER_EXTRA_FLAGS)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                UInt8 cflags = dynamic_cast<ExtraMapMarker*>(work)->pMapData->GetFlags();
                pSaveLoadGame->SaveGameData(&cflags, 1);
            }
            break;
        case EXTRA_PERSISTENT_CELL:
            if (apRef && apRef->IsActor() && apRef != pPlayer)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                ExtraPersistentCell* ppersistentCell = dynamic_cast<ExtraPersistentCell*>(work);
                UInt32 iworldspaceID = 0;
                if (ppersistentCell->pPersistentCell)
                {
                    iworldspaceID = ((TESForm*)ppersistentCell->pPersistentCell->GetWorldSpace())->GetFormID();
                }
                pSaveLoadGame->SaveNumericID(&iworldspaceID, 4);
            }
            break;
        case EXTRA_ITEMDROPPER:
        {
            pSaveLoadGame->SaveGameData(&cextratype, 1);
            ExtraItemDropper* pdropper = dynamic_cast<ExtraItemDropper*>(work);
            UInt32 idropperID = 0;
            if (pdropper->pDropper)
                idropperID = pdropper->pDropper->GetFormID();
            pSaveLoadGame->SaveNumericID(&idropperID, 4);
            break;
        }
        case EXTRA_SAVEDMOVEMENTDATA:
            if (aiFlags & CHANGE_REFR_EXTRA_SAVEDMOVEMENTDATA)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                ExtraSavedMovementData* psavedMovementData = dynamic_cast<ExtraSavedMovementData*>(work);
                UInt16 isize = 0;
                isize = pSaveLoadGame->GetQueuedBufferSaveSize(psavedMovementData->pAnimationBuffer);
                pSaveLoadGame->SaveGameData(&isize, 2);
                if (psavedMovementData->pAnimationBuffer)
                    pSaveLoadGame->SaveGameData(psavedMovementData->pAnimationBuffer, isize);
                isize = pSaveLoadGame->GetQueuedBufferSaveSize(psavedMovementData->pAttachedAnimationBuffer);
                pSaveLoadGame->SaveGameData(&isize, 2);
                if (psavedMovementData->pAttachedAnimationBuffer)
                    pSaveLoadGame->SaveGameData(psavedMovementData->pAttachedAnimationBuffer, isize);
                isize = pSaveLoadGame->GetQueuedBufferSaveSize(psavedMovementData->pHavokBuffer);
                pSaveLoadGame->SaveGameData(&isize, 2);
                if (psavedMovementData->pHavokBuffer)
                    pSaveLoadGame->SaveGameData(psavedMovementData->pHavokBuffer, isize);
            }
            break;
        case EXTRA_FRIEND_HIT_LIST:
        {
            pSaveLoadGame->SaveGameData(&cextratype, 1);
            UInt16 icount = 0;
            void* hitCountPos = pSaveLoadGame->GetBufferPointer();
            pSaveLoadGame->SaveGameData(&icount, 2);
            ExtraFriendHitList* pfriendHitList = dynamic_cast<ExtraFriendHitList*>(work);
            for (BSSimpleList<FriendHit*>* plist = pfriendHitList->pListHits; plist && !plist->IsEmpty(); plist = plist->m_pkNext)
            {
                FriendHit* pfriendHit = plist->m_item;
                if (pfriendHit)
                {
                    UInt32 irefID = 0;
                    if (pfriendHit->pRef)
                        irefID = ((TESForm*)pfriendHit->pRef)->GetFormID();
                    pSaveLoadGame->SaveNumericID(&irefID, 4);
                    pSaveLoadGame->SaveGameData(&pfriendHit->iHits, 2);
                    pSaveLoadGame->SaveGameData(&pfriendHit->ftimer, 4);
                    icount++;
                }
            }
            memcpy(hitCountPos, &icount, sizeof(icount));
            break;
        }
        case EXTRA_HEAD_TRACK_TARGET:
        {
            pSaveLoadGame->SaveGameData(&cextratype, 1);
            ExtraHeadingTarget* pheadingTarget = dynamic_cast<ExtraHeadingTarget*>(work);
            UInt32 itargetID = 0;
            if (pheadingTarget->pheadingtarget)
                itargetID = pheadingTarget->pheadingtarget->GetFormID();
            pSaveLoadGame->SaveNumericID(&itargetID, 4);
            break;
        }
        case EXTRA_STARTINGWORLDORCELL:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                UInt32 iworldOrCellID = ((ExtraStartingWorldOrCell*)work)->pStartingWorldOrCell->GetFormID();
                pSaveLoadGame->SaveNumericID(&iworldOrCellID, 4);
            }
            break;
        case EXTRA_QUICK_KEY:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                char cquickKey = ((ExtraQuickKey*)work)->cquickkey;
                pSaveLoadGame->SaveGameData(&cquickKey, 1);
            }
            break;
        case EXTRA_INFO_GENERAL_TOPIC:
        {
            ExtraInfoGeneralTopic* pinfoGeneralTopic = dynamic_cast<ExtraInfoGeneralTopic*>(work);
            if (pinfoGeneralTopic->pInfoGen)
            {
                pSaveLoadGame->SaveGameData(&cextratype, 1);
                pinfoGeneralTopic->pInfoGen->SaveGame();
            }
            break;
        }
        case EXTRA_NO_RUMORS:
        {
            pSaveLoadGame->SaveGameData(&cextratype, 1);
            ExtraHasNoRumors* phasNoRumors = dynamic_cast<ExtraHasNoRumors*>(work);
            pSaveLoadGame->SaveGameData(&phasNoRumors->bNoRumors, 1);
            break;
        }
        case EXTRA_HAGGLE_AMOUNT:
        {
            pSaveLoadGame->SaveGameData(&cextratype, 1);
            ExtraHaggleAmount* phaggleAmount = dynamic_cast<ExtraHaggleAmount*>(work);
            pSaveLoadGame->SaveGameData(&phaggleAmount->famount, 4);
            break;
        }
        }
        if (before != pSaveLoadGame->GetBufferPointer())
            icount_base++;
    }
    memcpy(ptempBuffer, &icount_base, sizeof(icount_base));
    SAVE_BLOCK_END(0x1B62, "..\\TES Shared\\ExtraDataList.cpp")
    BaseExtraList::ExtraCritSection.Leave();
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00422E20 XB1.2.1 0x82132630 PC1.2 0x00422C30 PC1.1 0x0041FB40 PC1.0 0x0041FCB0 XB1.0 ?.
void BaseExtraList::RemoveExtra(BSExtraData* apExtra, bool abDelete)
{
    if (apExtra)
    {
        BaseExtraList::ExtraCritSection.Enter("BaseExtraList::RemoveExtra");
        int type = apExtra->GetExtraType();
        BSExtraData* pPrev = GetPrevExtraData(type);
        if (pPrev)
            pPrev->pNext = apExtra->GetNext();
        else
            pHead = apExtra->GetNext();
        if (abDelete)
            delete apExtra;
        else
            apExtra->pNext = 0;
        SetHasExtra(type, false);
        ClearLastExtra(this, (EXTRA_DATA_TYPE)type);
        BaseExtraList::ExtraCritSection.Leave();
    }
}

// FUNCTION PC1.2.1 0x004259B0 XB1.2.1 0x82132A18 PC1.2 0x004257C0 PC1.1 0x00423560 PC1.0 0x00423660 XB1.0 ?.

// Name src: OR PDB

// FUNCTION PC1.2.1 0x00422EE0 XB1.2.1 ? PC1.2 0x00422CF0 PC1.1 0x0041FC00 PC1.0 0x0041FD70 XB1.0 ?.
ExtraDataList::ExtraDataList()
{
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004282A0 XB1.2.1 0x82132A80 PC1.2 0x004280B0 PC1.1 0x00426260 PC1.0 0x00426350 XB1.0 ?.
void ExtraDataList::AddExtraCopy(BSExtraData* apCopy)
{
    if (!apCopy || !IsCopyableExtra(apCopy))
        return;
    switch (apCopy->GetExtraType())
    {
    case EXTRA_EDITOR_REFMOVE_DATA:
    {
        ExtraEditorRefMoveData* pextra = (ExtraEditorRefMoveData*)GetExtraData(EXTRA_EDITOR_REFMOVE_DATA);
        if (!pextra)
        {
            pextra = new ExtraEditorRefMoveData(0);
            AddExtra(pextra);
        }
        pextra->oldLocation = ((ExtraEditorRefMoveData*)apCopy)->oldLocation;
        pextra->realAngle = ((ExtraEditorRefMoveData*)apCopy)->realAngle;
        pextra->realLocation = ((ExtraEditorRefMoveData*)apCopy)->realLocation;
        break;
    }
    case EXTRA_ACTION:
        SetActionFlag((OBJECT_ACTION)((ExtraAction*)apCopy)->eAction);
        break;
    case EXTRA_OWNERSHIP:
        SetOwnership(((ExtraOwnership*)apCopy)->pOwner);
        break;
    case EXTRA_GLOBAL:
        SetGlobal((TESGlobal*)((ExtraGlobal*)apCopy)->pGlobal);
        break;
    case EXTRA_RANK:
        SetRank(((ExtraRank*)apCopy)->iRank);
        break;
    case EXTRA_COUNT:
        SetCount(((ExtraCount*)apCopy)->iCount);
        break;
    case EXTRA_WORN:
        SetWorn(true, false);
        break;
    case EXTRA_QUICK_KEY:
        SetQuickKey(((ExtraQuickKey*)apCopy)->cquickkey);
        break;
    case EXTRA_WORN_LEFT:
        SetWorn(true, true);
        break;
    case EXTRA_BOUND_ARMOR:
        AddBoundArmor();
        break;
    case EXTRA_SEED:
        SetSeedIndex(((ExtraSeed*)apCopy)->iSeed);
        break;
    case EXTRA_LEVELITEM:
        SetLevelItemExtra(((ExtraLeveledItem*)apCopy)->iIndex);
        SetLevelItemExtraFlag((UInt8)((ExtraLeveledItem*)apCopy)->bdefault);
        break;
    case EXTRA_HEALTH:
        SetHealth(((ExtraHealth*)apCopy)->fHealth);
        break;
    case EXTRA_USES:
        SetUses(((ExtraUses*)apCopy)->cUses);
        break;
    case EXTRA_TIMELEFT:
        SetTimeLeft(((ExtraTimeLeft*)apCopy)->fTime);
        break;
    case EXTRA_CHARGE:
        SetCharge(((ExtraCharge*)apCopy)->fCharge);
        break;
    case EXTRA_SOUL:
        SetSoul((SOUL_LEVEL)((ExtraSoul*)apCopy)->cSoul);
        break;
    case EXTRA_SCRIPT:
        SetScript((Script*)((ExtraScript*)apCopy)->pScript);
        SetScriptLocals((ScriptLocals*)((ExtraScript*)apCopy)->pScriptVars);
        break;
    case EXTRA_SCALE:
        SetScale(((ExtraScale*)apCopy)->fScale);
        break;
    case EXTRA_LOCK:
    {
        REFR_LOCK* pLock = new REFR_LOCK;
        *pLock = *(REFR_LOCK*)((ExtraLock*)apCopy)->pLock;
        SetLockPtr(pLock);
        break;
    }
    case EXTRA_TELEPORT:
    {
        DoorTeleportData* pTel = new DoorTeleportData;
        pTel->Copy((DoorTeleportData*)((ExtraTeleport*)apCopy)->pTeleportData);
        SetTeleportPtr(pTel);
        break;
    }
    case EXTRA_MAPMARKER:
    {
        MapMarkerData* pmapdata = new MapMarkerData;
        pmapdata->Copy((MapMarkerData*)((ExtraMapMarker*)apCopy)->pMapData);
        SetMapMarkerPtr(pmapdata);
        break;
    }
    case EXTRA_PACKAGESTARTLOC:
    {
        TESWorldSpace* pworld = dynamic_cast<TESWorldSpace*>(((ExtraPackageStartLocation*)apCopy)->worldLoc.pLocationForm);
        TESObjectCELL* pintcell = dynamic_cast<TESObjectCELL*>(((ExtraPackageStartLocation*)apCopy)->worldLoc.pLocationForm);
        SetPackageStartLocation(pworld, pintcell, ((ExtraPackageStartLocation*)apCopy)->worldLoc.locPt, ((ExtraPackageStartLocation*)apCopy)->worldLoc.fZRot);
        break;
    }
    case EXTRA_RAGDOLLDATA:
        ExtraDataList::SetRagDollDataFromCopy((RagDollData*)((ExtraRagDollData*)apCopy)->pRagDollData);
        break;
    case EXTRA_DISTANTDATA:
        SetDistantDataNormal(((ExtraDistantData*)apCopy)->LandNormal);
        break;
    case EXTRA_FOLLOWER:
        for (BSSimpleList<void*>* plist = (BSSimpleList<void*>*)((ExtraFollower*)apCopy)->pActorlist; plist; plist = plist->m_pkNext)
        {
            if (!plist->GetItem())
                break;
            AddFollower((Actor*)plist->m_item);
        }
        break;
    case EXTRA_FRIEND_HIT_LIST:
        for (BSSimpleList<void*>* plist = (BSSimpleList<void*>*)((ExtraFriendHitList*)apCopy)->pListHits; plist; plist = plist->m_pkNext)
        {
            if (!plist->GetItem())
                break;
        }
        break;
    case EXTRA_HEAD_TRACK_TARGET:
        ExtraDataList::SetHeadTrackTargetExtra(((ExtraHeadingTarget*)apCopy)->pheadingtarget);
        break;
    case EXTRA_POISON:
        SetPoison((AlchemyItem*)((ExtraPoison*)apCopy)->pPoison);
        break;
    case EXTRA_CELL3D:
        SetCell3D((NiNode*)((ExtraCell3D*)apCopy)->spCellNode);
        break;
    case EXTRA_WATERHEIGHT:
        ExtraDataList::SetWaterHeight(((ExtraWaterHeight*)apCopy)->fWaterHeight);
        break;
    case EXTRA_WATERTYPE:
        SetWaterType((TESWaterForm*)((ExtraCellWaterType*)apCopy)->pWater);
        break;
    case EXTRA_CELLMUSICTYPE:
        SetMusicType((CELL_MUSIC_TYPE)((ExtraCellMusicType*)apCopy)->cType);
        break;
    case EXTRA_CELL_CANOPYSHADOW_MASK:
    {
        _D3DLOCKED_RECT* prect;
        SetCanopyShadowMask(((ExtraCellCanopyShadowMask*)apCopy)->eState, ((ExtraCellCanopyShadowMask*)apCopy)->spMask, prect);
        prect->pBits = (void*)((ExtraCellCanopyShadowMask*)apCopy)->Rect.pBits;
        prect->Pitch = ((ExtraCellCanopyShadowMask*)apCopy)->Rect.Pitch;
        break;
    }
    case EXTRA_CLIMATE:
        SetClimate((TESClimate*)((ExtraCellClimate*)apCopy)->pClimate);
        break;
    case EXTRA_REFERENCE_POINTER:
        SetReferencePointer((TESObjectREFR*)((ExtraReferencePointer*)apCopy)->pRef);
        break;
    case EXTRA_PACKAGE:
        SetPackageExtra((TESPackage*)((ExtraPackage*)apCopy)->pPack, ((ExtraPackage*)apCopy)->iindex, (TESObjectREFR*)((ExtraPackage*)apCopy)->pTarg,
            ((ExtraPackage*)apCopy)->bActionComplete, ((ExtraPackage*)apCopy)->bActivated);
        break;
    case EXTRA_TRESPASS_PACKAGE:
        SetTrespassPackageExtra(((ExtraTresPassPackage*)apCopy)->pPack);
        break;
    case EXTRA_RUN_ONCE_PACKAGES:
        for (BSSimpleList<RunOncePackage*>* plist = ((ExtraRunOncePacks*)apCopy)->pPackageList; plist; plist = plist->m_pkNext)
        {
            RunOncePackage* pRun = plist->m_item;
            if (pRun)
                SetRunOnceExtraPackage(pRun->pPackage, pRun->cday);
        }
        break;
    case EXTRA_ORIGINAL_REFERENCE:
    case EXTRA_SCRIPT_MODIFIER_NOTUSED:
        SetOriginalReferenceExtra(((ExtraOriginalReference*)apCopy)->pReference);
        break;
    case EXTRA_ENABLESTATEPARENT:
        SetEnableStateParent((TESObjectREFR*)((ExtraEnableStateParent*)apCopy)->pParent);
        SetEnableStateParentFlags((UInt8)((ExtraEnableStateParent*)apCopy)->cFlags);
        break;
    case EXTRA_TELEPORTMARKER:
        SetRandomTeleportMarker((TESObjectREFR*)((ExtraRandomTeleportMarker*)apCopy)->pMarker);
        break;
    case EXTRA_MERCHANTCONTAINER:
        SetMerchantContainer((TESObjectREFR*)((ExtraMerchantContainer*)apCopy)->pContainer);
        break;
    case EXTRA_TRAVELHORSE:
        SetTravelHorse((TESObjectREFR*)((ExtraTravelHorse*)apCopy)->pHorse);
        break;
    case EXTRA_XTARGET:
        SetXTarget(((ExtraXTarget*)apCopy)->pTarget);
        break;
    case EXTRA_LEVCREA_MOD:
        SetLevCreaModifier(((ExtraLevCreaModifier*)apCopy)->iModifier);
        break;
    case EXTRA_REFRACTION_PROPERTY:
        SetRefractionPropertyExtra(true, ((ExtraRefractionProperty*)apCopy)->fRefractionPower);
        break;
    case EXTRA_CANNOTWEAR:
        SetCanNotWear(true);
        break;
    default:
        Warning("No Copy function available for Extra Data type %i.", (UInt32)apCopy->GetExtraType());
        break;
    }
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00428920 XB1.2.1 0x82133388 PC1.2 0x00428730 PC1.1 0x00426BF0 PC1.0 0x00426CE0 XB1.0 ?.
void ExtraDataList::CopyList(ExtraDataList* apCopy)
{
    RemoveAllCopyableExtra(true);
    BaseExtraList::ExtraCritSection.Enter("ExtraDataList::CopyList");
    if (apCopy)
    {
        for (BSExtraData* pwork = apCopy->pHead; pwork; pwork = pwork->GetNext())
            AddExtraCopy(pwork);
    }
    BaseExtraList::ExtraCritSection.Leave();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00428970 XB1.2.1 0x821336F0 PC1.2 0x00428780 PC1.1 0x00426C40 PC1.0 0x00426D30 XB1.0 ?.
void ExtraDataList::CopyListForContainer(ExtraDataList* apCopy, bool abDontRemove)
{
    BaseExtraList::ExtraCritSection.Enter("ExtraDataList::CopyListForContainer");
    BSExtraData* work = apCopy->pHead;
    while (work)
    {
        bool bflag = true;
        switch (work->GetExtraType())
        {
        case EXTRA_WORN:
        case EXTRA_WORN_LEFT:
        case EXTRA_REFERENCE_POINTER:
        case EXTRA_OWNERSHIP:
        case EXTRA_GLOBAL:
        case EXTRA_RANK:
        case EXTRA_HEALTH:
        case EXTRA_USES:
        case EXTRA_TIMELEFT:
        case EXTRA_CHARGE:
        case EXTRA_SOUL:
        case EXTRA_LEVELITEM:
        case EXTRA_SCALE:
        case EXTRA_POISON:
        case EXTRA_BOUND_ARMOR:
        case EXTRA_QUICK_KEY:
            AddExtraCopy(work);
            if (work->GetExtraType() != EXTRA_SCALE && !abDontRemove)
            {
                apCopy->RemoveExtra(work, true);
                work = apCopy->pHead;
                bflag = false;
            }
            break;
        case EXTRA_SCRIPT:
            AddExtraCopy(work);
            if (!abDontRemove)
            {
                apCopy->RemoveExtra(work, false);
                work = apCopy->pHead;
                bflag = false;
            }
            break;
        }
        if (work && bflag)
            work = work->GetNext();
    }
    BaseExtraList::ExtraCritSection.Leave();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00428A60 XB1.2.1 0x821338F0 PC1.2 0x00428870 PC1.1 0x00426D30 PC1.0 0x00426E20 XB1.0 ?.
void ExtraDataList::DuplicateExtraListForContainer(ExtraDataList* apCopy)
{
    BaseExtraList::ExtraCritSection.Enter("ExtraDataList::DuplicateExtraListForContainer");
    for (BSExtraData* work = apCopy->GetHead(); work; work = work->GetNext())
    {
        switch (work->GetExtraType())
        {
        case EXTRA_SCRIPT:
        case EXTRA_WORN:
        case EXTRA_WORN_LEFT:
        case EXTRA_REFERENCE_POINTER:
        case EXTRA_OWNERSHIP:
        case EXTRA_GLOBAL:
        case EXTRA_RANK:
        case EXTRA_COUNT:
        case EXTRA_HEALTH:
        case EXTRA_USES:
        case EXTRA_TIMELEFT:
        case EXTRA_CHARGE:
        case EXTRA_SOUL:
        case EXTRA_LEVELITEM:
        case EXTRA_SCALE:
        case EXTRA_POISON:
        case EXTRA_BOUND_ARMOR:
        case EXTRA_QUICK_KEY:
            AddExtraCopy(work);
            break;
        }
    }
    BaseExtraList::ExtraCritSection.Leave();
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00428B10 XB1.2.1 0x82133A80 PC1.2 0x00428920 PC1.1 0x00426DE0 PC1.0 0x00426ED0 XB1.0 ?.
void ExtraDataList::CopyListForReference(ExtraDataList* apCopy, bool abremove)
{
    BaseExtraList::ExtraCritSection.Enter("ExtraDataList::CopyListForReference");
    BSExtraData* work = apCopy->pHead;
    while (work)
    {
        bool bnext = true;
        switch (work->GetExtraType())
        {
        case EXTRA_WORN:
        case EXTRA_REFERENCE_POINTER:
        case EXTRA_OWNERSHIP:
        case EXTRA_GLOBAL:
        case EXTRA_RANK:
        case EXTRA_HEALTH:
        case EXTRA_USES:
        case EXTRA_TIMELEFT:
        case EXTRA_CHARGE:
        case EXTRA_SOUL:
        case EXTRA_LEVELITEM:
        case EXTRA_SCALE:
        case EXTRA_POISON:
            AddExtraCopy(work);
            if (abremove)
            {
                apCopy->RemoveExtra(work, true);
                work = apCopy->pHead;
                bnext = false;
            }
            break;
        case EXTRA_SCRIPT:
            if (abremove)
            {
                AddExtraCopy(work);
                apCopy->RemoveExtra(work, false);
                work = apCopy->pHead;
                bnext = false;
            }
            else
            {
                Script* pScript = ((ExtraDataList*)apCopy)->GetScript();
                AddExtra(new ExtraScript(pScript));
                ScriptLocals* eventList = ((ExtraDataList*)apCopy)->GetScript()->CloneLocals();
                ExtraScript* pextra = (ExtraScript*)GetExtraData(EXTRA_SCRIPT);
                if (pextra)
                    pextra->pScriptVars = eventList;
            }
            break;
        }
        if (work && bnext)
            work = work->GetNext();
    }
    BaseExtraList::ExtraCritSection.Leave();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool ExtraDataList::LoadLeveledRegionListChunk(TESFile* apFile)
{
    UInt32 size = apFile->GetChunkSize();
    UInt32 iCount = size >> 2;
    if (size & 3)
    {
        Warning("Invalid Extra Data - Region List in file \"%s\".", apFile->GetFilename());
        return false;
    }
    TESRegionList* list = new TESRegionList(false);
    UInt32* ids = new UInt32[iCount];
    apFile->GetChunkData(ids, size);
    for (UInt32 i = 0; i < iCount; i++)
    {
        TESForm::AddCompileIndex(ids[i], apFile);
        TESRegion* region = pDataHandler->GetRegionList()->Find(ids[i]);
        if (region)
        {
            list->Add(region);
        }
    }
    SetRegionList(list);
    operator delete(ids);
    return true;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0041E550 XB1.2.1 0x82133DC8 PC1.2 0x0041E370 PC1.1 0x0041CEF0 PC1.0 0x0041D060 XB1.0 ?.
bool ExtraDataList::CompareList(ExtraDataList* apCompare)
{
    BaseExtraList::ExtraCritSection.Enter("ExtraDataList::CompareList");
    BSExtraData* work;
    UInt8 type;
    work = apCompare->pHead;
    while (work)
    {
        if (ExtraDataList::IsCopyableExtra(work))
        {
            type = work->GetExtraType();
            BSExtraData* apExtra = GetExtraData(type);
            if (!apExtra || apExtra->Compare(work))
            {
                BaseExtraList::ExtraCritSection.Leave();
                return true;
            }
        }
        work = work->GetNext();
    }
    UInt32 otherCount = apCompare->ItemsInList();
    if (ItemsInList() != otherCount)
    {
        for (work = this->pHead; work; work = work->GetNext())
        {
            if (ExtraDataList::IsCopyableExtra(work))
            {
                type = work->GetExtraType();
                if (!apCompare->GetExtraData(type))
                {
                    BaseExtraList::ExtraCritSection.Leave();
                    return true;
                }
            }
        }
    }
    BaseExtraList::ExtraCritSection.Leave();
    return false;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00422F10 XB1.2.1 0x82133ED0 PC1.2 0x00422D20 PC1.1 0x0041FC30 PC1.0 0x0041FDA0 XB1.0 ?.
void ExtraDataList::Save()
{
    BaseExtraList::ExtraCritSection.Enter("ExtraDataList::Save");
    for (BSExtraData* pItem = pHead; pItem; pItem = pItem->GetNext())
    {
        switch (pItem->GetExtraType())
        {
        case EXTRA_ACTION:
        {
            UInt32 itemp = ((ExtraAction*)pItem)->eAction;
            TESForm::AddChunk(XACT_ID, &itemp, 4);
            break;
        }
        case EXTRA_LOCK:
        {
            REFR_LOCK* pLock = ((ExtraLock*)pItem)->pLock;
            REFR_LOCK::ReadWriteData rwData;
            memset(&rwData, 0, sizeof(rwData));
            rwData.cFlags = pLock->cFlags;
            rwData.cBaseLevel = pLock->cBaseLevel;
            if (pLock->pKey)
                rwData.pKey = pLock->pKey->GetFormID();
            TESForm::AddChunk(XLOC_ID, &rwData, 0xC);
            break;
        }
        case EXTRA_TELEPORT:
            ((ExtraTeleport*)pItem)->pTeleportData->Save();
            break;
        case EXTRA_MAPMARKER:
            TESForm::AddChunk(XMRK_ID);
            ((ExtraMapMarker*)pItem)->pMapData->Save();
            break;
        case EXTRA_OWNERSHIP:
        {
            UInt32 tempint = ((ExtraOwnership*)pItem)->pOwner->GetFormID();
            TESForm::AddChunk(XOWN_ID, &tempint, 4);
            break;
        }
        case EXTRA_GLOBAL:
        {
            UInt32 tempint = ((ExtraGlobal*)pItem)->pGlobal->GetFormID();
            TESForm::AddChunk(XGLB_ID, &tempint, 4);
            break;
        }
        case EXTRA_RANK:
        {
            UInt32 itemp = ((ExtraRank*)pItem)->iRank;
            TESForm::AddChunk(XRNK_ID, &itemp, 4);
            break;
        }
        case EXTRA_COUNT:
        {
            SInt32 itemp = ((ExtraCount*)pItem)->iCount;
            TESForm::AddChunk(XCNT_ID, &itemp, 4);
            break;
        }
        case EXTRA_HEALTH:
        {
            SInt32 itemp = (SInt32)((ExtraHealth*)pItem)->fHealth;
            TESForm::AddChunk(XHLT_ID, &itemp, 4);
            break;
        }
        case EXTRA_USES:
        {
            UInt32 itemp = ((ExtraUses*)pItem)->cUses;
            TESForm::AddChunk(XUSE_ID, &itemp, 4);
            break;
        }
        case EXTRA_TIMELEFT:
        {
            float itemp = ((ExtraTimeLeft*)pItem)->fTime;
            TESForm::AddChunk(XTIM_ID, &itemp, 4);
            break;
        }
        case EXTRA_CHARGE:
        {
            float itemp = ((ExtraCharge*)pItem)->fCharge;
            TESForm::AddChunk(XCHG_ID, &itemp, 4);
            break;
        }
        case EXTRA_SOUL:
            TESForm::AddChunk(XSOL_ID, (const char*)&((ExtraSoul*)pItem)->cSoul, 1);
            break;
        case EXTRA_POISON:
        {
            UInt32 tempint = ((ExtraPoison*)pItem)->pPoison->GetFormID();
            TESForm::AddChunk(XPSN_ID, &tempint, 4);
            break;
        }
        case EXTRA_SEED:
        {
            UInt8 itemp = GetSeedIndex();
            TESForm::AddChunk(XSED_ID, &itemp, 1);
            break;
        }
        case EXTRA_REGIONLIST:
        {
            BSSimpleList<TESRegion*>* list = ((ExtraRegionList*)pItem)->pList;
            UInt32 n = 0;
            for (BSSimpleList<TESRegion*>* pcurrent = list; pcurrent; pcurrent = pcurrent->m_pkNext)
            {
                if (pcurrent->m_item)
                    n++;
            }
            UInt32 iCount = n;
            if (iCount > 0)
            {
                UInt32* parray = new UInt32[iCount];
                UInt32* out = parray;
                for (; list; list = list->m_pkNext)
                    *out++ = list->m_item->GetFormID();
                TESForm::AddChunk(XCLR_ID, parray, iCount * 4);
                delete parray;
            }
            break;
        }
        case EXTRA_WATERHEIGHT:
        {
            float itemp = ((ExtraWaterHeight*)pItem)->fWaterHeight;
            TESForm::AddChunk(XCLW_ID, &itemp, 4);
            break;
        }
        case EXTRA_CLIMATE:
        {
            UInt32 tempint = ((ExtraCellClimate*)pItem)->pClimate->GetFormID();
            TESForm::AddChunk(XCCM_ID, &tempint, 4);
            break;
        }
        case EXTRA_WATERTYPE:
        {
            UInt32 tempint = ((ExtraCellWaterType*)pItem)->pWater->GetFormID();
            TESForm::AddChunk(XCWT_ID, &tempint, 4);
            break;
        }
        case EXTRA_CELLMUSICTYPE:
            TESForm::AddChunk(XCMT_ID, (const char*)&((ExtraCellMusicType*)pItem)->cType, 1);
            break;
        case EXTRA_PACKAGESTARTLOC:
        {
            ExtraPackageStartLocation* start = (ExtraPackageStartLocation*)pItem;
            WORLD_LOCATION::ReadWriteData saveData;
            saveData.pLocationForm = start->worldLoc.pLocationForm->GetFormID();
            saveData.locPt = start->worldLoc.locPt;
            TESForm::AddChunk(XPSL_ID, &saveData, 0x14);
            break;
        }
        case EXTRA_RAGDOLLDATA:
            ((ExtraRagDollData*)pItem)->pRagDollData->Save();
            break;
        case EXTRA_DISTANTDATA:
        {
            NiPoint3 normal = ((ExtraDistantData*)pItem)->LandNormal;
            TESForm::AddChunk(XLOD_ID, &normal, 0xC);
            break;
        }
        case EXTRA_ENABLESTATEPARENT:
        {
            ExtraEnableStateParent* parent = (ExtraEnableStateParent*)pItem;
            if (parent->pParent)
            {
                ExtraEnableStateParent::EnableStateParentFileData filedata;
                memset(&filedata, 0, sizeof(filedata));
                filedata.iParentID = parent->pParent->GetFormID();
                filedata.cFlags = parent->cFlags;
                TESForm::AddChunk(XESP_ID, &filedata, 8);
            }
            break;
        }
        case EXTRA_TELEPORTMARKER:
        {
            TESForm* form = ((ExtraRandomTeleportMarker*)pItem)->pMarker;
            if (form)
            {
                UInt32 tempint = form->GetFormID();
                TESForm::AddChunk(XRTM_ID, &tempint, 4);
            }
            break;
        }
        case EXTRA_MERCHANTCONTAINER:
        {
            TESForm* form = ((ExtraMerchantContainer*)pItem)->pContainer;
            if (form)
            {
                UInt32 tempint = form->GetFormID();
                TESForm::AddChunk(XMRC_ID, &tempint, 4);
            }
            break;
        }
        case EXTRA_TRAVELHORSE:
        {
            TESForm* form = ((ExtraTravelHorse*)pItem)->pHorse;
            if (form)
            {
                UInt32 tempint = form->GetFormID();
                TESForm::AddChunk(XHRS_ID, &tempint, 4);
            }
            break;
        }
        case EXTRA_XTARGET:
        {
            TESForm* form = ((ExtraXTarget*)pItem)->pTarget;
            if (form)
            {
                UInt32 tempint = form->GetFormID();
                TESForm::AddChunk(XTRG_ID, &tempint, 4);
            }
            break;
        }
        case EXTRA_LEVCREA_MOD:
            TESForm::AddChunk(XLCM_ID, (UInt32)((ExtraLevCreaModifier*)pItem)->iModifier);
            break;
        }
    }
    BaseExtraList::ExtraCritSection.Leave();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004259E0 XB1.2.1 0x82134590 PC1.2 0x004257F0 PC1.1 0x004235B0 PC1.0 0x004236B0 XB1.0 ?.
void ExtraDataList::Load(TESFile* apFile, TESForm* apOwner)
{
    switch ((SInt32)apFile->GetTESChunk())
    {
    case 'COLX':
        {
            ExtraLock* pExtra = (ExtraLock*)GetExtraData(EXTRA_LOCK);
            REFR_LOCK* pLock;
            if (!pExtra)
            {
                pLock = new REFR_LOCK;
                pExtra = new ExtraLock(pLock);
                AddExtra(pExtra);
            }
            else
                pLock = pExtra->pLock;
            UInt32 isize = apFile->GetChunkSize();
            if (isize == 0xC)
#ifdef VIBLIVION  // file layout: level, key ID, flags (4 bytes each)
            {
                static const DiskField kFields[] = { VIBLIVION_DISK_FIELD(REFR_LOCK, cBaseLevel, 0),
                    VIBLIVION_DISK_FIELD(REFR_LOCK, pKey, 4), VIBLIVION_DISK_FIELD(REFR_LOCK, cFlags, 8) };
                UInt8 aucDisk[0xC];
                apFile->GetChunkData(aucDisk, isize);
                DiskToMem(pLock, aucDisk, isize, kFields, VIBLIVION_DISK_COUNT(kFields));
            }
#else
                apFile->GetChunkData(pLock, isize);
#endif
            else if (isize == 0x10)
            {
                OLD_REFR_LOCK::ReadWriteData olddata;
                apFile->GetChunkData(&olddata, isize);
                pLock->cFlags = olddata.cFlags;
                pLock->cBaseLevel = olddata.cLevel;
                pLock->pKey = (TESKey*)(TESForm*)(uintptr_t)olddata.pKey;
            }
            else
            {
                Warning("Unrecognized format for lock data in file '%s'.", apFile->GetFilename());
                RemoveExtra(pExtra, true);
                pLock = 0;
            }
            if (pLock)
                pLock->cFlags |= 1;
        }
        break;
    case 'LETX':
        {
            DoorTeleportData* pTel = GetTeleport();
            if (!pTel)
            {
                pTel = new DoorTeleportData;
                SetTeleportPtr(pTel);
            }
            pTel->Load(apFile);
        }
        break;
    case 'KRMX':
        {
            MapMarkerData* pmapdata = GetMapMarkerData();
            if (!pmapdata)
            {
                pmapdata = new MapMarkerData;
                SetMapMarkerPtr(pmapdata);
            }
            pmapdata->Load(apFile);
        }
        break;
    case 'RLCX':
        {
            UInt32 isize = apFile->GetChunkSize();
            SInt32 iCount = isize >> 2;
            if (isize & 3)
            {
                Warning("Invalid Extra Data - Region List in file \"%s\".", apFile->GetFilename());
                break;
            }
            TESRegionList* plist = new TESRegionList(false);
            UInt32* iIDs = new UInt32[iCount];
            apFile->GetChunkData(iIDs, isize);
            for (UInt32 i = 0; i < iCount; i++)
            {
                TESForm::AddCompileIndex(iIDs[i], apFile);
                TESRegion* pregion = pDataHandler->GetRegionList()->Find(iIDs[i]);
                if (pregion)
                    plist->Add(pregion);
            }
            SetRegionList(plist);
            operator delete(iIDs);
        }
        break;
    case 'DGRX':
        {
            ExtraRagDollData* pextra = (ExtraRagDollData*)GetExtraData(EXTRA_RAGDOLLDATA);
            if (!pextra)
            {
                pextra = new ExtraRagDollData;
                pextra->pRagDollData = new RagDollData;
                AddExtra(pextra);
            }
            if (!pextra->pRagDollData->Load(apFile))
            {
                Warning("Failed to load RagDoll Data.");
                RemoveExtra(pextra, true);
            }
        }
        break;
    case 'CRMX':
        {
            TESObjectREFR* ref = 0;
            apFile->GetChunkData((UInt32&)ref);
            SetMerchantContainer(ref);
        }
        break;
    case 'BLGX':
        {
            TESGlobal* global = 0;
            apFile->GetChunkData((UInt32&)global);
            SetGlobal(global);
        }
        break;
    case 'DESX':
        {
            UInt8 itemp = 0;
            if (apFile->GetChunkSize() == 4)
            {
                UInt32 ioldseed = 0;
                apFile->GetChunkData(ioldseed);
                itemp = ioldseed;
            }
            else
            {
                apFile->GetChunkData(&itemp, 1);
            }
            SetSeedIndex(itemp);
        }
        break;
    case 'ESUX':
        {
            SInt32 iUse = 0;
            apFile->GetChunkData(iUse);
            SetUses(iUse);
        }
        break;
    case 'DOLX':
        {
            NiPoint3 normal;
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 0.97f;
            apFile->GetChunkData(&normal, 0xC);
            SetDistantDataNormal(normal);
        }
        break;
    case 'GHCX':
        {
            float fCharge = 0.0f;
            apFile->GetChunkData(fCharge);
            SetCharge(fCharge);
        }
        break;
    case 'KNRX':
        {
            SInt32 iRank = 0;
            apFile->GetChunkData(iRank);
            SetRank(iRank);
        }
        break;
    case 'ICPX':
        apFile->NextChunk();
        break;
    case 'GRTX':
        {
            void* target = 0;
            apFile->GetChunkData((UInt32&)target);
            SetXTarget((TESObjectREFR*)target);
        }
        break;
    case 'LSPX':
        {
            WORLD_LOCATION::ReadWriteData rwData;
            memset(&rwData, 0, sizeof(rwData));
            apFile->GetChunkData(&rwData, 0x14);
            SetPackageStartLocation((TESWorldSpace*)(uintptr_t)rwData.pLocationForm, 0, rwData.locPt, rwData.fZRot);
        }
        break;
    case 'LOSX':
        if (apFile->GetChunkSize() == 1)
        {
            char cSoul = 0;
            apFile->GetChunkData(&cSoul, 1);
            SetSoul((SOUL_LEVEL)cSoul);
        }
        break;
    case 'MCCX':
        {
            TESClimate* climate = 0;
            apFile->GetChunkData((UInt32&)climate);
            SetClimate(climate);
        }
        break;
    case 'MTRX':
        {
            TESObjectREFR* ref = 0;
            apFile->GetChunkData((UInt32&)ref);
            SetRandomTeleportMarker(ref);
        }
        break;
    case 'MITX':
        {
            float fTime = 0.0f;
            apFile->GetChunkData(fTime);
            SetTimeLeft(fTime);
        }
        break;
    case 'WLCX':
        {
            float fWaterHeight = 0.0f;
            apFile->GetChunkData(fWaterHeight);
            ExtraDataList::SetWaterHeight(fWaterHeight);
        }
        break;
    case 'NSPX':
        {
            void* poison = 0;
            apFile->GetChunkData((UInt32&)poison);
            SetPoison((AlchemyItem*)poison);
        }
        break;
    case 'PSEX':
        {
            struct
            {
                TESObjectREFR* ref;
                UInt32 flags;
            } olddata = { 0 };
#ifdef VIBLIVION  // file layout: reference ID, flags
            UInt32 auiDisk[2] = { 0, 0 };
            apFile->GetChunkData(auiDisk, 8);
            olddata.ref = (TESObjectREFR*)(uintptr_t)auiDisk[0];
            olddata.flags = auiDisk[1];
#else
            apFile->GetChunkData(&olddata, 8);
#endif
            SetEnableStateParent(olddata.ref);
            SetEnableStateParentFlags(olddata.flags);
        }
        break;
    case 'NWOX':
        {
            TESForm* owner = 0;
            apFile->GetChunkData((UInt32&)owner);
            SetOwnership(owner);
        }
        break;
    case 'SRHX':
        {
            TESObjectREFR* horse = 0;
            apFile->GetChunkData((UInt32&)horse);
            SetTravelHorse(horse);
        }
        break;
    case 'TMCX':
        {
            char ctype = 0;
            apFile->GetChunkData(&ctype, 1);
            SetMusicType((CELL_MUSIC_TYPE)ctype);
        }
        break;
    case 'TLHX':
        {
            SInt32 iHealth = 0;
            apFile->GetChunkData(iHealth);
            SetHealth((float)iHealth);
        }
        break;
    case 'TCAX':
        {
            UInt32 tempint = 0;
            apFile->GetChunkData(tempint);
            SetActionFlag((OBJECT_ACTION)tempint);
        }
        break;
    case 'TNCX':
        {
            SInt32 iCount = 0;
            apFile->GetChunkData(iCount);
            SetCount(iCount);
        }
        break;
    case 'TWCX':
        {
            void* water = 0;
            apFile->GetChunkData((UInt32&)water);
            SetWaterType((TESWaterForm*)water);
        }
        break;
    case 'MCLX':
        {
            SInt32 ival = 0;
            apFile->GetChunkData(ival);
            SetLevCreaModifier(ival);
        }
        break;
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00426270 XB1.2.1 0x82135260 PC1.2 0x00426080 PC1.1 0x00426F90 PC1.0 0x00427080 XB1.0 ?.
void ExtraDataList::InitItem(TESForm* apOwner)
{
    BaseExtraList::ExtraCritSection.Enter("ExtraDataList::InitItem");
    BSExtraData* pItem = pHead;
    TESFile* pownerFile = apOwner->GetFile(-1);
    while (pItem)
    {
        BSExtraData* pNext = pItem->GetNext();
        UInt32 tempID;
        switch (pItem->GetExtraType())
        {
        case EXTRA_LOCK:
        {
            REFR_LOCK* pLock = ((ExtraLock*)pItem)->pLock;
            if (pLock->pKey)
            {
                tempID = (UInt32)(uintptr_t)pLock->pKey;
                TESForm::AddCompileIndex(tempID, pownerFile);
                pLock->pKey = dynamic_cast<TESKey*>(TESForm::GetFormByNumericID(tempID));
                if (!pLock->pKey)
                {
                    Warning("Unable to find key %08X for lock data. Lock will be removed.", tempID);
                    RemoveExtra(pItem, true);
                }
            }
            break;
        }
        case EXTRA_TELEPORT:
            if (!((ExtraTeleport*)pItem)->pTeleportData->InitItem(apOwner))
                RemoveExtra(pItem, true);
            break;
        case EXTRA_OWNERSHIP:
            tempID = (UInt32)(uintptr_t)((ExtraOwnership*)pItem)->pOwner;
            TESForm::AddCompileIndex(tempID, pownerFile);
            ((ExtraOwnership*)pItem)->pOwner = TESForm::GetFormByNumericID(tempID);
            if (!((ExtraOwnership*)pItem)->pOwner)
            {
                Warning("Unable to find ownership owner form %08X. Ownership will be removed.", tempID);
                RemoveExtra(pItem, true);
            }
            break;
        case EXTRA_GLOBAL:
            tempID = (UInt32)(uintptr_t)((ExtraGlobal*)pItem)->pGlobal;
            TESForm::AddCompileIndex(tempID, pownerFile);
            ((ExtraGlobal*)pItem)->pGlobal = dynamic_cast<TESGlobal*>(TESForm::GetFormByNumericID(tempID));
            if (!((ExtraGlobal*)pItem)->pGlobal)
            {
                Warning("Unable to find ownership condition global %08X. Ownership will be removed.", tempID);
                RemoveExtra(pItem, true);
            }
            break;
        case EXTRA_POISON:
            tempID = (UInt32)(uintptr_t)((ExtraPoison*)pItem)->pPoison;
            TESForm::AddCompileIndex(tempID, pownerFile);
            ((ExtraPoison*)pItem)->pPoison = dynamic_cast<AlchemyItem*>(TESForm::GetFormByNumericID(tempID));
            if (!((ExtraPoison*)pItem)->pPoison)
            {
                Warning("Unable to find poison %08X. Poison data will be removed.", tempID);
                RemoveExtra(pItem, true);
            }
            break;
        case EXTRA_CLIMATE:
            tempID = (UInt32)(uintptr_t)((ExtraCellClimate*)pItem)->pClimate;
            TESForm::AddCompileIndex(tempID, pownerFile);
            ((ExtraCellClimate*)pItem)->pClimate = dynamic_cast<TESClimate*>(TESForm::GetFormByNumericID(tempID));
            if (!((ExtraCellClimate*)pItem)->pClimate)
            {
                Warning("Unable to find cell climate %08X. Climate data will be removed.", tempID);
                RemoveExtra(pItem, true);
            }
            break;
        case EXTRA_WATERTYPE:
            tempID = (UInt32)(uintptr_t)((ExtraCellWaterType*)pItem)->pWater;
            TESForm::AddCompileIndex(tempID, pownerFile);
            ((ExtraCellWaterType*)pItem)->pWater = dynamic_cast<TESWaterForm*>(TESForm::GetFormByNumericID(tempID));
            if (!((ExtraCellWaterType*)pItem)->pWater)
            {
                Warning("Unable to find cell water type %08X. Water data will be removed.", tempID);
                RemoveExtra(pItem, true);
            }
            break;
        case EXTRA_PACKAGESTARTLOC:
            tempID = (UInt32)(uintptr_t)((ExtraPackageStartLocation*)pItem)->worldLoc.pLocationForm;
            TESForm::AddCompileIndex(tempID, pownerFile);
            ((ExtraPackageStartLocation*)pItem)->worldLoc.pLocationForm = TESForm::GetFormByNumericID(tempID);
            if (!((ExtraPackageStartLocation*)pItem)->worldLoc.pLocationForm)
            {
                Warning("Unable to find package start location cell %08X. Package start location extra data will be removed.", tempID);
                RemoveExtra(pItem, true);
            }
            break;
        case EXTRA_ENABLESTATEPARENT:
        {
            tempID = (UInt32)(uintptr_t)((ExtraEnableStateParent*)pItem)->pParent;
            TESForm::AddCompileIndex(tempID, pownerFile);
            ((ExtraEnableStateParent*)pItem)->pParent = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(tempID));
            if (!((ExtraEnableStateParent*)pItem)->pParent)
            {
                Warning("Unable to find enable state parent %08X. Enable state parent data will be removed.", tempID);
                RemoveExtra(pItem, true);
                break;
            }
            TESObjectREFR* pchild = dynamic_cast<TESObjectREFR*>(apOwner);
            if (pchild && pchild->CheckEnableParentLoop())
            {
                ((ExtraEnableStateParent*)pItem)->pParent->GetExtra()->AddEnableStateChild(pchild);
            }
            else
            {
                Warning("Enable state parent loop detected. Parent removed.");
                RemoveExtra(pItem, true);
            }
            break;
        }
        case EXTRA_TELEPORTMARKER:
            tempID = (UInt32)(uintptr_t)((ExtraRandomTeleportMarker*)pItem)->pMarker;
            TESForm::AddCompileIndex(tempID, pownerFile);
            ((ExtraRandomTeleportMarker*)pItem)->pMarker = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(tempID));
            if (!((ExtraRandomTeleportMarker*)pItem)->pMarker)
            {
                Warning("Unable to find random door teleport marker %08X. Random door teleport marker data will be removed.", tempID);
                RemoveExtra(pItem, true);
            }
            break;
        case EXTRA_MERCHANTCONTAINER:
            tempID = (UInt32)(uintptr_t)((ExtraMerchantContainer*)pItem)->pContainer;
            TESForm::AddCompileIndex(tempID, pownerFile);
            ((ExtraMerchantContainer*)pItem)->pContainer = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(tempID));
            if (!((ExtraMerchantContainer*)pItem)->pContainer)
            {
                Warning("Unable to find merchant container %08X. Merchant container data will be removed.", tempID);
                RemoveExtra(pItem, true);
            }
            break;
        case EXTRA_TRAVELHORSE:
        {
            tempID = (UInt32)(uintptr_t)((ExtraTravelHorse*)pItem)->pHorse;
            TESForm::AddCompileIndex(tempID, pownerFile);
            TESObjectREFR* horse = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(tempID));
            ((ExtraTravelHorse*)pItem)->pHorse = horse;
            if (horse && !horse->IsHorse())
                ((ExtraTravelHorse*)pItem)->pHorse = 0;
            if (!((ExtraTravelHorse*)pItem)->pHorse)
            {
                Warning("Unable to find travel horse %08X. Travel horse data will be removed.", tempID);
                RemoveExtra(pItem, true);
            }
            break;
        }
        case EXTRA_XTARGET:
            tempID = (UInt32)(uintptr_t)((ExtraXTarget*)pItem)->pTarget;
            TESForm::AddCompileIndex(tempID, pownerFile);
            ((ExtraXTarget*)pItem)->pTarget = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(tempID));
            if (!((ExtraXTarget*)pItem)->pTarget)
            {
                Warning("Unable to find XMarker target %08X. XMarker target data will be removed.", tempID);
                RemoveExtra(pItem, true);
            }
            break;
        }
        pItem = pNext;
    }
    BaseExtraList::ExtraCritSection.Leave();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041E620 XB1.2.1 ? PC1.2 0x0041E440 PC1.1 0x0041CFB0 PC1.0 0x0041D120 XB1.0 ?.
ExtraAnimSave* ExtraDataList::GetAnimSave()
{
    return (ExtraAnimSave*)GetExtraData(EXTRA_ANIM_SAVE);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E630 XB1.2.1 ? PC1.2 0x0041E450 PC1.1 0x0041CFC0 PC1.0 0x0041D130 XB1.0 ?.
Animation* ExtraDataList::GetAnimation()
{
    ExtraAnim* pExtra = (ExtraAnim*)GetExtraData(EXTRA_ANIM);
    return pExtra ? pExtra->pAnimation : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E650 XB1.2.1 ? PC1.2 0x0041E470 PC1.1 0x0041CFE0 PC1.0 0x0041D150 XB1.0 ?.
REFR_LIGHT* ExtraDataList::GetLight()
{
    ExtraLight* pExtra = (ExtraLight*)GetExtraData(EXTRA_LIGHT);
    return pExtra ? pExtra->pLight : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E670 XB1.2.1 ? PC1.2 0x0041E490 PC1.1 0x0041D000 PC1.0 0x0041D170 XB1.0 ?.
REFR_LIGHT* ExtraDataList::GetSpellEffectLight()
{
    // EXTRA_MAGIC_LIGHT is an ExtraLight stored under its own type.
    ExtraLight* pExtra = (ExtraLight*)GetExtraData(EXTRA_MAGIC_LIGHT);
    return pExtra ? pExtra->pLight : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E690 XB1.2.1 ? PC1.2 0x0041E4B0 PC1.1 0x0041D020 PC1.0 0x0041D190 XB1.0 ?.
REFR_LOCK* ExtraDataList::GetLock()
{
    ExtraLock* pExtra = (ExtraLock*)GetExtraData(EXTRA_LOCK);
    return pExtra ? pExtra->pLock : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E6B0 XB1.2.1 ? PC1.2 0x0041E4D0 PC1.1 0x0041D040 PC1.0 0x0041D1B0 XB1.0 ?.
DoorTeleportData* ExtraDataList::GetTeleport()
{
    ExtraTeleport* pExtra = (ExtraTeleport*)GetExtraData(EXTRA_TELEPORT);
    return pExtra ? pExtra->pTeleportData : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E6D0 XB1.2.1 ? PC1.2 0x0041E4F0 PC1.1 0x0041D060 PC1.0 0x0041D1D0 XB1.0 ?.
MapMarkerData* ExtraDataList::GetMapMarkerData()
{
    ExtraMapMarker* pExtra = (ExtraMapMarker*)GetExtraData(EXTRA_MAPMARKER);
    return pExtra ? pExtra->pMapData : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E6F0 XB1.2.1 ? PC1.2 0x0041E510 PC1.1 0x0041D080 PC1.0 0x0041D1F0 XB1.0 ?.
InventoryChanges* ExtraDataList::GetContainerChanges()
{
    ExtraContainerChanges* pChanges = (ExtraContainerChanges*)GetExtraData(EXTRA_CONTAINER_CHANGES);
    return pChanges ? pChanges->pChanges : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00420FC0 XB1.2.1 ? PC1.2 0x00420DE0 PC1.1 0x0041F540 PC1.0 0x0041F6B0 XB1.0 ?.
ExtraRefractionProperty* ExtraDataList::GetRefractionPropertyExtra()
{
    return (ExtraRefractionProperty*)GetExtraData(EXTRA_REFRACTION_PROPERTY);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E790 XB1.2.1 ? PC1.2 0x0041E5B0 PC1.1 0x0041D120 PC1.0 0x0041D290 XB1.0 ?.
TESObjectREFR* ExtraDataList::GetOriginalReference()
{
    BSExtraData* pExtra = GetExtraData(EXTRA_ORIGINAL_REFERENCE);
    return pExtra ? static_cast<ExtraOriginalReference*>(pExtra)->pReference : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E7B0 XB1.2.1 ? PC1.2 0x0041E5D0 PC1.1 0x0041D140 PC1.0 0x0041D2B0 XB1.0 ?.
TESForm* ExtraDataList::GetOwner()
{
    ExtraOwnership* pOwnership = (ExtraOwnership*)GetExtraData(EXTRA_OWNERSHIP);
    return pOwnership ? (TESForm*)pOwnership->pOwner : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E7D0 XB1.2.1 ? PC1.2 0x0041E5F0 PC1.1 0x0041D160 PC1.0 0x0041D2D0 XB1.0 ?.
TESGlobal* ExtraDataList::GetGlobal()
{
    BSExtraData* pGlobal = GetExtraData(EXTRA_GLOBAL);
    return pGlobal ? static_cast<ExtraGlobal*>(pGlobal)->pGlobal : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E810 XB1.2.1 0x82135780 PC1.2 0x0041E630 PC1.1 0x0041D1A0 PC1.0 0x0041D310 XB1.0 ?.
float ExtraDataList::GetHealth()
{
    ExtraHealth* pHealth = (ExtraHealth*)GetExtraData(EXTRA_HEALTH);
    if (pHealth)
        return pHealth->fHealth;
    return -1.0f;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E830 XB1.2.1 ? PC1.2 0x0041E650 PC1.1 0x0041D1C0 PC1.0 0x0041D330 XB1.0 ?.
UInt8 ExtraDataList::GetUses()
{
    ExtraUses* pUses = (ExtraUses*)GetExtraData(EXTRA_USES);
    if (pUses)
        return pUses->cUses;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041E850 XB1.2.1 ? PC1.2 0x0041E670 PC1.1 0x0041D1E0 PC1.0 0x0041D350 XB1.0 ?.
ExtraLeveledItem* ExtraDataList::GetLeveledItem()
{
    return (ExtraLeveledItem*)GetExtraData(EXTRA_LEVELITEM);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041DEF0 XB1.2.1 ? PC1.2 0x0041DD10 PC1.1 0x0041D1F0 PC1.0 0x0041D360 XB1.0 ?.
bool ExtraDataList::HasLeveledItem()
{
    bool result = false;
    if (iFlags[6] & 0x40)
        result = true;
    return result;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E860 XB1.2.1 ? PC1.2 0x0041E680 PC1.1 0x0041D200 PC1.0 0x0041D370 XB1.0 ?.
SInt16 ExtraDataList::GetCount()
{
    ExtraCount* pCount = (ExtraCount*)GetExtraData(EXTRA_COUNT);
    if (pCount)
        return pCount->iCount;
    return 1;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E880 XB1.2.1 ? PC1.2 0x0041E6A0 PC1.1 0x0041D220 PC1.0 0x0041D390 XB1.0 ?.
float ExtraDataList::GetTimeLeft()
{
    ExtraTimeLeft* pTimeLeft = (ExtraTimeLeft*)GetExtraData(EXTRA_TIMELEFT);
    if (pTimeLeft)
        return pTimeLeft->fTime;
    return -1.0f;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E8A0 XB1.2.1 ? PC1.2 0x0041E6C0 PC1.1 0x0041D240 PC1.0 0x0041D3B0 XB1.0 ?.
float ExtraDataList::GetCharge()
{
    ExtraCharge* pCharge = (ExtraCharge*)GetExtraData(EXTRA_CHARGE);
    if (pCharge)
        return pCharge->fCharge;
    return -1.0f;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E8C0 XB1.2.1 ? PC1.2 0x0041E6E0 PC1.1 0x0041D260 PC1.0 0x0041D3D0 XB1.0 ?.
SOUL_LEVEL ExtraDataList::GetSoul()
{
    ExtraSoul* pSoul = (ExtraSoul*)GetExtraData(EXTRA_SOUL);
    return (SOUL_LEVEL)(pSoul ? pSoul->cSoul : 0);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E8E0 XB1.2.1 ? PC1.2 0x0041E700 PC1.1 0x0041D280 PC1.0 0x0041D3F0 XB1.0 ?.
AlchemyItem* ExtraDataList::GetPoison()
{
    ExtraPoison* ppoison = (ExtraPoison*)GetExtraData(EXTRA_POISON);
    return ppoison ? (AlchemyItem*)ppoison->pPoison : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E900 XB1.2.1 ? PC1.2 0x0041E720 PC1.1 0x0041D2A0 PC1.0 0x0041D410 XB1.0 ?.
Script* ExtraDataList::GetScript()
{
    ExtraScript* pScript = (ExtraScript*)GetExtraData(EXTRA_SCRIPT);
    return pScript ? pScript->pScript : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E920 XB1.2.1 ? PC1.2 0x0041E740 PC1.1 0x0041D2C0 PC1.0 0x0041D430 XB1.0 ?.
ScriptLocals* ExtraDataList::GetScriptLocals()
{
    ExtraScript* pScript = (ExtraScript*)GetExtraData(EXTRA_SCRIPT);
    return pScript ? pScript->pScriptVars : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E940 XB1.2.1 ? PC1.2 0x0041E760 PC1.1 0x0041D2E0 PC1.0 0x0041D450 XB1.0 ?.
float ExtraDataList::GetScale()
{
    ExtraScale* pScale = (ExtraScale*)GetExtraData(EXTRA_SCALE);
    if (pScale)
        return pScale->fScale;
    return 1.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041DF00 XB1.2.1 ? PC1.2 0x0041DD20 PC1.1 0x0041D320 PC1.0 0x0041D490 XB1.0 ?.
bool ExtraDataList::GetGhost()
{
    return bGhost;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041DF10 XB1.2.1 0x821357C8 PC1.2 0x0041DD30 PC1.1 0x0041D330 PC1.0 0x0041D4A0 XB1.0 ?.
bool ExtraDataList::GetWorn(bool abwornleft)
{
    if (abwornleft)
        return bWornLeft;
    if (bWorn || bWornLeft)
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041DF60 XB1.2.1 ? PC1.2 0x0041DD80 PC1.1 0x0041EFA0 PC1.0 0x0041F110 XB1.0 ?.
bool ExtraDataList::GetCanNotWear()
{
    return bCannotWear;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E9B0 XB1.2.1 ? PC1.2 0x0041E7D0 PC1.1 0x0041D3A0 PC1.0 0x0041D510 XB1.0 ?.
WORLD_LOCATION* ExtraDataList::GetPackageStartLocation()
{
    ExtraPackageStartLocation* pExtra = (ExtraPackageStartLocation*)GetExtraData(EXTRA_PACKAGESTARTLOC);
    if (!pExtra)
        return (WORLD_LOCATION*)pExtra;
    return &pExtra->worldLoc;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004234D0 XB1.2.1 0x82135AB0 PC1.2 0x004232E0 PC1.1 0x00420290 PC1.0 0x00420400 XB1.0 ?.
ExtraTeleport* ExtraDataList::SetTeleportPtr(DoorTeleportData* apTeleport)
{
    ExtraTeleport* pExtra = (ExtraTeleport*)GetExtraData(EXTRA_TELEPORT);
    if (pExtra)
    {
        if (!apTeleport)
            RemoveExtra(pExtra, true);
        else
        {
            if (pExtra->pTeleportData)
                delete pExtra->pTeleportData;
            pExtra->pTeleportData = apTeleport;
        }
    }
    else if (apTeleport)
    {
        pExtra = new ExtraTeleport(apTeleport);
        AddExtra(pExtra);
    }
    return pExtra;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041EC10 XB1.2.1 ? PC1.2 0x0041EA30 PC1.1 0x0041D530 PC1.0 0x0041D6A0 XB1.0 ?.
void ExtraDataList::SetContainerChanges(InventoryChanges* apChanges)
{
    if (!apChanges)
        return;
    ExtraContainerChanges* pExtra = (ExtraContainerChanges*)GetExtraData(EXTRA_CONTAINER_CHANGES);
    if (pExtra)
        pExtra->pChanges = apChanges;
    else
        AddExtra(new ExtraContainerChanges(apChanges));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00423660 XB1.2.1 0x82135D28 PC1.2 0x00423470 PC1.1 0x00420400 PC1.0 0x00420570 XB1.0 ?.
void ExtraDataList::SetOwnership(TESForm* apOwner)
{
    ExtraOwnership* pOwnership = (ExtraOwnership*)GetExtraData(EXTRA_OWNERSHIP);
    if (pOwnership)
    {
        if (apOwner == 0)
            RemoveExtra(pOwnership, true);
        else
            pOwnership->pOwner = apOwner;
    }
    else if (apOwner != 0)
        AddExtra(new ExtraOwnership(apOwner));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00423720 XB1.2.1 0x82135DE8 PC1.2 0x00423530 PC1.1 0x004204B0 PC1.0 0x00420620 XB1.0 ?.
void ExtraDataList::SetGlobal(TESGlobal* apGlobal)
{
    ExtraGlobal* pGlobal = (ExtraGlobal*)GetExtraData(EXTRA_GLOBAL);
    if (pGlobal)
    {
        if (apGlobal == 0)
            RemoveExtra(pGlobal, true);
        else
            pGlobal->pGlobal = apGlobal;
    }
    else if (apGlobal != 0)
        AddExtra(new ExtraGlobal(apGlobal));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004237E0 XB1.2.1 0x82135EA8 PC1.2 0x004235F0 PC1.1 0x00420560 PC1.0 0x004206D0 XB1.0 ?.
void ExtraDataList::SetRank(SInt32 aiRank)
{
    ExtraRank* pRank = (ExtraRank*)GetExtraData(EXTRA_RANK);
    if (pRank)
    {
        if (aiRank == -1)
            RemoveExtra(pRank, true);
        else
            pRank->iRank = aiRank;
    }
    else if (aiRank != -1)
        AddExtra(new ExtraRank(aiRank));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041ECB0 XB1.2.1 0x82135F68 PC1.2 0x0041EAD0 PC1.1 0x0041D5C0 PC1.0 0x0041D730 XB1.0 ?.
void ExtraDataList::SetHealth(float afHealth)
{
    ExtraHealth* pHealth = (ExtraHealth*)GetExtraData(EXTRA_HEALTH);
    if (pHealth)
        pHealth->fHealth = afHealth;
    else
        AddExtra(new ExtraHealth(afHealth));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041ED50 XB1.2.1 0x82136008 PC1.2 0x0041EB70 PC1.1 0x0041D650 PC1.0 0x0041D7C0 XB1.0 ?.
void ExtraDataList::SetUses(UInt8 acUses)
{
    ExtraUses* pUses = (ExtraUses*)GetExtraData(EXTRA_USES);
    if (pUses)
        pUses->cUses = acUses;
    else
        AddExtra(new ExtraUses(acUses));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004238A0 XB1.2.1 0x821360A8 PC1.2 0x004236B0 PC1.1 0x00420620 PC1.0 0x00420790 XB1.0 ?.
void ExtraDataList::SetCount(SInt16 aiCount)
{
    ExtraCount* pcount = (ExtraCount*)GetExtraData(EXTRA_COUNT);
    if (aiCount == 0 || aiCount == 1)
    {
        if (pcount)
            RemoveExtra(pcount, true);
    }
    else if (pcount)
        pcount->iCount = aiCount;
    else
        AddExtra(new ExtraCount(aiCount));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041EDF0 XB1.2.1 0x82136180 PC1.2 0x0041EC10 PC1.1 0x0041D6E0 PC1.0 0x0041D850 XB1.0 ?.
void ExtraDataList::SetTimeLeft(float afTimeLeft)
{
    ExtraTimeLeft* pTimeLeft = (ExtraTimeLeft*)GetExtraData(EXTRA_TIMELEFT);
    if (pTimeLeft)
        pTimeLeft->fTime = afTimeLeft;
    else
        AddExtra(new ExtraTimeLeft(afTimeLeft));
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F070 XB1.2.1 ? PC1.2 0x0041EE90 PC1.1 0x0041D920 PC1.0 0x0041DA90 XB1.0 ?.
TESObjectREFR* ExtraDataList::GetHeadTrackTargetExtra()
{
    ExtraHeadingTarget* pheading = (ExtraHeadingTarget*)GetExtraData(EXTRA_HEAD_TRACK_TARGET);
    return pheading ? pheading->pheadingtarget : 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F090 XB1.2.1 0x821364C0 PC1.2 0x0041EEB0 PC1.1 0x0041D940 PC1.0 0x0041DAB0 XB1.0 ?.
void ExtraDataList::SetScript(Script* apScript)
{
    ExtraScript* pScript = (ExtraScript*)GetExtraData(EXTRA_SCRIPT);
    if (pScript)
        pScript->pScript = apScript;
    else
        AddExtra(new ExtraScript(apScript));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F130 XB1.2.1 ? PC1.2 0x0041EF50 PC1.1 0x0041D9D0 PC1.0 0x0041DB40 XB1.0 ?.
void ExtraDataList::SetScriptLocals(ScriptLocals* apScriptlocals)
{
    ExtraScript* pScript = (ExtraScript*)GetExtraData(EXTRA_SCRIPT);
    if (pScript)
        pScript->pScriptVars = apScriptlocals;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041F150 XB1.2.1 0x821366E8 PC1.2 0x0041EF70 PC1.1 0x0041D9F0 PC1.0 0x0041DB60 XB1.0 ?.
void ExtraDataList::SetGhost(bool abGhost)
{
    bool present = false;
    int bits = iFlags[4];
    if (bits & 0x20)
        present = true;
    if (abGhost)
    {
        if (!present)
            AddExtra(new ExtraGhost);
    }
    else if (present)
        RemoveGhost();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041F200 XB1.2.1 0x821367D8 PC1.2 0x0041F020 PC1.1 0x0041DA90 PC1.0 0x0041DC00 XB1.0 ?.
void ExtraDataList::SetWorn(bool abWorn, bool abwearleft)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)
    UInt32 bits = iFlags[3];
    bool has = false;
#endif
    if (abwearleft)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
        UInt32 bits = iFlags[3];
        bool has = false;
#endif
        if (bits & 0x10)
            has = true;
        if (abWorn)
        {
            if (!has)
                AddExtra(new ExtraWornLeft);
        }
        else if (has)
            RemoveExtra(EXTRA_WORN_LEFT);
    }
    else
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
        UInt32 bits = iFlags[3];
        bool has = false;
#endif
        if (bits & 0x08)
            has = true;
        if (abWorn)
        {
            if (!has)
                AddExtra(new ExtraWorn);
        }
        else if (has)
            RemoveExtra(EXTRA_WORN);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041DF50 XB1.2.1 ? PC1.2 0x0041DD70 PC1.1 0x0041DBF0 PC1.0 0x0041DD60 XB1.0 ?.
bool ExtraDataList::GetBoundArmor()
{
    return bBoundArmor;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F590 XB1.2.1 ? PC1.2 0x0041F3B0 PC1.1 0x0041DDF0 PC1.0 0x0041DF60 XB1.0 ?.
void ExtraDataList::RemoveAnimPtr()
{
    RemoveExtra(EXTRA_ANIM);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F5A0 XB1.2.1 ? PC1.2 0x0041F3C0 PC1.1 0x0041DE00 PC1.0 0x0041DF70 XB1.0 ?.
void ExtraDataList::RemoveAnimSave()
{
    RemoveExtra(EXTRA_ANIM_SAVE);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F5D0 XB1.2.1 ? PC1.2 0x0041F3F0 PC1.1 0x0041DE30 PC1.0 0x0041DFA0 XB1.0 ?.
void ExtraDataList::RemoveLockPtr()
{
    RemoveExtra(EXTRA_LOCK);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F5E0 XB1.2.1 ? PC1.2 0x0041F400 PC1.1 0x0041DE40 PC1.0 0x0041DFB0 XB1.0 ?.
void ExtraDataList::RemoveTeleportPtr()
{
    RemoveExtra(EXTRA_TELEPORT);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F5F0 XB1.2.1 ? PC1.2 0x0041F410 PC1.1 0x0041DE50 PC1.0 0x0041DFC0 XB1.0 ?.
void ExtraDataList::RemoveContainerChanges()
{
    RemoveExtra(EXTRA_CONTAINER_CHANGES);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F600 XB1.2.1 ? PC1.2 0x0041F420 PC1.1 0x0041DE60 PC1.0 0x0041DFD0 XB1.0 ?.
void ExtraDataList::RemoveOwnership()
{
    RemoveExtra(EXTRA_OWNERSHIP);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F610 XB1.2.1 ? PC1.2 0x0041F430 PC1.1 0x0041DE70 PC1.0 0x0041DFE0 XB1.0 ?.
void ExtraDataList::RemoveHealth()
{
    RemoveExtra(EXTRA_HEALTH);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F640 XB1.2.1 ? PC1.2 0x0041F460 PC1.1 0x0041DEA0 PC1.0 0x0041E010 XB1.0 ?.
void ExtraDataList::RemoveCharge()
{
    RemoveExtra(EXTRA_CHARGE);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F690 XB1.2.1 ? PC1.2 0x0041F4B0 PC1.1 0x0041DEF0 PC1.0 0x0041E060 XB1.0 ?.
void ExtraDataList::RemoveScale()
{
    RemoveExtra(EXTRA_SCALE);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041F6A0 XB1.2.1 ? PC1.2 0x0041F4C0 PC1.1 0x0041DF00 PC1.0 0x0041E070 XB1.0 ?.
void ExtraDataList::RemoveWorn(bool ableftworn)
{
    if (ableftworn)
        RemoveExtra(EXTRA_WORN_LEFT);
    else
        RemoveExtra(EXTRA_WORN);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F6F0 XB1.2.1 ? PC1.2 0x0041F510 PC1.1 0x0041DF40 PC1.0 0x0041E0B0 XB1.0 ?.
NiPoint3 ExtraDataList::GetStartingAngle(TESObjectREFR* apObject)
{
    ExtraStartingPosition* pExtra = (ExtraStartingPosition*)GetExtraData(EXTRA_STARTINGPOSITION);
    if (!pExtra)
        pExtra = SetStartingPositionPtr(apObject);
    return pExtra->startPosition.rot;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F730 XB1.2.1 ? PC1.2 0x0041F550 PC1.1 0x0041DF80 PC1.0 0x0041E0F0 XB1.0 ?.
NiPoint3 ExtraDataList::GetStartingLocation(TESObjectREFR* apObject)
{
    ExtraStartingPosition* pExtra = (ExtraStartingPosition*)GetExtraData(EXTRA_STARTINGPOSITION);
    if (!pExtra)
        pExtra = SetStartingPositionPtr(apObject);
    return pExtra->startPosition.pos;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F770 XB1.2.1 0x82136DE8 PC1.2 0x0041F590 PC1.1 0x0041DFC0 PC1.0 0x0041E130 XB1.0 ?.
NiPoint3 ExtraDataList::SetStartingAngle(TESObjectREFR* apObject, NiPoint3 newAngle)
{
    ExtraStartingPosition* pExtra = (ExtraStartingPosition*)GetExtraData(EXTRA_STARTINGPOSITION);
    if (!pExtra)
        pExtra = SetStartingPositionPtr(apObject);
    pExtra->startPosition.rot = newAngle;
    return newAngle;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F7B0 XB1.2.1 0x82136E60 PC1.2 0x0041F5D0 PC1.1 0x0041E010 PC1.0 0x0041E180 XB1.0 ?.
NiPoint3 ExtraDataList::SetStartingLocation(TESObjectREFR* apObject, NiPoint3 newLocation)
{
    ExtraStartingPosition* pExtra = (ExtraStartingPosition*)GetExtraData(EXTRA_STARTINGPOSITION);
    if (!pExtra)
        pExtra = SetStartingPositionPtr(apObject);
    pExtra->startPosition.pos = newLocation;
    return newLocation;
}

// Inlined into SetAction and ClearAction.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ExtraDataList::SetFlags13(UInt32 flags)
{
    ExtraAction* data = (ExtraAction*)GetExtraData(EXTRA_ACTION);
    if (!data)
    {
        if (flags != 1)
            data = SetActionPtr();
    }
    else
    {
        if (flags == 1 && !data->pActionRef)
        {
            RemoveExtra(data, true);
            return;
        }
    }
    if (data)
        data->eAction = flags;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00423DF0 XB1.2.1 0x821370C8 PC1.2 0x00423C00 PC1.1 0x00420B00 PC1.0 0x00420C70 XB1.0 ?.
void ExtraDataList::SetAction(OBJECT_ACTION aeType)
{
    ExtraAction* data = (ExtraAction*)GetExtraData(EXTRA_ACTION);
    UInt32 newAction;
    if (data)
        newAction = data->eAction;
    else
        newAction = 1;
    newAction |= aeType;
    data = (ExtraAction*)GetExtraData(EXTRA_ACTION);
    if (!data)
    {
        if (newAction != 1)
            data = SetActionPtr();
    }
    else
    {
        if (newAction == 1 && !data->pActionRef)
        {
            RemoveExtra(data, true);
            return;
        }
    }
    if (data)
        data->eAction = newAction;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00423E50 XB1.2.1 ? PC1.2 0x00423C60 PC1.1 0x00420B60 PC1.0 0x00420CD0 XB1.0 ?.
void ExtraDataList::ClearAction(OBJECT_ACTION aeType)
{
    ExtraAction* data = (ExtraAction*)GetExtraData(EXTRA_ACTION);
    UInt32 iNewAction;
    if (data)
        iNewAction = data->eAction;
    else
        iNewAction = 1;
    iNewAction &= ~aeType;
    data = (ExtraAction*)GetExtraData(EXTRA_ACTION);
    if (!data)
    {
        if (iNewAction != 1)
            data = SetActionPtr();
    }
    else
    {
        if (iNewAction == 1 && !data->pActionRef)
        {
            RemoveExtra(data, true);
            return;
        }
    }
    if (data)
        data->eAction = iNewAction;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00423EB0 XB1.2.1 ? PC1.2 0x00423CC0 PC1.1 0x00420BD0 PC1.0 0x00420D40 XB1.0 ?.
void ExtraDataList::SetActionRef(TESObjectREFR* apRefIn)
{
    ExtraAction* pExtra = (ExtraAction*)GetExtraData(EXTRA_ACTION);
    if (!pExtra)
    {
        if (apRefIn)
            pExtra = SetActionPtr();
    }
    else
    {
        if (pExtra->eAction == 1 && !apRefIn)
        {
            RemoveExtra(pExtra, true);
            return;
        }
    }
    if (pExtra)
        pExtra->pActionRef = apRefIn;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00423FF0 XB1.2.1 0x82137268 PC1.2 0x00423E00 PC1.1 0x00420D00 PC1.0 0x00420E70 XB1.0 ?.
void ExtraDataList::SetWaterHeight(float afWaterHeight)
{
    ExtraWaterHeight* pExtra = (ExtraWaterHeight*)GetExtraData(EXTRA_WATERHEIGHT);
    if (afWaterHeight == 0.0f)
    {
        if (pExtra)
            RemoveExtra(pExtra, true);
    }
    else if (!pExtra)
        AddExtra(new ExtraWaterHeight(afWaterHeight));
    else
        pExtra->fWaterHeight = afWaterHeight;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F870 XB1.2.1 ? PC1.2 0x0041F690 PC1.1 0x0041E0E0 PC1.0 0x0041E250 XB1.0 ?.
float ExtraDataList::GetWaterHeight()
{
    ExtraWaterHeight* pExtra = (ExtraWaterHeight*)GetExtraData(EXTRA_WATERHEIGHT);
    if (!pExtra)
        return 0.0f;
    return pExtra->fWaterHeight;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004240C0 XB1.2.1 0x82137338 PC1.2 0x00423ED0 PC1.1 0x00420DC0 PC1.0 0x00420F30 XB1.0 ?.
void ExtraDataList::SetBHKWorld(bhkWorld* apWorld)
{
    ExtraHavok* pextra = (ExtraHavok*)GetExtraData(EXTRA_HAVOK);
    if (apWorld)
    {
        if (!pextra)
        {
            pextra = new ExtraHavok(apWorld);
            AddExtra(pextra);
        }
        else
        {
            pextra->spWorld = apWorld;
        }
    }
    else if (pextra)
    {
        RemoveExtra(pextra, true);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00424180 XB1.2.1 0x821FF3F8 PC1.2 0x00423F90 PC1.1 0x00420E80 PC1.0 0x00420FF0 XB1.0 ?.
bhkWorld* ExtraDataList::GetBHKWorld()
{
    ExtraHavok* pextra = (ExtraHavok*)GetExtraData(EXTRA_HAVOK);
    return pextra ? pextra->spWorld : NiPointer<bhkWorld>(0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F890 XB1.2.1 ? PC1.2 0x0041F6B0 PC1.1 0x00420EE0 PC1.0 0x00421050 XB1.0 ?.
void ExtraDataList::SetCellMopp(CellMopp* apMopp)
{
    ExtraHavok* pextra = (ExtraHavok*)GetExtraData(EXTRA_HAVOK);
    if (apMopp && !pextra)
    {
        pextra = new ExtraHavok((bhkWorld*)pextra);
        AddExtra(pextra);
    }
    pextra->spCellMopp = apMopp;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00424380 XB1.2.1 0x821375A0 PC1.2 0x00424190 PC1.1 0x00421160 PC1.0 0x004212D0 XB1.0 ?.
void ExtraDataList::SetClimate(TESClimate* apClimate)
{
    ExtraCellClimate* pExtra = (ExtraCellClimate*)GetExtraData(EXTRA_CLIMATE);
    if (!apClimate)
    {
        if (pExtra)
            RemoveExtra(pExtra, true);
    }
    else if (!pExtra)
        AddExtra(new ExtraCellClimate(apClimate));
    else
        pExtra->pClimate = apClimate;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FA30 XB1.2.1 ? PC1.2 0x0041F850 PC1.1 0x00421310 PC1.0 0x00421480 XB1.0 ?.
const char* ExtraDataList::GetEditorID()
{
    ExtraEditorID* pExtra = (ExtraEditorID*)GetExtraData(EXTRA_EDITOR_ID);
    if (!pExtra)
        return (const char*)pExtra;
    return pExtra->cEditorID.m_data;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FA40 XB1.2.1 0x82137930 PC1.2 0x0041F860 PC1.1 0x0041E140 PC1.0 0x0041E2B0 XB1.0 ?.
void ExtraDataList::SetReferencePointer(TESObjectREFR* apRef)
{
    if (pSaveLoadGame->GetLoading() || !apRef || apRef->GetRefPersists())
    {
        ExtraReferencePointer* pExtra = (ExtraReferencePointer*)GetExtraData(EXTRA_REFERENCE_POINTER);
        if (!pExtra)
            AddExtra(new ExtraReferencePointer(apRef));
        else
            pExtra->pRef = apRef;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FB00 XB1.2.1 ? PC1.2 0x0041F920 PC1.1 0x0041E1F0 PC1.0 0x0041E360 XB1.0 ?.
TESObjectREFR* ExtraDataList::GetReferencePointer()
{
    ExtraReferencePointer* pExtra = (ExtraReferencePointer*)GetExtraData(EXTRA_REFERENCE_POINTER);
    return pExtra ? pExtra->pRef : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004268B0 XB1.2.1 0x82137A20 PC1.2 0x004266C0 PC1.1 0x00424110 PC1.0 0x00424210 XB1.0 ?.
void ExtraDataList::SetPackageExtra(TESPackage* apPack, SInt32 aiIndex, TESObjectREFR* apRef, bool abcomplete, bool abactivated)
{
    if (apPack)
    {
        if (apPack->GetIsCreated() && apPack->GetPackType() != 1)
            return;
        if (apPack->IsNeverToRun())
            return;
        if (apPack->GetPackType() == 0x13 || apPack->GetPackType() == 0x11)
            return;
    }
    ExtraPackage* pExtra = (ExtraPackage*)GetExtraData(EXTRA_PACKAGE);
    if (apPack)
    {
        if (!pExtra)
        {
            AddExtra(new ExtraPackage(apPack, aiIndex, apRef, abcomplete, abactivated));
        }
        else
        {
            pExtra->pPack = apPack;
            pExtra->iindex = aiIndex;
            pExtra->pTarg = apRef;
        }
    }
    else if (pExtra)
    {
        BSExtraData* extra = GetExtraData(EXTRA_PACKAGE);
        if (extra)
            RemoveExtra(extra, true);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FB20 XB1.2.1 ? PC1.2 0x0041F940 PC1.1 0x0041E210 PC1.0 0x0041E380 XB1.0 ?.
TESPackage* ExtraDataList::GetPackageExtra()
{
    ExtraPackage* pExtra = (ExtraPackage*)GetExtraData(EXTRA_PACKAGE);
    return pExtra ? pExtra->pPack : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FB40 XB1.2.1 ? PC1.2 0x0041F960 PC1.1 0x0041E230 PC1.0 0x0041E3A0 XB1.0 ?.
SInt32 ExtraDataList::GetPackageExtraIndex()
{
    ExtraPackage* pExtra = (ExtraPackage*)GetExtraData(EXTRA_PACKAGE);
    return pExtra ? pExtra->iindex : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FB60 XB1.2.1 ? PC1.2 0x0041F980 PC1.1 0x0041E250 PC1.0 0x0041E3C0 XB1.0 ?.
TESObjectREFR* ExtraDataList::GetPackageExtraTarget()
{
    ExtraPackage* pExtra = (ExtraPackage*)GetExtraData(EXTRA_PACKAGE);
    return pExtra ? pExtra->pTarg : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FB80 XB1.2.1 ? PC1.2 0x0041F9A0 PC1.1 0x0041E270 PC1.0 0x0041E3E0 XB1.0 ?.
bool ExtraDataList::GetPackageExtraComplete()
{
    ExtraPackage* pExtra = (ExtraPackage*)GetExtraData(EXTRA_PACKAGE);
    if (pExtra)
        return pExtra->bActionComplete;
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FBA0 XB1.2.1 ? PC1.2 0x0041F9C0 PC1.1 0x0041E290 PC1.0 0x0041E400 XB1.0 ?.
bool ExtraDataList::GetPackageExtraActivate()
{
    ExtraPackage* pExtra = (ExtraPackage*)GetExtraData(EXTRA_PACKAGE);
    if (pExtra)
        return pExtra->bActivated;
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004246D0 XB1.2.1 ? PC1.2 0x004244E0 PC1.1 0x00421340 PC1.0 0x004214B0 XB1.0 ?.
void ExtraDataList::RemovePackageExtra()
{
    BSExtraData* pExtra = GetExtraData(EXTRA_PACKAGE);
    if (pExtra)
        RemoveExtra(pExtra, true);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FBC0 XB1.2.1 0x82137B68 PC1.2 0x0041F9E0 PC1.1 0x0041E2B0 PC1.0 0x0041E420 XB1.0 ?.
void ExtraDataList::SetTrespassPackageExtra(TrespassPackage* apPack)
{
    ExtraTresPassPackage* pExtra = (ExtraTresPassPackage*)GetExtraData(EXTRA_TRESPASS_PACKAGE);
    if (pExtra)
    {
        if (pExtra->pPack)
            delete pExtra->pPack;
        pExtra->pPack = apPack;
    }
    else
        AddExtra(new ExtraTresPassPackage(apPack));
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004246F0 XB1.2.1 0x82137C20 PC1.2 0x00424500 PC1.1 0x00421360 PC1.0 0x004214D0 XB1.0 ?.
void ExtraDataList::RemoveTrespassPackage()
{
    ExtraTresPassPackage* pExtra = (ExtraTresPassPackage*)GetExtraData(EXTRA_TRESPASS_PACKAGE);
    if (!pExtra)
        return;
    pExtra->pPack->SetIsCreated(true);
    if (pSaveLoadGame->GetLoading())
        pSaveLoadGame->DeleteForm((DialoguePackage*)pExtra->pPack);
    else if (pExtra->pPack)
        delete pExtra->pPack;
    pExtra->pPack = 0;
    RemoveExtra(pExtra, true);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004269E0 XB1.2.1 0x82137CE0 PC1.2 0x004267F0 PC1.1 0x00424230 PC1.0 0x00424330 XB1.0 ?.
void ExtraDataList::AddtoCrimeGold(float afamount)
{
    ExtraCrimeGold* pExtra = (ExtraCrimeGold*)GetExtraData(EXTRA_CRIMEGOLD);
    if (!pExtra)
    {
        pExtra = new ExtraCrimeGold(afamount);
        AddExtra(pExtra);
    }
    else
        pExtra->fCrimeGold += afamount;
    if (pExtra->fCrimeGold <= 0.0f)
    {
        ExtraCrimeGold* gold = (ExtraCrimeGold*)GetExtraData(EXTRA_CRIMEGOLD);
        if (gold)
            RemoveExtra(gold, true);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FC90 XB1.2.1 ? PC1.2 0x0041FAB0 PC1.1 0x0041E370 PC1.0 0x0041E4E0 XB1.0 ?.
float ExtraDataList::GetCrimeGold()
{
    ExtraCrimeGold* pExtra = (ExtraCrimeGold*)GetExtraData(EXTRA_CRIMEGOLD);
    if (pExtra)
        return pExtra->fCrimeGold;
    return 0.0f;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00424770 XB1.2.1 ? PC1.2 0x00424580 PC1.1 0x004213D0 PC1.0 0x00421540 XB1.0 ?.
void ExtraDataList::RemoveCrimeGoldExtra()
{
    BSExtraData* pExtra = GetExtraData(EXTRA_CRIMEGOLD);
    if (pExtra)
        RemoveExtra(pExtra, true);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FCB0 XB1.2.1 0x82137DD8 PC1.2 0x0041FAD0 PC1.1 0x0041E390 PC1.0 0x0041E500 XB1.0 ?.
bool ExtraDataList::HasOnlyOwnershipNonDefault()
{
    BaseExtraList::ExtraCritSection.Enter("ExtraDataList::IsExtraDefaultforContainer");
    bool bflag = false;
    for (BSExtraData* work = pHead; work; work = work->GetNext())
    {
        switch (work->GetExtraType())
        {
        case EXTRA_SCRIPT:
        case EXTRA_REFERENCE_POINTER:
        case EXTRA_ORIGINAL_REFERENCE:
        case EXTRA_COUNT:
        case EXTRA_TIMELEFT:
        case EXTRA_LEVELITEM:
        case EXTRA_SCALE:
        case EXTRA_QUICK_KEY:
            break;
        case EXTRA_OWNERSHIP:
            bflag = true;
            break;
        default:
            if (bflag)
                bflag = false;
            BaseExtraList::ExtraCritSection.Leave();
            return bflag;
        }
    }
    BaseExtraList::ExtraCritSection.Leave();
    return bflag;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FD70 XB1.2.1 0x82137F90 PC1.2 0x0041FB90 PC1.1 0x0041E450 PC1.0 0x0041E5C0 XB1.0 ?.
bool ExtraDataList::IsExtraDefaultforContainer(bool bwornignore)
{
    BaseExtraList::ExtraCritSection.Enter("ExtraDataList::IsExtraDefaultforContainer");
    for (BSExtraData* work = pHead; work; work = work->GetNext())
    {
        if (bwornignore)
        {
            switch (work->GetExtraType())
            {
            case EXTRA_SCRIPT:
            case EXTRA_WORN:
            case EXTRA_REFERENCE_POINTER:
            case EXTRA_ORIGINAL_REFERENCE:
            case EXTRA_OWNERSHIP:
            case EXTRA_COUNT:
            case EXTRA_TIMELEFT:
            case EXTRA_LEVELITEM:
            case EXTRA_SCALE:
            case EXTRA_QUICK_KEY:
                break;
            default:
                BaseExtraList::ExtraCritSection.Leave();
                return false;
            }
        }
        else
        {
            switch (work->GetExtraType())
            {
            case EXTRA_SCRIPT:
            case EXTRA_REFERENCE_POINTER:
            case EXTRA_ORIGINAL_REFERENCE:
            case EXTRA_OWNERSHIP:
            case EXTRA_COUNT:
            case EXTRA_TIMELEFT:
            case EXTRA_LEVELITEM:
            case EXTRA_SCALE:
            case EXTRA_QUICK_KEY:
                break;
            default:
                BaseExtraList::ExtraCritSection.Leave();
                return false;
            }
        }
    }
    BaseExtraList::ExtraCritSection.Leave();
    return true;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00423F00 XB1.2.1 0x82137188 PC1.2 0x00423D10 PC1.1 0x00420C20 PC1.0 0x00420D90 XB1.0 ?.
void ExtraDataList::SetCell3D(NiNode* apObjectRoot)
{
    ExtraCell3D* pExtra = (ExtraCell3D*)GetExtraData(EXTRA_CELL3D);
    if (!apObjectRoot)
    {
        if (!pExtra)
            return;
        if (pExtra->spCellNode == 0)
        {
            RemoveExtra(pExtra, true);
            return;
        }
    }
    else if (!pExtra)
    {
        pExtra = new ExtraCell3D;
        AddExtra(pExtra);
    }
    pExtra->spCellNode = apObjectRoot;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FE90 XB1.2.1 0x82138270 PC1.2 0x0041FCB0 PC1.1 0x0041E570 PC1.0 0x0041E6E0 XB1.0 ?.
void ExtraDataList::SetLevelItemExtra(SInt32 aiIndex)
{
    ExtraLeveledItem* pExtra = (ExtraLeveledItem*)GetExtraData(EXTRA_LEVELITEM);
    if (!pExtra)
    {
        pExtra = new ExtraLeveledItem(aiIndex);
        AddExtra(pExtra);
        pExtra->bdefault = 0;
    }
    else
    {
        pExtra->iIndex = aiIndex;
        pExtra->bdefault = 0;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FF60 XB1.2.1 ? PC1.2 0x0041FD80 PC1.1 0x0041E630 PC1.0 0x0041E7A0 XB1.0 ?.
SInt32 ExtraDataList::GetExtraLevelItemIndex()
{
    ExtraLeveledItem* pExtra = (ExtraLeveledItem*)GetExtraData(EXTRA_LEVELITEM);
    return pExtra ? pExtra->iIndex : -1;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004247B0 XB1.2.1 0x82138318 PC1.2 0x004245C0 PC1.1 0x00421410 PC1.0 0x00421580 XB1.0 ?.
void ExtraDataList::SetPersistentCell(TESObjectCELL* apCell)
{
    ExtraPersistentCell* pextra = (ExtraPersistentCell*)GetExtraData(EXTRA_PERSISTENT_CELL);
    if (pextra)
    {
        if (!apCell)
            RemoveExtra(pextra, true);
        else
            pextra->pPersistentCell = apCell;
    }
    else if (apCell)
        AddExtra(new ExtraPersistentCell(apCell));
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FF80 XB1.2.1 ? PC1.2 0x0041FDA0 PC1.1 0x0041E650 PC1.0 0x0041E7C0 XB1.0 ?.
TESObjectCELL* ExtraDataList::GetPersistentCell()
{
    ExtraPersistentCell* pextra = (ExtraPersistentCell*)GetExtraData(EXTRA_PERSISTENT_CELL);
    return pextra ? pextra->pPersistentCell : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00424970 XB1.2.1 0x821384D0 PC1.2 0x00424780 PC1.1 0x004215B0 PC1.0 0x00421720 XB1.0 ?.
void ExtraDataList::SetRagDollDataFromCopy(RagDollData* apRagData)
{
    ExtraRagDollData* data = (ExtraRagDollData*)GetExtraData(EXTRA_RAGDOLLDATA);
    if (data)
    {
        if (!apRagData)
            RemoveExtra(data, true);
        else
            data->pRagDollData->Copy(apRagData);
    }
    else if (apRagData)
    {
        ExtraRagDollData* pextra = new ExtraRagDollData();
        pextra->pRagDollData = new RagDollData();
        pextra->pRagDollData->Copy(apRagData);
        AddExtra(pextra);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FFA0 XB1.2.1 ? PC1.2 0x0041FDC0 PC1.1 0x0041E670 PC1.0 0x0041E7E0 XB1.0 ?.
RagDollData* ExtraDataList::GetRagDollData()
{
    ExtraRagDollData* pextra = (ExtraRagDollData*)GetExtraData(EXTRA_RAGDOLLDATA);
    return pextra ? pextra->pRagDollData : 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FFC0 XB1.2.1 0x821385C8 PC1.2 0x0041FDE0 PC1.1 0x0041E690 PC1.0 0x0041E800 XB1.0 ?.
void ExtraDataList::SetRunOnceExtraPackage(TESPackage* apPack, char acDay)
{
    ExtraRunOncePacks* pextra = (ExtraRunOncePacks*)GetExtraData(EXTRA_RUN_ONCE_PACKAGES);
    if (!pextra)
    {
        pextra = new ExtraRunOncePacks;
        AddExtra(pextra);
    }
    pextra->AddRunOncePack(apPack, acDay);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420050 XB1.2.1 ? PC1.2 0x0041FE70 PC1.1 0x004216A0 PC1.0 0x00421810 XB1.0 ?.
void ExtraDataList::CheckRemoveRunOnceDayPackage(char acday)
{
    ExtraRunOncePacks* pextra = (ExtraRunOncePacks*)GetExtraData(EXTRA_RUN_ONCE_PACKAGES);
    if (!pextra)
        return;
    BSSimpleList<RunOncePackage*>* plist = pextra->pPackageList;
    while (plist)
    {
        RunOncePackage* pRun = plist->m_item;
        if (!pRun)
            break;
        bool bflagclear = false;
        if (pRun->pPackage && pRun->pPackage->GetPackageSchedule()->GetStartTime() + pRun->pPackage->GetPackageSchedule()->GetDuration() >= 0x15)
            bflagclear = true;
        if (pRun->cday == acday && !bflagclear)
        {
            plist = plist->m_pkNext;
        }
        else
        {
            pextra->pPackageList->Remove(pRun);
            delete pRun;
            plist = pextra->pPackageList;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004200C0 XB1.2.1 ? PC1.2 0x0041FEE0 PC1.1 0x00421710 PC1.0 0x00421880 XB1.0 ?.
bool ExtraDataList::IsInRunOnceDayPackageList(TESPackage* apPackage)
{
    ExtraRunOncePacks* pextra = (ExtraRunOncePacks*)GetExtraData(EXTRA_RUN_ONCE_PACKAGES);
    if (pextra)
    {
        for (BSSimpleList<RunOncePackage*>* plist = pextra->pPackageList; plist; plist = plist->m_pkNext)
        {
            if (!plist->m_item)
                return false;
            if (plist->m_item->pPackage == apPackage)
                return true;
        }
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420100 XB1.2.1 0x82138660 PC1.2 0x0041FF20 PC1.1 0x0041E710 PC1.0 0x0041E880 XB1.0 ?.
void ExtraDataList::SetDistantDataNormal(const NiPoint3& aNormal)
{
    ExtraDistantData* pextra = (ExtraDistantData*)GetExtraData(EXTRA_DISTANTDATA);
    if (!pextra)
    {
        pextra = new ExtraDistantData;
        AddExtra(pextra);
    }
    pextra->LandNormal = aNormal;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00420190 XB1.2.1 ? PC1.2 0x0041FFB0 PC1.1 0x0041E7A0 PC1.0 0x0041E910 XB1.0 ?.
ExtraOblivionEntry* ExtraDataList::GetOblivionEntry()
{
    return (ExtraOblivionEntry*)GetExtraData(EXTRA_OBLIVIONENTRY);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004201A0 XB1.2.1 0x82138738 PC1.2 0x0041FFC0 PC1.1 0x0041E7B0 PC1.0 0x0041E920 XB1.0 ?.
void ExtraDataList::SetOblivionEntry(TESObjectREFR* apActor, TESObjectREFR* apGate)
{
    if (apActor && apGate)
    {
        ExtraOblivionEntry* pextra = (ExtraOblivionEntry*)GetExtraData(EXTRA_OBLIVIONENTRY);
        if (pextra)
        {
            pextra->OblivionEntryCoord = apActor->GetLocationOnReference();
            pextra->pOblivionEntryGate = apGate;
        }
        else
        {
            AddExtra(new ExtraOblivionEntry(apActor, apGate));
        }
    }
    else
    {
        RemoveExtra(EXTRA_OBLIVIONENTRY);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420260 XB1.2.1 ? PC1.2 0x00420080 PC1.1 0x0041E890 PC1.0 0x0041EA00 XB1.0 ?.
TESObjectREFR* ExtraDataList::GetEnableStateParent()
{
    ExtraEnableStateParent* pextra = (ExtraEnableStateParent*)GetExtraData(EXTRA_ENABLESTATEPARENT);
    return pextra ? pextra->pParent : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420340 XB1.2.1 ? PC1.2 0x00420160 PC1.1 0x0041E960 PC1.0 0x0041EAD0 XB1.0 ?.
bool ExtraDataList::IsEnableStateInverse()
{
    ExtraEnableStateParent* pextra = (ExtraEnableStateParent*)GetExtraData(EXTRA_ENABLESTATEPARENT);
    if (pextra)
        return pextra->IsInverse();
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420360 XB1.2.1 ? PC1.2 0x00420180 PC1.1 0x0041E980 PC1.0 0x0041EAF0 XB1.0 ?.
void ExtraDataList::SetEnableStateInverse(bool abVal)
{
    ExtraEnableStateParent* pextra = (ExtraEnableStateParent*)GetExtraData(EXTRA_ENABLESTATEPARENT);
    if (pextra)
        pextra->SetInverse(abVal);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004203E0 XB1.2.1 0x82138A50 PC1.2 0x00420200 PC1.1 0x0041EA10 PC1.0 0x0041EB80 XB1.0 ?.
void ExtraDataList::SetItemDropper(TESObjectREFR* apDropper)
{
    if (apDropper)
    {
        ExtraItemDropper* pextra = (ExtraItemDropper*)GetExtraData(EXTRA_ITEMDROPPER);
        if (!pextra)
        {
            pextra = new ExtraItemDropper;
            AddExtra(pextra);
        }
        pextra->pDropper = apDropper;
    }
    else
        RemoveExtra(EXTRA_ITEMDROPPER);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420480 XB1.2.1 ? PC1.2 0x004202A0 PC1.1 0x0041EAB0 PC1.0 0x0041EC20 XB1.0 ?.
BSSimpleList<TESObjectREFR*>* ExtraDataList::GetDroppedItemList()
{
    BSSimpleList<TESObjectREFR*>* pretlist = 0;
    ExtraDroppedItemList* pextra = (ExtraDroppedItemList*)GetExtraData(EXTRA_DROPPEDITEMLIST);
    if (pextra)
        pretlist = &pextra->DroppedItemList;
    return pretlist;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004204C0 XB1.2.1 ? PC1.2 0x004202E0 PC1.1 0x0041EAF0 PC1.0 0x0041EC60 XB1.0 ?.
TESWaterForm* ExtraDataList::GetWaterType()
{
    ExtraCellWaterType* pextra = (ExtraCellWaterType*)GetExtraData(EXTRA_WATERTYPE);
    return pextra ? (TESWaterForm*)pextra->pWater : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004205A0 XB1.2.1 ? PC1.2 0x004203C0 PC1.1 0x0041EBC0 PC1.0 0x0041ED30 XB1.0 ?.
TESObjectREFR* ExtraDataList::GetRandomTeleportMarker()
{
    ExtraRandomTeleportMarker* pextra = (ExtraRandomTeleportMarker*)GetExtraData(EXTRA_TELEPORTMARKER);
    return pextra ? pextra->pMarker : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420680 XB1.2.1 ? PC1.2 0x004204A0 PC1.1 0x0041EC90 PC1.0 0x0041EE00 XB1.0 ?.
TESObjectREFR* ExtraDataList::GetMerchantContainer()
{
    ExtraMerchantContainer* pextra = (ExtraMerchantContainer*)GetExtraData(EXTRA_MERCHANTCONTAINER);
    return pextra ? pextra->pContainer : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420840 XB1.2.1 ? PC1.2 0x00420660 PC1.1 0x0041EE30 PC1.0 0x0041EFA0 XB1.0 ?.
TESObjectREFR* ExtraDataList::GetTravelHorse()
{
    ExtraTravelHorse* pextra = (ExtraTravelHorse*)GetExtraData(EXTRA_TRAVELHORSE);
    return pextra ? pextra->pHorse : 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420920 XB1.2.1 0x82139020 PC1.2 0x00420740 PC1.1 0x0041EF00 PC1.0 0x0041F070 XB1.0 ?.
void ExtraDataList::SetNoRumors(bool abVal)
{
    ExtraHasNoRumors* pextra = (ExtraHasNoRumors*)GetExtraData(EXTRA_NO_RUMORS);
    if (pextra)
        pextra->bNoRumors = abVal;
    else
        AddExtra(new ExtraHasNoRumors(abVal));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041DF40 XB1.2.1 ? PC1.2 0x0041DD60 PC1.1 0x0041D360 PC1.0 0x0041D4D0 XB1.0 ?.
bool ExtraDataList::GetLeveledCreature()
{
    return iFlags[8] >> 7;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420A70 XB1.2.1 ? PC1.2 0x00420890 PC1.1 0x0041F040 PC1.0 0x0041F1B0 XB1.0 ?.
UInt32 ExtraDataList::GetDetachTime()
{
    ExtraDetachTime* pextra = (ExtraDetachTime*)GetExtraData(EXTRA_CELLDETACHTIME);
    return pextra ? pextra->iTime : 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420A90 XB1.2.1 0x821391A0 PC1.2 0x004208B0 PC1.1 0x0041F060 PC1.0 0x0041F1D0 XB1.0 ?.
void ExtraDataList::SetDetachTime(UInt32 aiTime)
{
    if (aiTime)
    {
        ExtraDetachTime* pextra = (ExtraDetachTime*)GetExtraData(EXTRA_CELLDETACHTIME);
        if (pextra)
            pextra->iTime = aiTime;
        else
        {
            pextra = new ExtraDetachTime;
            pextra->iTime = aiTime;
            AddExtra(pextra);
        }
    }
    else
        RemoveExtra(EXTRA_CELLDETACHTIME);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420B50 XB1.2.1 ? PC1.2 0x00420970 PC1.1 0x0041F110 PC1.0 0x0041F280 XB1.0 ?.
SeenData* ExtraDataList::GetSeenData()
{
    ExtraSeenData* pextra = (ExtraSeenData*)GetExtraData(EXTRA_SEENDATA);
    return pextra ? pextra->pSeenData : 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420B70 XB1.2.1 0x82139260 PC1.2 0x00420990 PC1.1 0x0041F130 PC1.0 0x0041F2A0 XB1.0 ?.
void ExtraDataList::SetSeenData(SeenData* apData)
{
    if (apData)
    {
        ExtraSeenData* pextra = (ExtraSeenData*)GetExtraData(EXTRA_SEENDATA);
        if (pextra)
        {
            if (pextra->pSeenData)
                delete pextra->pSeenData;
            pextra->pSeenData = apData;
        }
        else
        {
            pextra = new ExtraSeenData;
            pextra->pSeenData = apData;
            AddExtra(pextra);
        }
    }
    else
        RemoveExtra(EXTRA_SEENDATA);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420C60 XB1.2.1 0x82139338 PC1.2 0x00420A80 PC1.1 0x0041F210 PC1.0 0x0041F380 XB1.0 ?.
void ExtraDataList::SetNorthRotation(float afVal)
{
    if (afVal != 0.0f)
    {
        ExtraNorthRotation* pextra = (ExtraNorthRotation*)GetExtraData(EXTRA_NORTHROTATION);
        if (pextra)
            pextra->fNorthRot = afVal;
        else
        {
            pextra = new ExtraNorthRotation;
            pextra->fNorthRot = afVal;
            AddExtra(pextra);
        }
    }
    else
        RemoveExtra(EXTRA_NORTHROTATION);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420D20 XB1.2.1 ? PC1.2 0x00420B40 PC1.1 0x0041F2D0 PC1.0 0x0041F440 XB1.0 ?.
TESObjectREFR* ExtraDataList::GetXTarget()
{
    ExtraXTarget* pextra = (ExtraXTarget*)GetExtraData(EXTRA_XTARGET);
    return pextra ? (TESObjectREFR*)pextra->pTarget : 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420E00 XB1.2.1 0x821395C8 PC1.2 0x00420C20 PC1.1 0x0041F3A0 PC1.0 0x0041F510 XB1.0 ?.
void ExtraDataList::AddFriendHit(TESObjectREFR* apFriend)
{
    ExtraFriendHitList* pextra = (ExtraFriendHitList*)GetExtraData(EXTRA_FRIEND_HIT_LIST);
    if (!pextra)
    {
        pextra = new ExtraFriendHitList;
        AddExtra(pextra);
    }
    pextra->AddFriendHit(apFriend);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420E90 XB1.2.1 ? PC1.2 0x00420CB0 PC1.1 0x0041F420 PC1.0 0x0041F590 XB1.0 ?.
void ExtraDataList::IncrementFriendHitTimer(TESObjectREFR* apRef)
{
    ExtraFriendHitList* pextra = (ExtraFriendHitList*)GetExtraData(EXTRA_FRIEND_HIT_LIST);
    if (pextra)
        pextra->IncrementTimers(apRef);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420EB0 XB1.2.1 ? PC1.2 0x00420CD0 PC1.1 0x0041F440 PC1.0 0x0041F5B0 XB1.0 ?.
void ExtraDataList::RemoveFriendHit(TESObjectREFR* apFriend)
{
    ExtraFriendHitList* pextra = (ExtraFriendHitList*)GetExtraData(EXTRA_FRIEND_HIT_LIST);
    if (pextra)
        pextra->RemoveFriendHit(apFriend);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00420ED0 XB1.2.1 0x821396C8 PC1.2 0x00420CF0 PC1.1 0x0041F460 PC1.0 0x0041F5D0 XB1.0 ?.
SInt32 ExtraDataList::GetFriendHitCount(TESObjectREFR* apFriend)
{
    SInt32 count = 0;
    ExtraFriendHitList* pextra = (ExtraFriendHitList*)GetExtraData(EXTRA_FRIEND_HIT_LIST);
    if (pextra)
        count = pextra->GetHitCount(apFriend);
    return count;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00424D30 XB1.2.1 0x821397A0 PC1.2 0x00424B40 PC1.1 0x00421820 PC1.0 0x00421990 XB1.0 ?.
void ExtraDataList::SetRefractionPropertyExtra(bool abflag, float afRefractionPower)
{
    ExtraRefractionProperty* pextra = (ExtraRefractionProperty*)GetExtraData(EXTRA_REFRACTION_PROPERTY);
    if (abflag)
    {
        if (!pextra)
        {
            pextra = new ExtraRefractionProperty(afRefractionPower);
            AddExtra(pextra);
        }
        pextra->fRefractionPower = afRefractionPower;
    }
    else if (pextra)
        RemoveExtra(pextra, true);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00424DE0 XB1.2.1 0x82139888 PC1.2 0x00424BF0 PC1.1 0x004218D0 PC1.0 0x00421A40 XB1.0 ?.
void ExtraDataList::SetLastFinishedSequence(const char* apSequenceName)
{
    RemoveExtra(EXTRA_LASTFINISHEDSEQUENCE);
    if (apSequenceName)
    {
        ExtraLastFinishedSequence* plast = new ExtraLastFinishedSequence(apSequenceName);
        AddExtra(plast);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00420FF0 XB1.2.1 ? PC1.2 0x00420E10 PC1.1 0x0041F570 PC1.0 0x0041F6E0 XB1.0 ?.
void ExtraDataList::RemoveLastFinishedSequence()
{
    RemoveExtra(EXTRA_LASTFINISHEDSEQUENCE);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004212C0 XB1.2.1 ? PC1.2 0x004210E0 PC1.1 0x0041F810 PC1.0 0x0041F980 XB1.0 ?.
void* ExtraDataList::GetSavedHavokData()
{
    ExtraSavedMovementData* pextra = (ExtraSavedMovementData*)GetExtraData(EXTRA_SAVEDMOVEMENTDATA);
    return pextra ? pextra->pHavokBuffer : 0;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00424E60 XB1.2.1 0x82139C10 PC1.2 0x00424C70 PC1.1 0x00421950 PC1.0 0x00421AC0 XB1.0 ?.
void ExtraDataList::RestoreSavedAnimationData(TESObjectREFR* apRef)
{
    ExtraSavedMovementData* pextra = (ExtraSavedMovementData*)GetExtraData(EXTRA_SAVEDMOVEMENTDATA);
    if (pextra)
    {
        if (pextra->pAnimationBuffer)
        {
            TESSaveLoadGame::SaveGameCriticalSection.Enter("ExtraDataList::RestoreSavedAnimationData");
            pSaveLoadGame->SetCurrentVersion(pextra->cVersion);
            pSaveLoadGame->LoadAnimationForReference(apRef, apRef->GetFormID(), pextra->pAnimationBuffer);
            g_formHeap.FreeIfNotNull(pextra->pAnimationBuffer);
            pextra->pAnimationBuffer = 0;
            pSaveLoadGame->m_cCurrentVersion = pSaveLoadGame->m_cMinorVersion;
            TESSaveLoadGame::SaveGameCriticalSection.Leave();
        }
        if (pextra->pAttachedAnimationBuffer)
        {
            TESSaveLoadGame::SaveGameCriticalSection.Enter("ExtraDataList::RestoreSavedAnimationData");
            pSaveLoadGame->SetCurrentVersion(pextra->cVersion);
            pSaveLoadGame->LoadHavokDataForReference(apRef, pextra->pAttachedAnimationBuffer);
            g_formHeap.FreeIfNotNull(pextra->pAttachedAnimationBuffer);
            pextra->pAttachedAnimationBuffer = 0;
            pSaveLoadGame->m_cCurrentVersion = pSaveLoadGame->m_cMinorVersion;
            TESSaveLoadGame::SaveGameCriticalSection.Leave();
        }
        if (!pextra->pHavokBuffer)
        {
            RemoveExtra(EXTRA_SAVEDMOVEMENTDATA);
            apRef->RemoveChange(CHANGE_REFR_EXTRA_SAVEDMOVEMENTDATA);
        }
    }
    else
    {
        ExtraLastFinishedSequence* sequence = (ExtraLastFinishedSequence*)GetExtraData(EXTRA_LASTFINISHEDSEQUENCE);
        if (sequence && sequence->pLastSequenceName)
            apRef->LoadAttachedAnimation(true);
    }
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00424F90 XB1.2.1 0x82139D70 PC1.2 0x00424DA0 PC1.1 0x00421A80 PC1.0 0x00421BF0 XB1.0 ?.
void ExtraDataList::RestoreSavedHavokData(TESObjectREFR* apRef)
{
    ExtraSavedMovementData* pextra = (ExtraSavedMovementData*)GetExtraData(EXTRA_SAVEDMOVEMENTDATA);
    if (pextra)
    {
        if (pextra->pHavokBuffer)
        {
            TESSaveLoadGame::SaveGameCriticalSection.Enter("ExtraDataList::RestoreSavedHavokData");
            pSaveLoadGame->SetCurrentVersion(pextra->cVersion);
            pSaveLoadGame->LoadAttachedAnimationForReference(apRef, pextra->pHavokBuffer);
            g_formHeap.FreeIfNotNull(pextra->pHavokBuffer);
            pextra->pHavokBuffer = 0;
            pSaveLoadGame->m_cCurrentVersion = pSaveLoadGame->m_cMinorVersion;
            TESSaveLoadGame::SaveGameCriticalSection.Leave();
        }
        if (!pextra->pAnimationBuffer && !pextra->pAttachedAnimationBuffer)
        {
            RemoveExtra(EXTRA_SAVEDMOVEMENTDATA);
            apRef->RemoveChange(CHANGE_REFR_EXTRA_SAVEDMOVEMENTDATA);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004212E0 XB1.2.1 ? PC1.2 0x00421100 PC1.1 0x0041F830 PC1.0 0x0041F9A0 XB1.0 ?.
void ExtraDataList::RemoveSavedMovementData()
{
    RemoveExtra(EXTRA_SAVEDMOVEMENTDATA);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00422B10 XB1.2.1 0x8213E208 PC1.2 0x00422930 PC1.1 0x0041F890 PC1.0 0x0041FA00 XB1.0 ?.
void ExtraDataList::FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, TESObjectREFR* apRef)
{
    if (apRef && apRef->IsActor())
        return;
    if (aiFlags & CHANGE_DOOR_EXTRA_TELEPORT)
    {
        DoorTeleportData* pteleport = GetTeleport();
        pteleport->FinishInitLoadGame();
    }
    if (aiFlags & CHANGE_OBJECT_EXTRA_MAGIC)
    {
        NonActorMagicTarget* pnonactorTarget = dynamic_cast<NonActorMagicTarget*>(GetExtraData(EXTRA_MAGICTARGET));
        if (pnonactorTarget)
            ActiveEffect::FinishInitLoadGameActiveEffectList(((MagicTarget*)pnonactorTarget)->GetActiveEffectList(), 0);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00425650 XB1.2.1 0x8213E300 PC1.2 0x00425460 PC1.1 0x00423200 PC1.0 0x00423350 XB1.0 ?.
void ExtraDataList::Revert(UInt32 aiFlags, TESObjectREFR* apRef)
{
    bool bisActor = false;
    if (apRef && apRef->IsActor())
        bisActor = true;
    if (aiFlags & (CHANGE_REFR_EXTRA_SCRIPT | CHANGE_REFR_ALL_EXTRA))
    {
        ExtraScript* script = (ExtraScript*)GetExtraData(EXTRA_SCRIPT);
        if (script && script->pScriptVars)
            script->pScriptVars->Revert();
    }
    UInt32 package = aiFlags & CHANGE_ACTOR_EXTRA_TRESPASS_PACKAGE;
    if (package && bisActor)
        RemoveTrespassPackage();
    UInt32 uiFurnitureMarker = aiFlags & CHANGE_OBJECT_EXTRA_FURNITURE_MARKER;
    if (uiFurnitureMarker && !bisActor)
        RemoveExtra(EXTRA_USEDMARKERS);
    UInt32 uiLeveledCreature = aiFlags & CHANGE_REFR_EXTRA_LEVELED_CREATURE;
    if (uiLeveledCreature)
        RemoveExtra(EXTRA_LEVELEDCREATURE);
    if ((aiFlags & CHANGE_OBJECT_EXTRA_MAGIC) && !bisActor)
    {
        RemoveExtra(EXTRA_MAGICCASTER);
        RemoveExtra(EXTRA_MAGICTARGET);
    }
    if ((aiFlags & CHANGE_DOOR_EXTRA_TELEPORT) && !bisActor)
    {
        ExtraTeleport* teleport = (ExtraTeleport*)GetExtraData(EXTRA_TELEPORT);
        if (teleport && teleport->pTeleportData)
        {
            UInt32 refID = apRef->GetFormID();
            if (refID < teleport->pTeleportData->GetLinkedDoor()->GetFormID())
                AStarWorld::RemoveDoorFromMap(apRef);
            RemoveExtra(EXTRA_TELEPORT);
        }
    }
    if ((aiFlags & CHANGE_CHARACTER_EXTRA_CRIMEGOLD) && bisActor)
    {
        RemoveCrimeGoldExtra();
    }
    if ((aiFlags & CHANGE_ACTOR_EXTRA_OBLIVION_ENTRY) && bisActor)
        SetOblivionEntry(0, 0);
    if ((aiFlags & CHANGE_ACTOR_EXTRA_INVESTMENTGOLD) && bisActor)
        RemoveInvestmentGold();
    if ((aiFlags & CHANGE_ACTOR_EXTRA_PERSUASION) && bisActor)
        RemovePersuasionPercentageExtra();
    if (aiFlags & CHANGE_REFR_ANIMATION)
        RemoveExtra(EXTRA_LASTFINISHEDSEQUENCE);
    if (aiFlags & CHANGE_REFR_EXTRA_SAVEDMOVEMENTDATA)
        RemoveExtra(EXTRA_SAVEDMOVEMENTDATA);
    if (package && bisActor)
        RemoveTrespassPackage();
    if (uiFurnitureMarker && !bisActor)
        RemoveExtra(EXTRA_USEDMARKERS);
    if (uiLeveledCreature)
        RemoveExtra(EXTRA_LEVELEDCREATURE);
    if (pSaveLoadGame->GetRevertBefore())
    {
        if (bisActor)
        {
            RemovePackageExtra();
            RemoveExtraRunOncePackageList();
            RemoveExtra(EXTRA_PACKAGESTARTLOC);
            if (GetExtraData(EXTRA_FOLLOWER))
                RemoveExtra(EXTRA_FOLLOWER);
            RemoveFriendHitsExtra();
            RemoveExtra(EXTRA_DROPPEDITEMLIST);
            ExtraDataList::SetHeadTrackTargetExtra(0);
            RemoveExtra(EXTRA_GHOST);
            RemoveExtra(EXTRA_INFO_GENERAL_TOPIC);
            RemoveExtra(EXTRA_NO_RUMORS);
        }
        else
        {
            ExtraItemDropper* dropper = (ExtraItemDropper*)GetExtraData(EXTRA_ITEMDROPPER);
            if (dropper && dropper->pDropper)
            {
                dropper->pDropper->GetExtra()->RemoveDroppedItem(apRef);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                SetItemDropper(0);
#else
                RemoveExtra(EXTRA_ITEMDROPPER);
#endif
            }
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0041EA70 XB1.2.1 0x82135860 PC1.2 0x0041E890 PC1.1 0x0041D3B0 PC1.0 0x0041D520 XB1.0 ?.
ExtraStartingPosition* ExtraDataList::SetStartingPositionPtr(TESObjectREFR* apObject)
{
    ExtraStartingPosition* data = (ExtraStartingPosition*)GetExtraData(EXTRA_STARTINGPOSITION);
    if (!data)
    {
        data = new ExtraStartingPosition(apObject);
        AddExtra(data);
    }
    return data;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00425900 XB1.2.1 ? PC1.2 0x00425710 PC1.1 0x004234B0 PC1.0 0x00423600 XB1.0 ?.
void ExtraDataList::RemoveAllSaveableData(UInt32 aiFlags, TESObjectREFR* apRef)
{
    if (apRef && apRef->IsActor())
    {
        ExtraPersistentCell* data = (ExtraPersistentCell*)GetExtraData(EXTRA_PERSISTENT_CELL);
        if (data)
        {
            TESObjectCELL* pcell = data->pPersistentCell;
            if (pcell && apRef->GetParentCell())
            {
                SetPersistentCell(0);
                pcell->RemoveReference(apRef);
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00422D10 XB1.2.1 ? PC1.2 0x00422B30 PC1.1 0x0041FA70 PC1.0 0x0041FBE0 XB1.0 ?.
void ExtraDataList::RemoveInfoGeneral()
{
    RemoveExtra(EXTRA_INFO_GENERAL_TOPIC);
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041DF70 XB1.2.1 0x821322C8 PC1.2 0x0041DD90 PC1.1 0x0041C8B0 PC1.0 0x0041CA20 XB1.0 ?.
bool BSExtraData::Compare(BSExtraData* apCompare)
{
    if (!apCompare)
        return true;
    return cEtype != apCompare->cEtype ? true : false;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00426A90 XB1.2.1 0x8213BBF8 PC1.2 0x004268A0 PC1.1 0x004244C0 PC1.0 0x004245C0 XB1.0 ?.
void ExtraDataList::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags, TESObjectREFR* apRef)
{
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0x1B6F, 0x1B6F, 0x1B6D), "..\\TES Shared\\ExtraDataList.cpp")
    bool bloadedOwnershipExtra = false;
    bool bloadedScriptExtra = false;
    bool bimmediatelyRestoreSavedMovementData = false;
    Actor* pactor = dynamic_cast<Actor*>(apRef);
    UInt16 icount_base;
    pSaveLoadGame->LoadGameData(&icount_base, 2);
    for (SInt32 i = 0; i < icount_base; i++)
    {
        UInt8 cextratype;
        pSaveLoadGame->LoadGameData(&cextratype, 1);
        switch (cextratype)
        {
        case EXTRA_COUNT:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                SInt16 inum;
                pSaveLoadGame->LoadGameData(&inum, 2);
                SetCount(inum);
            }
            break;
        case EXTRA_HEALTH:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                float fhealth;
                pSaveLoadGame->LoadGameData(&fhealth, 4);
                SetHealth(fhealth);
            }
            break;
        case EXTRA_USES:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                UInt8 cuses;
                pSaveLoadGame->LoadGameData(&cuses, 1);
                SetUses(cuses);
            }
            break;
        case EXTRA_TIMELEFT:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                float ftimeleft;
                pSaveLoadGame->LoadGameData(&ftimeleft, 4);
                SetTimeLeft(ftimeleft);
            }
            break;
        case EXTRA_CHARGE:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                float fcharge;
                pSaveLoadGame->LoadGameData(&fcharge, 4);
                SetCharge(fcharge);
            }
            break;
        case EXTRA_SOUL:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                char csoul;
                pSaveLoadGame->LoadGameData(&csoul, 1);
                SetSoul((SOUL_LEVEL)csoul);
            }
            break;
        case EXTRA_LOCK:
            if (aiFlags & CHANGE_OBJECT_EXTRA_LOCK)
            {
                REFR_LOCK* plock = new REFR_LOCK;
                if (pSaveLoadGame->GetCurrentVersion() >= 0x15)
                {
                    UInt32 ikeyID;
                    pSaveLoadGame->LoadGameData(&plock->cBaseLevel, 1);
                    pSaveLoadGame->LoadNumericID(&ikeyID, 4);
                    if (pSaveLoadGame->GetCurrentVersion() < 0x1A)
                    {
                        UInt32 itrapID;
                        pSaveLoadGame->LoadNumericID(&itrapID, 4);
                    }
                    pSaveLoadGame->LoadGameData(&plock->cFlags, 1);
                    if (ikeyID)
                        plock->pKey = dynamic_cast<TESKey*>(TESForm::GetFormByNumericID(ikeyID));
                }
                if (pSaveLoadGame->GetCurrentVersion() < 0x15)
                {
#ifdef VIBLIVION  // the save holds the 32-bit image, with form IDs
                    OLD_REFR_LOCK::ReadWriteData tempLock;
#else
                    OLD_REFR_LOCK tempLock;
#endif
                    pSaveLoadGame->LoadGameData(&tempLock, 0x10);
                    TESForm* pform = (TESForm*)(uintptr_t)tempLock.pKey;
                    plock->pKey = (TESKey*)pform;
                    plock->cBaseLevel = tempLock.cLevel;
                    plock->cFlags = tempLock.cFlags;
                    if (plock->pKey)
                        plock->pKey = dynamic_cast<TESKey*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)plock->pKey));
                }
                SetLockPtr(plock);
            }
            break;
        case EXTRA_SCALE:
            if (pSaveLoadGame->GetCurrentVersion() < 0x43 && (aiFlags & (CHANGE_REFR_ALL_EXTRA | CHANGE_REFR_SCALE)))
            {
                float fscale;
                pSaveLoadGame->LoadGameData(&fscale, 4);
                if (apRef)
                {
                    apRef->SetScale(fscale);
                }
                else
                {
                    SetScale(fscale);
                }
            }
            if (pSaveLoadGame->GetCurrentVersion() >= 0x43 && (aiFlags & CHANGE_REFR_ALL_EXTRA))
            {
                float fscale;
                pSaveLoadGame->LoadGameData(&fscale, 4);
                SetScale(fscale);
            }
            break;
        case EXTRA_BARTER_GOLD_UNUSED:
            if (aiFlags & 0x2000)
            {
                pSaveLoadGame->AdvanceBuffer(4);
            }
            break;
        case EXTRA_INVESTMENT_GOLD:
            if (aiFlags & CHANGE_ACTOR_EXTRA_INVESTMENTGOLD)
            {
                UInt32 iinvestmentGold;
                pSaveLoadGame->LoadGameData(&iinvestmentGold, 4);
                SetInvestmentGold(iinvestmentGold);
            }
            break;
        case EXTRA_CRIMEGOLD:
            if (aiFlags & CHANGE_CHARACTER_EXTRA_CRIMEGOLD)
            {
                RemoveCrimeGoldExtra();
                float fcrimegold;
                pSaveLoadGame->LoadGameData(&fcrimegold, 4);
                AddtoCrimeGold(fcrimegold);
            }
            break;
        case EXTRA_OWNERSHIP:
            if (aiFlags & (CHANGE_REFR_ALL_EXTRA | CHANGE_OBJECT_EXTRA_OWNER))
            {
                UInt32 iownerID;
                pSaveLoadGame->LoadNumericID(&iownerID, 4);
                SetOwnership(TESForm::GetFormByNumericID(iownerID));
                bloadedOwnershipExtra = true;
            }
            break;
        case EXTRA_GLOBAL:
            if (aiFlags & (CHANGE_REFR_ALL_EXTRA | CHANGE_OBJECT_EXTRA_GLOBAL))
            {
                UInt32 iglobalID;
                pSaveLoadGame->LoadNumericID(&iglobalID, 4);
                TESGlobal* pglobal = dynamic_cast<TESGlobal*>(TESForm::GetFormByNumericID(iglobalID));
                if (pglobal)
                {
                    SetGlobal(pglobal);
                }
            }
            break;
        case EXTRA_RANK:
            if (aiFlags & (CHANGE_REFR_ALL_EXTRA | CHANGE_OBJECT_EXTRA_RANK))
            {
                SInt32 irank;
                pSaveLoadGame->LoadGameData(&irank, 4);
                SetRank(irank);
            }
            break;
        case EXTRA_WORN:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                SetWorn(true, false);
            }
            break;
        case EXTRA_WORN_LEFT:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                SetWorn(true, true);
            }
            break;
        case EXTRA_CANNOTWEAR:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                SetCanNotWear(true);
            }
            break;
        case EXTRA_BOUND_ARMOR:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                AddBoundArmor();
            }
            break;
        case EXTRA_GHOST:
            SetGhost(true);
            break;
        case EXTRA_SCRIPT:
            if (aiFlags & (CHANGE_REFR_EXTRA_SCRIPT | CHANGE_REFR_ALL_EXTRA))
            {
                bloadedScriptExtra = true;
                UInt32 iscriptID;
                pSaveLoadGame->LoadNumericID(&iscriptID, 4);
                Script* pscript = dynamic_cast<Script*>(TESForm::GetFormByNumericID(iscriptID));
                if (pscript)
                {
                    SetScript(pscript);
                }
                ScriptLocals* pscriptlocals = GetScriptLocals();
                if (!pscriptlocals)
                {
                    if (pscript)
                        pscriptlocals = pscript->CloneLocals();
                    SetScriptLocals(pscriptlocals);
                    if (!pscriptlocals)
                    {
                        ScriptLocals* plocals = new ScriptLocals;
                        plocals->LoadGame();
                        delete plocals;
                        break;
                    }
                }
                pscriptlocals->LoadGame();
            }
            break;
        case EXTRA_LEVELITEM:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                SInt32 iindex;
                bool bdefault;
                pSaveLoadGame->LoadGameData(&iindex, 4);
                pSaveLoadGame->LoadGameData(&bdefault, 1);
                SetLevelItemExtra(iindex);
                SetLevelItemExtraFlag(bdefault);
            }
            break;
        case EXTRA_PACKAGE:
            {
                UInt32 ipackID;
                SInt32 iindex;
                UInt32 itargetID;
                bool bactioncomplete;
                bool bactivated;
                pSaveLoadGame->LoadNumericID(&ipackID, 4);
                pSaveLoadGame->LoadGameData(&iindex, 4);
                pSaveLoadGame->LoadNumericID(&itargetID, 4);
                pSaveLoadGame->LoadGameData(&bactioncomplete, 1);
                pSaveLoadGame->LoadGameData(&bactivated, 1);
                TESPackage* ppackage;
                if (pSaveLoadGame->GetCurrentVersion() >= 0x40 && pDataHandler->IsFormIDCreated(ipackID))
                {
                    UInt8 cpackType;
                    pSaveLoadGame->LoadGameData(&cpackType, 1);
                    if (!pactor)
                        MessageHandler::pHandler->Assert("Package being created on non-actor!");
                    ppackage = pSaveLoadGame->CreatePackage(ipackID, pactor, cpackType);
                    ppackage->LoadGame();
                }
                else
                {
                    ppackage = dynamic_cast<TESPackage*>(TESForm::GetFormByNumericID(ipackID));
                    if (!ppackage)
                        break;
                }
                SetPackageExtra(ppackage, iindex, (TESObjectREFR*)(uintptr_t)itargetID, bactioncomplete, bactivated);
            }
            break;
        case EXTRA_TRESPASS_PACKAGE:
            if (aiFlags & CHANGE_ACTOR_EXTRA_TRESPASS_PACKAGE)
            {
                UInt32 ipackID;
                pSaveLoadGame->LoadNumericID(&ipackID, 4);
                if (ipackID)
                {
                    TrespassPackage* ppackage = (TrespassPackage*)pSaveLoadGame->CreatePackage(ipackID, 0, 0x11);
                    ppackage->LoadGame();
                    SetTrespassPackageExtra(ppackage);
                }
            }
            break;
        case EXTRA_USEDMARKERS:
            if (aiFlags & CHANGE_OBJECT_EXTRA_FURNITURE_MARKER)
            {
                UInt32 itemp;
                pSaveLoadGame->LoadGameData(&itemp, 4);
            }
            break;
        case EXTRA_REFERENCE_POINTER:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                UInt32 irefID;
                pSaveLoadGame->LoadNumericID(&irefID, 4);
                SetReferencePointer((TESObjectREFR*)(uintptr_t)irefID);
            }
            break;
        case EXTRA_LEVELEDCREATURE:
            if (aiFlags & CHANGE_REFR_EXTRA_LEVELED_CREATURE)
            {
                SetLeveledCreature(true);
            }
            break;
        case EXTRA_RUN_ONCE_PACKAGES:
            {
                UInt16 icount;
                pSaveLoadGame->LoadGameData(&icount, 2);
                for (SInt32 j = 0; j < icount; j++)
                {
                    UInt32 ipackageID;
                    char cday;
                    pSaveLoadGame->LoadNumericID(&ipackageID, 4);
                    pSaveLoadGame->LoadGameData(&cday, 1);
                    TESPackage* ppackage = dynamic_cast<TESPackage*>(TESForm::GetFormByNumericID(ipackageID));
                    if (ppackage)
                    {
                        SetRunOnceExtraPackage(ppackage, cday);
                    }
                }
            }
            break;
        case EXTRA_PACKAGESTARTLOC:
            {
                UInt32 ilocationID;
                struct
                {
                    TESForm* form;
                    NiPoint3 position;
                    float rotation;
                } location;
                pSaveLoadGame->LoadNumericID(&ilocationID, 4);
                pSaveLoadGame->LoadGameData(&location.position, 0xC);
                pSaveLoadGame->LoadGameData(&location.rotation, 4);
                TESForm* pworldOrCell = TESForm::GetFormByNumericID(ilocationID);
                location.form = pworldOrCell;
                TESWorldSpace* pworld = dynamic_cast<TESWorldSpace*>(location.form);
                TESObjectCELL* pcell = dynamic_cast<TESObjectCELL*>(location.form);
                if (pworld || pcell)
                {
                    SetPackageStartLocation(pworld, pcell, location.position, location.rotation);
                }
            }
            break;
        case EXTRA_FOLLOWER:
            {
                UInt16 icount;
                pSaveLoadGame->LoadGameData(&icount, 2);
                for (SInt32 j = 0; j < icount; j++)
                {
                    UInt32 iactorID;
                    pSaveLoadGame->LoadNumericID(&iactorID, 4);
                    AddFollower((Actor*)(uintptr_t)iactorID);
                }
            }
            break;
        case EXTRA_MAGICCASTER:
            if (aiFlags & CHANGE_OBJECT_EXTRA_MAGIC)
            {
                UInt32 icurrentSpellID;
                UInt32 idesiredTargetID;
                UInt32 icasterObjectID;
                pSaveLoadGame->LoadNumericID(&icurrentSpellID, 4);
                pSaveLoadGame->LoadNumericID(&idesiredTargetID, 4);
                pSaveLoadGame->LoadNumericID(&icasterObjectID, 4);
                NonActorMagicCaster* pcaster = new NonActorMagicCaster((TESObjectREFR*)(uintptr_t)icasterObjectID);
                pcaster->SetCurrentSpell((MagicItem*)(uintptr_t)icurrentSpellID);
                pcaster->SetDesiredTarget((MagicTarget*)(uintptr_t)idesiredTargetID);
                AddExtra(pcaster);
            }
            break;
        case EXTRA_MAGICTARGET:
            if (aiFlags & CHANGE_OBJECT_EXTRA_MAGIC)
            {
                UInt32 itargetID;
                pSaveLoadGame->LoadNumericID(&itargetID, 4);
                NonActorMagicTarget* ptarget = new NonActorMagicTarget((TESObjectREFR*)(uintptr_t)itargetID);
                ActiveEffect::LoadActiveEffectList(ptarget->GetActiveEffectList(), 0);
                AddExtra(ptarget);
            }
            break;
        case EXTRA_TELEPORT:
            if (aiFlags & CHANGE_DOOR_EXTRA_TELEPORT)
            {
                DoorTeleportData* pteleport = new DoorTeleportData;
                pteleport->LoadGame();
                SetTeleportPtr(pteleport);
            }
            break;
        case EXTRA_OBLIVIONENTRY:
            if (aiFlags & CHANGE_ACTOR_EXTRA_OBLIVION_ENTRY)
            {
                ExtraOblivionEntry* poblivionEntry = new ExtraOblivionEntry;
                UInt32 igateID;
                pSaveLoadGame->LoadNumericID(&igateID, 4);
                poblivionEntry->pOblivionEntryGate = (TESObjectREFR*)(uintptr_t)igateID;
                pSaveLoadGame->LoadGameData(&poblivionEntry->OblivionEntryCoord, 0xC);
                AddExtra(poblivionEntry);
            }
            break;
        case EXTRA_PERSUASIONPERCENTAGE:
            if (aiFlags & CHANGE_ACTOR_EXTRA_PERSUASION)
            {
                ExtraPersuasionPercent* ppersuasion = new ExtraPersuasionPercent;
                pSaveLoadGame->LoadGameData(&ppersuasion->fpercent, 4);
                pSaveLoadGame->LoadGameData(&ppersuasion->fTimeStamp, 4);
                pSaveLoadGame->LoadGameData(&ppersuasion->iday, 1);
                pSaveLoadGame->LoadGameData(&ppersuasion->imonth, 4);
                AddExtra(ppersuasion);
            }
            break;
        case EXTRA_POISON:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                UInt32 ipoisonID;
                pSaveLoadGame->LoadNumericID(&ipoisonID, 4);
                SetPoison((AlchemyItem*)(uintptr_t)ipoisonID);
            }
            break;
        case EXTRA_LASTFINISHEDSEQUENCE:
            if (aiFlags & CHANGE_REFR_ANIMATION)
            {
                if (pSaveLoadGame->GetCurrentVersion() >= 0x15 && pSaveLoadGame->GetCurrentVersion() < 0x17)
                {
                    ANIM_GROUP_ENUM egroup;
                    pSaveLoadGame->LoadGameData(&egroup, 4);
                    if (egroup < ANIM_GROUP_COUNT)
                    {
                        SetLastFinishedSequence(animGroupInfo[egroup].pName);
                    }
                }
                if (pSaveLoadGame->GetCurrentVersion() < 0x15 || pSaveLoadGame->GetCurrentVersion() >= 0x17)
                {
                    UInt8 clength;
                    char pname[0x104];
                    pSaveLoadGame->LoadGameData(&clength, 1);
                    memset(pname, 0, sizeof(pname));
                    pSaveLoadGame->LoadGameData(pname, clength);
                    SetLastFinishedSequence(pname);
                }
            }
            break;
        case EXTRA_MAPMARKER:
            if (aiFlags & CHANGE_MAPMARKER_EXTRA_FLAGS)
            {
                UInt8 cflags;
                pSaveLoadGame->LoadGameData(&cflags, 1);
                ExtraMapMarker* pmapMarker = (ExtraMapMarker*)GetExtraData(EXTRA_MAPMARKER);
                if (pmapMarker)
                    pmapMarker->pMapData->SetFlags(cflags);
            }
            break;
        case EXTRA_PERSISTENT_CELL:
            if (apRef && apRef->IsActor())
            {
                TESObjectCELL* pcell = GetPersistentCell();
                if (pcell)
                {
                    BSExtraData* pmenuTopic = GetExtraData(EXTRA_PERSISTENT_CELL);
                    if (pmenuTopic)
                    {
                        RemoveExtra(pmenuTopic, true);
                    }
                    pcell->RemoveReference(apRef);
                }
                UInt32 iworldspaceID;
                pSaveLoadGame->LoadNumericID(&iworldspaceID, 4);
                if (apRef->GetRefPersists() && apRef != pPlayer)
                {
                    TESWorldSpace* pworld = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(iworldspaceID));
                    if (pworld)
                    {
                        SetPersistentCell(pworld->GetPersistentCell());
                        pworld->GetPersistentCell()->AddReference(apRef);
                        if (apRef->GetParentCell() && apRef->GetParentCell()->GetInterior())
                        {
                            apRef->GetParentCell()->RemoveReference(apRef);
                        }
                    }
                }
            }
            break;
        case EXTRA_DROPPEDITEMLIST:
            {
                UInt8 csize;
                pSaveLoadGame->LoadGameData(&csize, 1);
                for (UInt32 j = 0; j < csize; j++)
                {
                    UInt32 irefID;
                    pSaveLoadGame->LoadNumericID(&irefID, 4);
                    if (irefID)
                    {
                        AddDroppedItem((TESObjectREFR*)(uintptr_t)irefID);
                    }
                }
            }
            break;
        case EXTRA_ITEMDROPPER:
            {
                UInt32 idropperID;
                pSaveLoadGame->LoadNumericID(&idropperID, 4);
                if (idropperID)
                {
                    SetItemDropper((TESObjectREFR*)(uintptr_t)idropperID);
                }
            }
            break;
        case EXTRA_SAVEDMOVEMENTDATA:
            if (aiFlags & CHANGE_REFR_EXTRA_SAVEDMOVEMENTDATA)
            {
                UInt16 isize;
                pSaveLoadGame->LoadGameData(&isize, 2);
                if (isize)
                {
                    void* pbuffer = FormHeapAllocate(isize);
                    pSaveLoadGame->LoadGameData(pbuffer, isize);
                    SetSavedAnimation(pbuffer);
                }
                pSaveLoadGame->LoadGameData(&isize, 2);
                if (isize)
                {
                    void* pbuffer = FormHeapAllocate(isize);
                    pSaveLoadGame->LoadGameData(pbuffer, isize);
                    SetSavedAttachedAnimation(pbuffer);
                }
                pSaveLoadGame->LoadGameData(&isize, 2);
                if (isize)
                {
                    void* pbuffer = FormHeapAllocate(isize);
                    pSaveLoadGame->LoadGameData(pbuffer, isize);
                    SetSavedHavokData(pbuffer);
                }
                if (apRef->m_spData3D)
                    bimmediatelyRestoreSavedMovementData = true;
            }
            break;
        case EXTRA_TEMPLATEACTORBASE:
            {
                UInt32 itemplateActorBaseID;
                pSaveLoadGame->LoadNumericID(&itemplateActorBaseID, 4);
                TESActorBase* pactorBase = dynamic_cast<TESActorBase*>(TESForm::GetFormByNumericID(itemplateActorBaseID));
                if (pactor && pactorBase)
                    pactor->SetTemplateActorBase(pactorBase);
            }
            break;
        case EXTRA_FRIEND_HIT_LIST:
            {
                UInt16 icount;
                pSaveLoadGame->LoadGameData(&icount, 2);
                ExtraFriendHitList* pfriendHitList = new ExtraFriendHitList;
                for (UInt32 j = 0; j < icount; j++)
                {
                    UInt32 irefID;
                    pSaveLoadGame->LoadNumericID(&irefID, 4);
                    FriendHit* pfriendHit = new FriendHit((Actor*)(uintptr_t)irefID);
                    pSaveLoadGame->LoadGameData(&pfriendHit->iHits, 2);
                    pSaveLoadGame->LoadGameData(&pfriendHit->ftimer, 4);
                    pfriendHitList->pListHits->AddHead(pfriendHit);
                }
                AddExtra(pfriendHitList);
            }
            break;
        case EXTRA_HEAD_TRACK_TARGET:
            {
                UInt32 itargetID;
                pSaveLoadGame->LoadNumericID(&itargetID, 4);
                if (itargetID)
                {
                    ExtraDataList::SetHeadTrackTargetExtra((TESObjectREFR*)(uintptr_t)itargetID);
                }
            }
            break;
        case EXTRA_STARTINGWORLDORCELL:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                UInt32 iworldOrCellID;
                pSaveLoadGame->LoadNumericID(&iworldOrCellID, 4);
                if (!iworldOrCellID)
                    break;
                TESForm* form = TESForm::GetFormByNumericID(iworldOrCellID);
                if (dynamic_cast<TESObjectCELL*>(form) || dynamic_cast<TESWorldSpace*>(form))
                {
                    SetStartingWorldOrCell(form);
                }
            }
            break;
        case EXTRA_SCRIPT_MODIFIER_NOTUSED:
            if (pSaveLoadGame->GetCurrentVersion() < 0x44)
            {
                UInt16 icount;
                pSaveLoadGame->LoadGameData(&icount, 2);
                for (UInt32 j = 0; j < icount; j++)
                {
                    char ckey;
                    float fvalue;
                    pSaveLoadGame->LoadGameData(&ckey, 1);
                    pSaveLoadGame->LoadGameData(&fvalue, 4);
                    Modifier* pmod = new Modifier(ckey, fvalue);
                    pactor->pScriptModifiers.entries.AddHead(pmod);
                }
            }
            break;
        case EXTRA_QUICK_KEY:
            if (aiFlags & CHANGE_REFR_ALL_EXTRA)
            {
                char cquickKey;
                pSaveLoadGame->LoadGameData(&cquickKey, 1);
                SetQuickKey(cquickKey);
            }
            break;
        case EXTRA_INFO_GENERAL_TOPIC:
            {
                MenuTopic* pmenuTopic = new MenuTopic;
                pmenuTopic->LoadGame(apRef);
                if (pmenuTopic->GetInfo())
                {
                    SetInfoGeneralTopic(pmenuTopic);
                }
                else
                {
                    pmenuTopic->~MenuTopic();
                    operator delete(pmenuTopic);
                }
            }
            break;
        case EXTRA_NO_RUMORS:
            {
                bool bhasNoRumors;
                pSaveLoadGame->LoadGameData(&bhasNoRumors, 1);
                SetNoRumors(bhasNoRumors);
            }
            break;
        case EXTRA_HAGGLE_AMOUNT:
            {
                float fhaggleAmount;
                pSaveLoadGame->LoadGameData(&fhaggleAmount, 4);
                SetHaggleAmount(fhaggleAmount);
            }
            break;
        default:
            Warning("No loading code found in ExtraDataList::LoadGame() for type %i.  The order of the extra data enum probably changed.  Errors may occur.", cextratype);
            break;
        }
    }
    if (!bloadedScriptExtra && (aiFlags & CHANGE_REFR_EXTRA_SCRIPT))
    {
        RemoveExtra(EXTRA_SCRIPT);
    }
    if (!bloadedOwnershipExtra && (aiFlags & CHANGE_OBJECT_EXTRA_OWNER))
    {
        RemoveOwnership();
    }
    if (bimmediatelyRestoreSavedMovementData)
    {
        RestoreSavedAnimationData(apRef);
        RestoreSavedHavokData(apRef);
    }
    LOAD_BLOCK_END_NORETURN(0x1E93, "..\\TES Shared\\ExtraDataList.cpp")
}

// FUNCTION PC1.2.1 0x0042AE30 XB1.2.1 0x82131F08 PC1.2 0x0042AC40 PC1.1 0x0041C120 PC1.0 0x0041C2B0 XB1.0 ?.

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004203A0 XB1.2.1 ? PC1.2 0x004201C0 PC1.1 0x0041E9D0 PC1.0 0x0041EB40 XB1.0 ?.
BSSimpleList<TESObjectREFR*>* ExtraDataList::GetEnableStateChildren()
{
    ExtraEnableStateChildren* pextra = (ExtraEnableStateChildren*)GetExtraData(EXTRA_ENABLESTATECHILDREN);
    if (pextra)
        return &pextra->ChildList;
    return 0;
}

// Name src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E060 XB1.2.1 0x821323F8 PC1.2 0x0041DE80 PC1.1 0x0041C9F0 PC1.0 0x0041CB60 XB1.0 ?.
UInt32 BaseExtraList::ItemsInList()
{
    BaseExtraList::ExtraCritSection.Enter("BaseExtraList::ItemsInList");
    UInt32 iCount = 0;
    for (BSExtraData* work = pHead; work; work = work->GetNext())
        iCount++;
    BaseExtraList::ExtraCritSection.Leave();
    return iCount;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E710 XB1.2.1 0x821356E8 PC1.2 0x0041E530 PC1.1 0x0041D0A0 PC1.0 0x0041D210 XB1.0 ?.
void ExtraDataList::SetOriginalReferenceExtra(TESObjectREFR* apRef)
{
    ExtraOriginalReference* pExtra = (ExtraOriginalReference*)GetExtraData(EXTRA_ORIGINAL_REFERENCE);
    if (pExtra)
        pExtra->pReference = apRef;
    AddExtra(new ExtraOriginalReference(apRef));
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0041E340 XB1.2.1 0x821333F0 PC1.2 0x0041E160 PC1.1 0x0041CCF0 PC1.0 0x0041CE60 XB1.0 ?.
bool ExtraDataList::IsCopyableExtra(BSExtraData* apExtra)
{
    bool result = true;
    if (apExtra)
    {
        switch (apExtra->cEtype)
        {
        case EXTRA_HAVOK:
        case EXTRA_CELL3D:
        case EXTRA_REGIONLIST:
        case EXTRA_PERSISTENT_CELL:
        case EXTRA_STARTINGPOSITION:
        case EXTRA_ANIM:
        case EXTRA_BIPED:
        case EXTRA_CONTAINER_CHANGES:
        case EXTRA_LIGHT:
        case EXTRA_MASTERFILECELL:
        case EXTRA_MAGIC_LIGHT:
        case EXTRA_EDITOR_REF3D_DATA:
            result = false;
        }
    }
    return result;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004234B0 XB1.2.1 ? PC1.2 0x004232C0 PC1.1 0x004201C0 PC1.0 0x00420330 XB1.0 ?.
void ExtraDataList::RemoveOriginalReferenceExtra()
{
    BSExtraData* pExtra = GetExtraData(EXTRA_ORIGINAL_REFERENCE);
    if (pExtra)
        RemoveExtra(pExtra, true);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E7F0 XB1.2.1 ? PC1.2 0x0041E610 PC1.1 0x0041D180 PC1.0 0x0041D2F0 XB1.0 ?.
SInt32 ExtraDataList::GetRank()
{
    ExtraRank* pRank = (ExtraRank*)GetExtraData(EXTRA_RANK);
    return pRank ? pRank->iRank : -1;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E960 XB1.2.1 ? PC1.2 0x0041E780 PC1.1 0x0041D300 PC1.0 0x0041D470 XB1.0 ?.
TESGameSoundHandle* ExtraDataList::GetSound()
{
    ExtraSound* pSound = (ExtraSound*)GetExtraData(EXTRA_SOUND);
    if (pSound && pSound->pHandle)
        return pSound->pHandle;
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E980 XB1.2.1 ? PC1.2 0x0041E7A0 PC1.1 0x0041D370 PC1.0 0x0041D4E0 XB1.0 ?.
SInt32 ExtraDataList::GetInvestmentGold()
{
    ExtraInvestmentGold* pInvest = (ExtraInvestmentGold*)GetExtraData(EXTRA_INVESTMENT_GOLD);
    if (!pInvest)
        return 0;
    return pInvest->iGold;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E990 XB1.2.1 ? PC1.2 0x0041E7B0 PC1.1 0x0041D380 PC1.0 0x0041D4F0 XB1.0 ?.
UInt8 ExtraDataList::GetSeedIndex()
{
    ExtraSeed* pseed = (ExtraSeed*)GetExtraData(EXTRA_SEED);
    if (!pseed)
        return 0xFF;
    return pseed->iSeed;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041E9C0 XB1.2.1 0x82135A00 PC1.2 0x0041E7E0 PC1.1 0x004201E0 PC1.0 0x00420350 XB1.0 ?.
ExtraAnim* ExtraDataList::SetAnimPtr(Animation* apAnim)
{
    ExtraAnim* pExtra = (ExtraAnim*)GetExtraData(EXTRA_ANIM);
    if (pExtra)
    {
        delete pExtra->pAnimation;
        pExtra->pAnimation = apAnim;
    }
    else
    {
        pExtra = new ExtraAnim(apAnim);
        AddExtra(pExtra);
    }
    return pExtra;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00428CC0 XB1.2.1 ? PC1.2 0x00428AD0 PC1.1 0x004274E0 PC1.0 0x004275D0 XB1.0 ?.
ExtraLight* ExtraDataList::SetLightPtr(REFR_LIGHT* apLight)
{
    ExtraLight* pExtra = (ExtraLight*)GetExtraData(EXTRA_LIGHT);
    if (pExtra)
    {
        REFR_LIGHT* pOld = pExtra->pLight;
        if (pOld)
        {
            // The light member is a NiPointer<NiLight>.
            pOld->spLight.~NiPointer<NiPointLight>();
            operator delete(pOld);
        }
        pExtra->pLight = apLight;
        return pExtra;
    }
    pExtra = new ExtraLight(apLight);
    AddExtra(pExtra);
    return pExtra;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ExtraDataList::RemoveStartingWorldOrCell()
{
    RemoveExtra(EXTRA_STARTINGWORLDORCELL);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00423C90 XB1.2.1 0x82136ED8 PC1.2 0x00423AA0 PC1.1 0x004209B0 PC1.0 0x00420B20 XB1.0 ?.
void ExtraDataList::SetStartingWorldOrCell(TESForm* apWorldOrCell)
{
    if (!apWorldOrCell)
    {
        RemoveStartingWorldOrCell();
        return;
    }
    ExtraStartingWorldOrCell* pExtra = (ExtraStartingWorldOrCell*)GetExtraData(EXTRA_STARTINGWORLDORCELL);
    if (!pExtra)
    {
        pExtra = new ExtraStartingWorldOrCell();
        AddExtra(pExtra);
    }
    pExtra->pStartingWorldOrCell = apWorldOrCell;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004267B0 XB1.2.1 0x82135930 PC1.2 0x004265C0 PC1.1 0x00424040 PC1.0 0x00424140 XB1.0 ?.
ExtraLight* ExtraDataList::SetSpellEffectLightPtr(REFR_LIGHT* apLight)
{
    ExtraLight* pExtra = (ExtraLight*)GetExtraData(EXTRA_MAGIC_LIGHT);
    if (pExtra)
    {
        REFR_LIGHT* pOld = pExtra->pLight;
        if (pOld)
        {
            // The light member is a NiPointer<NiLight>.
            pOld->spLight.~NiPointer<NiPointLight>();
            operator delete(pOld);
        }
        pExtra->pLight = apLight;
        return pExtra;
    }
    pExtra = new ExtraLight(apLight);
    pExtra->cEtype = 0x49;
    AddExtra(pExtra);
    return pExtra;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041EAF0 XB1.2.1 0x82135A00 PC1.2 0x0041E910 PC1.1 0x0041D420 PC1.0 0x0041D590 XB1.0 ?.
ExtraLock* ExtraDataList::SetLockPtr(REFR_LOCK* apLock)
{
    ExtraLock* pExtra = (ExtraLock*)GetExtraData(EXTRA_LOCK);
    if (pExtra)
    {
        operator delete(pExtra->pLock);
        pExtra->pLock = apLock;
    }
    else
    {
        pExtra = new ExtraLock(apLock);
        AddExtra(pExtra);
    }
    return pExtra;
}

// FUNCTION PC1.2.1 ? XB1.2.1 ? PC1.2 F0x00431C30 PC1.1 F0x00423590 PC1.0 F0x00423690 XB1.0 ? ExtraDataList::`scalar deleting destructor'.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00423590 XB1.2.1 0x82135B98 PC1.2 0x004233A0 PC1.1 0x00420340 PC1.0 0x004204B0 XB1.0 ?.
ExtraMapMarker* ExtraDataList::SetMapMarkerPtr(MapMarkerData* apMapData)
{
    ExtraMapMarker* pExtra = (ExtraMapMarker*)GetExtraData(EXTRA_MAPMARKER);
    if (pExtra)
    {
        if (!apMapData)
        {
            RemoveExtra(pExtra, true);
            pExtra = 0;
        }
        else
        {
            if (pExtra->pMapData)
                delete pExtra->pMapData;
            pExtra->pMapData = apMapData;
        }
    }
    else if (apMapData)
    {
        pExtra = new ExtraMapMarker(apMapData);
        AddExtra(pExtra);
    }
    return pExtra;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041EE90 XB1.2.1 0x82136220 PC1.2 0x0041ECB0 PC1.1 0x0041D770 PC1.0 0x0041D8E0 XB1.0 ?.
void ExtraDataList::SetCharge(float afCharge)
{
    ExtraCharge* pCharge = (ExtraCharge*)GetExtraData(EXTRA_CHARGE);
    if (pCharge)
        pCharge->fCharge = afCharge;
    else
        AddExtra(new ExtraCharge(afCharge));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041EF30 XB1.2.1 0x821362C0 PC1.2 0x0041ED50 PC1.1 0x0041D800 PC1.0 0x0041D970 XB1.0 ?.
void ExtraDataList::SetSoul(SOUL_LEVEL aeVal)
{
    ExtraSoul* pSoul = (ExtraSoul*)GetExtraData(EXTRA_SOUL);
    if (pSoul)
        pSoul->cSoul = aeVal;
    else
        AddExtra(new ExtraSoul(aeVal));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041EFD0 XB1.2.1 0x82136360 PC1.2 0x0041EDF0 PC1.1 0x0041D890 PC1.0 0x0041DA00 XB1.0 ?.
void ExtraDataList::SetPoison(AlchemyItem* apPoison)
{
    ExtraPoison* ppoison = (ExtraPoison*)GetExtraData(EXTRA_POISON);
    if (ppoison)
        ppoison->pPoison = apPoison;
    else
        AddExtra(new ExtraPoison(apPoison));
}

// Sets the heading target (0x4F).
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00423970 XB1.2.1 0x82136400 PC1.2 0x00423780 PC1.1 0x004206E0 PC1.0 0x00420850 XB1.0 ?.
void ExtraDataList::SetHeadTrackTargetExtra(TESObjectREFR* apRef)
{
    ExtraHeadingTarget* pheading = (ExtraHeadingTarget*)GetExtraData(EXTRA_HEAD_TRACK_TARGET);
    if (!apRef && pheading)
        RemoveExtra(pheading, true);
    else if (apRef && pheading)
        pheading->pheadingtarget = apRef;
    else
        AddExtra(new ExtraHeadingTarget(apRef));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00423A30 XB1.2.1 0x82136560 PC1.2 0x00423840 PC1.1 0x00420790 PC1.0 0x00420900 XB1.0 ?.
void ExtraDataList::SetScale(float afScale)
{
    ExtraScale* pScale = (ExtraScale*)GetExtraData(EXTRA_SCALE);
    if (pScale)
    {
        if (afScale == 1.0f)
            RemoveExtra(pScale, true);
        else
            pScale->fScale = afScale;
    }
    else if (afScale != 1.0f)
        AddExtra(new ExtraScale(afScale));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00423B10 XB1.2.1 0x82136628 PC1.2 0x00423920 PC1.1 0x00420850 PC1.0 0x004209C0 XB1.0 ?.
void ExtraDataList::SetSound(TESGameSoundHandle* afSound)
{
    ExtraSound* pSound = (ExtraSound*)GetExtraData(EXTRA_SOUND);
    if (pSound)
    {
        if (!afSound)
            RemoveExtra(pSound, true);
        else
            pSound->pHandle = afSound;
    }
    else if (afSound)
        AddExtra(new ExtraSound(afSound));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F2F0 XB1.2.1 0x82136970 PC1.2 0x0041F110 PC1.1 0x0041DB80 PC1.0 0x0041DCF0 XB1.0 ?.
void ExtraDataList::AddBoundArmor()
{
    int bits = iFlags[10];
    if (!(bits & 1))
        AddExtra(new ExtraBoundArmor);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0041F370 XB1.2.1 0x82136A08 PC1.2 0x0041F190 PC1.1 0x0041DC00 PC1.0 0x0041DD70 XB1.0 ?.
void ExtraDataList::SetCanNotWear(bool abCantWear)
{
    bool present = false;
    int bits = iFlags[8];
    if (bits & 0x80)
        present = true;
    if (abCantWear)
    {
        if (!present)
            AddExtra(new ExtraCannotWear);
    }
    else if (present)
        RemoveExtra(EXTRA_CANNOTWEAR);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F420 XB1.2.1 0x82136AF8 PC1.2 0x0041F240 PC1.1 0x0041DCA0 PC1.0 0x0041DE10 XB1.0 ?.
void ExtraDataList::SetInvestmentGold(UInt32 aiGold)
{
    ExtraInvestmentGold* pGold = (ExtraInvestmentGold*)GetExtraData(EXTRA_INVESTMENT_GOLD);
    if (!pGold)
        AddExtra(new ExtraInvestmentGold(aiGold));
    else
        pGold->iGold = aiGold;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00423BD0 XB1.2.1 0x82136BA0 PC1.2 0x004239E0 PC1.1 0x00420900 PC1.0 0x00420A70 XB1.0 ?.
void ExtraDataList::SetSeedIndex(UInt8 aiSeed)
{
    ExtraSeed* pseed = (ExtraSeed*)GetExtraData(EXTRA_SEED);
    if (aiSeed != 0xFF)
    {
        if (!pseed)
            AddExtra(new ExtraSeed(aiSeed));
        else
            pseed->iSeed = aiSeed;
    }
    else if (pseed)
        RemoveExtra(pseed, true);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F4C0 XB1.2.1 0x82136C70 PC1.2 0x0041F2E0 PC1.1 0x0041DD30 PC1.0 0x0041DEA0 XB1.0 ?.
void ExtraDataList::SetPackageStartLocation(TESWorldSpace* apWorld, TESObjectCELL* apIntCell, const NiPoint3& aPt, float afzrotation)
{
    ExtraPackageStartLocation* pExtra = (ExtraPackageStartLocation*)GetExtraData(EXTRA_PACKAGESTARTLOC);
    if (!pExtra)
        AddExtra(new ExtraPackageStartLocation(apWorld, apIntCell, aPt, afzrotation));
    else
    {
        if (apWorld)
            pExtra->worldLoc.pLocationForm = apWorld;
        else
            pExtra->worldLoc.pLocationForm = apIntCell;
        pExtra->worldLoc.locPt = aPt;
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00421000 XB1.2.1 0x82139970 PC1.2 0x00420E20 PC1.1 0x0041F580 PC1.0 0x0041F6F0 XB1.0 ?.
void ExtraDataList::SetSavedAnimation(void* apBuffer)
{
    ExtraSavedMovementData* extra = (ExtraSavedMovementData*)GetExtraData(EXTRA_SAVEDMOVEMENTDATA);
    if (!extra)
    {
        extra = (ExtraSavedMovementData*)new ExtraSavedMovementData();
        AddExtra(extra);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x24)
    {
        if (extra->pAnimationBuffer)
        {
            MessageHandler::pHandler->Assert("SetSavedAnimation() is being called when there is already a saved animation.");
            extra->pAnimationBuffer = apBuffer;
        }
        else
            extra->pAnimationBuffer = apBuffer;
    }
    else
        extra->pAnimationBuffer = apBuffer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F5C0 XB1.2.1 ? PC1.2 0x0041F3E0 PC1.1 0x0041DE20 PC1.0 0x0041DF90 XB1.0 ?.
void ExtraDataList::RemoveSpellEffectLightPtr()
{
    RemoveExtra(EXTRA_MAGIC_LIGHT);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F620 XB1.2.1 ? PC1.2 0x0041F440 PC1.1 0x0041DE80 PC1.0 0x0041DFF0 XB1.0 ?.
void ExtraDataList::RemoveCount()
{
    RemoveExtra(EXTRA_COUNT);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F630 XB1.2.1 ? PC1.2 0x0041F450 PC1.1 0x0041DE90 PC1.0 0x0041E000 XB1.0 ?.
void ExtraDataList::RemoveTimeLeft()
{
    RemoveExtra(EXTRA_TIMELEFT);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F650 XB1.2.1 ? PC1.2 0x0041F470 PC1.1 0x0041DEB0 PC1.0 0x0041E020 XB1.0 ?.
void ExtraDataList::RemoveSoul()
{
    RemoveExtra(EXTRA_SOUL);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F660 XB1.2.1 ? PC1.2 0x0041F480 PC1.1 0x0041DEC0 PC1.0 0x0041E030 XB1.0 ?.
void ExtraDataList::RemovePoison()
{
    RemoveExtra(EXTRA_POISON);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F670 XB1.2.1 ? PC1.2 0x0041F490 PC1.1 0x0041DED0 PC1.0 0x0041E040 XB1.0 ?.
void ExtraDataList::ClearScriptLocals()
{
    ExtraScript* pscriptextra = (ExtraScript*)GetExtraData(EXTRA_SCRIPT);
    if (pscriptextra)
        pscriptextra->pScriptVars = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041F6D0 XB1.2.1 ? PC1.2 0x0041F4F0 PC1.1 0x0041DF20 PC1.0 0x0041E090 XB1.0 ?.
void ExtraDataList::RemoveCannotWearExtra()
{
    RemoveExtra(EXTRA_CANNOTWEAR);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00423D30 XB1.2.1 0x82136F78 PC1.2 0x00423B40 PC1.1 0x00420A50 PC1.0 0x00420BC0 XB1.0 ?.
void ExtraDataList::SetStartingWorldOrCellForRef(TESObjectREFR* apRef)
{
    TESObjectCELL* pcell = apRef->GetSaveParentCell();
    if (pcell)
    {
        TESWorldSpace* pworld = pcell->GetWorldSpace();
        if (pworld)
            SetStartingWorldOrCell((TESForm*)pworld);
        else
            SetStartingWorldOrCell((TESForm*)pcell);
    }
    else
    {
        UInt32 uiRefID = apRef->GetFormID();
        Warning("Reference %s %08X has no parent save cell", apRef->GetFormEditorID(), uiRefID);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F7F0 XB1.2.1 ? PC1.2 0x0041F610 PC1.1 0x0041E060 PC1.0 0x0041E1D0 XB1.0 ?.
TESForm* ExtraDataList::GetStartingWorldOrCell()
{
    ExtraStartingWorldOrCell* pExtra = (ExtraStartingWorldOrCell*)GetExtraData(EXTRA_STARTINGWORLDORCELL);
    if (pExtra)
        return pExtra->pStartingWorldOrCell;
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F810 XB1.2.1 ? PC1.2 0x0041F630 PC1.1 0x0041E080 PC1.0 0x0041E1F0 XB1.0 ?.
UInt32 ExtraDataList::GetActionFlag()
{
    ExtraAction* pExtra = (ExtraAction*)GetExtraData(EXTRA_ACTION);
    if (pExtra)
        return pExtra->eAction;
    return 1;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00423DA0 XB1.2.1 0x82137040 PC1.2 0x00423BB0 PC1.1 0x00420AB0 PC1.0 0x00420C20 XB1.0 ?.
void ExtraDataList::SetActionFlag(OBJECT_ACTION aeType)
{
    ExtraAction* pExtra = (ExtraAction*)GetExtraData(EXTRA_ACTION);
    if (!pExtra)
    {
        if (aeType != OBJECT_ACTION_USE_DEFAULT)
            pExtra = SetActionPtr();
    }
    else
    {
        if (aeType == OBJECT_ACTION_USE_DEFAULT && !pExtra->pActionRef)
        {
            RemoveExtra(pExtra, aeType);
            return;
        }
    }
    if (pExtra)
        pExtra->eAction = aeType;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F860 XB1.2.1 0x82137128 PC1.2 0x0041F680 PC1.1 0x0041E0D0 PC1.0 0x0041E240 XB1.0 ?.
TESObjectREFR* ExtraDataList::GetActionRef()
{
    ExtraAction* pExtra = (ExtraAction*)GetExtraData(EXTRA_ACTION);
    if (!pExtra)
        return 0;
    return pExtra->pActionRef;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F950 XB1.2.1 ? PC1.2 0x0041F770 PC1.1 0x00420F90 PC1.0 0x00421100 XB1.0 ?.
CellMopp* ExtraDataList::GetCellMopp()
{
    ExtraHavok* pextra = (ExtraHavok*)GetExtraData(EXTRA_HAVOK);
    return pextra ? pextra->spCellMopp : NiPointer<CellMopp>(0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004241E0 XB1.2.1 0x821373F0 PC1.2 0x00423FF0 PC1.1 0x00420FF0 PC1.0 0x00421160 XB1.0 ?.
void ExtraDataList::SetRegionList(TESRegionList* apList)
{
    ExtraRegionList* pExtra = (ExtraRegionList*)GetExtraData(EXTRA_REGIONLIST);
    if (!apList)
    {
        if (pExtra)
            RemoveExtra(pExtra, true);
    }
    else if (!pExtra)
        AddExtra(new ExtraRegionList(apList));
    else
    {
        if (pExtra->pList && pExtra->pList != apList)
            delete pExtra->pList;
        pExtra->pList = apList;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F9B0 XB1.2.1 ? PC1.2 0x0041F7D0 PC1.1 0x0041E100 PC1.0 0x0041E270 XB1.0 ?.
TESRegionList* ExtraDataList::GetRegionList()
{
    ExtraRegionList* pExtra = (ExtraRegionList*)GetExtraData(EXTRA_REGIONLIST);
    if (!pExtra)
        return 0;
    return pExtra->pList;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004242C0 XB1.2.1 0x821374D8 PC1.2 0x004240D0 PC1.1 0x004210B0 PC1.0 0x00421220 XB1.0 ?.
void ExtraDataList::SetMusicType(CELL_MUSIC_TYPE aeType)
{
    ExtraCellMusicType* pExtra = (ExtraCellMusicType*)GetExtraData(EXTRA_CELLMUSICTYPE);
    if (!aeType)
    {
        if (pExtra)
            RemoveExtra(pExtra, true);
    }
    else if (!pExtra)
        AddExtra(new ExtraCellMusicType(aeType));
    else
        pExtra->cType = aeType;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F9C0 XB1.2.1 ? PC1.2 0x0041F7E0 PC1.1 0x0041E110 PC1.0 0x0041E280 XB1.0 ?.
CELL_MUSIC_TYPE ExtraDataList::GetMusicType()
{
    ExtraCellMusicType* pExtra = (ExtraCellMusicType*)GetExtraData(EXTRA_CELLMUSICTYPE);
    if (!pExtra)
        return CMT_DEFAULT;
    return (CELL_MUSIC_TYPE)((SInt8)pExtra->cType);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F9E0 XB1.2.1 ? PC1.2 0x0041F800 PC1.1 0x0041E130 PC1.0 0x0041E2A0 XB1.0 ?.
TESClimate* ExtraDataList::GetClimate()
{
    ExtraCellClimate* pExtra = (ExtraCellClimate*)GetExtraData(EXTRA_CLIMATE);
    if (!pExtra)
        return 0;
    return pExtra->pClimate;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041F9F0 XB1.2.1 0x82137770 PC1.2 0x0041F810 PC1.1 0x004212D0 PC1.0 0x00421440 XB1.0 ?.
SInt32 ExtraDataList::GetCanopyShadowMask(NiRenderedTexture*& apOutTex, _D3DLOCKED_RECT*& apOutRect)
{
    ExtraCellCanopyShadowMask* pExtra = (ExtraCellCanopyShadowMask*)GetExtraData(EXTRA_CELL_CANOPYSHADOW_MASK);
    apOutTex = 0;
    apOutRect = 0;
    if (!pExtra)
        return 0;
    apOutTex = (NiRenderedTexture*)(NiRefObject*)pExtra->spMask;
    apOutRect = &pExtra->Rect;
    return pExtra->eState;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004245E0 XB1.2.1 0x82137848 PC1.2 0x004243F0 PC1.1 0x00427620 PC1.0 0x00427710 XB1.0 ?.
void ExtraDataList::SetEditorID(const char* apEditorID)
{
    ExtraEditorID* pExtra = (ExtraEditorID*)GetExtraData(EXTRA_EDITOR_ID);
    if (!apEditorID)
    {
        if (pExtra)
            RemoveExtra(pExtra, true);
    }
    else if (!pExtra)
        AddExtra(new ExtraEditorID(apEditorID));
    else
        pExtra->cEditorID.Set(apEditorID, 0);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004246B0 XB1.2.1 ? PC1.2 0x004244C0 PC1.1 0x00421320 PC1.0 0x00421490 XB1.0 ?.
void ExtraDataList::RemoveReferencePointer()
{
    BSExtraData* pExtra = GetExtraData(EXTRA_REFERENCE_POINTER);
    if (pExtra)
        RemoveExtra(pExtra, true);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041FC70 XB1.2.1 ? PC1.2 0x0041FA90 PC1.1 0x0041E350 PC1.0 0x0041E4C0 XB1.0 ?.
TrespassPackage* ExtraDataList::GetTrespassPackage()
{
    ExtraTresPassPackage* pExtra = (ExtraTresPassPackage*)GetExtraData(EXTRA_TRESPASS_PACKAGE);
    return pExtra ? (TrespassPackage*)pExtra->pPack : 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00424790 XB1.2.1 ? PC1.2 0x004245A0 PC1.1 0x004213F0 PC1.0 0x00421560 XB1.0 ?.
void ExtraDataList::RemoveLevelItemExtra()
{
    BSExtraData* pExtra = GetExtraData(EXTRA_LEVELITEM);
    if (pExtra)
        RemoveExtra(pExtra, true);
}

// Stores the ragdoll pose of a reference (0x19), or removes it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00424870 XB1.2.1 0x821383D8 PC1.2 0x00424680 PC1.1 0x004214C0 PC1.0 0x00421630 XB1.0 ?.
void ExtraDataList::SetRagDollData(TESObjectREFR* apRef)
{
    ExtraRagDollData* data = (ExtraRagDollData*)GetExtraData(EXTRA_RAGDOLLDATA);
    if (data)
    {
        if (!apRef)
            RemoveExtra(data, true);
        else
            data->pRagDollData->UpdateDataFromReference(apRef);
        return;
    }
    if (apRef)
    {
        ExtraRagDollData* pextra = new ExtraRagDollData();
        pextra->pRagDollData = new RagDollData();
        pextra->pRagDollData->UpdateDataFromReference(apRef);
        AddExtra(pextra);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420280 XB1.2.1 0x82138860 PC1.2 0x004200A0 PC1.1 0x0041E8B0 PC1.0 0x0041EA20 XB1.0 ?.
void ExtraDataList::SetEnableStateParent(TESObjectREFR* apParent)
{
    if (apParent)
    {
        ExtraEnableStateParent* pextra = (ExtraEnableStateParent*)GetExtraData(EXTRA_ENABLESTATEPARENT);
        if (pextra)
            pextra->pParent = apParent;
        else
        {
            pextra = new ExtraEnableStateParent();
            pextra->pParent = apParent;
            AddExtra(pextra);
        }
    }
    else
        RemoveExtra(EXTRA_ENABLESTATEPARENT);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00424B10 XB1.2.1 ? PC1.2 0x00424920 PC1.1 0x00421750 PC1.0 0x004218C0 XB1.0 ?.
void ExtraDataList::RemoveEnableStateChild(TESObjectREFR* apChild)
{
    if (!apChild)
        return;
    ExtraEnableStateChildren* pextra = (ExtraEnableStateChildren*)GetExtraData(EXTRA_ENABLESTATECHILDREN);
    if (!pextra)
        return;
    BSSimpleList<TESObjectREFR*>* list = &pextra->ChildList;
    list->Remove(apChild);
    if (list->IsEmpty())
        RemoveExtra(pextra, true);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004203C0 XB1.2.1 0x821389F8 PC1.2 0x004201E0 PC1.1 0x0041E9F0 PC1.0 0x0041EB60 XB1.0 ?.
TESObjectREFR* ExtraDataList::GetItemDropper()
{
    TESObjectREFR* dropper = 0;
    ExtraItemDropper* pextra = (ExtraItemDropper*)GetExtraData(EXTRA_ITEMDROPPER);
    if (pextra)
        dropper = pextra->pDropper;
    return dropper;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041FF40 XB1.2.1 ? PC1.2 0x0041FD60 PC1.1 0x0041E610 PC1.0 0x0041E780 XB1.0 ?.
void ExtraDataList::SetLevelItemExtraFlag(bool bflag)
{
    ExtraLeveledItem* pExtra = (ExtraLeveledItem*)GetExtraData(EXTRA_LEVELITEM);
    if (pExtra)
        pExtra->bdefault = bflag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00420380 XB1.2.1 ? PC1.2 0x004201A0 PC1.1 0x0041E9B0 PC1.0 0x0041EB20 XB1.0 ?.
void ExtraDataList::SetEnableStateParentFlags(UInt8 acFlags)
{
    ExtraEnableStateParent* pextra = (ExtraEnableStateParent*)GetExtraData(EXTRA_ENABLESTATEPARENT);
    if (pextra)
        pextra->cFlags = acFlags;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004204A0 XB1.2.1 ? PC1.2 0x004202C0 PC1.1 0x0041EAD0 PC1.0 0x0041EC40 XB1.0 ?.
void ExtraDataList::RemoveDroppedItemList()
{
    ExtraDroppedItemList* pextra = (ExtraDroppedItemList*)GetExtraData(EXTRA_DROPPEDITEMLIST);
    if (pextra)
        RemoveExtra(EXTRA_DROPPEDITEMLIST);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00424B60 XB1.2.1 0x82138B00 PC1.2 0x00424970 PC1.1 0x00424380 PC1.0 0x00424480 XB1.0 ?.
void ExtraDataList::AddDroppedItem(TESObjectREFR* apItem)
{
    TESObjectREFR* item = apItem;
    if (!item)
        return;
    ExtraDroppedItemList* pextra = (ExtraDroppedItemList*)GetExtraData(EXTRA_DROPPEDITEMLIST);
    if (!pextra)
    {
        pextra = new ExtraDroppedItemList;
        AddExtra(pextra);
    }
    if (!pextra->DroppedItemList.IsInList(item))
        pextra->DroppedItemList.AddHead(item);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00424C00 XB1.2.1 0x82138BD8 PC1.2 0x00424A10 PC1.1 0x004217A0 PC1.0 0x00421910 XB1.0 ?.
void ExtraDataList::RemoveDroppedItem(TESObjectREFR* apItem)
{
    if (!apItem)
        return;
    ExtraDroppedItemList* pextra = (ExtraDroppedItemList*)GetExtraData(EXTRA_DROPPEDITEMLIST);
    if (!pextra)
        return;
    BSSimpleList<TESObjectREFR*>* list = &pextra->DroppedItemList;
    list->Remove(apItem);
    if (list->IsEmpty())
        RemoveExtra(pextra, true);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004204E0 XB1.2.1 0x82138C60 PC1.2 0x00420300 PC1.1 0x0041EB10 PC1.0 0x0041EC80 XB1.0 ?.
void ExtraDataList::SetWaterType(TESWaterForm* apWater)
{
    if (apWater)
    {
        ExtraCellWaterType* pextra = (ExtraCellWaterType*)GetExtraData(EXTRA_WATERTYPE);
        if (pextra)
            pextra->pWater = apWater;
        else
        {
            pextra = new ExtraCellWaterType();
            pextra->pWater = apWater;
            AddExtra(pextra);
        }
    }
    else
        RemoveExtra(EXTRA_WATERTYPE);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004205C0 XB1.2.1 0x82138D20 PC1.2 0x004203E0 PC1.1 0x0041EBE0 PC1.0 0x0041ED50 XB1.0 ?.
void ExtraDataList::SetRandomTeleportMarker(TESObjectREFR* apMarker)
{
    if (apMarker)
    {
        ExtraRandomTeleportMarker* pextra = (ExtraRandomTeleportMarker*)GetExtraData(EXTRA_TELEPORTMARKER);
        if (pextra)
            pextra->pMarker = apMarker;
        else
        {
            pextra = new ExtraRandomTeleportMarker();
            pextra->pMarker = apMarker;
            AddExtra(pextra);
        }
    }
    else
        RemoveExtra(EXTRA_TELEPORTMARKER);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004206A0 XB1.2.1 0x82138DE0 PC1.2 0x004204C0 PC1.1 0x0041ECB0 PC1.0 0x0041EE20 XB1.0 ?.
void ExtraDataList::SetMerchantContainer(TESObjectREFR* apRef)
{
    if (apRef)
    {
        ExtraMerchantContainer* pextra = (ExtraMerchantContainer*)GetExtraData(EXTRA_MERCHANTCONTAINER);
        if (pextra)
            pextra->pContainer = apRef;
        else
        {
            pextra = new ExtraMerchantContainer();
            pextra->pContainer = apRef;
            AddExtra(pextra);
        }
    }
    else
        RemoveExtra(EXTRA_MERCHANTCONTAINER);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420760 XB1.2.1 ? PC1.2 0x00420580 PC1.1 0x0041ED60 PC1.0 0x0041EED0 XB1.0 ?.
SInt32 ExtraDataList::GetLevCreaModifier()
{
    ExtraLevCreaModifier* pextra = (ExtraLevCreaModifier*)GetExtraData(EXTRA_LEVCREA_MOD);
    return pextra ? pextra->iModifier : 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420780 XB1.2.1 0x82138EA0 PC1.2 0x004205A0 PC1.1 0x0041ED80 PC1.0 0x0041EEF0 XB1.0 ?.
void ExtraDataList::SetLevCreaModifier(SInt32 aiVal)
{
    if (aiVal)
    {
        ExtraLevCreaModifier* pextra = (ExtraLevCreaModifier*)GetExtraData(EXTRA_LEVCREA_MOD);
        if (pextra)
            pextra->iModifier = aiVal;
        else
        {
            pextra = new ExtraLevCreaModifier();
            pextra->iModifier = aiVal;
            AddExtra(pextra);
        }
    }
    else
        RemoveExtra(EXTRA_LEVCREA_MOD);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420860 XB1.2.1 0x82138F60 PC1.2 0x00420680 PC1.1 0x0041EE50 PC1.0 0x0041EFC0 XB1.0 ?.
void ExtraDataList::SetTravelHorse(TESObjectREFR* apRef)
{
    if (apRef)
    {
        ExtraTravelHorse* pextra = (ExtraTravelHorse*)GetExtraData(EXTRA_TRAVELHORSE);
        if (pextra)
            pextra->pHorse = apRef;
        else
        {
            pextra = new ExtraTravelHorse();
            pextra->pHorse = apRef;
            AddExtra(pextra);
        }
    }
    else
        RemoveExtra(EXTRA_TRAVELHORSE);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004209C0 XB1.2.1 ? PC1.2 0x004207E0 PC1.1 0x0041EF90 PC1.0 0x0041F100 XB1.0 ?.
void ExtraDataList::ClearRumorsExtra()
{
    RemoveExtra(EXTRA_NO_RUMORS);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004209D0 XB1.2.1 0x821390C0 PC1.2 0x004207F0 PC1.1 0x0041EFB0 PC1.0 0x0041F120 XB1.0 ?.
void ExtraDataList::SetLeveledCreature(bool abVal)
{
    if (abVal)
    {
        int bits = iFlags[6];
        if (!(bits & 0x20))
            AddExtra(new ExtraLeveledCreature);
    }
    else
        RemoveExtra(EXTRA_LEVELEDCREATURE);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420C40 XB1.2.1 0x8220E828 PC1.2 0x00420A60 PC1.1 0x0041F1F0 PC1.0 0x0041F360 XB1.0 ?.
float ExtraDataList::GetNorthRotation()
{
    ExtraNorthRotation* pextra = (ExtraNorthRotation*)GetExtraData(EXTRA_NORTHROTATION);
    if (pextra)
        return pextra->fNorthRot;
    return 0.0f;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420D40 XB1.2.1 0x82139408 PC1.2 0x00420B60 PC1.1 0x0041F2F0 PC1.0 0x0041F460 XB1.0 ?.
void ExtraDataList::SetXTarget(TESObjectREFR* apTarget)
{
    if (apTarget)
    {
        ExtraXTarget* pextra = (ExtraXTarget*)GetExtraData(EXTRA_XTARGET);
        if (pextra)
            pextra->pTarget = apTarget;
        else
        {
            pextra = new ExtraXTarget();
            pextra->pTarget = apTarget;
            AddExtra(pextra);
        }
    }
    else
        RemoveExtra(EXTRA_XTARGET);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00424C50 XB1.2.1 0x821394C8 PC1.2 0x00424A60 PC1.1 0x00424420 PC1.0 0x00424520 XB1.0 ?.
void ExtraDataList::AddFollower(Actor* apActor)
{
    ExtraFollower* pextra = (ExtraFollower*)GetExtraData(EXTRA_FOLLOWER);
    if (!pextra)
    {
        pextra = new ExtraFollower();
        AddExtra(pextra);
    }
    if (!pextra->pActorlist->IsInList(apActor))
        pextra->pActorlist->AddHead(apActor);
    pSaveLoadGame->GetLoading();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00424D00 XB1.2.1 0x82139750 PC1.2 0x00424B10 PC1.1 0x004217F0 PC1.0 0x00421960 XB1.0 ?.
void ExtraDataList::RemoveFollower(Actor* apActor)
{
    ExtraFollower* pextra = (ExtraFollower*)GetExtraData(EXTRA_FOLLOWER);
    if (pextra)
    {
        pextra->pActorlist->Remove(apActor);
        pSaveLoadGame->GetLoading();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00420EF0 XB1.2.1 ? PC1.2 0x00420D10 PC1.1 0x0041F480 PC1.0 0x0041F5F0 XB1.0 ?.
ExtraFollower* ExtraDataList::GetFollowerExtra()
{
    return (ExtraFollower*)GetExtraData(EXTRA_FOLLOWER);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00420F00 XB1.2.1 ? PC1.2 0x00420D20 PC1.1 0x0041F490 PC1.0 0x0041F600 XB1.0 ?.
void ExtraDataList::RemoveFollowerExtra()
{
    ExtraFollower* pextra = (ExtraFollower*)GetExtraData(EXTRA_FOLLOWER);
    if (pextra)
        RemoveExtra(EXTRA_FOLLOWER);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00424A70 XB1.2.1 0x82138920 PC1.2 0x00424880 PC1.1 0x004242E0 PC1.0 0x004243E0 XB1.0 ?.
void ExtraDataList::AddEnableStateChild(TESObjectREFR* apChild)
{
    if (!apChild)
        return;
    ExtraEnableStateChildren* data = (ExtraEnableStateChildren*)GetExtraData(EXTRA_ENABLESTATECHILDREN);
    if (!data)
    {
        data = new ExtraEnableStateChildren;
        AddExtra(data);
    }
    if (!data->ChildList.IsInList(apChild))
        data->ChildList.AddHead(apChild);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420F20 XB1.2.1 ? PC1.2 0x00420D40 PC1.1 0x0041F4B0 PC1.0 0x0041F620 XB1.0 ?.
void ExtraDataList::SetPersuasionPercentageExtra(float afamount, float aftime, char aiday, CALENDAR_MONTH aimonth)
{
    ExtraPersuasionPercent* pextra = (ExtraPersuasionPercent*)GetExtraData(EXTRA_PERSUASIONPERCENTAGE);
    if (!pextra)
    {
        pextra = new ExtraPersuasionPercent;
        AddExtra(pextra);
    }
    pextra->fpercent = afamount;
    pextra->fTimeStamp = aftime;
    pextra->iday = aiday;
    pextra->imonth = aimonth;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00420FD0 XB1.2.1 ? PC1.2 0x00420DF0 PC1.1 0x0041F550 PC1.0 0x0041F6C0 XB1.0 ?.
char* ExtraDataList::GetLastFinishedSequence()
{
    ExtraLastFinishedSequence* plast = (ExtraLastFinishedSequence*)GetExtraData(EXTRA_LASTFINISHEDSEQUENCE);
    return plast ? plast->pLastSequenceName : 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004210E0 XB1.2.1 0x82139A50 PC1.2 0x00420F00 PC1.1 0x0041F650 PC1.0 0x0041F7C0 XB1.0 ?.
void ExtraDataList::SetSavedAttachedAnimation(void* apBuffer)
{
    ExtraSavedMovementData* pextra = (ExtraSavedMovementData*)GetExtraData(EXTRA_SAVEDMOVEMENTDATA);
    if (!pextra)
    {
        pextra = (ExtraSavedMovementData*)new ExtraSavedMovementData();
        AddExtra(pextra);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x24)
    {
        if (pextra->pAttachedAnimationBuffer)
        {
            MessageHandler::pHandler->Assert("SetSavedAttachedAnimation() is being called when there is already a saved attached animation.");
            pextra->pAttachedAnimationBuffer = apBuffer;
        }
        else
            pextra->pAttachedAnimationBuffer = apBuffer;
    }
    else
        pextra->pAttachedAnimationBuffer = apBuffer;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004211C0 XB1.2.1 ? PC1.2 0x00420FE0 PC1.1 0x0041F720 PC1.0 0x0041F890 XB1.0 ?.
void* ExtraDataList::GetSavedAttachedAnimation()
{
    ExtraSavedMovementData* pextra = (ExtraSavedMovementData*)GetExtraData(EXTRA_SAVEDMOVEMENTDATA);
    return pextra ? pextra->pAttachedAnimationBuffer : 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004211E0 XB1.2.1 0x82139B30 PC1.2 0x00421000 PC1.1 0x0041F740 PC1.0 0x0041F8B0 XB1.0 ?.
void ExtraDataList::SetSavedHavokData(void* apBuffer)
{
    ExtraSavedMovementData* pextra = (ExtraSavedMovementData*)GetExtraData(EXTRA_SAVEDMOVEMENTDATA);
    if (!pextra)
    {
        pextra = (ExtraSavedMovementData*)new ExtraSavedMovementData();
        AddExtra(pextra);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x24)
    {
        if (pextra->pHavokBuffer)
        {
            MessageHandler::pHandler->Assert("SetSavedHavokData() is being called when there is already saved havok data.");
            pextra->pHavokBuffer = apBuffer;
        }
        else
            pextra->pHavokBuffer = apBuffer;
    }
    else
        pextra->pHavokBuffer = apBuffer;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00424440 XB1.2.1 0x82137668 PC1.2 0x00424250 PC1.1 0x00421210 PC1.0 0x00421380 XB1.0 ?.
void ExtraDataList::SetCanopyShadowMask(SInt32 aeState, NiRenderedTexture* apTex, _D3DLOCKED_RECT*& apOutRect)
{
    ExtraCellCanopyShadowMask* pExtra = (ExtraCellCanopyShadowMask*)GetExtraData(EXTRA_CELL_CANOPYSHADOW_MASK);
    if (!aeState)
    {
        if (pExtra)
            RemoveExtra(pExtra, true);
        return;
    }
    if (!pExtra)
    {
        pExtra = new ExtraCellCanopyShadowMask((ExtraCellCanopyShadowMask::CELL_STATE)aeState, apTex);
        AddExtra(pExtra);
    }
    else
    {
        pExtra->eState = (ExtraCellCanopyShadowMask::CELL_STATE)aeState;
        pExtra->spMask = apTex;
    }
    apOutRect = &pExtra->Rect;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004212F0 XB1.2.1 0x82139E48 PC1.2 0x00421110 PC1.1 0x0041F840 PC1.0 0x0041F9B0 XB1.0 ?.
void ExtraDataList::ClearSavedMovementDataAttachedAnimation()
{
    ExtraSavedMovementData* pextra = (ExtraSavedMovementData*)GetExtraData(EXTRA_SAVEDMOVEMENTDATA);
    if (pextra && pextra->pAttachedAnimationBuffer)
    {
        g_formHeap.FreeIfNotNull(pextra->pAttachedAnimationBuffer);
        UInt16* pBuffer = (UInt16*)g_formHeap.AllocateMemory(6, 1);
        pextra->pAttachedAnimationBuffer = pBuffer;
        pBuffer[0] = 4;
        pBuffer[1] = 0;
        pBuffer[2] = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00425040 XB1.2.1 0x8213D960 PC1.2 0x00424E50 PC1.1 0x00425C10 PC1.0 0x00425D00 XB1.0 ?.
void ExtraDataList::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags, TESObjectREFR* apRef, TESForm* apBaseObject)
{
    bool bisActor = false;
    if (apRef && apRef->IsActor())
        bisActor = true;
    if (aiFlags & (CHANGE_REFR_EXTRA_SCRIPT | CHANGE_REFR_ALL_EXTRA))
    {
        ExtraScript* pscriptExtra = (ExtraScript*)GetExtraData(EXTRA_SCRIPT);
        if (pscriptExtra && apBaseObject)
        {
            TESScriptableForm* pscriptableForm = dynamic_cast<TESScriptableForm*>(apBaseObject);
            if (bisActor)
            {
                TESActorBase* pactorBase = ((Actor*)apRef)->GetActorBase(true);
                if (pactorBase)
                    pscriptableForm = pactorBase;
            }
            UInt32 iscriptID = 0;
            if (pscriptExtra->pScript)
                iscriptID = pscriptExtra->pScript->GetFormID();
            if (pscriptableForm && (!pscriptableForm->GetFormScript() || pscriptableForm->GetFormScript()->GetFormID() != iscriptID))
                RemoveExtra(EXTRA_SCRIPT);
        }
    }
    if (aiFlags & CHANGE_REFR_ALL_EXTRA)
    {
        ExtraReferencePointer* prefptr = (ExtraReferencePointer*)GetExtraData(EXTRA_REFERENCE_POINTER);
        if (prefptr)
        {
            prefptr->pRef = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)prefptr->pRef));
            if (!prefptr->pRef)
                RemoveReferencePointer();
        }
    }
    if (aiFlags & CHANGE_REFR_ALL_EXTRA)
    {
        ExtraPoison* ppoisonExtra = (ExtraPoison*)GetExtraData(EXTRA_POISON);
        if (ppoisonExtra)
        {
            UInt32 formID = (UInt32)(uintptr_t)ppoisonExtra->pPoison;
            AlchemyItem* ppoison = dynamic_cast<AlchemyItem*>(TESForm::GetFormByNumericID(formID));
            if (ppoison)
                SetPoison(ppoison);
        }
    }
    if (bisActor)
    {
        ExtraPackage* pextraPackage = (ExtraPackage*)GetExtraData(EXTRA_PACKAGE);
        if (pextraPackage)
        {
            if (pDataHandler->IsFormIDCreated(pextraPackage->pPack->GetFormID()))
                pextraPackage->pPack->InitLoadGame();
            pextraPackage->pPack->CalculateProcedureType();
            if (pextraPackage->pTarg)
                pextraPackage->pTarg = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)pextraPackage->pTarg));
        }
        if (aiFlags & CHANGE_ACTOR_EXTRA_TRESPASS_PACKAGE)
        {
            ExtraTresPassPackage* ptrespass = (ExtraTresPassPackage*)GetExtraData(EXTRA_TRESPASS_PACKAGE);
            if (ptrespass && ptrespass->pPack)
                ptrespass->pPack->InitLoadGame();
        }
        ExtraFollower* pFollowers = GetFollowerExtra();
        if (pFollowers)
        {
            BSSimpleList<Actor*>* plist = pFollowers->pActorlist;
            while (plist && !plist->IsEmpty())
            {
                Actor* pactor = plist->GetItem();
                if (pactor)
                {
                    UInt32 iactorID = (UInt32)(uintptr_t)pactor;
                    pactor = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(iactorID));
                }
                if (!pactor)
                    plist->RemoveHead();
                else
                {
                    plist->SetItem(pactor);
                    plist = plist->GetNext();
                }
            }
        }
        if (aiFlags & CHANGE_ACTOR_EXTRA_OBLIVION_ENTRY)
        {
            ExtraOblivionEntry* poblivionEntry = (ExtraOblivionEntry*)GetExtraData(EXTRA_OBLIVIONENTRY);
            if (poblivionEntry->pOblivionEntryGate)
            {
                UInt32 igateID = (UInt32)(uintptr_t)poblivionEntry->pOblivionEntryGate;
                poblivionEntry->pOblivionEntryGate = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(igateID));
            }
        }
    }
    else
    {
        if (aiFlags & CHANGE_OBJECT_EXTRA_MAGIC)
        {
            NonActorMagicCaster* pnonactorCaster = dynamic_cast<NonActorMagicCaster*>(GetExtraData(EXTRA_MAGICCASTER));
            if (pnonactorCaster)
            {
                MagicCaster* pMagicCaster = pnonactorCaster;
                UInt32 uiSpell = (UInt32)(uintptr_t)pMagicCaster->GetCurrentSpell();
                UInt32 uiTarget = (UInt32)(uintptr_t)pMagicCaster->GetDesiredTarget();
                UInt32 uiRef = (UInt32)(uintptr_t)pMagicCaster->GetCasterStatsObject();
                if (uiSpell)
                    pMagicCaster->SetCurrentSpell(MagicItem::GetMagicItemByNumericID(uiSpell));
                if (uiTarget)
                    pMagicCaster->SetDesiredTarget(MagicTarget::GetMagicTargetByNumericID(uiTarget));
                if (uiRef)
                    pnonactorCaster->SetCasterStatsObject(dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uiRef)));
            }
            NonActorMagicTarget* pnonactorTarget = dynamic_cast<NonActorMagicTarget*>(GetExtraData(EXTRA_MAGICTARGET));
            if (pnonactorTarget)
            {
                MagicTarget* pMagicTarget = pnonactorTarget;
                UInt32 uiRef = (UInt32)(uintptr_t)pMagicTarget->GetTargetStatsObject();
                if (uiRef)
                    pnonactorTarget->SetTargetStatsObject(dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uiRef)));
                ActiveEffect::InitLoadGameActiveEffectList(pMagicTarget->GetActiveEffectList(), 0);
            }
        }
        if (aiFlags & CHANGE_DOOR_EXTRA_TELEPORT)
        {
            DoorTeleportData* pteleport = GetTeleport();
            pteleport->InitLoadGame();
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() < 0x46)
    {
        BSSimpleList<TESObjectREFR*>* plist = GetDroppedItemList();
        BSSimpleList<TESObjectREFR*>* plastList = 0;
        while (plist && (!plist->IsEmpty()))
        {
            TESObjectREFR* pref = plist->GetItem();
            UInt32 irefID = (UInt32)(uintptr_t)pref;
            if (pref)
                pref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)pref));
            if (!pref)
            {
                if (!plastList)
                {
                    plist->RemoveHead();
                    if (plist->IsEmpty())
                        break;
                }
                else
                {
                    ((BSSimpleList<UInt32>*)plastList)->Remove(irefID);
                    plist = plastList->m_pkNext;
                }
            }
            else
            {
                plist->m_item = pref;
                pref->GetExtra()->SetItemDropper(apRef);
                plastList = plist;
                plist = plist->m_pkNext;
            }
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x46)
    {
        TESObjectREFR* pref = GetItemDropper();
        if (pref)
        {
            pref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)pref));
            SetItemDropper(pref);
            if (pref)
                pref->GetExtra()->AddDroppedItem(apRef);
        }
    }
    ExtraFriendHitList* pfriendHitList = dynamic_cast<ExtraFriendHitList*>(GetExtraData(EXTRA_FRIEND_HIT_LIST));
    if (pfriendHitList)
    {
        BSSimpleList<FriendHit*>* plist = pfriendHitList->pListHits;
        while (plist)
        {
            FriendHit* pfriendHit = plist->GetItem();
            if (pfriendHit)
            {
                pfriendHit->pRef = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)pfriendHit->pRef));
                if (!pfriendHit->pRef)
                {
                    plist->RemoveHead();
                    delete pfriendHit;
                    continue;
                }
            }
            plist = plist->m_pkNext;
        }
    }
    TESObjectREFR* ptarget = GetHeadTrackTargetExtra();
    if (ptarget)
        SetHeadTrackTargetExtra(dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)ptarget)));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00422BA0 XB1.2.1 0x8213E6E0 PC1.2 0x004229C0 PC1.1 0x0041F920 PC1.0 0x0041FA90 XB1.0 ?.
void ExtraDataList::SetQuickKey(char acValue)
{
    ExtraQuickKey* pextra = (ExtraQuickKey*)GetExtraData(EXTRA_QUICK_KEY);
    if (!pextra)
        AddExtra(new ExtraQuickKey(acValue));
    else
        pextra->cquickkey = acValue;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00422C40 XB1.2.1 0x8213E788 PC1.2 0x00422A60 PC1.1 0x0041F9B0 PC1.0 0x0041FB20 XB1.0 ?.
char ExtraDataList::GetQuickKey()
{
    char result = -1;
    ExtraQuickKey* pextra = (ExtraQuickKey*)GetExtraData(EXTRA_QUICK_KEY);
    if (pextra)
        result = pextra->cquickkey;
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00422C60 XB1.2.1 ? PC1.2 0x00422A80 PC1.1 0x0041F9D0 PC1.0 0x0041FB40 XB1.0 ?.
void ExtraDataList::RemoveQuickKey()
{
    RemoveExtra(EXTRA_QUICK_KEY);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00422C70 XB1.2.1 0x8213E7E0 PC1.2 0x00422A90 PC1.1 0x0041F9E0 PC1.0 0x0041FB50 XB1.0 ?.
void ExtraDataList::SetInfoGeneralTopic(MenuTopic* apItem)
{
    ExtraInfoGeneralTopic* pextra = (ExtraInfoGeneralTopic*)GetExtraData(EXTRA_INFO_GENERAL_TOPIC);
    if (!pextra)
        AddExtra(new ExtraInfoGeneralTopic(apItem));
    else
        pextra->pInfoGen = apItem;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00425970 XB1.2.1 ? PC1.2 0x00425780 PC1.1 0x00426210 PC1.0 0x00426300 XB1.0 ?.
MenuTopic* ExtraDataList::GetInfoGeneralTopic(TESObjectREFR* apSpeaker)
{
    MenuTopic* pItem = 0;
    ExtraInfoGeneralTopic* pextra = (ExtraInfoGeneralTopic*)GetExtraData(EXTRA_INFO_GENERAL_TOPIC);
    if (pextra)
    {
        pItem = pextra->pInfoGen;
        if (pItem && pItem->GetResponseListEmpty())
            pItem->FillResponseList(pItem->pQuest, pItem->pTopic, pItem->GetInfo(), apSpeaker);
    }
    return pItem;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00422D20 XB1.2.1 0x8213E888 PC1.2 0x00422B40 PC1.1 0x0041FA80 PC1.0 0x0041FBF0 XB1.0 ?.
void ExtraDataList::SetHaggleAmount(float afAmount)
{
    ExtraHaggleAmount* pextra = (ExtraHaggleAmount*)GetExtraData(EXTRA_HAGGLE_AMOUNT);
    if (!pextra)
        AddExtra(new ExtraHaggleAmount(afAmount));
    else
        pextra->famount = afAmount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00422DC0 XB1.2.1 0x8213E930 PC1.2 0x00422BE0 PC1.1 0x0041FB10 PC1.0 0x0041FC80 XB1.0 ?.
float ExtraDataList::GetHaggleAmount()
{
    float amount = 0.0f;
    ExtraHaggleAmount* pextra = (ExtraHaggleAmount*)GetExtraData(EXTRA_HAGGLE_AMOUNT);
    if (pextra)
        amount = pextra->famount;
    return amount;
}


// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00424510 XB1.2.1 ? PC1.2 0x00424320 PC1.1 0x004275B0 PC1.0 0x004276A0 XB1.0 ?.
ExtraEditorID::ExtraEditorID(const char* apEditorID) : BSExtraData(EXTRA_EDITOR_ID)
{
    cEditorID.Set(apEditorID, 0);
}

// FUNCTION PC1.2.1 0x00424580 XB1.2.1 ? PC1.2 0x00424390 PC1.1 0x00427700 PC1.0 0x004277F0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00426890 XB1.2.1 0x821377D8 PC1.2 0x004266A0 PC1.1 0x004276E0 PC1.0 0x004277D0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00422DF0 XB1.2.1 ? PC1.2 0x00422C00 PC1.1 - PC1.0 - XB1.0 ?.
bool MenuTopic::GetResponseListEmpty()
{
    return lResponses.ItemsInList() == 0;
}

// Whether the presence bit of the type is set.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool BaseExtraList::HasExtra(UInt8 acType)
{
    int bit = acType;
    UInt32 index = (UInt32)bit >> 3;
    bool bPresent = false;
    if (index < 0x0C && (iFlags[index] & (1 << (bit % 8))))
        bPresent = true;
    return bPresent;
}

// Sets or clears the presence bit of the type.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BaseExtraList::SetHasExtra(UInt8 acType, bool abVal)
{
    int bit = acType;
    UInt32 index = (UInt32)bit >> 3;
    if (index < 0x0C)
    {
        if (abVal)
            iFlags[index] |= 1 << (bit % 8);
        else
            iFlags[index] &= ~(1 << (bit % 8));
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool ExtraEnableStateParent::IsInverse()
{
    return (cFlags & 1) ? true : false;
}
