// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/PackageTarget.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/SpectatorPackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include "TESShared/Animation.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESTopic.h"
#include <time.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00569E80 XB1.2.1 ? PC1.2 0x00569E00 PC1.1 0x0055D5D0 PC1.0 0x0055DC20 XB1.0 ?.
PACKAGE_OBJECT_TYPE PackageTarget::GetTargObjectType()
{
    if (eTargType == 2)
        return eObjType;
    return POTYPE_NONE;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00569E90 XB1.2.1 ? PC1.2 0x00569E10 PC1.1 0x0055D5E0 PC1.0 0x0055DC30 XB1.0 ?.
void PackageTarget::SetTargType(PACK_TARG_TYPE aeType)
{
    if (eTargType != aeType)
    {
        this->eTargType = aeType;
        switch (eTargType)
        {
        case 0:
            pReference = 0;
            break;
        case 1:
            this->pReference = 0;
            break;
        case 2:
            pReference = 0;
            break;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00569EE0 XB1.2.1 ? PC1.2 0x00569E60 PC1.1 0x0055D630 PC1.0 0x0055DC80 XB1.0 ?.
void PackageTarget::SetTargObjectType(PACKAGE_OBJECT_TYPE aeType)
{
    if (eTargType == 2)
        eObjType = aeType;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00569EF0 XB1.2.1 ? PC1.2 0x00569E70 PC1.1 0x0055D640 PC1.0 0x0055DC90 XB1.0 ?.
void PackageTarget::Copy(PackageTarget* apCopy)
{
    if (!apCopy)
        return;
    SetTargType(apCopy->GetTargType());
    SetTargReference(apCopy->GetTargReference());
    SetTargObject(apCopy->GetTargObject());
    SetTargObjectType(apCopy->GetTargObjectType());
    iValue = apCopy->iValue;
}

// Folded with TESRegionGrassObject::SetParentTexture 0x468230.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PackageTarget::SetTargValue(SInt32 aiValue)
{
    iValue = aiValue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00569F70 XB1.2.1 ? PC1.2 0x00569EF0 PC1.1 0x0055D6C0 PC1.0 0x0055DD10 XB1.0 ?.
bool PackageTarget::Compare(PackageTarget* apCompare)
{
    if (!apCompare)
        return true;
    if (eTargType != apCompare->eTargType)
        return true;
    if (GetTargReference() != apCompare->GetTargReference())
        return true;
    if (GetTargObject() != apCompare->GetTargObject())
        return true;
    if (GetTargObjectType() != apCompare->GetTargObjectType())
        return true;
    bool bResult = iValue != apCompare->iValue;
    return bResult;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056A0F0 XB1.2.1 ? PC1.2 0x0056A070 PC1.1 0x0055D750 PC1.0 0x0055DDA0 XB1.0 ?.
void PackageTarget::Save()
{
    PACK_TARG_FILE ptfile;
    memset(&ptfile, 0, sizeof(ptfile));
    ptfile.iValue = iValue;
    ptfile.eTargType = eTargType;
    switch (eTargType)
    {
    case 0:
    case 1:
        if (pRefOrObj)
            ptfile.iFormID = pRefOrObj->GetFormID();
        break;
    case 2:
        ptfile.iFormID = GetTargObjectType();
        break;
    }
    TESForm::AddChunk(PTDT_ID, &ptfile, sizeof(ptfile));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056A140 XB1.2.1 ? PC1.2 0x0056A0C0 PC1.1 0x0055D7C0 PC1.0 0x0055DE10 XB1.0 ?.
void PackageTarget::InitItem(TESForm* apOwner)
{
    UInt32 tempint = (UInt32)(uintptr_t)pRefOrObj;
    TESForm::AddCompileIndex(tempint, apOwner->GetFile(-1));
    switch (eTargType)
    {
    case 0:
        this->pReference = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(tempint));
        if (pReference)
            return;
        if (apOwner)
        {
            if (apOwner->GetFormEditorIDLength())
                Warning("Unable to find Package Target Reference (%08X) on owner object \"%s\".", tempint, apOwner->GetFormEditorID());
            else
                Warning("Unable to find Package Target Reference (%08X) on owner object (%08X).", tempint, apOwner->GetFormID());
        }
        else
            Warning("Unable to find Package Target Reference (%08X) on unknown owner.", tempint);
        return;
    case 1:
        pObject = TESForm::GetFormByNumericID(tempint);
        if (pObject)
            return;
        if (apOwner)
        {
            if (apOwner->GetFormEditorIDLength())
                Warning("Unable to find Package Target Object (%08X) on owner object \"%s\".", tempint, apOwner->GetFormEditorID());
            else
                Warning("Unable to find Package Target Object (%08X) on owner object (%08X).", tempint, apOwner->GetFormID());
        }
        else
            Warning("Unable to find Package Target Object (%08X) on unknown owner.", tempint);
        return;
    }
}

// FUNCTION PC1.2.1 0x00569E40 XB1.2.1 ? PC1.2 0x00569DC0 PC1.1 0x0055D590 PC1.0 0x0055DBE0 XB1.0 ?.
PackageTarget::PackageTarget()
{
    eTargType = 2;
    pReference = 0;
    iValue = 0;
}

// Shared with other getters of the field at 8.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
SInt32 PackageTarget::GetTargValue()
{
    return iValue;
}

// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
PackageTarget::~PackageTarget()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056A000 XB1.2.1 ? PC1.2 0x00569F80 PC1.1 0x0055D910 PC1.0 0x0055DF60 XB1.0 ?.
UInt16 PackageTarget::GetSaveSize()
{
    UInt16 size = 5;
    UInt8 type = eTargType;
    if (type <= 1 || type == 2)
        size = 9;
    return size;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00569E50 XB1.2.1 ? PC1.2 0x00569DD0 PC1.1 0x0055D5A0 PC1.0 0x0055DBF0 XB1.0 ?.
PACK_TARG_TYPE PackageTarget::GetTargType()
{
    return (PACK_TARG_TYPE)eTargType;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056A290 XB1.2.1 0x822C39C0 PC1.2 0x0056A210 PC1.1 0x0055D930 PC1.0 0x0055DF80 XB1.0 ?.
void PackageTarget::SaveGame()
{
    pSaveLoadGame->SaveGameData(this, 1);
    pSaveLoadGame->SaveGameData(&iValue, 4);
    switch (eTargType)
    {
    case 0:
    case 1:
        {
            UInt32 iformID = 0;
            if (((TESForm*)pReference))
                iformID = ((TESForm*)pReference)->GetFormID();
            pSaveLoadGame->SaveNumericID(&iformID, 4);
        }
        break;
    case 2:
        pSaveLoadGame->SaveGameData(&this->pReference, 4);
        break;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056A020 XB1.2.1 0x822C3AC0 PC1.2 0x00569FA0 PC1.1 0x0055D9A0 PC1.0 0x0055DFF0 XB1.0 ?.
void PackageTarget::LoadGame()
{
    pSaveLoadGame->LoadGameData(this, 1);
    pSaveLoadGame->LoadGameData(&iValue, 4);
    switch (eTargType)
    {
    case 0:
    case 1:
        {
            UInt32 iformID;
            pSaveLoadGame->LoadNumericID(&iformID, 4);
            pReference = (TESObjectREFR*)(uintptr_t)iformID;
        }
        break;
    case 2:
#ifdef VIBLIVION  // 4-byte value into the pointer-sized slot
        this->pReference = 0;
#endif
        pSaveLoadGame->LoadGameData(&this->pReference, 4);
        break;
    }
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0056A0A0 XB1.2.1 ? PC1.2 0x0056A020 PC1.1 0x0055DA20 PC1.0 0x0055E070 XB1.0 ?.
PackageTarget::PackageTarget(PACK_TARG_FILE* apPTFile)
{
    UInt32 type = apPTFile->eTargType;
    if (this->eTargType != type)
    {
        eTargType = type;
        switch (eTargType)
        {
        case 0:
            pReference = 0;
            break;
        case 1:
            this->pReference = 0;
            break;
        case 2:
            pReference = 0;
            break;
        }
    }
    iValue = apPTFile->iValue;
    switch (eTargType)
    {
    case 0:
    case 1:
        pReference = (TESObjectREFR*)(uintptr_t)apPTFile->iFormID;
        break;
    case 2:
        eObjType = (PACKAGE_OBJECT_TYPE)apPTFile->iFormID;
        break;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0056A080 XB1.2.1 ? PC1.2 0x0056A000 PC1.1 0x0055DA00 PC1.0 0x0055E050 XB1.0 ?.
void PackageTarget::InitLoadGame()
{
    switch (eTargType)
    {
    case PTT_REFERENCE:
    case PTT_OBJECT:
        pRefOrObj = TESForm::GetFormByNumericID((UInt32)(uintptr_t)pRefOrObj);
        break;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00569E60 XB1.2.1 ? PC1.2 0x00569DE0 PC1.1 0x0055D5B0 PC1.0 0x0055DC00 XB1.0 ?.
TESObjectREFR* PackageTarget::GetTargReference()
{
    if (eTargType == 0)
        return (TESObjectREFR*)pReference;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00569EC0 XB1.2.1 ? PC1.2 0x00569E40 PC1.1 0x0055D610 PC1.0 0x0055DC60 XB1.0 ?.
void PackageTarget::SetTargReference(TESObjectREFR* apRef)
{
    if (eTargType == 0)
        pReference = apRef;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00569E70 XB1.2.1 ? PC1.2 0x00569DF0 PC1.1 0x0055D5C0 PC1.0 0x0055DC10 XB1.0 ?.
TESForm* PackageTarget::GetTargObject()
{
    if (eTargType == 1)
        return (TESForm*)pReference;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00569ED0 XB1.2.1 ? PC1.2 0x00569E50 PC1.1 0x0055D620 PC1.0 0x0055DC70 XB1.0 ?.
void PackageTarget::SetTargObject(TESForm* apObj)
{
    if (eTargType == 1)
        pObject = apObj;
}
