// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESWater.cpp).
#include "BSShared/BSAssert.h"
#include "BSHavok/bhkBlendController.h"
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
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderProperty.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFlipController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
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
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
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
#include "TESShared/GlobalFunc.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/Renderer.h"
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
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "BSShader/SkyShader.h"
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
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "TESShared/DistantLODLoader.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/BSShader.h"
#ifdef VIBLIVION
#include "FpsUnlock.h"
#endif

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DFFE0 XB1.2.1 ? PC1.2 0x009DFD00 PC1.1 0x009A5A00 PC1.0 0x0099EA20 XB1.0 ?.
// DEST PC1.2.1 0x00A1A600 XB1.2.1 ? PC1.2 0x00A1A320 PC1.1 0x009F0EF0 PC1.0 0x009DF870 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B070F0 XB1.2.1 ? PC1.2 0x00B070F0 PC1.1 0x00AF0A24 PC1.0 0x00AD986C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sSurfaceTexture("sSurfaceTexture:Water", "water");
// GLOBAL PC1.2.1 0x00B35220 XB1.2.1 ? PC1.2 0x00B35220 PC1.1 0x00AF0928 PC1.0 0x00AD9770 XB1.0 ?. Name src: OR PDB
TESWaterForm* TESWaterSystem::pCurrentWaterType;

// INIT PC1.2.1 0x009DFB60 XB1.2.1 ? PC1.2 0x009DF880 PC1.1 0x009A5880 PC1.0 0x0099E8A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A3C0 XB1.2.1 ? PC1.2 0x00A1A0E0 PC1.1 0x009F0E30 PC1.0 0x009DF7B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07090 XB1.2.1 ? PC1.2 0x00B07090 PC1.1 0x00AF09A0 PC1.0 0x00AD97E8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::bUseWaterDisplacements("bUseWaterDisplacements:Water", true);
// INIT PC1.2.1 0x009DFBC0 XB1.2.1 ? PC1.2 0x009DF8E0 PC1.1 0x009A58A0 PC1.0 0x0099E8C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A3F0 XB1.2.1 ? PC1.2 0x00A1A110 PC1.1 0x009F0E40 PC1.0 0x009DF7C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07098 XB1.2.1 ? PC1.2 0x00B07098 PC1.1 0x00AF0978 PC1.0 0x00AD97C0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::bUseWaterLOD("bUseWaterLOD:Water", true);
// INIT PC1.2.1 0x009DFC20 XB1.2.1 ? PC1.2 0x009DF940 PC1.1 0x009A58C0 PC1.0 0x0099E8E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A420 XB1.2.1 ? PC1.2 0x00A1A140 PC1.1 0x009F0E50 PC1.0 0x009DF7D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B070A0 XB1.2.1 ? PC1.2 0x00B070A0 PC1.1 0x00AF0A14 PC1.0 0x00AD985C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::bUseWaterDepth("bUseWaterDepth:Water", true);
// INIT PC1.2.1 0x009DFC80 XB1.2.1 ? PC1.2 0x009DF9A0 PC1.1 0x009A58E0 PC1.0 0x0099E900 XB1.0 ?.
// DEST PC1.2.1 0x00A1A450 XB1.2.1 ? PC1.2 0x00A1A170 PC1.1 0x009F0E60 PC1.0 0x009DF7E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B070A8 XB1.2.1 ? PC1.2 0x00B070A8 PC1.1 0x00AF0944 PC1.0 0x00AD978C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::iAnimFPS("uSurfaceFPS:Water", (SInt32)0x0000000C);
// INIT PC1.2.1 0x009DFCE0 XB1.2.1 ? PC1.2 0x009DFA00 PC1.1 0x009A5900 PC1.0 0x0099E920 XB1.0 ?.
// DEST PC1.2.1 0x00A1A480 XB1.2.1 ? PC1.2 0x00A1A1A0 PC1.1 0x009F0E70 PC1.0 0x009DF7F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B070B0 XB1.2.1 ? PC1.2 0x00B070B0 PC1.1 0x00AF09D4 PC1.0 0x00AD981C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::iNearWaterRadius("uNearWaterRadius:Water", (SInt32)0x000003E8);
// INIT PC1.2.1 0x009DFD40 XB1.2.1 ? PC1.2 0x009DFA60 PC1.1 0x009A5920 PC1.0 0x0099E940 XB1.0 ?.
// DEST PC1.2.1 0x00A1A4B0 XB1.2.1 ? PC1.2 0x00A1A1D0 PC1.1 0x009F0E80 PC1.0 0x009DF800 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B070B8 XB1.2.1 ? PC1.2 0x00B070B8 PC1.1 0x00AF0A34 PC1.0 0x00AD987C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::iNearWaterPoints("uNearWaterPoints:Water", (SInt32)0x00000008);
// INIT PC1.2.1 0x009DFDA0 XB1.2.1 ? PC1.2 0x009DFAC0 PC1.1 0x009A5940 PC1.0 0x0099E960 XB1.0 ?.
// DEST PC1.2.1 0x00A1A4E0 XB1.2.1 ? PC1.2 0x00A1A200 PC1.1 0x009F0E90 PC1.0 0x009DF810 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B070C0 XB1.2.1 ? PC1.2 0x00B070C0 PC1.1 0x00AF0A0C PC1.0 0x00AD9854 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::fNearWaterUnderFreq("fNearWaterUnderwaterFreq:Water", 0.3f);
// INIT PC1.2.1 0x009DFE00 XB1.2.1 ? PC1.2 0x009DFB20 PC1.1 0x009A5960 PC1.0 0x0099E980 XB1.0 ?.
// DEST PC1.2.1 0x00A1A510 XB1.2.1 ? PC1.2 0x00A1A230 PC1.1 0x009F0EA0 PC1.0 0x009DF820 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B070C8 XB1.2.1 ? PC1.2 0x00B070C8 PC1.1 0x00AF0A48 PC1.0 0x00AD9890 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::fNearWaterUnderVolMult("fNearWaterUnderwaterVolume:Water", 0.9f);
// INIT PC1.2.1 0x009DFE60 XB1.2.1 ? PC1.2 0x009DFB80 PC1.1 0x009A5980 PC1.0 0x0099E9A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A540 XB1.2.1 ? PC1.2 0x00A1A260 PC1.1 0x009F0EB0 PC1.0 0x009DF830 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B070D0 XB1.2.1 ? PC1.2 0x00B070D0 PC1.1 0x00AF09C0 PC1.0 0x00AD9808 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::fNearWaterIndoorTol("fNearWaterIndoorTolerance:Water", 512.0f);
// INIT PC1.2.1 0x009DFEC0 XB1.2.1 ? PC1.2 0x009DFBE0 PC1.1 0x009A59A0 PC1.0 0x0099E9C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A570 XB1.2.1 ? PC1.2 0x00A1A290 PC1.1 0x009F0EC0 PC1.0 0x009DF840 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B070D8 XB1.2.1 ? PC1.2 0x00B070D8 PC1.1 0x00AF09B8 PC1.0 0x00AD9800 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::fNearWaterOutdoorTol("fNearWaterOutdoorTolerance:Water", 1024.0f);
// INIT PC1.2.1 0x009DFF20 XB1.2.1 ? PC1.2 0x009DFC40 PC1.1 0x009A59C0 PC1.0 0x0099E9E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A5A0 XB1.2.1 ? PC1.2 0x00A1A2C0 PC1.1 0x009F0ED0 PC1.0 0x009DF850 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B070E0 XB1.2.1 ? PC1.2 0x00B070E0 PC1.1 0x00AF093C PC1.0 0x00AD9784 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::iNumDepthGrids("uNumDepthGrids:Water", (SInt32)0x00000003);
// INIT PC1.2.1 0x009DF780 XB1.2.1 ? PC1.2 0x009DF4A0 PC1.1 0x009A5700 PC1.0 0x0099E720 XB1.0 ?.
// DEST PC1.2.1 0x00A1A1E0 XB1.2.1 ? PC1.2 0x00A19F00 PC1.1 0x009F0D80 PC1.0 0x009DF700 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07040 XB1.2.1 ? PC1.2 0x00B07040 PC1.1 0x00AF0A3C PC1.0 0x00AD9884 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWater::fSurfaceTileSize("fSurfaceTileSize:Water", 2048.0f);
// INIT PC1.2.1 0x009DF7E0 XB1.2.1 ? PC1.2 0x009DF500 PC1.1 0x009A5720 PC1.0 0x0099E740 XB1.0 ?.
// DEST PC1.2.1 0x00A1A210 XB1.2.1 ? PC1.2 0x00A19F30 PC1.1 0x009F0D90 PC1.0 0x009DF710 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07048 XB1.2.1 ? PC1.2 0x00B07048 PC1.1 0x00AF09B0 PC1.0 0x00AD97F8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWater::fTileTextureDivisor("fTileTextureDivisor:Water", 4.75f);
// INIT PC1.2.1 0x009DF840 XB1.2.1 ? PC1.2 0x009DF560 PC1.1 0x009A5740 PC1.0 0x0099E760 XB1.0 ?.
// DEST PC1.2.1 0x00A1A240 XB1.2.1 ? PC1.2 0x00A19F60 PC1.1 0x009F0DA0 PC1.0 0x009DF720 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07050 XB1.2.1 ? PC1.2 0x00B07050 PC1.1 0x00AF09A8 PC1.0 0x00AD97F0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::bUseWaterShader("bUseWaterShader:Water", true);
// INIT PC1.2.1 0x009DF8A0 XB1.2.1 ? PC1.2 0x009DF5C0 PC1.1 0x009A5760 PC1.0 0x0099E780 XB1.0 ?.
// DEST PC1.2.1 0x00A1A270 XB1.2.1 ? PC1.2 0x00A19F90 PC1.1 0x009F0DB0 PC1.0 0x009DF730 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07058 XB1.2.1 ? PC1.2 0x00B07058 PC1.1 0x00AF0964 PC1.0 0x00AD97AC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::bUseWaterHiRes("bUseWaterHiRes:Water", false);
// INIT PC1.2.1 0x009DF900 XB1.2.1 ? PC1.2 0x009DF620 PC1.1 0x009A5780 PC1.0 0x0099E7A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A2A0 XB1.2.1 ? PC1.2 0x00A19FC0 PC1.1 0x009F0DC0 PC1.0 0x009DF740 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07060 XB1.2.1 ? PC1.2 0x00B07060 PC1.1 0x00AF0A04 PC1.0 0x00AD984C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::bUseWaterReflections("bUseWaterReflections:Water", true);
// INIT PC1.2.1 0x009DF960 XB1.2.1 ? PC1.2 0x009DF680 PC1.1 0x009A57A0 PC1.0 0x0099E7C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A2D0 XB1.2.1 ? PC1.2 0x00A19FF0 PC1.1 0x009F0DD0 PC1.0 0x009DF750 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07068 XB1.2.1 ? PC1.2 0x00B07068 PC1.1 0x00AF09F8 PC1.0 0x00AD9840 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::bUseWaterReflectionsActors("bUseWaterReflectionsActors:Water", false);
// INIT PC1.2.1 0x009DF9C0 XB1.2.1 ? PC1.2 0x009DF6E0 PC1.1 0x009A57C0 PC1.0 0x0099E7E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A300 XB1.2.1 ? PC1.2 0x00A1A020 PC1.1 0x009F0DE0 PC1.0 0x009DF760 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07070 XB1.2.1 ? PC1.2 0x00B07070 PC1.1 0x00AF0950 PC1.0 0x00AD9798 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::bUseWaterReflectionsTrees("bUseWaterReflectionsTrees:Water", false);
// INIT PC1.2.1 0x009DFA20 XB1.2.1 ? PC1.2 0x009DF740 PC1.1 0x009A57E0 PC1.0 0x0099E800 XB1.0 ?.
// DEST PC1.2.1 0x00A1A330 XB1.2.1 ? PC1.2 0x00A1A050 PC1.1 0x009F0DF0 PC1.0 0x009DF770 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07078 XB1.2.1 ? PC1.2 0x00B07078 PC1.1 0x00AF09E0 PC1.0 0x00AD9828 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::bUseWaterReflectionsStatics("bUseWaterReflectionsStatics:Water", false);
// INIT PC1.2.1 0x009DFA80 XB1.2.1 ? PC1.2 0x009DF7A0 PC1.1 0x009A5800 PC1.0 0x0099E820 XB1.0 ?.
// DEST PC1.2.1 0x00A1A360 XB1.2.1 ? PC1.2 0x00A1A080 PC1.1 0x009F0E00 PC1.0 0x009DF780 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07080 XB1.2.1 ? PC1.2 0x00B07080 PC1.1 0x00AF09CC PC1.0 0x00AD9814 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::bUseWaterReflectionsMisc("bUseWaterReflectionsMisc:Water", false);

// INIT PC1.2.1 0x009DFF80 XB1.2.1 ? PC1.2 0x009DFCA0 PC1.1 0x009A59E0 PC1.0 0x0099EA00 XB1.0 ?.
// DEST PC1.2.1 0x00A1A5D0 XB1.2.1 ? PC1.2 0x00A1A2F0 PC1.1 0x009F0EE0 PC1.0 0x009DF860 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B070E8 XB1.2.1 ? PC1.2 0x00B070E8 PC1.1 0x00AF0990 PC1.0 0x00AD97D8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWaterSystem::iDepthRange("uDepthRange:Water", (SInt32)0x0000007D);
#ifdef VIBLIVION
SInt32 TESWaterSystem::GetDepthRange()
{
    return iDepthRange.uValue.i;
}
#endif

// Sky accessors emitted in this file.

// Sunrise begin cache of GetSunriseBegin.
// GLOBAL PC1.2.1 0x00B35238 XB1.2.1 ? PC1.2 0x00B35238 PC1.1 0x00AF0A5C PC1.0 0x00AD98A4 XB1.0 ?. Name src: inferred
float fcache;

// Sunset end cache of GetSunsetEnd.
// GLOBAL PC1.2.1 0x00B35244 XB1.2.1 ? PC1.2 0x00B35244 PC1.1 0x00AF0A68 PC1.0 0x00AD98B0 XB1.0 ?. Name src: inferred
float g_fSunsetEnd;

// GLOBAL PC1.2.1 0x00B3521D XB1.2.1 0x82AF0465 PC1.2 0x00B3521D PC1.1 0x00AF0924 PC1.0 0x00AD976C XB1.0 ?. Name src: OR PDB
bool TESWaterSystem::bUpdateCell;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00499FF0 XB1.2.1 ? PC1.2 0x00499E70 PC1.1 0x00492CE0 PC1.0 0x00493020 XB1.0 ?.
void TESWater::Hide()
{
    bOn = false;
    spWaterNode->SetAppCulled(true);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0049A000 XB1.2.1 0x821C9CA0 PC1.2 0x00499E80 PC1.1 0x00492CF0 PC1.0 0x00493030 XB1.0 ?.
void TESWater::UpdateFromCell(TESObjectCELL* apCell)
{
    if (apCell != pWaterCell)
    {
        if (apCell && spaWaterGeometry)
        {
            apCell->GetWaterType();
            NiPoint3 center;
            center.x = (float)((apCell->GetDataX() << 12) + 0x800);
            center.y = (float)((apCell->GetDataY() << 12) + 0x800);
            if (apCell->HasWater())
                center.z = apCell->GetWaterHeight();
            else
                center.z = 0.0f;
            spWaterNode->SetTranslate(center);
            this->spWaterNode->Update(0.0f, true);
        }
        this->pWaterCell = apCell;
    }
    if (apCell && apCell->HasWater())
    {
        bOn = true;
        spWaterNode->SetAppCulled(false);
    }
    else
    {
        this->bOn = false;
        spWaterNode->SetAppCulled(true);
    }
    if (pPlayer->GetParentCell() == apCell && apCell && apCell->HasWater())
        TESWaterSystem::bUpdateCell = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049D1A0 XB1.2.1 0x821C9BB0 PC1.2 0x0049D020 PC1.1 0x004946C0 PC1.0 0x004947C0 XB1.0 ?.
void TESWater::Unload()
{
    if (!bLoaded)
        return;
    this->bLoaded = false;
    delete (UInt8*)pSurfaceTextureName;
    DeleteWaterGeometry();
    if (spWaterNode)
    {
        NiNode* pNode = this->spWaterNode;
        NiNode* pParent = pNode->GetParent();
        if (pParent)
        {
            pParent->DetachChild(pNode);
        }
        spWaterNode = 0;
    }
    spSurfaceTexture = 0;
    spFlipControl = 0;
    spWaterAlphaProp = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049CA50 XB1.2.1 0x821CC960 PC1.2 0x0049C8D0 PC1.1 0x00493F90 PC1.0 0x00494070 XB1.0 ?.
void TESWater::DeleteWaterGeometry()
{
    if (!spaWaterGeometry)
        return;
    UInt32 uiwaters = iSurfaceTileCount * iSurfaceTileCount;
    for (UInt32 i = 0; i < uiwaters; i++)
    {
        NiAVObject* pobj = this->spaWaterGeometry[i];
        if (pobj)
        {
            NiNode* pparent = pobj->GetParent();
            if (pparent)
            {
                pparent->DetachChild(pobj);
            }
            spaWaterGeometry[i] = 0;
        }
    }
    delete[] spaWaterGeometry;
    spaWaterGeometry = 0;
}

// Takes a render target and clears it to gray.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049CB40 XB1.2.1 0x821CCFF0 PC1.2 0x0049C9C0 PC1.1 0x00494080 PC1.0 0x00494160 XB1.0 ?.
BSRenderedTexture* TESWaterSystem::InitializeGreyTexture()
{
    SetDeviceThreadMode(3);
    NiColorA tmpcolor(0.0f, 0.0f, 0.0f, 0.0f);
    BSRenderedTexture* pTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_TESWATER_GREY);
    ((NiRenderer*)BSShaderManager::pRenderer)->GetBackgroundColor(tmpcolor);
    NiColorA kGray(0.5f, 0.5f, 0.5f, 1.0f);
    ((NiRenderer*)BSShaderManager::pRenderer)->SetBackgroundColor(kGray);
    BSRenderedTexture::StartOffscreen(7, pTexture->GetRenderTargetGroup());
    BSRenderedTexture::StopOffscreen();
    ((NiRenderer*)BSShaderManager::pRenderer)->SetBackgroundColor(tmpcolor);
    SetDeviceThreadMode(2);
    return pTexture;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESWater::Show()
{
    bOn = true;
    spWaterNode->SetAppCulled(false);
}

// FUNCTION PC1.2.1 0x0049E500 XB1.2.1 0x8215AB50 PC1.2 0x0049E380 PC1.1 0x00495DF0 PC1.0 0x00495EF0 XB1.0 ?.
TESWater::~TESWater()
{
    Unload();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0049B5F0 XB1.2.1 0x821CA698 PC1.2 0x0049B470 PC1.1 0x00495060 PC1.0 0x00495160 XB1.0 ?.
void TESWater::Move(SInt32 cellX, SInt32 cellY)
{
    NiPoint3 newcenter;
    newcenter.x = (float)(cellX << 12) + 2048.0f;
    newcenter.y = (float)(cellY << 12) + 2048.0f;
    newcenter.z = -1.0f;
    TESObjectCELL* pCell = tes->GetInterior();
    if (pCell)
    {
        if (!pCell->HasWater())
        {
            Hide();
            return;
        }
    }
    else
        pCell = tes->GetGridCellCell(cellX, cellY);
    if (pCell)
    {
        newcenter.z = pCell->GetWaterHeight();
        UpdateFromCell(pCell);
    }
    Show();
    spWaterNode->SetTranslate(newcenter);
    this->spWaterNode->Update(0.0f, false);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0049CBF0 XB1.2.1 0x821CD178 PC1.2 0x0049CA70 PC1.1 0x00494140 PC1.0 0x00494220 XB1.0 ?.
void TESWaterCullingProcess::Process(NiAVObject* object)
{
    TESObjectExtraData* extra = 0;
    for (UInt32 i = object->GetExtraDataSize(); i; )
    {
        i--;
        NiExtraData* data = object->m_ppkExtra[(UInt16)i];
        if (data)
        {
            TESObjectExtraData* found = NiIsKindOf(TESObjectExtraData, data) ? (TESObjectExtraData*)data : 0;
            if (found)
            {
                extra = found;
                break;
            }
        }
    }
    TESObjectREFR* ref;
    if (extra && (ref = extra->pReference) != 0)
    {
        switch (ref->GetObjectReference()->GetFormType())
        {
        case NPC__ID: case CREA_ID:
            if (TESWaterSystem::bUseWaterReflectionsActors.uValue.b)
                break;
            return;
        case TREE_ID: case FLOR_ID:
            if (TESWaterSystem::bUseWaterReflectionsTrees.uValue.b)
                break;
            return;
        case ACTI_ID: case CONT_ID: case DOOR_ID: case STAT_ID:
            if (TESWaterSystem::bUseWaterReflectionsStatics.uValue.b)
                break;
            return;
        case APPA_ID: case ARMO_ID: case BOOK_ID: case CLOT_ID: case INGR_ID: case MISC_ID:
        case WEAP_ID: case AMMO_ID: case SLGM_ID: case KEYM_ID: case ALCH_ID: case SGST_ID:
            if (TESWaterSystem::bUseWaterReflectionsMisc.uValue.b)
                break;
            return;
        }
    }
    if (!TESWaterSystem::GetPlayerUnderwater() && object->GetWorldBound().WhichSide(WaterPlane) == NiPlane::NEGATIVE_SIDE)
        return;
    NiCullingProcess::Process(object);
}

// GLOBAL PC1.2.1 0x00B06A2C XB1.2.1 0x82A704CC PC1.2 0x00B06A2C PC1.1 0x00AEF1F0 PC1.0 0x00AD84C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> uGridsToLoad;
// World origin of the depth map.
class WaterShader;

// Renders the land of the depth grids from above into the water depth texture, marking which grid cells hold
// water, and hands the texture to the water shader.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049A200 XB1.2.1 0x821C8130 PC1.2 0x0049A080 PC1.1 0x00492410 PC1.0 0x00492740 XB1.0 ?.
void TESWaterSystem::UpdateWaterDepth()
{
    UInt32 y = 0;
    if (!TESWaterSystem::bUseWaterShader.uValue.b || !BSShaderManager::bImageSpaceEffects || !TESWaterSystem::bUseWaterDepth.uValue.b
        || tes->GetInterior())
        return;
    SInt32 iColumn = 0;
    SInt32 iRow = 0;
    SInt32 iBorder = (SInt32)floor((float)(uGridsToLoad.uValue.u / TESWaterSystem::iNumDepthGrids.uValue.u));
    for (UInt32 x = 0; x < uGridsToLoad.UInt(); x++)
    {
        while (y < uGridsToLoad.UInt())
        {
            GridCell* ppCell = tes->GetGridCellA()->Get(x, y);
            if ((SInt32)x >= iBorder && (SInt32)y >= iBorder && x < uGridsToLoad.uValue.u - iBorder && y < uGridsToLoad.uValue.u - iBorder
                && ppCell && ppCell->pCell && ppCell->pCell->GetLand() && ppCell->pCell->HasWater())
                break;
            y++;
        }
        y = 0;
    }
    if (!spDepthMapTexture)
    {
        spDepthMapTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_TESWATER_DEPTH);
        BS_ASSERT_LINE(spDepthMapTexture, "C:\\Projects\\tes4\\TES Shared\\TESWater.cpp", 682);
    }
    UInt16 usMode = (UInt16)BSShaderManager::usRenderMode;
    BSShaderManager::SetRenderMode(5);
    NiPointer<NiCamera> spCamera = new NiCamera;
    NiMatrix3 kRotate;
    kRotate.FromEulerAnglesXYZ(-1.5707964f, -1.5707964f, 1.5707964f);
    NiFrustum kFrustum(false);
    kFrustum.m_fNear = 0.1f;
    float fLeft = (float)(SInt32)(TESWaterSystem::iNumDepthGrids.uValue.u * -2048);
    float fRight = (float)(SInt32)(TESWaterSystem::iNumDepthGrids.uValue.u << 11);
    kFrustum.m_fLeft = fLeft;
    kFrustum.m_fRight = fRight;
    kFrustum.m_fTop = fRight;
    kFrustum.m_fBottom = fLeft;
    kFrustum.m_fFar = 200000.0f;
    kFrustum.m_bOrtho = true;
    TESObjectCELL* pCurrent = tes->GetCurrentCell();
    if (pCurrent)
    {
        pCurrent = tes->GetCurrentCell();
        spCamera->m_kLocal.m_Translate = NiPoint3((float)((pCurrent->GetDataX() << 12) + 0x800),
            (float)((pCurrent->GetDataY() << 12) + 0x800), 100000.0f);
    }
    spCamera->SetRotate(kRotate);
    spCamera->SetViewFrustum(kFrustum);
    NiCullingProcess kCuller(0);
    spCamera->SetViewFrustum(kFrustum);
    spCamera->Update(0.0f, true);
    kCuller.SetCamera(spCamera);
    kCuller.SetFrustum(spCamera->GetViewFrustum());
    SetDeviceThreadMode(3);
    g_fShadowLightFogScale = (float)TESWaterSystem::iDepthRange.uValue.i;
    BSRenderedTexture::StartOffscreen(7, spDepthMapTexture->GetRenderTargetGroup());
    NiRenderer::GetRenderer()->SetCameraData(spCamera);
    NiRenderer::GetRenderer()->m_spAccum = BSShaderManager::GetAccumulator();
    BSShaderManager::GetAccumulator()->StartAccumulating(spCamera);
    BSShaderManager::GetAccumulator()->m_bClearZEnabled = true;
    for (UInt32 x = 0; x < uGridsToLoad.UInt(); x++)
    {
        for (UInt32 y = 0; y < uGridsToLoad.UInt(); y++)
        {
            GridCell* ppCell = tes->GetGridCellA()->Get(x, y);
            WaterShaderProperty* pProperty = (WaterShaderProperty*)ppCell->pWater->spaWaterGeometry[0]->GetProperty(NiProperty::SHADE);

            if ((SInt32)x < iBorder || (SInt32)y < iBorder || x >= uGridsToLoad.uValue.u - iBorder
                || y >= uGridsToLoad.uValue.u - iBorder || !ppCell->pCell || !ppCell->pCell->GetLand())
            {
                pProperty->bUseDepth = false;
                continue;
            }
            if (ppCell->pCell->HasWater())
            {
                pProperty->bUseDepth = true;
                for (SInt32 i = 0; i < 4; i++)
                {
                    NiNode* pQuad = (NiNode*)ppCell->pCell->QuadNodeChild(i, TESObjectCELL::QNC_LAND);
                    NiAVObject* pChild;
                    if (pQuad->GetArrayCount() && (pChild = pQuad->GetAt(0)) != 0)
                    {
                        BSShaderProperty* pShader = (BSShaderProperty*)pChild->GetProperty(NiProperty::SHADE);
                        if (pShader)
                        {
                            if ((SInt32)pShader->GetShaderPropertyType() >= 5 && (SInt32)pShader->GetShaderPropertyType() <= 10)
                                static_cast<BSShaderPPLightingProperty*>(pShader)->fWaterDepth
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                                    = (float)(100000.0f - (ppCell->pCell->GetWaterHeight() + 50.0f));
#else
                                    = (float)(100000.0 - (ppCell->pCell->GetWaterHeight() + 50.0));
#endif
                        }
                    }
                    pQuad->Cull(kCuller);
                }
            }
            else
                pProperty->bUseDepth = false;
            pProperty->uwTexOffsetX = iColumn;
            pProperty->uwTexOffsetY = iRow;
            if ((UInt32)++iColumn > TESWaterSystem::iNumDepthGrids.uValue.u - 1)
            {
                iRow++;
                iColumn = 0;
            }
        }
    }
    BSShaderManager::GetAccumulator()->bDrawOnFinish = true;
    BSShaderManager::GetAccumulator()->FinishAccumulating();
    BSRenderedTexture::StopOffscreen();
    BSShaderManager::SetRenderMode(usMode);
    g_fShadowLightFogScale = 0.0f;
    SetDeviceThreadMode(2);
    GridCell* ppCenter = tes->GetGridCellA()->Get(1, 1);
    WaterShader::pDepthOffset.b = (float)(ppCenter->pCell->GetDataX() << 12);
    WaterShader::pDepthOffset.a = (float)(ppCenter->pCell->GetDataY() << 12);
    if (g_pkWaterShader)
    {
        NiRenderedTexture* pDepthTexture = spDepthMapTexture ? spDepthMapTexture->m_spRenderedTexture
            : NiPointer<NiRenderedTexture>(0);
        g_pkWaterShader->pRefractionTexture = pDepthTexture;
    }
}

// INIT PC1.2.1 0x009DFAF0 XB1.2.1 ? PC1.2 0x009DF810 PC1.1 0x009A5850 PC1.0 0x0099E870 XB1.0 ?.
// DEST PC1.2.1 0x00A1A1B0 XB1.2.1 ? PC1.2 0x00A19ED0 PC1.1 0x009F0D50 PC1.0 0x009DF6D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35234 XB1.2.1 0x82AF1E14 PC1.2 0x00B35234 PC1.1 0x00AF0A00 PC1.0 0x00AD9848 XB1.0 ?. Name src: OR PDB
NiPointer<NiNode> TESWaterSystem::spLODWaterRoot;

// FUNCTION PC1.2.1 0x0049CD10 XB1.2.1 0x821C7068 PC1.2 0x0049CB90 PC1.1 0x004959C0 PC1.0 0x00495AC0 XB1.0 ?.
TESWaterSystem::TESWaterSystem()
{
    fBlendTimer = 0.0f;
    spCamera = 0;
    pWaterSound = 0;
    WaterShader::bDepth = TESWaterSystem::bUseWaterDepth.uValue.b;
    if (TESWaterSystem::bUseWaterDepth.uValue.b)
        WaterShader::iDepthTextureSize = TESWaterSystem::iNumDepthGrids.uValue.i << 5;
    spDepthMapTexture = 0;
    TESWaterSystem::bUpdateCell = true;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    if (!spWaterRoot)
    {
        spWaterRoot = new NiNode(0);
        spWaterRoot->SetName("WaterRoot");
        tes->GetRoot()->AttachChild(spWaterRoot, false);
    }
#else
    NiPointer<NiNode>& spRoot = spWaterRoot;
    if (!spRoot)
    {
        NiNode* node = new NiNode(0);
        if (spRoot.m_pObject != node)
        {
            if (spRoot.m_pObject) spRoot.m_pObject->DecRefCount();
            spRoot.m_pObject = node;
            if (node) node->IncRefCount();
        }
        spRoot->SetName("WaterRoot");
        tes->GetRoot()->AttachChild(spRoot, false);
    }
#endif
    float fZero = 0.0f;
    WaterShader::pShallowColor = NiColorA(0.0f, 0.5f, 0.5f, 1.0f);
    WaterShader::pDeepColor = NiColorA(0.0f, 0.0f, 0.1f, 1.0f);
    WaterShader::pReflectionColor = NiColorA(1.0f, 1.0f, 1.0f, 1.0f);
    WaterShader::fTile.r = (float)(SInt32)(TESWater::fSurfaceTileSize.uValue.f / (TESWater::fTileTextureDivisor.uValue.f * 128.0f));
    WaterShaderHeightMap::bUseWaterHiRes = TESWaterSystem::bUseWaterHiRes.uValue.b;
    TESWaterSystem::pCurrentWaterType = 0;
    pActiveWaterType = 0;
    pBlendToWaterType = 0;
    fWaterTypeBlendAmount = fZero;
    bUpdateWaterBlend = false;
    fLastWaterHeight = fZero;
    bForceWaterShaderUpdate = true;
}

// FUNCTION PC1.2.1 0x0049CFB0 XB1.2.1 0x821C7368 PC1.2 0x0049CE30 PC1.1 0x00495C60 PC1.0 0x00495D60 XB1.0 ?.
TESWaterSystem::~TESWaterSystem()
{
    DisableWaterSystem(true);
    spLODWaterRoot = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00498F70 XB1.2.1 0x821CA9E0 PC1.2 0x00498E30 PC1.1 0x00492160 PC1.0 0x00492470 XB1.0 ?.
NiTriShape* TESWaterSystem::CreateQuadShape(NiTriShapeData* data)
{
    return new NiTriShape(data);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00498F30 XB1.2.1 ? PC1.2 0x00498DF0 PC1.1 0x00492120 PC1.0 0x00492430 XB1.0 ?.
bool TESWaterSystem::EnableWaterSystem()
{
    bWaterEnabled = true;
    TESWaterSystem::bUpdateCell = true;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00498F40 XB1.2.1 ? PC1.2 0x00498E00 PC1.1 0x00492130 PC1.0 0x00492440 XB1.0 ?.
void TESWaterSystem::UpdateLastWaterHeight()
{
    TESObjectCELL* pwatercell = pPlayer->GetWaterCell(4096.0f);
    if (pwatercell)
        fLastWaterHeight = pwatercell->GetWaterHeight();
    else
        fLastWaterHeight = 0.0f;
}

// Resets the water to its unloaded state: no planes, no cell, no textures and no height range.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049AC60 XB1.2.1 0x821C9AF0 PC1.2 0x0049AAE0 PC1.1 0x00492C40 PC1.0 0x00492F80 XB1.0 ?.
void TESWater::Load()
{
    if (!bLoaded)
    {
        this->bLoaded = true;
        pSurfaceTextureName = 0;
        spaWaterGeometry = 0;
        bOn = 1;
        pWaterCell = 0;
        spSurfaceTexture = 0;
    }
    spFlipControl = 0;
    spWaterTexture = 0;
    fAnimEnd = fAnimStart = 3.402823466e+38f;
    fAnimTime = 0.0f;
}

// FUNCTION PC1.2.1 0x0049D140 XB1.2.1 ? PC1.2 0x0049CFC0 PC1.1 0x00494660 PC1.0 0x00494760 XB1.0 ?.
TESWater::TESWater()
{
    bLoaded = false;
    Load();
}

// GLOBAL PC1.2.1 0x00B0703C XB1.2.1 ? PC1.2 0x00B0703C PC1.1 0x00AC87A4 PC1.0 0x00AB31A4 XB1.0 ?. Name src: OR PDB
bool TESWaterSystem::bWaterEnabled = true;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0049A8B0 XB1.2.1 0x821C9318 PC1.2 0x0049A730 PC1.1 0x004942D0 PC1.0 0x004943D0 XB1.0 ?.
bool TESWaterSystem::DisableWaterSystem(bool bFreeMemory)
{
    bWaterEnabled = false;
    if (!bFreeMemory)
        return true;
    SetWaterMemoryContext(3);
    if (spReflectionTexture)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spReflectionTexture);
    if (spWaterHeightMapTexture)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spWaterHeightMapTexture);
    if (spWaterNormalMapTexture)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spWaterNormalMapTexture);
    if (spRainHeightMapTexture)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spRainHeightMapTexture);
    spReflectionTexture = 0;
    spWaterHeightMapTexture = 0;
    spWaterNormalMapTexture = 0;
    spRainHeightMapTexture = 0;
    if (g_pkWaterShader)
    {
        g_pkWaterShader->pNormalMapTexture = 0;
        g_pkWaterShader->pReflectionTexture = 0;
        g_pkWaterShader->pNoiseMap = 0;
    }
    if (g_pkWaterShaderHeightMap)
        g_pkWaterShaderHeightMap->FreeUpTextureMemory();
    if (g_pkWaterDisplacementShader)
        g_pkWaterDisplacementShader->FreeUpTextureMemory();
    NiTListItem<WadingWaterData*>* iter = WadingWaterList.m_pkHead;
    while (iter)
    {
        NiTListItem<WadingWaterData*>* next = (NiTListItem<WadingWaterData*>*)WadingWaterList.GetNextPos(iter);
        if (iter)
        {
        WadingWaterData* pNode = iter->m_element;
        if (pNode->spSimHeightMap)
            BSShaderManager::pTextureManager->ReturnRenderedTexture(pNode->spSimHeightMap);
        if (pNode->spSimNormalMap)
            BSShaderManager::pTextureManager->ReturnRenderedTexture(pNode->spSimNormalMap);
        pNode->spSimHeightMap = 0;
        pNode->spSimNormalMap = 0;
        WadingWaterList.RemovePos(iter);
        spWaterRoot->DetachChild(pNode->pWadingWaterGeometry);
        delete pNode;
        }
        iter = next;
    }
    if (pWaterSound)
    {
        pWaterSound->Release();
        delete pWaterSound;
        pWaterSound = 0;
    }
    spCamera = 0;
    if (spDepthMapTexture)
    {
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spDepthMapTexture);
        spDepthMapTexture = 0;
        if (g_pkWaterShader)
            g_pkWaterShader->pRefractionTexture = 0;
    }
    SetWaterMemoryContext(2);
    return true;
}

// GLOBAL PC1.2.1 0x00B35248 XB1.2.1 ? PC1.2 0x00B35248 PC1.1 0x00AF0A6C PC1.0 0x00AD98B4 XB1.0 ?. Name src: OR PDB
bool bWaterSoundPlaying;

// GLOBAL PC1.2.1 0x00B3521C XB1.2.1 ? PC1.2 0x00B3521C PC1.1 0x00AF092C PC1.0 0x00AD9774 XB1.0 ?. Name src: OR PDB
bool TESWaterSystem::bUnderWater;

// Updates the near water sound: indoors the closeness to the water level of the cell, outdoors the share of
// underwater land on a grid around the player, set how near the water is; the sound is moved towards the
// water side of the player and started or stopped with it.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049AD00 XB1.2.1 0x821C9E70 PC1.2 0x0049AB80 PC1.1 0x004947C0 PC1.0 0x004948C0 XB1.0 ?.
void TESWaterSystem::UpdateWaterSounds()
{
    TESObjectCELL* pcell;
    if (pPlayer)
        pcell = pPlayer->GetWaterCell((float)TESWaterSystem::iNearWaterRadius.uValue.u);
    else
        pcell = tes->GetCurrentCell();
    if (!appMain->GetAudioManager())
        return;
    if (pcell && pcell->HasWater())
    {
        float waterHeight = pcell->GetWaterHeight();
        NiPoint2 waterDirection = NiPoint2::ZERO;
        float underwaterRatio;
        if (pcell->GetInterior())
        {
            NiPoint3 kPlayerPos = pPlayer->GetData()->Location;
            float nearIndoorTol = TESWaterSystem::fNearWaterIndoorTol.uValue.f;
            if (TESWaterSystem::bUnderWater)
                underwaterRatio = 0.0f;
            else
            {
                waterHeight -= kPlayerPos.z;
                waterHeight = fabs(waterHeight);
                if (nearIndoorTol > waterHeight)
                {
                    underwaterRatio = (nearIndoorTol - waterHeight) / nearIndoorTol;
                    if (underwaterRatio > 1.0f)
                        underwaterRatio = 1.0f;
                }
                else
                    underwaterRatio = 0.0f;
            }
        }
        else
        {
            float numPoints = (float)TESWaterSystem::iNearWaterPoints.uValue.u;
            float nearRadius = (float)TESWaterSystem::iNearWaterRadius.uValue.u;
            NiPoint3 testPt = NiPoint3::ZERO;
            double nearOutdoorTol = TESWaterSystem::fNearWaterOutdoorTol.uValue.f;
            underwaterRatio = 0.0f;
            double dRadius = nearRadius;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fStep = (nearRadius + nearRadius) / (numPoints - 1.0f);
#else
            float fStep = (nearRadius + nearRadius) / (numPoints - 1.0);
#endif
            NiPoint3 kPlayerPos = pPlayer->GetData()->Location;
            TESObjectCELL* currentCell = 0;
            UInt32 numUnderwater = 0;
            for (SInt32 i = 0; i < numPoints; i++)
            {
                double dX = -dRadius + i * fStep;
                for (SInt32 j = 0; j < numPoints; j++)
                {
                    testPt = pPlayer->GetData()->Location;
                    float tmpHeight = 0.0f;
                    testPt.x += dX;
                    testPt.y += -dRadius + j * fStep;
                    float ptWaterHeight;
                    NiPoint3 testPt2 = testPt;
                    if (!currentCell || !currentCell->IsPointInCellExterior(testPt2))
                    {
                        NiPoint3 kFlat;
                        kFlat.x = testPt.x;
                        kFlat.y = testPt.y;
                        kFlat.z = 0.0f;
                        currentCell = tes->GetWorldSpace()->GetCellFromWorldCoord(kFlat);
                    }
                    if (currentCell)
                        ptWaterHeight = currentCell->GetWaterHeight();
                    else
                        ptWaterHeight = -FLT_MAX;
                    if (tes->GetLandHeight(testPt, tmpHeight) && ptWaterHeight > tmpHeight)
                    {
                        numUnderwater++;
                        waterDirection.x += testPt.x;
                        waterDirection.y += testPt.y;
                        if (TESWaterSystem::bDisplayWaterSoundPlacement)
                        {
                            NiTriShape* ppoint = MakeTriPoint(10.0f, NiColorA(0.0f, 1.0f, 0.0f, 0.0f));
                            ppoint->AttachProperty(TESPathGrid::GetVertexColorProperty());
                            float fZ = max(pcell->GetWaterHeight(), tmpHeight);
                            NiPoint3 kAt;
                            kAt.x = testPt.x;
                            kAt.y = testPt.y;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                            kAt.z = fZ + 10.0f;
#else
                            kAt.z = fZ + 10.0;
#endif
                            ppoint->SetTranslate(kAt);
                            tes->AddTempDebugObject(ppoint, 10.0f);
                        }
                    }
                    else if (TESWaterSystem::bDisplayWaterSoundPlacement)
                    {
                        NiTriShape* ppoint = MakeTriPoint(10.0f, NiColorA(0.0f, 0.0f, 1.0f, 0.0f));
                        ppoint->AttachProperty(TESPathGrid::GetVertexColorProperty());
                        float fZ = max(pcell->GetWaterHeight(), tmpHeight);
                        NiPoint3 kAt;
                        kAt.x = testPt.x;
                        kAt.y = testPt.y;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        kAt.z = fZ + 10.0f;
#else
                        kAt.z = fZ + 10.0;
#endif
                        ppoint->SetTranslate(kAt);
                        tes->AddTempDebugObject(ppoint, 10.0f);
                    }
                }
            }
            float fUnderwater = (float)numUnderwater;
            waterDirection /= fUnderwater;
            waterDirection.x -= pPlayer->GetData()->Location.x;
            waterDirection.y -= pPlayer->GetData()->Location.y;
            underwaterRatio = (fUnderwater + fUnderwater) / (numPoints * numPoints);
            if (TESWaterSystem::bUnderWater)
                underwaterRatio = 0.0f;
            else
            {
                waterHeight -= kPlayerPos.z;
                waterHeight = fabs(waterHeight);
                if (waterHeight < nearOutdoorTol)
                {
                    waterHeight = (nearOutdoorTol - waterHeight) / nearOutdoorTol;
                    underwaterRatio = waterHeight * underwaterRatio;
                    if (underwaterRatio > 1.0f)
                        underwaterRatio = 1.0f;
                }
                else
                    underwaterRatio = 0.0f;
            }
        }
        waterDirection.Unitize();
        float fOffset = (1.0f - underwaterRatio) * (float)TESWaterSystem::iNearWaterRadius.uValue.u;
        waterDirection.x = waterDirection.x * fOffset;
        waterDirection.y = waterDirection.y * fOffset;
        waterDirection.x += pPlayer->GetData()->Location.x;
        waterDirection.y = pPlayer->GetData()->Location.y + waterDirection.y;
        if (pWaterSound && !pWaterSound->IsValid())
        {
            delete pWaterSound;
            pWaterSound = 0;
        }
        if (pWaterSound)
        {
            if (TESWaterSystem::bDisplayWaterSoundPlacement)
            {
                NiPoint3 playerloc = pPlayer->GetLocationOnReference();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                playerloc.z += 10.0f;
#else
                playerloc.z += 10.0;
#endif
                NiPoint3 soundloc;
                soundloc.x = waterDirection.x;
                soundloc.y = waterDirection.y;
                soundloc.z = playerloc.z;
                NiTriShape* ppoint = MakeTriPoint(10.0f, NiColorA(1.0f, 0.0f, 0.0f, 0.0f));
                ppoint->AttachProperty(TESPathGrid::GetVertexColorProperty());
                ppoint->SetTranslate(soundloc);
                tes->AddTempDebugObject(ppoint, 10.0f);
                NiAVObject* pLine = MakeLine(playerloc, NiColorA(1.0f, 1.0f, 0.0f, 0.0f), soundloc,
                    NiColorA(1.0f, 1.0f, 0.0f, 0.0f));
                pLine->AttachProperty(TESPathGrid::GetVertexColorProperty());
                tes->AddTempDebugObject(pLine, 10.0f);
            }
            pWaterSound->SetPosition(waterDirection.x, waterDirection.y, pcell->GetWaterHeight());
            if (pWaterSound->IsPlaying() && underwaterRatio <= 0.0f)
            {
                bWaterSoundPlaying = false;
                pWaterSound->Stop();
                pWaterSound->Release();
                delete pWaterSound;
                pWaterSound = 0;
            }
            else if (!pWaterSound->IsPlaying() && underwaterRatio > 0.0f)
            {
                bWaterSoundPlaying = true;
                pWaterSound->Play(true);
            }
        }
        else if (underwaterRatio > 0.0f && TESWaterSystem::pCurrentWaterType && TESWaterSystem::pCurrentWaterType->GetWaterSound())
            pWaterSound = appMain->GetAudioManager()->GetSoundHandle(TESWaterSystem::pCurrentWaterType->GetWaterSound()->GetFormID(), 0x12, 0);
    }
    else if (bWaterSoundPlaying && pWaterSound)
    {
        bWaterSoundPlaying = false;
        pWaterSound->Stop();
    }
    TESWaterSystem::bDisplayWaterSoundPlacement = false;
}

// GLOBAL PC1.2.1 0x00B3522B XB1.2.1 ? PC1.2 0x00B3522B PC1.1 0x00AF0937 PC1.0 0x00AD977F XB1.0 ?. Name src: OR PDB
bool TESWaterSystem::bForceWaterSettings;

// Moves the wake of an actor in water after the actor (at most 180 units behind), scrolls the displacement
// texture by the move, fades wakes that come near another wake, sets the wake shader state and renders the wake
// displacement.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049B930 XB1.2.1 0x821CB2C8 PC1.2 0x0049B7B0 PC1.1 0x00492E50 PC1.0 0x00493190 XB1.0 ?.
void TESWaterSystem::UpdateWadingWaterGeometry(WadingWaterData* apData, bool abRender)
{
    if (!apData->pActor->GetParentCell() || !apData->pActor->Get3D())
        return;
    double dWater = apData->pActor->GetParentCell()->GetWaterHeight();
    bool bInWater;
    if (apData->pActor->GetLocationOnReference().z < dWater)
        bInWater = true;
    else
        bInWater = false;
    bool bDeep = apData->pActor->IsPointDeepUnderwater(apData->pActor->GetData()->Location, apData->pActor->GetParentCell(), 1.0f);
    NiPoint3 kPos = apData->pActor->GetLocationOnReference();
    NiPoint3 kOld = (apData->pWadingWaterGeometry)->m_kLocal.m_Translate;
    float fZero = 0.0f;
    NiPoint3 kDelta(kPos.x - kOld.x, kPos.y - kOld.y, fZero);
    float fDistance = kDelta.Length();
    if (180.0f < fDistance)
    {
        double dRatio = (180.0 - fZero) / (fDistance - fZero);
        kOld.x = (float)((kOld.x - kPos.x) * dRatio + kPos.x);
        kOld.y = (float)((kOld.y - kPos.y) * dRatio + kPos.y);
    }
    float fNewX = kPos.x - kPos.x;
    float fNewY = kPos.y - kPos.y;
    WaterShaderDisplacement::fDisplaceOffset.x = (float)((fNewX - -1024.0) * 0.00048828125 * 2.0 - 1.0);
    WaterShaderDisplacement::fDisplaceOffset.y = (float)((fNewY - -1024.0) * 0.00048828125 * -2.0 + 1.0);
    float fOldX = kOld.x - kPos.x;
    float fOldY = kOld.y - kPos.y;
    WaterShaderDisplacement::fTextureOffset.x = (float)((fOldX - -1024.0) * 0.00048828125 * -2.0 + 1.0);
    WaterShaderDisplacement::fTextureOffset.y = (float)((fOldY - -1024.0) * 0.00048828125 * -2.0 + 1.0);
    WaterShaderDisplacement::fLastDisplaceOffset = apData->fLastDisplaceOffset;

    if (apData->pActor->GetParentCell()->HasWater())
    {
        NiPoint3 kTrans(kPos.x, kPos.y, (float)(apData->pActor->GetParentCell()->GetWaterHeight() + 0.1f));
        (apData->pWadingWaterGeometry)->SetTranslate(kTrans);
        (apData->pWadingWaterGeometry)->m_uFlags &= ~1;
        (apData->pWadingWaterGeometry)->Update(0.0f, true);
    }
    else
        (apData->pWadingWaterGeometry)->m_uFlags |= 1;
    NiTListItem<WadingWaterData*>* pNode = (NiTListItem<WadingWaterData*>*)WadingWaterList.GetHeadPos();
    float fNearest = 3.402823466e+38F;
    WadingWaterData* pNearest = 0;
    bool bAfter = false;
    while (pNode)
    {
        WadingWaterData* pOther = pNode->m_element;
        NiTListItem<WadingWaterData*>* pNext = pNode->m_pkNext;
        if (bAfter)
        {
            NiPoint3 kA = (apData->pWadingWaterGeometry)->m_kLocal.m_Translate;
            NiPoint3 kB = (pOther->pWadingWaterGeometry)->m_kLocal.m_Translate;
            NiPoint3 kDiff = kB - kA;
            NiPoint3 kFlat = kDiff;
            kFlat.z = fZero;
            float fD = kFlat.Length();
            if (fD < fNearest)
            {
                fNearest = fD;
                pNearest = pOther;
            }
        }
        if (pOther == apData)
            bAfter = true;
        pNode = pNext;
    }
    if (fNearest != 3.4028234663852886e+38)
    {
        float fT = (float)(fZero + (1.0 - fZero) * ((fNearest - fZero) / (1024.0 - fZero)));
        float fFade = min(1.0f, max(fZero, fT));
        if (apData->fBlendRadius > fFade)
            apData->fBlendRadius = fFade;
        if (pNearest->fBlendRadius > fFade)
            pNearest->fBlendRadius = fFade;
    }
    WaterShaderProperty* pProperty = (WaterShaderProperty*)(apData->pWadingWaterGeometry)->GetProperty(NiProperty::SHADE);
    pProperty->fBlendRadius = apData->fBlendRadius;
    bool bActive = abRender || (bInWater && !bDeep && apData->pActor->IsMoving());
    WaterShaderDisplacement::bWadingWater = bActive;
    pProperty->bIsMoving = bActive;
    pProperty->bInWater = bInWater;
    float fTime;
    if (BSShaderManager::pTimerFunction)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        fTime = BSShaderManager::pTimerFunction(1);
#else
        fTime = BSShaderManager::pTimerFunction(1, 1);
#endif
    else
        fTime = 0.0f;
    if (pProperty->bInWater)
    {
        if (pProperty->bIsMoving && pProperty->fBlendNormalsAmount <= 1.0f)
            pProperty->fBlendNormalsAmount = min(1.0f, pProperty->fBlendNormalsAmount + fTime);
        else if (pProperty->fBlendNormalsAmount > 0.0f)
            pProperty->fBlendNormalsAmount = max(0.0f, pProperty->fBlendNormalsAmount - fTime / 5.0);
    }
    else
        pProperty->fBlendNormalsAmount = max(0.0f, pProperty->fBlendNormalsAmount - fTime / 5.0);
    if (BSShaderManager::eShaderLevel < 2)
        return;
    BSShaderManager::SDInfo* pTarget = BSShaderManager::GetSDInfo(0x14);
    BSImageSpaceShader* pTargetShader = pTarget ? (BSImageSpaceShader*)(NiD3DShader*)pTarget->spShader : 0;
    WaterShaderDisplacement::bIsMoving = true;
    WaterShaderDisplacement::spRenderToNormalMap = apData->spSimNormalMap;
    if (!TESWaterSystem::bForceWaterSettings)
        WaterShaderDisplacement::fDamp = TESWaterSystem::pCurrentWaterType ? TESWaterSystem::pCurrentWaterType->Data.fDisplacementDampener : 10.0f;
    SetDeviceThreadMode(3);
    BSShaderManager::RenderImageSpaceEffect(pTargetShader, (NiD3DRenderer*)(NiD3DRenderer*)BSShaderManager::pRenderer, apData->spSimHeightMap,
        (BSRenderedTexture*)apData->spSimHeightMap.m_pObject);
    SetDeviceThreadMode(2);
    apData->spSimHeightMap = WaterShaderDisplacement::pSource;
    WaterShaderDisplacement::spRenderToNormalMap = 0;
    WaterShaderDisplacement::bIsMoving = false;
    apData->fLastDisplaceOffset = WaterShaderDisplacement::fDisplaceOffset;
}

// GLOBAL PC1.2.1 0x00B06A2C XB1.2.1 0x82A704CC PC1.2 0x00B06A2C PC1.1 0x00AEF1F0 PC1.0 0x00AD84C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> uGridsToLoad;
// GLOBAL PC1.2.1 0x00B09AE5 XB1.2.1 ? PC1.2 0x00B09AE5 PC1.1 0x00ACAC43 PC1.0 0x00AB5643 XB1.0 ?. Name src: inferred
extern bool g_bWaterShadowFlag;

bool SetLODTreeCulled(bool abEnable);

// Renders the water reflection: mirrors the camera about the water plane, hides the water, the player and the
// border cells, culls the sky and the scene into the reflection accumulator with a D3D clip plane at the water
// height, and hands the reflection texture to the water shader.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0049BEF0 XB1.2.1 0x821CB8E0 PC1.2 0x0049BD70 PC1.1 0x00493390 PC1.0 0x004936D0 XB1.0 ?.
void TESWaterSystem::RenderWaterGroupStencil(NiCamera* apCamera, NiNode* apScene)
{
    if (!TESWaterSystem::bUseWaterShader.uValue.b || !BSShaderManager::bImageSpaceEffects || !apCamera)
        return;

    if (spCamera == 0)
        spCamera = new NiCamera;

#ifdef VIBLIVION
    // Size reflection target to SceneTargetSize (matching world scale & adaptive resolution) and
    // re-borrow if screen size, iSceneScale, or dynamic scale changed, or if spReflectionTexture was
    // freed while spCamera remained non-null (bUseWaterReflections toggled off->on).
    NiRenderTargetGroup* pScreen = BSShaderManager::pRenderer->GetDefaultRenderTargetGroup();
    UInt32 uiReflW = pScreen ? pScreen->GetWidth(0) : 0;
    UInt32 uiReflH = pScreen ? pScreen->GetHeight(0) : 0;
    FpsUnlock::SceneTargetSize(uiReflW, uiReflH);
    if (!uiReflW || !uiReflH)
        return;
    UInt32 uiExpW = uiReflW;
    UInt32 uiExpH = uiReflH;
    if (!g_bBlurP20Flag)
    {
        UInt32 uiMax = uiReflW > uiReflH ? uiReflW : uiReflH;
        UInt32 uiPow = 1;
        while (uiPow < uiMax)
            uiPow <<= 1;
        uiExpW = uiExpH = uiPow;
    }
    if (spReflectionTexture
        && (spReflectionTexture->GetWidth() != uiExpW || spReflectionTexture->GetHeight() != uiExpH))
    {
        if (g_pkWaterShader)
            g_pkWaterShader->SetWaterShaderReflectionTexture(0);
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spReflectionTexture);
        spReflectionTexture = 0;
    }
    if (!spReflectionTexture)
        spReflectionTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(
            ((NiD3DRenderer*)BSShaderManager::pRenderer), uiReflW, uiReflH, 0, 0, 0);
#else
    if (!spReflectionTexture)
        spReflectionTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(
            ((NiD3DRenderer*)BSShaderManager::pRenderer), 0x100, 0, 0, 0);
#endif
    if (!spReflectionTexture || !spReflectionTexture->GetRenderTargetGroup())
        return;

    float fHeight = fLastWaterHeight;
    TESObjectCELL* pCell = pPlayer->GetWaterCell((float)TESWaterSystem::iNearWaterRadius.uValue.u);
    if (pCell)
    {
        fHeight = pCell->GetWaterHeight();
        fLastWaterHeight = fHeight;
    }
#ifdef VIBLIVION
    g_fWaterReflectionHeight = fHeight;   // the screen-space reflections' water plane
#endif

    NiPlane kWaterPlane(NiPoint3(0.0f, 0.0f, 1.0f), NiPoint3(0.0f, 0.0f, fHeight));

    const NiMatrix3& kSrcRot = apCamera->GetWorldRotate();
    NiPoint3 kDir = apCamera->GetWorldDirection();
    NiPoint3 kPos = apCamera->GetWorldTranslate();
    NiMatrix3 kRefl(NiPoint3(1.0f, 0.0f, 0.0f), NiPoint3(0.0f, 1.0f, 0.0f), NiPoint3(0.0f, 0.0f, -1.0f));
    kPos.z -= fHeight;
    NiPoint3 kReflDir = kDir * kRefl;
    NiPoint3 kUp;
    kUp.x = kSrcRot.GetEntry(0, 2);
    kUp.y = kSrcRot.GetEntry(1, 2);
    kUp.z = -kSrcRot.GetEntry(2, 2);
    NiPoint3 kRight = -kReflDir.Cross(kUp);
    NiMatrix3 kNewRot(kReflDir, kRight, kUp);
    NiPoint3 kNewPos = kPos * kRefl;
    kNewPos.z += fHeight;
    spCamera->SetTranslate(kNewPos);
    spCamera->SetRotate(kNewRot);
    float fScale = apCamera->m_kWorld.m_fScale;
    spCamera->SetScale(fScale);

    BSRenderedTexture::StartOffscreen(7, spReflectionTexture->GetRenderTargetGroup());
    NiD3DRenderer* pRenderer = ((NiD3DRenderer*)NiRenderer::GetRenderer());
    pRenderer->SetScreenSpaceCameraData((const NiRect<float>*)&spCamera->m_kPort);
    spCamera->SetViewFrustum(apCamera->GetViewFrustum());
    spCamera->Update(0.0f, true);

    // Hide the water and the player.
    NiNode* pWaterType = TESWaterSystem::spWaterRoot;
    bool bWaterTypeHidden = pWaterType->m_uFlags & 1;
    pWaterType->m_uFlags |= 1;
    NiNode* pWaterRoot = spLODWaterRoot;
    bool bWaterRootHidden = false;
    if (pWaterRoot)
    {
        bWaterRootHidden = pWaterRoot->m_uFlags & 1;
        pWaterRoot->m_uFlags |= 1;
    }
    bool bLODTree = SetLODTreeCulled(true);
    bool bPlayerHidden = pPlayer->Get3D(true)->m_uFlags & 1;
    pPlayer->Get3D(true)->m_uFlags |= 1;

    // Move the sky to the mirrored camera.
    NiNode* pSky = tes->GetSky()->GetRoot();
    NiPoint3 kSkyPos = pSky->GetTranslate();
    pSky->SetTranslate(kNewPos);
    pSky->Update(0.0f, true);

    NiNode* pGrass = TESTerrainLODManager::pGrassNode;
    bool bGrassHidden = false;
    if (pGrass)
    {
        bGrassHidden = pGrass->m_uFlags & 1;
        pGrass->m_uFlags |= 1;
    }

    // Hide the cells on the border of the loaded grid.
    UInt32 uiGrids = uGridsToLoad.uValue.u;
    float fBorder = (float)(uiGrids / TESWaterSystem::iNumDepthGrids.uValue.u);
    SInt32 iBorder = (SInt32)floor(fBorder);
    for (SInt32 x = 0; x < uiGrids; ++x)
    {
        for (SInt32 y = 0; y < uGridsToLoad.uValue.u; ++y)
        {
            GridCell* ppCell = tes->GetGridCell(x, y);
            if (x >= iBorder && y >= iBorder && x < uGridsToLoad.uValue.u - iBorder && y < uGridsToLoad.uValue.u - iBorder)
                continue;
            if (ppCell && ppCell->pCell && ppCell->pCell->Get3D())
                ppCell->pCell->Get3D()->m_uFlags |= 1;
        }
        uiGrids = uGridsToLoad.uValue.u;
    }

    TESWaterCullingProcess kCuller(0);
    kCuller.m_pkCamera = spCamera;
    NiPointer<BSShaderAccumulator> spAccum = BSShaderManager::GetAccumulator();
    NiPointer<NiAccumulator> spOldSorter = ((NiD3DRenderer*)NiRenderer::GetRenderer())->m_spAccum;
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->m_spAccum = spAccum;
    BSShaderAccumulator::bWaterReflection = true;
    spAccum->StartAccumulating(spCamera);
    spAccum->m_bClearZEnabled = true;
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->SetCameraData(spCamera);
    kCuller.SetFrustum(spCamera->GetViewFrustum());
    pSky->Cull(kCuller);

    // Clip the scene at the water plane.
    rhi::Device* pDevice = ((NiD3DRenderer*)BSShaderManager::pRenderer)->m_pkD3DDevice9;
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->SetCameraData(spCamera);
    kCuller.SetFrustum(spCamera->GetViewFrustum());
    D3DXMATRIXA16 kView = *(D3DXMATRIX*)&((NiD3DRenderer*)BSShaderManager::pRenderer)->m_kD3DView;
    float fDot = kView._11 * NiRenderer::PosAdjust.x + kView._21 * NiRenderer::PosAdjust.y + kView._31 * NiRenderer::PosAdjust.z;
    kView._41 = -fDot;
    fDot = kView._12 * NiRenderer::PosAdjust.x + kView._22 * NiRenderer::PosAdjust.y + kView._32 * NiRenderer::PosAdjust.z;
    kView._42 = -fDot;
    fDot = kView._13 * NiRenderer::PosAdjust.x + kView._23 * NiRenderer::PosAdjust.y + kView._33 * NiRenderer::PosAdjust.z;
    kView._43 = -fDot;
    D3DXMATRIXA16 kViewProj;
    D3DXMatrixMultiply(&kViewProj, &kView, (D3DXMATRIX*)&((NiD3DRenderer*)BSShaderManager::pRenderer)->m_kD3DProj);
    D3DXMATRIXA16 kInverse;
    D3DXMatrixInverse(&kInverse, 0, &kViewProj);
    D3DXMatrixTranspose(&kViewProj, &kInverse);
    D3DXPLANE kPlane;
    kPlane.a = 0.0f;
    kPlane.b = 0.0f;
    kPlane.c = 1.0f;
    kPlane.d = -fHeight;
    D3DXPlaneNormalize(&kPlane, &kPlane);
    D3DXPLANE kClip;
    D3DXPlaneTransform(&kClip, &kPlane, &kViewProj);
    float afClip[4];
    afClip[0] = kClip.a;
    afClip[1] = kClip.b;
    afClip[2] = kClip.c;
    afClip[3] = kClip.d;
    pDevice->SetClipPlane(0, afClip);
    ((NiD3DRenderer*)BSShaderManager::pRenderer)->m_pkD3DRenderState->SetRenderState(D3DRS_CLIPPLANEENABLE, 1, false);

    pSky->m_uFlags |= 1;
    bool bShadowFlag = g_bWaterShadowFlag;
    SetWaterShadowFlag(false, 0.6f);
    tes->pGridDistantA->SetLocalDLODCellsCulled(false);
    apScene->Cull(kCuller);
    spAccum->FinishAccumulating();
    ((NiD3DRenderer*)BSShaderManager::pRenderer)->m_pkD3DRenderState->SetRenderState(D3DRS_CLIPPLANEENABLE, 0, false);
    SetWaterShadowFlag(bShadowFlag, 0.6f);
    tes->pGridDistantA->SetLocalDLODCellsCulled(true);
    pSky->m_uFlags &= 0xFFFE;

    ((NiD3DRenderer*)NiRenderer::GetRenderer())->m_spAccum = spOldSorter;
    BSShaderAccumulator::bWaterReflection = false;
    kCuller.m_pkCamera = 0;
    BSRenderedTexture::StopOffscreen();

    // Restore the hidden objects.
    if (bWaterTypeHidden)
        TESWaterSystem::spWaterRoot->m_uFlags |= 1;
    else
        TESWaterSystem::spWaterRoot->m_uFlags &= 0xFFFE;
    pWaterRoot = spLODWaterRoot;
    if (pWaterRoot)
    {
        if (bWaterRootHidden)
            pWaterRoot->m_uFlags |= 1;
        else
            pWaterRoot->m_uFlags &= 0xFFFE;
    }
    SetLODTreeCulled(bLODTree);
    pSky->SetTranslate(kSkyPos);
    pSky->Update(0.0f, true);
    NiNode* pPlayer3D = (NiNode*)pPlayer->Get3D(true);
    if (bPlayerHidden)
        pPlayer3D->m_uFlags |= 1;
    else
        pPlayer3D->m_uFlags &= 0xFFFE;
    if (pGrass)
    {
        if (bGrassHidden)
            pGrass->m_uFlags |= 1;
        else
            pGrass->m_uFlags &= 0xFFFE;
    }
    for (SInt32 x = 0; x < uGridsToLoad.uValue.u; ++x)
    {
        for (SInt32 y = 0; y < uGridsToLoad.uValue.u; ++y)
        {
            GridCell* ppCell = tes->GetGridCell(x, y);
            if (x >= iBorder && y >= iBorder && x < uGridsToLoad.uValue.u - iBorder && y < uGridsToLoad.uValue.u - iBorder)
                continue;
            if (ppCell && ppCell->pCell && ppCell->pCell->Get3D())
                ppCell->pCell->Get3D()->m_uFlags &= 0xFFFE;
        }
    }

    if (g_pkWaterShader)
    {
        NiRenderedTexture* pTexture = spReflectionTexture ? spReflectionTexture->m_spRenderedTexture : NiPointer<NiRenderedTexture>(0);
        g_pkWaterShader->pReflectionTexture = pTexture;
    }
}

// INIT PC1.2.1 0x009DFB00 XB1.2.1 ? PC1.2 0x009DF820 PC1.1 0x009A5860 PC1.0 0x0099E880 XB1.0 ?.
// DEST PC1.2.1 0x00A1A390 XB1.2.1 ? PC1.2 0x00A1A0B0 PC1.1 0x009F0E20 PC1.0 0x009DF7A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07088 XB1.2.1 ? PC1.2 0x00B07088 PC1.1 0x00AF0984 PC1.0 0x00AD97CC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESWater::iSurfaceFrameCount("uSurfaceFrameCount:Water", (SInt32)0x00000020);

// Builds the data of a flat water quad of the given size: four corners, two triangles, texture coordinates
// tiled auiTiles times, and optional up normals and white vertex colors with the water alpha.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0049D2A0 XB1.2.1 0x821CAA48 PC1.2 0x0049D120 PC1.1 0x00495EF0 PC1.0 0x00495FF0 XB1.0 ?.
NiTriShapeData* TESWaterSystem::CreateQuadData(float afMeshSizeWidth, float afMeshSizeHeight, UInt32 textureSize, UInt32 tile, bool bNormals, bool bColors)
{
    NiPoint3* vertices = new NiPoint3[4];
    if (!vertices)
        return 0;
    vertices[0] = NiPoint3(afMeshSizeWidth * 0.5, afMeshSizeHeight * 0.5, 0.0f);
    vertices[1] = NiPoint3(-afMeshSizeWidth * 0.5, afMeshSizeHeight * 0.5, 0.0f);
    vertices[2] = NiPoint3(-afMeshSizeWidth * 0.5, -afMeshSizeHeight * 0.5, 0.0f);
    vertices[3] = NiPoint3(afMeshSizeWidth * 0.5, -afMeshSizeHeight * 0.5, 0.0f);
    // GLOBAL PC1.2.1 0x00B35254 XB1.2.1 ? PC1.2 0x00B35254 PC1.1 0x00AF0A78 PC1.0 0x00AD98C0 XB1.0 ? `TESWaterSystem::CreateQuadData'::`2'::s_kUp. Name src: inferred
    static NiPoint3 waterNormal( 0.0f, 0.0f, 1.0f );
    NiPoint2* textures = new NiPoint2[4];
    if (!textures)
    {
        delete vertices;
        return 0;
    }
    UInt16* indices = (UInt16*)operator new(6 * sizeof(UInt16));
    if (!indices)
    {
        delete vertices;
        delete textures;
        return 0;
    }
    indices[0] = 0;
    indices[1] = 1;
    indices[2] = 2;
    indices[3] = 0;
    indices[4] = 2;
    indices[5] = 3;
    NiPoint3* normals = 0;
    if (bNormals)
    {
        normals = new NiPoint3[4];
        if (normals)
        {
            for (UInt32 i = 0; i < 4; i++)
                normals[i] = waterNormal;
        }
    }
    NiColorA* pcolors = 0;
    if (bColors)
    {
        pcolors = new NiColorA[4];
        if (pcolors)
        {
            // Name src: EXE.
            // FUNCTION PC1.2.1 0x00A1A630 XB1.2.1 ? PC1.2 0x00A1A350 PC1.1 0x009F0F00 PC1.0 0x009DF880 XB1.0 ?.
            // GLOBAL PC1.2.1 0x00B3524C XB1.2.1 ? PC1.2 0x00B3524C PC1.1 0x00AF0A70 PC1.0 0x00AD98B8 XB1.0 ? `TESWaterSystem::CreateQuadData'::`23'::s_fAlpha. Name src: inferred
            static SettingT<INISettingCollection> s_fAlpha("fAlpha:Water", 0.5f);
            if (*s_fAlpha.GetFloatPtr() > 1.0f)
                s_fAlpha.uValue.f = 1.0f;
            else if (*s_fAlpha.GetFloatPtr() < 0.0f)
                s_fAlpha.uValue.f = 0.0f;
            pcolors[0] = NiColorA(1.0f, 1.0f, 1.0f, s_fAlpha.GetFloat());
            pcolors[1] = NiColorA(1.0f, 1.0f, 1.0f, s_fAlpha.GetFloat());
            pcolors[2] = NiColorA(1.0f, 1.0f, 1.0f, s_fAlpha.GetFloat());
            pcolors[3] = NiColorA(1.0f, 1.0f, 1.0f, s_fAlpha.GetFloat());
        }
    }
    float maxtexcoord = 1.0f;
    if (tile != 1)
        maxtexcoord = (float)tile;
    textures[0] = NiPoint2(maxtexcoord, maxtexcoord);
    textures[1] = NiPoint2(0.0f, maxtexcoord);
    textures[2] = NiPoint2(0.0f, 0.0f);
    textures[3] = NiPoint2(maxtexcoord, 0.0f);
    NiTriShapeData* data = new NiTriShapeData(4, vertices, normals, pcolors, textures, 1, NiGeometryData::NBT_METHOD_NONE, 2, indices);
    if (!data)
    {
        delete vertices;
        delete normals;
        delete textures;
        delete indices;
        delete pcolors;
    }
    return data;
}

// Builds the water surface: a grid of water quads under the root, each textured with the animated surface
// texture unless the water shader draws it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0049DD00 XB1.2.1 0x821CCA20 PC1.2 0x0049DB80 PC1.1 0x00496490 PC1.0 0x00496590 XB1.0 ?.
void TESWater::CreateWaterGeometry(NiNode* pParentNode, float fMeshSize)
{
	// Name src: EXE.
	// FUNCTION PC1.2.1 0x00A1A660 XB1.2.1 ? PC1.2 0x00A1A380 PC1.1 0x009F0F10 PC1.0 0x009DF890 XB1.0 ?.
	// GLOBAL PC1.2.1 0x00B35264 XB1.2.1 ? PC1.2 0x00B35264 PC1.1 0x00AF0A88 PC1.0 0x00AD98D0 XB1.0 ? `TESWater::CreateWaterGeometry'::`2'::uitextureSize. Name src: OR PDB
	static SettingT<INISettingCollection> uitextureSize("uSurfaceTextureSize:Water", 0x80);
    bool bMismatch = false;
    DeleteWaterGeometry();
    UInt32 uiwaters = iSurfaceTileCount * iSurfaceTileCount;
    if (uiwaters)
        spaWaterGeometry = new NiPointer<NiAVObject>[uiwaters];
    if (!this->spaWaterGeometry)
        return;
    float fTile = TESWater::fSurfaceTileSize.uValue.f;
    float fmeshstart = fTile - fMeshSize;
    if (!TESWaterSystem::bUseWaterShader.uValue.b || !BSShaderManager::bImageSpaceEffects)
    {
        char message[260];
        sprintf(message, "%s00.DDS", (const char*)pSurfaceTextureName);
        if (FileFinder::pFinder)
            FileFinder::pFinder->Exist(message, message, 0, 0xFFFFFFFF);
        if (!spSurfaceTexture)
            spSurfaceTexture = (NiSourceTexture*)tes->CreateTextureImage(message, true, false);
        if (spFlipControl == 0)
        {
            spFlipControl = new NiFlipController;
            spFlipControl->AttachTexture(spSurfaceTexture, 0);
            UInt32 uiframes = 1;
            for (UInt32 I = 1; I < TESWater::iSurfaceFrameCount.UInt(); I++)
            {
                sprintf(message, "%s%02d.DDS", (const char*)pSurfaceTextureName, I);
                NiPointer<NiSourceTexture> sptexture = tes->CreateTextureImage(message, true, false);
                if (sptexture)
                {
                    spFlipControl->AttachTexture(sptexture, uiframes);
                    uiframes++;
                }
            }
            bMismatch = TESWater::iSurfaceFrameCount.uValue.u > uiframes;
            TESWater::iSurfaceFrameCount.uValue.u = uiframes;
            spFlipControl->m_uFlags = (spFlipControl->m_uFlags & 0xFFF7) | 1;
            spFlipControl->m_uFlags &= 0xFFF9;
        }
    }
    UInt32 uiTextureSize = uitextureSize.uValue.u;
    UInt32 uitile = (UInt32)((float)(SInt32)fTile / ((float)uiTextureSize * TESWater::fTileTextureDivisor.uValue.f));
    if (uitile < 1)
        uitile = 1;
    NiTriShapeData* data = ((TESWaterSystem*)tes->GetWaterSystem())->CreateQuadData(fTile * 2.0f, fTile * 2.0f, uiTextureSize, uitile, 1, 1);
    NiPoint3 waterPos;
    waterPos.y = fmeshstart;
    waterPos.z = 0.0f;
    UInt32 uiIndex = 0;
    fTile += fTile;
    for (UInt32 Y = 0; Y < this->iSurfaceTileCount; Y++)
    {
        waterPos.x = fmeshstart;
        for (UInt32 X = 0; X < iSurfaceTileCount; X++)
        {
            NiTriShape* pShape = new NiTriShape(data);
            if (!pShape)
                continue;
            spaWaterGeometry[uiIndex] = pShape;
            pShape->SetTranslate(waterPos);
            if (!IsWaterImageSpaceEnabled())
            {
                NiTexturingProperty* ptextureProperty = new NiTexturingProperty;
                ptextureProperty->SetBaseTexture(spSurfaceTexture);
                ptextureProperty->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
                ptextureProperty->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
                spFlipControl->SetTarget(ptextureProperty);
                spFlipControl->m_uFlags |= 8;
                pShape->AttachProperty(ptextureProperty);
            }
            pParentNode->AttachChild(pShape, true);
            waterPos.x += fTile;
            uiIndex++;
        }
        waterPos.y += fTile;
    }
    if (bMismatch)
        Warning("Water art assets don't match .ini settings.\r\n");
}

// Updates the water displacement for the frame: the wetness blend timer rises while it rains outside and falls
// otherwise, the height and normal map render targets are created or resized, the height map is filtered or
// copied into the normal map, and rain ripples are rendered into the rain height map.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0049D7B0 XB1.2.1 0x821CC338 PC1.2 0x0049D630 PC1.1 0x00495440 PC1.0 0x00495540 XB1.0 ?.
void TESWaterSystem::UpdateWaterDisplacementSimulation(UInt32 auiArg)
{
    if (!TESWaterSystem::bUseWaterShader.uValue.b || !BSShaderManager::bImageSpaceEffects)
        return;
    TESWeather* pWeather = Sky::GetInstance()->GetCurrentWeather();
    float fPercent = Sky::GetInstance()->GetCurrentWeatherPct();
    bool bRaining = false;
    if (Sky::GetInstance()->GetPrecip() && Sky::GetInstance()->GetPrecip()->GetParticleBirthRate() > 0.0f)
        bRaining = true;
    if (pWeather)
    {
        if (pWeather->IsRain() && !tes->GetInterior() && bRaining)
        {
            if (fPercent > pWeather->GetWeatherData(TESWeather::WD_BEGIN_PRECIP, 0.999f, 0.001f))
            {
                if (500.0 > fBlendTimer)
                    fBlendTimer = BSShaderManager::GetTimer(1, 1) * 100.0 + fBlendTimer;
                else
                    fBlendTimer = 500.0f;
            }
        }
        else
        {
            float fLimit = pWeather->GetWeatherData(TESWeather::WD_END_PRECIP, 0.001f, 0.999f);
            if (fPercent > fLimit || WaterShaderDisplacement::iNumRipplesPerSecond < 0x32)
            {
                if (fBlendTimer > 0.0f)
                    fBlendTimer = fBlendTimer - BSShaderManager::GetTimer(1, 1) * 100.0;
                else
                    fBlendTimer = 0.0f;
            }
        }
    }
    float fMin = 0.0f;
    float fMax = 1.0f;
    WaterShaderDisplacement::fBlendAmount = (fBlendTimer - fMin) / (500.0 - fMin) * (fMax - fMin) + fMin;
    WaterShaderDisplacement::fBlendAmount = min(max(fMin, WaterShaderDisplacement::fBlendAmount), 1.0f);
    BSImageSpaceShader* pTargetShader = 0;
    if (!spWaterHeightMapTexture)
    {
        if (!g_pkWaterShaderHeightMap)
            BSShaderManager::GetSDInfo(0x13);
        if (g_pkShutdownCubeMapCameraData)
        {
            if (TESWaterSystem::bUseWaterHiRes.uValue.b)
            {
                spWaterHeightMapTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, 0x100, 6, 0x72, 0);
                spWaterNormalMapTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, 0x100, 6, 0, 0);
            }
            else
            {
                spWaterHeightMapTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, 0x80, 6, 0x72, 0);
                spWaterNormalMapTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, 0x80, 6, 0, 0);
            }
        }
    }
    if (BSShaderManager::eShaderLevel >= 2)
    {
        if (WaterShaderDisplacement::fBlendAmount != 1.0f)
        {
            WaterShaderHeightMap::bNormals = false;
            if (!(WaterShaderDisplacement::fBlendAmount > 0.0f))
                WaterShaderHeightMap::bNormals = true;
            if (WaterShaderDisplacement::fBlendAmount == 0.0f
                && spWaterNormalMapTexture->GetTexture()->GetWidth() != WaterShaderHeightMap::iGridResolution)
            {
                BSShaderManager::pTextureManager->ReturnRenderedTexture(spWaterNormalMapTexture);
                spWaterNormalMapTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, WaterShaderHeightMap::iGridResolution, 6, 0, 0);
            }
            BSShaderManager::SDInfo* pTarget = BSShaderManager::GetSDInfo(0x13);
            pTargetShader = pTarget ? (BSImageSpaceShader*)(NiD3DShader*)pTarget->spShader : 0;
            if (WaterShaderHeightMap::bNormals)
            {
                BSShaderManager::RenderImageSpaceEffect(pTargetShader, (NiD3DRenderer*)BSShaderManager::pRenderer, spWaterHeightMapTexture,
                    (BSRenderedTexture*)spWaterNormalMapTexture);
            }
            else
            {
                if (!spWaterHeightMapTextureFiltered)
                    spWaterHeightMapTextureFiltered = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_TESWATER_RAIN);
                BSShaderManager::RenderImageSpaceEffect(pTargetShader, (NiD3DRenderer*)BSShaderManager::pRenderer, spWaterHeightMapTexture,
                    (BSRenderedTexture*)spWaterHeightMapTextureFiltered);
            }
        }
        else
        {
            if (spWaterHeightMapTextureFiltered)
                BSShaderManager::pTextureManager->ReturnRenderedTexture(spWaterHeightMapTextureFiltered);
            spWaterHeightMapTextureFiltered = 0;
        }
        BSShaderManager::SDInfo* pTarget = BSShaderManager::GetSDInfo(0x14);
        pTargetShader = pTarget ? (BSImageSpaceShader*)(NiD3DShader*)pTarget->spShader : 0;
        if (WaterShaderDisplacement::fBlendAmount > 0.0f)
        {
            if ((float)spWaterNormalMapTexture->GetTexture()->GetWidth() != 256.0f)
            {
                BSShaderManager::pTextureManager->ReturnRenderedTexture(spWaterNormalMapTexture);
                spWaterNormalMapTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, 0x100, 6, 0, 0);
            }
            WaterShaderDisplacement::spRenderToNormalMap = spWaterNormalMapTexture;
            if (!TESWaterSystem::bForceWaterSettings)
                WaterShaderDisplacement::fDamp = TESWaterSystem::pCurrentWaterType ? TESWaterSystem::pCurrentWaterType->GetData()->fRainDampener : 2.0f;
            float fRain = 0.0f;
            if (Sky::GetInstance()->GetPrecip())
                fRain = Sky::GetInstance()->GetPrecip()->GetParticleBirthRate();
            double fLow = 0.0;
            fRain = (fRain - fLow) / (10000.0 - fLow) * (150.0 - fLow) + fLow;
            WaterShaderDisplacement::iNumRipplesPerSecond = (fLow > fRain) ? fLow : fRain;
            if (!spRainHeightMapTexture)
                spRainHeightMapTexture = InitializeGreyTexture();
            BSShaderManager::RenderImageSpaceEffect(pTargetShader, (NiD3DRenderer*)BSShaderManager::pRenderer, spRainHeightMapTexture,
                (BSRenderedTexture*)spWaterHeightMapTextureFiltered);
            spRainHeightMapTexture = WaterShaderDisplacement::pSource;
            WaterShaderDisplacement::spRenderToNormalMap = 0;
        }
    }
    WaterShader* pWaterShader = g_pkWaterShader;
    if (pWaterShader)
        pWaterShader->SetWaterShaderNormalMapTexture(spWaterNormalMapTexture->GetTexture());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049A140 XB1.2.1 ? PC1.2 0x00499FC0 PC1.1 0x00492E40 PC1.0 0x00493180 XB1.0 ?.
NiNode* TESWaterSystem::GetWaterRoot()
{
    return spWaterRoot;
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

extern char g_kRaw_00B39C00[];
extern SettingT<INISettingCollection> bFileSkipModelChecks;
extern SettingT<INISettingCollection> bTreeTops;
extern SettingT<INISettingCollection> bSaveOnTravel;

CRITICAL_SECTION* const g_pFaceGenCS = (CRITICAL_SECTION*)g_kRaw_00B39C00;


// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Sizes the plane grid from the tile size, fixes a non-positive texture divisor, stores the surface texture path,
// creates the water root node and planes, binds it and lets the sun light it.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char* CopyWaterPath(char* dst, const char* src) { char* out=dst; char c; do { c=*src++; *dst++=c; } while(c); return out; }
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0049E610 XB1.2.1 0x821CA858 PC1.2 0x0049E490 PC1.1 0x00496BF0 PC1.0 0x00496CF0 XB1.0 ?.
void TESWater::Initialize(float meshSize, char* apName)
{
    iSurfaceTileCount = (SInt32)(meshSize / TESWater::fSurfaceTileSize.uValue.f);
    if (this->iSurfaceTileCount <= 0)
        iSurfaceTileCount = 1;
    if (TESWater::fTileTextureDivisor.uValue.f <= 0.0f)
        TESWater::fTileTextureDivisor.uValue.f = 1.0f;
    char message2[260];
    sprintf(message2, "%s\\water\\%s", "Textures", sSurfaceTexture.uValue.str);
    char* pCopy = (char*)FormHeap_Allocate(strlen(message2) + 1);
    pSurfaceTextureName = pCopy;
    CopyWaterPath(pCopy, message2);
    CreateWaterNode(apName);
    CreateWaterGeometry(spWaterNode, meshSize);
    SetParent(TESWaterSystem::GetWaterRoot());
    if (tes->GetLight())
        tes->GetLight()->AttachAffectedNode(this->spWaterNode);
    spWaterNode->UpdateEffects();
    spWaterNode->Update(0.0f, false);
}

bool TESWaterSystem::bLODWaterEnabled;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00499E20 XB1.2.1 ? PC1.2 0x00499CA0 PC1.1 0x00492A70 PC1.0 0x00492DB0 XB1.0 ?.
void TESWaterSystem::DisableLODWater()
{
    bLODWaterEnabled = false;
    if (spLODWaterRoot)
        spLODWaterRoot->SetAppCulled(true);
}

// Lazily creates the water node with alpha, material, z-buffer and stencil properties.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0049B710 XB1.2.1 0x821CAFC8 PC1.2 0x0049B590 PC1.1 0x00495180 PC1.0 0x00495280 XB1.0 ?.
void TESWater::CreateWaterNode(char* apName)
{
    if (spWaterNode)
        return;
    this->spWaterNode = new NiNode(0);
    NiAlphaProperty* palpha = new NiAlphaProperty();
    palpha->SetAlphaBlending(true);
    palpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
    palpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
    palpha->SetAlphaTesting(false);
    palpha->SetNoSorter(false);
    spWaterNode->AttachProperty(palpha);
    spWaterAlphaProp = palpha;
    NiMaterialProperty* pWaterMaterial = new NiMaterialProperty();
    pWaterMaterial->SetAmbientColor(NiColor(1.0f, 1.0f, 1.0f));
    pWaterMaterial->SetDiffuseColor(NiColor(1.0f, 1.0f, 1.0f));
    spWaterNode->AttachProperty(pWaterMaterial);
    NiZBufferProperty* zbuffer = new NiZBufferProperty();
    zbuffer->SetZBufferTest(true);
    zbuffer->SetZBufferWrite(false);
    spWaterNode->AttachProperty(zbuffer);
    NiStencilProperty* stencil = new NiStencilProperty();
    stencil->SetDrawMode(NiStencilProperty::DRAW_BOTH);
    spWaterNode->AttachProperty(stencil);
    if (apName)
        spWaterNode->SetName(apName);
    else
        spWaterNode->SetName("Water Node");
}

// The water geometry root of an interior or a loaded grid cell.
// Type location src: inferred.
struct TESWaterGridRoot
{
    NiAVObject* pRoot;              // 00. Name src: inferred
};
// Type location src: inferred.
struct TESWaterGridData
{
    UInt32 pad00;                   // 00. Name src: inferred
#ifdef VIBLIVION  // mirrors TESWater: bOn, spWaterNode, spaWaterGeometry
    void* pad04;                    // 04. Name src: inferred
#else
    UInt32 pad04;                   // 04. Name src: inferred
#endif
    TESWaterGridRoot* pWater;       // 08. Name src: inferred
};
// Type location src: inferred.
struct TESWaterGridSlot
{
    TESObjectCELL* pCell;           // 00. Name src: inferred
    TESWaterGridData* pData;        // 04. Name src: inferred
};

float FLerp(float afFromMin, float afToMin, float afMin, float afMax, float afValue);

// The water wake list owned by TES.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x00499310 XB1.2.1 ? PC1.2 F0x007D4410 PC1.1 F0x00492270 PC1.0 F0x004925A0 XB1.0 ?.
void WaterShader::SetWaterShaderNoiseMap(NiTexture* apTexture)
{
    pNoiseMap = apTexture;
}

#define WATER_BLEND_LOW(x) (0.0 > (x) ? 0.0f : (x))
#define WATER_BLEND_CLAMP(x) (1.0 < WATER_BLEND_LOW(x) ? 1.0f : WATER_BLEND_LOW(x))

float FLerp(float afFromMin, float afToMin, float afMin, float afMax, float afValue);

// Blends one color channel of two waters.
#define BlendWaterChannel(auiFrom, auiTo, afBlend) FLerp((UInt8)(auiFrom) / 255.0f, (UInt8)(auiTo) / 255.0f, 0.0f, 1.0f, (afBlend))

// GLOBAL PC1.2.1 0x00B35224 XB1.2.1 ? PC1.2 0x00B35224 PC1.1 0x00AF0930 PC1.0 0x00AD9778 XB1.0 ?. Name src: OR PDB
TESObjectCELL* TESWaterSystem::pLastWaterCell;

// Message queued before a forced swap.
// GLOBAL PC1.2.1 0x00B35228 XB1.2.1 ? PC1.2 0x00B35228 PC1.1 0x00AF0934 PC1.0 0x00AD977C XB1.0 ?. Name src: OR PDB
bool TESWaterSystem::bSkipNextUpdate;

// GLOBAL PC1.2.1 0x00B3522A XB1.2.1 ? PC1.2 0x00B3522A PC1.1 0x00AF0936 PC1.0 0x00AD977E XB1.0 ?. Name src: OR PDB
bool TESWaterSystem::bDisplayWaterSoundPlacement;

// Updates the water of the frame: picks the cell the player sees water in, renders the reflection (or the
// interior cube map), refreshes the water planes, the wakes and the water sound, sets the sun constants of the
// water shader and blends the water colors with the time of day.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x007AA860 XB1.2.1 ? PC1.2 F0x008D43B0 PC1.1 F0x004340B0 PC1.0 F0x006D28B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0049E880 XB1.2.1 0x821C7440 PC1.2 0x0049E700 PC1.1 0x00496E50 PC1.0 0x00496F50 XB1.0 ?.
void TESWaterSystem::UpdateWaterSystem(NiCamera* apCamera, NiNode* apNode)
{
    if (TESWaterSystem::bSkipNextUpdate)
    {
        TESWaterSystem::bSkipNextUpdate = false;
        return;
    }
    if (MenuConsole::Instance(true)->IsVisible())
        return;
    TESObjectCELL* pCell;
    if (pPlayer)
        pCell = pPlayer->GetWaterCell((float)TESWaterSystem::iNearWaterRadius.uValue.u);
    else
        pCell = tes->GetCurrentCell();
    if (pCell)
    {
        if (pCell != TESWaterSystem::pLastWaterCell)
        {
            TESWaterSystem::bUpdateCell = true;
            TESWaterSystem::pLastWaterCell = pCell;
        }
    }
    else if (!TESWaterSystem::pLastWaterCell)
    {
        pCell = tes->GetCurrentCell();
        TESWaterSystem::pLastWaterCell = pCell;
        TESWaterSystem::bUpdateCell = true;
    }

    if (TESWaterSystem::bUseWaterReflections.uValue.b)
    {
        bool bShown = bWaterEnabled || bLODWaterEnabled;
        if (!tes->GetInterior() && TESWaterSystem::pCurrentWaterType && TESWaterSystem::pCurrentWaterType->GetReflective() && bShown)
        {
            WaterShader::bInterior = false;
            if (!Main::bSceneIsComplex)
                RenderWaterGroupStencil(apCamera, apNode);
        }
        else if (bWaterEnabled)
        {
            WaterShader::bInterior = true;
            if (g_pkWaterShader && !g_pkWaterShader->pInteriorReflectionTexture)
            {
                char acPath[0x104];
                sprintf(acPath, XENON_DATA_ROOT "Data\\Textures\\Effects\\interior_refl.dds");
                WaterShader* pShader = g_pkWaterShader;
                pShader->SetWaterShaderInteriorReflectionTexture(NiSourceCubeMap::Create(acPath, acPath, acPath, acPath, acPath, acPath,
                    BSShaderManager::pRenderer, NiSourceTexture::ms_kDefaultPrefs));
            }
        }
    }
    else
    {
        WaterShader::bInterior = false;
        WaterShader* pShader = g_pkWaterShader;
        if (pShader)
        {
            pShader->SetWaterShaderInteriorReflectionTexture(0);
            pShader->SetWaterShaderReflectionTexture(0);
        }
        if (spReflectionTexture)
        {
            BSShaderManager::pTextureManager->ReturnRenderedTexture(spReflectionTexture);
            spReflectionTexture = 0;
        }
    }

    if (TESWaterSystem::bUpdateCell)
    {
        if (tes->GetCurrentCell() && IsWaterImageSpaceEnabled() && TESWaterSystem::bUseWaterLOD.uValue.b && BSShaderManager::bDisplayLODLand
            && !tes->GetInterior() && !tes->GetWorldSpace()->GetNoLODWater() && !bLODWaterEnabled
            && TESTerrainLODManager::IsLandLODEnabled())
            CreateWadingWaterGeometry();
        else if (tes->GetWorldSpace()->GetNoLODWater() && bLODWaterEnabled)
            DisableLODWater();
    }

    if (!bWaterEnabled && !bLODWaterEnabled)
        return;

    if (pPlayer && pPlayer->GetParentCell())
    {
        if (Main::spWorldRoot->GetFirstChildOutOfLine()->GetWorldTranslate().z < pPlayer->GetParentCell()->GetWaterHeight())
        {
            TESWaterSystem::bUnderWater = true;
            BSShaderAccumulator::bUnderWater = true;
            SkyShader::bUnderWater = true;
            SkyShader::fPlayerDepth = Main::spWorldRoot->GetFirstChildOutOfLine()->GetWorldTranslate().z;
        }
        else
        {
            TESWaterSystem::bUnderWater = false;
            BSShaderAccumulator::bUnderWater = false;
            SkyShader::bUnderWater = false;
        }
        BSShaderAccumulator::iCurrentWaterHeight = (SInt32)pPlayer->GetParentCell()->GetWaterHeight();
        BSShaderAccumulator::bCellHasWater = true;
    }
    else
    {
        BSShaderAccumulator::bCellHasWater = false;
    }

    if (TESWaterSystem::bUseWaterShader.uValue.b && BSShaderManager::bImageSpaceEffects && BSShaderManager::eShaderLevel >= 2)
    {
        UpdateWaterDisplacementSimulation((UInt32)(uintptr_t)apCamera);
        NiTListIterator kPos;
        for (kPos = WadingWaterList.GetHeadPos(); kPos; )
        {
            WadingWaterData* pData = WadingWaterList.Get(kPos);
            kPos = (NiTListIterator)WadingWaterList.GetNextPos(kPos);
            pData->fBlendRadius = 1.0f;
        }
        kPos = WadingWaterList.GetHeadPos();
        while (kPos)
        {
            WadingWaterData* pData = WadingWaterList.Get(kPos);
            NiTListIterator kNext = (NiTListIterator)WadingWaterList.GetNextPos(kPos);
            if (pData->bRemoveMe)
            {
                if (pData->spSimHeightMap)
                    BSShaderManager::pTextureManager->ReturnRenderedTexture(pData->spSimHeightMap);
                if (pData->spSimNormalMap)
                    BSShaderManager::pTextureManager->ReturnRenderedTexture(pData->spSimNormalMap);
                pData->spSimHeightMap = 0;
                pData->spSimNormalMap = 0;
                WadingWaterList.RemovePos(kPos);
                TESWaterSystem::spWaterRoot->DetachChild((NiAVObject*)pData->pWadingWaterGeometry);
                delete pData;
            }
            else if (TESWaterSystem::bUseWaterDisplacements.uValue.b)
            {
                UpdateWadingWaterGeometry(pData, 0);
            }
            kPos = kNext;
        }
    }

    if (TESWaterSystem::bUpdateCell)
    {
        TESWaterSystem::bUpdateCell = false;
        TESObjectCELL* pWaterCell;
        if (pCell && pCell->GetWaterType())
            pWaterCell = pCell;
        else if (!TESWaterSystem::pCurrentWaterType && TESWaterSystem::pLastWaterCell)
            pWaterCell = TESWaterSystem::pLastWaterCell;
        else
            pWaterCell = pPlayer->GetParentCell();
        TESWaterSystem::pCurrentWaterType = pWaterCell->GetWaterType();
        if (pWaterSound && pWaterSound->IsPlaying())
        {
            pWaterSound->Stop();
            pWaterSound->Release();
            delete pWaterSound;
            pWaterSound = 0;
        }
        if (TESWaterSystem::pCurrentWaterType && TESWaterSystem::pCurrentWaterType->GetWaterSound())
            pWaterSound = appMain->GetAudioManager()->GetSoundHandle(TESWaterSystem::pCurrentWaterType->GetWaterSound()->GetFormID(), 0x12, 0);
        if (TESWaterSystem::bUseWaterShader.uValue.b && BSShaderManager::bImageSpaceEffects)
        {
            do
            {
                NiAVObject* pWater;
                if (tes->GetInterior())
                    pWater = ((TESWaterGridData*)tes->GetInteriorWater())->pWater->pRoot;
                else
                {
                    if (!pCell)
                        break;
                    TESWaterGridSlot* pSlot = (TESWaterGridSlot*)tes->GetGridCellForCell(pCell);
                    if (!pSlot)
                        break;
                    pWater = pSlot->pData->pWater->pRoot;
                }
                if (pWater->GetProperty(NiProperty::SHADE))
                    WaterShader::bUseLavaPass = !_stricmp("lava", TESWaterSystem::pCurrentWaterType->cMaterialID.c_str());
            } while (0);
            if (TESWaterSystem::pCurrentWaterType && TESWaterSystem::pCurrentWaterType->GetNoiseTextureName())
            {
                char acPath[0x100];
                sprintf(acPath, "%s\\%s", "Textures", TESWaterSystem::pCurrentWaterType->GetNoiseTextureName());
                NiPointer<NiSourceTexture> spTexture = tes->CreateTextureImage(acPath, true, false);
                g_pkWaterShader->SetWaterShaderNoiseMap(spTexture);
            }
        }
    }

    // Sun direction and color constants of the water shader.
    NiPoint3 sundir = Sky::GetInstance()->GetSun()->GetSunBaseNode()->GetParent()->GetTranslate();
    sundir.Unitize();
    WaterShader::pSunDir.r = sundir.x;
    WaterShader::pSunDir.g = sundir.y;
    WaterShader::pSunDir.b = sundir.z;
    WaterShader::pSunDir.a = Sky::GetInstance()->GetSun()->GetIntensity() * 100.0;
    NiColor suncolor = Sky::GetInstance()->SkyColor[4];
    WaterShader::pSunColor.r = suncolor.r;
    WaterShader::pSunColor.g = suncolor.g;
    WaterShader::pSunColor.b = suncolor.b;
    WaterShader::pSunColor.a = 0.0f == WaterShader::pSunDir.a ? 0.0f : Sky::GetInstance()->GetSun()->GetIntensity();
    if (TESWaterSystem::bUnderWater)
        WaterShader::pSunColor.a = 0.0f;
    WaterShader::bUnderWater = TESWaterSystem::bUnderWater;

    // Blend towards the sunset and sunrise waters.
    if (!tes->GetInterior())
    {
        if (appCalendar.GetHour() > Sky::GetInstance()->GetSunsetBegin()
            && appCalendar.GetHour() <= Sky::GetInstance()->GetSunsetEnd())
        {
            if (TESWaterSystem::pCurrentWaterType->pWaterWeatherControl[1] && TESWaterSystem::pCurrentWaterType->pWaterWeatherControl[1])
            {
                pBlendToWaterType = TESWaterSystem::pCurrentWaterType->pWaterWeatherControl[1];
                fWaterTypeBlendAmount = WATER_BLEND_CLAMP(FLerp(0.0f, 1.0f, Sky::GetInstance()->GetSunsetBegin(),
                    Sky::GetInstance()->GetSunsetEnd(), appCalendar.GetHour()));
                bUpdateWaterBlend = true;
            }
            else
            {
                bUpdateWaterBlend = false;
                fWaterTypeBlendAmount = 0.0f;
            }
        }
        else if (appCalendar.GetHour() > Sky::GetInstance()->GetSunriseBegin()
            && appCalendar.GetHour() <= Sky::GetInstance()->GetSunriseEnd())
        {
            fWaterTypeBlendAmount = WATER_BLEND_CLAMP(FLerp(0.0f, 1.0f, Sky::GetInstance()->GetSunriseBegin(),
                Sky::GetInstance()->GetSunriseEnd(), appCalendar.GetHour()));
            bUpdateWaterBlend = true;
            pBlendToWaterType = TESWaterSystem::pCurrentWaterType;
        }
        else if (pBlendToWaterType)
        {
            bForceWaterShaderUpdate = true;
            fWaterTypeBlendAmount = 0.0f;
            bUpdateWaterBlend = false;
            pBlendToWaterType = 0;
        }
    }
    else
    {
        pBlendToWaterType = 0;
    }

    if (fWaterTypeBlendAmount > 0.0f && bUpdateWaterBlend)
    {
        UpdateWaterShaderProperties(pBlendToWaterType, fWaterTypeBlendAmount, false);
        if (fWaterTypeBlendAmount == 1.0f)
            bUpdateWaterBlend = false;
    }
    else
    {
        UpdateWaterShaderProperties(0, 0.0f, bForceWaterShaderUpdate);
    }
    UpdateWaterSounds();
}

// GLOBAL PC1.2.1 0x00B3522C XB1.2.1 ? PC1.2 0x00B3522C PC1.1 0x00AF0938 PC1.0 0x00AD9780 XB1.0 ?. Name src: OR PDB
bool TESWaterSystem::bForceActiveWaterTypeUpdate;

// Sets the water shader constants for the frame: refreshes the height map when the current water's wave values
// change, then takes the colors and amounts of the current water, or blends them from the active water towards
// the new one; a blend of one makes the new water active.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00499570 XB1.2.1 0x821C8A60 PC1.2 0x004993F0 PC1.1 0x00491A20 PC1.0 0x00491D30 XB1.0 ?.
void TESWaterSystem::UpdateWaterShaderProperties(TESWaterForm* apNew, float afBlend, bool abForce)
{
    if (!TESWaterSystem::bUseWaterShader.uValue.b || !BSShaderManager::bImageSpaceEffects)
        return;
    TESWaterForm* pCurrent = TESWaterSystem::GetActiveWaterType();
    if (!TESWaterSystem::bUseWaterReflections.uValue.b)
        WaterShader::bNoReflections = true;
    else
        WaterShader::bNoReflections = !TESWaterSystem::pCurrentWaterType->GetReflective();
    if (TESWaterSystem::bForceWaterSettings)
        return;
    if (!abForce && !apNew && pActiveWaterType == pCurrent)
        return;
    if (TESWaterSystem::bForceActiveWaterTypeUpdate || (!apNew && pCurrent != pActiveWaterType))
    {
        pActiveWaterType = pCurrent;
        TESWaterSystem::bForceActiveWaterTypeUpdate = false;
    }
    WaterShaderHeightMap* pHeightMap = g_pkWaterShaderHeightMap;
    if (!pHeightMap)
    {
        BSShaderManager::GetSDInfo(0x13);
        pHeightMap = g_pkWaterShaderHeightMap;
    }
    if (pHeightMap)
    {
        TESWaterForm* pWater = TESWaterSystem::pCurrentWaterType;
        bool bChanged = false;
        if (WaterShaderHeightMap::fWindVelocity != pWater->GetData()->fWindVelocity)
        {
            bChanged = true;
            WaterShaderHeightMap::fWindVelocity = pWater->GetData()->fWindVelocity;
        }
        if (WaterShaderHeightMap::fWindDirection != pWater->GetData()->fWindDirection)
        {
            bChanged = true;
            WaterShaderHeightMap::fWindDirection = pWater->GetData()->fWindDirection;
        }
        if (WaterShaderHeightMap::fAmplitude != pWater->GetData()->fWaveAmplitude)
        {
            bChanged = true;
            WaterShaderHeightMap::fAmplitude = pWater->GetData()->fWaveAmplitude;
        }
        if (WaterShaderHeightMap::fFrequency != pWater->GetData()->fWaveFrequency)
        {
            WaterShaderHeightMap::fFrequency = pWater->GetData()->fWaveFrequency;
            pHeightMap->InitializeUtilityBuffers();
        }
        else if (bChanged || !pHeightMap->IsLoaded())
            pHeightMap->InitializeUtilityBuffers();
    }
    if (apNew && !abForce && pActiveWaterType)
    {
        UInt32 uiFrom = pActiveWaterType->Data.iShallowWaterColor;
        UInt32 uiTo = apNew->GetData()->iShallowWaterColor;
        NiColorA kShallow;
        kShallow.r = BlendWaterChannel(uiFrom, uiTo, fWaterTypeBlendAmount);
        kShallow.g = BlendWaterChannel(((UInt8*)&uiFrom)[1], ((UInt8*)&uiTo)[1], fWaterTypeBlendAmount);
        kShallow.b = BlendWaterChannel(uiFrom >> 16, uiTo >> 16, fWaterTypeBlendAmount);
        kShallow.a = 1.0f;
        WaterShader::pShallowColor = kShallow;
        uiFrom = pActiveWaterType->Data.iDeepWaterColor;
        uiTo = apNew->GetData()->iDeepWaterColor;
        NiColorA kDeep;
        kDeep.r = BlendWaterChannel(uiFrom, uiTo, fWaterTypeBlendAmount);
        kDeep.g = BlendWaterChannel(((UInt8*)&uiFrom)[1], ((UInt8*)&uiTo)[1], fWaterTypeBlendAmount);
        kDeep.b = BlendWaterChannel(uiFrom >> 16, uiTo >> 16, fWaterTypeBlendAmount);
        kDeep.a = 1.0f;
        WaterShader::pDeepColor = kDeep;
        uiFrom = pActiveWaterType->Data.iReflectionWaterColor;
        uiTo = apNew->GetData()->iReflectionWaterColor;
        NiColorA kReflection;
        kReflection.r = BlendWaterChannel(uiFrom, uiTo, fWaterTypeBlendAmount);
        kReflection.g = BlendWaterChannel(((UInt8*)&uiFrom)[1], ((UInt8*)&uiTo)[1], fWaterTypeBlendAmount);
        kReflection.b = BlendWaterChannel(uiFrom >> 16, uiTo >> 16, fWaterTypeBlendAmount);
        kReflection.a = 1.0f;
        WaterShader::pReflectionColor = kReflection;
        WaterShader::pVarAmounts.r = FLerp(pActiveWaterType->Data.fSunPower, pBlendToWaterType->Data.fSunPower,
            0.0f, 1.0f, fWaterTypeBlendAmount);
        WaterShader::pVarAmounts.g = FLerp(pActiveWaterType->Data.fReflectionAmount,
            pBlendToWaterType->Data.fReflectionAmount, 0.0f, 1.0f, fWaterTypeBlendAmount);
        WaterShader::pVarAmounts.b = FLerp(pActiveWaterType->GetAlpha(), pBlendToWaterType->GetAlpha(),
            0.0f, 1.0f, fWaterTypeBlendAmount);
        WaterShader::pVarAmounts.a = FLerp(pActiveWaterType->GetBlend(), pBlendToWaterType->GetBlend(),
            0.0f, 1.0f, fWaterTypeBlendAmount);
        g_afWaterScrollRate[0] = FLerp(pActiveWaterType->Data.fScrollSpeedX, pBlendToWaterType->Data.fScrollSpeedX,
            0.0f, 1.0f, fWaterTypeBlendAmount);
        g_afWaterScrollRate[1] = FLerp(pActiveWaterType->Data.fScrollSpeedY, pBlendToWaterType->Data.fScrollSpeedY,
            0.0f, 1.0f, fWaterTypeBlendAmount);
        WaterShader::fFresnelAmount = FLerp(pActiveWaterType->Data.fFresnelAmount, pBlendToWaterType->Data.fFresnelAmount,
            0.0f, 1.0f, fWaterTypeBlendAmount);
    }
    else
    {
        UInt32 uiColor = pCurrent->GetData()->iShallowWaterColor;
        NiColorA kShallow;
        kShallow.r = (UInt8)uiColor / 255.0f;
        kShallow.g = (UInt8)((UInt16)uiColor >> 8) / 255.0f;
        kShallow.b = (UInt8)(uiColor >> 16) / 255.0f;
        kShallow.a = 1.0f;
        WaterShader::pShallowColor = kShallow;
        uiColor = pCurrent->GetData()->iDeepWaterColor;
        NiColorA kDeep;
        kDeep.r = (UInt8)uiColor / 255.0f;
        kDeep.g = (UInt8)((UInt16)uiColor >> 8) / 255.0f;
        kDeep.b = (UInt8)(uiColor >> 16) / 255.0f;
        kDeep.a = 1.0f;
        WaterShader::pDeepColor = kDeep;
        uiColor = pCurrent->GetData()->iReflectionWaterColor;
        NiColorA kReflection;
        kReflection.r = (UInt8)uiColor / 255.0;
        kReflection.g = (UInt8)((UInt16)uiColor >> 8) / 255.0;
        kReflection.b = (UInt8)(uiColor >> 16) / 255.0;
        kReflection.a = 1.0f;
        WaterShader::pReflectionColor = kReflection;
        WaterShader::pVarAmounts.r = pCurrent->GetData()->fSunPower;
        WaterShader::pVarAmounts.g = pCurrent->GetData()->fReflectionAmount;
        WaterShader::pVarAmounts.b = pCurrent->GetAlpha();
        WaterShader::pVarAmounts.a = pCurrent->GetBlend();
        g_afWaterScrollRate[0] = pCurrent->GetData()->fScrollSpeedX;
        g_afWaterScrollRate[1] = pCurrent->GetData()->fScrollSpeedY;
        WaterShader::fFresnelAmount = pCurrent->GetData()->fFresnelAmount;
    }
    TESWaterForm* pWater = TESWaterSystem::pCurrentWaterType;
    WaterShaderDisplacement::RainVariables.r = pWater->GetData()->fRainForce;
    WaterShaderDisplacement::RainVariables.g = pWater->GetData()->fRainVelocity;
    WaterShaderDisplacement::RainVariables.b = pWater->GetData()->fRainFalloff;
    WaterShaderDisplacement::RainVariables.a = pWater->GetData()->fRainSize;
    WaterShaderDisplacement::WadingVariables.r = pWater->GetData()->fDisplacementForce;
    WaterShaderDisplacement::WadingVariables.g = pWater->GetData()->fDisplacementVelocity;
    WaterShaderDisplacement::WadingVariables.b = pWater->GetData()->fDisplacementFalloff;
    WaterShaderDisplacement::WadingVariables.a = pWater->GetData()->fDisplacementSize;
    if (!apNew)
        pActiveWaterType = pCurrent;
    else if (afBlend == 1.0f)
    {
        pActiveWaterType = apNew;
        fWaterTypeBlendAmount = 0.0f;
        pBlendToWaterType = 0;
    }
    if (bForceWaterShaderUpdate)
        bForceWaterShaderUpdate = false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00499E40 XB1.2.1 0x821C99D0 PC1.2 0x00499CC0 PC1.1 0x00492A90 PC1.0 0x00492DD0 XB1.0 ?.
void TESWaterSystem::UpdateLODWater()
{
    if (tes->GetCurrentCell() && spLODWaterRoot) {
        TESObjectCELL* pCell = tes->GetCurrentCell();
        float fX = (float)(pCell->GetDataX() * 4096 + 2048);
        float fY = (float)(pCell->GetDataY() * 4096 + 2048);
        NiPoint3 kPos;
        kPos.x = fX;
        kPos.y = fY;
        kPos.z = 0.0f;
        spLODWaterRoot->SetTranslate(kPos);
        spLODWaterRoot->Update(0.0f, true);
        spLODWaterRoot->UpdateEffects();
    }
}

#include "TESShared/BSTimer.h"
#include "TESShared/TESTerrainLODManager.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"

class NiAVObject;
class TESObjectREFR;

// Builds a box of the given extents in a colour.

// Creates the LOD water root with four large planes surrounding the playable area.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049E280 XB1.2.1 0x821C9740 PC1.2 0x0049E100 PC1.1 0x004969D0 PC1.0 0x00496AD0 XB1.0 ?.
void TESWaterSystem::CreateWadingWaterGeometry()
{
    bLODWaterEnabled = true;
    if (!spLODWaterRoot)
    {
        if (tes->GetInterior())
            return;
        spLODWaterRoot = new NiNode(0);
        spLODWaterRoot->SetName("LODWaterRoot");
        Main::pLandLOD->AttachChild(spLODWaterRoot, false);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.0/1.1 leave the switch-assigned locals uninitialized.
        float fSizeY;
        float fSizeX;
        float fPosX;
        float fPosY;
#else
        float fSizeY = 0.0f;
        float fSizeX = 0.0f;
        float fPosX = 0.0f;
        float fPosY = 0.0f;
#endif
        float fPosZ = 0.0f;
        for (SInt32 i = 0; i < 4; i++)
        {
            switch (i)
            {
            case 0:
                fSizeY = 163840.0f;
                fSizeX = 368640.0f;
                fPosX = 92160.0f;
                fPosY = 0.0f;
                break;
            case 1:
                fSizeY = 163840.0f;
                fSizeX = 368640.0f;
                fPosX = -92160.0f;
                fPosY = 0.0f;
                break;
            case 2:
                fSizeY = 40960.0f;
                fSizeX = 163840.0f;
                fPosX = 0.0f;
                fPosY = 92160.0f;
                break;
            case 3:
                fSizeY = 40960.0f;
                fSizeX = 163840.0f;
                fPosX = 0.0f;
                fPosY = -92160.0f;
                break;
            }
            NiTriShape* pShape = CreateQuadShape(CreateQuadData(fSizeY, fSizeX, 0x100, 1, 1, 1));
            pShape->SetTranslate(NiPoint3(fPosX, fPosY, fPosZ));
            spLODWaterRoot->AttachChild(pShape, true);
            BSShaderManager::PrepareObject(pShape, 0x11, 0, 1);
            // Property 4 is the water shader property; its byte at 71 marks LOD water.
            static_cast<WaterShaderProperty*>(pShape->GetProperty(NiProperty::SHADE))->bLOD = true;
        }
        if (TESWaterSystem::bUseWaterShader.uValue.b && BSShaderManager::bImageSpaceEffects && BSShaderManager::eShaderLevel >= 2)
            BSShaderManager::PrepareObject(spLODWaterRoot, 0x11, 0, 1);
        UpdateLODWater();
    }
    if (spLODWaterRoot)
        spLODWaterRoot->SetAppCulled(false);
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

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049B6C0 XB1.2.1 ? PC1.2 0x0049B540 PC1.1 0x00495130 PC1.0 0x00495230 XB1.0 ?.
void TESWaterSystem::ClearWaterRoot()
{
    spWaterRoot->m_kChildren.RemoveAll();
    spWaterRoot = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0049A100 XB1.2.1 0x821CA7D0 PC1.2 0x00499F80 PC1.1 0x00492E00 PC1.0 0x00493140 XB1.0 ?.
void TESWater::Update(NiCamera* apCamera, NiNode* apRoot, bool abForce)
{
    if (TESWaterSystem::bUseWaterShader.uValue.b && BSShaderManager::bImageSpaceEffects)
        return;
    NiTimeController* pFlip = spFlipControl;
    if (pFlip)
        pFlip->Update((float)appTimer.GetTime());
}

class WadingWaterData;

// Per form type reflection toggles. Names unknown.

// FUNCTION PC1.2.1 0x004990A0 XB1.2.1 ? PC1.2 0x00498F60 PC1.1 0x004917C0 PC1.0 0x00491AE0 XB1.0 ?.
TESWaterCullingProcess::TESWaterCullingProcess(NiVisibleArray* visibleSet)
    : NiCullingProcess(visibleSet)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006A2FC0 XB1.2.1 ? PC1.2 F0x009008D0 PC1.1 F0x0068B350 PC1.0 F0x00668AE0 XB1.0 ?.
void TESWaterCullingProcess::SetCamera(NiCamera* camera)
{
    m_pkCamera = camera;
}

// The ctor above emits the vtable;
// FUNCTION PC1.2.1 0x0049A150 XB1.2.1 0x821CD3D8 PC1.2 0x00499FD0 PC1.1 0x00492200 PC1.0 0x00492530 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004994C0 XB1.2.1 0x821C8978 PC1.2 0x00499340 PC1.1 0x00491990 PC1.0 0x00491CA0 XB1.0 ?.
TESWaterForm* TESWaterSystem::GetActiveWaterType()
{
    TESWaterForm* retval = 0;
    if (TESWaterSystem::bUnderWater)
        retval = TESWaterSystem::pCurrentWaterType->pWaterWeatherControl[2] ? TESWaterSystem::pCurrentWaterType->pWaterWeatherControl[2] : 0;
    if (!retval && TESWaterSystem::pCurrentWaterType)
    {
        if (appCalendar.GetHour() >= Sky::GetInstance()->GetSunsetEnd()
            || appCalendar.GetHour() < Sky::GetInstance()->GetSunriseBegin())
            retval = TESWaterSystem::pCurrentWaterType->pWaterWeatherControl[1] ? TESWaterSystem::pCurrentWaterType->pWaterWeatherControl[1] : 0;
        else
            retval = TESWaterSystem::pCurrentWaterType ? (TESWaterSystem::pCurrentWaterType->pWaterWeatherControl[0] ? TESWaterSystem::pCurrentWaterType->pWaterWeatherControl[0] : 0) : 0;
    }
    if (retval)
        return retval;
    return TESWaterSystem::pCurrentWaterType;
}

// INIT PC1.2.1 0x009DFAE0 XB1.2.1 ? PC1.2 0x009DF800 PC1.1 0x009A5840 PC1.0 0x0099E860 XB1.0 ?.
// DEST PC1.2.1 0x00A1A180 XB1.2.1 ? PC1.2 0x00A19EA0 PC1.1 0x009F0D20 PC1.0 0x009DF6A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35230 XB1.2.1 ? PC1.2 0x00B35230 PC1.1 0x00AF0998 PC1.0 0x00AD97E0 XB1.0 ?. Name src: OR PDB
NiPointer<NiNode> TESWaterSystem::spWaterRoot;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
Precipitation* Sky::GetPrecip() const
{
    return pPrecip;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TESSound* TESWaterForm::GetWaterSound()
{
    return pWaterSound;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESWaterSystem::GetPlayerUnderwater()
{
    return bUnderWater;
}
