// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/EffectSetting.cpp).
#include <float.h>
#include <malloc.h>
#include <math.h>
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SpeedTree/LibRandom_Source/RobertDavies_Random.h"
#include <stdarg.h>
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/BSSimpleList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/TES.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTexture.h"
#include <time.h>
#include "TESShared/DiskLayout.h"

extern SettingT<GameSettingCollection> fMagicDefaultCEEnchantFactor;
extern SettingT<GameSettingCollection> fMagicDefaultCEBarterFactor;

// An effect flag and whether the DATA subrecord may change it.
// Type location src: inferred.
// CLASS FlagCheckboxMap. Name src: OR PDB
struct FlagCheckboxMap
{
    EffectSetting::EffectFlag iEffectFlag;                 // 00. Name src: OR PDB
    bool bEnabled;                      // 04. Name src: OR PDB
};

// Effect flags the DATA subrecord may override when loadable is set.
// GLOBAL PC1.2.1 0x00B03418 XB1.2.1 ? PC1.2 0x00B03418 PC1.1 0x00AC5028 PC1.0 0x00AAFA30 XB1.0 ?. Name src: OR PDB
FlagCheckboxMap pFlagCheckboxMap[21] =
{
    { EffectSetting::HOSTILE, false },
    { EffectSetting::RECOVER, false },
    { EffectSetting::DETRIMENTAL, false },
    { EffectSetting::MAGNITUDE_PERCENT, false },
    { EffectSetting::RANGE_SELF, false },
    { EffectSetting::RANGE_TOUCH, false },
    { EffectSetting::RANGE_TARGET, false },
    { EffectSetting::NO_DURATION, false },
    { EffectSetting::NO_MAGNITUDE, false },
    { EffectSetting::NO_AREA, false },
    { EffectSetting::PERSIST, true },
    { EffectSetting::CREATE_SPELLMAKING, true },
    { EffectSetting::CREATE_ENCHANTING, true },
    { EffectSetting::NO_INGREDIENT, true },
    { EffectSetting::NO_RECAST, false },
    { EffectSetting::USE_ASSOCIATED_WEAPON, false },
    { EffectSetting::USE_ASSOCIATED_ARMOR, false },
    { EffectSetting::USE_ASSOCIATED_CREATURE, false },
    { EffectSetting::USE_ASSOCIATED_SKILL, false },
    { EffectSetting::USE_ASSOCIATED_ATTR, false },
    { EffectSetting::NO_HIT_EFFECT, true },
};
// GLOBAL PC1.2.1 0x00B034C0 XB1.2.1 ? PC1.2 0x00B034C0 PC1.1 0x00AC50D0 PC1.0 0x00AAFAD8 XB1.0 ?. Name src: OR PDB
SInt32 iNumFlagCheckboxes = 21;
// Effect flags the DATA subrecord always overrides.
// GLOBAL PC1.2.1 0x00B034C4 XB1.2.1 ? PC1.2 0x00B034C4 PC1.1 0x00AC50D4 PC1.0 0x00AAFADC XB1.0 ?. Name src: OR PDB
UInt32 eExtraEffectFlags[6] = { 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000 };
// GLOBAL PC1.2.1 0x00B034DC XB1.2.1 ? PC1.2 0x00B034DC PC1.1 0x00AC50EC PC1.0 0x00AAFAF4 XB1.0 ?. Name src: inferred
SInt32 g_iExtraEffectFlagCount = 6;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00415E50 XB1.2.1 ? PC1.2 0x00415E20 PC1.1 0x004154E0 PC1.0 0x00415720 XB1.0 ?.
SInt32 EffectSetting::QueueAssociatedItem()
{
    if (iAssociatedItemLoadedCount > 0)
    {
        Warning("Trying to Queue up a Magic Effect Associated Item which is already loaded");
        return iAssociatedItemLoadedCount;
    }
    return --iAssociatedItemLoadedCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00415EB0 XB1.2.1 ? PC1.2 0x00415E80 PC1.1 0x004155A0 PC1.0 0x004157E0 XB1.0 ?.
SInt32 EffectSetting::QueueEffect()
{
    if (iEffectLoadedCount > 0)
    {
        Warning("Trying to Queue up a Magic Effect Associated Item which is already loaded");
        return iEffectLoadedCount;
    }
    return --iEffectLoadedCount;
}

// FUNCTION PC1.2.1 0x00415F10 XB1.2.1 ? PC1.2 0x00415EE0 PC1.1 0x00415A60 PC1.0 0x00415CA0 XB1.0 ?.
EffectSetting::~EffectSetting()
{
    if (pCounterEffects)
        g_formHeap.FreeIfNotNull(pCounterEffects);
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x00415FE0 XB1.2.1 0x821288E8 PC1.2 0x00415FB0 PC1.1 0x00415B20 PC1.0 0x00415D70 XB1.0 ?.
// FUNCTION PC1.2.1 0x00416560 XB1.2.1 0x82127A60 PC1.2 0x00416530 PC1.1 0x00415CB0 PC1.0 0x00415F00 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00415800 XB1.2.1 0x82127B40 PC1.2 0x004157D0 PC1.1 0x00414E50 PC1.0 0x00415090 XB1.0 ?.
void EffectSetting::Save()
{
    StartForm();
    TESFullName::Save();
    TESDescription::Save();
    TESTexture::Save(ICON_ID);
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    // The DATA subrecord holds form IDs in place of the pointers.
    TESSound* oldCastingSound = data.pCastSound;
    data.pCastSound = (TESSound*)(uintptr_t)(data.pCastSound ? ((TESForm*)data.pCastSound)->GetFormID() : 0);
    TESSound* oldBoltSound = data.pBoltSound;
    data.pBoltSound = (TESSound*)(uintptr_t)(data.pBoltSound ? ((TESForm*)data.pBoltSound)->GetFormID() : 0);
    TESSound* oldHitSound = data.pHitSound;
    data.pHitSound = (TESSound*)(uintptr_t)(data.pHitSound ? ((TESForm*)data.pHitSound)->GetFormID() : 0);
    TESSound* oldAreaSound = data.pAreaSound;
    data.pAreaSound = (TESSound*)(uintptr_t)(data.pAreaSound ? ((TESForm*)data.pAreaSound)->GetFormID() : 0);
    TESEffectShader* oldEffectShader = data.pEffectShader;
    data.pEffectShader = (TESEffectShader*)(uintptr_t)(data.pEffectShader ? ((TESForm*)data.pEffectShader)->GetFormID() : 0);
    TESEffectShader* oldEnchantShader = data.pEnchantEffect;
    data.pEnchantEffect = (TESEffectShader*)(uintptr_t)(data.pEnchantEffect ? ((TESForm*)data.pEnchantEffect)->GetFormID() : 0);
    TESObjectLIGH* psaveLight = data.pLight;
    data.pLight = (TESObjectLIGH*)(uintptr_t)(data.pLight ? ((TESForm*)data.pLight)->GetFormID() : 0);
    AddChunk(DATA_ID, &data.iFlags, 0x40);
    data.pCastSound = oldCastingSound;
    data.pBoltSound = oldBoltSound;
    data.pHitSound = oldHitSound;
    data.pAreaSound = oldAreaSound;
    data.pEffectShader = oldEffectShader;
    data.pEnchantEffect = oldEnchantShader;
    data.pLight = psaveLight;
    if (data.iNumCounterEffects && pCounterEffects)
        AddChunk(ESCE_ID, pCounterEffects, (SInt16)data.iNumCounterEffects * 4);
    CloseForm();
}

// FUNCTION PC1.2.1 0x00416430 XB1.2.1 0x82127928 PC1.2 0x00416400 PC1.1 0x00415B90 PC1.0 0x00415DE0 XB1.0 ?.
EffectSetting::EffectSetting()
{
    iEffectID = MagicSystem::NO_EFFECT;
    data.iFlags = (MagicSystem::EffectID)0;
    data.fBaseCost = 0.0f;
    data.iAssociatedItem = 0;
    data.iMagicSchool = MagicSystem::SCHOOL_COUNT;
    data.iResistVariable = ActorValue::ACTOR_VALUE_COUNT;
    data.fSpeed = 1.0f;
    data.iNumCounterEffects = 0;
    data.pLight = 0;
    data.pEffectShader = 0;
    data.pEnchantEffect = 0;
    data.pCastSound = 0;
    data.pBoltSound = 0;
    data.pHitSound = 0;
    data.pAreaSound = 0;
    data.fCEEnchantFactor = fMagicDefaultCEEnchantFactor.uValue.f;
    data.fCEBarterFactor = fMagicDefaultCEBarterFactor.uValue.f;
    pCounterEffects = 0;
    iEffectLoadedCount = 0;
    iAssociatedItemLoadedCount = 0;
    pFilterValidationFunction = 0;
    pFilterValidationItem = 0;
    SetFormType(MGEF_ID);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00416000 XB1.2.1 0x82127CD0 PC1.2 0x00415FD0 PC1.1 0x00415610 PC1.0 0x00415850 XB1.0 ?.
void EffectSetting::Copy(TESForm* apCopy)
{
    EffectSetting* psetting = dynamic_cast<EffectSetting*>(apCopy);
    if (!psetting)
        return;
    CopyAllComponents(apCopy);
    iEffectID = psetting->iEffectID;
    data.iFlags = psetting->data.iFlags;
    data.fBaseCost = psetting->data.fBaseCost;
    data.iMagicSchool = psetting->data.iMagicSchool;
    data.iResistVariable = psetting->data.iResistVariable;
    data.fCEEnchantFactor = psetting->data.fCEEnchantFactor;
    data.fCEBarterFactor = psetting->data.fCEBarterFactor;
    data.fSpeed = psetting->data.fSpeed;
    data.iAssociatedItem = psetting->data.iAssociatedItem;
    data.pLight = psetting->data.pLight;
    data.pEffectShader = psetting->data.pEffectShader;
    data.pEnchantEffect = psetting->data.pEnchantEffect;
    data.pCastSound = psetting->data.pCastSound;
    data.pBoltSound = psetting->data.pBoltSound;
    data.pHitSound = psetting->data.pHitSound;
    data.pAreaSound = psetting->data.pAreaSound;
    SetCounterEffects(psetting->data.iNumCounterEffects, psetting->pCounterEffects);
    if (!GetTemporary() && !GetFormID())
        SetFormID(pDataHandler->GetNextID(), true);
}

// The va_list overload;
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00415D40 XB1.2.1 ? PC1.2 0x00415D10 PC1.1 0x00415380 PC1.0 0x004155C0 XB1.0 ?.
void EffectSetting::SetCounterEffects(UInt16 aiCount, va_list aCounterEffects)
{
    if (pCounterEffects)
    {
        g_formHeap.FreeIfNotNull(pCounterEffects);
        pCounterEffects = 0;
    }
    if (aiCount > 0)
    {
        int n = aiCount;
        pCounterEffects = (MagicSystem::EffectID*)g_formHeap.AllocateMemory(n * 4, 1);
        if (pCounterEffects)
        {
            data.iNumCounterEffects = aiCount;
            for (int i = 0; i < n; i++)
            {
                pCounterEffects[i] = va_arg(aCounterEffects, MagicSystem::EffectID);
            }
        }
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00416100 XB1.2.1 0x82127E78 PC1.2 0x004160D0 PC1.1 0x00415710 PC1.0 0x00415950 XB1.0 ?.
bool EffectSetting::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != MGEF_ID)
        return false;
    LoadForm(apFile);
    for (CHUNK_ID echunkid = apFile->GetTESChunk(); echunkid; echunkid = apFile->GetTESChunk())
    {
        switch (echunkid)
        {
        case 'ATAD':
            {
                UInt32& rFlags = data.iFlags;
                UInt32 isaveFlags = rFlags;
                UInt32 isaveAssociatedItem = data.iAssociatedItem;
                bool keepData = IsFlagSet(FIXED_ACTOR_VALUE);
                memset(&data, 0, sizeof(data));
                data.fSpeed = 1.0f;
#ifdef VIBLIVION  // the record keeps the 32-bit layout (form IDs in the pointer slots)
                {
                    typedef EffectSettingData D;
                    static const DiskField kFields[] = {
                        VIBLIVION_DISK_FIELD(D, iFlags, 0x00), VIBLIVION_DISK_FIELD(D, fBaseCost, 0x04),
                        VIBLIVION_DISK_FIELD(D, iAssociatedItem, 0x08), VIBLIVION_DISK_FIELD(D, iMagicSchool, 0x0C),
                        VIBLIVION_DISK_FIELD(D, iResistVariable, 0x10),
                        VIBLIVION_DISK_FIELD(D, iNumCounterEffects, 0x14),
                        VIBLIVION_DISK_FIELD(D, pad16, 0x16), VIBLIVION_DISK_FIELD(D, pLight, 0x18),
                        VIBLIVION_DISK_FIELD(D, fSpeed, 0x1C), VIBLIVION_DISK_FIELD(D, pEffectShader, 0x20),
                        VIBLIVION_DISK_FIELD(D, pEnchantEffect, 0x24), VIBLIVION_DISK_FIELD(D, pCastSound, 0x28),
                        VIBLIVION_DISK_FIELD(D, pBoltSound, 0x2C), VIBLIVION_DISK_FIELD(D, pHitSound, 0x30),
                        VIBLIVION_DISK_FIELD(D, pAreaSound, 0x34), VIBLIVION_DISK_FIELD(D, fCEEnchantFactor, 0x38),
                        VIBLIVION_DISK_FIELD(D, fCEBarterFactor, 0x3C) };
                    UInt8 aucDisk[0x40];
                    memset(aucDisk, 0, sizeof(aucDisk));
                    UInt32 uiSize = apFile->GetChunkSize();
                    apFile->GetChunkData(aucDisk, sizeof(aucDisk));
                    DiskToMem(&data, aucDisk, uiSize < sizeof(aucDisk) ? uiSize : sizeof(aucDisk), kFields,
                        VIBLIVION_DISK_COUNT(kFields));
                }
#else
                apFile->GetChunkData(&data, sizeof(data));
#endif
                SInt32 i;
                for (i = 0; i < iNumFlagCheckboxes; i++)
                {
                    if (pFlagCheckboxMap[i].bEnabled)
                    {
                        if (rFlags & pFlagCheckboxMap[i].iEffectFlag)
                            isaveFlags |= pFlagCheckboxMap[i].iEffectFlag;
                        else
                            isaveFlags &= ~pFlagCheckboxMap[i].iEffectFlag;
                    }
                }
                for (i = 0; i < g_iExtraEffectFlagCount; i++)
                {
                    if (rFlags & eExtraEffectFlags[i])
                        isaveFlags |= eExtraEffectFlags[i];
                    else
                        isaveFlags &= ~eExtraEffectFlags[i];
                }
                rFlags = isaveFlags;
                if (keepData)
                {
                    rFlags |= FIXED_ACTOR_VALUE;
                    data.iAssociatedItem = isaveAssociatedItem;
                }
                rFlags &= ~PLAYER_KNOWS;
            }
            break;
        case 'CSED':
            TESDescription::LoadDescriptionData(this, apFile);
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'ECSE':
            if (pCounterEffects)
                g_formHeap.FreeIfNotNull(pCounterEffects);
            if (data.iNumCounterEffects)
            {
                UInt32 size = (SInt16)data.iNumCounterEffects * 4;
                pCounterEffects = (MagicSystem::EffectID*)g_formHeap.AllocateMemory(size, 1);
                if (pCounterEffects)
                    apFile->GetChunkData(pCounterEffects, size);
            }
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
            break;
        case 'LDOM':
        case 'BDOM':
        case 'TDOM':
            TESModel::LoadModelChunk(this, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00415960 XB1.2.1 0x821282C0 PC1.2 0x00415930 PC1.1 0x00414FB0 PC1.0 0x004151F0 XB1.0 ?.
void EffectSetting::InitItem()
{
    if (GetInitialized())
        return;
    if (IsAssociatedItemUsed() && !IsFlagSetAny(0x180000))
        AddCompileIndex(data.iAssociatedItem, GetFile(-1));
    UInt32 itempInt;
    if (itempInt = (UInt32)(uintptr_t)data.pLight)
    {
        AddCompileIndex(itempInt, GetFile(-1));
        data.pLight = dynamic_cast<TESObjectLIGH*>(TESForm::GetFormByNumericID(itempInt));
    }
    if (itempInt = (UInt32)(uintptr_t)data.pCastSound)
    {
        AddCompileIndex(itempInt, GetFile(-1));
        data.pCastSound = dynamic_cast<TESSound*>(TESForm::GetFormByNumericID(itempInt));
    }
    if (itempInt = (UInt32)(uintptr_t)data.pBoltSound)
    {
        AddCompileIndex(itempInt, GetFile(-1));
        data.pBoltSound = dynamic_cast<TESSound*>(TESForm::GetFormByNumericID(itempInt));
    }
    if (itempInt = (UInt32)(uintptr_t)data.pHitSound)
    {
        AddCompileIndex(itempInt, GetFile(-1));
        data.pHitSound = dynamic_cast<TESSound*>(TESForm::GetFormByNumericID(itempInt));
    }
    if (itempInt = (UInt32)(uintptr_t)data.pAreaSound)
    {
        AddCompileIndex(itempInt, GetFile(-1));
        data.pAreaSound = dynamic_cast<TESSound*>(TESForm::GetFormByNumericID(itempInt));
    }
    if (itempInt = (UInt32)(uintptr_t)data.pEffectShader)
    {
        AddCompileIndex(itempInt, GetFile(-1));
        data.pEffectShader = dynamic_cast<TESEffectShader*>(TESForm::GetFormByNumericID(itempInt));
    }
    if (itempInt = (UInt32)(uintptr_t)data.pEnchantEffect)
    {
        AddCompileIndex(itempInt, GetFile(-1));
        data.pEnchantEffect = dynamic_cast<TESEffectShader*>(TESForm::GetFormByNumericID(itempInt));
    }
    SetInitialized(1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00415BC0 XB1.2.1 0x82128638 PC1.2 0x00415B90 PC1.1 0x00415210 PC1.0 0x00415450 XB1.0 ?.
bool EffectSetting::Compare(TESForm* apCompare)
{
    EffectSetting* psetting = dynamic_cast<EffectSetting*>(apCompare);
    if (!psetting)
        return true;
    if (CompareAllComponents(apCompare))
        return true;
    if (iEffectID != psetting->iEffectID || data.iFlags != psetting->data.iFlags || data.fBaseCost != psetting->data.fBaseCost
        || data.iAssociatedItem != psetting->data.iAssociatedItem || data.iMagicSchool != psetting->data.iMagicSchool || data.iResistVariable != psetting->data.iResistVariable
        || GetLight() != psetting->GetLight() || GetEffectShader() != psetting->GetEffectShader()
        || GetEnchantEffectShader() != psetting->GetEnchantEffectShader() || data.fSpeed != psetting->data.fSpeed
        || GetCastSound() != psetting->GetCastSound() || GetBoltSound() != psetting->GetBoltSound()
        || GetHitSound() != psetting->GetHitSound() || GetAreaSound() != psetting->GetAreaSound()
        || data.fCEEnchantFactor != psetting->data.fCEEnchantFactor || data.fCEBarterFactor != psetting->data.fCEBarterFactor
        || data.iNumCounterEffects != psetting->data.iNumCounterEffects)
        return true;
    for (SInt32 i = 0; i < (SInt16)data.iNumCounterEffects; i++)
    {
        if (pCounterEffects[i] != psetting->pCounterEffects[i])
            return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00416580 XB1.2.1 ? PC1.2 0x00416550 PC1.1 0x00415B30 PC1.0 0x00415D80 XB1.0 ?.
void EffectSetting::SetEffectName(const char* apEffectName)
{
    int cmp = GetEffectName().CompareI(apEffectName);
    if (cmp)
        SetFullName(apEffectName);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00415DC0 XB1.2.1 ? PC1.2 0x00415D90 PC1.1 0x00415400 PC1.0 0x00415640 XB1.0 ?.
void EffectSetting::SetCounterEffects(UInt16 aiCount, MagicSystem::EffectID* aCounterEffects)
{
    if ((SInt16)data.iNumCounterEffects > 0)
    {
        g_formHeap.FreeIfNotNull(pCounterEffects);
        pCounterEffects = 0;
        data.iNumCounterEffects = 0;
    }
    if (aiCount > 0)
    {
        int n = aiCount;
        pCounterEffects = (MagicSystem::EffectID*)g_formHeap.AllocateMemory(n * 4, 1);
        if (pCounterEffects)
        {
            data.iNumCounterEffects = aiCount;
            for (int i = 0; i < n; i++)
                pCounterEffects[i] = aCounterEffects[i];
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004165E0 XB1.2.1 ? PC1.2 0x004165B0 PC1.1 0x00415CD0 PC1.0 0x00415F20 XB1.0 ?.
EffectSetting* EffectSetting::CreateFilter()
{
    EffectSetting* filter = new EffectSetting;
    filter->data.iFlags = (MagicSystem::EffectID)0;
    filter->data.iMagicSchool = MagicSystem::SCHOOL_COUNT;
    return filter;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00416370 XB1.2.1 0x821287F8 PC1.2 0x00416340 PC1.1 0x004159A0 PC1.0 0x00415BE0 XB1.0 ?.
bool EffectSetting::FilterCompare(EffectSetting* apFilter, bool abAnyFlags, UInt32 aiFlagsNotSet)
{
    if (!apFilter)
        return true;
    return (apFilter->pFilterValidationFunction ? apFilter->pFilterValidationFunction(this, apFilter->pFilterValidationItem) : true)
        && (apFilter->data.iFlags ? (abAnyFlags ? IsFlagSetAny(apFilter->data.iFlags) : IsFlagSetAll(apFilter->data.iFlags)) : true)
        && (aiFlagsNotSet ? !IsFlagSetAll(aiFlagsNotSet) : 1)
        && !IsFlagSet(MARKER_EFFECT)
        && (apFilter->data.iMagicSchool != MagicSystem::SCHOOL_COUNT ? data.iMagicSchool == apFilter->data.iMagicSchool : 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00416410 XB1.2.1 ? PC1.2 0x004163E0 PC1.1 0x00415A40 PC1.0 0x00415C80 XB1.0 ?.
MagicSystem::ProjectileType EffectSetting::GetProjectileType()
{
    return (MagicSystem::ProjectileType)((IsFlagSet(PROJECTILE_TYPE_BIT1) ? 1 : 0) + (IsFlagSet(PROJECTILE_TYPE_BIT0) ? 2 : 0));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00415740 XB1.2.1 ? PC1.2 0x00415710 PC1.1 0x00415490 PC1.0 0x004156D0 XB1.0 ?.
SInt32 EffectSetting::IncAssociatedItemLoadedCount()
{
    if (iAssociatedItemLoadedCount < 0)
        return --iAssociatedItemLoadedCount;
    return ++iAssociatedItemLoadedCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00415760 XB1.2.1 ? PC1.2 0x00415730 PC1.1 0x004154B0 PC1.0 0x004156F0 XB1.0 ?.
SInt32 EffectSetting::DecAssociatedItemLoadedCount()
{
    if (iAssociatedItemLoadedCount < 0)
        ++iAssociatedItemLoadedCount;
    else if (iAssociatedItemLoadedCount > 0)
        --iAssociatedItemLoadedCount;
    return iAssociatedItemLoadedCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00415E80 XB1.2.1 ? PC1.2 0x00415E50 PC1.1 0x00415510 PC1.0 0x00415750 XB1.0 ?.
SInt32 EffectSetting::QueueAssociatedItemFinished()
{
    return iAssociatedItemLoadedCount = (SInt32)fabs((float)iAssociatedItemLoadedCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00415780 XB1.2.1 ? PC1.2 0x00415750 PC1.1 0x00415530 PC1.0 0x00415770 XB1.0 ?.
bool EffectSetting::IsAssociatedItemLoaded()
{
    return iAssociatedItemLoadedCount > 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00415790 XB1.2.1 ? PC1.2 0x00415760 PC1.1 0x00415540 PC1.0 0x00415780 XB1.0 ?.
bool EffectSetting::IsAssociatedItemQueued()
{
    return iAssociatedItemLoadedCount < 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004157A0 XB1.2.1 ? PC1.2 0x00415770 PC1.1 0x00415550 PC1.0 0x00415790 XB1.0 ?.
SInt32 EffectSetting::IncEffectLoadedCount()
{
    if (iEffectLoadedCount < 0)
        return --iEffectLoadedCount;
    return ++iEffectLoadedCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004157C0 XB1.2.1 ? PC1.2 0x00415790 PC1.1 0x00415570 PC1.0 0x004157B0 XB1.0 ?.
SInt32 EffectSetting::DecEffectLoadedCount()
{
    if (iEffectLoadedCount < 0)
        ++iEffectLoadedCount;
    else if (iEffectLoadedCount > 0)
        --iEffectLoadedCount;
    return iEffectLoadedCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00415EE0 XB1.2.1 ? PC1.2 0x00415EB0 PC1.1 0x004155D0 PC1.0 0x00415810 XB1.0 ?.
SInt32 EffectSetting::QueueEffectFinished()
{
    return iEffectLoadedCount = (SInt32)fabs((float)iEffectLoadedCount);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004134C0 XB1.2.1 ? PC1.2 0x004134C0 PC1.1 0x00412D90 PC1.0 0x00412FB0 XB1.0 ?.
BSStringT<char> EffectSetting::GetEffectName()
{
    return TESFullName::GetFullNameString();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004157E0 XB1.2.1 ? PC1.2 0x004157B0 PC1.1 0x004155F0 PC1.0 0x00415830 XB1.0 ?.
bool EffectSetting::IsEffectLoaded()
{
    return iEffectLoadedCount > 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004157F0 XB1.2.1 ? PC1.2 0x004157C0 PC1.1 0x00415600 PC1.0 0x00415840 XB1.0 ?.
bool EffectSetting::IsEffectQueued()
{
    return iEffectLoadedCount < 0;
}


// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TESSound* EffectSetting::GetCastSound()
{
    return data.pCastSound;
}
