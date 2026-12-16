// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/ActiveEffect.cpp).
#include "DevTools/DevTools.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/type/hkColor.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/AbsorbEffect.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/BoundItemEffect.h"
#include "Oblivion/Magic/CureEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicHitEffect.h"
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/ScriptEffect.h"
#include "Oblivion/Magic/ShieldEffect.h"
#include "Oblivion/Magic/SummonCreatureEffect.h"
#include "Oblivion/Magic/SunDamageEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Magic/VampirismEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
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
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TeleportData.h"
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
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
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
#include "TESShared/TESSkill.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTexture.h"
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
#include "xmmintrin.h"

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0068D7A0 XB1.2.1 0x824451E0 PC1.2 0x0068D190 PC1.1 0x00676BD0 PC1.0 0x00676EF0 XB1.0 ?.
ActiveEffect::ActiveEffect(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    this->pSpell = apSpell;
    eSpellType = apSpell->GetSpellType();
    this->pEffect = apEffect;
    fElapsedSeconds = 0.0f;
#ifdef VIBLIVION
    dElapsedSeconds = 0.0;
    fLastElapsedSeconds = 0.0f;
    bHasElapsedSeconds = true;
#endif
    bStarted = 0;
    bFinished = 0;
    bDone = 0;
    fMagnitude = (float)apEffect->GetMagnitude();
    fDuration = (float)apEffect->GetDuration();
    pTarget = 0;
    this->pCaster = apCaster;
    pPersistentSound = 0;
    pSource = 0;
    pHitEffects = 0;
    iFlags = 0;
}

// FUNCTION PC1.2.1 0x0068D970 XB1.2.1 0x824452D0 PC1.2 0x0068D360 PC1.1 0x00676E80 PC1.0 0x00677110 XB1.0 ?.
ActiveEffect::~ActiveEffect()
{
    BSSimpleList<MagicHitEffect*>* plist = pHitEffects;
    if (plist)
    {
        while (plist && !(plist->IsEmpty()))
        {
            MagicHitEffect* peffect = plist->m_item;
            peffect->SetFinished(1);
            peffect->SetActiveEffect(0);
            plist = plist->m_pkNext;
        }
    }
    if (this->pHitEffects)
        pHitEffects->RemoveAll();
    delete pHitEffects;
#ifndef XENON
    // The Xbox destructor does not stop or free the persistent sound.
    if (pPersistentSound)
    {
        this->pPersistentSound->Stop();
        TESGameSoundHandle* oldSound = pPersistentSound;
        if (oldSound)
        {
            delete oldSound;
        }
        pPersistentSound = 0;
    }
#endif
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068D820 XB1.2.1 0x82445388 PC1.2 0x0068D210 PC1.1 0x00676C50 PC1.0 0x00676F70 XB1.0 ?.
ActiveEffect* ActiveEffect::Copy()
{
    ActiveEffect* presult = new ActiveEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068D8A0 XB1.2.1 ? PC1.2 0x0068D290 PC1.1 0x00676CC0 PC1.0 0x00676FE0 XB1.0 ?.
void ActiveEffect::CopyData(ActiveEffect* apDestination)
{
    ActiveEffect* other = apDestination;
    other->fElapsedSeconds = fElapsedSeconds;
#ifdef VIBLIVION
    other->dElapsedSeconds = dElapsedSeconds;
    other->fLastElapsedSeconds = fLastElapsedSeconds;
    other->bHasElapsedSeconds = bHasElapsedSeconds;
#endif
    other->pSpell = pSpell;
    other->pEffect = pEffect;
    other->bStarted = bStarted;
    other->bFinished = bFinished;
    other->bDone = bDone;
    other->bWornEnchantment = bWornEnchantment;
    other->fMagnitude = fMagnitude;
    other->fDuration = fDuration;
    other->pTarget = pTarget;
    other->pCaster = pCaster;
    other->eSpellType = eSpellType;
    other->pSource = this->pSource;
    other->iFlags = iFlags;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068D9F0 XB1.2.1 ? PC1.2 0x0068D3E0 PC1.1 0x00676D20 PC1.0 0x00677040 XB1.0 ?.
bool ActiveEffect::FromWornEnchantment()
{
    return pSource && (pSource->GetFormType() == ARMO_ID || pSource->GetFormType() == CLOT_ID);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt16 ActiveEffect::GetActiveEffectSaveSize(ActiveEffect* apEffect, Actor* apActor)
{
    UInt32 extra = 0;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x2A)
        extra = 2;
    return apEffect->GetSaveSize(apActor) + extra + 5;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068DA40 XB1.2.1 0x82446168 PC1.2 0x0068D430 PC1.1 0x00677110 PC1.0 0x006773A0 XB1.0 ?.
UInt16 ActiveEffect::GetSaveSize(Actor* apActor)
{
    UInt16 isize = 0x1C;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x2A)
    {
        isize = 0x1D;
        for (BSSimpleList<MagicHitEffect*>* plist = pHitEffects; plist; plist = plist->m_pkNext)
        {
            if (plist->IsEmpty())
                break;
            MagicHitEffect* phitEffect = plist->m_item;
            isize += phitEffect->GetSaveSize(this, apActor) + 1;
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x48)
        isize += 4;
    else if (pSaveLoadGame->GetCurrentVersion() >= 0x41)
        isize += 1;
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068DAD0 XB1.2.1 0x82446258 PC1.2 0x0068D4C0 PC1.1 0x00677190 PC1.0 0x00677420 XB1.0 ?.
void ActiveEffect::SaveGame(Actor* apActor)
{
    pSaveLoadGame->SaveGameData(&fElapsedSeconds, 4);
    pSaveLoadGame->SaveGameData(&bStarted, 1);
    pSaveLoadGame->SaveGameData(&bFinished, 1);
    pSaveLoadGame->SaveGameData(&bWornEnchantment, 1);
    pSaveLoadGame->SaveGameData(&fMagnitude, 4);
    pSaveLoadGame->SaveGameData(&fDuration, 4);
    UInt32 icasterID = 0;
    if (pCaster)
        icasterID = this->pCaster->GetMagicCasterFormID();
    pSaveLoadGame->SaveNumericID(&icasterID, 4);
    UInt32 itargetID = 0;
    if (pTarget)
        itargetID = this->pTarget->GetMagicTargetFormID();
    pSaveLoadGame->SaveNumericID(&itargetID, 4);
    UInt32 isourceID = 0;
    if (pSource)
        isourceID = this->pSource->GetFormID();
    pSaveLoadGame->SaveNumericID(&isourceID, 4);
    pSaveLoadGame->SaveGameData(&bDone, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x2A)
    {
        UInt8 ccount = 0;
        UInt8* pcount = (UInt8*)pSaveLoadGame->GetBufferPointer();
        pSaveLoadGame->SaveGameData(&ccount, 1);
        for (BSSimpleList<MagicHitEffect*>* plist = pHitEffects; plist; plist = plist->m_pkNext)
        {
            if (plist->IsEmpty())
                break;
            MagicHitEffect* phitEffect = plist->m_item;
            UInt8 chitEffectType = phitEffect->GetType();
            pSaveLoadGame->SaveGameData(&chitEffectType, 1);
            phitEffect->SaveGame(this, apActor);
            ccount++;
        }
        *pcount = ccount;
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x48)
        pSaveLoadGame->SaveGameData(&iFlags, 4);
    else if (pSaveLoadGame->GetCurrentVersion() >= 0x41)
    {
        bool btempNoHitEffect = IsFlagSet(NO_HITEFFECT_FORCED);
        pSaveLoadGame->SaveGameData(&btempNoHitEffect, 1);
    }
}

// Reads the effect from the save.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068E3A0 XB1.2.1 0x82446480 PC1.2 0x0068DD90 PC1.1 0x00677350 PC1.0 0x006775E0 XB1.0 ?.
void ActiveEffect::LoadGame(Actor* apActor)
{
    pSaveLoadGame->LoadGameData(&fElapsedSeconds, 4);
#ifdef VIBLIVION
    dElapsedSeconds = (double)fElapsedSeconds;
    fLastElapsedSeconds = fElapsedSeconds;
    bHasElapsedSeconds = true;
#endif
    pSaveLoadGame->LoadGameData(&bStarted, 1);
    pSaveLoadGame->LoadGameData(&bFinished, 1);
    pSaveLoadGame->LoadGameData(&bWornEnchantment, 1);
    pSaveLoadGame->LoadGameData(&fMagnitude, 4);
    pSaveLoadGame->LoadGameData(&fDuration, 4);
    UInt32 icasterID;
    pSaveLoadGame->LoadNumericID(&icasterID, 4);
    pCaster = (MagicCaster*)(uintptr_t)icasterID;
    UInt32 itargetID;
    pSaveLoadGame->LoadNumericID(&itargetID, 4);
    pTarget = (MagicTarget*)(uintptr_t)itargetID;
    UInt32 isourceID;
    pSaveLoadGame->LoadNumericID(&isourceID, 4);
    pSource = (TESBoundObject*)(TESForm*)(uintptr_t)isourceID;
    pSaveLoadGame->LoadGameData(&bDone, 1);
    UInt8 version = pSaveLoadGame->GetCurrentVersion();
    if (version >= 0x2A)
    {
        UInt8 ccount;
        pSaveLoadGame->LoadGameData(&ccount, 1);
        for (UInt32 i = 0; i < ccount; i++)
        {
            UInt8 chitEffectType;
            pSaveLoadGame->LoadGameData(&chitEffectType, 1);
            MagicHitEffect* phitEffect = 0;
            switch (chitEffectType)
            {
            case 5:
                phitEffect = new MagicModelHitEffect;
                break;
            case 6:
                phitEffect = new MagicShaderHitEffect;
                break;
            default:
                Warning("Unknown magic hit effect type: %i", chitEffectType);
                break;
            }
            phitEffect->LoadGame(this, apActor);
            if (!pHitEffects)
                this->pHitEffects = new BSSimpleList<MagicHitEffect*>(phitEffect);
            else
            {
                BSSimpleList<MagicHitEffect*>* list = pHitEffects;
                if (list->m_item)
                {
                    BSSimpleList<MagicHitEffect*>* node = new BSSimpleList<MagicHitEffect*>(list->m_item);
                    node->m_pkNext = list->m_pkNext;
                    list->m_pkNext = node;
                }
                list->m_item = phitEffect;
            }
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x48)
        pSaveLoadGame->LoadGameData(&iFlags, 4);
    else if (pSaveLoadGame->GetCurrentVersion() >= 0x41)
    {
        bool btempNoHitEffect;
        pSaveLoadGame->LoadGameData(&btempNoHitEffect, 1);
        if (btempNoHitEffect)
            ForceNoHitEffect();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068DC90 XB1.2.1 0x824467A8 PC1.2 0x0068D680 PC1.1 0x006775B0 PC1.0 0x00677840 XB1.0 ?.
void ActiveEffect::InitLoadGame(Actor* apActor)
{
    UInt32 icasterID = (UInt32)(uintptr_t)pCaster;
    if (icasterID)
        this->pCaster = MagicCaster::GetMagicCasterByNumericID(icasterID);
    UInt32 itargetID = (UInt32)(uintptr_t)pTarget;
    if (itargetID)
        this->pTarget = MagicTarget::GetMagicTargetByNumericID(itargetID);
    TESForm* savedForm = pSource;
    if (itargetID)
        this->pSource = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)savedForm));
    if (pSaveLoadGame->GetCurrentVersion() >= 0x2A)
    {
        for (BSSimpleList<MagicHitEffect*>* plist = pHitEffects; plist; plist = plist->m_pkNext)
        {
            if (plist->IsEmpty())
                break;
            MagicHitEffect* phitEffect = plist->m_item;
            phitEffect->InitLoadGame(this, apActor);
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0068E600 XB1.2.1 0x824468A0 PC1.2 0x0068DFF0 PC1.1 0x00677650 PC1.0 0x006778E0 XB1.0 ?.
void ActiveEffect::FinishInitLoadGame(Actor* apActor)
{
    if (pSaveLoadGame->GetCurrentVersion() >= 0x2A)
    {
        for (BSSimpleList<MagicHitEffect*>* plist = pHitEffects; plist; plist = plist->m_pkNext)
        {
            if (plist->IsEmpty())
                break;
            MagicHitEffect* phitEffect = plist->m_item;
            phitEffect->FinishInitLoadGame(this, apActor, 0);
            g_processManager.AddTempEffect(phitEffect);
        }
    }
    if (pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::PERSIST))
        StartSound();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068DDC0 XB1.2.1 0x82446BA0 PC1.2 0x0068D7B0 PC1.1 0x006776C0 PC1.0 0x00677950 XB1.0 ?.
UInt16 ActiveEffect::GetActiveEffectListSaveSize(BSSimpleList<ActiveEffect*>* apActiveEffectList, Actor* apActor)
{
    UInt16 isize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    isize += 2;
    BSSimpleList<ActiveEffect*>* node = apActiveEffectList;
    while (node && !node->IsEmpty())
    {
        isize += GetActiveEffectSaveSize(node->GetItem(), apActor);
        node = node->GetNext();
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    LOG_SAVE_SIZE(isize, 0x348, ".\\Magic\\ActiveEffect.cpp");
#else
    LOG_SAVE_SIZE(isize, 0x353, ".\\Magic\\ActiveEffect.cpp");
#endif
    return isize;
}

// Resolves the form IDs read from the save.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068DEB0 XB1.2.1 0x82446CB8 PC1.2 0x0068D8A0 PC1.1 0x006777B0 PC1.0 0x00677A40 XB1.0 ?.
void ActiveEffect::SaveActiveEffectList(BSSimpleList<ActiveEffect*>* apActiveEffectList, Actor* apActor)
{
    SAVE_BLOCK_BEGIN_LOG();
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    for (BSSimpleList<ActiveEffect*>* pNode = (BSSimpleList<ActiveEffect*>*)apActiveEffectList; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->IsEmpty())
            break;
        SaveActiveEffect(pNode->m_item, apActor);
        ++icount;
    }
#ifdef XENON  // saves are little-endian
    *pcount = SwapSaveUInt16((UInt16)icount);
#else
    *pcount = (UInt16)icount;
#endif
    SAVE_BLOCK_END(OBLIVION_SRC_LINE(0x36B, 0x360, 0x360), ".\\Magic\\ActiveEffect.cpp");
}

// Clears the caster if it matches.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068D900 XB1.2.1 0x82447310 PC1.2 0x0068D2F0 PC1.1 0x00676DD0 PC1.0 0x006770F0 XB1.0 ?.
bool ActiveEffect::CheckDeletedCaster(MagicCaster* apCaster)
{
    bool result = false;
    if (apCaster == pCaster)
    {
        this->pCaster = 0;
        result = true;
    }
    return result;
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x006A3680 XB1.2.1 0x82467218 PC1.2 0x00693A30 PC1.1 0x00677AC0 PC1.0 0x00677D50 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068EA10 XB1.2.1 ? PC1.2 0x0068E400 PC1.1 0x00677EE0 PC1.0 0x00678170 XB1.0 ?.
void ActiveEffect::Dispel(bool abNow)
{
    bFinished = 1;
    if (abNow)
        UpdateEffect(0.0f);
}

typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);
// Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0068D920 XB1.2.1 ? PC1.2 0x0068D310 PC1.1 0x006779F0 PC1.0 0x00677C80 XB1.0 ?.
template NiTMapBase<NiTPointerAllocator<unsigned int >, MagicSystem::EffectID, ActiveEffectCreateFn >::~NiTMapBase();

// FUNCTION PC1.2.1 0x0068D940 XB1.2.1 0x82447450 PC1.2 0x0068D330 PC1.1 0x00677A80 PC1.0 0x00677D10 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >,MagicSystem::EffectID,ActiveEffect * (*)(MagicCaster *,MagicItem *,EffectItem *)>;

// Effect factories by effect code.
// Out of line in another file.
template <> NiTPointerMap<MagicSystem::EffectID, ActiveEffectCreateFn>::~NiTPointerMap();
// INIT PC1.2.1 0x009FEA00 XB1.2.1 0x82A0A508 PC1.2 0x009FE720 PC1.1 0x009D3260 PC1.0 0x009C2B10 XB1.0 ?.
// DEST PC1.2.1 0x00A25F90 XB1.2.1 0x82A21848 PC1.2 0x00A25CB0 PC1.1 0x009FA140 PC1.0 0x009E8AC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B15A0C XB1.2.1 0x82A75138 PC1.2 0x00B15A0C PC1.1 0x00AFED90 PC1.0 0x00AE54B8 XB1.0 ?. Name src: OR PDB
NiTPointerMap<MagicSystem::EffectID, ActiveEffectCreateFn> ActiveEffect::pActivationMap;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068DA10 XB1.2.1 ? PC1.2 0x0068D400 PC1.1 0x006770E0 PC1.0 0x00677370 XB1.0 ?.
bool ActiveEffect::RegisterActiveEffect(MagicSystem::EffectID aeEffectID, ActiveEffectCreateFn apInstantiateFunction)
{
    ActiveEffect::pActivationMap.SetAt((MagicSystem::EffectID)aeEffectID, apInstantiateFunction);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068DA30 XB1.2.1 ? PC1.2 0x0068D420 PC1.1 0x00677100 PC1.0 0x00677390 XB1.0 ?.
void ActiveEffect::FreeActiveEffects()
{
    ActiveEffect::pActivationMap.RemoveAll();
}

float FloorValue(float value);

// Scales the duration or the magnitude, keeping the magnitude at least 1.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068E170 XB1.2.1 0x82445A58 PC1.2 0x0068DB60 PC1.1 0x00676F00 PC1.0 0x00677190 XB1.0 ?.
void ActiveEffect::AdjustEffectiveness(float afMultiplier)
{
    if (pEffect->GetEffectSetting()->IsFlagSetAll(EffectSetting::NO_DURATION | EffectSetting::NO_MAGNITUDE))
        return;
    if (afMultiplier == 1.0f)
        return;
    if (pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::NO_MAGNITUDE))
    {
        fDuration = afMultiplier * fDuration;
        return;
    }
    afMultiplier = FloorValue(afMultiplier * fMagnitude);
    this->fMagnitude = afMultiplier < 1.0f ? 1.0f : afMultiplier;
}

// The constructor and the compiler-generated copy constructor come from the throw below.
// FUNCTION PC1.2.1 0x0068F1D0 XB1.2.1 ? PC1.2 0x0068EC10 PC1.1 0x00678650 PC1.0 0x006788E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0068EA30 XB1.2.1 ? PC1.2 0x0068E420 PC1.1 0x00677F00 PC1.0 0x00678190 XB1.0 ?.
class ActiveEffect::exUnregisteredActiveEffect : public std::logic_error
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    exUnregisteredActiveEffect(const std::string& msg) : std::logic_error(msg) {}
};

// Effect setting flag tests. Names src: inferred

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068EA50 XB1.2.1 0x82445B00 PC1.2 0x0068E490 PC1.1 0x00677F20 PC1.0 0x006781B0 XB1.0 ?.
ActiveEffect* ActiveEffect::Activate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffectItem, TESBoundObject* apSource)
{
    MagicItem* pSpell = apSpell;
    EffectItem* pEffect = apEffectItem;
    if (pEffect->GetEffectSetting()->GetEffectID() == 'FFES')
        return new ScriptEffect(apCaster, pSpell, pEffect);
    ActiveEffect* presult;
    ActiveEffectCreateFn pInstantiateFunction = 0;
    if (ActiveEffect::pActivationMap.GetAt(pEffect->GetEffectID(), pInstantiateFunction) && pInstantiateFunction)
        presult = pInstantiateFunction(apCaster, pSpell, pEffect);
    else
    {
        EffectSetting* pSetting = pEffect->GetEffectSetting();
        switch ((SInt32)pSetting->GetEffectID())
        {
        case 'EHBA':
        case 'AFBA':
        case 'PSBA':
        case 'TABA':
        case 'KSBA':
            presult = new AbsorbEffect(apCaster, pSpell, pEffect);
            break;
        case 'IDUC':
            presult = new CureEffect(apCaster, pSpell, pEffect, (MagicSystem::SpellType)((UInt32)1));
            break;
        case 'OPUC':
            presult = new CureEffect(apCaster, pSpell, pEffect, (MagicSystem::SpellType)((UInt32)5));
            break;
        case 'APUC':
            presult = new CureEffect(apCaster, pSpell, pEffect, (MagicSystem::EffectID)((SInt32)'ARAP'));
            break;
        case 'DLHS':
        case 'HSIF':
        case 'HSRF':
        case 'HSIL':
            presult = new ShieldEffect(apCaster, pSpell, pEffect);
            break;
        default:
            if (pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE))
                presult = new SummonCreatureEffect(apCaster, pSpell, pEffect);
            else if (pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::USE_ASSOCIATED_WEAPON) || pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::USE_ASSOCIATED_ARMOR))
                presult = new BoundItemEffect(apCaster, pSpell, pEffect);
            else if (pEffect->GetEffectSetting()->IsActorValueUsed())
                presult = new ValueModifierEffect(apCaster, pSpell, pEffect);
            else
                throw ActiveEffect::exUnregisteredActiveEffect("Could not Activate unregistered effect!");
            break;
        }
    }
    if (presult)
        presult->pSource = apSource;
    return presult;
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0068DD30 XB1.2.1 0x82446970 PC1.2 0x0068D720 PC1.1 0x00676D40 PC1.0 0x00677060 XB1.0 ?.
void ActiveEffect::SaveActiveEffect(ActiveEffect* apEffect, Actor* apActor)
{
    if (pSaveLoadGame->GetCurrentVersion() >= 0x2A)
    {
        UInt16 isize = apEffect->GetSaveSize(apActor);
        pSaveLoadGame->SaveGameData(&isize, 2);
    }
    UInt32 ispellID = apEffect->pSpell->GetMagicItemFormID();
    pSaveLoadGame->SaveNumericID(&ispellID, 4);
    UInt8 ieffectIndex = apEffect->pSpell->GetEffectItemIndex(apEffect->pEffect);
    pSaveLoadGame->SaveGameData(&ieffectIndex, 1);
    apEffect->SaveGame(apActor);
}

// Sound settings of a TESSound (SNDD, at +0x38).
// Type location src: inferred.
struct ActiveEffectSoundData
{
    UInt32 pad00;                   // 00. Name src: inferred
    UInt32 uiFlags;                 // 04. Name src: inferred
    UInt32 pad08;                   // 08. Name src: inferred
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068E210 XB1.2.1 0x82445F80 PC1.2 0x0068DC00 PC1.1 0x00676F70 PC1.0 0x00677200 XB1.0 ?.
void ActiveEffect::StartSound()
{
    UInt32 isoundFileID = pEffect->GetEffectSetting()->GetHitSound() ? pEffect->GetEffectSetting()->GetHitSound()->GetFormID() : 0;
    if (!isoundFileID || !GetTarget() || pSpell->GetSpellType() == MagicSystem::ABILITY)
        return;
    Actor* ptargetActor = GetTarget() ? this->pTarget->GetTargetAsActor() : 0;
    TESSound::SOUND_DATA2 kData;
    EffectSetting* pSetting = this->pEffect->GetEffectSetting();
    bool bLoop = pSetting->IsFlagSet(EffectSetting::PERSIST);
    TESSound* pSound = pSetting->GetHitSound();
    if (pSound)
    {
        kData = pSound->GetData();
        bLoop = (kData.iFlags >> 4) & 1;
    }
    if (ptargetActor)
    {
        TESGameSoundHandle* psoundHandle = ptargetActor->PlaySoundA(isoundFileID, bLoop, 0x102, 0);
        if (!psoundHandle)
            return;
        if (!bLoop)
            delete psoundHandle;
        else
        {
            if (pPersistentSound)
            {
                this->pPersistentSound->Stop();
                delete pPersistentSound;
                pPersistentSound = 0;
            }
            pPersistentSound = psoundHandle;
        }
    }
    else
    {
        TESObjectREFR* ptargetObject = pTarget->GetTargetStatsObject();
        if (!ptargetObject)
            return;
        AudioManager* paudioManager = appMain->GetAudioManager();
        if (!paudioManager)
            return;
        TESGameSoundHandle* psoundHdl = paudioManager->GetSoundHandle(isoundFileID, 0x102, 0);
        if (!psoundHdl)
            return;
        NiPoint3 loc = ptargetObject->GetLocationOnReference();
        psoundHdl->SetPosition(loc.x, loc.y, loc.z);
        psoundHdl->Play(bLoop);
    }
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068E670 XB1.2.1 0x82445488 PC1.2 0x0068E060 PC1.1 0x00677AE0 PC1.0 0x00677D70 XB1.0 ?.
void ActiveEffect::UpdateEffect(float afSecondsElapsed)
{
    if (afSecondsElapsed > 0.0f && !bFinished)
    {
        if (!bStarted)
        {
            if (pTarget->GetTargetStatsObject() == (TESObjectREFR*)pPlayer && Interface::GetMenuMode())
                SetFlag(DEFERRED_SOUND);
            else
                StartSound();
            {
                UInt32 uitraceId = (UInt32)pEffect->GetEffectSetting()->GetEffectID();
                devtools::Event(devtools::EV_COMBAT, "effect-start target=%08X effect=%.4s magnitude=%.1f duration=%.1f",
                                pTarget && pTarget->GetTargetStatsObject() ? pTarget->GetTargetStatsObject()->GetFormID() : 0,
                                (const char*)&uitraceId, fMagnitude, fDuration);
            }
            Start();
            if (!(this->bFinished || bDone))
            {
                if (!(iFlags & NO_HITEFFECT_FORCED) && !pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::NO_HIT_EFFECT)
                    && (eSpellType != 4 || (MagicSystem::CheckEffectFlares((MagicSystem::EffectID)this->pEffect->GetEffectSetting()->GetEffectID()) && fMagnitude < 100.0f)))
                {
                    if (this->eSpellType == 4)
                        SetFlag(NO_HITEFFECT_NIF);
                    IngredientItem* pingredient = pSpell->GetSpellType() == MagicSystem::WORTCRAFT ? static_cast<IngredientItem*>(pSpell) : 0;
                    AlchemyItem* ppotion = this->pSpell->GetSpellType() == MagicSystem::POTION ? static_cast<AlchemyItem*>(this->pSpell) : 0;
                    bool bFood;
                    if (pingredient)
                        bFood = (pingredient->data.iFlags >> 1) & 1;
                    else if (ppotion)
                        bFood = ppotion->IsFood();
                    else
                        bFood = false;
                    if (!bFood)
                    {
                        if (this->pTarget->GetTargetStatsObject() == (TESObjectREFR*)pPlayer && Interface::GetMenuMode())
                        {
                            SetFlag(DEFERRED_HITEFFECT);
                        }
                        else
                        {
                            if (pHitEffects)
                            {
                                this->pHitEffects->RemoveAll();
                                delete pHitEffects;
                                pHitEffects = 0;
                            }
                            pHitEffects = MagicHitEffect::InstantiateHitEffects(this);
                        }
                    }
                }
                if (pTarget->GetTargetStatsObject() == (TESObjectREFR*)pPlayer)
                {
                    HUDMainMenu* pme = (HUDMainMenu*)Tile::GetMenuByClass(Interface::eHUDMainMenu)->GetMenu();
                    pme->UpdateActiveEffectIconList(this, false);
                }
                this->bStarted = 1;
                fElapsedSeconds = 0.0f;
#ifdef VIBLIVION
                dElapsedSeconds = 0.0;
                fLastElapsedSeconds = 0.0f;
                bHasElapsedSeconds = true;
#endif
            }
        }
    running:
        if (!bFinished && !bDone)
        {
            float fupdateTime = afSecondsElapsed;
#ifdef VIBLIVION
            // Accumulate elapsed seconds in double so long-lived effects advance accurately at high frame rates.
            if (!bHasElapsedSeconds || fElapsedSeconds != fLastElapsedSeconds)
                dElapsedSeconds = (double)fElapsedSeconds;
            if (eSpellType != 4 && eSpellType != 1 && !FromWornEnchantment() &&
                (double)fupdateTime + dElapsedSeconds > (double)fDuration)
            {
                fupdateTime = (float)((double)fDuration - dElapsedSeconds);
                dElapsedSeconds = (double)fDuration;
                fElapsedSeconds = fDuration;
            }
            else
            {
                dElapsedSeconds = (double)fupdateTime + dElapsedSeconds;
                fElapsedSeconds = (float)dElapsedSeconds;
            }
            fLastElapsedSeconds = fElapsedSeconds;
            bHasElapsedSeconds = true;
#else
            if (eSpellType != 4 && eSpellType != 1 && !FromWornEnchantment() && fupdateTime + this->fElapsedSeconds > fDuration)
            {
                fupdateTime = this->fDuration - fElapsedSeconds;
                fElapsedSeconds = fDuration;
            }
            else
            {
                fElapsedSeconds = fupdateTime + fElapsedSeconds;
            }
#endif
            if (pTarget->GetTargetStatsObject() == (TESObjectREFR*)pPlayer && !Interface::GetMenuMode())
            {
                if (IsFlagSet(DEFERRED_HITEFFECT))
                {
                    if (pHitEffects)
                    {
                        pHitEffects->RemoveAll();
                        delete pHitEffects;
                        pHitEffects = 0;
                    }
                    pHitEffects = MagicHitEffect::InstantiateHitEffects(this);
                    ClearFlag(DEFERRED_HITEFFECT);
                }
                if (IsFlagSet(DEFERRED_SOUND))
                {
                    StartSound();
                    ClearFlag(DEFERRED_SOUND);
                }
            }
            Update(fupdateTime);
            if (!bFinished && !bDone && pTarget->GetTargetStatsObject() == (TESObjectREFR*)pPlayer)
            {
                HUDMainMenu* pme = (HUDMainMenu*)Tile::GetMenuByClass(Interface::eHUDMainMenu)->GetMenu();
                pme->UpdateActiveEffectIconList(this, false);
            }
            if (eSpellType != 4 && eSpellType != 1 && !FromWornEnchantment())
            {
                if (pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::NO_DURATION) || fElapsedSeconds >= fDuration)
                    bFinished = 1;
            }
            if (pTarget->MagicTargetIsActor() && pTarget)
            {
                Actor* pActor = static_cast<Actor*>(pTarget);
                if (pActor && pActor->IsDead(true) && !pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::NO_DEATH_DISPEL))
                    bFinished = 1;
            }
        }
    }
    if (bStarted && bFinished && !bDone)
    {
        if (GetTarget() && pTarget->GetTargetStatsObject() == (TESObjectREFR*)pPlayer)
        {
            HUDMainMenu* pme = (HUDMainMenu*)Tile::GetMenuByClass(Interface::eHUDMainMenu)->GetMenu();
            pme->UpdateActiveEffectIconList(this, true);
        }
        Finish();
        bDone = 1;
#ifndef XENON  // Xbox leaves the persistent sound playing here
        if (pPersistentSound)
            this->pPersistentSound->Stop();
#endif
    }
}

#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068EE90 XB1.2.1 0x82446E38 PC1.2 0x0068E8D0 PC1.1 0x00678330 PC1.0 0x006785C0 XB1.0 ?.
void ActiveEffect::LoadActiveEffectList(BSSimpleList<ActiveEffect*>* apActiveEffectList, Actor* apActor)
{
    LOAD_BLOCK_BEGIN_OUTER(OBLIVION_SRC_LINE(0x373, 0x368, 0x368), ".\\Magic\\ActiveEffect.cpp");
    float fvampirismMagnitude = 0.0f;
    HUDMainMenu* pme = dynamic_cast<HUDMainMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu))->GetMenu());
    BSSimpleList<ActiveEffect*>* plist = (BSSimpleList<ActiveEffect*>*)apActiveEffectList;
    BSSimpleList<ActiveEffect*>* pNode = plist;
    while (pNode)
    {
        if (pNode->IsEmpty())
            break;
        ActiveEffect* peffect = pNode->m_item;
        if (dynamic_cast<VampirismEffect*>(peffect))
            fvampirismMagnitude = peffect->fMagnitude;
        if (apActor == pPlayer && pme)
            pme->UpdateActiveEffectIconList(peffect, true);
        if (peffect)
            delete peffect;
        pNode = pNode->m_pkNext;
    }
    plist->RemoveAll();
    UInt16 icount;
    pSaveLoadGame->LoadGameData(&icount, 2);
    for (SInt32 i = 0; i < icount; i++)
    {
        ActiveEffect* peffect = (ActiveEffect*)ActiveEffect::LoadActiveEffect(apActor);
        if (dynamic_cast<VampirismEffect*>(peffect) && apActor && apActor->GetCurrentAIProcess() && fvampirismMagnitude != peffect->fMagnitude)
            apActor->GetCurrentAIProcess()->Set3DUpdateFlag(1);
        if (peffect)
            plist->Insert(peffect, MagicTarget::ActiveEffectListCompareFn);
    }
    LOAD_BLOCK_END(OBLIVION_SRC_LINE(0x39F, 0x394, 0x394), ".\\Magic\\ActiveEffect.cpp");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068E030 XB1.2.1 0x82447130 PC1.2 0x0068DA20 PC1.1 0x00677940 PC1.0 0x00677BD0 XB1.0 ?.
void ActiveEffect::InitLoadGameActiveEffectList(BSSimpleList<ActiveEffect*>* apActiveEffectList, Actor* apActor)
{
    for (BSSimpleList<ActiveEffect*>* node = (BSSimpleList<ActiveEffect*>*)apActiveEffectList; node && (!node->IsEmpty()); node = node->m_pkNext)
    {
        ActiveEffect* peffect = node->m_item;
        peffect->InitLoadGame(apActor);
    }
}

// Loads a saved active effect: recreates it from its magic item and effect index and lets it load its own data,
// then skips to the record end; warns and skips the record when the effect no longer exists.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0068EDA0 XB1.2.1 0x82446A60 PC1.2 0x0068E7E0 PC1.1 0x00678260 PC1.0 0x006784F0 XB1.0 ?.
ActiveEffect* ActiveEffect::LoadActiveEffect(Actor* apLoadArg)
{
    UInt16 isize = 0x1C;
    UInt32 uiMagicItemID;
    UInt8 ieffectIndex;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x2A)
        pSaveLoadGame->LoadGameData(&isize, 2);
    pSaveLoadGame->LoadNumericID(&uiMagicItemID, 4);
    pSaveLoadGame->LoadGameData(&ieffectIndex, 1);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    UInt8* pStart = (UInt8*)pSaveLoadGame->GetBufferPointer();
#endif
    MagicItem* pspell = MagicItem::GetMagicItemByNumericID(uiMagicItemID);
    if (pspell)
    {
        EffectItem* pEffect = pspell->GetEffectItemByIndex(ieffectIndex);
        if (pEffect)
        {
            ActiveEffect* pActive = ActiveEffect::Activate(0, pspell, pEffect, 0);
            pActive->LoadGame((Actor*)apLoadArg);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
            UInt8* pCur = (UInt8*)pSaveLoadGame->GetBufferPointer();
            UInt32 uiRead = pCur - pStart;
            if (uiRead != isize)
                pSaveLoadGame->m_pBuffer = pCur + (isize - uiRead);
#endif
            return pActive;
        }
    }
    pSaveLoadGame->AdvanceBuffer(isize);
    Warning("Could not load active effect with spell %08X and effect index %i", uiMagicItemID, ieffectIndex);
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068E060 XB1.2.1 0x824471C0 PC1.2 0x0068DA50 PC1.1 0x00677970 PC1.0 0x00677C00 XB1.0 ?.
void ActiveEffect::FinishInitLoadGameActiveEffectList(BSSimpleList<ActiveEffect*>* apActiveEffectList, Actor* apActor)
{
    for (BSSimpleList<ActiveEffect*>* node = apActiveEffectList; node && (!node->IsEmpty()); node = node->m_pkNext)
    {
        ActiveEffect* peffect = node->m_item;
        peffect->FinishInitLoadGame(apActor);
    }
    if (apActor)
    {
        if (apActor->GetCurrentAIProcess())
            apActor->GetCurrentAIProcess()->RefreshMagicShaderEffects(apActor, 1, 1, 1);
    }
}

// Defined in TESShared/Magic/MagicFormulas.cpp.

// Defined in Oblivion/Interface/Interface.cpp.
extern SettingT<GameSettingCollection> sNo;
extern SettingT<GameSettingCollection> sFirstPersonSkeleton;
extern SettingT<GameSettingCollection> iPlayerCustomClass;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0068E0B0 XB1.2.1 0x82447280 PC1.2 0x0068DAA0 PC1.1 0x006779C0 PC1.0 0x00677C50 XB1.0 ?.
void ActiveEffect::RevertActiveEffectList(BSSimpleList<ActiveEffect*>* apActiveEffectList, Actor* apActor)
{
    for (BSSimpleList<ActiveEffect*>* node = (BSSimpleList<ActiveEffect*>*)apActiveEffectList; node && (!node->IsEmpty()); node = node->m_pkNext)
    {
        ActiveEffect* peffect = node->m_item;
        peffect->Revert(apActor);
    }
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void ActiveEffect::Revert(Actor* apActor)
{
}
