// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESParameters.cpp).
#include "BSHavok/bhkCharacterController.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
// OBSE's commands extend the function table past the game's own
#define SCRIPT_FUNCTION_AT(i) (*OBSEHooks::ConditionFunction(i))
#define SCRIPT_FUNCTION_TOTAL OBSEHooks::ConditionFunctionCount()
#else
#define SCRIPT_FUNCTION_AT(i) SCRIPT_FUNCTION_AT(i)
#define SCRIPT_FUNCTION_TOTAL SCRIPT_FUNCTION_COUNT
#endif
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShared/BSXFlags.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SourceTextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <mbstring.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/PersuasionMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/GridCell.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/MapMarkerData.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Sky/Atmosphere.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TES.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include <time.h>
#include "TESShared/TESScriptShared.h"

// Resolves the parameters of a condition after loading: form IDs become forms (magic items checked), and script
// variable parameters are checked against the script of the previous parameter (compiled state on the first pass,
// variable existence on the second). Warns with the owner's description on failures.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0056B2E0 XB1.2.1 0x822C4B48 PC1.2 0x0056B260 PC1.1 0x0055EA10 PC1.0 0x0055F060 XB1.0 ?.
void TESParameters::InitItem(TESForm* apOwner, FUNCTION_DATA* apFuncData, bool bOldVariableData)
{
    if (!apOwner || !apFuncData)
        return;
    UInt32 uiCount = GetParamCount(apFuncData->iFunction);
    TESFile* pownerFile = apOwner->GetFile(-1);
    for (UInt32 i = 0; i < uiCount; i++)
    {
        if (GetParamIsTESForm(apFuncData->iFunction, i))
        {
            UInt32 formID = (UInt32)(uintptr_t)((TESForm**)apFuncData->pParam)[i];
            if (!formID)
                continue;
            TESForm::AddCompileIndex(formID, pownerFile);
            TESForm* pForm = TESForm::GetFormByNumericID(formID);
            ((TESForm**)apFuncData->pParam)[i] = pForm;
            if (!pForm)
            {
                BSStringT<char> ownerstring;
                apOwner->GetFormDetailedString(ownerstring);
                Warning("Unable to find Function Info TESForm (%08X) in TESConditionItem Parameter Init for %s.",
                    formID, ownerstring.String());
                continue;
            }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: a magic item parameter must resolve to a magic item.
            if (g_akScriptParamTypes[SCRIPT_FUNCTION_AT(apFuncData->iFunction).pParameters[i].eParamType].uiFormType == 0xB)
            {
                MagicItem* pMagic = dynamic_cast<MagicItem*>(pForm);
                ((TESForm**)apFuncData->pParam)[i] = (TESForm*)pMagic;
                if (!pMagic)
                {
                    BSStringT<char> ownerstring;
                    apOwner->GetFormDetailedString(ownerstring);
                    Warning("Unable to find Function Info MagicItem in TESConditionItem Parameter Init for %s.",
                        formID, ownerstring.String());
                }
            }
#endif
            continue;
        }
        if (!GetParamIsScriptVariable(apFuncData->iFunction, i))
            continue;
        if (bOldVariableData)
        {
            if (i <= 0)
                continue;
            Script* pScript = TESParameters::GetScriptFromParam(i - 1, apFuncData);
            if (pScript)
            {
                UInt32 uiID = pScript->ConvertIndexToID((UInt32)(uintptr_t)((TESForm**)apFuncData->pParam)[i]);
                if (!uiID)
                {
                    BSStringT<char> ownerstring;
                    apOwner->GetFormDetailedString(ownerstring);
                    Warning("TESConditionItem Parameter for %s contains unconverted script variable data -- unable to "
                        "change because script '%s' is uncompiled.", ownerstring.String(), pScript->GetFormEditorID());
                }
            }
        }
        if (i > 0 && !bOldVariableData)
        {
            Script* pScript = TESParameters::GetScriptFromParam(i - 1, apFuncData);
            if (pScript && !pScript->GetVariableName((UInt32)(uintptr_t)((TESForm**)apFuncData->pParam)[i]))
            {
                BSStringT<char> ownerstring;
                apOwner->GetFormDetailedString(ownerstring);
                Warning("Unable to find variableID %d on script '%s' in TESConditionItem Parameter Init for %s.",
                    (UInt32)(uintptr_t)((TESForm**)apFuncData->pParam)[i], pScript->GetFormEditorID(), ownerstring.String());
            }
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056B170 XB1.2.1 ? PC1.2 0x0056B0F0 PC1.1 0x0055E8C0 PC1.0 0x0055EF10 XB1.0 ?.
UInt32 TESParameters::GetParamCount(UInt32 aiFunction)
{
    UInt32 iretval = 0;
    if (aiFunction < SCRIPT_FUNCTION_TOTAL)
        iretval = SCRIPT_FUNCTION_AT(aiFunction).sParamCount;
    return iretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0056B190 XB1.2.1 ? PC1.2 0x0056B110 PC1.1 0x0055E8E0 PC1.0 0x0055EF30 XB1.0 ?.
bool TESParameters::GetParamIsTESForm(UInt32 aiFunction, UInt32 aiParam)
{
    bool bResult = false;
    if (aiParam < GetParamCount(aiFunction))
        bResult = g_akScriptParamTypes[SCRIPT_FUNCTION_AT(aiFunction).pParameters[aiParam].eParamType].bIsForm;
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESParameters::GetParamIsScriptVariable(UInt32 aiFunction, UInt32 aiParam)
{
    return aiParam < GetParamCount(aiFunction) && SCRIPT_FUNCTION_AT(aiFunction).pParameters[aiParam].eParamType == SCRIPT_PARAM_SCRIPT_VAR;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0056B1D0 XB1.2.1 ? PC1.2 0x0056B150 PC1.1 0x0055E920 PC1.0 0x0055EF70 XB1.0 ?.
bool TESParameters::GetParamIsReference(UInt32 aiFunction, UInt32 aiParam)
{
    bool bretval = false;
    if (aiParam < GetParamCount(aiFunction))
    {
        switch (SCRIPT_FUNCTION_AT(aiFunction).pParameters[aiParam].eParamType)
        {
        case SCRIPT_PARAM_OBJECTREF:
        case SCRIPT_PARAM_ACTOR:
            bretval = true;
        }
    }
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0056B220 XB1.2.1 0x822C4F80 PC1.2 0x0056B1A0 PC1.1 0x0055E960 PC1.0 0x0055EFB0 XB1.0 ?.
Script* TESParameters::GetScriptFromParam(UInt32 aiParam, FUNCTION_DATA* apFuncData)
{
    Script* pResult = 0;
    UInt32 uiOpcode = apFuncData->iFunction;
    if (aiParam < GetParamCount(uiOpcode))
    {
        UInt32 uiType = SCRIPT_FUNCTION_AT(uiOpcode).pParameters[aiParam].eParamType;
        if (g_akScriptParamTypes[uiType].bIsForm)
        {
            TESForm* pform = (TESForm*)apFuncData->pParam[aiParam];
            TESScriptableForm* pscriptableform = dynamic_cast<TESScriptableForm*>(pform);
            if (pscriptableform)
                pResult = pscriptableform->GetFormScript();
            else
            {
                TESObjectREFR* pRef = dynamic_cast<TESObjectREFR*>(pform);
                if (pRef)
                {
                    TESForm* pBase = pRef->GetObjectReference();
                    pscriptableform = dynamic_cast<TESScriptableForm*>(pBase);
                    pResult = pscriptableform ? pscriptableform->GetFormScript() : 0;
                }
            }
        }
    }
    return pResult;
}
