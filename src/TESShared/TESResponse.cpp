// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESResponse.cpp).
#include "TESShared/FileIO/FileFinder.h"
#include "BSShared/BSArchive.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <intrin.h>
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/BSSimpleList.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include <time.h>
#include "TESShared/DiskLayout.h"

// INIT PC1.2.1 0x009E4000 XB1.2.1 0x829E5BF0 PC1.2 0x009E3D20 PC1.1 0x009B16C0 PC1.0 0x009A46A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C3E0 XB1.2.1 0x82A199A0 PC1.2 0x00A1C100 PC1.1 0x009F2390 PC1.0 0x009E0D10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B10D60 XB1.2.1 ? PC1.2 0x00B10D60 PC1.1 0x00AF4B10 PC1.0 0x00ADC0B8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESResponse::sFileTypeGame("sFileTypeGame:Voice", "mp3");

// FUNCTION PC1.2.1 0x0052E1C0 XB1.2.1 ? PC1.2 0x0052DED0 PC1.1 0x00522D60 PC1.0 0x005231C0 XB1.0 ?.
TESResponse::~TESResponse()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0052E100 XB1.2.1 ? PC1.2 0x0052DE10 PC1.1 0x00522CB0 PC1.0 0x00523110 XB1.0 ?.
const char* TESResponse::GetResponseText() const
{
    return cResponseText.c_str();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052E110 XB1.2.1 ? PC1.2 0x0052DE20 PC1.1 0x00522CC0 PC1.0 0x00523120 XB1.0 ?.
void TESResponse::Copy(TESResponse* apCopy)
{
    Data = apCopy->Data;
    cResponseText.Set(apCopy->cResponseText.c_str(), 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052E0D0 XB1.2.1 ? PC1.2 0x0052DDE0 PC1.1 0x00522C80 PC1.0 0x005230E0 XB1.0 ?.
void TESResponse::Load(TESFile* apFile)
{
    if (apFile && apFile->GetTESChunk() == 'TDRT')
#ifdef VIBLIVION  // file layout: emotion, value, topic ID, response ID (4 bytes each)
    {
        static const DiskField kFields[] = { VIBLIVION_DISK_FIELD(RESPONSE_DATA, eEmotion, 0),
            VIBLIVION_DISK_FIELD(RESPONSE_DATA, iEmotionValue, 4),
            VIBLIVION_DISK_FIELD(RESPONSE_DATA, pConversationTopic, 8),
            VIBLIVION_DISK_FIELD(RESPONSE_DATA, ucResponseID, 12) };
        UInt8 aucDisk[16];
        memset(aucDisk, 0, sizeof(aucDisk));
        UInt32 uiSize = apFile->GetChunkSize();
        apFile->GetChunkData(aucDisk, sizeof(aucDisk));
        DiskToMem(&Data, aucDisk, uiSize < sizeof(aucDisk) ? uiSize : sizeof(aucDisk), kFields,
            VIBLIVION_DISK_COUNT(kFields));
    }
#else
        apFile->GetChunkData(&Data, sizeof(RESPONSE_DATA));
#endif
}


// FUNCTION PC1.2.1 0x0052E150 XB1.2.1 0x822814F0 PC1.2 0x0052DE60 PC1.1 0x00522D00 PC1.0 0x00523160 XB1.0 ?.
TESResponse::TESResponse()
{
    cResponseText.Free(0);
}


// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool TESTopic_IsFlagBit3(TESForm* apForm) { return ((apForm->GetFormFlags() >> 3) & 1) ? true : false; }

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0052E1E0 XB1.2.1 0x82281550 PC1.2 0x0052DEF0 PC1.1 0x00522D80 PC1.0 0x005231E0 XB1.0 ?.
bool TESResponse::TestAudioFullPath(BSStringT<char>& aFullPath, const char* apDirPath, const char* apMPFileName,
                                    const char* apRaceName, const char* apSexName, const char* apFileName,
                                    const char* apFileExt)
{
    char ptempPath[260];
    char* pout = ptempPath;
    while (*apDirPath)
        *pout++ = *apDirPath++;
    *pout++ = '\\';
    while (*apMPFileName)
        *pout++ = *apMPFileName++;
    *pout++ = '\\';
    while (*apRaceName)
        *pout++ = *apRaceName++;
    *pout++ = '\\';
    if (*apSexName)
    {
        while (*apSexName)
            *pout++ = *apSexName++;
        *pout++ = '\\';
    }
    while (*apFileName)
        *pout++ = *apFileName++;
    *pout++ = '.';
    while (*apFileExt)
        *pout++ = *apFileExt++;
    *pout = 0;
    bool bfound = FileFinder::pFinder ? FileFinder::pFinder->Exist(ptempPath, 0, 0, 0xFFFFFFFF) : 0;
    aFullPath.Set(ptempPath, 0);
    return bfound ? true : false;
}

// Builds the voice file name "quest_topic_infoID_number" of the response, or "New Response" when it has no number.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0052E320 XB1.2.1 0x82281960 PC1.2 0x0052E030 PC1.1 0x00522EA0 PC1.0 0x00523300 XB1.0 ?.
void TESResponse::GetAudioFilename(TESQuest* apOwnerQuest, TESTopic* apOwnerTopic, TESTopicInfo* apOwnerInfo, BSStringT<char>& aFilename
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    , UInt32 auiInfoID
#endif
    )
{
    if (!apOwnerQuest || !apOwnerTopic || !apOwnerInfo)
        return;
    UInt32 ucNumber = GetResponseID();
    if (ucNumber > 0)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        UInt32 uiID = apOwnerInfo->GetFormID() & 0xFFFFFF;
#else
        UInt32 uiID = auiInfoID ? (auiInfoID & 0xFFFFFF) : (apOwnerInfo->GetFormID() & 0xFFFFFF);
#endif
        BSStringT<char> sFormat("%s_%s_%08X_%u");
        aFilename.SPrintF(sFormat.m_data, apOwnerQuest->GetFormEditorID(), apOwnerTopic->GetFormEditorID(), uiID, ucNumber);
    }
    else
        aFilename.Set("New Response", 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0052E410 XB1.2.1 0x822816E0 PC1.2 0x0052E120 PC1.1 0x00522F90 PC1.0 0x005233F0 XB1.0 ?.
bool TESResponse::GetAudioFullPath(TESObjectREFR* apSpeaker, TESQuest* apQuest, TESTopic* apOwnerTopic, TESTopicInfo* apOwnerInfo, BSStringT<char>& aFullPath)
{
    BSStringT<char> path;
    BSStringT<char> fileName;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    GetAudioFilename(apQuest, apOwnerTopic, apOwnerInfo, fileName);
#else
    GetAudioFilename(apQuest, apOwnerTopic, apOwnerInfo, fileName, 0);
#endif
    Actor* pActor = dynamic_cast<Actor*>(apSpeaker);
    if (!pActor)
        return false;
    TESFile* plastFile = apOwnerInfo->GetFile(-1);
    TESFile* pmasterFile = apOwnerInfo->GetFile(0);
    if (!plastFile && !pmasterFile)
        return false;
    if (!plastFile)
        plastFile = pmasterFile;
    SEX esex = (SEX)pActor->GetSex();
    TESRace* pRace = pActor->GetRace();
    if (!pRace)
        return false;
    TESRace* prace = pRace->GetVoiceRace(esex);
    if (!prace)
        return false;
    const char* pdirPath = prace->GetFullName();
    if (!pdirPath)
        return false;
    const char* pmpfileName = 0;
    if (plastFile)
    {
        pmpfileName = plastFile->GetFilename();
        if (!pmpfileName)
        {
            plastFile = pmasterFile;
            pmpfileName = pmasterFile->GetFilename();
            if (!pmpfileName)
                return false;
        }
    }
    const char* psexName;
    switch (pActor->GetSex())
    {
    case SEX_MALE:
        psexName = "M";
        break;
    case SEX_FEMALE:
        psexName = "F";
        break;
    default:
        psexName = "";
        break;
    }
    const char* pextension = TESResponse::sFileTypeGame.StringMBCS();
    if (TestAudioFullPath(aFullPath, XENON_DATA_ROOT "Data\\Sound\\Voice", pmpfileName, pdirPath, psexName, fileName.String(), pextension))
        return true;
    if (plastFile != pmasterFile)
    {
        pmpfileName = pmasterFile->GetFilename();
        if (pmpfileName && TestAudioFullPath(aFullPath, XENON_DATA_ROOT "Data\\Sound\\Voice", pmpfileName, pdirPath, psexName, fileName.String(), pextension))
            return true;
    }
    return false;
}

// INIT PC1.2.1 0x009E4060 XB1.2.1 0x829E5C30 PC1.2 0x009E3D80 PC1.1 0x009B16E0 PC1.0 0x009A46C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C410 XB1.2.1 0x82A199B0 PC1.2 0x00A1C130 PC1.1 0x009F23A0 PC1.0 0x009E0D20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B10D68 XB1.2.1 ? PC1.2 0x00B10D68 PC1.1 0x00AF4AF0 PC1.0 0x00ADC098 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESResponse::sFileTypeSource("sFileTypeSource:Voice", "wav");
// INIT PC1.2.1 0x009E40C0 XB1.2.1 0x829E5C70 PC1.2 0x009E3DE0 PC1.1 0x009B1700 PC1.0 0x009A46E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C440 XB1.2.1 0x82A199C0 PC1.2 0x00A1C160 PC1.1 0x009F23B0 PC1.0 0x009E0D30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B10D70 XB1.2.1 ? PC1.2 0x00B10D70 PC1.1 0x00AF4AF8 PC1.0 0x00ADC0A0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESResponse::sFileTypeLip("sFileTypeLip:Voice", "lip");
// INIT PC1.2.1 0x009E4120 XB1.2.1 0x829E5CB0 PC1.2 0x009E3E40 PC1.1 0x009B1720 PC1.0 0x009A4700 XB1.0 ?.
// DEST PC1.2.1 0x00A1C470 XB1.2.1 0x82A199D0 PC1.2 0x00A1C190 PC1.1 0x009F23C0 PC1.0 0x009E0D40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B10D78 XB1.2.1 ? PC1.2 0x00B10D78 PC1.1 0x00AF4AC0 PC1.0 0x00ADC068 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESResponse::sFileTypeLTF("sFileTypeLTF:Voice", "ltf");

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 TESResponse::GetResponseID() const
{
    return this->Data.ucResponseID;
}
