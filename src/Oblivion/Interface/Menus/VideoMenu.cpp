// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/VideoMenu.cpp).
#include "Oblivion/Misc/PlayerOptions.h"
#include "BSHavok/bhkBlendController.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SourceTextureData.h"
#include "BSShader/TallGrassShaderProperty.h"
#ifdef XENON
#include "Oblivion/Interface/TileText.h"
#include "Oblivion/Misc/XGamerProfile.h"
#include "Oblivion/Misc/XNotifyListener.h"
#endif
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
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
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
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Menus/VideoMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdio.h>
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
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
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
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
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
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#include <vector>
#include <algorithm>
#include <windows.h>
#include <xmmintrin.h>
#include "Oblivion/Misc/Main.h"
#include "Oblivion/Interface/SettingsPage.h"
#ifdef VIBLIVION
#include "Port/Platform.h"
#include "RHI/RHI.h"
#include "FpsUnlock.h"
#endif

UInt16 VideoMenu::ucMessageFlags;

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FC700 XB1.2.1 ? PC1.2 0x009FC420 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A24EA0 XB1.2.1 ? PC1.2 0x00A24BC0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B147FC XB1.2.1 ? PC1.2 0x00B147FC PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fTreeLODDefault("fTreeLODDefault:LOD", 1.2f);
// INIT PC1.2.1 0x009FC760 XB1.2.1 ? PC1.2 0x009FC480 PC1.1 0x009CEC80 PC1.0 0x009BEED0 XB1.0 ?.
// DEST PC1.2.1 0x00A24ED0 XB1.2.1 ? PC1.2 0x00A24BF0 PC1.1 0x009F9AD0 PC1.0 0x009E8450 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14804 XB1.2.1 ? PC1.2 0x00B14804 PC1.1 0x00AFD254 PC1.0 0x00AE3C54 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fTreeLODMin("fTreeLODMin:LOD", 0.02f);
// INIT PC1.2.1 0x009FC7C0 XB1.2.1 ? PC1.2 0x009FC4E0 PC1.1 0x009CECA0 PC1.0 0x009BEEF0 XB1.0 ?.
// DEST PC1.2.1 0x00A24F00 XB1.2.1 ? PC1.2 0x00A24C20 PC1.1 0x009F9AE0 PC1.0 0x009E8460 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1480C XB1.2.1 ? PC1.2 0x00B1480C PC1.1 0x00AFD24C PC1.0 0x00AE3C4C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fTreeLODMax("fTreeLODMax:LOD", 2.0f);
// INIT PC1.2.1 0x009FC820 XB1.2.1 ? PC1.2 0x009FC540 PC1.1 0x009CECC0 PC1.0 0x009BEF10 XB1.0 ?.
// DEST PC1.2.1 0x00A24F30 XB1.2.1 ? PC1.2 0x00A24C50 PC1.1 0x009F9AF0 PC1.0 0x009E8470 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14814 XB1.2.1 ? PC1.2 0x00B14814 PC1.1 0x00AFD2BC PC1.0 0x00AE3CBC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fActorLODDefault("fActorLODDefault:LOD", 5.0f);
// INIT PC1.2.1 0x009FC880 XB1.2.1 ? PC1.2 0x009FC5A0 PC1.1 0x009CECE0 PC1.0 0x009BEF30 XB1.0 ?.
// DEST PC1.2.1 0x00A24F60 XB1.2.1 ? PC1.2 0x00A24C80 PC1.1 0x009F9B00 PC1.0 0x009E8480 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1481C XB1.2.1 ? PC1.2 0x00B1481C PC1.1 0x00AFD1F8 PC1.0 0x00AE3BF8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fActorLODMin("fActorLODMin:LOD", 2.0f);
// INIT PC1.2.1 0x009FC8E0 XB1.2.1 ? PC1.2 0x009FC600 PC1.1 0x009CED00 PC1.0 0x009BEF50 XB1.0 ?.
// DEST PC1.2.1 0x00A24F90 XB1.2.1 ? PC1.2 0x00A24CB0 PC1.1 0x009F9B10 PC1.0 0x009E8490 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14824 XB1.2.1 ? PC1.2 0x00B14824 PC1.1 0x00AFD25C PC1.0 0x00AE3C5C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fActorLODMax("fActorLODMax:LOD", 15.0f);
// INIT PC1.2.1 0x009FC940 XB1.2.1 ? PC1.2 0x009FC660 PC1.1 0x009CED20 PC1.0 0x009BEF70 XB1.0 ?.
// DEST PC1.2.1 0x00A24FC0 XB1.2.1 ? PC1.2 0x00A24CE0 PC1.1 0x009F9B20 PC1.0 0x009E84A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1482C XB1.2.1 ? PC1.2 0x00B1482C PC1.1 0x00AFD294 PC1.0 0x00AE3C94 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fItemLODDefault("fItemLODDefault:LOD", 2.0f);
// INIT PC1.2.1 0x009FC9A0 XB1.2.1 ? PC1.2 0x009FC6C0 PC1.1 0x009CED40 PC1.0 0x009BEF90 XB1.0 ?.
// DEST PC1.2.1 0x00A24FF0 XB1.2.1 ? PC1.2 0x00A24D10 PC1.1 0x009F9B30 PC1.0 0x009E84B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14834 XB1.2.1 ? PC1.2 0x00B14834 PC1.1 0x00AFD2B4 PC1.0 0x00AE3CB4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fItemLODMin("fItemLODMin:LOD", 1.0f);
// INIT PC1.2.1 0x009FCA00 XB1.2.1 ? PC1.2 0x009FC720 PC1.1 0x009CED60 PC1.0 0x009BEFB0 XB1.0 ?.
// DEST PC1.2.1 0x00A25020 XB1.2.1 ? PC1.2 0x00A24D40 PC1.1 0x009F9B40 PC1.0 0x009E84C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1483C XB1.2.1 ? PC1.2 0x00B1483C PC1.1 0x00AFD2E4 PC1.0 0x00AE3CE4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fItemLODMax("fItemLODMax:LOD", 15.0f);
// INIT PC1.2.1 0x009FCA60 XB1.2.1 ? PC1.2 0x009FC780 PC1.1 0x009CED80 PC1.0 0x009BEFD0 XB1.0 ?.
// DEST PC1.2.1 0x00A25050 XB1.2.1 ? PC1.2 0x00A24D70 PC1.1 0x009F9B50 PC1.0 0x009E84D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14844 XB1.2.1 ? PC1.2 0x00B14844 PC1.1 0x00AFD230 PC1.0 0x00AE3C30 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fObjectLODDefault("fObjectLODDefault:LOD", 5.0f);
// INIT PC1.2.1 0x009FCAC0 XB1.2.1 ? PC1.2 0x009FC7E0 PC1.1 0x009CEDA0 PC1.0 0x009BEFF0 XB1.0 ?.
// DEST PC1.2.1 0x00A25080 XB1.2.1 ? PC1.2 0x00A24DA0 PC1.1 0x009F9B60 PC1.0 0x009E84E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1484C XB1.2.1 ? PC1.2 0x00B1484C PC1.1 0x00AFD200 PC1.0 0x00AE3C00 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fObjectLODMin("fObjectLODMin:LOD", 1.0f);
// INIT PC1.2.1 0x009FCB20 XB1.2.1 ? PC1.2 0x009FC840 PC1.1 0x009CEDC0 PC1.0 0x009BF010 XB1.0 ?.
// DEST PC1.2.1 0x00A250B0 XB1.2.1 ? PC1.2 0x00A24DD0 PC1.1 0x009F9B70 PC1.0 0x009E84F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14854 XB1.2.1 ? PC1.2 0x00B14854 PC1.1 0x00AFD2A4 PC1.0 0x00AE3CA4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fObjectLODMax("fObjectLODMax:LOD", 15.0f);
// INIT PC1.2.1 0x009FCB80 XB1.2.1 ? PC1.2 0x009FC8A0 PC1.1 0x009CEDE0 PC1.0 0x009BF030 XB1.0 ?.
// DEST PC1.2.1 0x00A250E0 XB1.2.1 ? PC1.2 0x00A24E00 PC1.1 0x009F9B80 PC1.0 0x009E8500 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1485C XB1.2.1 ? PC1.2 0x00B1485C PC1.1 0x00AFD1F0 PC1.0 0x00AE3BF0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fGammaMin("fGammaMin:Display", 1.4f);
// INIT PC1.2.1 0x009FCBE0 XB1.2.1 ? PC1.2 0x009FC900 PC1.1 0x009CEE00 PC1.0 0x009BF050 XB1.0 ?.
// DEST PC1.2.1 0x00A25110 XB1.2.1 ? PC1.2 0x00A24E30 PC1.1 0x009F9B90 PC1.0 0x009E8510 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14864 XB1.2.1 ? PC1.2 0x00B14864 PC1.1 0x00AFD244 PC1.0 0x00AE3C44 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fGammaMax("fGammaMax:Display", 0.6f);
// INIT PC1.2.1 0x009FCC40 XB1.2.1 ? PC1.2 0x009FC960 PC1.1 0x009CEE20 PC1.0 0x009BF070 XB1.0 ?.
// DEST PC1.2.1 0x00A25140 XB1.2.1 ? PC1.2 0x00A24E60 PC1.1 0x009F9BA0 PC1.0 0x009E8520 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1486C XB1.2.1 ? PC1.2 0x00B1486C PC1.1 0x00AFD28C PC1.0 0x00AE3C8C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iActorShadowExtMin("iActorShadowExtMin:Display", 0);
// INIT PC1.2.1 0x009FCCA0 XB1.2.1 ? PC1.2 0x009FC9C0 PC1.1 0x009CEE40 PC1.0 0x009BF090 XB1.0 ?.
// DEST PC1.2.1 0x00A25170 XB1.2.1 ? PC1.2 0x00A24E90 PC1.1 0x009F9BB0 PC1.0 0x009E8530 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14874 XB1.2.1 ? PC1.2 0x00B14874 PC1.1 0x00AFD2C4 PC1.0 0x00AE3CC4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iActorShadowExtMax("iActorShadowExtMax:Display", 10);
// INIT PC1.2.1 0x009FCD00 XB1.2.1 ? PC1.2 0x009FCA20 PC1.1 0x009CEE60 PC1.0 0x009BF0B0 XB1.0 ?.
// DEST PC1.2.1 0x00A251A0 XB1.2.1 ? PC1.2 0x00A24EC0 PC1.1 0x009F9BC0 PC1.0 0x009E8540 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1487C XB1.2.1 ? PC1.2 0x00B1487C PC1.1 0x00AFD2AC PC1.0 0x00AE3CAC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iActorShadowIntMin("iActorShadowIntMin:Display", 0);
// INIT PC1.2.1 0x009FCD60 XB1.2.1 ? PC1.2 0x009FCA80 PC1.1 0x009CEE80 PC1.0 0x009BF0D0 XB1.0 ?.
// DEST PC1.2.1 0x00A251D0 XB1.2.1 ? PC1.2 0x00A24EF0 PC1.1 0x009F9BD0 PC1.0 0x009E8550 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14884 XB1.2.1 ? PC1.2 0x00B14884 PC1.1 0x00AFD278 PC1.0 0x00AE3C78 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iActorShadowIntMax("iActorShadowIntMax:Display", 10);
// INIT PC1.2.1 0x009FCDC0 XB1.2.1 ? PC1.2 0x009FCAE0 PC1.1 0x009CEEA0 PC1.0 0x009BF0F0 XB1.0 ?.
// DEST PC1.2.1 0x00A25200 XB1.2.1 ? PC1.2 0x00A24F20 PC1.1 0x009F9BE0 PC1.0 0x009E8560 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1488C XB1.2.1 ? PC1.2 0x00B1488C PC1.1 0x00AFD2DC PC1.0 0x00AE3CDC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fSpecularStartMin("fSpecularStartMin:Display", 0.0f);
// INIT PC1.2.1 0x009FCE20 XB1.2.1 ? PC1.2 0x009FCB40 PC1.1 0x009CEEC0 PC1.0 0x009BF110 XB1.0 ?.
// DEST PC1.2.1 0x00A25230 XB1.2.1 ? PC1.2 0x00A24F50 PC1.1 0x009F9BF0 PC1.0 0x009E8570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14894 XB1.2.1 ? PC1.2 0x00B14894 PC1.1 0x00AFD264 PC1.0 0x00AE3C64 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fSpecularStartMax("fSpecualrStartMax:Display", 1e+03f);

// FUNCTION PC1.2.1 0x00587CD0 XB1.2.1 0x822E5AB8 PC1.2 0x00587CA0 PC1.1 0x0057B0D0 PC1.0 0x0057B2B0 XB1.0 ?.
// The game also sets the list vtable here.
// FUNCTION PC1.2.1 0x00587BC0 XB1.2.1 ? PC1.2 0x00587B90 PC1.1 0x0057B050 PC1.0 0x0057B230 XB1.0 ?.
VideoMenu::VideoMenu()
{
    memset(pTiles, 0, sizeof(pTiles));
    pActive = 0;
#ifdef VIBLIVION
    pPage = 0;
#endif
}

// GLOBAL PC1.2.1 0x00B147F8 XB1.2.1 ? PC1.2 0x00B147F8 PC1.1 0x00AD5228 PC1.0 0x00ABFC38 XB1.0 ?. Name src: OR PDB
SInt32 VideoMenu::iMsgNum = -1;
#ifdef VIBLIVION
extern SettingT<INISettingCollection> bNativeResolution;   // Renderer.cpp
// The port's own value words (the game has no string for them).
static const char* const kacNative = "Native";
#endif
#ifdef XENON
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF15CC PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
float VideoMenu::fOpenGamma;
#endif

extern SettingT<GameSettingCollection> sLarge;
extern SettingT<GameSettingCollection> sMedium;
extern SettingT<GameSettingCollection> sSmall;
// GLOBAL PC1.2.1 0x00B147D8 XB1.2.1 ? PC1.2 0x00B147D8 PC1.1 0x00AD5208 PC1.0 0x00ABFC18 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection>* VideoMenu::pSizes[3] = { &sLarge, &sMedium, &sSmall };

extern SettingT<GameSettingCollection> sOff;
extern SettingT<GameSettingCollection> sLow;
extern SettingT<GameSettingCollection> sHigh;
// GLOBAL PC1.2.1 0x00B147E4 XB1.2.1 ? PC1.2 0x00B147E4 PC1.1 0x00AD5214 PC1.0 0x00ABFC24 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection>* VideoMenu::pBloodLevels[3] = { &sOff, &sLow, &sHigh };

extern SettingT<GameSettingCollection> sHigh;
extern SettingT<GameSettingCollection> sNormal;
// GLOBAL PC1.2.1 0x00B147F0 XB1.2.1 ? PC1.2 0x00B147F0 PC1.1 0x00AD5220 PC1.0 0x00ABFC30 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection>* VideoMenu::pWaterLevels[2] = { &sNormal, &sHigh };

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDC60 XB1.2.1 ? PC1.2 0x005DDA50 PC1.1 0x005CF8B0 PC1.0 0x005CFA30 XB1.0 ?.
void VideoMenu::DoEnter(SInt32 id, Tile* tile)
{
    if (id > 0 && id <= 0x30)
    {
        UInt32 index = id - 1;
        if (index == 0x17 || index == 0x18)
            pActive = pTiles[index];
        else if (index == 6)
            this->pActive = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDCA0 XB1.2.1 ? PC1.2 0x005DDA90 PC1.1 0x005CFAB0 PC1.0 0x005CFC30 XB1.0 ?.
void VideoMenu::Show()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eVideoMenu);
    if (pTile)
    {
        Menu* pMenu = pTile->GetMenu();
        if (pMenu)
            pMenu->StartFadeIn();
    }
}

#ifdef VIBLIVION
void VideoMenu::HarnessScroll(SInt32 aiRows)
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eVideoMenu);
    VideoMenu* pMenu = pTile ? dynamic_cast<VideoMenu*>(pTile->GetMenu()) : 0;
    if (pMenu && pMenu->pPage)
    {
        pMenu->pPage->ScrollBy(aiRows);
        return;
    }
    if (!pMenu || !pMenu->pTiles[2])
        return;
    pMenu->pTiles[2]->Set(Tile::eUser9, (float)aiRows);
    pMenu->pTiles[2]->Set(Tile::eUser9, 0.0f);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DE280 XB1.2.1 0x823644A0 PC1.2 0x005DE070 PC1.1 0x005CFA50 PC1.0 0x005CFBD0 XB1.0 ?.
void VideoMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
#ifdef VIBLIVION
    if (pPage)
    {
        pPage->Wheel();
        return;
    }
#endif
    SInt32 scroll = (SInt32)InterfaceManager::Instance(false, true)->GetMouseWheel() / 120;
    pTiles[2]->Set(Tile::eUser9, (float)-scroll);
    pTiles[2]->Set(Tile::eUser9, 0.0f);
}

// Whether the setting with the given index is a slider.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool VideoMenu_IsSlider(UInt32 aiIndex)
{
    return aiIndex == 5 || aiIndex == 0xC || aiIndex == 0xE || aiIndex == 0x10 || aiIndex == 0x12
        || aiIndex == 0x16 || aiIndex == 0x1C || aiIndex == 0x20 || aiIndex == 0x22 || aiIndex == 0x24;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DE110 XB1.2.1 0x82364290 PC1.2 0x005DDF00 PC1.1 0x005CF8F0 PC1.0 0x005CFA70 XB1.0 ?.
void VideoMenu::DoStillDown(SInt32 id, Tile* tile)
{
#ifdef VIBLIVION
    if (pPage)
    {
        pPage->StillDown(id, tile);
        return;
    }
#endif
#ifdef XENON
    SInt32 index = (id >= 1 && id <= 7) ? id - 1 : 7;
    bool slider = index == 5; // the gamma slider
#elif OBLIVION_VERSION < OBLIVION_1_2_0214
    UInt32 index = (id > 0 && id <= 0x30) ? id - 1 : 0x30;
    bool slider = VideoMenu_IsSlider(index);
#else
    UInt32 index = (id >= 1 && id <= 48) ? id - 1 : 0x30;
    bool slider = VideoMenu_IsSlider(index);
#endif
    if (index != 2 && !slider)
        return;
    InterfaceManager* manager = InterfaceManager::Instance(false, true);
    Tile* track = pTiles[index - 1];
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    float pos;
#else
    double pos;
#endif
    if (index == 2)
    {
        int v = manager->GetCursorY();
        pos = ((float)v - track->GetRealY()) / tile->GetFloat(Tile::eUser8);
    }
    else
    {
        int v = manager->GetCursorX();
        pos = ((float)v - track->GetRealX()) / tile->GetFloat(Tile::eUser8);
    }
    tile->Set(Tile::eUser9, -1000000000.0f);
    tile->Set(Tile::eUser9, (float)(int)(float)pos);
    tile->Set(Tile::eUser9, 0.0f);
}

// Slider ranges of the video options.
// GLOBAL PC1.2.1 0x00B1485C XB1.2.1 ? PC1.2 0x00B1485C PC1.1 0x00AFD1F0 PC1.0 0x00AE3BF0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGammaMin;
// GLOBAL PC1.2.1 0x00B14864 XB1.2.1 ? PC1.2 0x00B14864 PC1.1 0x00AFD244 PC1.0 0x00AE3C44 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGammaMax;
// GLOBAL PC1.2.1 0x00B14834 XB1.2.1 ? PC1.2 0x00B14834 PC1.1 0x00AFD2B4 PC1.0 0x00AE3CB4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fItemLODMin;
// GLOBAL PC1.2.1 0x00B1483C XB1.2.1 ? PC1.2 0x00B1483C PC1.1 0x00AFD2E4 PC1.0 0x00AE3CE4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fItemLODMax;
// GLOBAL PC1.2.1 0x00B1484C XB1.2.1 ? PC1.2 0x00B1484C PC1.1 0x00AFD200 PC1.0 0x00AE3C00 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fObjectLODMin;
// GLOBAL PC1.2.1 0x00B14854 XB1.2.1 ? PC1.2 0x00B14854 PC1.1 0x00AFD2A4 PC1.0 0x00AE3CA4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fObjectLODMax;
// Current gamma.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDEA0 XB1.2.1 0x823641C0 PC1.2 0x005DDC90 PC1.1 0x005D02A0 PC1.0 0x005D0420 XB1.0 ?.
void VideoMenu::DoIdle()
{
#ifdef VIBLIVION
    if (pPage)
    {
        pPage->Idle();
        return;
    }
#endif
#ifdef XENON
    Renderer::SetGamma((fGammaMax.uValue.f - fGammaMin.uValue.f) * pTiles[4]->GetFloat(Tile::eUser7) * 0.01f + fGammaMin.uValue.f);
    XNotifyListener* pListener = XNotifyListener::Instance();
    bool bClose = pListener->bSaveDeviceChanged;
    pListener->bSaveDeviceChanged = false;
    if (bClose)
    {
        Close();
        OptionsMenu::Show();
    }
#else
    float gamma = fGammaMin.uValue.f + pTiles[4]->GetFloat(Tile::eUser7) / 100.0f * (fGammaMax.uValue.f - fGammaMin.uValue.f);
    if (Renderer::fCurGamma != gamma && gamma > 0.0f)
    {
        Renderer::fCurGamma = gamma;
        Renderer::bGammaDirty = true;
    }
    if (pActive)
    {
        float low = pTiles[0xF]->GetFloat(Tile::eUser7);
        float high = pTiles[0x11]->GetFloat(Tile::eUser7);
        low = fItemLODMin.uValue.f + low / 100.0f * (fItemLODMax.uValue.f - fItemLODMin.uValue.f);
        high = fObjectLODMin.uValue.f + high / 100.0f * (fObjectLODMax.uValue.f - fObjectLODMin.uValue.f);
        if (low > high)
        {
            if (this->pActive == pTiles[0x17])
            {
                pTiles[0x11]->Set(Tile::eUser5, -99999.0f);
                pTiles[0x11]->Set(Tile::eUser5, (low - fObjectLODMin.uValue.f) / (fObjectLODMax.uValue.f - fObjectLODMin.uValue.f) * 100.0f);
                pTiles[0x11]->Set(Tile::eUser5, 0.0f);
            }
            else
            {
                pTiles[0xF]->Set(Tile::eUser5, -99999.0f);
                pTiles[0xF]->Set(Tile::eUser5, (high - fItemLODMin.uValue.f) / (fItemLODMax.uValue.f - fItemLODMin.uValue.f) * 100.0f);
                pTiles[0xF]->Set(Tile::eUser5, 0.0f);
            }
        }
    }
    UInt32* size = &xResolutions.Get(pCurrentRes).uiWidth;
    if (size[0] * 3 > size[1] * 4 && (pTiles[7]->GetFloat(Tile::eMouseOver) == 1.0f || pTiles[0x19]->GetFloat(Tile::eMouseOver) == 1.0f || pTiles[0x1A]->GetFloat(Tile::eMouseOver) == 1.0f))
        pMenu->Set(Tile::eUser3, 2.0f);
    else
        this->pMenu->Set(Tile::eUser3, 1.0f);
    if (pTiles[0x1B]->GetFloat(Tile::eUser7) < 100.0f && BSShaderManager::bDisplayLODLand)
        DoClick(9, pTiles[8]);
#endif
}

bool Renderer::bFloatBlend;

// Name src: inferred.
// FUNCTION PC1.2.1 0x005DDD00 XB1.2.1 ? PC1.2 0x005DDAF0 PC1.1 0x005CF770 PC1.0 0x005CFA10 XB1.0 ?.
UInt32 VideoMenu::CanUseHDR()
{
    if (Renderer::QDoImageSpaceEffects() && Renderer::bFloatBlend)
        return 1;
    return 0;
}

// Names of the option values. Names unknown.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDD20 XB1.2.1 ? PC1.2 0x005DDB10 PC1.1 0x005CF7B0 PC1.0 0x005CF910 XB1.0 ?.
void VideoMenu::SetTextureSize()
{
    Setting* setting = VideoMenu::pSizes[eCurrentTextureSize];
    pTiles[0x13]->Set(Tile::eString, setting ? setting->uValue.str : 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDD60 XB1.2.1 ? PC1.2 0x005DDB50 PC1.1 0x005CF7F0 PC1.0 0x005CF950 XB1.0 ?.
void VideoMenu::SetBloodDecals()
{
    Setting* setting = VideoMenu::pBloodLevels[eCurrentBloodDecalLevel];
    pTiles[0x2A]->Set(Tile::eString, setting ? setting->uValue.str : 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDDA0 XB1.2.1 ? PC1.2 0x005DDB90 PC1.1 0x005CF830 PC1.0 0x005CF990 XB1.0 ?.
void VideoMenu::SetWaterDetail()
{
    Setting* setting = VideoMenu::pWaterLevels[eCurrentWaterDetailLevel];
    pTiles[0x26]->Set(Tile::eString, setting ? setting->uValue.str : 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDDE0 XB1.2.1 ? PC1.2 0x005DDBD0 PC1.1 0x005CF870 PC1.0 0x005CF9D0 XB1.0 ?.
void VideoMenu::SetShadowFiltering()
{
    Setting* setting = VideoMenu::pBloodLevels[eCurrentShadowFilterLevel];
    pTiles[0x2F]->Set(Tile::eString, setting ? setting->uValue.str : 0);
}

// GLOBAL PC1.2.1 0x00B02D70 XB1.2.1 ? PC1.2 0x00B02D70 PC1.1 0x00AEAB18 PC1.0 0x00AD5208 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisplayLODLandINI;

// GLOBAL PC1.2.1 0x00B3B740 XB1.2.1 ? PC1.2 0x00B3B740 PC1.1 0x00AFD1D4 PC1.0 0x00AE3BD4 XB1.0 ?. Name src: OR PDB
bool VideoMenu::bLODChangedStatus;

// Returns and clears the pending-change flag.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDCD0 XB1.2.1 ? PC1.2 0x005DDAC0 PC1.1 0x005D00D0 PC1.0 0x005D0250 XB1.0 ?.
UInt8 VideoMenu::GetLODChangedStatus()
{
    UInt8 result = VideoMenu::bLODChangedStatus;
    VideoMenu::bLODChangedStatus = 0;
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDE20 XB1.2.1 0x82364068 PC1.2 0x005DDC10 PC1.1 0x005D0220 PC1.0 0x005D03A0 XB1.0 ?.
void VideoMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eVideoMenu);
    if (!tile)
        return;
    VideoMenu* menu = dynamic_cast<VideoMenu*>(tile->GetMenu());
    if (!menu)
        return;
    tile->Set(0x1772, 2.0f);
    menu->StartFadeOut();
#ifndef XENON // no LOD or grass shadow options on the Xbox page
    if (bDisplayLODLandINI.uValue.b != menu->bOriginalLODStatus)
        VideoMenu::bLODChangedStatus = 1;
    if (BSShaderManager::eShaderLevel < 5)
        Renderer::bShadowsOnGrass.uValue.b = 0;
#endif
}

// GLOBAL PC1.2.1 0x00B38D80 XB1.2.1 ? PC1.2 0x00B38D80 PC1.1 0x00AF7F28 PC1.0 0x00ADEE40 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOff;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DE920 XB1.2.1 ? PC1.2 0x005DE710 PC1.1 0x005D0080 PC1.0 0x005D0200 XB1.0 ?.
void VideoMenu::SetAntiAliasingText()
{
    char buffer[4];
    sprintf(buffer, "%dx", eCurrentAntiAliasingLevel);
    pMenu->Set(Tile::eUser5, this->eCurrentAntiAliasingLevel ? buffer : sOff.uValue.str);
}

// Option that asked for a restart.
// Options that already asked for a restart.
// GLOBAL PC1.2.1 0x00B38CE8 XB1.2.1 ? PC1.2 0x00B38CE8 PC1.1 0x00AF8660 PC1.0 0x00ADF708 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMustRestart;
// GLOBAL PC1.2.1 0x00B38CF0 XB1.2.1 0x82A73CBC PC1.2 0x00B38CF0 PC1.1 0x00AF78D8 PC1.0 0x00ADE800 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOk;

// Name src: inferred.
// FUNCTION PC1.2.1 0x005DE960 XB1.2.1 ? PC1.2 0x005DE750 PC1.1 0x005D00E0 PC1.0 0x005D0260 XB1.0 ?.
void VideoMenu::ShowRestartMessage()
{
#ifndef VIBLIVION // nothing in the port's video menu waits for a restart
    if (VideoMenu::iMsgNum >= 0 && !(VideoMenu::ucMessageFlags & (1 << VideoMenu::iMsgNum)))
    {
        Interface::CreateMessageMenu(sMustRestart.uValue.str, 0, 0, sOk.uValue.str, 0);
        VideoMenu::ucMessageFlags |= MF_DIST_BUILD << VideoMenu::iMsgNum;
    }
#endif
    VideoMenu::iMsgNum = -1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DE9C0 XB1.2.1 ? PC1.2 0x005DE7B0 PC1.1 0x005D0140 PC1.0 0x005D02C0 XB1.0 ?.
void VideoMenu::ValidateLOD(bool abEnable)
{
    if (pTiles && pTiles[0x1B] && pTiles[0x1D] && pTiles[0x1E])
    {
        if (abEnable)
        {
            pTiles[0x1B]->Set(Tile::eUser5, 100.0f);
            pTiles[0x1B]->Set(Tile::eUser5, 0.0f);
            pTiles[0x1D]->Set(Tile::eUser1, 2.0f);
            pTiles[0x1E]->Set(Tile::eUser1, 2.0f);
        }
        else
        {
            pTiles[0x1D]->Set(Tile::eUser1, 1.0f);
            pTiles[0x1E]->Set(Tile::eUser1, 1.0f);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DEAD0 XB1.2.1 ? PC1.2 0x005DE8C0 PC1.1 0x005D0530 PC1.0 0x005D06B0 XB1.0 ?.
void VideoMenu::SetResolutionText()
{
    BSStringT<char> text;
    UInt32* size = &xResolutions.Get(pCurrentRes).uiWidth;
#ifdef VIBLIVION
    // Short enough for the field between the arrows; 0 x 0 is native, the window's own pixels.
    if (size[0])
        text.SPrintF("%dx%d", size[0], size[1]);
    else
        text.SPrintF("%s", kacNative);
#else
    text.SPrintF("%d x %d", size[0], size[1]);
    if (size[0] * 3 > size[1] * 4)
        text.operator+=(" (*)");
#endif
    pMenu->Set(Tile::eUser4, text.m_data);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00587C20 XB1.2.1 ? PC1.2 0x00587BF0 PC1.1 0x005CF790 PC1.0 0x005CF8F0 XB1.0 ?.
VideoMenu::TileIndex VideoMenu::GetIndex(SInt32 id)
{
    if (id > 0 && id <= 0x30)
        return (TileIndex)(id - 1);
    return NUM_TILES;
}

// Current display size.
// GLOBAL PC1.2.1 0x00B38CE0 XB1.2.1 ? PC1.2 0x00B38CE0 PC1.1 0x00AF7AEC PC1.0 0x00ADE900 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sVideoChange;
// GLOBAL PC1.2.1 0x00B38DA0 XB1.2.1 ? PC1.2 0x00B38DA0 PC1.1 0x00AF7CC0 PC1.0 0x00ADE8F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOnButtonText;
// GLOBAL PC1.2.1 0x00B38DA8 XB1.2.1 ? PC1.2 0x00B38DA8 PC1.1 0x00AF81B0 PC1.0 0x00ADEE78 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOffButtonText;
// INIT PC1.2.1 0x009FCEA0 XB1.2.1 ? PC1.2 0x009FCBC0 PC1.1 0x009CEF00 PC1.0 0x009BF150 XB1.0 ?.
// DEST PC1.2.1 0x00A25270 XB1.2.1 ? PC1.2 0x00A24F90 PC1.1 0x009F9C10 PC1.0 0x009E8590 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B750 XB1.2.1 ? PC1.2 0x00B3B750 PC1.1 0x00AFD26C PC1.0 0x00AE3C6C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sNotSupported("sNotSupported", "is not supported when");
// INIT PC1.2.1 0x009FCEC0 XB1.2.1 ? PC1.2 0x009FCBE0 PC1.1 0x009CEF20 PC1.0 0x009BF170 XB1.0 ?.
// DEST PC1.2.1 0x00A25280 XB1.2.1 ? PC1.2 0x00A24FA0 PC1.1 0x009F9C20 PC1.0 0x009E85A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B758 XB1.2.1 ? PC1.2 0x00B3B758 PC1.1 0x00AFD29C PC1.0 0x00AE3C9C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sTurnedOn("sTurnedOn", "is turned on");
// INIT PC1.2.1 0x009FCEE0 XB1.2.1 ? PC1.2 0x009FCC00 PC1.1 0x009CEF40 PC1.0 0x009BF190 XB1.0 ?.
// DEST PC1.2.1 0x00A25290 XB1.2.1 ? PC1.2 0x00A24FB0 PC1.1 0x009F9C30 PC1.0 0x009E85B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B760 XB1.2.1 ? PC1.2 0x00B3B760 PC1.1 0x00AFD1DC PC1.0 0x00AE3BDC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sAntiAliasing("sAntiAliasing", "Anti-aliasing");
// INIT PC1.2.1 0x009FCF00 XB1.2.1 ? PC1.2 0x009FCC20 PC1.1 0x009CEF60 PC1.0 0x009BF1B0 XB1.0 ?.
// DEST PC1.2.1 0x00A252A0 XB1.2.1 ? PC1.2 0x00A24FC0 PC1.1 0x009F9C40 PC1.0 0x009E85C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B768 XB1.2.1 ? PC1.2 0x00B3B768 PC1.1 0x00AFD220 PC1.0 0x00AE3C20 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sHDR("sHDR", "HDR");
// INIT PC1.2.1 0x009FCF20 XB1.2.1 ? PC1.2 0x009FCC40 PC1.1 0x009CEF80 PC1.0 0x009BF1D0 XB1.0 ?.
// DEST PC1.2.1 0x00A252B0 XB1.2.1 ? PC1.2 0x00A24FD0 PC1.1 0x009F9C50 PC1.0 0x009E85D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B770 XB1.2.1 ? PC1.2 0x00B3B770 PC1.1 0x00AFD228 PC1.0 0x00AE3C28 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sBloom("sBloom", "Bloom");
// GLOBAL PC1.2.1 0x00B09B18 XB1.2.1 ? PC1.2 0x00B09B18 PC1.1 0x00AF396C PC1.0 0x00ADB5E4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGrassEndDistance;
// GLOBAL PC1.2.1 0x00B09B10 XB1.2.1 ? PC1.2 0x00B09B10 PC1.1 0x00AF39B8 PC1.0 0x00ADB630 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGrassStartFadeDistance;
// GLOBAL PC1.2.1 0x00B09AE8 XB1.2.1 ? PC1.2 0x00B09AE8 PC1.1 0x00AF39D8 PC1.0 0x00ADB650 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisplayLODBuildings;
// GLOBAL PC1.2.1 0x00B09AF0 XB1.2.1 ? PC1.2 0x00B09AF0 PC1.1 0x00AF3A08 PC1.0 0x00ADB680 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisplayLODTrees;
// GLOBAL PC1.2.1 0x00B1480C XB1.2.1 ? PC1.2 0x00B1480C PC1.1 0x00AFD24C PC1.0 0x00AE3C4C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fTreeLODMax;
// GLOBAL PC1.2.1 0x00B14804 XB1.2.1 ? PC1.2 0x00B14804 PC1.1 0x00AFD254 PC1.0 0x00AE3C54 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fTreeLODMin;
// GLOBAL PC1.2.1 0x00B14824 XB1.2.1 ? PC1.2 0x00B14824 PC1.1 0x00AFD25C PC1.0 0x00AE3C5C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fActorLODMax;
// GLOBAL PC1.2.1 0x00B1481C XB1.2.1 ? PC1.2 0x00B1481C PC1.1 0x00AFD1F8 PC1.0 0x00AE3BF8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fActorLODMin;
// GLOBAL PC1.2.1 0x00B14894 XB1.2.1 ? PC1.2 0x00B14894 PC1.1 0x00AFD264 PC1.0 0x00AE3C64 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fSpecularStartMax;
// GLOBAL PC1.2.1 0x00B1488C XB1.2.1 ? PC1.2 0x00B1488C PC1.1 0x00AFD2DC PC1.0 0x00AE3CDC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fSpecularStartMin;
// GLOBAL PC1.2.1 0x00B147FC XB1.2.1 ? PC1.2 0x00B147FC PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fTreeLODDefault;
// GLOBAL PC1.2.1 0x00B14814 XB1.2.1 ? PC1.2 0x00B14814 PC1.1 0x00AFD2BC PC1.0 0x00AE3CBC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fActorLODDefault;
// GLOBAL PC1.2.1 0x00B1482C XB1.2.1 ? PC1.2 0x00B1482C PC1.1 0x00AFD294 PC1.0 0x00AE3C94 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fItemLODDefault;
// GLOBAL PC1.2.1 0x00B14844 XB1.2.1 ? PC1.2 0x00B14844 PC1.1 0x00AFD230 PC1.0 0x00AE3C30 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fObjectLODDefault;


extern NiTPointerMap<unsigned long, TallGrassShaderProperty::CachedGrass*> g_kCachedGrassMap;
extern NiTStringPointerMap<NiPointer<TallGrassShaderProperty::CachedGeometry> > g_kCachedGrassGeometryMap;
extern NiTPointerMap<unsigned int, NiPointer<DistantLODShaderProperty::CachedGeometry> > g_kCachedDistantLODGeometryMap;

// Frees the cached grass blocks at a cell coordinate.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C3AB0 XB1.2.1 0x826D5E08 PC1.2 0x007D24D0 PC1.1 0x00863330 PC1.0 0x00863200 XB1.0 ?.
void TallGrassShaderProperty::RemoveFromCell(SInt32 aiCellX, SInt32 aiCellY)
{
    NiTMapIterator position = g_kCachedGrassMap.GetFirstPos();
    TallGrassShaderProperty::CachedGrass* pgrass = 0;
    unsigned long key;
    if (g_kCachedGrassMap.GetCount() > 0 && position)
    {
        do
        {
            g_kCachedGrassMap.GetNext(position, key, pgrass);
            if (!pgrass)
                continue;
            NiTListItem<TallGrassGroup*>* pos = pgrass->pLowGrassGroupList.GetHeadPos();
            if (!pos)
                continue;
            do
            {
                NiTListItem<TallGrassGroup*>* pNode = pos;
                TallGrassGroup* pGroup = pgrass->pLowGrassGroupList.GetNext(pos);
                if (pGroup && aiCellX == pGroup->iCellCoord[0] && aiCellY == pGroup->iCellCoord[1])
                {
                    SInt32* plChunks = (SInt32*)pGroup->plTerrainChunkSeed;   // a UInt32 array (TallGrassGroup)
                    SInt32 iCount = pGroup->iInstanceCount;
                    for (SInt32 i = 0; i < iCount; i++)
                    {
                        long lChunk = plChunks[i];
                        NiTList<long>* pChunks = &pgrass->kTerrainChunkList;
                        NiTListItem<long>* pFound = pChunks->FindPos(lChunk);
                        if (pFound)
                            pChunks->RemovePos(pFound);
                    }
                    pgrass->pLowGrassGroupList.RemovePos(pNode);
                    delete pGroup;
                    g_uiGrassGeometryCount--;
                }
            } while (pos);
        } while (position);
    }
}

// Copy of a display setting string.

// Windowed mode size. Names unknown.

// Whether the renderer supports an antialiasing sample count.
// GLOBAL PC1.2.1 0x00B42154 XB1.2.1 ? PC1.2 0x00BA3554 PC1.1 0x00B007B0 PC1.0 0x00AE6AF8 XB1.0 ?. Name src: inferred
extern rhi::Instance* g_pkD3D9;
// Maps a Gamebryo pixel format to a D3DFORMAT.

// Applies the water resolution settings and drops the height and normal map targets.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00499EF0 XB1.2.1 ? PC1.2 0x00499D70 PC1.1 0x00492B40 PC1.0 0x00492E80 XB1.0 ?.
void TESWaterSystem::ToggleWaterResolution()
{
    WaterShaderHeightMap::bUseWaterHiRes = TESWaterSystem::bUseWaterHiRes.uValue.b;
    if (WaterShaderHeightMap::bUseWaterHiRes)
    {
        WaterShaderHeightMap::iGridResolution = 0x100;
        WaterShaderHeightMap::iLog2GridResolution = 8;
    }
    else
    {
        WaterShaderHeightMap::iGridResolution = 0x80;
        WaterShaderHeightMap::iLog2GridResolution = 7;
    }
    float fInv = 1.0f / WaterShaderHeightMap::iGridResolution;
    WaterShaderHeightMap::fInvResolution.r = fInv;
    WaterShaderHeightMap::fInvResolution.g = fInv;
    WaterShaderHeightMap::fInvResolution.b = fInv;
    WaterShaderHeightMap::fInvResolution.a = fInv;
    if (g_pkWaterShaderHeightMap)
    {
        g_pkWaterShaderHeightMap->FreeUpTextureMemory();
        g_pkWaterShaderHeightMap->InitializeUtilityBuffers();
    }
    if (spWaterHeightMapTexture)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spWaterHeightMapTexture);
    if (spWaterNormalMapTexture)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spWaterNormalMapTexture);
    spWaterHeightMapTexture = 0;
    spWaterNormalMapTexture = 0;
}

// FUNCTION PC1.2.1 0x00587C60 XB1.2.1 ? PC1.2 0x00587C30 PC1.1 0x0057B0F0 PC1.0 0x0057B2D0 XB1.0 ?.
VideoMenu::~VideoMenu()
{
#ifdef VIBLIVION
    delete pPage;
#endif
}

#ifdef VIBLIVION
extern SettingT<INISettingCollection> bShowFPS;
extern SettingT<INISettingCollection> iMaxFPS;
extern SettingT<INISettingCollection> iSceneScale;
extern SettingT<INISettingCollection> iMaxAnisotropy;
extern SettingT<INISettingCollection> uGridDistantCount;
extern SettingT<INISettingCollection> uGridDistantTreeRange;
extern SettingT<INISettingCollection> iMinGrassSize;
extern SettingT<INISettingCollection> bAdaptiveResolution;
extern SettingT<INISettingCollection> iUIScale;
extern SettingT<INISettingCollection> iSSAOStrength;
extern SettingT<INISettingCollection> iSSAORadius;
extern SettingT<INISettingCollection> iSSAOQuality;
extern SettingT<INISettingCollection> iContactShadowStrength;
extern SettingT<INISettingCollection> iHeightFogDensity;
extern SettingT<INISettingCollection> iPostAA;
extern SettingT<INISettingCollection> iSharpen;
extern SettingT<INISettingCollection> bColorGrading;
extern SettingT<INISettingCollection> iTonemap;
extern SettingT<INISettingCollection> iBloom;
extern SettingT<INISettingCollection> iVignette;
extern SettingT<INISettingCollection> iFilmGrain;
extern SettingT<INISettingCollection> iChromaticAberration;
extern SettingT<INISettingCollection> iDOF;
extern SettingT<INISettingCollection> iDOFAperture;
extern SettingT<INISettingCollection> bReplaceSLS;
extern SettingT<INISettingCollection> bReplaceLand;
extern SettingT<INISettingCollection> bReplaceParallax;
extern SettingT<INISettingCollection> bReplaceSkin;
extern SettingT<INISettingCollection> bReplaceVegetation;
extern SettingT<INISettingCollection> bReplaceWater;
extern SettingT<INISettingCollection> bShadowTwoSided;
extern SettingT<INISettingCollection> bOriginalOblivion;   // PlayerOptions.cpp
extern SettingT<INISettingCollection> iSunShadowQuality;
extern SettingT<INISettingCollection> iSunShadowDistance;
extern SettingT<INISettingCollection> iSunShadowSoftness;
extern SettingT<INISettingCollection> iPointShadowQuality;
extern SettingT<INISettingCollection> iSkyAmbientStrength;
extern SettingT<INISettingCollection> iSkyAmbientBounce;
extern SettingT<INISettingCollection> iSkyAmbientContrast;
extern SettingT<INISettingCollection> iVolumetricQuality;
extern SettingT<INISettingCollection> iVolumetricDensity;
extern SettingT<INISettingCollection> iVolumetricScattering;
extern SettingT<INISettingCollection> iVolumetricLocalLights;
extern SettingT<INISettingCollection> iSunShafts;
extern SettingT<INISettingCollection> iSSR;

// Renderer's protected settings, through VideoMenu's friendship (a nested class has its access).
struct VideoMenu::Access
{
    static SettingT<INISettingCollection>& iINIScreenWidth;
    static SettingT<INISettingCollection>& iINIScreenHeight;
    static SettingT<INISettingCollection>& iMultiSamples;
    static SettingT<INISettingCollection>& iPresentInterval;
    static SettingT<INISettingCollection>& bHighDynamicRange;
    static SettingT<INISettingCollection>& bUseBlurShader;
    static SettingT<INISettingCollection>& iShadowFilter;
    static SettingT<INISettingCollection>& bFullScreen;
    static float& fCurGamma;
};
SettingT<INISettingCollection>& VideoMenu::Access::iINIScreenWidth = Renderer::iINIScreenWidth;
SettingT<INISettingCollection>& VideoMenu::Access::iINIScreenHeight = Renderer::iINIScreenHeight;
SettingT<INISettingCollection>& VideoMenu::Access::iMultiSamples = Renderer::iMultiSamples;
SettingT<INISettingCollection>& VideoMenu::Access::iPresentInterval = Renderer::iPresentInterval;
SettingT<INISettingCollection>& VideoMenu::Access::bHighDynamicRange = Renderer::bHighDynamicRange;
SettingT<INISettingCollection>& VideoMenu::Access::bUseBlurShader = Renderer::bUseBlurShader;
SettingT<INISettingCollection>& VideoMenu::Access::iShadowFilter = Renderer::iShadowFilter;
SettingT<INISettingCollection>& VideoMenu::Access::bFullScreen = Renderer::bFullScreen;
float& VideoMenu::Access::fCurGamma = Renderer::fCurGamma;
typedef VideoMenu::Access RA;

// ---- The modern Video menu (openspec: video-settings-menu) ----------------------------------------------------------
// A SettingsPage (Oblivion/Interface/SettingsPage.h) of the video settings: this file only supplies the rows (values,
// side effects, rules, presets) and the menu's own needs (the display modes, Return). The retail file decides only
// whether a mod replaced the menu (VideoMenu::IsRetailFile).

namespace
{
enum VideoTab { TAB_DISPLAY, TAB_GRAPHICS, TAB_LIGHTING, TAB_EFFECTS, TAB_DETAIL, TAB_INTERFACE, TAB_COUNT };
const char* const kapTabNames[TAB_COUNT] = {"Display", "Graphics", "Lighting", "Effects", "Detail", "Interface"};
const char* const kapPresetNames[4] = {"Low", "Medium", "High", "Ultra"};

// ---- step tables ----
const SInt32 kaiFpsSteps[] = {0, 30, 40, 45, 60, 75, 90, 120, 144, 165, 240};
const SInt32 kaiScaleSteps[] = {50, 55, 60, 65, 70, 75, 80, 85, 90, 95, 100};
const SInt32 kaiUIScaleSteps[] = {75, 80, 85, 90, 95, 100, 105, 110, 115, 120, 125, 130, 135, 140, 145, 150};
const SInt32 kaiFovSteps[] = {55, 60, 65, 70, 75, 80, 85, 90, 95, 100, 105, 110};
const SInt32 kaiAnisoSteps[] = {0, 2, 4, 8, 16};
const SInt32 kaiLODSteps[] = {5, 10, 15, 20, 25};
const SInt32 kaiGrassSteps[] = {60, 80, 100, 140, 200};   // iMinGrassSize: smaller is denser
const char* const kapGrassNames[] = {"Ultra", "High", "Normal", "Medium", "Low"};
const SInt32 kaiShadowSteps[] = {256, 512, 1024, 2048};
const SInt32 kaiSSAOSteps[] = {0, 50, 100, 150, 200, 250, 300};
const SInt32 kaiSSAORadiusSteps[] = {16, 20, 24, 28, 32, 48, 64};
const SInt32 kaiQuarterSteps[] = {0, 25, 50, 75, 100};
const SInt32 kaiHalfSteps[] = {0, 50, 100, 150, 200};
const SInt32 kaiSunDistSteps[] = {4000, 6000, 8000, 12000, 16000};
const char* const kapSunDist[] = {"Short", "Medium", "Long", "Very Long", "Extreme"};
const SInt32 kaiSunSoftSteps[] = {0, 50, 100, 150, 200, 300};
const SInt32 kaiVolDensitySteps[] = {25, 50, 75, 100, 150, 200, 300};
const SInt32 kaiVolScatterSteps[] = {25, 50, 75, 100, 150, 200};
const SInt32 kaiVolLightSteps[] = {0, 50, 100, 200, 400};
const SInt32 kaiThree[] = {0, 1, 2};
const SInt32 kaiFour[] = {0, 1, 2, 3};
const char* const kapQuality4[] = {"Off", "Medium", "High", "Ultra"};
const char* const kapOffLowHigh[] = {"Off", "Low", "High"};
const char* const kapTexture[] = {"High", "Medium", "Low"};
const char* const kapWater[] = {"Normal", "High"};
const char* const kapWindow[] = {"Windowed", "Borderless"};
const char* const kapLighting[] = {"Off", "Bloom", "HDR"};
const char* const kapTonemap[] = {"Original", "ACES", "AgX"};
// Depth of field: Off, Subtle (eye aperture 300%), Strong (600%); an aperture of 450% or more reads as Strong.
const SInt32 kaiDofSteps[] = {0, 1, 2};
const char* const kapDof[] = {"Off", "Subtle", "Strong"};
const char* const kapBloom[] = {"Original", "Soft"};
#define N(a) ((SInt32)(sizeof(a) / sizeof(a[0])))

// The choices of the display rows, gathered when the menu opens.
struct ResEntry { UInt32 uiW, uiH; };   // 0x0: native
std::vector<ResEntry> s_kRes;
struct AAEntry { SInt32 iPost, iSamples; };
std::vector<AAEntry> s_kAA;

// Rows the rules refer to, set when the table is built.
SInt32 s_iRowAA = -1, s_iRowLighting = -1, s_iRowEnhanced = -1, s_iRowSunShadows = -1, s_iRowVolumetric = -1,
       s_iRowViewDistance = -1;

SInt32 Clamp(SInt32 aiValue, SInt32 aiMin, SInt32 aiMax)
{
    return aiValue < aiMin ? aiMin : aiValue > aiMax ? aiMax : aiValue;
}

SInt32 RoundF(float afValue)
{
    return (SInt32)(afValue >= 0.0f ? afValue + 0.5f : afValue - 0.5f);
}

bool Live()
{
    return !SettingsPage::Quiet();
}

// 0-100 between two ends; either end may be the larger (the gamma range runs from 1.4 down to 0.6).
SInt32 RangeToSlider(float afValue, float afMin, float afMax)
{
    return afMax != afMin ? Clamp(RoundF((afValue - afMin) / (afMax - afMin) * 100.0f), 0, 100) : 0;
}

float SliderToRange(SInt32 aiValue, float afMin, float afMax)
{
    return afMin + aiValue / 100.0f * (afMax - afMin);
}

// ---- display ----
SInt32 GetRes(const SettingRow&)
{
#ifndef __SWITCH__
    for (SInt32 i = 0; i < (SInt32)s_kRes.size(); i++)
        if (bNativeResolution.uValue.b ? !s_kRes[i].uiW
                                       : s_kRes[i].uiW == RA::iINIScreenWidth.uValue.u
                                             && s_kRes[i].uiH == RA::iINIScreenHeight.uValue.u)
            return i;
#endif
    return 0;
}
void SetRes(const SettingRow&, SInt32 aiValue)
{
#ifndef __SWITCH__
    if (aiValue < 0 || aiValue >= (SInt32)s_kRes.size())
        return;
    const ResEntry& kRes = s_kRes[aiValue];
    bNativeResolution.uValue.b = !kRes.uiW;   // native follows the window; a size keeps iSize
    if (kRes.uiW)
        Renderer::SetNewResolution(kRes.uiW, kRes.uiH);
#endif
}
SInt32 CountRes() { return s_kRes.empty() ? 1 : (SInt32)s_kRes.size(); }
void TextRes(const SettingRow&, SInt32 aiValue, char* apText, size_t auiSize)
{
    if (aiValue < 0 || aiValue >= (SInt32)s_kRes.size() || !s_kRes[aiValue].uiW)
        snprintf(apText, auiSize, "Native");
    else
        snprintf(apText, auiSize, "%ux%u", s_kRes[aiValue].uiW, s_kRes[aiValue].uiH);
}

SInt32 GetWindow(const SettingRow&) { return Renderer::QFullScreen() ? 1 : 0; }
void SetWindow(const SettingRow&, SInt32 aiValue)
{
#ifndef __SWITCH__
    RA::bFullScreen.uValue.b = aiValue != 0;
#endif
}

bool IsMSAA(SInt32 aiIndex)
{
    return aiIndex >= 0 && aiIndex < (SInt32)s_kAA.size() && s_kAA[aiIndex].iSamples > 0;
}
SInt32 GetAA(const SettingRow&)
{
    SInt32 iSamples = RA::iMultiSamples.uValue.i > 1 ? RA::iMultiSamples.uValue.i : 0;
    for (SInt32 i = 0; i < (SInt32)s_kAA.size(); i++)
        if (iSamples ? s_kAA[i].iSamples == iSamples : !s_kAA[i].iSamples && s_kAA[i].iPost == iPostAA.uValue.i)
            return i;
    return 0;
}
void SetAA(const SettingRow&, SInt32 aiValue)
{
    if (aiValue < 0 || aiValue >= (SInt32)s_kAA.size())
        return;
    SetMultiSamples(s_kAA[aiValue].iSamples);
    iPostAA.uValue.i = s_kAA[aiValue].iPost;
}
// Off, FXAA and SMAA switch live; a step to or from multisampling rebuilds the targets, so it waits for Apply.
bool AANeedsApply(SInt32 aiFrom, SInt32 aiTo) { return IsMSAA(aiFrom) || IsMSAA(aiTo); }
SInt32 CountAA() { return s_kAA.empty() ? 1 : (SInt32)s_kAA.size(); }
void TextAA(const SettingRow&, SInt32 aiValue, char* apText, size_t auiSize)
{
    if (aiValue < 0 || aiValue >= (SInt32)s_kAA.size())
        snprintf(apText, auiSize, "Off");
    else if (s_kAA[aiValue].iSamples)
        snprintf(apText, auiSize, "MSAA %dx", (int)s_kAA[aiValue].iSamples);
    else
        snprintf(apText, auiSize, "%s", s_kAA[aiValue].iPost == 2 ? "SMAA" : s_kAA[aiValue].iPost == 1 ? "FXAA" : "Off");
}

SInt32 GetVSync(const SettingRow&) { return RA::iPresentInterval.uValue.u ? 1 : 0; }
void SetVSync(const SettingRow&, SInt32 aiValue)
{
    RA::iPresentInterval.uValue.u = aiValue ? 1 : 0;
    if (Live())
        rhi::SetVSync(aiValue ? 1 : 0);   // the swapchain is recreated at the next Present
}

SInt32 GetScale(const SettingRow&) { return FpsUnlock::ClampSceneScale(iSceneScale.uValue.i); }
void SetScale(const SettingRow&, SInt32 aiValue)
{
    SInt32 iOld = FpsUnlock::ClampSceneScale(iSceneScale.uValue.i);
    iSceneScale.uValue.i = aiValue;
    if (FpsUnlock::ClampSceneScale(aiValue) != iOld && Live())
        FpsUnlock::FreeSceneTarget(iOld);
}

SInt32 GetFOV(const SettingRow&) { return RoundF(SceneGraph::fDefaultFOV.uValue.f); }
void SetFOV(const SettingRow&, SInt32 aiValue) { SceneGraph::fDefaultFOV.uValue.f = (float)aiValue; }

SInt32 GetGamma(const SettingRow&) { return RangeToSlider(RA::fCurGamma, fGammaMin.uValue.f, fGammaMax.uValue.f); }
void SetGamma(const SettingRow&, SInt32 aiValue)
{
    float fGamma = SliderToRange(aiValue, fGammaMin.uValue.f, fGammaMax.uValue.f);
    if (fGamma > 0.0f && Live())
        SetRendererGamma(fGamma);   // the live preview the retail menu ran in DoIdle; Main sends it to the display
}
const char* NoGamma(const SettingsPage&)
{
    return Renderer::bGammaSupport ? 0 : "This display does not support gamma changes.";
}

SInt32 GetUIScale(const SettingRow&) { return RoundF(InterfaceManager::QUIScale() * 100.0f); }
void SetUIScale(const SettingRow&, SInt32 aiValue)
{
    // Live: the canvas shrinks or grows at once; past the size the largest menus fit, the scale holds.
    float fBefore = InterfaceManager::QUIScale();
    SInt32 iBefore = iUIScale.uValue.i;
    iUIScale.uValue.i = aiValue;
    if (InterfaceManager::QUIScale() == fBefore)
        iUIScale.uValue.i = iBefore;
    else if (Live())
        if (InterfaceManager* pInterface = InterfaceManager::Instance(false, false))
            pInterface->UpdateScreenShape(0, 0);
}

// ---- graphics ----
SInt32 GetLighting(const SettingRow&)
{
    return Renderer::GetHighDynamicRange() ? 2 : Renderer::GetUseBlurShader() ? 1 : 0;
}
void SetLighting(const SettingRow&, SInt32 aiValue)
{
    // One mode: the old HDR and Bloom buttons, never both on.
    bool bHDR = aiValue == 2 && VideoMenu::CanUseHDR();
    RA::bHighDynamicRange.uValue.b = bHDR;
    RA::bUseBlurShader.uValue.b = !bHDR && aiValue >= 1;
}

SInt32 GetTexture(const SettingRow&) { return Clamp(Renderer::iTexMipMapSkip.uValue.i, 0, 2); }
void SetTexture(const SettingRow&, SInt32 aiValue)
{
    Renderer::iTexMipMapSkip.uValue.i = aiValue;   // Main::ApplyVideoSettings reloads the textures
}

SInt32 GetAniso(const SettingRow&) { return iMaxAnisotropy.uValue.i > 1 ? iMaxAnisotropy.uValue.i : 0; }
void SetAniso(const SettingRow&, SInt32 aiValue)
{
    iMaxAnisotropy.uValue.i = aiValue;
    if (Live())
        rhi::SetAnisotropy(aiValue);
}

// ---- lighting ----
SInt32 GetEnhanced(const SettingRow&) { return bReplaceSLS.uValue.b && bReplaceLand.uValue.b ? 1 : 0; }
void SetEnhanced(const SettingRow&, SInt32 aiValue)
{
    // The port's lighting shader families: world (SLS), terrain, parallax walls, skin and hair, vegetation.
    bReplaceSLS.uValue.b = aiValue != 0;
    bReplaceLand.uValue.b = aiValue != 0;
    bReplaceParallax.uValue.b = aiValue != 0;
    bReplaceSkin.uValue.b = aiValue != 0;
    bReplaceVegetation.uValue.b = aiValue != 0;
}

SInt32 GetShadowFilter(const SettingRow&) { return Clamp(RA::iShadowFilter.uValue.i, 0, 2); }
void SetShadowFilterRow(const SettingRow&, SInt32 aiValue)
{
    RA::iShadowFilter.uValue.i = aiValue;
    if (Live())
        SetShadowFilter(aiValue);
}

SInt32 GetCanopy(const SettingRow&) { return Renderer::QDoCanopyShadowPass() ? 1 : 0; }
void SetCanopy(const SettingRow&, SInt32 aiValue)
{
    Renderer::SetDoCanopyShadowPass(aiValue != 0);
    if (!Live() || !tes)
        return;
    if (aiValue)
    {
        tes->GetGridCellA()->RecreateCanopyShadowMaskTexture();
        BSShaderManager::iEnabledPasses |= 0x20;
    }
    else
    {
        SetGlobalCanopyShadowMaskTexture(0);
        tes->GetGridCellA()->ClearCanopyShadowMaskTexture();
        BSShaderManager::iEnabledPasses &= ~0x20;
    }
}

SInt32 GetShadowsInt(const SettingRow&) { return Renderer::iActorShadowCountInt.uValue.i; }
void SetShadowsInt(const SettingRow&, SInt32 aiValue) { Renderer::iActorShadowCountInt.uValue.i = aiValue; }
SInt32 GetShadowsExt(const SettingRow&) { return Renderer::iActorShadowCountExt.uValue.i; }
void SetShadowsExt(const SettingRow&, SInt32 aiValue) { Renderer::iActorShadowCountExt.uValue.i = aiValue; }
SInt32 GetShadowMap(const SettingRow&) { return (SInt32)Renderer::iShadowMapResolution.uValue.u; }
void SetShadowMap(const SettingRow&, SInt32 aiValue) { Renderer::iShadowMapResolution.uValue.u = (UInt32)aiValue; }

// The AO row's strength; the preset also chooses its quality (an F10-only setting) in OnPreset.
SInt32 GetAO(const SettingRow&) { return iSSAOStrength.uValue.i > 0 ? iSSAOStrength.uValue.i : 0; }
void SetAO(const SettingRow&, SInt32 aiValue) { iSSAOStrength.uValue.i = aiValue; }

SInt32 GetSpecular(const SettingRow&)
{
    return RangeToSlider(BSShaderManager::fSpecularLODStartFade, fSpecularStartMin.uValue.f, fSpecularStartMax.uValue.f);
}
void SetSpecular(const SettingRow&, SInt32 aiValue)
{
    Renderer::SetSpecularStart(SliderToRange(aiValue, fSpecularStartMin.uValue.f, fSpecularStartMax.uValue.f));
}

// ---- effects ----
SInt32 GetWater(const SettingRow&) { return TESWaterSystem::bUseWaterHiRes.uValue.b ? 1 : 0; }
void SetWater(const SettingRow&, SInt32 aiValue)
{
    TESWaterSystem::bUseWaterHiRes.uValue.b = aiValue != 0;
    if (Live() && tes && tes->GetWaterSystem())
        tes->GetWaterSystem()->ToggleWaterResolution();
}

SInt32 GetWindowReflections(const SettingRow&) { return BSShaderManager::bDynamicWindowReflections ? 1 : 0; }
void SetWindowReflections(const SettingRow&, SInt32 aiValue)
{
    BSShaderManager::bDynamicWindowReflections = aiValue != 0;
    Renderer::bDynamicWindowReflections.uValue.b = aiValue != 0;
}

SInt32 GetBlood(const SettingRow&)
{
    return TESObjectCELL::fDecalLifetime.uValue.f > 0.0f ? (Renderer::bDecalsOnSkinnedGeometry.uValue.b ? 2 : 1) : 0;
}
void SetBlood(const SettingRow&, SInt32 aiValue)
{
    TESObjectCELL::fDecalLifetime.uValue.f = aiValue ? 10.0f : 0.0f;
    Renderer::bDecalsOnSkinnedGeometry.uValue.b = aiValue == 2;
}
SInt32 GetDof(const SettingRow&)
{
    return iDOF.uValue.i == 0 ? 0 : iDOFAperture.uValue.i >= 450 ? 2 : 1;
}
void SetDof(const SettingRow&, SInt32 aiValue)
{
    iDOF.uValue.i = aiValue ? 1 : 0;
    if (aiValue)
        iDOFAperture.uValue.i = aiValue == 2 ? 600 : 300;
}

// ---- detail ----
SInt32 GetViewDistance(const SettingRow&) { return Clamp(RoundF(SceneGraph::fNoLODFarDistancePct.uValue.f * 100.0f), 0, 100); }
void SetViewDistance(const SettingRow&, SInt32 aiValue)
{
    SceneGraph::fNoLODFarDistancePct.uValue.f = aiValue / 100.0f;
    // Distant land only at the full view distance, as the retail menu forced it off in DoIdle.
    if (aiValue < 100 && BSShaderManager::bDisplayLODLand)
        bDisplayLODLandINI.uValue.b = BSShaderManager::bDisplayLODLand = 0;
}

SInt32 GetDistantLand(const SettingRow&) { return BSShaderManager::bDisplayLODLand ? 1 : 0; }
void SetDistantLand(const SettingRow&, SInt32 aiValue)
{
    bDisplayLODLandINI.uValue.b = BSShaderManager::bDisplayLODLand = aiValue != 0;
    if (aiValue)
        SceneGraph::fNoLODFarDistancePct.uValue.f = 1.0f;   // ValidateLOD(true): the view distance at its end
}

SInt32 GetLODRange(const SettingRow&) { return (SInt32)uGridDistantCount.uValue.u; }
void SetLODRange(const SettingRow&, SInt32 aiValue)
{
    // Trees reach 3/5 of the grid, the retail 25/15 ratio.
    uGridDistantCount.uValue.u = (UInt32)aiValue;
    uGridDistantTreeRange.uValue.u = (UInt32)aiValue * 3 / 5;
}

SInt32 GetTreeFade(const SettingRow&) { return RangeToSlider(NiBSLODNode::fLODMultTrees.uValue.f, fTreeLODMin.uValue.f, fTreeLODMax.uValue.f); }
void SetTreeFade(const SettingRow&, SInt32 aiValue)
{
    NiBSLODNode::fLODMultTrees.uValue.f = SliderToRange(aiValue, fTreeLODMin.uValue.f, fTreeLODMax.uValue.f);
    if (Live())
        BSTreeManager::ResetTreeLODLimits();
}
SInt32 GetActorFade(const SettingRow&) { return RangeToSlider(NiBSLODNode::fLODFadeOutMultActors.uValue.f, fActorLODMin.uValue.f, fActorLODMax.uValue.f); }
void SetActorFade(const SettingRow&, SInt32 aiValue)
{
    NiBSLODNode::fLODFadeOutMultActors.uValue.f = SliderToRange(aiValue, fActorLODMin.uValue.f, fActorLODMax.uValue.f);
}
float ItemFadeOf(SInt32 aiValue) { return SliderToRange(aiValue, fItemLODMin.uValue.f, fItemLODMax.uValue.f); }
float ObjectFadeOf(SInt32 aiValue) { return SliderToRange(aiValue, fObjectLODMin.uValue.f, fObjectLODMax.uValue.f); }
SInt32 GetItemFade(const SettingRow&) { return RangeToSlider(NiBSLODNode::fLODFadeOutMultItems.uValue.f, fItemLODMin.uValue.f, fItemLODMax.uValue.f); }
SInt32 GetObjectFade(const SettingRow&) { return RangeToSlider(NiBSLODNode::fLODFadeOutMultObjects.uValue.f, fObjectLODMin.uValue.f, fObjectLODMax.uValue.f); }
void SetItemFade(const SettingRow&, SInt32 aiValue)
{
    NiBSLODNode::fLODFadeOutMultItems.uValue.f = ItemFadeOf(aiValue);
    // Items never fade later than objects: the object fade follows (the retail cross-clamp in DoIdle).
    if (ItemFadeOf(aiValue) > NiBSLODNode::fLODFadeOutMultObjects.uValue.f)
        NiBSLODNode::fLODFadeOutMultObjects.uValue.f = ItemFadeOf(aiValue);
}
void SetObjectFade(const SettingRow&, SInt32 aiValue)
{
    NiBSLODNode::fLODFadeOutMultObjects.uValue.f = ObjectFadeOf(aiValue);
    if (NiBSLODNode::fLODFadeOutMultItems.uValue.f > ObjectFadeOf(aiValue))
        NiBSLODNode::fLODFadeOutMultItems.uValue.f = ObjectFadeOf(aiValue);
}

SInt32 GetGrassDistance(const SettingRow&) { return RangeToSlider(fGrassEndDistance.uValue.f, 400.0f, 8000.0f); }
void SetGrassDistance(const SettingRow&, SInt32 aiValue)
{
    fGrassEndDistance.uValue.f = aiValue / 100.0f * 7600.0f + 400.0f;
    if (fGrassEndDistance.uValue.f <= 400.5f)
    {
        fGrassStartFadeDistance.uValue.f = fGrassEndDistance.uValue.f = 0.0f;
        if (Live())
            TallGrassShaderProperty::RemoveAllGrass();
    }
    else
    {
        fGrassStartFadeDistance.uValue.f = fGrassEndDistance.uValue.f - 1000.0f;
        if (fGrassStartFadeDistance.uValue.f < 0.0f)
            fGrassStartFadeDistance.uValue.f = 0.0f;
    }
}

// ---- rules ----
const char* NoMSAA(const SettingsPage& akPage)
{
    return IsMSAA(akPage.Value(s_iRowAA)) ? "Does not work with MSAA anti-aliasing. Choose FXAA or SMAA to use it." : 0;
}
const char* NeedsHDR(const SettingsPage& akPage)
{
    return akPage.Value(s_iRowLighting) != 2 ? "Requires the HDR Lighting Mode." : 0;
}
const char* NeedsEnhanced(const SettingsPage& akPage)
{
    return akPage.Value(s_iRowEnhanced) ? 0 : "Requires Enhanced Lighting.";
}
const char* NeedsShaderModel3(const SettingsPage&)
{
    return BSShaderManager::eShaderLevel < 5 ? "Not supported by this renderer." : 0;
}
const char* VolumetricRule(const SettingsPage& akPage)
{
    if (const char* pReason = NoMSAA(akPage))
        return pReason;
    return akPage.IsOn(s_iRowSunShadows) ? 0 : "Requires Sun Shadows.";
}
const char* SunShaftRule(const SettingsPage& akPage)
{
    return akPage.IsOn(s_iRowVolumetric) ? "Volumetric Lighting replaces sun shafts while it is on." : 0;
}
const char* ReplacedBySunShadows(const SettingsPage& akPage)
{
    return akPage.IsOn(s_iRowSunShadows) ? "Sun Shadows replace these shadows outdoors while they are on." : 0;
}
const char* LocalLightsRule(const SettingsPage& akPage)
{
    return akPage.Value(s_iRowVolumetric) >= 3 ? 0 : "Requires Volumetric Lighting at Ultra.";
}
const char* DistantLandRule(const SettingsPage& akPage)
{
    return akPage.Value(s_iRowViewDistance) < 100 ? "Requires View Distance at its maximum." : 0;
}

// Original Oblivion greys the preset row and every row of a registered feature (openspec: player-options): a row bound
// to a member setting, or the row named like a feature (rows with their own getter, such as Enhanced Lighting).
const char* ForcedRow(const SettingsPage& akPage, SInt32 aiRow)
{
    if (!PlayerOptions::OriginalOn())
        return 0;
    if (aiRow < 0)
        return PlayerOptions::kpForcedReason;
    const SettingRow& kRow = akPage.Row(aiRow);
    if (kRow.uiFlags & SRF_PINNED)
        return 0;
    if (kRow.pSetting && PlayerOptions::IsMember(kRow.pSetting))
        return PlayerOptions::kpForcedReason;
    for (UInt32 i = 0; i < PlayerOptions::Count(); i++)
        if (!strcmp(PlayerOptions::Get(i).pLabel, kRow.pLabel))
            return PlayerOptions::kpForcedReason;
    return 0;
}

bool s_bGameFeelNext;   // the next Create builds the Game Feel page

const char* const kpOriginalHelp = "Plays the game as the original: every feature this port adds, in the Video menu "
    "and on the Game Feel page, is off while it is on. Your own choices stay stored and come back when you turn it off. "
    "The port's bug fixes stay on.";

// ---- the table ----
void BuildRows(SettingsPage& p)
{
    typedef SettingRow R;

    // Above the preset row on every tab.
    p.Add(R(TAB_DISPLAY, "Original Oblivion", kpOriginalHelp).Bool(&bOriginalOblivion).Flags(SRF_PINNED));

    // Display
    p.Add(R(TAB_DISPLAY, "Resolution", "The size the game renders at. Native follows the window or the screen. A new "
        "resolution waits for Apply and is kept only when confirmed.").Section("Screen").Fn(GetRes, SetRes)
        .Dynamic(CountRes, TextRes).Pending().Flags(SRF_DESKTOP));
    p.Add(R(TAB_DISPLAY, "Window Mode", "Windowed, or borderless fullscreen at the desktop size. Waits for Apply and is "
        "kept only when confirmed.").Fn(GetWindow, SetWindow).Steps(kaiThree, 2).Names(kapWindow).Default(1).Pending()
        .Flags(SRF_DESKTOP));
    p.Add(R(TAB_DISPLAY, "VSync", "Waits for the display before showing each frame: no tearing, at most the display's "
        "refresh rate.").Fn(GetVSync, SetVSync).OnOff().Default(1).Flags(SRF_DESKTOP));
    p.Add(R(TAB_DISPLAY, "Frame Limit", "The highest frame rate the game runs at. Off leaves it to VSync.")
        .Int(&iMaxFPS).Steps(kaiFpsSteps, N(kaiFpsSteps)).Format(SVF_NUMBER_OFF));
    p.Add(R(TAB_DISPLAY, "Resolution Scale", "Renders the world at a share of the resolution and scales it up; the "
        "interface stays sharp. Lower is faster.").Section("Performance").Fn(GetScale, SetScale)
        .Steps(kaiScaleSteps, N(kaiScaleSteps)).Format(SVF_PERCENT).Default(100));
    p.Child(R(TAB_DISPLAY, "Adaptive Resolution", "Lowers the scale on its own when frames take too long, and raises "
        "it again up to Resolution Scale.").Bool(&bAdaptiveResolution));
    p.Add(R(TAB_DISPLAY, "Field of View", "How wide the camera sees, in degrees.").Section("View").Fn(GetFOV, SetFOV)
        .Steps(kaiFovSteps, N(kaiFovSteps)).Default(75));
    p.Add(R(TAB_DISPLAY, "Brightness", "The display gamma. Move it until the dark parts of the scene are just "
        "visible.").Fn(GetGamma, SetGamma).Slider(0, 100, 5).Rule(NoGamma).Default(50));

    // Graphics
    s_iRowAA = p.Add(R(TAB_GRAPHICS, "Anti-Aliasing", "Smooths jagged edges. FXAA is the cheapest, SMAA is sharper. "
        "MSAA waits for Apply, is kept only when confirmed, and turns off the depth effects.").Section("Image")
        .Fn(GetAA, SetAA).Dynamic(CountAA, TextAA).Preset(1, 2, 2, 2).Default(2).Pending(AANeedsApply));
    p.Add(R(TAB_GRAPHICS, "Sharpening", "Restores detail the anti-aliasing and Resolution Scale soften.").Int(&iSharpen)
        .Steps(kaiQuarterSteps, N(kaiQuarterSteps)).Format(SVF_PERCENT_OFF).Preset(50, 25, 25, 25));
    p.Add(R(TAB_GRAPHICS, "Anisotropy", "Keeps ground and walls sharp at a glancing angle.").Fn(GetAniso, SetAniso)
        .Steps(kaiAnisoSteps, N(kaiAnisoSteps)).Format(SVF_TIMES_OFF).Preset(4, 8, 16, 16).Default(16));
    p.Add(R(TAB_GRAPHICS, "Texture Size", "The resolution textures load at. Lower saves video memory.")
        .Fn(GetTexture, SetTexture).Steps(kaiThree, 3).Names(kapTexture).Preset(1, 0, 0, 0).Flags(SRF_INVERT));
    s_iRowLighting = p.Add(R(TAB_GRAPHICS, "Lighting Mode", "HDR adapts to bright and dark scenes and allows "
        "tonemapping. Bloom is the game's soft glow without HDR.").Section("Lighting").Fn(GetLighting, SetLighting)
        .Steps(kaiThree, 3).Names(kapLighting).Preset(2, 2, 2, 2).Default(2));
    p.Child(R(TAB_GRAPHICS, "Tonemapping", "How HDR brightness maps to the screen: the game's own curve, or the filmic "
        "ACES and AgX curves.").Int(&iTonemap).Steps(kaiThree, 3).Names(kapTonemap).Rule(NeedsHDR).Preset(0, 0, 0, 0));
    p.Child(R(TAB_GRAPHICS, "Bloom Style", "The glow around bright light in HDR: the game's blur, or a softer, wider "
        "glow.").Int(&iBloom).Steps(kaiThree, 2).Names(kapBloom).Rule(NeedsHDR).Preset(0, 1, 1, 1));
    p.Add(R(TAB_GRAPHICS, "Color Grading", "Applies the contrast, saturation and color settings from the F10 overlay.")
        .Bool(&bColorGrading).Preset(0, 1, 1, 1));

    // Lighting
    s_iRowEnhanced = p.Add(R(TAB_LIGHTING, "Enhanced Lighting", "The port's lighting shaders for the world and the "
        "terrain. Sun Shadows and Sky Ambient need them.").Section("Shadows").Fn(GetEnhanced, SetEnhanced).OnOff()
        .Preset(0, 1, 1, 1).Default(1));
    s_iRowSunShadows = p.Add(R(TAB_LIGHTING, "Sun Shadows", "Shadows from the sun for everything outdoors in daylight, "
        "in place of the original actor and canopy shadows.").Int(&iSunShadowQuality).Steps(kaiFour, 4)
        .Names(kapQuality4).Rule(NeedsEnhanced).Preset(0, 1, 2, 3));
    p.Child(R(TAB_LIGHTING, "Range", "How far from the camera the sun shadows reach: Short 4000, Medium 6000, Long "
        "8000, Very Long 12000 and Extreme 16000 world units.")
        .Int(&iSunShadowDistance).Steps(kaiSunDistSteps, N(kaiSunDistSteps)).Names(kapSunDist)
        .Preset(8000, 8000, 8000, 8000)
        .Default(8000).Flags(SRF_NEEDS_PARENT));
    p.Child(R(TAB_LIGHTING, "Softness", "The blur of the sun shadows' edges.").Int(&iSunShadowSoftness)
        .Steps(kaiSunSoftSteps, N(kaiSunSoftSteps)).Format(SVF_PERCENT).Preset(100, 100, 100, 100).Default(100)
        .Flags(SRF_NEEDS_PARENT));
    p.Add(R(TAB_LIGHTING, "Point-Light Shadows", "Shadows from the nearest torches, lanterns and fires (4, 8 or 12 "
        "lights), indoors and out, in place of the original actor shadows.").Int(&iPointShadowQuality)
        .Steps(kaiFour, 4).Names(kapQuality4).Rule(NeedsEnhanced).Preset(0, 1, 2, 3).Default(2));
    p.Add(R(TAB_LIGHTING, "Contact Shadows", "Small shadows where objects touch, traced on screen toward the sun.")
        .Int(&iContactShadowStrength).Steps(kaiQuarterSteps, N(kaiQuarterSteps)).Format(SVF_PERCENT_OFF).Rule(NoMSAA)
        .Preset(0, 50, 100, 100));
    p.Add(R(TAB_LIGHTING, "Shadow Map Resolution", "The detail of the original actor shadows.")
        .Fn(GetShadowMap, SetShadowMap).Steps(kaiShadowSteps, N(kaiShadowSteps)).Preset(512, 1024, 2048, 2048)
        .Default(1024));
    p.Add(R(TAB_LIGHTING, "Interior Shadows", "How many actors cast shadows indoors.").Fn(GetShadowsInt, SetShadowsInt)
        .Slider(0, 10, 1).Format(SVF_NUMBER).Preset(2, 4, 6, 10).Default(4));
    p.Add(R(TAB_LIGHTING, "Exterior Shadows", "How many actors cast shadows outdoors.").Fn(GetShadowsExt, SetShadowsExt)
        .Slider(0, 10, 1).Format(SVF_NUMBER).Rule(ReplacedBySunShadows).Preset(1, 2, 4, 10).Default(2));
    p.Add(R(TAB_LIGHTING, "Two-Sided Shadows", "Shadow casters draw both faces, so thin walls, roofs and leaves cast "
        "solid shadows. The original renderer draws one face, and light leaks through some walls.")
        .Bool(&bShadowTwoSided).Preset(1, 1, 1, 1).Default(1));
    p.Add(R(TAB_LIGHTING, "Self Shadows", "Actors shadow themselves.").Bool(&Renderer::bActorSelfShadowing)
        .Preset(0, 0, 1, 1));
    p.Add(R(TAB_LIGHTING, "Grass Shadows", "Grass receives shadows.").Bool(&Renderer::bShadowsOnGrass)
        .Rule(NeedsShaderModel3).Preset(0, 0, 0, 1));
    p.Add(R(TAB_LIGHTING, "Canopy Shadows", "Trees cast soft shadows on the ground below them.").Fn(GetCanopy, SetCanopy)
        .OnOff().Rule(ReplacedBySunShadows).Preset(1, 1, 1, 1).Default(1));
    p.Add(R(TAB_LIGHTING, "Shadow Filter", "Softens the edges of the original shadows.")
        .Fn(GetShadowFilter, SetShadowFilterRow).Steps(kaiThree, 3).Names(kapOffLowHigh).Rule(NeedsShaderModel3)
        .Preset(1, 2, 2, 2));
    p.Add(R(TAB_LIGHTING, "Ambient Occlusion", "Darkens creases, corners and the ground under objects.")
        .Section("Ambient").Fn(GetAO, SetAO).Steps(kaiSSAOSteps, N(kaiSSAOSteps)).Format(SVF_PERCENT_OFF).Rule(NoMSAA)
        .Preset(200, 200, 200, 200).Default(200));
    p.Child(R(TAB_LIGHTING, "Radius", "How far the occlusion reaches, in world units.").Int(&iSSAORadius)
        .Steps(kaiSSAORadiusSteps, N(kaiSSAORadiusSteps)).Preset(28, 28, 28, 28).Default(28).Flags(SRF_NEEDS_PARENT));
    p.Add(R(TAB_LIGHTING, "Sky Ambient", "Ambient light that depends on which way a surface faces: the sky above, the "
        "ground below.").Int(&iSkyAmbientStrength).Steps(kaiQuarterSteps, N(kaiQuarterSteps)).Format(SVF_PERCENT_OFF)
        .Rule(NeedsEnhanced).Preset(0, 50, 50, 50).Default(50));
    p.Child(R(TAB_LIGHTING, "Ground Bounce", "Light from the sunlit ground on faces turned down.")
        .Int(&iSkyAmbientBounce).Steps(kaiQuarterSteps, N(kaiQuarterSteps)).Format(SVF_PERCENT).Preset(50, 50, 50, 50)
        .Default(50).Flags(SRF_NEEDS_PARENT));
    p.Child(R(TAB_LIGHTING, "Contrast", "How much darker faces turned from the sky get.").Int(&iSkyAmbientContrast)
        .Steps(kaiQuarterSteps, N(kaiQuarterSteps)).Format(SVF_PERCENT).Preset(50, 50, 50, 50).Default(50)
        .Flags(SRF_NEEDS_PARENT));
    p.Add(R(TAB_LIGHTING, "Specular Distance", "How far away shiny surfaces still show highlights.")
        .Fn(GetSpecular, SetSpecular).Slider(0, 100, 5).Preset(30, 50, 75, 100).Default(50));

    // Effects
    s_iRowVolumetric = p.Add(R(TAB_EFFECTS, "Volumetric Lighting", "Light scattered in the air: sunbeams through trees "
        "and windows, haze in the distance. Replaces the height fog and the sun shafts.").Section("Atmosphere")
        .Int(&iVolumetricQuality).Steps(kaiFour, 4).Names(kapQuality4).Rule(VolumetricRule).Preset(0, 0, 2, 3));
    p.Child(R(TAB_EFFECTS, "Density", "How thick the air is.").Int(&iVolumetricDensity)
        .Steps(kaiVolDensitySteps, N(kaiVolDensitySteps)).Format(SVF_PERCENT).Preset(100, 100, 100, 100).Default(100)
        .Flags(SRF_NEEDS_PARENT));
    p.Child(R(TAB_EFFECTS, "Scattering", "How brightly the air catches the light.").Int(&iVolumetricScattering)
        .Steps(kaiVolScatterSteps, N(kaiVolScatterSteps)).Format(SVF_PERCENT).Preset(100, 100, 100, 100).Default(100)
        .Flags(SRF_NEEDS_PARENT));
    p.Child(R(TAB_EFFECTS, "Local Lights", "Torches and lamps light the air too.").Int(&iVolumetricLocalLights)
        .Steps(kaiVolLightSteps, N(kaiVolLightSteps)).Format(SVF_PERCENT_OFF).Rule(LocalLightsRule)
        .Preset(100, 100, 100, 100).Default(100).Flags(SRF_NEEDS_PARENT));
    p.Add(R(TAB_EFFECTS, "Sun Shafts", "Rays of light from the sun, drawn on screen: a cheaper look than Volumetric "
        "Lighting.").Int(&iSunShafts).Steps(kaiHalfSteps, N(kaiHalfSteps)).Format(SVF_PERCENT_OFF).Rule(SunShaftRule)
        .Preset(0, 100, 0, 0));
    p.Add(R(TAB_EFFECTS, "Height Fog", "Fog that thickens toward the ground, strongest around dawn.")
        .Int(&iHeightFogDensity).Steps(kaiHalfSteps, N(kaiHalfSteps)).Format(SVF_PERCENT_OFF).Rule(NoMSAA)
        .Preset(100, 100, 100, 100));
    p.Add(R(TAB_EFFECTS, "Enhanced Water", "The port's water shader: layered waves, glints and foam at the shore. The "
        "style and its fine values are in the F10 overlay.").Section("Water").Bool(&bReplaceWater)
        .Preset(1, 1, 1, 1).Default(1));
    p.Add(R(TAB_EFFECTS, "Water Detail", "The resolution of the water's ripples.")
        .Fn(GetWater, SetWater).Steps(kaiThree, 2).Names(kapWater).Preset(0, 1, 1, 1));
    p.Add(R(TAB_EFFECTS, "Water Reflections", "The world reflects in the water.")
        .Bool(&TESWaterSystem::bUseWaterReflections).Preset(1, 1, 1, 1).Default(1));
    p.Add(R(TAB_EFFECTS, "Water Displacement", "Ripples where things move through the water.")
        .Bool(&TESWaterSystem::bUseWaterDisplacements).Preset(0, 1, 1, 1).Default(1));
    p.Add(R(TAB_EFFECTS, "Screen-Space Reflections", "Adds what is on screen to the water's reflection, in place where "
        "it lines up.").Int(&iSSR).Steps(kaiHalfSteps, N(kaiHalfSteps)).Format(SVF_PERCENT_OFF).Rule(NoMSAA)
        .Preset(0, 0, 100, 100));
    p.Add(R(TAB_EFFECTS, "Window Reflections", "Windows reflect the world around them.")
        .Fn(GetWindowReflections, SetWindowReflections).OnOff().Preset(0, 1, 1, 1).Default(1));
    p.Add(R(TAB_EFFECTS, "Vignette", "Darkens the corners of the screen.").Section("Lens").Int(&iVignette)
        .Steps(kaiQuarterSteps, N(kaiQuarterSteps)).Format(SVF_PERCENT_OFF).Preset(0, 25, 25, 25));
    p.Add(R(TAB_EFFECTS, "Film Grain", "A fine moving grain over the image.").Int(&iFilmGrain)
        .Steps(kaiQuarterSteps, N(kaiQuarterSteps)).Format(SVF_PERCENT_OFF).Preset(0, 25, 25, 25));
    p.Add(R(TAB_EFFECTS, "Chromatic Aberration", "Colored fringes toward the edges of the screen.")
        .Int(&iChromaticAberration).Steps(kaiQuarterSteps, N(kaiQuarterSteps)).Format(SVF_PERCENT_OFF)
        .Preset(0, 0, 0, 0));
    p.Add(R(TAB_EFFECTS, "Depth of Field", "Focuses like an eye: what you look at is sharp, near or far, and the rest "
        "softens by its distance from it; while talking or trading, the background behind the person blurs. Strong "
        "blurs more. Strength and the eye aperture are in the F10 overlay.").Fn(GetDof, SetDof)
        .Steps(kaiDofSteps, N(kaiDofSteps)).Names(kapDof).Rule(NoMSAA).Preset(1, 1, 1, 1).Default(1));
    p.Add(R(TAB_EFFECTS, "Blood", "Blood decals on the world and, at High, on bodies.").Section("Other")
        .Fn(GetBlood, SetBlood).Steps(kaiThree, 3).Names(kapOffLowHigh).Preset(2, 2, 2, 2).Default(2));

    // Detail
    s_iRowViewDistance = p.Add(R(TAB_DETAIL, "View Distance", "How far the full-detail world is drawn. Distant Land "
        "needs it at its maximum.").Section("Distance").Fn(GetViewDistance, SetViewDistance).Slider(0, 100, 5)
        .Preset(70, 100, 100, 100).Default(100));
    p.Add(R(TAB_DETAIL, "Distant Land", "Low-detail land, buildings and trees beyond the loaded area.")
        .Fn(GetDistantLand, SetDistantLand).OnOff().Rule(DistantLandRule).Preset(0, 1, 1, 1).Default(1));
    p.Child(R(TAB_DETAIL, "Distant Buildings", "Buildings on the distant land.").Bool(&bDisplayLODBuildings)
        .Preset(1, 1, 1, 1).Default(1).Flags(SRF_NEEDS_PARENT));
    p.Child(R(TAB_DETAIL, "Distant Trees", "Trees on the distant land.").Bool(&bDisplayLODTrees).Preset(1, 1, 1, 1)
        .Default(1).Flags(SRF_NEEDS_PARENT));
    p.Add(R(TAB_DETAIL, "LOD Range", "How many cells of distant land and trees load around you.")
        .Fn(GetLODRange, SetLODRange).Steps(kaiLODSteps, N(kaiLODSteps)).Preset(10, 15, 20, 25).Default(25));
    p.Add(R(TAB_DETAIL, "Tree Fade", "How far trees keep their full detail.").Section("Fade")
        .Fn(GetTreeFade, SetTreeFade).Slider(0, 100, 5).Preset(25, 50, 75, 100).Default(50));
    p.Add(R(TAB_DETAIL, "Actor Fade", "How far away people and creatures are drawn.").Fn(GetActorFade, SetActorFade)
        .Slider(0, 100, 5).Preset(25, 50, 75, 100).Default(25));
    p.Add(R(TAB_DETAIL, "Item Fade", "How far away small items are drawn. Never farther than Object Fade.")
        .Fn(GetItemFade, SetItemFade).Slider(0, 100, 5).Preset(25, 50, 75, 100).Default(10));
    p.Add(R(TAB_DETAIL, "Object Fade", "How far away furniture, clutter and other objects are drawn.")
        .Fn(GetObjectFade, SetObjectFade).Slider(0, 100, 5).Preset(25, 50, 75, 100).Default(30));
    p.Add(R(TAB_DETAIL, "Grass Distance", "How far away grass is drawn.").Section("Grass")
        .Fn(GetGrassDistance, SetGrassDistance).Slider(0, 100, 5).Preset(25, 40, 60, 80).Default(34));
    p.Add(R(TAB_DETAIL, "Grass Density", "How thick the grass grows.").Int(&iMinGrassSize)
        .Steps(kaiGrassSteps, N(kaiGrassSteps)).Names(kapGrassNames).Preset(140, 100, 80, 80).Default(80)
        .Flags(SRF_INVERT));

    // Interface
    p.Add(R(TAB_INTERFACE, "UI Scale", "The size of the menus and the HUD.").Section("Interface")
        .Fn(GetUIScale, SetUIScale).Steps(kaiUIScaleSteps, N(kaiUIScaleSteps)).Format(SVF_PERCENT).Default(100));
    p.Add(R(TAB_INTERFACE, "Show FPS", "Shows the frame rate in a corner of the screen.").Bool(&bShowFPS));
}

// The display rows' choices: resolutions (native first, then the adapter's modes smallest to largest, and a resized
// window's own size) and anti-aliasing (Off, FXAA, SMAA, then each MSAA level the device has).
void GatherAAChoices();
void GatherDisplayChoices(NiTList<VideoMenu::VideoRes>& akModes)
{
    s_kRes.clear();
#ifndef __SWITCH__
    ResEntry kNative = {0, 0};
    s_kRes.push_back(kNative);
    for (NiTListIterator pos = akModes.GetHeadPos(); pos; pos = akModes.GetNextPos(pos))
    {
        const VideoMenu::VideoRes& kRes = akModes.Get(pos);
        bool bFound = !kRes.uiWidth;
        for (const ResEntry& kOld : s_kRes)
            bFound |= kOld.uiW == kRes.uiWidth && kOld.uiH == kRes.uiHeight;
        if (!bFound)
        {
            ResEntry kEntry = {kRes.uiWidth, kRes.uiHeight};
            s_kRes.push_back(kEntry);
        }
    }
    if (!bNativeResolution.uValue.b && RA::iINIScreenWidth.uValue.u >= 640)
    {
        bool bFound = false;
        for (const ResEntry& kOld : s_kRes)
            bFound |= kOld.uiW == RA::iINIScreenWidth.uValue.u && kOld.uiH == RA::iINIScreenHeight.uValue.u;
        ResEntry kEntry = {RA::iINIScreenWidth.uValue.u, RA::iINIScreenHeight.uValue.u};
        if (!bFound)
            s_kRes.push_back(kEntry);
    }
    std::sort(s_kRes.begin() + 1, s_kRes.end(), [](const ResEntry& akA, const ResEntry& akB) {
        return akA.uiW * akA.uiH != akB.uiW * akB.uiH ? akA.uiW * akA.uiH < akB.uiW * akB.uiH : akA.uiW < akB.uiW;
    });
#endif
    GatherAAChoices();
}

// The Anti-Aliasing row's entries: off, FXAA and SMAA, then the MSAA levels the device supports.
void GatherAAChoices()
{
    s_kAA.clear();
    for (SInt32 i = 0; i < 3; i++)
    {
        AAEntry kEntry = {i, 0};
        s_kAA.push_back(kEntry);
    }
    for (SInt32 iSamples = 2; iSamples <= 16; iSamples *= 2)
        if (IsMultiSampleTypeSupported(iSamples))
        {
            AAEntry kEntry = {0, iSamples};
            s_kAA.push_back(kEntry);
        }
}

// Engine values rows write besides their ini settings, kept across the self-check.
struct EngineValues
{
    float fSpecular, fGamma;
    bool bLODLand, bWindows;
} s_kEngine;
} // namespace

bool VideoMenu::IsRetailFile()
{
    // The retail shape: 27 rows counted in the menu's user0 and the resolution footnote; anything else is a mod's menu.
    static const char kacPath[] = "Data\\Menus\\Options\\video_menu.xml";
    BSFile* pFile = FileFinder::GetBSFile(kacPath, NiFile::READ_ONLY, 0x2800, 4);
    if (!pFile || !*pFile)
    {
        if (pFile)
            delete pFile;
        return false;
    }
    UInt32 uiSize = pFile->GetSize();
    std::string kText(uiSize, '\0');
    unsigned int uiRead = 1;
    pFile->BinaryRead(&kText[0], uiSize, &uiRead, 1);
    delete pFile;
    kText.resize(strlen(kText.c_str()));
    size_t uiUser0 = kText.find("<user0>"), uiUser0End = kText.find("</user0>");
    size_t uiCount = uiUser0 == std::string::npos ? uiUser0 : kText.find("<copy>27</copy>", uiUser0);
    return uiCount != std::string::npos && uiUser0End != std::string::npos && uiCount < uiUser0End
        && kText.find("name=\"video_resolution_footnote\"") != std::string::npos;
}

// The registry against the menus (openspec: player-options), at the first open of a settings page: the registry's own
// consistency, a row for every graphics feature, every feature on by default (its switch's code default is not its
// vanilla value), and a row bound to a member has the member's code default in its High column.
static void SelfCheckPlayerOptions(const SettingsPage& akVideo)
{
    static bool s_bDone;
    if (s_bDone)
        return;
    s_bDone = true;
    char acFail[192] = "";
    const char* pFail = PlayerOptions::SelfCheckRegistry();
    for (UInt32 i = 0; !pFail && i < PlayerOptions::Count(); i++)
    {
        const PlayerOptions::Feature& f = PlayerOptions::Get(i);
        SInt32 iDefault = 0;
        Setting* pSwitch = PlayerOptions::Resolve(f.pSwitch);
        if (!PlayerOptions::CodeDefault(f.pSwitch, iDefault))
            snprintf(acFail, sizeof(acFail), "%s: no code default noted", f.pId);
        else if (f.paMembers[0].iVanilla == iDefault && pSwitch && !f.bDefaultOff)
            snprintf(acFail, sizeof(acFail), "%s is off by default (%s=%d)", f.pId, f.pSwitch, (int)iDefault);
        else if (f.eGroup == PlayerOptions::GROUP_GRAPHICS && akVideo.Find(f.pLabel) < 0)
            snprintf(acFail, sizeof(acFail), "%s has no Video row '%s'", f.pId, f.pLabel);
        pFail = acFail[0] ? acFail : 0;
    }
    SettingsPage* pFeel = VideoMenu::NewGameFeelPage();
    for (UInt32 i = 0; !pFail && i < PlayerOptions::Count(); i++)
    {
        const PlayerOptions::Feature& f = PlayerOptions::Get(i);
        SInt32 iRow = f.eGroup == PlayerOptions::GROUP_GAMEPLAY ? pFeel->Find(f.pLabel) : 0;
        if (iRow < 0)
            snprintf(acFail, sizeof(acFail), "%s has no Game Feel row '%s'", f.pId, f.pLabel);
        else if (f.eGroup == PlayerOptions::GROUP_GAMEPLAY && f.pStrength
                 && (iRow + 1 >= pFeel->RowCount() || pFeel->Row(iRow + 1).iParent != iRow
                     || pFeel->Row(iRow + 1).pSetting != PlayerOptions::Resolve(f.pStrength)))
            snprintf(acFail, sizeof(acFail), "%s has no Strength row under it", f.pId);
        pFail = acFail[0] ? acFail : 0;
    }
    delete pFeel;
    for (SInt32 i = 0; !pFail && i < akVideo.RowCount(); i++)
    {
        const SettingRow& kRow = akVideo.Row(i);
        SInt32 iDefault = 0;
        if (kRow.pSetting && kRow.Covered() && PlayerOptions::IsMember(kRow.pSetting)
            && PlayerOptions::CodeDefault(kRow.pSetting->pKey, iDefault) && kRow.aiPreset[2] != iDefault)
        {
            snprintf(acFail, sizeof(acFail), "row '%s': code default %d, High preset %d", kRow.pLabel, (int)iDefault,
                (int)kRow.aiPreset[2]);
            pFail = acFail;
        }
    }
    if (pFail)
        rhi::Log("player options: FAILED, first: %s", pFail);
    else
        rhi::Log("player options: %u features ok", PlayerOptions::Count());
}

// The page: the video rows, the menu's tabs and presets, and what the page hands back to the engine.
SettingsPage* VideoMenu::NewPage()
{
    SettingsPage::Config kConfig = {};
    kConfig.pMenuName = "VideoMenu";
    kConfig.iMenuClass = Interface::eVideoMenu;
    kConfig.ppTabs = kapTabNames;
    kConfig.iTabs = TAB_COUNT;
    kConfig.ppPresets = kapPresetNames;
    kConfig.iPresets = 4;
    kConfig.pPresetLabel = "Quality Preset";
    kConfig.pPresetHelp = "Sets every row of the Graphics, Lighting, Effects and Detail tabs at once. Display and "
                          "Interface keep their values. Custom: the rows match no preset.";
    kConfig.uiConfirmMs = 15000;
    kConfig.uiCommitMs = 250;
    kConfig.pfnDefaultPreset = VideoMenu::HardwareLevel;
    kConfig.pfnForced = ForcedRow;
    SettingsPage* pPage = new SettingsPage(kConfig);
    BuildRows(*pPage);
    // Live changes and applied display modes reach the engine after this frame (Main::ApplyVideoSettings, which also
    // saves the ini when it changed).
    pPage->OnCommit = [] { Renderer::bApplyDisplay = true; };
    pPage->OnApplied = [] { Renderer::bApplyDisplay = true; };
    pPage->OnPreset = [](SInt32 aiLevel) {
        static const SInt32 kaiAOQuality[4] = {0, 1, 2, 2};   // the one non-row setting a preset writes
        iSSAOQuality.uValue.i = kaiAOQuality[aiLevel];
    };
    pPage->OnReturn = [] { VideoMenu::ReturnModern(); };
    pPage->OnSelfCheckDone = [pPage] { SelfCheckPlayerOptions(*pPage); };
    pPage->OnSelfCheckBegin = [] {
        s_kEngine.fSpecular = BSShaderManager::fSpecularLODStartFade;
        s_kEngine.fGamma = RA::fCurGamma;
        s_kEngine.bLODLand = BSShaderManager::bDisplayLODLand != 0;
        s_kEngine.bWindows = BSShaderManager::bDynamicWindowReflections != 0;
    };
    pPage->OnSelfCheckEnd = [] {
        BSShaderManager::fSpecularLODStartFade = s_kEngine.fSpecular;
        RA::fCurGamma = s_kEngine.fGamma;
        BSShaderManager::bDisplayLODLand = s_kEngine.bLODLand;
        BSShaderManager::bDynamicWindowReflections = s_kEngine.bWindows;
    };
    return pPage;
}

// The preset level this hardware gets (openspec: player-options, First-start quality): High on a discrete GPU or Apple
// silicon, Medium on an integrated GPU or a Steam Deck. Never Ultra, never Low (Low turns Enhanced Lighting off).
SInt32 VideoMenu::HardwareLevel()
{
#ifdef __SWITCH__
    return 1;   // the Switch's own preset (toolchain/switch/preset.txt) is Medium-like
#endif
    return rhi::g_iGpuClass == rhi::GPU_INTEGRATED || rhi::g_iGpuClass == rhi::GPU_STEAMDECK ? 1 : 2;
}

// Once, at the first frame with a device: a new ini gets the hardware's preset; an ini from before this change keeps
// its values and only records them as chosen; a newer preset version replaces only the rows still as the preset wrote
// them ([PlayerPreset] records those, as the Switch's [SwitchPreset] does).
void VideoMenu::FirstStartPreset()
{
#ifndef __SWITCH__
    static const SInt32 kiVersion = 1;
    static const char* const kapClass[] = {"unknown GPU", "integrated GPU", "discrete GPU", "Apple silicon",
                                           "Steam Deck"};
    const char* pIni = SettingT<INISettingCollection>::stCollection.pSettingFile;
    SettingT<INISettingCollection>* pTier = (SettingT<INISettingCollection>*)PlayerOptions::Resolve("iPresetTier:Display");
    SettingT<INISettingCollection>* pVersion =
        (SettingT<INISettingCollection>*)PlayerOptions::Resolve("iPresetVersion:Display");
    if (!pTier || !pVersion)
        return;
    GatherAAChoices();
    SettingsPage* pPage = NewPage();
    SInt32 iLevel = HardwareLevel();
    const char* pClass = kapClass[rhi::g_iGpuClass >= 0 && rhi::g_iGpuClass <= 4 ? rhi::g_iGpuClass : 0];
    char acValue[16];
    bool bWrite = false;
    if (pTier->uValue.i <= 0 && PlayerOptions::IniFromBefore())
    {
        // Values the player has: kept as they are, the preset they match (or Custom, 5) recorded as chosen.
        pTier->uValue.i = pPage->CurrentPreset() + 1;
        pVersion->uValue.i = kiVersion;
        rhi::Log("player options: first-start preset: an ini from before, kept as %s",
            pTier->uValue.i <= 4 ? kapPresetNames[pTier->uValue.i - 1] : "Custom");
        bWrite = true;
    }
    else if (pTier->uValue.i <= 0)
    {
        pPage->ApplyPreset(iLevel);
        pPage->Apply(false);
        for (SInt32 i = 0; i < pPage->RowCount(); i++)
            if (pPage->Row(i).Covered())
            {
                snprintf(acValue, sizeof(acValue), "%d", (int)pPage->Applied(i));
                WritePrivateProfileStringA("PlayerPreset", pPage->Row(i).pLabel, acValue, pIni);
            }
        pTier->uValue.i = iLevel + 1;
        pVersion->uValue.i = kiVersion;
        rhi::Log("player options: first-start preset: %s -> %s", pClass, kapPresetNames[iLevel]);
        bWrite = true;
    }
    else if (pVersion->uValue.i < kiVersion && pTier->uValue.i >= 1 && pTier->uValue.i <= 4)
    {
        SInt32 iTier = pTier->uValue.i - 1;
        for (SInt32 i = 0; i < pPage->RowCount(); i++)
        {
            const SettingRow& kRow = pPage->Row(i);
            if (!kRow.Covered())
                continue;
            SInt32 iWas = (SInt32)GetPrivateProfileIntA("PlayerPreset", kRow.pLabel, kRow.aiPreset[iTier], pIni);
            if (pPage->Applied(i) == iWas && kRow.aiPreset[iTier] != iWas)
                pPage->SetValue(i, kRow.aiPreset[iTier]);
            snprintf(acValue, sizeof(acValue), "%d", (int)pPage->Applied(i));
            WritePrivateProfileStringA("PlayerPreset", kRow.pLabel, acValue, pIni);
        }
        pPage->Apply(false);
        pVersion->uValue.i = kiVersion;
        rhi::Log("player options: preset version %d applied to %s", (int)kiVersion, kapPresetNames[iTier]);
        bWrite = true;
    }
    else
        rhi::Log("player options: preset %s chosen (%s)",
            pTier->uValue.i >= 1 && pTier->uValue.i <= 4 ? kapPresetNames[pTier->uValue.i - 1] : "Custom", pClass);
    delete pPage;
    if (bWrite)
        Renderer::bApplyDisplay = true;   // the values reach the engine, and the ini is saved
#endif
}

// ---- the Game Feel page ----
static const char* const kapGameFeelTabs[1] = {"Game Feel"};

static SettingT<INISettingCollection>* FeelKey(const char* apKey)
{
    return (SettingT<INISettingCollection>*)PlayerOptions::Resolve(apKey);
}

static void BuildGameFeelRows(SettingsPage& p)
{
    typedef SettingRow R;
    p.Add(R(0, "Original Oblivion", kpOriginalHelp).Bool(&bOriginalOblivion).Flags(SRF_PINNED));
    static const struct { const char* pSection; const char* pLabel; const char* pKey; const char* pStrength; const char* pHelp; }
    kaGroups[] = {
        {"Combat", "Melee Feel", "iGFMelee:GameFeel", "iGFMeleeStrength:GameFeel",
         "Swing timing, hit-stop, flinch and knockback: faster wind-up and recovery, a short stop on impact, and the "
         "enemy reacts to every hit. Off plays the original melee timing."},
        {0, "Hit Reactions", "iGFHREnabled:GameFeel", "iGFHRStrength:GameFeel",
         "A struck body turns away from the blow where it was hit. Off keeps the original hit animation."},
        {0, "Weapon Sweep", "iGFSweep:GameFeel", 0,
         "Hits follow the blade's path through the swing, and walls and shields stop it. Off uses the original cone "
         "in front of the attacker."},
        {"Magic", "Magic Feel", "iGFMagic:GameFeel", "iGFMagicStrength:GameFeel",
         "Cast timing, a short cast buffer, projectiles that launch hard and ease to a cruise, and spell impact: "
         "hit-stop, flinch, and strong spells knock enemies over."},
        {"Movement and camera", "Movement Feel", "iGFMovement:GameFeel", "iGFMovementStrength:GameFeel",
         "Head bob, strafe roll, a landing dip and a short acceleration and deceleration."},
        {0, "Camera Punch", "iGFCamera:GameFeel", "iGFCameraStrength:GameFeel",
         "Camera shake and a FOV punch on hits, and a kick when a spell is released."},
    };
    for (const auto& g : kaGroups)
    {
        R kRow(0, g.pLabel, g.pHelp);
        if (g.pSection)
            kRow.Section(g.pSection);
        p.Add(kRow.Int(FeelKey(g.pKey)).OnOff().Default(1));
        if (g.pStrength)
            p.Child(R(0, "Strength", "How far the group goes from the original toward its tuned values: 0% plays as "
                "the original, 100% as tuned, 150% beyond. The fine values are in the F10 overlay.")
                .Int(FeelKey(g.pStrength)).Slider(0, 150, 10).Format(SVF_PERCENT).Default(100).Flags(SRF_NEEDS_PARENT));
    }
}

SettingsPage* VideoMenu::NewGameFeelPage()
{
    SettingsPage::Config kConfig = {};
    kConfig.pMenuName = "GameFeelMenu";
    kConfig.iMenuClass = Interface::eVideoMenu;
    kConfig.ppTabs = kapGameFeelTabs;
    kConfig.iTabs = 1;
    kConfig.uiConfirmMs = 15000;
    kConfig.uiCommitMs = 250;
    kConfig.pfnForced = ForcedRow;
    SettingsPage* pPage = new SettingsPage(kConfig);
    BuildGameFeelRows(*pPage);
    pPage->OnReturn = [] { VideoMenu::ReturnGameFeel(); };
    pPage->OnSelfCheckDone = [] {
        SettingsPage* pVideo = VideoMenu::NewPage();   // the registry check reads the Video rows too
        SelfCheckPlayerOptions(*pVideo);
        delete pVideo;
    };
    return pPage;
}

bool VideoMenu::CreateGameFeel()
{
    s_bGameFeelNext = true;
    bool bMade = Create();
    s_bGameFeelNext = false;
    if (bMade)
        Show();
    return bMade;
}

// Changes are live; Return saves them in the ini (Original Oblivion's stored values included) and goes back.
void VideoMenu::ReturnGameFeel()
{
    INISettingCollection& kIni = SettingT<INISettingCollection>::stCollection;
    ((SettingCollection<Setting>*)&kIni)->WriteSettingsToFile(kIni.pSettingFile);
    Close();
    OptionsMenu::Show();
}

// What the retail Return handed to the engine besides the rows, then back to the options.
void VideoMenu::ReturnModern()
{
    BSShaderManager::uiObjectTypeShadowMask = (Renderer::QDoActorShadows() ? 8 : 0) | (Renderer::QDoStaticAndArchShadows() ? 2 : 0);
    Renderer::bDrawShadows.uValue.b = BSShaderManager::uiObjectTypeShadowMask != 0;
    if (InterfaceManager::Instance(false, false)->GetEnterStack(0) != 0x414)
        pPlayer->UpdateCamera(1);
    Renderer::bApplyDisplay = true;   // saves the ini when anything changed
    Close();
    OptionsMenu::Show();
}

// The menu read from the page's XML: the page owns its tiles; this menu keeps the retail state Close reads.
bool VideoMenu::CreateModern(SettingsPage* apPage, float afDepth)
{
    pPage = apPage;
    Tile* pTile = pMenu;
    if (pTile->GetFloat(Tile::eStackingType) == 6006.0f || pTile->GetFloat(Tile::eStackingType) == 102.0f)
        pTile->Set(Tile::eDepth, afDepth);
    bValidate = 1;
    if (!Renderer::bDrawShadows.uValue.b)
    {
        Renderer::bDoStaticAndArchShadows.uValue.b = 0;
        Renderer::bDoActorShadows.uValue.b = 0;
    }
    Main::SnapshotVideoSettings();
    // The adapter's modes, as the retail list.
    UInt32 uiModes = g_pkD3D9->GetAdapterModeCount(Renderer::iAdapter.uValue.u, D3DFMT_X8R8G8B8);
    for (UInt32 i = 0; i < uiModes; i++)
    {
        D3DDISPLAYMODE kMode;
        g_pkD3D9->EnumAdapterModes(Renderer::iAdapter.uValue.u, D3DFMT_X8R8G8B8, i, &kMode);
        VideoRes kRes;
        kRes.uiWidth = kMode.Width;
        kRes.uiHeight = kMode.Height;
        if (!xResolutions.FindPos(kRes) && kRes.uiHeight * kRes.uiWidth >= 0x4B000)
            xResolutions.AddHead(kRes);
    }
    GatherDisplayChoices(xResolutions);
    VideoMenu::bLODChangedStatus = 0;
    bOriginalLODStatus = bDisplayLODLandINI.uValue.b;
    VideoMenu::ucMessageFlags = 0;
    pPage->Attach(this, pMenu);
    PrepForVisibility(0);
    return true;
}

bool VideoMenu::DoKey(SInt32 aiKey)
{
    return pPage && pPage->Key(aiKey);
}

bool VideoMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    return pPage && pPage->Gamepad(aiButton);
}

void VideoMenu::HarnessCommand(const char* apCommand)
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eVideoMenu);
    VideoMenu* pMenu = pTile ? dynamic_cast<VideoMenu*>(pTile->GetMenu()) : 0;
    if (pMenu && pMenu->pPage)
        pMenu->pPage->Harness(apCommand);
}

#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005DF160 XB1.2.1 0x82364100 PC1.2 0x005DEF50 PC1.1 0x005D0BA0 PC1.0 0x005D0D20 XB1.0 ?.
void VideoMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
#ifdef XENON
    // The Xbox menu only has the gamma slider, Done (1) and Defaults (4).
    SInt32 index = (aiID >= 1 && aiID <= 7) ? aiID - 1 : 7;
    switch (index)
    {
    case 0:
        if (fOpenGamma != Renderer::fGamma.uValue.f)
            XGamerProfile::Instance()->bSettingsChanged = true;
        Close();
        OptionsMenu::Show();
        break;
    case 3:
        Renderer::SetGamma(1.0f);
        Renderer::UpdateGamma();
        UpdateGammaSlider();
        break;
    }
#else
#ifdef VIBLIVION
    if (pPage)
    {
        pPage->Click(aiID);   // Return closes the menu from inside: nothing after this
        return;
    }
#endif
    bool on;
    switch (aiID)
    {
    case 1:
    {
        UInt32* size = &xResolutions.Get(pCurrentRes).uiWidth;
#ifdef VIBLIVION
        // Applied live after this frame (Renderer::ApplyDisplaySettings): no restart message.
        Renderer::bApplyDisplay = true;
#else
        if (size[0] != Renderer::iScreenWidth || size[1] != Renderer::iScreenHeight)
            Interface::CreateMessageMenu(sVideoChange.uValue.str, 0, 1, sOk.uValue.str, 0);
#endif
#if defined(VIBLIVION) && defined(__SWITCH__)
        (void)size;   // the size follows the dock state
#elif defined(VIBLIVION)
        // Native follows the window; a size keeps iSize (the window's size when windowed).
        bNativeResolution.uValue.b = !size[0];
        if (size[0])
            Renderer::SetNewResolution(size[0], size[1]);
#else
        Renderer::SetNewResolution(size[0], size[1]);
#endif
#ifdef VIBLIVION
        Renderer::iTexMipMapSkip.uValue.i = eCurrentTextureSize;   // Main::ApplyVideoSettings reloads the textures
#else
        Renderer::iTexMipMapSkip.uValue.i = g_iTexMipMapSkip = eCurrentTextureSize;
#endif
        BSShaderManager::uiObjectTypeShadowMask = (Renderer::QDoActorShadows() ? 8 : 0) | (Renderer::QDoStaticAndArchShadows() ? 2 : 0);
        Renderer::bDrawShadows.uValue.b = BSShaderManager::uiObjectTypeShadowMask != 0;
        if (Renderer::QDoCanopyShadowPass())
        {
            tes->GetGridCellA()->RecreateCanopyShadowMaskTexture();
            BSShaderManager::iEnabledPasses |= 0x20;
        }
        else
        {
            SetGlobalCanopyShadowMaskTexture(0);
            tes->GetGridCellA()->ClearCanopyShadowMaskTexture();
            BSShaderManager::iEnabledPasses &= ~0x20;
        }
        NiBSLODNode::fLODMultTrees.uValue.f = (*fTreeLODMax.GetFloatPtr() - *fTreeLODMin.GetFloatPtr()) * (pTiles[0xB]->GetFloat(Tile::eUser7) / 100.0) + *fTreeLODMin.GetFloatPtr();
        BSTreeManager::ResetTreeLODLimits();
        NiBSLODNode::fLODFadeOutMultActors.uValue.f = (*fActorLODMax.GetFloatPtr() - *fActorLODMin.GetFloatPtr()) * (pTiles[0xD]->GetFloat(Tile::eUser7) / 100.0) + *fActorLODMin.GetFloatPtr();
        NiBSLODNode::fLODFadeOutMultItems.uValue.f = (*fItemLODMax.GetFloatPtr() - *fItemLODMin.GetFloatPtr()) * (pTiles[0xF]->GetFloat(Tile::eUser7) / 100.0) + *fItemLODMin.GetFloatPtr();
        NiBSLODNode::fLODFadeOutMultObjects.uValue.f = (*fObjectLODMax.GetFloatPtr() - *fObjectLODMin.GetFloatPtr()) * (pTiles[0x11]->GetFloat(Tile::eUser7) / 100.0) + *fObjectLODMin.GetFloatPtr();
        fGrassEndDistance.uValue.f = pTiles[0x15]->GetFloat(Tile::eUser7) / 100.0 * 7600.0 + 400.0;
        if (*fGrassEndDistance.GetFloatPtr() <= 400.5)
        {
            fGrassStartFadeDistance.uValue.f = fGrassEndDistance.uValue.f = 0.0f;
            TallGrassShaderProperty::RemoveAllGrass();
        }
        else
        {
            fGrassStartFadeDistance.uValue.f = *fGrassEndDistance.GetFloatPtr() - 1000.0;
            if (*fGrassStartFadeDistance.GetFloatPtr() < 0.0f)
                fGrassStartFadeDistance.uValue.f = 0.0f;
        }
        if (InterfaceManager::Instance(false, false)->GetEnterStack(0) != 0x414)
            pPlayer->UpdateCamera(1);
        Renderer::iActorShadowCountExt.uValue.i = (SInt32)pTiles[0x21]->GetFloat(Tile::eUser7);
        Renderer::iActorShadowCountInt.uValue.i = (SInt32)pTiles[0x1F]->GetFloat(Tile::eUser7);
        Renderer::SetSpecularStart((*fSpecularStartMax.GetFloatPtr() - *fSpecularStartMin.GetFloatPtr()) * (pTiles[0x23]->GetFloat(Tile::eUser7) / 100.0) + *fSpecularStartMin.GetFloatPtr());
        SceneGraph::fNoLODFarDistancePct.uValue.f = pTiles[0x1B]->GetFloat(Tile::eUser7) / 100.0 + 0.0;
        float fLifetime = eCurrentBloodDecalLevel == VideoMenu::BD_OFF ? 0.0f : 10.0f;
        TESObjectCELL::fDecalLifetime.uValue.f = fLifetime;
        Renderer::bDecalsOnSkinnedGeometry.uValue.b = this->eCurrentBloodDecalLevel == VideoMenu::BD_HIGH;
        if (eCurrentShadowFilterLevel == VideoMenu::BD_HIGH)
        {
            Renderer::iShadowFilter.uValue.i = 2;
            SetShadowFilter(2);
        }
        else if (this->eCurrentShadowFilterLevel == VideoMenu::BD_LOW)
        {
            Renderer::iShadowFilter.uValue.i = 1;
            SetShadowFilter(1);
        }
        else
        {
            Renderer::iShadowFilter.uValue.i = 0;
            SetShadowFilter(0);
        }
        TESWaterSystem::bUseWaterHiRes.uValue.b = eCurrentWaterDetailLevel == VideoMenu::WD_HIGH;
        tes->GetWaterSystem()->ToggleWaterResolution();
        Renderer::bDynamicWindowReflections.uValue.b = BSShaderManager::bDynamicWindowReflections;
        SetMultiSamples(eCurrentAntiAliasingLevel);
        Close();
        OptionsMenu::Show();
        return;
    }
    case 8:
    case 26:
    {
        if (GetIndex(aiID) == eResolutionLeft)
        {
            pCurrentRes = xResolutions.GetNextPos(pCurrentRes);
            if (!pCurrentRes)
                pCurrentRes = xResolutions.GetHeadPos();
        }
        else
        {
            pCurrentRes = xResolutions.GetPrevPos(pCurrentRes);
            if (!pCurrentRes)
                pCurrentRes = xResolutions.GetTailPos();
        }
        SetResolutionText();
        UInt32* size = &xResolutions.Get(pCurrentRes).uiWidth;
        this->pMenu->Set(Tile::eUser3, (float)((size[1] * 4 < size[0] * 3) + 1));
        return;
    }
    case 45:
    case 46:
#ifndef VIBLIVION // HDR and anti-aliasing together (Renderer::Init)
        if (!this->eCurrentAntiAliasingLevel && Renderer::GetHighDynamicRange())
        {
            bValidate = 0;
            DoClick(0x26, pTiles[0x25]);
            this->bValidate = 1;
            if (!(VideoMenu::ucMessageFlags & 0x40))
            {
                BSStringT<char> message;
                message.SPrintF("%s %s %s %s.", sHDR.uValue.str, sNotSupported.uValue.str, sAntiAliasing.uValue.str, sTurnedOn.uValue.str);
                Interface::CreateMessageMenu(message.m_data, (void (*)())ShowRestartMessage, 0, sOk.uValue.str, 0);
                VideoMenu::ucMessageFlags |= 0x40;
                VideoMenu::iMsgNum = 4;
            }
        }
#endif
        if (GetIndex(aiID) == eAntiAliasingLeft)
        {
            do
            {
                this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)(this->eCurrentAntiAliasingLevel - 1);
                if (this->eCurrentAntiAliasingLevel < 0)
                    this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)16;
                else if (this->eCurrentAntiAliasingLevel == 1)
                {
                    this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)0;
                    break;
                }
                else if (this->eCurrentAntiAliasingLevel == 0)
                    break;
            } while (!IsMultiSampleTypeSupported(this->eCurrentAntiAliasingLevel));
        }
        else
        {
            do
            {
                this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)(this->eCurrentAntiAliasingLevel + 1);
                if (this->eCurrentAntiAliasingLevel > 16)
                {
                    this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)0;
                    break;
                }
                if (this->eCurrentAntiAliasingLevel == 1)
                    this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)2;
                else if (this->eCurrentAntiAliasingLevel == 0)
                    break;
            } while (!IsMultiSampleTypeSupported(this->eCurrentAntiAliasingLevel));
        }
        SetAntiAliasingText();
#ifndef VIBLIVION // the port resets the device on Return
        if (VideoMenu::iMsgNum == -1 && !(VideoMenu::ucMessageFlags & 0x10))
        {
            Interface::CreateMessageMenu(sMustRestart.uValue.str, 0, 0, sOk.uValue.str, 0);
            VideoMenu::ucMessageFlags |= 0x10;
        }
#endif
        return;
    case 9:
        bDisplayLODLandINI.uValue.b = BSShaderManager::bDisplayLODLand = !BSShaderManager::bDisplayLODLand;
        on = bDisplayLODLandINI;
        ValidateLOD(on);
        break;
    case 10:
        Renderer::bActorSelfShadowing.uValue.b = !Renderer::bActorSelfShadowing.uValue.b;
        on = Renderer::bActorSelfShadowing;
        break;
    case 21:
        Renderer::bShadowsOnGrass.uValue.b = !Renderer::bShadowsOnGrass.uValue.b;
        on = Renderer::bShadowsOnGrass;
        break;
    case 11:
        on = !Renderer::QDoCanopyShadowPass();
        Renderer::SetDoCanopyShadowPass(on);
        break;
    case 38:
#ifndef VIBLIVION // HDR, bloom and anti-aliasing combine freely
        if (this->bValidate && !Renderer::GetHighDynamicRange())
        {
            if (this->eCurrentAntiAliasingLevel)
            {
                this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)0;
                SetAntiAliasingText();
                if (!(VideoMenu::ucMessageFlags & 0x20))
                {
                    BSStringT<char> message;
                    message.SPrintF("%s %s %s %s.", sAntiAliasing.uValue.str, sNotSupported.uValue.str, sHDR.uValue.str, sTurnedOn.uValue.str);
                    Interface::CreateMessageMenu(message.m_data, (void (*)())ShowRestartMessage, 0, sOk.uValue.str, 0);
                    VideoMenu::ucMessageFlags |= 0x20;
                    VideoMenu::iMsgNum = 0;
                }
            }
            if (Renderer::GetUseBlurShader())
            {
                this->bValidate = 0;
                DoClick(0x2F, pTiles[0x2E]);
                this->bValidate = 1;
                if (VideoMenu::iMsgNum == -1 && !(VideoMenu::ucMessageFlags & 0x100))
                {
                    BSStringT<char> message;
                    message.SPrintF("%s %s %s %s.", sBloom.uValue.str, sNotSupported.uValue.str, sHDR.uValue.str, sTurnedOn.uValue.str);
                    Interface::CreateMessageMenu(message.m_data, (void (*)())ShowRestartMessage, 0, sOk.uValue.str, 0);
                    VideoMenu::ucMessageFlags |= 0x100;
                    VideoMenu::iMsgNum = 0;
                }
            }
        }
#endif
        on = !Renderer::GetHighDynamicRange();
        Renderer::bHighDynamicRange.uValue.b = on;
#ifndef VIBLIVION // the port swaps the shaders on Return
        if (VideoMenu::iMsgNum == -1 && this->bValidate && !(VideoMenu::ucMessageFlags & MF_DIST_BUILD))
        {
            Interface::CreateMessageMenu(sMustRestart.uValue.str, 0, 0, sOk.uValue.str, 0);
            VideoMenu::ucMessageFlags |= MF_DIST_BUILD;
        }
#endif
        break;
    case 40:
        TESWaterSystem::bUseWaterReflections.uValue.b = !TESWaterSystem::bUseWaterReflections.uValue.b;
        on = TESWaterSystem::bUseWaterReflections;
        break;
    case 20:
        do
        {
            this->eCurrentTextureSize = (TextureSize)(this->eCurrentTextureSize + 1);
            if (this->eCurrentTextureSize > VideoMenu::TS_NUM_SIZES)
            {
                this->eCurrentTextureSize = VideoMenu::TS_LARGE;
                break;
            }
        } while (this->eCurrentTextureSize >= VideoMenu::TS_NUM_SIZES);
        SetTextureSize();
#ifndef VIBLIVION // the port reloads the textures on Return
        if (!(VideoMenu::ucMessageFlags & MF_ONOFF4))
        {
            Interface::CreateMessageMenu(sMustRestart.uValue.str, 0, 0, sOk.uValue.str, 0);
            VideoMenu::ucMessageFlags |= MF_ONOFF4;
        }
#endif
        return;
    case 43:
        do
        {
            this->eCurrentBloodDecalLevel = (BloodDecalLevel)(this->eCurrentBloodDecalLevel + 1);
            if (this->eCurrentBloodDecalLevel > 3)
            {
                this->eCurrentBloodDecalLevel = VideoMenu::BD_OFF;
                SetBloodDecals();
                return;
            }
        } while (this->eCurrentBloodDecalLevel >= VideoMenu::BD_COUNT);
        SetBloodDecals();
        return;
    case 48:
        do
        {
            this->eCurrentShadowFilterLevel = (BloodDecalLevel)(this->eCurrentShadowFilterLevel + 1);
            if (this->eCurrentShadowFilterLevel > 3)
            {
                this->eCurrentShadowFilterLevel = VideoMenu::BD_OFF;
                SetShadowFiltering();
                return;
            }
        } while (this->eCurrentShadowFilterLevel >= VideoMenu::BD_COUNT);
        SetShadowFiltering();
        return;
    case 39:
        do
        {
            this->eCurrentWaterDetailLevel = (WaterDetailLevel)(this->eCurrentWaterDetailLevel + 1);
            if (this->eCurrentWaterDetailLevel > 2)
            {
                this->eCurrentWaterDetailLevel = VideoMenu::WD_LOW;
                SetWaterDetail();
                return;
            }
        } while (this->eCurrentWaterDetailLevel >= VideoMenu::WD_COUNT);
        SetWaterDetail();
        return;
    case 30:
        bDisplayLODBuildings.uValue.b = !bDisplayLODBuildings.uValue.b;
        on = bDisplayLODBuildings;
#ifndef VIBLIVION // the port reloads the distant LOD on Return
        if (!(VideoMenu::ucMessageFlags & MF_DIST_TREE))
        {
            Interface::CreateMessageMenu(sMustRestart.uValue.str, 0, 0, sOk.uValue.str, 0);
            VideoMenu::ucMessageFlags |= MF_DIST_TREE;
        }
#endif
        break;
    case 31:
        bDisplayLODTrees.uValue.b = !bDisplayLODTrees.uValue.b;
        on = bDisplayLODTrees;
#ifndef VIBLIVION // the port reloads the distant LOD on Return
        if (!(VideoMenu::ucMessageFlags & MF_ANTIALIASING))
        {
            Interface::CreateMessageMenu(sMustRestart.uValue.str, 0, 0, sOk.uValue.str, 0);
            VideoMenu::ucMessageFlags |= MF_ANTIALIASING;
        }
#endif
        break;
    case 41:
        TESWaterSystem::bUseWaterDisplacements.uValue.b = !TESWaterSystem::bUseWaterDisplacements.uValue.b;
        on = TESWaterSystem::bUseWaterDisplacements;
        break;
    case 42:
        on = !BSShaderManager::bDynamicWindowReflections;
        BSShaderManager::bDynamicWindowReflections = on;
        break;
    case 47:
#ifndef VIBLIVION // bloom runs after the HDR tone map
        if (!Renderer::GetUseBlurShader() && Renderer::GetHighDynamicRange())
        {
            this->bValidate = 0;
            DoClick(0x26, pTiles[0x25]);
            this->bValidate = 1;
            if (!(VideoMenu::ucMessageFlags & 0x80))
            {
                BSStringT<char> message;
                message.SPrintF("%s %s %s %s.", sHDR.uValue.str, sNotSupported.uValue.str, sBloom.uValue.str, sTurnedOn.uValue.str);
                Interface::CreateMessageMenu(message.m_data, (void (*)())ShowRestartMessage, 0, sOk.uValue.str, 0);
                VideoMenu::ucMessageFlags |= 0x80;
                VideoMenu::iMsgNum = 9;
            }
        }
#endif
        on = !Renderer::GetUseBlurShader();
        Renderer::bUseBlurShader.uValue.b = on;
#ifndef VIBLIVION // live on Return
        if (VideoMenu::iMsgNum == -1 && !(VideoMenu::ucMessageFlags & 0x200))
        {
            Interface::CreateMessageMenu(sMustRestart.uValue.str, 0, 0, sOk.uValue.str, 0);
            VideoMenu::ucMessageFlags |= 0x200;
        }
#endif
        break;
    case 4:
    {
        if (pTiles[8]->GetFloat(Tile::eTarget) == 2.0f)
        {
            BSShaderManager::bDisplayLODLand = 1;
            bDisplayLODLandINI.uValue.b = 1;
            SetOnOffText(pTiles[8], bDisplayLODLandINI);
        }
        this->eCurrentTextureSize = VideoMenu::TS_LARGE;
        NiBSLODNode::fLODMultTrees.uValue.f = *fTreeLODDefault.GetFloatPtr();
        NiBSLODNode::fLODFadeOutMultActors.uValue.f = *fActorLODDefault.GetFloatPtr();
        NiBSLODNode::fLODFadeOutMultItems.uValue.f = *fItemLODDefault.GetFloatPtr();
        NiBSLODNode::fLODFadeOutMultObjects.uValue.f = *fObjectLODDefault.GetFloatPtr();
        Renderer::bActorSelfShadowing.uValue.b = 0;
        Renderer::bShadowsOnGrass.uValue.b = 0;
        fGrassEndDistance.uValue.f = 3000.0f;
        Renderer::SetDoCanopyShadowPass(1);
        Renderer::bHighDynamicRange.uValue.b = (UInt8)CanUseHDR() != 0;
        TESWaterSystem::bUseWaterReflections.uValue.b = 1;
        bDisplayLODBuildings.uValue.b = 1;
        bDisplayLODTrees.uValue.b = 1;
        TESWaterSystem::bUseWaterDisplacements.uValue.b = 1;
        BSShaderManager::bDynamicWindowReflections = 1;
        Renderer::bUseBlurShader.uValue.b = (UInt8)CanUseHDR() == 0;
        SetRendererGamma(1.0f);
        Renderer::UpdateGamma();
        if (pTiles[9])
            pTiles[9]->Set(Tile::eString, sOffButtonText.uValue.str);
        if (pTiles[0x14])
            pTiles[0x14]->Set(Tile::eString, sOffButtonText.uValue.str);
        if (pTiles[0xA])
            pTiles[0xA]->Set(Tile::eString, sOnButtonText.uValue.str);
        SetOnOffText(pTiles[0x25], Renderer::GetHighDynamicRange());
        if (pTiles[0x27])
            pTiles[0x27]->Set(Tile::eString, sOnButtonText.uValue.str);
        if (pTiles[0x1D])
            pTiles[0x1D]->Set(Tile::eString, sOnButtonText.uValue.str);
        if (pTiles[0x1E])
            pTiles[0x1E]->Set(Tile::eString, sOnButtonText.uValue.str);
        if (pTiles[0x28])
            pTiles[0x28]->Set(Tile::eString, sOnButtonText.uValue.str);
        if (pTiles[0x29])
            pTiles[0x29]->Set(Tile::eString, sOnButtonText.uValue.str);
        SetOnOffText(pTiles[0x2E], Renderer::GetUseBlurShader());
        VideoRes kRes;
#ifdef VIBLIVION
        // Native size, vsync on, no frame limit.
        kRes.uiWidth = 0;   // native
        kRes.uiHeight = 0;
        Renderer::iPresentInterval.uValue.u = 1;
        rhi::SetVSync(1);
        bShowFPS.uValue.b = false;
        iMaxFPS.uValue.u = 0;
        SceneGraph::fDefaultFOV.uValue.f = 75.0f;
        iMaxAnisotropy.uValue.i = 0;
        rhi::SetAnisotropy(0);
#ifndef __SWITCH__ // the Switch keeps its preset's scale and LOD
        iSceneScale.uValue.i = 100;
        uGridDistantCount.uValue.u = 25;
        uGridDistantTreeRange.uValue.u = 15;
        iMinGrassSize.uValue.i = 80;
        Renderer::iShadowMapResolution.uValue.u = 1024;
#endif
#else
        kRes.uiWidth = 640;
        kRes.uiHeight = 480;
#endif
        pCurrentRes = xResolutions.FindPos(kRes);
        if (!pCurrentRes)
            pCurrentRes = xResolutions.GetHeadPos();
        SetResolutionText();
        Renderer::iActorShadowCountExt.uValue.i = 2;
        Renderer::iActorShadowCountInt.uValue.i = 4;
        Renderer::SetSpecularStart(500.0f);
        SceneGraph::fNoLODFarDistancePct.uValue.f = 1.0f;
        this->eCurrentBloodDecalLevel = VideoMenu::BD_HIGH;
        this->eCurrentShadowFilterLevel = VideoMenu::BD_OFF;
        this->eCurrentWaterDetailLevel = VideoMenu::WD_LOW;
        this->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)0;
        SetAntiAliasingText();
        SetSliderValues();
        return;
    }
    default:
        return;
    }
    if (apTarget)
        apTarget->Set(Tile::eString, on ? sOnButtonText.uValue.str : sOffButtonText.uValue.str);
#endif
}

#ifdef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82364558 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void VideoMenu::UpdateGammaSlider()
{
    pTiles[4]->Set(Tile::eUser5, -99999.0f);
    pTiles[4]->Set(Tile::eUser5, (Renderer::fGamma.uValue.f - fGammaMin.uValue.f) / (fGammaMax.uValue.f - fGammaMin.uValue.f) * 100.0f);
    pTiles[4]->Set(Tile::eUser5, 0.0f);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DE2E0 XB1.2.1 ? PC1.2 0x005DE0D0 PC1.1 0x005CFAE0 PC1.0 0x005CFC60 XB1.0 ?.
void VideoMenu::SetSliderValues()
{
    SetTextureSize();
    SetBloodDecals();
    SetWaterDetail();
    SetShadowFiltering();
    pTiles[0xB]->Set(Tile::eUser5, -99999.0f);
    float fTileB = min(fTreeLODMax.uValue.f, max(fTreeLODMin.uValue.f, NiBSLODNode::fLODMultTrees.uValue.f));
    pTiles[0xB]->Set(Tile::eUser5, (fTileB - fTreeLODMin.uValue.f) / (fTreeLODMax.uValue.f - fTreeLODMin.uValue.f) * 100.0f);
    pTiles[0xB]->Set(Tile::eUser5, 0.0f);
    pTiles[0xD]->Set(Tile::eUser5, -99999.0f);
    float fTileD = min(fActorLODMax.uValue.f, max(fActorLODMin.uValue.f, NiBSLODNode::fLODFadeOutMultActors.uValue.f));
    pTiles[0xD]->Set(Tile::eUser5, (fTileD - fActorLODMin.uValue.f) / (fActorLODMax.uValue.f - fActorLODMin.uValue.f) * 100.0f);
    pTiles[0xD]->Set(Tile::eUser5, 0.0f);
    pTiles[0xF]->Set(Tile::eUser5, -99999.0f);
    float fTileF = min(fItemLODMax.uValue.f, max(fItemLODMin.uValue.f, NiBSLODNode::fLODFadeOutMultItems.uValue.f));
    pTiles[0xF]->Set(Tile::eUser5, (fTileF - fItemLODMin.uValue.f) / (fItemLODMax.uValue.f - fItemLODMin.uValue.f) * 100.0f);
    pTiles[0xF]->Set(Tile::eUser5, 0.0f);
    pTiles[0x11]->Set(Tile::eUser5, -99999.0f);
    float fTile11 = min(fObjectLODMax.uValue.f, max(fObjectLODMin.uValue.f, NiBSLODNode::fLODFadeOutMultObjects.uValue.f));
    pTiles[0x11]->Set(Tile::eUser5, (fTile11 - fObjectLODMin.uValue.f) / (fObjectLODMax.uValue.f - fObjectLODMin.uValue.f) * 100.0f);
    pTiles[0x11]->Set(Tile::eUser5, 0.0f);
    pTiles[0x15]->Set(Tile::eUser5, -99999.0f);
    float grass = min(8000.0f, max(400.0f, fGrassEndDistance.uValue.f));
    pTiles[0x15]->Set(Tile::eUser5, (grass - 400.0f) / 7600.0f * 100.0f);
    pTiles[0x15]->Set(Tile::eUser5, 0.0f);
    pTiles[0x1F]->Set(Tile::eUser5, -99999.0f);
    pTiles[0x1F]->Set(Tile::eUser5, (float)Renderer::iActorShadowCountInt.uValue.i);
    pTiles[0x1F]->Set(Tile::eUser5, 0.0f);
    pTiles[0x21]->Set(Tile::eUser5, -99999.0f);
    pTiles[0x21]->Set(Tile::eUser5, (float)Renderer::iActorShadowCountExt.uValue.i);
    pTiles[0x21]->Set(Tile::eUser5, 0.0f);
    pTiles[0x23]->Set(Tile::eUser5, -99999.0f);
    float fTile23 = min(fSpecularStartMax.uValue.f, max(fSpecularStartMin.uValue.f, BSShaderManager::fSpecularLODStartFade));
    pTiles[0x23]->Set(Tile::eUser5, (fTile23 - fSpecularStartMin.uValue.f) / (fSpecularStartMax.uValue.f - fSpecularStartMin.uValue.f) * 100.0f);
    pTiles[0x23]->Set(Tile::eUser5, 0.0f);
    pTiles[0x1B]->Set(Tile::eUser5, -99999.0f);
    pTiles[0x1B]->Set(Tile::eUser5, (SceneGraph::fNoLODFarDistancePct.uValue.f - 0.0f) * 100.0f);
    pTiles[0x1B]->Set(Tile::eUser5, 0.0f);
    pTiles[4]->Set(Tile::eUser5, -99999.0f);
    pTiles[4]->Set(Tile::eUser5, (Renderer::GetGamma() - fGammaMin.uValue.f) / (fGammaMax.uValue.f - fGammaMin.uValue.f) * 100.0f);
    pTiles[4]->Set(Tile::eUser5, 0.0f);
}

// FUNCTION PC1.2.1 0x00587480 XB1.2.1 ? PC1.2 0x00587450 PC1.1 0x0057AC30 PC1.0 0x0057AE00 XB1.0 ?.
// Name src: Gamebryo 2.0.
// FUNCTION PC1.2.1 0x005DDCE0 XB1.2.1 ? PC1.2 0x005DDAD0 PC1.1 0x005D0200 PC1.0 0x005D0380 XB1.0 ?.
// FUNCTION PC1.2.1 0x00587470 XB1.2.1 ? PC1.2 0x00587440 PC1.1 0x0057AC20 PC1.0 0x0057ADF0 XB1.0 ?.
template class NiTListBase<DFALL<VideoMenu::VideoRes>,VideoMenu::VideoRes>;

// Name src: Gamebryo 2.0.
// FUNCTION PC1.2.1 0x005DEA80 XB1.2.1 ? PC1.2 0x005DE870 PC1.1 0x005D04E0 PC1.0 0x005D0660 XB1.0 ?.
// FUNCTION PC1.2.1 0x00587BB0 XB1.2.1 ? PC1.2 0x00587B80 PC1.1 0x0057B030 PC1.0 0x0057B210 XB1.0 ?.
// FUNCTION PC1.2.1 0x00587B00 XB1.2.1 ? PC1.2 0x00587AD0 PC1.1 0x0057AF50 PC1.0 0x0057B000 XB1.0 ?.
// FUNCTION PC1.2.1 0x00587940 XB1.2.1 ? PC1.2 0x00587910 PC1.1 0x0057ADD0 PC1.0 0x0057AFB0 XB1.0 ?.
template class NiTPointerListBase<DFALL<VideoMenu::VideoRes>,VideoMenu::VideoRes>;

// FUNCTION PC1.2.1 0x007C4B10 XB1.2.1 ? PC1.2 0x007D3530 PC1.1 0x00864680 PC1.0 0x008643D0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00863130 PC1.0 0x00863000 XB1.0 ?.
template class NiTPointerMap<unsigned long,TallGrassShaderProperty::CachedGrass *>;

// FUNCTION PC1.2.1 0x007C3550 XB1.2.1 ? PC1.2 0x007D1F70 PC1.1 0x008616C0 PC1.0 0x00861EC0 XB1.0 ?.

// INIT PC1.2.1 0x009FCE80 XB1.2.1 ? PC1.2 0x009FCBA0 PC1.1 0x009CEEE0 PC1.0 0x009BF130 XB1.0 ?.
// DEST PC1.2.1 0x00A25260 XB1.2.1 ? PC1.2 0x00A24F80 PC1.1 0x009F9C00 PC1.0 0x009E8580 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B748 XB1.2.1 ? PC1.2 0x00B3B748 PC1.1 0x00AFD238 PC1.0 0x00AE3C38 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sNormal("sNormal", "Normal");

// Whether warnings are shown.
// Shuts down the renderer subsystems.

// GLOBAL PC1.2.1 0x00B1487C XB1.2.1 ? PC1.2 0x00B1487C PC1.1 0x00AFD2AC PC1.0 0x00AE3CAC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iActorShadowIntMin;
// GLOBAL PC1.2.1 0x00B14884 XB1.2.1 ? PC1.2 0x00B14884 PC1.1 0x00AFD278 PC1.0 0x00AE3C78 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iActorShadowIntMax;
// GLOBAL PC1.2.1 0x00B1486C XB1.2.1 ? PC1.2 0x00B1486C PC1.1 0x00AFD28C PC1.0 0x00AE3C8C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iActorShadowExtMin;
// GLOBAL PC1.2.1 0x00B14874 XB1.2.1 ? PC1.2 0x00B14874 PC1.1 0x00AFD2C4 PC1.0 0x00AE3CC4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iActorShadowExtMax;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool VideoMenu::IsWellFormedMenu()
{
#ifdef XENON
    for (SInt32 i = 0; i < 7; i++)
#else
    for (SInt32 i = 0; i < 0x30; i++)
#endif
    {
        if (!pTiles[i])
            return false;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DEB80 XB1.2.1 0x82363A90 PC1.2 0x005DE970 PC1.1 0x005D05D0 PC1.0 0x005D0750 XB1.0 ?.
bool VideoMenu::Create()
{
#ifdef XENON
    // Xbox: gamma page only, plus the title update's version number from update:ersion.txt.
    Menu* pOld = (Menu*)Tile::GetMenuByClass(Interface::eVideoMenu);
    if (pOld)
        delete pOld;
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    float fDepth = Tile::GetMaximumDepth();
    Tile* pTile = pManager->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Options\\video_menu.xml");
    Menu* pBase = pTile->GetMenu();
    if (!pBase)
        return false;
    if (pBase->GetClass() == 0x3FA)
    {
        pBase->SetMenuTile(dynamic_cast<TileMenu*>(pTile));
        VideoMenu* pMenu = dynamic_cast<VideoMenu*>(pBase);
        if (!pMenu->IsWellFormedMenu())
            return false;
        if (pTile->GetFloat(Tile::eStackingType) == 6006.0f || pTile->GetFloat(Tile::eStackingType) == 102.0f)
            pTile->Set(Tile::eDepth, fDepth);
        fOpenGamma = Renderer::fGamma.uValue.f;
        if (!Renderer::bGammaSupport)
            pMenu->pTiles[4]->Set(Tile::eUser13, 1.0f);
        pMenu->UpdateGammaSlider();
        pMenu->pTiles[1]->Set(Tile::eUser5, -99999.0f);
        pMenu->pTiles[1]->Set(Tile::eUser5, 0.0f);
        Tile* pAnchor = pMenu->pTiles[6]->GetParent();
        SInt32 iX = (SInt32)pAnchor->GetFloat(Tile::eX);
        SInt32 iY = (SInt32)(pAnchor->GetFloat(Tile::eY) + pAnchor->GetFloat(Tile::eUser1));
        TileText* pVersion = new TileText(0);
        pVersion->Init(pTile, "version_number", 0);
        pVersion->Set(Tile::eX, (float)(iX + 15));
        pVersion->Set(Tile::eY, (float)(iY - 40));
        pVersion->Set(Tile::eDepth, 22.0f);
        pVersion->Set(Tile::eFont, 3.0f);
        char acVersion[0x104];
        BSFile* pFile = new BSFile("update:\\version.txt", NiFile::READ_ONLY, 0x2800, false, 0);
        if (pFile && pFile->Exists() && pFile->Open(false, false))
        {
            pFile->GetLine(acVersion, sizeof(acVersion), '\r');
            pVersion->Set(Tile::eString, acVersion);
        }
        else
            pVersion->Set(Tile::eString, "1.0");
        pBase->PrepForVisibility(0);
        return true;
    }
    if (pBase->GetMenuTile())
        delete pBase;
    return false;
#else
    Menu* pOld = (Menu*)Tile::GetMenuByClass(Interface::eVideoMenu);
    if (pOld)
        delete pOld;
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    float fDepth = Tile::GetMaximumDepth();
#ifdef VIBLIVION
    // The port's menu in place of the retail file; a menu of another shape (a mod's) loads as it is. The Game Feel page
    // has no retail file: it always loads.
    SettingsPage* pPage = s_bGameFeelNext ? NewGameFeelPage() : IsRetailFile() ? NewPage() : 0;
    Tile* pTile = pPage ? pManager->GetMenusRoot()->ReadXMLText("Data\\Menus\\Options\\video_menu_port.xml", pPage->XML().c_str()) : 0;
    if (!pTile)
    {
        delete pPage;
        pPage = 0;
        pTile = pManager->GetMenusRoot()->ReadFile("Data\\Menus\\Options\\video_menu.xml");
    }
    if (!pTile)
        return false;
#else
    Tile* pTile = pManager->GetMenusRoot()->ReadFile("Data\\Menus\\Options\\video_menu.xml");
#endif
    Menu* pBase = pTile->GetMenu();
#ifdef VIBLIVION
    if (pPage && (!pBase || pBase->GetClass() != 0x3FA))
    {
        delete pPage;
        pPage = 0;
    }
#endif
    if (!pBase)
        return false;
    if (pBase->GetClass() == 0x3FA)
    {
        pBase->SetMenuTile(dynamic_cast<TileMenu*>(pTile));
        VideoMenu* pMenu = dynamic_cast<VideoMenu*>(pBase);
#ifdef VIBLIVION
        if (pPage)
            return pMenu->CreateModern(pPage, fDepth);
#endif
        if (!pMenu->IsWellFormedMenu())
        {
            Warning("Video Menu Creation Failed... Are your menu and art resources up to date?");
            return false;
        }
        if (pTile->GetFloat(Tile::eStackingType) == 6006.0f || pTile->GetFloat(Tile::eStackingType) == 102.0f)
            pTile->Set(Tile::eDepth, fDepth);
        pMenu->bValidate = 1;
        if (!Renderer::bDrawShadows.uValue.b)
        {
            Renderer::bDoStaticAndArchShadows.uValue.b = 0;
            Renderer::bDoActorShadows.uValue.b = 0;
        }
        pMenu->SetOnOffText(pMenu->pTiles[8], BSShaderManager::bDisplayLODLand);
        pMenu->SetOnOffText(pMenu->pTiles[9], Renderer::bActorSelfShadowing.uValue.b);
        pMenu->SetOnOffText(pMenu->pTiles[0x14], Renderer::bShadowsOnGrass.uValue.b);
        pMenu->SetOnOffText(pMenu->pTiles[0xA], Renderer::QDoCanopyShadowPass());
        pMenu->SetOnOffText(pMenu->pTiles[0x25], Renderer::GetHighDynamicRange());
        pMenu->SetOnOffText(pMenu->pTiles[0x27], TESWaterSystem::bUseWaterReflections.uValue.b);
        pMenu->SetOnOffText(pMenu->pTiles[0x1D], bDisplayLODBuildings.uValue.b);
        pMenu->SetOnOffText(pMenu->pTiles[0x1E], bDisplayLODTrees.uValue.b);
        pMenu->SetOnOffText(pMenu->pTiles[0x28], TESWaterSystem::bUseWaterDisplacements.uValue.b);
        pMenu->SetOnOffText(pMenu->pTiles[0x29], BSShaderManager::bDynamicWindowReflections);
        pMenu->SetOnOffText(pMenu->pTiles[0x2E], Renderer::GetUseBlurShader());
        pMenu->ValidateLOD(BSShaderManager::bDisplayLODLand);
        pMenu->eCurrentTextureSize = (VideoMenu::TextureSize)g_iTexMipMapSkip;
        if (TESObjectCELL::fDecalLifetime.uValue.f > 0.0f)
            pMenu->eCurrentBloodDecalLevel = (VideoMenu::BloodDecalLevel)((Renderer::bDecalsOnSkinnedGeometry.uValue.b != 0) + 1);
        else
            pMenu->eCurrentBloodDecalLevel = VideoMenu::BD_OFF;
        if (BSShaderManager::eShaderLevel < 5)
        {
            pMenu->pTiles[0x2F]->Set(Tile::eUser1, 1.0f);
            pMenu->eCurrentShadowFilterLevel = VideoMenu::BD_OFF;
        }
        else if (Renderer::GetShadowFilter() == 2)
            pMenu->eCurrentShadowFilterLevel = VideoMenu::BD_HIGH;
        else
            pMenu->eCurrentShadowFilterLevel = (VideoMenu::BloodDecalLevel)(Renderer::GetShadowFilter() == 1);
        pMenu->eCurrentWaterDetailLevel = (VideoMenu::WaterDetailLevel)(TESWaterSystem::bUseWaterHiRes.uValue.b != 0);
        pMenu->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)(Renderer::iMultiSamples.uValue.i > 1 ? Renderer::iMultiSamples.uValue.i : 0);
        if (!IsMultiSampleTypeSupported(pMenu->eCurrentAntiAliasingLevel))
            pMenu->eCurrentAntiAliasingLevel = (_D3DMULTISAMPLE_TYPE)0;
        pMenu->SetAntiAliasingText();
#ifdef VIBLIVION
        Main::SnapshotVideoSettings();
#endif
#ifndef XENON // Xenon has a fixed output mode: no adapter mode list
        UInt32 uiModes = g_pkD3D9->GetAdapterModeCount(Renderer::iAdapter.uValue.u, D3DFMT_X8R8G8B8);
        for (UInt32 i = 0; i < uiModes; i++)
        {
            D3DDISPLAYMODE kMode;
            g_pkD3D9->EnumAdapterModes(Renderer::iAdapter.uValue.u, D3DFMT_X8R8G8B8, i, &kMode);
            VideoRes kRes;
            kRes.uiWidth = kMode.Width;
            kRes.uiHeight = kMode.Height;
            if (!pMenu->xResolutions.FindPos(kRes) && kRes.uiHeight * kRes.uiWidth >= 0x4B000)
                pMenu->xResolutions.AddHead(kRes);
        }
#endif
        VideoRes kScreen;
        kScreen.uiWidth = Renderer::iScreenWidth;
        kScreen.uiHeight = Renderer::iScreenHeight;
#if defined(VIBLIVION) && !defined(__SWITCH__)
        // Native first in the list, and the choice while it is on.
        VideoRes kNative;
        kNative.uiWidth = 0;
        kNative.uiHeight = 0;
        pMenu->xResolutions.AddHead(kNative);
        if (bNativeResolution.uValue.b)
            kScreen = kNative;
        else
        {
            kScreen.uiWidth = Renderer::iINIScreenWidth.uValue.u;
            kScreen.uiHeight = Renderer::iINIScreenHeight.uValue.u;
        }
#endif
        pMenu->pCurrentRes = pMenu->xResolutions.FindPos(kScreen);
#if defined(VIBLIVION) && !defined(__SWITCH__)
        // A size no mode has (a resized window) is listed as it is.
        if (!pMenu->pCurrentRes && kScreen.uiWidth >= 640 && kScreen.uiHeight >= 480)
        {
            pMenu->xResolutions.AddTail(kScreen);
            pMenu->pCurrentRes = pMenu->xResolutions.GetTailPos();
        }
#endif
        if (!pMenu->pCurrentRes)
            pMenu->pCurrentRes = pMenu->xResolutions.GetHeadPos();
        pMenu->SetResolutionText();
        pMenu->pTiles[0x1F]->Set(Tile::eUser1, (float)iActorShadowIntMin.uValue.i);
        pMenu->pTiles[0x1F]->Set(Tile::eUser2, (float)iActorShadowIntMax.uValue.i);
        pMenu->pTiles[0x1F]->Set(Tile::eUser3, 1.0f);
        pMenu->pTiles[0x1F]->Set(Tile::eUser4, (float)((iActorShadowIntMax.uValue.i - iActorShadowIntMin.uValue.i) / 4));
        pMenu->pTiles[0x21]->Set(Tile::eUser1, (float)iActorShadowExtMin.uValue.i);
        pMenu->pTiles[0x21]->Set(Tile::eUser2, (float)iActorShadowExtMax.uValue.i);
        pMenu->pTiles[0x21]->Set(Tile::eUser3, 1.0f);
        pMenu->pTiles[0x21]->Set(Tile::eUser4, (float)((iActorShadowExtMax.uValue.i - iActorShadowExtMin.uValue.i) / 4));
        if (!Renderer::bGammaSupport)
            pMenu->pTiles[4]->Set(Tile::eUser13, 1.0f);
        pMenu->SetSliderValues();
        pMenu->pTiles[1]->Set(Tile::eUser5, -99999.0f);
        pMenu->pTiles[1]->Set(Tile::eUser5, 0.0f);
        VideoMenu::bLODChangedStatus = 0;
        pMenu->bOriginalLODStatus = bDisplayLODLandINI.uValue.b;
        VideoMenu::ucMessageFlags = 0;
        if (!Renderer::QDoImageSpaceEffects() || !Renderer::bFloatBlend)
        {
            pMenu->pTiles[0x25]->Set(Tile::eUser1, 1.0f);
            if (pMenu->pTiles[0x25])
                pMenu->pTiles[0x25]->Set(Tile::eString, sOffButtonText.uValue.str);
        }
        if (BSShaderManager::eShaderLevel < 5)
        {
            pMenu->pTiles[0x14]->Set(Tile::eUser1, 1.0f);
            if (pMenu->pTiles[0x14])
                pMenu->pTiles[0x14]->Set(Tile::eString, sOffButtonText.uValue.str);
        }
        pBase->PrepForVisibility(0);
        return true;
    }
    if (pBase->GetMenuTile())
        delete pBase;
    return false;
#endif
}

// Stores a non-negative value in a global and flags it as changed. Names unknown.

extern float g_afLightSlotOutput[3][4];

// Releases the grass pools belonging to one id from every cache entry.

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SInt32 Renderer::GetShadowFilter()
{
    return iShadowFilter.uValue.i;
}
