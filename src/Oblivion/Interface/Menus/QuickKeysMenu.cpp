// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/QuickKeysMenu.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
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
#include "TESShared/MenuGameSettings.h"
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
#include "Oblivion/Interface/MenuManager.h"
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
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/SunDamageEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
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
#include "TESShared/InventoryChanges.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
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
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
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
#include "TESShared/TESSkill.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTexture.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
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

template <>
TESForm* NiTPointerListBase<NiTPointerAllocator<UInt32>, TESForm*>::Remove(TESForm* const& element);
extern SettingT<GameSettingCollection> sAnimationCanNotEquipArmor;

// FUNCTION PC1.2.1 0x005C0CF0 XB1.2.1 0x8233A918 PC1.2 0x005C0B70 PC1.1 0x005B2000 PC1.0 0x005B2390 XB1.0 ?.
// Hotkey state.
// GLOBAL PC1.2.1 0x00B3B418 XB1.2.1 ? PC1.2 0x00B3B418 PC1.1 0x00AFC890 PC1.0 0x00AE3290 XB1.0 ?. Name src: OR PDB
UInt8 bPlayed[8];

// FUNCTION PC1.2.1 0x005C0B50 XB1.2.1 ? PC1.2 0x005C09D0 PC1.1 0x005B1C80 PC1.0 0x005B1FA0 XB1.0 ?.
QuickKeysMenu::QuickKeysMenu()
{
    pText = 0;
    pSelectorBackground = 0;
    for (SInt32 i = 0; i < 8; i++)
    {
        pQuickKey[i] = 0;
        bPlayed[i] = 0;
    }
    for (SInt32 i = 0; i < 3; i++)
    {
        QuickKeysMenu::iKey[i] = -1;
        QuickKeysMenu::uiTime[i] = -1;
    }
    QuickKeysMenu::bApplied = false;
}

// GLOBAL PC1.2.1 0x00B3B420 XB1.2.1 ? PC1.2 0x00B3B420 PC1.1 0x00AFC88C PC1.0 0x00AE328C XB1.0 ?. Name src: OR PDB
bool QuickKeysMenu::bApplied;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C0BB0 XB1.2.1 0x8233AC80 PC1.2 0x005C0A30 PC1.1 0x005B1D40 PC1.0 0x005B20B0 XB1.0 ?.
void QuickKeysMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 0x6:
        pText = apTile;
        break;
    case 0x7:
        pSelectorBackground = apTile;
        break;
    case 0x8:
        pQuickKey[0] = apTile;
        break;
    case 0x9:
        this->pQuickKey[1] = apTile;
        break;
    case 0xA:
        pQuickKey[2] = apTile;
        break;
    case 0xB:
        pQuickKey[3] = apTile;
        break;
    case 0xC:
        pQuickKey[4] = apTile;
        break;
    case 0xD:
        pQuickKey[5] = apTile;
        break;
    case 0xE:
        pQuickKey[6] = apTile;
        break;
    case 0xF:
        pQuickKey[7] = apTile;
        break;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005C19C0 XB1.2.1 0x8233AEC0 PC1.2 0x005C1840 PC1.1 0x005B2A00 PC1.0 0x005B2DC0 XB1.0 ?.
void QuickKeysMenu::DoDownClick(SInt32 aiID, Tile* apTarget)
{
    if ((SInt32)aiID >= 0x33)
    {
        float floWord = apTarget->GetFloat(Tile::eUser10);
        float fhiWord = apTarget->GetFloat(Tile::eUser11);
        TESForm* pitem = (TESForm*)(uintptr_t)(((UInt16)fhiWord << 16) | (UInt16)floWord);
        if (pitem)
        {
            QuickKeyList[QuickKeysMenu::GetCurrentKey()].Remove(pitem);
            bListNeedsUpdating = 1;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C1DD0 XB1.2.1 0x8233B118 PC1.2 0x005C1C50 PC1.1 0x005B2E90 PC1.0 0x005B3250 XB1.0 ?.
void QuickKeysMenu::RemoveConflicts(TESForm* apForm)
{
    switch (apForm->GetFormType())
    {
    case BOOK_ID:
    {
        TESObjectBOOK* pbook = dynamic_cast<TESObjectBOOK*>(apForm);
        if (!pbook)
            return;
        if (pbook->GetScroll() && pbook->GetFormEnchanting())
        {
            RemoveFormType(BOOK_ID, true);
            RemoveFormType(SPEL_ID, false);
        }
        else
        {
            RemoveFormType(APPA_ID, false);
            RemoveFormType(SLGM_ID, false);
            RemoveFormType(BOOK_ID, false);
        }
        return;
    }
    case APPA_ID:
    case SLGM_ID:
        RemoveFormType(APPA_ID, false);
        RemoveFormType(SLGM_ID, false);
        RemoveFormType(BOOK_ID, false);
        return;
    case SPEL_ID:
        RemoveFormType(BOOK_ID, true);
        RemoveFormType(SPEL_ID, false);
        return;
    case ARMO_ID:
    case CLOT_ID:
    {
        TESBipedModelForm* pbiped = dynamic_cast<TESBipedModelForm*>(apForm);
        if (!pbiped)
            return;
        UInt32 icount = QuickKeyList[QuickKeysMenu::GetCurrentKey()].GetSize();
        const NiTPointerList<TESForm*>& rList = QuickKeyList[QuickKeysMenu::GetCurrentKey()];
        NiTListIterator pPos = rList.GetHeadPos();
        for (UInt32 j = 0; j < icount; j++)
        {
            TESForm* pitem = rList.GetNext(pPos);
            TESBipedModelForm* pquickBiped = dynamic_cast<TESBipedModelForm*>(pitem);
            if (!pquickBiped)
                continue;
            for (SInt32 n = 0; n < 0x10; n++)
            {
                if (pbiped->FillsBipedSlot((BIPED_OBJECT)n, false) && pquickBiped->FillsBipedSlot((BIPED_OBJECT)n, false))
                    QuickKeyList[QuickKeysMenu::GetCurrentKey()].Remove(pitem);
            }
        }
        return;
    }
    default:
        RemoveFormType((ENUM_FORM_ID)apForm->GetFormType(), false);
        return;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C1A70 XB1.2.1 0x8233B348 PC1.2 0x005C18F0 PC1.1 0x005B2A70 PC1.0 0x005B2E30 XB1.0 ?.
void QuickKeysMenu::RemoveFormType(ENUM_FORM_ID aeFormType, bool abScroll)
{
    if (!aeFormType || QuickKeyList[QuickKeysMenu::GetCurrentKey()].IsEmpty())
        return;
    UInt32 icount = QuickKeyList[QuickKeysMenu::GetCurrentKey()].m_uiCount;
    NiTListItem<TESForm*>* QuickKeyListIter = QuickKeyList[QuickKeysMenu::GetCurrentKey()].m_pkHead;
    TESContainer* pCont = pPlayer->HasContainer();
    InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(pPlayer, pCont);
    for (UInt32 i = 0; i < icount; i++)
    {
        TESForm* pForm = QuickKeyList[QuickKeysMenu::GetCurrentKey()].GetNext(QuickKeyListIter);
        TESForm* pitem = pForm;
        if (pForm->GetFormType() != SPEL_ID && pinventory)
            pinventory->RemoveQuickKeyItem((TESBoundObject*)pForm, QuickKeysMenu::GetCurrentKey());
        if (pForm->GetFormType() != aeFormType)
            continue;
        TESObjectBOOK* pbook = dynamic_cast<TESObjectBOOK*>(pForm);
        if (pbook)
        {
            if (pbook->GetScroll() && pbook->GetFormEnchanting())
            {
                if (abScroll)
                    QuickKeyList[QuickKeysMenu::GetCurrentKey()].Remove(pitem);
            }
            else if (!abScroll)
                QuickKeyList[QuickKeysMenu::GetCurrentKey()].Remove(pitem);
        }
        else
            QuickKeyList[QuickKeysMenu::GetCurrentKey()].Remove(pitem);
    }
}

// FUNCTION PC1.2.1 0x005C0CB0 XB1.2.1 ? PC1.2 0x005C0B30 PC1.1 0x005B1F80 PC1.0 0x005B22F0 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int>,TESForm *>;

// FUNCTION PC1.2.1 0x005C0CC0 XB1.2.1 0x8233D378 PC1.2 0x005C0B40 PC1.1 0x005B1FE0 PC1.0 0x005B2350 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, TESForm * >;

// FUNCTION PC1.2.1 0x005C11E0 XB1.2.1 ? PC1.2 0x005C1060 PC1.1 0x005B1F90 PC1.0 0x005B2300 XB1.0 ?.
template class NiTPointerListBase<NiTPointerAllocator<unsigned int>,TESForm *>;

// FUNCTION PC1.2.1 0x005C1260 XB1.2.1 ? PC1.2 0x005C10E0 PC1.1 F0x005B1F90 PC1.0 F0x005B2300 XB1.0 ?.
template class NiTPointerList<TESForm *>;

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x005C1240 XB1.2.1 ? PC1.2 0x005C10C0 PC1.1 0x005B2640 PC1.0 0x005A4420 XB1.0 ?.
// FUNCTION PC1.2.1 0x005C1260 XB1.2.1 ? PC1.2 0x005C10E0 PC1.1 F0x005B1F90 PC1.0 F0x005B2300 XB1.0 ?.
template class NiTPointerList<TESForm *>;

// FUNCTION PC1.2.1 0x005C1270 XB1.2.1 0x8233A8A8 PC1.2 0x005C10F0 PC1.1 0x005B2660 PC1.0 0x005B2370 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C0FC0 XB1.2.1 ? PC1.2 0x005C0E40 PC1.1 0x005B2400 PC1.0 0x005B2790 XB1.0 ?.
void QuickKeysMenu::FreeQuickKeys()
{
    for (UInt32 i = 0; i < 8; i++)
        QuickKeyList[i].RemoveAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C1290 XB1.2.1 0x8233A980 PC1.2 0x005C1110 PC1.1 0x005B2020 PC1.0 0x005B23B0 XB1.0 ?.
bool QuickKeysMenu::Create()
{
    if (Tile::GetMenuByClass(Interface::eQuickKeysMenu))
        return true;
    InterfaceManager* mgr = InterfaceManager::Instance(false, true);
    float depth = Tile::GetMaximumDepth();
    Tile* tile = mgr->GetMenusRoot()->ReadFile("Data\\Menus\\Main\\quickkeys_menu.xml");
    Menu* base = tile->GetMenu();
    if (!base)
        return false;
    if (base->GetClass() == 0x416)
    {
        base->SetMenuTile(dynamic_cast<TileMenu*>(tile));
        QuickKeysMenu* menu = dynamic_cast<QuickKeysMenu*>(base);
        if (!menu->IsWellFormedMenu())
        {
            Warning("Quick Keys Menu Creation Failed... Are your menu and art resources up to date?");
            delete base;
            return false;
        }
        if (tile->GetFloat(Tile::eStackingType) == 6006.0f || tile->GetFloat(Tile::eStackingType) == 102.0f)
            tile->Set(Tile::eDepth, depth);
        tile->Set(Tile::eUser0, (float)(mgr->IsInMenuMode()));
        menu->pSelectorBackground->Set(Tile::eUser1, 0.0f);
        menu->pSelectorBackground->Set(Tile::eVisible, 1.0f);
        QuickKeysMenu::HideSelectionMenu();
        base->PrepForVisibility(0);
        return true;
    }
    if (base->GetMenuTile())
        delete base;
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005C0C50 XB1.2.1 0x8233AE30 PC1.2 0x005C0AD0 PC1.1 0x005B1DE0 PC1.0 0x005B2150 XB1.0 ?.
const char* QuickKeysMenu::GetIconOne(TESForm* apForm)
{
    TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(apForm);
    const char* piconFilename;
    if (!pbipedModel || !(piconFilename = pbipedModel->GetIcon(pPlayer->GetSex())) || !*piconFilename)
        piconFilename = TESTexture::GetTextureName(apForm, pPlayer);
    if (!piconFilename || !*piconFilename)
        return 0;
    return piconFilename;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C0E30 XB1.2.1 0x8233C3A8 PC1.2 0x005C0CB0 PC1.1 0x005B2270 PC1.0 0x005B2600 XB1.0 ?.
void QuickKeysMenu::SaveGame()
{
    SAVE_BLOCK_BEGIN_LOG();
    for (UInt32 iblockHeader = 0; iblockHeader < 8; iblockHeader++)
    {
        UInt8 ccount = 0;
        UInt8* pcount = (UInt8*)pSaveLoadGame->GetBufferPointer();
        pSaveLoadGame->SaveGameData(&ccount, 1);
        NiTListItem<TESForm*>* iter = QuickKeyList[iblockHeader].m_pkHead;
        while (iter)
        {
            NiTListItem<TESForm*>* item = iter;
            TESForm** pform = &item->m_element;
            iter = iter->m_pkNext;
            if (*pform)
            {
                UInt32 iformID = (*pform)->GetFormID();
                pSaveLoadGame->SaveNumericID(&iformID, 4);
                ++ccount;
            }
        }
        *pcount = ccount;
    }
    SAVE_BLOCK_END(0x389, ".\\Interface\\Menus\\QuickKeysMenu.cpp");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x005A46B0 XB1.2.1 ? PC1.2 F0x005B3B40 PC1.1 F0x00596D60 PC1.0 0x005B2060 XB1.0 ?.
bool QuickKeysMenu::IsWellFormedMenu()
{
    if (!pText || !pSelectorBackground || !pQuickKey[0] || !pQuickKey[1] || !pQuickKey[2] || !pQuickKey[3] || !pQuickKey[4] || !pQuickKey[5]
        || !this->pQuickKey[6] || !this->pQuickKey[7])
        return false;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005C1420 XB1.2.1 0x8233C540 PC1.2 0x005C12A0 PC1.1 0x005B2680 PC1.0 0x005B29F0 XB1.0 ?.
void QuickKeysMenu::LoadGame()
{
    LOAD_BLOCK_BEGIN_OUTER(0x38F, ".\\Interface\\Menus\\QuickKeysMenu.cpp");
    for (UInt32 iblockHeader = 0; iblockHeader < 8; iblockHeader++)
    {
        QuickKeyList[iblockHeader].RemoveAll();
        UInt8 j;
        UInt8 ccount;
        pSaveLoadGame->LoadGameData(&ccount, 1);
        for (j = 0; j < ccount; j++)
        {
            UInt32 iformID;
            pSaveLoadGame->LoadNumericID(&iformID, 4);
            TESForm* pform = TESForm::GetFormByNumericID(iformID);
            if (pform)
                QuickKeyList[iblockHeader].AddHead(pform);
        }
    }
    LOAD_BLOCK_END(0x3A3, ".\\Interface\\Menus\\QuickKeysMenu.cpp");
}

#include "TESShared/BSTimer.h"

// GLOBAL PC1.2.1 0x00B38BB0 XB1.2.1 ? PC1.2 0x00B38BB0 PC1.1 0x00AF872C PC1.0 0x00ADEE60 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fQuickKeyDownTimer;

// Whether the last quick key presses span at least fQuickKeyDownTimer.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C1160 XB1.2.1 0x8233D230 PC1.2 0x005C0FE0 PC1.1 0x005B1F00 PC1.0 0x005B2270 XB1.0 ?.
bool QuickKeysMenu::HeldLongEnough()
{
    if (QuickKeysMenu::iKey[0] >= 0)
    {
        if (QuickKeysMenu::iKey[1] >= 0 && QuickKeysMenu::iKey[2] >= 0)
            return true;
        SInt32 iTotal = 0;
        for (SInt32 i = 0; 3 > i; i++)
        {
            if (QuickKeysMenu::iKey[i] >= 0)
            {
                if (i == 0)
                    iTotal += appTimer.GetTime() - QuickKeysMenu::uiTime[0];
                else
                    iTotal += QuickKeysMenu::uiTime[i];
            }
        }
        return iTotal >= (SInt32)(fQuickKeyDownTimer.uValue.f * 1000.0f);
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C16D0 XB1.2.1 ? PC1.2 0x005C1550 PC1.1 0x005B2930 PC1.0 0x005B2CA0 XB1.0 ?.
void QuickKeysMenu::Revert()
{
    FreeQuickKeys();
}

// Remembers the selected key and the two before it, with the times between.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C1060 XB1.2.1 ? PC1.2 0x005C0EE0 PC1.1 - PC1.0 - XB1.0 ?.
void QuickKeysMenu::SetQuickKey(SInt32 aiKey)
{
    if ((UInt32)(aiKey + 1) > 8)
        return;
    SInt32 iCurrent = QuickKeysMenu::iKey[0];
    if (aiKey == iCurrent)
        return;
    QuickKeysMenu::bApplied = false;
    if (aiKey >= 0 && iCurrent < 0)
    {
        for (SInt32 i = 0; i < 3; i++)
        {
            QuickKeysMenu::iKey[i] = -1;
            QuickKeysMenu::uiTime[i] = 0;
        }
        QuickKeysMenu::iKey[0] = aiKey;
        QuickKeysMenu::uiTime[0] = appTimer.GetTime();
    }
    else
    {
        QuickKeysMenu::iKey[2] = QuickKeysMenu::iKey[1];
        SInt32 iPrevTime = QuickKeysMenu::uiTime[1];
        QuickKeysMenu::iKey[1] = iCurrent;
        UInt32 uiTime = appTimer.GetTime();
        QuickKeysMenu::uiTime[2] = iPrevTime;
        QuickKeysMenu::uiTime[1] = uiTime - QuickKeysMenu::uiTime[0];
        QuickKeysMenu::uiTime[0] = uiTime;
        QuickKeysMenu::iKey[0] = aiKey;
    }
}

// GLOBAL PC1.2.1 0x00B38B88 XB1.2.1 ? PC1.2 0x00B38B88 PC1.1 0x00AF7A00 PC1.0 0x00ADE870 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sQuickKeyString;
// GLOBAL PC1.2.1 0x00B38B90 XB1.2.1 ? PC1.2 0x00B38B90 PC1.1 0x00AF8904 PC1.0 0x00ADF448 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sQuickKeySelectedString;
// GLOBAL PC1.2.1 0x00B38B98 XB1.2.1 ? PC1.2 0x00B38B98 PC1.1 0x00AF7C68 PC1.0 0x00ADECE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sQuickKeyUnSelectedString;
// GLOBAL PC1.2.1 0x00B38BA0 XB1.2.1 ? PC1.2 0x00B38BA0 PC1.1 0x00AF7FC0 PC1.0 0x00ADF068 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sQuickKeyConsumed;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C16E0 XB1.2.1 0x8233CB78 PC1.2 0x005C1560 PC1.1 0x005B2440 PC1.0 0x005B27D0 XB1.0 ?.
void QuickKeysMenu::UpdateQuickKeyText(TESForm* apitem, bool abNotice, bool abEquip)
{
    char message[260] = "";
    if (abNotice && apitem)
    {
        switch (apitem->GetFormType())
        {
        case BOOK_ID:
        case MISC_ID:
        case SLGM_ID:
        case KEYM_ID:
        case SGST_ID:
            break;
        case INGR_ID:
            sprintf(message, "%s %s", TESFullName::GetFullName(apitem), sQuickKeyConsumed.uValue.str);
            break;
        case ALCH_ID:
            if (!((AlchemyItem*)apitem)->CanBePoison())
                sprintf(message, "%s %s", TESFullName::GetFullName(apitem), sQuickKeyConsumed.uValue.str);
            break;
        case WEAP_ID:
            if (pPlayer->GetHorse() && pPlayer->GetSitSleepState())
                break;
        default:
            {
                const char* pSuffix = sQuickKeySelectedString.uValue.str;
                if (abEquip != 1)
                    pSuffix = sQuickKeyUnSelectedString.uValue.str;
                TESFullName* pName = dynamic_cast<TESFullName*>(apitem);
                sprintf(message, "%s %s", pName ? pName->GetFullName() : "", pSuffix);
            }
            break;
        }
        if (strlen(message))
            Interface::ShowNotify(message, 2.0f, 0, 0);
    }
    else
    {
        Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eQuickKeysMenu);
        if (!ptile)
            return;
        QuickKeysMenu* pme = (QuickKeysMenu*)ptile->GetMenu();
        if (!pme)
            return;
        if (apitem)
            sprintf(message, "%s", TESFullName::GetFullName(apitem));
        else
            sprintf(message, "%s %d", sQuickKeyString.uValue.str, GetCurrentKey() + 1);
        pme->pText->Set(Tile::eString, message);
    }
}

// GLOBAL PC1.2.1 0x00B394C8 XB1.2.1 ? PC1.2 0x00B394C8 PC1.1 0x00AF8854 PC1.0 0x00ADF8C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iQuickKeyIgnoreMillis;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C0D60 XB1.2.1 0x8233C2B0 PC1.2 0x005C0BE0 PC1.1 0x005B21A0 PC1.0 0x005B2530 XB1.0 ?.
UInt16 QuickKeysMenu::GetSaveSize()
{
    UInt16 usSize = 0;
    if (pSaveLoadGame->UseSaveGameBlocks())
        usSize = 6;
    for (UInt32 i = 0; i < 8; i++)
    {
        usSize++;
        NiTListItem<TESForm*>* pos = QuickKeyList[i].m_pkHead;
        while (pos)
        {
            TESForm*& rElement = pos->m_element;
            pos = pos->m_pkNext;
            if (rElement)
                usSize += 4;
        }
    }
    LOG_SAVE_SIZE(usSize, 0x368, ".\\Interface\\Menus\\QuickKeysMenu.cpp")
    return usSize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005C1B80 XB1.2.1 0x8233C738 PC1.2 0x005C1A00 PC1.1 0x005B2B80 PC1.0 0x005B2F40 XB1.0 ?.
void QuickKeysMenu::DisplaySelectionMenu(SInt32 iQuickKey)
{
    char picon[260];
    CheckForItemsGone();
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eQuickKeysMenu);
    if (!ptile)
    {
        Create();
        ptile = (Tile*)Tile::GetMenuByClass(Interface::eQuickKeysMenu);
        if (!ptile)
            return;
    }
    QuickKeysMenu* pme = (QuickKeysMenu*)ptile->GetMenu();
    if (pme && pme->xFadeState == Menu::FADING_OUT || pme->xFadeState == Menu::FADE_HIDDEN)
        pme->StartFadeIn();
    QuickKeysMenu::bMenuVisible = true;
    pme->pText->Set(Tile::eAlpha, 255.0f);
    if (iQuickKey >= 0)
        pme->pSelectorBackground->Set(Tile::eUser0, (float)(iQuickKey + 1));
    pme->pSelectorBackground->Set(Tile::eVisible, 2.0f);
    pme->pSelectorBackground->Set(Tile::eUser2, 1.0f);
    pme->pSelectorBackground->Set(Tile::eUser3, 2.0f);
    pme->pSelectorBackground->UpdateChildren(0);
    for (SInt32 i = 0; i < 8; i++)
    {
        if (QuickKeyList[i].m_uiCount)
        {
            TESForm* pitem = (QuickKeyList[i].m_pkHead)->m_element;
            SpellItem* pspell = dynamic_cast<SpellItem*>(pitem);
            if (pspell)
                sprintf(picon, "%s\\%s\\%s", "Menus", "Icons", pspell->GetCostliestEffect((MagicSystem::Range)3, false)->GetEffectSetting()->GetTextureName());
            else
                sprintf(picon, "%s\\%s\\%s", "Menus", "Icons", GetIconOne(pitem));
            pme->pQuickKey[i]->Set(Tile::eFilename, picon);
            if (i == iQuickKey)
                UpdateQuickKeyText(pitem, false, 1);
            pme->pQuickKey[i]->Set(Tile::eAlpha, 255.0f);
            pme->pQuickKey[i]->Set(Tile::eVisible, 2.0f);
        }
        else
        {
            pme->pQuickKey[i]->Set(Tile::eAlpha, 0.0f);
            pme->pQuickKey[i]->Set(Tile::eVisible, 1.0f);
            if (i == GetCurrentKey())
                UpdateQuickKeyText(0, false, 1);
        }
    }
}

// Closes the quick keys menu. Declared on StatsMenu.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C1000 XB1.2.1 0x8233CA60 PC1.2 0x005C0E80 PC1.1 0x005B1E40 PC1.0 0x005B21B0 XB1.0 ?.
void QuickKeysMenu::HideSelectionMenu()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eQuickKeysMenu);
    if (pTile)
    {
        QuickKeysMenu* pMenu = (QuickKeysMenu*)pTile->GetMenu();
        if (pMenu && pMenu->xFadeState != Menu::FADING_OUT)
        {
            pMenu->pSelectorBackground->Set(Tile::eVisible, 1.0f);
            pMenu->pText->Set(Tile::eAlpha, 0.0f);
            QuickKeysMenu::bMenuVisible = false;
            QuickKeysMenu::Close();
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C1100 XB1.2.1 0x8233D1B0 PC1.2 0x005C0F80 PC1.1 0x005B1EA0 PC1.0 0x005B2210 XB1.0 ?.
SInt32 QuickKeysMenu::GetCurrentKey()
{
    if (QuickKeysMenu::iKey[0] != -1)
        return QuickKeysMenu::iKey[0];
    if (QuickKeysMenu::iKey[1] >= 0 && (SInt32)QuickKeysMenu::uiTime[1] > iQuickKeyIgnoreMillis.Int())
        return QuickKeysMenu::iKey[1];
    if (QuickKeysMenu::iKey[2] >= 0 && (SInt32)QuickKeysMenu::uiTime[2] > iQuickKeyIgnoreMillis.Int())
        return QuickKeysMenu::iKey[2];
    if (QuickKeysMenu::iKey[1] >= 0)
    {
        if (QuickKeysMenu::iKey[2] >= 0 && QuickKeysMenu::uiTime[2] > QuickKeysMenu::uiTime[1])
            return QuickKeysMenu::iKey[2];
        return QuickKeysMenu::iKey[1];
    }
    return -1;
}

#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "TESShared/BipedAnim.h"

// GLOBAL PC1.2.1 0x00B3B424 XB1.2.1 ? PC1.2 0x00B3B424 PC1.1 0x00AFC898 PC1.0 0x00AE3298 XB1.0 ?. Name src: OR PDB
UInt32 QuickKeysMenu::uiTime[3];

// GLOBAL PC1.2.1 0x00B3B43D XB1.2.1 0x82AF15A9 PC1.2 0x00B3B43D PC1.1 0x00AFC8A5 PC1.0 0x00AE32A5 XB1.0 ?. Name src: OR PDB
bool QuickKeysMenu::bMenuVisible;

// GLOBAL PC1.2.1 0x00B3B43C XB1.2.1 ? PC1.2 0x00B3B43C PC1.1 0x00AFC8A4 PC1.0 0x00AE32A4 XB1.0 ?. Name src: OR PDB
bool bListNeedsUpdating;

// GLOBAL PC1.2.1 0x00B3B430 XB1.2.1 ? PC1.2 0x00B3B430 PC1.1 0x00AFC880 PC1.0 0x00AE3280 XB1.0 ?. Name src: OR PDB
SInt32 QuickKeysMenu::iKey[3];

extern SettingT<GameSettingCollection> sAnimationCanNotEquipWeapon;

// GLOBAL PC1.2.1 0x00B3B4C0 XB1.2.1 ? PC1.2 0x00B3B4C0 PC1.1 0x00AFC980 PC1.0 0x00AE3380 XB1.0 ?. Name src: OR PDB
bool QuickKeysMenu::bIsEquippingItem;

#if defined(XENON) || defined(VIBLIVION_SDL)
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8233B4A0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void QuickKeysMenu::CheckDPad()
{
    Controls* pcontrols = appMain->GetControls();
    bool bMenuMode = Interface::GetMenuMode();
    bool bInventoryVisible = Interface::IsMenuIDVisible(Interface::eInventoryMenu, 0);
    bool bMagicVisible = Interface::IsMenuIDVisible(Interface::eMagicMenu, 0);
    SInt32 iDown = pcontrols->CheckMenuButton(Interface::eButtonDPadDown);
    SInt32 iUp = pcontrols->CheckMenuButton(Interface::eButtonDPadUp);
    SInt32 iLeft = pcontrols->CheckMenuButton(Interface::eButtonDPadLeft);
    SInt32 iRight = pcontrols->CheckMenuButton(Interface::eButtonDPadRight);
    // inside the inventory or magic menu the d-pad only picks a key while Y is held
    if (bMenuMode && (pcontrols->CheckMenuButton(Interface::eButtonY) != Interface::eButtonStillDownEvent || (!bInventoryVisible && !bMagicVisible)))
        return;
    if (iUp == Interface::eButtonStillDownEvent)
    {
        if (iLeft == Interface::eButtonStillDownEvent)
            QuickKeysMenu::SetQuickKey(7);
        else if (iRight == Interface::eButtonStillDownEvent)
            QuickKeysMenu::SetQuickKey(1);
        else
            QuickKeysMenu::SetQuickKey(0);
    }
    else if (iRight == Interface::eButtonStillDownEvent)
    {
        if (iDown == Interface::eButtonStillDownEvent)
            QuickKeysMenu::SetQuickKey(3);
        else
            QuickKeysMenu::SetQuickKey(2);
    }
    else if (iDown == Interface::eButtonStillDownEvent)
    {
        if (iLeft == Interface::eButtonStillDownEvent)
            QuickKeysMenu::SetQuickKey(5);
        else
            QuickKeysMenu::SetQuickKey(4);
    }
    else if (iLeft == Interface::eButtonStillDownEvent)
        QuickKeysMenu::SetQuickKey(6);
    else
        QuickKeysMenu::SetQuickKey(-1);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8233CDC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool QuickKeysMenu::DoGamepad(Interface::enumGamepadButtons aeButton, float afValue)
{
    Controls* pcontrols = appMain->GetControls();
    SInt32 iStickX;
    SInt32 iStickY;
    pcontrols->GetStickAxes(1, &iStickX, &iStickY);
    SInt32 iY = pcontrols->CheckMenuButton(Interface::eButtonY);
    SInt32 iUp = pcontrols->CheckMenuButton(Interface::eButtonDPadUp);
    SInt32 iDown = pcontrols->CheckMenuButton(Interface::eButtonDPadDown);
    SInt32 iLeft = pcontrols->CheckMenuButton(Interface::eButtonDPadLeft);
    SInt32 iRight = pcontrols->CheckMenuButton(Interface::eButtonDPadRight);
    bool bInventory = Interface::IsTopMenuID(Interface::eInventoryMenu);
    bool bMagic = Interface::IsTopMenuID(Interface::eMagicMenu);
    // with Y not idle, a d-pad direction was just released and none is down or held
    if ((bInventory || bMagic) && iY != Interface::eButtonIdleEvent
        && (iUp == Interface::eButtonUpEvent || iDown == Interface::eButtonUpEvent || iLeft == Interface::eButtonUpEvent || iRight == Interface::eButtonUpEvent)
        && iUp != Interface::eButtonDownEvent && iDown != Interface::eButtonDownEvent && iLeft != Interface::eButtonDownEvent && iRight != Interface::eButtonDownEvent
        && iUp != Interface::eButtonStillDownEvent && iDown != Interface::eButtonStillDownEvent && iLeft != Interface::eButtonStillDownEvent && iRight != Interface::eButtonStillDownEvent)
    {
        QuickKeysMenu::CheckDPad();
        MagicItemForm* pSpell = dynamic_cast<MagicItemForm*>(pPlayer->GetSelectedSpell());
        Menu* pFront = MenuManager::Instance(false)->GetFrontmostMenu();
        Tile* pTile = Tile::GetMenuByClass(Interface::eQuickKeysMenu);
        if (!pTile)
            return true;
        QuickKeysMenu* pQuickKeys = (QuickKeysMenu*)pTile->GetMenu();
        if (!pQuickKeys)
            return true;
        if (Interface::IsMenuIDVisible(Interface::eQuickKeysMenu, 0))
        {
            if (bInventory)
            {
                if (InterfaceManager::Instance(false, true)->pMouseOverTarget)
                {
                    Tile* pItemTile = InterfaceManager::Instance(false, true)->pMouseOverTarget;
                    if (pItemTile)
                    {
                        ItemChange* pItem = pPlayer->GetInventoryItem((SInt32)pItemTile->GetFloat(Tile::eUser11), false);
                        if (pItem)
                        {
                            pQuickKeys->AddItemToList(pItem->pContainerObj);
                            if (pItem->GetQuickKey() != -1)
                            {
                                pItem->SetQuickKey(QuickKeysMenu::GetCurrentKey());
                                QuickKeysMenu::CheckForItemsGone();
                                QuickKeysMenu::CheckQuickKeys();
                                return true;
                            }
                            InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(pPlayer, pPlayer->HasContainer());
                            if (pinventory)
                            {
                                ExtraDataList* pextra = 0;
                                if (pItem->pExtraObjectList)
                                    pextra = pItem->pExtraObjectList->m_item;
                                pinventory->SetQuickKeyItem(pItem->pContainerObj, pextra, QuickKeysMenu::GetCurrentKey());
                                QuickKeysMenu::CheckQuickKeys();
                                return true;
                            }
                        }
                    }
                }
            }
            else if (bMagic)
            {
                Tile* pMagicTile = Tile::GetMenuByClass(Interface::eMagicMenu);
                if (!pMagicTile)
                    return true;
                MagicMenu* pMagicMenu = dynamic_cast<MagicMenu*>(pMagicTile->GetMenu());
                Tile* pItemTile = 0;
                if (InterfaceManager::Instance(false, true)->pMouseOverTarget)
                    pItemTile = InterfaceManager::Instance(false, true)->pMouseOverTarget;
                if (pMagicMenu && pItemTile)
                    pMagicMenu->AssignQuickKey(pItemTile);
            }
        }
        QuickKeysMenu::CheckQuickKeys();
        return true;
    }
    if (QuickKeysMenu::bMenuVisible && (iUp != Interface::eButtonIdleEvent || iDown != Interface::eButtonIdleEvent
        || iLeft != Interface::eButtonIdleEvent || iRight != Interface::eButtonIdleEvent))
        return true;
    return false;
}

#endif

// Handles the quick key controls: selects the pressed key, then equips, unequips or readies the forms on it, and
// refreshes the quick key display.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C1F70 XB1.2.1 0x8233BB80 PC1.2 0x005C1DF0 PC1.1 0x005B3030 PC1.0 0x005B33F0 XB1.0 ?.
#if defined(XENON) || defined(VIBLIVION_SDL)
#ifdef XENON
void QuickKeysMenu::CheckQuickKeys()
#else
void QuickKeysMenu::CheckPadQuickKeys()
#endif
{
    Controls* pcontrols = appMain->GetControls();
    bool bMenuMode = Interface::GetMenuMode();
    bool bInventoryVisible = Interface::IsMenuIDVisible(Interface::eInventoryMenu, 0);
    bool bMagicVisible = Interface::IsMenuIDVisible(Interface::eMagicMenu, 0);
    SInt32 iDown = pcontrols->CheckMenuButton(Interface::eButtonDPadDown);
    SInt32 iUp = pcontrols->CheckMenuButton(Interface::eButtonDPadUp);
    SInt32 iLeft = pcontrols->CheckMenuButton(Interface::eButtonDPadLeft);
    SInt32 iRight = pcontrols->CheckMenuButton(Interface::eButtonDPadRight);
    SInt32 iY = pcontrols->CheckMenuButton(Interface::eButtonY);
    QuickKeysMenu::CheckDPad();
    if ((SInt32)QuickKeysMenu::GetCurrentKey() >= 0 && QuickKeysMenu::QuickKeyReleased() && !QuickKeysMenu::bApplied && !bMenuMode)
    {
        QuickKeysMenu::bApplied = true;
        QuickKeysMenu::CheckForItemsGone();
        if (!QuickKeyList[QuickKeysMenu::GetCurrentKey()].IsEmpty())
        {
            UInt32 iquickCount = QuickKeyList[QuickKeysMenu::GetCurrentKey()].m_uiCount;
            NiTListIterator pPos = QuickKeyList[QuickKeysMenu::GetCurrentKey()].m_pkHead;
            for (UInt32 i = 0; i < iquickCount; i++)
            {
                TESForm* pquickItem = QuickKeyList[QuickKeysMenu::GetCurrentKey()].GetNext(pPos);
                UInt32 uiType = pquickItem->GetFormType();
                if (uiType != SPEL_ID)
                {
                    bool bScroll = false;
                    if (uiType == BOOK_ID)
                    {
                        TESObjectBOOK* pbook = dynamic_cast<TESObjectBOOK*>(pquickItem);
                        if (pbook && pbook->GetScroll() && pbook->GetFormEnchanting())
                        {
                            pPlayer->SetSelectedScroll(pbook);
                            bScroll = true;
                        }
                    }
                    if (!bScroll)
                    {
                        InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(pPlayer, pPlayer->HasContainer());
                        if (pinventory)
                        {
                            ItemChange* pchange = pinventory->GetQuickKeyItem((TESBoundObject*)pquickItem, QuickKeysMenu::GetCurrentKey());
                            if (pchange)
                            {
                            if (pchange->GetWorn(false))
                            {
                                bool bUnequip = true;
                                if (pPlayer->GetCurrentAIProcess()->GetCurrentTorch(false)
                                    && pchange->pContainerObj == pPlayer->GetCurrentAIProcess()->GetCurrentTorch(false)->pContainerObj
                                    && !pPlayer->GetCurrentAIProcess()->GetCurrentTorch(false))
                                    bUnequip = false;
                                if ((!pPlayer->GetCurrentAIProcess()->GetCurrentShield(false)
                                        || pchange->GetItemChangeObject() != pPlayer->GetCurrentAIProcess()->GetCurrentShield(false)->GetItemChangeObject()
                                        || pPlayer->GetCurrentAIProcess()->GetCurrentShield(false))
                                    && bUnequip && pPlayer->GetAnimAction() == ANIM_ACTION_NONE)
                                {
                                    QuickKeysMenu::UpdateQuickKeyText(QuickKeyList[QuickKeysMenu::GetCurrentKey()].m_pkHead->m_element, true, 0);
                                    pPlayer->UnEquipObject(pchange->GetContainerObject(), pchange->GetCount(), pchange->pExtraObjectList->GetItem(), false, false, false);
                                    pPlayer->CheckShieldTorch(0, 0);
                                }
                            }
                            else if (pPlayer->GetAnimAction() != ANIM_ACTION_NONE && (pquickItem->GetFormType() == ARMO_ID || pquickItem->GetFormType() == WEAP_ID))
                            {
                                if (pquickItem->GetFormType() == ARMO_ID)
                                    Interface::ShowText(sAnimationCanNotEquipArmor.uValue.str, 0, 1, -1.0f);
                                else if (pquickItem->GetFormType() == WEAP_ID)
                                    Interface::ShowText(sAnimationCanNotEquipWeapon.uValue.str, 0, 1, -1.0f);
                            }
                            else
                            {
                                QuickKeysMenu::HideSelectionMenu();
                                QuickKeysMenu::bApplied = true;
                                QuickKeysMenu::UpdateQuickKeyText(QuickKeyList[QuickKeysMenu::GetCurrentKey()].m_pkHead->m_element, true, 1);
                                pPlayer->EquipObject(pchange->GetContainerObject(), pchange->GetCount(), pchange->pExtraObjectList->GetItem(), 1, false);
                                pPlayer->CheckShieldTorch(pchange->GetContainerObject(), 0);
                            }
                            delete pchange;
                            }
                        }
                    }
                }
                else
                {
                    if (pPlayer->GetSelectedScroll())
                        pPlayer->SetSelectedScroll(0);
                    pPlayer->SetSelectedSpell(dynamic_cast<SpellItem*>(pquickItem));
                }
                BaseProcess* pProcess = pPlayer->GetCurrentAIProcess();
                if (pProcess)
                    pProcess->RefreshMagicShaderEffects(pPlayer, true, true, false);
            }
        }
    }
    // in the inventory and magic menus Y holds the selection menu open
    else if (QuickKeysMenu::QuickKeyReleased())
    {
        if ((bInventoryVisible || bMagicVisible) && iY != Interface::eButtonIdleEvent && QuickKeysMenu::bIsEquippingItem)
            QuickKeysMenu::DisplaySelectionMenu(QuickKeysMenu::GetCurrentKey());
        else if (!QuickKeysMenu::bIsEquippingItem && (bInventoryVisible || bMagicVisible) && iY == Interface::eButtonIdleEvent)
            QuickKeysMenu::bIsEquippingItem = true;
        else
        {
            QuickKeysMenu::HideSelectionMenu();
            if (!bMenuMode)
                QuickKeysMenu::bIsEquippingItem = false;
            QuickKeysMenu::bApplied = true;
        }
    }
    else if ((SInt32)QuickKeysMenu::GetCurrentKey() >= 0)
    {
        if (bInventoryVisible || bMagicVisible)
        {
            if (iY == Interface::eButtonStillDownEvent || iY == Interface::eButtonDownEvent)
                QuickKeysMenu::DisplaySelectionMenu(QuickKeysMenu::GetCurrentKey());
            else
            {
                QuickKeysMenu::HideSelectionMenu();
                if (!QuickKeysMenu::bIsEquippingItem && iY == Interface::eButtonIdleEvent)
                    QuickKeysMenu::bIsEquippingItem = true;
            }
        }
        else if (!bMenuMode && QuickKeysMenu::HeldLongEnough())
            QuickKeysMenu::DisplaySelectionMenu(QuickKeysMenu::GetCurrentKey());
    }
    if ((iY == Interface::eButtonUpEvent && (bInventoryVisible || bMagicVisible))
        || (iUp == Interface::eButtonIdleEvent && iDown == Interface::eButtonIdleEvent && iLeft == Interface::eButtonIdleEvent && iRight == Interface::eButtonIdleEvent && !bInventoryVisible && !bMagicVisible))
    {
        if (Interface::IsMenuIDVisible(Interface::eQuickKeysMenu, 0))
            QuickKeysMenu::HideSelectionMenu();
    }
    if (bMenuMode)
    {
        if (!bInventoryVisible && !bMagicVisible)
            QuickKeysMenu::HideSelectionMenu();
        return;
    }
    if (QuickKeysMenu::bIsEquippingItem)
        QuickKeysMenu::bIsEquippingItem = 0;
}
#endif
#ifndef XENON
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C1F70 XB1.2.1 0x8233BB80 PC1.2 0x005C1DF0 PC1.1 0x005B3030 PC1.0 0x005B33F0 XB1.0 ?.
void QuickKeysMenu::CheckQuickKeys()
{
#ifdef VIBLIVION_SDL
    if (PAD_UI())
    {
        CheckPadQuickKeys();
        return;
    }
#endif
    Controls* pcontrols = appMain->GetControls();
    bool bMenuMode = Interface::GetMenuMode();
    bool bInventoryVisible = Interface::IsMenuIDVisible(Interface::eInventoryMenu, 0);
    bool bMagicVisible = Interface::IsMenuIDVisible(Interface::eMagicMenu, 0);
    if (pcontrols->GetUserAction(UACTN_QUICK1, TF_PRESSED) || pcontrols->GetUserAction(UACTN_QUICK1, TF_NORMAL))
        QuickKeysMenu::SetQuickKey(0);
    else if (pcontrols->GetUserAction(UACTN_QUICK2, TF_PRESSED) || pcontrols->GetUserAction(UACTN_QUICK2, TF_NORMAL))
        QuickKeysMenu::SetQuickKey(1);
    else if (pcontrols->GetUserAction(UACTN_QUICK3, TF_PRESSED) || pcontrols->GetUserAction(UACTN_QUICK3, TF_NORMAL))
        QuickKeysMenu::SetQuickKey(2);
    else if (pcontrols->GetUserAction(UACTN_QUICK4, TF_PRESSED) || pcontrols->GetUserAction(UACTN_QUICK4, TF_NORMAL))
        QuickKeysMenu::SetQuickKey(3);
    else if (pcontrols->GetUserAction(UACTN_QUICK5, TF_PRESSED) || pcontrols->GetUserAction(UACTN_QUICK5, TF_NORMAL))
        QuickKeysMenu::SetQuickKey(4);
    else if (pcontrols->GetUserAction(UACTN_QUICK6, TF_PRESSED) || pcontrols->GetUserAction(UACTN_QUICK6, TF_NORMAL))
        QuickKeysMenu::SetQuickKey(5);
    else if (pcontrols->GetUserAction(UACTN_QUICK7, TF_PRESSED) || pcontrols->GetUserAction(UACTN_QUICK7, TF_NORMAL))
        QuickKeysMenu::SetQuickKey(6);
    else if (pcontrols->GetUserAction(UACTN_QUICK8, TF_PRESSED) || pcontrols->GetUserAction(UACTN_QUICK8, TF_NORMAL))
        QuickKeysMenu::SetQuickKey(7);
    else if (!QuickKeysMenu::QuickKeyReleased())
        QuickKeysMenu::SetQuickKey(-1);

    enum { STEP_STATS, STEP_REFRESH, STEP_END };
    UInt32 eStep;
    if ((SInt32)QuickKeysMenu::GetCurrentKey() >= 0)
    {
        if (!QuickKeysMenu::QuickKeyReleased())
            eStep = STEP_REFRESH;
        else if (QuickKeysMenu::bApplied || bMenuMode)
            eStep = STEP_STATS;
        else
        {
            eStep = STEP_END;
            QuickKeysMenu::bApplied = true;
            QuickKeysMenu::CheckForItemsGone();
            if (!QuickKeyList[QuickKeysMenu::GetCurrentKey()].IsEmpty())
            {
                UInt32 iquickCount = QuickKeyList[QuickKeysMenu::GetCurrentKey()].m_uiCount;
                NiTListIterator pPos = QuickKeyList[QuickKeysMenu::GetCurrentKey()].m_pkHead;
                for (UInt32 i = 0; i < iquickCount; i++)
                {
                    TESForm* pquickItem = QuickKeyList[QuickKeysMenu::GetCurrentKey()].GetNext(pPos);
                    UInt32 uiType = pquickItem->GetFormType();
                    if (uiType != SPEL_ID)
                    {
                        bool bScroll = false;
                        if (uiType == BOOK_ID)
                        {
                            TESObjectBOOK* pbook = dynamic_cast<TESObjectBOOK*>(pquickItem);
                            if (pbook && pbook->GetScroll() && pbook->GetFormEnchanting())
                            {
                                pPlayer->SetSelectedScroll(pbook);
                                bScroll = true;
                            }
                        }
                        if (!bScroll)
                        {
                            InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(pPlayer, pPlayer->HasContainer());
                            if (pinventory)
                            {
                                ItemChange* pchange = pinventory->GetQuickKeyItem((TESBoundObject*)pquickItem, QuickKeysMenu::GetCurrentKey());
                                if (pchange)
                                {
                                if (pchange->GetWorn(false))
                                {
                                    bool bUnequip = true;
                                    if (pPlayer->GetCurrentAIProcess()->GetCurrentTorch(false)
                                        && pchange->pContainerObj == pPlayer->GetCurrentAIProcess()->GetCurrentTorch(false)->pContainerObj
                                        && !pPlayer->GetCurrentAIProcess()->GetCurrentTorch(false))
                                        bUnequip = false;
                                    if ((!pPlayer->GetCurrentAIProcess()->GetCurrentShield(false)
                                            || pchange->GetItemChangeObject() != pPlayer->GetCurrentAIProcess()->GetCurrentShield(false)->GetItemChangeObject()
                                            || pPlayer->GetCurrentAIProcess()->GetCurrentShield(false))
                                        && bUnequip && pPlayer->GetAnimAction() == ANIM_ACTION_NONE)
                                    {
                                        QuickKeysMenu::UpdateQuickKeyText(QuickKeyList[QuickKeysMenu::GetCurrentKey()].m_pkHead->m_element, true, 0);
                                        pPlayer->UnEquipObject(pchange->GetContainerObject(), pchange->GetCount(), pchange->pExtraObjectList->GetItem(), false, false, false);
                                        pPlayer->CheckShieldTorch(0, 0);
                                    }
                                }
                                else if (pPlayer->GetAnimAction() != ANIM_ACTION_NONE && (pquickItem->GetFormType() == ARMO_ID || pquickItem->GetFormType() == WEAP_ID))
                                {
                                    if (pquickItem->GetFormType() == ARMO_ID)
                                        Interface::ShowText(sAnimationCanNotEquipArmor.uValue.str, 0, 1, -1.0f);
                                    else if (pquickItem->GetFormType() == WEAP_ID)
                                        Interface::ShowText(sAnimationCanNotEquipWeapon.uValue.str, 0, 1, -1.0f);
                                }
                                else
                                {
                                    QuickKeysMenu::HideSelectionMenu();
                                    QuickKeysMenu::bApplied = true;
                                    QuickKeysMenu::UpdateQuickKeyText(QuickKeyList[QuickKeysMenu::GetCurrentKey()].m_pkHead->m_element, true, 1);
                                    pPlayer->EquipObject(pchange->GetContainerObject(), pchange->GetCount(), pchange->pExtraObjectList->GetItem(), 1, false);
                                    pPlayer->CheckShieldTorch(pchange->GetContainerObject(), 0);
                                }
                                delete pchange;
                                }
                            }
                        }
                    }
                    else
                    {
                        if (pPlayer->GetSelectedScroll())
                            pPlayer->SetSelectedScroll(0);
                        pPlayer->SetSelectedSpell(dynamic_cast<SpellItem*>(pquickItem));
                    }
                    BaseProcess* pProcess = pPlayer->GetCurrentAIProcess();
                    if (pProcess)
                        pProcess->RefreshMagicShaderEffects(pPlayer, true, true, false);
                }
            }
        }
    }
    else if (QuickKeysMenu::QuickKeyReleased())
        eStep = STEP_STATS;
    else
        eStep = STEP_REFRESH;
    if (eStep == STEP_STATS)
    {
        if (QuickKeysMenu::bMenuVisible)
            QuickKeysMenu::HideSelectionMenu();
        QuickKeysMenu::bApplied = true;
    }
    else if (eStep == STEP_REFRESH)
    {
        if ((SInt32)QuickKeysMenu::GetCurrentKey() >= 0 && ((QuickKeysMenu::HeldLongEnough() && !bMenuMode) || bInventoryVisible || bMagicVisible))
            QuickKeysMenu::DisplaySelectionMenu(QuickKeysMenu::GetCurrentKey());
    }
    if (eStep != STEP_END && bMenuMode)
    {
        if (!bInventoryVisible && !bMagicVisible)
            QuickKeysMenu::HideSelectionMenu();
        return;
    }
    if (QuickKeysMenu::bIsEquippingItem)
        QuickKeysMenu::bIsEquippingItem = 0;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void QuickKeysMenu::PlayQuickKeySound(TESForm* apForm, SInt32 aiKey)
{
    pPlayer->PlayPickUpSound((TESBoundObject*)apForm, 1, 0);
    bPlayed[aiKey] = 1;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005C25C0 XB1.2.1 0x8233AFC8 PC1.2 0x005C2440 PC1.1 0x005B3A00 PC1.0 0x005B3DC0 XB1.0 ?.
void QuickKeysMenu::AddItemToList(TESForm* apForm)
{
    if ((SInt32)QuickKeysMenu::GetCurrentKey() < 0 || (SInt32)QuickKeysMenu::GetCurrentKey() > 7)
        return;
    if (apForm)
    {
        if (!QuickKeyList[QuickKeysMenu::GetCurrentKey()].IsEmpty())
        {
            TESForm* pquickItem = (QuickKeyList[QuickKeysMenu::GetCurrentKey()].m_pkHead)->m_element;
            if (pquickItem && pquickItem->GetFormType() != SPEL_ID)
            {
                TESContainer* pCont = pPlayer->HasContainer();
                InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(pPlayer, pCont);
                if (pinventory)
                    pinventory->RemoveQuickKeyItem((TESBoundObject*)pquickItem, QuickKeysMenu::GetCurrentKey());
            }
        }
        if ((SInt32)QuickKeyList[QuickKeysMenu::GetCurrentKey()].m_uiCount < 1)
        {
            RemoveConflicts(apForm);
            QuickKeyList[QuickKeysMenu::GetCurrentKey()].AddTail(apForm);
        }
        else
        {
            QuickKeyList[QuickKeysMenu::GetCurrentKey()].RemoveAll();
            QuickKeyList[QuickKeysMenu::GetCurrentKey()].AddTail(apForm);
        }
        bListNeedsUpdating = 1;
    }
    PlayQuickKeySound(apForm, QuickKeysMenu::GetCurrentKey());
}

extern SettingT<GameSettingCollection> fMagicFatigueDrainMult;

extern SettingT<GameSettingCollection> iLevelUpSkillCount;

extern SettingT<GameSettingCollection> fPlayerDropDistance;

extern SettingT<GameSettingCollection> fVanityModeWheelDefault;
extern SettingT<INISettingCollection> fDifficulty;

// GLOBAL PC1.2.1 0x00B14EE8 XB1.2.1 ? PC1.2 0x00B14EE8 PC1.1 0x00AFDFA4 PC1.0 0x00AE484C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMouseSensitivity;

// GLOBAL PC1.2.1 0x00B14F38 XB1.2.1 ? PC1.2 0x00B14F38 PC1.1 0x00AFDF9C PC1.0 0x00AE4844 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bInvertYValues;

extern SettingT<GameSettingCollection> sSkillDecreased;
extern SettingT<GameSettingCollection> sSkillIncreased;
extern SettingT<GameSettingCollection> sYour;
extern SettingT<GameSettingCollection> sOk;

extern SettingT<GameSettingCollection> iLevelUpSkillCount;
extern SettingT<GameSettingCollection> sMeditate;
extern SettingT<GameSettingCollection> sSkillIncreased;
extern SettingT<GameSettingCollection> sYour;
extern SettingT<GameSettingCollection> sOk;

// GLOBAL PC1.2.1 0x00B36BC0 XB1.2.1 ? PC1.2 0x00B36BC0 PC1.1 0x00AF5C5C PC1.0 0x00ADCE48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFirstPersonHandFollowMult;
// GLOBAL PC1.2.1 0x00B36BC8 XB1.2.1 ? PC1.2 0x00B36BC8 PC1.1 0x00AF5F1C PC1.0 0x00ADD0B8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFirstPersonScaleSeconds;

extern SettingT<GameSettingCollection> fPowerAttackDelay;
extern SettingT<GameSettingCollection> fCombatSpeakPowerAttackChance;
extern SettingT<GameSettingCollection> fArrowFOVTimeStart;

// GLOBAL PC1.2.1 0x00B36BD8 XB1.2.1 ? PC1.2 0x00B36BD8 PC1.1 0x00AF5B6C PC1.0 0x00ADCD48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fChase3rdPersonVanityXYMult;
// GLOBAL PC1.2.1 0x00B36BE0 XB1.2.1 ? PC1.2 0x00B36BE0 PC1.1 0x00AF5A8C PC1.0 0x00ADCC98 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fChase3rdPersonXYMult;
// GLOBAL PC1.2.1 0x00B36BE8 XB1.2.1 ? PC1.2 0x00B36BE8 PC1.1 0x00AF5EBC PC1.0 0x00ADD0A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fChase3rdPersonZUnitsPerSecond;
// GLOBAL PC1.2.1 0x00B36B60 XB1.2.1 ? PC1.2 0x00B36B60 PC1.1 0x00AF5A94 PC1.0 0x00ADCC70 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeWheelMin;
// GLOBAL PC1.2.1 0x00B36B68 XB1.2.1 ? PC1.2 0x00B36B68 PC1.1 0x00AF5F44 PC1.0 0x00ADD0C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fVanityModeWheelMax;
class bhkTransform;
extern SettingT<INISettingCollection> fCameraCasterSize;

extern SettingT<GameSettingCollection> iClassCharactergenClass;
extern SettingT<GameSettingCollection> iClassAcrobat;
extern SettingT<GameSettingCollection> iClassAgent;
extern SettingT<GameSettingCollection> iClassAssassin;
extern SettingT<GameSettingCollection> iClassPilgrim;
extern SettingT<GameSettingCollection> iClassKnight;
extern SettingT<GameSettingCollection> iClassHealer;
extern SettingT<GameSettingCollection> iClassMage;
extern SettingT<GameSettingCollection> iClassBard;
extern SettingT<GameSettingCollection> iClassWarrior;
extern SettingT<GameSettingCollection> iClassBarbarian;
extern SettingT<GameSettingCollection> iClassCrusader;
extern SettingT<GameSettingCollection> iClassScout;
extern SettingT<GameSettingCollection> iClassArcher;
extern SettingT<GameSettingCollection> iClassRogue;
extern SettingT<GameSettingCollection> iClassThief;
extern SettingT<GameSettingCollection> iClassMonk;
extern SettingT<GameSettingCollection> iClassSorcerer;
extern SettingT<GameSettingCollection> iClassBattlemage;
extern SettingT<GameSettingCollection> iClassWitchhunter;
extern SettingT<GameSettingCollection> iClassSpellsword;
extern SettingT<GameSettingCollection> iClassNightblade;

// GLOBAL PC1.2.1 0x00B45DA4 XB1.2.1 0x82A8A580 PC1.2 0x00BA1924 PC1.1 0x00B6BDAC PC1.0 0x00B5212C XB1.0 ?. Name src: inferred
extern bool g_bForceNonProjectiveShadows;

extern SettingT<GameSettingCollection> sPlayerLeavingBorderRegion;
extern SettingT<GameSettingCollection> sOk;

extern SettingT<GameSettingCollection> sNoFastTravelCombat;
extern SettingT<GameSettingCollection> sNoFastTravelAlarm;
extern SettingT<GameSettingCollection> sNoFastTravelScriptBlock;
extern SettingT<GameSettingCollection> sFastTravelNoTravelHealthDamage;
extern SettingT<GameSettingCollection> sNoFastTravelCell;

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
extern bool g_bDialogueZoomEasing;
#else
extern UInt32 g_bDialogueZoomEasing; // 1.0/1.1: a dword flag
#endif

// GLOBAL PC1.2.1 0x00B14F10 XB1.2.1 ? PC1.2 0x00B14F10 PC1.1 0x00AFE054 PC1.0 0x00AE48FC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDlgFocus;
// GLOBAL PC1.2.1 0x00B14F18 XB1.2.1 ? PC1.2 0x00B14F18 PC1.1 0x00AFE018 PC1.0 0x00AE48C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDlgLookDegStart;
// GLOBAL PC1.2.1 0x00B14F20 XB1.2.1 ? PC1.2 0x00B14F20 PC1.1 0x00AFDF5C PC1.0 0x00AE4804 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDlgLookDegStop;
// GLOBAL PC1.2.1 0x00B14F28 XB1.2.1 ? PC1.2 0x00B14F28 PC1.1 0x00AFDEE4 PC1.0 0x00AE478C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDlgLookAdj;
// GLOBAL PC1.2.1 0x00B14F30 XB1.2.1 ? PC1.2 0x00B14F30 PC1.1 0x00AFDF64 PC1.0 0x00AE480C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fDlgLookMult;

extern SettingT<GameSettingCollection> fGrabPower;
extern SettingT<GameSettingCollection> fObjectWeightPickupDetectionMult;

extern SettingT<GameSettingCollection> sQuestCompleted;
extern SettingT<GameSettingCollection> sQuestAdded;
extern SettingT<GameSettingCollection> sQuestUpdated;

extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
extern SettingT<GameSettingCollection> iLevelUpSkillCount;

extern SettingT<GameSettingCollection> fFirstPersonCameraMult;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005C1900 XB1.2.1 0x8233AD20 PC1.2 0x005C1780 PC1.1 0x005B2940 PC1.0 0x005B2D00 XB1.0 ?.
void QuickKeysMenu::CheckForItemsGone()
{
    InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(pPlayer, pPlayer->HasContainer());
    for (UInt32 icount = 0; icount < 8; icount++)
    {
        if (!QuickKeyList[icount].m_uiCount)
            continue;
        TESForm* pCont = QuickKeyList[icount].m_pkHead->m_element;
        TESForm* pitem;
        if (pCont->GetFormType() != SPEL_ID)
        {
            pitem = pCont;
            if (!pinventory)
                continue;
            ItemChange* pchange = pinventory->GetQuickKeyItem((TESBoundObject*)pCont, icount);
            if (!pchange)
            {
                QuickKeyList[icount].Remove(pitem);
                return;
            }
            delete pchange;
        }
        else
        {
            pitem = pCont;
            BSSimpleList<SpellItem*>* psplist = pPlayer->GetActorBase(false)->GetSpellList();
            for (; psplist; psplist = psplist->m_pkNext)
            {
                if (psplist->m_item == (SpellItem*)pCont)
                    break;
            }
            if (!psplist)
                QuickKeyList[icount].Remove(pitem);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C0D20 XB1.2.1 ? PC1.2 0x005C0BA0 PC1.1 0x005B1D00 PC1.0 0x005B2020 XB1.0 ?.
void QuickKeysMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eQuickKeysMenu);
    if (pTile)
    {
        Menu* pMenu = pTile->GetMenu();
        if (pMenu)
        {
            pTile->Set(0x1772, 1.0f);
            pMenu->StartFadeOut();
        }
    }
}

class TESForm;

// The quick key lists, one per key.
// INIT PC1.2.1 0x009FC6C0 XB1.2.1 ? PC1.2 0x009FC3E0 PC1.1 0x009CD8E0 PC1.0 0x009BDB30 XB1.0 ?.
// DEST PC1.2.1 0x00A24E40 XB1.2.1 ? PC1.2 0x00A24B60 PC1.1 0x009F9A60 PC1.0 0x009E83E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B440 XB1.2.1 ? PC1.2 0x00B3B440 PC1.1 0x00AFC8E0 PC1.0 0x00AE32E0 XB1.0 ?. Name src: OR PDB
NiTPointerList<TESForm*> QuickKeyList[8];

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool QuickKeysMenu::QuickKeyReleased()
{
    return iKey[0] == -1;
}
