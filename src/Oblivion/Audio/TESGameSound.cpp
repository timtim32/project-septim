// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Audio/TESGameSound.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSShader/ShadowSceneNode.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <math.h>
#ifdef XENON
#include <xaudio.h>
#include "Oblivion/Misc/XFileCache.h"
#include "TESShared/IOManager.h"
#include "Oblivion/Misc/Main.h"
#endif
#include <mbstring.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSString.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include <time.h>
#include <windows.h>
#ifndef XENON
#include <mmsystem.h>
#include <dsound.h>
#endif
#include "xmmintrin.h"
#include "TESShared/GlobalFunc.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x00A00130 XB1.2.1 ? PC1.2 0x009FFE50 PC1.1 0x009D8930 PC1.0 0x009C7700 XB1.0 ?.
// DEST PC1.2.1 0x00A26770 XB1.2.1 ? PC1.2 0x00A26490 PC1.1 0x009FA400 PC1.0 0x009E8D90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B23C58 XB1.2.1 ? PC1.2 0x00B23C58 PC1.1 0x00B0035C PC1.0 0x00AE67AC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fHeadroomdB("fHeadroomdB:Audio", 2.0f);


// GLOBAL PC1.2.1 0x00B3C210 XB1.2.1 0x82AF16BC PC1.2 0x00B3C210 PC1.1 0x00B00320 PC1.0 0x00AE6770 XB1.0 ?. Name src: OR PDB
UInt32 TESGameSound::iGlobalSoundCount;


#ifdef XENON
// The tag and size that start every RIFF chunk. Name src: inferred
// Type location src: inferred.
struct RiffChunkHeader
{
    UInt32 uiChunkID;  // 00. Name src: inferred
    UInt32 uiSize;     // 04. Name src: inferred
};

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82467648 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HRESULT RiffChunk::Open()
{
    SInt32 iOffset = 0;
    if (pParent)
    {
        iOffset = pParent->uiDataOffset;
        if (pParent->uiChunkID == 'RIFF')
            iOffset += sizeof(UInt32);
    }
    for (;;)
    {
        RiffChunkHeader kHeader;
        UInt32 uiRead;
        if (iOffset < 0x80 && (UInt32)(iOffset + sizeof(RiffChunkHeader)) < 0x80)
        {
            kHeader = *(RiffChunkHeader*)(pOwner->pHeader + iOffset);
            uiRead = sizeof(RiffChunkHeader);
        }
        else
        {
            pFile->Seek(iOffset, NiFile::ms_iSeekSet);
            uiRead = pFile->NiBinaryStream::Read(&kHeader, sizeof(RiffChunkHeader));
        }
        kHeader.uiSize = __loadwordbytereverse(0, &kHeader.uiSize);
        if (!uiRead)
            return E_FAIL;
        if (uiChunkID == kHeader.uiChunkID)
        {
            uiDataSize = kHeader.uiSize;
            uiDataOffset = iOffset + sizeof(RiffChunkHeader);
            uiFlags |= 1;
            return S_OK;
        }
        iOffset += kHeader.uiSize + sizeof(RiffChunkHeader);
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82467778 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HRESULT RiffChunk::ReadData(SInt32 aiOffset, void* apData, UInt32 auiSize)
{
    UInt32 uiOffset = uiDataOffset + aiOffset;
    if (uiOffset < 0x80 && uiOffset + auiSize < 0x80)
    {
        memcpy(apData, pOwner->pHeader + uiDataOffset + aiOffset, auiSize);
        return S_OK;
    }
    pFile->Seek(uiOffset, NiFile::ms_iSeekSet);
    pFile->NiBinaryStream::Read(apData, auiSize);
    return S_OK;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x824678E8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HRESULT SoundStreamState::Open(const char* apPath)
{
    Close();
    pHeader = new UInt8[0x80];
    pFile = FileFinder::GetBSFile(apPath, NiFile::READ_ONLY, 0, 0x10);
    if (!pFile || !pFile->m_bGood)
    {
        if (pFile)
            delete pFile;
        pFile = 0;
        return E_FAIL;
    }
    pFile->SetEndianSwap(false);
    kRiffChunk.Initialize('RIFF', 0, pFile, this);
    kFormatChunk.Initialize('fmt ', &kRiffChunk, pFile, this);
    kDataChunk.Initialize('data', &kRiffChunk, pFile, this);
    kWaveChunk.Initialize('WAVE', &kRiffChunk, pFile, this);
    kSeekChunk.Initialize('seek', &kRiffChunk, pFile, this);
    pFile->NiBinaryStream::Read(pHeader, 0x80);
    HRESULT hr = kRiffChunk.Open();
    if (hr < 0)
        return hr;
    hr = kFormatChunk.Open();
    if (hr < 0)
        return hr;
    hr = kDataChunk.Open();
    if (hr < 0)
        return hr;
    return S_OK;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82467A90 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HRESULT SoundStreamState::GetFormat(XMAWAVEFORMAT* apFormat)
{
    UInt32 uiSize = kFormatChunk.uiDataSize;
    HRESULT hr = kFormatChunk.ReadData(0, apFormat, uiSize);
    if (hr < 0)
        return hr;
    apFormat->FormatTag = __loadshortbytereverse(0, &apFormat->FormatTag);
    apFormat->BitsPerSample = __loadshortbytereverse(0, &apFormat->BitsPerSample);
    apFormat->EncodeOptions = __loadshortbytereverse(0, &apFormat->EncodeOptions);
    apFormat->LargestSkip = __loadshortbytereverse(0, &apFormat->LargestSkip);
    apFormat->NumStreams = __loadshortbytereverse(0, &apFormat->NumStreams);
    for (SInt32 i = 0; i < apFormat->NumStreams; i++)
    {
        XMASTREAMFORMAT* pStream = &apFormat->XmaStreams[i];
        pStream->PsuedoBytesPerSec = __loadwordbytereverse(0, &pStream->PsuedoBytesPerSec);
        pStream->SampleRate = __loadwordbytereverse(0, &pStream->SampleRate);
        pStream->LoopStart = __loadwordbytereverse(0, &pStream->LoopStart);
        pStream->LoopEnd = __loadwordbytereverse(0, &pStream->LoopEnd);
        pStream->ChannelMask = __loadshortbytereverse(0, &pStream->ChannelMask);
    }
    if (uiSize < sizeof(XMAWAVEFORMAT))
        memset((UInt8*)apFormat + uiSize, 0, sizeof(XMAWAVEFORMAT) - uiSize);
    return S_OK;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82467BB0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HRESULT SoundStreamState::ReadSample(UInt32 auiPosition, void* apBuffer, UInt32 auiBufferSize, UInt32* apRead)
{
    if (auiPosition + auiBufferSize > kDataChunk.uiDataSize)
        auiBufferSize = kDataChunk.uiDataSize - auiPosition;
    HRESULT hr = S_OK;
    if (auiBufferSize)
        hr = kDataChunk.ReadData(auiPosition, apBuffer, auiBufferSize);
    if (apRead)
        *apRead = auiBufferSize;
    return hr;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82467C20 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void SoundStreamState::Close()
{
    if (pHeader)
    {
        delete[] pHeader;
        pHeader = 0;
    }
    if (pFile)
    {
        delete pFile;
        pFile = 0;
    }
}
#endif

#ifdef XENON
UInt32 TESGameSound::uiSoundCacheSize;
UInt32 TESGameSound::uiSoundCacheCount;
SettingT<INISettingCollection> TESGameSound::iXAudioMaxCacheSize("iXAudioMaxCacheSize:Audio", 0x400000);
SettingT<INISettingCollection> TESGameSound::iXAudioBufferCount("iXAudioBufferCount:Audio", 2);
BSSimpleList<TESGameSound::SoundCacheEntry*> TESGameSound::kSoundCache;
CRITICAL_SECTION TESGameSound::kSoundCacheLock;
bool TESGameSound::bSoundCacheEnabled;
bool TESGameSound::bAlwaysReuseVariants;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82472728 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESGameSound::SetSoundCacheEnabled(bool abEnable)
{
    if (bSoundCacheEnabled && !abEnable)
    {
        EnterCriticalSection(&kSoundCacheLock);
        while (!kSoundCache.IsEmpty())
        {
            SoundCacheEntry* pEntry = kSoundCache.GetItem();
            kSoundCache.RemoveHead();
            delete pEntry->pData;
            delete pEntry;
        }
        uiSoundCacheCount = 0;
        uiSoundCacheSize = 0;
        LeaveCriticalSection(&kSoundCacheLock);
    }
    bSoundCacheEnabled = abEnable;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x824729C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESGameSound::TrimSoundCache()
{
    BSSimpleList<SoundCacheEntry*>* pPrev = 0;
    BSSimpleList<SoundCacheEntry*>* pNode = &kSoundCache;
    bool bDone = false;
    EnterCriticalSection(&kSoundCacheLock);
    while (uiSoundCacheSize >= iXAudioMaxCacheSize.UInt())
    {
        do
        {
            if (bDone)
                break;
            if (!pNode->GetNext())
                bDone = true;
            else
            {
                pPrev = pNode;
                pNode = pNode->GetNext();
            }
        } while (pNode);
        SoundCacheEntry* pEntry = pNode->GetItem();
        if (pPrev)
        {
            pPrev->m_pkNext = 0;
            delete pNode;
        }
        else
            kSoundCache.RemoveHead();
        uiSoundCacheCount--;
        uiSoundCacheSize -= pEntry->uiSize;
        delete pEntry->pData;
        delete pEntry;
        pPrev = 0;
        pNode = &kSoundCache;
        bDone = false;
    }
    LeaveCriticalSection(&kSoundCacheLock);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82472CE8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESGameSound::PreloadSound(char* apPath)
{
    SoundStreamState kStream;
    UInt32 uiKey2 = 0;
    if (apPath[strlen(apPath) - 1] == '\\')
    {
        uiKey2 = GetSoundCacheKey(apPath);
        appMain->GetAudioManager()->PickRandomFilename(apPath);
    }
    UInt32 uiKey = GetSoundCacheKey(apPath);
    if (!uiKey || FindCachedSound(uiKey, uiKey2, true))
        return;
    XMAWAVEFORMAT kFormat;
    if (kStream.Open(apPath) < 0 || kStream.GetFormat(&kFormat) < 0)
    {
        kStream.Close();
        return;
    }
    AddSoundToCache(uiKey, &kFormat, kStream.kDataChunk.uiDataSize, &kStream, uiKey2);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82472AF8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
TESGameSound::SoundCacheEntry* TESGameSound::AddSoundToCache(UInt32 auiKey, XMAWAVEFORMAT* apFormat, UInt32 auiSize, SoundStreamState* apStream, UInt32 auiKey2)
{
    if (!bSoundCacheEnabled || !apFormat || !auiSize || !apStream)
        return 0;
    EnterCriticalSection(&kSoundCacheLock);
    for (UInt32 i = 0; uiSoundCacheSize >= iXAudioMaxCacheSize.UInt() && i < 4; i++)
    {
        BSSimpleList<SoundCacheEntry*>* pPrev = 0;
        BSSimpleList<SoundCacheEntry*>* pNode = &kSoundCache;
        bool bDone = false;
        do
        {
            if (bDone)
                break;
            if (!pNode->GetNext())
                bDone = true;
            else
            {
                pPrev = pNode;
                pNode = pNode->GetNext();
            }
        } while (pNode);
        pPrev->m_pkNext = 0;
        uiSoundCacheCount--;
        SoundCacheEntry* pOld = pNode->GetItem();
        uiSoundCacheSize -= pOld->uiSize;
        delete pNode;
        if (pOld->pData)
            delete pOld->pData;
        delete pOld;
    }
    SoundCacheEntry* pEntry = new SoundCacheEntry;
    pEntry->kFormat = *apFormat;
    pEntry->uiKey = auiKey;
    pEntry->uiKey2 = auiKey2;
    pEntry->uiSize = auiSize;
    pEntry->pData = new char[auiSize];
    UInt32 uiRead = apStream->kDataChunk.uiDataSize < pEntry->uiSize ? apStream->kDataChunk.uiDataSize : pEntry->uiSize;
    if (uiRead)
        apStream->kDataChunk.ReadData(0, pEntry->pData, uiRead);
    kSoundCache.AddHead(pEntry);
    uiSoundCacheCount++;
    uiSoundCacheSize += pEntry->uiSize;
    LeaveCriticalSection(&kSoundCacheLock);
    return pEntry;
}

// FUNCTION PC1.2.1 - XB1.2.1 0x824725E0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 TESGameSound::GetSoundCacheKey(const char* apPath)
{
    UInt32 uiKey = 0;
    const char* pName;
    if (!apPath || !bSoundCacheEnabled)
        return 0;
    pName = strstr(apPath, "\\fx\\");
    if (!pName)
        pName = strstr(apPath, "\\FX\\");
    if (!pName)
        pName = strstr(apPath, "\\Music\\");
    if (!pName)
        return 0;
    const char* pEnd = strrchr(pName, '.');
    if (!pEnd || pEnd <= pName)
        pEnd = pName + strlen(pName) - 2;
    for (; pEnd > pName + 3; pEnd--)
        uiKey += pEnd[1] * pEnd[0];
    return uiKey;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82472820 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
TESGameSound::SoundCacheEntry* TESGameSound::FindCachedSound(UInt32 auiKey, UInt32 auiKey2, bool abMatchKey2)
{
    if (!bSoundCacheEnabled || !auiKey)
        return 0;
    EnterCriticalSection(&kSoundCacheLock);
    BSSimpleList<SoundCacheEntry*>* pNode = &kSoundCache;
    BSSimpleList<SoundCacheEntry*>* pPrev = 0;
    SoundCacheEntry* pMatch = 0;
    BSSimpleList<SoundCacheEntry*>* pMatchPrev = 0;
    BSSimpleList<SoundCacheEntry*>* pMatchNode = 0;
    bool bDone = false;
    while (pNode && !pNode->IsEmpty() && !bDone)
    {
        SoundCacheEntry* pEntry = pNode->GetItem();
        if (pEntry->uiKey == auiKey)
        {
            if (pPrev)
            {
                pPrev->m_pkNext = pNode->m_pkNext;
                kSoundCache.AddHead(pNode->GetItem());
                delete pNode;
            }
            LeaveCriticalSection(&kSoundCacheLock);
            return pEntry;
        }
        if (abMatchKey2 && auiKey2 && pEntry->uiKey2 == auiKey2)
        {
            pMatchPrev = pPrev;
            pMatchNode = pNode;
            pMatch = pEntry;
        }
        if (!pNode->GetNext())
            bDone = true;
        else
        {
            pPrev = pNode;
            pNode = pNode->GetNext();
        }
    }
    if (abMatchKey2 && pMatch)
    {
        if (pMatchPrev && pMatchNode)
        {
            pMatchPrev->m_pkNext = pMatchNode->m_pkNext;
            kSoundCache.AddHead(pMatchNode->GetItem());
            delete pMatchNode;
        }
        LeaveCriticalSection(&kSoundCacheLock);
        return pMatch;
    }
    LeaveCriticalSection(&kSoundCacheLock);
    return 0;
}
#endif

#ifndef XENON // DirectSound; the Xbox plays through XAudio
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B6AC0 XB1.2.1 - PC1.2 0x006B64A0 PC1.1 0x0069D9E0 PC1.0 0x0069D960 XB1.0 -.
HRESULT TESGameSound::Stop()
{
    if (pDSBuffer)
    {
        HRESULT result = pDSBuffer->Stop();
        pDSBuffer->SetCurrentPosition(0);
        return result;
    }
    return 0x80004005;
}
#endif

#ifndef XENON // DirectSound; the Xbox plays through XAudio
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B6AA0 XB1.2.1 - PC1.2 0x006B6480 PC1.1 0x0069D9C0 PC1.0 0x0069D940 XB1.0 -.
HRESULT TESGameSound::Pause()
{
    if (pDSBuffer)
        return pDSBuffer->Stop();
    return 0x80004005;
}
#endif

#ifdef XENON // XAudio source voice
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82471D50 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HRESULT TESGameSound::Play(bool abLoopPlayback)
{
    if (pVoice && !(uiSoundType & 0x200))
    {
        HRESULT hResult = pVoice->Start(0);
        if (SUCCEEDED(hResult))
            bPlaying = true;
        return 0;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82471DB0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HRESULT TESGameSound::Pause()
{
    if (!pVoice)
        return 0;
    if (SUCCEEDED(pVoice->Stop(0)))
    {
        bPlaying = false;
        return 0;
    }
    return 0x80004005;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82471E30 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HRESULT TESGameSound::Stop()
{
    if (pVoice)
    {
        pVoice->Stop(0);
        HRESULT hResult = pVoice->FlushPackets();
        if (SUCCEEDED(hResult))
            bPlaying = false;
        return 0;
    }
    return 0;
}
#endif

#ifdef XENON // XAudio takes the frequency ratio
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HRESULT TESGameSound::SetFrequency(float aiNewFrequency)
{
    if (pVoice)
        return pVoice->SetFrequencyScale(aiNewFrequency);
    return 0x80004005;
}
#else
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B6B20 XB1.2.1 - PC1.2 0x006B6500 PC1.1 0x0069DB30 PC1.0 0x0069DAB0 XB1.0 -.
HRESULT TESGameSound::SetFrequency(float aiNewFrequency)
{
    UInt32 iCorrectedFrequency = (UInt32)(iSamplesPerSecond * aiNewFrequency);
    if (iCorrectedFrequency >= 100 && iCorrectedFrequency <= 200000 && pDSBuffer)
        return pDSBuffer->SetFrequency(iCorrectedFrequency);
    return 0x80004005;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B7050 XB1.2.1 0x82472DE0 PC1.2 0x006B6A30 PC1.1 0x0069DD40 PC1.0 0x0069DD40 XB1.0 ?.
bool TESGameSound::CanPlayNow()
{
    Sky* psky = tes->GetSky();
    if (psky)
    {
        UInt32 flags = uiWeatherFlags;
        if (flags)
        {
            TESWeather* weather = psky->GetCurrentWeather();
            if (psky->GetCurrentWeather() && !(weather->GetWeatherDataRaw(TESWeather::WD_FLAGS) & (UInt8)flags))
                return false;
        }
        float ftimeOfDay = psky->GetCurrentGameHour();
        float range = fEndTime - fBeginTime;
        range = fabs(range);
        if (range >= 0.09375f)
        {
            if ((this->fBeginTime < this->fEndTime && (this->fBeginTime > ftimeOfDay || this->fEndTime < ftimeOfDay))
                || (this->fBeginTime > this->fEndTime && this->fBeginTime > ftimeOfDay && this->fEndTime < ftimeOfDay))
                return false;
        }
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B7120 XB1.2.1 ? PC1.2 0x006B6B00 PC1.1 0x0069DDE0 PC1.0 0x0069DDE0 XB1.0 ?.
bool TESGameSound::IsLoopingSound()
{
    return (uiSoundType >> 4) & 1;
}

#ifdef XENON // X3DAudio emitter position, in metres
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HRESULT TESGameSound::SetPosition(float afX, float afY, float afZ)
{
    kEmitter.Position.x = afX * 0.014287756f;
    kEmitter.Position.y = afY * 0.014287756f;
    kEmitter.Position.z = afZ * 0.014287756f;
    return 0;
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B6BE0 XB1.2.1 - PC1.2 0x006B65C0 PC1.1 0x0069DBD0 PC1.0 0x0069DB50 XB1.0 -.
HRESULT TESGameSound::SetPosition(float afX, float afY, float afZ)
{
    if (uiSoundType & 1)
        return 1;
#if OBLIVION_VERSION < OBLIVION_1_1_425
    // 1.0 only: flag 0x80 just records the position.
    if ((uiSoundType & 0x80) && (uiSoundType & 2))
    {
        vCurrentPosition.x = afX;
        vCurrentPosition.y = afY;
        vCurrentPosition.z = afZ;
        return 0;
    }
#endif
    if (uiSoundType & 2)
    {
        vCurrentPosition.x = afX;
        this->vCurrentPosition.y = afY;
        vCurrentPosition.z = afZ;
        if (pDS3DBuffer)
            return pDS3DBuffer->SetPosition(afX / 69.99f, afZ / 69.99f, afY / 69.99f, 1);
    }
    return 0x80004005;
}
#endif

// GLOBAL PC1.2.1 0x00B23C58 XB1.2.1 ? PC1.2 0x00B23C58 PC1.1 0x00A45DF8 PC1.0 0x00A35230 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fHeadroomdB;

// GLOBAL PC1.2.1 0x00B3C20C XB1.2.1 ? PC1.2 0x00B3C20C PC1.1 0x00B0031C PC1.0 0x00AE676C XB1.0 ?. Name src: OR PDB
UInt32 TESGameSound::iImpactSoundCount;

// Sound-type bit counted in iImpactSoundCount: 1.0 counts 0x2000 sounds, 1.1 moved impacts to 0x4000.
#if OBLIVION_VERSION < OBLIVION_1_1_425
#define TESGAMESOUND_IMPACT_FLAG 0x2000
#else
#define TESGAMESOUND_IMPACT_FLAG 0x4000
#endif
#ifdef XENON
// Xbox emitter channel azimuth for the mono emitter. Name src: inferred
static float sfEmitterAzimuth;

// Args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82470970 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
TESGameSound::TESGameSound(char* apFileName, SInt32 aiID, UInt32 aiSoundType)
{
    if (aiSoundType & TESGAMESOUND_IMPACT_FLAG)
        TESGameSound::iImpactSoundCount++;
    ucPacketCount = 0;
    fEndTime = 0.0f;
    fBeginTime = 0.0f;
    bPlaying = 0;
    bFromCache = 0;
    bLoaded = 0;
    frealVolume = 1.0f;
    bRestart = 0;
    bSilenced = 0;
    bFading = 0;
    iStaticAttenuation = 0;
    iSystemAttenuation = 0;
    *(UInt32*)&kPacketAllocAttributes = 0;
    pName = 0;
    TESGameSound::iGlobalSoundCount++;
    iHeadroomAttenuation = (UInt32)(fHeadroomdB.uValue.f * 100.0f);
    kPacketAllocAttributes.dwMemoryType = XALLOC_MEMTYPE_PHYSICAL;
    kPacketAllocAttributes.dwAlignment = XALLOC_PHYSICAL_ALIGNMENT_4K;
    kPacketAllocAttributes.dwMemoryProtect = XALLOC_MEMPROTECT_READWRITE;
    iSoundID = aiID;
    kEmitter.OrientFront.x = 0.0f;
    kEmitter.OrientFront.y = 0.0f;
    uiWeatherFlags = 0;
    kEmitter.OrientFront.z = 1.0f;
    uiSoundType = aiSoundType;
    kEmitter.OrientTop.x = 0.0f;
    bFinished = 0;
    kEmitter.pCone = &kCone;
    kEmitter.OrientTop.y = 1.0f;
    kEmitter.OrientTop.z = 0.0f;
    ppPackets = 0;
    kEmitter.Position.x = 0.0f;
    pPacketStates = 0;
    kEmitter.Position.y = 0.0f;
    ucPacketCount = 0;
    kEmitter.Position.z = 0.0f;
    bUnkED = 0;
    kEmitter.Velocity.x = 0.0f;
    uiPacketSize = 0;
    kEmitter.Velocity.y = 0.0f;
    uiStreamPosition = 0;
    kEmitter.Velocity.z = 0.0f;
    pVoice = 0;
    iSamplesPerSecond = 0;
    iCurrentVolume = 0xFF;
    iDurationInMS = 0;
    iBytesPerSample = 2;
    uiUnkF4 = 0;
    uiUnkF8 = 0;
    kEmitter.pCone->InnerAngle = 0.0f;
    kEmitter.pCone->OuterAngle = 0.0f;
    kEmitter.pCone->InnerVolume = 1.0f;
    kEmitter.pCone->OuterVolume = 1.0f;
    kEmitter.pCone->InnerLPF = 1.0f;
    kEmitter.pCone->OuterLPF = 1.0f;
    kEmitter.pCone->InnerReverb = 1.0f;
    kEmitter.pCone->OuterReverb = 1.0f;
    kEmitter.ChannelCount = 1;
    kEmitter.ChannelRadius = 0.0f;
    kEmitter.pChannelAzimuths = &sfEmitterAzimuth;

    pVolumeCurve = new X3DAUDIO_DISTANCE_CURVE;
    pVolumeCurve->PointCount = 6;
    pVolumeCurve->pPoints = new X3DAUDIO_DISTANCE_CURVE_POINT[6];
    pVolumeCurve->pPoints[0].Distance = 0.0f;
    pVolumeCurve->pPoints[0].DSPSetting = 1.0f;
    pVolumeCurve->pPoints[1].Distance = 0.1f;
    pVolumeCurve->pPoints[1].DSPSetting = 0.4f;
    pVolumeCurve->pPoints[2].Distance = 0.3f;
    pVolumeCurve->pPoints[2].DSPSetting = 0.25f;
    pVolumeCurve->pPoints[3].Distance = 0.5f;
    pVolumeCurve->pPoints[3].DSPSetting = 0.125f;
    pVolumeCurve->pPoints[4].Distance = 0.75f;
    pVolumeCurve->pPoints[4].DSPSetting = 0.0625f;
    pVolumeCurve->pPoints[5].Distance = 1.0f;
    pVolumeCurve->pPoints[5].DSPSetting = 0.0f;
    kEmitter.pVolumeCurve = pVolumeCurve;
    kEmitter.pLFECurve = 0;
    kEmitter.pLPFDirectCurve = 0;
    kEmitter.pLPFReverbCurve = 0;
    kEmitter.pReverbCurve = 0;
    kEmitter.CurveDistanceScaler = 30.0f;
    kEmitter.DopplerScaler = 1.0f;

    kDSPSettings.DstChannelCount = 6;
    if ((aiSoundType & 1) && !(aiSoundType & 4))
        kDSPSettings.SrcChannelCount = 2;
    else
        kDSPSettings.SrcChannelCount = 1;
    kDSPSettings.pMatrixCoefficients = new float[kDSPSettings.SrcChannelCount * kDSPSettings.DstChannelCount];
    uiLoadRetries = 0;

    pName = new char[0x104];
    strcpy(pName, apFileName);
}

// FUNCTION PC1.2.1 - XB1.2.1 0x82470D10 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
TESGameSound::~TESGameSound()
{
    if (pName)
        delete[] pName;
    if (uiSoundType & TESGAMESOUND_IMPACT_FLAG)
        TESGameSound::iImpactSoundCount--;
    TESGameSound::iGlobalSoundCount--;
    if (pVoice)
    {
        pVoice->FlushPackets();
        pVoice->Stop(0);
        pVoice->Release();
        pVoice = 0;
    }
    FreeBuffers();
    kStreamState.Close();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82470DC0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESGameSound::FreeBuffers()
{
    if (pPacketStates)
        delete[] pPacketStates;
    if (ppPackets)
    {
        for (int i = 0; i < ucPacketCount; i++)
        {
            if (ppPackets[i])
                XMemFree(ppPackets[i], *(DWORD*)&kPacketAllocAttributes);
        }
        if (ppPackets)
            delete[] ppPackets;
    }
    if (pVolumeCurve->pPoints)
        delete[] pVolumeCurve->pPoints;
    if (pVolumeCurve)
        delete pVolumeCurve;
    if (kDSPSettings.pMatrixCoefficients)
        delete[] kDSPSettings.pMatrixCoefficients;
    if ((!bFromCache && bVoiceReady) || (uiSoundType & 0x10))
        kStreamState.Close();
}

// FUNCTION PC1.2.1 - XB1.2.1 0x82471A30 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void CALLBACK TESGameSound::OnPacketComplete(LPCXAUDIOVOICEPACKETCALLBACK apData)
{
    TESGameSound* pSound = (TESGameSound*)apData->pVoiceContext;
    UInt32 uiPacket = (UInt32)apData->pPacketContext;
    pSound->uiUnkF8--;
    if (uiPacket > TESGameSound::iXAudioBufferCount.uValue.u)
    {
        uiPacket = 0;
        for (UInt32 i = 0; i < TESGameSound::iXAudioBufferCount.uValue.u; i++)
            pSound->pPacketStates[i] = 2;
        pSound->pVoice->Discontinuity();
        pSound->pVoice->FlushPackets();
    }
    if (pSound->pPacketStates[uiPacket] & 4)
    {
        pSound->bFinished = true;
        pSound->bPlaying = false;
    }
    pSound->pPacketStates[uiPacket] = 2;
    pSound->uiFreePackets++;
}

extern bool bDiskReadActive;
extern bool g_bAudioStreamBuffersLimited;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A752C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
static SettingT<INISettingCollection> iXAudioMinStreamingSize("iXAudioMinStreamingSize:Audio", 0x20000);
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A75298 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
static SettingT<INISettingCollection> iXAudioBufferSize("iXAudioBufferSize:Audio", 0x4000);
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A752A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
static SettingT<INISettingCollection> iXAudioMusicBufferCount("iXAudioMusicBufferCount:Audio", 2);
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A752B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
static SettingT<INISettingCollection> iXAudioMusicBufferSize("iXAudioMusicBufferSize:Audio", 0x10000);

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82470EC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool TESGameSound::LoadVoice()
{
    char acFileName[260];
    if (!pName)
    {
        bFinished = true;
        bLoaded = true;
        return false;
    }
    bool bCached = false;
    UInt32 uiKey2 = 0;
    bFromCache = false;
    bVoiceReady = false;
    if (pName[0] == 'f' && pName[1] == 'x')
    {
        strcpy(acFileName, pName);
        strcpy(pName, "D:\\data\\sound\\");
        strcat(pName, acFileName);
    }
    char* pFst = strstr(pName, "\\fst\\");
    bool bCacheStopped = pXFileCache->bMounted && pXFileCache->IsStopped();
    if (pName[strlen(pName) - 1] == '\\')
    {
        uiKey2 = GetSoundCacheKey(pName);
        if (bCacheStopped || !appMain->GetAudioManager()->PickSmallestFilename(pName))
            AudioManager::PickRandomFilename(pName);
    }
    char* pExt = strstr(pName, ".wav");
    if (pExt || (pExt = strstr(pName, ".mp3")) != 0)
    {
        pExt[1] = 'x';
        pExt[2] = 'm';
        pExt[3] = 'a';
    }
    if (bCacheStopped)
    {
        char* pVariant = strstr(pName, "x.");
        if (pVariant)
            *pVariant = '1';
    }
    UInt32 uiKey = GetSoundCacheKey(pName);
    bool bMatchKey2 = bAlwaysReuseVariants || !bCacheStopped || (CombatController::GetCombatantCount() && pFst)
        || Main::GetSceneIsComplex() || CombatController::GetCombatantCount() > 2;
    if (pFst && bMatchKey2 && GetTickCount() % 7 == 0)
        bMatchKey2 = false;
    SoundCacheEntry* pEntry = FindCachedSound(uiKey, uiKey2, bMatchKey2);
    bool bPausedIO = false;
    if (!pEntry)
    {
        bCacheStopped = pXFileCache->bMounted && pXFileCache->IsStopped();
        if (!bCacheStopped && (bDiskReadActive || pIOManager->GetCount() || pExteriorCellLoader->QueuedCellCount()))
        {
            if (++uiLoadRetries > 9 && !(uiSoundType & 4) && !(uiSoundType & 0x2000))
            {
                bFinished = true;
                bLoaded = true;
            }
            return false;
        }
        bCacheStopped = pXFileCache->bMounted && pXFileCache->IsStopped();
        if (!bCacheStopped)
            pIOManager->Pause();
        bPausedIO = !bCacheStopped;
        if (kStreamState.Open(pName) < 0)
            goto fail;
        if (kStreamState.GetFormat(&kFormat) < 0)
        {
            bLoaded = true;
            bFinished = true;
            if (bPausedIO)
                pIOManager->Resume();
            return false;
        }
        dwBufferSize = kStreamState.kDataChunk.uiDataSize;
        if ((((uiSoundType & 0x10) && dwBufferSize <= 0x20000) || dwBufferSize <= 0x10000) && uiKey)
        {
            bCached = true;
            pEntry = AddSoundToCache(uiKey, &kFormat, dwBufferSize, &kStreamState, uiKey2);
        }
    }
    else
    {
        bCached = true;
        dwBufferSize = pEntry->uiSize;
        kFormat = pEntry->kFormat;
    }
    if (!(uiSoundType & 0x800))
    {
        if (bCached || dwBufferSize <= iXAudioMinStreamingSize.UInt())
        {
            ucPacketCount = 1;
            uiPacketSize = dwBufferSize;
        }
        else
        {
            bVoiceReady = true;
            ucPacketCount = (UInt8)iXAudioBufferCount.UInt();
            uiPacketSize = iXAudioBufferSize.UInt();
        }
    }
    else if (!g_bAudioStreamBuffersLimited)
    {
        bVoiceReady = false;
        ucPacketCount = 1;
        uiPacketSize = dwBufferSize;
    }
    else
    {
        bVoiceReady = true;
        ucPacketCount = (UInt8)iXAudioMusicBufferCount.UInt();
        uiPacketSize = iXAudioMusicBufferSize.UInt();
        if (!ucPacketCount || !uiPacketSize)
            goto fail;
    }
    ppPackets = new void*[ucPacketCount];
    if (!ppPackets)
        goto fail;
    memset(ppPackets, 0, ucPacketCount);
    pPacketStates = new UInt8[ucPacketCount];
    if (!pPacketStates)
    {
        bFinished = true;
        bLoaded = true;
        return false;
    }
    memset(pPacketStates, 0, ucPacketCount);
    for (SInt32 i = 0; i < ucPacketCount; i++)
    {
        ppPackets[i] = XMemAlloc(uiPacketSize, *(DWORD*)&kPacketAllocAttributes);
        if (!ppPackets[i])
            goto fail;
        pPacketStates[i] = 2;
    }
    {
        XAUDIOSOURCEVOICEINIT kInit;
        memset(&kInit.Format.NumStreams, 0, sizeof(kInit) - 4);
        kInit.Category = (uiSoundType & 0x800) != 0;
        if (!(uiSoundType & 1))
            kInit.MaxChannelMapEntryCount = 6;
        else if (!(uiSoundType & 4))
            kInit.MaxChannelMapEntryCount = (uiSoundType & 0x800) ? 4 : 6;
        else
            kInit.MaxChannelMapEntryCount = 6;
        kInit.Format.SampleType = XAUDIOSAMPLETYPE_XMA;
        kInit.Format.NumStreams = (XAUDIOXMASTREAMCOUNT)kFormat.NumStreams;
        for (UInt32 i = 0; i < kFormat.NumStreams; i++)
        {
            kInit.Format.Stream[i].SampleRate = kFormat.XmaStreams[i].SampleRate;
            kInit.Format.Stream[i].ChannelCount = kFormat.XmaStreams[i].Channels;
        }
        kInit.MaxPacketCount = 0x10;
        kInit.pfnPacketCompletionCallback = OnPacketComplete;
        kInit.pContext = this;
        if (XAudioCreateSourceVoice(&kInit, &pVoice) < 0)
            goto fail;
    }
    bPlaying = false;
    {
        XAUDIOCHANNELMAPENTRY aEntries[6];
        XAUDIOCHANNELMAP kMap;
        XAUDIOVOICEOUTPUTENTRY kOutputEntry;
        XAUDIOVOICEOUTPUT kOutput;
        aEntries[0].InputChannel = 0;
        aEntries[0].OutputChannel = XAUDIOSPEAKER_FRONTLEFT;
        if (!(uiSoundType & 1))
        {
            // Flat sound: front left only, plus the subwoofer for 0x40 sounds.
            aEntries[1].InputChannel = 0;
            aEntries[1].OutputChannel = XAUDIOSPEAKER_FRONTRIGHT;
            aEntries[1].Volume = 0.0f;
            aEntries[2].InputChannel = 0;
            aEntries[2].OutputChannel = XAUDIOSPEAKER_FRONTCENTER;
            aEntries[2].Volume = 0.0f;
            aEntries[3].InputChannel = 0;
            aEntries[3].OutputChannel = XAUDIOSPEAKER_LOWFREQUENCY;
            aEntries[3].Volume = (uiSoundType & 0x40) ? 1.0f : 0.0f;
            aEntries[4].InputChannel = 0;
            aEntries[4].OutputChannel = XAUDIOSPEAKER_BACKLEFT;
            aEntries[4].Volume = 0.0f;
            aEntries[5].InputChannel = 0;
            aEntries[5].OutputChannel = XAUDIOSPEAKER_BACKRIGHT;
            aEntries[5].Volume = 0.0f;
            kMap.EntryCount = 6;
        }
        else if (uiSoundType & 4)
        {
            // Dialogue: the centre speaker.
            aEntries[1].InputChannel = 0;
            aEntries[1].OutputChannel = XAUDIOSPEAKER_FRONTRIGHT;
            aEntries[1].Volume = 0.0f;
            aEntries[2].InputChannel = 0;
            aEntries[2].OutputChannel = XAUDIOSPEAKER_FRONTCENTER;
            aEntries[2].Volume = 1.0f;
            aEntries[3].InputChannel = 0;
            aEntries[3].OutputChannel = XAUDIOSPEAKER_LOWFREQUENCY;
            aEntries[3].Volume = 0.0f;
            aEntries[4].InputChannel = 0;
            aEntries[4].OutputChannel = XAUDIOSPEAKER_BACKLEFT;
            aEntries[4].Volume = 0.0f;
            aEntries[5].InputChannel = 0;
            aEntries[5].OutputChannel = XAUDIOSPEAKER_BACKRIGHT;
            aEntries[5].Volume = 0.0f;
            kMap.EntryCount = 6;
        }
        else if (uiSoundType & 0x800)
        {
            // Music: stereo to the front, half volume to the back.
            aEntries[1].InputChannel = 1;
            aEntries[1].OutputChannel = XAUDIOSPEAKER_FRONTRIGHT;
            aEntries[1].Volume = 1.0f;
            aEntries[2].InputChannel = 0;
            aEntries[2].OutputChannel = XAUDIOSPEAKER_BACKLEFT;
            aEntries[2].Volume = 0.5f;
            aEntries[3].InputChannel = 1;
            aEntries[3].OutputChannel = XAUDIOSPEAKER_BACKRIGHT;
            aEntries[3].Volume = 0.5f;
            kMap.EntryCount = 4;
        }
        else
        {
            // Stereo: each side front and back, plus the subwoofer for 0x40 sounds.
            aEntries[1].InputChannel = 0;
            aEntries[1].OutputChannel = XAUDIOSPEAKER_BACKLEFT;
            aEntries[1].Volume = 1.0f;
            aEntries[2].InputChannel = 1;
            aEntries[2].OutputChannel = XAUDIOSPEAKER_FRONTRIGHT;
            aEntries[2].Volume = 1.0f;
            aEntries[3].InputChannel = 1;
            aEntries[3].OutputChannel = XAUDIOSPEAKER_BACKRIGHT;
            aEntries[3].Volume = 1.0f;
            aEntries[4].InputChannel = 0;
            aEntries[4].OutputChannel = XAUDIOSPEAKER_LOWFREQUENCY;
            aEntries[5].InputChannel = 1;
            aEntries[5].OutputChannel = XAUDIOSPEAKER_LOWFREQUENCY;
            aEntries[5].Volume = 0.0f;
            if (kFormat.XmaStreams[0].Channels == 1)
            {
                aEntries[2].InputChannel = 0;
                aEntries[3].InputChannel = 0;
                aEntries[5].InputChannel = 0;
            }
            else if (uiSoundType & 0x40)
                aEntries[5].Volume = 1.0f;
            aEntries[4].Volume = aEntries[5].Volume;
            kMap.EntryCount = 6;
        }
        aEntries[0].Volume = aEntries[1].Volume;
        kMap.paEntries = aEntries;
        kOutputEntry.pDestVoice = 0;
        kOutputEntry.pChannelMap = &kMap;
        kOutput.EntryCount = 1;
        kOutput.paEntries = &kOutputEntry;
        pVoice->SetVoiceOutput(&kOutput);
    }
    SetVolumeF(frealVolume);
    uiFreePackets = ucPacketCount;
    uiSoundType |= 0x400;
    if (bCached && pEntry)
    {
        if (pEntry->uiSize != dwBufferSize || pEntry->uiSize != uiPacketSize || pEntry->uiSize > 0x800000)
            goto fail;
        memcpy(ppPackets[0], pEntry->pData, pEntry->uiSize);
        bFromCache = true;
    }
    else
    {
        if (bVoiceReady || ucPacketCount != 1)
            goto done;
        kStreamState.ReadSample(0, ppPackets[0], uiPacketSize, &dwBufferSize);
    }
    SubmitPacket(0);
    pPacketStates[0] = 4;
    uiFreePackets = 0;
done:
    if (!bVoiceReady || bFromCache)
        kStreamState.Close();
    bLoaded = true;
    if (bPausedIO)
        pIOManager->Resume();
    return true;
fail:
    bFinished = true;
    bLoaded = true;
    if (bPausedIO)
        pIOManager->Resume();
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82471AD8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool TESGameSound::RefillPackets()
{
    UInt32 uiRead = 0;
    bool bLoop = (uiSoundType >> 4) & 1;
    if (bFromCache || !bVoiceReady || !pVoice)
        return false;
    bool bCacheStopped = pXFileCache->bMounted && pXFileCache->IsStopped();
    if (!bCacheStopped && (bDiskReadActive || pIOManager->GetCount()))
        return false;
    UInt32 uiDataSize = kStreamState.kDataChunk.uiDataSize;
    if (!bPlaying)
        return true;
    for (SInt32 i = 0; i < ucPacketCount; i++)
    {
        UInt32 uiSize = uiPacketSize;
        bool bWrap = false;
        if (pPacketStates[i] != 2)
            continue;
        if (uiStreamPosition >= uiDataSize)
        {
            if (!bLoop)
            {
                pPacketStates[i] |= 4;
                continue;
            }
            if (uiDataSize == uiStreamPosition)
                uiStreamPosition = 0;
        }
        if (uiDataSize < uiStreamPosition + uiSize)
        {
            if (!bLoop)
            {
                pPacketStates[i] |= 4;
                memset(ppPackets[i], 0, uiPacketSize);
                uiSize = uiDataSize - uiStreamPosition;
            }
            else
                bWrap = true;
        }
        if (ppPackets[i])
        {
            if (!bLoop || !bWrap)
            {
                kStreamState.ReadSample(uiStreamPosition, ppPackets[i], uiSize, &dwBufferSize);
                uiStreamPosition += uiSize;
            }
            else
            {
                UInt32 uiFirst = uiDataSize - uiStreamPosition;
                kStreamState.ReadSample(uiStreamPosition, ppPackets[i], uiFirst, &uiRead);
                uiStreamPosition = 0;
                kStreamState.ReadSample(0, (char*)ppPackets[i] + uiFirst, uiSize - uiFirst, &uiRead);
                uiStreamPosition += uiRead;
            }
        }
        pPacketStates[i] &= ~2;
        SubmitPacket(i);
        uiFreePackets--;
        if (uiStreamPosition >= uiDataSize && !bLoop)
            pPacketStates[i] |= 4;
    }
    return true;
}

// FUNCTION PC1.2.1 - XB1.2.1 0x82471920 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESGameSound::SubmitPacket(UInt32 auiPacket)
{
    XAUDIOPACKET kPacket = {0};
    kPacket.LoopCount = kFormat.LoopCount;
    kPacket.pBuffer = ppPackets[auiPacket];
    kPacket.BufferSize = dwBufferSize;
    if (kFormat.LoopCount == 0xFF)
        kPacket.LoopCount = XAUDIOLOOPCOUNT_INFINITE;
    for (UInt32 i = 0; i < kFormat.NumStreams; i++)
    {
        kPacket.XMALoop[i].LoopStart = kFormat.XmaStreams[i].LoopStart;
        kPacket.XMALoop[i].LoopEnd = kFormat.XmaStreams[i].LoopEnd;
        kPacket.XMALoop[i].LoopSubframeEnd = kFormat.XmaStreams[i].SubframeData >> 4;
        kPacket.XMALoop[i].LoopSubframeSkip = kFormat.XmaStreams[i].SubframeData & 0xF;
    }
    kPacket.pContext = (void*)auiPacket;
    HRESULT hr = pVoice->SubmitPacket(&kPacket, 1);
    pPacketStates[auiPacket] |= 0x10;
    if (SUCCEEDED(hr))
    {
        uiUnkF8++;
        uiUnkF4++;
    }
}
#endif
#ifndef XENON // DirectSound; the Xbox plays through XAudio
// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006B6DC0 XB1.2.1 - PC1.2 0x006B67A0 PC1.1 0x0069D500 PC1.0 0x0069D480 XB1.0 -.
TESGameSound::TESGameSound(char* apFileName, SInt32 aiID, UInt32 aiSoundType)
{
#ifndef XENON
    pDSBuffer = 0;
    pDS3DBuffer = 0;
#endif
    pName = 0;
    iSamplesPerSecond = 0;
    iSoundID = aiID;
    iDurationInMS = 0;
    iStaticAttenuation = 0;
    iSystemAttenuation = 0;
    fBeginTime = 0.0f;
    fEndTime = 0.0f;
    bSilenced = 0;
    bFading = 0;
    uiWeatherFlags = 0;
    uiSoundType = aiSoundType;
    iCurrentVolume = 0xFF;
    iBytesPerSample = 2;
    iMaxDist = 1000000000;
    iHeadroomAttenuation = (UInt16)(SInt32)(fHeadroomdB.uValue.f * 100.0f);
    if (aiSoundType & TESGAMESOUND_IMPACT_FLAG)
        TESGameSound::iImpactSoundCount++;
    TESGameSound::iGlobalSoundCount++;
    frealVolume = 1.0f;
}
#ifdef VIBLIVION
namespace VoiceDecoder { void Cancel(IDirectSoundBuffer* apBuffer); }
#endif

// FUNCTION PC1.2.1 0x006B6700 XB1.2.1 - PC1.2 0x006B60E0 PC1.1 0x0069D580 PC1.0 0x0069D500 XB1.0 -.
TESGameSound::~TESGameSound()
{
    if (uiSoundType & TESGAMESOUND_IMPACT_FLAG)
        TESGameSound::iImpactSoundCount--;
    TESGameSound::iGlobalSoundCount--;
    if (pName)
        delete this->pName;
    if (pDSBuffer)
    {
#ifdef VIBLIVION
        VoiceDecoder::Cancel((IDirectSoundBuffer*)pDSBuffer);   // the loop below drops the decode worker's reference too
#endif
        while (pDSBuffer->Release())
            ;
        pDSBuffer = 0;
    }
    if (pDS3DBuffer)
    {
        while (pDS3DBuffer->Release())
            ;
        pDS3DBuffer = 0;
    }
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B6770 XB1.2.1 ? PC1.2 0x006B6150 PC1.1 0x0069D5E0 PC1.0 0x0069D560 XB1.0 ?.
void TESGameSound::SetName(char* apName)
{
    if (pName)
        delete this->pName;
    size_t isize = strlen(apName) + 1;
    pName = (char*)operator new(isize);
    strcpy(pName, apName);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x006B67D0 XB1.2.1 ? PC1.2 0x006B61B0 PC1.1 0x0069D630 PC1.0 0x0069D5B0 XB1.0 ?.
char* TESGameSound::GetFileName()
{
    return pName;
}

#ifndef XENON // DirectSound; the Xbox plays through XAudio
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B6F20 XB1.2.1 - PC1.2 0x006B6900 PC1.1 0x0069DA30 PC1.0 0x0069D9B0 XB1.0 -.
HRESULT TESGameSound::SetVolumeF(float afNewVolume)
{
    if (pDSBuffer)
    {
        frealVolume = afNewVolume;
        AudioManager* pAudMan = appMain->GetAudioManager();
        if (afNewVolume > 1.0f)
            afNewVolume = 1.0f;
        else if (afNewVolume < 0.0f)
            afNewVolume = 0.0f;
        if (pAudMan)
        {
            afNewVolume *= pAudMan->GetMasterVolume();
            if (uiSoundType & 8)
                afNewVolume *= pAudMan->GetFootVolume();
            else if (uiSoundType & 4)
                afNewVolume *= pAudMan->GetVoiceVolume();
            else
                afNewVolume *= pAudMan->GetEffectsVolume();
        }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        double dVolume = afNewVolume;
        if (dVolume < 0.00001)
            dVolume = 0.00001;
        afNewVolume = (float)log10(dVolume);
#else
        afNewVolume = (float)max(0.00001, (double)afNewVolume);
        afNewVolume = (float)log10(afNewVolume);
#endif
        SInt32 idBVolume = (SInt32)(afNewVolume * 2000.0);
        if (!bSilenced)
            return pDSBuffer->SetVolume(min(max(idBVolume - iHeadroomAttenuation - iSystemAttenuation - iStaticAttenuation, -10000), 0));
        return pDSBuffer->SetVolume(-10000);
    }
    return 0x80004005;
}

#if OBLIVION_VERSION < OBLIVION_1_1_425
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 0x0069DCF0 XB1.0 ?.
void TESGameSound::UpdateSoftware3DDistance(NiPoint3 akListener, TESGameSoundHandle* apUnused)
{
    if (pDSBuffer)
    {
        float dx = vCurrentPosition.x - akListener.x;
        float dy = vCurrentPosition.y - akListener.y;
        float dz = vCurrentPosition.z - akListener.z;
        iDistance = (SInt32)sqrtf(dz * dz + dy * dy + dx * dx);
        SetVolumeF(frealVolume);
    }
}
#endif
#endif

#ifdef XENON
// Byte-volume setter used by the audio thread's SET_VOLUME message (0..255 scaled by the mixer volumes).
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x824721D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HRESULT TESGameSound::SetVolume(UInt8 aucVolume)
{
    AudioManager* pAudioManager = appMain->GetAudioManager();
    frealVolume = aucVolume * 0.003921569f;
    if (pAudioManager)
    {
        aucVolume = (UInt8)(pAudioManager->GetMasterVolume() * aucVolume);
        if (uiSoundType & 8)
            aucVolume = (UInt8)(pAudioManager->GetFootVolume() * aucVolume);
        else if (uiSoundType & 4)
            aucVolume = (UInt8)(pAudioManager->GetVoiceVolume() * aucVolume);
        else if (!(uiSoundType & 0x800))
            aucVolume = (UInt8)(pAudioManager->GetEffectsVolume() * aucVolume);
    }
    if (pVoice)
        pVoice->SetVolume(aucVolume * 0.003921569f);
    return 0;
}
#endif

#ifdef XENON
// Recomputes the voice's 5.1 output volumes and doppler pitch from the listener.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82472440 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESGameSound::Update3D(X3DAUDIO_LISTENER akListener)
{
    if (pVoice && (uiSoundType & 2))
    {
        if (!(uiSoundType & 0x2000) && fabs(kEmitter.Position.x - akListener.Position.x) < 1.0f && fabs(kEmitter.Position.y - akListener.Position.y) < 1.0f)
        {
            kEmitter.Position.x = akListener.Position.x;
            kEmitter.Position.y = akListener.Position.y;
        }
        X3DAudioCalculate(appMain->GetAudioManager()->kX3DInstance, &akListener, &kEmitter, 0x3D, &kDSPSettings);
        XAUDIOCHANNELVOLUMEENTRY aEntries[6];
        XAUDIOCHANNELVOLUME kChannelVolume;
        XAUDIOVOICEOUTPUTVOLUMEENTRY kOutputEntry;
        XAUDIOVOICEOUTPUTVOLUME kOutputVolume;
        kOutputEntry.pVolume = &kChannelVolume;
        kOutputVolume.paEntries = &kOutputEntry;
        kOutputVolume.EntryCount = 1;
        kChannelVolume.EntryCount = 6;
        kOutputEntry.OutputVoiceIndex = 0;
        kChannelVolume.paEntries = aEntries;
        for (SInt32 i = 0; i < kChannelVolume.EntryCount; i++)
        {
            aEntries[i].EntryIndex = (XAUDIOCHANNEL)i;
            aEntries[i].Volume = kDSPSettings.pMatrixCoefficients[i];
        }
        pVoice->SetVoiceOutputVolume(&kOutputVolume);
        pVoice->SetPitch(kDSPSettings.DopplerFactor - 1.0f);
    }
}
#endif

#ifdef XENON // XAudio takes a linear gain
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82472320 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HRESULT TESGameSound::SetVolumeF(float afNewVolume)
{
    frealVolume = afNewVolume;
    AudioManager* pAudMan = appMain->GetAudioManager();
    if (pAudMan)
    {
        afNewVolume *= pAudMan->GetMasterVolume();
        if (uiSoundType & 8)
            afNewVolume *= pAudMan->GetFootVolume();
        else if (uiSoundType & 4)
            afNewVolume *= pAudMan->GetVoiceVolume();
        else if (!(uiSoundType & 0x800))
            afNewVolume *= pAudMan->GetEffectsVolume();
    }
    afNewVolume = (float)max(0.00001, (double)afNewVolume);
    SInt32 idBVolume = (SInt32)(log10((double)afNewVolume) * 2000.0);
    afNewVolume = (float)pow(10.0, (idBVolume - iHeadroomAttenuation - iSystemAttenuation - iStaticAttenuation) * 0.0005);
    if (pVoice)
        pVoice->SetVolume(afNewVolume);
    return 0;
}
#endif

#ifndef XENON // DirectSound QueryInterface
// Name src: inferred.
// FUNCTION PC1.2.1 0x006B67F0 XB1.2.1 - PC1.2 0x006B61D0 PC1.1 0x0069D650 PC1.0 0x0069D5D0 XB1.0 -.
long TESGameSound::QueryBufferInterfaces(IDirectSoundBuffer* apSource)
{
    if (apSource)
    {
    long lResult = apSource->QueryInterface(IID_IDirectSoundBuffer8, (void**)&pDSBuffer);
#if OBLIVION_VERSION < OBLIVION_1_1_425
    if (pDSBuffer && (uiSoundType & 2) && !(uiSoundType & 0x80)) // 1.0 also skips 0x80-type sounds
#else
    if (pDSBuffer && (uiSoundType & 2))
#endif
        lResult = pDSBuffer->QueryInterface(IID_IDirectSound3DBuffer, (void**)&pDS3DBuffer);
    if (lResult < 0)
    {
        switch (lResult)
        {
        case DSERR_NOAGGREGATION: printf("DSERR_NOAGGREGATION"); break;
        case DSERR_UNSUPPORTED: printf("DSERR_UNSUPPORTED"); break;
        case DSERR_OUTOFMEMORY: printf("DSERR_OUTOFMEMORY"); break;
        case DSERR_INVALIDPARAM: printf("DSERR_INVALIDPARAM"); break;
        case DSERR_ALLOCATED: printf("DSERR_ALLOCATED"); break;
        case DSERR_CONTROLUNAVAIL: printf("DSERR_CONTROLUNAVAIL"); break;
        case DSERR_BADFORMAT: printf("DSERR_BADFORMAT"); break;
        case DSERR_BUFFERTOOSMALL: printf("DSERR_BUFFERTOOSMALL"); break;
        case DSERR_DS8_REQUIRED: printf("DSERR_DS8_REQUIRED"); break;
        case DSERR_INVALIDCALL: printf("DSERR_INVALIDCALL"); break;
        case DSERR_UNINITIALIZED: printf("DSERR_UNINITIALIZED"); break;
        }
    }
    else
    {
        pDSBuffer->GetFrequency((DWORD*)&iSamplesPerSecond);
    }
    return lResult;
    }
    return 0x80004005;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B7130 XB1.2.1 ? PC1.2 0x006B6B10 PC1.1 0x0069DDF0 PC1.0 0x0069DDF0 XB1.0 ?.
void TESGameSound::SetSilent(bool abSilent)
{
    if (abSilent)
    {
        if (!bSilenced)
        {
            this->bSilenced = 1;
            iSystemAttenuation = 10000;
            VolumeChanged();
            VolumeChanged();
        }
    }
    else if (this->bSilenced)
    {
        this->bSilenced = 0;
        this->iSystemAttenuation = 0;
        VolumeChanged();
        VolumeChanged();
    }
}

#ifdef VIBLIVION
#include "FpsUnlock.h"
// Counts each start for Harness.log: played if the buffer reports playing afterwards.
struct PlayCount
{
    TESGameSound* pSound;
    ~PlayCount()
    {
        if (pSound->GetBuffer())
            FpsUnlock::CountAudio(pSound->IsPlaying() ? FpsUnlock::AUDIO_PLAYED : FpsUnlock::AUDIO_PLAY_FAILED);
    }
};
#endif

#ifndef XENON // DirectSound; the Xbox plays through XAudio
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B6A50 XB1.2.1 - PC1.2 0x006B6430 PC1.1 0x0069D970 PC1.0 0x0069D8F0 XB1.0 -.
HRESULT TESGameSound::Play(SInt32 aiPlayFlags)
{
#ifdef VIBLIVION
    PlayCount kCount = { this };
#endif
    if (pDSBuffer)
    {
        HRESULT result = pDSBuffer->Play(0, 0, aiPlayFlags | 8);
        if (result == 0x80070057)
            result = pDSBuffer->Play(0, 0, aiPlayFlags | 4);
        return result;
    }
    return 0x80004005;
}
#endif

#ifndef XENON // DirectSound; the Xbox plays through XAudio
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B6B90 XB1.2.1 - PC1.2 0x006B6570 PC1.1 0x0069DB80 PC1.0 0x0069DB00 XB1.0 -.
float TESGameSound::GetFrequency()
{
    DWORD freq = 0;
    if (pDSBuffer)
        pDSBuffer->GetFrequency(&freq);
    return (float)freq / (float)iSamplesPerSecond;
}
#endif

#ifdef XENON
// Exact-distance twin of SetMinMax: the distances arrive in curve units, so no 1/70 scale; aiMode is unused.
// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82472038 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESGameSound::SetMinMaxExact(float afMin, float afMax, UInt32 aiMode)
{
    if (afMax > 0.0f)
        kEmitter.CurveDistanceScaler = afMax;
    if (afMin <= 0.0f || !kEmitter.pVolumeCurve)
        return;
    kEmitter.pVolumeCurve->pPoints[1].Distance = afMin / kEmitter.CurveDistanceScaler;
    kEmitter.pVolumeCurve->pPoints[1].DSPSetting = 1.0f;
    for (int i = 1; i < 5; i++)
    {
        if (kEmitter.pVolumeCurve->pPoints[i].Distance <= kEmitter.pVolumeCurve->pPoints[i - 1].Distance)
        {
            kEmitter.pVolumeCurve->pPoints[i].Distance = fabs((kEmitter.pVolumeCurve->pPoints[i + 1].Distance - kEmitter.pVolumeCurve->pPoints[i - 1].Distance) * 0.5f) + kEmitter.pVolumeCurve->pPoints[i - 1].Distance;
            kEmitter.pVolumeCurve->pPoints[i].DSPSetting = kEmitter.pVolumeCurve->pPoints[i - 1].DSPSetting - (kEmitter.pVolumeCurve->pPoints[i - 1].DSPSetting - kEmitter.pVolumeCurve->pPoints[i + 1].DSPSetting) * 0.5f;
        }
    }
}
#endif

#ifndef XENON // DirectSound; the Xbox plays through XAudio
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B6D40 XB1.2.1 - PC1.2 0x006B6720 PC1.1 0x0069DCF0 PC1.0 0x0069DC90 XB1.0 -.
void TESGameSound::SetMinMaxExact(float afMin, float afMax, UInt32 aiMode)
{
    if (!(uiSoundType & 1)
#if OBLIVION_VERSION < OBLIVION_1_1_425
        // 1.0: flag 0x80 sounds are position-only (see SetPosition).
        && !((uiSoundType & 0x80) && (uiSoundType & 2))
#endif
        && (uiSoundType & 2) && pDS3DBuffer)
    {
        pDS3DBuffer->SetMaxDistance(afMax, aiMode);
        pDS3DBuffer->SetMinDistance(afMin, aiMode);
        iMaxDist = (UInt32)(afMax * 69.99);
    }
}
#endif

#ifndef XENON // DirectSound; the Xbox plays through XAudio
// Whether the buffer is playing.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006B6AF0 XB1.2.1 - PC1.2 0x006B64D0 PC1.1 0x0069DA10 PC1.0 0x0069D990 XB1.0 -.
bool TESGameSound::IsPlaying()
{
    if (pDSBuffer)
    {
        DWORD dwStatus;
        pDSBuffer->GetStatus(&dwStatus);
        UInt8 cStatus = (UInt8)dwStatus;
        cStatus &= 1;
        return cStatus;
    }
    return false;
}
#endif


#ifndef XENON // DirectSound; the Xbox plays through XAudio
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B6E60 XB1.2.1 - PC1.2 0x006B6840 PC1.1 0x0069D8B0 PC1.0 0x0069D830 XB1.0 -.
HRESULT TESGameSound::Play(bool abLoopPlayback)
{
#ifdef VIBLIVION
    PlayCount kCount = { this };
#endif
    bool bSoftware = (uiSoundType >> 2) & 1;
    UInt32 uiPlayFlags = bSoftware ? 4 : 8;
    if (pDSBuffer)
    {
        if (abLoopPlayback)
        {
            uiSoundType |= 0x10;
            if (dwBufferSize)
                pDSBuffer->SetCurrentPosition((UInt32)Random() % dwBufferSize);
            HRESULT result = pDSBuffer->Play(0, 0, uiPlayFlags | 1);
            if (result != 0x80070057)
                return result;
            return pDSBuffer->Play(0, 0, 1);
        }
        uiSoundType &= ~0x10;
        HRESULT result = pDSBuffer->Play(0, 0, uiPlayFlags);
        if (result != 0x80070057)
            return result;
        return pDSBuffer->Play(0, 0, 0);
    }
    return 0x80004005;
}
#endif

#ifdef XENON
// The X3DAudio volume curve: the max sets the curve scale, the min moves the first fall-off point and the
// later points are pulled half-way to their neighbours where the move left them out of order.
// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82471E88 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void TESGameSound::SetMinMax(float afMin, float afMax)
{
    if (afMax > 0.0f)
        kEmitter.CurveDistanceScaler = afMax * 0.014285714f;
    if (afMin <= 0.0f || !kEmitter.pVolumeCurve)
        return;
    kEmitter.pVolumeCurve->pPoints[1].Distance = (afMin * 0.014285714f) / kEmitter.CurveDistanceScaler;
    kEmitter.pVolumeCurve->pPoints[1].DSPSetting = 1.0f;
    for (int i = 1; i < 5; i++)
    {
        if (kEmitter.pVolumeCurve->pPoints[i].Distance <= kEmitter.pVolumeCurve->pPoints[i - 1].Distance)
        {
            kEmitter.pVolumeCurve->pPoints[i].Distance = fabs((kEmitter.pVolumeCurve->pPoints[i + 1].Distance - kEmitter.pVolumeCurve->pPoints[i - 1].Distance) * 0.5f) + kEmitter.pVolumeCurve->pPoints[i - 1].Distance;
            kEmitter.pVolumeCurve->pPoints[i].DSPSetting = kEmitter.pVolumeCurve->pPoints[i - 1].DSPSetting - (kEmitter.pVolumeCurve->pPoints[i - 1].DSPSetting - kEmitter.pVolumeCurve->pPoints[i + 1].DSPSetting) * 0.5f;
        }
    }
}
#endif

#ifndef XENON // DirectSound; the Xbox plays through XAudio
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B6C60 XB1.2.1 - PC1.2 0x006B6640 PC1.1 0x0069DC40 PC1.0 0x0069DBE0 XB1.0 -.
void TESGameSound::SetMinMax(float afMin, float afMax)
{
    if ((uiSoundType & 1)
#if OBLIVION_VERSION < OBLIVION_1_1_425
        // 1.0: flag 0x80 sounds are position-only (see SetPosition).
        || ((uiSoundType & 0x80) && (uiSoundType & 2))
#endif
        || !(uiSoundType & 2) || !pDS3DBuffer)
        return;
    if (afMin > 0.0f)
        pDS3DBuffer->SetMinDistance((float)(afMin / 69.99f), 0);
    else
        pDS3DBuffer->SetMinDistance(1.0f, 0);
    if (afMax > 0.0f)
    {
        pDS3DBuffer->SetMaxDistance((float)(afMax / 69.99f), 0);
        iMaxDist = (UInt32)afMax;
    }
    else
    {
        pDS3DBuffer->SetMaxDistance(1e9f, 0);
        this->iMaxDist = 1000000000;
    }
}
#endif

#ifndef XENON // DirectSound buffer
// Name src: inferred.
// FUNCTION PC1.2.1 0x006B67E0 XB1.2.1 - PC1.2 0x006B61C0 PC1.1 0x0069D640 PC1.0 0x0069D5C0 XB1.0 -.
IDirectSoundBuffer* TESGameSound::GetBuffer()
{
    return pDSBuffer;
}
#endif
