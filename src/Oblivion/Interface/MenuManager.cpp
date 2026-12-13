// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/MenuManager.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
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
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSWindModifier.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderAttributeDesc.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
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
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/AudioMenu.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Menus/ClassMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/ControlsMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/EnchantmentMenu.h"
#include "Oblivion/Interface/Menus/GameplayMenu.h"
#include "Oblivion/Interface/Menus/GenericMenu.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/HUDSubtitleMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "Oblivion/Interface/Menus/LoadMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/MagicPopupMenu.h"
#include "Oblivion/Interface/Menus/MainMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/MessageMenu.h"
#include "Oblivion/Interface/Menus/NegotiateMenu.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Menus/DownloadsMenu.h"
#include "Oblivion/Interface/Menus/PersuasionMenu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SaveMenu.h"
#include "Oblivion/Interface/Menus/SigilStoneMenu.h"
#include "Oblivion/Interface/Menus/SkillsMenu.h"
#include "Oblivion/Interface/Menus/SleepWaitMenu.h"
#include "Oblivion/Interface/Menus/SpellMakingMenu.h"
#include "Oblivion/Interface/Menus/SpellPurchaseMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Menus/VideoDisplayMenu.h"
#include "Oblivion/Interface/Menus/VideoMenu.h"
#include "Oblivion/Interface/PauseMenu.h"
#include "Oblivion/Interface/QuantityMenu.h"
#include "Oblivion/Interface/TextEditMenu.h"
#ifdef VIBLIVION_SDL
#include "Oblivion/Interface/PadKeyboardMenu.h"
#endif
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Interface/TileRect.h"
#include "Oblivion/Interface/TileText.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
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
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSScissorTriShape.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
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
#include "TESShared/ModelLoader.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSemaphore.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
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
#include "TESShared/TESDescription.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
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
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include <hkvisualize/type/hkColor.h>

// GLOBAL PC1.2.1 0x00B3A708 XB1.2.1 ? PC1.2 0x00B3A708 PC1.1 0x00AFAC60 PC1.0 0x00AE1710 XB1.0 ?. Name src: OR PDB
MenuManager* MenuManager::pInstance;

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline MenuManager::MenuManager()
{
    Menu::xMenuList.SetSize(0x33);
}

class Tile;

// Creates a menu of a class.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00587D20 XB1.2.1 0x822E5B98 PC1.2 0x00587CF0 PC1.1 0x0057B160 PC1.0 0x0057B340 XB1.0 ?.
Menu* MenuManager::CreateMenuByClass(SInt32 aiMenuClass)
{
    switch (aiMenuClass)
    {
    case 0x3E9:
        return new MessageMenu;
    case 0x3FF:
        return new MapMenu;
    case 0x3FE:
        return new MagicMenu;
    case 0x3EA:
        return new InventoryMenu;
    case 0x3EB:
        return new StatsMenu;
    case 0x3EC:
        return new HUDMainMenu;
    case 0x3ED:
        return new HUDInfoMenu;
    case 0x3EF:
        return new LoadingMenu;
    case 0x3F0:
        return new ContainerMenu;
    case 0x3F1:
        return new DialogMenu;
    case 0x3F2:
        return new HUDSubtitleMenu;
    case 0x3F3:
        return new GenericMenu;
    case 0x3F4:
        return new SleepWaitMenu;
    case 0x3F5:
        return new PauseMenu;
    case 0x3F6:
        return new LockPickMenu;
    case 0x3F7:
        return new OptionsMenu;
    case 0x3F8:
        return new QuantityMenu;
    case 0x3F9:
        return new AudioMenu;
#ifndef XENON
    // PC-only menu.
    case 0x3FB:
        return new VideoDisplayMenu;
#else
    // Xbox-only menu.
    case 0x41A:
        return new DownloadsMenu;
#endif
    case 0x3FA:
        return new VideoMenu;
    case 0x3FC:
        return new GameplayMenu;
    case 0x3FD:
        return new ControlsMenu;
    case 0x401:
        return new NegotiateMenu;
    case 0x400:
        return new MagicPopupMenu;
    case 0x402:
        return new BookMenu;
    case 0x418:
        return new SigilStoneMenu;
    case 0x3EE:
        return new HUDReticle;
    case 0x403:
        return new LevelUpMenu;
    case 0x404:
        return new TrainingMenu;
    case 0x406:
        return new ClassMenu;
    case 0x408:
        return new SkillsMenu;
    case 0x40A:
        return new PersuasionMenu;
    case 0x40C:
        return new RaceSexMenu;
    case 0x40B:
        return new RepairMenu;
    case 0x419:
        return new RechargeMenu;
    case 0x40D:
        return new SpellPurchaseMenu;
    case 0x40F:
        return new SaveMenu;
    case 0x40E:
        return new LoadgameMenu;
    case 0x413:
        return new EffectSettingMenu;
    case 0x411:
        return new SpellMakingMenu;
    case 0x412:
        return new EnchantmentMenu;
    case 0x410:
        return new AlchemyMenu;
    case 0x414:
        return new MainMenu;
    case 0x415:
        return new BreathMenu;
    case 0x416:
        return new QuickKeysMenu;
    case 0x417:
        return new CreditsMenu;
#ifndef XENON
    // PC-only menu.
    case 0x41B:
        return new TextEditMenu;
#endif
#ifdef VIBLIVION_SDL
    case PadKeyboardMenu::CLASS:
        return new PadKeyboardMenu;
#endif
    default:
        Warning("Unknown menu class!");
        return 0;
    }
}

// Recreates the menu of the given class.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00587550 XB1.2.1 0x822E71D8 PC1.2 0x00587520 PC1.1 0x0057A980 PC1.0 0x0057AB50 XB1.0 ?.
Tile* MenuManager::ReloadMenu(SInt32 aiMenuClass)
{
    Menu* pMenu = (Menu*)Tile::GetMenuByClass(aiMenuClass);
    if (pMenu)
        delete pMenu;
    Tile* pmenu = 0;
    if (aiMenuClass == 0x3FF)
    {
        pmenu = Interface::CreateMapMenu();
        InterfaceManager::NewTimer(pmenu->GetMenu(), pmenu->GetFloat(Tile::eMenuFade));
        pmenu->GetMenu()->xFadeState = Menu::FADING_IN;
    }
    else if (aiMenuClass == 0x3FE)
    {
        pmenu = Interface::CreateMagicMenu();
        InterfaceManager::NewTimer(pmenu->GetMenu(), pmenu->GetFloat(Tile::eMenuFade));
        pmenu->GetMenu()->xFadeState = Menu::FADING_IN;
    }
    else if (aiMenuClass == 0x3EA)
    {
        pmenu = Interface::CreateInventoryMenu();
        InterfaceManager::NewTimer(pmenu->GetMenu(), pmenu->GetFloat(Tile::eMenuFade));
        pmenu->GetMenu()->xFadeState = Menu::FADING_IN;
    }
    else if (aiMenuClass == 0x3EB)
    {
        pmenu = Interface::CreateStatsMenu();
        InterfaceManager::NewTimer(pmenu->GetMenu(), pmenu->GetFloat(Tile::eMenuFade));
        pmenu->GetMenu()->xFadeState = Menu::FADING_IN;
    }
    else if (aiMenuClass == 0x3EC)
        pmenu = HUDMainMenu::Create();
    else if (aiMenuClass == 0x3ED)
        pmenu = HUDInfoMenu::Create();
    else if (aiMenuClass == 0x3F2)
        pmenu = HUDSubtitleMenu::Create();
    else if (aiMenuClass == 0x3EF)
        pmenu = LoadingMenu::Create(0);
    else if (aiMenuClass == 0x414)
        pmenu = MainMenu::Create();
    else if (aiMenuClass == 0x3F0)
    {
        ContainerMenu* pcontainer = dynamic_cast<ContainerMenu*>((Tile*)Tile::GetMenuByClass(aiMenuClass));
        if (pcontainer)
        {
            TESObjectREFR* pTarget = pcontainer->GetContainer();
            pmenu = (Tile*)ContainerMenu::Create(pTarget, 0, 1, 0);
        }
    }
    else if (aiMenuClass == 0x402)
    {
        BookMenu* pbookmenu = dynamic_cast<BookMenu*>((Tile*)Tile::GetMenuByClass(Interface::eContainerMenu));
        if (pbookmenu)
        {
            TESObjectREFR* pRef = pbookmenu->GetBook();
            TESObjectBOOK* pbook = dynamic_cast<TESObjectBOOK*>(pRef->GetObjectReference());
            delete pbookmenu;
            pmenu = BookMenu::Create(pbook, pRef);
        }
    }
    else if (aiMenuClass == 0x418)
        pmenu = SigilStoneMenu::Create(0);
    return pmenu;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005877D0 XB1.2.1 0x822E7570 PC1.2 0x005877A0 PC1.1 0x0057AC70 PC1.0 0x0057AE40 XB1.0 ?.
Menu* MenuManager::GetFrontmostMenu()
{
    float depth = -100000000.0f;
    Menu* ptop = 0;
    NiTListItem<Tile*>* elem = InterfaceManager::Instance(false, true)->GetMenusRoot()->xChildren.m_pkHead;
    while (elem)
    {
        InterfaceManager::Instance(false, true);
        Menu* pmenu;
        if (elem->m_element && (pmenu = elem->m_element->GetMenu()) != 0 && pmenu->GetMenuTile()
            && pmenu->GetMenuTile()->GetFloat(Tile::eVisible) != 1.0f && pmenu->GetMenuTile()->GetFloat(Tile::eDepth) > depth
            && pmenu->GetMenuTile()->GetFloat(Tile::eStackingType) != 6008.0f && pmenu->xFadeState != Menu::FADING_OUT)
        {
            depth = pmenu->GetMenuTile()->GetFloat(Tile::eDepth);
            ptop = pmenu;
        }
        InterfaceManager::Instance(false, true);
        elem = elem->m_pkNext;
    }
    return ptop;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005878B0 XB1.2.1 0x822E7750 PC1.2 0x00587880 PC1.1 0x0057AD40 PC1.0 0x0057AF10 XB1.0 ?.
bool MenuManager::IsMenuOpen(SInt32 aiClass)
{
    NiTListItem<Tile*>* elem = InterfaceManager::Instance(false, true)->GetMenusRoot()->xChildren.m_pkHead;
    while (elem)
    {
        Tile* pmenutile = InterfaceManager::Instance(false, true)->GetMenusRoot()->xChildren.GetNext(elem);
        Menu* pmenu;
        if (pmenutile && (pmenu = pmenutile->GetMenu()) != 0 && pmenu->GetMenuTile() && pmenu->GetClass() == aiClass)
        {
            if (pmenu->GetMenuTile()->GetFloat(Tile::eVisible) != 1.0f && pmenu->xFadeState != Menu::FADING_OUT)
                return true;
            return false;
        }
    }
    return false;
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00587B20 XB1.2.1 0x822E5B20 PC1.2 0x00587AF0 PC1.1 0x0057AF70 PC1.0 0x0057B150 XB1.0 ?.
MenuManager* MenuManager::Instance(bool abCreate)
{
    if (abCreate && !pInstance)
    {
        pInstance = new MenuManager;
        Menu::xMenuList.SetSize(0x33);
    }
    return pInstance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00587CF0 XB1.2.1 ? PC1.2 0x00587CC0 PC1.1 0x0057B000 PC1.0 0x0057B1E0 XB1.0 ?.
void MenuManager::Free()
{
    if (pInstance)
    {
        MenuManager* pManager = pInstance;
        pInstance = 0;
        delete pManager;
        pInstance = 0;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00587440 XB1.2.1 ? PC1.2 0x00587410 PC1.1 0x0057ABF0 PC1.0 0x0057ADC0 XB1.0 ?.
bool MenuManager::DeleteMenu(SInt32 aiMenuClass)
{
    Menu* pmenu = (Menu*)Tile::GetMenuByClass(aiMenuClass);
    if (pmenu)
    {
        delete pmenu;
        return true;
    }
    return false;
}
