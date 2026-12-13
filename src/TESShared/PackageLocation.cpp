// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/PackageLocation.cpp).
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
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void PackageLocation::SetLocObjectType(PACKAGE_OBJECT_TYPE aeType)
{
    if (eLocType == PLT_TYPE)
        eObjType = aeType;
}

// Stores the object when the location is of that type.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void PackageLocation::SetLocObject(TESForm* apObj)
{
    if (eLocType == PLT_OBJECT)
        pObject = apObj;
}

// FUNCTION PC1.2.1 0x005696B0 XB1.2.1 ? PC1.2 0x00569630 PC1.1 0x0055CDF0 PC1.0 0x0055D440 XB1.0 ?.
PackageLocation::PackageLocation()
{
    eLocType = PLT_EDITORLOC;
    iRad = 0;
    pObject = 0;
}

// FUNCTION PC1.2.1 0x00569730 XB1.2.1 ? PC1.2 0x005696B0 PC1.1 0x0055CE70 PC1.0 0x0055D4C0 XB1.0 ?.
PackageLocation::~PackageLocation()
{
    eLocType = PLT_NONE;
    iRad = 0;
    pObject = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00569740 XB1.2.1 ? PC1.2 0x005696C0 PC1.1 0x0055CE80 PC1.0 0x0055D4D0 XB1.0 ?.
PACK_LOC_TYPE PackageLocation::GetLocType()
{
    return (PACK_LOC_TYPE)(eLocType);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00569750 XB1.2.1 0x822C31A0 PC1.2 0x005696D0 PC1.1 0x0055CE90 PC1.0 0x0055D4E0 XB1.0 ?.
void PackageLocation::SetLocType(PACK_LOC_TYPE aeLoctype)
{
    if (aeLoctype == eLocType)
        return;
    this->eLocType = aeLoctype;
    switch (eLocType)
    {
    case 1:
        pObject = 0;
        iRad = 0;
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
        this->pObject = 0;
        break;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005697A0 XB1.2.1 ? PC1.2 0x00569720 PC1.1 0x0055CEE0 PC1.0 0x0055D530 XB1.0 ?.
UInt32 PackageLocation::GetRadius()
{
    return eLocType != PLT_NONE && eLocType != PLT_CELL ? iRad : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005697C0 XB1.2.1 ? PC1.2 0x00569740 PC1.1 0x0055CF00 PC1.0 0x0055D550 XB1.0 ?.
void PackageLocation::SetRadius(UInt32 aiRad)
{
    if (eLocType != PLT_NONE && eLocType != PLT_CELL)
        iRad = aiRad;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005697E0 XB1.2.1 0x822C3210 PC1.2 0x00569760 PC1.1 0x0055CF20 PC1.0 0x0055D570 XB1.0 ?.
TESObjectREFR* PackageLocation::GetLocReference()
{
    if (eLocType == PLT_REFERENCE)
        return (TESObjectREFR*)pObject;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005697F0 XB1.2.1 ? PC1.2 0x00569770 PC1.1 0x0055CF30 PC1.0 0x0055D580 XB1.0 ?.
void PackageLocation::SetLocReference(TESObjectREFR* apRef)
{
    if (eLocType == PLT_REFERENCE)
        pObject = apRef;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00569800 XB1.2.1 ? PC1.2 0x00569780 PC1.1 0x0055CF40 PC1.0 0x0055D590 XB1.0 ?.
TESObjectCELL* PackageLocation::GetLocCell()
{
    if (eLocType == PLT_CELL)
        return (TESObjectCELL*)pObject;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00569810 XB1.2.1 ? PC1.2 0x00569790 PC1.1 0x0055CF50 PC1.0 0x0055D5A0 XB1.0 ?.
void PackageLocation::SetLocCell(TESObjectCELL* apCell)
{
    if (eLocType == PLT_CELL)
        pObject = apCell;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00569820 XB1.2.1 ? PC1.2 0x005697A0 PC1.1 0x0055CF60 PC1.0 0x0055D5B0 XB1.0 ?.
TESForm* PackageLocation::GetLocObject()
{
    if (eLocType == PLT_OBJECT)
        return (TESForm*)pObject;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00569830 XB1.2.1 ? PC1.2 0x005697B0 PC1.1 0x0055CF70 PC1.0 0x0055D5C0 XB1.0 ?.
PACKAGE_OBJECT_TYPE PackageLocation::GetLocObjectType()
{
    if (eLocType == PLT_TYPE)
        return eObjType;
    return POTYPE_NONE;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00569840 XB1.2.1 0x822C3230 PC1.2 0x005697C0 PC1.1 0x0055CF80 PC1.0 0x0055D5D0 XB1.0 ?.
void PackageLocation::Copy(PackageLocation* apCopy, bool abNoneOK)
{
    if (!apCopy)
        return;
    if (!abNoneOK && apCopy->eLocType == PLT_NONE)
        return;
    SetLocType(apCopy->GetLocType());
    switch (this->eLocType)
    {
    case 0:
    {
        SetRadius(apCopy->GetRadius());
        TESObjectREFR* reference = apCopy->GetLocReference();
        SetLocReference(reference);
        break;
    }
    case 1:
    {
        TESObjectCELL* cell = apCopy->GetLocCell();
        SetLocCell(cell);
        break;
    }
    case 4:
    {
        SetRadius(apCopy->GetRadius());
        TESForm* base = apCopy->GetLocObject();
        SetLocObject(base);
        break;
    }
    case 5:
    {
        SetRadius(apCopy->GetRadius());
        PACKAGE_OBJECT_TYPE objectType = apCopy->GetLocObjectType();
        SetLocObjectType(objectType);
        break;
    }
    case 2:
    case 3:
        SetRadius(apCopy->GetRadius());
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00569940 XB1.2.1 ? PC1.2 0x005698C0 PC1.1 0x0055D090 PC1.0 0x0055D6E0 XB1.0 ?.
bool PackageLocation::Compare(PackageLocation* apCompare)
{
    if (!apCompare)
        return true;
    if (eLocType != apCompare->eLocType)
        return true;
    if (GetRadius() != apCompare->GetRadius())
        return true;
#ifdef VIBLIVION
    if (GetLocReference() != apCompare->GetLocReference())
        return true;
    if (GetLocCell() != apCompare->GetLocCell())
        return true;
    if (GetLocObject() != apCompare->GetLocObject())
        return true;
#else
    if ((UInt32)(uintptr_t)GetLocReference() != (UInt32)(uintptr_t)apCompare->GetLocReference())
        return true;
    if ((UInt32)(uintptr_t)GetLocCell() != (UInt32)(uintptr_t)apCompare->GetLocCell())
        return true;
    if ((UInt32)(uintptr_t)GetLocObject() != (UInt32)(uintptr_t)apCompare->GetLocObject())
        return true;
#endif
    if ((UInt32)GetLocObjectType() != (UInt32)apCompare->GetLocObjectType())
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00569AD0 XB1.2.1 ? PC1.2 0x00569A50 PC1.1 0x0055D160 PC1.0 0x0055D7B0 XB1.0 ?.
void PackageLocation::Save()
{
    // Type location src: inferred.
    // CLASS Data. Name src: Gamebryo 2.6.0.0
    struct Data
    {
        UInt8 type;  // Name src: inferred
        UInt8 pad01;  // Name src: inferred
        UInt16 pad02;  // Name src: inferred
        UInt32 object;  // Name src: inferred
        UInt32 radius;  // Name src: inferred
    } data;
    memset(&data, 0, sizeof(data));
    data.type = eLocType;
    if (this->eLocType == PLT_TYPE)
        data.object = (UInt32)(uintptr_t)pObject;
    else if (this->pObject)
        data.object = reinterpret_cast<TESForm*>(pObject)->GetFormID();
    UInt32 range;
    if (eLocType == PLT_NONE || eLocType == PLT_CELL)
        range = 0;
    else
        range = iRad;
    data.radius = range;
    TESForm::AddChunk(PLDT_ID, &data, sizeof(data));
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x005696C0 XB1.2.1 ? PC1.2 0x00569640 PC1.1 0x0055CE00 PC1.0 0x0055D450 XB1.0 ?.
PackageLocation::PackageLocation(PACK_LOC_FILE* apPLFile)
{
    eLocType = apPLFile->eLocType;
    iRad = apPLFile->iRadius;
    switch (this->eLocType)
    {
    case 1:
        pCell = (TESObjectCELL*)(uintptr_t)apPLFile->iFormID;
        this->iRad = 0;
        break;
    case 0:
    case 5:
        this->pObject = (TESForm*)(uintptr_t)apPLFile->iFormID;
        break;
    case 4:
        pObject = (TESForm*)(uintptr_t)apPLFile->iFormID;
        break;
    case 2:
    case 3:
        pObject = 0;
        break;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00569B20 XB1.2.1 0x822C3550 PC1.2 0x00569AA0 PC1.1 0x0055D1B0 PC1.0 0x0055D800 XB1.0 ?.
void PackageLocation::InitItem(TESForm* apOwner)
{
    if (eLocType == PLT_TYPE)
        return;
    UInt32 tempint = (UInt32)(uintptr_t)pObject;
    TESForm::AddCompileIndex(tempint, apOwner->GetFile(-1));
    switch (this->eLocType)
    {
    case 0:
    {
        TESObjectREFR* pRefItem = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(tempint));
        if (pRefItem)
        {
            SetLocReference(pRefItem);
            return;
        }
        if (apOwner->GetFormEditorIDLength())
            Warning("Unable to find Package Location Reference (%08X) on owner object \"%s\".", tempint, apOwner->GetFormEditorID());
        else
            Warning("Unable to find Package Location Reference (%08X) on owner object (%08X).", tempint, apOwner->GetFormID());
        SetLocReference(0);
        break;
    }
    case 1:
    {
        TESObjectCELL* pCellItem = dynamic_cast<TESObjectCELL*>(TESForm::GetFormByNumericID(tempint));
        if (pCellItem)
        {
            SetLocCell(pCellItem);
            return;
        }
        if (apOwner->GetFormEditorIDLength())
            Warning("Unable to find Package Location Cell (%08X) on owner object \"%s\".", tempint, apOwner->GetFormEditorID());
        else
            Warning("Unable to find Package Location Cell (%08X) on owner object (%08X).", tempint, apOwner->GetFormID());
        SetLocCell(0);
        break;
    }
    case 4:
    {
        TESForm* pObjectItem = TESForm::GetFormByNumericID(tempint);
        if (pObjectItem)
        {
            SetLocObject(pObjectItem);
            return;
        }
        if (apOwner->GetFormEditorIDLength())
            Warning("Unable to find Package Location Object (%08X) on owner object \"%s\".", tempint, apOwner->GetFormEditorID());
        else
            Warning("Unable to find Package Location Object (%08X) on owner object (%08X).", tempint, apOwner->GetFormID());
        SetLocObject(0);
        break;
    }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00569A10 XB1.2.1 ? PC1.2 0x00569990 PC1.1 0x0055D380 PC1.0 0x0055D9D0 XB1.0 ?.
bool PackageLocation::IsLocationGeneric()
{
    return eLocType > PLT_EDITORLOC ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00569A20 XB1.2.1 ? PC1.2 0x005699A0 PC1.1 0x0055D390 PC1.0 0x0055D9E0 XB1.0 ?.
UInt16 PackageLocation::GetSaveSize()
{
    UInt16 size = 5;
    SInt8 type = eLocType;
    if (type >= 0 && (type <= 4 || type == 5))
        size = 9;
    return size;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00569CF0 XB1.2.1 0x822C36D8 PC1.2 0x00569C70 PC1.1 0x0055D3B0 PC1.0 0x0055DA00 XB1.0 ?.
void PackageLocation::SaveGame()
{
    pSaveLoadGame->SaveGameData(this, 1);
    pSaveLoadGame->SaveGameData(&iRad, 4);
    switch (eLocType)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        {
            UInt32 iformID = 0;
            if (((TESForm*)pObject))
                iformID = ((TESForm*)pObject)->GetFormID();
            pSaveLoadGame->SaveNumericID(&iformID, 4);
        }
        break;
    case 5:
        pSaveLoadGame->SaveGameData(&this->pObject, 4);
        break;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00569A40 XB1.2.1 0x822C37D8 PC1.2 0x005699C0 PC1.1 0x0055D420 PC1.0 0x0055DA70 XB1.0 ?.
void PackageLocation::LoadGame()
{
    pSaveLoadGame->LoadGameData(this, 1);
    pSaveLoadGame->LoadGameData(&iRad, 4);
    switch (eLocType)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        {
            UInt32 iformID;
            pSaveLoadGame->LoadNumericID(&iformID, 4);
            pObject = (TESForm*)(uintptr_t)iformID;
        }
        break;
    case 5:
#ifdef VIBLIVION  // 4-byte value into the pointer-sized slot
        this->pObject = 0;
#endif
        pSaveLoadGame->LoadGameData(&this->pObject, 4);
        break;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00569AB0 XB1.2.1 ? PC1.2 0x00569A30 PC1.1 0x0055D490 PC1.0 0x0055DAE0 XB1.0 ?.
void PackageLocation::InitLoadGame()
{
    switch (eLocType)
    {
    case PLT_REFERENCE:
    case PLT_CELL:
    case PLT_CURRLOC:
    case PLT_EDITORLOC:
    case PLT_OBJECT:
        pObject = TESForm::GetFormByNumericID((UInt32)(uintptr_t)pObject);
        break;
    }
}
