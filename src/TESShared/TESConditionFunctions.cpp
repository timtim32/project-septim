// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESConditionFunctions.cpp).
#include "BSHavok/bhkBlendController.h"
#ifdef VIBLIVION_OBSE
class TESRace;
bool OBSE_IsRaceAlias(TESRace* charRace, TESRace* aliasRace);   // Commands_Race.cpp
#endif
#include "BSHavok/bhkCharacterController.h"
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
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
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
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Misc/calendar.h"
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
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/PersuasionMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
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
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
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
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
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
#include "TESShared/TESIdleManager.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "TESShared/GlobalFunc.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"

// GLOBAL PC1.2.1 0x00B0A1A8 XB1.2.1 ? PC1.2 0x00B0A1A8 PC1.1 0x00ACB270 PC1.0 0x00AB5C70 XB1.0 ?. Name src: OR PDB
const char* actorValueNames[72] = { "Strength", "Intelligence", "Willpower", "Agility", "Speed", "Endurance", "Personality", "Luck", "Health", "Magicka", "Fatigue", "Encumbrance", "Armorer", "Athletics", "Blade", "Block", "Blunt", "HandToHand", "HeavyArmor", "Alchemy", "Alteration", "Conjuration", "Destruction", "Illusion", "Mysticism", "Restoration", "Acrobatics", "LightArmor", "Marksman", "Mercantile", "Security", "Sneak", "Speechcraft", "Aggression", "Confidence", "Energy", "Responsibility", "Bounty", "Fame", "Infamy", "MagickaMultiplier", "NightEyeBonus", "AttackBonus", "DefendBonus", "CastingPenalty", "Blindness", "Chameleon", "Invisibility", "Paralysis", "Silence", "Confusion", "DetectItemRange", "SpellAbsorbChance", "SpellReflectChance", "SwimSpeedMultiplier", "WaterBreathing", "WaterWalking", "StuntedMagicka", "DetectLifeRange", "ReflectDamage", "Telekinesis", "ResistFire", "ResistFrost", "ResistDisease", "ResistMagic", "ResistNormalWeapons", "ResistParalysis", "ResistPoison", "ResistShock", "Vampirism", "Darkness", "ResistWaterDamage" };
// Cache of the last GetInFaction query.
// GLOBAL PC1.2.1 0x00B3619C XB1.2.1 ? PC1.2 0x00B3619C PC1.1 0x00AF3DB4 PC1.0 0x00ADB82C XB1.0 ?. Name src: OR PDB
TESObjectREFR* pInFactionRef;
// GLOBAL PC1.2.1 0x00B36198 XB1.2.1 ? PC1.2 0x00B36198 PC1.1 0x00AF3DB0 PC1.0 0x00ADB828 XB1.0 ?. Name src: OR PDB
TESFaction* pFaction;
// GLOBAL PC1.2.1 0x00B361A0 XB1.2.1 ? PC1.2 0x00B361A0 PC1.1 0x00AF3DB8 PC1.0 0x00ADB830 XB1.0 ?. Name src: OR PDB
float fInFaction;
// Cache of the last GetInCell query.
// GLOBAL PC1.2.1 0x00B3618C XB1.2.1 ? PC1.2 0x00B3618C PC1.1 0x00AF3DA4 PC1.0 0x00ADB81C XB1.0 ?. Name src: OR PDB
TESObjectREFR* pInCellRef;
// GLOBAL PC1.2.1 0x00B36190 XB1.2.1 ? PC1.2 0x00B36190 PC1.1 0x00AF3DA8 PC1.0 0x00ADB820 XB1.0 ?. Name src: OR PDB
TESObjectCELL* pInCell;
// GLOBAL PC1.2.1 0x00B36194 XB1.2.1 ? PC1.2 0x00B36194 PC1.1 0x00AF3DAC PC1.0 0x00ADB824 XB1.0 ?. Name src: OR PDB
float fInCell;
// Two more condition result caches of the same shape.
// GLOBAL PC1.2.1 0x00B36180 XB1.2.1 ? PC1.2 0x00B36180 PC1.1 0x00AF3D98 PC1.0 0x00ADB810 XB1.0 ?. Name src: OR PDB
TESObjectREFR* pDispositionActor;
// GLOBAL PC1.2.1 0x00B36184 XB1.2.1 ? PC1.2 0x00B36184 PC1.1 0x00AF3D9C PC1.0 0x00ADB814 XB1.0 ?. Name src: OR PDB
TESForm* pDispositionTarget;
// GLOBAL PC1.2.1 0x00B36188 XB1.2.1 ? PC1.2 0x00B36188 PC1.1 0x00AF3DA0 PC1.0 0x00ADB818 XB1.0 ?. Name src: OR PDB
float fDisposition;
// GLOBAL PC1.2.1 0x00B361A4 XB1.2.1 ? PC1.2 0x00B361A4 PC1.1 0x00AF3DBC PC1.0 0x00ADB834 XB1.0 ?. Name src: OR PDB
TESObjectREFR* pIsPlayableRaceRef;
// GLOBAL PC1.2.1 0x00B361A8 XB1.2.1 ? PC1.2 0x00B361A8 PC1.1 0x00AF3DC0 PC1.0 0x00ADB838 XB1.0 ?. Name src: OR PDB
float fIsPlayableRace;

// Whether a form is a reference.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool Script_IsReference(TESForm* apForm)
{
    return TESObjectREFR::IsReferenceFormType((ENUM_FORM_ID)apForm->GetFormType());
}

// Form as a reference when it is one, else the default.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline TESObjectREFR* Script_ReferenceOr(void* apForm, TESObjectREFR* apDefault)
{
    if (apForm && Script_IsReference((TESForm*)apForm))
        return (TESObjectREFR*)apForm;
    return apDefault;
}

// Form as a reference when it is one.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline TESObjectREFR* Script_AsReference(void* apForm)
{
    TESObjectREFR* pRef = 0;
    if (apForm)
    {
        if (TESObjectREFR::IsReferenceFormType((ENUM_FORM_ID)((TESForm*)apForm)->GetFormType()))
            pRef = (TESObjectREFR*)apForm;
    }
    return pRef;
}

// Display name of a form, or an empty string.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline const char* Script_GetFormName(TESForm* apForm)
{
    TESFullName* pName = dynamic_cast<TESFullName*>(apForm);
    return pName ? pName->GetFullName() : "";
}

// Defined with the script functions.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F43C0 XB1.2.1 0x82237788 PC1.2 0x004F4420 PC1.1 0x004E9ED0 PC1.0 0x004EA390 XB1.0 ?.
bool Script::GetDistanceConditionFunction(CONDITION_FUNCTION_ARGS)
{
    if (apRefObject && apParam1)
        afReturnValue = apRefObject->GetDistanceFromReference((TESObjectREFR*)apParam1, true);
    if (m_bSystemOutput)
        Interface::PrintLine("GetDistance >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4410 XB1.2.1 0x822377F8 PC1.2 0x004F4470 PC1.1 0x004E9F20 PC1.0 0x004EA3E0 XB1.0 ?.
bool Script::GetPosConditionFunction(CONDITION_FUNCTION_ARGS)
{
    char cAxis = (char)(SInt32)(uintptr_t)apParam1;
    if (apRefObject)
    {
        NiPoint3 pos = apRefObject->GetLocationOnReference();
        switch (cAxis)
        {
        case 'X':
            afReturnValue = pos.x;
            break;
        case 'Y':
            afReturnValue = pos.y;
            break;
        case 'Z':
            afReturnValue = pos.z;
            break;
        }
        if (m_bSystemOutput)
            Interface::PrintLine("GetPos: %c >> %0.2f", cAxis, afReturnValue);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4490 XB1.2.1 0x82237970 PC1.2 0x004F44F0 PC1.1 0x004E9FA0 PC1.0 0x004EA460 XB1.0 ?.
bool Script::GetStartingPosConditionFunction(CONDITION_FUNCTION_ARGS)
{
    char cAxis = (char)(SInt32)(uintptr_t)apParam1;
    if (apRefObject)
    {
        NiPoint3 pos = apRefObject->GetStartingLocation();
        switch (cAxis)
        {
        case 'X':
            afReturnValue = pos.x;
            break;
        case 'Y':
            afReturnValue = pos.y;
            break;
        case 'Z':
            afReturnValue = pos.z;
            break;
        }
        if (m_bSystemOutput)
            Interface::PrintLine("GetStartingPos: %c >> %0.2f", cAxis, afReturnValue);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4500 XB1.2.1 0x82237A28 PC1.2 0x004F4560 PC1.1 0x004EA010 PC1.0 0x004EA4D0 XB1.0 ?.
bool Script::GetStartingAngleConditionFunction(CONDITION_FUNCTION_ARGS)
{
    char cAxis = (char)(SInt32)(uintptr_t)apParam1;
    if (apRefObject)
    {
        NiPoint3 pos = apRefObject->GetStartingAngle();
        switch (cAxis)
        {
        case 'X':
            afReturnValue = pos.x * 57.2957763671875f;
            break;
        case 'Y':
            afReturnValue = pos.y * 57.2957763671875f;
            break;
        case 'Z':
            afReturnValue = pos.z * 57.2957763671875f;
            break;
        }
        if (m_bSystemOutput)
            Interface::PrintLine("GetStartingAngle: %c >> %0.2f", cAxis, afReturnValue);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4570 XB1.2.1 0x82237AE8 PC1.2 0x004F45D0 PC1.1 0x004EA080 PC1.0 0x004EA540 XB1.0 ?.
bool Script::GetMenuModeConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    SInt32 uiMenu = (SInt32)(uintptr_t)apParam1;
    if (!uiMenu)
        afReturnValue = Interface::GetMenuMode();
    else if (Interface::IsTopMenuID((Interface::enumMenus)uiMenu))
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("MenuMode %d >> %0.2f", uiMenu, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F45D0 XB1.2.1 0x82237CD8 PC1.2 0x004F4630 PC1.1 0x004EA1D0 PC1.0 0x004EA690 XB1.0 ?.
bool Script::GetBaseActorValueConditionFunction(CONDITION_FUNCTION_ARGS)
{
    if (apRefObject && apRefObject->IsActor())
    {
        UInt32 uiAV = (UInt32)(uintptr_t)apParam1;
        afReturnValue = ((Actor*)apRefObject)->GetBaseActorValue((ActorValue::Index)uiAV);
        if (m_bSystemOutput)
            Interface::PrintLine("GetBaseActorValue: %s >> %0.2f", actorValueNames[uiAV], afReturnValue);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4640 XB1.2.1 0x82237D78 PC1.2 0x004F46A0 PC1.1 0x004EA240 PC1.0 0x004EA700 XB1.0 ?.
bool Script::GetFatiguePercentageConditionFunction(CONDITION_FUNCTION_ARGS)
{
    if (apRefObject && apRefObject->IsActor())
    {
        afReturnValue = ((Actor*)apRefObject)->GetFatiguePercentage();
        if (m_bSystemOutput)
            Interface::PrintLine("GetFatiguePercentage >> %0.2f", afReturnValue);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4690 XB1.2.1 0x82237E08 PC1.2 0x004F46F0 PC1.1 0x004EA290 PC1.0 0x004EA750 XB1.0 ?.
bool Script::GetWalkSpeedConditionFunction(CONDITION_FUNCTION_ARGS)
{
    if (apRefObject && apRefObject->IsActor())
    {
        afReturnValue = ((Actor*)apRefObject)->GetWalkSpeed();
        if (m_bSystemOutput)
            Interface::PrintLine("GetWalkSpeed >> %0.2f", afReturnValue);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F46E0 XB1.2.1 0x82237E98 PC1.2 0x004F4740 PC1.1 0x004EA2E0 PC1.0 0x004EA7A0 XB1.0 ?.
bool Script::GetCurrentTimeConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = appCalendar.GetHour();
    if (m_bSystemOutput)
        Interface::PrintLine("GetCurrentTime >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4720 XB1.2.1 0x82237F08 PC1.2 0x004F4780 PC1.1 0x004EA320 PC1.0 0x004EA7E0 XB1.0 ?.
bool Script::GetScaleConditionFunction(CONDITION_FUNCTION_ARGS)
{
    if (apRefObject)
    {
        afReturnValue = apRefObject->GetScale();
        if (m_bSystemOutput)
            Interface::PrintLine("GetScale >> %0.2f", afReturnValue);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F4760 XB1.2.1 0x82238478 PC1.2 0x004F47C0 PC1.1 0x004EA3E0 PC1.0 0x004EA8A0 XB1.0 ?.
bool Script::GetLockedConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject)
    {
        REFR_LOCK* pLock = apRefObject->GetLock();
        if (pLock && pLock->IsLocked())
            afReturnValue = 1.0;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetLocked >> %0.f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F47B0 XB1.2.1 0x82238520 PC1.2 0x004F4810 PC1.1 0x004EA440 PC1.0 0x004EA900 XB1.0 ?.
bool Script::GetLockLevelConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject)
    {
        REFR_LOCK* pLock = apRefObject->GetLock();
        if (pLock)
            afReturnValue = (float)pLock->GetLevel();
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetLockLevel >> %0.f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4800 XB1.2.1 0x822385B0 PC1.2 0x004F4860 PC1.1 0x004EA4A0 PC1.0 0x004EA960 XB1.0 ?.
bool Script::GetDiseaseConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (m_bSystemOutput)
        Interface::PrintLine("UNIMPLEMENTED: GetDisease >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4830 XB1.2.1 0x82238600 PC1.2 0x004F4890 PC1.1 0x004EA4E0 PC1.0 0x004EA9A0 XB1.0 ?.
bool Script::GetVampireConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && ((Actor*)apRefObject)->IsVampire())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetVampire >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4890 XB1.2.1 0x82238CD0 PC1.2 0x004F48F0 PC1.1 0x004EA7D0 PC1.0 0x004EAC90 XB1.0 ?.
bool Script::GetDeadConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && apRefObject->IsDead(true))
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetDead >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F48F0 XB1.2.1 0x82238D90 PC1.2 0x004F4950 PC1.1 0x004EA830 PC1.0 0x004EACF0 XB1.0 ?.
bool Script::GetItemCountConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESForm* pForm = (TESForm*)apParam1;
    TESForm* pobject = 0;
    if (pForm && pForm->IsBoundObject())
        pobject = pForm;
    if (apRefObject && pobject)
    {
        TESContainer* pCont = apRefObject->HasContainer();
        if (pCont)
        {
            InventoryChanges* pchange = InventoryChanges::GetInventoryChanges(apRefObject, pCont);
            if (pchange)
                afReturnValue = abs(pchange->GetObjectCount((TESBoundObject*)pobject));
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetItemCount >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F4980 XB1.2.1 0x82238E78 PC1.2 0x004F49E0 PC1.1 0x004EA8C0 PC1.0 0x004EAD80 XB1.0 ?.
bool Script::GetEquippedConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        Actor* ptarget = (Actor*)apRefObject;
        if (apParam1)
        {
            TESContainer* pCont = ptarget->HasContainer();
            if (pCont)
            {
                InventoryChanges* pchange = InventoryChanges::GetInventoryChanges(ptarget, pCont);
                if (pchange && pchange->WearingObject((TESBoundObject*)apParam1, false))
                    afReturnValue = 1.0;
            }
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetEquipped >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F4A00 XB1.2.1 0x82238F40 PC1.2 0x004F4A60 PC1.1 0x004EA940 PC1.0 0x004EAE00 XB1.0 ?.
bool Script::GetGoldConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESForm* pform = pDataHandler->LookupForm(0xF);
    if (apRefObject && pform)
    {
        TESContainer* pCont = apRefObject->HasContainer();
        if (pCont)
        {
            InventoryChanges* pchange = InventoryChanges::GetInventoryChanges(apRefObject, pCont);
            if (pchange)
                afReturnValue = pchange->GetObjectCount((TESBoundObject*)pform);
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetGold >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4A80 XB1.2.1 0x82239010 PC1.2 0x004F4AE0 PC1.1 0x004EA9C0 PC1.0 0x004EAE80 XB1.0 ?.
bool Script::GetSleepingConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        switch (apRefObject->GetSitSleepState())
        {
        case SIT_SLEEP_WANT_TO_WAKE:
            afReturnValue += 1.0;
        case SIT_SLEEP_IS_SLEEPING:
            afReturnValue += 1.0;
        case SIT_SLEEP_WANT_TO_SLEEP:
        case SIT_SLEEP_WAITING_FOR_SLEEP_ANIM:
            afReturnValue += 1.0;
        case SIT_SLEEP_LOAD_SLEEP_IDLE:
            afReturnValue += 1.0;
            break;
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetSleeping >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F4B10 XB1.2.1 0x822394E0 PC1.2 0x004F4B70 PC1.1 0x004EAC90 PC1.0 0x004EB150 XB1.0 ?.
bool Script::GetTalkedToPCConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESObjectREFR* pActor;
    if (apRefObject)
    {
        if (apRefObject->IsActor())
            pActor = apRefObject;
        else
            pActor = 0;
    }
    else
        pActor = (TESObjectREFR*)apParam1;
    if (pActor && pActor->GetHasSpokenFlag())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetTalkedToPC >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4B70 XB1.2.1 0x82239748 PC1.2 0x004F4BD0 PC1.1 0x004EADE0 PC1.0 0x004EB2A0 XB1.0 ?.
bool Script::GetStageConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESQuest* pQuest = (TESQuest*)apParam1;
    if (pQuest)
        afReturnValue = (float)pQuest->GetCurrentStage();
    if (m_bSystemOutput)
        Interface::PrintLine("GetStage >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4BC0 XB1.2.1 0x822397B8 PC1.2 0x004F4C20 PC1.1 0x004EAE30 PC1.0 0x004EB2F0 XB1.0 ?.
bool Script::GetStageDoneConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESQuest* pQuest = (TESQuest*)apParam1;
    if (pQuest && pQuest->IsStageDone((UInt8)(UInt32)(uintptr_t)apParam2))
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetStageDone >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4C10 XB1.2.1 0x82239A48 PC1.2 0x004F4C70 PC1.1 0x004EAE80 PC1.0 0x004EB340 XB1.0 ?.
bool Script::GetAlarmedConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && !_stricmp(((Actor*)apRefObject)->GetCurrentPackageType(), "Alarm"))
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetAlarmed >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4C80 XB1.2.1 0x82239FF0 PC1.2 0x004F4CE0 PC1.1 0x004EB130 PC1.0 0x004EB5F0 XB1.0 ?.
bool Script::GetAttackedConditionFunction(CONDITION_FUNCTION_ARGS)
{
    if (apRefObject && apRefObject->IsActor())
        afReturnValue = ((Actor*)apRefObject)->HasBeenAttacked();
    if (m_bSystemOutput)
        Interface::PrintLine("GetAttacked >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4CE0 XB1.2.1 0x8223ABC0 PC1.2 0x004F4D40 PC1.1 0x004EB620 PC1.0 0x004EBAE0 XB1.0 ?.
bool Script::GetIsIDConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESForm* pForm = (TESForm*)apParam1;
    TESForm* pBase = 0;
    if (pForm && pForm->IsBoundObject())
        pBase = pForm;
    if (apRefObject && pBase && apRefObject->GetObjectReference() == pBase)
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsID >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4D50 XB1.2.1 0x8223AC80 PC1.2 0x004F4DB0 PC1.1 0x004EB690 PC1.0 0x004EBB50 XB1.0 ?.
bool Script::GetIsUsedItemConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESForm* pItem = (TESForm*)apParam1;
    if (pItem && TESIdleManager::GetUsedItem() == pItem)
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsUsedItem >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4DA0 XB1.2.1 0x8223AD80 PC1.2 0x004F4E00 PC1.1 0x004EB740 PC1.0 0x004EBC00 XB1.0 ?.
bool Script::GetUsedItemLevelConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = TESIdleManager::GetUsedItemLevel();
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsUsedItemLevel >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4DE0 XB1.2.1 0x8223ADE0 PC1.2 0x004F4E40 PC1.1 0x004EB780 PC1.0 0x004EBC40 XB1.0 ?.
bool Script::GetUsedItemActivateConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (TESIdleManager::GetUsedItemActivate())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsUsedItemActivate >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F4EF0 XB1.2.1 0x8223B368 PC1.2 0x004F4F50 PC1.1 0x004EBA60 PC1.0 0x004EBF20 XB1.0 ?.
bool Script::GetRandomPercentConditionFunction(CONDITION_FUNCTION_ARGS)
{
    SInt32 irand = Random();
    afReturnValue = irand % 100;
    if (m_bSystemOutput)
        Interface::PrintLine("GetRandomPercent >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4F50 XB1.2.1 0x8223B3F8 PC1.2 0x004F4FB0 PC1.1 0x004EBAB0 PC1.0 0x004EBF70 XB1.0 ?.
bool Script::GetLevelConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
        afReturnValue = ((Actor*)apRefObject)->GetLevel();
    if (m_bSystemOutput)
        Interface::PrintLine("GetLevel >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4FB0 XB1.2.1 0x8223B4B0 PC1.2 0x004F5010 PC1.1 0x004EBB10 PC1.0 0x004EBFD0 XB1.0 ?.
bool Script::GetArmorRatingConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        afReturnValue = ((Actor*)apRefObject)->GetArmorRating();
        if (m_bSystemOutput)
            Interface::PrintLine("Armor Rating: %0.2f", afReturnValue);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5010 XB1.2.1 0x8223B558 PC1.2 0x004F5070 PC1.1 0x004EBB70 PC1.0 0x004EC030 XB1.0 ?.
bool Script::GetDeadCountConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apParam1)
    {
        afReturnValue = tes->GetDeadCount((TESActorBase*)apParam1);
        if (m_bSystemOutput)
            Interface::PrintLine("Dead Count: %0.2f", afReturnValue);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5060 XB1.2.1 0x8223B610 PC1.2 0x004F50C0 PC1.1 0x004EBBD0 PC1.0 0x004EC090 XB1.0 ?.
bool Script::GetAlertConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        afReturnValue = ((Actor*)apRefObject)->GetAlert();
        if (m_bSystemOutput)
            Interface::PrintLine("GetIsAlerted: %0.2f", afReturnValue);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F50C0 XB1.2.1 0x8223B8D0 PC1.2 0x004F5120 PC1.1 0x004EBDA0 PC1.0 0x004EC260 XB1.0 ?.
bool Script::IsWeaponOutConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && ((Actor*)apRefObject)->IsWeaponDrawn())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("Is Weapon Out >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F75F0 XB1.2.1 0x8223B9A0 PC1.2 0x004F7680 PC1.1 0x004EBE00 PC1.0 0x004EC2C0 XB1.0 ?.
bool Script::IsTorchOutConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        if (((Actor*)apRefObject)->GetCurrentAIProcess() && ((Actor*)apRefObject)->GetCurrentAIProcess()->GetCurrentTorch(true))
            afReturnValue = 1.0;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Is Torch Out >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F7650 XB1.2.1 0x8223BA68 PC1.2 0x004F76E0 PC1.1 0x004EBE70 PC1.0 0x004EC330 XB1.0 ?.
bool Script::IsShieldOutConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        if (((Actor*)apRefObject)->GetCurrentAIProcess() && ((Actor*)apRefObject)->GetCurrentAIProcess()->GetCurrentShield(true))
            afReturnValue = 1.0;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Is Shield Out >> %0.2f", afReturnValue);
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x004F5120 XB1.2.1 0x8223BB30 PC1.2 0x004F5180 PC1.1 0x004EBEE0 PC1.0 0x004EC3A0 XB1.0 ?.
bool Script::IsYieldingConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && (UInt8)((Actor*)apRefObject)->IsYielding())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("Is Yielding >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F76B0 XB1.2.1 0x8223BD90 PC1.2 0x004F7740 PC1.1 0x004EBF40 PC1.0 0x004EC400 XB1.0 ?.
bool Script::GetKnockedStateConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        apRefObject = (TESObjectREFR*)((Actor*)apRefObject)->GetCurrentAIProcess();
        MiddleHighProcess* pprocess = dynamic_cast<MiddleHighProcess*>((BaseProcess*)apRefObject);
        if (pprocess)
        {
            switch (pprocess->GetKnockState())
            {
            case KNOCK_STATE_NORMAL:
            case KNOCK_STATE_QUEUED:
            case KNOCK_STATE_GET_UP:
                afReturnValue = 0.0;
                break;
            case KNOCK_STATE_OUT:
            case KNOCK_STATE_OUT_LEAD_IN:
                afReturnValue = 1.0;
                break;
            }
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Get Knocked State >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F7750 XB1.2.1 0x8223BEB0 PC1.2 0x004F77E0 PC1.1 0x004EBFF0 PC1.0 0x004EC4B0 XB1.0 ?.
bool Script::GetWeaponAnimTypeConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        if (((Actor*)apRefObject)->GetCurrentAIProcess())
        {
            ItemChange* pweapdata = ((Actor*)apRefObject)->GetCurrentAIProcess()->GetCurrentWeapon(true);
            if (pweapdata && pweapdata->GetContainerObject() && pweapdata->GetContainerObject()->GetFormType() == WEAP_ID)
            {
                switch ((char)((TESObjectWEAP*)pweapdata->GetContainerObject())->GetWeaponType())
                {
                case WEAPON_BLADE_ONE_HAND:
                case WEAPON_BLUNT_ONE_HAND:
                    afReturnValue = 1.0;
                    break;
                case WEAPON_BLADE_TWO_HAND:
                case WEAPON_BLUNT_TWO_HAND:
                    afReturnValue = 2.0;
                    break;
                case WEAPON_MARKSMAN_BOW:
                    afReturnValue = 3.0;
                    break;
                }
            }
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Get Weapon Anim >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5180 XB1.2.1 0x8223C448 PC1.2 0x004F51E0 PC1.1 0x004EC3A0 PC1.0 0x004EC860 XB1.0 ?.
bool Script::IsWaitingConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && ((Actor*)apRefObject)->IsWaiting())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("Is Waiting >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F51E0 XB1.2.1 0x8223C4F8 PC1.2 0x004F5240 PC1.1 0x004EC400 PC1.0 0x004EC8C0 XB1.0 ?.
bool Script::IsIdlePlayingConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject)
    {
        Animation* panim = apRefObject->GetAnimation();
        if (panim && !panim->SpecialIdleDonePlaying())
            afReturnValue = 1.0;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Is Idle Playing >> %0.2f", afReturnValue);
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x004F5230 XB1.2.1 0x8223C680 PC1.2 0x004F5290 PC1.1 0x004EC500 PC1.0 0x004EC9C0 XB1.0 ?.
bool Script::GetCrimeGoldConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
        afReturnValue = ((Actor*)apRefObject)->GetCrimeGold();
    if (m_bSystemOutput)
        Interface::PrintLine("Actor Crime Gold is %.02f ", afReturnValue);
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x004F5290 XB1.2.1 0x8223C800 PC1.2 0x004F52F0 PC1.1 0x004EC5E0 PC1.0 0x004ECAA0 XB1.0 ?.
bool Script::CanPayCrimeGoldConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        Actor* pActor = (Actor*)apRefObject;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON) // Xbox: pre-1.2 float path
        double dGold = pActor->GetGoldAmount();
#else
        float dGold = pActor->GetGoldAmount();
#endif
        if (dGold >= pActor->GetCrimeGold())
            afReturnValue = 1.0;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Can Pay Crime Gold >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5310 XB1.2.1 0x8223C8E0 PC1.2 0x004F5370 PC1.1 0x004EC660 PC1.0 0x004ECB20 XB1.0 ?.
bool Script::IsTalkingConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && ((Actor*)apRefObject)->IsTalking())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("Talking >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5370 XB1.2.1 0x8223CED8 PC1.2 0x004F53D0 PC1.1 0x004ECA60 PC1.0 0x004ECF20 XB1.0 ?.
bool Script::IsTrespassingConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && ((Actor*)apRefObject)->IsTresPassing())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("Is Trespassing Value %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F53D0 XB1.2.1 0x8223CF98 PC1.2 0x004F5430 PC1.1 0x004ECAC0 PC1.0 0x004ECF80 XB1.0 ?.
bool Script::IsInMyOwnedCellConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && apRefObject->GetParentCell()
            && apRefObject->GetParentCell()->IsActorCellOwner((Actor*)apRefObject))
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("Is in owned cell value %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5440 XB1.2.1 0x8223D058 PC1.2 0x004F54A0 PC1.1 0x004ECB30 PC1.0 0x004ECFF0 XB1.0 ?.
bool Script::IsContinuingPackagePCNearConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
        afReturnValue = ((Actor*)apRefObject)->IsContinuingPackageforPC();
    if (m_bSystemOutput)
        Interface::PrintLine("is continuing package near PC value %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F54A0 XB1.2.1 0x8223D1F8 PC1.2 0x004F5500 PC1.1 0x004ECB90 PC1.0 0x004ED050 XB1.0 ?.
bool Script::HasFlamesConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->Get3D())
    {
        NiNode* pav = (NiNode*)apRefObject->Get3D();
        if (pav)
            afReturnValue = TESObjectREFR::HasFlames(pav->IsNode()) ? 1.0f : 0.0f;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("HasFlames >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5520 XB1.2.1 0x8223D2D8 PC1.2 0x004F5580 PC1.1 0x004ECC10 PC1.0 0x004ED0D0 XB1.0 ?.
bool Script::GetOpenStateConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject)
        afReturnValue = (float)apRefObject->GetDoorOpenState();
    if (m_bSystemOutput)
        Interface::PrintLine("GetOpenState >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5570 XB1.2.1 0x8223D490 PC1.2 0x004F55D0 PC1.1 0x004ECD10 PC1.0 0x004ED1D0 XB1.0 ?.
bool Script::GetDayOfWeekConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    afReturnValue = (SInt32)appCalendar.GetDayOfTheWeek();
    if (m_bSystemOutput)
        Interface::PrintLine("GetDayOfWeek >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F55C0 XB1.2.1 0x8223D500 PC1.2 0x004F5620 PC1.1 0x004ECD60 PC1.0 0x004ED220 XB1.0 ?.
bool Script::IsPCInJailConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (pPlayer->GetisInJail())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("IsPlayerInJail >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8050 XB1.2.1 0x8223D588 PC1.2 0x004F80E0 PC1.1 0x004ECDB0 PC1.0 0x004ED270 XB1.0 ?.
bool Script::IsPCSleepingConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    double dValue = pPlayer->IsSleeping() ? 1.0f : 0.0f;
    afReturnValue = dValue;
    if (m_bSystemOutput)
        Interface::PrintLine("IsPlayerSleeping >> %0.2f", dValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5600 XB1.2.1 0x8223D608 PC1.2 0x004F5660 PC1.1 0x004ECE00 PC1.0 0x004ED2C0 XB1.0 ?.
bool Script::IsPCAMurdererConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    afReturnValue = pPlayer->IsAMurderer() ? 1.0f : 0.0f;
    if (m_bSystemOutput)
        Interface::PrintLine("IsPlayerAMurderer >> %0.2f", afReturnValue);
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x004F5810 XB1.2.1 0x8223DF78 PC1.2 0x004F5870 PC1.1 0x004ED3F0 PC1.0 0x004ED8B0 XB1.0 ?.
bool Script::HasVampireFedConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && ((Actor*)apRefObject)->GetVampireFed())
    {
        afReturnValue = 1.0;
        ((Actor*)apRefObject)->SetVampireFed(false);
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Has Vampire Fed >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F5880 XB1.2.1 0x8223E0F8 PC1.2 0x004F58E0 PC1.1 0x004ED4C0 PC1.0 0x004ED980 XB1.0 ?.
bool Script::GetIsMyClassDefaultConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESClass* pclass = pPlayer->CalculateClassCharGen();
    if (pPlayer->GetClass() == pclass)
        afReturnValue = 2.0;
    else if (pclass && pclass->GetSpecialization() == pPlayer->GetClass()->GetSpecialization())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsMyClassDefault >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5900 XB1.2.1 0x8223E1A0 PC1.2 0x004F5960 PC1.1 0x004ED550 PC1.0 0x004EDA10 XB1.0 ?.
bool Script::GetGhostConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && ((Actor*)apRefObject)->GetGhost())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetGhost >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5960 XB1.2.1 0x8223E270 PC1.2 0x004F59C0 PC1.1 0x004ED5B0 PC1.0 0x004EDA70 XB1.0 ?.
bool Script::GetFameConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    afReturnValue = pPlayer->GetFame();
    if (m_bSystemOutput)
        Interface::PrintLine("Player Fame is %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F59B0 XB1.2.1 0x8223E2F8 PC1.2 0x004F5A10 PC1.1 0x004ED600 PC1.0 0x004EDAC0 XB1.0 ?.
bool Script::GetInfamyConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    afReturnValue = pPlayer->GetInfamy();
    if (m_bSystemOutput)
        Interface::PrintLine("Player Infamy is %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F5A00 XB1.2.1 0x8223E380 PC1.2 0x004F5A60 PC1.1 0x004ED650 PC1.0 0x004EDB10 XB1.0 ?.
bool Script::GetOffersServiceConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
    {
        pactor = (Actor*)apRefObject;
        if (pactor->OffersServicesPackage())
            afReturnValue = 1.0;
    }
    if (m_bSystemOutput)
    {
        if (!m_bSystemOutput)
            ;
        else if (afReturnValue != 0.0)
            Interface::PrintLine("%s  is offering services", pactor);
        else
            Interface::PrintLine("%s is not offering services", pactor);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5D80 XB1.2.1 0x8223F618 PC1.2 0x004F5DE0 PC1.1 0x004EDD90 PC1.0 0x004EE250 XB1.0 ?.
bool Script::IsXboxConditionFunction(CONDITION_FUNCTION_ARGS)
{
#ifdef XENON
    afReturnValue = 1.0;
#else
    afReturnValue = 0.0;
#endif
    if (m_bSystemOutput)
        Interface::PrintLine("IsXBox >> %1.0f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F8740 XB1.2.1 0x8223F790 PC1.2 0x004F87D0 PC1.1 0x004EDEB0 PC1.0 0x004EE370 XB1.0 ?.
bool Script::GetTimeDeadConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsDead(false) && apRefObject->IsActor())
    {
        if (((Actor*)apRefObject)->GetCurrentAIProcess())
        {
            float fdeadtime = ((Actor*)apRefObject)->GetCurrentAIProcess()->GetDeathTime();
            if (fdeadtime > 0.0f)
            {
                float fcurrtime = (float)appCalendar.GetDaysPassed() * 24.0f + appCalendar.GetHour();
                afReturnValue = fcurrtime - fdeadtime;
            }
        }
    }
    return true;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // Shivering Isles (1.2)
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F87F0 XB1.2.1 0x8223F8A0 PC1.2 0x004F8880 PC1.1 - PC1.0 - XB1.0 -.
bool Script::GetPlayerInSEWorldConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    bool* pInSE = &pPlayer->bInSEWorld;
    if (*pInSE)
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("The player %s in the SE world", *pInSE ? "is" : "is not");
    return true;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8890 XB1.2.1 0x822378C0 PC1.2 0x004F8920 PC1.1 0x004EDF90 PC1.0 0x004EE450 XB1.0 ?.
bool Script::GetAngleConditionFunction(CONDITION_FUNCTION_ARGS)
{
    char cAxis = (char)(SInt32)(uintptr_t)apParam1;
    if (apRefObject)
    {
        NiPoint3 pos = apRefObject->GetData()->Angle;
        switch (cAxis)
        {
        case 'X':
            afReturnValue = pos.x * 57.2957763671875f;
            break;
        case 'Y':
            afReturnValue = pos.y * 57.2957763671875f;
            break;
        case 'Z':
            afReturnValue = pos.z * 57.2957763671875f;
            break;
        }
        if (m_bSystemOutput)
            Interface::PrintLine("GetAngle: %c >> %0.2f", cAxis, afReturnValue);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8910 XB1.2.1 ? PC1.2 0x004F89A0 PC1.1 0x004EF060 PC1.0 0x004EF520 XB1.0 ?.
bool Script::SameFactionAsPCConditionFunction(CONDITION_FUNCTION_ARGS)
{
    return SameFactionConditionFunction(apRefObject, pPlayer, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8930 XB1.2.1 ? PC1.2 0x004F89C0 PC1.1 0x004EE010 PC1.0 0x004EE4D0 XB1.0 ?.
bool Script::SameRaceAsPCConditionFunction(CONDITION_FUNCTION_ARGS)
{
    return SameRaceConditionFunction(apRefObject, pPlayer, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8950 XB1.2.1 ? PC1.2 0x004F89E0 PC1.1 0x004EE030 PC1.0 0x004EE4F0 XB1.0 ?.
bool Script::SameSexAsPCConditionFunction(CONDITION_FUNCTION_ARGS)
{
    return SameSexConditionFunction(apRefObject, pPlayer, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F4E20 XB1.2.1 0x8223B078 PC1.2 0x004F4E80 PC1.1 0x004EB870 PC1.0 0x004EBD30 XB1.0 ?.
bool Script::GetDispositionConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
        pactor = (Actor*)apRefObject;
    Actor* ptarget = 0;
    if (apParam1 && ((TESObjectREFR*)apParam1)->IsActor())
        ptarget = (Actor*)apParam1;
    if (pactor && ptarget)
    {
        if (pactor == pDispositionActor && ptarget == pDispositionTarget)
            afReturnValue = fDisposition;
        else
        {
            SInt32 iDisposition = pactor->GetDisposition(ptarget);
            pDispositionTarget = ptarget;
            pDispositionActor = pactor;
            fDisposition = afReturnValue = iDisposition;
        }
        if (m_bSystemOutput)
            Interface::PrintLine("%.20s disposition to %.20s is %.1f", pactor->GetFullName(), ptarget->GetFullName(), afReturnValue);
    }
    return true;
}

// Name src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F7800 XB1.2.1 0x8223BFE8 PC1.2 0x004F7890 PC1.1 0x004EC0A0 PC1.0 0x004EC560 XB1.0 ?.
bool Script::GetWeaponSkillTypeConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        if (((Actor*)apRefObject)->GetCurrentAIProcess())
        {
            ItemChange* pweapdata = ((Actor*)apRefObject)->GetCurrentAIProcess()->GetCurrentWeapon(true);
            if (pweapdata && pweapdata->GetContainerObject() && pweapdata->GetContainerObject()->GetFormType() == WEAP_ID)
            {
                switch ((char)((TESObjectWEAP*)pweapdata->GetContainerObject())->GetWeaponType())
                {
                case WEAPON_BLADE_ONE_HAND:
                case WEAPON_BLADE_TWO_HAND:
                    afReturnValue = 1.0;
                    break;
                case WEAPON_BLUNT_ONE_HAND:
                case WEAPON_BLUNT_TWO_HAND:
                    afReturnValue = 2.0;
                    break;
                case WEAPON_MARKSMAN_BOW:
                    afReturnValue = 3.0;
                    break;
                }
            }
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Get Weapon Skill >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F78B0 XB1.2.1 0x8223C120 PC1.2 0x004F7940 PC1.1 0x004EC150 PC1.0 0x004EC610 XB1.0 ?.
bool Script::GetCurrentAIPackageConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && ((Actor*)apRefObject)->GetCurrentAIProcess()
        && ((Actor*)apRefObject)->GetCurrentPackage())
    {
        switch ((SInt8)((Actor*)apRefObject)->GetCurrentPackage()->GetPackType())
        {
        case 0:
            afReturnValue = 0.0;
            break;
        case 1:
            afReturnValue = 1.0;
            break;
        case 2:
            afReturnValue = 2.0;
            break;
        case 3:
            afReturnValue = 3.0;
            break;
        case 4:
            afReturnValue = 4.0;
            break;
        case 12:
            afReturnValue = 5.0;
            break;
        case 18:
            afReturnValue = 6.0;
            break;
        case 14:
            afReturnValue = 7.0;
            break;
        case 15:
            afReturnValue = 8.0;
            break;
        case 19:
            afReturnValue = 9.0;
            break;
        case 16:
            afReturnValue = 10.0;
            break;
        case 17:
            afReturnValue = 11.0;
            break;
        case 20:
            afReturnValue = 12.0;
            break;
        case 5:
            afReturnValue = 13.0;
            break;
        case 6:
            afReturnValue = 14.0;
            break;
        case 7:
            afReturnValue = 15.0;
            break;
        case 8:
            afReturnValue = 16.0;
            break;
        case 9:
            afReturnValue = 17.0;
            break;
        case 10:
            afReturnValue = 18.0;
            break;
        case 11:
            afReturnValue = 19.0;
            break;
        case 13:
            afReturnValue = 20.0;
            break;
        case 21:
            afReturnValue = 21.0;
            break;
        case 22:
            afReturnValue = 22.0;
            break;
        case 23:
            afReturnValue = 23.0;
            break;
        case 24:
            afReturnValue = 24.0;
            break;
        case 25:
            afReturnValue = 25.0;
            break;
        case 26:
            afReturnValue = 26.0;
            break;
        case 27:
            afReturnValue = 27.0;
            break;
        case 28:
            afReturnValue = 28.0;
            break;
        case 29:
            afReturnValue = 29.0;
            break;
        case 30:
            afReturnValue = 30.0;
            break;
        case 31:
            afReturnValue = 31.0;
            break;
        case 32:
            afReturnValue = 32.0;
            break;
        default:
            afReturnValue = -1.0;
            break;
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Current Process >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F7AF0 XB1.2.1 0x8223C598 PC1.2 0x004F7B80 PC1.1 0x004EC460 PC1.0 0x004EC920 XB1.0 ?.
bool Script::GetCrimeConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESObjectREFR* pcriminal = Script_AsReference(apParam1);
    if (apRefObject && apRefObject->IsActor() && pcriminal)
    {
        SInt32 iType = (SInt32)(uintptr_t)apParam2;
        if (iType > -1 && iType < 6)
        {
            if (g_processManager.IsCrimeinGlobalCrimeList((Actor*)apRefObject, (Actor*)pcriminal, (Actor*)apRefObject, (TESPackage::CRIME_TYPE)iType, 0, -1))
                afReturnValue = 1.0;
        }
        else if (g_processManager.IsCrimeinGlobalCrimeList((Actor*)apRefObject, (Actor*)pcriminal, (Actor*)apRefObject, TESPackage::CRIME_TYPE_NONE, 0, -1))
            afReturnValue = 1.0;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetCrime >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F7B90 XB1.2.1 0x8223C728 PC1.2 0x004F7C20 PC1.1 0x004EC560 PC1.0 0x004ECA20 XB1.0 ?.
bool Script::IsGuardConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->GetObjectReference()->GetFormType() == NPC__ID)
    {
        TESNPC* pNPC = (TESNPC*)apRefObject->GetObjectReference();
        if (pNPC && pNPC->GetClass() && pNPC->GetClass()->IsGuard())
            afReturnValue = 1.0;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Is Guard >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F7C00 XB1.2.1 0x8223C9A0 PC1.2 0x004F7C90 PC1.1 0x004EC6C0 PC1.0 0x004ECB80 XB1.0 ?.
bool Script::GetCurrentAIProcedureConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && ((Actor*)apRefObject)->GetCurrentAIProcess()
        && ((Actor*)apRefObject)->GetCurrentPackage())
    {
        BaseProcess* pProcess = ((Actor*)apRefObject)->GetCurrentAIProcess();
        UInt32 uiProcedure = ((Actor*)apRefObject)->GetCurrentPackage()->ePROCEDURE_TYPE;
        switch (Procedure_Action[uiProcedure][pProcess->GetProcedureIndexPackingRunning()])
        {
        case 0:
            afReturnValue = 0.0;
            break;
        case 2:
            afReturnValue = 1.0;
            break;
        case 3:
            afReturnValue = 2.0;
            break;
        case 13:
            afReturnValue = 3.0;
            break;
        case 12:
            afReturnValue = 4.0;
            break;
        case 16:
            afReturnValue = 5.0;
            break;
        case 20:
            afReturnValue = 6.0;
            break;
        case 1:
            afReturnValue = 7.0;
            break;
        case 4:
            afReturnValue = 8.0;
            break;
        case 18:
            afReturnValue = 9.0;
            break;
        case 5:
            afReturnValue = 10.0;
            break;
        case 6:
            afReturnValue = 11.0;
            break;
        case 7:
            afReturnValue = 12.0;
            break;
        case 9:
            afReturnValue = 13.0;
            break;
        case 8:
            afReturnValue = 14.0;
            break;
        case 15:
            afReturnValue = 15.0;
            break;
        case 10:
            afReturnValue = 16.0;
            break;
        case 44:
            afReturnValue = 17.0;
            break;
        case 11:
            afReturnValue = 18.0;
            break;
        case 14:
            afReturnValue = 19.0;
            break;
        case 17:
            afReturnValue = 20.0;
            break;
        case 22:
            afReturnValue = 21.0;
            break;
        case 23:
            afReturnValue = 22.0;
            break;
        case 24:
            afReturnValue = 23.0;
            break;
        case 25:
            afReturnValue = 24.0;
            break;
        case 26:
            afReturnValue = 25.0;
            break;
        case 27:
            afReturnValue = 26.0;
            break;
        case 29:
            afReturnValue = 27.0;
            break;
        case 30:
            afReturnValue = 28.0;
            break;
        case 31:
            afReturnValue = 29.0;
            break;
        case 32:
            afReturnValue = 30.0;
            break;
        case 33:
            afReturnValue = 31.0;
            break;
        case 34:
            afReturnValue = 32.0;
            break;
        case 35:
            afReturnValue = 33.0;
            break;
        case 36:
            afReturnValue = 34.0;
            break;
        case 37:
            afReturnValue = 35.0;
            break;
        case 38:
            afReturnValue = 36.0;
            break;
        case 39:
            afReturnValue = 37.0;
            break;
        case 40:
            afReturnValue = 38.0;
            break;
        case 41:
            afReturnValue = 39.0;
            break;
        case 42:
            afReturnValue = 40.0;
            break;
        default:
            afReturnValue = -1.0;
            break;
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Procedure >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F7EF0 XB1.2.1 0x8223CD70 PC1.2 0x004F7F80 PC1.1 0x004EC9B0 PC1.0 0x004ECE70 XB1.0 ?.
bool Script::GetTrespassWarningLevelConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = -1.0;
    if (apRefObject && apRefObject->IsActor())
    {
        TESPackage* pbasepack = ((Actor*)apRefObject)->GetCurrentPackage();
        if (pbasepack && pbasepack->GetPackType() == 0x11)
            afReturnValue = (SInt32)((TrespassPackage*)pbasepack)->GetWarning();
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Procedure >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F7F50 XB1.2.1 0x8223CE50 PC1.2 0x004F7FE0 PC1.1 0x004ECA10 PC1.0 0x004ECED0 XB1.0 ?.
bool Script::GetWindSpeedConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (tes && tes->GetSky())
    {
        double dValue = tes->GetSky()->GetWindSpeed();
        afReturnValue = dValue;
        if (m_bSystemOutput)
            Interface::PrintLine("GetWindSpeed >> %0.2f", dValue);
        return true;
    }
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F7FA0 XB1.2.1 0x8223D360 PC1.2 0x004F8030 PC1.1 0x004ECC60 PC1.0 0x004ED120 XB1.0 ?.
bool Script::GetIsCurrentPackageConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
        pactor = (Actor*)apRefObject;
    TESPackage* pactorpack = 0;
    if (apParam1 && ((TESForm*)apParam1)->GetFormType() == PACK_ID)
        pactorpack = (TESPackage*)apParam1;
    if (pactor && pactorpack)
    {
        TESPackage* ppackage = pactor->GetPackageSetAsPcurrent();
        if (ppackage && ppackage->GetIsCreated() && pactor->GetExtra()->GetPackageExtra())
            ppackage = pactor->GetExtra()->GetPackageExtra();
        if (ppackage == pactorpack)
            afReturnValue = 1.0;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsCurrentPackage >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F84F0 XB1.2.1 0x8223E750 PC1.2 0x004F8580 PC1.1 0x004ED870 PC1.0 0x004EDD30 XB1.0 ?.
bool Script::GetArmorRatingUpperConditionFunction(CONDITION_FUNCTION_ARGS)
{
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
        pactor = (Actor*)apRefObject;
    afReturnValue = 0.0;
    if (pactor)
    {
        TESContainer* pCont = pactor->HasContainer();
        if (pCont)
        {
            InventoryChanges* pchange = InventoryChanges::GetInventoryChanges(apRefObject, pCont);
            if (pchange)
            {
                ItemChange* pitem = pchange->GetWornItem(BO_UPPER_BODY, false);
                if (pitem)
                {
                    TESForm* pForm = pitem->GetContainerObject();
                    if (pForm && pForm->GetFormType() == ARMO_ID)
                        afReturnValue = !((TESObjectARMO*)pForm)->GetArmorWeight() ? 1.0 : 2.0;
                }
            }
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Armor Rating upper body is %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8590 XB1.2.1 0x8223EF08 PC1.2 0x004F8620 PC1.1 0x004ED920 PC1.0 0x004EDDE0 XB1.0 ?.
bool Script::GetPCMiscStatConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = pPlayer->GetMiscStat((PlayerCharacter::MISC_STAT_LIST)(SInt32)(uintptr_t)apParam1);
    if (m_bSystemOutput)
        Interface::PrintLine("Player misc stat value %.02f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F86A0 XB1.2.1 0x8223F458 PC1.2 0x004F8730 PC1.1 0x004EDC60 PC1.0 0x004EE120 XB1.0 ?.
bool Script::IsInDangerousWaterConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && ((Actor*)apRefObject)->GetInWater() && apRefObject->GetParentCell()
        && apRefObject->GetParentCell()->GetWaterType()
        && apRefObject->GetParentCell()->GetWaterType()->GetDangerous())
        afReturnValue = 1.0;
    return true;
}

// --- Condition functions moved from TESScriptFunctions.cpp (their only callers are the script wrappers there,

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F6010 XB1.2.1 0x82237B98 PC1.2 0x004F60A0 PC1.1 0x004EA0F0 PC1.0 0x004EA5B0 XB1.0 ?.
bool Script::GetSecondsPassedConditionFunction(CONDITION_FUNCTION_ARGS)
{
    Script* pScript = (Script*)apParam1;
    if (pScript && pScript->m_header.bIsQuestScript && pScript->fQuestScriptGetSecondsBuffer > 0.0f)
        afReturnValue = pScript->fQuestScriptGetSecondsBuffer;
    else
        afReturnValue = appTimer.GetSeconds();
    if (m_bSystemOutput)
        Interface::PrintLine("GetSecondsPassed >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F6060 XB1.2.1 0x82237C18 PC1.2 0x004F60F0 PC1.1 0x004EA150 PC1.0 0x004EA610 XB1.0 ?.
bool Script::GetActorValueConditionFunction(CONDITION_FUNCTION_ARGS)
{
    if (apRefObject && apRefObject->IsActor())
    {
        UInt32 uiAV = (UInt32)(uintptr_t)apParam1;
        Actor* pActor = (Actor*)apRefObject;
        if (!pActor->GetDisabled())
            afReturnValue = pActor->GetActorFloatValue((ActorValue::Index)uiAV);
        else
            afReturnValue = pActor->GetActorBase(false)->GetActorFloatValue((ActorValue::Index)uiAV);
        if (m_bSystemOutput)
            Interface::PrintLine("GetActorValue: %s >> %0.2f", actorValueNames[uiAV], afReturnValue);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F60E0 XB1.2.1 0x82238398 PC1.2 0x004F6170 PC1.1 0x004EA360 PC1.0 0x004EA820 XB1.0 ?.
bool Script::GetDisabledConditionFunction(CONDITION_FUNCTION_ARGS)
{
    if (apRefObject)
    {
        afReturnValue = 0.0;
        if (apRefObject->GetDisabled() || Script::IsPendingDisabledReference(apRefObject))
            afReturnValue = 1.0;
    }
    else if (apParam1)
        afReturnValue = ((TESForm*)apParam1)->GetFormType() & 1;
    if (m_bSystemOutput)
        Interface::PrintLine("GetDisabled >> %0.f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F6150 XB1.2.1 0x822386D0 PC1.2 0x004F61E0 PC1.1 0x004EA540 PC1.0 0x004EAA00 XB1.0 ?.
bool Script::GetClothingValueConditionFunction(CONDITION_FUNCTION_ARGS)
{
    if (apRefObject && apRefObject->GetObjectReference()->GetFormType() == NPC__ID)
        afReturnValue = ((Character*)apRefObject)->GetClothingValue();
    if (m_bSystemOutput)
        Interface::PrintLine("GetClothingValue >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F61A0 XB1.2.1 0x82238790 PC1.2 0x004F6230 PC1.1 0x004EE050 PC1.0 0x004EE510 XB1.0 ?.
bool Script::SameFactionConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* pact = (Actor*)apParam1;
    if (!(apRefObject && apRefObject->IsActor() && pact))
        return true;
    TESActorBase* pactorbase1 = ((Actor*)apRefObject)->GetActorBase(true);
    if (pactorbase1->GetFactionList()->IsEmpty())
        pactorbase1 = ((Actor*)apRefObject)->GetActorBase(false);
    TESActorBase* pactorbase2 = pact->GetActorBase(true);
    if (pactorbase2->GetFactionList()->IsEmpty())
        pactorbase2 = pact->GetActorBase(false);
    if (pactorbase1 && pactorbase2)
    {
        for (BSSimpleList<FACTION_RANK*>* plist = pactorbase1->GetFactionList();
                plist && !plist->IsEmpty() && afReturnValue != 1.0; plist = plist->m_pkNext)
        {
            TESFaction* pfac1 = plist->m_item->pFaction;
            if (pfac1 && pactorbase2->GetFactionRank(pfac1, pact == pPlayer) != -1)
                afReturnValue = 1.0;
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("SameFaction >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F62A0 XB1.2.1 0x82238950 PC1.2 0x004F6330 PC1.1 0x004EA590 PC1.0 0x004EAA50 XB1.0 ?.
bool Script::SameRaceConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESNPC* pnpc1 = 0;
    if (apRefObject && apRefObject->GetObjectReference()->GetFormType() == NPC__ID)
        pnpc1 = (TESNPC*)apRefObject->GetObjectReference();
    TESObjectREFR* pOther = (TESObjectREFR*)apParam1;
    TESNPC* pnpc2 = 0;
    if (pOther && pOther->GetObjectReference()->GetFormType() == NPC__ID)
        pnpc2 = (TESNPC*)pOther->GetObjectReference();
    if (pnpc1 && pnpc2 && pnpc1->GetRace() == pnpc2->GetRace())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("SameRace >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F6350 XB1.2.1 0x82238A58 PC1.2 0x004F63E0 PC1.1 0x004EA640 PC1.0 0x004EAB00 XB1.0 ?.
bool Script::SameSexConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESNPC* pnpc1 = 0;
    if (apRefObject && apRefObject->GetObjectReference()->GetFormType() == NPC__ID)
        pnpc1 = (TESNPC*)apRefObject->GetObjectReference();
    TESObjectREFR* pOther = (TESObjectREFR*)apParam1;
    TESNPC* pnpc2 = 0;
    if (pOther && pOther->GetObjectReference()->GetFormType() == NPC__ID)
        pnpc2 = (TESNPC*)pOther->GetObjectReference();
    if (pnpc1 && pnpc2 && pnpc1->GetSex() == pnpc2->GetSex())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("SameSex >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F6400 XB1.2.1 0x82238B90 PC1.2 0x004F6490 PC1.1 0x004EA6F0 PC1.0 0x004EABB0 XB1.0 ?.
bool Script::GetDetectedConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    SInt32 inumber = 0;
    SInt32 ilight = -1;
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
        pactor = (Actor*)apRefObject;
    Actor* pdetector = 0;
    if (apParam1 && ((TESObjectREFR*)apParam1)->IsActor())
        pdetector = (Actor*)apParam1;
    if (pactor && pdetector)
    {
        bool blinesight;
        if (pdetector == pPlayer)
            blinesight = pPlayer->IsPlayerCharacterInCombat(false);
        else
            blinesight = pdetector->IsInCombat(true);
        bool bincombat;
#ifdef XENON
        // The Xbox skips actors without a process and reports no light value.
        if (!pactor->GetCurrentAIProcess())
            inumber = 0;
        else
        {
            inumber = pactor->GetDetectionLevelAgainstActor(0, pdetector, bincombat, 0, blinesight, 0);
            if (inumber > 0)
                afReturnValue = 1.0;
        }
#else
        inumber = pactor->GetDetectionLevelAgainstActor(0, pdetector, bincombat, 0, blinesight, 0);
        if (inumber > 0)
            afReturnValue = 1.0;
        ilight = (SInt32)pdetector->GetCurrentAIProcess()->CalculateLightValue(pdetector, 0);
#endif
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetDetected >> %i and light %i", inumber, ilight);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F64E0 XB1.2.1 0x82239128 PC1.2 0x004F6570 PC1.1 0x004EAA60 PC1.0 0x004EAF20 XB1.0 ?.
bool Script::GetSittingConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        Actor* pActor = (Actor*)apRefObject;
        if (pActor->GetHorse() || (!pActor->GetActorType() && ((TESCreature*)pActor->GetObjectReference())->GetData()->eType == 4))
            afReturnValue = 10.0;
        switch (pActor->GetSitSleepState())
        {
        case SIT_SLEEP_WANT_TO_STAND:
            afReturnValue += 1.0;
        case SIT_SLEEP_IS_SITTING:
            afReturnValue += 1.0;
        case SIT_SLEEP_WANT_TO_SIT:
        case SIT_SLEEP_WAITING_FOR_SIT_ANIM:
            afReturnValue += 1.0;
        case SIT_SLEEP_LOAD_SIT_IDLE:
            afReturnValue += 1.0;
            break;
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetSitting >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F65B0 XB1.2.1 0x822392A0 PC1.2 0x004F6640 PC1.1 0x004EAB40 PC1.0 0x004EB000 XB1.0 ?.
bool Script::GetFurnitureMarkerIDConditionFunction(CONDITION_FUNCTION_ARGS)
{
    Actor* pactor = 0;
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        pactor = (Actor*)apRefObject;
        afReturnValue = (float)(UInt32)pactor->GetCurrentAIProcess()->GetFurnitureMarkerID();
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetFurnitureMarkerID >> %0.2f", afReturnValue);
    if (pactor->IsFeeding())
        afReturnValue = -afReturnValue;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F6640 XB1.2.1 0x82239378 PC1.2 0x004F66D0 PC1.1 0x004EABC0 PC1.0 0x004EB080 XB1.0 ?.
bool Script::IsCurrentFurnitureRefConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && (void*)((Actor*)apRefObject)->GetCurrentAIProcess()->GetCurrentFurniture() == apParam1)
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("IsCurrentFurnitureRef>> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F66A0 XB1.2.1 0x82239420 PC1.2 0x004F6730 PC1.1 0x004EAC20 PC1.0 0x004EB0E0 XB1.0 ?.
bool Script::IsCurrentFurnitureObjConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        TESObjectREFR* pref = (TESObjectREFR*)((Actor*)apRefObject)->GetCurrentAIProcess()->GetCurrentFurniture();
        if (pref && pref->GetObjectReference() == apParam1)
            afReturnValue = 1.0;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("IsCurrentFurnitureObj>> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F6710 XB1.2.1 0x822395B0 PC1.2 0x004F67A0 PC1.1 0x004EAD00 PC1.0 0x004EB1C0 XB1.0 ?.
bool Script::GetScriptVariableConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESObjectREFR* pContainerRef = (TESObjectREFR*)apParam1;
    TESObjectREFR* pRef = pContainerRef;
    if (!pRef)
        return true;
    SInt32 iType = pRef->GetFormType();
    if (iType < 0x31)
        return true;
    ScriptLocals* pScriptLocals;
    if (iType > 0x33)
    {
        if (iType != 0x3B)
            return true;
        pScriptLocals = ((TESQuest*)apParam1)->GetScriptLocals();
    }
    else if (pRef->GetExtra()->GetReferencePointer())
    {
        TESObjectREFR* pContainer = pRef->GetExtra()->GetReferencePointer();
        UInt32 uiRefID = pRef->GetFormID();
        ItemChange* pitem = pContainer->GetInventoryItem(pRef->GetObjectReference(), uiRefID);
        if (!pitem)
            return true;
        pScriptLocals = pitem->GetScriptLocals();
    }
    else
        pScriptLocals = pRef->GetScriptVariables();
    if (pScriptLocals && pScriptLocals->m_pMasterScript)
        afReturnValue = pScriptLocals->GetVariable((UInt32)(uintptr_t)apParam2, 0);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F67A0 XB1.2.1 0x822396D0 PC1.2 0x004F6830 PC1.1 0x004EAD90 PC1.0 0x004EB250 XB1.0 ?.
bool Script::GetQuestRunningConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apParam1 && ((TESQuest*)apParam1)->GetEnabled())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetQuestRunning >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F67E0 XB1.2.1 0x82239898 PC1.2 0x004F6870 PC1.1 0x004EE160 PC1.0 0x004EE620 XB1.0 ?.
bool Script::GetFactionRankDifferenceConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* pOther = (Actor*)apParam2;
    if (!(apRefObject && apRefObject->IsActor() && pOther))
        return true;
    Actor* pact = (Actor*)apRefObject;
    TESActorBase* pactorbase1 = pact->GetActorBase(true);
    if (pactorbase1->GetFactionList()->IsEmpty())
        pactorbase1 = pact->GetActorBase(false);
    TESActorBase* pactorbase2 = pOther->GetActorBase(true);
    if (pactorbase2->GetFactionList()->IsEmpty())
        pactorbase2 = pOther->GetActorBase(false);
    TESFaction* pfac = 0;
    if (apParam1 && ((TESForm*)apParam1)->GetFormType() == FACT_ID)
        pfac = (TESFaction*)apParam1;
    if (pactorbase1 && pactorbase2 && pfac)
    {
        SInt32 irank1 = pactorbase1->GetFactionRank(pfac, apRefObject == pPlayer);
        SInt32 irank2 = pactorbase2->GetFactionRank(pfac, apParam2 == pPlayer);
        if (irank1 != -1 && irank2 != -1)
            afReturnValue = irank1 - irank2;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetFactionRankDifference >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F68F0 XB1.2.1 0x82239B30 PC1.2 0x004F6980 PC1.1 0x004EAEF0 PC1.0 0x004EB3B0 XB1.0 ?.
bool Script::GetIsPleasantConditionFunction(CONDITION_FUNCTION_ARGS)
{
    Sky* pSky = Sky::GetInstance();
    double dValue = (pSky->GetCurrentWeather() && pSky->GetCurrentWeather()->IsPleasant()) ? pSky->GetCurrentWeatherPct() : 0.0;
    afReturnValue = dValue;
    dValue += (pSky->GetLastWeather() && pSky->GetLastWeather()->IsPleasant()) ? 1.0 - pSky->GetCurrentWeatherPct() : 0.0;
    afReturnValue = dValue;
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsPleasant >> %0.2f", dValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F6960 XB1.2.1 0x82239BF0 PC1.2 0x004F69F0 PC1.1 0x004EAF70 PC1.0 0x004EB430 XB1.0 ?.
bool Script::GetIsCloudyConditionFunction(CONDITION_FUNCTION_ARGS)
{
    Sky* pSky = Sky::GetInstance();
    double dValue = (pSky->GetCurrentWeather() && pSky->GetCurrentWeather()->IsCloudy()) ? pSky->GetCurrentWeatherPct() : 0.0;
    afReturnValue = dValue;
    dValue += (pSky->GetLastWeather() && pSky->GetLastWeather()->IsCloudy()) ? 1.0 - pSky->GetCurrentWeatherPct() : 0.0;
    afReturnValue = dValue;
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsCloudy >> %0.2f", dValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F69D0 XB1.2.1 0x82239CB0 PC1.2 0x004F6A60 PC1.1 0x004EAFF0 PC1.0 0x004EB4B0 XB1.0 ?.
bool Script::GetIsRainingConditionFunction(CONDITION_FUNCTION_ARGS)
{
    Sky* pSky = Sky::GetInstance();
    afReturnValue = (UInt8)pSky->IsRaining() ? 1.0f : 0.0f;
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsRaining >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F6A20 XB1.2.1 0x82239DD0 PC1.2 0x004F6AB0 PC1.1 0x004EB040 PC1.0 0x004EB500 XB1.0 ?.
bool Script::GetIsSnowingConditionFunction(CONDITION_FUNCTION_ARGS)
{
    Sky* pSky = Sky::GetInstance();
    afReturnValue = (UInt8)pSky->IsSnowing() ? 1.0f : 0.0f;
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsSnowing >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F6A70 XB1.2.1 0x82239EF0 PC1.2 0x004F6B00 PC1.1 0x004EB090 PC1.0 0x004EB550 XB1.0 ?.
bool Script::GetWeatherPercentConditionFunction(CONDITION_FUNCTION_ARGS)
{
    double dValue = Sky::GetInstance()->GetCurrentWeatherPct();
    afReturnValue = dValue;
    if (m_bSystemOutput)
        Interface::PrintLine("GetCurrentWeatherPercent >> %0.2f", dValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F6AB0 XB1.2.1 0x82239F50 PC1.2 0x004F6B40 PC1.1 0x004EB0D0 PC1.0 0x004EB590 XB1.0 ?.
bool Script::GetIsCurrentWeatherConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESWeather* pweather = 0;
    if (apParam1 && ((TESForm*)apParam1)->GetFormType() == WTHR_ID)
        pweather = (TESWeather*)apParam1;
    if (pweather == Sky::GetInstance()->GetCurrentWeather())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsCurrentWeather >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F6B00 XB1.2.1 0x8223A0A0 PC1.2 0x004F6B90 PC1.1 0x004EB190 PC1.0 0x004EB650 XB1.0 ?.
bool Script::GetIsCreatureConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->GetObjectReference()->GetFormType() == CREA_ID)
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsCreature >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F6B50 XB1.2.1 0x8223A130 PC1.2 0x004F6BE0 PC1.1 0x004EE270 PC1.0 0x004EE730 XB1.0 ?.
bool Script::GetShouldAttackConditionFunction(CONDITION_FUNCTION_ARGS)
{
    SInt32 ainumber = 0;
    Actor* ptargetact = (Actor*)(Script_AsReference(apParam1));
    if (apRefObject && apRefObject->IsActor() && ptargetact)
    {
        bool bcombat = ptargetact->IsInCombat(true);
        SInt32 idispcombat = 0;
        SInt32 aidisp = ((Actor*)apRefObject)->GetDisposition(ptargetact);
        bool bcrime = false;
        if (bcombat && ptargetact->GetCombatController())
        {
            Actor* pactor = 0;
            if (!Main::GetSceneIsComplex())
            {
                idispcombat = ptargetact->GetCombatController()->GetHighestDispositionToTargets(((Actor*)apRefObject), pactor);
                if (pactor)
                {
                    BSSimpleList<SpectatorEvent*>* peventlist = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, pactor);
                    BSSimpleList<SpectatorEvent*>* ptemp = peventlist;
                    while (peventlist)
                    {
                        if (!peventlist->GetItem())
                            break;
                        SpectatorEventActor* pspect = peventlist->GetItem()->IsActorInEvent(pactor, 0);
                        if (pspect && pspect->bBadGuy)
                        {
                            bcrime = true;
                            break;
                        }
                        peventlist = peventlist->m_pkNext;
                    }
                    if (ptemp)
                        ptemp->RemoveAll();
                    delete ptemp;
                }
            }
        }
        ainumber = AiFormulas::WantsEngageCombat(aidisp, idispcombat, ((Actor*)apRefObject)->GetActorValue(ActorValue::AGGRESSION),
            ((Actor*)apRefObject)->GetDistanceFromReference(ptargetact, false), bcombat, ((Actor*)apRefObject)->IsCreature(), bcrime,
            ((Actor*)apRefObject)->GetActorValue(ActorValue::RESPONSIBILITY));
        afReturnValue = (float)ainumber;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetShouldAttack >> %i", ainumber);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F6CF0 XB1.2.1 0x8223A3C8 PC1.2 0x004F6D80 PC1.1 0x004EB1E0 PC1.0 0x004EB6A0 XB1.0 ?.
bool Script::GetInSameCellConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESForm* pForm = (TESForm*)apParam1;
    TESObjectREFR* ptestref = 0;
    if (pForm)
    {
        if (TESObjectREFR::IsReferenceFormType((ENUM_FORM_ID)pForm->GetFormType()))
            ptestref = (TESObjectREFR*)pForm;
    }
    TESObjectCELL* prefcell = apRefObject ? apRefObject->GetParentCell() : 0;
    TESObjectCELL* ptestcell = ptestref ? ptestref->GetParentCell() : 0;
    if (prefcell && ptestcell && prefcell == ptestcell)
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetInSameCell >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F6D70 XB1.2.1 0x8223A488 PC1.2 0x004F6E00 PC1.1 0x004EB270 PC1.0 0x004EB730 XB1.0 ?.
bool Script::GetInCellConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESForm* pForm = (TESForm*)apParam1;
    TESObjectCELL* pcell = 0;
    if (pForm && pForm->GetFormType() == CELL_ID)
        pcell = (TESObjectCELL*)pForm;
    TESObjectREFR* pref = (TESObjectREFR*)apParam2;
    if ((pref && TESObjectREFR::IsReferenceFormType((ENUM_FORM_ID)pref->GetFormType())) || (pref = apRefObject) != 0)
    {
        if (pref == pInCellRef && pInCell == pcell)
            afReturnValue = fInCell;
        else
        {
            if (pref)
            {
                TESObjectCELL* prefcell = pref->GetParentCell();
                if (prefcell && pcell &&
                        !_strnicmp(prefcell->GetFormEditorID(), pcell->GetFormEditorID(), pcell->GetFormEditorIDLength()))
                    afReturnValue = 1.0;
            }
            fInCell = afReturnValue;
            pInCellRef = pref;
            pInCell = pcell;
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetInCell >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F6E50 XB1.2.1 0x8223A5E0 PC1.2 0x004F6EE0 PC1.1 0x004EB350 PC1.0 0x004EB810 XB1.0 ?.
bool Script::GetInWorldspaceConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESWorldSpace* pworld = 0;
    if (apParam1 && ((TESForm*)apParam1)->GetFormType() == WRLD_ID)
        pworld = (TESWorldSpace*)apParam1;
    TESObjectREFR* pref = Script_ReferenceOr(apParam2, apRefObject);
    if (pworld && pref->GetWorldSpace() == pworld)
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetInWorldspace >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F6EC0 XB1.2.1 0x8223A6A8 PC1.2 0x004F6F50 PC1.1 0x004EB3D0 PC1.0 0x004EB890 XB1.0 ?.
bool Script::GetIsClassConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESNPC* pnpc = 0;
    if (apRefObject && apRefObject->GetObjectReference()->GetFormType() == NPC__ID)
        pnpc = (TESNPC*)apRefObject->GetObjectReference();
    TESForm* pForm = (TESForm*)apParam1;
    TESClass* pclass = 0;
    if (pForm && pForm->GetFormType() == CLAS_ID)
        pclass = (TESClass*)pForm;
    if (pnpc && pclass && pnpc->GetClass() == pclass)
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsClass >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F6F40 XB1.2.1 0x8223A788 PC1.2 0x004F6FD0 PC1.1 0x004EB460 PC1.0 0x004EB920 XB1.0 ?.
bool Script::GetIsRaceConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESNPC* pnpc = 0;
    if (apRefObject && apRefObject->GetObjectReference()->GetFormType() == NPC__ID)
        pnpc = (TESNPC*)apRefObject->GetObjectReference();
    TESForm* pForm = (TESForm*)apParam1;
    TESRace* prace = 0;
    if (pForm && pForm->GetFormType() == RACE_ID)
        prace = (TESRace*)pForm;
    if (pnpc && prace && pnpc->GetFormRace() == prace)
        afReturnValue = 1.0;
#ifdef VIBLIVION_OBSE
    // OBSE's SetRaceAlias
    if (!afReturnValue && pnpc && prace && OBSE_IsRaceAlias(pnpc->GetFormRace(), prace))
        afReturnValue = 1.0;
#endif
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsRace >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F6FC0 XB1.2.1 0x8223A868 PC1.2 0x004F7050 PC1.1 0x004EB4F0 PC1.0 0x004EB9B0 XB1.0 ?.
bool Script::GetIsSexConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->GetObjectReference()->GetFormType() == NPC__ID)
    {
        TESNPC* pnpc = (TESNPC*)apRefObject->GetObjectReference();
        if (pnpc && pnpc->GetSex() == (SInt32)(uintptr_t)apParam1)
            afReturnValue = 1.0;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsSex >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F7030 XB1.2.1 0x8223A930 PC1.2 0x004F70C0 PC1.1 0x004EB560 PC1.0 0x004EBA20 XB1.0 ?.
bool Script::GetIsPlayableRaceConditionFunction(CONDITION_FUNCTION_ARGS)
{
    if (pIsPlayableRaceRef == apRefObject)
        afReturnValue = fIsPlayableRace;
    else
    {
        afReturnValue = 0.0;
        if (apRefObject && apRefObject->GetObjectReference()->GetFormType() == NPC__ID)
        {
            TESNPC* pnpc = (TESNPC*)apRefObject->GetObjectReference();
            if (pnpc && pnpc->GetFormRace() && pnpc->GetFormRace()->GetPlayable())
                afReturnValue = 1.0;
        }
        fIsPlayableRace = afReturnValue;
        pIsPlayableRaceRef = apRefObject;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsPlayableRace >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F70C0 XB1.2.1 0x8223AA20 PC1.2 0x004F7150 PC1.1 0x004EE400 PC1.0 0x004EE8C0 XB1.0 ?.
bool Script::GetInFactionConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESForm* pForm = (TESForm*)apParam1;
    TESFaction* pfac = 0;
    if (pForm && pForm->GetFormType() == FACT_ID)
        pfac = (TESFaction*)pForm;
    if (apRefObject == pInFactionRef && pfac == ::pFaction)
        afReturnValue = fInFaction;
    else
    {
        if (!apRefObject || !apRefObject->IsActor())
            return true;
        TESActorBase* pactorbase = ((Actor*)apRefObject)->GetActorBase(true);
        if (pactorbase->GetFactionList()->IsEmpty())
            pactorbase = ((Actor*)apRefObject)->GetActorBase(false);
        if (pactorbase && pfac && pactorbase->GetFactionRank(pfac, apRefObject == pPlayer) != -1)
            afReturnValue = 1.0;
        fInFaction = afReturnValue;
        pInFactionRef = apRefObject;
        ::pFaction = pfac;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetInFaction >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F7190 XB1.2.1 0x8223AB80 PC1.2 0x004F7220 PC1.1 0x004EB5F0 PC1.0 0x004EBAB0 XB1.0 ?.
bool Script::GetPCIsClassConditionFunction(CONDITION_FUNCTION_ARGS)
{
    return GetIsClassConditionFunction(pPlayer, apParam1, apParam2, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F71A0 XB1.2.1 0x8223AB90 PC1.2 0x004F7230 PC1.1 0x004EB600 PC1.0 0x004EBAC0 XB1.0 ?.
bool Script::GetPCIsRaceConditionFunction(CONDITION_FUNCTION_ARGS)
{
    return GetIsRaceConditionFunction(pPlayer, apParam1, apParam2, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F71B0 XB1.2.1 0x8223ABA0 PC1.2 0x004F7240 PC1.1 0x004EB610 PC1.0 0x004EBAD0 XB1.0 ?.
bool Script::GetPCIsSexConditionFunction(CONDITION_FUNCTION_ARGS)
{
    return GetIsSexConditionFunction(pPlayer, apParam1, apParam2, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F71C0 XB1.2.1 0x8223ABB0 PC1.2 0x004F7250 PC1.1 0x004EE4E0 PC1.0 0x004EE9A0 XB1.0 ?.
bool Script::GetPCInFactionConditionFunction(CONDITION_FUNCTION_ARGS)
{
    return GetInFactionConditionFunction(pPlayer, apParam1, apParam2, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F71D0 XB1.2.1 0x8223ACF8 PC1.2 0x004F7260 PC1.1 0x004EB6E0 PC1.0 0x004EBBA0 XB1.0 ?.
bool Script::GetIsUsedItemTypeConditionFunction(CONDITION_FUNCTION_ARGS)
{
    UInt8 ucType = (UInt8)(UInt32)(uintptr_t)apParam1;
    afReturnValue = 0.0;
    if (ucType && TESIdleManager::GetUsedItem() && TESIdleManager::GetUsedItem()->GetFormType() == ucType)
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsUsedItemType >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F7220 XB1.2.1 0x8223AE50 PC1.2 0x004F72B0 PC1.1 0x004EB7C0 PC1.0 0x004EBC80 XB1.0 ?.
bool Script::GetIsRefConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESObjectREFR* pobjRef = Script_AsReference(apParam1);
    if (apRefObject && pobjRef && apRefObject == pobjRef)
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsRef >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F7280 XB1.2.1 0x8223AEE8 PC1.2 0x004F7310 PC1.1 0x004EE4F0 PC1.0 0x004EE9B0 XB1.0 ?.
bool Script::GetFactionRankConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = -1.0;
    if (apRefObject && apRefObject->IsActor())
    {
        Actor* pActor = (Actor*)apRefObject;
        TESActorBase* pactorbase = pActor->GetActorBase(true);
        if (pactorbase->GetFactionList()->IsEmpty())
            pactorbase = pActor->GetActorBase(false);
        TESFaction* pfac = 0;
        if (apParam1 && ((TESForm*)apParam1)->GetFormType() == FACT_ID)
            pfac = (TESFaction*)apParam1;
        if (pactorbase && pfac)
            afReturnValue = pactorbase->GetFactionRank(pfac, apRefObject == pPlayer);
        if (m_bSystemOutput)
            Interface::PrintLine("GetFactionRank >> %0.2f", afReturnValue);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F7330 XB1.2.1 0x8223B008 PC1.2 0x004F73C0 PC1.1 0x004EB830 PC1.0 0x004EBCF0 XB1.0 ?.
bool Script::GetGlobalValueConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = -1.0;
    if (apParam1 && ((TESForm*)apParam1)->GetFormType() == GLOB_ID)
        afReturnValue = ((TESGlobal*)apParam1)->GetValue();
    if (m_bSystemOutput)
        Interface::PrintLine("GetGlobalValue >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F7370 XB1.2.1 0x8223B1C8 PC1.2 0x004F7400 PC1.1 0x004EB940 PC1.0 0x004EBE00 XB1.0 ?.
bool Script::GetUnconsciousConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        Actor* pActor = (Actor*)apRefObject;
        if (pActor->IsUnConscious())
            afReturnValue = 1.0;
        if (m_bSystemOutput)
        {
            if (afReturnValue != 0.0)
                Interface::PrintLine("%s is unconscious", pActor->GetFullName());
            else
                Interface::PrintLine("%s is not unconscious", pActor->GetFullName());
        }
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F73F0 XB1.2.1 0x8223B298 PC1.2 0x004F7480 PC1.1 0x004EB9D0 PC1.0 0x004EBE90 XB1.0 ?.
bool Script::GetRestrainedConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        Actor* pActor = (Actor*)apRefObject;
        if (pActor->IsRestrained())
            afReturnValue = 1.0;
        if (m_bSystemOutput)
        {
            if (afReturnValue != 0.0)
                Interface::PrintLine("%s is restrained", pActor->GetFullName());
            else
                Interface::PrintLine("%s is not restrained", pActor->GetFullName());
        }
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F7470 XB1.2.1 0x8223B6D8 PC1.2 0x004F7500 PC1.1 0x004EBC30 PC1.0 0x004EC0F0 XB1.0 ?.
bool Script::GetPlayerControlsDisabledConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (pPlayer->GetControlsDisabled())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetPlayerControlsDisabled: %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F74B0 XB1.2.1 0x8223B750 PC1.2 0x004F7540 PC1.1 0x004EBC80 PC1.0 0x004EC140 XB1.0 ?.
bool Script::GetHeadingAngleConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsMobileObject() && apParam1)
    {
        float* pFrom = ((float*)&apRefObject->GetLocationOnReference());
        float* pTo = ((float*)&((TESObjectREFR*)apParam1)->GetLocationOnReference());
        NiPoint3 headingToTarget(pTo[0] - pFrom[0], pTo[1] - pFrom[1], pTo[2] - pFrom[2]);
        float ftargetAngle = PathHigh::GetZAngleFromVector(headingToTarget);
        MobileObject* pmobile = (MobileObject*)apRefObject;
        afReturnValue = ftargetAngle - pmobile->GetHeading();
        while (afReturnValue < -3.1415927f)
            afReturnValue += 6.2831855f;
        while (afReturnValue > 3.1415927f)
            afReturnValue -= 6.2831855f;
        afReturnValue = afReturnValue * 57.295776f;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Heading Angle: %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F8970 XB1.2.1 0x8223BBF0 PC1.2 0x004F8A00 PC1.1 0x004EE5A0 PC1.0 0x004EEA60 XB1.0 ?.
bool Script::IsFacingUpConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        NiAVObject* proot = apRefObject->GetActorBone(apRefObject->m_spData3D, "Bip01 Spine");
        if (!proot || bhkNiCollisionObject::GetFaceUp(proot, 0))
            afReturnValue = 1.0;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Is Facing Up >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F89E0 XB1.2.1 0x8223BCC0 PC1.2 0x004F8A70 PC1.1 0x004EE620 PC1.0 0x004EEAE0 XB1.0 ?.
bool Script::IsLeftUpConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        NiAVObject* proot = apRefObject->GetActorBone(apRefObject->m_spData3D, "Bip01 Spine");
        if (!proot || bhkNiCollisionObject::GetLeftUp(proot, 0))
            afReturnValue = 1.0;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Is Left Up >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8A50 XB1.2.1 0x8223D128 PC1.2 0x004F8AE0 PC1.1 0x004EE6A0 PC1.0 0x004EEB60 XB1.0 ?.
bool Script::CanHaveFlamesConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject)
    {
        NiExtraData* pextra = apRefObject->Get3D()->GetExtraData(BSXFlags::pTag);
        if (pextra)
        {
            BSXFlags* pbsx = (BSXFlags*)NiObject::DynamicCast(&BSXFlags::ms_RTTI, pextra);
            float fValue = pbsx->QFlame() ? 1.0f : 0.0f;
            afReturnValue = fValue;
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("CanHaveFlames >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F5650 XB1.2.1 0x8223D698 PC1.2 0x004F56B0 PC1.1 0x004ECE60 PC1.0 0x004ED320 XB1.0 ?.
bool Script::GetDetectionLevelConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject)
    {
        afReturnValue = 0.0;
        Actor* pActor = (Actor*)apParam1;
        if (apRefObject->IsActor() && pActor)
        {
            afReturnValue = (SInt32)((Actor*)apRefObject)->GetDetectionLevelValue(pActor);
            if (m_bSystemOutput)
                Interface::PrintLine("%s detects %s at level %.02f", apRefObject->GetFullName(), pActor->GetFullName(), afReturnValue);
        }
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F56D0 XB1.2.1 0x8223D760 PC1.2 0x004F5730 PC1.1 0x004ECEF0 PC1.0 0x004ED3B0 XB1.0 ?.
bool Script::IsSwimmingConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && ((Actor*)apRefObject)->IsSwimming())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("Is Swimming >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F80A0 XB1.2.1 0x8223D810 PC1.2 0x004F8130 PC1.1 0x004ECF50 PC1.0 0x004ED410 XB1.0 ?.
bool Script::GetAmountStolenSoldConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    double dValue = (SInt32)pPlayer->GetAmountStolenSold();
    afReturnValue = dValue;
    if (m_bSystemOutput)
        Interface::PrintLine("Amount stolen the player sold >> %0.2f", dValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F80E0 XB1.2.1 0x8223D880 PC1.2 0x004F8170 PC1.1 0x004ECF90 PC1.0 0x004ED450 XB1.0 ?.
bool Script::GetPCExpelledConditionFunction(CONDITION_FUNCTION_ARGS)
{
    TESFaction* faction = (TESFaction*)apParam1;
    double* result = &afReturnValue;
    afReturnValue = 0.0;
    if (faction && faction->GetPCExpelled())
        *result = 1.0;
    if (m_bSystemOutput)
    {
        if (*result != 0.0)
            Interface::PrintLine("PC is expelled.");
        else
            Interface::PrintLine("PC is not expelled.");
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8140 XB1.2.1 0x8223D908 PC1.2 0x004F81D0 PC1.1 0x004ED000 PC1.0 0x004ED4C0 XB1.0 ?.
bool Script::GetPCFactionMurderConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apParam1 && ((TESFaction*)apParam1)->GetPCMurder())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
    {
        if (afReturnValue != 0.0)
            Interface::PrintLine("PC murdered a faction member.");
        else
            Interface::PrintLine("PC did not Murder a faction member.");
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F81A0 XB1.2.1 0x8223D990 PC1.2 0x004F8230 PC1.1 0x004ED070 PC1.0 0x004ED530 XB1.0 ?.
bool Script::GetPCFactionStealConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apParam1 && ((TESFaction*)apParam1)->GetPCSteal())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
    {
        if (afReturnValue != 0.0)
            Interface::PrintLine("PC stole from faction or member.");
        else
            Interface::PrintLine("PC did not steal from faction or member.");
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8200 XB1.2.1 0x8223DA18 PC1.2 0x004F8290 PC1.1 0x004ED0E0 PC1.0 0x004ED5A0 XB1.0 ?.
bool Script::GetPCFactionAttackConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apParam1 && ((TESFaction*)apParam1)->GetPCAttack())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
    {
        if (afReturnValue != 0.0)
            Interface::PrintLine("PC attacked a faction member.");
        else
            Interface::PrintLine("PC did not attack a faction member.");
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8260 XB1.2.1 0x8223DAA0 PC1.2 0x004F82F0 PC1.1 0x004ED150 PC1.0 0x004ED610 XB1.0 ?.
bool Script::GetPCFactionSubmitAuthorityConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apParam1 && ((TESFaction*)apParam1)->GetPCSubmitAuthority())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
    {
        if (afReturnValue != 0.0)
            Interface::PrintLine("PC submited to authority.");
        else
            Interface::PrintLine("PC has not submitted to authority.");
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F82C0 XB1.2.1 0x8223DB28 PC1.2 0x004F8350 PC1.1 0x004ED1C0 PC1.0 0x004ED680 XB1.0 ?.
bool Script::GetDestroyedConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->GetDestroyed())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetDestroyed >> %.0f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8300 XB1.2.1 0x8223DBA0 PC1.2 0x004F8390 PC1.1 0x004ED210 PC1.0 0x004ED6D0 XB1.0 ?.
bool Script::HasMagicEffectConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && apParam1)
    {
        Actor* pactor = (Actor*)apRefObject;
        UInt32 effectCode = ((EffectSetting*)apParam1)->GetEffectID();
        if (pactor->GetMagicTarget()->HasEffect((MagicSystem::EffectID)effectCode))
            afReturnValue = 1.0;
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Has Magic Effect >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F5730 XB1.2.1 0x8223DCD8 PC1.2 0x004F5790 PC1.1 0x004ED290 PC1.0 0x004ED750 XB1.0 ?.
bool Script::IsSpellTargetConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* pactor = (Actor*)apRefObject;
    if (apRefObject && apRefObject->IsActor() && apParam1
            && pactor->GetMagicTarget()->IsSpellTarget((MagicItem*)apParam1))
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("Is Spell Target >> %0.2f", afReturnValue);
    return true;
}

// Whether the reference has action flag 8.
// Name src: EXE.
// FUNCTION PC1.2.1 0x004F57A0 XB1.2.1 0x8223DD90 PC1.2 0x004F5800 PC1.1 0x004ED300 PC1.0 0x004ED7C0 XB1.0 ?.
bool Script::GetDoorDefaultOpenConditionFunction(CONDITION_FUNCTION_ARGS)
{
    if (!apRefObject)
        return false;
    afReturnValue = 0.0;
    if (apRefObject->GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT))
        afReturnValue = 1.0;
    return true;
}

// Name src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F8370 XB1.2.1 0x8223DE08 PC1.2 0x004F8400 PC1.1 0x004ED330 PC1.0 0x004ED7F0 XB1.0 ?.
bool Script::GetIsPlayerBirthsignConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    BirthSign* pBirthSign = 0;
    if (apParam1 && ((TESForm*)apParam1)->GetFormType() == BSGN_ID)
        pBirthSign = (BirthSign*)apParam1;
    if (pPlayer->GetBirthSign() == pBirthSign)
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsBirthsign is %0.2f", afReturnValue);
    return true;
}

// Persuasion menu value at F4.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F57D0 XB1.2.1 0x8223DEB8 PC1.2 0x004F5830 PC1.1 0x004ED390 PC1.0 0x004ED850 XB1.0 ?.
bool Script::GetPersuasionNumberConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    PersuasionMenu* pMenu = Interface::GetPersuasionMenu();
    if (pMenu)
        afReturnValue = pMenu->idipchange;
    return true;
}

// Persuasion menu value at F8.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F57F0 XB1.2.1 0x8223DF18 PC1.2 0x004F5850 PC1.1 0x004ED3C0 PC1.0 0x004ED880 XB1.0 ?.
bool Script::GetTotalPersuasionNumberConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    PersuasionMenu* pMenu = Interface::GetPersuasionMenu();
    if (pMenu)
        afReturnValue = pMenu->itotaldipchange;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F83D0 XB1.2.1 0x8223E050 PC1.2 0x004F8460 PC1.1 0x004ED460 PC1.0 0x004ED920 XB1.0 ?.
bool Script::GetIsClassDefaultConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESClass* pclass = pPlayer->CalculateClassCharGen();
    TESForm* pForm = (TESForm*)apParam1;
    TESClass* pdefault = 0;
    if (pForm && pForm->GetFormType() == CLAS_ID)
        pdefault = (TESClass*)pForm;
    if (pclass == pdefault)
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetIsClass >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5A80 XB1.2.1 0x8223E478 PC1.2 0x004F5AE0 PC1.1 0x004ED6D0 PC1.0 0x004EDB90 XB1.0 ?.
bool Script::GetBarterGoldConditionFunction(CONDITION_FUNCTION_ARGS)
{
    if (apRefObject && apRefObject->IsActor())
    {
        Actor* pActor = (Actor*)apRefObject;
        afReturnValue = (float)(UInt32)pActor->GetBarterGoldBase();
        if (m_bSystemOutput)
            Interface::PrintLine("%s  has %d barter gold currently", pActor, pActor->GetBarterGoldBase());
    }
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x004F8420 XB1.2.1 0x8223E528 PC1.2 0x004F84B0 PC1.1 0x004ED730 PC1.0 0x004EDBF0 XB1.0 ?.
bool Script::GetInvestmentGoldConditionFunction(CONDITION_FUNCTION_ARGS)
{
    if (apRefObject && apRefObject->IsActor())
    {
        float fValue = apRefObject->GetExtra()->GetInvestmentGold();
        afReturnValue = fValue;
        if (m_bSystemOutput)
            Interface::PrintLine("%s  has %0.2f investment  gold currently", apRefObject->GetFullName(), afReturnValue);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F8480 XB1.2.1 0x8223E5F0 PC1.2 0x004F8510 PC1.1 0x004ED790 PC1.0 0x004EDC50 XB1.0 ?.
bool Script::IsActorUsingATorchConditionFunction(CONDITION_FUNCTION_ARGS)
{
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
        pactor = (Actor*)apRefObject;
    afReturnValue = 0.0;
    if (pactor)
    {
        if (pactor->GetCurrentAIProcess()->GetCurrentTorch(true))
            afReturnValue = 1.0;
        if (m_bSystemOutput && afReturnValue != 0.0)
            Interface::PrintLine("%s  wearing a torch ", pactor->GetFullName());
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5AE0 XB1.2.1 0x8223E6C0 PC1.2 0x004F5B40 PC1.1 0x004ED810 PC1.0 0x004EDCD0 XB1.0 ?.
bool Script::IsTimePassingConditionFunction(CONDITION_FUNCTION_ARGS)
{
    if (pPlayer->IsSleepingorResting())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
    {
        if (!m_bSystemOutput)
            ;
        else if (afReturnValue != 0.0)
            Interface::PrintLine("Time is passing");
        else
            Interface::PrintLine("Time is not passing");
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8AD0 XB1.2.1 0x8223E860 PC1.2 0x004F8B60 PC1.1 0x004EE720 PC1.0 0x004EEBE0 XB1.0 ?.
bool Script::GetOwnershipConditionFunction(CONDITION_FUNCTION_ARGS)
{
    TESForm* powner = (TESForm*)apParam1;
    if (!powner)
        powner = pPlayer->GetObjectReference();
    if (apRefObject && powner && apRefObject->GetExtra()->GetOwner() == powner)
        afReturnValue = 1.0;
    if (m_bSystemOutput)
    {
        if (afReturnValue != 0.0)
        {
            TESFullName* pName = dynamic_cast<TESFullName*>(powner);
            Interface::PrintLine("%s is the owner", pName ? pName->GetFullName() : "");
        }
        else
        {
            TESFullName* pName = dynamic_cast<TESFullName*>(powner);
            Interface::PrintLine("%s is not the owner", pName ? pName->GetFullName() : "");
        }
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8B90 XB1.2.1 0x8223E940 PC1.2 0x004F8C20 PC1.1 0x004EE7E0 PC1.0 0x004EECA0 XB1.0 ?.
bool Script::GetCellOwnershipConditionFunction(CONDITION_FUNCTION_ARGS)
{
    if (((TESObjectCELL*)apParam1)->GetOwner() == apParam2)
        afReturnValue = 1.0;
    if (m_bSystemOutput)
    {
        if (afReturnValue != 0.0)
        {
            TESFullName* pName = dynamic_cast<TESFullName*>((TESForm*)apParam2);
            Interface::PrintLine("%s is the owner", pName ? pName->GetFullName() : "");
        }
        else
        {
            TESFullName* pName = dynamic_cast<TESFullName*>((TESForm*)apParam2);
            Interface::PrintLine("%s is not the owner", pName ? pName->GetFullName() : "");
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F8C20 XB1.2.1 0x8223EA00 PC1.2 0x004F8CB0 PC1.1 0x004EE880 PC1.0 0x004EED40 XB1.0 ?.
bool Script::IsHorseStolenConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* phorse = 0;
    if (apRefObject && apRefObject->IsActor())
    {
        phorse = (Actor*)apRefObject;
        if (phorse->IsHorse() && phorse->GetExtra()->GetCrimeGold() > 0.0f)
            afReturnValue = 1.0;
    }
    if (m_bSystemOutput)
    {
        if (afReturnValue != 0.0)
            Interface::PrintLine("%s is stolen", Script_GetFormName(phorse));
        else
            Interface::PrintLine("%s is not stolen", Script_GetFormName(phorse));
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8CF0 XB1.2.1 0x8223EAF0 PC1.2 0x004F8D80 PC1.1 0x004EE960 PC1.0 0x004EEE20 XB1.0 ?.
bool Script::IsSneakingConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* pact = 0;
    if (apRefObject && apRefObject->IsActor())
        pact = (Actor*)apRefObject;
    if (pact->IsSneaking())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
    {
        if (afReturnValue != 0.0)
        {
            TESFullName* pName = dynamic_cast<TESFullName*>((TESForm*)pact);
            Interface::PrintLine("%s is sneaking", pName ? pName->GetFullName() : "");
        }
        else
        {
            TESFullName* pName = dynamic_cast<TESFullName*>((TESForm*)pact);
            Interface::PrintLine("%s is not sneaking", pName ? pName->GetFullName() : "");
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F8DB0 XB1.2.1 0x8223EBB8 PC1.2 0x004F8E40 PC1.1 0x004EEA20 PC1.0 0x004EEEE0 XB1.0 ?.
bool Script::IsRunningConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* pact = 0;
    if (apRefObject && apRefObject->IsActor())
        pact = (Actor*)apRefObject;
    if (pact->GetCurrentAIProcess()->GetMoveMode() & 0x200)
        afReturnValue = 1.0;
    if (m_bSystemOutput)
    {
        if (afReturnValue != 0.0)
            Interface::PrintLine("%s is running", Script_GetFormName(pact));
        else
            Interface::PrintLine("%s is not running", Script_GetFormName(pact));
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8E70 XB1.2.1 0x8223EC90 PC1.2 0x004F8F00 PC1.1 0x004EEAF0 PC1.0 0x004EEFB0 XB1.0 ?.
bool Script::GetFriendHitConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* pact = 0;
    if (apRefObject && apRefObject->IsActor())
        pact = (Actor*)apRefObject;
    afReturnValue = pact->GetExtra()->GetFriendHitCount((Actor*)apParam1);
    if (m_bSystemOutput)
    {
        TESFullName* pActorFullName = dynamic_cast<TESFullName*>((TESForm*)pact);
        const char* pActorName = pActorFullName ? pActorFullName->GetFullName() : "";
        Interface::PrintLine("%s has hit %s %0.2f times", Script_GetFormName((TESForm*)apParam1), pActorName, afReturnValue);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F8F30 XB1.2.1 0x8223ED60 PC1.2 0x004F8FC0 PC1.1 0x004EEBB0 PC1.0 0x004EF070 XB1.0 ?.
bool Script::IsInCombatConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* pact = 0;
    if (apRefObject && apRefObject->IsActor())
    {
        pact = (Actor*)apRefObject;
        if (pact->IsInCombat(true))
            afReturnValue = 1.0;
    }
    if (pact == pPlayer)
        afReturnValue = pPlayer->IsPlayerCharacterInCombat(false);
    if (m_bSystemOutput)
    {
        if (afReturnValue != 0.0)
            Interface::PrintLine("%s is in combat", Script_GetFormName(pact));
        else
            Interface::PrintLine("%s is not in combat", Script_GetFormName(pact));
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F9010 XB1.2.1 0x8223EE68 PC1.2 0x004F90A0 PC1.1 0x004EEC90 PC1.0 0x004EF150 XB1.0 ?.
bool Script::IsInInteriorConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->GetParentCell() && apRefObject->GetParentCell()->GetInterior())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
    {
        if (afReturnValue != 0.0)
            Interface::PrintLine("%s is in an Interior", Script_GetFormName(apRefObject));
        else
            Interface::PrintLine("%s is not an Interior", Script_GetFormName(apRefObject));
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F5B30 XB1.2.1 0x8223EF70 PC1.2 0x004F5B90 PC1.1 0x004ED970 PC1.0 0x004EDE30 XB1.0 ?.
bool Script::IsActorEvilConditionFunction(CONDITION_FUNCTION_ARGS)
{
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
        pactor = (Actor*)apRefObject;
    afReturnValue = 0.0;
    if (pactor)
    {
        if (pactor->IsPartofEvilFaction())
            afReturnValue = 1.0;
        if (m_bSystemOutput && afReturnValue != 0.0)
            Interface::PrintLine("%s  is evil ", pactor->GetFullName());
        else if (m_bSystemOutput)
            Interface::PrintLine("%s  is not evil ", pactor->GetFullName());
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F5BB0 XB1.2.1 0x8223F050 PC1.2 0x004F5C10 PC1.1 0x004EDA00 PC1.0 0x004EDEC0 XB1.0 ?.
bool Script::IsActorVictimConditionFunction(CONDITION_FUNCTION_ARGS)
{
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
        pactor = (Actor*)apRefObject;
    afReturnValue = 0.0;
    if (pactor && pactor->IsNPC())
    {
        TESForm* pNPC = pactor->GetObjectReference();
        if (pNPC && pNPC == pCrimeVictim)
            afReturnValue = 1.0;
        if (m_bSystemOutput && afReturnValue != 0.0)
            Interface::PrintLine("%s  crime victim ", pactor->GetFullName());
        else if (m_bSystemOutput)
            Interface::PrintLine("%s  is not a crime victim ", pactor->GetFullName());
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F85E0 XB1.2.1 0x8223F158 PC1.2 0x004F8670 PC1.1 0x004EDAB0 PC1.0 0x004EDF70 XB1.0 ?.
bool Script::GetIdleDoneOnceConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        if (((Actor*)apRefObject)->GetCurrentAIProcess() && ((Actor*)apRefObject)->GetCurrentAIProcess()->GetDoneOnce())
            afReturnValue = 1.0;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5C50 XB1.2.1 0x8223F200 PC1.2 0x004F5CB0 PC1.1 0x004EDB00 PC1.0 0x004EDFC0 XB1.0 ?.
bool Script::GetNoRumorsConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && ((Actor*)apRefObject)->HasNoRumors())
        afReturnValue = 1.0;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5C90 XB1.2.1 0x8223F290 PC1.2 0x004F5CF0 PC1.1 0x004EDB50 PC1.0 0x004EE010 XB1.0 ?.
bool Script::GetWhichServiceConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = -1.0;
    afReturnValue = Interface::iServiceFlag;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5CB0 XB1.2.1 0x8223F2B8 PC1.2 0x004F5D10 PC1.1 0x004EDB70 PC1.0 0x004EE030 XB1.0 ?.
bool Script::IsActorRidingHorseConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        Actor* pActor = (Actor*)apRefObject;
        if ((pActor->GetSitSleepState() == SIT_SLEEP_IS_SITTING || pActor->IsHorse()) && (pActor->GetHorse() || pActor->GetRider()))
            afReturnValue = 1.0;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8630 XB1.2.1 0x8223F398 PC1.2 0x004F86C0 PC1.1 0x004EDBE0 PC1.0 0x004EE0A0 XB1.0 ?.
bool Script::GetPlayerHasLastRiddenHorseConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (pPlayer->GetHorse() || pPlayer->GetLastRiddenHorse())
        afReturnValue = 1.0;
    if (m_bSystemOutput && afReturnValue != 0.0)
        Interface::PrintLine("There is a last ridden horse ");
    else if (m_bSystemOutput)
        Interface::PrintLine("there is not a last ridden horse");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5D20 XB1.2.1 0x8223F520 PC1.2 0x004F5D80 PC1.1 0x004EDCE0 PC1.0 0x004EE1A0 XB1.0 ?.
bool Script::IsPlayersLastRiddenHorseConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && apRefObject == (TESObjectREFR*)pPlayer->pLastRiddenHorse)
        afReturnValue = 1.0;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5D60 XB1.2.1 ? PC1.2 0x004F5DC0 PC1.1 0x004EDD30 PC1.0 0x004EE1F0 XB1.0 ?.
bool Script::IsTurnInArrestConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (PlayerCharacter::bTurnIn)
    {
        afReturnValue = 1.0;
        PlayerCharacter::bTurnIn = false;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F8720 XB1.2.1 ? PC1.2 0x004F87B0 PC1.1 0x004EDD60 PC1.0 0x004EE220 XB1.0 ?.
bool Script::GetIgnoreFriendlyHitsConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject->GetIgnoreFriendlyHits())
        afReturnValue = 1.0;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5DB0 XB1.2.1 ? PC1.2 0x004F5E10 PC1.1 0x004EDDD0 PC1.0 0x004EE290 XB1.0 ?.
void Script::ClearCachedValues()
{
    pDispositionActor = 0;
    pDispositionTarget = 0;
    fDisposition = 0.0f;
    pInCellRef = 0;
    pInCell = 0;
    fInCell = 0.0f;
    pFaction = 0;
    pInFactionRef = 0;
    fInFaction = 0.0f;
    pIsPlayableRaceRef = 0;
    fIsPlayableRace = 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5DF0 XB1.2.1 0x8223F668 PC1.2 0x004F5E50 PC1.1 0x004EDE10 PC1.0 0x004EE2D0 XB1.0 ?.
bool Script::IsEssentialConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject->IsActor() && ((Actor*)apRefObject)->GetEssential())
        afReturnValue = 1.0;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5E30 XB1.2.1 0x8223F6F8 PC1.2 0x004F5E90 PC1.1 0x004EDE50 PC1.0 0x004EE310 XB1.0 ?.
bool Script::IsActorConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject->IsActor())
        afReturnValue = 1.0;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5E60 XB1.2.1 ? PC1.2 0x004F5EC0 PC1.1 0x004EDE80 PC1.0 0x004EE340 XB1.0 ?.
bool Script::IsPlayerMovingIntoNewSpaceConditionFunction(CONDITION_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (pPlayer->btransporting)
        afReturnValue = 1.0;
    return true;
}

__declspec(noreturn) void ThrowVectorLengthError();
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fPotionT3RetMagMult;
extern SettingT<GameSettingCollection> fPotionT3AleMagMult;
extern SettingT<GameSettingCollection> fPotionT3CalMagMult;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fSneakBootWeightMult;
extern SettingT<GameSettingCollection> fSneakBootWeightBase;
extern SettingT<GameSettingCollection> fSneakTargetInCombatBonus;
extern SettingT<GameSettingCollection> fSneakRunningMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fSneakSkillMult;
extern SettingT<GameSettingCollection> fSneakTargetAttackBonus;
extern SettingT<GameSettingCollection> fSneakSwimmingLightMult;
extern SettingT<GameSettingCollection> fSneakSleepBonus;
extern SettingT<GameSettingCollection> fSneakBaseValue;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bFileSkipIconChecks;
extern SettingT<INISettingCollection> bFileShowIcons;
extern SettingT<INISettingCollection> bFileShowTextures;
extern SettingT<GameSettingCollection> fDebrisMinExtent;
extern SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed;
extern SettingT<INISettingCollection> iHavokUpdateType;
extern SettingT<INISettingCollection> bAddBipedWhenKeyframed;
extern SettingT<INISettingCollection> iMaxPicks;
extern SettingT<INISettingCollection> fChaseDeltaMult;
extern SettingT<INISettingCollection> iEntityBatchRemoveRate;
extern SettingT<INISettingCollection> fHavokMoveLimitMass;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INISettingCollection> iExteriorBufferSize;
extern SettingT<INISettingCollection> sSurfaceTexture;
extern SettingT<GameSettingCollection> sPlural;
extern SettingT<GameSettingCollection> sRemoveItemfromInventory;
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
extern SettingT<GameSettingCollection> fPotionT1MagMult;
extern SettingT<GameSettingCollection> fPotionT1RetMagMult;
extern SettingT<GameSettingCollection> fPotionT1RetDurMult;
extern SettingT<GameSettingCollection> fPotionT1CalMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleDurMult;
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fMagicDurMagBaseCostMult;
extern SettingT<GameSettingCollection> fWeatherTransMax;
extern SettingT<GameSettingCollection> fWeatherTransMin;
extern SettingT<GameSettingCollection> fWeatherTransAccel;

class NiAVObject;
class TESObjectREFR;

// Bounding box of a mobile object's avoidance phantom (PathAvoider.cpp).

bool NodeInFrustum(NiNode* node, NiCamera* apCamera);

NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor);
// Builds a box of the given extents in a colour.

#if OBLIVION_VERSION < OBLIVION_1_2_0214
static const float hkFactor = 0.142876729f;
#else
extern const double hkFactor;
#endif

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Line of sight test of a script command: for the player, picks from the camera to three heights of the target's
// bounds before falling back to the detection test; prints the result when system output is on.
// Name src: FNV PDB. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004F9120 XB1.2.1 0x82237F78 PC1.2 0x004F91B0 PC1.1 0x004EEDA0 PC1.0 0x004EF260 XB1.0 ?.
bool Script::GetLOSConditionFunction(TESObjectREFR* apRefObject, TESForm* apParam1, UInt32 apParam2, double& afReturnValue)
{
    TESObjectREFR* pTarget = (TESObjectREFR*)apParam1;
    afReturnValue = 0.0;
    if (!apRefObject || !apRefObject->IsActor() || !pTarget)
        return true;
    Actor* pAttacker = (Actor*)apRefObject;
    if (apRefObject == (TESObjectREFR*)pPlayer)
    {
        if (pTarget->Get3D())
        {
            SceneGraph* pRoot = Main::spWorldRoot;
            NiCamera* pCamera = (NiCamera*)pRoot->GetFirstChildOutOfLine();
            NiCamera* pRootCamera = pRoot->GetCamera();
            NiNode* pNode = (NiNode*)NiObject::DynamicCast(&NiNode::ms_RTTI, pTarget->Get3D());
            if (NodeInFrustum(pNode, pRootCamera))
            {
                NiPoint3 kEye = pCamera->GetTranslate();
                bhkPickData kPick;
                MobileObject* pMobile = 0;
                if (pTarget->IsMobileObject())
                    pMobile = (MobileObject*)pTarget;
                SpecificItemCollector kCollector(L_LOS, pMobile);
                kPick.SetClosestCollector(&kCollector);
                NiPoint3 kTarget = pTarget->GetLocationOnReference();
                kPick.SetFrom(kEye);
                CFilter kFilter = pPlayer->GetCollisionFilter();
                kPick.m_filterInfo = (kFilter.iFilter & 0xFFFF001A) | 0x1A;
                float fHeight = (float)((pTarget->GetBoundMax().z) - pTarget->GetBoundMin().z);
                float afHeights[3];
                afHeights[0] = (float)(fHeight * 0.75 + kTarget.z);
                afHeights[1] = (float)(fHeight * 0.5 + kTarget.z);
                afHeights[2] = (float)(fHeight * 0.25 + kTarget.z);
                int i = 0;
                bool bFound = false;
                for (; i < 3; i++)
                {
                    kTarget.z = afHeights[i];
                    kPick.SetTo(kTarget);
                    NiAVObject* pHit = tes->Pick(kPick);
                    if (!pHit || TESObjectREFR::FindReferenceFor3D(pHit) == pTarget)
                    {
                        bFound = true;
                        break;
                    }
                }
                if (bFound)
                    afReturnValue = 1.0;
                else
                    afReturnValue = pAttacker->LineOfSight(0, pTarget, 1, 0, 0);
            }
        }
    }
    else
        afReturnValue = pAttacker->LineOfSight(0, pTarget, 1, 0, 0);
    if (Script::m_bSystemOutput)
    {
        if (afReturnValue != 0.0)
            Interface::PrintLine("%s sees %s", apRefObject->GetFullName(), pTarget->GetFullName());
        else
            Interface::PrintLine("%s can't see %s", apRefObject->GetFullName(), pTarget->GetFullName());
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool Actor::GetInWater()
{
    return bInWater ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SInt32 PlayerCharacter::GetAmountStolenSold()
{
    return iAmountStolenSold;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESFaction::GetPCAttack()
{
    return (data.cFlags & 0x20) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESFaction::GetPCMurder()
{
    return (data.cFlags & 0x40) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESFaction::GetPCSteal()
{
    return (data.cFlags & 0x10) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESFaction::GetPCSubmitAuthority()
{
    return (data.cFlags & 0x80) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESWeather::IsCloudy() const
{
    return (ucWeatherData[0xB] & 2) != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESWeather::IsPleasant() const
{
    return (ucWeatherData[0xB] & 1) != 0;
}
