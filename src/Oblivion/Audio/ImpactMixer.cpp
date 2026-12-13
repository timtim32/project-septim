// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Audio/ImpactMixer.cpp).
#include "BSHavok/bhkRigidBody.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include <math.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESSound.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSShared/BSFurnitureMarker.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "BSHavok/bhkRefObject.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/Animation.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExteriorCellLoader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESWater.h"
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "OblivionVersion.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendCollisionObjectAddRotation.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkUtilFunctions.h"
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
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSTestObjects.h"
#include "BSShared/BSUtilities.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DefaultCombatStyle.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LipSyncBackgroundManager.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/Misc/calendar.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SigilStoneMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicHitEffect.h"
#include "Oblivion/Magic/MagicLight.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/ReanimateEffect.h"
#include "Oblivion/Magic/SummonCreatureEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/ActorValue.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSBipNode.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/CombatFormulas.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/Havok/WeaponObject.h"
#include "TESShared/IOManager.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/LipSynchAnim.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Oblivion/Pathfinding/PathAvoider.h"




#include "TESShared/GlobalFunc.h"
float RandomFloat(float max);

SInt32 RandomInt(SInt32 max);


#include "TESShared/BSTimer.h"

#if OBLIVION_VERSION >= OBLIVION_1_1_425
#define IMPACT_SOUND_FLAGS 0x4102
#else
// 1.1 change: impact, block and equip sounds are fetched with flags 0x4102 instead of 0x2102.
#define IMPACT_SOUND_FLAGS 0x2102
#endif
// Point of the last collision sound.

// GLOBAL PC1.2.1 0x00B3C0F0 XB1.2.1 ? PC1.2 0x00B3C0F0 PC1.1 0x00AFFF9C PC1.0 0x00AE64BC XB1.0 ?. Name src: OR PDB
AudioManager* ImpactMixer::pAudioManager;

// GLOBAL PC1.2.1 0x00B3C0F4 XB1.2.1 ? PC1.2 0x00B3C0F4 PC1.1 0x00000014 PC1.0 0x00000014 XB1.0 ?. Name src: OR PDB
NiPoint3 ImpactMixer::lastloc;

// Selects the active audio manager, defaulting to the application one.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AF850 XB1.2.1 ? PC1.2 0x006AF230 PC1.1 0x00696DB0 PC1.0 0x00696CE0 XB1.0 ?.
void ImpactMixer::Initialize(AudioManager* pAudMan)
{
    if (pAudMan)
        ImpactMixer::pAudioManager = pAudMan;
    else
        ImpactMixer::pAudioManager = appMain->GetAudioManager();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AF870 XB1.2.1 ? PC1.2 0x006AF250 PC1.1 0x00697870 PC1.0 0x006977A0 XB1.0 ?.
void ImpactMixer::DeInitialize()
{
    ImpactMixer::pImpactMap.RemoveAll();
}
// 1.0/1.1 read the mass settings directly; 1.2 goes through Setting::GetFloatPtr.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#define IMPACT_MASS_SETTING(s) (s).uValue.f
#else
#define IMPACT_MASS_SETTING(s) *(s).GetFloatPtr()
#endif


// Plays the sounds of both materials of a collision near the listener, at most once per pair within the
// collision sound time delta: pitch rises with the impact speed, the volume and the minimum distance follow the
// impact; pair times older than four deltas are dropped, and the whole table when it holds over 256 pairs.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006B0C70 XB1.2.1 0x8246E2D8 PC1.2 0x006B0650 PC1.1 0x00697F10 PC1.0 0x00697E50 XB1.0 ?.
void ImpactMixer::PlayCollisionSound(COLLISION_SOUND& arDataIn)
{
    if (arDataIn.pBody1 == arDataIn.pBody2 && arDataIn.pBody1)
        return;
    if (TESGameSound::GetImpactSoundCount() >= ImpactMixer::iMaxImpactSoundCount.uValue.u)
        return;
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A26270 XB1.2.1 ? PC1.2 0x00A25F90 PC1.1 0x009FA240 PC1.0 0x009E8BD0 XB1.0 ?.
    // GLOBAL PC1.2.1 0x00B3C100 XB1.2.1 ? PC1.2 0x00B3C100 PC1.1 0x00B00100 PC1.0 0x00AE6600 XB1.0 ? `ImpactMixer::PlayCollisionSound'::`6'::kcriticalSection. Name src: EXE
    static BSCriticalSection kcriticalSection;
    kcriticalSection.Enter("ImpactMixer::PlayCollisionSound");
    if (!ImpactMixer::IsInitialized())
        ImpactMixer::Initialize(0);
    float fPitch = arDataIn.fVelocity * 0.0142875f;
    float fVolume = arDataIn.fVelocity / 200.0f;
    if (arDataIn.cMaterialType1 == 0x1F && arDataIn.cMaterialType2 == 6)
        fVolume *= 4.0f;
    if (Main::GetSceneIsComplex())
    {
#if OBLIVION_VERSION < OBLIVION_1_1_425
        NiPoint3 listenPt = ImpactMixer::pAudioManager->vListenerPosition;
        if ((listenPt - arDataIn.Location).Length() > (float)(ImpactMixer::fMaxFootstepDistance.uValue.f * 0.5f))
#else
        NiPoint3* pListener = &ImpactMixer::pAudioManager->vListenerPosition;
        NiPoint3 kDelta;
        kDelta.x = pListener->x;
        kDelta.y = pListener->y;
        kDelta.z = pListener->z;
        kDelta.x -= arDataIn.Location.x;
        kDelta.y -= arDataIn.Location.y;
        kDelta.z -= arDataIn.Location.z;
        if (kDelta.Length() > (float)(ImpactMixer::fMaxFootstepDistance.uValue.f * 0.5f))
#endif
        {
            kcriticalSection.Leave();
            return;
        }
    }
    {
        {
        float fmass1 = arDataIn.pBody1 ? arDataIn.pBody1->GetDynamicMass() : 5.0f;
        float fmass2 = arDataIn.pBody2 ? arDataIn.pBody2->GetDynamicMass() : 5.0f;
        if (arDataIn.cMaterialType1 >= 15)
            arDataIn.cMaterialType1 -= 15;
        if (arDataIn.cMaterialType2 >= 15)
            arDataIn.cMaterialType2 -= 15;
        TESSound* info = ImpactMixer::GetSoundForType(arDataIn.cMaterialType1, fmass1);
        TESSound* info2 = ImpactMixer::GetSoundForType(arDataIn.cMaterialType2, fmass2);
        UInt32 uiCurrentTime = appTimer.GetTime();
        TESGameSoundHandle* pSoundHand = 0;
        TESGameSoundHandle* pSoundHand2 = 0;
        UInt32 uiLast = 0;
        if (ImpactMixer::pImpactMap.GetAt(arDataIn.iID, uiLast)
            && uiCurrentTime - uiLast < ImpactMixer::iCollisionSoundTimeDelta.uValue.u)
        {
            kcriticalSection.Leave();
            return;
        }
        ImpactMixer::pImpactMap.SetAt(arDataIn.iID, uiCurrentTime);
        if (info && !(arDataIn.cMaterialType1 == 7 && arDataIn.cMaterialType2 == 7))
#if OBLIVION_VERSION < OBLIVION_1_1_425
            pSoundHand = ImpactMixer::pAudioManager->GetSoundHandle(info->GetFormID(), 0x2102, arDataIn.iID != 0);
#else
            pSoundHand = ImpactMixer::pAudioManager->GetSoundHandle(info->GetFormID(), 0x4102, 0);
#endif
        if (info2 && !(arDataIn.cMaterialType1 == 7 && arDataIn.cMaterialType2 == 7))
#if OBLIVION_VERSION < OBLIVION_1_1_425
            pSoundHand2 = ImpactMixer::pAudioManager->GetSoundHandle(info2->GetFormID(), 0x2102, arDataIn.iID + 1 != 0); // 1.0 inc/setne form
#else
            pSoundHand2 = ImpactMixer::pAudioManager->GetSoundHandle(info2->GetFormID(), 0x4102, 0);
#endif
        if (pSoundHand)
        {
            pSoundHand->SetPosition(arDataIn.Location.x, arDataIn.Location.y, arDataIn.Location.z);
            pSoundHand->SetFrequency(min(1.0f, fPitch / 20.0f) * 0.2f + 0.9f);
            pSoundHand->SetVolume(max(min(fVolume * 0.5f, 1.0), 0.0));
            ImpactMixer::pAudioManager->SetMinMaxDistanceExact(pSoundHand->GetID(), (UInt8)fVolume, 25.0f);
            pSoundHand->Play(false);
            delete pSoundHand;
        }
        if (pSoundHand2)
        {
            pSoundHand2->SetPosition(arDataIn.Location.x, arDataIn.Location.y, arDataIn.Location.z);
            pSoundHand2->SetFrequency(min(1.0f, fPitch / 20.0f) * 0.2f + 0.9f);
            pSoundHand2->SetVolume(max(min(fVolume * 0.5f, 1.0), 0.0));
            ImpactMixer::pAudioManager->SetMinMaxDistanceExact(pSoundHand2->GetID(), (UInt8)fVolume, 25.0f);
            pSoundHand2->Play(false);
            delete pSoundHand2;
        }
        }
        ImpactMixer::lastloc = arDataIn.Location;
        UInt32 uiWindow = ImpactMixer::iCollisionSoundTimeDelta.uValue.u * 4;
        NiTMapIterator pos = ImpactMixer::pImpactMap.GetFirstPos();
        UInt32 itimeOut = appTimer.GetTime();
        UInt32 iloopcount = 0;
        while (pos)
        {
            SInt32 $TSS0;
            UInt32 val;
            iloopcount++;
            ImpactMixer::pImpactMap.GetNext(pos, $TSS0, val);
            if (itimeOut - val > uiWindow)
            {
                ImpactMixer::pImpactMap.RemoveAt($TSS0);
                pos = ImpactMixer::pImpactMap.GetFirstPos();
            }
            if (iloopcount > 0x100)
            {
                ImpactMixer::pImpactMap.RemoveAll();
                break;
            }
        }
    }
    kcriticalSection.Leave();
}

// Plays the draw (event 9) or sheathe (event 10) sound of an actor's weapon when it is near the listener; two-handed
// weapons keep the normal pitch, others are pitched by the weapon speed.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x006B07F0 XB1.2.1 0x8246FF78 PC1.2 0x006B01D0 PC1.1 0x006974E0 PC1.0 0x00697410 XB1.0 ?.
void ImpactMixer::PlayEquipSound(TESObjectREFR* apRef, SInt32 aiType)
{
    if (TESGameSound::iImpactSoundCount >= ImpactMixer::iMaxImpactSoundCount.uValue.u)
        return;
    if (!ImpactMixer::pAudioManager)
        ImpactMixer::pAudioManager = appMain->GetAudioManager();
    NiPoint3 kPos = apRef->GetLocationOnReference();
#ifdef XENON // the Xbox measures from the X3DAudio listener (metres, scaled back to game units); no complex-scene halving
    NiPoint3 kDelta;
    kDelta.x = ImpactMixer::pAudioManager->kListener.Position.x * 69.9f;
    kDelta.y = ImpactMixer::pAudioManager->kListener.Position.y * 69.9f;
    kDelta.z = ImpactMixer::pAudioManager->kListener.Position.z * 69.9f;
    kDelta.x -= kPos.x;
    kDelta.y -= kPos.y;
    kDelta.z -= kPos.z;
    if (kDelta.Length() > ImpactMixer::fMaxFootstepDistance.uValue.f)
        return;
#else
    float fRange = ImpactMixer::fMaxFootstepDistance.uValue.f;
    if (Main::bSceneIsComplex)
        fRange *= 0.5f;
#if OBLIVION_VERSION < OBLIVION_1_1_425
    NiPoint3 kDelta = ImpactMixer::pAudioManager->vListenerPosition;
#else // 1.1 change: the listener position is copied per component.
    NiPoint3 kDelta;
    kDelta.x = ImpactMixer::pAudioManager->vListenerPosition.x;
    kDelta.y = ImpactMixer::pAudioManager->vListenerPosition.y;
    kDelta.z = ImpactMixer::pAudioManager->vListenerPosition.z;
#endif
    kDelta.x -= kPos.x;
    kDelta.y -= kPos.y;
    kDelta.z -= kPos.z;
    if (kDelta.Length() > fRange)
        return;
#endif
    bool bTwoHanded = false;
    Actor* pactor = dynamic_cast<Actor*>(apRef);
    if (!pactor)
        return;
    if (!pactor->GetCurrentAIProcess())
        return;
    ItemChange* pEntry = pactor->GetCurrentAIProcess()->GetCurrentWeapon(true);
    TESBoundObject* pForm = pEntry ? pEntry->GetContainerObject() : 0;
    if (!pForm)
        return;
    TESObjectWEAP* pWeapon = dynamic_cast<TESObjectWEAP*>(pForm);
    if (!pWeapon)
        return;
    char acName[MAX_PATH];
    switch ((SInt8)pWeapon->GetWeaponType())
    {
    case WEAPON_BLADE_ONE_HAND:
        strcpy(acName, "WPNBlade1Hand");
        break;
    case WEAPON_BLUNT_ONE_HAND:
        strcpy(acName, "WPNBlunt1Hand");
        break;
    case WEAPON_BLADE_TWO_HAND:
        bTwoHanded = true;
        strcpy(acName, "WPNBlade2Hand");
        break;
    case WEAPON_BLUNT_TWO_HAND:
        bTwoHanded = true;
        strcpy(acName, "WPNBlunt2Hand");
        break;
    case WEAPON_MARKSMAN_BOW:
        strcpy(acName, "WPNBow");
        break;
    case WEAPON_STAFF:
        strcpy(acName, "WPNStaff");
        break;
    default:
        return;
    }
    switch (aiType)
    {
    case 9:
        strcat(acName, "Equip");
        break;
    case 10:
        strcat(acName, "Unequip");
        break;
    }
    bool bSneaking = pactor->IsSneaking();
    if (!ImpactMixer::pAudioManager)
        return;
    TESGameSoundHandle* pSound = ImpactMixer::pAudioManager->GetSoundHandleByEditorName(acName, IMPACT_SOUND_FLAGS, true);
    if (!pSound)
        return;
    pSound->SetPosition(kPos.x, kPos.y, kPos.z);
    ImpactMixer::pAudioManager->RegisterMovingSound(*(UInt32*)pSound, apRef);
    if (!bTwoHanded)
    {
#ifdef XENON // single-precision on the Xbox
        pSound->SetFrequency(1.0f / ((1.0f - pWeapon->GetData()->fReach) * 0.5f
            + pWeapon->GetData()->fReach));
#else
        pSound->SetFrequency(1.0f / ((1.0f - pWeapon->GetData()->fReach) * 0.5f
            + pWeapon->GetData()->fReach));
#endif
    }
    if (bSneaking)
        pSound->SetVolume(0.4f);
    else
        pSound->SetVolume(1.0f);
    pSound->Play(false);
    delete pSound;
}

// Picks the collision sound of a material for a mass: static below a tiny mass, then small, medium or large by the
// material's mass thresholds. Materials 14 to 29 have no sound; 30 sounds like stone.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006B0350 XB1.2.1 ? PC1.2 0x006AFD30 PC1.1 0x006970F0 PC1.0 0x00697020 XB1.0 ?.
TESSound* ImpactMixer::GetSoundForType(SInt32 aiType, float afMass)
{
    TESSound* info = 0;
    switch (aiType)
    {
    case 0:
    case 30:
        if (afMass < 0.0001f)
            info = pDataHandler->GetSound("CStoneStatic");
        else if (afMass < IMPACT_MASS_SETTING(ImpactMixer::fStoneMediumMass))
            info = pDataHandler->GetSound("CStoneSmall");
        else if (afMass < IMPACT_MASS_SETTING(ImpactMixer::fStoneLargeMass))
            info = pDataHandler->GetSound("CStoneMedium");
        else
            info = pDataHandler->GetSound("CStoneLarge");
        break;
    case 2:
        if (afMass < IMPACT_MASS_SETTING(ImpactMixer::fEarthMediumMass))
            info = pDataHandler->GetSound("CEarthSmall");
        else if (afMass < IMPACT_MASS_SETTING(ImpactMixer::fEarthLargeMass))
            info = pDataHandler->GetSound("CEarthMedium");
        else
            info = pDataHandler->GetSound("CEarthLarge");
        break;
    case 4:
        if (afMass < 6.0f)
            info = pDataHandler->GetSound("CGrassSmall");
        else if (afMass < 70.0f)
            info = pDataHandler->GetSound("CGrassMedium");
        else
            info = pDataHandler->GetSound("CGrassLarge");
        break;
    case 5:
        if (afMass < 0.0001f)
            info = pDataHandler->GetSound("CMetalStatic");
        else if (afMass < IMPACT_MASS_SETTING(ImpactMixer::fMetalMediumMass))
            info = pDataHandler->GetSound("CMetalSmall");
        else if (afMass < IMPACT_MASS_SETTING(ImpactMixer::fMetalLargeMass))
            info = pDataHandler->GetSound("CMetalMedium");
        else
            info = pDataHandler->GetSound("CMetalLarge");
        break;
    case 9:
        if (afMass < 0.0001f)
            info = pDataHandler->GetSound("CWoodStatic");
        else if (afMass < IMPACT_MASS_SETTING(ImpactMixer::fWoodMediumMass))
            info = pDataHandler->GetSound("CWoodSmall");
        else if (afMass < IMPACT_MASS_SETTING(ImpactMixer::fWoodLargeMass))
            info = pDataHandler->GetSound("CWoodMedium");
        else
            info = pDataHandler->GetSound("CWoodLarge");
        break;
    case 1:
        if (afMass < IMPACT_MASS_SETTING(ImpactMixer::fClothMediumMass))
            info = pDataHandler->GetSound("CClothSmall");
        else if (afMass < IMPACT_MASS_SETTING(ImpactMixer::fClothLargeMass))
            info = pDataHandler->GetSound("CClothMedium");
        else
            info = pDataHandler->GetSound("CClothLarge");
        break;
    case 6:
        info = pDataHandler->GetSound("COrganicSmall");
        break;
    case 7:
        if (afMass < IMPACT_MASS_SETTING(ImpactMixer::fSkinMediumMass))
            info = pDataHandler->GetSound("CSkinSmall");
        else if (afMass < IMPACT_MASS_SETTING(ImpactMixer::fSkinLargeMass))
            info = pDataHandler->GetSound("CSkinMedium");
        else
            info = pDataHandler->GetSound("CSkinLarge");
        break;
    case 3:
        if (afMass < 6.0f)
            info = pDataHandler->GetSound("CGlassSmall");
        else if (afMass < 15.0f)
            info = pDataHandler->GetSound("CGlassMedium");
        else
            info = pDataHandler->GetSound("CGlassLarge");
        break;
    case 8:
        if (afMass < 6.0f)
            info = pDataHandler->GetSound("CWoodSmall");
        else if (afMass < 15.0f)
            info = pDataHandler->GetSound("CWoodMedium");
        else
            info = pDataHandler->GetSound("CWoodLarge");
        break;
    case 13:
        // The original tests the medium threshold twice, so chains are never medium.
        if (afMass < IMPACT_MASS_SETTING(ImpactMixer::fChainMediumMass))
            info = pDataHandler->GetSound("CChainSmall");
        else if (afMass < IMPACT_MASS_SETTING(ImpactMixer::fChainMediumMass))
            info = pDataHandler->GetSound("CChainMedium");
        else
            info = pDataHandler->GetSound("CChainLarge");
        break;
    case 10:
        info = pDataHandler->GetSound("CSpecialHeavyStone");
        break;
    case 11:
        info = pDataHandler->GetSound("CSpecialHeavyMetal");
        break;
    case 12:
        info = pDataHandler->GetSound("CSpecialHeavyWood");
        break;
    }
    return info;
}

// INIT PC1.2.1 0x009FF340 XB1.2.1 0x82A0B010 PC1.2 0x009FF060 PC1.1 0x009D7C70 PC1.0 0x009C6D00 XB1.0 ?.
// DEST PC1.2.1 0x00A26280 XB1.2.1 0x82A21948 PC1.2 0x00A25FA0 PC1.1 0x009FA260 PC1.0 0x009E8BF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B16244 XB1.2.1 ? PC1.2 0x00B16244 PC1.1 0x00B00034 PC1.0 0x00AE6554 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::iCollisionSoundTimeDelta("iCollisionSoundTimeDelta:Audio", 50);

// INIT PC1.2.1 0x009FF3A0 XB1.2.1 0x82A0B050 PC1.2 0x009FF0C0 PC1.1 0x009D7C90 PC1.0 0x009C6D20 XB1.0 ?.
// DEST PC1.2.1 0x00A262B0 XB1.2.1 0x82A21958 PC1.2 0x00A25FD0 PC1.1 0x009FA270 PC1.0 0x009E8C00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1624C XB1.2.1 ? PC1.2 0x00B1624C PC1.1 0x00AFFFD4 PC1.0 0x00AE64F4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fWoodMediumMass("fWoodMediumMassMin:Audio", 7.0f);

// INIT PC1.2.1 0x009FF400 XB1.2.1 0x82A0B090 PC1.2 0x009FF120 PC1.1 0x009D7CB0 PC1.0 0x009C6D40 XB1.0 ?.
// DEST PC1.2.1 0x00A262E0 XB1.2.1 0x82A21968 PC1.2 0x00A26000 PC1.1 0x009FA280 PC1.0 0x009E8C10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B16254 XB1.2.1 ? PC1.2 0x00B16254 PC1.1 0x00B0003C PC1.0 0x00AE655C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fWoodLargeMass("fWoodLargeMassMin:Audio", 15.0f);

// INIT PC1.2.1 0x009FF460 XB1.2.1 0x82A0B0D0 PC1.2 0x009FF180 PC1.1 0x009D7CD0 PC1.0 0x009C6D60 XB1.0 ?.
// DEST PC1.2.1 0x00A26310 XB1.2.1 0x82A21978 PC1.2 0x00A26030 PC1.1 0x009FA290 PC1.0 0x009E8C20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1625C XB1.2.1 ? PC1.2 0x00B1625C PC1.1 0x00B00084 PC1.0 0x00AE65A4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fStoneMediumMass("fStoneMediumMassMin:Audio", 5.0f);

// INIT PC1.2.1 0x009FF4C0 XB1.2.1 0x82A0B110 PC1.2 0x009FF1E0 PC1.1 0x009D7CF0 PC1.0 0x009C6D80 XB1.0 ?.
// DEST PC1.2.1 0x00A26340 XB1.2.1 0x82A21988 PC1.2 0x00A26060 PC1.1 0x009FA2A0 PC1.0 0x009E8C30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B16264 XB1.2.1 ? PC1.2 0x00B16264 PC1.1 0x00AFFFF4 PC1.0 0x00AE6514 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fStoneLargeMass("fStoneLargeMassMin:Audio", 3e+01f);

// INIT PC1.2.1 0x009FF520 XB1.2.1 0x82A0B150 PC1.2 0x009FF240 PC1.1 0x009D7D10 PC1.0 0x009C6DA0 XB1.0 ?.
// DEST PC1.2.1 0x00A26370 XB1.2.1 0x82A21998 PC1.2 0x00A26090 PC1.1 0x009FA2B0 PC1.0 0x009E8C40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1626C XB1.2.1 ? PC1.2 0x00B1626C PC1.1 0x00B0000C PC1.0 0x00AE652C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fEarthMediumMass("fEarthMediumMassMin:Audio", 5.0f);

// INIT PC1.2.1 0x009FF580 XB1.2.1 0x82A0B190 PC1.2 0x009FF2A0 PC1.1 0x009D7D30 PC1.0 0x009C6DC0 XB1.0 ?.
// DEST PC1.2.1 0x00A263A0 XB1.2.1 0x82A219A8 PC1.2 0x00A260C0 PC1.1 0x009FA2C0 PC1.0 0x009E8C50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B16274 XB1.2.1 ? PC1.2 0x00B16274 PC1.1 0x00B0007C PC1.0 0x00AE659C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fEarthLargeMass("fEarthLargeMassMin:Audio", 3e+01f);

// INIT PC1.2.1 0x009FF5E0 XB1.2.1 0x82A0B1D0 PC1.2 0x009FF300 PC1.1 0x009D7D50 PC1.0 0x009C6DE0 XB1.0 ?.
// DEST PC1.2.1 0x00A263D0 XB1.2.1 0x82A219B8 PC1.2 0x00A260F0 PC1.1 0x009FA2D0 PC1.0 0x009E8C60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1627C XB1.2.1 ? PC1.2 0x00B1627C PC1.1 0x00B0006C PC1.0 0x00AE658C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fSkinMediumMass("fSkinMediumMassMin:Audio", 5.0f);

// INIT PC1.2.1 0x009FF640 XB1.2.1 0x82A0B210 PC1.2 0x009FF360 PC1.1 0x009D7D70 PC1.0 0x009C6E00 XB1.0 ?.
// DEST PC1.2.1 0x00A26400 XB1.2.1 0x82A219C8 PC1.2 0x00A26120 PC1.1 0x009FA2E0 PC1.0 0x009E8C70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B16284 XB1.2.1 ? PC1.2 0x00B16284 PC1.1 0x00AFFFB0 PC1.0 0x00AE64D0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fSkinLargeMass("fSkinLargeMassMin:Audio", 3e+01f);

// INIT PC1.2.1 0x009FF6A0 XB1.2.1 0x82A0B250 PC1.2 0x009FF3C0 PC1.1 0x009D7D90 PC1.0 0x009C6E20 XB1.0 ?.
// DEST PC1.2.1 0x00A26430 XB1.2.1 0x82A219D8 PC1.2 0x00A26150 PC1.1 0x009FA2F0 PC1.0 0x009E8C80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1628C XB1.2.1 ? PC1.2 0x00B1628C PC1.1 0x00B000B0 PC1.0 0x00AE65D0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fChainMediumMass("fChainMediumMassMin:Audio", 5.0f);

// INIT PC1.2.1 0x009FF700 XB1.2.1 0x82A0B290 PC1.2 0x009FF420 PC1.1 0x009D7DB0 PC1.0 0x009C6E40 XB1.0 ?.
// DEST PC1.2.1 0x00A26460 XB1.2.1 0x82A219E8 PC1.2 0x00A26180 PC1.1 0x009FA300 PC1.0 0x009E8C90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B16294 XB1.2.1 ? PC1.2 0x00B16294 PC1.1 0x00B000C4 PC1.0 0x00AE65E4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fChainLargeMass("fChainLargeMassMin:Audio", 3e+01f);

// INIT PC1.2.1 0x009FF760 XB1.2.1 0x82A0B2D0 PC1.2 0x009FF480 PC1.1 0x009D7DD0 PC1.0 0x009C6E60 XB1.0 ?.
// DEST PC1.2.1 0x00A26490 XB1.2.1 0x82A219F8 PC1.2 0x00A261B0 PC1.1 0x009FA310 PC1.0 0x009E8CA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1629C XB1.2.1 ? PC1.2 0x00B1629C PC1.1 0x00B00000 PC1.0 0x00AE6520 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fMetalMediumMass("fMetalMediumMassMin:Audio", 8.0f);

// INIT PC1.2.1 0x009FF7C0 XB1.2.1 0x82A0B310 PC1.2 0x009FF4E0 PC1.1 0x009D7DF0 PC1.0 0x009C6E80 XB1.0 ?.
// DEST PC1.2.1 0x00A264C0 XB1.2.1 0x82A21A08 PC1.2 0x00A261E0 PC1.1 0x009FA320 PC1.0 0x009E8CB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B162A4 XB1.2.1 ? PC1.2 0x00B162A4 PC1.1 0x00B00074 PC1.0 0x00AE6594 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fMetalLargeMass("fMetalLargeMassMin:Audio", 25.0f);

// INIT PC1.2.1 0x009FF820 XB1.2.1 0x82A0B350 PC1.2 0x009FF540 PC1.1 0x009D7E10 PC1.0 0x009C6EA0 XB1.0 ?.
// DEST PC1.2.1 0x00A264F0 XB1.2.1 0x82A21A18 PC1.2 0x00A26210 PC1.1 0x009FA330 PC1.0 0x009E8CC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B162AC XB1.2.1 ? PC1.2 0x00B162AC PC1.1 0x00B00014 PC1.0 0x00AE6534 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fClothMediumMass("fClothMediumMassMin:Audio", 8.0f);

// INIT PC1.2.1 0x009FF880 XB1.2.1 0x82A0B390 PC1.2 0x009FF5A0 PC1.1 0x009D7E30 PC1.0 0x009C6EC0 XB1.0 ?.
// DEST PC1.2.1 0x00A26520 XB1.2.1 0x82A21A28 PC1.2 0x00A26240 PC1.1 0x009FA340 PC1.0 0x009E8CD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B162B4 XB1.2.1 ? PC1.2 0x00B162B4 PC1.1 0x00AFFFB8 PC1.0 0x00AE64D8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fClothLargeMass("fClothLargeMassMin:Audio", 25.0f);

// INIT PC1.2.1 0x009FF8E0 XB1.2.1 0x82A0B3D0 PC1.2 0x009FF600 PC1.1 0x009D7E50 PC1.0 0x009C6EE0 XB1.0 ?.
// DEST PC1.2.1 0x00A26550 XB1.2.1 0x82A21A38 PC1.2 0x00A26270 PC1.1 0x009FA350 PC1.0 0x009E8CE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B162BC XB1.2.1 ? PC1.2 0x00B162BC PC1.1 0x00AFFFC0 PC1.0 0x00AE64E0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fGlassMediumMass("fGlassMediumMassMin:Audio", 8.0f);

// INIT PC1.2.1 0x009FF940 XB1.2.1 0x82A0B410 PC1.2 0x009FF660 PC1.1 0x009D7E70 PC1.0 0x009C6F00 XB1.0 ?.
// DEST PC1.2.1 0x00A26580 XB1.2.1 0x82A21A48 PC1.2 0x00A262A0 PC1.1 0x009FA360 PC1.0 0x009E8CF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B162C4 XB1.2.1 ? PC1.2 0x00B162C4 PC1.1 0x00B000D4 PC1.0 0x00AE65F4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fGlassLargeMass("fGlassLargeMassMin:Audio", 25.0f);

// INIT PC1.2.1 0x009FF9A0 XB1.2.1 0x82A0B450 PC1.2 0x009FF6C0 PC1.1 0x009D7E90 PC1.0 0x009C6F20 XB1.0 ?.
// DEST PC1.2.1 0x00A265B0 XB1.2.1 0x82A21A58 PC1.2 0x00A262D0 PC1.1 0x009FA370 PC1.0 0x009E8D00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B162CC XB1.2.1 ? PC1.2 0x00B162CC PC1.1 0x00B00094 PC1.0 0x00AE65B4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fMedWpnWeight("fMediumWeaponWeightMin:Audio", 8.0f);

// INIT PC1.2.1 0x009FFA00 XB1.2.1 0x82A0B490 PC1.2 0x009FF720 PC1.1 0x009D7EB0 PC1.0 0x009C6F40 XB1.0 ?.
// DEST PC1.2.1 0x00A265E0 XB1.2.1 0x82A21A68 PC1.2 0x00A26300 PC1.1 0x009FA380 PC1.0 0x009E8D10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B162D4 XB1.2.1 ? PC1.2 0x00B162D4 PC1.1 0x00B000A0 PC1.0 0x00AE65C0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fLargeWpnWeight("fLargeWeaponWeightMin:Audio", 25.0f);

// INIT PC1.2.1 0x009FFA60 XB1.2.1 0x82A0B4D0 PC1.2 0x009FF780 PC1.1 0x009D7ED0 PC1.0 0x009C6F60 XB1.0 ?.
// DEST PC1.2.1 0x00A26610 XB1.2.1 0x82A21A78 PC1.2 0x00A26330 PC1.1 0x009FA390 PC1.0 0x009E8D20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B162DC XB1.2.1 ? PC1.2 0x00B162DC PC1.1 0x00B00028 PC1.0 0x00AE6548 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fMedWpnSpeed("fMediumWeaponSpeedMax:Audio", 1.1f);

// INIT PC1.2.1 0x009FFAC0 XB1.2.1 0x82A0B510 PC1.2 0x009FF7E0 PC1.1 0x009D7EF0 PC1.0 0x009C6F80 XB1.0 ?.
// DEST PC1.2.1 0x00A26640 XB1.2.1 0x82A21A88 PC1.2 0x00A26360 PC1.1 0x009FA3A0 PC1.0 0x009E8D30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B162E4 XB1.2.1 ? PC1.2 0x00B162E4 PC1.1 0x00B0005C PC1.0 0x00AE657C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fLargeWpnSpeed("fLargeWeaponSpeedMax:Audio", 0.95f);

// INIT PC1.2.1 0x009FFB20 XB1.2.1 0x82A0B550 PC1.2 0x009FF840 PC1.1 0x009D7F10 PC1.0 0x009C6FA0 XB1.0 ?.
// DEST PC1.2.1 0x00A26670 XB1.2.1 0x82A21A98 PC1.2 0x00A26390 PC1.1 0x009FA3B0 PC1.0 0x009E8D40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B162EC XB1.2.1 ? PC1.2 0x00B162EC PC1.1 0x00B00054 PC1.0 0x00AE6574 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::bUseSpeedForWeaponSwish("bUseSpeedForWeaponSwish:Audio", true);

// INIT PC1.2.1 0x009FFB80 XB1.2.1 0x82A0B590 PC1.2 0x009FF8A0 PC1.1 0x009D7F30 PC1.0 0x009C6FC0 XB1.0 ?.
// DEST PC1.2.1 0x00A266A0 XB1.2.1 0x82A21AA8 PC1.2 0x00A263C0 PC1.1 0x009FA3C0 PC1.0 0x009E8D50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B162F4 XB1.2.1 ? PC1.2 0x00B162F4 PC1.1 0x00B00064 PC1.0 0x00AE6584 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fPlayerFootVolume("fPlayerFootVolume:Audio", 0.9f);

// INIT PC1.2.1 0x009FFBE0 XB1.2.1 0x82A0B5D0 PC1.2 0x009FF900 PC1.1 0x009D7F50 PC1.0 0x009C6FE0 XB1.0 ?.
// DEST PC1.2.1 0x00A266D0 XB1.2.1 0x82A21AB8 PC1.2 0x00A263F0 PC1.1 0x009FA3D0 PC1.0 0x009E8D60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B162FC XB1.2.1 ? PC1.2 0x00B162FC PC1.1 0x00AFFFE4 PC1.0 0x00AE6504 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::fMaxFootstepDistance("fMaxFootstepDistance:Audio", 1.1e+03f);

// INIT PC1.2.1 0x009FFC40 XB1.2.1 0x82A0B610 PC1.2 0x009FF960 PC1.1 0x009D7F70 PC1.0 0x009C7000 XB1.0 ?.
// DEST PC1.2.1 0x00A26700 XB1.2.1 0x82A21AC8 PC1.2 0x00A26420 PC1.1 0x009FA3E0 PC1.0 0x009E8D70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B16304 XB1.2.1 ? PC1.2 0x00B16304 PC1.1 0x00B000A8 PC1.0 0x00AE65C8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ImpactMixer::iMaxImpactSoundCount("iMaxImpactSoundCount:Audio", 32);

// Out of line in another file.
template <> NiTPointerMap<int, unsigned int>::~NiTPointerMap();

// INIT PC1.2.1 0x009FFCA0 XB1.2.1 0x82A0B650 PC1.2 0x009FF9C0 PC1.1 0x009D7F90 PC1.0 0x009C7020 XB1.0 ?.
// DEST PC1.2.1 0x00A26730 XB1.2.1 0x82A21AD8 PC1.2 0x00A26450 PC1.1 0x009FA250 PC1.0 0x009E8BE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1630C XB1.2.1 ? PC1.2 0x00B1630C PC1.1 0x00AFFFA0 PC1.0 0x00AE64C0 XB1.0 ?. Name src: OR PDB
NiTPointerMap<int, unsigned int> ImpactMixer::pImpactMap;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006AFFF0 XB1.2.1 0x8246F710 PC1.2 0x006AF9D0 PC1.1 0x00696DD0 PC1.0 0x00696D00 XB1.0 ?.
void ImpactMixer::PlayWeaponBlock(SInt32 aiAttWeaponType, SInt32 targetWeaponType, NiPoint3 aAttacker, NiPoint3 aDefender, bool bEnchantedWeapon)
{
    TESGameSoundHandle* sound = 0;
    TESGameSoundHandle* targetSound = 0;
    if (!ImpactMixer::pAudioManager || TESGameSound::iImpactSoundCount >= ImpactMixer::iMaxImpactSoundCount.uValue.u)
        return;
    switch (aiAttWeaponType)
    {
    case -1:
        sound = ImpactMixer::pAudioManager->GetSoundHandleByEditorName("WPNBlockHand", IMPACT_SOUND_FLAGS, true); break;
    case 0: case 1:
        if (bEnchantedWeapon)
            sound = ImpactMixer::pAudioManager->GetSoundHandleByEditorName("WPNHitBladeEnchanted", IMPACT_SOUND_FLAGS, true);
        else
            sound = ImpactMixer::pAudioManager->GetSoundHandleByEditorName("WPNBlockBlade", IMPACT_SOUND_FLAGS, true);
        break;
    case 2: case 3:
        if (bEnchantedWeapon)
            sound = ImpactMixer::pAudioManager->GetSoundHandleByEditorName("WPNHitBluntEnchanted", IMPACT_SOUND_FLAGS, true);
        else
            sound = ImpactMixer::pAudioManager->GetSoundHandleByEditorName("WPNBlockBlunt", IMPACT_SOUND_FLAGS, true);
        break;
    case 4:
        sound = ImpactMixer::pAudioManager->GetSoundHandleByEditorName("WPNBlockStaff", IMPACT_SOUND_FLAGS, true); break;
    case 5:
        sound = ImpactMixer::pAudioManager->GetSoundHandleByEditorName("WPNBlockBow", IMPACT_SOUND_FLAGS, true); break;
    }
    switch (targetWeaponType)
    {
    case -1:
        targetSound = ImpactMixer::pAudioManager->GetSoundHandleByEditorName("WPNBlockHand", IMPACT_SOUND_FLAGS, true); break;
    case 0: case 1:
        targetSound = ImpactMixer::pAudioManager->GetSoundHandleByEditorName("WPNBlockBlade", IMPACT_SOUND_FLAGS, true); break;
    case 2: case 3:
        targetSound = ImpactMixer::pAudioManager->GetSoundHandleByEditorName("WPNBlockBlunt", IMPACT_SOUND_FLAGS, true); break;
    case 4:
        targetSound = ImpactMixer::pAudioManager->GetSoundHandleByEditorName("WPNBlockStaff", IMPACT_SOUND_FLAGS, true); break;
    case 5:
        targetSound = ImpactMixer::pAudioManager->GetSoundHandleByEditorName("WPNBlockBow", IMPACT_SOUND_FLAGS, true); break;
    }
    NiPoint3 kMid;
    kMid.x = (aAttacker.x < aDefender.x ? aAttacker.x : aDefender.x) + ((aAttacker.x > aDefender.x ? aAttacker.x : aDefender.x) - (aAttacker.x < aDefender.x ? aAttacker.x : aDefender.x)) * 0.5f;
    kMid.y = (aAttacker.y < aDefender.y ? aAttacker.y : aDefender.y) + ((aAttacker.y > aDefender.y ? aAttacker.y : aDefender.y) - (aAttacker.y < aDefender.y ? aAttacker.y : aDefender.y)) * 0.5f;
    kMid.z = (aAttacker.z < aDefender.z ? aAttacker.z : aDefender.z) + ((aAttacker.z > aDefender.z ? aAttacker.z : aDefender.z) - (aAttacker.z < aDefender.z ? aAttacker.z : aDefender.z)) * 0.5f;
    if (sound)
    {
        sound->SetPosition(kMid.x, kMid.y, kMid.z);
        sound->SetVolume(0.98f);
        float frequency = RandomFloat(0.15f) + 1.0f;
        sound->SetFrequency(frequency);
        sound->Play(false);
    }
    if (targetSound)
    {
        targetSound->SetPosition(kMid.x, kMid.y, kMid.z);
        targetSound->SetVolume(0.98f);
        float frequency = RandomFloat(0.15f) + 1.0f;
        targetSound->SetFrequency(frequency);
        targetSound->Play(false);
    }
    if (sound)
        delete sound;
    if (targetSound)
        delete targetSound;
}

// Reports an attack.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006AF880 XB1.2.1 0x8246DAF8 PC1.2 0x006AF260 PC1.1 0x00697880 PC1.0 0x006977B0 XB1.0 ?.
void ImpactMixer::PlayHitSound(Actor* apAttacker, float afDamage, float afDefDamage, Actor* apTarget, SInt32 aiWeaponType, SInt32 aiArmorType,
    SInt32 aiShieldType, bool abFakeHit, bool abEnchantedWeapon)
{
    if (!apAttacker || TESGameSound::iImpactSoundCount >= ImpactMixer::iMaxImpactSoundCount.uValue.u)
        return;
    if (!ImpactMixer::pAudioManager)
        ImpactMixer::pAudioManager = appMain->GetAudioManager();
    bool shield = false;
    TESGameSoundHandle* armorSound = 0;
    TESGameSoundHandle* hitSound = 0;
    TESGameSoundHandle* damageSound = 0;
    ItemChange* entry = apAttacker->GetCurrentAIProcess()->GetCurrentWeapon(1);
    TESForm* item = entry ? entry->GetItemChangeObject() : 0;
    TESObjectWEAP* weapon = item ? dynamic_cast<TESObjectWEAP*>((TESBoundObject*)item) : 0;
    NiPoint3 pos = apAttacker->GetLocationOnReference();
    AudioManager* audio = ImpactMixer::pAudioManager;
#ifndef XENON // the Xbox plays hit sounds at any distance
    if (Main::GetSceneIsComplex())
    {
        NiPoint3 delta(audio->vListenerPosition.x, audio->vListenerPosition.y, audio->vListenerPosition.z);
        delta -= pos;
        float distance = (float)sqrt(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (distance > (float)(ImpactMixer::fMaxFootstepDistance.uValue.f * 0.5f))
#else
        if (distance > (float)(ImpactMixer::fMaxFootstepDistance.uValue.f * 0.5))
#endif
            return;
    }
#endif
    if (!apTarget)
    {
        TESGameSoundHandle* sound;
        if (weapon)
        {
            TESSound* form;
            if (ImpactMixer::bUseSpeedForWeaponSwish.uValue.b)
            {
                float speed = weapon->GetData()->fSpeed;
                if (!(speed > *ImpactMixer::fMedWpnSpeed.GetFloatPtr()))
                {
                    if (speed < *ImpactMixer::fMedWpnSpeed.GetFloatPtr() && speed > *ImpactMixer::fLargeWpnSpeed.GetFloatPtr())
                        form = pDataHandler->GetSound("WPNSwishMedium");
                    else
                        form = pDataHandler->GetSound("WPNSwishLarge");
                }
                else
                    form = pDataHandler->GetSound("WPNSwishSmall");
            }
            else
            {
                float weight = static_cast<TESWeightForm*>(weapon)->GetFormWeight();
                if (!(weight < *ImpactMixer::fMedWpnWeight.GetFloatPtr()))
                {
                    if (weight > *ImpactMixer::fMedWpnWeight.GetFloatPtr() && weight < *ImpactMixer::fLargeWpnWeight.GetFloatPtr())
                        form = pDataHandler->GetSound("WPNSwishMedium");
                    else
                        form = pDataHandler->GetSound("WPNSwishLarge");
                }
                else
                    form = pDataHandler->GetSound("WPNSwishSmall");
            }
            if (!form)
                return;
            sound = ImpactMixer::pAudioManager->GetSoundHandle(form->GetFormID(), IMPACT_SOUND_FLAGS, 1);
        }
        else
            sound = audio->GetSoundHandleByEditorName("WPNSwishHand", IMPACT_SOUND_FLAGS, true);
        if (!sound)
            return;
        sound->SetPosition(pos.x, pos.y, pos.z);
        ImpactMixer::pAudioManager->RegisterMovingSound(sound->GetID(), apAttacker);
        sound->Play(false);
        delete sound;
        return;
    }
    pos = apTarget->GetLocationOnReference();
    TESSound* pSound = 0;
    if (aiArmorType >= 0)
    {
        if (aiArmorType)
            pSound = pDataHandler->GetSound("PHYArmorHitHeavy");
        else
            pSound = pDataHandler->GetSound("PHYArmorHitLight");
    }
    else if (aiShieldType >= 0)
    {
        switch (aiShieldType)
        {
        case 0:
            shield = true;
            pSound = pDataHandler->GetSound("WPNBlockShieldLight");
            break;
        case 1:
            shield = true;
            pSound = pDataHandler->GetSound("WPNBlockShieldHeavy");
            break;
        }
    }
    if (pSound)
        armorSound = ImpactMixer::pAudioManager->GetSoundHandle(pSound->GetFormID(), IMPACT_SOUND_FLAGS, 1);
    bool flesh = false;
    if (!abFakeHit)
    {
        TESSound* damageForm;
#ifdef VIBLIVION
        // In 32-bit 1.2.0416, ((TESCreature*)apTarget)->GetData()->eType reads Creature+0x104
        // (bRagDoll, 0 or 1), so == 2 is always false and creatures always take the flesh/fur path.
        // On x64, TESCreature::Data.eType shifts to +0x1E0 (0x40 bytes past sizeof(Creature) == 0x1A0),
        // causing an out-of-bounds read; preserve vanilla 1.2.0416 audio parity without the OOB read.
        if (apTarget->IsCreature())
        {
            flesh = true;
            damageForm = pDataHandler->GetSound("PHYDamageFur");
        }
#else
        // Bethesda bug: the reference is read as its base form, so this tests Creature+0x104 against TESCreature::type undead.
        if (apTarget->IsCreature() && ((TESCreature*)apTarget)->GetData()->eType == 2)
            damageForm = pDataHandler->GetSound("PHYDamageBone");
        else if (apTarget->IsCreature())
        {
            flesh = true;
            damageForm = pDataHandler->GetSound("PHYDamageFur");
        }
#endif
        else
        {
            flesh = true;
            damageForm = pDataHandler->GetSound("PHYDamageFlesh");
        }
        if (damageForm)
            damageSound = ImpactMixer::pAudioManager->GetSoundHandle(damageForm->GetFormID(), IMPACT_SOUND_FLAGS, true);
    }
    bool weaponHit = false;
    if (aiWeaponType < 0 && apAttacker->IsCreature())
    {
        TESCreature* creature = dynamic_cast<TESCreature*>(apAttacker->GetObjectReference());
        const TESSound* sound = creature->PickCreatureSound(CREA_SOUND_WEAPON);
        if (sound && ImpactMixer::pAudioManager)
        {
            hitSound = ImpactMixer::pAudioManager->GetSoundHandle(sound->GetFormID(), IMPACT_SOUND_FLAGS, 1);
        }
    }
    if (!hitSound)
    {
        TESSound* pSound;
        switch (aiWeaponType)
        {
        case 0:
        case 1:
            weaponHit = true;
            if (abEnchantedWeapon)
                pSound = pDataHandler->GetSound("WPNHitBladeFleshEnchanted");
            else if (flesh && !shield)
                pSound = pDataHandler->GetSound("WPNHitBladeFlesh");
            else
                pSound = pDataHandler->GetSound("WPNHitBlade");
            break;
        case 2:
        case 3:
            weaponHit = true;
            if (abEnchantedWeapon)
                pSound = pDataHandler->GetSound("WPNHitBluntFleshEnchanted");
            else if (flesh && !shield)
                pSound = pDataHandler->GetSound("WPNHitBluntFlesh");
            else
                pSound = pDataHandler->GetSound("WPNHitBlunt");
            break;
        case 5:
            pSound = pDataHandler->GetSound("WPNHitArrow");
            break;
        default:
            pSound = pDataHandler->GetSound("WPNHitHand");
            break;
        }
        if (pSound)
            hitSound = ImpactMixer::pAudioManager->GetSoundHandle(pSound->GetFormID(), IMPACT_SOUND_FLAGS, 1);
    }
    if (hitSound)
    {
        hitSound->SetPosition(pos.x, pos.y, pos.z);
        if (apAttacker->GetCurrentAIProcess() && weapon)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            hitSound->SetFrequency(0.05f - RandomFloat(0.1f) + 1.0f);
#else
            hitSound->SetFrequency(0.05f - RandomFloat(0.1f) + 1.0);
#endif
        hitSound->SetVolume(GetCombatSoundWeaponPct() * 0.98f);
        ImpactMixer::pAudioManager->RegisterMovingSound(hitSound->GetID(), apTarget);
    }
    if (weaponHit && flesh)
    {
        if (damageSound)
        {
            damageSound->Release();
            delete damageSound;
            damageSound = 0;
        }
    }
    else if (damageSound && afDamage > 0.0f)
    {
        float ratio = afDamage / apTarget->GetBaseActorValue(ActorValue::HEALTH);
        if (ratio > 1.0f)
            ratio = 1.0f;
        damageSound->SetVolume(GetCombatSoundFleshPct() * 0.98f);
        damageSound->SetPosition(pos.x, pos.y, pos.z);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        damageSound->SetFrequency(1.0f - ratio / 10.0f - 0.05f);
#else
        damageSound->SetFrequency(1.0 - ratio / 10.0 - 0.05f);
#endif
        ImpactMixer::pAudioManager->RegisterMovingSound(damageSound->GetID(), apTarget);
    }
    if (armorSound)
    {
        armorSound->SetPosition(pos.x, pos.y, pos.z);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        armorSound->SetFrequency((RandomInt(4) - 2) / 200.0f + 1.0f);
#else
        armorSound->SetFrequency((RandomInt(4) - 2) / 200.0 + 1.0);
#endif
        ImpactMixer::pAudioManager->RegisterMovingSound(armorSound->GetID(), apTarget);
        armorSound->SetVolume(GetCombatSoundArmorPct() * 0.98f);
        armorSound->Play(0);
    }
    if (damageSound)
        damageSound->Play(0);
    if (hitSound)
    {
        hitSound->Play(0);
        delete hitSound;
    }
    if (damageSound)
        delete damageSound;
    if (armorSound)
        delete armorSound;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 TESGameSound::GetImpactSoundCount()
{
    return iImpactSoundCount;
}
