// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/EffectItem.cpp).
#include "BSShared/BSAssert.h"
#include "BSShared/BSUtilities.h"
#include <float.h>
#include <fstream>
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include <hkbase/string/hkString.h>
#include <intrin.h>
#include <locale>
#include <malloc.h>
#include <math.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/MessageHandler.h"
#include <stdarg.h>
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <streambuf>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/BSString.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESScript.h"
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESLevCreature.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void EffectItem::SetScriptID(UInt32 auiScriptID)
{
    if (pScriptEffectData) {
    pScriptEffectData->iScriptID = auiScriptID;
}
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void EffectItem::SetScriptEffectVisualsEffectID(MagicSystem::EffectID aeEffectID)
{
    if (pScriptEffectData) pScriptEffectData->iVisualsEffectID = aeEffectID;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void EffectItem::SetMagicSchool(MagicSystem::School aeSchool)
{
    if (pScriptEffectData) {
    pScriptEffectData->iMagicSchool = aeSchool; fRawCost = -1.0f;
}
}


// Inlined; no PC body.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 EffectItem::GetScriptID()
{
    return pScriptEffectData ? pScriptEffectData->iScriptID : 0;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline MagicSystem::EffectID EffectItem::GetScriptEffectVisualsEffectID()
{
    return pScriptEffectData ? pScriptEffectData->iVisualsEffectID : (MagicSystem::EffectID)0;
}

extern SettingT<GameSettingCollection> sMagicEffectItemUpToLevel;
extern SettingT<GameSettingCollection> sMagicEffectItemFeet;
extern SettingT<GameSettingCollection> sMagicEffectItemPointsPlural;
extern SettingT<GameSettingCollection> sMagicEffectItemLock;
extern SettingT<GameSettingCollection> sMagicEffectItemSecondsPlural;
extern SettingT<GameSettingCollection> sMagicRangeStrike;
extern SettingT<GameSettingCollection> fMagicLevelMagnitudeMult;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00418F30 XB1.2.1 ? PC1.2 0x00418DD0 PC1.1 0x00417C70 PC1.0 0x00417EA0 XB1.0 ?.
UInt32 EffectItem::GetAssociatedItemID()
{
    EffectSetting* pSetting = pEffectSetting;
    if (pSetting->IsFlagSetAny(0x70000))
        return pSetting->GetAssociatedItemID();
    return 0;
}

// Range name settings (Self, Touch, Target).

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00413070 XB1.2.1 0x821258F8 PC1.2 0x00413070 PC1.1 0x00412660 PC1.0 0x00412860 XB1.0 ?.
void EffectItem::Save()
{
    TESForm::AddChunk(EFIT_ID, this, 0x18);
    if (pEffectSetting->IsScriptEffect())
    {
        BS_ASSERT_LINE(pScriptEffectData, "C:\\Projects\\tes4\\TES Shared\\Magic\\EffectItem.cpp", 382);
        if (!pScriptEffectData)
            return;
        ScriptEffectSaveData* pSaveData = (ScriptEffectSaveData*)_alloca(sizeof(ScriptEffectSaveData));
        memset(pSaveData, 0, sizeof(ScriptEffectSaveData));
        pSaveData->iMagicSchool = pScriptEffectData->iMagicSchool;
        pSaveData->iScriptID = pScriptEffectData->iScriptID;
        pSaveData->iVisualsEffectID = pScriptEffectData->iVisualsEffectID;
        pSaveData->bHostile = pScriptEffectData->bHostile;
        TESForm::AddChunk(SCIT_ID, pSaveData, sizeof(ScriptEffectSaveData));
        const char* name = pScriptEffectData->cEffectName.m_data;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        if (name)
#endif
            TESForm::AddChunk(FULL_ID, name, strlen(name) + 1);
    }
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004149A0 XB1.2.1 0x82125040 PC1.2 0x00414970 PC1.1 0x00414040 PC1.0 0x00414270 XB1.0 ?.
EffectItem::EffectItem(EffectItem* apEffect)
{
    Initialize(apEffect->GetEffectSetting());
    this->pEffectSetting = 0;
    pScriptEffectData = 0;
    Copy(apEffect);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00412EF0 XB1.2.1 ? PC1.2 0x00412EF0 PC1.1 0x004125D0 PC1.0 0x004127D0 XB1.0 ?.
bool EffectItem::MatchesEffect(EffectItem* apCompare)
{
    bool bresult = apCompare->data.iEffectID == data.iEffectID;
    if (bresult && pEffectSetting->IsFlagSetAny(0x180000))
        bresult = apCompare->data.iActorValue == data.iActorValue;
    return bresult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00413320 XB1.2.1 ? PC1.2 0x00413320 PC1.1 0x00412700 PC1.0 0x00412920 XB1.0 ?.
SInt32 EffectItem::GetMagnitude()
{
    if (pEffectSetting->IsFlagSet(EffectSetting::NO_MAGNITUDE))
        return 0;
    return data.iMagnitude;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00413340 XB1.2.1 ? PC1.2 0x00413340 PC1.1 0x00412720 PC1.0 0x00412940 XB1.0 ?.
bool EffectItem::SetMagnitude(SInt32 aiMagnitude)
{
    bool result = false;
    if (!pEffectSetting->IsFlagSet(EffectSetting::NO_MAGNITUDE) && aiMagnitude >= 0)
    {
        data.iMagnitude = aiMagnitude;
        fRawCost = -1.0f;
        result = true;
    }
    return result;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00412CB0 XB1.2.1 ? PC1.2 0x00412D40 PC1.1 0x00412600 PC1.0 0x00412800 XB1.0 ?.
UInt32 EffectItem::GetScriptVisualEffectCode()
{
    if (pScriptEffectData)
        return pScriptEffectData->iVisualsEffectID;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00413370 XB1.2.1 0x821262D0 PC1.2 0x00413370 PC1.1 0x00412750 PC1.0 0x00412970 XB1.0 ?.
SInt32 EffectItem::GetArea()
{
    if (!pEffectSetting->IsFlagSet(EffectSetting::NO_AREA) && data.iRange)
        return data.iArea;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00413390 XB1.2.1 ? PC1.2 0x00413390 PC1.1 0x00412770 PC1.0 0x00412990 XB1.0 ?.
bool EffectItem::SetArea(SInt32 aiArea)
{
    bool result = false;
    if (!pEffectSetting->IsFlagSet(EffectSetting::NO_AREA) && data.iRange && aiArea >= 0)
    {
        data.iArea = aiArea;
        fRawCost = -1.0f;
        result = true;
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004133C0 XB1.2.1 ? PC1.2 0x004133C0 PC1.1 0x004127A0 PC1.0 0x004129C0 XB1.0 ?.
SInt32 EffectItem::GetDuration()
{
    if (pEffectSetting->IsFlagSet(EffectSetting::NO_DURATION))
        return 0;
    return data.iDuration;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004133E0 XB1.2.1 ? PC1.2 0x004133E0 PC1.1 0x004127C0 PC1.0 0x004129E0 XB1.0 ?.
bool EffectItem::SetDuration(SInt32 aiDuration)
{
    bool result = false;
    if (!pEffectSetting->IsFlagSet(EffectSetting::NO_DURATION) && aiDuration >= 0)
    {
        data.iDuration = aiDuration;
        fRawCost = -1.0f;
        result = true;
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00413410 XB1.2.1 ? PC1.2 0x00413410 PC1.1 0x004127F0 PC1.0 0x00412A10 XB1.0 ?.
bool EffectItem::SetRange(MagicSystem::Range aiRange)
{
    bool result = false;
    if ((aiRange == MagicSystem::TOUCH && pEffectSetting->IsFlagSet(EffectSetting::RANGE_TOUCH)) || (aiRange == MagicSystem::TARGET && pEffectSetting->IsFlagSet(EffectSetting::RANGE_TARGET)) || (aiRange == MagicSystem::SELF && pEffectSetting->IsFlagSet(EffectSetting::RANGE_SELF)))
    {
        data.iRange = (MagicSystem::Range)aiRange;
        fRawCost = -1.0f;
        result = true;
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00412E00 XB1.2.1 ? PC1.2 0x00412E00 PC1.1 0x004125B0 PC1.0 0x004127B0 XB1.0 ?.
const char* MagicSystem::GetMagicRangeName(MagicSystem::Range aiIndex)
{
    if (MagicSystem::pRangeNames[aiIndex])
        return MagicSystem::pRangeNames[aiIndex]->uValue.str;
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00412CC0 XB1.2.1 0x82126400 PC1.2 0x00412D50 PC1.1 0x00412610 PC1.0 0x00412810 XB1.0 ?.
Script* EffectItem::GetScript()
{
    Script* pscript = 0;
    if (pScriptEffectData && pScriptEffectData->iScriptID)
        pscript = dynamic_cast<Script*>(TESForm::GetFormByNumericID(pScriptEffectData->iScriptID));
    return pscript;
}

// Game settings defined in this file.
// INIT PC1.2.1 0x009D9D60 XB1.2.1 ? PC1.2 0x009D9A80 PC1.1 0x0099AFF0 PC1.0 0x00999870 XB1.0 ?.
// DEST PC1.2.1 0x00A17450 XB1.2.1 ? PC1.2 0x00A17170 PC1.1 0x009EF690 PC1.0 0x009DE040 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33460 XB1.2.1 ? PC1.2 0x00B33460 PC1.1 0x00AEB218 PC1.0 0x00AD56A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemFor("sMagicEffectItemFor", "for");
// INIT PC1.2.1 0x009D9D80 XB1.2.1 ? PC1.2 0x009D9AA0 PC1.1 0x0099B010 PC1.0 0x00999890 XB1.0 ?.
// DEST PC1.2.1 0x00A17460 XB1.2.1 ? PC1.2 0x00A17180 PC1.1 0x009EF6A0 PC1.0 0x009DE050 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33468 XB1.2.1 ? PC1.2 0x00B33468 PC1.1 0x00AEB1E8 PC1.0 0x00AD5678 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemOn("sMagicEffectItemOn", "on");
// INIT PC1.2.1 0x009D9DA0 XB1.2.1 ? PC1.2 0x009D9AC0 PC1.1 0x0099B030 PC1.0 0x009998B0 XB1.0 ?.
// DEST PC1.2.1 0x00A17470 XB1.2.1 ? PC1.2 0x00A17190 PC1.1 0x009EF6B0 PC1.0 0x009DE060 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33470 XB1.2.1 ? PC1.2 0x00B33470 PC1.1 0x00AEB1E0 PC1.0 0x00AD5670 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemIn("sMagicEffectItemIn", "in");
// INIT PC1.2.1 0x009D9DC0 XB1.2.1 ? PC1.2 0x009D9AE0 PC1.1 0x0099B050 PC1.0 0x009998D0 XB1.0 ?.
// DEST PC1.2.1 0x00A17480 XB1.2.1 ? PC1.2 0x00A171A0 PC1.1 0x009EF6C0 PC1.0 0x009DE070 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33478 XB1.2.1 ? PC1.2 0x00B33478 PC1.1 0x00AEB228 PC1.0 0x00AD56B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemSecondsSingular("sMagicEffectItemSecondsSingular", "sec");
// INIT PC1.2.1 0x009D9DE0 XB1.2.1 ? PC1.2 0x009D9B00 PC1.1 0x0099B070 PC1.0 0x009998F0 XB1.0 ?.
// DEST PC1.2.1 0x00A17490 XB1.2.1 ? PC1.2 0x00A171B0 PC1.1 0x009EF6D0 PC1.0 0x009DE080 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33480 XB1.2.1 ? PC1.2 0x00B33480 PC1.1 0x00AEB1B4 PC1.0 0x00AD5644 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemPercent("sMagicEffectItemPercent", "%");
// INIT PC1.2.1 0x009D9E00 XB1.2.1 ? PC1.2 0x009D9B20 PC1.1 0x0099B090 PC1.0 0x00999910 XB1.0 ?.
// DEST PC1.2.1 0x00A174A0 XB1.2.1 ? PC1.2 0x00A171C0 PC1.1 0x009EF6E0 PC1.0 0x009DE090 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33488 XB1.2.1 ? PC1.2 0x00B33488 PC1.1 0x00AEB1F0 PC1.0 0x00AD5680 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemPointsSingular("sMagicEffectItemPointsSingular", "pt");
// INIT PC1.2.1 0x009D9E20 XB1.2.1 ? PC1.2 0x009D9B40 PC1.1 0x0099B0B0 PC1.0 0x00999930 XB1.0 ?.
// DEST PC1.2.1 0x00A174B0 XB1.2.1 ? PC1.2 0x00A171D0 PC1.1 0x009EF6F0 PC1.0 0x009DE0A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33490 XB1.2.1 ? PC1.2 0x00B33490 PC1.1 0x00AEB210 PC1.0 0x00AD56A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemSecondsPlural("sMagicEffectItemSecondsPlural", "secs");
// INIT PC1.2.1 0x009D9E40 XB1.2.1 ? PC1.2 0x009D9B60 PC1.1 0x0099B0D0 PC1.0 0x00999950 XB1.0 ?.
// DEST PC1.2.1 0x00A174C0 XB1.2.1 ? PC1.2 0x00A171E0 PC1.1 0x009EF700 PC1.0 0x009DE0B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33498 XB1.2.1 ? PC1.2 0x00B33498 PC1.1 0x00AEB200 PC1.0 0x00AD5690 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemPointsPlural("sMagicEffectItemPointsPlural", "pts");
// INIT PC1.2.1 0x009D9E60 XB1.2.1 ? PC1.2 0x009D9B80 PC1.1 0x0099B0F0 PC1.0 0x00999970 XB1.0 ?.
// DEST PC1.2.1 0x00A174D0 XB1.2.1 ? PC1.2 0x00A171F0 PC1.1 0x009EF710 PC1.0 0x009DE0C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B334A0 XB1.2.1 ? PC1.2 0x00B334A0 PC1.1 0x00AEB268 PC1.0 0x00AD56F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemFeet("sMagicEffectItemFeet", "ft");
// INIT PC1.2.1 0x009D9E80 XB1.2.1 ? PC1.2 0x009D9BA0 PC1.1 0x0099B110 PC1.0 0x00999990 XB1.0 ?.
// DEST PC1.2.1 0x00A174E0 XB1.2.1 ? PC1.2 0x00A17200 PC1.1 0x009EF720 PC1.0 0x009DE0D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B334A8 XB1.2.1 ? PC1.2 0x00B334A8 PC1.1 0x00AEB220 PC1.0 0x00AD56B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemLock("sMagicEffectItemLock", "Lock");
// INIT PC1.2.1 0x009D9EA0 XB1.2.1 ? PC1.2 0x009D9BC0 PC1.1 0x0099B130 PC1.0 0x009999B0 XB1.0 ?.
// DEST PC1.2.1 0x00A174F0 XB1.2.1 ? PC1.2 0x00A17210 PC1.1 0x009EF730 PC1.0 0x009DE0E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B334B0 XB1.2.1 ? PC1.2 0x00B334B0 PC1.1 0x00AEB1C4 PC1.0 0x00AD5654 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemCreateLock("sMagicEffectItemCreateLock", "Create");
// INIT PC1.2.1 0x009D9EC0 XB1.2.1 ? PC1.2 0x009D9BE0 PC1.1 0x0099B150 PC1.0 0x009999D0 XB1.0 ?.
// DEST PC1.2.1 0x00A17500 XB1.2.1 ? PC1.2 0x00A17220 PC1.1 0x009EF740 PC1.0 0x009DE0F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B334B8 XB1.2.1 ? PC1.2 0x00B334B8 PC1.1 0x00AEB230 PC1.0 0x00AD56C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemUpToLevel("sMagicEffectItemUpToLevel", "up to level");
// INIT PC1.2.1 0x009D9EE0 XB1.2.1 ? PC1.2 0x009D9C00 PC1.1 0x0099B170 PC1.0 0x009999F0 XB1.0 ?.
// DEST PC1.2.1 0x00A17510 XB1.2.1 ? PC1.2 0x00A17230 PC1.1 0x009EF750 PC1.0 0x009DE100 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B334C0 XB1.2.1 ? PC1.2 0x00B334C0 PC1.1 0x00AEB24C PC1.0 0x00AD56DC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemFortify("sMagicEffectItemFortify", "Fortify");
// INIT PC1.2.1 0x009D9F00 XB1.2.1 ? PC1.2 0x009D9C20 PC1.1 0x0099B190 PC1.0 0x00999A10 XB1.0 ?.
// DEST PC1.2.1 0x00A17520 XB1.2.1 ? PC1.2 0x00A17240 PC1.1 0x009EF760 PC1.0 0x009DE110 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B334C8 XB1.2.1 ? PC1.2 0x00B334C8 PC1.1 0x00AEB1D8 PC1.0 0x00AD5668 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemRestore("sMagicEffectItemRestore", "Restore");
// INIT PC1.2.1 0x009D9F20 XB1.2.1 ? PC1.2 0x009D9C40 PC1.1 0x0099B1B0 PC1.0 0x00999A30 XB1.0 ?.
// DEST PC1.2.1 0x00A17530 XB1.2.1 ? PC1.2 0x00A17250 PC1.1 0x009EF770 PC1.0 0x009DE120 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B334D0 XB1.2.1 ? PC1.2 0x00B334D0 PC1.1 0x00AEB1CC PC1.0 0x00AD565C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemDrain("sMagicEffectItemDrain", "Drain");
// INIT PC1.2.1 0x009D9F40 XB1.2.1 ? PC1.2 0x009D9C60 PC1.1 0x0099B1D0 PC1.0 0x00999A50 XB1.0 ?.
// DEST PC1.2.1 0x00A17540 XB1.2.1 ? PC1.2 0x00A17260 PC1.1 0x009EF780 PC1.0 0x009DE130 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B334D8 XB1.2.1 ? PC1.2 0x00B334D8 PC1.1 0x00AEB238 PC1.0 0x00AD56C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemDamage("sMagicEffectItemDamage", "Damage");
// INIT PC1.2.1 0x009D9F60 XB1.2.1 ? PC1.2 0x009D9C80 PC1.1 0x0099B1F0 PC1.0 0x00999A70 XB1.0 ?.
// DEST PC1.2.1 0x00A17550 XB1.2.1 ? PC1.2 0x00A17270 PC1.1 0x009EF790 PC1.0 0x009DE140 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B334E0 XB1.2.1 ? PC1.2 0x00B334E0 PC1.1 0x00AEB258 PC1.0 0x00AD56E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicEffectItemAbsorb("sMagicEffectItemAbsorb", "Absorb");
// INIT PC1.2.1 0x009D9F80 XB1.2.1 ? PC1.2 0x009D9CA0 PC1.1 0x0099B210 PC1.0 0x00999A90 XB1.0 ?.
// DEST PC1.2.1 0x00A17560 XB1.2.1 ? PC1.2 0x00A17280 PC1.1 0x009EF7A0 PC1.0 0x009DE150 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B334E8 XB1.2.1 ? PC1.2 0x00B334E8 PC1.1 0x00AEB274 PC1.0 0x00AD5704 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sMagicRangeStrike("sMagicRangeStrike", "Strike");

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00413A90 XB1.2.1 0x82126518 PC1.2 0x00413A90 PC1.1 0x004130D0 PC1.0 0x004132F0 XB1.0 ?.
void EffectItem::GetEffectName(char* apString)
{
    switch ((SInt32)data.iEffectID)
    {
    case MagicSystem::FORTIFY_SKILL:
    case MagicSystem::FORTIFY_ATTRIBUTE:
        {
            UInt32 uiAV = data.iActorValue;
            const char* pPrefix = sMagicEffectItemFortify.uValue.str;
            sprintf(apString, "%s %s", pPrefix, ActorValue::GetActorValueName((ActorValue::Index)uiAV));
        }
        break;
    case MagicSystem::RESTORE_ATTRIBUTE:
        {
            UInt32 uiAV = data.iActorValue;
            const char* pPrefix = sMagicEffectItemRestore.uValue.str;
            sprintf(apString, "%s %s", pPrefix, ActorValue::GetActorValueName((ActorValue::Index)uiAV));
        }
        break;
    case MagicSystem::DRAIN_SKILL:
    case MagicSystem::DRAIN_ATTRIBUTE:
        {
            UInt32 uiAV = data.iActorValue;
            const char* pPrefix = sMagicEffectItemDrain.uValue.str;
            sprintf(apString, "%s %s", pPrefix, ActorValue::GetActorValueName((ActorValue::Index)uiAV));
        }
        break;
    case MagicSystem::ABSORB_SKILL:
    case MagicSystem::ABSORB_ATTRIBUTE:
        {
            UInt32 uiAV = data.iActorValue;
            const char* pPrefix = sMagicEffectItemAbsorb.uValue.str;
            sprintf(apString, "%s %s", pPrefix, ActorValue::GetActorValueName((ActorValue::Index)uiAV));
        }
        break;
    case MagicSystem::DAMAGE_ATTRIBUTE:
        {
            UInt32 uiAV = data.iActorValue;
            const char* pPrefix = sMagicEffectItemDamage.uValue.str;
            sprintf(apString, "%s %s", pPrefix, ActorValue::GetActorValueName((ActorValue::Index)uiAV));
        }
        break;
    default:
        strcpy(apString, GetEffectName().m_data);
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00414790 XB1.2.1 0x82126380 PC1.2 0x00414760 PC1.1 0x00413E60 PC1.0 0x00414090 XB1.0 ?.
void EffectItem::Initialize(EffectSetting* apEffectSetting)
{
    pEffectSetting = apEffectSetting;
    data.iEffectID = (MagicSystem::EffectID)apEffectSetting->GetEffectID();
    data.iArea = 0;
    data.iDuration = 0;
    data.iMagnitude = 0;
    data.iActorValue = (ActorValue::Index)(this->pEffectSetting->IsFlagSetAny(0x1180000) ? this->pEffectSetting->GetAssociatedItemID() : 0x48);
    fRawCost = -1.0f;
    if (pEffectSetting->IsScriptEffect())
    {
        pScriptEffectData = new ScriptEffectItemData;
        SetEffectName(pEffectSetting->GetEffectName());
        SetMagicSchool(MagicSystem::MYSTICISM);
        SetScriptID(0);
        SetScriptEffectVisualsEffectID((MagicSystem::EffectID)0);
        SetHostile(false);
    }
    else
    {
        pScriptEffectData = 0;
    }
    if (pEffectSetting->IsFlagSet(EffectSetting::RANGE_SELF))
    {
        data.iRange = MagicSystem::SELF;
        this->fRawCost = -1.0f;
    }
    else if (pEffectSetting->IsFlagSet(EffectSetting::RANGE_TOUCH))
    {
        data.iRange = MagicSystem::TOUCH;
        fRawCost = -1.0f;
    }
    else if (pEffectSetting->IsFlagSet(EffectSetting::RANGE_TARGET))
    {
        data.iRange = MagicSystem::TARGET;
        fRawCost = -1.0f;
    }
    else
        throw std::invalid_argument("EffectID does not allow any Range setting!");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00413710 XB1.2.1 0x82125628 PC1.2 0x00413710 PC1.1 0x004135B0 PC1.0 0x004137C0 XB1.0 ?.
void EffectItem::SetEffect(EffectSetting* apEffectSetting)
{
    if (!pScriptEffectData && apEffectSetting->GetEffectID() == 'FFES')
    {
        pScriptEffectData = new ScriptEffectItemData;
        pScriptEffectData->cEffectName.Set(apEffectSetting->GetEffectName().String(), 0);
        pScriptEffectData->iMagicSchool = MagicSystem::ALTERATION;
        pScriptEffectData->iScriptID = 0;
        pScriptEffectData->iVisualsEffectID = (MagicSystem::EffectID)0;
    }
    if (pScriptEffectData && apEffectSetting->GetEffectID() != 'FFES')
    {
        delete pScriptEffectData;
        pScriptEffectData = 0;
    }
    pEffectSetting = apEffectSetting;
    data.iEffectID = (MagicSystem::EffectID)this->pEffectSetting->GetEffectID();
    fRawCost = -1.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void EffectItem::SetEffectID(MagicSystem::EffectID aeEffectID)
{
    pEffectSetting = EffectSettingCollection::GetEffectSetting((MagicSystem::EffectID)aeEffectID);
    EffectItem::SetEffect(this->pEffectSetting);
}

// Caches the base cost on first use.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00413810 XB1.2.1 0x82125750 PC1.2 0x00413810 PC1.1 0x00412980 PC1.0 0x00412BA0 XB1.0 ?.
float EffectItem::GetRawCost()
{
    if (fRawCost < 0.0f)
    {
        MagicSystem::Range eRange = data.iRange;
        SInt32 iMagnitude;
        if (pEffectSetting->IsFlagSet(EffectSetting::NO_MAGNITUDE))
            iMagnitude = 0;
        else
            iMagnitude = data.iMagnitude;
        SInt32 iDuration;
        if (pEffectSetting->IsFlagSet(EffectSetting::NO_DURATION))
            iDuration = 0;
        else
            iDuration = data.iDuration;
        SInt32 iArea;
        if (pEffectSetting->IsFlagSet(EffectSetting::NO_AREA) || !eRange)
            iArea = 0;
        else
            iArea = data.iArea;
        float fBaseCost = this->pEffectSetting->GetBaseCost();
        this->fRawCost = MagicFormulas::GetMagicEffectCost(fBaseCost, iArea, iDuration, iMagnitude, eRange == MagicSystem::TARGET);
    }
    return fRawCost;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004139F0 XB1.2.1 0x82126478 PC1.2 0x004139F0 PC1.1 0x00413030 PC1.0 0x00413250 XB1.0 ?.
BSStringT<char> EffectItem::GetEffectName() const
{
    return pScriptEffectData ? pScriptEffectData->cEffectName : pEffectSetting->GetEffectName();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00413130 XB1.2.1 0x82125A50 PC1.2 0x00413130 PC1.1 0x00412DB0 PC1.0 0x00412FD0 XB1.0 ?.
bool EffectItem::Load(TESFile* apFile, const char* apSpellName)
{
    bool bisValidCharacter = false;
    apFile->NextChunk();
    if (apFile->GetTESChunk() == 'TIFE')
    {
        memset(&data, 0, sizeof(data));
        apFile->GetChunkData(&data, sizeof(data));
        pEffectSetting = EffectSettingCollection::GetEffectSetting(GetEffectID());
        if (!this->pEffectSetting)
        {
            Warning("Unknown EffectSetting '%d' encountered when loading EffectItem in spell '%s'", data.iEffectID,
                apSpellName ? apSpellName : "{unknown}");
            bisValidCharacter = true;
        }
        else
        {
            if (pEffectSetting->IsActorValueUsed() && pEffectSetting->IsFlagSet(EffectSetting::FIXED_ACTOR_VALUE))
                data.iActorValue = (ActorValue::Index)pEffectSetting->GetAssociatedItemID();
            if (pEffectSetting->GetEffectID() == 'FFES')
            {
                apFile->NextChunk();
                if (apFile->GetTESChunk() == 'TICS')
                {
                    if (!pScriptEffectData)
                        pScriptEffectData = new ScriptEffectItemData;
                    if (pScriptEffectData)
                    {
                        UInt32 auiData[4];
                        memset(auiData, 0, sizeof(auiData));
                        apFile->GetChunkData(auiData, 0x10);
                        pScriptEffectData->iMagicSchool = (MagicSystem::School)auiData[1];
                        pScriptEffectData->iScriptID = auiData[0];
                        pScriptEffectData->iVisualsEffectID = (MagicSystem::EffectID)auiData[2];
                        pScriptEffectData->bHostile = *(bool*)&auiData[3];
                        TESForm::AddCompileIndex(pScriptEffectData->iScriptID, apFile);
                        if (pScriptEffectData->iVisualsEffectID && !EffectSettingCollection::GetEffectSetting(pScriptEffectData->iVisualsEffectID))
                            pScriptEffectData->iVisualsEffectID = (MagicSystem::EffectID)0;
                        apFile->NextChunk();
                        if (apFile->GetTESChunk() == 'LLUF')
                        {
                            UInt32 isize = apFile->GetChunkSize() + 1;
                            char* pmessage = (char*)_alloca(isize);
                            memset(pmessage, 0, isize);
                            apFile->GetChunkData(pmessage, 0);
                            pScriptEffectData->cEffectName.Set(pmessage, 0);
                        }
                    }
                    else
                        Warning("Unable to allocate Script Effect Data in spell '%s'", apSpellName ? apSpellName : "{unknown}");
                    bisValidCharacter = true;
                }
            }
            else
                bisValidCharacter = true;
        }
    }
    return bisValidCharacter;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00413960 XB1.2.1 ? PC1.2 0x00413960 PC1.1 0x00412FB0 PC1.0 0x004131D0 XB1.0 ?.
void EffectItem::SetEffectName(BSStringT<char> asName)
{
    if (pScriptEffectData && pScriptEffectData->cEffectName.CompareI(asName.m_data))
        pScriptEffectData->cEffectName.Set(asName.m_data, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00413FC0 XB1.2.1 0x82125D10 PC1.2 0x00413FC0 PC1.1 0x00413B70 PC1.0 0x00413D80 XB1.0 ?.
void EffectItem::Copy(EffectItem* apCopy)
{
    pEffectSetting = apCopy->pEffectSetting;
    SetEffectID(apCopy->data.iEffectID);
    SetRange(apCopy->data.iRange);
    SInt32 iMagnitude = apCopy->pEffectSetting->IsFlagSet(EffectSetting::NO_MAGNITUDE) ? 0 : apCopy->data.iMagnitude;
    if (!this->pEffectSetting->IsFlagSet(EffectSetting::NO_MAGNITUDE) && iMagnitude >= 0)
    {
        data.iMagnitude = iMagnitude;
        fRawCost = -1.0f;
    }
    SInt32 iArea = (!apCopy->pEffectSetting->IsFlagSet(EffectSetting::NO_AREA) && apCopy->data.iRange != 0) ? apCopy->data.iArea : 0;
    if (!pEffectSetting->IsFlagSet(EffectSetting::NO_AREA) && data.iRange != 0 && iArea >= 0)
    {
        data.iArea = iArea;
        this->fRawCost = -1.0f;
    }
    SInt32 iDuration = apCopy->pEffectSetting->IsFlagSet(EffectSetting::NO_DURATION) ? 0 : apCopy->data.iDuration;
    if (!pEffectSetting->IsFlagSet(EffectSetting::NO_DURATION) && iDuration >= 0)
    {
        data.iDuration = iDuration;
        fRawCost = -1.0f;
    }
    data.iActorValue = apCopy->data.iActorValue;
    if (pScriptEffectData)
    {
        delete pScriptEffectData;
        pScriptEffectData = 0;
    }
    if (apCopy->pEffectSetting->IsScriptEffect() && apCopy->pScriptEffectData)
    {
        pScriptEffectData = new ScriptEffectItemData;
        SetScriptID(apCopy->GetScriptID());
        SetEffectName(apCopy->GetEffectName());
        MagicSystem::School eSchool = apCopy->pScriptEffectData ? apCopy->pScriptEffectData->iMagicSchool : apCopy->pEffectSetting->GetMagicSchool();
        SetMagicSchool(eSchool);
        SetScriptEffectVisualsEffectID(apCopy->GetScriptEffectVisualsEffectID());
        SetHostile(apCopy->pScriptEffectData ? apCopy->pScriptEffectData->bHostile : apCopy->pEffectSetting->IsFlagSet(EffectSetting::HOSTILE));
    }
    fRawCost = -1.0f;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004149D0 XB1.2.1 0x82573920 PC1.2 0x004149A0 PC1.1 0x00414070 PC1.0 0x004142A0 XB1.0 ?.
EffectItem::EffectItem(EffectSetting* apEffectSetting)
{
    Initialize(apEffectSetting);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00414190 XB1.2.1 0x82125F90 PC1.2 0x00414190 PC1.1 0x004136A0 PC1.0 0x004138B0 XB1.0 ?.
bool EffectItem::Compare(EffectItem* apCompare)
{
    bool bresult = apCompare->GetEffectID() != GetEffectID()
        || apCompare->GetMagnitude() != GetMagnitude()
        || apCompare->GetArea() != GetArea()
        || apCompare->GetDuration() != GetDuration()
        || apCompare->GetRange() != GetRange()
        || apCompare->GetActorValueIndex() != GetActorValueIndex()
        || apCompare->IsScriptEffect() != IsScriptEffect();
    if (!bresult && IsScriptEffect())
    {
        bresult = apCompare->GetScriptID() != GetScriptID()
            || apCompare->GetMagicSchool() != GetMagicSchool()
            || apCompare->GetEffectName().Compare(GetEffectName().m_data, true)
            || apCompare->IsHostile() != IsHostile()
            || apCompare->GetScriptEffectVisualsEffectID() != GetScriptEffectVisualsEffectID();
    }
    return bresult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00413470 XB1.2.1 ? PC1.2 0x00413470 PC1.1 0x00412840 PC1.0 0x00412A60 XB1.0 ?.
bool EffectItem::IsHostile()
{
    if (pScriptEffectData)
        return pScriptEffectData->bHostile;
    return pEffectSetting->IsFlagSet(EffectSetting::HOSTILE);
}

// GLOBAL PC1.2.1 0x00B03E1C XB1.2.1 ? PC1.2 0x00B03E1C PC1.1 0x00AC5A2C PC1.0 0x00AB0434 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection>* pLockLevelNames[6];
extern SettingT<GameSettingCollection> sMagicEffectItemCreateLock;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00413BE0 XB1.2.1 0x821251F8 PC1.2 0x00413BE0 PC1.1 0x004131F0 PC1.0 0x00413400 XB1.0 ?.
BSStringT<char> EffectItem::GetEffectString(MagicSystem::SpellType aeSpellType, float afEffectiveness, bool abWornEnchantment, bool abPoisonPotion, bool abWeaponEnchantment)
{
    BSStringT<char> resultString;
    char tempString[100];
    resultString.Free();
    if (GetEffectSetting()->IsActorValueUsed() && !GetEffectSetting()->IsFlagSet(EffectSetting::FIXED_ACTOR_VALUE))
    {
        if (!GetEffectSetting()->IsFlagSet(EffectSetting::USE_ASSOCIATED_ATTR) && !GetEffectSetting()->IsFlagSet(EffectSetting::USE_ASSOCIATED_SKILL))
        {
            sprintf(tempString, "%s %s", GetEffectName().String(), ActorValue::GetActorValueName((ActorValue::Index)data.iActorValue));
            resultString.Set(tempString, 0);
        }
        else
        {
            GetEffectName(tempString);
            resultString.Set(tempString, 0);
        }
    }
    else if (data.iEffectID == 'KCOL')
        resultString.Set(sMagicEffectItemCreateLock.uValue.str, 0);
    else
        resultString = GetEffectName();
    if (aeSpellType != MagicSystem::WORTCRAFT)
    {
    if (!GetEffectSetting()->IsFlagSet(EffectSetting::NO_MAGNITUDE) && GetMagnitude())
    {
        SInt32 imag = GetMagnitude();
        if (data.iEffectID == 'NEPO' || data.iEffectID == 'KCOL')
        {
            LOCK_LEVEL elockLevel = REFR_LOCK::NumericValueToEnum(imag);
            Setting* pLevel = pLockLevelNames[elockLevel];
            sprintf(tempString, " %s %s", pLevel ? pLevel->uValue.str : 0, sMagicEffectItemLock.uValue.str);
        }
        else if (GetEffectSetting()->IsFlagSet(EffectSetting::MAGNITUDE_PERCENT))
            sprintf(tempString, " %d %s", imag, sMagicEffectItemPercent.uValue.str);
        else if (GetEffectSetting()->IsFlagSet(EffectSetting::MAGNITUDE_LEVEL))
            sprintf(tempString, " %s %d", sMagicEffectItemUpToLevel.uValue.str, (SInt32)(imag * *fMagicLevelMagnitudeMult.GetFloatPtr()));
        else if (GetEffectSetting()->IsFlagSet(EffectSetting::MAGNITUDE_FEET))
            sprintf(tempString, " %d %s", imag, sMagicEffectItemFeet.uValue.str);
        else
            sprintf(tempString, " %d %s", imag, imag == 1 ? sMagicEffectItemPointsSingular.uValue.str : sMagicEffectItemPointsPlural.uValue.str);
        resultString.operator+=(tempString);
    }
    if (aeSpellType != MagicSystem::DISEASE)
    {
    if (!GetEffectSetting()->IsFlagSet(EffectSetting::NO_AREA) && GetArea() > 0)
    {
        sprintf(tempString, " %s %d %s", sMagicEffectItemIn.uValue.str, GetArea(), sMagicEffectItemFeet.uValue.str);
        resultString.operator+=(tempString);
    }
    if (!GetEffectSetting()->IsFlagSet(EffectSetting::NO_DURATION) && GetDuration() > 0 && !abWornEnchantment)
    {
        SInt32 idur = GetDuration();
        sprintf(tempString, " %s %d %s", sMagicEffectItemFor.uValue.str, idur, idur == 1 ? sMagicEffectItemSecondsSingular.uValue.str : sMagicEffectItemSecondsPlural.uValue.str);
        resultString.operator+=(tempString);
    }
    if (!abPoisonPotion)
    {
        if (abWeaponEnchantment)
            sprintf(tempString, " %s %s", sMagicEffectItemOn.uValue.str, sMagicRangeStrike.uValue.str);
        else
            sprintf(tempString, " %s %s", sMagicEffectItemOn.uValue.str, MagicSystem::GetMagicRangeName(data.iRange));
        resultString.operator+=(tempString);
    }
    }
    }
    return resultString;
}



// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00413890 XB1.2.1 0x82125800 PC1.2 0x00413890 PC1.1 0x004129F0 PC1.0 0x00412C10 XB1.0 ?.
float EffectItem::GetCost(Actor* apActor)
{
    float fcost = GetRawCost();
    if (apActor)
        fcost = MagicFormulas::AdjustMagicSpellCost(fcost, apActor->GetActorValue((ActorValue::Index)(MagicSystem::MagicSchoolToSkill(GetMagicSchool()))), apActor->GetActorValue(ActorValue::LUCK));
    fcost = FloatFloor(fcost);
    return fcost > 1.0f ? fcost : 1.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00412F20 XB1.2.1 ? PC1.2 0x00412F20 PC1.1 0x00412640 PC1.0 0x00412840 XB1.0 ?.
MagicSystem::School EffectItem::GetMagicSchool()
{
    if (pScriptEffectData)
        return (MagicSystem::School)pScriptEffectData->iMagicSchool;
    return (MagicSystem::School)pEffectSetting->GetMagicSchool();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004145D0 XB1.2.1 0x821250F0 PC1.2 0x004145A0 PC1.1 0x00413AD0 PC1.0 0x00413CE0 XB1.0 ?.
BSStringT<char> EffectItem::GetEffectString(MagicItem* apSpell, float afEffectiveness)
{
    bool bisWornEnchantment;
    bool bisWeaponEnchantment;
    EnchantmentItem* pench = dynamic_cast<EnchantmentItem*>(apSpell);
    if (pench)
    {
        bisWornEnchantment = pench->data.eCastingType == MagicSystem::CONSTANT_EFFECT;
        bisWeaponEnchantment = pench->data.eCastingType == MagicSystem::WHEN_STRIKES;
    }
    else
    {
        bisWornEnchantment = false;
        bisWeaponEnchantment = false;
    }
    bool bPoisonPotion = apSpell->GetSpellType() == MagicSystem::POTION && apSpell->CanBePoison();
    return GetEffectString(apSpell->GetSpellType(), afEffectiveness, bisWornEnchantment, bPoisonPotion, bisWeaponEnchantment);
}

// FUNCTION PC1.2.1 0x00414680 XB1.2.1 0x82158EC8 PC1.2 0x00414650 PC1.1 0x00413D60 PC1.0 0x00413F70 XB1.0 ?.
#ifndef VIBLIVION
template std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string(const std::string&);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x00414420 XB1.2.1 0x82158848 PC1.2 0x004143F0 PC1.1 0x004138D0 PC1.0 0x00413AE0 XB1.0 ?.
#ifndef VIBLIVION
template std::string& std::string::assign(const std::string&, size_t, size_t);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x00414500 XB1.2.1 0x82158FE8 PC1.2 0x004144D0 PC1.1 0x004139C0 PC1.0 0x00413BD0 XB1.0 ?.
#ifndef VIBLIVION
template std::string& std::string::assign(const char*, size_t);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x004146B0 XB1.2.1 ? PC1.2 0x00414680 PC1.1 0x00413D90 PC1.0 0x00413FA0 XB1.0 ?.
#ifndef VIBLIVION
template std::string& std::string::assign(const char*);
#endif

// FUNCTION PC1.2.1 0x004143E0 XB1.2.1 ? PC1.2 0x0043CB30 PC1.1 0x004721E0 PC1.0 0x008B0480 XB1.0 ?.

// INIT PC1.2.1 0x009D9FA0 XB1.2.1 ? PC1.2 0x009D9CC0 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A17570 XB1.2.1 ? PC1.2 0x00A17290 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0340C XB1.2.1 ? PC1.2 0x00B0340C PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bCheckIDsOnInit("bCheckIDsOnInit:General", 0);

// FUNCTION PC1.2.1 0x00412CF0 XB1.2.1 ? PC1.2 0x00412D80 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00412D00 XB1.2.1 0x825A1DF8 PC1.2 0x00412D90 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x00412ED0 XB1.2.1 ? PC1.2 0x00412ED0 PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 0x00414980 XB1.2.1 ? PC1.2 0x00414950 PC1.1 0x00414020 PC1.0 0x00414250 XB1.0 ?.

// FUNCTION PC1.2.1 0x00414900 XB1.2.1 ? PC1.2 0x004148D0 PC1.1 0x00413FB0 PC1.0 0x004141E0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004146E0 XB1.2.1 0x82158E60 PC1.2 0x004146B0 PC1.1 0x00413DC0 PC1.0 0x00413FD0 XB1.0 ?.

// Name src: inferred.
// FUNCTION PC1.2.1 0x00412DC0 XB1.2.1 ? PC1.2 0x00412DC0 PC1.1 0x00412570 PC1.0 0x00412770 XB1.0 ?.
char* AppendStringToBuffer(char* pcDestination, const char* pcSource)
{
    return strcat(pcDestination, pcSource);
}

// FUNCTION PC1.2.1 0x00414750 XB1.2.1 0x82158F78 PC1.2 0x00414720 PC1.1 0x00413E20 PC1.0 0x00414050 XB1.0 ?.
#ifndef VIBLIVION
template std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string(const char*);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x00412E70 XB1.2.1 ? PC1.2 0x00412E70 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifndef VIBLIVION
template char* std::_Allocate<char>(size_t, char*);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x004134E0 XB1.2.1 0x82158940 PC1.2 0x004134E0 PC1.1 0x00412B40 PC1.0 0x00412DC0 XB1.0 ?.
#ifndef VIBLIVION
template std::string& std::string::erase(size_t, size_t);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x00413570 XB1.2.1 0x82158CD8 PC1.2 0x00413570 PC1.1 0x00412BC0 PC1.0 0x00412D60 XB1.0 ?.
#ifndef VIBLIVION
template void std::string::_Tidy(bool, size_t);
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x004135C0 XB1.2.1 ? PC1.2 0x004135C0 PC1.1 0x00412C20 PC1.0 0x00412E40 XB1.0 ?.
#ifndef VIBLIVION
template void std::string::_Copy(size_t, size_t);
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void EffectItem::SetHostile(bool abHostile)
{
    if (pScriptEffectData) pScriptEffectData->bHostile = abHostile;
}

// FUNCTION PC1.2.1 0x00413BB0 XB1.2.1 ? PC1.2 0x00413BB0 PC1.1 0x00413AB0 PC1.0 0x00413CC0 XB1.0 ?.
EffectItem::~EffectItem()
{
    delete pScriptEffectData;
}
