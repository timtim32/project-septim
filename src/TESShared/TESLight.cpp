// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLight.cpp).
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
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSCloningProcess.h"
#include "BSShared/BSCullingProcess.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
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
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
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
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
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
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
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
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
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
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSound.h"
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
#include <windows.h>
#include <xmmintrin.h>
#include "BSHavok/bhkUtilFunctions.h"
#include "TESShared/TESForm.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E2230 XB1.2.1 0x829E3E18 PC1.2 0x009E1F50 PC1.1 0x009AAE50 PC1.0 0x009A0FB0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B3C0 XB1.2.1 0x82A19068 PC1.2 0x00A1B0E0 PC1.1 0x009F1A80 PC1.0 0x009E0400 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08138 XB1.2.1 ? PC1.2 0x00B08138 PC1.1 0x00AF2520 PC1.0 0x00ADA7E0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseConstant("bUseConstant:bLightAttenuation", false);
// INIT PC1.2.1 0x009E2290 XB1.2.1 0x829E3E58 PC1.2 0x009E1FB0 PC1.1 0x009AAE70 PC1.0 0x009A0FD0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B3F0 XB1.2.1 0x82A19078 PC1.2 0x00A1B110 PC1.1 0x009F1A90 PC1.0 0x009E0410 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08140 XB1.2.1 ? PC1.2 0x00B08140 PC1.1 0x00AF24D4 PC1.0 0x00ADA794 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseLinear("bUseLinear:bLightAttenuation", false);
// INIT PC1.2.1 0x009E22F0 XB1.2.1 0x829E3E98 PC1.2 0x009E2010 PC1.1 0x009AAE90 PC1.0 0x009A0FF0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B420 XB1.2.1 0x82A19088 PC1.2 0x00A1B140 PC1.1 0x009F1AA0 PC1.0 0x009E0420 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08148 XB1.2.1 ? PC1.2 0x00B08148 PC1.1 0x00AF2500 PC1.0 0x00ADA7C0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseQuadratic("bUseQuadratic:bLightAttenuation", true);

// INIT PC1.2.1 0x009E2350 XB1.2.1 0x829E3ED8 PC1.2 0x009E2070 PC1.1 0x009AAEB0 PC1.0 0x009A1010 XB1.0 ?.
// DEST PC1.2.1 0x00A1B450 XB1.2.1 0x82A19098 PC1.2 0x00A1B170 PC1.1 0x009F1AB0 PC1.0 0x009E0430 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08150 XB1.2.1 ? PC1.2 0x00B08150 PC1.1 0x00AF2494 PC1.0 0x00ADA754 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fFlickerMovement("fFlickerMovement:bLightAttenuation", 8.0f);
#ifdef VIBLIVION
bool PointShadowsEnabled();   // Main.cpp
#endif
// INIT PC1.2.1 0x009E23B0 XB1.2.1 0x829E3F18 PC1.2 0x009E20D0 PC1.1 0x009AAED0 PC1.0 0x009A1030 XB1.0 ?.
// DEST PC1.2.1 0x00A1B480 XB1.2.1 0x82A190A8 PC1.2 0x00A1B1A0 PC1.1 0x009F1AC0 PC1.0 0x009E0440 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08158 XB1.2.1 ? PC1.2 0x00B08158 PC1.1 0x00AF2518 PC1.0 0x00ADA7D8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ATTENUATION_SETTINGS::eLinearMethod("uLinearMethod:bLightAttenuation", (SInt32)0x00000001);
// INIT PC1.2.1 0x009E2410 XB1.2.1 0x829E3F58 PC1.2 0x009E2130 PC1.1 0x009AAEF0 PC1.0 0x009A1050 XB1.0 ?.
// DEST PC1.2.1 0x00A1B4B0 XB1.2.1 0x82A190B8 PC1.2 0x00A1B1D0 PC1.1 0x009F1AD0 PC1.0 0x009E0450 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08160 XB1.2.1 ? PC1.2 0x00B08160 PC1.1 0x00AF252C PC1.0 0x00ADA7EC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ATTENUATION_SETTINGS::eQuadraticMethod("uQuadraticMethod:bLightAttenuation", (SInt32)0x00000002);
// INIT PC1.2.1 0x009E2470 XB1.2.1 0x829E3F98 PC1.2 0x009E2190 PC1.1 0x009AAF10 PC1.0 0x009A1070 XB1.0 ?.
// DEST PC1.2.1 0x00A1B4E0 XB1.2.1 0x82A190C8 PC1.2 0x00A1B200 PC1.1 0x009F1AE0 PC1.0 0x009E0460 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08168 XB1.2.1 ? PC1.2 0x00B08168 PC1.1 0x00AF24A0 PC1.0 0x00ADA760 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ATTENUATION_SETTINGS::fLinearValue("fLinearValue:bLightAttenuation", 3.0f);
// INIT PC1.2.1 0x009E24D0 XB1.2.1 0x829E3FD8 PC1.2 0x009E21F0 PC1.1 0x009AAF30 PC1.0 0x009A1090 XB1.0 ?.
// DEST PC1.2.1 0x00A1B510 XB1.2.1 0x82A190D8 PC1.2 0x00A1B230 PC1.1 0x009F1AF0 PC1.0 0x009E0470 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08170 XB1.2.1 ? PC1.2 0x00B08170 PC1.1 0x00AF24E8 PC1.0 0x00ADA7A8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ATTENUATION_SETTINGS::fQuadraticValue("fQuadraticValue:bLightAttenuation", 16.0f);
// INIT PC1.2.1 0x009E2530 XB1.2.1 0x829E4018 PC1.2 0x009E2250 PC1.1 0x009AAF50 PC1.0 0x009A10B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B540 XB1.2.1 0x82A190E8 PC1.2 0x00A1B260 PC1.1 0x009F1B00 PC1.0 0x009E0480 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08178 XB1.2.1 ? PC1.2 0x00B08178 PC1.1 0x00AF248C PC1.0 0x00ADA74C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ATTENUATION_SETTINGS::fConstantValue("fConstantValue:bLightAttenuation", 0.0f);
// INIT PC1.2.1 0x009E2590 XB1.2.1 0x829E4058 PC1.2 0x009E22B0 PC1.1 0x009AAF70 PC1.0 0x009A10D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B570 XB1.2.1 0x82A190F8 PC1.2 0x00A1B290 PC1.1 0x009F1B10 PC1.0 0x009E0490 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08180 XB1.2.1 ? PC1.2 0x00B08180 PC1.1 0x00AF24C8 PC1.0 0x00ADA788 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ATTENUATION_SETTINGS::bOutQuadInLin("bOutQuadInLin:bLightAttenuation", false);
// INIT PC1.2.1 0x009E25F0 XB1.2.1 0x829E4098 PC1.2 0x009E2310 PC1.1 0x009AAF90 PC1.0 0x009A10F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B5A0 XB1.2.1 0x82A19108 PC1.2 0x00A1B2C0 PC1.1 0x009F1B20 PC1.0 0x009E04A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08188 XB1.2.1 ? PC1.2 0x00B08188 PC1.1 0x00AF2484 PC1.0 0x00ADA744 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ATTENUATION_SETTINGS::fLinearRadiusMult("fLinearRadiusMult:bLightAttenuation", 1.0f);
// INIT PC1.2.1 0x009E2650 XB1.2.1 0x829E40D8 PC1.2 0x009E2370 PC1.1 0x009AAFB0 PC1.0 0x009A1110 XB1.0 ?.
// DEST PC1.2.1 0x00A1B5D0 XB1.2.1 0x82A19118 PC1.2 0x00A1B2F0 PC1.1 0x009F1B30 PC1.0 0x009E04B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08190 XB1.2.1 ? PC1.2 0x00B08190 PC1.1 0x00AF24F8 PC1.0 0x00ADA7B8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ATTENUATION_SETTINGS::fQuadraticRadiusMult("fQuadraticRadiusMult:bLightAttenuation", 1.0f);

// FUNCTION PC1.2.1 0x004B1410 XB1.2.1 0x821E1628 PC1.2 0x004B1170 PC1.1 0x004A9D80 PC1.0 0x004A9F70 XB1.0 ?.
TESObjectLIGH::~TESObjectLIGH()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004B1500 XB1.2.1 0x821E2C58 PC1.2 0x004B1260 PC1.1 0x004A9E60 PC1.0 0x004AA050 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B20B0 XB1.2.1 0x821E15C8 PC1.2 0x004B1E10 PC1.1 0x004AA140 PC1.0 0x004AA330 XB1.0 ?.

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B14F0 XB1.2.1 0x821E2C48 PC1.2 0x004B1270 PC1.1 0x004A9E70 PC1.0 0x004AA060 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B0B40 XB1.2.1 ? PC1.2 0x004B08A0 PC1.1 0x004A9130 PC1.0 0x004A9320 XB1.0 ?.
UInt16 TESObjectLIGH::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = TESForm::GetSaveSize(aiFlags);
    isize += TESValueForm::GetSaveSize(aiFlags);
    return isize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B0C30 XB1.2.1 0x821E1718 PC1.2 0x004B0990 PC1.1 0x004A8B80 PC1.0 0x004A8D70 XB1.0 ?.
void TESObjectLIGH::InitializeData()
{
    m_pSound = 0;
    memset(&data, 0, sizeof(data));
    fFade = 1.0f;
    data.fFOV = 90.0f;
    TESForm::InitializeData();
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004B1520 XB1.2.1 0x821E2C40 PC1.2 0x004B1250 PC1.1 0x004A9E80 PC1.0 0x004AA070 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B0B70 XB1.2.1 0x821E2B58 PC1.2 0x004B08D0 PC1.1 0x004A9160 PC1.0 0x004A9350 XB1.0 ?.
void TESObjectLIGH::SaveGame(UInt32 aiFlags)
{
    TESForm::SaveGame(aiFlags);
    TESValueForm::SaveGame(aiFlags);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004B1510 XB1.2.1 0x821E2C50 PC1.2 0x004B1280 PC1.1 0x004A9E90 PC1.0 0x004AA080 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B0B90 XB1.2.1 0x821E2BB8 PC1.2 0x004B08F0 PC1.1 0x004A9180 PC1.0 0x004A9370 XB1.0 ?.
void TESObjectLIGH::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    TESForm::LoadGame(aiFlags, aiCurrentFlags);
    TESValueForm::LoadGame(aiFlags, aiCurrentFlags);
}

// GLOBAL PC1.2.1 0x00B08138 XB1.2.1 ? PC1.2 0x00B08138 PC1.1 0x00AF2520 PC1.0 0x00ADA7E0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bUseConstant;
// GLOBAL PC1.2.1 0x00B08140 XB1.2.1 ? PC1.2 0x00B08140 PC1.1 0x00AF24D4 PC1.0 0x00ADA794 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bUseLinear;
// GLOBAL PC1.2.1 0x00B08148 XB1.2.1 ? PC1.2 0x00B08148 PC1.1 0x00AF2500 PC1.0 0x00ADA7C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bUseQuadratic;
// Light attenuation terms in use (1 constant, 2 linear, 4 quadratic).
// GLOBAL PC1.2.1 0x00B35AC0 XB1.2.1 ? PC1.2 0x00B35AC0 PC1.1 0x00AF2480 PC1.0 0x00ADA740 XB1.0 ?. Name src: inferred
UInt8 g_ucAttenuationFlags;

// Validates the bLightAttenuation INI settings.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B1160 XB1.2.1 ? PC1.2 0x004B0EC0 PC1.1 0x004A91B0 PC1.0 0x004A93A0 XB1.0 ?.
bool GetAttenuationSettings()
{
    g_ucAttenuationFlags = 0;
    if (bUseConstant.uValue.b == 1)
        g_ucAttenuationFlags = 1;
    if (bUseLinear.uValue.b == 1)
        g_ucAttenuationFlags |= 2;
    if (bUseQuadratic.uValue.b == 1)
        g_ucAttenuationFlags |= 4;
    if (!g_ucAttenuationFlags)
        g_ucAttenuationFlags = 4;
    if (ATTENUATION_SETTINGS::eLinearMethod.uValue.u != 0 && ATTENUATION_SETTINGS::eLinearMethod.uValue.u != 1 && ATTENUATION_SETTINGS::eLinearMethod.uValue.u != 2)
        ATTENUATION_SETTINGS::eLinearMethod.uValue.u = 1;
    if (ATTENUATION_SETTINGS::eQuadraticMethod.uValue.u != 0 && ATTENUATION_SETTINGS::eQuadraticMethod.uValue.u != 1 && ATTENUATION_SETTINGS::eQuadraticMethod.uValue.u != 2)
        ATTENUATION_SETTINGS::eQuadraticMethod.uValue.u = 2;
    if (ATTENUATION_SETTINGS::fLinearRadiusMult.uValue.f == 0.0f)
        ATTENUATION_SETTINGS::fLinearRadiusMult.uValue.f = 1.0f;
    if (ATTENUATION_SETTINGS::fQuadraticRadiusMult.uValue.f == 0.0f)
        ATTENUATION_SETTINGS::fQuadraticRadiusMult.uValue.f = 1.0f;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B0C70 XB1.2.1 0x821E1758 PC1.2 0x004B09D0 PC1.1 0x004A8BC0 PC1.0 0x004A8DB0 XB1.0 ?.
void TESObjectLIGH::InitItem()
{
    if (!GetInitialized())
    {
        TESScriptableForm::InitItem(this);
        if (m_pSound)
        {
            UInt32 tempint = (UInt32)(uintptr_t)m_pSound;
            AddCompileIndex(tempint, GetFile(-1));
            m_pSound = dynamic_cast<TESSound*>(TESForm::GetFormByNumericID(tempint));
            if (!m_pSound)
                Warning("Unable to find sound (%08X) on object '%s'.", tempint, GetFormEditorID());
        }
        SetInitialized(1);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B0F10 XB1.2.1 0x821E1B18 PC1.2 0x004B0C70 PC1.1 0x004A8E60 PC1.0 0x004A9050 XB1.0 ?.
void TESObjectLIGH::Save()
{
    UInt32 tempint;
    StartForm();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESScriptableForm::Save();
    if (data.flags & LF_CAN_CARRY)
    {
        // Carried lights have a name and an icon.
        TESFullName::Save();
        TESTexture::Save(ICON_ID);
    }
    else
    {
        data.flags &= ~LF_OFF_BY_DEFAULT;
        data.time = -1;
    }
    SaveData(&data, sizeof(data));
    AddChunk(FNAM_ID, &fFade, 4);
    if (m_pSound)
    {
        tempint = m_pSound->GetFormID();
        AddChunk(SNAM_ID, &tempint, 4);
    }
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B0FC0 XB1.2.1 0x821E1C28 PC1.2 0x004B0D20 PC1.1 0x004A8F10 PC1.0 0x004A9100 XB1.0 ?.
void TESObjectLIGH::Copy(TESForm* apCopy)
{
    TESObjectLIGH* ligh = dynamic_cast<TESObjectLIGH*>(apCopy);
    if (ligh)
    {
        CopyAllComponents(apCopy);
        // The DATA subrecord, copied as one block.
        memcpy(&data, &ligh->data, sizeof(data));
        fFade = ligh->fFade;
        m_pSound = ligh->m_pSound;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B1140 XB1.2.1 0x821E2AF8 PC1.2 0x004B0EA0 PC1.1 0x004A9110 PC1.0 0x004A9300 XB1.0 ?.
bool TESObjectLIGH::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, bool abIdFlag, TESBoundObject* apObjecttoGet, SInt32 aiCount)
{
    if (!((data.flags & LF_CAN_CARRY) ? true : false))
        return false;
    return TESBoundObject::Activate(apItemActivated, apActionRef, abIdFlag, apObjecttoGet, aiCount);
}

extern ModelLoader* pModelLoader;

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B0D10 XB1.2.1 0x821E1810 PC1.2 0x004B0A70 PC1.1 0x004A8C60 PC1.0 0x004A8E50 XB1.0 ?.
bool TESObjectLIGH::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != LIGH_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    data.fFOV = 0;
    data.fFallOffExponent = 0;
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'ATAD':
            LoadData(apFile, &data, sizeof(data));
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'IRCS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                pFormScript = (Script*)(uintptr_t)tempint;
                TESScriptableForm::InitItem(this);
            }
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'MANF':
            apFile->GetChunkData(fFade);
            break;
        case 'MANS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                m_pSound = (TESSound*)(uintptr_t)tempint;
            }
            break;
        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
            break;
        case 'LDOM':
        case 'BDOM':
        case 'TDOM':
            TESModel::LoadModelChunk(this, apFile);
            break;
        }
        if (chunkid == 'ATAD')
        {
            if (data.fFOV == 0)
                data.fFOV = 90.0f;
            if (data.fFallOffExponent == 0)
                data.fFallOffExponent = 1.0f;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B1040 XB1.2.1 0x821E1CB0 PC1.2 0x004B0DA0 PC1.1 0x004A8F90 PC1.0 0x004A9180 XB1.0 ?.
bool TESObjectLIGH::Compare(TESForm* apCompare)
{
    TESObjectLIGH* pComp = dynamic_cast<TESObjectLIGH*>(apCompare);
    if (!pComp)
        return true;
    if (CompareAllComponents(pComp))
        return true;
    if (m_pSound != pComp->m_pSound)
        return true;
    if (memcmp(&data, &pComp->data, sizeof(data)) ? true : false)
        return true;
    if (fFade != pComp->fFade)
        return true;
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B0A30 XB1.2.1 0x821E1FA8 PC1.2 0x004B0790 PC1.1 0x004A9010 PC1.0 0x004A9200 XB1.0 ?.
NiAVObject* TESObjectLIGH::LoadGraphics(TESObjectREFR* apRef)
{
    NiAVObject* pData3D;
    if (strlen(GetModel()))
        pData3D = TESObject::LoadGraphics(apRef);
    else
        pData3D = new NiNode(0);
    if (pData3D && !pData3D->IsNode())
    {
        NiNode* pnode = new NiNode(0);
        pnode->AttachChild(pData3D, false);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pnode->SetName(GetFormEditorID());
#endif
        return pnode;
    }
    return pData3D;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B1530 XB1.2.1 0x821E20C0 PC1.2 0x004B1290 PC1.1 0x004A9460 PC1.0 0x004A9650 XB1.0 ?.
void TESObjectLIGH::UnClone3D(TESObjectREFR* pRequester)
{
    if (cModel.Length())
    {
        const char* path = GetModel();
        pModelLoader->ReleaseFile(path);
    }
}

// FUNCTION PC1.2.1 0x004B1F90 XB1.2.1 0x821E1478 PC1.2 0x004B1CF0 PC1.1 0x004AA030 PC1.0 0x004AA220 XB1.0 ?.
TESObjectLIGH::TESObjectLIGH()
{
    SetFormType(LIGH_ID);
    m_pSound = 0;
    memset(&data, 0, sizeof(data));
    fFade = 1.0f;
    data.fFOV = 90.0f;
    TESForm::InitializeData();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B20D0 XB1.2.1 0x821E1D88 PC1.2 0x004B1E30 PC1.1 0x004A9EA0 PC1.0 0x004AA090 XB1.0 ?.
NiAVObject* TESObjectLIGH::Clone3D(TESObjectREFR* pRequester)
{
    NiAVObject* spClone = 0;
    NiPointer<NiNode> pModel;
    NiAVObject* pData3D = LoadGraphics(pRequester);
    if (pData3D)
    {
        _alloca(GetFormEditorIDLength() + 0x10);

        if (!cModel.Length())
        {
            spClone = (NiAVObject*)pData3D->IsNode();
            spClone->SetName(GetFormEditorID());
        }
        if (GetNoCollision() && pRequester)
            pRequester->SetNoCollision(true);

        float fscale = 1.0f;
        if (pRequester)
            fscale = pRequester->GetScale();

        BSCloningProcess cloneData(fscale);
        if (this->cModel.Length())
            spClone = (NiAVObject*)pData3D->Clone(cloneData);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        // 1.2 change: the light clone is placed at its reference and updated.
        if (spClone)
        {
            spClone->SetTranslate(pRequester->GetLocationOnReference());
            spClone->SetRotate(pRequester->GetOrientation());
            spClone->Update(0.0f, false);
        }
#endif
        GenDynamic(pRequester, spClone);
        spClone->UpdateProperties();
        return spClone;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B22E0 XB1.2.1 0x821E2620 PC1.2 0x004B2040 PC1.1 0x004A9D40 PC1.0 0x004A9F30 XB1.0 ?.
bool TESObjectLIGH::Update(REFR_LIGHT* pLight, ExtraTimeLeft* pExtra)
{
    return Update(pLight->spLight, &pLight->fWantDimmer, pExtra);
}

// INIT PC1.2.1 0x009E26B0 XB1.2.1 0x829E4118 PC1.2 0x009E23D0 PC1.1 0x009AAFD0 PC1.0 0x009A1130 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35AC1 XB1.2.1 ? PC1.2 0x00B35AC1 PC1.1 0x00AF24DC PC1.0 0x00ADA79C XB1.0 ?. Name src: OR PDB
static bool bAttenuationInitialized = GetAttenuationSettings();

#include "TESShared/BSTimer.h"
#include "TESShared/GlobalFunc.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B1A50 XB1.2.1 0x821E2680 PC1.2 0x004B17B0 PC1.1 0x004A98F0 PC1.0 0x004A9AE0 XB1.0 ?.
bool TESObjectLIGH::Update(NiPointer<NiPointLight> spLight, float* wantDimmer, ExtraTimeLeft* pExtra)
{
    NiPointLight* ppointLight = spLight;
    bool killTheLight = false;
    UInt32 uiFlags = this->data.flags;
    if (!(uiFlags & (LF_FLICKER | LF_FLICKER_SLOW)))
    {
        if ((uiFlags & LF_PULSE) || (uiFlags & LF_PULSE_SLOW) || (pExtra && pExtra->fTime == 0.0f))
        {
            float dimmer = ppointLight->GetDimmer();
            float fStep = 0.1f;
            if (uiFlags & LF_PULSE_SLOW)
                fStep = 0.05f;
            float fScale = appTimer.GetSeconds();
            if (dimmer < *wantDimmer)
                dimmer = dimmer + fScale * fStep;
            else
                dimmer = dimmer - fScale * fStep;
            ppointLight->m_uiRevID++;
            ppointLight->m_fDimmer = dimmer;
            if (fabs(dimmer - *wantDimmer) < fStep)
            {
                if (pExtra && pExtra->fTime == 0.0f)
                    killTheLight = true;
                else
                {
                    UInt32 uiNewFlags = this->data.flags;
                    if (!(uiNewFlags & (LF_FLICKER | LF_FLICKER_SLOW)))
                    {
                        if ((uiNewFlags & LF_PULSE) || (uiNewFlags & LF_PULSE_SLOW))
                        {
                            if (*wantDimmer > 0.5f)
                                *wantDimmer = (float)(fFade * 0.25f);
                            else
                                *wantDimmer = fFade;
                        }
                    }
                    else
                        *wantDimmer = (float)((Random() % 75 * 0.009999999776482582f + 0.25f) * fFade);
                }
            }
        }
    }
    else
    {
        float speedScale = appTimer.GetSeconds();
        float fA0 = ppointLight->GetConstantAttenuation();
        float fA1 = ppointLight->GetLinearAttenuation();
        float fA2 = ppointLight->GetQuadraticAttenuation();
        if (uiFlags & LF_FLICKER_SLOW)
            speedScale = (float)(speedScale * 0.5f);
        fA0 = (float)((Random() / 5461.0f + 1.100000023841858f) * speedScale + fA0);
        fA1 = (float)((Random() / 5461.0f + 1.2000000476837158f) * speedScale + fA1);
        fA2 = (float)((Random() / 3640.0f + 1.2999999523162842f) * speedScale + fA2);
        if (fA0 > 6.2831854820251465f)
            fA0 = (float)(fA0 - 6.2831854820251465f);
        if (fA1 > 6.2831854820251465f)
            fA1 = (float)(fA1 - 6.2831854820251465f);
        if (fA2 > 6.2831854820251465f)
            fA2 = (float)(fA2 - 6.2831854820251465f);
        spLight->SetConstantAttenuation(fA0);
        spLight->SetLinearAttenuation(fA1);
        spLight->SetQuadraticAttenuation(fA2);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        double d0 = fA0 + 1.7000000476837158f;
        float fS0 = sinf((float)(d0 + d0));
        double d1 = fA1 + 0.5f;
        float fS1 = sinf((float)(d1 * 1.7000000476837158f));
        double d2 = fA2 + 0.30000001192092896f;
#else
        // 1.2 change: flicker phases were floats.
        float d0 = fA0 + 1.7000000476837158f;
        float fS0 = sinf((float)(d0 + d0));
        float d1 = fA1 + 0.5f;
        float fS1 = sinf((float)(d1 * 1.7000000476837158f));
        float d2 = fA2 + 0.30000001192092896f;
#endif
        float fS2 = sinf((float)(d2 * 2.5999999046325684f));
        float fZ0 = (float)(fFlickerMovement.uValue.f * fS0 * fS1 * 0.5f);
        float fZ;
        if (fFlickerMovement.uValue.f + fZ0 > 0.0f)
            fZ = fZ0;
        else
            fZ = 0.0f;
#ifdef VIBLIVION
        // The point-light shadows: a flame that wanders up to fFlickerMovement units makes every shadow it casts
        // dance (and redraws its six faces every frame), so it stays put while they are on; the brightness below
        // still flickers. Off, the original movement.
        if (PointShadowsEnabled())
            fZ = 0.0f;
#endif
        ppointLight->SetTranslate(NiPoint3(fS0 * fZ, fS1 * fZ, fZ * fS2));
        ppointLight->Update(0.0f, true);
        float fQ0 = sinf((float)(d2 * 3.0f));
        float fQ1 = sinf((float)(d1 * 1.2999999523162842f));
        float fValue = (float)((sinf((float)(d0 * 1.100000023841858f)) + 1.0f) * ((fQ1 + 1.0f) * 0.5f) * 0.5f / 3.0f + fQ0 / 5.0f);
        fValue = (-1.0f > ((1.0f < fValue) ? 1.0f : fValue)) ? -1.0f : ((1.0f < fValue) ? 1.0f : fValue);
        fValue = (float)(fValue * 0.5f + 0.5f);
        float fDim = (float)((fValue * 0.4f + 0.6f) * fFade);
        ppointLight->m_uiRevID++;
        ppointLight->m_fDimmer = fDim;
    }
    return killTheLight;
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


// Builds a box of the given extents in a colour.

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void TESObjectLIGH::FixGravity(const NiPoint3& angle)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B1210 XB1.2.1 ? PC1.2 0x004B0F70 PC1.1 0x004A9270 PC1.0 0x004A9460 XB1.0 ?.
static void SetLightAttenuation(NiPointLight* pLight, UInt32 radius)
{
    float fConstant;
    if (g_ucAttenuationFlags & 1)
        fConstant = ATTENUATION_SETTINGS::fConstantValue.uValue.f;
    else
        fConstant = 0.0f;
    pLight->SetConstantAttenuation(fConstant);
    pLight->SetLinearAttenuation(0.0f);
    pLight->SetQuadraticAttenuation(0.0f);
    if ((g_ucAttenuationFlags & 2) || (tes->GetInterior() && ATTENUATION_SETTINGS::bOutQuadInLin.uValue.b == 1))
    {
        float useRadius = (float)radius * ATTENUATION_SETTINGS::fLinearRadiusMult.uValue.f;
        switch (ATTENUATION_SETTINGS::eLinearMethod.uValue.u)
        {
        case 0:
            pLight->SetLinearAttenuation(ATTENUATION_SETTINGS::fLinearValue.uValue.f);
            break;
        case 2:
            pLight->SetLinearAttenuation(useRadius != 0.0f ? ATTENUATION_SETTINGS::fLinearValue.uValue.f / (useRadius * useRadius) : 0.01f);
            break;
        default:
            pLight->SetLinearAttenuation(useRadius != 0.0f ? (1.0f / useRadius) * ATTENUATION_SETTINGS::fLinearValue.uValue.f : 0.01f);
            break;
        }
    }
    if ((g_ucAttenuationFlags & 4) || (!tes->GetInterior() && ATTENUATION_SETTINGS::bOutQuadInLin.uValue.b == 1))
    {
        float fScaled = (float)radius * ATTENUATION_SETTINGS::fQuadraticRadiusMult.uValue.f;
        switch (ATTENUATION_SETTINGS::eQuadraticMethod.uValue.u)
        {
        case 0:
            pLight->SetQuadraticAttenuation(ATTENUATION_SETTINGS::fQuadraticValue.uValue.f);
            break;
        case 1:
            pLight->SetQuadraticAttenuation(fScaled != 0.0f ? (1.0f / (float)radius) * ATTENUATION_SETTINGS::fQuadraticValue.uValue.f : 0.01f);
            break;
        default:
            pLight->SetQuadraticAttenuation(fScaled != 0.0f ? ATTENUATION_SETTINGS::fQuadraticValue.uValue.f / (fScaled * fScaled) : 0.01f);
            break;
        }
    }
}

// Blackens the emissive colour of every material under a node.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B1580 XB1.2.1 0x821E2140 PC1.2 0x004B12E0 PC1.1 0x004A94A0 PC1.0 0x004A9690 XB1.0 ?.
void TESObjectLIGH::StopParticlesRecursive(NiNode* pNode)
{
    for (UInt32 n = 0; n < pNode->GetArrayCount(); n++)
    {
        NiAVObject* pObj = pNode->GetAt(n);
        if (!pObj)
            continue;
        if (pObj->IsNode())
        {
            StopParticlesRecursive((NiNode*)pObj);
        }
        else
        {
            NiMaterialProperty* pProp = (NiMaterialProperty*)pObj->GetProperty(NiProperty::MATERIAL);
            if (pProp)
            {
                pProp->m_emit = NiColor::BLACK;
                pProp->m_uiRevID++;
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B1600 XB1.2.1 0x821E2208 PC1.2 0x004B1360 PC1.1 0x004A9520 PC1.0 0x004A9710 XB1.0 ?.
void TESObjectLIGH::GenDynamic(TESObjectREFR* pRequester, NiAVObject* pModel)
{
    if (!pRequester || !pModel)
        return;
    TESForm* pBase = pRequester->GetObjectReference();
    double dZ;
    if ((data.flags & LF_OFF_BY_DEFAULT)
        || (pRequester->GetParentCell() && (dZ = pRequester->GetLocationOnReference().z, pRequester->GetParentCell()->GetWaterHeight() > dZ)))
    {
        if (pBase->GetFormType() == LIGH_ID && TESObjectREFR::HasFlames((NiNode*)pModel))
        {
            pRequester->SetFireOff(true);
            StopParticlesRecursive((NiNode*)pModel);
        }
        if (!pRequester->IsActor() && (data.flags & LF_OFF_BY_DEFAULT))
            return;
    }
    NiColor color;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    color.r = (data.color & 0xFF) / 255.0f;
    color.g = ((data.color >> 8) & 0xFF) / 255.0f;
    color.b = ((data.color >> 16) & 0xFF) / 255.0f;
#else
    color.r = (data.color & 0xFF) / 255.0;
    color.g = ((data.color >> 8) & 0xFF) / 255.0;
    color.b = ((data.color >> 16) & 0xFF) / 255.0;
#endif
    if (data.flags & LF_NEGATIVE)
        color = -color;
    NiNode* pattachnode = 0;
    NiAVObject* pAttach = pModel->GetObjectByName("AttachLight");
    if (pAttach)
        pattachnode = pAttach->IsNode();
    if (!pattachnode)
        pattachnode = (NiNode*)pModel;
    NiPointLight* plight = 0;
    for (SInt32 i = 0; i < pattachnode->GetArrayCount(); i++)
    {
        NiAVObject* pobj = pattachnode->GetAt(i);
        plight = NiIsKindOf(NiPointLight, pobj) ? (NiPointLight*)pobj : 0;
        if (plight)
            break;
    }
    if (!plight)
    {
        char temp[0x104];
        _snprintf(temp, sizeof(temp), "%s PtLight", GetFormEditorID());
        plight = new NiPointLight;
        plight->SetName(temp);
        pattachnode->AttachChild(plight, true);
        pattachnode->Update(0.0f, false);
    }
    pRequester->SetLight(plight);
    plight->m_kAmb = NiColor::BLACK;
    plight->IncRevisionID();
    plight->SetSpecularColor(NiColor::BLACK);
    float fRadius = (float)data.radius;
    NiColor kRadius;
    kRadius.r = fRadius;
    kRadius.g = fRadius;
    kRadius.b = fRadius;
    plight->m_kSpec = kRadius;
    plight->m_kDiff = color;
    plight->m_uiRevID += 2;
    bool bdidLock = false;
    if (ShadowSceneNode::bEnableSSNCrit)
    {
        ShadowSceneNode::SSNCrit.Lock();
        bdidLock = true;
    }
    BSShaderManager::GetShadowSceneNode(0)->AddLight(plight, false);
    if (bdidLock)
    {
        ShadowSceneNode::SSNCrit.Unlock();
    }
    SetLightAttenuation(plight, data.radius);
    plight->SetDimmer(fFade);
}
