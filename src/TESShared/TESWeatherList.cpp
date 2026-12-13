// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESWeatherList.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <malloc.h>
#include <math.h>
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataGrass.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionDataWeather.h"
#include "TESShared/RegionSystem/TESRegionGrassObject.h"
#include "TESShared/RegionSystem/TESRegionGrassObjectList.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESWeather.h"
#include <intrin.h>
#include <mbstring.h>
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include <stdio.h>
#include "TESShared/BSSimpleList.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/DiskLayout.h"

// FUNCTION PC1.2.1 0x004EED50 XB1.2.1 ? PC1.2 0x004EED20 PC1.1 0x004E4980 PC1.0 0x004E4BD0 XB1.0 ?.
TESWeatherList::TESWeatherList()
{
    FlushList();
}

// FUNCTION PC1.2.1 0x004EED70 XB1.2.1 ? PC1.2 0x004EED40 PC1.1 0x004E4860 PC1.0 0x004E4C10 XB1.0 ?.
TESWeatherList::~TESWeatherList()
{
    FlushList();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005B1D70 XB1.2.1 0x82230AC8 PC1.2 0x005B1D20 PC1.1 0x004E4860 PC1.0 0x004E4C10 XB1.0 ?.
void TESWeatherList::FlushList()
{
    BSSimpleList<void*>* pCurrentNode = this;
    while (pCurrentNode)
    {
        delete pCurrentNode->m_item;
        pCurrentNode = pCurrentNode->m_pkNext;
    }
    RemoveAll();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EEB30 XB1.2.1 0x822307A0 PC1.2 0x004EEB00 PC1.1 0x004E4740 PC1.0 0x004E4A40 XB1.0 ?.
void TESWeatherList::Save(CHUNK_ID aeChunkID)
{
    UInt32 uiCount = ItemsInList();
    if (uiCount > 0)
    {
        WeatherEntry* tmpArray = new WeatherEntry[uiCount];
        UInt32 i = 0;
        BSSimpleList<void*>* pCurrentNode = this;
        do
        {
            tmpArray[i].pWeather = (TESWeather*)(uintptr_t)((WeatherEntry*)pCurrentNode->m_item)->pWeather->GetFormID();
            tmpArray[i].uiChance = ((WeatherEntry*)pCurrentNode->m_item)->uiChance;
            pCurrentNode = pCurrentNode->m_pkNext;
            i++;
        } while (pCurrentNode);
        TESForm::AddChunk(aeChunkID, tmpArray, i * sizeof(WeatherEntry));
        delete[] tmpArray;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004EED80 XB1.2.1 0x82230880 PC1.2 0x004EED50 PC1.1 0x004E49C0 PC1.0 0x004E4C40 XB1.0 ?.
void TESWeatherList::CopyComponent(const TESWeatherList* apCopyWL, bool abAppend)
{
    if (!apCopyWL)
        return;
    if (!abAppend)
        FlushList();
    if (apCopyWL->IsEmpty())
        return;
    const BSSimpleList<void*>* pCurrentNode = apCopyWL;
    do
    {
        WeatherEntry* pNewEntry = (WeatherEntry*)FormHeap_Allocate(sizeof(WeatherEntry));
        *pNewEntry = *(WeatherEntry*)pCurrentNode->m_item;
        Append(pNewEntry);
        pCurrentNode = pCurrentNode->m_pkNext;
    } while (pCurrentNode);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004EEBB0 XB1.2.1 ? PC1.2 0x004EEB80 PC1.1 0x004E47C0 PC1.0 0x004E4AC0 XB1.0 ?.
bool TESWeatherList::CompareComponent(TESWeatherList* apCompareWL)
{
    if (!apCompareWL)
        return true;
    if (IsEmpty() && apCompareWL->IsEmpty())
        return false;
    if (ItemsInList() != apCompareWL->ItemsInList())
        return true;
    for (BSSimpleList<void*>* pThisNode = this; pThisNode; pThisNode = pThisNode->GetNext())
    {
        bool bFound = false;
        BSSimpleList<void*>* pCompNode = apCompareWL;
        while (!bFound && pCompNode)
        {
            bFound = memcmp(pThisNode->m_item, pCompNode->m_item, sizeof(WeatherEntry)) == 0;
            pCompNode = pCompNode->GetNext();
        }
        if (!bFound)
            return true;
    }
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004EECE0 XB1.2.1 0x82230B20 PC1.2 0x004EECB0 PC1.1 0x004E4890 PC1.0 0x004E4B60 XB1.0 ?.
TESWeather* TESWeatherList::GetRandomWeather()
{
    UInt32 uiSum = 0;
    BSSimpleList<void*>* pCurrentNode = this;
    if (pCurrentNode)
    {
        do
        {
            WeatherEntry* pEntry = (WeatherEntry*)pCurrentNode->GetItem();
            uiSum += pCurrentNode->GetItem() ? pEntry->uiChance : 0;
            pCurrentNode = pCurrentNode->m_pkNext;
        } while (pCurrentNode);
        if (uiSum)
        {
            UInt32 uiRand = Random() % uiSum;
            UInt32 uiLow = 0;
            UInt32 uiHigh = (UInt32)-1;
            WeatherEntry* pEntry;
            pCurrentNode = this;
            do
            {
                pEntry = (WeatherEntry*)pCurrentNode->m_item;
                if (pEntry)
                {
                    uiHigh += pEntry->uiChance;
                    if (uiLow <= uiRand && uiRand <= uiHigh)
                        break;
                    uiLow += pEntry->uiChance;
                }
                pCurrentNode = pCurrentNode->m_pkNext;
            } while (pCurrentNode);
            if (pEntry)
                return pEntry->pWeather;
        }
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EEDD0 XB1.2.1 0x82230BF8 PC1.2 0x004EEDA0 PC1.1 0x004E4B10 PC1.0 0x004E4D90 XB1.0 ?.
void TESWeatherList::LoadWeatherListChunk(TESWeatherList* apWeatherList, TESFile* apFile, TESForm* pForm)

{
    if (!apFile || !apWeatherList || !pForm)
        return;
#ifdef VIBLIVION  // file entries are 8 bytes: weather ID, chance
    UInt32 uiCount = apFile->GetChunkSize() / 8;
    if (uiCount <= 0)
        return;
    apWeatherList->FlushList();
    WeatherEntry* tmpArray = new WeatherEntry[uiCount];
    {
        static const DiskField kFields[] = { VIBLIVION_DISK_FIELD(WeatherEntry, pWeather, 0),
            VIBLIVION_DISK_FIELD(WeatherEntry, uiChance, 4) };
        UInt8* pdisk = new UInt8[uiCount * 8];
        if (!apFile->GetChunkData(pdisk, uiCount * 8))
            Warning("Error getting TESWeatherList chunk for form ID: %d", pForm->GetFormID());
        for (UInt32 j = 0; j < uiCount; j++)
            DiskToMem(&tmpArray[j], pdisk + j * 8, 8, kFields, VIBLIVION_DISK_COUNT(kFields));
        delete[] pdisk;
    }
#else
    UInt32 uiCount = apFile->GetChunkSize() / sizeof(WeatherEntry);
    if (uiCount <= 0)
        return;
    apWeatherList->FlushList();
    WeatherEntry* tmpArray = new WeatherEntry[uiCount];
    if (!apFile->GetChunkData(tmpArray, uiCount * sizeof(WeatherEntry)))
        Warning("Error getting TESWeatherList chunk for form ID: %d", pForm->GetFormID());
#endif
    for (UInt32 i = 0; i < uiCount; i++)
    {
        WeatherEntry* pentry = &tmpArray[i];
        TESForm::AddCompileIndex(*(UInt32*)&pentry->pWeather, apFile);
        WeatherEntry* pnew = (WeatherEntry*)FormHeap_Allocate(sizeof(WeatherEntry));
        pnew->pWeather = dynamic_cast<TESWeather*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)pentry->pWeather));
        if (!pnew->pWeather)
        {
            Warning("Error while loading weather list...cannot identify TESWeather from form ID: (%08X)", pentry->pWeather);
            FormHeap_Free(pnew);
        }
        else
        {
            pnew->uiChance = pentry->uiChance;
            apWeatherList->AddHead(pnew);
        }
    }
    apWeatherList->Sort((int (*)(void*, void*))TESWeatherList::SortCompare);
    delete tmpArray;
}


