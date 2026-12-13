// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESScript.cpp).
#include "BSHavok/bhkAvoidBox.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/HDRShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SkyShader.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SourceTextureData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/EnchantmentMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/PersuasionMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SpellMakingMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/MoviePlayer.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdarg.h>
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/IOManager.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/MapMarkerData.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Sky/Atmosphere.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "TESShared/TESConditionItem.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Oblivion/AI/LowProcess.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESScriptShared.h"
#include "TESShared/Expression.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif

// Runs the script of a reference when it has no pending events.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F9EC0 XB1.2.1 0x822426E8 PC1.2 0x004F9F50 PC1.1 0x004EFAE0 PC1.0 0x004EFFC0 XB1.0 ?.
void Script::InitActionList(TESObjectREFR* ownerObject, ExtraDataList* apExtra)
{
    if (apExtra && apExtra->GetScriptLocals())
    {
        ScriptLocals* locals = apExtra->GetScriptLocals();
        if (!locals->m_pActionList)
            ScriptRunManager::Instance()->InitActionList(locals->m_pMasterScript, ownerObject, locals);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F9FB0 XB1.2.1 ? PC1.2 0x004FA040 PC1.1 0x004EFBD0 PC1.0 0x004F00B0 XB1.0 ?.
void Script::PutNumericIDInDouble(const UInt32& aiID, double& adVal)
{
    *(UInt32*)&adVal = aiID;
}

// Reference variables keep the form ID in the low dword of the double.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F9FC0 XB1.2.1 ? PC1.2 0x004FA050 PC1.1 0x004EFBE0 PC1.0 0x004F00C0 XB1.0 ?.
void Script::GetNumericIDFromDouble(UInt32& aiID, const double& adVal)
{
    aiID = *(UInt32*)&adVal;
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E39C0 XB1.2.1 0x829E52F0 PC1.2 0x009E36E0 PC1.1 0x009AF130 PC1.0 0x009A3030 XB1.0 ?.
// DEST PC1.2.1 0x00A1C0A0 XB1.2.1 0x82A19698 PC1.2 0x00A1BDC0 PC1.1 0x009F20D0 PC1.0 0x009E0A50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09E28 XB1.2.1 ? PC1.2 0x00B09E28 PC1.1 0x00AF3F84 PC1.0 0x00ADB8F4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fQuestScriptDelayTime("fQuestScriptDelayTime:MAIN", 5.0f);

// GLOBAL PC1.2.1 0x00B361AC XB1.2.1 0x82AF147E PC1.2 0x00B361AC PC1.1 0x00AF3F24 PC1.0 0x00ADB894 XB1.0 ?. Name src: OR PDB
bool Script::m_bSystemOutput;

// FUNCTION PC1.2.1 0x004FCA10 XB1.2.1 0x82241358 PC1.2 0x004FCB60 PC1.1 0x004F2530 PC1.0 0x004F2A00 XB1.0 ?.

// References queued for script processing.

// GLOBAL PC1.2.1 0x00B361B0 XB1.2.1 ? PC1.2 0x00B361B0 PC1.1 0x00AF3F28 PC1.0 0x00ADB898 XB1.0 ?. Name src: OR PDB
Script* Script::pLastRefSearchScript;

// GLOBAL PC1.2.1 0x00B09E28 XB1.2.1 ? PC1.2 0x00B09E28 PC1.1 0x00AF3F84 PC1.0 0x00ADB8F4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fQuestScriptDelayTime;

// FUNCTION PC1.2.1 0x004F9DB0 XB1.2.1 ? PC1.2 0x004F9E40 PC1.1 0x004EF950 PC1.0 0x004EFE30 XB1.0 ?.
ScriptLocals::ScriptLocals()
{
    memset(this, 0, sizeof(*this));
    m_pMasterScript = 0;
    m_pScriptEffectData = 0;
}

// FUNCTION PC1.2.1 0x004FB4E0 XB1.2.1 0x82136D80 PC1.2 0x004FB630 PC1.1 0x004F1500 PC1.0 0x004F19E0 XB1.0 ?.
ScriptLocals::~ScriptLocals()
{
    ClearActionList();
    ClearVariableList();
    void* vars = m_pScriptEffectData;
    if (vars)
        delete vars;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004FA780 XB1.2.1 0x82241F48 PC1.2 0x004FA830 PC1.1 0x004F0850 PC1.0 0x004F0CE0 XB1.0 ?.
void Script::CopyVariableList(BSSimpleList<ScriptVariable*>* pCopyFromList, BSSimpleList<ScriptVariable*>* pCopyToList, Script* apOwner)
{
    if (!pCopyToList)
        return;
    for (BSSimpleList<ScriptVariable*>* pIter = pCopyFromList; pIter; pIter = pIter->m_pkNext)
    {
        if (pIter->IsEmpty())
            break;
        pCopyToList->Append(new ScriptVariable(pIter->m_item));
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004FA020 XB1.2.1 0x82240698 PC1.2 0x004FA0D0 PC1.1 0x004EFC90 PC1.0 0x004F0120 XB1.0 ?.
void ScriptLocals::ClearActionList()
{
    if (!m_pActionList)
        return;
    while (m_pActionList->GetItem())
    {
        ACTION_OBJECT* used = m_pActionList->m_item;
        m_pActionList->RemoveHead();
        delete used;
    }
    delete m_pActionList;
    m_pActionList = 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004FA080 XB1.2.1 0x82240748 PC1.2 0x004FA130 PC1.1 0x004EFCF0 PC1.0 0x004F0180 XB1.0 ?.
void ScriptLocals::ClearVariableList()
{
    if (!m_pLocalList)
        return;
    while (m_pLocalList->GetItem())
    {
        SCRIPT_LOCAL* local = m_pLocalList->m_item;
        m_pLocalList->RemoveHead();
        delete local;
    }
    delete m_pLocalList;
    m_pLocalList = 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004FB510 XB1.2.1 0x8246CEF0 PC1.2 0x004FB660 PC1.1 0x004F1530 PC1.0 0x004F1A10 XB1.0 ?.
void ScriptLocals::AddActionObject(TESForm* apActionForm)
{
    if (!m_pActionList)
        m_pActionList = new BSSimpleList<ACTION_OBJECT*>();
    BSSimpleList<ACTION_OBJECT*>* pNode = m_pActionList;
    while (pNode && pNode->m_item)
    {
        if (pNode->m_item->pForm == apActionForm)
            return;
        pNode = pNode->m_pkNext;
    }
    ACTION_OBJECT* action = new ACTION_OBJECT;
    action->pForm = apActionForm;
    action->iFlags = 0;
    m_pActionList->AddHead(action);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FA0E0 XB1.2.1 ? PC1.2 0x004FA190 PC1.1 0x004EFD50 PC1.0 0x004F01E0 XB1.0 ?.
void ScriptLocals::ClearActionFlags()
{
    BSSimpleList<ACTION_OBJECT*>* pList = m_pActionList;
    while (pList && pList->GetItem())
    {
        ACTION_OBJECT* event = pList->GetItem();
        pList = pList->m_pkNext;
        event->iFlags = 0;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004FA1B0 XB1.2.1 ? PC1.2 0x004FA260 PC1.1 0x004EFF60 PC1.0 0x004F03F0 XB1.0 ?.
bool ScriptLocals::IsReferenceVariable(UInt32 auiID)
{
    if (!m_pMasterScript)
        return false;
    for (BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* plist = m_pMasterScript->GetReferencedObjectList(); plist && plist->m_item; plist = plist->m_pkNext)
    {
        if (((SCRIPT_REFERENCED_OBJECT*)plist->m_item)->uiVariableID == auiID)
            return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FA1E0 XB1.2.1 0x82240A78 PC1.2 0x004FA290 PC1.1 0x004EFF90 PC1.0 0x004F0420 XB1.0 ?.
UInt16 ScriptLocals::GetSaveSize()
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize = 6;
    isize += 2;
    for (BSSimpleList<SCRIPT_LOCAL*>* plocals = (BSSimpleList<SCRIPT_LOCAL*>*)m_pLocalList; plocals; plocals = plocals->m_pkNext)
    {
        SCRIPT_LOCAL* plocal = plocals->m_item;
        if (!plocal || plocal->fValue == 0.0)
            continue;
        bool isRef = false;
        if (m_pMasterScript)
        {
            for (BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* ref = m_pMasterScript->GetReferencedObjectList(); ref && ref->GetItem(); ref = ref->m_pkNext)
            {
                SCRIPT_REFERENCED_OBJECT* refVar = (SCRIPT_REFERENCED_OBJECT*)ref->m_item;
                if (refVar->uiVariableID == plocal->uiID)
                {
                    isRef = true;
                    break;
                }
            }
        }
        if (isRef)
            isize += 8;
        else
            isize += 12;
    }
    isize += 1;
    if (m_pScriptEffectData)
        isize += 8;
    LOG_SAVE_SIZE(isize, 0x25E, "..\\TES Shared\\TESScript.cpp");
    return isize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FA2D0 XB1.2.1 ? PC1.2 0x004FA380 PC1.1 0x004F0080 PC1.0 0x004F0510 XB1.0 ?.
void ScriptLocals::SaveGame()
{
    SAVE_BLOCK_BEGIN_LOG();
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    for (BSSimpleList<SCRIPT_LOCAL*>* plocals = (BSSimpleList<SCRIPT_LOCAL*>*)m_pLocalList; plocals; plocals = plocals->m_pkNext)
    {
        SCRIPT_LOCAL* plocal = plocals->m_item;
        if (!plocal || plocal->fValue == 0.0)
            continue;
        bool bSaved = false;
        if (m_pMasterScript)
        {
            for (BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* ref = m_pMasterScript->GetReferencedObjectList(); ref && ref->m_item; ref = ref->m_pkNext)
            {
                SCRIPT_REFERENCED_OBJECT* refVar = (SCRIPT_REFERENCED_OBJECT*)ref->m_item;
                if (refVar->uiVariableID == plocal->uiID)
                {
                    UInt32 irefID;
                    Script::GetNumericIDFromDouble(irefID, plocal->fValue);
                    UInt32 ivarID = plocal->uiID | 0xF0000000;
                    pSaveLoadGame->SaveGameData(&ivarID, 4);
                    pSaveLoadGame->SaveNumericID(&irefID, 4);
                    bSaved = true;
                    break;
                }
            }
        }
        if (!bSaved)
        {
            pSaveLoadGame->SaveGameData(&plocal->uiID, 4);
            pSaveLoadGame->SaveGameData(&plocal->fValue, 8);
        }
        ++icount;
    }
    *pcount = (UInt16)icount;
    bool bhasScriptEffectData = false;
    if (m_pScriptEffectData)
        bhasScriptEffectData = true;
    pSaveLoadGame->SaveGameData(&bhasScriptEffectData, 1);
    if (bhasScriptEffectData)
        pSaveLoadGame->SaveGameData(m_pScriptEffectData, 8);
    SAVE_BLOCK_END(0x296, "..\\TES Shared\\TESScript.cpp");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FBA50 XB1.2.1 0x82241230 PC1.2 0x004FBBA0 PC1.1 0x004F1650 PC1.0 0x004F1B30 XB1.0 ?.
void ScriptLocals::Revert()
{
    ClearVariableList();
    ClearActionFlags();
    if (m_pMasterScript)
        m_pLocalList = m_pMasterScript->CreateLocalList();
    if (m_pScriptEffectData)
        delete m_pScriptEffectData;
    m_pScriptEffectData = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FA890 XB1.2.1 ? PC1.2 0x004FA940 PC1.1 0x004F0930 PC1.0 0x004F0DC0 XB1.0 ?.
UInt32 Script::ConvertIndexToID(UInt32 auiIndex)
{
    SInt32 iShortCount = 0;
    for (BSSimpleList<ScriptVariable*>* pList = &listVariables; pList;)
    {
        ScriptVariable* pVar = pList->m_item;
        if (!pVar)
            break;
        pList = pList->m_pkNext;
        if (pVar->data.bIsInteger)
            iShortCount++;
    }
    bool bIsRef = auiIndex >= iShortCount;
    if (bIsRef)
        auiIndex -= iShortCount;
    iShortCount = 0;
    for (BSSimpleList<ScriptVariable*>* pList = &this->listVariables; pList;)
    {
        ScriptVariable* pVar = pList->m_item;
        if (!pVar)
            return 0;
        pList = pList->m_pkNext;
        if ((pVar->data.bIsInteger && !bIsRef) || (!pVar->data.bIsInteger && bIsRef))
        {
            if (iShortCount == auiIndex)
                return pVar->data.uiID;
            iShortCount++;
        }
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FA910 XB1.2.1 0x822425C8 PC1.2 0x004FA9C0 PC1.1 0x004F09B0 PC1.0 0x004F0E40 XB1.0 ?.
BSSimpleList<SCRIPT_LOCAL*>* Script::CreateLocalList()
{
    BSSimpleList<SCRIPT_LOCAL*>* pList = new BSSimpleList<SCRIPT_LOCAL*>;
    BSSimpleList<ScriptVariable*>* pNewList = &listVariables;
    while (pNewList && pNewList->m_item)
    {
        ScriptVariable* pVar = pNewList->m_item;
        pNewList = pNewList->m_pkNext;
        SCRIPT_LOCAL* pLocal = (SCRIPT_LOCAL*)operator new(sizeof(SCRIPT_LOCAL));
        if (pLocal)
        {
            pLocal->bIsInteger = pVar->data.bIsInteger;
            pLocal->uiID = pVar->data.uiID;
            pLocal->fValue = pVar->data.fValue;
            pList->AddTail(pLocal);
        }
    }
    return pList;
}

// Second reference search cache, cleared by ClearOptimizations.
// GLOBAL PC1.2.1 0x00B361BC XB1.2.1 ? PC1.2 0x00B361BC PC1.1 0x00AF3F34 PC1.0 0x00ADB8A4 XB1.0 ?. Name src: OR PDB
ScriptLocals* ScriptLocals::pLastVarSearchScriptLocals;
// GLOBAL PC1.2.1 0x00B09E20 XB1.2.1 ? PC1.2 0x00B09E20 PC1.1 0x00ACAF00 PC1.0 0x00AB5900 XB1.0 ?. Name src: OR PDB
UInt32 ScriptLocals::iLastVarSearchID = (UInt32)-1;

// GLOBAL PC1.2.1 0x00B09E24 XB1.2.1 0x82A66C36 PC1.2 0x00B09E24 PC1.1 0x00ACAF04 PC1.0 0x00AB5904 XB1.0 ?. Name src: OR PDB
char Script::m_cButtonValue = -1;
// GLOBAL PC1.2.1 0x00B361C0 XB1.2.1 ? PC1.2 0x00B361C0 PC1.1 0x00AF3F38 PC1.0 0x00ADB8A8 XB1.0 ?. Name src: OR PDB
SCRIPT_LOCAL* ScriptLocals::pLastVar;

// GLOBAL PC1.2.1 0x00B361C4 XB1.2.1 ? PC1.2 0x00B361C4 PC1.1 0x00AF3F3C PC1.0 0x00ADB8AC XB1.0 ?. Name src: OR PDB
TESForm* Script::pCrimeVictim;

// GLOBAL PC1.2.1 0x00B361C8 XB1.2.1 ? PC1.2 0x00B361C8 PC1.1 0x00AF3F40 PC1.0 0x00ADB8B0 XB1.0 ?. Name src: OR PDB
UInt32 Script::m_iButtonOwner;

// GLOBAL PC1.2.1 0x00B361CC XB1.2.1 ? PC1.2 0x00B361CC PC1.1 0x00AF3F64 PC1.0 0x00ADB8D4 XB1.0 ?. Name src: OR PDB
BSSimpleList<TESObjectREFR*> Script::ReferencesToDisable;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F9DD0 XB1.2.1 ? PC1.2 0x004F9E60 PC1.1 0x004EF970 PC1.0 0x004EFE50 XB1.0 ?.
void ScriptLocals::ClearOptimizations()
{
    ScriptLocals::pLastVarSearchScriptLocals = 0;
    ScriptLocals::iLastVarSearchID = -1;
    ScriptLocals::pLastVar = 0;
}

extern UInt32 iWarnCurrentLine;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FA110 XB1.2.1 0x82240930 PC1.2 0x004FA1C0 PC1.1 0x004EFD80 PC1.0 0x004F0210 XB1.0 ?.
double ScriptLocals::GetVariable(UInt32 auiID, Script* apScript)
{
    SCRIPT_LOCAL* plocalvar = 0;
#ifdef VIBLIVION_OBSE
    // no cache: function scripts reuse locals (OBSE's numeric variable fix)
    if (true)
#else
    if (ScriptLocals::pLastVarSearchScriptLocals != this || ScriptLocals::iLastVarSearchID != auiID || (plocalvar = ScriptLocals::pLastVar) == 0)
#endif
    {
        BSSimpleList<SCRIPT_LOCAL*>* plist = m_pLocalList;
        while (plist && !plist->IsEmpty())
        {
            BSSimpleList<SCRIPT_LOCAL*>* pNext = plist->m_pkNext;
            SCRIPT_LOCAL* ptest = plist->m_item;
            if (ptest->uiID == auiID)
            {
                plocalvar = ptest;
                break;
            }
            plist = pNext;
        }
    }
    ScriptLocals::pLastVarSearchScriptLocals = this;
    ScriptLocals::iLastVarSearchID = auiID;
    ScriptLocals::pLastVar = plocalvar;
    if (plocalvar)
        return plocalvar->fValue;
    Warning("Variable ID %08X not found. Try to recompile script '%s'. The script may also have a bad reference variable in an if statement on line %d.",
        auiID, apScript ? apScript->GetFormEditorID() : "UNKNOWN", iWarnCurrentLine);
    return 0.0;
}

// Rest of the reference search cache of pLastRefSearchScript.
// GLOBAL PC1.2.1 0x00B361B4 XB1.2.1 ? PC1.2 0x00B361B4 PC1.1 0x00AF3F2C PC1.0 0x00ADB89C XB1.0 ?. Name src: OR PDB
ScriptLocals* Script::pLastScriptLocals;
// GLOBAL PC1.2.1 0x00B09E1C XB1.2.1 ? PC1.2 0x00B09E1C PC1.1 0x00ACAEFC PC1.0 0x00AB58FC XB1.0 ?. Name src: OR PDB
UInt32 Script::iLastRefSearchIndex = -1;
// GLOBAL PC1.2.1 0x00B361B8 XB1.2.1 ? PC1.2 0x00B361B8 PC1.1 0x00AF3F30 PC1.0 0x00ADB8A0 XB1.0 ?. Name src: OR PDB
SCRIPT_REFERENCED_OBJECT* Script::pLastRefObject;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004FA9C0 XB1.2.1 0x822429C8 PC1.2 0x004FAA70 PC1.1 0x004F0A60 PC1.0 0x004F0EF0 XB1.0 ?.
SCRIPT_REFERENCED_OBJECT* Script::GetReferencedObject(UInt32 aiIndex, ScriptLocals* apScriptLocals)
{
    if (!aiIndex)
        return 0;
    if (aiIndex > m_header.refObjectCount)
        return 0;
#ifndef VIBLIVION_OBSE  // OBSE's "apple bug" fix: the cache missed changes to the ref variable
    if (Script::pLastRefSearchScript == this && Script::iLastRefSearchIndex == aiIndex && Script::pLastScriptLocals == apScriptLocals)
        return Script::pLastRefObject;
#endif
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pList = &listRefObjects;
    for (UInt32 iCount = 1; pList; iCount++)
    {
        if (pList->IsEmpty() || iCount >= aiIndex)
            break;
        pList = pList->m_pkNext;
    }
    if (!pList)
        return 0;
    SCRIPT_REFERENCED_OBJECT* pRefObj = (SCRIPT_REFERENCED_OBJECT*)pList->m_item;
    if (pRefObj->uiVariableID && apScriptLocals)
    {
        UInt32 formID;
        double dtemp = apScriptLocals->GetVariable(pRefObj->uiVariableID, this);
        GetNumericIDFromDouble(formID, dtemp);
        if (formID)
            pRefObj->pForm = (TESForm*)TESForm::GetFormByNumericID(formID);
#ifdef VIBLIVION_OBSE
        else
            // A cleared ref must stop resolving to its last item, including in IsFormValid loops.
            pRefObj->pForm = nullptr;
#endif
    }
    Script::pLastRefObject = pRefObj;
    Script::pLastScriptLocals = apScriptLocals;
    Script::pLastRefSearchScript = this;
    Script::iLastRefSearchIndex = aiIndex;
    return pRefObj;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004F9FD0 XB1.2.1 ? PC1.2 0x004FA060 PC1.1 0x004EFBF0 PC1.0 0x004F00D0 XB1.0 ?.
void ClearLastRefSearch()
{
    Script::pLastRefSearchScript = 0;
    Script::pLastScriptLocals = 0;
    Script::iLastRefSearchIndex = -1;
    Script::pLastRefObject = 0;
}

// GLOBAL PC1.2.1 0x00B09E25 XB1.2.1 ? PC1.2 0x00B09E25 PC1.1 0x00ACAF05 PC1.0 0x00AB5905 XB1.0 ?. Name src: OR PDB
static bool bProcessScripts = true;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F9F90 XB1.2.1 ? PC1.2 0x004FA020 PC1.1 0x004EFBB0 PC1.0 0x004F0090 XB1.0 ?.
void Script::SetProcessScripts(bool abProcessScripts)
{
    bProcessScripts = abProcessScripts;
}

// FUNCTION PC1.2.1 0x004F9FF0 XB1.2.1 ? PC1.2 0x004FA0A0 PC1.1 0x004EFC10 PC1.0 0x004F00F0 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int>,Script *>;

// FUNCTION PC1.2.1 0x004FA000 XB1.2.1 ? PC1.2 0x004FA0B0 PC1.1 0x004EFC70 PC1.0 0x004F0100 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, Script * >;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004FB630 XB1.2.1 0x82240998 PC1.2 0x004FB780 PC1.1 0x004EFE30 PC1.0 0x004F02C0 XB1.0 ?.
void ScriptLocals::SetVariable(UInt32 auiID, double value)
{
    for (BSSimpleList<SCRIPT_LOCAL*>* pList = m_pLocalList; pList; )
    {
        if (!pList->GetItem())
            break;
        SCRIPT_LOCAL* pLocal = pList->m_item;
        pList = pList->m_pkNext;
        if (pLocal->uiID == auiID)
        {
            pLocal->fValue = value;
            return;
        }
    }
    if (m_pMasterScript)
    {
        Warning("Trying to set variableID %d in script '%s' -- variable not found.", auiID, m_pMasterScript->GetFormEditorID());
        return;
    }
    LoadFormHeader* ploadHeader;
    if (pSaveLoadGame->GetLoading() && (ploadHeader = pSaveLoadGame->GetCurrentlyLoadingFormHeader()) != 0)
    {
        TESForm* pform = TESForm::GetFormByNumericID(ploadHeader->iFormID);
        TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(pform);
        const char* pfullname;
        if (pref)
            pfullname = pref->GetFullName();
        else
            pfullname = TESFullName::GetFullName(pform);
        if (pform && pfullname)
        {
            if (pref)
                Warning("LoadGame '%s': Trying to set variableID %d on ref '%s' (%08X) -- variable not found. The script may have been changed in the master/plug-in file.", (const char*)pSaveLoadGame->GetMostRecentSaveGame(), auiID, pfullname, ploadHeader->iFormID);
            else
                Warning("LoadGame '%s': Trying to set variableID %d on '%s' (%08X) -- variable not found. The script may have been changed in the master/plug-in file.", (const char*)pSaveLoadGame->GetMostRecentSaveGame(), auiID, pfullname, ploadHeader->iFormID);
        }
        else
            Warning("LoadGame '%s': Trying to set variableID %d on (%08X) -- variable not found. The script may have been changed in the master/plug-in file.", (const char*)pSaveLoadGame->GetMostRecentSaveGame(), auiID, ploadHeader->iFormID);
    }
    else
        Warning("Trying to set variableID %d -- variable not found.", auiID);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004FB580 XB1.2.1 ? PC1.2 0x004FB6D0 PC1.1 0x004F15A0 PC1.0 0x004F1A80 XB1.0 ?.
bool ScriptLocals::SetActionFlag(TESForm* apActionForm, uintptr_t aiFlag)
{
    bool bResult = false;
    if (!m_pActionList)
        return bResult;
    ACTION_OBJECT* action = GetActionObject(apActionForm, true);
    if (action)
    {
        action->iFlags |= aiFlag;
        bResult = true;
    }
    action = GetActionObject(0, true);
    if (action)
    {
        action->iFlags |= aiFlag;
        bResult = true;
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FB5F0 XB1.2.1 0x822407F8 PC1.2 0x004FB740 PC1.1 0x004F1610 PC1.0 0x004F1AF0 XB1.0 ?.
bool ScriptLocals::CheckActionFlag(TESForm* apActionForm, uintptr_t aiFlag)
{
    ACTION_OBJECT* action = GetActionObject(apActionForm, false);
    if (action)
    {
        if (action->iFlags & aiFlag)
            return true;
    }
    else
        AddActionObject(apActionForm);
    return false;
}

// FUNCTION PC1.2.1 0x004FBFD0 XB1.2.1 ? PC1.2 0x004FC120 PC1.1 0x004F1B00 PC1.0 0x004F1FF0 XB1.0 ?.
SCRIPT_REFERENCED_OBJECT::SCRIPT_REFERENCED_OBJECT(const SCRIPT_REFERENCED_OBJECT& apCopy)
{
    cEditorID = apCopy.cEditorID;
    pForm = apCopy.pForm;
    uiVariableID = apCopy.uiVariableID;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F9FA0 XB1.2.1 ? PC1.2 0x004FA030 PC1.1 0x004EFBC0 PC1.0 0x004F00A0 XB1.0 ?.
bool Script::GetProcessScripts()
{
    return bProcessScripts;
}

// Quest script delay offsets, halved per bit of the quest counter.
// GLOBAL PC1.2.1 0x00B361D4 XB1.2.1 ? PC1.2 0x00B361D4 PC1.1 0x00AF3FAC PC1.0 0x00ADB91C XB1.0 ?. Name src: inferred
float g_afQuestDelayOffsets[8];
// GLOBAL PC1.2.1 0x00B361F4 XB1.2.1 ? PC1.2 0x00B361F4 PC1.1 0x00AF3FCC PC1.0 0x00ADB93C XB1.0 ?. Name src: inferred
UInt32 g_uiQuestScriptCount;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FBB60 XB1.2.1 0x82241B20 PC1.2 0x004FBCB0 PC1.1 0x004F16D0 PC1.0 0x004F1BB0 XB1.0 ?.
void Script::InitItem(TESForm* apOwner)
{
    if (GetInitialized())
        return;
    if (!apOwner)
        return;
    UInt32 icount = 0;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pList = &listRefObjects;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pLastList = 0;
    TESFile* pownerFile = apOwner->GetFile(-1);
    while (pList)
    {
        if (pList->IsEmpty())
            break;
        SCRIPT_REFERENCED_OBJECT* pRefObject = (SCRIPT_REFERENCED_OBJECT*)pList->m_item;
        UInt32 tempID = (UInt32)(uintptr_t)pRefObject->pForm;
        UInt32 uiVarID = pRefObject->uiVariableID;
        bool bValid = false;
        if (tempID)
        {
            TESForm::AddCompileIndex(tempID, pownerFile);
            pRefObject->pForm = (TESForm*)TESForm::GetFormByNumericID(tempID);
            if (pRefObject->pForm)
                bValid = true;
        }
        else if (uiVarID)
            bValid = true;
        if (bValid)
        {
            pLastList = pList;
            pList = pList->m_pkNext;
        }
        else
        {
            if (pLastList)
            {
                pLastList->Remove(pList->m_item);
                pList = pLastList->m_pkNext;
            }
            else
                pList->RemoveHead();
            if (tempID)
                Warning("Could not find referenced object (%08X) on Script (%08X) '%s'.  Script will not be executed.", tempID, GetFormID(), GetFormEditorID());
            else
                Warning("Referenced object %d on Script (%08X) '%s' is invalid.  Script will not be executed.", icount, GetFormID(), GetFormEditorID());
            m_header.dataSize = 0;
        }
        icount++;
    }
    if (icount != this->m_header.refObjectCount && this->m_header.dataSize)
    {
        Warning("Referenced object list on Script (%08X) '%s' is corrupt.  Expected %d objects, found %d.", GetFormID(), GetFormEditorID(), m_header.refObjectCount, icount);
        m_header.dataSize = 0;
    }
#ifdef XENON
    // The compiled data comes from the little-endian master files.
    if (m_data)
        ScriptRunManager::Instance()->Endian(this);
#endif
    if (m_header.bIsQuestScript && fQuestScriptDelayTime.uValue.f > 0.0f)
    {
        float ftmpTime = fQuestScriptDelayTime.uValue.f;
        if (!g_uiQuestScriptCount)
        {
            SInt32 i = 0;
            do
            {
                ftmpTime = ftmpTime * 0.5f;
                g_afQuestDelayOffsets[i] = ftmpTime;
            } while (++i < 8);
        }
        SInt32 iBits = g_uiQuestScriptCount & 0xFF;
        SInt32 j = 0;
        UInt32 uiIndex;
        if (FindVariable("fQuestDelayTime", &uiIndex))
        {
            g_uiQuestScriptCount++;
            fQuestScriptDelay = 0.0f;
        }
        else if (!iBits)
        {
            g_uiQuestScriptCount++;
            fQuestScriptDelay = fQuestScriptDelayTime.uValue.f;
        }
        else
        {
            while (iBits)
            {
                if (iBits & 1)
                    fQuestScriptDelay += g_afQuestDelayOffsets[j];
                j++;
                iBits >>= 1;
            }
            g_uiQuestScriptCount++;
        }
    }
    SetInitialized(true);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004FB760 XB1.2.1 0x82240E38 PC1.2 0x004FB8B0 PC1.1 0x004F02C0 PC1.0 0x004F0750 XB1.0 ?.
void ScriptLocals::LoadGame()
{
    LOAD_BLOCK_BEGIN_OUTER(668, "..\\TES Shared\\TESScript.cpp");
    UInt16 icount;
    pSaveLoadGame->LoadGameData(&icount, 2);
    for (int i = 0; i < icount; i++)
    {
        double fvalue = 0.0;
        UInt32 ivarID = 0;
        if (pSaveLoadGame->GetCurrentVersion() >= 0x75)
        {
            pSaveLoadGame->LoadGameData(&ivarID, 4);
            if (ivarID & 0xF0000000)
            {
                ivarID &= 0x0FFFFFFF;
                UInt32 irefID;
                pSaveLoadGame->LoadNumericID(&irefID, 4);
                Script::PutNumericIDInDouble(irefID, fvalue);
            }
            else
                pSaveLoadGame->LoadGameData(&fvalue, 8);
        }
        if (pSaveLoadGame->GetCurrentVersion() < 0x75)
        {
            pSaveLoadGame->LoadGameData(&ivarID, 4);
            pSaveLoadGame->LoadGameData(&fvalue, 8);
        }
        SetVariable(ivarID, fvalue);
    }
    bool bhasScriptEffectData;
    pSaveLoadGame->LoadGameData(&bhasScriptEffectData, 1);
    if (bhasScriptEffectData)
    {
        m_pScriptEffectData = (SCRIPT_EFFECT_DATA*)FormHeap_Allocate(8);
        pSaveLoadGame->LoadGameData(m_pScriptEffectData, 8);
    }
    LOAD_BLOCK_END(715, "..\\TES Shared\\TESScript.cpp");
}

// Block types (Begin GameMode, OnAdd, ...), laid out like script functions.
// GLOBAL PC1.2.1 0x00B0AF48 XB1.2.1 ? PC1.2 0x00B0AF48 PC1.1 0x00ACC008 PC1.0 0x00AB6A08 XB1.0 ?. Name src: inferred
extern SCRIPT_FUNCTION g_akBlockTypeFunctions[];
// Expression evaluator error messages.

typedef bool (*ScriptExecuteFn)(SCRIPT_FUNCTION_ARGS);
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool GetFormIfType(TESForm* apForm, UInt8 aeType, void* apOut)
{
    if (apForm->GetFormType() != aeType)
        return false;
    *(TESForm**)apOut = apForm;
    return apForm != 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool GetVarReference(SCRIPT_REFERENCED_OBJECT* apVar, TESObjectREFR** appOut)
{
    *appOut = 0;
    if (!apVar->pForm)
        return false;
    if (((TESForm*)apVar->pForm)->IsObject())
        *appOut = (TESObjectREFR*)apVar->pForm;
    return *appOut != 0;
}

// FUNCTION PC1.2.1 0x004FBAA0 XB1.2.1 0x822412C0 PC1.2 0x004FBBF0 PC1.1 0x004F05D0 PC1.0 0x004F0A60 XB1.0 ?.
Script::Script()
{
    InitializeData();
}

// ---- moved from TESScriptFunctions.cpp: exe layout puts these in this TU ----
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FA510 XB1.2.1 0x822413C8 PC1.2 0x004FA5C0 PC1.1 0x004EF990 PC1.0 0x004EFE70 XB1.0 ?.
void Script::InitializeData()
{
    memset(&m_header, 0, sizeof(m_header));
    m_data = 0;
    m_text = 0;
    Script::m_bSystemOutput = false;
    fProfilerTimer = 0.0f;
    fQuestScriptDelay = 0.0f;
    fQuestScriptGetSecondsBuffer = 0.0f;
    SetFormType(SCPT_ID);
    TESForm::InitializeData();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FBB30 XB1.2.1 ? PC1.2 0x004FBC80 PC1.1 0x004F16A0 PC1.0 0x004F1B80 XB1.0 ?.
void Script::AddPendingDisabledReference(TESObjectREFR* apRef)
{
    if (!apRef || IsPendingDisabledReference(apRef))
        return;
    ReferencesToDisable.AddHead(apRef);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FBDB0 XB1.2.1 0x82241E78 PC1.2 0x004FBF00 PC1.1 0x004F18D0 PC1.0 0x004F1DB0 XB1.0 ?.
void Script::InitItem()
{
    InitItem(this);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FA540 XB1.2.1 ? PC1.2 0x004FA5F0 PC1.1 0x004F0650 PC1.0 0x004F0AE0 XB1.0 ?.
void Script::RemovePendingDisabledReference(TESObjectREFR* apRef)
{
    if (apRef)
        Script::ReferencesToDisable.Remove(apRef);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FA560 XB1.2.1 ? PC1.2 0x004FA610 PC1.1 0x004F0670 PC1.0 0x004F0B00 XB1.0 ?.
bool Script::IsPendingDisabledReference(TESObjectREFR* apRef)
{
    bool bFound = false;
    if (apRef)
    {
        for (BSSimpleList<TESObjectREFR*>* pNode = &Script::ReferencesToDisable; pNode; pNode = pNode->m_pkNext)
        {
            if (pNode->m_item == apRef)
            {
                bFound = true;
                break;
            }
        }
    }
    return bFound;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FA580 XB1.2.1 ? PC1.2 0x004FA630 PC1.1 0x004F0690 PC1.0 0x004F0B20 XB1.0 ?.
void Script::DisablePendingDisabledReferences()
{
    BSSimpleList<TESObjectREFR*>* pNode = &ReferencesToDisable;
    do
    {
        if (pNode->IsEmpty())
            break;
        pNode->m_item->Disable();
        pNode = pNode->m_pkNext;
    } while (pNode);
    ReferencesToDisable.RemoveAll();
}

// Whether the compile result differs from what the script already holds.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FA5E0 XB1.2.1 0x82241868 PC1.2 0x004FA690 PC1.1 0x004F06C0 PC1.0 0x004F0B50 XB1.0 ?.
bool Script::NeedsUpdate(ScriptCompileData* apCompileData)
{
    if (GetFormEditorIDLength() && apCompileData->cScriptName.Length()
        && _stricmp(GetFormEditorID(), apCompileData->cScriptName.String()))
        return true;
    if (m_header.dataSize != apCompileData->header.dataSize)
        return true;
    if (m_header.refObjectCount != apCompileData->header.refObjectCount)
        return true;
    UInt8* pOutput = (UInt8*)apCompileData->pOutput;
    for (UInt32 n = 0; n < this->m_header.dataSize; n++)
    {
        if (((UInt8*)this->m_data)[n] != pOutput[n])
            return true;
    }
    BSSimpleList<ScriptVariable*>* pNewList = &apCompileData->listVariables;
    BSSimpleList<ScriptVariable*>* pOldList = &listVariables;
    if (pNewList->ItemsInList() != pOldList->ItemsInList())
        return true;
    while (pNewList && pOldList)
    {
        ScriptVariable* pnew = pNewList->m_item;
        ScriptVariable* pold = pOldList->m_item;
        if (pnew && pold && pnew->Compare(pold))
            return true;
        pNewList = pNewList->m_pkNext;
        pOldList = pOldList->m_pkNext;
    }
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pNewRef = &apCompileData->listRefObjects;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pOldRef = &listRefObjects;
    if (pNewRef->ItemsInList() != pOldRef->ItemsInList())
        return true;
    while (pNewRef && pOldRef)
    {
        SCRIPT_REFERENCED_OBJECT* pnew = (SCRIPT_REFERENCED_OBJECT*)pNewRef->m_item;
        SCRIPT_REFERENCED_OBJECT* pold = (SCRIPT_REFERENCED_OBJECT*)pOldRef->m_item;
        if (pnew && pold && pnew->pForm != pold->pForm)
            return true;
        pNewRef = pNewRef->m_pkNext;
        pOldRef = pOldRef->m_pkNext;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FA810 XB1.2.1 0x82242460 PC1.2 0x004FA8C0 PC1.1 0x004EFA30 PC1.0 0x004EFF10 XB1.0 ?.
void Script::Save()
{
    StartForm();
    TESForm::AddChunk(SCHR_ID, &m_header, sizeof(m_header));
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004FA840 XB1.2.1 ? PC1.2 0x004FA8F0 PC1.1 0x004F08E0 PC1.0 0x004F0D70 XB1.0 ?.
const char* Script::GetVariableName(UInt32 auiID)
{
    BSSimpleList<ScriptVariable*>* pList = &listVariables;
    while (pList && pList->m_item)
    {
        ScriptVariable* pVar = pList->m_item;
        pList = pList->m_pkNext;
        if (pVar->data.uiID == auiID)
            return pVar->cName.m_data;
    }
    Warning("Trying to access local variable %d in script '%s' -- variable not found.\r\n", auiID, GetFormEditorID());
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FBDC0 XB1.2.1 0x82242538 PC1.2 0x004FBF10 PC1.1 0x004F18E0 PC1.0 0x004F1DC0 XB1.0 ?.
ScriptLocals* Script::CloneLocals()
{
    ScriptLocals* sl = new ScriptLocals;
    BSSimpleList<SCRIPT_LOCAL*>* locals =
        CreateLocalList();
    sl->m_pMasterScript = this;
    sl->m_pLocalList = locals;
    return sl;
}

// Runs the script on a reference.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FBE00 XB1.2.1 0x82242770 PC1.2 0x004FBF50 PC1.1 0x004F1920 PC1.0 0x004F1E00 XB1.0 ?.
bool Script::Run(TESObjectREFR* ownerObject, ScriptLocals* ownerVars, TESObjectREFR* ownerContainer, bool abIsPartialScript)
{
    if (!abIsPartialScript && m_header.dataSize <= 4)
        return false;
    if (this->m_header.bIsQuestScript && fQuestScriptDelay > 0.0f)
    {
        this->fQuestScriptDelay -= appTimer.GetSeconds();
        fQuestScriptGetSecondsBuffer += appTimer.GetSeconds();
        if (fQuestScriptDelay > 0.0f)
            return false;
    }
    bool bretVal = ScriptRunManager::Instance()->Run(this, ownerObject, ownerVars, ownerContainer, abIsPartialScript, 0, 0, 0.0f);
    if (m_header.bIsQuestScript && fQuestScriptDelayTime.uValue.f > 0.0f)
    {
        UInt32 varIdx;
        if (FindVariable("fQuestDelayTime", &varIdx))
        {
            UInt32 ivariableID = varIdx;
            float fvariableDelay = ownerVars->GetVariable(ivariableID, 0);
            if (fvariableDelay > 0.0f)
                fQuestScriptDelay = (float)ownerVars->GetVariable(ivariableID, this) + fQuestScriptDelay;
            else
                fQuestScriptDelay += fQuestScriptDelayTime.uValue.f;
        }
        else
            fQuestScriptDelay += fQuestScriptDelayTime.uValue.f;
        this->fQuestScriptGetSecondsBuffer = 0.0f;
    }
    ClearOptimizations();
    return bretVal;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004FBF00 XB1.2.1 0x82242928 PC1.2 0x004FC050 PC1.1 0x004F1A20 PC1.0 0x004F1F00 XB1.0 ?.
void Script::CompileAndRun(ScriptCompiler* compiler, COMPILER_NAME compilerIndex, TESObjectREFR* ownerObject)
{
    if (compiler->CompilePartialScript(this, ownerObject, compilerIndex) && m_header.dataSize)
    {
        if (compilerIndex == SYSTEM_WINDOW_COMPILER)
            m_bSystemOutput = true;
        ScriptLocals* ownerVars = 0;
        if (ownerObject)
            ownerVars = ownerObject->GetScriptVariables();
        Run(ownerObject, ownerVars, 0, true);
        m_bSystemOutput = false;
    }
}

// Returns the variable type ('s' for short/ref, 'f' for float) or 0.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FAA90 XB1.2.1 0x82242AB0 PC1.2 0x004FAB40 PC1.1 0x004F0B30 PC1.0 0x004F0FC0 XB1.0 ?.
char Script::FindVariable(const char* varName, UInt32* auiID)
{
    for (BSSimpleList<ScriptVariable*>* pList = &listVariables; pList; )
    {
        if (!pList->GetItem())
            break;
        ScriptVariable* pVar = pList->m_item;
        pList = pList->m_pkNext;
        char* pData = pVar->cName.m_data;
        if (!_stricmp(pData, varName))
        {
            *auiID = pVar->data.uiID;
            return pVar->data.bIsInteger ? 's' : 'f';
        }
    }
    *auiID = 0;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FAAF0 XB1.2.1 ? PC1.2 0x004FABA0 PC1.1 0x004F0B90 PC1.0 0x004F1020 XB1.0 ?.
void Script::ClearAllProfilerTimers()
{
    if (!pDataHandler)
        return;
    BSSimpleList<Script*>* plist = pDataHandler->GetScriptList();
    if (!plist || (plist->IsEmpty()))
        return;
    do
    {
        Script* pScript = (Script*)plist->m_item;
        pScript->fProfilerTimer = 0.0f;
        plist = plist->m_pkNext;
    } while (plist);
}

// Evaluates one numeric script argument token: a global ('G'), a form ID ('Z'), a variable of another script ('r':
// a quest's, a reference's or an inventory item's locals), an int ('n') or double ('z') literal, a local variable
// ('f', 'l', 's') or a nested command call ('X'). With abArg (cleared for scripts flagged 8) a command call only
// parses its parameters and fails, and an unresolved reference variable is not an error.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FAB20 XB1.2.1 0x82242C20 PC1.2 0x004FABD0 PC1.1 0x004F0BC0 PC1.0 0x004F10A0 XB1.0 ?.
bool Script::GetValue(double& adValue, const char* apCompiledData, UInt32& auiDataOffset, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, bool abEndian)
{
    char pTemp[8] = { 0 };
    ScriptLocals* pScriptLocals = apScriptLocals;
    if (!apScriptLocals)
        return false;
    SCRIPT_REFERENCED_OBJECT* pRefObj = 0;
    if (abEndian && apScript->GetInitialized())
        abEndian = false;
    char cType = apCompiledData[auiDataOffset++];
    switch (cType)
    {
    case 'G':
    case 'Z':
    case 'r':
    {
        SInt16 sRefObjectIndex = *(SInt16*)(apCompiledData + auiDataOffset);
        auiDataOffset += 2;
        pRefObj = apScript->GetReferencedObject(sRefObjectIndex, apScriptLocals);
        if (!pRefObj)
            return false;
        TESForm* pForm = (TESForm*)pRefObj->pForm;
        if (!pForm && !abEndian)
        {
            if (!pRefObj->uiVariableID)
                return false;
            adValue = 0.0;
            return true;
        }
        if (cType == 'G')
        {
            adValue = ((TESGlobal*)pForm)->GetValue();
            return true;
        }
        if (cType == 'Z')
        {
            Script::PutNumericIDInDouble(pForm->GetFormID(), adValue);
            return true;
        }
        cType = apCompiledData[auiDataOffset++];
        if (cType != 'X')
        {
            pForm = (TESForm*)pRefObj->pForm;
            if (pForm && pForm->GetFormType() == QUST_ID)
                pScriptLocals = ((TESQuest*)pForm)->GetScriptLocals();
            else if (pRefObj->pForm && TESObjectREFR::IsReferenceFormType((ENUM_FORM_ID)((TESForm*)pRefObj->pForm)->GetFormType()))
                {
                    TESObjectREFR* pRefForm = (TESObjectREFR*)pForm;
                    if (pRefForm->GetExtra()->GetReferencePointer())
                    {
                        TESObjectREFR* pContainerRef = pRefForm->GetExtra()->GetReferencePointer();
                        ItemChange* pitem = pContainerRef->GetInventoryItem(pRefForm->GetObjectReference(), pRefForm->GetFormID());
                        if (pitem)
                            pScriptLocals = pitem->GetScriptLocals();
                    }
                    else
                        pScriptLocals = pRefForm->GetScriptVariables();
                }
            if (!pScriptLocals)
                return false;
        }
        break;
    }
    case 'n':
        adValue = *(SInt32*)(apCompiledData + auiDataOffset);
        auiDataOffset += 4;
        return true;
    case 'z':
        *(unsigned __int64*)&adValue = *(unsigned __int64*)(apCompiledData + auiDataOffset);
        auiDataOffset += 8;
        return true;
    }
    if (cType == 'X')
    {
        SInt32 iOpcode = *(SInt16*)(apCompiledData + auiDataOffset);
        auiDataOffset += 4;
        SCRIPT_FUNCTION* pFunctionDef = ScriptCompiler::GetFunctionDef((SCRIPT_OUTPUT)iOpcode);
        if (!pFunctionDef)
            return false;
        TESObjectREFR* pFunctionRefObject = apRefObject;
        if (pRefObj && pRefObj->pForm)
        {
            TESForm* pForm = (TESForm*)pRefObj->pForm;
            pFunctionRefObject = 0;
            if (TESObjectREFR::IsReferenceFormType((ENUM_FORM_ID)pForm->GetFormType()))
                pFunctionRefObject = (TESObjectREFR*)pForm;
        }
        SCRIPT_PARAMETER* pParameterDef = pFunctionDef->pParameters;
        if (abEndian)
        {
            if (!pParameterDef)
                return false;
            ParseParameters(pParameterDef, apCompiledData, auiDataOffset, pFunctionRefObject, apContainer, apScript, apScriptLocals);
            return false;
        }
        if (pFunctionDef->bReferenceFunction && !pFunctionRefObject)
            return false;
        ScriptExecuteFn pExecute = pFunctionDef->pExecuteFunction;
        if (!pExecute)
            return false;
        if (!pExecute(pParameterDef, apCompiledData, pFunctionRefObject, apContainer, apScript, apScriptLocals, adValue, auiDataOffset))
            return false;
    }
    else
    {
        SInt16 sRefObjectIndex = *(SInt16*)(apCompiledData + auiDataOffset);
        auiDataOffset += 2;
        if (cType != 'f' && cType != 'l' && cType != 's')
            return false;
        adValue = pScriptLocals->GetVariable(sRefObjectIndex, apScript);
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FAE80 XB1.2.1 0x822431D8 PC1.2 0x004FAF30 PC1.1 0x004F0F10 PC1.0 0x004F13F0 XB1.0 ?.
bool Script::ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, UInt32& auiOffset,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...)
{
    va_list args;
    va_start(args, apScriptLocals);
    if (!apParameters)
        return false;
    SInt16 sActualParamCount = *(UInt16*)(apCompiledParams + auiOffset);
    auiOffset += 2;
#ifdef VIBLIVION_OBSE
    // a negative count: compiled by OBSE's expression parser (compiler override)
    if (sActualParamCount < 0)
    {
        bool bResult = OBSEHooks::ExtractArgsOverride(sActualParamCount, apParameters, apCompiledParams, auiOffset, apScript,
            apScriptLocals, args);
        va_end(args);
        return bResult;
    }
#endif
    for (SInt16 n = 0; n < sActualParamCount; n++)
    {
#ifdef VIBLIVION_OBSE
        if ((UInt32)apParameters[n].eParamType >= SCRIPT_PARAM_COUNT)  // OBSE types need ExtractArgsEx
            return false;
#endif
        if (g_akScriptParamTypes[apParameters[n].eParamType].bIsForm)
        {
            char cType = apCompiledParams[auiOffset++];
            if (cType != 0x72)
                return false;
            SInt16 sRefObjectIndex = *(UInt16*)(apCompiledParams + auiOffset);
            auiOffset += 2;
            SCRIPT_REFERENCED_OBJECT* pRefObj = apScript->GetReferencedObject(sRefObjectIndex, apScriptLocals);
            bool bCompiled = apScript->GetInitialized();
            if (!bCompiled || !pRefObj)
                return false;
            TESForm* pForm = (TESForm*)pRefObj->pForm;
            if (!pForm)
                return false;
            switch (apParameters[n].eParamType)
            {
            case SCRIPT_PARAM_INVENTORY_OBJECT:
            {
                if (!TESContainer::ContainerCanHoldType(pForm->GetFormType()))
                    return false;
                TESForm** ppSpellItem = va_arg(args, TESForm**);
                *ppSpellItem = 0;
                if (!pRefObj->pForm)
                    return false;
                if (((TESForm*)pRefObj->pForm)->IsObject())
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                if (!*ppSpellItem)
                    return false;
                break;
            }
            case SCRIPT_PARAM_OBJECTREF:
            case SCRIPT_PARAM_MAP_MARKER:
            case SCRIPT_PARAM_CONTAINER_REF:
            {
                if (!TESObjectREFR::IsReferenceFormType((ENUM_FORM_ID)pForm->GetFormType()))
                    return false;
                TESForm** ppSpellItem = va_arg(args, TESForm**);
                *ppSpellItem = 0;
                if (!pRefObj->pForm || !TESObjectREFR::IsReferenceFormType((ENUM_FORM_ID)((TESForm*)pRefObj->pForm)->GetFormType()))
                    return false;
                *ppSpellItem = (TESForm*)pRefObj->pForm;
                if (!*ppSpellItem)
                    return false;
                break;
            }
            case SCRIPT_PARAM_ACTOR:
            {
                ENUM_FORM_ID eType = pForm->GetFormType();
                bool bActor = eType >= ACHR_ID && eType <= ACRE_ID;
                if (!bActor)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            }
            case SCRIPT_PARAM_CELL:
                if (pForm->GetFormType() != CELL_ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            case SCRIPT_PARAM_WORLD:
                if (pForm->GetFormType() != WRLD_ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            case SCRIPT_PARAM_SPELL_ITEM:
            {
                TESForm** ppSpellItem = va_arg(args, TESForm**);
                TESForm* pSpell = (TESForm*)dynamic_cast<SpellItem*>(pForm);
                *ppSpellItem = pSpell;
                if (!pSpell)
                {
                    TESForm* pRef = (TESForm*)pRefObj->pForm;
                    if (pRef && pRef->GetFormType() == BOOK_ID)
                        pSpell = pRef;
                    *ppSpellItem = pSpell;
                    TESObjectBOOK* pbook = static_cast<TESObjectBOOK*>(pSpell);
                    if (!pbook || !pbook->GetFormEnchanting())
                        return false;
                }
                break;
            }
            case SCRIPT_PARAM_MAGIC_ITEM:
            {
                MagicItem** ppSpellItem = va_arg(args, MagicItem**);
                *ppSpellItem = dynamic_cast<MagicItem*>(pForm);
                if (!*ppSpellItem)
                    return false;
                break;
            }
            case SCRIPT_PARAM_MAGIC_EFFECT:
            {
                TESForm** ppSpellItem = va_arg(args, TESForm**);
                *ppSpellItem = dynamic_cast<EffectSetting*>(pForm);
                if (!*ppSpellItem)
                    return false;
                break;
            }
            case SCRIPT_PARAM_SOUND:
                if (pForm->GetFormType() != SOUN_ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            case SCRIPT_PARAM_TOPIC:
                if (pForm->GetFormType() != DIAL_ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            case SCRIPT_PARAM_QUEST:
                if (pForm->GetFormType() != QUST_ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            case SCRIPT_PARAM_RACE:
                if (pForm->GetFormType() != RACE_ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            case SCRIPT_PARAM_CLASS:
                if (pForm->GetFormType() != CLAS_ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            case SCRIPT_PARAM_BIRTH:
                if (pForm->GetFormType() != BSGN_ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            case SCRIPT_PARAM_FACTION:
                if (pForm->GetFormType() != FACT_ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            case SCRIPT_PARAM_GLOBAL:
                if (pForm->GetFormType() != GLOB_ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            case SCRIPT_PARAM_FURNITURE:
                if (pForm->GetFormType() != FURN_ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            case SCRIPT_PARAM_OBJECT:
            {
                TESForm** ppSpellItem = va_arg(args, TESForm**);
                *ppSpellItem = 0;
                if (!pRefObj->pForm)
                    return false;
                if (((TESForm*)pRefObj->pForm)->IsObject())
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                if (!*ppSpellItem)
                    return false;
                break;
            }
            case SCRIPT_PARAM_ACTOR_BASE:
            {
                TESForm** ppSpellItem = va_arg(args, TESForm**);
                *ppSpellItem = 0;
                if (!pRefObj->pForm)
                    return false;
                ENUM_FORM_ID eType = ((TESForm*)pRefObj->pForm)->GetFormType();
                bool bActor = eType >= NPC__ID && eType <= CREA_ID;
                if (!bActor)
                    return false;
                *ppSpellItem = (TESForm*)pRefObj->pForm;
                if (!*ppSpellItem)
                    return false;
                break;
            }
            case SCRIPT_PARAM_PACKAGE:
                if (pForm->GetFormType() != PACK_ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            case SCRIPT_PARAM_COMBAT_STYLE:
                if (pForm->GetFormType() != CSTY_ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            case SCRIPT_PARAM_WEATHER:
                if (pForm->GetFormType() != WTHR_ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            case SCRIPT_PARAM_NPC:
                if (pForm->GetFormType() != NPC__ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            case SCRIPT_PARAM_OWNER:
            {
                TESForm** ppSpellItem = va_arg(args, TESForm**);
                *ppSpellItem = 0;
                if (!pRefObj->pForm)
                    return false;
                ENUM_FORM_ID eType = ((TESForm*)pRefObj->pForm)->GetFormType();
                if (eType != FACT_ID && eType != NPC__ID)
                    return false;
                *ppSpellItem = (TESForm*)pRefObj->pForm;
                if (!*ppSpellItem)
                    return false;
                break;
            }
            case SCRIPT_PARAM_SHADER_EFFECT:
                if (pForm->GetFormType() != EFSH_ID)
                    return false;
                {
                    TESForm** ppSpellItem = va_arg(args, TESForm**);
                    *ppSpellItem = (TESForm*)pRefObj->pForm;
                    if (!*ppSpellItem)
                        return false;
                }
                break;
            default:
                return false;
            }
        }
        else
        {
            switch (apParameters[n].eParamType)
            {
            case SCRIPT_PARAM_CHAR:
            {
                SInt16 sSize = *(UInt16*)(apCompiledParams + auiOffset);
                auiOffset += 2;
                if (apScript->GetInitialized())
                {
                    char* pOut = va_arg(args, char*);
                    memcpy(pOut, apCompiledParams + auiOffset, sSize);
                    pOut[sSize] = 0;
#ifdef VIBLIVION_OBSE
                    OBSEHooks::ResolveStringArg(pOut, sSize, apScriptLocals);
#endif
                }
                auiOffset += sSize;
                break;
            }
            case SCRIPT_PARAM_INT:
            case SCRIPT_PARAM_STAGE:
            {
                double dValue = 0.0;
                if (!GetValue(dValue, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                        apScriptLocals, true))
                    return false;
                if (apScript->GetInitialized())
                    *va_arg(args, SInt32*) = (SInt32)dValue;
                break;
            }
            case SCRIPT_PARAM_FLOAT:
            {
                double dValue = 0.0;
                if (!GetValue(dValue, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                        apScriptLocals, true))
                    return false;
                if (apScript->GetInitialized())
                    *va_arg(args, float*) = (float)dValue;
                break;
            }
            case SCRIPT_PARAM_AXIS:
                if (apScript->GetInitialized())
                    *va_arg(args, char*) = apCompiledParams[auiOffset];
                auiOffset++;
                break;
            case SCRIPT_PARAM_FORM_TYPE:
            {
                UInt16 usValue = *(UInt16*)(apCompiledParams + auiOffset);
                auiOffset += 2;
                if (apScript->GetInitialized())
                    *va_arg(args, UInt8*) = (UInt8)usValue;
                break;
            }
            case SCRIPT_PARAM_ACTOR_VALUE:
            case SCRIPT_PARAM_ANIM_GROUP:
            case SCRIPT_PARAM_SEX:
            case SCRIPT_PARAM_CRIME_TYPE:
            {
                SInt16 sValue = *(UInt16*)(apCompiledParams + auiOffset);
                auiOffset += 2;
                if (apScript->GetInitialized())
                    *va_arg(args, SInt32*) = sValue;
                break;
            }
            default:
                return false;
            }
        }
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FB430 XB1.2.1 ? PC1.2 0x004FB4E0 PC1.1 0x004F14D0 PC1.0 0x004F19B0 XB1.0 ?.
void Script::ClearOptimizations()
{
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pNode = &listRefObjects;
    while (pNode)
    {
        if (pNode->IsEmpty())
            break;
        SCRIPT_REFERENCED_OBJECT* pVar = (SCRIPT_REFERENCED_OBJECT*)pNode->m_item;
        if (pVar && pVar->uiVariableID)
            pVar->pForm = 0;
        pNode = pNode->m_pkNext;
    }
}

// FUNCTION PC1.2.1 0x004FB460 XB1.2.1 ? PC1.2 0x004FB510 PC1.1 0x004EFC20 PC1.0 0x004F1050 XB1.0 ?.
template <>
NiTPointerListBase<NiTPointerAllocator<UInt32>, Script * >::~NiTPointerListBase()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x004FBF60 XB1.2.1 ? PC1.2 0x004FC0B0 PC1.1 F0x004EFC20 PC1.0 F0x004F1050 XB1.0 ?.

// FUNCTION PC1.2.1 0x004FBF70 XB1.2.1 ? PC1.2 0x004FC0C0 PC1.1 0x004F1A80 PC1.0 0x004F1F60 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FC040 XB1.2.1 0x82241E80 PC1.2 0x004FC190 PC1.1 0x004F1BA0 PC1.0 0x004F2070 XB1.0 ?.
void Script::CopyReferencedObjectList(BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pCopyFromList, BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pCopyToList, Script* apOwner)
{
    if (!pCopyToList)
        return;
    for (BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pNode = pCopyFromList; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->IsEmpty())
            return;
        SCRIPT_REFERENCED_OBJECT* pNewRefObject = new SCRIPT_REFERENCED_OBJECT(*(SCRIPT_REFERENCED_OBJECT*)pNode->m_item);
        pCopyToList->Append(pNewRefObject);
    }
}

// Zeroed form-heap allocation of auiCount * auiSize bytes.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82243A08 PC1.2 INLINEE PC1.1 0x004EF910 PC1.0 0x004EFDF0 XB1.0 ?.
// 1.2 inlines its only call in Script::Load: internal linkage there; 1.0/1.1 call the copy.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
static
#endif
void* Script_Calloc(UInt32 auiCount, UInt32 auiSize)
{
    UInt32 uiBytes = auiCount * auiSize;
    void* pData = g_formHeap.AllocateMemory(uiBytes, 1);
    memset(pData, 0, uiBytes);
    return pData;
}

// FUNCTION PC1.2.1 0x004FC980 XB1.2.1 ? PC1.2 0x004FCAD0 PC1.1 0x004F24B0 PC1.0 0x004F2980 XB1.0 ?.
Script::~Script()
{
    g_formHeap.FreeIfNotNull(m_data);
    void* oldText = m_text;
    g_formHeap.FreeIfNotNull(oldText);
    ClearVariableList();
    ClearAllReferenceObjects();
    TESForm::ClearData();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline ACTION_OBJECT* ScriptLocals::GetActionObject(TESForm* apActionForm, bool abReturnDefault)
{
    ACTION_OBJECT* pDefault = 0;
    for (BSSimpleList<ACTION_OBJECT*>* pNode = m_pActionList; pNode; pNode = pNode->m_pkNext)
    {
        ACTION_OBJECT* pEvent = pNode->m_item;
        if (!pEvent)
            break;
        if (pEvent->pForm == apActionForm)
            return pEvent;
        if (abReturnDefault && !pEvent->pForm)
            pDefault = pEvent;
    }
    return pDefault;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FC940 XB1.2.1 0x82241410 PC1.2 0x004FCA90 PC1.1 0x004F2470 PC1.0 0x004F2940 XB1.0 ?.
void Script::ClearData()
{
    g_formHeap.FreeIfNotNull(m_data);
    g_formHeap.FreeIfNotNull(GetText());
    ClearVariableList();
    ClearAllReferenceObjects();
    TESForm::ClearData();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004FC6C0 XB1.2.1 0x82241488 PC1.2 0x004FC810 PC1.1 0x004F2200 PC1.0 0x004F26D0 XB1.0 ?.
void Script::ClearVariableList()
{
    BSSimpleList<ScriptVariable*>* pList = &listVariables;
    while (pList && !pList->IsEmpty())
    {
        delete pList->m_item;
        pList->RemoveHead();
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004FC730 XB1.2.1 0x82241520 PC1.2 0x004FC880 PC1.1 0x004F2260 PC1.0 0x004F2730 XB1.0 ?.
void Script::ClearAllReferenceObjects()
{
    if (Script::pLastRefSearchScript == this)
        Script::pLastRefSearchScript = 0;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pList = &listRefObjects;
    while (pList && !pList->IsEmpty())
    {
        delete pList->m_item;
        pList->RemoveHead();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FC7A0 XB1.2.1 0x822415B8 PC1.2 0x004FC8F0 PC1.1 0x004F22D0 PC1.0 0x004F27A0 XB1.0 ?.
void Script::CopyResultScript(Script* apScriptToCopy)
{
    if (!apScriptToCopy)
        return;
    m_header = apScriptToCopy->m_header;
    this->m_header.variableCount = 0;
    SetCompileData(m_header.dataSize, apScriptToCopy->m_data);
    ClearAllReferenceObjects();
    CopyReferencedObjectList(apScriptToCopy->GetReferencedObjectList(), GetReferencedObjectList(), this);
    ClearVariableList();
    if (apScriptToCopy->GetText())
        SetText(apScriptToCopy->m_text);
    else
    {
        if (this->m_text)
            g_formHeap.FreeIfNotNull(GetText());
        m_text = 0;
    }
    SetInitialized(apScriptToCopy->GetInitialized());
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F9DF0 XB1.2.1 0x822416A0 PC1.2 0x004F9E80 PC1.1 0x004EF9C0 PC1.0 0x004EFEA0 XB1.0 ?.
void Script::SetCompileData(UInt32 auiDataSize, char* apCompileData)
{
    g_formHeap.FreeIfNotNull(m_data);
    this->m_data = 0;
    m_header.dataSize = auiDataSize;
    if (auiDataSize)
    {
        char* pData = (char*)g_formHeap.AllocateMemory(auiDataSize, 1);
        memset(pData, 0, auiDataSize);
        m_data = pData;
        memcpy(pData, apCompileData, this->m_header.dataSize);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FC850 XB1.2.1 0x82241708 PC1.2 0x004FC9A0 PC1.1 0x004F2380 PC1.0 0x004F2850 XB1.0 ?.
void Script::Init(ScriptCompileData* apCompileData)
{
    InitItem();
    if (apCompileData->cScriptName.Length() == 0)
    {
        SetDelete(true);
        return;
    }
    if (NeedsUpdate(apCompileData))
    {
        SetFormEditorID(apCompileData->cScriptName.m_data);
        m_header = apCompileData->header;
        SetCompileData(this->m_header.dataSize, (char*)apCompileData->pOutput);
        ClearAllReferenceObjects();
        ClearVariableList();
        if (m_header.dataSize)
        {
            CopyReferencedObjectList(&apCompileData->listRefObjects, GetReferencedObjectList(), this);
            CopyVariableList(&apCompileData->listVariables, GetVariableList(), this);
        }
        SetDelete(false);
        SetAltered(true);
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004FC0D0 XB1.2.1 0x82242038 PC1.2 0x004FC220 PC1.1 0x004F1C30 PC1.0 0x004F2100 XB1.0 ?.
bool Script::Load(TESFile* pFile)
{
    ScriptVariable* pNewVariable = 0;
    if (pFile->GetTESForm() != SCPT_ID)
        return false;
    LoadForm(pFile);
    for (SInt32 chunkid = pFile->GetTESChunk(); chunkid; chunkid = pFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(pFile->GetChunkSize());
                pFile->GetChunkData(pMessage, 0x200);
                SetName(pMessage);
            }
            break;
        case 'ADCS':
            {
                UInt32 size = pFile->GetChunkSize();
                m_data = (char*)Script_Calloc(1, size);
                memset(m_data, 0, size);
                pFile->GetChunkData(this->m_data, 0);
            }
            break;
        case 'DSLS':
            pNewVariable = new ScriptVariable;
            pNewVariable->Load(pFile);
            GetVariableList()->Append(pNewVariable);
            break;
        case 'MANR':
            {
                UInt32 unused;
                pFile->GetChunkData(unused);
            }
            break;
        case 'ORCS':
        case 'VRCS':
            {
                SCRIPT_REFERENCED_OBJECT* pNewItem = new SCRIPT_REFERENCED_OBJECT;
                UInt32 tempID;
                pFile->GetChunkData(tempID);
                if (chunkid == 'ORCS')
                    pNewItem->pForm = (TESForm*)(uintptr_t)tempID;
                else
                    pNewItem->uiVariableID = tempID;
                GetReferencedObjectList()->Append(pNewItem);
            }
            break;
        case 'RVCS':
            if (pNewVariable)
            {
                char* pMessage = (char*)_alloca(pFile->GetChunkSize());
                pFile->GetChunkData(pMessage, 0x200);
                pNewVariable->cName.Set(pMessage, 0);
            }
            break;
        case 'RHCS':
            pFile->GetChunkData(&m_header, 0);
            break;
        }
        if (!pFile->NextChunk())
            break;
    }
    if (!m_data)
        Warning("Script '%s' in file '%s' has not been compiled.\r\n", GetFormEditorID(), pFile->GetFilename());
    return true;
}

// Draws the script profiler: totals over the scripts with a positive run time, then each such script by decreasing
// time, while the console is closed.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006AA320 XB1.2.1 ? PC1.2 F0x004FB570 PC1.1 F0x00859B00 PC1.0 F0x00856300 XB1.0 ?.
// FUNCTION PC1.2.1 0x004FC360 XB1.2.1 ? PC1.2 0x004FC4B0 PC1.1 0x004F1EB0 PC1.0 0x004F2380 XB1.0 ?.
void Script::DisplayDebugText(SInt32 aiLineHeight, SInt32* apLeftY, SInt32* apRightY)
{
	char acBuffer[400];
	SInt32 iLeftY = *apLeftY;
	SInt32 iRightY = *apRightY;
	float fTotal = 0.0f;
	UInt32 uiQuest = 0;
	UInt32 uiActive = 0;
	UInt32 uiMagic = 0;
	if (!pDataHandler)
		return;
	BSSimpleList<Script*>* pNode = pDataHandler->GetScriptList();
	NiTPointerList<Script*> kSorted;
	if (pNode && !pNode->IsEmpty())
	{
		for (; pNode;
			pNode = pNode->m_pkNext)
		{
			Script* pScript = (Script*)pNode->m_item;
			float fTime = pScript->GetProfilerTimer();
			if (fTime > 0.0f)
			{
				fTotal += fTime;
				uiActive++;
				if (pScript->m_header.bIsQuestScript)
					uiQuest++;
				else if (pScript->m_header.bIsMagicEffectScript)
					uiMagic++;
				if (!kSorted.m_uiCount)
					kSorted.AddHead(pScript);
				else
				{
					NiTListItem<Script*>* pPos = kSorted.m_pkHead;
					while (pPos)
					{
						Script* pOther = pPos->m_element;
						float fOther = pOther->GetProfilerTimer();
						if (fOther < fTime)
						{
							kSorted.InsertBefore(pPos, pScript);
							break;
						}
						pPos = pPos->m_pkNext;
						if (!pPos)
							kSorted.AddTail(pScript);
					}
				}
			}
		}
		Interface::Print("Script Profiler", (float)iDebugTextLeftRightOffset.uValue.i, (float)iLeftY, 1, -1);
		iLeftY += aiLineHeight;
		if (!MenuConsole::Instance(true)->IsVisible())
		{
			sprintf(acBuffer, "Active: %d (Quest: %d, Magic: %d)Seconds: %0.4f Percentage: %0.2f%%", uiActive, uiQuest,
#if OBLIVION_VERSION < OBLIVION_1_2_0214
				uiMagic, (double)fTotal, fTotal / appTimer.GetSeconds() * 100.0f);
#else
				uiMagic, (double)fTotal, fTotal / appTimer.GetSeconds() * 100.0);
#endif
			Interface::Print(acBuffer, (float)iDebugTextLeftRightOffset.uValue.i, (float)iLeftY, 1, -1);
			iLeftY += aiLineHeight;
			NiTListItem<Script*>* pPos = kSorted.m_pkHead;
			while (pPos)
			{
				Script* pScript = pPos->m_element;
				const char* pPrefix;
				if (pScript->m_header.bIsQuestScript)
					pPrefix = "Quest: ";
				else if (pScript->m_header.bIsMagicEffectScript)
					pPrefix = "Magic: ";
				else
					pPrefix = "";
				sprintf(acBuffer, "%s%s -> Seconds: %0.6f Percentage: %0.3f%%", pPrefix, pScript->GetFormEditorID(),
#if OBLIVION_VERSION < OBLIVION_1_2_0214
				(double)pScript->GetProfilerTimer(), pScript->GetProfilerTimer() / appTimer.GetSeconds() * 100.0f);
#else
				(double)pScript->GetProfilerTimer(), pScript->GetProfilerTimer() / appTimer.GetSeconds() * 100.0);
#endif
				Interface::Print(acBuffer, (float)iDebugTextLeftRightOffset.uValue.i, (float)iLeftY, 1, -1);
				iLeftY += aiLineHeight;
				if (iLeftY > Renderer::GetScreenHeight() - 10)
					break;
				pPos = pPos->m_pkNext;
			}
			kSorted.RemoveAll();
			*apLeftY = iLeftY;
			*apRightY = iRightY;
		}
	}
}

// FUNCTION PC1.2.1 F0x00573880 XB1.2.1 ? PC1.2 F0x0057D1F0 PC1.1 F0x00570F30 PC1.0 F0x00564B40 XB1.0 ?.
// FUNCTION PC1.2.1 F0x00589640 XB1.2.1 ? PC1.2 F0x004FB5C0 PC1.1 F0x00859B40 PC1.0 F0x0053FE10 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00519320 XB1.2.1 0x82242458 PC1.2 0x00519580 PC1.1 0x0050E5B0 PC1.0 0x0050EA70 XB1.0 ?.
bool Script::SaveEdit(TESFile* pFile)
{
    return TESForm::Save(pFile);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F9E50 XB1.2.1 0x822424A8 PC1.2 0x004F9EE0 PC1.1 0x004EFA60 PC1.0 0x004EFF40 XB1.0 ?.
void Script::SetText(const char* newText)
{
    if (m_text)
        g_formHeap.FreeIfNotNull(this->m_text);
    if (newText)
    {
        UInt32 iSize = strlen(newText);
        char* pText = (char*)g_formHeap.AllocateMemory(iSize + 1, 1);
        memset(pText, 0, iSize + 1);
        m_text = pText;
        memcpy(pText, newText, iSize);
    }
    else
        m_text = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F9F00 XB1.2.1 ? PC1.2 0x004F9F90 PC1.1 0x004EFB20 PC1.0 0x004F0000 XB1.0 ?.
void Script::RunScriptEffectStart(TESObjectREFR* apTargetRef, ScriptLocals* apEffectLocals)
{
    ScriptRunManager::Instance()->Run(this, apTargetRef, apEffectLocals, 0, 0, 1, 0, 0.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F9F30 XB1.2.1 ? PC1.2 0x004F9FC0 PC1.1 0x004EFB50 PC1.0 0x004F0030 XB1.0 ?.
void Script::RunScriptEffectFinish(TESObjectREFR* apTargetRef, ScriptLocals* apEffectLocals)
{
    ScriptRunManager::Instance()->Run(this, apTargetRef, apEffectLocals, 0, 0, 0, 1, 0.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F9F60 XB1.2.1 ? PC1.2 0x004F9FF0 PC1.1 0x004EFB80 PC1.0 0x004F0060 XB1.0 ?.
void Script::RunScriptEffectUpdate(TESObjectREFR* apTargetRef, ScriptLocals* apEffectLocals, float afSecondsElapsed)
{
    ScriptRunManager::Instance()->Run(this, apTargetRef, apEffectLocals, 0, 0, 0, 0, afSecondsElapsed);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float Script::GetProfilerTimer()
{
    return fProfilerTimer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<Script*>* TESDataHandler::GetScriptList()
{
    return &listScripts;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FBF90 XB1.2.1 0x82242B38 PC1.2 0x004FC0E0 PC1.1 0x004F1AA0 PC1.0 0x004F1F80 XB1.0 ?.
bool Script::SetActionFlag(TESForm* apActionForm, ExtraDataList* apExtra, uintptr_t aiFlag)
{
    bool result = false;
#ifdef VIBLIVION_OBSE
    OBSEHooks::GameEvent((UInt32)aiFlag, apExtra, apActionForm);  // OBSE's game events (OnHit, OnDeath...)
#endif
    if (apExtra && apExtra->GetScriptLocals())
    {
        ScriptLocals* locals = apExtra->GetScriptLocals();
        result = locals->SetActionFlag(apActionForm, aiFlag);
    }
    return result;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004FB4C0 XB1.2.1 ? PC1.2 0x004FB610 PC1.1 0x004F1AE0 PC1.0 0x004F1FC0 XB1.0 ?.
BSStringT<char>& BSStringT<char>::SetFromString(const BSStringT<char>& other)
{
    Set(other.m_data, 0);
    return *this;
}
