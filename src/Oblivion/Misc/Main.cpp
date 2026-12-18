// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/Main.cpp).
#include "Oblivion/Misc/GameFeel.h"
#include <algorithm>
#include <chrono>
#include "BSShared/BSAssert.h"
#include "BSHavok/bhkAvoidBox.h"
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
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#ifdef VIBLIVION
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderHeightMap.h"
#endif
#include "BSShader/DebugShader.h"
#include "BSShader/HDRShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SkyShaderProperty.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/NiBSBoneLODController.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/NiObjectGarbage.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"

#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiActorManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX92DBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Oblivion/Misc/controls.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSShader/BSShader.h"
#include "TESShared/GlobalFunc.h"
#include "BSShader/MenuBGShader.h"
#include "BSShader/ShadowLightShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SourceTextureData.h"
#include "BSShader/TallGrassShaderProperty.h"
#ifdef XENON
#include "Gamebryo2.0/CORELIBS/NiXenonRenderer/NiXenonRenderer.h"
#include <xgraphics.h>
#endif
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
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
#include "Gamebryo2.0/CORELIBS/NiSystem/NiStaticDataManager.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <io.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Audio/AudioManager.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Audio/SoundCollisionListener.h"
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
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
#include "Oblivion/Interface/Menus/MainMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SleepWaitMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/MoviePlayer.h"
#ifdef XENON
#include "Oblivion/Misc/XNotifyListener.h"
#endif
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathAvoider.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "Oblivion/Profile/ProfileEntry.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SpeedTree/LibSpline_Source/IdvSpline.h"
#ifndef XENON
#include <shlobj.h>
#endif
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "TESShared/Animation.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSClearZNode.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/BSTimer.h"
#include "FpsUnlock.h"
#include "Repro.h"
#ifdef __SWITCH__
#include "Port/Switch/SwitchPort.h"
#endif
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/BSSearchPath.h"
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
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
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
#include "TESShared/SleepManager.h"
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
#include "TESShared/TESFile.h"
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
#include "BSShared/BSXFlags.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include <hkbase/memory/hkMemory.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/type/hkColor.h>
#include <malloc.h>
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/NightEyeEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "TESShared/ActorValue.h"
#include "TESShared/DistantLODLoader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/TESQuest.h"
#include <time.h>
#include "xmmintrin.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "BSShared/BSFurnitureMarker.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/SigilStoneMenu.h"
#include "Oblivion/Magic/MagicLight.h"
#include "TESShared/CombatFormulas.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESForm.h"
#include "OblivionVersion.h"
#include "Oblivion/Interface/QuantityMenu.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/LoadMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/PauseMenu.h"
#include "Oblivion/Magic/ShieldEffect.h"
#include "Oblivion/Magic/SunDamageEffect.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTexture.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSShared/BSUtilities.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Oblivion/AI/DefaultCombatStyle.h"
#include "Oblivion/Magic/ReanimateEffect.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESObjectDOOR.h"
#include <stdarg.h>
#include "TESShared/TESAnimation.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESLeveledList.h"
#include "BSShader/BlurShader.h"

void SetThreadName(DWORD dwThreadID, const char* szThreadName);

// GLOBAL PC1.2.1 0x00B333AC XB1.2.1 ? PC1.2 0x00B333AC PC1.1 0x00AEAACC PC1.0 0x00AD51BC XB1.0 ?. Name src: OR PDB
NiNode* Main::pObjectLOD;
// GLOBAL PC1.2.1 0x00B333A8 XB1.2.1 ? PC1.2 0x00B333A8 PC1.1 0x00AEAAC8 PC1.0 0x00AD51B8 XB1.0 ?. Name src: OR PDB
NiNode* Main::pLandLOD;

// Inlined; no PC body.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void Main::FreeAudioManager()
{
    delete GetAudioManager(); pAudioManager = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00404C60 XB1.2.1 0x8211A598 PC1.2 0x00404C70 PC1.1 0x00404F20 PC1.0 0x00404F00 XB1.0 ?.
void Main::CleanUpMemory(bool abClearHeads)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (abClearHeads && !BSFaceGenManager::StillWork(0xFF))
#else
    if (abClearHeads)
#endif
        BSFaceGenManager::UnloadAllCachedEGMAndEGTData();
#ifdef XENON // the Xbox frees released objects right away
    NiObjectGarbage::ClearAll();
#endif
    pModelLoader->ClearUnusedModels();
    tes->CleanUpUnusedTextures(false);
}

#ifdef XENON
// Free physical memory at the last budget check.
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF388C PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
UInt32 g_uiAvailablePhysicalMemory;
// The music was paused by the memory budget and resumes once memory frees up.
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF3889 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
bool g_bMusicPausedForMemory;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A752B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern UInt32 g_uiFileCacheBufferSize;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A752A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Buffer count of a new audio stream. Name src: inferred
extern SInt32 g_iAudioStreamBufferCount;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1687 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Audio streams use the reduced buffers. Name src: inferred
extern bool g_bAudioStreamBuffersLimited;
extern BSCriticalSection g_kHeapLock;
extern BSCriticalSection g_kMemoryProblemLock;
extern UInt16 g_usCopyBlurLevel;
extern UInt16 g_usCopyBlurPasses;
extern SettingT<INISettingCollection> fMenuBGBlurRadius;
extern UInt8 g_bInMemoryProblem;

// Hands the D3D device off from the calling thread and pauses the IO threads for a scope, so the loading screen
// keeps rendering while memory is freed; takes the device back afterwards.
// Type location src: inferred.
class DeviceReleasePause
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8211A600 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    DeviceReleasePause()
    {
        bReleased = false;
        if (Renderer::QCurrentThreadOwnsRenderer())
            bReleased = SetDeviceThreadMode(2);
        pIOManager->Pause();
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    ~DeviceReleasePause()
    {
        pIOManager->Resume();
        if (bReleased)
            SetDeviceThreadMode(3);
    }
private:
    bool bReleased;     // 00. Name src: inferred
};

// Frees memory in passes before it runs out: below the reserve the passes shrink the sound caches, unload cells,
// LOD and textures and stop the music, a few per frame; with memory to spare the reserve block is allocated again
// and the caches and music come back.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211A6C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Main::UpdateMemoryBudget()
{
    bool bFirstPass = false;
    if (!iMemoryPassesRun)
        bFirstPass = true;
    MEMORYSTATUS kStatus;
    GlobalMemoryStatus(&kStatus);
    UInt32 uiAvail = kStatus.dwAvailPhys;
    g_uiAvailablePhysicalMemory = kStatus.dwAvailPhys;
    if (kStatus.dwAvailPhys >= 0xA00000 && !g_bInMemoryProblem)
        g_uiMemoryProblemResult = 0;
    bool bInMenu = Interface::GetMenuMode() || Interface::GetLoadingMenuVisible();
    SInt32 iSpare = kStatus.dwAvailPhys - (bInMenu ? 0x2300000 : 0x1900000);
    bool bLow = iSpare <= 0;
    bool bNearLow = iSpare < 0x500000;
    if (!bLow && !pReserveMemory)
    {
        g_kHeapLock.Enter("Main::UpdateMemoryBudget");
        pReserveMemory = XPhysicalAlloc(0x500000, MAXULONG_PTR, 0x1000, PAGE_READWRITE);
        if (pReserveMemory)
            memset(pReserveMemory, 0xF, 0x10);
        g_kHeapLock.Leave();
    }
    if (!bNearLow)
    {
        // Plenty of memory: bring the sound cache, the full XAudio cache and the music back.
        if (!TESGameSound::bSoundCacheEnabled)
            GetAudioManager()->ComposeMessage(ENABLE_SOUND_CACHE, 0, 1, 0, 0);
        if (TESGameSound::iXAudioMaxCacheSize.uValue.u != 0x400000)
        {
            TESGameSound::iXAudioMaxCacheSize.uValue.u = 0x400000;
            GetAudioManager()->ComposeMessage(CACHE_SIZE_CHANGED, 0, 0, 0, 0);
        }
        if (g_bMusicPausedForMemory)
        {
            g_iAudioStreamBufferCount = 2;
            AudioManager* pAudio = GetAudioManager();
            pAudio->iMediaFlags &= ~4;
            if (pAudio->pMediaHandle)
                pAudio->pMediaHandle->Play(false);
            GetAudioManager()->MediaPlay();
            g_bMusicPausedForMemory = false;
        }
        iMemoryPassesRun = 0;
        return;
    }
    if (!bLow)
        return;
    if (iMemoryPassesRun == 3 && uiAvail >= 0x1100000)
        return;
    if (iMemoryPassesRun == 9 && uiAvail >= 0xA00000)
        return;
    if (!bInMenu)
        tes->ShowLoadingMenu();
    DeviceReleasePause kPause;
    SetDeviceThreadMode(3);
    g_kMemoryProblemLock.Enter("Main::UpdateMemoryBudget");
    bool bDone = false;
    while (!bDone && iMemoryPassesRun <= 3 && ((bInMenu && uiAvail < 0x2300000) || uiAvail < 0x1900000))
    {
        bool bFreed = false;
        switch (iMemoryPassesRun)
        {
        case 0:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            CleanUpMemory(true);
            bFreed = true;
            break;
        case 1:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            TESGameSound::iXAudioMaxCacheSize.uValue.u = 0x100000;
            GetAudioManager()->ComposeMessage(CACHE_SIZE_CHANGED, 0, 0, 0, 0);
            bFreed = true;
            break;
        case 2:
            if (!Interface::GetMenuMode() || Interface::GetLoadingMenuVisible())
            {
                if (!bInMenu)
                    tes->ShowLoadingMenu();
                Interface::ForceTextureRelease();
            }
            bFreed = true;
            break;
        case 3:
            if (uiAvail >= 0x1100000)
                bDone = true;
            else
                iMemoryPassesRun++;
            break;
        }
        if (bFreed)
        {
            iMemoryPassesRun++;
            MEMORYSTATUS kStatus;
            GlobalMemoryStatus(&kStatus);
            uiAvail = kStatus.dwAvailPhys;
        }
    }
    while (!bDone && iMemoryPassesRun <= 9 && uiAvail < 0x1100000)
    {
        bool bFreed = false;
        switch (iMemoryPassesRun)
        {
        case 4:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            TESGameSound::iXAudioMaxCacheSize.uValue.u = 0x80000;
            GetAudioManager()->ComposeMessage(CACHE_SIZE_CHANGED, 0, 0, 0, 0);
            bFreed = true;
            break;
        case 5:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            tes->ClearAllCells(true, false);
            CleanUpMemory(true);
            bFreed = true;
            break;
        case 6:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            tes->GetGridDistantArray()->UnloadAll();
            CleanUpMemory(true);
            bFreed = true;
            break;
        case 7:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            GetAudioManager()->ComposeMessage(ENABLE_SOUND_CACHE, 0, 0, 0, 0);
            bFreed = true;
            break;
        case 8:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            if (!g_bAudioStreamBuffersLimited || g_uiFileCacheBufferSize > 0x2000)
            {
                g_iAudioStreamBufferCount = 3;
                g_uiFileCacheBufferSize = 0x2000;
                g_bAudioStreamBuffersLimited = true;
                GetAudioManager()->MediaClose();
                bFreed = true;
            }
            else
                iMemoryPassesRun++;
            break;
        case 9:
            if (uiAvail >= 0xA00000)
                bDone = true;
            else
                iMemoryPassesRun++;
            break;
        }
        if (bFreed)
        {
            iMemoryPassesRun++;
            MEMORYSTATUS kStatus;
            GlobalMemoryStatus(&kStatus);
            uiAvail = kStatus.dwAvailPhys;
        }
    }
    if (!bDone && !bFirstPass)
    {
        iMemoryPassesRun = 0;
        bDone = true;
    }
    while (!bDone && iMemoryPassesRun <= 12 && uiAvail < 0xA00000)
    {
        bool bFreed = false;
        switch (iMemoryPassesRun)
        {
        case 10:
        {
            if (!bInMenu)
                tes->ShowLoadingMenu();
            g_iAudioStreamBufferCount = 0;
            AudioManager* pAudio = GetAudioManager();
            g_bAudioStreamBuffersLimited = true;
            if (pAudio->pMediaHandle && (pAudio->iMediaFlags & 2))
            {
                pAudio->pMediaHandle->Stop();
                pAudio->iMediaFlags &= ~2;
            }
            pAudio = GetAudioManager();
            if (pAudio->pMediaHandle)
            {
                pAudio->pMediaHandle->Pause();
                pAudio->iMediaFlags |= 4;
                g_bMusicPausedForMemory = true;
            }
            bFreed = true;
            break;
        }
        case 11:
            if (!bInMenu)
                tes->ShowLoadingMenu();
            if (pPlayer->pParentCell)
            {
                TESObjectREFR* pBag = pPlayer->pParentCell->GetLootBag();
                if (!pBag)
                    pPlayer->pParentCell->CreateLootBagAtRef(pPlayer);
                else
                    pPlayer->pParentCell->FillLootBag(pBag);
                CleanUpMemory(false);
            }
            bFreed = true;
            break;
        case 12:
            iMemoryPassesRun = 0;
            bDone = true;
            break;
        }
        if (bFreed)
        {
            iMemoryPassesRun++;
            MEMORYSTATUS kStatus;
            GlobalMemoryStatus(&kStatus);
            uiAvail = kStatus.dwAvailPhys;
        }
    }
    g_kMemoryProblemLock.Leave();
    SetDeviceThreadMode(2);
}
#endif











class NiAVObject;

#include "TESShared/BSTimer.h"
#include "TESShared/Settings/XSettingsFile.h"
#include "Oblivion/Misc/XFileCache.h"
#include "Oblivion/Misc/XGamerProfile.h"
#include "BSShader/SkyShader.h"
#include "Oblivion/Misc/Main.h"
#include "Oblivion/Misc/HitReaction.h"
#include "Oblivion/Misc/PlayerOptions.h"
#include "Launcher/Launcher.h"
#include "Launcher/Fonts.h"
#include "Launcher/ModOverlay.h"
#include "Oblivion/Interface/Menus/VideoMenu.h"
#include "Oblivion/Misc/WeaponSweep.h"
#include "TESShared/TESTerrainLODManager.h"
#include "TESShared/MenuGameSettings.h"
#include "Port/Platform.h"
#if defined(_WIN32) && defined(VIBLIVION_SDL)
#include "RHI/RHI.h"
#endif
#include "RHI/DebugOverlay.h"
#include "DevTools/DevTools.h"
#ifdef VIBLIVION_DEV_TOOLS
#include "Coop/engine/Session.h"
#endif
#include "SDK/zlib/zlib121/zlib.h"

// Frame counter, incremented once per Main::OnIdle.
// GLOBAL PC1.2.1 0x00B02C54 XB1.2.1 ? PC1.2 0x00B02C54 PC1.1 0x00AC4ACC PC1.0 0x00AAF4D8 XB1.0 ?. Name src: OR PDB
UInt32 Main::iFrameCounter = 1;

#if OBLIVION_VERSION < OBLIVION_1_1_425
// 1.1 change: the out-of-line refraction test is gone (its only callers, the Lighting30 LOD passes, no longer test it).
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 0x00404880 XB1.0 ?.
bool BSShaderManager_IsRefractionEnabled()
{
    return BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2;
}
#endif

// Applies fog distances to the loaded cells; near-only skips cells further than one from the centre.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00405090 XB1.2.1 0x821131E0 PC1.2 0x00405050 PC1.1 0x004048D0 PC1.0 0x004048B0 XB1.0 ?.
void DetachLoadedCellTrees(bool abNearOnly, float afNear, float afFar)
{
    UInt32 uiCount = tes->GetExteriorBufferSize();
    if (tes->GetInterior())
        uiCount = 1;
    for (UInt32 i = 0; i < uiCount; i++)
    {
        TESObjectCELL* pCell = tes->GetInterior();
        if (!pCell)
        {
            pCell = tes->pExteriorBuffer[i];
            if (!pCell)
                continue;
        }
        if (abNearOnly)
        {
            SInt32 iX = pCell->GetDataX();
            SInt32 iY = pCell->GetDataY();
            if (abs(tes->GetCurrentGridX() - iX) < 2 && abs(tes->GetCurrentGridY() - iY) < 2)
                continue;
        }
        pCell->DetachTrees(afNear, afFar);
    }
    tes->CleanUpUnusedTextures(true);
}

// Reports a shader error together with the editor ID of the owning reference.

// Name src: inferred.
// FUNCTION PC1.2.1 0x00405150 XB1.2.1 ? PC1.2 0x00405110 PC1.1 0x00404980 PC1.0 0x00404960 XB1.0 ?.
void ShaderErrorWarning(const char* apMessage, NiAVObject* apObject)
{
    char acBuffer[0x100];
    if (apObject)
    {
        TESObjectREFR* pRef = TESObjectREFR::FindReferenceFor3D(apObject);
        if (pRef && pRef->GetFormEditorID())
        {
#if OBLIVION_VERSION < OBLIVION_1_1_425
            BS_ASSERT_MSG(strlen(pRef->GetFormEditorID()) + strlen(apMessage) + 5 < 0xFF, "Shader error string is too long.", "C:\\Projects\\tes4\\Oblivion\\Misc\\Main.cpp", 968);
#else
            if (strlen(pRef->GetFormEditorID()) + strlen(apMessage) + 5 >= 0xFF)
                BSShaderManagerAssert("Shader error string is too long.", ".\\Misc\\Main.cpp", 0x475);
#endif
            sprintf(acBuffer, "%s :: %s", pRef->GetFormEditorID(), apMessage);
            strcat(acBuffer, apMessage);
            Warning(acBuffer);
            return;
        }
    }
    Warning(apMessage);
}

#ifdef VIBLIVION
// g_pfnShaderLog is variadic; called through it, ShaderErrorWarning read its object from a stray register (arm64).
static void ShaderLogVarArgs(const char* apMessage, ...)
{
    ShaderErrorWarning(apMessage, 0);
}
#endif

// Time value used by animated shaders: zero while paused, game seconds or real ticks.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00404AB0 PC1.0 0x00404A90 XB1.0 ?.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
float ShaderTimer(bool abFrame)
{
    if (abFrame)
    {
        if (!Interface::GetMenuMode())
            return appTimer.GetSeconds();
        return 0.0f;
    }
    return appCalendar.GetHour() * 3600.0f;
}
#else
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00405290 XB1.2.1 0x821138B8 PC1.2 0x00405250 PC1.1 - PC1.0 - XB1.0 -.
float ShaderTimer(bool abFrame, bool abGameTime)
{
    if (abFrame)
    {
        if (!Interface::GetMenuMode())
            return appTimer.GetSeconds();
        return 0.0f;
    }
    if (abGameTime)
        return appCalendar.GetHour() * 60.0 * 60.0;
    return (float)appTimer.GetTime();
}
#endif

// Creates the renderer and quits with a message box when that fails.
#ifndef XENON // no Xbox counterpart (PC-only API)
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004052F0 XB1.2.1 - PC1.2 0x004052B0 PC1.1 0x00404C90 PC1.0 0x00404C70 XB1.0 -.
void Main::InitRenderer()
{
    char acBuffer[0x200];
    if (!Renderer::Init(hWnd, hInstance))
    {
        sprintf(acBuffer, "Failed to initialize renderer.\n%s", Renderer::QReason());
        MessageBoxA(0, acBuffer, "Oblivion", 0);
        ExitProcess(0);
    }
}
#endif // !XENON

// Moves the menu cursor to a window position while the game window is active.
#ifndef XENON // no Xbox counterpart (PC-only API)
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00405370 XB1.2.1 - PC1.2 0x00405330 PC1.1 0x00404D00 PC1.0 0x00404CE0 XB1.0 -.
bool Main::WmMouseMove(SInt32 aiX, SInt32 aiY)
{
#ifdef VIBLIVION_SDL
    if (port::IsWindowActive() && Interface::GetMenuMode() && pControls && (*(UInt32*)pControls & 8)
#else
    if (GetActiveWindow() == hWnd && Interface::GetMenuMode() && pControls && (*(UInt32*)pControls & 8)
#endif
        && !Renderer::QFullScreen())
    {
#ifdef VIBLIVION
        // Window points to the back buffer through the Retina scale and Present's fit; outside the image, ignored.
        float fX, fY;
        if (port::WindowToImage(aiX, aiY, (UInt32)Renderer::GetScreenWidth(), (UInt32)Renderer::GetScreenHeight(), fX, fY))
            Interface::SetCursorPos(fX, fY);
#else
        Interface::SetCursorPos((float)aiX / Renderer::GetScreenWidth(), (float)aiY / Renderer::GetScreenHeight());
#endif
        return true;
    }
    return false;
}
#endif // !XENON

// Whether the source texture's filename has a "\menus" directory component.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x004053E0 XB1.2.1 ? PC1.2 0x004053A0 PC1.1 0x00404D60 PC1.0 0x00404D40 XB1.0 ?.
bool MenuConsole::IsMenuTexture(NiSourceTexture* apTexture)
{
    bool bResult = false;
    if (apTexture && apTexture->GetFilename())
    {
        const char* pSlash = strchr(apTexture->GetFilename(), '\\');
        while (pSlash)
        {
            if (!_strnicmp(pSlash, "\\menus", 6))
            {
                bResult = true;
                break;
            }
            pSlash = strchr(pSlash + 1, '\\');
        }
    }
    return bResult;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Whether shadows are on (SM3 and the shadow pass enabled).
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004053E0 PC1.0 F0x004053F0 XB1.0 ?.
bool GetShadowPassEnabled()
{
    return BSShaderManager::GetShadows();
}

// Turns the shadow pass on or off.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00404750 PC1.0 0x004045F0 XB1.0 ?.
void SetShadowPassEnabled(bool abEnable)
{
    if (abEnable)
        BSShaderManager::iEnabledPasses |= 0x10;
    else
        BSShaderManager::iEnabledPasses &= ~0x10;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004040A0 XB1.2.1 ? PC1.2 0x004040B0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template bool SettingCollection<Setting>::Open(const char*, bool);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0040C180 XB1.2.1 0x8211B000 PC1.2 0x0040C150 PC1.1 0x00408450 PC1.0 0x00408580 XB1.0 ?.
template bool SettingCollection<Setting>::WriteSettingsToFile(const char*);

template NiDX9ResetNotifyFunc NiTArray<NiDX9ResetNotifyFunc>::RemoveAt(unsigned int);

template NiDX9LostDeviceNotifyFunc NiTArray<NiDX9LostDeviceNotifyFunc>::RemoveAt(unsigned int);

template void* NiTArray<void*>::RemoveAt(unsigned int);

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0040C220 XB1.2.1 ? PC1.2 0x0040C1F0 PC1.1 0x00406B70 PC1.0 0x00406CA0 XB1.0 ?.
bool NiDX9Renderer::RemoveResetNotificationFunc(RESETNOTIFYFUNC pfnNotify)
{
    unsigned int uiIndex = FindResetNotificationFunc(pfnNotify);
    if (uiIndex == UINT_MAX)
        return false;

    m_kResetNotifyFuncs.RemoveAt(uiIndex);
    m_kResetNotifyFuncData.RemoveAt(uiIndex);
    return true;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0040C2F0 XB1.2.1 ? PC1.2 0x0040C2C0 PC1.1 0x00406C40 PC1.0 0x00406D70 XB1.0 ?.
bool NiDX9Renderer::RemoveLostDeviceNotificationFunc(LOSTDEVICENOTIFYFUNC pfnNotify)
{
    unsigned int uiIndex = FindLostDeviceNotificationFunc(pfnNotify);
    if (uiIndex == UINT_MAX)
        return false;

    m_kLostDeviceNotifyFuncs.RemoveAt(uiIndex);
    m_kLostDeviceNotifyFuncData.RemoveAt(uiIndex);
    return true;
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x004010C0 XB1.2.1 0x82110160 PC1.2 0x004010C0 PC1.1 0x004010D0 PC1.0 0x00401560 XB1.0 ?.
NiActorManager::TimelineData::~TimelineData()
{
    m_spMatchObject = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401210 XB1.2.1 ? PC1.2 0x00401210 PC1.1 0x00401630 PC1.0 0x004014E0 XB1.0 ?.
UInt32 GetAvailablePhysicalMemory()
{
    MEMORYSTATUS status;
    GlobalMemoryStatus(&status);
    return status.dwAvailPhys;
}

// FUNCTION PC1.2.1 0x004027D0 XB1.2.1 ? PC1.2 0x004027E0 PC1.1 0x004010B0 PC1.0 0x00401540 XB1.0 ?.
template NiPointer<NiD3DPass>::~NiPointer();

// Globals the code reaches by their executable address.

// Name src: inferred.
// FUNCTION PC1.2.1 0x00403BE0 XB1.2.1 ? PC1.2 0x00403BF0 PC1.1 0x00402E90 PC1.0 0x00402DF0 XB1.0 ?.
SInt32* Setting::GetIntPtr()
{
    if (!this)
        Setting::stdef.i = 0;
    return this ? &uValue.i : &Setting::stdef.i;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: inferred.
// FUNCTION PC1.2.1 0x00403C00 XB1.2.1 ? PC1.2 0x00403C10 PC1.1 - PC1.0 - XB1.0 -.
float* Setting::GetFloatPtr()
{
    if (!this)
        Setting::stdef.f = 0.0f;
    return this ? (float*)this : &Setting::stdef.f;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00404DF0 XB1.2.1 ? PC1.2 0x00404E00 PC1.1 0x00404620 PC1.0 0x00404590 XB1.0 ?.
UInt8& Setting::UChar()
{
    if (!this)
        Setting::stdef.h = 0;
    return this ? *(UInt8*)this : Setting::stdef.h;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00404E10 XB1.2.1 ? PC1.2 0x00404E20 PC1.1 0x00404640 PC1.0 0x004045B0 XB1.0 ?.
Setting::operator bool()
{
    bool* p;
    if (this)
        p = (bool*)this;
    else
    {
        Setting::stdef.b = false;
        p = &Setting::stdef.b;
    }
    return *p;
}

// Value of a float setting, or 0 for a missing one.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00404E30 XB1.2.1 ? PC1.2 0x00404E40 PC1.1 0x00404660 PC1.0 0x004045D0 XB1.0 ?.
float Setting::GetFloat()
{
    float* p;
    if (this)
        p = &uValue.f;
    else
    {
        Setting::stdef.f = 0.0f;
        p = &Setting::stdef.f;
    }
    return *p;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00404DD0 XB1.2.1 ? PC1.2 0x00404DE0 PC1.1 0x004045A0 PC1.0 0x00404510 XB1.0 ?.
UInt32 IsParallelUpdateActive()
{
    if (NiParallelUpdateTaskManager::ms_pkManager)
    {
        UInt8 active = NiParallelUpdateTaskManager::ms_pkManager->IsActive();
        switch (active)
        {
        case 0:
            break;
        default:
            return 1;
        }
    }
    return 0;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // 1.0/1.1 read BSShaderManager::eShaderLevel directly
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00404F00 XB1.2.1 0x8211B9A8 PC1.2 0x00404F30 PC1.1 - PC1.0 - XB1.0 -.
SInt32 BSShaderManager::GetShaderLevel(UInt8 alternate)
{
    return alternate ? g_uiShaderModelAlternate : BSShaderManager::eShaderLevel;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00404FB0 XB1.2.1 ? PC1.2 0x00404FE0 PC1.1 0x00404820 PC1.0 0x004047A0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00405070 XB1.2.1 ? PC1.2 0x004711D0 PC1.1 0x00404F80 PC1.0 0x004924E0 XB1.0 ?.

// Name src: inferred.
// FUNCTION PC1.2.1 0x0040FD70 XB1.2.1 ? PC1.2 0x0040FD40 PC1.1 0x0040F0D0 PC1.0 0x0040F200 XB1.0 ?.
void* FormHeapAllocate(UInt32 size)
{
    return g_formHeap.AllocateMemory(size, 1);
}

// Whether N-patches are used.
// Required vertex and pixel shader versions. Names unknown.

// Name src: inferred.
// FUNCTION PC1.2.1 0x004979E0 XB1.2.1 ? PC1.2 0x004978A0 PC1.1 0x004901D0 PC1.0 0x00490530 XB1.0 ?.
UInt32 FrameBufferFormatToD3D(UInt32 index)
{
    switch (index)
    {
    case 0:
        return 0;
    case 1:
        return 20;
    case 2:
        return 21;
    case 3:
        return 22;
    case 4:
        return 23;
    case 5:
        return 24;
    case 6:
        return 25;
    case 7:
        return 26;
    case 8:
        return 27;
    case 9:
        return 28;
    case 10:
        return 29;
    case 11:
        return 30;
    case 12:
        return 111;
    case 13:
        return 112;
    case 14:
        return 113;
    case 15:
        return 114;
    case 16:
        return 115;
    case 17:
        return 116;
    default:
        return 0;
    }
}
void SelectShaderLevel(UInt32 auiPixelVersion, UInt32 auiVertexVersion, bool abForceLow, SInt32 aiExtended,
    const char* apcVendor, SInt32 aiMemory);

// The reference the debug text describes.
// The debug page shown.
// GLOBAL PC1.2.1 0x00B02E0C XB1.2.1 0x82A6FCB4 PC1.2 0x00B02E0C PC1.1 0x00AEAB80 PC1.0 0x00AD5270 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugText;
// Whether the debug text is suppressed.
// Whether the debug reference is the player.
// Whether the debug reference was picked.

void* Instance(UInt32 auiArg);
extern SettingT<INISettingCollection> iDebugTextFont;
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;

// The frame rate counter: the frames counted and the time accumulated since the last whole second.
// GLOBAL PC1.2.1 0x00B33400 XB1.2.1 ? PC1.2 0x00B33400 PC1.1 0x00AEAD24 PC1.0 0x00AD5414 XB1.0 ?. Name src: inferred
SInt16 g_sDebugFPS;
// GLOBAL PC1.2.1 0x00B33404 XB1.2.1 ? PC1.2 0x00B33404 PC1.1 0x00AEAD28 PC1.0 0x00AD5418 XB1.0 ?. Name src: inferred
float g_fDebugFPSTime;
// GLOBAL PC1.2.1 0x00B33408 XB1.2.1 ? PC1.2 0x00B33408 PC1.1 0x00AEAD2C PC1.0 0x00AD541C XB1.0 ?. Name src: inferred
UInt16 g_usDebugFrameCount;
// GLOBAL PC1.2.1 0x00B3340C XB1.2.1 ? PC1.2 0x00B3340C PC1.1 0x00AEAD30 PC1.0 0x00AD5420 XB1.0 ?. Name src: inferred
UInt32 g_uiDebugLastTime;
// GLOBAL PC1.2.1 0x00B33410 XB1.2.1 ? PC1.2 0x00B33410 PC1.1 0x00AEAD34 PC1.0 0x00AD5424 XB1.0 ?. Name src: inferred
UInt32 g_uiDebugTimerFrame;
// The lowest left and right lines drawn last frame; the rest are blanked.
// GLOBAL PC1.2.1 0x00B333F8 XB1.2.1 ? PC1.2 0x00B333F8 PC1.1 0x00AEAD1C PC1.0 0x00AD540C XB1.0 ?. Name src: inferred
SInt32 g_iDebugRightEnd;
// GLOBAL PC1.2.1 0x00B333FC XB1.2.1 ? PC1.2 0x00B333FC PC1.1 0x00AEAD20 PC1.0 0x00AD5410 XB1.0 ?. Name src: inferred
SInt32 g_iDebugLeftEnd;
// GLOBAL PC1.2.1 0x00B02E1C XB1.2.1 ? PC1.2 0x00B02E1C PC1.1 0x00AEAB54 PC1.0 0x00AD5244 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextTopBottomOffset;
// GLOBAL PC1.2.1 0x00B02E14 XB1.2.1 ? PC1.2 0x00B02E14 PC1.1 0x00AEAC90 PC1.0 0x00AD5380 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bShowMenuTextureUse;
// Names of the path high failure states.
// GLOBAL PC1.2.1 0x00B15808 XB1.2.1 ? PC1.2 0x00B15808 PC1.1 0x00AD5F20 PC1.0 0x00AC0930 XB1.0 ?. Name src: inferred
const char* g_apszPathFailStateNames[3] = { "NONE", "FAILING: Try Left", "FAILING: Try Right" };
// Names of the path avoider states.
// GLOBAL PC1.2.1 0x00B15728 XB1.2.1 ? PC1.2 0x00B15728 PC1.1 0x00AD5E58 PC1.0 0x00AC0868 XB1.0 ?. Name src: inferred
const char* g_apszAvoidStateNames[8] = { "NO AVOIDANCE", "Checking Obstacle", "Avoiding Obstacle", "Avoiding: Angling Left", "Avoiding: Angling Right", "Waiting", "Forcing New Path", "FAILED" };
// Names of the package procedures.
// GLOBAL PC1.2.1 0x00B15020 XB1.2.1 ? PC1.2 0x00B15020 PC1.1 0x00AD5754 PC1.0 0x00AC0164 XB1.0 ?. Name src: inferred
const char* g_apszProcedureNames[44] = { "PROCEDURE_TRAVEL", "PROCEDURE_WANDER", "PROCEDURE_ACTIVATE", "PROCEDURE_AQUIRE", "PROCEDURE_SLEEP", "PROCEDURE_EAT", "PROCEDURE_FOLLOW", "PROCEDURE_ESCORT", "PROCEDURE_ALARM", "PROCEDURE_COMBAT", "PROCEDURE_FLEE", "PROCEDURE_YIELD", "PROCEDURE_DIALOGUE", "PROCEDURE_WAIT", "PROCEDURE_TRAVEL_TARGET", "PROCEDURE_PURSUE", "PROCEDURE_GREET", "PROCEDURE_CREATE_FOLLOW", "PROCEDURE_OBSERVE_COMBAT", "PROCEDURE_OBSERVE_DIALOGUE", "PROCEDURE_GREET_DEAD", "PROCEDURE_WARN", "PROCEDURE_GET_UP", "PROCEDURE_MOUNT_HORSE", "PROCEDURE_DISMOUNT_HORSE", "PROCEDURE_DO_NOTHING", "PROCEDURE_CAST_SPELL", "PROCEDURE_AIM", "PROCEDURE_NOTIFY", "PROCEDURE_ACCOMPANY", "PROCEDURE_USE_ITEM_AT", "PROCEDURE_FEED", "PROCEDURE_AMBUSH_WAIT", "PROCEDURE_SURFACE", "PROCEDURE_WAIT_FOR_SPELL", "PROCEDURE_CHOOSE_CAST", "PROCEDURE_FLEE_NON_COMBAT", "PROCEDURE_REMOVE_WORN_ITEMS", "PROCEDURE_SEARCH", "PROCEDURE_CLEAR_MOUNT_POSITION", "PROCEDURE_SUMMON_CREATURE_DEFEND", "PROCEDURE_MOVEMENT_BLOCKED", "PROCEDURE_UNEQUIP_ARMOR", "PROCEDURE_DONE" };
// Names of the anim actions.
// GLOBAL PC1.2.1 0x00B14C80 XB1.2.1 ? PC1.2 0x00B14C80 PC1.1 0x00AD5578 PC1.0 0x00ABFF88 XB1.0 ?. Name src: inferred
const char* g_apszAnimActionNames[13] = { "Equip Weapon", "Unequip Weapon", "Attack", "Attack Follow Through", "Attack Bow", "Attack Bow Arrow Attached", "Block", "Recoil", "Stagger", "Dodge", "Lower Body Anim", "Special Idle", "Script Animation" };
// Names of the controller sequence states.
// GLOBAL PC1.2.1 0x00B02C58 XB1.2.1 ? PC1.2 0x00B02C58 PC1.1 0x00AC4AD0 PC1.0 0x00AAF4DC XB1.0 ?. Name src: inferred
const char* g_apszSequenceStateNames[7] = { "INACTIVE", "ANIMATING", "EASEIN", "EASEOUT", "TRANSSOURCE", "TRANSDEST", "MORPHSOURCE" };
// Names of the controller cycle types.
// GLOBAL PC1.2.1 0x00B02C74 XB1.2.1 ? PC1.2 0x00B02C74 PC1.1 0x00AC4AEC PC1.0 0x00AAF4F8 XB1.0 ?. Name src: inferred
const char* g_apszCycleTypeNames[3] = { "LOOP", "REVERSE", "CLAMP" };
extern const char* animGroupSectionNames[5];
extern const char* animMoveInfo[4];
// GLOBAL PC1.2.1 0x00B42D5C XB1.2.1 ? PC1.2 0x00B9E89C PC1.1 0x00B68CD4 PC1.0 0x00B4F4BC XB1.0 ?. Name src: inferred
extern UInt32 g_uiDistantLODGeometryCount;
extern SettingT<GameSettingCollection> fPathPointFailureTimeLimit;

// The last 60 frame profiles and their averaged tree, as AverageEntry.cpp declares it.
// Type location src: inferred.
struct ProfileAverager
{
    // Rebuilds the averaged tree from the stored frames.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x006B9520 XB1.2.1 ? PC1.2 0x006B8F00 PC1.1 0x006A0170 PC1.0 0x006A0150 XB1.0 ?.
    void BuildAverageTree();
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x006B9510 XB1.2.1 ? PC1.2 F0x006B8EF0 PC1.1 F0x006A0160 PC1.0 F0x006A0140 XB1.0 ?.
    ProfileEntry* GetMaxFrame();

    UInt32 pad00;                                       // 00. Name src: inferred
    NiPointer<AverageEntry> spRoot;                     // 04. Name src: inferred
    ProfileEntry* apFrames[60];                         // 08. Name src: inferred
    UInt32 padF8;                                       // F8. Name src: inferred
    ProfileEntry* pMaxFrame;                            // FC. Name src: inferred
};
// GLOBAL PC1.2.1 0x00B3C21C XB1.2.1 ? PC1.2 0x00B3C21C PC1.1 0x00B00544 PC1.0 0x00AE68E4 XB1.0 ?. Name src: inferred
ProfileAverager* g_pProfileAverager;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00404E90 XB1.2.1 ? PC1.2 0x00404EA0 PC1.1 0x004046C0 PC1.0 0x00404680 XB1.0 ?.

void GetAccumulatorStats(UInt32* apuiObjectCount, UInt32* apuiOccludedGeometry, UInt32* apuiTotalTriangles, UInt32* apuiBatchCount, UInt32* apuiAccumTriangles, UInt32* apuiPassBytes, UInt32* apuiOcclusionGeometry, UInt32* apuiOcclusionTriangles, UInt32* apuiWaitForQueryLoops,
    UInt32* apuiWaitForBoundVolumeQueryLoops, UInt32* apuiWaitForSunQueryFrames);

// Whether the console menu is open.

// Draws a line of debug text at the left or the right column and moves that column down a line.
#define DEBUGTEXT_LEFT(apText)                                                                                   \
    (Interface::Print(apText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1), iYLeft += iLine)
#define DEBUGTEXT_RIGHT(apText)                                                                                  \
    (Interface::Print(apText, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iYRight, 3, -1),  \
        iYRight += iLine)
// The value column of the counter pages.
#define DEBUGTEXT_VALUE(apText)                                                                                  \
    (Interface::Print(apText, (float)(iDebugTextLeftRightOffset.uValue.i + 0x1C2), (float)iYLeft, 1, -1),   \
        iYLeft += iLine)

// Appends the movement flag names of a process (expanded in place at both uses).
#define DEBUGTEXT_APPEND_MOVEMENT(apBuffer, auiFlags)                             \
    do                                                                            \
    {                                                                             \
        UInt32 uiMoveFlags = (auiFlags);                                          \
        if (uiMoveFlags & 0x100)                                                  \
            strcat(apBuffer, "Walk ");                                            \
        if (uiMoveFlags & 0x200)                                                  \
            strcat(apBuffer, "Run ");                                             \
        if (uiMoveFlags & 0x400)                                                  \
            strcat(apBuffer, "Sneak ");                                           \
        if (uiMoveFlags & 0x800)                                                  \
            strcat(apBuffer, "Swim ");                                            \
        if (uiMoveFlags & 0x1000)                                                 \
            strcat(apBuffer, "Jump ");                                            \
        if (uiMoveFlags & 0x2000)                                                 \
            strcat(apBuffer, "Fly ");                                             \
        if (uiMoveFlags & 0x4000)                                                 \
            strcat(apBuffer, "Fall ");                                            \
        if (uiMoveFlags & 0x8000)                                                 \
            strcat(apBuffer, "Slide ");                                           \
        if (uiMoveFlags & 0x10)                                                   \
            strcat(apBuffer, "TurnLeft ");                                        \
        if (uiMoveFlags & 0x20)                                                   \
            strcat(apBuffer, "TurnRight ");                                       \
        if (uiMoveFlags & 1)                                                      \
            strcat(apBuffer, "Forward ");                                         \
        if (uiMoveFlags & 2)                                                      \
            strcat(apBuffer, "Backward ");                                        \
        if (uiMoveFlags & 4)                                                      \
            strcat(apBuffer, "Left ");                                            \
        if (uiMoveFlags & 8)                                                      \
            strcat(apBuffer, "Right ");                                           \
    } while (0)

// Draws the debug text: follows the console's selected reference (else the player), cycles the debug page with the
// page keys, prints the frame rate and then the current page, and blanks the lines left over from last frame.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00407AE0 XB1.2.1 ? PC1.2 0x00407AB0 PC1.1 0x004088F0 PC1.0 0x00408A20 XB1.0 ?.
void Main::DisplayDebugText()
{
    // GLOBAL PC1.2.1 0x00B33415 XB1.2.1 ? PC1.2 0x00B33415 PC1.1 0x00AEAD39 PC1.0 0x00AD5429 XB1.0 ?. Name src: inferred
    static bool g_bDebugRefPicked;
    // GLOBAL PC1.2.1 0x00B33414 XB1.2.1 ? PC1.2 0x00B33414 PC1.1 0x00AEAD38 PC1.0 0x00AD5428 XB1.0 ?. Name src: inferred
    static bool g_bDebugRefIsPlayer;
#ifdef VIBLIVION
    if (!Interface::IsDebugTextVisible())
        FpsUnlock::DrawStats();
#endif
    if (g_processManager.bShowDetectionStats)
        return;
    if (!MenuConsole::Instance(true)->IsVisible() && Main::pDebugTextReference)
        g_bDebugRefPicked = false;
    else
    {
        TESObjectREFR* pRef = Interface::GetTargetREFR();
        if (pRef)
        {
            g_bDebugRefIsPlayer = pRef == (TESObjectREFR*)pPlayer;
            Main::pDebugTextReference = pRef;
        }
        else if (!g_bDebugRefPicked && Main::pDebugTextReference
            && (Main::pDebugTextReference != (TESObjectREFR*)pPlayer || g_bDebugRefIsPlayer))
            Interface::SetTargetREFR(Main::pDebugTextReference);
        else
            Main::pDebugTextReference = pPlayer;
        g_bDebugRefPicked = true;
    }
    if (!Interface::IsDebugTextVisible())
        return;
    if (pControls->GetKeyboardButton(0x46, 1))
    {
        DebugText::Instance(true)->DeleteAllDebugText();
        if (pControls->GetKeyboardButton(0x2A, 0) || pControls->GetKeyboardButton(0x36, 0))
            iDebugText.uValue.i--;
        else
            iDebugText.uValue.i++;
    }
    if (iDebugText.uValue.i < 0)
        iDebugText.uValue.i = 0x20;
    else if (iDebugText.uValue.i >= 0x21)
        iDebugText.uValue.i = 0;

    Actor* pActor = dynamic_cast<Actor*>(Main::pDebugTextReference);
    SInt32 iFontIndex = iDebugTextFont.uValue.i - 1;
    Font* pFont = FontManager::Instance()->pFont[iFontIndex];
    SInt32 iLine = (SInt32)(pFont->GetBaseLine() + 3.0);
    SInt32 iYRight = iDebugTextTopBottomOffset.uValue.i + iLine;
    SInt32 iYLeft = iYRight;

    UInt32 uiStart;
    if (g_uiDebugTimerFrame != appTimer.GetStartTime())
    {
        uiStart = appTimer.GetTime();
        g_uiDebugTimerFrame = appTimer.GetStartTime();
    }
    else
        uiStart = g_uiDebugLastTime;
    UInt32 uiNow = appTimer.GetTime();
    float fDelta = (float)(uiNow - uiStart) * (double)0.001f;
    g_usDebugFrameCount++;
    g_uiDebugLastTime = uiNow;
    g_fDebugFPSTime += fDelta;
    SInt16 sFPS;
    if (g_fDebugFPSTime >= 1.0f)
    {
        if ((iDebugText.uValue.i == 0x18 || iDebugText.uValue.i == 0x19) && !MenuConsole::Instance(true)->IsVisible())
            DebugText::Instance(true)->DeleteAllDebugText();
        double dAccum = g_fDebugFPSTime;
        sFPS = g_usDebugFrameCount;
        g_sDebugFPS = sFPS;
        g_fDebugFPSTime = dAccum - FloorValue(g_fDebugFPSTime);
        g_usDebugFrameCount = 0;
    }
    else
        sFPS = g_sDebugFPS;

    char acText[200];
    if (bhkWorld::iUpdateType != 0xA)
        sprintf(acText, "FPS %d (Type %d)", (SInt32)sFPS, bhkWorld::iUpdateType);
    else
        sprintf(acText, "FPS %d (%d)", (SInt32)sFPS, (SInt32)(1.0f / bhkWorld::fChaseDelta));
    DEBUGTEXT_RIGHT(acText);

    switch (iDebugText.uValue.i)
    {
    case 31:
    {
        TESObjectREFR* pRef = Main::pDebugTextReference;
        if (pRef && pRef->IsActor())
        {
            Actor* pPathActor = dynamic_cast<Actor*>(Main::pDebugTextReference);
            NiPoint3 kPos = pPathActor->GetLocationOnReference();
            DEBUGTEXT_RIGHT(pPathActor->GetFullName());
            TESObjectCELL* pCell = pPathActor->GetParentCell();
            TESWorldSpace* pWorld = pPathActor->GetWorldSpace();
            if (pCell && pCell->GetInterior())
            {
                _snprintf(acText, 200, "Actor Loc: Interior '%s'", pCell->GetFormEditorID());
                DEBUGTEXT_RIGHT(acText);
            }
            else if (pWorld)
            {
                SInt32 y = FastFloatToInt(kPos.y);
                SInt32 x = FastFloatToInt(kPos.x);
                const char* worldID = pWorld->GetFormEditorID();
                _snprintf(acText, 200, "Actor Loc: World '%s' (%i, %i)", worldID, x >> 12, y >> 12);
                DEBUGTEXT_RIGHT(acText);
            }
            else
            {
                _snprintf(acText, 200, "Actor Loc: UNKNOWN");
                DEBUGTEXT_RIGHT(acText);
            }
            _snprintf(acText, 200, "Actor Heading: %0.2f", pPathActor->GetHeading() * 57.2957763671875);
            DEBUGTEXT_RIGHT(acText);
            _snprintf(acText, 200, "Actor Pos: ( %.0f, %.0f, %.0f )", kPos.x, kPos.y, kPos.z);
            DEBUGTEXT_RIGHT(acText);
            iYRight += iLine;
            if (pPathActor->GetCurrentAIProcess())
            {
                PathLow* pPath = (PathLow*)pPathActor->GetCurrentAIProcess()->GetPathSystem();
                if (pPath)
                {
                    _snprintf(acText, 200, "------------------------");
                    DEBUGTEXT_RIGHT(acText);
                    if (pPath->GetPathingFailed())
                    {
                        _snprintf(acText, 200, "Overall Pathing Status: FAILED");
                        DEBUGTEXT_RIGHT(acText);
                    }
                    else
                    {
                        _snprintf(acText, 200, "Overall Pathing Status: Active");
                        DEBUGTEXT_RIGHT(acText);
                    }
                    if (!pPath->IsLowPathTargetListEmpty())
                    {
                        _snprintf(acText, 200, "------------------------");
                        DEBUGTEXT_RIGHT(acText);
                        TESForm* pSpace = pPath->GetFinalLowTargetSpace();
                        if (!pSpace)
                            pSpace = (TESForm*)pPathActor->GetSpace();
                        TESObjectCELL* pTargetCell = dynamic_cast<TESObjectCELL*>(pSpace);
                        TESWorldSpace* pTargetWorld = dynamic_cast<TESWorldSpace*>(pSpace);
                        if (pTargetCell)
                        {
                            _snprintf(acText, 200, "Final Target Loc: Interior '%s'", pTargetCell->GetFormEditorID());
                            DEBUGTEXT_RIGHT(acText);
                        }
                        else if (pTargetWorld)
                        {
                            _snprintf(acText, 200, "Final Target Loc: World '%s'", pTargetWorld->GetFormEditorID());
                            DEBUGTEXT_RIGHT(acText);
                        }
                        else
                        {
                            _snprintf(acText, 200, "Final Target Loc: UNKNOWN");
                            DEBUGTEXT_RIGHT(acText);
                        }
                        NiPoint3 kTarget = pPath->GetFinalLowTargetCoord();
                        _snprintf(acText, 200, "Final Target Pos: ( %.0f, %.0f, %.0f )", kTarget.x, kTarget.y, kTarget.z);
                        DEBUGTEXT_RIGHT(acText);
                        kTarget = pPath->GetCurrentLowTargetCoord();
                        _snprintf(acText, 200, "Current Low Target Pos: ( %.0f, %.0f, %.0f )", kTarget.x, kTarget.y,
                            kTarget.z);
                        DEBUGTEXT_RIGHT(acText);
                        PathMiddleHigh* pMiddle = dynamic_cast<PathMiddleHigh*>(pPath);
                        if (pMiddle)
                        {
                            _snprintf(acText, 200, "------------------------");
                            DEBUGTEXT_RIGHT(acText);
                            if (!pMiddle->IsHighPathTargetListEmpty())
                            {
                                kTarget = ((PathMiddleHigh*)pMiddle)->GetCurrentHighTargetCoord();
                                _snprintf(acText, 200, "Current High Target Pos: ( %.0f, %.0f, %.0f )", kTarget.x,
                                    kTarget.y, kTarget.z);
                                DEBUGTEXT_RIGHT(acText);
                                PathHigh* pHigh = dynamic_cast<PathHigh*>(pPath);
                                if (pHigh)
                                {
                                    _snprintf(acText, 200, "------------------------");
                                    DEBUGTEXT_RIGHT(acText);
                                    if (pHigh->IsHighPathTargetListEmpty())
                                        break;
                                    float fFailureTime = pHigh->GetFailureTime();
                                    _snprintf(acText, 200, "Failure Time: %.2f / %.2f", fFailureTime,
                                        *fPathPointFailureTimeLimit.GetFloatPtr());
                                    DEBUGTEXT_RIGHT(acText);
                                    if (pHigh->GetFailState() < FAIL_COUNT)
                                    {
                                        _snprintf(acText, 200, "Failure State: %s",
                                        g_apszPathFailStateNames[pHigh->GetFailState()]);
                                        DEBUGTEXT_RIGHT(acText);
                                    }
                                    else
                                    {
                                        _snprintf(acText, 200, "Failure State: FAILED");
                                        DEBUGTEXT_RIGHT(acText);
                                    }
                                    if (pHigh->GetTurning())
                                    {
                                        _snprintf(acText, 200, "High Pathing Status: Turning");
                                        DEBUGTEXT_RIGHT(acText);
                                    }
                                    else if (pHigh->GetAvoiding())
                                    {
                                        _snprintf(acText, 200, "High Pathing Status: Avoiding");
                                        DEBUGTEXT_RIGHT(acText);
                                    }
                                    else
                                    {
                                        _snprintf(acText, 200, "High Pathing Status: Pathing");
                                        DEBUGTEXT_RIGHT(acText);
                                    }
                                    PathAvoider* pAvoider = pHigh->GetAvoider();
                                    if (pAvoider)
                                    {
                                        _snprintf(acText, 200, "------------------------");
                                        DEBUGTEXT_RIGHT(acText);
                                        _snprintf(acText, 200, "Avoidance Status: %s",
                                        g_apszAvoidStateNames[pAvoider->GetAvoidState()]);
                                        DEBUGTEXT_RIGHT(acText);
                                        float fTime = pAvoider->GetWaitTime();
                                        _snprintf(acText, 200, "Avoidance Wait Time: %.2f", fTime);
                                        DEBUGTEXT_RIGHT(acText);
                                        fTime = pAvoider->GetAngleTime();
                                        _snprintf(acText, 200, "Avoidance Angling Time: %.2f", fTime);
                                        DEBUGTEXT_RIGHT(acText);
                                        fTime = pAvoider->GetAvoidTime();
                                        _snprintf(acText, 200, "Avoidance Avoid Time: %.2f", fTime);
                                        DEBUGTEXT_RIGHT(acText);
                                    }
                                    else
                                    {
                                        _snprintf(acText, 200, "NO AVOIDANCE");
                                        DEBUGTEXT_RIGHT(acText);
                                    }
                                }
                                else
                                {
                                    _snprintf(acText, 200, "MIDDLE HIGH PATH SYSTEM ONLY");
                                    DEBUGTEXT_RIGHT(acText);
                                }
                            }
                            else
                            {
                                _snprintf(acText, 200, "PATHING SYSTEM HAS NO HIGH PATH");
                                DEBUGTEXT_RIGHT(acText);
                            }
                        }
                        else
                        {
                            _snprintf(acText, 200, "LOW PATH SYSTEM ONLY");
                            DEBUGTEXT_RIGHT(acText);
                        }
                    }
                    else
                    {
                        _snprintf(acText, 200, "PATHING SYSTEM HAS NO LOW PATH");
                        DEBUGTEXT_RIGHT(acText);
                    }
                }
                else
                {
                    _snprintf(acText, 200, "NO PATHING SYSTEM");
                    DEBUGTEXT_RIGHT(acText);
                }
            }
            else
            {
                _snprintf(acText, 200, "NO BASE PROCESS");
                DEBUGTEXT_RIGHT(acText);
            }
        }
        else
        {
            _snprintf(acText, 200, "NO PATHING DATA FOR REF");
            DEBUGTEXT_RIGHT(acText);
        }
        break;
    }
    case 0:
    {
        const char* apszDays[7] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
        sprintf(acText, "Day of the Week %s", apszDays[appCalendar.GetDayOfTheWeek()]);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Date %d/%d/%d", appCalendar.GetMonth(), (SInt32)appCalendar.GetDay(), appCalendar.GetYear());
        DEBUGTEXT_LEFT(acText);
        float fHour = appCalendar.GetHour();
        SInt8 cHour = (SInt8)(SInt32)fHour;
        double dMinutes = (fHour - cHour) * 60.0;
        SInt8 cMinute = (SInt8)(SInt32)dMinutes;
        sprintf(acText, "Time %d:%02d:%02d", (SInt32)cHour, (SInt32)cMinute, (SInt32)(SInt8)(SInt32)((dMinutes - cMinute) * 60.0));
        DEBUGTEXT_LEFT(acText);
        float fSeconds = (float)(appTimer.GetTime() / 1000.0);
        SInt8 cHours = (SInt8)(SInt32)(fSeconds / 3600.0);
        float fMinutes = fmod((double)(float)(fSeconds / 60.0), 60.0);
        SInt8 cMinutes = (SInt8)(SInt32)fMinutes;
        float fSecs = fmod((double)fSeconds, 60.0);
        SInt8 cSecs = (SInt8)(SInt32)fSecs;
        sprintf(acText, "GamePlay %d:%02d:%02d.%02d (%0.2f)", (SInt32)cHours, (SInt32)cMinutes, (SInt32)cSecs,
            (SInt32)((fSeconds - (SInt32)fSeconds) * 100.0), appTimer.GetSeconds());
        DEBUGTEXT_LEFT(acText);
        if (pPlayer)
        {
            NiPoint3 kPos = pPlayer->GetLocationOnReference();
            TESObjectCELL* pCell = tes->GetInterior();
            TESWorldSpace* pWorld = 0;
            if (!pCell)
            {
                pWorld = tes->GetWorldSpace();
                pCell = pDataHandler->GetCellFromWorldCoord(kPos.x, kPos.y, pWorld, 0);
            }
            if (pCell)
            {
                if (pCell->GetInterior())
                    sprintf(acText, "PC Cell %s", tes->GetInterior()->GetFormEditorID());
                else
                    sprintf(acText, "PC Cell %s: %d %d ", pCell->GetFormEditorID(), pCell->GetDataX(), pCell->GetDataY());
                DEBUGTEXT_LEFT(acText);
                BSStringT<char> kName;
                if (pWorld)
                    pWorld->GetMapNameForLocation(kName, kPos);
                else
                {
                    const char* pcName = pCell->cFullName.m_data;
                    if (!pcName)
                        pcName = "";
                    kName.Set(pcName, 0);
                }
                sprintf(acText, "Map Name: %s ", kName.GetLength() ? kName.m_data : "UNKNOWN");
                DEBUGTEXT_LEFT(acText);
            }
        }
        TESObjectREFR* pRef = Main::pDebugTextReference;
        if (!pRef)
            break;
        NiPoint3 kRefPos = pRef->GetLocationOnReference();
        DEBUGTEXT_RIGHT(pRef->GetFullName());
        if (pRef->IsActor())
        {
            sprintf(acText, "Heading %0.2f", ((MobileObject*)pRef)->GetHeading() * 57.2957763671875);
            DEBUGTEXT_RIGHT(acText);
        }
        sprintf(acText, "Pos: %.0f %.0f %.0f", kRefPos.x, kRefPos.y, kRefPos.z);
        DEBUGTEXT_RIGHT(acText);
        if (pRef->Get3D())
        {
            NiNode* pBip = (NiNode*)NiObject::DynamicCast(&NiNode::ms_RTTI,
                (NiObject*)BSUtilities::GetObjectByName(pRef->Get3D(), "Bip01"));
            if (pBip)
            {
                NiPoint3 kBip = pBip->GetWorldTranslate();
                sprintf(acText, "%s Pos: %.0f %.0f %.0f", pBip->GetName(), kBip.x, kBip.y, kBip.z);
                DEBUGTEXT_RIGHT(acText);
            }
        }
        NiAVObject* pCamera = Main::spWorldRoot->GetFirstChildOutOfLine();
        if (pCamera)
        {
            NiPoint3 kCamera = pCamera->GetWorldTranslate();
            sprintf(acText, "%s: %.0f %.0f %.0f", pCamera->GetName(), kCamera.x, kCamera.y, kCamera.z);
            DEBUGTEXT_RIGHT(acText);
        }
        if (pRef->GetParentCell())
        {
            TESObjectCELL* pRefCell = pRef->GetParentCell();
            sprintf(acText, "Cell %s: %d %d", pRefCell->GetFormEditorID(), pRef->GetParentCell()->GetDataX(),
                pRef->GetParentCell()->GetDataY());
            DEBUGTEXT_RIGHT(acText);
        }
        if (!pActor || (pActor->GetFormFlags() >> 11) & 1 || (pActor->GetFormFlags() >> 5) & 1)
            break;
        sprintf(acText, "Level %d", pActor->GetCurrentProccesType());
        DEBUGTEXT_RIGHT(acText);
        if (pActor->GetCurrentPackage())
        {
            if (pActor->GetCurrentPackage()->GetFormEditorIDLength())
                sprintf(acText, "Package %s (%s)", pActor->GetCurrentPackageType(),
                    pActor->GetCurrentPackage()->GetFormEditorID());
            else
                sprintf(acText, "Package %s", pActor->GetCurrentPackageType());
        }
        else
            sprintf(acText, "Package NONE");
        DEBUGTEXT_RIGHT(acText);
        UInt32 uiProcedure = pActor->GetCurrentAIProcess()->GetProcedureIndexPackingRunning();
        if (pActor->GetCurrentPackage() && pActor->GetCurrentPackage()->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_NONE)
            sprintf(acText, "Procedure Current Pack %s",
                g_apszProcedureNames[Procedure_Action[pActor->GetCurrentPackage()->ePROCEDURE_TYPE][uiProcedure]]);
        else
            sprintf(acText, "Procedure Current Pack %s", "None");
        DEBUGTEXT_RIGHT(acText);
        TESPackage* pEditor = pActor->GetPackageSetAsPcurrent();
        if (pEditor && !pEditor->GetIsCreated() && pEditor->GetFormEditorIDLength())
            sprintf(acText, "Current Editor Package %s", pEditor->GetFormEditorID());
        else if (pActor->GetExtra()->GetPackageExtra())
        {
            pEditor = pActor->GetExtra()->GetPackageExtra();
            if (pEditor->GetFormEditorID())
                sprintf(acText, "Current Editor Package %s", pEditor->GetFormEditorID());
        }
        else
            sprintf(acText, "Current Editor Package NONE");
        DEBUGTEXT_RIGHT(acText);
        if (pEditor && pEditor->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_NONE)
            sprintf(acText, "Procedure Editor Pack %s",
        g_apszProcedureNames[Procedure_Action[pEditor->ePROCEDURE_TYPE][pActor->GetCurrentAIProcess()->iCurrentProcedureIndex]]);
        else
            sprintf(acText, "Procedure Editor Pack  %s", "None");
        DEBUGTEXT_RIGHT(acText);
        sprintf(acText, "Actor Health %.02f", pActor->GetActorFloatValue(ActorValue::HEALTH));
        DEBUGTEXT_RIGHT(acText);
        if (pActor->GetHeadingTarget())
        {
            BaseProcess* pProcess = pActor->GetCurrentAIProcess();
            UInt32 uiTarget = pActor->GetHeadingTarget()->GetFormID();
            sprintf(acText, "Heading Target: %s (%08X), (%s)", pActor->GetHeadingTarget()->GetFullName(), uiTarget,
                pProcess->GetCurrentHeadTrackTypeString());
        }
        else
            sprintf(acText, "Heading Target: (none) (%s)", pActor->GetCurrentAIProcess()->GetCurrentHeadTrackTypeString());
        DEBUGTEXT_RIGHT(acText);
        BaseProcess* pStopProcess = pActor->GetCurrentAIProcess();
        if (pStopProcess && pStopProcess->GetMovementStoped())
        {
            sprintf(acText, " Movement is stopped");
            DEBUGTEXT_RIGHT(acText);
        }
        break;
    }
    case 1:
    {
        TESObjectREFR* pRef = Main::pDebugTextReference;
        if (pRef && pRef->GetAnimation())
        {
            DEBUGTEXT_LEFT(Main::pDebugTextReference->GetFullName());
            if (pActor && !pActor->GetCurrentAIProcess()->GetProcessLevel())
            {
                acText[0] = 0;
                DEBUGTEXT_APPEND_MOVEMENT(acText, pActor->GetCurrentAIProcess()->GetMoveMode());
                if (pActor->GetHorse())
                {
                    strcat(acText, " Horse '");
                    strcat(acText, pActor->GetHorse()->GetFullName());
                    strcat(acText, "' ");
                    DEBUGTEXT_APPEND_MOVEMENT(acText, pActor->GetHorse()->GetCurrentAIProcess()->GetMoveMode());
                }
                if (pActor->GetAnimAction() != ANIM_ACTION_NONE)
                {
                    strcat(acText, " ACTION-> ");
                    strcat(acText, g_apszAnimActionNames[pActor->GetAnimAction()]);
                }
                const char* apszStates[11] = { "OnGround", "Jumping", "InAir", "Climbing", "Flying", "Swimming",
                    "Projectile", "UserState2", "UserState3", "UserState4", "UserState5" };
                bhkCharacterController* pController = pActor->GetCharController();
                if (pController)
                {
                    strcat(acText, " HK_STATE-> ");
                    strcat(acText, apszStates[pController->getState()]);
                }
                DEBUGTEXT_LEFT(acText[0] ? acText : "");
                HighProcess* pHigh = (HighProcess*)pActor->GetCurrentAIProcess();
                if (pHigh->GetBoneLOD())
                    sprintf(acText, "BoneLOD %d of %d", pHigh->GetLastBoneLODIndex(), pHigh->GetBoneLOD()->GetNumberOfBoneLODs());
                else
                    sprintf(acText, "BoneLOD NONE");
                DEBUGTEXT_LEFT(acText);
            }
            SInt32 iPasses = 1;
            if (Main::pDebugTextReference == (TESObjectREFR*)pPlayer && !pPlayer->spInventoryPC)
                iPasses = 2;
            do
            {
                Animation* pAnim;
                if (Main::pDebugTextReference == (TESObjectREFR*)pPlayer)
                {
                    if (pPlayer->spInventoryPC)
                    {
                        strcpy(acText, "Inventory PC");
                        pAnim = pPlayer->GetInventoryAnimation();
                    }
                    else
                    {
                        sprintf(acText, "%s Person", iPasses == 2 ? "1st" : "3rd");
                        pAnim = pPlayer->GetAnimation(iPasses == 2);
                    }
                    DEBUGTEXT_LEFT(acText);
                }
                else
                    pAnim = Main::pDebugTextReference->GetAnimation();
                for (UInt32 i = 0; i < 5; i++)
                {
                    BSAnimGroupSequence* pSequence = (BSAnimGroupSequence*)pAnim->GetCurrentSequence((ANIM_GROUP_SECTION)i);
                    if (pSequence)
                    {
                        UInt16 usGroup = pAnim->GetGroup((ANIM_GROUP_SECTION)i);
                        sprintf(acText, "%s -> %s/%s/%s, Count: %d", animGroupSectionNames[i],
                            animMoveInfo[TESAnimGroup::GetMove(usGroup)],
                            animWeaponInfo[TESAnimGroup::GetWeapon(usGroup)],
                            animGroupInfo[TESAnimGroup::GetType(usGroup)].pName, pSequence->GetArraySize());
                        DEBUGTEXT_LEFT(acText);
                    }
                }
                NiPoint3 kDelta = NiPoint3::ZERO;
                SInt32 iSpeed = 0;
                if (pActor)
                {
                    float fSpeed;
                    if ((UInt32)(TESAnimGroup::GetType(pAnim->GetGroup(AGS_LOWER_BODY)) - 7) <= 3)
                    {
                        if (pActor->GetCurrentAIProcess()->GetMoveMode() & 0x800)
                            fSpeed = pActor->GetSwimRunSpeed();
                        else if (pActor->GetCurrentAIProcess()->GetMoveMode() & 0x2000)
                            fSpeed = pActor->GetFlySpeed();
                        else
                            fSpeed = pActor->GetRunSpeed();
                    }
                    else if (pActor->GetCurrentAIProcess()->GetMoveMode() & 0x800)
                        fSpeed = pActor->GetSwimWalkSpeed();
                    else if (pActor->GetCurrentAIProcess()->GetMoveMode() & 0x2000)
                        fSpeed = pActor->GetFlySpeed();
                    else
                        fSpeed = pActor->GetWalkSpeed();
                    iSpeed = (SInt32)fSpeed;
                }
                UInt16 usGroup = pAnim->GetGroup(AGS_LOWER_BODY);
                pAnim->GetDelta(&kDelta, (Actor*)Main::pDebugTextReference, false, false);
                float fMove = pAnim->GetMoveSpeed();
                float fAttack = pAnim->GetAttackSpeed();
                float fTime = pAnim->GetTime();
                sprintf(acText, "time %.2f move %.1f attack %.1f speed %d/%d delta %.1f", fTime, fMove, fAttack,
                    (SInt32)pAnim->GetGroupSpeed(usGroup), iSpeed, kDelta.Length());
                DEBUGTEXT_LEFT(acText);
                for (BSAnimGroupSequence* pSequence = pAnim->GetFirstActiveSequence(); pSequence;
                     pSequence = pAnim->GetNextActiveSequence(pSequence))
                {
                    NiControllerSequence::InterpArrayItem* pItem =
                        pSequence->m_pkInterpArray;
                    NiBlendInterpolator* pBlend = pItem->m_pkBlendInterp;
                    float fEase = -1.0f;
                    if (pBlend && pItem->m_ucBlendIdx < pBlend->GetArraySize())
                        fEase = pBlend->GetEaseSpinner(pItem->m_ucBlendIdx);
                    float fAnimTime = pAnim->GetTime();
                    const char* pcState = g_apszSequenceStateNames[pSequence->GetState()];
                    const char* pcName = pSequence->GetName();
                    const char* pcCycle = g_apszCycleTypeNames[pSequence->GetCycleType()];
                    if (pSequence->GetScaledTime(fAnimTime) == -NI_INFINITY)
                        sprintf(acText, "'%s' time -INF/%.2f state %s/%s ease %.2f", pcName, GetDuration(pSequence),
                            pcState, pcCycle, fEase);
                    else
                    {
                        fAnimTime = pAnim->GetTime();
                        sprintf(acText, "'%s' time %.2f/%.2f state %s/%s ease %.2f", pcName,
                            pSequence->GetScaledTime(fAnimTime), GetDuration(pSequence), pcState, pcCycle, fEase);
                    }
                    DEBUGTEXT_LEFT(acText);
                }
            } while (--iPasses);
        }
        if (pActor || !Main::pDebugTextReference)
            break;
        TESObjectREFR* pControlled = Main::pDebugTextReference;
        for (SInt32 iRoot = 0; iRoot < 2; iRoot++)
        {
            NiControllerManager* pManager;
            if (!iRoot)
            {
                if (!(NiNode*)pControlled->Get3D() || !((NiNode*)pControlled->Get3D())->GetAt(0)
                    || !((NiNode*)pControlled->Get3D())->GetAt(0)->GetControllers())
                    continue;
                pManager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI,
                    ((NiNode*)pControlled->Get3D())->GetAt(0)->GetControllers());
            }
            else
            {
                NiNode* pRoot = (NiNode*)pControlled->Get3D();
                pManager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI,
                    pRoot ? (NiTimeController*)pRoot->GetControllers() : 0);
            }
            if (!pManager)
                continue;
            for (UInt32 i = 0; i < pManager->m_kSequenceArray.GetSize(); i++)
            {
                BSAnimGroupSequence* pSequence = (BSAnimGroupSequence*)(NiControllerSequence*)
                    pManager->m_kSequenceArray.GetAt(i);
                if (!pSequence || !pSequence->GetState())
                    continue;
                if (pSequence->GetScaledTime(fCellAppTime) == -NI_INFINITY)
                    sprintf(acText, "'%s' time -INF/%.2f state %s/%s", pSequence->GetName(),
                        pSequence->GetEndKeyTime() - pSequence->GetBeginKeyTime(),
                        g_apszSequenceStateNames[pSequence->GetState()], g_apszCycleTypeNames[pSequence->GetCycleType()]);
                else
                    sprintf(acText, "'%s' time %.2f/%.2f state %s/%s", pSequence->GetName(),
                        pSequence->GetScaledTime(fCellAppTime), pSequence->GetEndKeyTime() - pSequence->GetBeginKeyTime(),
                        g_apszSequenceStateNames[pSequence->GetState()], g_apszCycleTypeNames[pSequence->GetCycleType()]);
                DEBUGTEXT_LEFT(acText);
            }
            DEBUGTEXT_LEFT("");
        }
        break;
    }
    case 30:
        if (pPathBuilder)
            pPathBuilder->DisplayBackgroundBuildDebugText(iLine, &iYLeft, &iYRight);
        break;
    case 4:
        if (pExteriorCellLoader)
            pExteriorCellLoader->DisplayBackgroundExteriorLoadDebugText(iLine, &iYLeft, &iYRight);
        break;
    case 2:
        pModelLoader->DisplayBackgroundLoadDebugText(iLine, &iYLeft, &iYRight, false);
        break;
    case 3:
        pModelLoader->DisplayBackgroundLoadDebugText(iLine, &iYLeft, &iYRight, true);
        break;
    case 5:
        Script::DisplayDebugText(iLine, &iYLeft, &iYRight);
        Script::ClearAllProfilerTimers();
        if ((MenuConsole::Instance(true)->IsVisible() > 0))
            return;
        break;
    case 6:
        CombatController::DisplayDebugText(Main::pDebugTextReference, iLine, &iYLeft, &iYRight);
        break;
    case 8:
        MagicSystem::DisplayDebugText(Main::pDebugTextReference, iLine, &iYLeft, &iYRight);
        break;
    case 9:
        PrintActorInfo((Actor*)Main::pDebugTextReference, iLine, &iYLeft, &iYRight);
        break;
    case 10:
        PlayerCharacter::DisplayDebugText(iLine, &iYLeft, &iYRight);
        break;
    case 7:
        TESCombatStyle::DisplayDebugText(Main::pDebugTextReference, iLine, &iYLeft, &iYRight);
        break;
    case 11:
        AudioManager::DisplayDebugText(pAudioManager, iLine, &iYLeft, &iYRight);
        break;
    case 29:
        TESSaveLoadGame::DisplayDebugText(Main::pDebugTextReference, iLine, &iYLeft, &iYRight);
        break;
    case 13:
    {
        UInt32 uiGeometry, uiGeometryPasses, uiTris, uiPasses, uiTriPasses, uiQueueMem, uiOcclusionGeometry;
        UInt32 uiOcclusionTris, uiOcclusionLoops, uiBoundLoops, uiSunWaitFrames;
        GetAccumulatorStats(&uiGeometry, &uiGeometryPasses, &uiTris, &uiPasses, &uiTriPasses, &uiQueueMem,
            &uiOcclusionGeometry, &uiOcclusionTris, &uiOcclusionLoops, &uiBoundLoops, &uiSunWaitFrames);
        BSShaderAccumulator* pAccumulator = BSShaderManager::GetAccumulator();
        UInt32 uiRenderedMem = g_uiDepthStencilMemory + g_renderedTextureMemory;
        UInt32 uiSourceMem = g_sourceTextureMemory;
        sprintf(acText, "Geometry %d (%d)", uiGeometry, uiGeometryPasses);
        DEBUGTEXT_LEFT(acText);
        float fRatio = uiGeometry ? (float)uiTris / (float)uiGeometry : 0.0f;
        sprintf(acText, "Tri %d  : %.2f", uiTris, fRatio);
        DEBUGTEXT_LEFT(acText);
        fRatio = uiGeometry ? (float)uiPasses / (float)uiGeometry : 0.0f;
        sprintf(acText, "Pass %d  : %.2f", uiPasses, fRatio);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "TriPasses %d", uiTriPasses);
        DEBUGTEXT_LEFT(acText);
        float fQueue = (float)uiQueueMem * 0.0009765625;
        sprintf(acText, "QueueMem %.2f kb", fQueue);
        DEBUGTEXT_LEFT(acText);
        float fRendered = (float)uiRenderedMem * 9.5367431640625e-07;
        float fSource = (float)uiSourceMem * 9.5367431640625e-07;
        sprintf(acText, "TextureMem S %.2f + R %.2f = T %.2f Mb", fSource, fRendered, fSource + fRendered);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Occlusion Geom: %d , %d tri , %d wait loops", uiOcclusionGeometry, uiOcclusionTris,
            uiOcclusionLoops);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Sun Occlusion Wait Frames: %d", uiSunWaitFrames);
        DEBUGTEXT_LEFT(acText);
        if (pAccumulator)
        {
            sprintf(acText, "Sun Occlusion Pixels: %d", pAccumulator->uiSunPixelCount);
            DEBUGTEXT_LEFT(acText);
        }
        sprintf(acText, "Bound Volume Occlusion Wait Loops: %d", uiBoundLoops);
        DEBUGTEXT_LEFT(acText);
        if (pAccumulator && Main::pDebugTextReference && Main::pDebugTextReference->IsActor() && Main::pDebugTextReference != (TESObjectREFR*)pPlayer)
        {
            sprintf(acText, "Bound Volume Occlusion Pixels: %d", pAccumulator->GetBoundVolumePixelCount(Main::pDebugTextReference->GetFormID()));
            DEBUGTEXT_LEFT(acText);
        }
        UInt16 usLights = (UInt16)BSShaderManager::GetShadowSceneNode(0)->lLightList.m_uiCount;
        sprintf(acText, "Active Lights: %d / %d", (UInt16)BSShaderManager::GetShadowSceneNode(0)->GetActiveLightCount(),
            usLights);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Grass : %i g, %i i", g_uiGrassGeometryCount, g_iShaderVertexUsed);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "DistantLOD : %i g, %i i", g_uiDistantLODGeometryCount, g_iDistantLODVertexUsed);
        DEBUGTEXT_LEFT(acText);
        break;
    }
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    {
        SInt32 iPage = iDebugText.uValue.i - 14;
        sprintf(acText, "SOURCE TEXTURES: PAGE %d", iPage + 1);
        DEBUGTEXT_LEFT(acText);
        if (g_usDebugFrameCount || (MenuConsole::Instance(true)->IsVisible() > 0))
            break;
        NiTexture* apTextures[200];
        memset(apTextures, 0, sizeof(apTextures));
        for (NiTexture* pTexture = NiTexture::GetListHead(); pTexture; pTexture = pTexture->GetListNext())
        {
            if (!NiRTTI::IsObjectOfRTTIType(&NiSourceTexture::ms_RTTI, pTexture))
                continue;
            NiTexture::RendererData* pData = pTexture->GetRendererData();
            if (!pData || (!bShowMenuTextureUse.uValue.b && MenuConsole::IsMenuTexture((NiSourceTexture*)pTexture)))
                continue;
            SInt32 iSlot = -1;
            for (SInt32 i = 0; i < 200; i++)
            {
                NiTexture* pOther = apTextures[i];
                if (!pOther)
                {
                    iSlot = i;
                    break;
                }
                if (pOther->m_pkRendererData
                    && ((NiDX9SourceTextureData*)pOther->GetRendererData())->m_uiMemorySize < ((NiDX9SourceTextureData*)pData)->m_uiMemorySize)
                {
                    iSlot = i;
                    break;
                }
            }
            if (iSlot == -1)
                continue;
            for (SInt32 i = 199; i > iSlot; i--)
                apTextures[i] = apTextures[i - 1];
            apTextures[iSlot] = pTexture;
        }
        for (SInt32 i = iPage * 20; i < iPage * 20 + 20; i++)
        {
            NiSourceTexture* pTexture = (NiSourceTexture*)apTextures[i];
            if (!pTexture)
                continue;
            const char* pcName = pTexture->GetFilename();
            NiTexture::RendererData* pData = pTexture->GetRendererData();
            if (pcName)
            {
                SInt32 iLength = strlen(pcName);
                if (iLength > 25)
                    pcName += iLength - 25;
            }
            sprintf(acText, "%d: %s, %dx%d, %dkb", i + 1, pcName, pTexture->GetWidth(), pTexture->GetHeight(),
                ((NiDX9SourceTextureData*)pData)->m_uiMemorySize >> 10);
            DEBUGTEXT_LEFT(acText);
        }
        break;
    }
    case 24:
    {
        ProfileAverager* pProfiler = g_pProfileAverager;
        if (!pProfiler)
        {
            sprintf(acText, "PROFILER NOT ENABLED");
            DEBUGTEXT_LEFT(acText);
            break;
        }
        sprintf(acText, "PROFILER(AVE/%d FRAMES)", 60);
        DEBUGTEXT_LEFT(acText);
        if (g_usDebugFrameCount || (MenuConsole::Instance(true)->IsVisible() > 0))
            break;
        pProfiler->BuildAverageTree();
        AverageEntry* pRoot = pProfiler->spRoot;
        if (pRoot)
            pRoot->Print(iYLeft, iLine, pRoot->GetTime(), "");
        break;
    }
    case 25:
    {
        ProfileAverager* pProfiler = g_pProfileAverager;
        if (!pProfiler)
        {
            sprintf(acText, "PROFILER(MAX) NOT ENABLED");
            DEBUGTEXT_LEFT(acText);
            break;
        }
        sprintf(acText, "PROFILER(MAX/%d FRAMES)", 300);
        DEBUGTEXT_LEFT(acText);
        if (g_usDebugFrameCount || (MenuConsole::Instance(true)->IsVisible() > 0))
            break;
        ProfileEntry* pFrame = pProfiler->GetMaxFrame();
        NiPointer<AverageEntry> spRoot = new AverageEntry("Root", 0);
        AverageEntry* pRoot = spRoot;
        pRoot->Accumulate(pFrame);
        pRoot->SortChildren();
        pRoot->CreateOtherEntry();
        pRoot->Print(iYLeft, iLine, pRoot->GetTime() ? pRoot->GetTime() : 1, "");
        break;
    }
    case 26:
    {
        sprintf(acText, "HEAP STATS");
        DEBUGTEXT_LEFT(acText);
        if (g_usDebugFrameCount || (MenuConsole::Instance(true)->IsVisible() > 0))
            break;
        MemoryHeap::Stats kStats;
        g_formHeap.GetStats(&kStats, true);
        UInt32 uiHeapKB = kStats.uiHeapSize >> 10;
        if (!uiHeapKB)
            uiHeapKB = 1;
        sprintf(acText, "Mem heap size: %d kb", uiHeapKB);
        DEBUGTEXT_LEFT(acText);
        SInt32 iBlocksKB = (SInt32)kStats.uiCurrentSize / 1024;
        UInt32 uiBlocksKB = iBlocksKB;
        if (!uiBlocksKB)
            uiBlocksKB = 1;
        sprintf(acText, "Mem used for blocks: %d kb, %d%%", uiBlocksKB, (UInt32)(iBlocksKB * 100) / uiHeapKB);
        DEBUGTEXT_LEFT(acText);
        SInt32 iKB = (SInt32)kStats.uiMaxCurrentSize / 1024;
        sprintf(acText, "High mem allocated: %d kb, %d%%", iKB, (UInt32)(iKB * 100) / uiHeapKB);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Used blocks: %d", kStats.uiBlockCount);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Free blocks: %d", kStats.uiFreeCount);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Max free blocks: %d", kStats.uiMaxFreeCount);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Blocks over heap: %d", kStats.iAllocCount);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Mem over heap: %d kb", kStats.iAllocatedSize / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "High mem over heap: %d kb", kStats.iPeakSize / 1024);
        DEBUGTEXT_LEFT(acText);
        iKB = (SInt32)kStats.uiFreeBytes / 1024;
        sprintf(acText, "Free blocks mem: %d kb, %d%%", iKB, (UInt32)(iKB * 100) / uiBlocksKB);
        DEBUGTEXT_LEFT(acText);
        iKB = (SInt32)kStats.uiUsedBytes / 1024;
        sprintf(acText, "Used block mem: %d kb, %d%%", iKB, (UInt32)(iKB * 100) / uiBlocksKB);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Largest free block size: %d kb", kStats.iLargestFree / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Largest used block size: %d kb", kStats.iLargestUsed / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Class overhead: %d kb", (SInt32)kStats.uiHeaderBytes / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Free list overhead: %d kb", (SInt32)kStats.uiFreeListBytes / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Mem debug overhead: %d kb", (SInt32)kStats.uiReserved3C / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Mem used (System): %d kb", (SInt32)kStats.uiUsedPhys / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Mem total (System): %d kb", (SInt32)kStats.uiTotalPhys / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "High mem used (System): %d kb", (SInt32)kStats.uiPeakUsedPhys / 1024);
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Mem used by pools: %d kb", (SInt32)kStats.uiPoolBytes / 1024);
        DEBUGTEXT_LEFT(acText);
        break;
    }
    case 27:
        sprintf(acText, "MEMCONTEXT");
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "NOT ENABLED");
        DEBUGTEXT_LEFT(acText);
        break;
    case 28:
        sprintf(acText, "SYSTEM MEMCONTEXT");
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "NOT ENABLED");
        DEBUGTEXT_LEFT(acText);
        break;
    case 32:
    {
        sprintf(acText, "MEM INFO");
        DEBUGTEXT_LEFT(acText);
        sprintf(acText, "Game not compiled with MEM_DEBUG.");
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
        iYLeft = iLine * 10;
        UInt32 uiCount = tes->GetExteriorBufferSize();
        SInt32 iUsed = 0;
        for (UInt32 i = 0; i < uiCount; i++)
        {
            if (tes->pExteriorBuffer[i])
                iUsed++;
        }
        sprintf(acText, "Exterior Cell Buffer");
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
        sprintf(acText, "%i", iUsed);
        DEBUGTEXT_VALUE(acText);
        uiCount = TES_GetInteriorCellBufferSize();
        iUsed = 0;
        for (UInt32 i = 0; i < uiCount; i++)
        {
            if (tes->pInteriorBuffer[i])
                iUsed++;
        }
        sprintf(acText, "Interior Cell Buffer");
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
        sprintf(acText, "%i", iUsed);
        DEBUGTEXT_VALUE(acText);
        iYLeft += iLine;
        SInt32 iNonActors = 0;
        SInt32 iHigh = 0;
        SInt32 iCombat = 0;
        for (BSSimpleList<MobileObject*>* pNode = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); pNode; pNode = pNode->m_pkNext)
        {
            Actor* pMobile = (Actor*)pNode->m_item;
            if (!pMobile)
                continue;
            if (!pMobile->IsActor())
                iNonActors++;
            else
            {
                iHigh++;
                if (pMobile->IsInCombat(true))
                    iCombat++;
            }
        }
        sprintf(acText, "High Actors");
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
        sprintf(acText, "%i", iHigh);
        DEBUGTEXT_VALUE(acText);
        ReferenceProcessList* pMiddleHigh = g_processManager.GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH);
        sprintf(acText, "Middle High Actors");
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
        SInt32 iMiddleHigh = (pMiddleHigh->GetHead())->ItemsInList();
        sprintf(acText, "%i", iMiddleHigh);
        DEBUGTEXT_VALUE(acText);
        sprintf(acText, "Combat Actors");
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
        sprintf(acText, "%i", iCombat);
        DEBUGTEXT_VALUE(acText);
        sprintf(acText, "Non-Actor Mobile Objects");
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
        sprintf(acText, "%i", iNonActors);
        DEBUGTEXT_VALUE(acText);
        break;
    }
    default:
        break;
    }

    SInt32 iLeftEnd = iYLeft;
    SInt32 iRightEnd = iYRight;
    for (; iYLeft < g_iDebugLeftEnd; iYLeft += iLine)
        Interface::Print("", (float)iDebugTextLeftRightOffset.uValue.i, (float)iYLeft, 1, -1);
    g_iDebugLeftEnd = iLeftEnd;
    for (; iYRight < g_iDebugRightEnd; iYRight += iLine)
        Interface::Print("", (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iYRight, 3, -1);
    g_iDebugRightEnd = iRightEnd;
}

// Main::OnIdle: one frame of the main loop. It updates the timer, the input, the IO queue, the
// LOD fade ranges, the menus and their background, the faders, time and animations, the audio, the actors, the
// player's cell, the trees and the world, then draws the frame.
extern SettingT<INISettingCollection> fLODFadeOutItemMultComplex;
extern SettingT<INISettingCollection> fLODFadeOutActorMultComplex;
extern SettingT<INISettingCollection> fLODFadeOutObjectMultCity;
extern SettingT<INISettingCollection> fLODFadeOutItemMultCity;
extern SettingT<INISettingCollection> fLODFadeOutActorMultCity;
extern SettingT<INISettingCollection> fLODFadeOutObjectMultInterior;
extern SettingT<INISettingCollection> fLODFadeOutItemMultInterior;
extern SettingT<INISettingCollection> fLODFadeOutActorMultInterior;
extern SettingT<INISettingCollection> fAnimationMult;
extern SettingT<GameSettingCollection> fFadeToBlackFadeSeconds;

// The frame time.
// GLOBAL PC1.2.1 0x00B3BD00 XB1.2.1 0x82AF34FC PC1.2 0x00B3BD00 PC1.1 0x00AFE438 PC1.0 0x00AE4C60 XB1.0 ?. Name src: inferred
extern ProcessLists g_processManager;
extern SettingT<INISettingCollection> fLODFadeOutObjectMultComplex;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiCamera* Main::WorldRootCamera()
{
    return spWorldRoot->GetCamera();
}

#ifdef XENON
// Exit to the dashboard: requested, and launched once the confirmation finishes. Names unknown.
// GLOBAL PC1.2.1 - XB1.2.1 0x82AF12BB PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bExitToDashboard;
// GLOBAL PC1.2.1 - XB1.2.1 0x82AF12BA PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bLaunchDashboard;
// Status of the dashboard confirmation (ERROR_IO_PENDING while it is up).
// GLOBAL PC1.2.1 - XB1.2.1 0x82AF0444 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern UInt32 g_uiDashboardRequestStatus;
// Cleared before each pad poll.
// GLOBAL PC1.2.1 - XB1.2.1 0x82A85C50 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern UInt32 g_auiPadFrameState[2];
#endif

#ifdef VIBLIVION
// Cheats tab of the debug overlay: buttons that teleport to viewpoints and set the time of day and the weather, for
// comparing render features. Each button runs console lines, as typed in the console, at the start of the next frame
// (overlay::RunActions below).

// Runs ';'-separated console lines through the script compiler, as the harness does (FpsUnlock::HarnessTick).
static void RunConsoleLines(const char* apLines)
{
    static ScriptCompiler* s_pCompiler;
    if (!s_pCompiler)
        s_pCompiler = new ScriptCompiler;
    for (const char* p = apLines; *p;)
    {
        size_t n = strcspn(p, ";");
        char acLine[200];
        size_t uiLen = n < sizeof(acLine) - 1 ? n : sizeof(acLine) - 1;
        memcpy(acLine, p, uiLen);
        acLine[uiLen] = 0;
        if (acLine[0])
        {
            Script kScript;
            kScript.SetTemporary();
            kScript.SetText(acLine);
            kScript.CompileAndRun(s_pCompiler, SYSTEM_WINDOW_COMPILER, 0);
        }
        p += n;
        if (*p)
            p++;
    }
}

// The world is up: the cheats do nothing at the main menu or on a loading screen.
static bool CheatsInWorld()
{
    return pPlayer && pPlayer->GetParentCell() && pSaveLoadGame && !pSaveLoadGame->GetLoading();
}

// Teleport viewpoints; a new one is one line here. pCell: coc there first (null: the spot is in the Tamriel worldspace,
// reached with positionworld from anywhere). bPos: then place the player at x y z. Heading and pitch in degrees (pitch 0
// = level, positive looks down; heading kNoAngle leaves the cell's own facing). bFly turns collision off (tcl), and
// every other preset turns it back on. bNewRow starts a new row of buttons.
static const float kNoAngle = -1000.0f;
struct TeleportPreset
{
    const char* pName;
    const char* pCell;
    bool bPos;
    float fX, fY, fZ, fHeading, fPitch;
    bool bFly;
    bool bNewRow;
};
static const TeleportPreset kaTeleports[] = {
    // Lake Rumare from City Isle
    {"Pier",              nullptr, true, 47450.0f, 82946.0f, 199.0f,  71.0f,  0.0f, false, true},
    {"Sunset glint",      nullptr, true, 47450.0f, 85500.0f, 300.0f, 287.0f,  8.0f, true,  false},
    {"Cell border",       nullptr, true, 49100.0f, 82946.0f, 150.0f,  90.0f, 20.0f, true,  false},
    // the benchmark scenes (toolchain/tools/bench/scenes)
    {"Market District",   "ICMarketDistrict01",     false, 0, 0, 0, kNoAngle, 0.0f, false, true},
    {"Great Forest",      "CeyatatarExterior",      false, 0, 0, 0,   330.0f, 0.0f, false, false},
    {"Jerall vista",      "DragonClawRockExterior", false, 0, 0, 0,   180.0f, 0.0f, false, false},
    {"Weye shore",        "WeyeExterior",           false, 0, 0, 0,    90.0f, 0.0f, false, true},
    {"Vilverin",          "Vilverin",               false, 0, 0, 0, kNoAngle, 0.0f, false, false},
    {"Anvil castle hall", "AnvilCastleGreatHall",   false, 0, 0, 0, kNoAngle, 0.0f, false, false},
    {"Oblivion plane",    "OblivionRD001Entrance",  false, 0, 0, 0, kNoAngle, 0.0f, false, true},
};

static const UInt32 kuiTamrielWorldID = 0x3C;
static const TeleportPreset* s_pTeleportPending;   // on its way; the exact spot and facing follow once it is there
static TESObjectCELL* s_pTeleportFrom;
static UInt32 s_uiTeleportFrames;

static bool CheatPlayerInTamriel()
{
    TESWorldSpace* pWorld = pPlayer->GetParentCell()->GetWorldSpace();
    return pWorld && pWorld->GetFormID() == kuiTamrielWorldID;
}

// setpos keeps the height (positionworld puts the player on the ground, under the water at Lake Rumare); setangle z
// repeats the heading because positionworld's rotation argument is not clearly in degrees.
static void CheatPlace(const TeleportPreset& p)
{
    char acLines[200];
    int iLen = 0;
    if (p.bPos)
        iLen = _snprintf(acLines, sizeof(acLines) - 1, "player.setpos x %.0f;player.setpos y %.0f;player.setpos z %.0f;",
            p.fX, p.fY, p.fZ);
    if (iLen < 0)
        iLen = 0;
    if (p.fHeading != kNoAngle)
        _snprintf(acLines + iLen, sizeof(acLines) - 1 - iLen, "player.setangle z %.0f;player.setangle x %.0f", p.fHeading,
            p.fPitch);
    else
        acLines[iLen] = 0;
    acLines[sizeof(acLines) - 1] = 0;
    RunConsoleLines(acLines);
}

static void CheatTeleport(void* apPreset)
{
    const TeleportPreset& p = *(const TeleportPreset*)apPreset;
    if (!CheatsInWorld())
        return;
    if (TES::QCollisionDisableFlag() != p.bFly)   // tcl toggles: run it only when the state must change
        RunConsoleLines("tcl");
    s_pTeleportPending = nullptr;
    if (!p.pCell && CheatPlayerInTamriel())
    {
        CheatPlace(p);
        return;
    }
    // coc and positionworld load the target cell, which takes some frames; CheatTeleportTick places the player once
    // it has arrived.
    char acLine[120];
    if (p.pCell)
        _snprintf(acLine, sizeof(acLine) - 1, "coc %s", p.pCell);
    else
        _snprintf(acLine, sizeof(acLine) - 1, "player.positionworld %.0f %.0f %.0f %.0f Tamriel", p.fX, p.fY, p.fZ,
            p.fHeading);
    acLine[sizeof(acLine) - 1] = 0;
    s_pTeleportFrom = pPlayer->GetParentCell();
    RunConsoleLines(acLine);
    s_pTeleportPending = &p;
    s_uiTeleportFrames = 0;
}

static void CheatTeleportTick()
{
    if (!s_pTeleportPending)
        return;
    s_uiTeleportFrames++;
    if (s_uiTeleportFrames > 600)   // never arrived (about 10 s): give up
    {
        s_pTeleportPending = nullptr;
        return;
    }
    if (!CheatsInWorld())
        return;
    const TeleportPreset& p = *s_pTeleportPending;
    // Arrived: a coc has left the cell it started in (or, after 2 s, went to the same cell); positionworld is in
    // Tamriel.
    bool bArrived = p.pCell ? pPlayer->GetParentCell() != s_pTeleportFrom || s_uiTeleportFrames > 120
                            : CheatPlayerInTamriel();
    if (!bArrived)
        return;
    CheatPlace(p);
    s_pTeleportPending = nullptr;
}

struct CheatLine
{
    const char* pName;
    const char* pLines;
    bool bNewRow;
};
static const CheatLine kaTimeCheats[] = {
    {"0:00", "set gamehour to 0", true},
    {"3:00", "set gamehour to 3", false},
    {"6:00", "set gamehour to 6", false},
    {"9:00", "set gamehour to 9", false},
    {"13:00", "set gamehour to 13", false},
    {"15:00", "set gamehour to 15", true},
    {"18:00", "set gamehour to 18", false},
    {"20:00", "set gamehour to 20", false},
    {"23:00", "set gamehour to 23", false},
    {"Time scale 1", "set timescale to 1", true},     // the clock at real time: it looks still while comparing
    {"Time scale 30", "set timescale to 30", false},  // the game's default
};
static const CheatLine kaWeatherCheats[] = {   // Oblivion.esm weathers
    {"Clear", "fw 38eee", true},
    {"Cloudy", "fw 38ef0", false},
    {"Overcast", "fw 38eec", false},
    {"Fog", "fw 38eef", false},
    {"Rain", "fw 38ef2", true},
    {"Storm", "fw 38ef1", false},
    {"Snow", "fw 38eed", false},
};
// Console toggles, shown as checkboxes with the game's current state; a click runs the command, which flips it.
extern bool bMenusOn;       // TESScriptFunctions.cpp: tm
extern bool g_bSkyHidden;   // ts
extern bool g_bWireframe;   // twf
struct CheatToggle
{
    const char* pName;
    const char* pLines;
    bool (*pfnState)();
    bool bNewRow;
};
static bool CheatGodMode() { return PlayerCharacter::IsGodMode(); }
static bool CheatCollision() { return !TES::QCollisionDisableFlag(); }
static bool CheatFlyCam() { return pPlayer && pPlayer->IsFlyCam(); }
static bool CheatHud() { return bMenusOn; }
static bool CheatAI() { return g_processManager.bRunScheduals; }
static bool CheatCombatAI() { return CombatController::IsCombatAIOn(); }
static bool CheatGrass()
{
    NiNode* pGrass = TESTerrainLODManager::GetGrassNode();
    return pGrass && !pGrass->GetAppCulled();
}
static bool CheatTrees() { return CheatsInWorld() && BSTreeManager::AreTreesVisible(); }
static bool CheatLeaves() { return CheatsInWorld() && BSTreeManager::AreLeavesVisible(); }
static bool CheatSky() { return !g_bSkyHidden; }
static bool CheatWater() { return TESWaterSystem::GetWaterEnabled(); }
static bool CheatDistantLand() { return BSShaderManager::bDisplayLODLand; }
static bool CheatWireframe() { return g_bWireframe; }
static bool CheatOcclusion() { return BSShaderManager::bOcclusionQuery; }
static const CheatToggle kaPlayerCheats[] = {
    {"God mode", "tgm", CheatGodMode, true},
    {"Collision", "tcl", CheatCollision, false},
    {"Free camera", "tfc", CheatFlyCam, false},
    {"HUD", "tm", CheatHud, true},
    {"AI", "tai", CheatAI, false},
    {"Combat AI", "tcai", CheatCombatAI, false},
};
static const CheatToggle kaRenderCheats[] = {
    {"Grass", "tg", CheatGrass, true},
    {"Trees", "tt", CheatTrees, false},
    {"Leaves", "tlv", CheatLeaves, false},
    {"Sky", "ts", CheatSky, false},
    {"Water", "tws", CheatWater, true},
    {"Distant land", "tll", CheatDistantLand, false},
    {"Wireframe", "twf", CheatWireframe, false},
    {"Occlusion", "tocc", CheatOcclusion, false},
};

static bool CheatToggleState(void* apToggle)
{
    return ((const CheatToggle*)apToggle)->pfnState();
}

static void CheatToggleRun(void* apToggle)
{
    if (CheatsInWorld())
        RunConsoleLines(((const CheatToggle*)apToggle)->pLines);
}

static void AddCheatToggles(const char* apSection, const CheatToggle* apToggles, size_t auiCount)
{
    for (size_t i = 0; i < auiCount; i++)
        overlay::AddToggle(apSection, apToggles[i].pName, CheatToggleState, CheatToggleRun, (void*)&apToggles[i],
            !apToggles[i].bNewRow);
}

static void CheatRunLine(void* apLine)
{
    if (CheatsInWorld())
        RunConsoleLines(((const CheatLine*)apLine)->pLines);
}

static void AddCheatButtons(const char* apSection, const CheatLine* apLines, size_t auiCount)
{
    for (size_t i = 0; i < auiCount; i++)
        overlay::AddButton(apSection, apLines[i].pName, CheatRunLine, (void*)&apLines[i], !apLines[i].bNewRow);
}

// "Mark spot" (Cheats/Teleport): appends the player's spot to Viblivion-marks.txt in the game folder and to the RHI
// log, one line per mark, for the bench harness (toolchain/tools/bench/bench.py --mark NAME places the player there):
//   NAME | interior CELL or world WORLDSPACE | x y z | heading pitch (degrees; pitch positive looks down) | game hour
//   | mode
// NAME is the cell or worldspace with the time of day the mark was taken; rename it in the file. Mode 2: the free
// camera (tfc) is on and the spot is the camera's (the harness puts it back with a FlyCam line); 1: the player with
// collision off (tcl); 0: the player (feet; first person, the camera follows it).
static void CheatMarkSpot(void*)
{
    if (!CheatsInWorld())
        return;
    TESObjectCELL* pCell = pPlayer->GetParentCell();
    TESWorldSpace* pWorld = pCell->GetWorldSpace();
    const char* pPlace = pWorld ? pWorld->GetFormEditorID() : pCell->GetFormEditorID();
    if (!pPlace || !pPlace[0])
        pPlace = "unknown";
    bool bCam = pPlayer->IsFlyCam();
    NiPoint3 kPos = bCam ? pPlayer->GetFlyCamPos() : pPlayer->GetLocationOnReference();
    const NiPoint3& kAngle = pPlayer->GetAngleOnReference();
    float fHeading = fmodf((bCam ? pPlayer->GetFlyCamHeading() : kAngle.z) * 57.29578f + 360.0f * 8.0f, 360.0f);
    float fPitch = (bCam ? pPlayer->GetFlyCamPitch() : kAngle.x) * 57.29578f;
    int iMode = bCam ? 2 : TES::QCollisionDisableFlag() ? 1 : 0;
    Sky* pSky = Sky::GetInstance();
    float fHour = pSky ? pSky->GetCurrentGameHour() : 12.0f;
    time_t t = time(nullptr);
    struct tm kTm = *localtime(&t);
    char acLine[320];
    _snprintf(acLine, sizeof(acLine) - 1, "%s-%02d%02d%02d | %s %s | %.0f %.0f %.0f | %.1f %.1f | %.2f | %d", pPlace,
        kTm.tm_hour, kTm.tm_min, kTm.tm_sec, pWorld ? "world" : "interior", pPlace, kPos.x, kPos.y, kPos.z, fHeading,
        fPitch, fHour, iMode);
    acLine[sizeof(acLine) - 1] = 0;
    if (FILE* pFile = fopen("Viblivion-marks.txt", "a"))
    {
        fprintf(pFile, "%s\n", acLine);
        fclose(pFile);
    }
    rhi::Log("Mark spot: %s", acLine);
}

// The overlay's tab order and the Cheats tab, once; then the buttons clicked since the last frame.
static void DebugOverlayTick()
{
    static bool s_bRegistered;
    if (!s_bRegistered)
    {
        s_bRegistered = true;
        static const char* const kapTabs[] = {"Image", "Lighting", "Water & sky", "Feel", "Debug", "Cheats"};
        for (const char* pTab : kapTabs)
            overlay::AddTab(pTab);
        for (const TeleportPreset& p : kaTeleports)
            overlay::AddButton("Cheats/Teleport", p.pName, CheatTeleport, (void*)&p, !p.bNewRow);
        overlay::AddButton("Cheats/Teleport", "Mark spot", CheatMarkSpot, nullptr, false);
        GameFeel::RegisterOverlay();
#ifdef VIBLIVION_DEV_TOOLS
        overlay::AddButton("Debug/Issue report", "Report issue (Shift+F10)", [](void*) { devtools::RequestReport(); },
                           nullptr, false);
#endif
        AddCheatButtons("Cheats/Time", kaTimeCheats, sizeof(kaTimeCheats) / sizeof(kaTimeCheats[0]));
        AddCheatButtons("Cheats/Weather", kaWeatherCheats, sizeof(kaWeatherCheats) / sizeof(kaWeatherCheats[0]));
        AddCheatToggles("Cheats/Player and camera", kaPlayerCheats, sizeof(kaPlayerCheats) / sizeof(kaPlayerCheats[0]));
        AddCheatToggles("Cheats/Render", kaRenderCheats, sizeof(kaRenderCheats) / sizeof(kaRenderCheats[0]));
    }
    overlay::RunActions();
    // The renderer's "Preparing shaders..." notice shows over the world only, not over menus (openspec: loading-screen).
    {
        bool bInCell = pPlayer && pPlayer->GetParentCell();
        bool bLoading = Interface::GetLoadingMenuVisible();
        rhi::SetShaderNoticeAllowed(bInCell && !Interface::GetMenuMode() && !bLoading);
        // New pipelines build in the background in the world and behind a loading screen, where the world is hidden;
        // menus wait for theirs (openspec: shader-preparation).
        if (rhi::g_pActiveDevice)
            rhi::g_pActiveDevice->SetDeferPipelines(bInCell && (!Interface::GetMenuMode() || bLoading));
    }
    static bool s_bPresetChecked;
    if (!s_bPresetChecked && rhi::g_pActiveDevice)
    {
        s_bPresetChecked = true;
        VideoMenu::FirstStartPreset();   // a new ini gets the hardware's quality preset, once
    }
    PlayerOptions::Tick();   // Original Oblivion: values written since the last frame go to the stored copies
    CheatTeleportTick();
    // vibctl's commands, at the same safe point (src/DevTools; a no-op without VIBLIVION_DEV_TOOLS). The personal
    // path is set by now, so the port file lands in the user folder.
    devtools::Start(BSUtilities::pPersonalPath);
    devtools::Tick();
}
#endif

#ifdef VIBLIVION
// Frames left in which the menu background is drawn again: the background is a still of the world taken when the menu
// opened, so a setting changed live from the Video menu would show only after the menu closed. A few frames let
// temporal effects (TAA, the volume, GTAO) settle in the new still.
static SInt32 s_iMenuBGRefreshFrames;
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0040D800 XB1.2.1 0x82117278 PC1.2 0x0040D7D0 PC1.1 0x0040D390 PC1.0 0x0040D4C0 XB1.0 ?.
void Main::OnIdle()
{
    // GLOBAL PC1.2.1 0x00B3341C XB1.2.1 ? PC1.2 0x00B3341C PC1.1 0x00AEAD3A PC1.0 0x00AD542A XB1.0 ?. Name src: inferred
    static bool g_bForceBoneScale;
    bhkWorld::SetPickCountOverride(Interface::GetMenuMode());
    if (Interface::GetMenuMode())
    {
        if (g_bForceBoneScale)
        {
            ReferenceProcessList* phighList = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH);
            for (BSSimpleList<MobileObject*>* pmobList = phighList->GetHead(); pmobList;
                 pmobList = pmobList->m_pkNext)
            {
                if (pmobList->IsEmpty())
                    break;
                Actor* pActor = (Actor*)pmobList->m_item;
                if (!pActor->GetCurrentProccesType() && pActor->Get3D())
                    ((MiddleHighProcess*)pActor->GetCurrentAIProcess())->ForceBoneScale();
            }
            ((MiddleHighProcess*)pPlayer->GetCurrentAIProcess())->ForceBoneScale();
        }
        g_bForceBoneScale = false;
    }
    else
        g_bForceBoneScale = true;
#ifdef XENON
    // A pending exit to the dashboard only draws blank frames until the confirmation finishes.
    if (g_bExitToDashboard)
    {
        Main::bMenuBGHasMenus = true;
        if (g_uiDashboardRequestStatus != ERROR_IO_PENDING)
        {
            if (g_bLaunchDashboard)
                XLaunchNewImage(XLAUNCH_KEYWORD_DASH, 0);
            g_bExitToDashboard = false;
            g_bLaunchDashboard = false;
        }
        if (g_bLaunchDashboard)
        {
            BSRenderedTexture::Start(7, 0);
            EndAndDisplayFrame();
            return;
        }
    }
    // The file cache reads ahead only while menus that allow it are up.
    if (Interface::GetMenuMode() && Interface::AllowFileCaching() && !XNotifyListener::Instance()->XUIIsUp())
    {
        if (pXFileCache->eState == XFileCache::ePaused)
            pXFileCache->eState = XFileCache::eRunning;
    }
    else if (pXFileCache->eState == XFileCache::eRunning)
        pXFileCache->eState = XFileCache::ePaused;
    UpdateMemoryBudget();
#else
    SleepManager::RunSleep();
#endif
    Main::iFrameCounter++;
#ifdef XENON // the game clock stops while system UI is up
    if (!XNotifyListener::Instance()->XUIIsUp())
#endif
    {
#ifdef VIBLIVION
        FpsUnlock::LimitFrame();
        appTimer.UpdateHiRes();
        bhkWorld::SetDeltaTime(appTimer.fDelta, Main::bSceneIsComplex);
        FpsUnlock::FrameStats(appTimer.fDelta, bhkWorld::QSteps());
        FpsUnlock::HarnessTick();
        DebugOverlayTick();      // the debug overlay's clicked buttons, at a safe point of the frame
        FpsUnlock::ProfMark(0);  // frame start
#else
        appTimer.Update(GetTickCount());
        bhkWorld::SetDeltaTime(appTimer.fDelta, Main::bSceneIsComplex);
#endif
        Repro::Update();
    }
#ifdef VIBLIVION_OBSE
    OBSEHooks::OnFrame();  // OBSE's main loop hook
#endif
#ifdef XENON  // pad polling takes the frame time
    g_auiPadFrameState[0] = 0;
    g_auiPadFrameState[1] = 0;
    pControls->Poll(appTimer.fDelta, false, true);
#else
    pControls->Poll();
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pModelLoader->PumpQueue();
#else
    // 1.2 change: the IO manager's post-process queue replaces the model loader pump.
    ((IOManager*)pIOManager)->UpdateQueue();
#endif
#ifdef VIBLIVION
    FpsUnlock::ProfMark(1);  // io: IOManager post-process queue
#endif
#ifdef VIBLIVION_DEV_TOOLS
    // Co-op (design D3): what arrived is applied here, after IO and before the world updates. A no-op without a
    // session.
    coop::engine::OnSafePoint();
#endif

    if (Main::bSceneIsComplex)
    {
        NiBSLODNode::fLODFadeOutObjectMult = fLODFadeOutObjectMultComplex.uValue.f;
        NiBSLODNode::fLODFadeOutItemMult = fLODFadeOutItemMultComplex.uValue.f;
        NiBSLODNode::fLODFadeOutActorMult = fLODFadeOutActorMultComplex.uValue.f;
    }
    else if (tes->GetWorldSpace()
        && tes->GetWorldSpace()->GetParentWorld())
    {
        NiBSLODNode::fLODFadeOutObjectMult = fLODFadeOutObjectMultCity.uValue.f;
        NiBSLODNode::fLODFadeOutItemMult = fLODFadeOutItemMultCity.uValue.f;
        NiBSLODNode::fLODFadeOutActorMult = fLODFadeOutActorMultCity.uValue.f;
    }
    else if (pPlayer && pPlayer->GetParentCell() && pPlayer->GetParentCell()->GetInterior())
    {
        NiBSLODNode::fLODFadeOutObjectMult = fLODFadeOutObjectMultInterior.uValue.f;
        NiBSLODNode::fLODFadeOutItemMult = fLODFadeOutItemMultInterior.uValue.f;
        NiBSLODNode::fLODFadeOutActorMult = fLODFadeOutActorMultInterior.uValue.f;
    }
    else
    {
        NiBSLODNode::fLODFadeOutObjectMult = 1.0f;
        NiBSLODNode::fLODFadeOutItemMult = 1.0f;
        NiBSLODNode::fLODFadeOutActorMult = 1.0f;
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (BSFaceGenManager::GetUseMultiThreading())
    {
        BSFaceGenManager::GetInstance()->ProcessCurrentQueue(); // static called through the instance: GetInstance() still runs
    }
#endif
    SetDeviceThreadMode(3);
    NiCamera* pCamera = Main::WorldRootCamera();
    BSTextureManager* pFactory = BSShaderManager::pTextureManager;
    pFactory->Update(pCamera, Interface::GetMenuMode());

#ifdef XENON
    // While system UI is up the menus are drawn into the background; afterwards it is redrawn without them.
    if (Interface::GetMenuMode() && InterfaceManager::Instance(false, true)->GetMenuMode() != 4
        && (XNotifyListener::Instance()->XUIIsUp()
            || (!Interface::InDialog() && !Interface::IsMenuIDVisible(Interface::eGenericMenu, 0)
                && !Interface::IsMenuIDVisible(Interface::eMessageMenu, 0) && !Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0)))
        && !Interface::IsMenuIDVisible(Interface::eMainMenu, 0) && !Interface::IsConsoleVisible()
        && !Main::bMenuBGReady && Main::bStaticMenuBG)
    {
        RenderMenuBackground();
        if (XNotifyListener::Instance()->XUIIsUp() && Main::spMenuBGTexture)
            RenderMenusIntoBackground();
    }
    else if (XNotifyListener::Instance()->XUIIsUp() && Main::bMenuBGReady && !Main::bMenuBGHasMenus)
    {
        if (Main::spMenuBGTexture)
            RenderMenusIntoBackground();
    }
    else if (Main::bMenuBGReady
        && (!Interface::GetMenuMode() || Interface::IsMenuIDVisible(Interface::eMainMenu, 0) || Interface::InDialog()
            || Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0) || Interface::IsMenuIDVisible(Interface::eMainMenu, 0)
            || Interface::IsConsoleVisible())
        && !pFaderManager->IsFaderActive(FADER_TO_BLACK) && !XNotifyListener::Instance()->XUIIsUp())
    {
        if (Main::spMenuBGTexture)
        {
            BSShaderManager::pTextureManager->ReturnRenderedTexture(Main::spMenuBGTexture);
            Main::spMenuBGTexture = 0;
            if (g_bMenuBGActive)
                g_fMenuBGBlendValue = 0.0f;
            g_bMenuBGActive = false;
        }
        Main::bMenuBGReady = false;
        Main::bMenuBGHasMenus = false;
    }
    else if (Main::bMenuBGReady && !XNotifyListener::Instance()->XUIIsUp() && Main::bMenuBGHasMenus)
    {
        RenderMenuBackground();
        Main::bMenuBGHasMenus = false;
    }
#else
    bool bBackground;
#ifdef VIBLIVION
    if (s_iMenuBGRefreshFrames > 0 && Main::bMenuBGReady && Interface::GetMenuMode())
    {
        s_iMenuBGRefreshFrames--;
        Main::bMenuBGReady = false;   // drawn again below with the new settings
    }
#endif
    if (Interface::GetMenuMode() && InterfaceManager::Instance(false, true)->GetMenuMode() != 4 && !Interface::InDialog()
        && !Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0) && !Interface::IsMenuIDVisible(Interface::eMainMenu, 0)
        && !Interface::IsMenuIDVisible(Interface::eGenericMenu, 0) && !Interface::IsMenuIDVisible(Interface::eMessageMenu, 0) && !Interface::IsConsoleVisible())
    {
        if (!Main::bMenuBGReady)
        {
            if (Main::bStaticMenuBG)
                RenderMenuBackground();
            bBackground = false;
        }
        else
            bBackground = true;
    }
    else
        bBackground = Main::bMenuBGReady;
    if (bBackground
        && (!Interface::GetMenuMode() || Interface::IsMenuIDVisible(Interface::eMainMenu, 0) || Interface::InDialog()
            || Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0) || Interface::IsMenuIDVisible(Interface::eMainMenu, 0)
            || Interface::IsConsoleVisible())
        && !pFaderManager->IsFaderActive(FADER_TO_BLACK))
    {
        if (Main::spMenuBGTexture)
        {
            BSShaderManager::pTextureManager->ReturnRenderedTexture(Main::spMenuBGTexture);
            Main::spMenuBGTexture = 0;
            if (g_bMenuBGActive)
                g_fMenuBGBlendValue = 0.0f;
            g_bMenuBGActive = false;
        }
        Main::bMenuBGReady = false;
    }
#endif
#ifdef VIBLIVION
    FpsUnlock::ProfMark(2);  // pre: LOD mults, FaceGen queue, menu background
    FpsUnlock::AiMark(0);
#endif
    SetDeviceThreadMode(2);
    pFaderManager->UpdateFaders(true);
    if (NiParallelUpdateTaskManager::ms_pkManager)
        NiParallelUpdateTaskManager::BeginUpdate_WaitRenderSema();

    if (!Interface::GetMenuMode())
    {
        if ((tes->bRunningCellTests || tes->CellTestRunning2()) && !tes->CellTestRunning2())
            tes->TestAllCells(0, 0);
        Main::spWorldRoot->SetViewDistanceBasedOnFrameRate();
        appCalendar.Update(appTimer.fDelta);
        tes->RunAnimations();
    }
#ifdef VIBLIVION
    FpsUnlock::AiMark(1);
#endif
    pAudioManager->UpdateAudio(Interface::GetMenuMode(), 0);
#ifdef VIBLIVION
    FpsUnlock::AiMark(2);
#endif
    bhkAvoidBox::bNoAvoidance = false;
    PathHigh::bAllPointsReachable = false;
    Actor::bAllPointsVisible = false;
    Main::bSceneIsComplex = false;
    Script::ClearCachedValues();
    tes->RunScripts();
#ifdef VIBLIVION
    FpsUnlock::AiMark(3);
#endif
    iAiStage = 0;
    g_processManager.ChangeProcessLevelTempList();
    iAiStage = 50;
    if (!Interface::GetMenuMode() || pFaderManager->IsFaderVisible(FADER_TO_BLACK))
    {
        Main::iNumberLOSPicks = 0;
        iAiStage = 100;
        g_processManager.UpdateProcessLists();
        iAiStage = 200;
        g_processManager.ChangeProcessLevelTempList();
        iAiStage = 300;
        g_processManager.UpdateFollowerTempList();
        iAiStage = 400;
    }
#ifdef VIBLIVION
    FpsUnlock::AiMark(4);
#endif

    if (Interface::GetMenuMode())
        pPlayer->ForceBowHold();
    else
    {
        if (pPlayer->Get3D())
            pPlayer->Update(appTimer.fDelta);
        TESObjectCELL* pcurrentcell = pPlayer->GetParentCell();
        NiPoint3 point = pPlayer->GetData()->Location;
        if (pcurrentcell && !pcurrentcell->GetInterior() && !pcurrentcell->IsPointInCellExterior(point))
        {
            TESObjectCELL* pnewcell = pDataHandler->GetCellFromWorldCoord(point.x, point.y, pcurrentcell->GetWorldSpace(), 1);
            if (pnewcell)
            {
                if (!pnewcell->GetLoaded() && !pnewcell->GetAttached())
                    tes->UpdateCurrentGridCell(&point, true);
                pnewcell->AddReference(pPlayer);
                BSShaderAccumulator* pAccumulator = BSShaderManager::GetAccumulator();
                if (pAccumulator)
                    pAccumulator->ClearAllBoundVolumes();
            }
        }
    }
#ifdef VIBLIVION
    FpsUnlock::AiMark(5);
    FpsUnlock::ProfMark(3);  // ai: faders, calendar, scripts, process lists
#endif
    pCamera = Main::WorldRootCamera();
    BSTreeManager::Update(pCamera, Interface::GetMenuMode());
#ifdef VIBLIVION
    FpsUnlock::ProfMark(4);  // trees: BSTreeManager::Update
#endif
    if (!Interface::GetMenuMode() && !pPlayer->GetLoadingFromMainMenu())
    {
        tes->UpdateCurrentGridCell(&pPlayer->GetData()->Location, true);
        TESWorldSpace* pWorld;
        if ((tes->bRunningCellTests || tes->CellTestRunning2()) && !tes->GetInterior()
            && (pWorld = tes->GetWorldSpace(), pPlayer->GetWorldSpace() != pWorld))
        {
            NiPoint3* pRot = &pPlayer->GetData()->Angle;
            NiPoint3* pPos = (NiPoint3*)&pPlayer->GetLocationOnReference();
            pPlayer->PositionPlayer(*pPos, *pRot, tes->GetWorldSpace()->GetCellFromWorldCoord(pPlayer->GetLocationOnReference()), 0);
        }
    }
#ifdef VIBLIVION
    FpsUnlock::ProfMark(5);  // grid: UpdateCurrentGridCell (cell attach)
#endif
    if (!Interface::GetMenuMode() || Interface::InDialog() || pFaderManager->IsFaderVisible(FADER_TO_BLACK))
    {
        g_processManager.UpdateTempEffects(appTimer.fDelta);
        float fDelta = Interface::GetMenuMode() ? 0.0f : fAnimationMult.uValue.f * appTimer.fDelta;
        tes->UpdateCellAnimations(fDelta);
    }
    if (!Interface::GetMenuMode())
        Main::pMagicProjectile->Update(appTimer.fDelta, true);
    if (NiParallelUpdateTaskManager::ms_pkManager && NiParallelUpdateTaskManager::ms_pkManager->IsActive())
        NiParallelUpdateTaskManager::EndUpdate_AddSignalRenderSemaTask();
    if (Interface::GetTopMenuID() == 0x3F4 && SleepWaitMenu::UpdateSleeping())
        RenderMenuBackground();
#ifdef XENON // no debug text; the system notifications and the profile are serviced here
    XNotifyListener::Instance()->Update();
    XGamerProfile::Instance()->Update();
#else
    DisplayDebugText();
#endif
#ifdef VIBLIVION
    FpsUnlock::ProfMark(6);  // anim: temp effects, UpdateCellAnimations (Havok, scene), projectiles
#endif
#ifdef VIBLIVION_DEV_TOOLS
    coop::engine::AfterUpdate();   // co-op: the frame's messages go to the network thread
#endif
    Interface::PreIdleStuff();
    Interface::Idle();
    Interface::PostIdleStuff();
    DebugText::DrawFrameCounter();
    if (g_bShowLoadingAfterWait)
    {
        g_bShowLoadingAfterWait = false;
        tes->ShowLoadingMenu(true, true, 0);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pModelLoader->LoadQueuedPriority(0xFF, false);
#else
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
#endif
        pFaderManager->CreateFader(FADER_TO_BLACK, fFadeToBlackFadeSeconds.uValue.f);
    }
#ifdef VIBLIVION
    FpsUnlock::ProfMark(7);  // ui: debug text, Interface idle, loading-after-wait
#endif
    Swap();
#ifdef VIBLIVION
    FpsUnlock::ProfMark(8);  // render: Swap (world render + present)
#endif
    if (Renderer::bDoResize)
    {
#ifndef XENON // the Xbox output size is fixed
        Renderer::DoResize();
#endif
        Renderer::bDoResize = false;
    }
#ifdef VIBLIVION
    // Video menu changes, between frames as DoResize.
    if (Renderer::bApplyDisplay)
    {
        Renderer::bApplyDisplay = false;
        Main::ApplyVideoSettings(false);
    }
    else
        Renderer::FollowDrawableSize();
#ifdef __SWITCH__
    // Docked or undocked: the other graphics profile, once the video menu and any loading screen are gone.
    static bool s_bDockPending, s_bDockPendingDocked;
    bool bDocked;
    if (port::nx::TakeDockChange(bDocked))
    {
        s_bDockPending = true;
        s_bDockPendingDocked = bDocked;
    }
    if (s_bDockPending && !Tile::GetMenuByClass(Interface::eVideoMenu) && !Interface::GetLoadingMenuVisible())
    {
        s_bDockPending = false;
        Main::SwapSwitchProfile(s_bDockPendingDocked);
    }
#endif
#endif
}

// Main::InitTES: startup of the sky, TES, the plugins, the player, the scripts and the sound system.
extern SettingT<INISettingCollection> sTestFile2;
extern SettingT<INISettingCollection> sTestFile3;
extern SettingT<INISettingCollection> sTestFile4;
extern SettingT<INISettingCollection> sTestFile5;
extern SettingT<INISettingCollection> sTestFile6;
extern SettingT<INISettingCollection> sTestFile7;
extern SettingT<INISettingCollection> sTestFile8;
extern SettingT<INISettingCollection> sTestFile9;
extern SettingT<INISettingCollection> sTestFile10;
extern SettingT<INISettingCollection> iFPSClamp;

// The sky.
// GLOBAL PC1.2.1 0x00B333B0 XB1.2.1 ? PC1.2 0x00B333B0 PC1.1 0x00AEAAD0 PC1.0 0x00AD51C0 XB1.0 ?. Name src: OR PDB
Sky* Main::pSky;

// GLOBAL PC1.2.1 0x00B333B4 XB1.2.1 ? PC1.2 0x00B333B4 PC1.1 0x00AEAAD4 PC1.0 0x00AD51C4 XB1.0 ?. Name src: OR PDB
TESObjectREFR* Main::pDebugTextReference;

// GLOBAL PC1.2.1 0x00B333B8 XB1.2.1 0x82AF1121 PC1.2 0x00B333B8 PC1.1 0x00AEAADA PC1.0 0x00AD51CA XB1.0 ?. Name src: OR PDB
bool Main::bSceneIsComplex;

// GLOBAL PC1.2.1 0x00B333BC XB1.2.1 ? PC1.2 0x00B333BC PC1.1 0x00AEAADC PC1.0 0x00AD51CC XB1.0 ?. Name src: OR PDB
SInt32 Main::iNumberLOSPicks;

// GLOBAL PC1.2.1 0x00B333C0 XB1.2.1 ? PC1.2 0x00B333C0 PC1.1 0x00AEAAE0 PC1.0 0x00AD51D0 XB1.0 ?. Name src: OR PDB
SInt32 Main::iNumberActorsDetection;

// GLOBAL PC1.2.1 0x00B333C4 XB1.2.1 0x82AF112C PC1.2 0x00B333C4 PC1.1 0x00AEAAE4 PC1.0 0x00AD51D4 XB1.0 ?. Name src: OR PDB
PlayerCharacter* pPlayer;
// The roots the sky, the land and the objects hang from. Names unknown.
// The plugin list file name, "plugins.txt".
// GLOBAL PC1.2.1 0x00B02C88 XB1.2.1 ? PC1.2 0x00B02C88 PC1.1 0x00AC4B00 PC1.0 0x00AAF50C XB1.0 ?. Name src: OR PDB
const char* pAppPluginSourceName = ".\\Plugins.txt";
// GLOBAL PC1.2.1 0x00B33E94 XB1.2.1 ? PC1.2 0x00B33E94 PC1.1 0x00AEEABC PC1.0 0x00AD7EDC XB1.0 ?. Name src: inferred
float g_fCaptureFrameTime;
extern SettingT<INISettingCollection> sTestFile1;

void (SendInitFlowMessage)(const char* format, ...);
void (Error)(const char* format, ...);

// Sets the sky pass of the sky shader property of a sky object.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static void SetSkyPass(NiAVObject* apObject, UInt32 auiPass)
{
    if (!apObject)
        return;
    SkyShaderProperty* pProperty = (SkyShaderProperty*)NiObject::DynamicCast(&SkyShaderProperty::ms_RTTI,
        apObject->GetProperty(NiProperty::SHADE));
    if (pProperty)
        pProperty->soType = auiPass;
}

// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline const char* TestFileName(Setting* setting)
{
    return setting ? setting->String() : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00406360 XB1.2.1 0x82116108 PC1.2 0x00406330 PC1.1 0x00405C40 PC1.0 0x00405D70 XB1.0 ?.
void Main::InitTES(NiNode* pScene)
{
#ifdef __SWITCH__
    // CPU boost while the plugins load: it drops the GPU to its minimum, so only for loading.
    struct Boost
    {
        Boost() { port::nx::SetCpuBoost(true); }
        ~Boost() { port::nx::SetCpuBoost(false); }
    } kBoost;
#endif
    SendInitFlowMessage("Initializing Sky...");
    Main::pSky = Sky::GetInstance();
    Main::pSky->Initialize(Main::spSkyRoot, (BSFogProperty*)Main::spFog);
    Main::spWeatherRoot->AttachChild(Main::pSky->GetSun()->GetSunGlareNode(), false);
    NiNode* pObjects = Main::pObjectLOD;
    ((NiDynamicEffect*)Main::pSky->GetLight())->AttachAffectedNode(pObjects);
    BSShaderManager::GetShadowSceneNode(0)->SetSunLight((NiDirectionalLight*)Main::pSky->GetLight());
    Main::spSkyRoot->UpdateProperties();
    Main::spSkyRoot->UpdateEffects();
    Main::spSkyRoot->Update(0.0f, true);
    Main::spWeatherRoot->UpdateProperties();
    Main::spWeatherRoot->UpdateEffects();
    Main::spWeatherRoot->Update(0.0f, true);
    BSShaderManager::PrepareObject(Main::spSkyRoot, 10, 0, 1);
    BSShaderManager::PrepareObject(Main::spWeatherRoot, 10, 0, 1);

    SetSkyPass((NiAVObject*)Main::pSky->GetAtmosphere()->GetAthmosphereGeo(), 2);
    SetSkyPass((NiAVObject*)Main::pSky->GetAtmosphere()->GetSkyQuadGeo(), 4);
    SetSkyPass(Main::pSky->GetSun()->spSunBase, 0);
    SetSkyPass(Main::pSky->GetSun()->GetSunGlareGeo(), 1);
    for (TESWeather::CloudLayer l = TESWeather::UPPER; l < TESWeather::NUM_LAYERS; ++l)
    {
        NiAVObject* pLayer = Main::pSky->GetClouds()->GetCloudsGeo(l);
        if (!pLayer)
            continue;
        NiProperty* pProperty = pLayer->GetProperty(NiProperty::SHADE);
        if (!pProperty)
            continue;
        SkyShaderProperty* pSky = pProperty->IsKindOf(&SkyShaderProperty::ms_RTTI) ? (SkyShaderProperty*)pProperty : 0;
        if (pSky)
        {
            pSky->soType = 3;
            pSky->usCloudLayer = (UInt16)l;
        }
    }

    NiNode* pLands = Main::pLandLOD;
    if (pLands)
    {
        ((NiDynamicEffect*)Main::pSky->GetLight())->AttachAffectedNode(pLands);
        NiAVObject* pchild = pLands->GetAt(0);
        pLands = pchild ? pchild->IsNode() : 0;
    }
    SendInitFlowMessage("Initializing TES...");
    tes = new TES("Data\\", pObjects, pLands, Main::pSky);
    tes->InitializeWater();
    SendInitFlowMessage("Initializing TreeManager...");
    BSTreeManager::Create(false);
    SendInitFlowMessage("Initializing Menus...");
    pScene->UpdateProperties();
    pScene->UpdateEffects();
    pScene->Update(0.0f, true);

    bool bFilesChecked = false;
    Setting* pTestFiles[10];
    pTestFiles[0] = &sTestFile1;
    pTestFiles[1] = &sTestFile2;
    pTestFiles[2] = &sTestFile3;
    pTestFiles[3] = &sTestFile4;
    pTestFiles[4] = &sTestFile5;
    pTestFiles[5] = &sTestFile6;
    pTestFiles[6] = &sTestFile7;
    pTestFiles[7] = &sTestFile8;
    pTestFiles[8] = &sTestFile9;
    pTestFiles[9] = &sTestFile10;
    for (SInt32 l = 0; l < 10; l++)
    {
        Setting* pSetting = pTestFiles[l];
        if (!TestFileName(pSetting) || !strlen(TestFileName(pSetting)))
            continue;
        TESFile* pFile = pDataHandler->GetListFile((char*)TestFileName(pSetting));
        if (pFile)
        {
            pFile->SetChecked(true);
            bFilesChecked = true;
        }
    }
#ifdef XENON
    FILE* pPluginFile = fopen("Plugins.txt", "r"); // the Xbox list sits in the game root
    if (!(pPluginFile ? LoadPluginsFromFile(pPluginFile) : false) && !bFilesChecked)
#else
    if (!LoadPluginsFromFile(BSUtilities::pLocalAppDataPath, pAppPluginSourceName) && !bFilesChecked)
#endif
    {
        TESFile* pFile = pDataHandler->GetListFile("Oblivion.esm");
        if (pFile)
            pFile->SetChecked(true);
    }
    pPlayer = new PlayerCharacter;
    pPlayer->SetFormID(0x14, true);

    SendInitFlowMessage("Loading Files...");
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: single flag
    pDataHandler->CompileFiles(false);
#else
    pDataHandler->CompileFiles(false, false);
#endif
    tes->PreloadTemporaryParticleEffects();

    SendInitFlowMessage("Initializing Player...");
    TESNPC* pNPC = dynamic_cast<TESNPC*>(TESForm::GetFormByNumericID(7));
    pPlayer->SetObjectReference(pNPC);
    NiPoint3 kPos;
    kPos.x = 2048.0f;
    kPos.y = 2048.0f;
    kPos.z = 0.0f;
    pPlayer->SetPosition(kPos);
    pPlayer->SetAngleOnReference(NiPoint3::ZERO);
    pPlayer->InitItem();
    if (!pPlayer->GetActorValue(ActorValue::FATIGUE))
        Error("ERROR: Fatigue value is 0 on the Player. Fix '%s' with the editor.",
            pNPC->GetFile(0)->GetFilename());
    if (!pPlayer->GetActorValue(ActorValue::HEALTH))
        Error("ERROR: Health value is 0 on the Player. Fix '%s' with the editor.",
            pNPC->GetFile(0)->GetFilename());

    SendInitFlowMessage("Initializing Scripts...");
    pDataHandler->FixAllScriptIDs();
    SendInitFlowMessage("Initializing Sound System...");
    ImpactMixer::Initialize(0);
    UInt32 ivalue = iFPSClamp.uValue.u;
    if (ivalue - 1 <= 0xC6)
#ifdef VIBLIVION
        // Retail's g_fCaptureFrameTime is BSTimer::fClamp (appTimer + 4); the decomp made it a separate global.
        appTimer.SetClampMs(1000.0f / ivalue);
#elif OBLIVION_VERSION < OBLIVION_1_2_0214
        g_fCaptureFrameTime = ivalue ? (float)(1000.0f / ivalue) : 0.0f;
#else
        g_fCaptureFrameTime = ivalue ? (float)(1000.0 / ivalue) : 0.0f;
#endif
}

// Renders the world into a fresh texture, narrowing the camera port to the part of the texture the screen covers,
// and shows the texture on the map geometry.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0040D160 XB1.2.1 0x82119970 PC1.2 0x0040D130 PC1.1 0x00408090 PC1.0 0x004081C0 XB1.0 ?.
void Main::RenderMenuBackground()
{
    if (!pPlayer->GetParentCell() || !pPlayer->Get3D())
        return;
    SetDeviceThreadMode(3);
    if (Main::spMenuBGTexture)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(Main::spMenuBGTexture);
    Main::spMenuBGTexture = BSShaderManager::pTextureManager->BorrowRenderedTexture(NiRenderer::GetRenderer(), BSTextureManager::TEX_MAIN_MENUBG);
#define TEXTURE() ((NiTexture*)(NiRenderedTexture*)((BSRenderedTexture*)(BSRenderedTexture*)Main::spMenuBGTexture)->m_spRenderedTexture)
    NiRenderTargetGroup* pRTG;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    if ((pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup(), pRTG->GetWidth(0) != (TEXTURE() ? TEXTURE()->GetWidth() : 0))
        || (pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup(),
            pRTG->GetHeight(0) != (TEXTURE() ? TEXTURE()->GetHeight() : 0)))
    {
#define WIDTH_RATIO() ((pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup()), (float)pRTG->GetWidth(0) / (float)(TEXTURE() ? TEXTURE()->GetWidth() : 0))
#define HEIGHT_RATIO() ((pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup()), (float)pRTG->GetHeight(0) / (float)(TEXTURE() ? TEXTURE()->GetHeight() : 0))
        float fX = (WIDTH_RATIO() < 1.0f) ? WIDTH_RATIO() : 1.0f;
        float fY = (HEIGHT_RATIO() < 1.0f) ? HEIGHT_RATIO() : 1.0f;
#undef WIDTH_RATIO
#undef HEIGHT_RATIO
        Main::WorldRootCamera()->SetViewPort(NiRect<float>(0.0f, fX, fY, 0.0f));
    }
#undef TEXTURE
    DrawWorld(Main::spMenuBGTexture);
#ifdef XENON  // the Xbox blurs the background in place
    if (BSShaderManager::bImageSpaceEffects && BSShaderManager::eShaderLevel >= 2)
    {
        BSShaderManager::SDInfo* pEntry = BSShaderManager::GetSDInfo(0xC);
        if (pEntry)
        {
            g_usCopyBlurPasses = 1;
            g_usCopyBlurLevel = (UInt16)fMenuBGBlurRadius.uValue.f;
            BSShaderManager::RenderImageSpaceEffect((BSImageSpaceShader*)(NiD3DShader*)pEntry->spShader,
                (NiD3DRenderer*)NiRenderer::GetRenderer(), Main::spMenuBGTexture, Main::spMenuBGTexture);
            g_usCopyBlurLevel = 0;
            g_usCopyBlurPasses = 0;
            ((NiXenonRenderer*)NiRenderer::GetRenderer())->RetireRenderFence();
        }
    }
#endif
    Main::bMenuBGReady = true;
    if (!BSShaderManager::bImageSpaceEffects)
    {
        NiTexturingProperty* ptexprop =
            ((NiGeometry*)(NiScreenElements*)Main::spMenuBGGeometry)->GetPropertyState()->GetTexturing();
        ptexprop->SetBaseTexture(((BSRenderedTexture*)(BSRenderedTexture*)Main::spMenuBGTexture)->GetTexture());
    }
    Main::WorldRootCamera()->SetViewPort(NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f));
    SetDeviceThreadMode(2);
}

#ifdef XENON
// Draws the open menus over the menu background into a fresh texture, which becomes the new menu background (the
// system UI shows over it). Dialogue, race and main menu use the plain copy shader instead of the blur.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82119F70 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Main::RenderMenusIntoBackground()
{
    NiPointer<BSRenderedTexture> spTarget =
        BSShaderManager::pTextureManager->BorrowRenderedTexture(NiRenderer::GetRenderer(), BSTextureManager::TEX_MAIN_IMAGESPACE);
#define TEXTURE() ((NiTexture*)(NiRenderedTexture*)((BSRenderedTexture*)(BSRenderedTexture*)Main::spMenuBGTexture)->m_spRenderedTexture)
    NiRenderTargetGroup* pRTG;
    if ((pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup(), pRTG->GetWidth(0) != (TEXTURE() ? TEXTURE()->GetWidth() : 0))
        || (pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup(),
            pRTG->GetHeight(0) != (TEXTURE() ? TEXTURE()->GetHeight() : 0)))
    {
#define WIDTH_RATIO() ((pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup()), (float)pRTG->GetWidth(0) / (float)(TEXTURE() ? TEXTURE()->GetWidth() : 0))
#define HEIGHT_RATIO() ((pRTG = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup()), (float)pRTG->GetHeight(0) / (float)(TEXTURE() ? TEXTURE()->GetHeight() : 0))
        float fX = (WIDTH_RATIO() < 1.0f) ? WIDTH_RATIO() : 1.0f;
        float fY = (HEIGHT_RATIO() < 1.0f) ? HEIGHT_RATIO() : 1.0f;
#undef WIDTH_RATIO
#undef HEIGHT_RATIO
        Main::WorldRootCamera()->SetViewPort(NiRect<float>(0.0f, fX, fY, 0.0f));
    }
#undef TEXTURE
    NiPointer<NiAccumulator> spOld = NiRenderer::GetRenderer()->GetAccumulator();
    NiRenderer::GetRenderer()->SetAccumulator(BSShaderManager::GetAccumulator());
    BSRenderedTexture::StartOffscreen(7, spTarget->GetRenderTargetGroup());
    BSShaderManager::SDInfo* pEntry;
    if (Interface::InDialog() || Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0)
        || Interface::IsMenuIDVisible(Interface::eMainMenu, 0))
        pEntry = BSShaderManager::GetSDInfo(0xC);
    else
        pEntry = BSShaderManager::GetSDInfo(0x19);
    if (pEntry)
        BSShaderManager::RenderImageSpaceEffect((BSImageSpaceShader*)(NiD3DShader*)pEntry->spShader, (NiD3DRenderer*)NiRenderer::GetRenderer(),
            Main::spMenuBGTexture, spTarget);
    Interface::Click(0);
    NiRenderer::GetRenderer()->SetAccumulator(spOld);
    BSRenderedTexture::StopOffscreen();
    Main::bMenuBGHasMenus = true;
    Main::WorldRootCamera()->SetViewPort(NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f));
    BSShaderManager::pTextureManager->ReturnRenderedTexture(Main::spMenuBGTexture);
    Main::spMenuBGTexture = spTarget;
}
#endif

extern SettingT<GameSettingCollection> sLoadingArea;

// World render pass. The names below are provisional; the function is the
// body that draws the world scene graph (and, when requested, the menu scene
// graphs) through the shader accumulator once per frame.

class NiRefObject;
class NiAVObject;

// Global state touched by the pass.
// GLOBAL PC1.2.1 0x00B33395 XB1.2.1 ? PC1.2 0x00B33395 PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
static bool g_bRenderingWorld;
// GLOBAL PC1.2.1 0x00B42CD8 XB1.2.1 0x82A873C4 PC1.2 0x00B9E810 PC1.1 0x00B691A4 PC1.0 0x00B4F524 XB1.0 ?. Name src: inferred
bool g_bPendingFirstFrame;
// GLOBAL PC1.2.1 0x00B02D38 XB1.2.1 ? PC1.2 0x00B02D38 PC1.1 0x00AEAC00 PC1.0 0x00AD52F0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bEnableBoundingVolumeOcclusion;
// GLOBAL PC1.2.1 0x00B02D30 XB1.2.1 ? PC1.2 0x00B02D30 PC1.1 0x00AEAB88 PC1.0 0x00AD5278 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisplayBoundingVolumes;

// GLOBAL PC1.2.1 0x00B42CF4 XB1.2.1 ? PC1.2 0x00B9E82C PC1.1 0x00B69204 PC1.0 0x00B4F584 XB1.0 ?. Name src: inferred
extern NiPointer<NiRefObject> g_spPendingCapture;
// GLOBAL PC1.2.1 0x00B3339C XB1.2.1 ? PC1.2 0x00B3339C PC1.1 0x00AEAABC PC1.0 0x00AD51AC XB1.0 ?. Name src: inferred
void* g_pkCaptureTarget;

// GLOBAL PC1.2.1 0x00B333A0 XB1.2.1 0x82AF1108 PC1.2 0x00B333A0 PC1.1 0x00AEAAC0 PC1.0 0x00AD51B0 XB1.0 ?. Name src: OR PDB
TES* tes;

// GLOBAL PC1.2.1 0x00B333A4 XB1.2.1 ? PC1.2 0x00B333A4 PC1.1 0x00AEAAC4 PC1.0 0x00AD51B4 XB1.0 ?. Name src: OR PDB
NiNode* Main::pMagicProjectile;

// Provisional helpers; bodies live elsewhere in the executable.
void NiDrawScene(NiCamera* pkCamera, NiAVObject* pkScene, NiCullingProcess& kCuller, NiVisibleArray* pkVisibleSet);

class ShadowSceneNode;

// Copies the back buffer into a rendered texture.
#define MainRenderPass_CopyBackBuffer(apRenderer, apTexture)                                                                       \
    do                                                                                                                             \
    {                                                                                                                              \
        NiDX92DBufferData* pSource = (NiDX92DBufferData*)(apRenderer)->GetDefaultRenderTargetGroup()->GetBufferRendererData(0);    \
        NiDX92DBufferData* pDest = (NiDX92DBufferData*)(apTexture)->GetTexture()->GetBuffer()->GetRendererData();                  \
        ((NiD3DRenderer*)NiRenderer::GetRenderer())->m_pkD3DDevice9->StretchRect(pSource->GetSurface(), 0, pDest->GetSurface(), 0, \
            D3DTEXF_NONE);                                                                                                         \
    } while (0)

// Size of a rendered texture target, 0 without a texture.
#define MAINRENDER_TARGET_WIDTH(apTarget) ((apTarget)->m_spRenderedTexture ? (apTarget)->m_spRenderedTexture->GetWidth() : 0)
#define MAINRENDER_TARGET_HEIGHT(apTarget) ((apTarget)->m_spRenderedTexture ? (apTarget)->m_spRenderedTexture->GetHeight() : 0)

#ifdef VIBLIVION
// Screen-space ambient occlusion (RHI/Vulkan/VkSSAO.cpp: GTAO at half resolution on the depth pyramid), in the Video
// menu (strength, radius), the debug overlay and Oblivion.ini.
SettingT<INISettingCollection> iSSAOStrength("iSSAOStrength:Display", 200);        // percent; 0 = off
SettingT<INISettingCollection> iSSAORadius("iSSAORadius:Display", 28);             // world units
SettingT<INISettingCollection> iSSAOFadeDistance("iSSAOFadeDistance:Display", 14000);  // gone past this depth
SettingT<INISettingCollection> bSSAODebug("bSSAODebug:Display", false);            // show the occlusion only
SettingT<INISettingCollection> iSSAOQuality("iSSAOQuality:Display", 2);            // 0 low, 1 medium, 2 high
// Contact shadows (RHI/Vulkan/VkContactShadows.cpp: Bend Studio's screen-space shadows toward the sun), in the debug
// overlay and Oblivion.ini; daytime exteriors only.
SettingT<INISettingCollection> iContactShadowStrength("iContactShadowStrength:Display", 100);    // percent; 0 = off
SettingT<INISettingCollection> iContactShadowLength("iContactShadowLength:Display", 60);       // pixels, 16-124
SettingT<INISettingCollection> iContactShadowThickness("iContactShadowThickness:Display", 5);  // 0.1% of depth to far
SettingT<INISettingCollection> bContactShadowDebug("bContactShadowDebug:Display", false);      // show the term only
// Height fog (RHI/Vulkan/VkHeightFog.cpp): fog that thickens toward the ground, in the weather's fog colour and within
// its fog distance, strongest around dawn; exteriors only. In the debug overlay, the Video menu and Oblivion.ini.
SettingT<INISettingCollection> iHeightFogDensity("iHeightFogDensity:Display", 100);     // percent; 0 = off
SettingT<INISettingCollection> iHeightFogFalloff("iHeightFogFalloff:Display", 600);   // world units per e-fold
SettingT<INISettingCollection> iHeightFogBase("iHeightFogBase:Display", 0);           // world units above the water
SettingT<INISettingCollection> iHeightFogSky("iHeightFogSky:Display", 100);          // percent of the layer on the sky
// Volumetric lighting (RHI/Vulkan/VkVolumetric.cpp): light scattered in the air, shadowed by the sun cascades; the
// medium follows the height fog's layer (falloff and base) plus a haze. In the debug overlay and Oblivion.ini.
SettingT<INISettingCollection> iVolumetricQuality("iVolumetricQuality:Display", 2);        // 0 off, 1 Medium .. 3 Ultra
SettingT<INISettingCollection> iVolumetricDensity("iVolumetricDensity:Display", 100);      // percent
SettingT<INISettingCollection> iVolumetricScattering("iVolumetricScattering:Display", 100); // percent
SettingT<INISettingCollection> iVolumetricAnisotropy("iVolumetricAnisotropy:Display", 40); // Henyey-Greenstein g x 100
SettingT<INISettingCollection> iVolumetricLocalLights("iVolumetricLocalLights:Display", 100);  // percent (Ultra)
SettingT<INISettingCollection> bVolumetricTemporal("bVolumetricTemporal:Display", true);   // jitter + history
SettingT<INISettingCollection> iVolumetricDebug("iVolumetricDebug:Display", 0);    // 1 light alone, 2 one slice
SettingT<INISettingCollection> iVolumetricDebugSlice("iVolumetricDebugSlice:Display", 8);
// Screen-space sun shafts: the cheap option for the lower presets (off while volumetric lighting runs).
SettingT<INISettingCollection> iSunShafts("iSunShafts:Display", 0);                 // intensity, percent; 0 = off
SettingT<INISettingCollection> iSunShaftLength("iSunShaftLength:Display", 60);      // percent of the way to the sun
SettingT<INISettingCollection> iSunShaftSamples("iSunShaftSamples:Display", 16);    // taps per blur pass
SettingT<INISettingCollection> iSunShaftDebug("iSunShaftDebug:Display", 0);         // 1 the shafts alone
// Screen-space reflections on water (RHI/Vulkan/VkSSR.cpp): what is on screen, reflected in the water, written into the
// water's own reflection where a ray hits (the game's reflection stays elsewhere); interior water, whose reflection is a
// fixed map, gets the hits blended over it after the world draw. In the debug overlay and Oblivion.ini.
SettingT<INISettingCollection> iSSR("iSSR:Display", 100);                   // intensity, percent; 0 = off
SettingT<INISettingCollection> iSSRQuality("iSSRQuality:Display", 2);     // 1 low, 2 medium, 3 high (march length)
SettingT<INISettingCollection> iSSRDebug("iSSRDebug:Display", 0);         // 1 plane tint, 2 hits alone, 3 the march
// Replacement shaders (RHI/Vulkan/VkReplacement.cpp): hand-written versions of original lighting shaders, per class.
// 0 draws the translated originals. iReplaceCompare 1 draws the replaced shaders through a module that runs both and
// counts where they differ (shown in the overlay) while showing the original. In the debug overlay and Oblivion.ini.
SettingT<INISettingCollection> bReplaceSLS("bReplaceSLS:Display", true);           // SLS2xxx exterior first pass
SettingT<INISettingCollection> bReplaceLand("bReplaceLand:Display", true);         // terrain (land.p, landlighting.p)
SettingT<INISettingCollection> bReplaceWater("bReplaceWater:Display", true);       // water surface (water.p)
SettingT<INISettingCollection> bReplaceParallax("bReplaceParallax:Display", true); // parallax walls (PAR2xxx)
SettingT<INISettingCollection> bReplaceSkin("bReplaceSkin:Display", true);         // faces, hair, eyes (SKIN, HAIR)
SettingT<INISettingCollection> bReplaceVegetation("bReplaceVegetation:Display", true);  // grass, distant LOD, trees
// The water surface style (improve-water-shading): 0 the original, 1 multi-scale, 2 hex tiling. Drawn by the replaced
// water shaders, so it needs bReplaceWater; with it off the water is the original whatever the style. The defaults of
// the style and its tuning are the values approved in game (2026-12-14).
SettingT<INISettingCollection> iWaterStyle("iWaterStyle:Display", 2);
// Water style tuning (styles 1 and 2; integers for the overlay). Octaves: the second and third octave's scale in
// percent of the first and their rotation in degrees; variation: its scale in thousandths of a normal-map tile and
// the low and high wave strength in percent; glint: roughness at no wind in hundredths, per unit of wind velocity in
// thousandths, strength in percent; foam: band past the waterline in hundredths of the depth range (uDepthRange),
// strength in percent; hex cell in
// percent of a normal-map tile.
SettingT<INISettingCollection> iWaterOctave2("iWaterOctave2:Display", 82);
SettingT<INISettingCollection> iWaterOctave3("iWaterOctave3:Display", 89);
SettingT<INISettingCollection> iWaterOctaveAngle("iWaterOctaveAngle:Display", 10);
SettingT<INISettingCollection> iWaterVariationScale("iWaterVariationScale:Display", 127);
SettingT<INISettingCollection> iWaterVariationLow("iWaterVariationLow:Display", 49);
SettingT<INISettingCollection> iWaterVariationHigh("iWaterVariationHigh:Display", 88);
SettingT<INISettingCollection> iWaterRoughness("iWaterRoughness:Display", 17);
SettingT<INISettingCollection> iWaterRoughnessWind("iWaterRoughnessWind:Display", 31);
SettingT<INISettingCollection> iWaterGlint("iWaterGlint:Display", 99);
SettingT<INISettingCollection> iWaterFoamBand("iWaterFoamBand:Display", 29);
SettingT<INISettingCollection> iWaterFoam("iWaterFoam:Display", 85);
SettingT<INISettingCollection> iWaterHexCell("iWaterHexCell:Display", 125);
// The shore foam's look (styles 1 and 2): 0 off, 1 soft line, 2 edge, 3 lace, 4 lapping.
SettingT<INISettingCollection> iWaterFoamStyle("iWaterFoamStyle:Display", 4);
SettingT<INISettingCollection> iReplaceCompare("iReplaceCompare:Display", 0);
// Survey: draws per original pixel shader over the run, written to RHI.log at exit.
SettingT<INISettingCollection> bShaderUsageLog("bShaderUsageLog:Display", false);
// Sun shadows: cascaded depth maps from the sun rendered by the engine (RenderSunShadows below), sampled by the
// replacement SLS shaders for the sun's term only (RHI/Vulkan/VkSunShadows.cpp); daytime exteriors. In the debug
// overlay and Oblivion.ini.
SettingT<INISettingCollection> iSunShadowQuality("iSunShadowQuality:Display", 2);      // 0 off, 1 medium, 2 high, 3 ultra
SettingT<INISettingCollection> iSunShadowDistance("iSunShadowDistance:Display", 8000); // world units
SettingT<INISettingCollection> iSunShadowSoftness("iSunShadowSoftness:Display", 100);  // percent of one texel's filter
SettingT<INISettingCollection> iSunShadowDebug("iSunShadowDebug:Display", 0);          // 1 tint by cascade, 2 map 0
// Casters draw both faces in the sun cascades and the point-light faces (rhi::Device::SetTwoSidedCasters).
SettingT<INISettingCollection> bShadowTwoSided("bShadowTwoSided:Display", true);
// Point-light shadows: the nearest, brightest point lights render cube depth maps into one atlas the backend owns
// (RenderPointShadows below, RHI/Vulkan/VkPointShadows.cpp), sampled by the replacement SLS and land shaders for that
// light's term only; indoors and outdoors. In the debug overlay, the Video menu and Oblivion.ini.
SettingT<INISettingCollection> iPointShadowQuality("iPointShadowQuality:Display", 2);   // 0 off, 1 medium, 2 high, 3 ultra
SettingT<INISettingCollection> iPointShadowSoftness("iPointShadowSoftness:Display", 100); // percent
SettingT<INISettingCollection> iLightDebugLog("iLightDebugLog:Display", 0);   // light diagnostics in the RHI log
SettingT<INISettingCollection> iPointShadowDebug("iPointShadowDebug:Display", 0);       // 1 tint by atlas row
// Sky ambient (RHI.h, SkyAmbientParams): ambient that depends on which way a surface faces, from the weather colours,
// for the replacement lighting shaders. In the debug overlay and Oblivion.ini.
SettingT<INISettingCollection> iSkyAmbientStrength("iSkyAmbientStrength:Display", 50); // percent; 0 the flat ambient
SettingT<INISettingCollection> iSkyAmbientBounce("iSkyAmbientBounce:Display", 50);     // percent sunlit ground below
SettingT<INISettingCollection> iSkyAmbientInterior("iSkyAmbientInterior:Display", 50); // percent of the strength inside
SettingT<INISettingCollection> iSkyAmbientContrast("iSkyAmbientContrast:Display", 50); // percent; 0 the flat floor
SettingT<INISettingCollection> iSkyAmbientDebug("iSkyAmbientDebug:Display", 0);        // spheres: 1 as lit, 2 exaggerated
// Final post stage (RHI/Vulkan/VkPost.cpp), over the back buffer before the interface.
SettingT<INISettingCollection> iPostAA("iPostAA:Display", 2);                       // 0 off, 1 FXAA, 2 SMAA
SettingT<INISettingCollection> iSharpen("iSharpen:Display", 25);                     // CAS strength 0-100, 0 off
// Color grading (post stage, between AA and sharpening); neutral values skip the pass.
SettingT<INISettingCollection> bColorGrading("bColorGrading:Display", true);
SettingT<INISettingCollection> iGradeContrast("iGradeContrast:Display", 100);        // percent, 100 neutral
SettingT<INISettingCollection> iGradeSaturation("iGradeSaturation:Display", 100);    // percent, 0 grey, 100 neutral
SettingT<INISettingCollection> iGradeVibrance("iGradeVibrance:Display", 0);          // -100..100, boosts dull colours
SettingT<INISettingCollection> iGradeTemperature("iGradeTemperature:Display", 0);    // -100 (cool) .. 100 (warm)
SettingT<INISettingCollection> iGradeTint("iGradeTint:Display", 0);                  // -100 (green) .. 100 (magenta)
SettingT<INISettingCollection> iGradeLift("iGradeLift:Display", 0);                  // -100..100, shadows (+-0.1)
SettingT<INISettingCollection> iGradeGamma("iGradeGamma:Display", 100);              // percent, midtones
SettingT<INISettingCollection> iGradeGain("iGradeGain:Display", 100);                // percent, highlights
SettingT<INISettingCollection> sColorLUT("sColorLUT:Display", "");                   // PNG strip under Data, "" none
SettingT<INISettingCollection> iColorLUTAmount("iColorLUTAmount:Display", 100);      // percent
// Lens effects (post stage, last), F10 overlay only; all 0 skips the pass.
SettingT<INISettingCollection> iVignette("iVignette:Display", 25);                   // strength 0-100
SettingT<INISettingCollection> iVignetteRadius("iVignetteRadius:Display", 50);      // 0-100, where it starts
SettingT<INISettingCollection> iFilmGrain("iFilmGrain:Display", 25);                 // strength 0-100
SettingT<INISettingCollection> iChromaticAberration("iChromaticAberration:Display", 0);  // strength 0-100
// Depth of field (post stage, after AA; RHI/Vulkan/VkPost.cpp): auto focus like an eye. What the player looks at is
// sharp at any distance (a dialogue speaker, the thing under the crosshair, else a centre-weighted area; the sky is far
// away) and the rest blurs by the aperture (percent of a 4 mm pupil) times the difference in 1/distance; during a
// dialogue only the background behind the speaker blurs. Reads the depth pyramid (requested while it is on); the first
// person weapon and hands stay sharp. In the debug overlay, the Video menu (Off / Subtle / Strong) and Oblivion.ini.
// iDOF: 0 off, anything else on (the modes of add-depth-of-field, 1-4, all read as on). Off (or strength 0) records
// nothing.
SettingT<INISettingCollection> iDOF("iDOF:Display", 1);
SettingT<INISettingCollection> iDOFStrength("iDOFStrength:Display", 50);    // percent of the largest blur radius
SettingT<INISettingCollection> iDOFAperture("iDOFAperture:Display", 300);   // percent of a 4 mm pupil
// During a dialogue: the background is fully blurred at the speaker's distance x (1 + this / 100).
SettingT<INISettingCollection> iDOFDialogueRange("iDOFDialogueRange:Display", 300);
// Debug: 1 linear depth, 2 first person mask, 3 blur amount, 4 auto focus trace (RHI.log, 10 per second)
SettingT<INISettingCollection> iDOFDebug("iDOFDebug:Display", 0);
// Filmic tonemapping of the HDR final combine (HDRShader); HDR only, Bloom and no-HDR modes are unchanged.
SettingT<INISettingCollection> iTonemap("iTonemap:Display", 0);                     // 0 original, 1 ACES, 2 AgX
SettingT<INISettingCollection> iTonemapExposure("iTonemapExposure:Display", 0);     // tenths of a stop, -30..30
SettingT<INISettingCollection> iTonemapWhite("iTonemapWhite:Display", 4);           // HDR value shown as white, 2-6
// Mip-chain bloom in place of the HDR blur passes (HDRShader); HDR only, the game's Bloom mode is unchanged.
SettingT<INISettingCollection> iBloom("iBloom:Display", 1);                         // 0 game bloom, 1 mip chain
SettingT<INISettingCollection> iBloomIntensity("iBloomIntensity:Display", 100);     // percent, 0-300
SettingT<INISettingCollection> iBloomThreshold("iBloomThreshold:Display", 0);       // extra threshold 0-100
SettingT<INISettingCollection> iBloomRadius("iBloomRadius:Display", 50);            // 0-100, glow width
// Frame data and depth pyramid (RHI/Vulkan/VkFrameData.cpp): debug views, F10 overlay only.
SettingT<INISettingCollection> bFrameDataDebug("bFrameDataDebug:Display", false);   // weather swatches, sun markers, log
// Render probes (development builds, DevTools/Probes.cpp): a probe buffer full screen, 0 off (devtools::kProbeViewNames).
SettingT<INISettingCollection> iProbeView("iProbeView:Display", 0);
SettingT<INISettingCollection> iDepthPyramidDebug("iDepthPyramidDebug:Display", 0); // 0 off, 1 linear, 2 min, 3 max
SettingT<INISettingCollection> iDepthPyramidLevel("iDepthPyramidLevel:Display", 0); // min/max level shown, 0 = half size

static const char* PostProcessStatus()
{
    return rhi::g_pPostProcessStatus;
}

// A PNG color LUT strip (ReShade layout: n*n x n, n = 16..64, 8-bit RGB or RGBA, not interlaced) decoded with zlib.
static bool DecodeLutPng(const std::vector<unsigned char>& akFile, std::vector<unsigned char>& akRGBA, int& riSize,
                         const char*& rpError)
{
    static const unsigned char kaSig[8] = {0x89, 'P', 'N', 'G', 0x0d, 0x0a, 0x1a, 0x0a};
    if (akFile.size() < 33 || memcmp(akFile.data(), kaSig, 8))
        return (rpError = "not a PNG file"), false;
    auto BigEndian32 = [&](size_t o) { return (UInt32)akFile[o] << 24 | akFile[o + 1] << 16 | akFile[o + 2] << 8 | akFile[o + 3]; };
    UInt32 w = 0, h = 0;
    int iDepth = 0, iType = 0, iLace = 0;
    std::vector<unsigned char> akZ;
    for (size_t o = 8; o + 12 <= akFile.size();)
    {
        UInt32 uiLen = BigEndian32(o);
        if (o + 12 + (size_t)uiLen > akFile.size())
            return (rpError = "truncated PNG"), false;
        const unsigned char* p = &akFile[o + 8];
        if (!memcmp(&akFile[o + 4], "IHDR", 4) && uiLen >= 13)
        {
            w = BigEndian32(o + 8);
            h = BigEndian32(o + 12);
            iDepth = p[8];
            iType = p[9];
            iLace = p[12];
        }
        else if (!memcmp(&akFile[o + 4], "IDAT", 4))
            akZ.insert(akZ.end(), p, p + uiLen);
        else if (!memcmp(&akFile[o + 4], "IEND", 4))
            break;
        o += 12 + uiLen;
    }
    if (iDepth != 8 || (iType != 2 && iType != 6) || iLace)
        return (rpError = "PNG must be 8-bit RGB or RGBA, not interlaced"), false;
    if (h < 16 || h > 64 || w != h * h)
        return (rpError = "LUT strip must be n*n x n pixels (e.g. 1024x32 or 4096x64)"), false;
    int bpp = iType == 6 ? 4 : 3;
    size_t uiRow = (size_t)w * bpp;
    std::vector<unsigned char> akRaw((uiRow + 1) * h);
    z_stream kZ = {};
    kZ.next_in = akZ.data();
    kZ.avail_in = (uInt)akZ.size();
    kZ.next_out = akRaw.data();
    kZ.avail_out = (uInt)akRaw.size();
    bool bInflated = inflateInit(&kZ) == Z_OK;
    bInflated = bInflated && inflate(&kZ, Z_FINISH) == Z_STREAM_END && kZ.total_out == akRaw.size();
    inflateEnd(&kZ);
    if (!bInflated)
        return (rpError = "PNG image data is damaged"), false;
    std::vector<unsigned char> akPix(uiRow * h);
    for (UInt32 y = 0; y < h; y++)
    {
        const unsigned char* pSrc = &akRaw[y * (uiRow + 1) + 1];
        unsigned char* pCur = &akPix[y * uiRow];
        const unsigned char* pUp = y ? pCur - uiRow : nullptr;
        int iFilter = akRaw[y * (uiRow + 1)];
        for (size_t x = 0; x < uiRow; x++)
        {
            int a = x >= (size_t)bpp ? pCur[x - bpp] : 0, b = pUp ? pUp[x] : 0;
            int c = pUp && x >= (size_t)bpp ? pUp[x - bpp] : 0;
            int iPred = 0;
            switch (iFilter)
            {
            case 0: iPred = 0; break;
            case 1: iPred = a; break;
            case 2: iPred = b; break;
            case 3: iPred = (a + b) >> 1; break;
            case 4:
            {
                int pa = abs(b - c), pb = abs(a - c), pc = abs(a + b - 2 * c);
                iPred = pa <= pb && pa <= pc ? a : pb <= pc ? b : c;
                break;
            }
            default: return (rpError = "PNG uses an unknown row filter"), false;
            }
            pCur[x] = (unsigned char)(pSrc[x] + iPred);
        }
    }
    akRGBA.resize((size_t)w * h * 4);
    for (size_t i = 0; i < (size_t)w * h; i++)
    {
        akRGBA[i * 4 + 0] = akPix[i * bpp + 0];
        akRGBA[i * 4 + 1] = akPix[i * bpp + 1];
        akRGBA[i * 4 + 2] = akPix[i * bpp + 2];
        akRGBA[i * 4 + 3] = 255;
    }
    riSize = (int)h;
    return true;
}

// The LUT named by sColorLUT, reloaded when the name changes; the status says what was loaded or why not.
static std::string s_kLutName;
static std::vector<unsigned char> s_akLut;
static int s_iLutSize;
static unsigned s_uiLutVersion;
static char s_acLutStatus[160] = "none";

static const char* ColorLutStatus()
{
    return s_acLutStatus;
}

static void UpdateColorLut()
{
    const char* pName = sColorLUT.uValue.str ? sColorLUT.uValue.str : "";
    if (s_kLutName == pName)
        return;
    s_kLutName = pName;
    s_akLut.clear();
    s_iLutSize = 0;
    s_uiLutVersion++;
    if (!*pName)
    {
        strcpy(s_acLutStatus, "none");
        return;
    }
    std::string kPath = std::string("Data/") + pName;
    for (char& c : kPath)
        if (c == '\\')
            c = '/';
    std::vector<unsigned char> akFile;
    // The game's own Data first (a player's replacement wins), then the Data beside the binary: a release unpacked
    // outside the game folder ships its LUTs there (openspec: game-folder, "Release files next to the binary").
    FILE* pFile = fopen(kPath.c_str(), "rb");
    bool bBeside = false;
    if (!pFile)
    {
        char acExe[MAX_PATH] = {};
        std::string kExe(acExe, GetModuleFileNameA(0, acExe, sizeof(acExe)));
        size_t uiSlash = kExe.find_last_of("/\\");
        if (uiSlash != std::string::npos)
        {
            std::string kBeside = kExe.substr(0, uiSlash + 1) + kPath;
            pFile = fopen(kBeside.c_str(), "rb");
            bBeside = pFile != nullptr;
        }
    }
    if (pFile)
    {
        unsigned char ac[65536];
        size_t n;
        while ((n = fread(ac, 1, sizeof(ac), pFile)) > 0)
            akFile.insert(akFile.end(), ac, ac + n);
        fclose(pFile);
    }
    const char* pError = nullptr;
    if (akFile.empty())
        pError = "file not found";
    else if (DecodeLutPng(akFile, s_akLut, s_iLutSize, pError))
    {
        snprintf(s_acLutStatus, sizeof(s_acLutStatus), "%s (%dx%d%s)", pName, s_iLutSize * s_iLutSize, s_iLutSize,
                 bBeside ? ", beside the binary" : "");
        rhi::Log("Color grading: LUT '%s' loaded%s", kPath.c_str(), bBeside ? " from beside the binary" : "");
        return;
    }
    s_akLut.clear();
    s_iLutSize = 0;
    snprintf(s_acLutStatus, sizeof(s_acLutStatus), "not used: %s: %s", pName, pError);
    rhi::Log("Color grading: LUT '%s' not used: %s", kPath.c_str(), pError);
}

// HDRShader's filmic tonemapping hooks: the mode, and the pass from its float target into the current render target.
static int TonemapMode()
{
    if (!rhi::g_pActiveDevice)
        return 0;
    int iMode = iTonemap.uValue.i;
    return iMode < 0 ? 0 : iMode > 2 ? 2 : iMode;
}

static void TonemapApply(BSRenderedTexture* apHdr)
{
    rhi::Texture* pHdr = (rhi::Texture*)((NiDX9TextureData*)apHdr->GetTexture()->GetRendererData())->GetAsRenderedTexture()->GetD3DTexture();
    rhi::TonemapParams k;
    k.iMode = TonemapMode();
    int iEv = iTonemapExposure.uValue.i < -30 ? -30 : iTonemapExposure.uValue.i > 30 ? 30 : iTonemapExposure.uValue.i;
    k.fExposure = powf(2.0f, iEv / 10.0f);
    k.fWhite = (float)(iTonemapWhite.uValue.i < 2 ? 2 : iTonemapWhite.uValue.i > 6 ? 6 : iTonemapWhite.uValue.i);
    rhi::g_pActiveDevice->ApplyTonemap(pHdr, k);
}

static int BloomMode()
{
    return rhi::g_pActiveDevice && iBloom.uValue.i > 0 ? 1 : 0;
}

static int Clamp100(int v, int iMax = 100)
{
    return v < 0 ? 0 : v > iMax ? iMax : v;
}

static void BloomApply(BSRenderedTexture* apBright)
{
    rhi::Texture* pBright = (rhi::Texture*)((NiDX9TextureData*)apBright->GetTexture()->GetRendererData())->GetAsRenderedTexture()->GetD3DTexture();
    rhi::BloomParams k;
    k.fIntensity = Clamp100(iBloomIntensity.uValue.i, 300) / 100.0f;
    k.fThreshold = Clamp100(iBloomThreshold.uValue.i) / 50.0f;
    k.fScatter = 0.35f + 0.55f * Clamp100(iBloomRadius.uValue.i) / 100.0f;
    rhi::g_pActiveDevice->ApplyBloom(pBright, k);
}

static const char* BloomStatus()
{
    if (!BSShaderManager::bHDR)
        return "HDR is off (Video menu), so the game's own output is used";
    return BloomMode() == 0 ? "game bloom" : rhi::g_pBloomStatus;
}

static const char* TonemapStatus()
{
    if (!BSShaderManager::bHDR)
        return "HDR is off (Video menu), so the game's own output is used";
    return TonemapMode() == 0 ? "original" : rhi::g_pTonemapStatus;
}

// The overlay rows' dependencies (overlay::SetDependency): Tonemapping and Bloom work on the HDR image only.
static bool OverlayHdrOn()
{
    return BSShaderManager::bHDR;
}

// The post stage over the finished world image in the back buffer; registers its overlay rows on first use.
// Depth of field (add-depth-of-field). The focus helpers follow the frame data (they use its camera).
static TESObjectREFR* DofDialogueTarget();
// Whether depth of field runs this frame (any iDOF but 0, at a strength above 0).
static bool DofOn()
{
    return iDOF.uValue.i != 0 && iDOFStrength.uValue.i > 0;
}
static void UpdateDofFocus(rhi::PostProcessParams& arParams);
static const char* DofStatus();

static void ApplyPostProcess()
{
    static bool s_bRegistered;
    if (!s_bRegistered)
    {
        s_bRegistered = true;
        static const char kSection[] = "Image/Post processing";
        static const char* const kapAA[] = {"Off", "FXAA", "SMAA"};
        overlay::AddChoice(kSection, "Anti-aliasing", &iPostAA.uValue.i, kapAA, 3);
        overlay::AddInt(kSection, "Sharpening (CAS)", &iSharpen.uValue.i, 0, 100, "%d%%");
        static const char kGrade[] = "Image/Color grading";
        overlay::AddBool(kGrade, "Enabled", &bColorGrading.uValue.b);
        overlay::AddInt(kGrade, "Contrast", &iGradeContrast.uValue.i, 50, 150, "%d%%");
        overlay::AddInt(kGrade, "Saturation", &iGradeSaturation.uValue.i, 0, 200, "%d%%");
        overlay::AddInt(kGrade, "Vibrance", &iGradeVibrance.uValue.i, -100, 100);
        overlay::AddInt(kGrade, "Temperature", &iGradeTemperature.uValue.i, -100, 100);
        overlay::AddInt(kGrade, "Tint", &iGradeTint.uValue.i, -100, 100);
        overlay::AddInt(kGrade, "Lift (shadows)", &iGradeLift.uValue.i, -100, 100);
        overlay::AddInt(kGrade, "Gamma (midtones)", &iGradeGamma.uValue.i, 50, 200, "%d%%");
        overlay::AddInt(kGrade, "Gain (highlights)", &iGradeGain.uValue.i, 50, 200, "%d%%");
        overlay::AddInt(kGrade, "LUT amount", &iColorLUTAmount.uValue.i, 0, 100, "%d%%");
        overlay::AddText(kGrade, ColorLutStatus);
        static const char kTone[] = "Image/Tonemapping (HDR)";
        static const char* const kapTone[] = {"Original", "ACES", "AgX"};
        overlay::AddChoice(kTone, "Curve", &iTonemap.uValue.i, kapTone, 3);
        overlay::AddInt(kTone, "Exposure (0.1 EV)", &iTonemapExposure.uValue.i, -30, 30, "%+d");
        overlay::AddInt(kTone, "White point", &iTonemapWhite.uValue.i, 2, 6);
        overlay::AddText(kTone, TonemapStatus);
        HDRShader::pfnTonemapMode = TonemapMode;
        HDRShader::pfnTonemapApply = TonemapApply;
        static const char kBloom[] = "Image/Bloom (HDR)";
        static const char* const kapBloom[] = {"Game", "Mip chain"};
        overlay::AddChoice(kBloom, "Mode", &iBloom.uValue.i, kapBloom, 2);
        overlay::AddInt(kBloom, "Intensity (%)", &iBloomIntensity.uValue.i, 0, 300);
        overlay::AddInt(kBloom, "Threshold", &iBloomThreshold.uValue.i, 0, 100);
        overlay::AddInt(kBloom, "Radius", &iBloomRadius.uValue.i, 0, 100);
        overlay::AddText(kBloom, BloomStatus);
        for (const void* p : {(const void*)&iTonemap.uValue.i, (const void*)&iTonemapExposure.uValue.i,
                              (const void*)&iTonemapWhite.uValue.i, (const void*)&iBloom.uValue.i,
                              (const void*)&iBloomIntensity.uValue.i, (const void*)&iBloomThreshold.uValue.i,
                              (const void*)&iBloomRadius.uValue.i})
            overlay::SetDependency(p, OverlayHdrOn, "HDR");
        HDRShader::pfnBloomMode = BloomMode;
        HDRShader::pfnBloomApply = BloomApply;
        static const char kLens[] = "Image/Lens effects";
        overlay::AddInt(kLens, "Vignette", &iVignette.uValue.i, 0, 100);
        overlay::AddInt(kLens, "Vignette radius", &iVignetteRadius.uValue.i, 0, 100);
        overlay::AddInt(kLens, "Film grain", &iFilmGrain.uValue.i, 0, 100);
        overlay::AddInt(kLens, "Chromatic aberration", &iChromaticAberration.uValue.i, 0, 100);
        static const char kDof[] = "Image/Depth of field";
        static const char* const kapDof[] = {"Off", "Auto focus"};
        overlay::AddChoice(kDof, "Depth of field", &iDOF.uValue.i, kapDof, 2);
        overlay::AddInt(kDof, "Strength", &iDOFStrength.uValue.i, 0, 100, "%d%%");
        overlay::AddInt(kDof, "Eye aperture", &iDOFAperture.uValue.i, 25, 1000, "%d%%");
        overlay::AddInt(kDof, "Dialogue blur range", &iDOFDialogueRange.uValue.i, 10, 1000, "%d%%");
        static const char* const kapDofDebug[] = {"Off", "Linear depth", "First person mask", "Blur amount",
                                                  "Focus trace"};
        overlay::AddChoice(kDof, "Debug view", &iDOFDebug.uValue.i, kapDofDebug, 5);
        overlay::AddText(kDof, DofStatus);
        overlay::AddText(kSection, PostProcessStatus);
    }
    if (!rhi::g_pActiveDevice)
        return;
    rhi::PostProcessParams kParams;
    kParams.iAAMode = iPostAA.uValue.i < 0 ? 0 : iPostAA.uValue.i > 2 ? 2 : iPostAA.uValue.i;
    int iSharp = iSharpen.uValue.i < 0 ? 0 : iSharpen.uValue.i > 100 ? 100 : iSharpen.uValue.i;
    kParams.fSharpen = iSharp / 100.0f;
    UpdateColorLut();
    auto Clamp = [](int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; };
    float* g = kParams.afGrade;
    g[0] = Clamp(iGradeContrast.uValue.i, 0, 300) / 100.0f;
    g[1] = Clamp(iGradeSaturation.uValue.i, 0, 300) / 100.0f;
    g[2] = Clamp(iGradeVibrance.uValue.i, -100, 100) / 100.0f;
    g[3] = Clamp(iGradeTemperature.uValue.i, -100, 100) / 100.0f;
    g[4] = Clamp(iGradeTint.uValue.i, -100, 100) / 100.0f;
    g[5] = Clamp(iGradeLift.uValue.i, -100, 100) / 1000.0f;
    g[6] = Clamp(iGradeGamma.uValue.i, 10, 300) / 100.0f;
    g[7] = Clamp(iGradeGain.uValue.i, 0, 300) / 100.0f;
    kParams.pLutRGBA = s_akLut.empty() ? nullptr : s_akLut.data();
    kParams.iLutSize = s_iLutSize;
    kParams.uiLutVersion = s_uiLutVersion;
    kParams.fLutAmount = s_akLut.empty() ? 0.0f : Clamp(iColorLUTAmount.uValue.i, 0, 100) / 100.0f;
    static const float kafNeutral[8] = {1, 1, 0, 0, 0, 0, 1, 1};
    kParams.fVignette = Clamp(iVignette.uValue.i, 0, 100) / 100.0f;
    kParams.fVignetteRadius = Clamp(iVignetteRadius.uValue.i, 0, 100) / 100.0f;
    kParams.fGrain = Clamp(iFilmGrain.uValue.i, 0, 100) / 100.0f;
    kParams.fChromatic = Clamp(iChromaticAberration.uValue.i, 0, 100) / 100.0f;
    kParams.bGrade = bColorGrading.uValue.b && (kParams.fLutAmount > 0.0f || memcmp(g, kafNeutral, sizeof(kafNeutral)));
    if (iDOF.uValue.i != 0 && iDOF.uValue.i != 1)
        iDOF.uValue.i = 1;   // an older ini's mode (1-4): on
    kParams.bDof = DofOn();
    kParams.fDofStrength = Clamp(iDOFStrength.uValue.i, 0, 100) / 100.0f;
    kParams.iDofDebug = Clamp(iDOFDebug.uValue.i, 0, 4);
    UpdateDofFocus(kParams);
    rhi::g_pActiveDevice->ApplyPostProcess(kParams);
}

// Over the world as drawn so far, with the world camera's projection (the first person pass clears the depth next).
static const char* AmbientOcclusionStatus()
{
    return iSSAOStrength.uValue.i <= 0 ? "off (strength 0)" : rhi::g_pAmbientOcclusionStatus;
}

static void ApplyAmbientOcclusion(NiD3DRenderer* apRenderer)
{
    static bool s_bRegistered;
    if (!s_bRegistered)
    {
        s_bRegistered = true;
        static const char kSection[] = "Lighting/Ambient occlusion (GTAO)";
        overlay::AddInt(kSection, "Strength", &iSSAOStrength.uValue.i, 0, 300, "%d%%");
        overlay::AddInt(kSection, "Radius", &iSSAORadius.uValue.i, 8, 256, "%d units");
        overlay::AddInt(kSection, "Fade distance", &iSSAOFadeDistance.uValue.i, 1000, 30000, "%d units");
        static const char* const kapQuality[3] = {"Low", "Medium", "High"};
        overlay::AddChoice(kSection, "Quality", &iSSAOQuality.uValue.i, kapQuality, 3);
        overlay::AddBool(kSection, "Show occlusion only", &bSSAODebug.uValue.b);
        overlay::AddText(kSection, AmbientOcclusionStatus);
    }
    if (!rhi::g_pActiveDevice || iSSAOStrength.uValue.i <= 0)
        return;
    const float* p = apRenderer->GetD3DProj();
    if (p[11] == 0.0f)
        return;   // orthographic
    float fFade = (float)(iSSAOFadeDistance.uValue.i > 100 ? iSSAOFadeDistance.uValue.i : 100);
    rhi::AmbientOcclusionParams kParams;
    kParams.fP00 = p[0];
    kParams.fP11 = p[5];
    kParams.fP20 = p[8];
    kParams.fP21 = p[9];
    kParams.fP22 = p[10];
    kParams.fP32 = p[14];
    kParams.fRadius = (float)(iSSAORadius.uValue.i > 4 ? iSSAORadius.uValue.i : 4);
    kParams.fIntensity = iSSAOStrength.uValue.i / 100.0f;
    kParams.fFadeStart = fFade * 0.6f;
    kParams.fFadeEnd = fFade;
    kParams.iQuality = iSSAOQuality.uValue.i;
    kParams.bDebug = bSSAODebug.uValue.b;
    rhi::g_pActiveDevice->ApplyAmbientOcclusion(kParams);
}

// ---- frame data (RHI.h FrameParams) and the depth pyramid --------------------------------------------------------

// Row-vector 4x4 matrices as D3D9: out = a * b.
static void Mul44(const float* a, const float* b, float* out)
{
    float r[16];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            r[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j] + a[i * 4 + 3] * b[12 + j];
    memcpy(out, r, sizeof(r));
}

// General 4x4 inverse (cofactors, in double); identity if singular.
static void Invert44(const float* m, float* out)
{
    double a[16], inv[16];
    for (int i = 0; i < 16; i++)
        a[i] = m[i];
    inv[0] = a[5] * a[10] * a[15] - a[5] * a[11] * a[14] - a[9] * a[6] * a[15] + a[9] * a[7] * a[14] + a[13] * a[6] * a[11] - a[13] * a[7] * a[10];
    inv[4] = -a[4] * a[10] * a[15] + a[4] * a[11] * a[14] + a[8] * a[6] * a[15] - a[8] * a[7] * a[14] - a[12] * a[6] * a[11] + a[12] * a[7] * a[10];
    inv[8] = a[4] * a[9] * a[15] - a[4] * a[11] * a[13] - a[8] * a[5] * a[15] + a[8] * a[7] * a[13] + a[12] * a[5] * a[11] - a[12] * a[7] * a[9];
    inv[12] = -a[4] * a[9] * a[14] + a[4] * a[10] * a[13] + a[8] * a[5] * a[14] - a[8] * a[6] * a[13] - a[12] * a[5] * a[10] + a[12] * a[6] * a[9];
    inv[1] = -a[1] * a[10] * a[15] + a[1] * a[11] * a[14] + a[9] * a[2] * a[15] - a[9] * a[3] * a[14] - a[13] * a[2] * a[11] + a[13] * a[3] * a[10];
    inv[5] = a[0] * a[10] * a[15] - a[0] * a[11] * a[14] - a[8] * a[2] * a[15] + a[8] * a[3] * a[14] + a[12] * a[2] * a[11] - a[12] * a[3] * a[10];
    inv[9] = -a[0] * a[9] * a[15] + a[0] * a[11] * a[13] + a[8] * a[1] * a[15] - a[8] * a[3] * a[13] - a[12] * a[1] * a[11] + a[12] * a[3] * a[9];
    inv[13] = a[0] * a[9] * a[14] - a[0] * a[10] * a[13] - a[8] * a[1] * a[14] + a[8] * a[2] * a[13] + a[12] * a[1] * a[10] - a[12] * a[2] * a[9];
    inv[2] = a[1] * a[6] * a[15] - a[1] * a[7] * a[14] - a[5] * a[2] * a[15] + a[5] * a[3] * a[14] + a[13] * a[2] * a[7] - a[13] * a[3] * a[6];
    inv[6] = -a[0] * a[6] * a[15] + a[0] * a[7] * a[14] + a[4] * a[2] * a[15] - a[4] * a[3] * a[14] - a[12] * a[2] * a[7] + a[12] * a[3] * a[6];
    inv[10] = a[0] * a[5] * a[15] - a[0] * a[7] * a[13] - a[4] * a[1] * a[15] + a[4] * a[3] * a[13] + a[12] * a[1] * a[7] - a[12] * a[3] * a[5];
    inv[14] = -a[0] * a[5] * a[14] + a[0] * a[6] * a[13] + a[4] * a[1] * a[14] - a[4] * a[2] * a[13] - a[12] * a[1] * a[6] + a[12] * a[2] * a[5];
    inv[3] = -a[1] * a[6] * a[11] + a[1] * a[7] * a[10] + a[5] * a[2] * a[11] - a[5] * a[3] * a[10] - a[9] * a[2] * a[7] + a[9] * a[3] * a[6];
    inv[7] = a[0] * a[6] * a[11] - a[0] * a[7] * a[10] - a[4] * a[2] * a[11] + a[4] * a[3] * a[10] + a[8] * a[2] * a[7] - a[8] * a[3] * a[6];
    inv[11] = -a[0] * a[5] * a[11] + a[0] * a[7] * a[9] + a[4] * a[1] * a[11] - a[4] * a[3] * a[9] - a[8] * a[1] * a[7] + a[8] * a[3] * a[5];
    inv[15] = a[0] * a[5] * a[10] - a[0] * a[6] * a[9] - a[4] * a[1] * a[10] + a[4] * a[2] * a[9] + a[8] * a[1] * a[6] - a[8] * a[2] * a[5];
    double det = a[0] * inv[0] + a[1] * inv[4] + a[2] * inv[8] + a[3] * inv[12];
    if (det == 0.0)
    {
        for (int i = 0; i < 16; i++)
            out[i] = (i % 5) ? 0.0f : 1.0f;
        return;
    }
    for (int i = 0; i < 16; i++)
        out[i] = (float)(inv[i] / det);
}

static void Normalize3(float* v)
{
    float l = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (l > 0.0f)
    {
        v[0] /= l;
        v[1] /= l;
        v[2] /= l;
    }
}

static rhi::FrameParams s_kFrameParams;                 // the last block sent (engine thread; the overlay reads it)

// Depth of field's dialogue focus (mode 2): the speaker of an open dialogue menu, else the merchant of an open barter
// menu (null: none). The focus goes to the view depth of its head bone.
static TESObjectREFR* DofDialogueTarget()
{
    if (!Interface::GetMenuMode())
        return 0;
    if (Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu))
        if (DialogMenu* pMenu = dynamic_cast<DialogMenu*>(pTile->GetMenu()))
            if (pMenu->GetSpeaker())
                return (TESObjectREFR*)pMenu->GetSpeaker();
    if (Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eContainerMenu))
        if (ContainerMenu* pMenu = dynamic_cast<ContainerMenu*>(pTile->GetMenu()))
            if (pMenu->bIsBarter && pMenu->GetContainer() && pMenu->GetContainer()->IsActor())
                return pMenu->GetContainer();
    return 0;
}

static bool s_bDofDialogue = false;        // the target is a dialogue or barter partner
static bool s_bDofRunning = false;         // depth of field ran last frame
static const char* s_pDofSource = "screen centre";
static float s_fDofDialogueWeight = 0.0f;
static float s_fDofTurn = 0.0f, s_fDofMove = 0.0f;
static bool s_bDofHold = false;
static float s_fDofCalm = 0.0f;            // seconds the turn speed has been below the release speed
static float s_fDofMotionFade = 1.0f;

// The view depth of a world point with the frame data's camera.
static float DofViewDepth(const NiPoint3& arPos)
{
    const rhi::FrameParams& f = s_kFrameParams;
    float d[3] = {arPos.x - f.afCameraPos[0], arPos.y - f.afCameraPos[1], arPos.z - f.afCameraPos[2]};
    return d[0] * f.afView[2] + d[1] * f.afView[6] + d[2] * f.afView[10];
}

static float DofSmoothstep(float e0, float e1, float x)
{
    float t = (x - e0) / (e1 - e0);
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    return t * t * (3.0f - 2.0f * t);
}

// Auto focus's camera motion: the turn speed from the angle between this and the last frame's view direction, the
// move speed from the camera's position (a jump over 1000 units, a door or a load, counts as standing still). The
// focus is held above 60 deg/s until the turn has stayed below 30 deg/s for 0.15 s; the blur fades toward none from
// 45 to 150 deg/s and from 150 to 300 units/s (walking is 90-130, running 3-4 times that: GetActorRunSpeed), eased
// down with 0.1 s and up with 0.4 s. A dialogue focus has neither.
static void UpdateDofMotion(float dt, bool abReset)
{
    static float s_afFwd[3], s_afPos[3];
    static bool s_bHave = false;
    const rhi::FrameParams& f = s_kFrameParams;
    float afFwd[3] = {f.afView[2], f.afView[6], f.afView[10]};
    float fLen = sqrtf(afFwd[0] * afFwd[0] + afFwd[1] * afFwd[1] + afFwd[2] * afFwd[2]);
    if (fLen > 0.0f)
        for (float& v : afFwd)
            v /= fLen;
    if (!abReset && s_bHave && dt > 0.0f)
    {
        float c = afFwd[0] * s_afFwd[0] + afFwd[1] * s_afFwd[1] + afFwd[2] * s_afFwd[2];
        c = c > 1.0f ? 1.0f : c < -1.0f ? -1.0f : c;
        float d[3] = {f.afCameraPos[0] - s_afPos[0], f.afCameraPos[1] - s_afPos[1], f.afCameraPos[2] - s_afPos[2]};
        float fDist = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        s_fDofTurn = acosf(c) * 57.29578f / dt;
        s_fDofMove = fDist > 1000.0f ? 0.0f : fDist / dt;
    }
    else
        s_fDofTurn = s_fDofMove = 0.0f;
    memcpy(s_afFwd, afFwd, sizeof(s_afFwd));
    memcpy(s_afPos, f.afCameraPos, sizeof(s_afPos));
    s_bHave = true;
    if (abReset || s_bDofDialogue)
    {
        s_bDofHold = false;
        s_fDofCalm = 0.0f;
        s_fDofMotionFade = 1.0f;
        return;
    }
    if (s_fDofTurn > 60.0f)
    {
        s_bDofHold = true;
        s_fDofCalm = 0.0f;
    }
    else if (s_bDofHold && s_fDofTurn < 30.0f && (s_fDofCalm += dt) >= 0.15f)
        s_bDofHold = false;
    float fWant = 1.0f - (std::max)(DofSmoothstep(45.0f, 150.0f, s_fDofTurn), DofSmoothstep(150.0f, 300.0f, s_fDofMove));
    float fTau = fWant < s_fDofMotionFade ? 0.1f : 0.4f;
    s_fDofMotionFade += (fWant - s_fDofMotionFade) * (1.0f - expf(-dt / fTau));
}

// The player's depth along the view in third person (not in vanity view, which looks at the player): the nearest and
// farthest view depth of the body's bones and carried items, padded by 30 units (the limbs' and blades' reach past
// their bones). False in first person or without a body. The centre area leaves that depth out, so the focus lies
// past the player as in first person.
static bool DofPlayerDepth(float& arNear, float& arFar)
{
    if (!pPlayer || !pPlayer->Is3rdPerson() || GetVanityMode())
        return false;
    NiNode* pBody = (NiNode*)pPlayer->Get3D(false);
    if (!pBody || pBody->GetAppCulled())
        return false;
    float fMin = 1e30f, fMax = -1e30f;
    auto Add = [&](NiAVObject* apObject) {
        if (!apObject)
            return;
        float z = DofViewDepth(apObject->GetWorldTranslate());
        fMin = (std::min)(fMin, z);
        fMax = (std::max)(fMax, z);
    };
    for (const char* pName : {"Bip01 Head", "Bip01 Pelvis", "Bip01 Spine2", "Bip01 L Hand", "Bip01 R Hand",
                              "Bip01 L Foot", "Bip01 R Foot", "Bip01 L Forearm", "Bip01 R Forearm"})
        Add(pBody->GetObjectByName(pName));
    if (BipedAnim* pBiped = pPlayer->GetBiped(false))
        for (BIPED_BONE eBone : {BIPED_BONE_WEAPON, BIPED_BONE_BACK_WEAPON, BIPED_BONE_SIDE_WEAPON, BIPED_BONE_QUIVER,
                                 BIPED_BONE_SHIELD, BIPED_BONE_TORCH})
            Add(pBiped->GetParentBone(eBone));
    if (fMin > fMax)
        Add(pBody);
    arNear = (std::max)(fMin - 30.0f, s_kFrameParams.fNear);
    arFar = fMax + 30.0f;
    return arFar > arNear;
}

// The inputs of this frame's focus (the backend keeps the focus itself: a centre-weighted area of the depth with a
// deadband and dwell, eased on the GPU): the dialogue partner's head depth (followed directly; the dialogue weight
// eases the blur toward the dialogue look over 0.15 s), else the crosshair's activation point, plus the eye aperture,
// the dialogue blur range, the motion hold and fade and the frame time.
static void UpdateDofFocus(rhi::PostProcessParams& arParams)
{
    const rhi::FrameParams& kFrame = s_kFrameParams;
    float fTarget = 0.0f;
    s_bDofDialogue = false;
    if (TESObjectREFR* pRef = DofDialogueTarget())
        if (NiNode* p3D = (NiNode*)pRef->Get3D())
        {
            NiAVObject* pBone = 0;
            for (const char* pName : {"Bip01 Head", "Bip01 Neck", "Bip01 Spine2", "Bip01 Spine"})
                if ((pBone = p3D->GetObjectByName(pName)) != 0)
                    break;
            float z = DofViewDepth(pBone ? pBone->GetWorldTranslate() : p3D->GetWorldTranslate());
            if (z > kFrame.fNear)
            {
                fTarget = z;
                s_bDofDialogue = true;
            }
        }
    // Outside a dialogue: the point the crosshair can activate (a door, an item, an actor within reach).
    s_pDofSource = s_bDofDialogue ? "dialogue partner" : "screen centre";
    if (!s_bDofDialogue && !Interface::GetMenuMode())
        if (InterfaceManager* pIM = InterfaceManager::Instance(false, true))
            if (pIM->GetActivateREFR())
            {
                float z = DofViewDepth(pIM->GetActivatePickLocation());
                if (z > kFrame.fNear)
                {
                    fTarget = z;
                    s_pDofSource = "crosshair target";
                }
            }
    static auto s_kLast = std::chrono::steady_clock::now();
    auto kNow = std::chrono::steady_clock::now();
    float dt = std::chrono::duration<float>(kNow - s_kLast).count();
    s_kLast = kNow;
    bool bStale = !s_bDofRunning || dt > 1.0f;   // just turned on, or after a pause: no easing from stale values
    float fWantWeight = s_bDofDialogue ? 1.0f : 0.0f;
    s_fDofDialogueWeight = bStale ? fWantWeight
                                  : s_fDofDialogueWeight + (fWantWeight - s_fDofDialogueWeight) *
                                                               (1.0f - expf(-dt / 0.15f));
    UpdateDofMotion(dt, bStale);
    static bool s_bLoggedDialogue = false;   // one RHI.log line when the dialogue focus starts and ends
    if (DofOn() && s_bDofDialogue != s_bLoggedDialogue)
    {
        s_bLoggedDialogue = s_bDofDialogue;
        if (s_bDofDialogue)
            rhi::Log("Depth of field: dialogue focus on %08X at view depth %.0f",
                     (unsigned)DofDialogueTarget()->GetFormID(), fTarget);
        else
            rhi::Log("Depth of field: dialogue focus ended");
    }
    float fIgnoreNear = 0.0f, fIgnoreFar = 0.0f;
    if (!s_bDofDialogue && !DofPlayerDepth(fIgnoreNear, fIgnoreFar))
        fIgnoreNear = fIgnoreFar = 0.0f;
    arParams.fDofIgnoreNear = fIgnoreNear;
    arParams.fDofIgnoreFar = fIgnoreFar;
    arParams.bDofTargetDialogue = s_bDofDialogue;
    arParams.fDofTarget = fTarget;
    arParams.fDofDialogueRange = (iDOFDialogueRange.uValue.i < 10 ? 10 : iDOFDialogueRange.uValue.i) / 100.0f;
    arParams.fDofDeltaTime = dt;
    arParams.fDofAperture = (iDOFAperture.uValue.i < 1 ? 1 : iDOFAperture.uValue.i) / 100.0f;
    arParams.fDofProjY = kFrame.afProj[5];
    arParams.fDofDialogueWeight = s_fDofDialogueWeight;
    arParams.bDofHold = s_bDofHold;
    arParams.fDofMotionFade = s_fDofMotionFade;
    // Focus trace (debug view 4): what the GPU's focus state said a few frames ago, next to this frame's inputs.
    static unsigned s_uiTraceSeen = 0;
    static float s_fTraceWait = 0.0f;
    if (iDOFDebug.uValue.i == 4 && DofOn() && (s_fTraceWait += dt) >= 0.1f && rhi::g_uiDofTraceCount != s_uiTraceSeen)
    {
        s_fTraceWait = 0.0f;
        s_uiTraceSeen = rhi::g_uiDofTraceCount;
        const volatile float* t = rhi::g_afDofTrace;
        rhi::Log("Depth of field trace: focus %.0f candidate %.0f wait %.2f settling %d; target %.0f (centre %.0f, "
                 "old median %.0f, world %.2f; %s); hold %d fade %.2f; turn %.0f deg/s, move %.0f units/s; "
                 "player left out %.0f-%.0f",
                 t[0], t[1], t[2], t[3] > 0.5f ? 1 : 0, t[6], t[4], t[5], t[7], s_pDofSource, s_bDofHold ? 1 : 0,
                 s_fDofMotionFade, s_fDofTurn, s_fDofMove, fIgnoreNear, fIgnoreFar);
    }
    s_bDofRunning = DofOn();
}

static const char* DofStatus()
{
    if (!DofOn())
        return iDOF.uValue.i != 0 ? "off (strength 0)" : "off";
    static char s_ac[200];
    snprintf(s_ac, sizeof(s_ac), "%s; auto focus on the %s (sky: far away)%s, motion fade %.2f", rhi::g_pDofStatus,
             s_pDofSource, s_bDofHold ? ", held while turning" : "", s_fDofMotionFade);
    return s_ac;
}
static float s_afPrevView[16], s_afPrevProj[16], s_afPrevCamera[3];
static bool s_bHavePrevFrame = false;

// Screen-space reflections are on: the first reflective water draw of the world draw sends them.
static bool ReflectionsWanted()
{
    return iSSR.uValue.i > 0;
}

// Whether an effect that reads the depth pyramid is on this frame: GTAO or the pyramid's debug view. (The reflections
// build their own chain, before the water draws.)
static bool DepthPyramidWanted()
{
    return iDepthPyramidDebug.uValue.i > 0 || iSSAOStrength.uValue.i > 0 || DofOn();
}

static const char* DepthPyramidStatus()
{
    return DepthPyramidWanted() ? rhi::g_pDepthPyramidStatus : "off (no effect uses it)";
}

// Contact shadows: toward the frame's sun, scaled by the sun's share of the light (weaker when overcast) and by the
// daylight of the climate's sunrise and sunset windows and by the weather (half under clouds, none in rain or snow);
// off at night (the light is then the moon's) and in interiors.
static const char* s_pContactShadowOff = "off (strength 0)";
static float s_fContactShadowShare = 0.0f;   // the sun's share of the light last frame

static const char* ContactShadowStatus()
{
    if (s_pContactShadowOff)
        return s_pContactShadowOff;
    static char s_ac[128];
    snprintf(s_ac, sizeof(s_ac), "%s, sun share %.2f", rhi::g_pContactShadowStatus, s_fContactShadowShare);
    return s_ac;
}

static float Luma(const float* c)
{
    return 0.2126f * c[0] + 0.7152f * c[1] + 0.0722f * c[2];
}

// How clear the sky of a weather is, from its classification: the weather's sun colour stays bright under rain
// clouds (0.91 luma in the Weye rain, measured), so the colour alone does not say the sun is hidden.
static float WeatherClearness(const TESWeather* apWeather)
{
    if (!apWeather)
        return 1.0f;
    if (apWeather->IsRain() || apWeather->IsSnow())
        return 0.0f;
    return apWeather->IsCloudy() ? 0.5f : 1.0f;
}

static const char* s_pHeightFogOff = "off (density 0)";
static float s_fHeightFogHour = 0.0f;   // the hour's density factor last frame

static const char* HeightFogStatus()
{
    if (s_pHeightFogOff)
        return s_pHeightFogOff;
    static char s_ac[160];
    snprintf(s_ac, sizeof(s_ac), "%s, hour factor %.2f", rhi::g_pHeightFogStatus, s_fHeightFogHour);
    return s_ac;
}

// The hour's share of the height fog: low by day, a peak around dawn (the middle of the sunrise window), a smaller one
// around dusk, and a middle level at night (assumption, tuned by eye in City Isle and at Weye).
static float HeightFogHourFactor(float afHour)
{
    Sky* pSky = Sky::GetInstance();
    float fRiseA = pSky->GetSunriseBegin(), fRiseB = pSky->GetSunriseEnd();
    float fSetA = pSky->GetSunsetBegin(), fSetB = pSky->GetSunsetEnd();
    float fDawn = (afHour - (fRiseA + fRiseB) * 0.5f) / 1.5f, fDusk = (afHour - (fSetA + fSetB) * 0.5f) / 1.5f;
    float fF = 0.25f + 0.75f * expf(-fDawn * fDawn) + 0.25f * expf(-fDusk * fDusk);
    if (afHour < fRiseA || afHour > fSetB)
        fF = fF > 0.5f ? fF : 0.5f;
    return fF;
}

// Whether a weather gets height fog: classified weathers (pleasant, cloudy, rainy, snow) do; unclassified ones are the
// art-directed specials (the Oblivion planes' weathers among them), whose own fog stays as authored.
static float HeightFogWeather(const TESWeather* apWeather)
{
    if (!apWeather)
        return 1.0f;
    return (apWeather->GetWeatherDataRaw(TESWeather::WD_FLAGS) & 0x0F) ? 1.0f : 0.0f;
}

// abVolumetric: the volumetric lighting pass runs this frame and replaces the analytic height fog.
// Render probes (DevTools/Probes.cpp): the frame's camera and fog, and the height fog when it ran that frame.
static rhi::HeightFogParams s_kProbeHeightFog;
static uint32_t s_uiProbeHeightFogFrame;
bool GetProbeFrameData(rhi::FrameParams& arFrame, rhi::HeightFogParams& arHeightFog, bool& arHeightFogOn)
{
    if (!s_kFrameParams.uiFrame)
        return false;
    arFrame = s_kFrameParams;
    arHeightFog = s_kProbeHeightFog;
    arHeightFogOn = s_uiProbeHeightFogFrame == s_kFrameParams.uiFrame;
    return true;
}

static void ApplyHeightFog(NiD3DRenderer* apRenderer, bool abVolumetric)
{
    static bool s_bRegistered;
    if (!s_bRegistered)
    {
        s_bRegistered = true;
        static const char kSection[] = "Water & sky/Height fog";
        overlay::AddInt(kSection, "Density", &iHeightFogDensity.uValue.i, 0, 300, "%d%%");
        overlay::AddInt(kSection, "Falloff", &iHeightFogFalloff.uValue.i, 100, 10000, "%d units");
        overlay::AddInt(kSection, "Base above water", &iHeightFogBase.uValue.i, -5000, 5000, "%d units");
        overlay::AddInt(kSection, "Sky", &iHeightFogSky.uValue.i, 0, 100, "%d%%");
        overlay::AddText(kSection, HeightFogStatus);
    }
    const rhi::FrameParams& f = s_kFrameParams;
    s_pHeightFogOff = nullptr;
    bool bWater = f.fWaterHeight > -1e30f;
    if (iHeightFogDensity.uValue.i <= 0)
        s_pHeightFogOff = "off (density 0)";
    else if (abVolumetric)
        s_pHeightFogOff = "off (replaced by volumetric lighting)";
    else if (f.bInterior)
        s_pHeightFogOff = "off (interior)";
    else if (bWater && f.afCameraPos[2] < f.fWaterHeight)
        s_pHeightFogOff = "off (under water)";
    else if (f.fFogFar <= f.fFogNear)
        s_pHeightFogOff = "off (no weather fog)";
    float fWeather = 0.0f;
    const TESWeather* pCur = nullptr;
    if (!s_pHeightFogOff)
    {
        Sky* pSky = Sky::GetInstance();
        pCur = pSky->GetCurrentWeather();
        float fPct = pSky->GetCurrentWeatherPct();
        fPct = fPct < 0.0f ? 0.0f : (fPct > 1.0f ? 1.0f : fPct);
        fWeather = HeightFogWeather(pCur) * fPct
                   + HeightFogWeather(pSky->GetLastWeather() ? pSky->GetLastWeather() : pCur) * (1.0f - fPct);
        if (fWeather <= 0.0f)
            s_pHeightFogOff = "off (unclassified weather, e.g. an Oblivion plane)";
    }
    if (s_pHeightFogOff || !rhi::g_pActiveDevice || apRenderer->GetD3DProj()[11] == 0.0f)
        return;
    // Palette lock: at the base height, density 100% alone reaches a transmittance of 0.02 (ln 50 = 3.912) at a twelfth
    // of the weather's fog-far distance (about 12000 units on a clear day), so a thicker weather fog gives a thicker
    // height fog; tuned by eye at City Isle at 7:00 (a full fog-far reach was too faint to see).
    s_fHeightFogHour = HeightFogHourFactor(f.fGameHour) * fWeather;
    rhi::HeightFogParams kParams;
    kParams.fDensity = Clamp(iHeightFogDensity.uValue.i, 0, 300) / 100.0f * 3.912f * 12.0f / f.fFogFar * s_fHeightFogHour;
    kParams.fFalloff = 1.0f / (float)Clamp(iHeightFogFalloff.uValue.i, 100, 10000);
    kParams.fBaseHeight = (bWater ? f.fWaterHeight : 0.0f) + (float)Clamp(iHeightFogBase.uValue.i, -5000, 5000);
    kParams.fSkyShare = Clamp(iHeightFogSky.uValue.i, 0, 100) / 100.0f;   // exteriors only: the pass is off indoors
    static float s_fLoggedDensity = -1.0f;
    if (fabsf(kParams.fDensity - s_fLoggedDensity) > 0.1f * s_fLoggedDensity)
    {
        s_fLoggedDensity = kParams.fDensity;
        rhi::Log("Height fog: hour %.2f factor %.2f (weather %08X flags %02X), fog %.0f..%.0f, base %.0f (water %s), "
                 "camera z %.0f, extinction at base %.3g per unit (%.0f%% fog over 10000 units at the base)",
                 f.fGameHour, s_fHeightFogHour, pCur ? pCur->GetFormID() : 0,
                 pCur ? pCur->GetWeatherDataRaw(TESWeather::WD_FLAGS) : 0, f.fFogNear, f.fFogFar, kParams.fBaseHeight,
                 bWater ? "yes" : "none",
                 f.afCameraPos[2], kParams.fDensity, 100.0f * (1.0f - expf(-kParams.fDensity * 10000.0f)));
    }
    rhi::g_pActiveDevice->ApplyHeightFog(kParams);
    s_kProbeHeightFog = kParams;
    s_uiProbeHeightFogFrame = s_kFrameParams.uiFrame;
}

static void ApplyContactShadows(NiD3DRenderer* apRenderer)
{
    static bool s_bRegistered;
    if (!s_bRegistered)
    {
        s_bRegistered = true;
        static const char kSection[] = "Lighting/Contact shadows";
        overlay::AddInt(kSection, "Strength", &iContactShadowStrength.uValue.i, 0, 100, "%d%%");
        overlay::AddInt(kSection, "Length", &iContactShadowLength.uValue.i, 16, 124, "%d pixels");
        overlay::AddInt(kSection, "Thickness", &iContactShadowThickness.uValue.i, 1, 50, "%d x 0.1%%");
        overlay::AddBool(kSection, "Show shadow term only", &bContactShadowDebug.uValue.b);
        overlay::AddText(kSection, ContactShadowStatus);
    }
    const rhi::FrameParams& f = s_kFrameParams;
    s_pContactShadowOff = nullptr;
    if (iContactShadowStrength.uValue.i <= 0)
        s_pContactShadowOff = "off (strength 0)";
    else if (f.bInterior)
        s_pContactShadowOff = "off (interior)";
    // Daylight: 0 before the sunrise window, rising through it, 1 by day, falling through the sunset window.
    float fDay = 0.0f;
    if (!s_pContactShadowOff)
    {
        Sky* pSky = Sky::GetInstance();
        float fH = f.fGameHour, fRiseA = pSky->GetSunriseBegin(), fRiseB = pSky->GetSunriseEnd();
        float fSetA = pSky->GetSunsetBegin(), fSetB = pSky->GetSunsetEnd();
        if (fH > fRiseA && fH < fSetB)
        {
            fDay = 1.0f;
            if (fH < fRiseB && fRiseB > fRiseA)
                fDay = (fH - fRiseA) / (fRiseB - fRiseA);
            else if (fH > fSetA && fSetB > fSetA)
                fDay = (fSetB - fH) / (fSetB - fSetA);
        }
        if (fDay <= 0.0f)
            s_pContactShadowOff = "off (night)";
        // Blend the clearness over a weather transition.
        float fPct = pSky->GetCurrentWeatherPct();
        fPct = fPct < 0.0f ? 0.0f : (fPct > 1.0f ? 1.0f : fPct);
        float fClear = WeatherClearness(pSky->GetCurrentWeather()) * fPct
                       + WeatherClearness(pSky->GetLastWeather() ? pSky->GetLastWeather() : pSky->GetCurrentWeather())
                             * (1.0f - fPct);
        fDay *= fClear;
        if (!s_pContactShadowOff && fDay <= 0.0f)
            s_pContactShadowOff = "off (rain, snow or night)";
    }
    if (s_pContactShadowOff || !rhi::g_pActiveDevice || apRenderer->GetD3DProj()[11] == 0.0f)
        return;
    // The sun's share of the light (its colour times dimmer against the ambient), times the daylight.
    float fSun = Luma(f.afSunColor) * f.fSunIntensity, fAmbient = Luma(f.afAmbient);
    float fShare = fSun / (fSun + fAmbient + 1e-4f) * fDay;
    s_fContactShadowShare = fShare;
    static float s_fLoggedShare = -1.0f;
    if (fabsf(fShare - s_fLoggedShare) > 0.05f)
    {
        s_fLoggedShare = fShare;
        Sky* pSky = Sky::GetInstance();
        const TESWeather* pCur = pSky->GetCurrentWeather();
        const TESWeather* pLast = pSky->GetLastWeather();
        rhi::Log("Contact shadows: sun %.3f (colour luma %.3f x dimmer %.3f), ambient %.3f, daylight x weather %.2f, "
                 "share %.2f (weather %08X flags %02X -> %08X flags %02X at %.2f)",
                 fSun, Luma(f.afSunColor), f.fSunIntensity, fAmbient, fDay, fShare, pLast ? pLast->GetFormID() : 0,
                 pLast ? pLast->GetWeatherDataRaw(TESWeather::WD_FLAGS) : 0, pCur ? pCur->GetFormID() : 0,
                 pCur ? pCur->GetWeatherDataRaw(TESWeather::WD_FLAGS) : 0, pSky->GetCurrentWeatherPct());
    }
    rhi::ContactShadowParams kParams;
    kParams.fStrength = Clamp(iContactShadowStrength.uValue.i, 0, 100) / 100.0f * fShare;
    kParams.fSetting = Clamp(iContactShadowStrength.uValue.i, 0, 100) / 100.0f * fDay;
    kParams.iLength = Clamp(iContactShadowLength.uValue.i, 16, 124);
    kParams.fThickness = Clamp(iContactShadowThickness.uValue.i, 1, 50) * 0.001f;
    kParams.bDebug = bContactShadowDebug.uValue.b;
    rhi::g_pActiveDevice->ApplyContactShadows(kParams);
}

static void ColorText(char* apOut, size_t auiSize, const char* apName, const float* c)
{
    snprintf(apOut, auiSize, "%s %.3f %.3f %.3f", apName, c[0], c[1], c[2]);
}

static const char* FrameDataSunText()
{
    static char ac[160];
    const rhi::FrameParams& f = s_kFrameParams;
    float fElev = asinf(f.afSunDir[2] < -1.0f ? -1.0f : f.afSunDir[2] > 1.0f ? 1.0f : f.afSunDir[2]) * 57.29578f;
    snprintf(ac, sizeof(ac), "Hour %.2f  sun dir %.2f %.2f %.2f (elev %.1f deg)  dimmer %.2f", f.fGameHour,
             f.afSunDir[0], f.afSunDir[1], f.afSunDir[2], fElev, f.fSunIntensity);
    return ac;
}

static const char* FrameDataDiscText()
{
    static char ac[160];
    const rhi::FrameParams& f = s_kFrameParams;
    float fDot = f.afSunDir[0] * f.afSunDiscDir[0] + f.afSunDir[1] * f.afSunDiscDir[1] + f.afSunDir[2] * f.afSunDiscDir[2];
    fDot = fDot < -1.0f ? -1.0f : fDot > 1.0f ? 1.0f : fDot;
    float fElev = asinf(f.afSunDiscDir[2] < -1.0f ? -1.0f : f.afSunDiscDir[2] > 1.0f ? 1.0f : f.afSunDiscDir[2]) * 57.29578f;
    snprintf(ac, sizeof(ac), "Disc dir %.2f %.2f %.2f (elev %.1f deg, %.1f deg from light)", f.afSunDiscDir[0],
             f.afSunDiscDir[1], f.afSunDiscDir[2], fElev, acosf(fDot) * 57.29578f);
    return ac;
}

static const char* FrameDataColorText1()
{
    static char ac[200], a[3][64];
    const rhi::FrameParams& f = s_kFrameParams;
    ColorText(a[0], 64, "upper", f.afSkyUpper);
    ColorText(a[1], 64, "lower", f.afSkyLower);
    ColorText(a[2], 64, "horizon", f.afHorizon);
    snprintf(ac, sizeof(ac), "Sky %s | %s | %s", a[0], a[1], a[2]);
    return ac;
}

static const char* FrameDataColorText2()
{
    static char ac[200], a[3][64];
    const rhi::FrameParams& f = s_kFrameParams;
    ColorText(a[0], 64, "ambient", f.afAmbient);
    ColorText(a[1], 64, "fog", f.afFog);
    ColorText(a[2], 64, "sun", f.afSunColor);
    snprintf(ac, sizeof(ac), "%s | %s | %s", a[0], a[1], a[2]);
    return ac;
}

static const char* FrameDataMiscText()
{
    static char ac[200];
    const rhi::FrameParams& f = s_kFrameParams;
    char acWater[32];
    if (f.fWaterHeight <= -FLT_MAX)
        strcpy(acWater, "none");
    else
        snprintf(acWater, sizeof(acWater), "%.0f", f.fWaterHeight);
    snprintf(ac, sizeof(ac), "Fog %.0f..%.0f  %s  water %s  near/far %.1f/%.0f  camera %.0f %.0f %.0f",
             f.fFogNear, f.fFogFar, f.bInterior ? "interior" : "exterior", acWater, f.fNear, f.fFar,
             f.afCameraPos[0], f.afCameraPos[1], f.afCameraPos[2]);
    return ac;
}

static rhi::SkyAmbientParams s_kSkyAmbient;
static bool s_bHaveSkyAmbient;   // built at least once

// The strength the shaders use: in interiors (the cell's ambient with a mild, neutral up/down gradient) a share of it.
static float SkyAmbientStrength(bool abInterior)
{
    float f = Clamp(iSkyAmbientStrength.uValue.i, 0, 100) / 100.0f;
    if (abInterior)
        f *= Clamp(iSkyAmbientInterior.uValue.i, 0, 100) / 100.0f;
    return f;
}

// The sky ambient as the shaders light with it, for a flat ambient colour and a world direction.
static void SkyAmbientAt(const float* afFlat, float x, float y, float z, float* afOut)
{
    float n[3] = {x, y, z}, F[3];
    float fLen = sqrtf(x * x + y * y + z * z);
    for (int c = 0; c < 3; c++)
        n[c] = fLen > 0.0f ? n[c] / fLen : 0.0f;
    rhi::EvalSkyAmbient(s_kSkyAmbient, n, F);
    float fLuma = 0.2126f * afFlat[0] + 0.7152f * afFlat[1] + 0.0722f * afFlat[2];
    float fC = s_kSkyAmbient.fContrast;
    for (int c = 0; c < 3; c++)
    {
        float Fc = 1.0f + (F[c] - 1.0f) * (1.0f + 2.0f * fC);
        Fc = Fc > 0.0f ? Fc : 0.0f;
        float v = afFlat[c] + (fLuma * Fc - afFlat[c]) * s_kSkyAmbient.fStrength;
        float fFloor = afFlat[c] * (1.0f - 0.5f * fC);
        afOut[c] = v > fFloor ? v : fFloor;
    }
}

// Up, the horizon toward and away from the sun, and down: the sky ambient at its strength.
static const char* SkyAmbientText()
{
    static char ac[256];
    const rhi::FrameParams& f = s_kFrameParams;
    float fH = sqrtf(f.afSunDir[0] * f.afSunDir[0] + f.afSunDir[1] * f.afSunDir[1]);
    float sx = fH > 1e-4f ? f.afSunDir[0] / fH : 1.0f, sy = fH > 1e-4f ? f.afSunDir[1] / fH : 0.0f;
    float a[4][3];
    SkyAmbientAt(f.afAmbient, 0, 0, 1, a[0]);
    SkyAmbientAt(f.afAmbient, sx, sy, 0, a[1]);
    SkyAmbientAt(f.afAmbient, -sx, -sy, 0, a[2]);
    SkyAmbientAt(f.afAmbient, 0, 0, -1, a[3]);
    snprintf(ac, sizeof(ac),
             "flat %.3f %.3f %.3f  up %.3f %.3f %.3f  sunward %.3f %.3f %.3f  away %.3f %.3f %.3f  down %.3f %.3f %.3f",
             f.afAmbient[0], f.afAmbient[1], f.afAmbient[2], a[0][0], a[0][1], a[0][2], a[1][0], a[1][1], a[1][2],
             a[2][0], a[2][1], a[2][2], a[3][0], a[3][1], a[3][2]);
    return ac;
}

// Fills FrameParams from the world camera (its projection is the renderer's current one once the world is drawn),
// the sky and the sun, and sends it. apSun is the exterior sun (sky modes 2 and 3), else null.
static void SendFrameParams(NiD3DRenderer* apRenderer, NiCamera* apCamera, Sun* apSun)
{
    static bool s_bRegistered;
    if (!s_bRegistered)
    {
        s_bRegistered = true;
        static const char kFrame[] = "Debug/Frame data";
        overlay::AddBool(kFrame, "Show colours and sun markers", &bFrameDataDebug.uValue.b);
        overlay::AddText(kFrame, FrameDataSunText);
        overlay::AddText(kFrame, FrameDataDiscText);
        overlay::AddText(kFrame, FrameDataColorText1);
        overlay::AddText(kFrame, FrameDataColorText2);
        overlay::AddText(kFrame, FrameDataMiscText);
        static const char kPyr[] = "Debug/Depth pyramid";
        static const char* const kapViews[] = {"Off", "Linear depth", "Minimum", "Maximum"};
        overlay::AddChoice(kPyr, "Debug view", &iDepthPyramidDebug.uValue.i, kapViews, 4);
        overlay::AddInt(kPyr, "Level", &iDepthPyramidLevel.uValue.i, 0, 12);
        overlay::AddText(kPyr, DepthPyramidStatus);
        static const char kSky[] = "Lighting/Sky ambient";
        overlay::AddInt(kSky, "Strength", &iSkyAmbientStrength.uValue.i, 0, 100, "%d%%");
        overlay::AddInt(kSky, "Ground bounce", &iSkyAmbientBounce.uValue.i, 0, 100, "%d%%");
        overlay::AddInt(kSky, "Contrast", &iSkyAmbientContrast.uValue.i, 0, 100, "%d%%");
        overlay::AddInt(kSky, "Interiors (of strength)", &iSkyAmbientInterior.uValue.i, 0, 100, "%d%%");
        static const char* const kapSkyDebug[] = {"Off", "Spheres (flat, sky)", "Spheres, exaggerated x4"};
        overlay::AddChoice(kSky, "Debug view", &iSkyAmbientDebug.uValue.i, kapSkyDebug, 3);
        overlay::AddText(kSky, SkyAmbientText);
#ifdef VIBLIVION_DEV_TOOLS
        // Render probes (DevTools/Probes.cpp, docs/live-control.md "Render probes"): probe mode, one buffer full screen, and the
        // crosshair's draw and terms.
        static const char kProbes[] = "Debug/Render probes";
        overlay::AddToggle(kProbes, "Probe mode", [](void*) { return (bool)rhi::g_bProbeMode; },
                           [](void*) { devtools::SetProbeMode(!rhi::g_bProbeMode); }, nullptr);
        overlay::AddChoice(kProbes, "Buffer view", &iProbeView.uValue.i, devtools::kProbeViewNames,
                           devtools::kProbeViewCount);
        overlay::AddText(kProbes, devtools::ProbeCrosshairText);
#endif
    }
    if (!rhi::g_pActiveDevice || !apCamera)
        return;
    const float* pProj = apRenderer->GetD3DProj();
    if (pProj[11] == 0.0f)
        return;   // orthographic
    rhi::FrameParams& f = s_kFrameParams;
    memcpy(f.afView, apRenderer->GetD3DView(), sizeof(f.afView));
    memcpy(f.afProj, pProj, sizeof(f.afProj));
    Mul44(f.afView, f.afProj, f.afViewProj);
    Invert44(f.afView, f.afInvView);
    Invert44(f.afProj, f.afInvProj);
    Invert44(f.afViewProj, f.afInvViewProj);
    const NiPoint3& kCam = apCamera->GetWorldTranslate();
    f.afCameraPos[0] = kCam.x;
    f.afCameraPos[1] = kCam.y;
    f.afCameraPos[2] = kCam.z;
    // D3D projection: view depth z maps to (z * P22 + P32) / z, so near = -P32 / P22 and far = P32 / (1 - P22).
    f.fNear = pProj[10] != 0.0f ? -pProj[14] / pProj[10] : 0.0f;
    f.fFar = pProj[10] != 1.0f ? pProj[14] / (1.0f - pProj[10]) : 0.0f;
    if (s_bHavePrevFrame)
    {
        // The previous camera-relative frame, re-based on this camera: p_prev = p + (camera - previous camera).
        float afT[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, f.afCameraPos[0] - s_afPrevCamera[0],
                         f.afCameraPos[1] - s_afPrevCamera[1], f.afCameraPos[2] - s_afPrevCamera[2], 1};
        Mul44(afT, s_afPrevView, f.afPrevViewProj);
        Mul44(f.afPrevViewProj, s_afPrevProj, f.afPrevViewProj);
    }
    else
        memcpy(f.afPrevViewProj, f.afViewProj, sizeof(f.afViewProj));
    memcpy(s_afPrevView, f.afView, sizeof(s_afPrevView));
    memcpy(s_afPrevProj, f.afProj, sizeof(s_afPrevProj));
    memcpy(s_afPrevCamera, f.afCameraPos, sizeof(s_afPrevCamera));
    s_bHavePrevFrame = true;

    Sky* pSky = tes ? tes->GetSky() : 0;
    NiDirectionalLight* pLight = pSky ? pSky->GetLight() : 0;
    if (pLight)
    {
        // The light travels along its world direction; the sun is the other way.
        const NiPoint3& kDir = pLight->GetWorldDirection();
        f.afSunDir[0] = -kDir.x;
        f.afSunDir[1] = -kDir.y;
        f.afSunDir[2] = -kDir.z;
        Normalize3(f.afSunDir);
        f.fSunIntensity = pLight->GetDimmer();
    }
    else
    {
        f.afSunDir[0] = f.afSunDir[1] = 0.0f;
        f.afSunDir[2] = 1.0f;
        f.fSunIntensity = 0.0f;
    }
    memcpy(f.afSunDiscDir, f.afSunDir, sizeof(f.afSunDiscDir));
    if (apSun && apSun->GetSunBaseNode())
    {
        const NiPoint3& kDisc = apSun->GetSunBaseNode()->GetWorldTranslate();
        float afDisc[3] = {kDisc.x - kCam.x, kDisc.y - kCam.y, kDisc.z - kCam.z};
        if (afDisc[0] != 0.0f || afDisc[1] != 0.0f || afDisc[2] != 0.0f)
        {
            Normalize3(afDisc);
            memcpy(f.afSunDiscDir, afDisc, sizeof(afDisc));
        }
    }
    struct
    {
        float* p;
        UInt32 type;
    } akColors[6] = {{f.afSunColor, TESWeather::SUNLIGHT}, {f.afSkyUpper, TESWeather::SKY_UPPER},
                     {f.afSkyLower, TESWeather::SKY_LOWER}, {f.afHorizon, TESWeather::HORIZON},
                     {f.afAmbient, TESWeather::AMBIENT},    {f.afFog, TESWeather::FOG}};
    for (auto& c : akColors)
    {
        if (pSky)
        {
            const NiColor& k = pSky->GetSkyColor(c.type);
            c.p[0] = k.r;
            c.p[1] = k.g;
            c.p[2] = k.b;
        }
        else
            c.p[0] = c.p[1] = c.p[2] = 0.0f;
    }
    f.fFogNear = pSky ? pSky->GetFogDistances()[Sky::FOG_NEAR] : 0.0f;
    f.fFogFar = pSky ? pSky->GetFogDistances()[Sky::FOG_FAR] : 0.0f;
    f.fGameHour = pSky ? pSky->GetCurrentGameHour() : 0.0f;
    TESObjectCELL* pInterior = tes ? tes->GetInterior() : 0;
    f.bInterior = pInterior != 0;
    f.fWaterHeight = -FLT_MAX;
    if (pInterior)
        f.fWaterHeight = pInterior->GetWaterHeight();
    else if (tes)
    {
        GridCell* pGrid = tes->GetGridCell(uGridsToLoad.uValue.u >> 1, uGridsToLoad.uValue.u >> 1);
        if (pGrid && pGrid->pCell)
            f.fWaterHeight = pGrid->pCell->GetWaterHeight();
    }
    f.uiFrame++;
    rhi::g_pActiveDevice->SetFrameParams(f);
    // The replacement shaders light the next frame's world with it (one frame late, like the weather it follows;
    // SetSkyAmbientReceivers sends it with that frame's camera).
    rhi::BuildSkyAmbient(f, Clamp(iSkyAmbientBounce.uValue.i, 0, 100) / 100.0f, s_kSkyAmbient);
    s_kSkyAmbient.fStrength = SkyAmbientStrength(f.bInterior);
    s_kSkyAmbient.fContrast = Clamp(iSkyAmbientContrast.uValue.i, 0, 100) / 100.0f;
    s_bHaveSkyAmbient = true;

    // With the frame data view on, a line per second in RHI.log, to follow the values over a day.
    static UInt32 s_uiLastLog;
    UInt32 uiNow = GetTickCount();
    if (bFrameDataDebug.uValue.b && uiNow - s_uiLastLog >= 1000)
    {
        s_uiLastLog = uiNow;
        rhi::Log("FrameParams: %s | %s | %s | %s | %s", FrameDataSunText(), FrameDataDiscText(), FrameDataColorText1(),
                 FrameDataColorText2(), FrameDataMiscText());
    }
    static UInt32 s_uiLastSkyLog;
    if (iSkyAmbientDebug.uValue.i > 0 && uiNow - s_uiLastSkyLog >= 1000)
    {
        s_uiLastSkyLog = uiNow;
        rhi::Log("Sky ambient: hour %.2f %s strength %.2f bounce %.2f | %s", f.fGameHour,
                 f.bInterior ? "interior" : "exterior", s_kSkyAmbient.fStrength, s_kSkyAmbient.fGroundBounce,
                 SkyAmbientText());
    }
}

// The debug views over the back buffer, after the post stage.
static void DrawDebugViews()
{
    if (!rhi::g_pActiveDevice)
        return;
    rhi::DebugViewParams kParams;
    kParams.iPyramid = iDepthPyramidDebug.uValue.i < 0 ? 0 : iDepthPyramidDebug.uValue.i > 3 ? 3 : iDepthPyramidDebug.uValue.i;
    kParams.iPyramidLevel = iDepthPyramidLevel.uValue.i < 0 ? 0 : iDepthPyramidLevel.uValue.i;
    kParams.bFrameData = bFrameDataDebug.uValue.b;
    kParams.iSkyAmbient = iSkyAmbientDebug.uValue.i < 0 ? 0 : iSkyAmbientDebug.uValue.i > 2 ? 2 : iSkyAmbientDebug.uValue.i;
    kParams.iProbeView = 0;
#ifdef VIBLIVION_DEV_TOOLS
    // The buffer view needs probe mode: it turns it on, and off again when it turned it on (MSAA: no view).
    static bool s_bViewTurnedOn;
    int iView = Clamp(iProbeView.uValue.i, 0, devtools::kProbeViewCount - 1);
    Setting* pMsaa = SettingT<INISettingCollection>::stCollection.GetPtr("iMultiSample:Display");
    if (pMsaa && pMsaa->uValue.i > 0)
        iView = 0;
    if (iView > 0 && !rhi::g_bProbeMode)
    {
        devtools::SetProbeMode(true);
        s_bViewTurnedOn = true;
    }
    else if (iView == 0 && s_bViewTurnedOn)
    {
        devtools::SetProbeMode(false);
        s_bViewTurnedOn = false;
    }
    kParams.iProbeView = rhi::g_bProbeMode ? iView : 0;
#endif
    rhi::g_pActiveDevice->DrawDebugView(kParams);
}
#endif

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0040C830 XB1.2.1 0x821184B8 PC1.2 0x0040C800 PC1.1 0x004077A0 PC1.0 0x004078D0 XB1.0 ?.
#ifdef VIBLIVION
static const char* ReplacementStatusText()
{
    static char s_ac[384];
    const rhi::ReplacementStatus& k = rhi::g_kReplacementStatus;
    int n = snprintf(s_ac, sizeof(s_ac), "%u registered, %u built, %u kept original", k.uiRegistered, k.uiBuilt,
                     k.uiFailed);
    if (iReplaceCompare.uValue.i && k.uiPixels)
        snprintf(s_ac + n, sizeof(s_ac) - n, "\n%llu px, max diff %.6f, >1/4096 %.3f%%, >1/1024 %.3f%%, >1/256 %.3f%%",
                 (unsigned long long)k.uiPixels, k.fMaxDiff, k.auiOver[0] * 100.0 / k.uiPixels,
                 k.auiOver[1] * 100.0 / k.uiPixels, k.auiOver[2] * 100.0 / k.uiPixels);
    if (iReplaceCompare.uValue.i && k.uiPixels)
    {
        n = (int)strlen(s_ac);
        snprintf(s_ac + n, sizeof(s_ac) - n,
                 "\nshaded per screen pixel: SLS %.2f, terrain %.2f, water %.2f\nparallax %.2f, skin and hair %.2f, "
                 "vegetation %.2f",
                 k.afShaded[rhi::kReplaceSLS - 1], k.afShaded[rhi::kReplaceLand - 1],
                 k.afShaded[rhi::kReplaceWater - 1], k.afShaded[rhi::kReplaceParallax - 1],
                 k.afShaded[rhi::kReplaceSkin - 1], k.afShaded[rhi::kReplaceVegetation - 1]);
    }
    return s_ac;
}

// The water style and the current water type's wind, for the replaced water shaders (before the world draws).
static const char* WaterStyleText()
{
    static char s_ac[160];
    snprintf(s_ac, sizeof(s_ac), "wind %.1f, direction %.0f deg%s", WaterShaderHeightMap::fWindVelocity,
             WaterShaderHeightMap::fWindDirection,
             bReplaceWater.uValue.b ? "" : "\n(Replacement shaders: Water is off, the water is the original)");
    return s_ac;
}

static void SetWaterStyle()
{
    static bool s_bRegistered;
    if (!s_bRegistered)
    {
        s_bRegistered = true;
        static const char kSection[] = "Water & sky/Water";
        static const char* const kapStyle[] = {"Original", "Multi-scale", "Hex tiling"};
        overlay::AddChoice(kSection, "Style", &iWaterStyle.uValue.i, kapStyle, 3);
        overlay::AddText(kSection, WaterStyleText);
        overlay::AddInt(kSection, "Octave 2 scale", &iWaterOctave2.uValue.i, 10, 400, "%d%%");
        overlay::AddInt(kSection, "Octave 3 scale", &iWaterOctave3.uValue.i, 10, 400, "%d%%");
        overlay::AddInt(kSection, "Octave angle", &iWaterOctaveAngle.uValue.i, 0, 45, "%d deg");
        overlay::AddInt(kSection, "Variation scale", &iWaterVariationScale.uValue.i, 5, 500, "%d / 1000 tile");
        overlay::AddInt(kSection, "Variation low", &iWaterVariationLow.uValue.i, 0, 200, "%d%%");
        overlay::AddInt(kSection, "Variation high", &iWaterVariationHigh.uValue.i, 0, 300, "%d%%");
        overlay::AddInt(kSection, "Glint roughness", &iWaterRoughness.uValue.i, 1, 50, "%d / 100");
        overlay::AddInt(kSection, "Roughness per wind", &iWaterRoughnessWind.uValue.i, 0, 100, "%d / 1000");
        overlay::AddInt(kSection, "Glint strength", &iWaterGlint.uValue.i, 0, 800, "%d%%");
        static const char* const kapFoam[] = {"Off", "Soft line", "Edge", "Lace", "Lapping"};
        overlay::AddChoice(kSection, "Foam style", &iWaterFoamStyle.uValue.i, kapFoam, 5);
        overlay::AddInt(kSection, "Foam band", &iWaterFoamBand.uValue.i, 2, 60, "%d / 100 depth range");
        overlay::AddInt(kSection, "Foam strength", &iWaterFoam.uValue.i, 0, 100, "%d%%");
        overlay::AddInt(kSection, "Hex cell", &iWaterHexCell.uValue.i, 25, 400, "%d%% tile");
    }
    if (!rhi::g_pActiveDevice)
        return;
    rhi::WaterParams k = {};
    k.iStyle = iWaterStyle.uValue.i < 0 ? 0 : iWaterStyle.uValue.i > 2 ? 2 : iWaterStyle.uValue.i;
    k.fWindVelocity = WaterShaderHeightMap::fWindVelocity;
    k.fWindDirection = WaterShaderHeightMap::fWindDirection;
    SInt32 iRange = TESWaterSystem::GetDepthRange();
    k.fDepthWaterline = iRange > 0 ? 50.0f / (float)iRange : 0.4f;
    k.afTune[0] = iWaterOctave2.uValue.i * 0.01f;
    k.afTune[1] = iWaterOctave3.uValue.i * 0.01f;
    k.afTune[2] = iWaterOctaveAngle.uValue.i * 0.0174532925f;
    k.afTune[3] = iWaterVariationScale.uValue.i * 0.001f;
    k.afTune[4] = iWaterVariationLow.uValue.i * 0.01f;
    k.afTune[5] = iWaterVariationHigh.uValue.i * 0.01f;
    k.afTune[6] = iWaterRoughness.uValue.i * 0.01f;
    k.afTune[7] = iWaterRoughnessWind.uValue.i * 0.001f;
    k.afTune[8] = iWaterFoamBand.uValue.i * 0.01f;
    k.afTune[9] = iWaterFoam.uValue.i * 0.01f;
    k.afTune[10] = iWaterGlint.uValue.i * 0.01f;
    k.afTune[11] = (iWaterHexCell.uValue.i > 0 ? iWaterHexCell.uValue.i : 100) * 0.01f;
    k.iFoamStyle = iWaterFoamStyle.uValue.i < 0 ? 0 : iWaterFoamStyle.uValue.i > 4 ? 4 : iWaterFoamStyle.uValue.i;
    // The lace and lapping foam (WaterParams::afFoamTune) and the foam around objects, as tuned in game (2026-12-14):
    // cells and bubbles per normal-map tile, hole radius, opacity; crests per band, their speed (bands per second),
    // crest width, swash reach; rim width, swash speed (radians per second), drift, crest breakup.
    static const float kafFoamTune[12] = {13.0f, 31.0f, 1.02f, 0.45f, 0.8f, 0.15f, 0.27f, 0.09f, 0.11f, 0.66f, 0.0f, 0.32f};
    memcpy(k.afFoamTune, kafFoamTune, sizeof(kafFoamTune));
    k.fObjectFoam = 55.0f;   // world units along the view ray
    // Real seconds, wrapped so the shader keeps its precision (the foam jumps once every 17 minutes). They stand still
    // while the world is held (vibctl freeze world, appTimer's hold).
    static auto s_kLast = std::chrono::steady_clock::now();
    static double s_fWaterSeconds = 0.0;
    auto kNow = std::chrono::steady_clock::now();
    if (!appTimer.QHeld())
        s_fWaterSeconds += std::chrono::duration<double>(kNow - s_kLast).count();
    s_kLast = kNow;
    k.fTime = (float)fmod(s_fWaterSeconds, 1024.0);
    static rhi::WaterParams s_kLogged = {-1};
    if (k.iStyle != s_kLogged.iStyle || k.fWindVelocity != s_kLogged.fWindVelocity ||
        k.fWindDirection != s_kLogged.fWindDirection)
    {
        rhi::Log("Water style %d (wind %.1f, direction %.0f)", k.iStyle, k.fWindVelocity, k.fWindDirection);
        s_kLogged = k;
    }
    rhi::g_pActiveDevice->SetWaterParams(k);
}

// Before the world draws: which replacement classes draw this frame.
static void SetReplacementShaders()
{
    static bool s_bRegistered;
    if (!s_bRegistered)
    {
        s_bRegistered = true;
        static const char kSection[] = "Lighting/Replacement shaders";
        static const char* const kapCompare[] = {"Off", "Count differences", "Negative control (1/512)"};
        overlay::AddBool(kSection, "SLS exterior lighting", &bReplaceSLS.uValue.b);
        overlay::AddBool(kSection, "Terrain", &bReplaceLand.uValue.b);
        overlay::AddBool(kSection, "Water", &bReplaceWater.uValue.b);
        overlay::AddBool(kSection, "Parallax", &bReplaceParallax.uValue.b);
        overlay::AddBool(kSection, "Skin and hair", &bReplaceSkin.uValue.b);
        overlay::AddBool(kSection, "Vegetation", &bReplaceVegetation.uValue.b);
        overlay::AddChoice(kSection, "Comparison", &iReplaceCompare.uValue.i, kapCompare, 3);
        overlay::AddText(kSection, ReplacementStatusText);
    }
    if (!rhi::g_pActiveDevice)
        return;
    uint32_t uiMask = (bReplaceSLS.uValue.b ? 1u << (rhi::kReplaceSLS - 1) : 0) |
                      (bReplaceLand.uValue.b ? 1u << (rhi::kReplaceLand - 1) : 0) |
                      (bReplaceWater.uValue.b ? 1u << (rhi::kReplaceWater - 1) : 0) |
                      (bReplaceParallax.uValue.b ? 1u << (rhi::kReplaceParallax - 1) : 0) |
                      (bReplaceSkin.uValue.b ? 1u << (rhi::kReplaceSkin - 1) : 0) |
                      (bReplaceVegetation.uValue.b ? 1u << (rhi::kReplaceVegetation - 1) : 0);
    static uint32_t s_uiLogged = ~0u;
    static int s_iLoggedCompare = -1;
    if (uiMask != s_uiLogged || iReplaceCompare.uValue.i != s_iLoggedCompare)
    {
        rhi::Log("Replacement shaders: class mask 0x%X, comparison %d", uiMask, iReplaceCompare.uValue.i);
        s_uiLogged = uiMask;
        s_iLoggedCompare = iReplaceCompare.uValue.i;
    }
    rhi::g_pActiveDevice->SetReplacementShaders(uiMask, iReplaceCompare.uValue.i);
    static int s_iUsage = -1;
    if (s_iUsage != (int)bShaderUsageLog.uValue.b)
    {
        s_iUsage = bShaderUsageLog.uValue.b;
        rhi::g_pActiveDevice->SetShaderUsageLog(bShaderUsageLog.uValue.b);
    }
}
#endif

// ---- sun shadows ----------------------------------------------------------------------------------------------------
//
// Cascades are orthographic depth maps rendered from the sun with the engine's own culling and depth-only passes
// (render mode 5, the pass lists the actor shadows use), into R32F render targets with their own depth buffers. Only
// the depth buffers are read: the receivers compare against the hardware depth, which is linear in an orthographic
// projection (the colour the depth shaders write divides by a radius that does not follow object scale). Casters
// draw both faces (bShadowTwoSided, rhi::Device::SetTwoSidedCasters, which goes through the command stream to the
// worker): seen from the sun, a single-sided mesh such as the Imperial City's outer wall shows only its culled back.
//
// Fitting: each cascade covers a slice of the view frustum by the slice's bounding sphere, so its size does not change
// as the camera turns; the light camera's position is snapped to whole texels across the light, so the map does not
// crawl as the camera moves. Light camera axes: x = the light's travel, y and z perpendicular to it, built from the
// world y axis (never parallel to an east-west sun).

extern UInt32 g_uiAccumObjectCount;

namespace
{
struct SunCascade
{
    NiPointer<BSRenderedTexture> spTarget;
    rhi::Surface* pDepth = nullptr;
    UInt32 uiSize = 0;
    double adPos[3] = {};          // the light camera's absolute world position at its last render
    float afView[16] = {}, afProj[16] = {};  // its D3D view (rotation only: rendering is camera-relative) and projection
    float fRadius = 0.0f, fTexel = 0.0f, fRange = 0.0f, fSplitFar = 0.0f;
    UInt32 uiCasters = 0;
    uint64_t uiDrawnFrame = 0;   // the dev tools frame of its last render (vibctl casters)
    float fMs = 0.0f;               // this frame's cull and submit time (0 when the cascade was not redrawn)
    // Caching (cascades 2 and 3): the map stays valid while the light direction is the one it was drawn with and the
    // camera stays within its margin.
    bool bValid = false;
    double adCenter[3] = {};        // the sphere's centre at the last render
    float afLight[3] = {};          // the light direction it was drawn with
    UInt32 uiRedraws = 0;           // since the last log line
    float fMsSum = 0.0f;
};
SunCascade s_akSunCascade[rhi::kMaxSunCascades];
// Sun steps: the direction the cascades use stays put until the sun has turned kSunStepDeg from it, then slides to the
// new direction over kSunSlideSec; jumps over kSunSnapDeg (waiting, sleeping, fast travel) snap.
const float kSunStepDeg = 0.5f, kSunSlideSec = 0.3f, kSunSnapDeg = 5.0f;
bool s_bSunStepValid = false;
NiPoint3 s_kSunFrom, s_kSunStep;
float s_fSunSlide = 1.0f;
std::chrono::steady_clock::time_point s_tSunLast;
UInt32 s_uiSunFrame = 0, s_uiSunLogFrames = 0;

void SunShadowsInvalidate()
{
    for (int i = 0; i < rhi::kMaxSunCascades; i++)
        s_akSunCascade[i].bValid = false;
    s_bSunStepValid = false;
}

// The cascade's depth surface as the renderer holds it now: a device reset (a window or mode change) recreates the
// target's renderer data, so a pointer kept from an earlier frame can be freed memory.
static rhi::Surface* CascadeSurface(const SunCascade& c)
{
    NiDepthStencilBuffer* pDS = c.spTarget ? c.spTarget->GetRenderTargetGroup()->GetDepthStencilBuffer() : 0;
    NiDX92DBufferData* pData = pDS ? (NiDX92DBufferData*)pDS->GetRendererData() : 0;
    return pData ? pData->GetSurface() : nullptr;
}
NiPointer<NiCamera> s_spSunCamera;
NiPointer<ShadowSceneLight> s_spSunLight;   // the depth passes' light: its specular red is the depth range
int s_iSunCascades = 0;                     // cascades rendered this frame (0: receivers off)
float s_fSunStrength = 0.0f;                // daylight share of the shadow's strength
char s_acSunStatus[256] = "off (quality 0)";

const char* SunShadowStatus()
{
    return s_acSunStatus;
}

// 0 at night, rising through the sunrise window, 1 by day, falling through the sunset window (as contact shadows).
float SunDaylight(float afHour)
{
    Sky* pSky = Sky::GetInstance();
    float fRiseA = pSky->GetSunriseBegin(), fRiseB = pSky->GetSunriseEnd();
    float fSetA = pSky->GetSunsetBegin(), fSetB = pSky->GetSunsetEnd();
    if (!(afHour > fRiseA && afHour < fSetB))
        return 0.0f;
    if (afHour < fRiseB && fRiseB > fRiseA)
        return (afHour - fRiseA) / (fRiseB - fRiseA);
    if (afHour > fSetA && fSetB > fSetA)
        return (fSetB - afHour) / (fSetB - fSetA);
    return 1.0f;
}

void SunShadowsRegister()
{
    static bool s_bRegistered;
    if (s_bRegistered)
        return;
    s_bRegistered = true;
    static const char kSection[] = "Lighting/Sun shadows";
    static const char* const kapQuality[] = {"Off", "Medium (2 x 1024)", "High (3 x 2048)", "Ultra (4 x 2048, PCSS)"};
    overlay::AddChoice(kSection, "Quality", &iSunShadowQuality.uValue.i, kapQuality, 4);
    overlay::AddInt(kSection, "Distance", &iSunShadowDistance.uValue.i, 2000, 30000, "%d units");
    overlay::AddInt(kSection, "Softness", &iSunShadowSoftness.uValue.i, 0, 400, "%d%%");
    static const char* const kapDebug[] = {"Off", "Tint by cascade", "Cascade 0 map"};
    overlay::AddChoice(kSection, "Debug view", &iSunShadowDebug.uValue.i, kapDebug, 3);
    overlay::AddBool(kSection, "Two-sided casters", &bShadowTwoSided.uValue.b);
    overlay::AddText(kSection, SunShadowStatus);
#ifdef VIBLIVION_DEV_TOOLS
    // vibctl casters' answer for the crosshair reference: per cascade and point-light slot, drawn or why not.
    overlay::AddText(kSection, devtools::CasterCrosshairText);
#endif
}

void MulD44(const double* a, const double* b, double* out)
{
    double r[16];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            r[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j] + a[i * 4 + 3] * b[12 + j];
    memcpy(out, r, sizeof(r));
}
}  // namespace

// The roots the shadow passes hide, for vibctl casters (named as it reports them).
static void CasterExcludedRoots(NiAVObject* apSky, NiAVObject* apWeather, NiAVObject* apGrass, NiAVObject* apFirst,
                                NiAVObject* apBody, NiAVObject* apLandLOD)
{
    devtools::CasterExcluded("sky", apSky);
    devtools::CasterExcluded("weather", apWeather);
    devtools::CasterExcluded("water", TESWaterSystem::GetWaterRoot());
    devtools::CasterExcluded("grass", apGrass);
    devtools::CasterExcluded("first person", apFirst);
    devtools::CasterExcluded("player body (first person view)", apBody);
    devtools::CasterExcluded("distant land and LOD (LODRoot)", apLandLOD);
}

// Renders the frame's cascades before the world (exteriors by day with a quality set), or turns them off.
void Main::RenderSunShadows(NiD3DRenderer* apRenderer, NiCamera* apCamera)
{
    SunShadowsRegister();
    s_iSunCascades = 0;
    int iQ = Clamp(iSunShadowQuality.uValue.i, 0, 3);
    Sky* pSky = tes ? tes->GetSky() : 0;
    NiDirectionalLight* pLight = pSky ? pSky->GetLight() : 0;
    if (!iQ)
    {
        strcpy(s_acSunStatus, "off (quality 0)");
        SunShadowsInvalidate();
        return;
    }
    if (!rhi::g_pActiveDevice || !apCamera || !pLight)
    {
        strcpy(s_acSunStatus, "off (no device, camera or sun light)");
        SunShadowsInvalidate();
        return;
    }
    if (tes->GetInterior())
    {
        strcpy(s_acSunStatus, "off (interior)");
        SunShadowsInvalidate();
        return;
    }
    s_fSunStrength = SunDaylight(pSky->GetCurrentGameHour());
    if (s_fSunStrength <= 0.0f)
    {
        strcpy(s_acSunStatus, "off (night)");
        SunShadowsInvalidate();
        return;
    }
    if (BSShaderAccumulator::bFreezeGeometryBatch)
        return;
    static const int kaiCount[4] = {0, 2, 3, 4};
    static const UInt32 kauiSize[4] = {0, 1024, 2048, 2048};
    int n = kaiCount[iQ];
    UInt32 uiSize = kauiSize[iQ];

    // Targets: R32F colour (written by the depth shaders, shown by the debug view) and a depth buffer of its own.
    for (int i = 0; i < rhi::kMaxSunCascades; i++)
    {
        SunCascade& c = s_akSunCascade[i];
        if (i >= n || c.uiSize != uiSize)
        {
            c.spTarget = 0;
            c.pDepth = nullptr;
            c.uiSize = 0;
            c.bValid = false;
        }
        if (i < n && !c.spTarget)
        {
            c.spTarget = BSShaderManager::pTextureManager->CreateRenderedTexture(apRenderer, uiSize, uiSize, 0x72, 0, 0x100);
            c.pDepth = CascadeSurface(c);
            if (!c.pDepth)
            {
                c.spTarget = 0;
                snprintf(s_acSunStatus, sizeof(s_acSunStatus), "failed: no %ux%u cascade target", uiSize, uiSize);
                rhi::Log("Sun shadows: %s", s_acSunStatus);
                return;
            }
            c.uiSize = uiSize;
            rhi::Log("Sun shadows: cascade %d target %ux%u created", i, uiSize, uiSize);
        }
    }
    if (!s_spSunCamera)
        s_spSunCamera = new NiCamera;
    if (!s_spSunLight)
    {
        s_spSunLight = new ShadowSceneLight;
        s_spSunLight->SetLight(new NiDirectionalLight);
    }

    // Splits: a blend of logarithmic and uniform (0.8 logarithmic), from the near plane to the shadow distance.
    const NiFrustum& kCamFrustum = apCamera->GetViewFrustum();
    float fNear = kCamFrustum.m_fNear > 1.0f ? kCamFrustum.m_fNear : 1.0f;
    float fDist = (float)Clamp(iSunShadowDistance.uValue.i, 2000, 30000);
    float afSplit[rhi::kMaxSunCascades];
    for (int i = 0; i < n; i++)
    {
        float t = (float)(i + 1) / n;
        afSplit[i] = 0.8f * fNear * powf(fDist / fNear, t) + 0.2f * (fNear + (fDist - fNear) * t);
    }
    afSplit[n - 1] = fDist;
    float fTanX = (kCamFrustum.m_fRight - kCamFrustum.m_fLeft) * 0.5f, fTanY = (kCamFrustum.m_fTop - kCamFrustum.m_fBottom) * 0.5f;
    float fK2 = fTanX * fTanX + fTanY * fTanY;

    // The light direction, in steps.
    NiPoint3 kNow = pLight->GetWorldDirection();
    kNow.Unitize();
    auto tNow = std::chrono::steady_clock::now();
    float fDt = s_bSunStepValid ? std::chrono::duration<float>(tNow - s_tSunLast).count() : 0.0f;
    s_tSunLast = tNow;
    fDt = fDt < 0.1f ? fDt : 0.1f;
    float fCos = s_bSunStepValid ? kNow.Dot(s_kSunStep) : -1.0f;
    if (fCos < cosf(kSunSnapDeg * 0.017453292f))
    {
        s_kSunFrom = s_kSunStep = kNow;
        s_fSunSlide = 1.0f;
        s_bSunStepValid = true;
    }
    else if (fCos < cosf(kSunStepDeg * 0.017453292f) && s_fSunSlide >= 1.0f)
    {
        s_kSunFrom = s_kSunStep;
        s_kSunStep = kNow;
        s_fSunSlide = 0.0f;
    }
    if (s_fSunSlide < 1.0f)
        s_fSunSlide = s_fSunSlide + fDt / kSunSlideSec < 1.0f ? s_fSunSlide + fDt / kSunSlideSec : 1.0f;
    float fT = s_fSunSlide * s_fSunSlide * (3.0f - 2.0f * s_fSunSlide);
    NiPoint3 kL = s_kSunFrom * (1.0f - fT) + s_kSunStep * fT;
    kL.Unitize();
    s_uiSunFrame++;
    s_uiSunLogFrames++;
    NiPoint3 kUpRef = fabsf(kL.y) > 0.95f ? NiPoint3::UNIT_X : NiPoint3::UNIT_Y;
    const NiPoint3& kCamPos = apCamera->GetWorldTranslate();
    NiPoint3 kCamDir = apCamera->GetWorldDirection();

    // Render state for the depth passes: no sky, weather, water, grass or first person body; no fading.
    NiAVObject* pSkyRoot = pSky->GetRoot();
    bool bSkyCulled = pSkyRoot ? pSkyRoot->GetAppCulled() : true;
    if (pSkyRoot)
        pSkyRoot->SetAppCulled(true);
    NiAVObject* pWeather = Main::spWeatherRoot;
    bool bWeatherCulled = pWeather ? pWeather->GetAppCulled() : true;
    if (pWeather)
        pWeather->SetAppCulled(true);
    bool bWaterCulled = TESObjectCELL::IsNodeCulled(TESObjectCELL::CCN_WATER);
    tes->ShowCellNode(TESObjectCELL::CCN_WATER, false, 1);
    NiNode* pGrass = TESTerrainLODManager::GetGrassNode();
    bool bGrassCulled = pGrass ? pGrass->GetAppCulled() : true;
    if (pGrass)
        pGrass->SetAppCulled(true);
    NiAVObject* pFirstPerson = pPlayer ? pPlayer->Get3D(true) : 0;
    bool bFirstCulled = pFirstPerson ? pFirstPerson->GetAppCulled() : true;
    if (pFirstPerson)
        pFirstPerson->SetAppCulled(true);
    // The third person body stays in the world in first person without being drawn or animated; as the original actor
    // shadows, it casts only in third person (or vanity view).
    NiAVObject* pBody = pPlayer && !(pPlayer->Is3rdPerson() || GetVanityMode()) ? pPlayer->Get3D(false) : 0;
    bool bBodyCulled = pBody ? pBody->GetAppCulled() : true;
    if (pBody)
        pBody->SetAppCulled(true);
    // Distant land and reference LOD (LODRoot; the loaded cells hang under ObjectLODRoot): under a clear-Z node, and
    // below or around the loaded terrain, so it would stamp shadows of geometry that is not there.
    NiAVObject* pLandLOD = Main::pLandLOD;
    bool bLandLODCulled = pLandLOD ? pLandLOD->GetAppCulled() : true;
    if (pLandLOD)
        pLandLOD->SetAppCulled(true);
    if (devtools::g_bCasterArmed)
        CasterExcludedRoots(pSkyRoot, pWeather, pGrass, pFirstPerson, pBody, pLandLOD);
    bool bFade = BSFadeNode::bFadeEnabled;
    BSFadeNode::bFadeEnabled = false;
    BSFadeNode::pShadowViewCamera = apCamera;
    // The shadow scene's OnVisible culls and reorders the lights against the culling camera: from a shadow camera
    // that would leave the main pass with the wrong lights in view (lights going out as the camera turns). The
    // water pass does the same.
    ShadowSceneNode* pSunScene = BSShaderManager::GetShadowSceneNode(0);
    UInt8 ucSunLightUpdate = pSunScene ? pSunScene->bDisableLightUpdate : 0;
    if (pSunScene)
        pSunScene->bDisableLightUpdate = 1;
    UInt16 usOldMode = (UInt16)BSShaderManager::usRenderMode;
    BSShaderManager::SetRenderMode(5);
    ShadowSceneLight* pOldShadowLight = BSShaderManager::pShadowMapLight;
    BSShaderManager::pShadowMapLight = s_spSunLight;
    BSShaderManager::bSunShadowPass = true;
    if (rhi::g_pActiveDevice)
        rhi::g_pActiveDevice->SetTwoSidedCasters(bShadowTwoSided.uValue.b);
    NiPointer<BSShaderAccumulator> spAccum(BSShaderManager::GetAccumulator());
    NiPointer<NiAccumulator> spOldAccum(apRenderer->GetSorter());
    apRenderer->SetAccumulator(spAccum);

    rhi::ScopedEvent kEvent("sunshadow");
    for (int i = 0; i < n; i++)
    {
        SunCascade& c = s_akSunCascade[i];
        auto t0 = std::chrono::steady_clock::now();
        float a = i ? afSplit[i - 1] : fNear, b = afSplit[i];
        c.fSplitFar = b;
        float fR;
        double adCenter[3];
        if (i < 2)
        {
            // Redrawn every frame: the bounding sphere of the slice [a, b], centred on the view axis where it reaches
            // both rectangles' corners.
            float fC = (a + b) * (1.0f + fK2) * 0.5f;
            if (fC > b)
                fC = b;
            fR = sqrtf((b - fC) * (b - fC) + b * b * fK2);
            fR = ceilf(fR / 64.0f) * 64.0f;   // whole steps, so a small FOV change does not resize the map
            adCenter[0] = kCamPos.x + (double)kCamDir.x * fC;
            adCenter[1] = kCamPos.y + (double)kCamDir.y * fC;
            adCenter[2] = kCamPos.z + (double)kCamDir.z * fC;
        }
        else
        {
            // Cached: a sphere around the camera reaching the slice's far corners, with 8% margin, so turning never
            // invalidates it. Redrawn on a light step, when the camera leaves the margin, or every kaiEvery frames
            // (staggered, so cascades 2 and 3 never redraw in the same frame) for moving casters.
            static const UInt32 kauiEvery[4] = {1, 1, 4, 8}, kauiPhase[4] = {0, 0, 1, 3};
            float fNeed = b * sqrtf(1.0f + fK2);
            fR = ceilf(fNeed * 1.08f / 64.0f) * 64.0f;
            adCenter[0] = kCamPos.x;
            adCenter[1] = kCamPos.y;
            adCenter[2] = kCamPos.z;
            double dX = kCamPos.x - c.adCenter[0], dY = kCamPos.y - c.adCenter[1], dZ = kCamPos.z - c.adCenter[2];
            bool bRedraw = !c.bValid || c.fRadius != fR || memcmp(c.afLight, &kL.x, sizeof(c.afLight))
                || sqrt(dX * dX + dY * dY + dZ * dZ) + fNeed > c.fRadius || s_uiSunFrame % kauiEvery[i] == kauiPhase[i]
                // A held world (vibctl freeze world) redraws every frame: frames with and without a redraw differ
                // slightly, and a held frame must be the same every frame.
                || appTimer.QHeld();
            if (!bRedraw)
            {
                c.fMs = 0.0f;
                if (devtools::g_bCasterArmed)
                {
                    devtools::CasterMap kMap;
                    kMap.iIndex = i;
                    kMap.uiDrawnFrame = c.uiDrawnFrame;
                    devtools::CasterMapBegin(kMap);
                    devtools::CasterMapEnd();
                }
                continue;
            }
        }
        float fTexel = 2.0f * fR / (float)uiSize;
        float fBack = 8000.0f;            // casters toward the sun beyond the sphere
        float fRange = 2.0f * fR + fBack;
        double adPos[3] = {adCenter[0] - (double)kL.x * (fR + fBack), adCenter[1] - (double)kL.y * (fR + fBack),
                           adCenter[2] - (double)kL.z * (fR + fBack)};
        NiCamera* pCam = s_spSunCamera;
        pCam->SetTranslate(NiPoint3((float)adPos[0], (float)adPos[1], (float)adPos[2]));
        pCam->Update(0.0f, true);
        pCam->LookAtWorldPoint(NiPoint3((float)(adPos[0] + kL.x * 1000.0), (float)(adPos[1] + kL.y * 1000.0),
                                        (float)(adPos[2] + kL.z * 1000.0)), kUpRef);
        pCam->Update(0.0f, true);
        // Snap across the light to whole texels.
        NiPoint3 kRight = pCam->GetWorldRightVector(), kUp = pCam->GetWorldUpVector(), kDir = pCam->GetWorldDirection();
        double dX = adPos[0] * kRight.x + adPos[1] * kRight.y + adPos[2] * kRight.z;
        double dY = adPos[0] * kUp.x + adPos[1] * kUp.y + adPos[2] * kUp.z;
        double dZ = adPos[0] * kDir.x + adPos[1] * kDir.y + adPos[2] * kDir.z;
        dX = floor(dX / fTexel + 0.5) * fTexel;
        dY = floor(dY / fTexel + 0.5) * fTexel;
        for (int k = 0; k < 3; k++)
            adPos[k] = (&kRight.x)[k] * dX + (&kUp.x)[k] * dY + (&kDir.x)[k] * dZ;
        pCam->SetTranslate(NiPoint3((float)adPos[0], (float)adPos[1], (float)adPos[2]));
        NiFrustum kFrustum(true);
        kFrustum.m_fLeft = -fR;
        kFrustum.m_fRight = fR;
        kFrustum.m_fTop = fR;
        kFrustum.m_fBottom = -fR;
        kFrustum.m_fNear = 1.0f;
        kFrustum.m_fFar = 1.0f + fRange;
        pCam->SetViewFrustum(kFrustum);
        pCam->SetViewPort(NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f));
        pCam->Update(0.0f, true);
        ((NiLight*)s_spSunLight->GetLight())->SetSpecularColor(NiColor(fRange, 0.0f, 0.0f));

        NiColorA kSaved = NiColorA::BLACK;
        apRenderer->GetBackgroundColor(kSaved);
        apRenderer->SetBackgroundColor(NiColorA(1.0f, 1.0f, 1.0f, 1.0f));
        BSRenderedTexture::StartOffscreen(7, c.spTarget->GetRenderTargetGroup());
        apRenderer->SetBackgroundColor(kSaved);
        spAccum->StartAccumulating(pCam);
        spAccum->m_bClearZEnabled = true;
        UInt32 uiBefore = g_uiAccumObjectCount;
        c.uiDrawnFrame = devtools::GetFrame();
        if (devtools::g_bCasterArmed)
        {
            devtools::CasterMap kMap;
            kMap.iIndex = i;
            kMap.bDrawn = true;
            kMap.uiDrawnFrame = c.uiDrawnFrame;
            for (int k = 0; k < 3; k++)
            {
                kMap.afCenter[k] = (float)adCenter[k];
                kMap.afDir[k] = (&kL.x)[k];
                kMap.afRight[k] = (&kRight.x)[k];
                kMap.afUp[k] = (&kUp.x)[k];
            }
            kMap.fRadius = fR;
            kMap.fBack = fBack;
            devtools::CasterMapBegin(kMap);
        }
        NiCullingProcess kCuller(0);
        NiDrawScene(pCam, (NiAVObject*)(SceneGraph*)Main::spWorldRoot, kCuller, 0);
        if (devtools::g_bCasterArmed)
            devtools::CasterMapEnd();
        c.uiCasters = g_uiAccumObjectCount - uiBefore;
        spAccum->bDrawOnFinish = true;
        spAccum->FinishAccumulating();
        memcpy(c.afView, apRenderer->GetD3DView(), sizeof(c.afView));
        memcpy(c.afProj, apRenderer->GetD3DProj(), sizeof(c.afProj));
        BSRenderedTexture::StopOffscreen();
        memcpy(c.adPos, adPos, sizeof(adPos));
        memcpy(c.adCenter, adCenter, sizeof(adCenter));
        memcpy(c.afLight, &kL.x, sizeof(c.afLight));
        c.bValid = true;
        c.fRadius = fR;
        c.fTexel = fTexel;
        c.fRange = fRange;
        c.fMs = std::chrono::duration<float, std::milli>(std::chrono::steady_clock::now() - t0).count();
        c.uiRedraws++;
        c.fMsSum += c.fMs;
    }

    apRenderer->SetAccumulator(spOldAccum);
    if (spAccum->GetRefCount() < 2)
        spAccum->IncRefCount();
    BSShaderManager::pShadowMapLight = pOldShadowLight;
    BSShaderManager::bSunShadowPass = false;
    if (rhi::g_pActiveDevice)
        rhi::g_pActiveDevice->SetTwoSidedCasters(false);
    BSShaderManager::SetRenderMode(usOldMode);
    BSFadeNode::bFadeEnabled = bFade;
    BSFadeNode::pShadowViewCamera = nullptr;
    if (pSunScene)
        pSunScene->bDisableLightUpdate = ucSunLightUpdate;
    if (pLandLOD)
        pLandLOD->SetAppCulled(bLandLODCulled);
    if (pBody)
        pBody->SetAppCulled(bBodyCulled);
    if (pFirstPerson)
        pFirstPerson->SetAppCulled(bFirstCulled);
    if (pGrass)
        pGrass->SetAppCulled(bGrassCulled);
    if (!bWaterCulled)
        tes->ShowCellNode(TESObjectCELL::CCN_WATER, true, 1);
    if (pWeather)
        pWeather->SetAppCulled(bWeatherCulled);
    if (pSkyRoot)
        pSkyRoot->SetAppCulled(bSkyCulled);
    s_iSunCascades = n;
    if (iSunShadowDebug.uValue.i == 2 && s_akSunCascade[0].spTarget)
        SetDebugTextureToRender(s_akSunCascade[0].spTarget->GetTexture());

    int iLen = snprintf(s_acSunStatus, sizeof(s_acSunStatus), "%d x %u, daylight %.2f:", n, uiSize, s_fSunStrength);
    for (int i = 0; i < n && iLen < (int)sizeof(s_acSunStatus); i++)
        iLen += snprintf(s_acSunStatus + iLen, sizeof(s_acSunStatus) - iLen, " [%.0f: %u, %.1f ms%s]",
                         s_akSunCascade[i].fSplitFar, s_akSunCascade[i].uiCasters, s_akSunCascade[i].fMs,
                         s_akSunCascade[i].fMs > 0.0f ? "" : " cached");
    if (s_uiSunLogFrames >= 600)
    {
        // Per cascade over the last frames: how often it was redrawn and its mean cost per frame (cached frames count
        // as 0) and per redraw.
        for (int i = 0; i < n; i++)
        {
            SunCascade& c = s_akSunCascade[i];
            rhi::Log("Sun shadows: cascade %d to %.0f, radius %.0f, texel %.2f, depth range %.0f, %u casters, "
                     "redrawn %u of %u frames, %.3f ms per frame, %.2f ms per redraw",
                     i, c.fSplitFar, c.fRadius, c.fTexel, c.fRange, c.uiCasters, c.uiRedraws, s_uiSunLogFrames,
                     c.fMsSum / s_uiSunLogFrames, c.uiRedraws ? c.fMsSum / c.uiRedraws : 0.0f);
            c.uiRedraws = 0;
            c.fMsSum = 0.0f;
        }
        rhi::Log("Sun shadows: light (%.3f %.3f %.3f), daylight %.2f", kL.x, kL.y, kL.z, s_fSunStrength);
        s_uiSunLogFrames = 0;
    }
}

// Hands the cascades to the receivers for the world draw (abOn) or turns the receivers off after it.
static bool s_bSunShadowsDrawn;   // this world draw's receivers have the cascades
static rhi::SunShadowParams s_kVolumetricSun;   // this frame's cascades for the volumetric lighting (iCascades 0: none)

static void SetSunShadowReceivers(NiD3DRenderer* apRenderer, NiCamera* apCamera, bool abOn)
{
    s_bSunShadowsDrawn = false;
    if (!rhi::g_pActiveDevice)
        return;
    static bool s_bWasOn;
    rhi::SunShadowParams k = {};
    if (abOn && s_iSunCascades > 0 && apCamera)
    {
        // The world camera's view and projection as the world draw will set them.
        apRenderer->SetCameraData(apCamera);
        const float* pV = apRenderer->GetD3DView();
        const float* pP = apRenderer->GetD3DProj();
        const NiPoint3& kCamPos = apCamera->GetWorldTranslate();
        // View space -> camera-relative world: the transpose of the view's rotation.
        double adInvView[16] = {pV[0], pV[4], pV[8], 0, pV[1], pV[5], pV[9], 0, pV[2], pV[6], pV[10], 0, 0, 0, 0, 1};
        k.iCascades = s_iSunCascades;
        for (int i = 0; i < s_iSunCascades; i++)
        {
            SunCascade& c = s_akSunCascade[i];
            rhi::Surface* pNow = CascadeSurface(c);
            if (pNow != c.pDepth)
            {
                c.pDepth = pNow;   // recreated by a device reset: its contents are gone, so redraw it next frame
                c.bValid = false;
            }
            if (!pNow)
            {
                k.iCascades = i;   // no surface: receive only from the cascades before it
                break;
            }
            k.apDepth[i] = pNow;
            double adT[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, kCamPos.x - c.adPos[0], kCamPos.y - c.adPos[1],
                              kCamPos.z - c.adPos[2], 1};
            double adV[16], adP[16], adM[16];
            for (int j = 0; j < 16; j++)
            {
                adV[j] = c.afView[j];
                adP[j] = c.afProj[j];
            }
            MulD44(adInvView, adT, adM);
            MulD44(adM, adV, adM);
            MulD44(adM, adP, adM);
            for (int j = 0; j < 16; j++)
                k.aafViewToShadow[i][j] = (float)adM[j];
            k.afSplitFar[i] = c.fSplitFar;
            k.afTexelWorld[i] = c.fTexel;
            k.afDepthRange[i] = c.fRange;
        }
        k.fP00 = pP[0];
        k.fP11 = pP[5];
        k.fP20 = pP[8];
        k.fP21 = pP[9];
        k.fP22 = pP[10];
        k.fP32 = pP[14];
        k.fSoftness = Clamp(iSunShadowSoftness.uValue.i, 0, 400) / 100.0f;
        k.fFade = 0.1f;
        k.fStrength = s_fSunStrength;
        k.iPcss = iSunShadowQuality.uValue.i >= 3;
        k.iDebug = iSunShadowDebug.uValue.i == 1;
        if (pP[11] == 0.0f)
            k.iCascades = 0;  // orthographic world camera: nothing to reconstruct
    }
    s_bSunShadowsDrawn = k.iCascades > 0;
    if (abOn)
        s_kVolumetricSun = k;   // the volumetric lighting after the world draw takes the same cascades
    if (!k.iCascades && !s_bWasOn)
        return;
    s_bWasOn = k.iCascades > 0;
    rhi::g_pActiveDevice->SetSunShadows(k);
}

// ---- point-light shadows ------------------------------------------------------------------------------------------
// The nearest, brightest point lights (the player's torch first) take the atlas rows the preset gives (2/4/6); each
// row is a light's cube map, rendered by the engine (render mode 5, the sun cascades' depth passes) face by face into
// the backend's atlas (BeginPointShadowFace). Places change with hysteresis and fade in and out over 0.6 s; outdoors a
// light's shadow fades as the sun outshines it. SetLight1x2x tells the backend which row each light slot of a pass has.
namespace
{
const int kPshBudget[4] = {0, 4, 8, 12};
const int kPshFaceSize[4] = {0, 256, 512, 512};
const float kPshNear = 8.0f;
const float kPshFadeSec = 0.6f;
const float kPshHysteresis = 1.5f;
// A light whose range is out of view keeps half its rank: lights in view come first, but turning around does not
// swap the set (popping shadows).
const float kPshOutOfView = 0.5f;
const UInt32 kPshEvery = 8;   // static lights are redrawn every 8 frames (staggered by row) for doors and other movers

struct PointShadowPlace
{
    // Raw pointers, never held: a light is read only while it is in this frame's candidates (the scene's light list),
    // so a place never keeps a removed light (and its geometry list) alive.
    ShadowSceneLight* spLight = nullptr;   // null: the place is empty
    ShadowSceneLight* spNext = nullptr;    // the newcomer that takes the place once the weight reaches 0
    float fWeight = 0.0f;                  // fade in / out
    bool bLeaving = false;
    float fStrength = 0.0f;                // weight x outshine, this frame
    uint64_t uiDrawnFrame = 0;             // the dev tools frame its faces were last drawn (vibctl casters)
    bool bValid = false;                   // the faces hold this light's cube
    double adPos[3] = {};                  // where the faces were drawn from
    float fRadius = 0.0f;
    float afView[6][16] = {};
    float afProj[16] = {};
    UInt32 uiCasters = 0;
    float fMs = 0.0f;
};
PointShadowPlace s_akPshPlace[rhi::kMaxPointShadowLights];
int s_iPshRows = 0, s_iPshFace = 0;        // the atlas the backend has (as last sent)
int s_iPshActive = 0;                      // places with a light this frame (0: receivers off)
bool s_bPshSlots = false;                  // SetLight1x2x reports slots (between the receivers' on and off)
UInt32 s_uiPshFrame = 0, s_uiPshFaceDraws = 0;
std::chrono::steady_clock::time_point s_tPshLast;
bool s_bPshTimeValid = false;
NiPointer<NiCamera> s_spPshCamera;
NiPointer<ShadowSceneLight> s_spPshDepthLight;   // the depth passes' light (as the sun's: specular red = range)
NiPointer<BSRenderedTexture> s_spPshDummy;       // a small target the engine binds while the backend draws faces
char s_acPshStatus[640] = "off (quality 0)";

const char* PointShadowStatus()
{
    return s_acPshStatus;
}

void PointShadowsRegister()
{
    static bool s_bRegistered;
    if (s_bRegistered)
        return;
    s_bRegistered = true;
    static const char kSection[] = "Lighting/Point-light shadows";
    static const char* const kapQuality[] = {"Off", "Medium (4 lights, 256)", "High (8 lights, 512)",
                                             "Ultra (12 lights, 512, PCSS)"};
    overlay::AddChoice(kSection, "Quality", &iPointShadowQuality.uValue.i, kapQuality, 4);
    overlay::AddInt(kSection, "Softness", &iPointShadowSoftness.uValue.i, 0, 400, "%d%%");
    static const char* const kapDebug[] = {"Off", "Tint by light"};
    overlay::AddChoice(kSection, "Debug view", &iPointShadowDebug.uValue.i, kapDebug, 2);
    static const char* const kapLog[] = {"Off", "On"};
    overlay::AddChoice(kSection, "Light log", &iLightDebugLog.uValue.i, kapLog, 2);
    overlay::AddText(kSection, PointShadowStatus);
    // The receivers are the replacement SLS and terrain shaders (PointShadowsEnabled); the light log works without.
    bool (*pfnLighting)() = []() { return bReplaceSLS.uValue.b && bReplaceLand.uValue.b; };
    for (const void* p : {(const void*)&iPointShadowQuality.uValue.i, (const void*)&iPointShadowSoftness.uValue.i,
                          (const void*)&iPointShadowDebug.uValue.i})
        overlay::SetDependency(p, pfnLighting, "Enhanced Lighting");
}

float PshLuminance(const NiColor& c)
{
    return c.r * 0.2126f + c.g * 0.7152f + c.b * 0.0722f;
}

float PshSmoothstep(float a, float b, float x)
{
    float t = (x - a) / (b - a);
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    return t * t * (3.0f - 2.0f * t);
}

// The player's torch: a light under the player's first or third person body.
bool PshIsPlayerLight(NiLight* apLight)
{
    if (!pPlayer)
        return false;
    NiAVObject* p1 = pPlayer->Get3D(true);
    NiAVObject* p3 = pPlayer->Get3D(false);
    for (NiAVObject* p = apLight->GetParent(); p; p = p->GetParent())
        if (p == p1 || p == p3)
            return true;
    return false;
}

// The fixture that holds a light (candles, a lantern, a sconce: the reference's root BSFadeNode above the light) when
// it is small against the light's radius. Its faces hide it: its meshes sit around the flame (wax, glass, the flame
// cards, which are alpha blended and cast in render mode 5), so they would shadow everything around the light.
NiAVObject* PshFixture(NiLight* apLight, float afRadius)
{
    for (NiAVObject* p = apLight->GetParent(); p; p = p->GetParent())
        if (p->IsKindOf(&BSFadeNode::ms_RTTI))
        {
            float fBound = p->GetWorldBound().GetRadius();
            return fBound < 256.0f && fBound < afRadius * 0.5f ? p : nullptr;
        }
    return nullptr;
}

// The light's brightness for the selection and the outshine: diffuse x dimmer, gone while the engine fades it out.
float PshBrightness(ShadowSceneLight* apLight, NiLight* apNi)
{
    float fTint = apLight->fShadowLODDimmer;
    if (fTint > 1.0f)
        return 0.0f;
    return PshLuminance(apNi->GetDiffuseColor()) * apNi->GetDimmer() * fTint;
}
}  // namespace

// The receivers' half: true while the feature is on (quality, a device with the atlas, both receiver classes on).
// Also TESLight's flicker (the flame stays put while the shadows are on).
bool PointShadowsEnabled()
{
    return iPointShadowQuality.uValue.i > 0 && rhi::g_pActiveDevice && rhi::g_pActiveDevice->PointShadowAtlasFormat() &&
           bReplaceSLS.uValue.b && bReplaceLand.uValue.b;
}

// BSShaderLightingProperty::SetLight1x2x and ResetLightSlots: the atlas row of a pass's light slot (-1: none).
bool g_bPointShadowSlots;
void PointShadowsSetSlot(int aiSlot, ShadowSceneLight* apLight)
{
    if (aiSlot < 0 || aiSlot > 3 || !rhi::g_pActiveDevice)
        return;
    int iRow = -1;
    if (apLight)
        for (int i = 0; i < s_iPshRows; i++)
            if (s_akPshPlace[i].spLight == apLight && s_akPshPlace[i].fStrength > 0.0f && s_akPshPlace[i].bValid)
            {
                iRow = i;
                break;
            }
    rhi::g_pActiveDevice->SetPointShadowSlot(aiSlot, iRow);
}

static void PointShadowsOff(const char* apWhy)
{
    strcpy(s_acPshStatus, apWhy);
    s_iPshActive = 0;
    for (PointShadowPlace& k : s_akPshPlace)
        k = PointShadowPlace();
    if (s_iPshRows && rhi::g_pActiveDevice)
        rhi::g_pActiveDevice->SetPointShadowAtlas(0, 0);
    s_iPshRows = s_iPshFace = 0;
    s_spPshDummy = 0;
}

// Picks the frame's lights, fades them and renders the faces that need it, before the world draw.
// Light diagnostics (iLightDebugLog, F10 "Light log"): what the engine does with the point lights, readable from the
// log alone. Every frame: a line when the engine's view culling of a light flips, and a MISMATCH line when the
// engine's verdict disagrees with an independent sphere-against-frustum test for three frames. Every 60 frames: a
// table of all point lights. Every 30 frames: a probe of the mesh under the crosshair (its attached lights, the lights
// of its passes, and per light a ray test from the light to the hit point).
namespace {
ShadowSceneLight* s_apLdId[256];
int s_nLdId;
UInt8 s_aucLdCull[256];
UInt8 s_aucLdMismatch[256];

int LdId(ShadowSceneLight* apLight)
{
    for (int i = 0; i < s_nLdId; i++)
        if (s_apLdId[i] == apLight)
            return i;
    if (s_nLdId >= 256)
        return 255;
    s_apLdId[s_nLdId] = apLight;
    s_aucLdCull[s_nLdId] = 2;
    s_aucLdMismatch[s_nLdId] = 0;
    return s_nLdId++;
}

bool LdOwnInView(const NiFrustumPlanes& akPlanes, const NiPoint3& akCenter, float afRadius)
{
    NiBound kBound;
    kBound.m_kCenter = akCenter;
    kBound.m_fRadius = afRadius;
    for (UInt32 i = 0; i < NiFrustumPlanes::MAX_PLANES; i++)
        if (akPlanes.IsPlaneActive(i) && kBound.WhichSide(akPlanes.GetPlane(i)) == 2)
            return false;
    return true;
}

bool LdUnderPlayer(NiAVObject* apObject)
{
    if (!pPlayer)
        return false;
    NiAVObject* p1 = pPlayer->Get3D(true);
    NiAVObject* p3 = pPlayer->Get3D(false);
    for (NiAVObject* p = apObject; p; p = p->GetParent())
        if (p == p1 || p == p3)
            return true;
    return false;
}

const char* LdName(NiAVObject* apObject)
{
    return apObject && apObject->GetName() ? (const char*)apObject->GetName() : "?";
}

int LdRow(ShadowSceneLight* apLight, float* apfStrength)
{
    for (int r = 0; r < s_iPshRows; r++)
        if (s_akPshPlace[r].spLight == apLight)
        {
            *apfStrength = s_akPshPlace[r].fStrength;
            return r;
        }
    *apfStrength = 0.0f;
    return -1;
}

// The first world hit on the segment from a (the light) to b (a surface), skipping the first afSkip units at a (the
// light's own fixture) and the last 4 at b; null if the segment is clear.
NiAVObject* LdBlocker(NiAVObject* apRoot, const NiPoint3& a, const NiPoint3& b, float afSkip, float* apfAt)
{
    NiPoint3 d = b - a;
    float fLen = d.Length();
    if (fLen < afSkip + 8.0f)
        return nullptr;
    d = d * (1.0f / fLen);
    NiPick kPick;
    kPick.SetTarget(apRoot);
    kPick.SetPickType(NiPick::FIND_ALL);
    kPick.SetSortType(NiPick::SORT);
    kPick.SetIntersectType(NiPick::TRIANGLE_INTERSECT);
    kPick.SetCoordinateType(NiPick::WORLD_COORDINATES);
    kPick.SetFrontOnly(false);
    kPick.SetObserveAppCullFlag(true);
    if (!kPick.PickObjects(a, d, false))
        return nullptr;
    for (UInt32 i = 0; i < kPick.GetResults().GetSize(); i++)
    {
        NiPick::Record* pRec = kPick.GetResults().GetAt(i);
        float fAt = pRec->GetDistance();
        if (fAt > afSkip && fAt < fLen - 4.0f && !LdUnderPlayer(pRec->GetAVObject()))
        {
            *apfAt = fAt;
            return pRec->GetAVObject();
        }
    }
    return nullptr;
}

void LdProbe(NiAVObject* apRoot, NiCamera* apCamera, UInt32 auiFrame)
{
    NiPoint3 kCam = apCamera->GetWorldTranslate();
    NiPoint3 kDir = apCamera->GetWorldDirection();
    NiPick kPick;
    kPick.SetTarget(apRoot);
    kPick.SetPickType(NiPick::FIND_ALL);
    kPick.SetSortType(NiPick::SORT);
    kPick.SetIntersectType(NiPick::TRIANGLE_INTERSECT);
    kPick.SetCoordinateType(NiPick::WORLD_COORDINATES);
    kPick.SetFrontOnly(true);
    kPick.SetObserveAppCullFlag(true);
    NiPick::Record* pHit = nullptr;
    if (kPick.PickObjects(kCam, kDir, false))
        for (UInt32 i = 0; i < kPick.GetResults().GetSize() && !pHit; i++)
            if (!LdUnderPlayer(kPick.GetResults().GetAt(i)->GetAVObject()))
                pHit = kPick.GetResults().GetAt(i);
    if (!pHit)
    {
        rhi::Log("Light probe %u: nothing under the crosshair", auiFrame);
        return;
    }
    NiAVObject* pObj = pHit->GetAVObject();
    NiPoint3 kHit = pHit->GetIntersection();
    rhi::Log("Light probe %u: %s (in %s) at (%.0f %.0f %.0f), %.0f from the camera", auiFrame, LdName(pObj),
             LdName(pObj->GetParent()), kHit.x, kHit.y, kHit.z, pHit->GetDistance());
    BSShaderProperty* pProp = (BSShaderProperty*)pObj->GetProperty(NiProperty::SHADE);
    SInt32 iType = pProp ? pProp->GetShaderPropertyType() : 0;
    if (!pProp || iType < 1 || iType > 10)
    {
        rhi::Log("Light probe %u:   no lighting property (type %d)", auiFrame, (int)iType);
        return;
    }
    BSShaderLightingProperty* pLit = (BSShaderLightingProperty*)pProp;
    for (NiTListIterator kPos = pLit->kLights.GetHeadPos(); kPos;)
    {
        ShadowSceneLight* pL = pLit->kLights.GetNext(kPos);
        NiLight* pNi = pL ? (NiLight*)pL->GetLight() : nullptr;
        if (!pNi)
            continue;
        NiPoint3 kL = pNi->GetWorldTranslate();
        float fR = pNi->GetSpecularColor().r;
        float fD = (kL - kHit).Length();
        float fStrength;
        int iRow = LdRow(pL, &fStrength);
        float fAt = 0.0f;
        NiAVObject* pBlock = fD < fR ? LdBlocker(apRoot, kL, kHit, 24.0f, &fAt) : nullptr;
        char acBlock[160];
        if (fD >= fR)
            snprintf(acBlock, sizeof(acBlock), "out of range");
        else if (pBlock)
            snprintf(acBlock, sizeof(acBlock), "BLOCKED by %s (in %s) %.0f from the light", LdName(pBlock),
                     LdName(pBlock->GetParent()), fAt);
        else
            snprintf(acBlock, sizeof(acBlock), "clear");
        rhi::Log("Light probe %u:   attached L%d r%.0f, %.0f to the hit (%.2f r), %s%s, shadow row %d s%.2f, ray %s",
                 auiFrame, LdId(pL), fR, fD, fD / fR, pL->usFrustumCull == 0xFF ? "CULLED" : "in view",
                 pNi->GetAppCulled() ? " APPCULLED" : "", iRow, fStrength, acBlock);
    }
    char ac[1024];
    int n = snprintf(ac, sizeof(ac), "Light probe %u:   passes (state %d):", auiFrame, (int)pProp->iLastRenderPassState);
    for (NiTListIterator kPos = pProp->pRenderPassList.GetHeadPos(); kPos && n < (int)sizeof(ac) - 64;)
    {
        BSShaderProperty::RenderPass* pPass = pProp->pRenderPassList.GetNext(kPos);
        if (!pPass)
            continue;
        n += snprintf(ac + n, sizeof(ac) - n, " [pass 0x%X:", (unsigned)pPass->usPassEnum);
        for (int i = 0; i < pPass->ucMaxNumLights && n < (int)sizeof(ac) - 16; i++)
            n += pPass->ppSceneLights && pPass->ppSceneLights[i]
                     ? snprintf(ac + n, sizeof(ac) - n, " L%d", LdId(pPass->ppSceneLights[i]))
                     : snprintf(ac + n, sizeof(ac) - n, " -");
        n += snprintf(ac + n, sizeof(ac) - n, "]");
    }
    rhi::Log("%s", ac);
}
}  // namespace

static void LightDebug(NiAVObject* apRoot, NiCamera* apCamera)
{
    if (!iLightDebugLog.uValue.i || !apCamera || !apRoot)
        return;
    ShadowSceneNode* pScene = BSShaderManager::GetShadowSceneNode(0);
    if (!pScene)
        return;
    static UInt32 s_uiFrame;
    s_uiFrame++;
    NiFrustumPlanes kPlanes;
    kPlanes.Set(*apCamera);
    NiPoint3 kCam = apCamera->GetWorldTranslate();
    NiPoint3 kDir = apCamera->GetWorldDirection();
    bool bTable = s_uiFrame % 60 == 1;
    static char s_ac[8192];
    int n = bTable ? snprintf(s_ac, sizeof(s_ac), "Light table %u: cam (%.0f %.0f %.0f) dir (%.2f %.2f %.2f):", s_uiFrame,
                              kCam.x, kCam.y, kCam.z, kDir.x, kDir.y, kDir.z)
                   : 0;
    for (NiTListIterator kPos = pScene->lLightList.GetHeadPos(); kPos;)
    {
        ShadowSceneLight* pL = pScene->lLightList.GetNext(kPos);
        if (!pL || !pL->bPointLight || pL->bAmbientLight)
            continue;
        NiLight* pNi = pL->spLight;
        if (!pNi)
            continue;
        int id = LdId(pL);
        float fR = pNi->GetSpecularColor().r;
        NiPoint3 kL = pNi->GetWorldTranslate();
        float fD = (kL - kCam).Length();
        bool bCull = pL->usFrustumCull == 0xFF;
        bool bOwn = LdOwnInView(kPlanes, kL, fR);
        if (id < 256)
        {
            UInt8 ucPrev = s_aucLdCull[id];
            if (ucPrev != 2 && ucPrev != (UInt8)bCull)
                rhi::Log("Light cull %u: L%d %s (own test: %s), r%.0f d%.0f at (%.0f %.0f %.0f), cam (%.0f %.0f %.0f) "
                         "dir (%.2f %.2f %.2f)", s_uiFrame, id, bCull ? "in view -> CULLED" : "culled -> IN VIEW",
                         bOwn ? "in view" : "out of view", fR, fD, kL.x, kL.y, kL.z, kCam.x, kCam.y, kCam.z, kDir.x,
                         kDir.y, kDir.z);
            s_aucLdCull[id] = (UInt8)bCull;
            if (bCull == bOwn)
            {
                if (++s_aucLdMismatch[id] == 3)
                    rhi::Log("Light cull %u: MISMATCH L%d engine %s, own test %s, r%.0f d%.0f", s_uiFrame, id,
                             bCull ? "culled" : "in view", bOwn ? "in view" : "out of view", fR, fD);
            }
            else
                s_aucLdMismatch[id] = 0;
        }
        if (bTable && n < (int)sizeof(s_ac) - 200)
        {
            float fStrength;
            int iRow = LdRow(pL, &fStrength);
            n += snprintf(s_ac + n, sizeof(s_ac) - n,
                          " [L%d (%.0f %.0f %.0f) r%.0f d%.0f %s%s dim%.2f lod%.2f%s%s geoms%u row%d s%.2f]", id, kL.x,
                          kL.y, kL.z, fR, fD, bCull ? "CULLED" : "in", bCull == bOwn ? " (own differs)" : "",
                          pNi->GetDimmer(), pL->fShadowLODDimmer, pNi->GetAppCulled() ? " APPCULLED" : "",
                          pL->bCastShadow ? " CAST" : "", (unsigned)pL->lGeomList.GetSize(), iRow, fStrength);
        }
    }
    if (bTable)
        rhi::Log("%s", s_ac);
    if (s_uiFrame % 30 == 15)
        LdProbe(apRoot, apCamera, s_uiFrame);
}

void Main::RenderPointShadows(NiD3DRenderer* apRenderer, NiCamera* apCamera)
{
    PointShadowsRegister();
    if (rhi::g_pActiveDevice)
        rhi::g_pActiveDevice->SetReceiverAudit(iLightDebugLog.uValue.i != 0);
    LightDebug((NiAVObject*)(SceneGraph*)Main::spWorldRoot, apCamera);
    s_iPshActive = 0;
    int iQ = Clamp(iPointShadowQuality.uValue.i, 0, 3);
    if (!iQ)
    {
        PointShadowsOff("off (quality 0)");
        return;
    }
    if (!rhi::g_pActiveDevice || !apCamera || !tes)
    {
        PointShadowsOff("off (no device or camera)");
        return;
    }
    if (!rhi::g_pActiveDevice->PointShadowAtlasFormat())
    {
        PointShadowsOff("off (the device has no filterable depth format)");
        return;
    }
    if (!bReplaceSLS.uValue.b || !bReplaceLand.uValue.b)
    {
        PointShadowsOff("off (Enhanced Lighting is off)");
        return;
    }
    if (BSShaderAccumulator::bFreezeGeometryBatch)
        return;
    int iRows = kPshBudget[iQ], iFace = kPshFaceSize[iQ];
    if (iRows != s_iPshRows || iFace != s_iPshFace)
    {
        for (PointShadowPlace& k : s_akPshPlace)
            k.bValid = false;
        for (int i = iRows; i < rhi::kMaxPointShadowLights; i++)
            s_akPshPlace[i] = PointShadowPlace();
        rhi::g_pActiveDevice->SetPointShadowAtlas(iFace, iRows);
        s_iPshRows = iRows;
        s_iPshFace = iFace;
        rhi::Log("Point shadows: atlas %d rows of 6 x %d", iRows, iFace);
    }
    auto tNow = std::chrono::steady_clock::now();
    float fDt = s_bPshTimeValid ? std::chrono::duration<float>(tNow - s_tPshLast).count() : 0.0f;
    s_tPshLast = tNow;
    s_bPshTimeValid = true;
    fDt = fDt < 0.1f ? fDt : 0.1f;
    s_uiPshFrame++;

    // Outdoors the sun outshines the lights: daylight x the sun's brightness over the light's.
    float fSunLum = 0.0f;
    Sky* pSky = tes->GetSky();
    if (!tes->GetInterior() && pSky && pSky->GetLight())
    {
        NiLight* pSun = (NiLight*)pSky->GetLight();
        fSunLum = SunDaylight(pSky->GetCurrentGameHour()) * PshLuminance(pSun->GetDiffuseColor()) * pSun->GetDimmer();
    }

    // Candidates: the scene's point lights with a radius, ranked by brightness x radius / distance, lights in view
    // first, the player's torch before all.
    struct Candidate
    {
        ShadowSceneLight* pLight;
        float fRank;
        float fOutshine;   // 1 - smoothstep(0.2, 0.8, outshine)
    };
    Candidate akCand[64];
    int nCand = 0;
    const NiPoint3& kCamPos = apCamera->GetWorldTranslate();
    ShadowSceneNode* pScene = BSShaderManager::GetShadowSceneNode(0);
    NiTListIterator kPos = pScene ? pScene->lLightList.GetHeadPos() : 0;
    while (kPos && nCand < 64)
    {
        ShadowSceneLight* pL = pScene->lLightList.GetNext(kPos);
        if (!pL || !pL->bPointLight || pL->bAmbientLight)
            continue;
        NiLight* pNi = pL->spLight;
        if (!pNi || pNi->GetAppCulled())
            continue;   // e.g. the player's other torch light (first / third person), which the engine keeps culled
        float fRadius = pNi->GetSpecularColor().r;
        float fBright = PshBrightness(pL, pNi);
        if (!(fRadius > kPshNear * 2.0f) || !(fBright > 0.001f))
            continue;
        float fOut = 1.0f;
        if (fSunLum > 0.0f)
            fOut = 1.0f - PshSmoothstep(0.2f, 0.8f, fSunLum / fBright);
        if (!(fOut > 0.0f))
            continue;
        NiPoint3 d = pNi->GetWorldTranslate() - kCamPos;
        float fDist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        float fRank = fBright * fRadius / (fDist > 1.0f ? fDist : 1.0f);
        if (pL->usFrustumCull == 0xFF)
            fRank *= kPshOutOfView;   // its range is not in view
        if (PshIsPlayerLight(pNi))
            fRank = 1e30f;
        akCand[nCand++] = {pL, fRank, fOut};
    }
    std::sort(akCand, akCand + nCand, [](const Candidate& a, const Candidate& b) { return a.fRank > b.fRank; });
    auto Find = [&](ShadowSceneLight* p) -> const Candidate* {
        for (int i = 0; i < nCand; i++)
            if (akCand[i].pLight == p)
                return &akCand[i];
        return nullptr;
    };
    auto Placed = [&](ShadowSceneLight* p) {
        for (int i = 0; i < iRows; i++)
            if (s_akPshPlace[i].spLight == p || s_akPshPlace[i].spNext == p)
                return true;
        return false;
    };
    int nWant = nCand < iRows ? nCand : iRows;
    // The best wanted light without a place, if any.
    auto BestUnplaced = [&]() -> const Candidate* {
        for (int i = 0; i < nWant; i++)
            if (!Placed(akCand[i].pLight))
                return &akCand[i];
        return nullptr;
    };
    for (int r = 0; r < iRows; r++)
    {
        PointShadowPlace& k = s_akPshPlace[r];
        if (!k.spLight)
        {
            if (const Candidate* c = BestUnplaced())
            {
                k = PointShadowPlace();
                k.spLight = c->pLight;
            }
            continue;
        }
        const Candidate* pMine = Find(k.spLight);
        if (k.bLeaving)
        {
            if (pMine && !k.spNext)
                k.bLeaving = false;   // wanted again before a newcomer arrived
            continue;
        }
        const Candidate* pBest = BestUnplaced();
        if (!pMine || (pBest && pBest->fRank > pMine->fRank * kPshHysteresis))
        {
            k.bLeaving = true;
            k.spNext = pBest ? pBest->pLight : nullptr;
        }
    }
    // Fades; a leaving light hands its place over at weight 0.
    float fStep = fDt / kPshFadeSec;
    for (int r = 0; r < iRows; r++)
    {
        PointShadowPlace& k = s_akPshPlace[r];
        if (!k.spLight)
            continue;
        if (k.bLeaving)
        {
            k.fWeight -= fStep;
            if (k.fWeight <= 0.0f)
            {
                ShadowSceneLight* spNext = k.spNext;
                k = PointShadowPlace();
                if (spNext && Find(spNext))
                    k.spLight = spNext;
            }
        }
        else
            k.fWeight = k.fWeight + fStep < 1.0f ? k.fWeight + fStep : 1.0f;
        const Candidate* c = k.spLight ? Find(k.spLight) : nullptr;
        k.fStrength = k.spLight ? k.fWeight * (c ? c->fOutshine : 0.0f) : 0.0f;
        if (k.spLight && !c && k.bLeaving)
            k.fStrength = k.fWeight;   // no longer a candidate (gone, out of range): fade from where it was
    }

    // Faces: redrawn when new, moved or resized, every frame while an actor is in range, else every kPshEvery frames.
    NiPoint3 akActor[64];
    int nActors = 0;
    // The player's body casts only in third person (or vanity view): in first person it does not force redraws.
    if (pPlayer && pPlayer->Get3D(false) && (pPlayer->Is3rdPerson() || GetVanityMode()))
        akActor[nActors++] = pPlayer->Get3D(false)->GetWorldTranslate();
    for (BSSimpleList<TESObjectREFR*>* pIter = g_processManager.GetActorsCloseToPlayer(); pIter && nActors < 64;
         pIter = pIter->m_pkNext)
    {
        Actor* pActor = (Actor*)pIter->m_item;
        if (pActor && pActor->Get3D())
            akActor[nActors++] = pActor->Get3D()->GetWorldTranslate();
    }
    bool bAny = false;
    bool abRedraw[rhi::kMaxPointShadowLights] = {};
    for (int r = 0; r < iRows; r++)
    {
        PointShadowPlace& k = s_akPshPlace[r];
        k.fMs = 0.0f;
        if (!k.spLight || !(k.fStrength > 0.0f))
            continue;
        s_iPshActive = r + 1;
        if (!Find(k.spLight))
            continue;   // gone from the light list (fading out from its last faces): never read
        NiLight* pNi = k.spLight->spLight;
        if (!pNi)
            continue;
        NiPoint3 p = pNi->GetWorldTranslate();
        float fRadius = pNi->GetSpecularColor().r;
        double dX = p.x - k.adPos[0], dY = p.y - k.adPos[1], dZ = p.z - k.adPos[2];
        bool bRedraw = !k.bValid || dX * dX + dY * dY + dZ * dZ > 0.25 || fabsf(fRadius - k.fRadius) > 1.0f ||
                       (s_uiPshFrame + (UInt32)r) % kPshEvery == 0 || appTimer.QHeld();  // as the sun's cascades
        for (int a = 0; a < nActors && !bRedraw; a++)
        {
            NiPoint3 d = akActor[a] - p;
            float fReach = fRadius + 128.0f;   // the actor's bound
            bRedraw = d.x * d.x + d.y * d.y + d.z * d.z < fReach * fReach;
        }
        abRedraw[r] = bRedraw;
        bAny |= bRedraw;
        if (!bRedraw && devtools::g_bCasterArmed)
        {
            devtools::CasterMap kMap;
            kMap.iKind = 1;
            kMap.iIndex = r;
            kMap.uiDrawnFrame = k.uiDrawnFrame;
            kMap.afLight[0] = p.x, kMap.afLight[1] = p.y, kMap.afLight[2] = p.z;
            kMap.fRange = fRadius;
            kMap.pLight = pNi;
            devtools::CasterMapBegin(kMap);
            devtools::CasterMapEnd();
        }
    }
    s_uiPshFaceDraws = 0;
    if (bAny)
    {
        if (!s_spPshCamera)
            s_spPshCamera = new NiCamera;
        if (!s_spPshDepthLight)
        {
            s_spPshDepthLight = new ShadowSceneLight;
            s_spPshDepthLight->SetLight(new NiDirectionalLight);
        }
        if (!s_spPshDummy)
            s_spPshDummy = BSShaderManager::pTextureManager->CreateRenderedTexture(apRenderer, 32, 32, 0x72, 0, 0x100);
        if (!s_spPshDummy)
        {
            PointShadowsOff("failed: no dummy target");
            return;
        }
        // Render state for the depth passes, as the sun cascades: no sky, weather, water, grass, LOD or first person
        // body; no fading.
        NiAVObject* pSkyRoot = pSky ? pSky->GetRoot() : 0;
        bool bSkyCulled = pSkyRoot ? pSkyRoot->GetAppCulled() : true;
        if (pSkyRoot)
            pSkyRoot->SetAppCulled(true);
        NiAVObject* pWeather = Main::spWeatherRoot;
        bool bWeatherCulled = pWeather ? pWeather->GetAppCulled() : true;
        if (pWeather)
            pWeather->SetAppCulled(true);
        bool bWaterCulled = TESObjectCELL::IsNodeCulled(TESObjectCELL::CCN_WATER);
        tes->ShowCellNode(TESObjectCELL::CCN_WATER, false, 1);
        NiNode* pGrass = TESTerrainLODManager::GetGrassNode();
        bool bGrassCulled = pGrass ? pGrass->GetAppCulled() : true;
        if (pGrass)
            pGrass->SetAppCulled(true);
        NiAVObject* pFirstPerson = pPlayer ? pPlayer->Get3D(true) : 0;
        bool bFirstCulled = pFirstPerson ? pFirstPerson->GetAppCulled() : true;
        if (pFirstPerson)
            pFirstPerson->SetAppCulled(true);
        // The third person body casts only in third person (as the actor shadows), also from its own torch: the torch
        // item itself (under the torch bone, around the flame) is hidden in those faces, so it does not black them out.
        NiAVObject* pBody = pPlayer ? pPlayer->Get3D(false) : 0;
        BipedAnim* pBodyBiped = pPlayer ? pPlayer->GetBiped(false) : 0;
        NiNode* pTorchBone = pBodyBiped ? pBodyBiped->GetParentBone(BIPED_BONE_TORCH) : 0;
        bool bTorchCulled = pTorchBone ? pTorchBone->GetAppCulled() : true;
        bool bBodyCulled = pBody ? pBody->GetAppCulled() : true;
        bool bBodyHidden = pPlayer && !(pPlayer->Is3rdPerson() || GetVanityMode());
        NiAVObject* pLandLOD = Main::pLandLOD;
        bool bLandLODCulled = pLandLOD ? pLandLOD->GetAppCulled() : true;
        if (pLandLOD)
            pLandLOD->SetAppCulled(true);
        if (devtools::g_bCasterArmed)
            CasterExcludedRoots(pSkyRoot, pWeather, pGrass, pFirstPerson, bBodyHidden ? pBody : nullptr, pLandLOD);
        bool bFade = BSFadeNode::bFadeEnabled;
        BSFadeNode::bFadeEnabled = false;
        BSFadeNode::pShadowViewCamera = apCamera;
        // As the sun cascades: the faces must not cull or reorder the scene's lights against their own cameras.
        UInt8 ucLightUpdate = pScene ? pScene->bDisableLightUpdate : 0;
        if (pScene)
            pScene->bDisableLightUpdate = 1;
        UInt16 usOldMode = (UInt16)BSShaderManager::usRenderMode;
        BSShaderManager::SetRenderMode(5);
        ShadowSceneLight* pOldShadowLight = BSShaderManager::pShadowMapLight;
        BSShaderManager::pShadowMapLight = s_spPshDepthLight;
        BSShaderManager::bSunShadowPass = true;
        if (rhi::g_pActiveDevice)
        rhi::g_pActiveDevice->SetTwoSidedCasters(bShadowTwoSided.uValue.b);
        NiPointer<BSShaderAccumulator> spAccum(BSShaderManager::GetAccumulator());
        NiPointer<NiAccumulator> spOldAccum(apRenderer->GetSorter());
        apRenderer->SetAccumulator(spAccum);
        rhi::ScopedEvent kEvent("pointshadow");

        // Faces along +X, -X, +Y, -Y, +Z, -Z (world), a little over 90 degrees so the border overlaps the neighbours.
        static const NiPoint3 kaDir[6] = {NiPoint3(1, 0, 0), NiPoint3(-1, 0, 0), NiPoint3(0, 1, 0),
                                          NiPoint3(0, -1, 0), NiPoint3(0, 0, 1), NiPoint3(0, 0, -1)};
        static const NiPoint3 kaUp[6] = {NiPoint3(0, 0, 1), NiPoint3(0, 0, 1), NiPoint3(0, 0, 1),
                                         NiPoint3(0, 0, 1), NiPoint3(0, 1, 0), NiPoint3(0, 1, 0)};
        float fTan = (float)iFace / (float)(iFace - 2 * rhi::kPointShadowBorder);
        for (int r = 0; r < iRows; r++)
        {
            if (!abRedraw[r])
                continue;
            PointShadowPlace& k = s_akPshPlace[r];
            NiLight* pNi = k.spLight->spLight;
            auto t0 = std::chrono::steady_clock::now();
            NiPoint3 p = pNi->GetWorldTranslate();
            float fRadius = pNi->GetSpecularColor().r;
            bool bOwnTorch = PshIsPlayerLight(pNi);
            if (pBody)
                pBody->SetAppCulled(bBodyCulled || bBodyHidden);
            if (pTorchBone)
                pTorchBone->SetAppCulled(bTorchCulled || bOwnTorch);
            NiAVObject* pFixture = bOwnTorch ? nullptr : PshFixture(pNi, fRadius);
            bool bFixtureCulled = pFixture ? pFixture->GetAppCulled() : true;
            if (pFixture)
                pFixture->SetAppCulled(true);
            ((NiLight*)s_spPshDepthLight->GetLight())->SetSpecularColor(NiColor(fRadius, 0.0f, 0.0f));
            NiCamera* pCam = s_spPshCamera;
            NiFrustum kFrustum(false);
            kFrustum.m_fLeft = -fTan;
            kFrustum.m_fRight = fTan;
            kFrustum.m_fTop = fTan;
            kFrustum.m_fBottom = -fTan;
            kFrustum.m_fNear = kPshNear;
            kFrustum.m_fFar = fRadius;
            k.uiCasters = 0;
            k.uiDrawnFrame = devtools::GetFrame();
            if (devtools::g_bCasterArmed)
            {
                devtools::CasterMap kMap;
                kMap.iKind = 1;
                kMap.iIndex = r;
                kMap.bDrawn = true;
                kMap.uiDrawnFrame = k.uiDrawnFrame;
                kMap.afLight[0] = p.x, kMap.afLight[1] = p.y, kMap.afLight[2] = p.z;
                kMap.fRange = fRadius;
                kMap.pLight = pNi;
                devtools::CasterMapBegin(kMap);
            }
            for (int f = 0; f < 6; f++)
            {
                pCam->SetTranslate(p);
                pCam->Update(0.0f, true);
                pCam->LookAtWorldPoint(p + kaDir[f] * 1000.0f, kaUp[f]);
                pCam->SetViewFrustum(kFrustum);
                pCam->SetViewPort(NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f));
                pCam->Update(0.0f, true);
                BSRenderedTexture::StartOffscreen(7, s_spPshDummy->GetRenderTargetGroup());
                rhi::g_pActiveDevice->BeginPointShadowFace(r, f, true);
                spAccum->StartAccumulating(pCam);
                spAccum->m_bClearZEnabled = true;
                UInt32 uiBefore = g_uiAccumObjectCount;
                NiCullingProcess kCuller(0);
                NiDrawScene(pCam, (NiAVObject*)(SceneGraph*)Main::spWorldRoot, kCuller, 0);
                k.uiCasters += g_uiAccumObjectCount - uiBefore;
                spAccum->bDrawOnFinish = true;
                spAccum->FinishAccumulating();
                memcpy(k.afView[f], apRenderer->GetD3DView(), sizeof(k.afView[f]));
                memcpy(k.afProj, apRenderer->GetD3DProj(), sizeof(k.afProj));
                rhi::g_pActiveDevice->EndPointShadowFace();
                BSRenderedTexture::StopOffscreen();
                s_uiPshFaceDraws++;
            }
            if (devtools::g_bCasterArmed)
                devtools::CasterMapEnd();
            if (pFixture)
                pFixture->SetAppCulled(bFixtureCulled);
            k.adPos[0] = p.x;
            k.adPos[1] = p.y;
            k.adPos[2] = p.z;
            k.fRadius = fRadius;
            k.bValid = true;
            k.fMs = std::chrono::duration<float, std::milli>(std::chrono::steady_clock::now() - t0).count();
        }

        apRenderer->SetAccumulator(spOldAccum);
        if (spAccum->GetRefCount() < 2)
            spAccum->IncRefCount();
        BSShaderManager::pShadowMapLight = pOldShadowLight;
        BSShaderManager::bSunShadowPass = false;
        if (rhi::g_pActiveDevice)
        rhi::g_pActiveDevice->SetTwoSidedCasters(false);
        BSShaderManager::SetRenderMode(usOldMode);
        BSFadeNode::bFadeEnabled = bFade;
        BSFadeNode::pShadowViewCamera = nullptr;
        if (pScene)
            pScene->bDisableLightUpdate = ucLightUpdate;
        if (pLandLOD)
            pLandLOD->SetAppCulled(bLandLODCulled);
        if (pBody)
            pBody->SetAppCulled(bBodyCulled);
        if (pTorchBone)
            pTorchBone->SetAppCulled(bTorchCulled);
        if (pFirstPerson)
            pFirstPerson->SetAppCulled(bFirstCulled);
        if (pGrass)
            pGrass->SetAppCulled(bGrassCulled);
        if (!bWaterCulled)
            tes->ShowCellNode(TESObjectCELL::CCN_WATER, true, 1);
        if (pWeather)
            pWeather->SetAppCulled(bWeatherCulled);
        if (pSkyRoot)
            pSkyRoot->SetAppCulled(bSkyCulled);
    }

    int nLit = 0;
    int iLen = snprintf(s_acPshStatus, sizeof(s_acPshStatus), "%d rows x %d, %u faces drawn:", iRows, iFace,
                        s_uiPshFaceDraws);
    for (int r = 0; r < iRows && iLen < (int)sizeof(s_acPshStatus); r++)
    {
        PointShadowPlace& k = s_akPshPlace[r];
        if (!k.spLight)
            continue;
        nLit++;
        iLen += snprintf(s_acPshStatus + iLen, sizeof(s_acPshStatus) - iLen, " [%.0f, %.2f, %u, %.1f ms]", k.fRadius,
                         k.fStrength, k.uiCasters, k.fMs);
    }
    if (!nLit && iLen < (int)sizeof(s_acPshStatus))
        snprintf(s_acPshStatus + iLen, sizeof(s_acPshStatus) - iLen, " no lights%s", fSunLum > 0.0f ? " (outshone)" : "");
    static UInt32 s_uiLogFrames;
    if (++s_uiLogFrames >= 600)
    {
        rhi::Log("Point shadows: %s", s_acPshStatus);
        s_uiLogFrames = 0;
    }
}

// Hands the lights to the receivers for the world draw (abOn) or turns the receivers off after it.
static void SetPointShadowReceivers(NiD3DRenderer* apRenderer, NiCamera* apCamera, bool abOn)
{
    g_bPointShadowSlots = false;
    if (!rhi::g_pActiveDevice)
        return;
    static bool s_bWasOn;
    rhi::PointShadowParams k = {};
    if (abOn && s_iPshActive > 0 && apCamera)
    {
        apRenderer->SetCameraData(apCamera);
        const float* pV = apRenderer->GetD3DView();
        const float* pP = apRenderer->GetD3DProj();
        const NiPoint3& kCamPos = apCamera->GetWorldTranslate();
        double adInvView[16] = {pV[0], pV[4], pV[8], 0, pV[1], pV[5], pV[9], 0, pV[2], pV[6], pV[10], 0, 0, 0, 0, 1};
        for (int i = 0; i < 3; i++)
        {
            k.afViewToWorld[i][0] = pV[i * 4 + 0];
            k.afViewToWorld[i][1] = pV[i * 4 + 1];
            k.afViewToWorld[i][2] = pV[i * 4 + 2];
        }
        k.iLights = s_iPshActive;
        k.iFaceSize = s_iPshFace;
        k.iRows = s_iPshRows;
        float fTan = (float)s_iPshFace / (float)(s_iPshFace - 2 * rhi::kPointShadowBorder);
        for (int r = 0; r < s_iPshActive; r++)
        {
            const PointShadowPlace& c = s_akPshPlace[r];
            rhi::PointShadowLight& l = k.akLight[r];
            if (!c.spLight || !c.bValid || !(c.fStrength > 0.0f))
                continue;   // strength 0: the receivers skip the row
            double d[3] = {c.adPos[0] - kCamPos.x, c.adPos[1] - kCamPos.y, c.adPos[2] - kCamPos.z};
            for (int j = 0; j < 3; j++)
                l.afPosView[j] = (float)(d[0] * pV[j] + d[1] * pV[4 + j] + d[2] * pV[8 + j]);
            l.fRadius = c.fRadius;
            l.fP22 = c.afProj[10];
            l.fP32 = c.afProj[14];
            l.fTanHalf = fTan;
            l.fStrength = c.fStrength;
            double adT[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, kCamPos.x - c.adPos[0], kCamPos.y - c.adPos[1],
                              kCamPos.z - c.adPos[2], 1};
            double adM0[16];
            MulD44(adInvView, adT, adM0);
            for (int f = 0; f < 6; f++)
            {
                double adV[16], adP[16], adM[16];
                for (int j = 0; j < 16; j++)
                {
                    adV[j] = c.afView[f][j];
                    adP[j] = c.afProj[j];
                }
                MulD44(adM0, adV, adM);
                MulD44(adM, adP, adM);
                for (int j = 0; j < 16; j++)
                    l.aafViewToFace[f][j] = (float)adM[j];
            }
        }
        k.fP00 = pP[0];
        k.fP11 = pP[5];
        k.fP20 = pP[8];
        k.fP21 = pP[9];
        k.fP22 = pP[10];
        k.fP32 = pP[14];
        k.fSoftness = Clamp(iPointShadowSoftness.uValue.i, 0, 400) / 100.0f;
        k.iPcss = iPointShadowQuality.uValue.i >= 3;
        k.iDebug = iPointShadowDebug.uValue.i == 1;
        if (pP[11] == 0.0f)
            k.iLights = 0;   // orthographic world camera: nothing to reconstruct
    }
    g_bPointShadowSlots = k.iLights > 0;
    if (!k.iLights && !s_bWasOn)
        return;
    s_bWasOn = k.iLights > 0;
    rhi::g_pActiveDevice->SetPointShadows(k);
    if (!k.iLights)
        for (int i = 0; i < 4; i++)
            rhi::g_pActiveDevice->SetPointShadowSlot(i, -1);
}

static const char* s_pVolumetricOff = "off (quality 0)";

static const char* VolumetricStatus()
{
    if (s_pVolumetricOff)
        return s_pVolumetricOff;
    return rhi::g_pVolumetricStatus;
}

static const char* s_pReflectionOff = "off (intensity 0)";
static const char* ReflectionStatus()
{
    if (s_pReflectionOff)
        return s_pReflectionOff;
    return rhi::g_pReflectionStatus;
}

// Screen-space reflections: the request the first reflective water draw sends (WaterShader::SendScreenSpaceReflections),
// set up before the world draw. The reflected scene is the opaque scene before the occlusion, contact shadows and fog.
static void RequestReflections(NiCamera* apCamera)
{
    static bool s_bRegistered;
    if (!s_bRegistered)
    {
        s_bRegistered = true;
        static const char kSection[] = "Water & sky/Reflections (water)";
        overlay::AddInt(kSection, "Intensity", &iSSR.uValue.i, 0, 300, "%d%%");
        overlay::AddInt(kSection, "Quality", &iSSRQuality.uValue.i, 1, 3, "%d");
        overlay::AddInt(kSection, "Debug view", &iSSRDebug.uValue.i, 0, 3, "%d");
        overlay::AddText(kSection, ReflectionStatus);
    }
    WaterSSRRequest& r = g_kWaterSSR;
    r.bOn = ReflectionsWanted() && apCamera;
    r.bSent = false;
    r.pStatus = "idle (no reflective water drawn)";
    r.fIntensity = Clamp(iSSR.uValue.i, 0, 300) / 100.0f;
    r.iQuality = Clamp(iSSRQuality.uValue.i, 1, 3);
    r.iDebug = Clamp(iSSRDebug.uValue.i, 0, 3);
    r.fCameraZ = apCamera ? apCamera->GetWorldTranslate().z : 0.0f;
    r.bComposite = false;
    TESObjectCELL* pInterior = tes ? tes->GetInterior() : 0;
    r.bInteriorWater = pInterior && pInterior->GetWaterHeight() > -1e30f;
    r.fInteriorWaterZ = pInterior ? pInterior->GetWaterHeight() : 0.0f;
}

// After the world draw: what the overlay shows when nothing was sent.
static void FinishReflections()
{
    g_kWaterSSR.bOn = false;
    s_pReflectionOff = !ReflectionsWanted() ? "off (intensity 0)" : g_kWaterSSR.pStatus;
}

// Interior water: its hits blended over the water pixels, after the occlusion and contact shadows and before the fog
// (the water and its reflection are fogged alike).
static void CompositeReflections()
{
    if (!g_kWaterSSR.bComposite || !rhi::g_pActiveDevice)
        return;
    g_kWaterSSR.bComposite = false;
    rhi::ReflectionParams k = {};
    k.iMode = rhi::kReflectComposite;
    k.fIntensity = g_kWaterSSR.fIntensity;
    k.iDebug = g_kWaterSSR.iDebug;
    rhi::g_pActiveDevice->ApplyReflections(k);
}

static const char* s_pSunShaftOff = "off (intensity 0)";
static const char* SunShaftStatus()
{
    if (s_pSunShaftOff)
        return s_pSunShaftOff;
    return rhi::g_pSunShaftStatus;
}

// Screen-space sun shafts after height fog or the volume (so occlusion does not darken them), before the first-person
// view. The backend projects the sun and records nothing while it is off the screen or below the horizon.
static void ApplySunShafts(NiD3DRenderer* apRenderer, bool abVolumetric)
{
    static bool s_bRegistered;
    if (!s_bRegistered)
    {
        s_bRegistered = true;
        static const char kSection[] = "Water & sky/Sun shafts";
        overlay::AddInt(kSection, "Intensity", &iSunShafts.uValue.i, 0, 300, "%d%%");
        overlay::AddInt(kSection, "Length", &iSunShaftLength.uValue.i, 10, 100, "%d%%");
        overlay::AddInt(kSection, "Samples per pass", &iSunShaftSamples.uValue.i, 4, 32, "%d");
        overlay::AddInt(kSection, "Debug view", &iSunShaftDebug.uValue.i, 0, 1, "%d");
        overlay::AddText(kSection, SunShaftStatus);
    }
    const rhi::FrameParams& f = s_kFrameParams;
    s_pSunShaftOff = nullptr;
    if (iSunShafts.uValue.i <= 0)
        s_pSunShaftOff = "off (intensity 0)";
    else if (abVolumetric)
        s_pSunShaftOff = "off (replaced by volumetric lighting)";
    else if (f.bInterior)
        s_pSunShaftOff = "off (interior)";
    if (s_pSunShaftOff || !rhi::g_pActiveDevice || apRenderer->GetD3DProj()[11] == 0.0f)
        return;
    rhi::SunShaftParams k;
    k.fIntensity = Clamp(iSunShafts.uValue.i, 0, 300) / 100.0f;
    k.fLength = Clamp(iSunShaftLength.uValue.i, 10, 100) / 100.0f;
    k.iSamples = Clamp(iSunShaftSamples.uValue.i, 4, 32);
    k.iDebug = iSunShaftDebug.uValue.i == 1;
    rhi::g_pActiveDevice->ApplySunShafts(k);
}

// Volumetric lighting after the world draw, at the height fog point, in exteriors with the weather's fog and in
// interiors; the medium is a quarter of the height fog's layer plus a haze that follows the hour (exteriors), or a
// thin haze alone (interiors).
// True while the volume ran this frame: the screen-space sun shafts stay off.
static bool s_bVolumetricRunning;

// Returns whether the volume runs this frame (then height fog's analytic pass and the screen-space sun shafts stay off).
static bool ApplyVolumetric(NiD3DRenderer* apRenderer)
{
    static bool s_bRegistered;
    if (!s_bRegistered)
    {
        s_bRegistered = true;
        static const char kSection[] = "Water & sky/Volumetric lighting";
        overlay::AddInt(kSection, "Quality", &iVolumetricQuality.uValue.i, 0, 3, "%d");
        overlay::AddInt(kSection, "Density", &iVolumetricDensity.uValue.i, 0, 400, "%d%%");
        overlay::AddInt(kSection, "Scattering", &iVolumetricScattering.uValue.i, 0, 400, "%d%%");
        overlay::AddInt(kSection, "Anisotropy", &iVolumetricAnisotropy.uValue.i, 0, 95, "%d / 100");
        overlay::AddInt(kSection, "Local lights (Ultra)", &iVolumetricLocalLights.uValue.i, 0, 400, "%d%%");
        overlay::AddBool(kSection, "Temporal history", &bVolumetricTemporal.uValue.b);
        overlay::AddInt(kSection, "Debug view", &iVolumetricDebug.uValue.i, 0, 2, "%d");
        overlay::AddInt(kSection, "Debug slice", &iVolumetricDebugSlice.uValue.i, 0, 63, "%d");
        overlay::AddText(kSection, VolumetricStatus);
    }
    const rhi::FrameParams& f = s_kFrameParams;
    rhi::SunShadowParams kSun = s_kVolumetricSun;
    s_kVolumetricSun.iCascades = 0;   // the next frame's world draw sets it again
    s_pVolumetricOff = nullptr;
    bool bWater = f.fWaterHeight > -1e30f;
    if (iVolumetricQuality.uValue.i <= 0)
        s_pVolumetricOff = "off (quality 0)";
    else if (!f.bInterior && bWater && f.afCameraPos[2] < f.fWaterHeight)
        s_pVolumetricOff = "off (under water)";
    else if (!f.bInterior && f.fFogFar <= f.fFogNear)
        s_pVolumetricOff = "off (no weather fog)";
    if (s_pVolumetricOff || !rhi::g_pActiveDevice || apRenderer->GetD3DProj()[11] == 0.0f)
        return false;
    // The backend's last status: when it failed or skipped the volume, the analytic height fog stays the fallback.
    const char* pStatus = rhi::g_pVolumetricStatus;
    bool bBackendOk = !pStatus || (strncmp(pStatus, "failed", 6) != 0 && strncmp(pStatus, "skipped", 7) != 0);
    Sky* pSky = Sky::GetInstance();
    const TESWeather* pCur = pSky->GetCurrentWeather();
    float fPct = pSky->GetCurrentWeatherPct();
    fPct = fPct < 0.0f ? 0.0f : (fPct > 1.0f ? 1.0f : fPct);
    float fWeather = HeightFogWeather(pCur) * fPct
                     + HeightFogWeather(pSky->GetLastWeather() ? pSky->GetLastWeather() : pCur) * (1.0f - fPct);
    float fDensity = Clamp(iVolumetricDensity.uValue.i, 0, 400) / 100.0f;
    rhi::VolumetricParams k = {};
    k.iQuality = Clamp(iVolumetricQuality.uValue.i, 1, 3);
    k.kSun = kSun;
    bool bFog = f.fFogFar > f.fFogNear;
    k.fFar = !bFog ? 8000.0f : (f.fFogFar * 0.5f < 30000.0f ? f.fFogFar * 0.5f : 30000.0f);
    if (f.bInterior && k.fFar > 8000.0f)
        k.fFar = 8000.0f;
    // A quarter of the height fog's layer at the same percent, and a haze that is thickest at dawn (the height fog's
    // hour factor: 1 at dawn, 0.25 by day) and fades with distance in the backend (at most 38% at dawn, 11% by day):
    // the volume adds light shafts, not more fog where the game's own fog is the distant haze.
    float fHour = HeightFogHourFactor(f.fGameHour);
    k.fExtinction = fDensity * 3.912f * 3.0f / f.fFogFar * fHour * fWeather;
    k.fFalloff = 1.0f / (float)Clamp(iHeightFogFalloff.uValue.i, 100, 10000);
    k.fBaseHeight = (bWater ? f.fWaterHeight : 0.0f) + (float)Clamp(iHeightFogBase.uValue.i, -5000, 5000);
    k.fSkyShare = f.bInterior ? 0.0f : Clamp(iHeightFogSky.uValue.i, 0, 100) / 100.0f;
    k.fHaze = fDensity * 6.0e-5f * fHour * fWeather;
    // The air's light. Exteriors: the fog colour split by the ratio of the flat ambient to the sunlight, the ambient
    // share in the sky ambient's colour (its SH's mean, luminance 1). Interiors: the cell's ambient, no sun, a thin
    // haze and no layer.
    auto Luma = [](const float* c) { return 0.2126f * c[0] + 0.7152f * c[1] + 0.0722f * c[2]; };
    if (f.bInterior)
    {
        k.kSun.iCascades = 0;
        k.fSunShare = 0.0f;
        k.fExtinction = 0.0f;
        k.fHaze = fDensity * 6.0e-5f;   // about 11% over the interior volume's 2000 units
        for (int j = 0; j < 3; j++)
            k.afAmbientAir[j] = f.afAmbient[j];
    }
    else
    {
        float afSun[3] = {f.afSunColor[0] * f.fSunIntensity, f.afSunColor[1] * f.fSunIntensity,
                          f.afSunColor[2] * f.fSunIntensity};
        float fAmb = Luma(f.afAmbient), fA = fAmb / (fAmb + Luma(afSun) + 1e-4f);
        float fFogL = Luma(f.afFog);
        float afHue[3];
        for (int j = 0; j < 3; j++)
            afHue[j] = s_bHaveSkyAmbient ? s_kSkyAmbient.afSH[0][j] * 0.282095f : f.afFog[j] / (fFogL + 1e-4f);
        for (int j = 0; j < 3; j++)
            k.afAmbientAir[j] = fA * fFogL * afHue[j];
        k.fSunShare = 1.0f - fA;
    }
    // Point lights for Ultra: the eight nearest to the camera (distance minus radius), unshadowed.
    // Gain 4 at 100%: a torch's halo shows in the thin air of an interior (the air's own light is the cell ambient).
    k.fLocalLights = 4.0f * Clamp(iVolumetricLocalLights.uValue.i, 0, 400) / 100.0f;
    float fNearestLight = -1.0f, fNearestR = 0.0f, afNearestC[3] = {};
    k.iLights = 0;
    if (k.iQuality >= 3 && k.fLocalLights > 0.0f)
    {
        ShadowSceneNode* pNode = BSShaderManager::GetShadowSceneNode(0);
        float afKey[rhi::VolumetricParams::kMaxLights];
        for (NiTListIterator kPos = pNode ? pNode->lLightList.GetHeadPos() : 0; kPos;)
        {
            ShadowSceneLight* pSL = pNode->lLightList.GetNext(kPos);
            NiLight* pL = pSL ? (NiLight*)pSL->GetLight() : 0;
            if (!pL || pSL == pNode->pSunLight)
                continue;
            float fDim = pL->GetDimmer() * pSL->fLODDimmer, fR = pL->GetSpecularColor().r;
            const NiColor& kC = pL->GetDiffuseColor();
            if (fDim <= 0.0f || fR <= 0.0f || kC.r + kC.g + kC.b <= 0.0f)
                continue;
            const NiPoint3& kP = pL->GetWorldTranslate();
            float dx = kP.x - f.afCameraPos[0], dy = kP.y - f.afCameraPos[1], dz = kP.z - f.afCameraPos[2];
            float fKey = sqrtf(dx * dx + dy * dy + dz * dz) - fR;
            if (fKey > k.fFar)
                continue;
            int i = k.iLights;
            if (i == rhi::VolumetricParams::kMaxLights)
            {
                int iFar = 0;   // replace the farthest kept light if this one is nearer
                for (int j = 1; j < i; j++)
                    if (afKey[j] > afKey[iFar])
                        iFar = j;
                if (fKey >= afKey[iFar])
                    continue;
                i = iFar;
            }
            else
                k.iLights++;
            float* L = k.afLights[i];
            L[0] = dx;
            L[1] = dy;
            L[2] = dz;
            L[3] = fR;
            L[4] = kC.r * fDim;
            L[5] = kC.g * fDim;
            L[6] = kC.b * fDim;
            L[7] = 0.0f;
            afKey[i] = fKey;
            if (fNearestLight < 0.0f || fKey < fNearestLight)
            {
                fNearestLight = fKey;
                fNearestR = fR;
                afNearestC[0] = L[4];
                afNearestC[1] = L[5];
                afNearestC[2] = L[6];
            }
        }
    }
    k.fScattering = Clamp(iVolumetricScattering.uValue.i, 0, 400) / 100.0f;
    if (!bFog)
    {
        // No fog distances (an interior without fog): nothing is fogged, so the hand-over never starts.
        k.fFogNear = 1e30f;
        k.fFogFar = 2e30f;
    }
    else
    {
        k.fFogNear = f.fFogNear;
        k.fFogFar = f.fFogFar;
    }
    k.fAnisotropy = Clamp(iVolumetricAnisotropy.uValue.i, 0, 95) / 100.0f;
    k.iTemporal = bVolumetricTemporal.uValue.b ? 1 : 0;
    k.iDebug = Clamp(iVolumetricDebug.uValue.i, 0, 2);
    k.iDebugSlice = iVolumetricDebugSlice.uValue.i;
    static int s_iLogged = -1;
    static float s_fLoggedFog;
    if (s_iLogged != k.iQuality || fabsf(f.fFogFar - s_fLoggedFog) > 0.2f * s_fLoggedFog)
    {
        s_iLogged = k.iQuality;
        s_fLoggedFog = f.fFogFar;
        rhi::Log("Volumetric lighting: quality %d, far %.0f (fog %.0f..%.0f), extinction at base %.3g, haze %.3g per unit, "
                 "%d cascades, sun %.2f %.2f %.2f x %.2f, sun share %.2f, ambient air %.3f %.3f %.3f, %d lights%s",
                 k.iQuality, k.fFar, f.fFogNear, f.fFogFar, k.fExtinction, k.fHaze, k.kSun.iCascades, f.afSunColor[0],
                 f.afSunColor[1], f.afSunColor[2], f.fSunIntensity, k.fSunShare, k.afAmbientAir[0], k.afAmbientAir[1],
                 k.afAmbientAir[2], k.iLights, f.bInterior ? ", interior" : "");
        if (k.iLights)
            rhi::Log("Volumetric lighting: nearest light %.0f units beyond its radius %.0f, colour %.2f %.2f %.2f",
                     fNearestLight, fNearestR, afNearestC[0], afNearestC[1], afNearestC[2]);
    }
    rhi::g_pActiveDevice->ApplyVolumetric(k);
    s_bVolumetricRunning = bBackendOk;
    return bBackendOk;
}

// The sky ambient for the replacement shaders around the world draw (abOn), with the world camera the draw will set:
// receivers take their normal from the depth with it. Off, they keep the flat ambient (the debug spheres still draw).
static void SetSkyAmbientReceivers(NiD3DRenderer* apRenderer, NiCamera* apCamera, bool abOn)
{
    if (!rhi::g_pActiveDevice || !s_bHaveSkyAmbient)
        return;
    rhi::SkyAmbientParams& k = s_kSkyAmbient;
    TESObjectCELL* pInterior = tes ? tes->GetInterior() : 0;
    k.fStrength = SkyAmbientStrength(pInterior != 0);
    k.fContrast = Clamp(iSkyAmbientContrast.uValue.i, 0, 100) / 100.0f;
    k.bOn = 0;
    k.bSunShadows = s_bSunShadowsDrawn;
    if (abOn && apCamera && k.fStrength > 0.0f)
    {
        apRenderer->SetCameraData(apCamera);
        const float* pV = apRenderer->GetD3DView();
        const float* pP = apRenderer->GetD3DProj();
        for (int i = 0; i < 3; i++)
        {
            k.afViewToWorld[i][0] = pV[i * 4 + 0];
            k.afViewToWorld[i][1] = pV[i * 4 + 1];
            k.afViewToWorld[i][2] = pV[i * 4 + 2];
            k.afViewToWorld[i][3] = 0.0f;
        }
        k.fP00 = pP[0];
        k.fP11 = pP[5];
        k.fP20 = pP[8];
        k.fP21 = pP[9];
        k.fP22 = pP[10];
        k.fP32 = pP[14];
        k.bOn = pP[11] != 0.0f;  // orthographic world camera: nothing to reconstruct
        // This view space to the previous frame's clip space, for its occlusion: back to camera-relative world (the
        // view's rotation transposed), shifted by how far the camera moved, then the previous view and projection.
        const rhi::FrameParams& f = s_kFrameParams;   // the last frame's (sent after its world draw)
        k.bReproj = f.uiFrame > 0 && f.afProj[11] != 0.0f;
        if (k.bReproj)
        {
            const NiPoint3& kCam = apCamera->GetWorldTranslate();
            double adInvView[16] = {pV[0], pV[4], pV[8], 0, pV[1], pV[5], pV[9], 0, pV[2], pV[6], pV[10], 0, 0, 0, 0, 1};
            double adT[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, kCam.x - f.afCameraPos[0], kCam.y - f.afCameraPos[1],
                              kCam.z - f.afCameraPos[2], 1};
            double adV[16], adP[16], adM[16];
            for (int j = 0; j < 16; j++)
            {
                adV[j] = f.afView[j];
                adP[j] = f.afProj[j];
            }
            MulD44(adInvView, adT, adM);
            MulD44(adM, adV, adM);
            MulD44(adM, adP, adM);
            for (int j = 0; j < 16; j++)
                k.afReproj[j] = (float)adM[j];
        }
    }
    rhi::g_pActiveDevice->SetSkyAmbient(k);
}

void Main::DrawWorld(BSRenderedTexture* apDestination)
{
#ifdef VIBLIVION
    SetReplacementShaders();
    SetWaterStyle();
#endif
    // Refraction and reflection of the water the camera sees.
    TESObjectCELL* pInterior = tes->GetInterior();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    g_bRenderingWorld = true;
#endif
    if (rhi::g_pActiveDevice)
        rhi::g_pActiveDevice->BeginEvent("water");  // RHI profiler/debug-label passes
    if (!pInterior || pInterior->HasWater())
    {
        if (pInterior)
            tes->GetInteriorWater()->Update(Main::WorldRootCamera(), 0, false);
        else
        {
            TESWater* pWater = tes->GetGridCell(uGridsToLoad.uValue.u >> 1, uGridsToLoad.uValue.u >> 1)->pWater;
            pWater->Update(Main::WorldRootCamera(), 0, false);
        }
        ShadowSceneNode* pShadowScene = BSShaderManager::GetShadowSceneNode(0);
        UInt8 ucSaved = pShadowScene->bDisableLightUpdate;
        pShadowScene->bDisableLightUpdate = 1;
        TESWaterSystem* pWaterSystem = tes->GetWaterSystem();
        pWaterSystem->UpdateWaterSystem(Main::WorldRootCamera(), pShadowScene);
        pShadowScene->bDisableLightUpdate = ucSaved;
    }
    if (NiParallelUpdateTaskManager::ms_pkManager)
    {
        if (NiParallelUpdateTaskManager::ms_pkManager->IsActive())
            NiParallelUpdateTaskManager::EndUpdate_AddSignalRenderSemaTask();
        NiParallelUpdateTaskManager::WaitRenderSema(3);
    }
#ifdef VIBLIVION
    // Game feel: additive hit-reaction turns on bones, once per frame, after every animation update.
    {
        static UInt32 s_uiSpringFrame = 0xFFFFFFFF;
        if (s_uiSpringFrame != Main::iFrameCounter)
        {
            s_uiSpringFrame = Main::iFrameCounter;
            WeaponSweep::Tick(Interface::GetMenuMode() ? 0.0f : appTimer.fDelta);
            HitReaction::ApplySprings(Interface::GetMenuMode() ? 0.0f : appTimer.fDelta);
            HitReaction::Tick();
        }
    }
#endif
    if (rhi::g_pActiveDevice)
    {
        rhi::g_pActiveDevice->EndEvent();
        rhi::g_pActiveDevice->BeginEvent("offscreen");
    }
    Main::DrawWorld_UpdateOffscreenBuffers(this);
#ifdef VIBLIVION
    if (devtools::g_bCasterArmed)
        devtools::CasterFrameBegin(!apDestination);
    RenderSunShadows((NiD3DRenderer*)NiRenderer::GetRenderer(), Main::spWorldRoot->GetCamera());
    RenderPointShadows((NiD3DRenderer*)NiRenderer::GetRenderer(), Main::spWorldRoot->GetCamera());
    if (devtools::g_bCasterArmed && !apDestination)
        devtools::CasterFrameDone(s_acSunStatus, s_acPshStatus);
#endif
    if (rhi::g_pActiveDevice)
    {
        rhi::g_pActiveDevice->EndEvent();
        rhi::g_pActiveDevice->BeginEvent("scene");
    }

    SceneGraph* pScene = Main::spWorldRoot;
    NiCullingProcess* pCuller = pScene->pCuller;
    NiD3DRenderer* pRenderer = ((NiD3DRenderer*)NiRenderer::GetRenderer());
    NiAVObject* pPlayer3D = pPlayer->Get3D(true);
    bool bPlayerHidden = pPlayer3D->GetAppCulled();
    if (!bPlayerHidden)
        pPlayer3D->SetAppCulled(true);
    // The sky and the first person light follow the first child of the scene.
    NiAVObject* pFirst = Main::spWorldRoot->GetCameraRoot();
    Main::spSkyRoot->SetTranslate(pFirst->GetTranslate());
    Main::spSkyRoot->Update(0.0f, false);
    pFirst = Main::spWorldRoot->GetCameraRoot();
    Main::spWeatherRoot->SetTranslate(pFirst->GetTranslate());
    Main::spWeatherRoot->Update(0.0f, false);

#ifndef XENON
#ifdef VIBLIVION
    // A scaled scene keeps multisampling: it draws into the top-left corner of the multisampled back buffer, the
    // scaled target's size, and that corner is resolved into the target.
    bool bHighDetail = Renderer::eMode >= 2;
    bool bScaledCorner = bHighDetail && BSShaderManager::bImageSpaceEffects && FpsUnlock::QSceneScaled();
    RECT kSceneCorner = {0, 0, 0, 0};
#else
    bool bHighDetail = Renderer::eMode >= 2;
#endif
#endif
    BSRenderedTexture* pTarget = 0;
    if (BSShaderManager::bImageSpaceEffects)
    {
        pTarget = BSShaderManager::pTextureManager->BorrowRenderedTexture(pRenderer, BSTextureManager::TEX_MAIN_IMAGESPACE);
#ifndef XENON
        if (bHighDetail)
        {
#ifdef VIBLIVION
            if (bScaledCorner)
            {
                float fW = (float)pRenderer->GetBackbufferWidth(), fH = (float)pRenderer->GetBackbufferHeight();
                kSceneCorner.right = (LONG)MAINRENDER_TARGET_WIDTH(pTarget);
                kSceneCorner.bottom = (LONG)MAINRENDER_TARGET_HEIGHT(pTarget);
                // A quarter pixel over, so the viewport's truncation lands on the target's size.
                Main::WorldRootCamera()->SetViewPort(NiRect<float>(0.0f, ((float)kSceneCorner.right + 0.25f) / fW, 1.0f,
                    1.0f - ((float)kSceneCorner.bottom + 0.25f) / fH));
            }
#endif
            BSRenderedTexture::StartOffscreen(7, pRenderer->GetDefaultRenderTargetGroup());
        }
        else
#endif
        {
#ifdef VIBLIVION
            // A scaled target is drawn whole; only a larger power-of-two target takes the back buffer's corner.
            UInt32 uiSceneW = pRenderer->GetBackbufferWidth(), uiSceneH = pRenderer->GetBackbufferHeight();
            FpsUnlock::SceneTargetSize(uiSceneW, uiSceneH);
            if (uiSceneW != MAINRENDER_TARGET_WIDTH(pTarget) || uiSceneH != MAINRENDER_TARGET_HEIGHT(pTarget))
#else
            if (pRenderer->GetBackbufferWidth() != MAINRENDER_TARGET_WIDTH(pTarget)
                || pRenderer->GetBackbufferHeight() != MAINRENDER_TARGET_HEIGHT(pTarget))
#endif
            {
                float fRight = min((float)pRenderer->GetBackbufferWidth() * 1.05 / MAINRENDER_TARGET_WIDTH(pTarget), 1.0);
                float fTop = min((float)pRenderer->GetBackbufferHeight() * 1.05 / MAINRENDER_TARGET_HEIGHT(pTarget), 1.0);
                Main::WorldRootCamera()->SetViewPort(NiRect<float>(0.0f, fRight, fTop, 0.0f));
            }
            BSRenderedTexture::StartOffscreen(7, pTarget->GetRenderTargetGroup());
        }
    }
    else if (apDestination)
    {
#ifndef XENON
        if (bHighDetail)
            BSRenderedTexture::StartOffscreen(7, pRenderer->GetDefaultRenderTargetGroup());
        else
#endif
            BSRenderedTexture::StartOffscreen(7, apDestination->GetRenderTargetGroup());
    }
    else
        BSRenderedTexture::Start(7, 0);

    if (g_bPendingFirstFrame)
    {
        g_bPendingFirstFrame = false;
        g_bAccumCapturePending = true;
    }
    g_bHDRCapture = bEnableBoundingVolumeOcclusion.uValue.b;
    g_bHDRCaptureActive = true;
    g_bHDRMode = bDisplayBoundingVolumes.uValue.b;
#ifdef XENON
    pRenderer->AddRenderFence();
#endif
    Sun* pSun = 0;
    if (tes->GetSky() && tes->GetSky()->GetSun() && (tes->GetSky()->GetMode() == 3 || tes->GetSky()->GetMode() == 2))
    {
        pSun = tes->GetSky()->GetSun();
        pSun->StartSunOcclusion();
    }
#ifdef VIBLIVION
    SetSunShadowReceivers(pRenderer, pScene->GetCamera(), true);
    SetPointShadowReceivers(pRenderer, pScene->GetCamera(), true);
    SetSkyAmbientReceivers(pRenderer, pScene->GetCamera(), true);
    RequestReflections(pScene->GetCamera());
    if (!apDestination && rhi::g_pActiveDevice)   // render probes: the draws from here on are the probe frame's
        rhi::g_pActiveDevice->ProbeWorldBegin();
    // Depth of field in third person (and the vanity view): the player's draws mark the stencil, which becomes the
    // mask that keeps them sharp (the first person pass, which makes it otherwise, does not run).
    NiAVObject* pMarkBody = 0;
    if (!apDestination && DofOn() && rhi::g_pActiveDevice && pPlayer && (pPlayer->Is3rdPerson() || GetVanityMode()))
        if ((pMarkBody = pPlayer->Get3D(false)) != 0 && pMarkBody->GetAppCulled())
            pMarkBody = 0;
    if (pMarkBody)
    {
        rhi::g_pPlayerMarkRoot = pMarkBody;
        rhi::g_pActiveDevice->SetPlayerMark(1);
    }
#endif
    NiDrawScene(pScene->GetCamera(), (NiAVObject*)pScene, *pCuller, 0);
#ifdef VIBLIVION
    if (pMarkBody)
    {
        rhi::g_pActiveDevice->SetPlayerMark(0);
        rhi::g_pPlayerMarkRoot = 0;
        rhi::g_pActiveDevice->CaptureThirdPersonMask();
    }
    FinishReflections();
    SetSunShadowReceivers(pRenderer, pScene->GetCamera(), false);
    SetPointShadowReceivers(pRenderer, pScene->GetCamera(), false);
    SetSkyAmbientReceivers(pRenderer, pScene->GetCamera(), false);
#endif
    if (pSun)
        pSun->CalculateSunGlare(1);
    g_bHDRCapture = false;
    g_bHDRCaptureActive = false;
#ifdef VIBLIVION
    // Frame data and the depth pyramid for the world effects, before the first person pass clears the depth.
    SendFrameParams(pRenderer, pScene->GetCamera(), pSun);
    if (DepthPyramidWanted() && rhi::g_pActiveDevice)
        rhi::g_pActiveDevice->BuildDepthPyramid();
    ApplyAmbientOcclusion(pRenderer);
    ApplyContactShadows(pRenderer);
    CompositeReflections();
    // The volume replaces height fog's analytic pass (the two are exclusive, so their order does not matter).
    s_bVolumetricRunning = false;
    ApplyHeightFog(pRenderer, ApplyVolumetric(pRenderer));
    ApplySunShafts(pRenderer, s_bVolumetricRunning);
    if (!apDestination && rhi::g_pActiveDevice)   // render probes: the world tap, before the first person pass
        rhi::g_pActiveDevice->ProbeTap(rhi::kProbeTapWorld);
#endif

    // The first person player is drawn last with its own shadow pass.
    bool bShadowPass = BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2;
    if (bShadowPass)
    {
        if (BSShaderManager::GetAccumulator()->RenderNormals(Main::spWorldRoot->GetCamera(), pTarget->GetRenderTargetGroup()))
        {
            if (!bPlayerHidden)
            {
                BSShaderManager::GetAccumulator();
                if (!BSShaderAccumulator::bRequestRenderPassesScenegraph)
                {
#ifdef XENON
                    // The Xbox runs image space shader 0xC over the normals instead of starting the player pass target.
                    BSImageSpaceShader* pShader = (BSImageSpaceShader*)BSShaderManager::GetSDInfo(0xC)->spShader.m_pObject;
                    BSRenderedTexture::StartOffscreen(7, pTarget->GetRenderTargetGroup());
                    BSShaderManager::RenderImageSpaceEffect(pShader, pRenderer, pTarget, pTarget);
#else
                    if (bHighDetail)
                        BSRenderedTexture::StartOffscreen(0, pRenderer->GetDefaultRenderTargetGroup());
                    else
                        BSRenderedTexture::StartOffscreen(0, pTarget->GetRenderTargetGroup());
#endif
                }
            }
        }
    }
    if (!bPlayerHidden)
    {
        BSShaderManager::GetAccumulator();
        if (!BSShaderAccumulator::bRequestRenderPassesScenegraph)
        {
            NiCamera* pPlayerCamera = Main::spWorldRoot->GetCamera();
            pPlayer3D->SetAppCulled(false);
            BSShaderManager::GetShadowSceneNode(0)->UpdateQueuedObjectLightingList(pPlayer3D, 0);
            BSShaderAccumulator* pAccumulator = BSShaderManager::GetAccumulator();
            NiPointer<NiAccumulator> spOld = pRenderer->GetAccumulator();
            pRenderer->ClearBuffer(0, 4);
            pRenderer->SetAccumulator(pAccumulator);
            pAccumulator->StartAccumulating(pPlayerCamera);
            pAccumulator->b1stPerson = true;
            NiDrawScene(pScene->GetCamera(), (NiAVObject*)pPlayer3D, *pCuller, 0);
            if (pSun)
                pSun->CalculateSunGlare(2);
            pAccumulator->bDrawOnFinish = true;
            pAccumulator->FinishAccumulating();
#ifdef VIBLIVION
            // Depth of field: the weapon and hands are the depth below 1 now (the refraction normals and image-space
            // passes move depth between render target groups before the post stage).
            if (!apDestination && DofOn() && rhi::g_pActiveDevice)
                rhi::g_pActiveDevice->CaptureFirstPersonMask();
#endif
            pAccumulator->b1stPerson = false;
            pRenderer->SetAccumulator(spOld);
            if (bShadowPass)
                BSShaderManager::GetAccumulator()->RenderNormals(Main::spWorldRoot->GetCamera(), pTarget->GetRenderTargetGroup());
        }
    }
    if (pSun)
        pSun->StopSunOcclusion();
    if (rhi::g_pActiveDevice)
    {
        rhi::g_pActiveDevice->EndEvent();
        rhi::g_pActiveDevice->BeginEvent("post");
    }

    // Resolve the frame into the back buffer.
    if (BSShaderManager::bImageSpaceEffects)
    {
        if (((NiD3DRenderer*)NiRenderer::GetRenderer())->GetFrameState() || ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetOffScreenFrameState())
            BSRenderedTexture::StopOffscreen();
#ifndef XENON
#ifdef VIBLIVION
        if (bScaledCorner)
        {
            NiDX92DBufferData* pSource = (NiDX92DBufferData*)pRenderer->GetDefaultRenderTargetGroup()->GetBufferRendererData(0);
            NiDX92DBufferData* pDest = (NiDX92DBufferData*)pTarget->GetTexture()->GetBuffer()->GetRendererData();
            pRenderer->m_pkD3DDevice9->StretchRect(pSource->GetSurface(), &kSceneCorner, pDest->GetSurface(), 0, D3DTEXF_NONE);
        }
        else
#endif
        if (bHighDetail)
            MainRenderPass_CopyBackBuffer(((NiD3DRenderer*)NiRenderer::GetRenderer()), pTarget);
#endif
        BSShaderManager::RenderImageSpaceEffects(pRenderer, pTarget, apDestination);
        Main::WorldRootCamera()->SetViewPort(NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f));
    }
    else if (apDestination)
    {
        BSRenderedTexture::StopOffscreen();
#ifndef XENON
        if (bHighDetail)
            MainRenderPass_CopyBackBuffer(((NiD3DRenderer*)NiRenderer::GetRenderer()), apDestination);
#endif
    }
#ifdef VIBLIVION
    if (!apDestination)   // the world view in the back buffer, not a capture into a texture
    {
        ApplyPostProcess();
        if (rhi::g_pActiveDevice)   // render probes: the final tap, before the debug views and the interface
            rhi::g_pActiveDevice->ProbeTap(rhi::kProbeTapFinal);
        DrawDebugViews();
    }
#endif
    if (rhi::g_pActiveDevice)
        rhi::g_pActiveDevice->EndEvent();
    if (pTarget)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(pTarget);
    if (NiParallelUpdateTaskManager::ms_pkManager)
        NiParallelUpdateTaskManager::ms_pkManager->m_kRenderSema.Signal();

#ifndef XENON
    // A requested scene graph debug window replaces the previous one.
    if (g_spPendingCapture)
    {
        if (g_pkCaptureTarget)
            delete (NiTreeCtrl*)g_pkCaptureTarget;
        g_pkCaptureTarget = new NiTreeCtrl(GetInstance(), (UInt32)(uintptr_t)GetWindow(),
            (NiAVObject*)(NiRefObject*)g_spPendingCapture, "Render Passes", 0x80000000, 0x80000000, 800, 600);
        g_spPendingCapture = 0;
    }
#endif
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    g_bRenderingWorld = false;
#endif
}

// Provisional types and helpers for the frame end. Bodies live elsewhere in the executable.
// Type location src: inferred.
struct MainRendererState
{
    UInt8 m_aucPad000[0x200];  // Name src: inferred
    SInt32 m_eFrameState;               // 200. Name src: Gamebryo 2.3.0.1
    SInt32 m_eOffScreenFrameState;               // 204. Name src: Gamebryo 2.3.0.1
    UInt8 m_aucPad208[4];  // Name src: inferred
    UInt8 m_bRenderTargetGroupActive;               // 20C. Name src: Gamebryo 2.3.0.1
};

// GLOBAL PC1.2.1 0x00B02D48 XB1.2.1 ? PC1.2 0x00B02D48 PC1.1 0x00AEAC6C PC1.0 0x00AD535C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iCameraPathFPS;
// GLOBAL PC1.2.1 0x00B02D50 XB1.2.1 ? PC1.2 0x00B02D50 PC1.1 0x00AEAC24 PC1.0 0x00AD5314 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> sCameraPathDir;
// GLOBAL PC1.2.1 0x00B02D58 XB1.2.1 ? PC1.2 0x00B02D58 PC1.1 0x00AEAC60 PC1.0 0x00AD5350 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iCameraPathTake;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0040D4D0 XB1.2.1 0x82118058 PC1.2 0x0040D4A0 PC1.1 0x004085D0 PC1.0 0x00408700 XB1.0 ?.
void Main::Swap()
{
    // GLOBAL PC1.2.1 0x00B333C8 XB1.2.1 ? PC1.2 0x00B333C8 PC1.1 0x00AEAC60 PC1.0 0x00AD5350 XB1.0 ?. Name src: inferred
    static UInt32 g_uiCaptureCounter;
    // GLOBAL PC1.2.1 0x00B333B9 XB1.2.1 ? PC1.2 0x00B333B9 PC1.1 0x00AEAAE8 PC1.0 0x00AD51D8 XB1.0 ?. Name src: inferred
    static bool g_bCaptureActive;
    // GLOBAL PC1.2.1 0x00B33418 XB1.2.1 ? PC1.2 0x00B33418 PC1.1 0x00AEAD18 PC1.0 0x00AD5408 XB1.0 ?. Name src: inferred
    static SInt32 g_iFadeFrame;
    char acBuffer[MAX_PATH];
    SetDeviceThreadMode(3);
    ResetAccumulatorStats();
    NiD3DRenderer* pr = ((NiD3DRenderer*)NiRenderer::GetRenderer());
    // Target the Xbox borrows to draw the menus over the image-space background; PC leaves it null.
    BSRenderedTexture* pMenuTarget = 0;
    if (Renderer::bGammaDirty)
        Renderer::UpdateGamma();
    if (pFaderManager->IsFaderVisible(FADER_TO_BLACK))
    {
#ifdef VIBLIVION
        // A load that starts during this fade (cow or coc from the console or vibctl a few frames after a save load)
        // opens a new loading menu after frame 1 closed the last one, and its CreateFader returns early because this
        // fader is still fading in. Frame 10 would then let the fader go with that menu still open: the game stayed
        // in menu mode behind a full loading bar for good. Count the fade again from frame 1, as the load's own fade.
        if (g_iFadeFrame > 0 && Tile::GetMenuByClass(Interface::eLoadingMenu))
        {
            devtools::Event(devtools::EV_LOAD, "loading menu opened during the fade at its frame %d: fade counted again",
                            (int)g_iFadeFrame);
            g_iFadeFrame = 0;
        }
#endif
        switch (++g_iFadeFrame)
        {
        case 1:
            tes->ShowLoadingMenu(false, 0, 0);
            g_processManager.SkipHighListFadeIn();
            break;
        case 10:
            pFaderManager->RemoveFader(FADER_TO_BLACK, false);
            pSaveLoadGame->SetFadingInFromSaveGame(false);
            if (pSaveLoadGame->GetAutosaveWhenFadedIn())
            {
                pSaveLoadGame->SetAutosaveWhenFadedIn(false);
                pSaveLoadGame->Autosave();
            }
            if (Main::spMenuBGTexture)
            {
                BSShaderManager::pTextureManager->ReturnRenderedTexture(Main::spMenuBGTexture);
                Main::spMenuBGTexture = 0;
                if (g_bMenuBGActive)
                    g_fMenuBGBlendValue = 0.0f;
                g_bMenuBGActive = false;
            }
            Main::bMenuBGReady = false;
#ifdef XENON
            Main::bMenuBGHasMenus = false;
#endif
            break;
        }
    }
    else
        g_iFadeFrame = 0;
    if (!Main::bMenuBGReady && Interface::GetMenuModeType() != Interface::eMainMenu && pPlayer->Get3D() && !pFaderManager->IsFadingIn(FADER_TO_BLACK))
    {
        if (!tes->GetInterior())
        {
            GridCellArray* pGridCells = tes->GetGridCellA();
            if (pGridCells && GridCellArray::GetRecreateCanopyShadowMaskTexture())
                pGridCells->RecreateCanopyShadowMaskTexture();
        }
        DrawWorld(0);
    }
    else
#ifdef XENON
    {
        if (!MoviePlayer::GetPlayingSequence())
            ((NiXenonRenderer*)pr)->AddRenderFence();
#endif
    if (Main::spMenuBGTexture)
    {
        if (BSShaderManager::bImageSpaceEffects)
        {
            BSShaderManager::SDInfo* pEntry;
            if (
#ifdef XENON
                Main::bMenuBGHasMenus || Interface::IsMenuIDVisible(Interface::eRaceSexMenu, 0) ||
#endif
                pFaderManager->IsFaderActive(FADER_TO_BLACK))
                pEntry = BSShaderManager::GetSDInfo(0xC);
            else
            {
#ifdef XENON
                pMenuTarget = BSShaderManager::pTextureManager->BorrowRenderedTexture(pr, BSTextureManager::TEX_MAIN_IMAGESPACE);
#endif
                pEntry = BSShaderManager::GetSDInfo(0x19);
            }
            if (pEntry)
                BSShaderManager::RenderImageSpaceEffect((BSImageSpaceShader*)(NiD3DShader*)pEntry->spShader, pr, Main::spMenuBGTexture, pMenuTarget);
        }
        else
        {
            BSRenderedTexture::Start(7, 0);
            MainRendererState* pState = (MainRendererState*)pr;
            if ((pState->m_eFrameState == 1 || pState->m_eOffScreenFrameState == 1) && pState->m_bRenderTargetGroupActive == 1)
                pr->Do_SetScreenSpaceCameraData(0);
            ((NiScreenElements*)Main::spMenuBGGeometry)->Draw(pr);
        }
    }
#ifdef XENON
    }
#endif
    RenderDebugShader();
#ifdef XENON // menus already drawn into the background are not drawn again
    if (!Main::bMenuBGHasMenus)
#endif
        Interface::Click(pMenuTarget);
#ifdef XENON // no screenshot key; the frame's fence and garbage are retired instead
    if (!MoviePlayer::GetPlayingSequence())
    {
        ((NiXenonRenderer*)pr)->RetireRenderFence();
        NiObjectGarbage::Update();
    }
#else
#ifdef VIBLIVION_SDL
    if (const char* pShot = FpsUnlock::QHarnessShot())
        ScreenShot::TakeScreenShot(pShot);
#endif
    if (pControls->GetUserAction(UACTN_SCREENSHOT, TF_PRESSED))
    {
        SInt32 iHeld = pControls->GetKeyboardButton(0x9D, 0);
        if (!iHeld && !g_bCaptureActive)
        {
            ScreenShot::TakeScreenShot(0);
        }
        else
        {
            g_bCaptureActive = !g_bCaptureActive;
            if (g_bCaptureActive)
            {
                g_uiCaptureCounter = 0;
                iCameraPathTake.uValue.u++;
                sprintf(acBuffer, "%s%03d", sCameraPathDir.uValue.str, iCameraPathTake.uValue.u);
                CreateDirectoryA(acBuffer, 0);
                g_fCaptureFrameTime = iCameraPathFPS.uValue.u ? 1000.0f / (float)iCameraPathFPS.uValue.u : 0.0f;
            }
            else
                g_fCaptureFrameTime = 0.0f;
        }
    }
#endif
    if (!MoviePlayer::GetPlayingSequence() && ((MainRendererState*)pr)->m_eFrameState)
        EndAndDisplayFrame();
    if (pMenuTarget)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(pMenuTarget);
    Main::spWorldRoot->SetCameraScene();
    SetDeviceThreadMode(2);
}


// Renders the world into a texture and copies it out as 24-bit pixels.
#ifndef XENON // the Xbox body untiles the render target through XG instead of GetRenderTargetData
// Name src: inferred.
// FUNCTION PC1.2.1 0x00411B70 XB1.2.1 - PC1.2 0x00411B40 PC1.1 0x00411480 PC1.0 0x004115E0 XB1.0 -.
NiPixelData* TakeSaveGameScreenShot(UInt32* apHeight, UInt32* apWidth)
{
    NiD3DRenderer* pRenderer = Renderer::GetNIRenderer();
    rhi::Device* pDevice = pRenderer->GetD3DDevice();
    NiPixelFormat kFormat(*pRenderer->GetDefaultBackBuffer()->GetPixelFormat());
    NiTexture::FormatPrefs kPrefs;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;
    kPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::NONE;
    NiPointer<BSRenderedTexture> spTarget = BSRenderedTexture::Create(*apWidth, *apHeight, kPrefs, 1, 0);
    if (!spTarget)
    {
        Warning("ScreenShot: Unable to create render texture.");
        return 0;
    }
    float fRatio = (float)Renderer::GetScreenHeight() / Renderer::GetScreenWidth();
    SInt32 uiWidth = (SInt32)((SInt32)*apWidth * fRatio);
    pPlayer->UpdateCamera(0);
    NiRect<float> kPort;
    kPort.m_left = 0.0f;
    kPort.m_right = 1.0f;
    kPort.m_top = 1.0f;
    kPort.m_bottom = 1.0f - fRatio;
    (Main::WorldRootCamera())->SetViewPort(kPort);
    appMain->DrawWorld(spTarget);
    kPort.m_left = 0.0f;
    kPort.m_right = 1.0f;
    kPort.m_top = 1.0f;
    kPort.m_bottom = 0.0f;
    (Main::WorldRootCamera())->SetViewPort(kPort);
    rhi::Texture* pTexture = (rhi::Texture*)((NiDX9TextureData*)spTarget->GetTexture()->GetRendererData())->GetAsRenderedTexture()->GetD3DTexture();
    D3DSURFACE_DESC kDesc;
    pTexture->GetLevelDesc(0, &kDesc);
    rhi::Surface* pTargetSurface;
    pTexture->GetSurfaceLevel(0, &pTargetSurface);
    rhi::Surface* pSurface;
    if (pDevice->CreateOffscreenPlainSurface(*apWidth, *apHeight, kDesc.Format, D3DPOOL_SYSTEMMEM, &pSurface, 0))
    {
        Warning("ScreenShot: Unable to create image surface.");
        return 0;
    }
    pDevice->GetRenderTargetData(pTargetSurface, pSurface);
    pTargetSurface->Release();
    D3DLOCKED_RECT kRect;
    pSurface->LockRect(&kRect, 0, D3DLOCK_NOSYSLOCK);
    *apWidth = uiWidth;
    NiPixelData* pData = new NiPixelData(*apHeight, *apWidth, NiPixelFormat::RGB24, 1, 1);
    UInt8* pDst = pData->GetPixels();
    UInt8* pBits = (UInt8*)kRect.pBits;
    for (SInt32 i = 0; i < (SInt32)(*apHeight * *apWidth * 4); i += 4)
    {
        *pDst++ = pBits[i + 2];
        *pDst++ = pBits[i + 1];
        *pDst++ = pBits[i];
    }
    pSurface->UnlockRect();
    pSurface->Release();
    spTarget = 0;
    return pData;
}
#else
// Clears the renderer's cached texture stages and pixel shader.
void ClearTextureStages();

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211E2C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiPixelData* TakeSaveGameScreenShot(UInt32* apHeight, UInt32* apWidth)
{
    NiXenonRenderer* pRenderer = (NiXenonRenderer*)((NiRenderer*)Renderer::spRenderer.m_pObject);
    pRenderer->LockCriticalSection();
    NiPixelFormat kFormat(*pRenderer->GetDefaultBackBuffer()->GetPixelFormat());
    NiTexture::FormatPrefs kPrefs;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;
    kPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::NONE;
    NiPointer<BSRenderedTexture> spTarget = BSRenderedTexture::Create(*apWidth, *apHeight, kPrefs, 1, 0);
    if (!spTarget)
        return 0;
    float fRatio = (float)Renderer::GetScreenHeight() / Renderer::GetScreenWidth();
    SInt32 uiWidth = (SInt32)((SInt32)*apWidth * fRatio);
    pPlayer->UpdateCamera(0);
    NiRect<float> kPort;
    kPort.m_left = 0.0f;
    kPort.m_right = 1.0f;
    kPort.m_top = 1.0f;
    kPort.m_bottom = 1.0f - fRatio;
    (Main::WorldRootCamera())->SetViewPort(kPort);
    appMain->DrawWorld(spTarget);
    pRenderer->RetireRenderFence();
    kPort.m_left = 0.0f;
    kPort.m_right = 1.0f;
    kPort.m_top = 1.0f;
    kPort.m_bottom = 0.0f;
    (Main::WorldRootCamera())->SetViewPort(kPort);
    D3DTexture* pTexture = (D3DTexture*)((NiXenonTextureData*)spTarget->GetTexture()->GetRendererData())->GetAsRenderedTexture()->GetD3DTexture();
    D3DSURFACE_DESC kDesc;
    pTexture->GetLevelDesc(0, &kDesc);
    D3DTexture* pTarget = ((NiXenon2DBufferData*)spTarget->GetTexture()->GetBuffer()->GetRendererData())->m_pkTexture;
    D3DTexture* pImage;
    pRenderer->GetD3DDevice()->CreateTexture(*apHeight, *apWidth, 1, 0, (D3DFORMAT)0x28280086, D3DPOOL_SYSTEMMEM, &pImage, 0);
    D3DSurface* pTargetSurface;
    pTarget->GetSurfaceLevel(0, &pTargetSurface);
    D3DSurface* pSurface;
    pImage->GetSurfaceLevel(0, &pSurface);
    XGTEXTURE_DESC kTargetDesc;
    XGGetSurfaceDesc(pTargetSurface, &kTargetDesc);
    XGTEXTURE_DESC kImageDesc;
    XGGetSurfaceDesc(pSurface, &kImageDesc);
    D3DLOCKED_RECT kTargetRect;
    pTargetSurface->LockRect(&kTargetRect, 0, 0);
    D3DLOCKED_RECT kImageRect;
    pSurface->LockRect(&kImageRect, 0, 0);
    XGUntileSurface(kImageRect.pBits, kImageDesc.RowPitch, 0, kTargetRect.pBits, *apHeight, *apWidth, 0, kTargetDesc.BytesPerBlock);
    pTargetSurface->UnlockRect();
    pSurface->UnlockRect();
    pTargetSurface->Release();
    D3DLOCKED_RECT kRect;
    pSurface->LockRect(&kRect, 0, 0);
    *apWidth = uiWidth;
    NiPixelData* pData = new NiPixelData(*apHeight, *apWidth, NiPixelFormat::RGB24, 1, 1);
    UInt8* pDst = pData->GetPixels();
    UInt8* pBits = (UInt8*)kRect.pBits;
    for (SInt32 i = 0; i < (SInt32)(*apHeight * *apWidth * 4); i += 4)
    {
        *pDst++ = pBits[i + 2];
        *pDst++ = pBits[i + 1];
        *pDst++ = pBits[i];
    }
    pSurface->UnlockRect();
    pSurface->Release();
    pImage->Release();
    ClearTextureStages();
    spTarget = 0;
    pRenderer->UnlockCriticalSection();
    return pData;
}
#endif // !XENON

// Renderer of the render target group stack (BSShader.cpp).
// Pops every stacked render target group (BSRenderedTexture.cpp).

// The main and render windows.
// The window the device renders to: the main window in full screen, else a child of it.
// Renderer creation parameters.
// GLOBAL PC1.2.1 0x00B02C80 XB1.2.1 ? PC1.2 0x00B02C80 PC1.1 0x00AC4AF8 PC1.0 0x00AAF504 XB1.0 ?. Name src: OR PDB
const char* pAppClassName = "Oblivion";
// Multisample type used by the renderer.
// The created renderer.
// Folder the renderer info file is written to.
// Renderer capability flags written to RendererInfo.txt.

// Creates the Gamebryo renderer for the main window: creates the render window, the DX9 renderer with the display
// settings, checks the adapter and its caps, detects multi-GPU setups, and writes the capabilities to
// RendererInfo.txt. Only the outline of the caps and settings tables is recovered.
// GLOBAL PC1.2.1 0x00B42154 XB1.2.1 ? PC1.2 0x00BA3554 PC1.1 0x00B007B0 PC1.0 0x00AE6AF8 XB1.0 ?. Name src: inferred
extern rhi::Instance* g_pkD3D9;
// GLOBAL PC1.2.1 0x00B42E98 XB1.2.1 ? PC1.2 0x00B9E9D8 PC1.1 0x00B68E34 PC1.0 0x00B4F17C XB1.0 ?. Name src: inferred
extern bool g_abPassTypeEnabled[13];

// GLOBAL PC1.2.1 0x00B06A2C XB1.2.1 0x82A704CC PC1.2 0x00B06A2C PC1.1 0x00AEF1F0 PC1.0 0x00AD84C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> uGridsToLoad;
// GLOBAL PC1.2.1 0x00B2C67E XB1.2.1 ? PC1.2 0x00B2750E PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bLODLandPass;
// GLOBAL PC1.2.1 0x00B2C684 XB1.2.1 ? PC1.2 0x00B27514 PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern int g_iLoadedGridSize;
// Light, shadow, specular, environment map and eye environment map LOD distances (start, end).

// Main::InitSceneGraph: creates the world scene graph with its shadow scene node, the sky, weather and LOD
// roots, the shader system settings, and the static menu background.
extern SettingT<INISettingCollection> fLODLandVerticalBias;

// GLOBAL PC1.2.1 0x00B42D64 XB1.2.1 ? PC1.2 0x00B9E8A4 PC1.1 0x00B68CDC PC1.0 0x00B4F4C4 XB1.0 ?. Name src: inferred
extern NiNode* g_pkLODTreeParent;
// Whether the menus show a static background.
// GLOBAL PC1.2.1 0x00B33396 XB1.2.1 ? PC1.2 0x00B33396 PC1.1 0x00AEAAD8 PC1.0 0x00AD51C8 XB1.0 ?. Name src: OR PDB
bool Main::bStaticMenuBG;

// GLOBAL PC1.2.1 0x00B33397 XB1.2.1 ? PC1.2 0x00B33397 PC1.1 0x00AEAAD9 PC1.0 0x00AD51C9 XB1.0 ?. Name src: OR PDB
bool Main::bMenuBGReady;
#ifdef XENON
// GLOBAL PC1.2.1 - XB1.2.1 0x82AF1122 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
bool Main::bMenuBGHasMenus;
#endif

// GLOBAL PC1.2.1 0x00B33398 XB1.2.1 0x82AF1104 PC1.2 0x00B33398 PC1.1 0x00AEAAB8 PC1.0 0x00AD51A8 XB1.0 ?. Name src: OR PDB
Main* appMain;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSShaderManager::SetRenderer(NiD3DRenderer* apRenderer)
{
    pRenderer = apRenderer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00406950 XB1.2.1 0x821167D0 PC1.2 0x00406920 PC1.1 0x00406D10 PC1.0 0x00406E40 XB1.0 ?.
void Main::InitSceneGraph()
{
    Main::spWorldRoot = new SceneGraph("World", false, 0);
    ShadowSceneNode* pshadowSceneNode = new ShadowSceneNode;
    BSShaderManager::SetRenderer((NiD3DRenderer*)(NiRefObject*)(*(NiPointer<NiRefObject>*)&Renderer::spRenderer));
    const char* pDir = "data\\shaders\\";
    strcpy(g_acShaderDirectory, pDir);
    BSShaderManager::Initialize();
    pshadowSceneNode->cSceneGraphIndex = 0;
    BSShaderAccumulator::SetShadowSceneNode(0, pshadowSceneNode);
    BSShaderAccumulator::SetShadowSceneNode(0, pshadowSceneNode);
    g_bSeparateAmbientLight = false;
    g_bSeparateSpecularColor = false;
    UInt32 ilightingPasses = (Renderer::bDoAmbientPass.uValue.b == 1) | (Renderer::bDoDiffusePass.uValue.b == 1 ? 2 : 0) | (Renderer::bDoTexturePass.uValue.b == 1 ? 4 : 0) | (Renderer::bDoSpecularPass.uValue.b == 1 ? 8 : 0);
    ilightingPasses |= 0x10;
    ilightingPasses |= (Renderer::QDoCanopyShadowPass() && BSShaderManager::eShaderLevel >= 2 ? 0x20 : 0);
    BSShaderManager::iEnabledPasses = ilightingPasses;
    UInt32 uiMask = Renderer::QDoActorShadows() ? 8 : 0;
    uiMask |= Renderer::QDoStaticAndArchShadows() ? 2 : 0;
    BSShaderManager::uiObjectTypeShadowMask = uiMask;
    BSShaderManager::pTextureManager->PrecreateTextures(BSShaderManager::pRenderer);
    LoadBoundingSpehereTestGeometry();
    BSShaderManager::pObjectTypeCallback = TESObjectREFR::GetLightingObjectType;
    g_fShadowLightFogScale = 0.0f;
    Main::spWorldRoot->AttachChild(pshadowSceneNode, false);

    NiVertexColorProperty* pvertexColor = new NiVertexColorProperty;
    pvertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_AMB_DIFF);
    pvertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    pshadowSceneNode->AttachProperty(pvertexColor);
    NiZBufferProperty* pzBuffer = new NiZBufferProperty;
    pzBuffer->SetZBufferTest(true);
    pzBuffer->SetZBufferWrite(true);
    pshadowSceneNode->AttachProperty(pzBuffer);
    Main::spWireframe = new NiWireframeProperty;
    Main::spWireframe->SetWireframe(false);
    pshadowSceneNode->AttachProperty(Main::spWireframe);
    Main::spFog = new BSFogProperty;
    Main::spFog->SetFog(true);
    ((BSFogProperty*)Main::spFog)->SetDepth(1.0f);
    pshadowSceneNode->AttachProperty(Main::spFog);

    Main::spSkyRoot = new NiNode(0);
    Main::spSkyRoot->SetName("Sky");
    pshadowSceneNode->AttachChild(Main::spSkyRoot, false);
    Main::spWeatherRoot = new NiNode(0);
    Main::spWeatherRoot->SetName("Weather");
    Main::spWeatherRoot->AttachProperty(pzBuffer);
    Main::spWeatherRoot->AttachProperty(Main::spWireframe);
    Main::spWeatherRoot->AttachProperty(pvertexColor);
    pshadowSceneNode->AttachChild(Main::spWeatherRoot, false);
    Main::CreateMenuRootNode();
    Main::CreateMenuRootNode3D();

    Main::pLandLOD = new BSClearZNode;
    Main::pLandLOD->SetName("LODRoot");
    pshadowSceneNode->AttachChild(Main::pLandLOD, false);
    NiNode* plodnode = new NiNode(0);
    plodnode->SetName("LandLOD");
    Main::pLandLOD->AttachChild(plodnode, false);
    NiPoint3 kBias;
    kBias.x = 0.0f;
    kBias.y = 0.0f;
    kBias.z = fLODLandVerticalBias.uValue.f;
    plodnode->SetTranslate(kBias);
    plodnode = new NiNode(0);
    plodnode->SetName("DistantRefLOD");
    Main::pLandLOD->AttachChild(plodnode, false);
    NiNode* plodtreenode = new NiNode(0);
    plodtreenode->SetName("LOD Trees");
    plodnode->AttachChild(plodtreenode, false);
    g_pkLODTreeParent = plodtreenode;
    // the globals are set before the node is named and attached
    Main::pObjectLOD = new NiNode(0);
    Main::pObjectLOD->SetName("ObjectLODRoot");
    pshadowSceneNode->AttachChild(Main::pObjectLOD, false);
    Main::pMagicProjectile = new NiNode(0);
    Main::pMagicProjectile->SetName("MagicProjectileRoot");
    pshadowSceneNode->AttachChild(Main::pMagicProjectile, false);

    NiAVObject* pFirst = Main::spWorldRoot->GetCameraRoot();
    NiPoint3 kPos;
    kPos.x = 0.0f;
    kPos.y = 0.0f;
    kPos.z = 128.0f;
    pFirst->SetTranslate(kPos);
    Main::spWorldRoot->UpdateProperties();
    Main::spWorldRoot->UpdateEffects();
    Main::spWorldRoot->Update(0.0f, true);

    Main::bStaticMenuBG = Renderer::bStaticMenuBG.uValue.b;
    if (Main::spMenuBGGeometry || BSShaderManager::bImageSpaceEffects)
        return;
    Main::spMenuBGGeometry = new NiScreenElements(new NiScreenElementsData(false, false, 1, 1, 1, 4, 1, 2, 1));
    Main::spMenuBGGeometry->Insert(4);
    Main::spMenuBGGeometry->SetRectangle(0, 0.0f, 0.0f, 1.0f, 1.0f);
    Main::spMenuBGGeometry->UpdateBound();
    Main::spMenuBGGeometry->SetTextures(0, 0, 0.0f, 0.0f, 1.0f, 1.0f);
    NiVertexColorProperty* pvcprop = new NiVertexColorProperty;
    pvcprop->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pvcprop->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    Main::spMenuBGGeometry->AttachProperty(pvcprop);
    NiMaterialProperty* pmatprop = new NiMaterialProperty;
    pmatprop->SetEmittance(NiColor::WHITE);
    Main::spMenuBGGeometry->AttachProperty(pmatprop);
    NiZBufferProperty* pzprop = new NiZBufferProperty;
    pzprop->SetZBufferTest(false);
    pzprop->SetZBufferWrite(false);
    Main::spMenuBGGeometry->AttachProperty(pzprop);
    NiTexturingProperty* ptexprop = new NiTexturingProperty;
    ptexprop->SetBaseTexture((NiTexture*)(BSRenderedTexture*)Main::spMenuBGTexture->GetTexture());
    ptexprop->SetBaseFilterMode(NiTexturingProperty::FILTER_NEAREST);
    ptexprop->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    Main::spMenuBGGeometry->AttachProperty(ptexprop);
    Main::spMenuBGGeometry->UpdateProperties();
    Main::spMenuBGGeometry->Update(0.0f, true);
}

// Whether the shadows were turned off for the frame.
// GLOBAL PC1.2.1 0x00B06530 XB1.2.1 0x82A70264 PC1.2 0x00B06530 PC1.1 0x00AEE620 PC1.0 0x00AD7BD8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fAnimationMult;
// GLOBAL PC1.2.1 0x00B3BD00 XB1.2.1 0x82AF34FC PC1.2 0x00B3BD00 PC1.1 0x00AFE438 PC1.0 0x00AE4C60 XB1.0 ?. Name src: inferred
extern ProcessLists g_processManager;

// The world root, seen through its culling camera.

// Whether an actor casts a shadow this frame: not refractive and not invisible.
// Updates the shadows of the frame: turns the shadow scene on or off with the menu state, picks the actors that
// cast shadows (the player first) up to the interior or exterior count, then updates the shadow lights with the
// player's first person geometry and the sky hidden, and advances the sky.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x004073D0 XB1.2.1 0x82118DB0 PC1.2 0x004073A0 PC1.1 0x00406220 PC1.0 0x00406350 XB1.0 ?.
#ifdef VIBLIVION
// With the sun cascades drawn last frame and both receiver classes on, the cascades are the exterior's shadows: the
// actors cast into them, so their shadow-map passes and the trees' canopy mask are switched off (one shadow each).
// Interiors, night, quality 0 and either class off keep the original shadows.
static bool SunShadowsOwnExterior()
{
    return s_iSunCascades > 0 && bReplaceSLS.uValue.b && bReplaceLand.uValue.b && tes && !tes->GetInterior();
}

// The trees' canopy mask (pass 0x20) is off while the sun cascades or the point-light shadows are on: the port's
// shadows replace all of the original ones, so two kinds of shadow never mix.
static void SunShadowsCanopyMask(bool abOwn)
{
    static bool s_bHeld;
    static int s_iLogged = -1;
    if (s_iLogged != (int)abOwn)
    {
        rhi::Log("Shadows: %s", abOwn ? "the port's shadows replace the canopy mask" : "original canopy mask");
        s_iLogged = abOwn;
    }
    if (abOwn && (BSShaderManager::iEnabledPasses & 0x20))
    {
        BSShaderManager::iEnabledPasses &= ~0x20;
        s_bHeld = true;
    }
    else if (!abOwn && s_bHeld)
    {
        BSShaderManager::iEnabledPasses |= 0x20;
        s_bHeld = false;
    }
}
#endif

void __fastcall Main::DrawWorld_UpdateOffscreenBuffers(void* pass)
{
    // GLOBAL PC1.2.1 0x00B333F6 XB1.2.1 ? PC1.2 0x00B333F6 PC1.1 0x00B68EEC PC1.0 0x00B4F234 XB1.0 ?. Name src: inferred
    static bool g_bShadowPassDisabled;
    UInt32 uiFlags = 0;
    bool bMenu = Main::GetSceneIsComplex();
    bool bShadows = BSShaderManager::GetShadows();
    if (bShadows && bMenu)
    {
        BSShaderManager::iEnabledPasses &= ~0x10;
        g_bShadowPassDisabled = bShadows;
        BSShaderManager::GetShadowSceneNode(0)->ReleaseAllShadowMaps();
        BSShaderManager::pTextureManager->SetFrustumShadowTextureCount(NiRenderer::GetRenderer(), 0);
    }
    else if (g_bShadowPassDisabled && !bMenu)
    {
        BSShaderManager::iEnabledPasses |= 0x10;
        g_bShadowPassDisabled = bMenu;
        BSShaderManager::pTextureManager->SetFrustumShadowTextureCount(NiRenderer::GetRenderer(), tes->GetInterior()
            ? Renderer::iActorShadowCountInt.uValue.u : Renderer::iActorShadowCountExt.uValue.u);
    }
    BSShaderManager::GetAccumulator();
#ifdef VIBLIVION
    // Outside the shadow block below: the canopy mask is its own setting and stays on with the actor shadows off.
    SunShadowsCanopyMask(SunShadowsOwnExterior() || PointShadowsEnabled());
#endif
    if (!BSShaderAccumulator::bRequestRenderPassesScenegraph && BSShaderManager::GetShadows())
    {
        BSSimpleList<TESObjectREFR*>* pActors = g_processManager.GetActorsCloseToPlayer();
        ShadowSceneNode* pScene = BSShaderManager::GetShadowSceneNode(0);
        pScene->DisableAllShadowLights();
        SInt32 iMax = tes->GetInterior() ? Renderer::iActorShadowCountInt.uValue.i
            : Renderer::iActorShadowCountExt.uValue.i;
#ifdef VIBLIVION
        bool bSunOwns = SunShadowsOwnExterior();
        if (bSunOwns)
            iMax = 0;
        // The point-light shadows cast the actors into the atlas: one shadow per light, so no projected ones.
        static int s_iPshLogged = -1;
        bool bPshOwns = PointShadowsEnabled();
        if (s_iPshLogged != (int)bPshOwns)
        {
            rhi::Log("Point shadows: %s", bPshOwns ? "the atlas replaces the projected actor shadows"
                                                   : "original projected actor shadows");
            s_iPshLogged = bPshOwns;
        }
        if (bPshOwns)
            iMax = 0;
#endif
        BSShaderManager::pTextureManager->SetFrustumShadowTextureCount(NiRenderer::GetRenderer(), iMax);
        if (!iMax)
        {
            pScene->RemoveAllShadowLights();
        }
        else
        {
            ShadowSceneLight* pPlayerLight = 0;
            SInt32 iCount = 0;
            if ((pPlayer->Is3rdPerson() || GetVanityMode())
                && !(pPlayer->GetHorse() && (pPlayer->GetSitSleepState() == SIT_SLEEP_IS_SITTING || pPlayer->GetSitSleepState() == SIT_SLEEP_WAITING_FOR_SIT_ANIM
                    || pPlayer->GetSitSleepState() == SIT_SLEEP_WANT_TO_STAND))
                && !pPlayer->IsRefractive() && (float)pPlayer->GetActorValue(ActorValue::INVISIBILITY) == 0.0f)
            {
                pPlayerLight = pScene->AddShadowLight(pPlayer->Get3D(false));
                iCount = 1;
            }
            BSSimpleList<TESObjectREFR*>* pIter = pActors;
            do
            {
                Actor* pActor = (Actor*)pIter->m_item;
                if (!pActor || iCount >= iMax)
                    break;
                if (pActor->Get3D() && pActor->HasShadow() && !(pActor->GetHorse() && pActor->GetSitSleepState() == SIT_SLEEP_IS_SITTING)
                    && !pActor->IsRefractive() && (float)pActor->GetActorValue(ActorValue::INVISIBILITY) == 0.0f)
                {
                    pScene->AddShadowLight(pActor->Get3D());
                    iCount++;
                }
                pIter = pIter->m_pkNext;
            } while (pIter);
            pScene->SortShadowLights(pPlayerLight);
            NiAVObject* pFirstPerson = pPlayer->Get3D(true);
            if (pFirstPerson)
            {
                NiCullingProcess* pCuller = Main::spWorldRoot->pCuller;
                pCuller->SetCamera(Main::WorldRootCamera());
                bool bActorsCulled = TESObjectCELL::IsNodeCulled(TESObjectCELL::CCN_ACTOR);
                tes->ShowCellNode(TESObjectCELL::CCN_ACTOR, false, 1);
                bool bWaterCulled = TESObjectCELL::IsNodeCulled(TESObjectCELL::CCN_WATER);
                tes->ShowCellNode(TESObjectCELL::CCN_WATER, false, 1);
                NiAVObject* pSky = tes->GetSky()->GetRoot();
                bool bSkyCulled = pSky->GetAppCulled();
                pSky->SetAppCulled(true);
                bool bFirstCulled = pFirstPerson->GetAppCulled();
                pFirstPerson->SetAppCulled(true);
                NiNode* pGrass = TESTerrainLODManager::GetGrassNode();
                BSFadeNode::bFadeEnabled = false;
                bool bGrassCulled = false;
                if (pGrass)
                {
                    bGrassCulled = pGrass->GetAppCulled();
                    if (!Renderer::bShadowsOnGrass.uValue.b)
                        pGrass->SetAppCulled(true);
                }
                ShadowSceneLight* pLight = pScene->GetFirstShadowLight();
                SInt32 iLights = 0;
                while (pLight)
                {
                    NiLight* pkLight = pLight->GetLight();
                    if (pkLight)
                    {
                        bool bActive = (!(pLight->fShadowFadeElapsed >= BSShaderManager::fShadowFadeTime) || !(pLight->fShadowLODDimmerElapsed <= 0.1)) && (((NiLight*)pLight->GetLight())->m_uFlags & 1);
                        if (bActive)
                        {
                            if (((NiAVObject*)(NiRefObject*)pLight->spShadowScene)->m_uFlags & 1)
                                pLight->SetFadeTarget(0.0f, true);
                            else
                            {
                                if (iLights < iMax)
                                    ((NiLight*)pLight->GetLight())->m_uFlags &= ~1;
                                pLight->SetFadeTarget(0.0f, false);
                            }
                        }
                        if (iLights < iMax && !(((NiLight*)pLight->GetLight())->m_uFlags & 1)
                            && !(((NiAVObject*)(NiRefObject*)pLight->spShadowScene)->m_uFlags & 1))
                        {
                            NiBound kBound = ((NiAVObject*)(NiRefObject*)pLight->spShadowScene)->GetWorldBound();
                            pLight->ComputeWeightedShadowLight(0, kBound.m_kCenter);
                            pLight->TestFrustumCull(*pCuller);
                            if (pLight->usFrustumCull != 0xFF && pLight->fShadowLODDimmerTarget >= 0.05)
                            {
                                iLights++;
                                pLight->InsertUnusedFence();
                                pLight->AddObject((NiAVObject*)(SceneGraph*)Main::spWorldRoot);
                                if (Renderer::bActorSelfShadowing.uValue.b)
                                    pLight->AddObject((NiAVObject*)(NiRefObject*)pLight->spShadowScene);
                                ((ShadowSceneLight*)pLight)->RemoveUnusedGeom();
                            }
                            else
                                ((NiLight*)pLight->GetLight())->m_uFlags |= 1;
                        }
                        else
                            ((NiLight*)pLight->GetLight())->m_uFlags |= 1;
                    }
                    pLight = pScene->GetNextShadowLight();
                }
                if (!bActorsCulled)
                    tes->ShowCellNode(TESObjectCELL::CCN_ACTOR, true, 1);
                if (!bWaterCulled)
                    tes->ShowCellNode(TESObjectCELL::CCN_WATER, true, 1);
                pSky = tes->GetSky()->GetRoot();
                pSky->SetAppCulled(bSkyCulled);
                if (pGrass)
                    pGrass->SetAppCulled(bGrassCulled);
                BSFadeNode::bFadeEnabled = true;
                SetDeviceThreadMode(3);
                pScene->UpdateDynamicShadows(*(NiCullingProcess*)pCuller);
                SetDeviceThreadMode(2);
                pFirstPerson->SetAppCulled(bFirstCulled);
            }
        }
    }
    if (BSShaderManager::bDynamicWindowReflections && (!Interface::GetMenuMode() || Interface::InDialog() || pFaderManager->IsFaderVisible(FADER_TO_BLACK)
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
            || Sky::GetInstance()->bQueuedFullWindowUpdate
#endif
            ))
        Sky::GetInstance()->UpdateInterior(fAnimationMult.uValue.f * appTimer.GetSeconds());
}

class MessageHandler;

// GLOBAL PC1.2.1 0x00B39A60 XB1.2.1 ? PC1.2 0x00B39A60 PC1.1 0x00AF8960 PC1.0 0x00ADFAD8 XB1.0 ?. Name src: inferred
extern Setting* g_apTargetTypeNames[20];

// Releases a held reference and clears it.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void MainShutdown_Release(void*& arpObject)
{
    NiRefObject* pObject = (NiRefObject*)arpObject;
    if (pObject)
    {
        if (!InterlockedDecrement((LONG*)&pObject->m_uiRefCount) && pObject)
            delete pObject;
        arpObject = 0;
    }
}

// Shuts the game down: closes the archives, saves and frees the input, frees the scene roots and deletes the
// generated settings.
// FUNCTION PC1.2.1 0x0040C350 XB1.2.1 0x82115C28 PC1.2 0x0040C320 PC1.1 0x0040D070 PC1.0 0x0040D1A0 XB1.0 ?.
Main::~Main()
{
    ArchiveManager::CloseAll();
#ifndef XENON // the Xbox keeps no control bindings in the INI
    ((Controls*)pControls)->SaveControls();
#endif
    Main::pLandLOD = 0;
    Main::pObjectLOD = 0;
    Main::pMagicProjectile = 0;
    Controls* pOldControls = (Controls*)pControls;
    if (pOldControls)
        delete pOldControls;
    pControls = 0;
    // 1.2 change: the audio manager is no longer freed here.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    AudioManager* pOldAudioManager = pAudioManager;
    if (pOldAudioManager)
        delete pOldAudioManager;
    pAudioManager = 0;
#endif
#ifndef XENON // no scene graph debug window on the Xbox
    delete (NiTreeCtrl*)g_pkCaptureTarget;
#endif
    Main::spWorldRoot = 0;
    Main::spSkyRoot = 0;
    Main::spWeatherRoot = 0;
    Main::spWireframe = 0;
    Main::spFog = 0;
    Main::spMenuBGTexture = 0;
    Main::spMenuBGGeometry = 0;
    if (MessageHandler::pHandler && !MessageHandler::pHandler->bStatic)
        delete MessageHandler::pHandler;
    for (UInt32 i = 0; i < 3; i++)
    {
        SettingT<GameSettingCollection>* pSetting = (SettingT<GameSettingCollection>*)psDevice[i];
        if (pSetting)
            delete pSetting;
    }
    for (UInt32 i = 0; i < 0xEE; i++)
        delete (SettingT<GameSettingCollection>*)psKeyboard[i];
    for (UInt32 i = 0; i < 9; i++)
        delete (SettingT<GameSettingCollection>*)psMouse[i];
    for (UInt32 i = 0; i < 8; i++)
        delete (SettingT<GameSettingCollection>*)psJoystick[i];
    for (UInt32 i = 0; i < 29; i++)
        delete (SettingT<GameSettingCollection>*)psUserActions[i];
    for (UInt32 i = 0; i < 6; i++)
        delete (SettingT<GameSettingCollection>*)psWeaponTypes[i];
    for (UInt32 i = 0; i < 20; i++)
        delete (SettingT<GameSettingCollection>*)g_apTargetTypeNames[i];
    for (UInt32 i = 0; i < 31; i++)
        delete (SettingT<GameSettingCollection>*)psXboxGamepadText[i];
    for (UInt32 i = 0; i < 6; i++)
        delete (SettingT<GameSettingCollection>*)pfEnchantEffectLimits[i];
}

// WinMain: the game's entry point. It sets up the save and INI paths, the memory pools, the window and the
// game systems, runs the message and frame loop, and shuts the game down.
extern SettingT<INISettingCollection> sStartingWorld;
extern SettingT<INISettingCollection> sStartingCellX;
extern SettingT<INISettingCollection> sStartingCellY;
extern SettingT<INISettingCollection> bUseHardDriveCache;
extern SettingT<INISettingCollection> bDisplayLODLandINI;
extern SettingT<INISettingCollection> fLocalTreeMipMapLODBiasINI;
extern SettingT<INISettingCollection> fLODTreeMipMapLODBiasINI;
extern SettingT<INISettingCollection> sCopyProtectionTitle;
extern SettingT<INISettingCollection> sCopyProtectionMessage;
extern SettingT<INISettingCollection> sCopyProtectionTitle2;
extern SettingT<INISettingCollection> sCopyProtectionMessage2;
extern SettingT<INISettingCollection> uGridsToLoad;

// The INI file name, "Oblivion.ini".
// GLOBAL PC1.2.1 0x00B02C84 XB1.2.1 ? PC1.2 0x00B02C84 PC1.1 0x00AC4AFC PC1.0 0x00AAF508 XB1.0 ?. Name src: OR PDB
const char* pAppININame = "Oblivion.ini";
// Whether the game disc was found.
// GLOBAL PC1.2.1 0x00B33394 XB1.2.1 ? PC1.2 0x00B33394 PC1.1 0x00AEAA80 PC1.0 0x00AD5170 XB1.0 ?. Name src: inferred
char g_cCDDrive;
// GLOBAL PC1.2.1 0x00B02020 XB1.2.1 ? PC1.2 0x00B02020 PC1.1 0x00AC3EC0 PC1.0 0x00AAE940 XB1.0 ?. Name src: inferred
extern MemoryHeap g_formHeap;
// The registry and INI setting collections. Declared as raw storage: the collections are abstract in our headers.
// GLOBAL PC1.2.1 0x00B3BD00 XB1.2.1 0x82AF34FC PC1.2 0x00B3BD00 PC1.1 0x00AFE438 PC1.0 0x00AE4C60 XB1.0 ?. Name src: inferred
extern ProcessLists g_processManager;
// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);
// The per-thread flags block.

// INI settings.
extern SettingT<INISettingCollection> sStartingCell;

const char* GetWarningFileName();
void FormHeap_Free(void* apMemory);
void (SendInitFlowMessage)(const char* format, ...);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
float ShaderTimer(bool abFrame);
#else
float ShaderTimer(bool abFrame, bool abGameTime);
#endif
void DestroyTreeManager();
// Lost-device notification of the renderer and frame hook; nothing to do. Folded with every return-true
// function.
// Name src: inferred.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool BSShader_vfunc_26_True(bool abArg)
{
    return true;
}

// Whether the cursor is shown over the window frame.
// GLOBAL PC1.2.1 0x00B02F99 XB1.2.1 ? PC1.2 0x00B02F99 PC1.1 0x00AEAD10 PC1.0 0x00AD5400 XB1.0 ?. Name src: inferred
bool g_bCursorShown;
// Set when the window loses activation.
// GLOBAL PC1.2.1 0x00B333F5 XB1.2.1 ? PC1.2 0x00B333F5 PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
bool g_bWindowDeactivated;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void Main::SetActive(bool abValue)
{
    Controls*& rpControls = pControls;
    if (rpControls)
    {
#ifdef XENON // the pads keep no keystroke buffer to clear
        rpControls->Poll(0.0f, false, true);
#else
        rpControls->ClearKeystrokes();
        rpControls->Poll();
#endif
    }
#ifdef VIBLIVION
    // Always-active runs (bAlwaysActive, or the harness's) keep playing unfocused; pausing the timer there froze loading
    // fades mid-way.
    if (!FpsUnlock::QAlwaysActive())
#endif
    {
        if (abValue)
            appTimer.Enable();
        else
            appTimer.Disable();
    }
    bGameActive = abValue;
}

// The main window's message handler: quits on WM_DESTROY, pauses the input and timer while inactive, shows the
// cursor over the frame only, and passes the mouse to the game.
#ifndef XENON // no Xbox counterpart (PC-only API)
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004060F0 XB1.2.1 - PC1.2 0x004060C0 PC1.1 0x004059D0 PC1.0 0x00405B00 XB1.0 -.
LRESULT CALLBACK WinProc(HWND ahWnd, UINT aiMsg, WPARAM awParam, LPARAM alParam)
{
    switch (aiMsg)
    {
    case WM_ACTIVATE:
        switch (LOWORD(awParam))
        {
        case WA_ACTIVE:
        case WA_CLICKACTIVE:
            if (!HIWORD(awParam) && appMain)
            {
                appMain->SetActive(true);
            }
            break;
        case WA_INACTIVE:
            if (appMain && !spcameraPath)
            {
                appMain->SetActive(false);
            }
            break;
        }
        return 0;
    case WM_WINDOWPOSCHANGED:
        if (Renderer::GetNIRenderer())
        {
            WINDOWPOS* pPos = (WINDOWPOS*)alParam;
            Renderer::Reposition(pPos->x, pPos->y);
        }
        break;
    case WM_DESTROY:
        if (appMain)
        {
            appMain->bQuitGame = 1;
        }
        break;
    case WM_ERASEBKGND:
        if (Renderer::hRendererWnd == ahWnd)
            return 1;
        break;
    case WM_NCHITTEST:
    {
        LRESULT iHit = DefWindowProcA(ahWnd, WM_NCHITTEST, awParam, alParam);
        if (appMain && appMain->GetControls())
        {
            if (iHit != HTCLIENT)
            {
                if (!g_bCursorShown)
                {
                    ShowCursor(TRUE);
                    g_bCursorShown = true;
                    return iHit;
                }
            }
            else
            {
                if (g_bCursorShown)
                {
                    while (ShowCursor(FALSE) > 0)
                        ;
                    g_bCursorShown = false;
                }
            }
        }
        return iHit;
    }
    case WM_MOUSEMOVE:
        if (appMain->WmMouseMove(LOWORD(alParam), HIWORD(alParam)))
            return 0;
        break;
    case WM_NCACTIVATE:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
        if (!awParam)
            g_bWindowDeactivated = true;
#endif
        break;
    case WM_SYSKEYUP:
        return 0;
    }
    return DefWindowProcA(ahWnd, aiMsg, awParam, alParam);
}
#endif // !XENON

#ifdef VIBLIVION_SDL
// WinProc's cases as SDL window events. Cursor hiding and WM_ERASEBKGND are SDL's.
struct PortMainEvents
{
    static void Activate(bool abActive)
    {
        if (!appMain)
            return;
        if (abActive)
            appMain->SetActive(true);
        else
        {
            g_bWindowDeactivated = true;
            if (!spcameraPath)
                appMain->SetActive(false);
        }
    }

    static void Moved(SInt32 aiX, SInt32 aiY)
    {
        if (Renderer::GetNIRenderer())
            Renderer::Reposition(aiX, aiY);
    }

    static void Quit()
    {
        if (appMain)
            appMain->bQuitGame = 1;
    }

    static bool MouseMove(SInt32 aiX, SInt32 aiY)
    {
        return appMain && appMain->WmMouseMove(aiX, aiY);
    }
};
#endif

// GLOBAL PC1.2.1 0x00B07D28 XB1.2.1 ? PC1.2 0x00B07D28 PC1.1 0x00AF1A08 PC1.0 0x00AD9ED8 XB1.0 ?. Name src: inferred
extern RegSettingCollection g_kRegSettingCollection;
// Releases the root of a 3D model when its last reference goes.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void ReleaseModelRoot(NiAVObject* apObject)
{
    if (!apObject)
        return;
    NiNode* pNode = apObject->IsNode();
    if (pNode && pNode->GetParent())
        NiPointer<NiAVObject> spDetached = pNode->GetParent()->DetachChild(apObject);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSSearchPath::InitCallback()
{
    NiStream::ms_pfnCreateSearchPath = (NiStream::CreateSearchPathFunction)GetBSSearchPath;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void FileFinder::Close()
{
    delete FileFinder::pFinder;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void FileFinder::AddPath(const char* apPath)
{
    if (FileFinder::pFinder)
        FileFinder::pFinder->_AddPath(apPath);
}
// Deletes the log files of the previous run.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void MessageHandler::Open()
{
    DeleteFileA(GetWarningFileName());
    DeleteFileA(GetProgramFlowFileName());
    DeleteFileA(GetProgrammerOutputFileName());
}

#ifndef XENON // the Xbox body has no window, INI path or disc checks and starts its own storage, launch data and threads
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0040DF80 XB1.2.1 - PC1.2 0x0040DF50 PC1.1 0x0040DB20 PC1.0 0x0040DC50 XB1.0 -.
int WINAPI WinMain(HINSTANCE hInInstance, HINSTANCE hPrevInstance, LPSTR pCmdLine, int nCmdShow)
{
#if defined(VIBLIVION) && !defined(__SWITCH__)
    // The launcher (openspec: launcher) before anything else; development runs pass straight through.
    if (!launcher::Run())
        return 0;
#endif
#ifdef VIBLIVION_DEV_TOOLS
    coop::engine::ParseCommandLine(pCmdLine);   // --coop-host / --coop-join (src/Coop; development builds for now)
#endif
#ifdef VIBLIVION
    rhi::SetCacheTag(launcher::ReleaseVersion().c_str());   // a release keeps its own pipeline cache file
    for (int i = 0; i < 3; i++)   // the launcher's fonts for the renderer's boot screen (openspec: loading-screen)
    {
        const unsigned char* pFont = nullptr;
        int iFontSize = 0;
        if (launcher::Fonts::Embedded(i, &pFont, &iFontSize))
            rhi::SetBootFont((rhi::BootFontKind)i, pFont, iFontSize);
    }
    FpsUnlock::Init();
#endif
#ifdef VIBLIVION_OBSE
    OBSEHooks::Init();
#endif
    char acIniPath[0x104];
    char acPath[0x104];
    sprintf(acIniPath, ".\\%s", pAppININame);
    if (GetPrivateProfileInt("General", "bUseMyGamesDirectory", 1, acIniPath))
    {
        acIniPath[0] = 0;
        SHGetFolderPathA(0, CSIDL_LOCAL_APPDATA, 0, 0, acPath);
        strcat(acPath, "\\Oblivion\\");
        CreateDirectoryA(acPath, 0);
        strcpy(BSUtilities::pLocalAppDataPath, acPath);
        SHGetFolderPathA(0, CSIDL_PERSONAL, 0, 0, acPath);
        strcat(acPath, "\\My Games\\");
        CreateDirectoryA(acPath, 0);
        strcat(acPath, "Oblivion\\");
        CreateDirectoryA(acPath, 0);
        strcpy(BSUtilities::pPersonalPath, acPath);
    }
    else
    {
        strcpy(BSUtilities::pLocalAppDataPath, ".\\");
        strcpy(BSUtilities::pPersonalPath, ".\\");
    }
    strcpy(acIniPath, BSUtilities::pPersonalPath);
    strcat(acIniPath, pAppININame);
    MessageHandler::Open();
    if (_access(acIniPath, 0) == -1)
    {
        strcpy(acPath, "Oblivion_default.ini");
        CopyFileA(acPath, acIniPath, TRUE);
    }

    // The disc checks. Without it the source is the unpatched compile the matcher compares against.
#ifdef GOG
    FindGameDisc();
    if (false)
#else
    if (!FindGameDisc())
#endif
    {
        char acValue[0x400];
        GetPrivateProfileString("CopyProtectionStrings", "sCopyProtectionTitle",
            sCopyProtectionTitle.uValue.str, acValue, 0x400, acIniPath);
        (Setting&)sCopyProtectionTitle = acValue;
        GetPrivateProfileString("CopyProtectionStrings", "sCopyProtectionMessage",
            sCopyProtectionMessage.uValue.str, acValue, 0x400, acIniPath);
        (Setting&)sCopyProtectionMessage = acValue;
        MessageBoxA(0, sCopyProtectionMessage.uValue.str,
            sCopyProtectionTitle.uValue.str, MB_ICONERROR | MB_TOPMOST);
        return 0;
    }
#ifdef GOG
    while (false)
#else
    while (!g_cCDDrive)
#endif
    {
        char acValue[0x400];
        GetPrivateProfileString("CopyProtectionStrings", "sCopyProtectionTitle2",
            sCopyProtectionTitle2.uValue.str, acValue, 0x400, acIniPath);
        (Setting&)sCopyProtectionTitle2 = acValue;
        GetPrivateProfileString("CopyProtectionStrings", "sCopyProtectionMessage2",
            sCopyProtectionMessage2.uValue.str, acValue, 0x400, acIniPath);
        (Setting&)sCopyProtectionMessage2 = acValue;
        if (MessageBoxA(0, sCopyProtectionMessage2.uValue.str,
                sCopyProtectionTitle2.uValue.str,
                MB_RETRYCANCEL | MB_ICONWARNING | MB_TOPMOST) == IDCANCEL)
            return 0;
        FindGameDisc();
    }

    HWND hRunning = FindWindowA(pAppClassName, 0);
#ifdef VIBLIVION
    // harness runs in separate folders, side by side; TES4_ALLOW_MULTI is the old name
    if (GetEnvironmentVariableA("VIBLIVION_ALLOW_MULTI", 0, 0) || GetEnvironmentVariableA("TES4_ALLOW_MULTI", 0, 0))
        hRunning = 0;
#endif
    if (hRunning)
    {
        SetForegroundWindow(hRunning);
        return 0;
    }
    DontRunFromTheNetwork(pAppClassName);
    // Pools of the form heap: block size, pool size and name.
    g_formHeap.CreatePool(8, 0xC00000, "Default Pool 8");
    g_formHeap.CreatePool(12, 0x800000, "Default Pool 12");
    g_formHeap.CreatePool(16, 0x400000, "Default Pool 16");
    g_formHeap.CreatePool(20, 0x400000, "Default Pool 20");
    g_formHeap.CreatePool(24, 0x800000, "Default Pool 24");
    g_formHeap.CreatePool(28, 0x400000, "Default Pool 28");
    g_formHeap.CreatePool(32, 0x800000, "Default Pool 32");
    g_formHeap.CreatePool(36, 0x400000, "Default Pool 36");
    g_formHeap.CreatePool(40, 0x400000, "Default Pool 40");
    g_formHeap.CreatePool(44, 0x400000, "Default Pool 44");
    g_formHeap.CreatePool(56, 0x2000000, "Default Pool 56");
    g_formHeap.CreatePool(68, 0x400000, "Default Pool 68");
    g_formHeap.CreatePool(72, 0x800000, "Default Pool 72");
    g_formHeap.CreatePool(96, 0x800000, "Default Pool 96");
    g_formHeap.CreatePool(100, 0x800000, "Default Pool 100");
    g_formHeap.CreatePool(48, 0x200000, "Default Pool 48");
    g_formHeap.CreatePool(52, 0x400000, "Default Pool 52");
    g_formHeap.CreatePool(64, 0x400000, "Default Pool 64");
    g_formHeap.CreatePool(80, 0x400000, "Default Pool 80");
    g_formHeap.CreatePool(92, 0x400000, "Default Pool 92");
    g_formHeap.CreatePool(108, 0x400000, "Default Pool 108");
    g_formHeap.CreatePool(120, 0x400000, "Default Pool 120");
    g_formHeap.CreatePool(200, 0x800000, "Default Pool 200");
    g_formHeap.CreatePool(0xD8, 0x400000, "NiGeometry Pool");
    g_formHeap.CreatePool(0xF4, 0x400000, "NiNode Pool");
    g_formHeap.CreatePool(0x100, 0x800000, "Default Pool 256");
    g_formHeap.CreatePool(0x108, 0x400000, "BSFadeNode Pool");
    g_memoryHeapCallback = (MemoryHeapCallback)HandleOutOfMemory;
    NiStaticDataManager::Init();
    NiSourceTexture::ms_bDestroyAppData = true;
    BSStream::InitLoaders();
    BSSearchPath::InitCallback();
    new SoundCollisionListener;
    new FileFinder;
    FileFinder::AddPath("Data");
    spTexturePalette = new BSTexturePalette(0x3F1);
    NiTexturePalette::k_pGlobalPalette = spTexturePalette;
    g_kRegSettingCollection.ReadSettingsFromFile("Software\\Bethesda Softworks\\Oblivion");
#ifdef VIBLIVION
    PlayerOptions::BeforeIniLoad();
#endif
    SettingT<INISettingCollection>::stCollection.ReadSettingsFromFile(acIniPath);
#ifdef VIBLIVION
    PlayerOptions::AfterIniLoad();
    modoverlay::Init(BSUtilities::pLocalAppDataPath);
#endif
    ReadBlendSettings();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    FileFinder::CreateFileLoader();
#endif
    ArchiveManager::OpenMasterArchives();

#ifdef VIBLIVION_SDL
    port::WindowCallbacks kCallbacks = { PortMainEvents::Activate, PortMainEvents::Moved, PortMainEvents::Quit,
        PortMainEvents::MouseMove };
    HWND hWnd = (HWND)port::CreateMainWindow(pAppClassName, hInInstance, kCallbacks);
#else
    WNDCLASSA kClass;
    kClass.style = CS_HREDRAW | CS_VREDRAW;
    kClass.lpfnWndProc = WinProc;
    kClass.cbClsExtra = 0;
    kClass.cbWndExtra = 0;
    kClass.hInstance = hInInstance;
    kClass.hIcon = LoadIconA(hInInstance, MAKEINTRESOURCEA(0x65));
    kClass.hCursor = 0;
    kClass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    kClass.lpszMenuName = 0;
    kClass.lpszClassName = pAppClassName;
    RegisterClassA(&kClass);
    RECT kRect;
    kRect.left = 0;
    kRect.top = 0;
    kRect.right = 320;
    kRect.bottom = 240;
    AdjustWindowRect(&kRect, WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, FALSE);
    HWND hWnd = CreateWindowExA(0, pAppClassName, pAppClassName,
        WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, 0, 0, kRect.right - kRect.left,
        kRect.bottom - kRect.top, 0, 0, hInInstance, 0);
#endif
    appMain = new Main(hWnd, hInInstance);
    pFaderManager = new FaderManager;

    SendInitFlowMessage("Initializing Renderer...");
    appMain->InitRenderer();
    NiTexture::bLoadDirectToRenderer = true;
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->AddLostDeviceNotificationFunc(
        (NiDX9Renderer::LOSTDEVICENOTIFYFUNC)BSShader_vfunc_26_True, 0);
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->AddResetNotificationFunc((NiDX9Renderer::RESETNOTIFYFUNC)Main::ResetDeviceCallback, 0);
    BSFaceGenManager::InitializeSystem();

    SendInitFlowMessage("Initializing Shader System...");
#ifdef VIBLIVION
    g_pfnShaderLog = ShaderLogVarArgs;
#else
    g_pfnShaderLog = (void (*)(const char*, ...))ShaderErrorWarning;
#endif
    BSShaderManager::bImageSpaceEffects = Renderer::QDoImageSpaceEffects();
    g_pTexturePalette = spTexturePalette;
    BSShaderManager::pTimerFunction = ShaderTimer;
    BSShaderManager::SetGethitShaderParam(Renderer::fIniGetHitShader_HitTexOffset.uValue.f, Renderer::fIniGetHitShader_BlockedTexOffset.uValue.f,
        Renderer::fIniGetHitShader_BlurAmount.uValue.f);
    BSShaderManager::fLocalTreeMipMapLODBias = fLocalTreeMipMapLODBiasINI.uValue.f;
    BSShaderManager::fLODTreeMipMapLODBias = fLODTreeMipMapLODBiasINI.uValue.f;
    g_bShaderCacheFallback = bUseHardDriveCache.uValue.b;
    BSShaderManager::bDisplayLODLand = bDisplayLODLandINI.uValue.b;
    g_bUseLocalMapShader = Renderer::bUseLocalMapShader.uValue.b;
    if (BSShaderManager::bHDR)
    {
        g_fSpeedTreeSpecMult = Renderer::fIniSISpecularMultHDR.uValue.f;
        g_fSIEmitMult = Renderer::fIniSIEmmisiveMultHDR.uValue.f;
        BlurShader::iBlendType = (BlurShader::eBlendType)Renderer::iIniBlendTypeHDR.uValue.u;
        HDRShader::iBlurPasses = Renderer::iIniBlurPassesHDR.uValue.i;
        HDRShader::fBlurRadius = Renderer::fIniBlurRadiusHDR.uValue.f;
        HDRShader::iBlurPassesInterior = Renderer::iIniBlurPassesHDRInterior.uValue.i;
        HDRShader::fBlurRadiusInterior = Renderer::fIniBlurRadiusHDRInterior.uValue.f;
        HDRShader::fBrightClamp = Renderer::fBrightClamp.uValue.f;
        HDRShader::fBrightClampInterior = Renderer::fBrightClampInterior.uValue.f;
        HDRShader::fBrightScale = Renderer::fBrightScale.uValue.f;
        HDRShader::fBrightScaleInterior = Renderer::fBrightScaleInterior.uValue.f;
        HDRShader::fEyeAdaptSpeed = Renderer::fEyeAdaptSpeed.uValue.f;
        HDRShader::fEyeAdaptSpeedInterior = Renderer::fEyeAdaptSpeedInterior.uValue.f;
        HDRShader::fEmissiveHDRMult = Renderer::fEmissiveHDRMult.uValue.f;
        HDRShader::fEmissiveHDRMultInterior = Renderer::fEmissiveHDRMultInterior.uValue.f;
        HDRShader::fUpperLUMClamp = Renderer::fUpperLUMClamp.uValue.f;
        HDRShader::fUpperLUMClampInterior = Renderer::fUpperLUMClampInterior.uValue.f;
        HDRShader::fTargetLUM = Renderer::fTargetLUM.uValue.f;
        HDRShader::fTargetLUMInterior = Renderer::fTargetLUMInterior.uValue.f;
        SkyShader::fSunBrightness = Renderer::fIniSunBrightnessHDR.uValue.f;
        SkyShader::fSkyBrightness = Renderer::fIniSkyBrightnessHDR.uValue.f;
    }
    else
    {
        BSShaderManager::SetImageSpaceGlowParam(Renderer::iIniBlendType.uValue.u, Renderer::iIniBlurPasses.uValue.u,
            Renderer::fIniBlurRadius.uValue.f, Renderer::fIniAlphaAddInterior.uValue.f,
            Renderer::fIniAlphaAddExterior.uValue.f, Renderer::iIniBlurTexSize.uValue.u);
        SkyShader::fSunBrightness = Renderer::fIniSunBrightness.uValue.f;
        SkyShader::fSkyBrightness = Renderer::fIniSkyBrightness.uValue.f;
        g_fSpeedTreeSpecMult = Renderer::fIniSISpecularMult.uValue.f;
        g_fSIEmitMult = Renderer::fIniSIEmmisiveMult.uValue.f;
    }
#ifdef VIBLIVION
    Main::ApplyBloomOverHDR();
#endif

    appMain->InitSceneGraph();
    appMain->SetActive(true);
    InitBinkSound();
    MoviePlayer::StartSequence(MoviePlayer::sIntroSequence.uValue.str, false, -1);
    BSFaceGenManager::SetCamera((NiCamera*)Main::WorldRootCamera());
    BSTreeManager::pWorldCamera = (NiCamera*)Main::WorldRootCamera();
    AStarWorld::Initialize();
    PathBuilder::Initialize();
    Interface::Init(true);
    appMain->InitTES(Main::spWorldRoot);
    BSTreeManager::Create(false);

    NiPoint3 kPos;
    kPos.x = 2048.0f;
    kPos.y = 2048.0f;
    kPos.z = 128.0f;
    tes->SetWorldSpace((TESWorldSpace*)pDataHandler->GetWorldSpaceList()->m_item);
    pPlayer->Preload1stPersonAnimsFileList();
    ArchiveManager::CleanupArchiveStringsAfterStartup();
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
    pSaveLoadGame->m_bAllowChanges = 1;
#else
    TLS_BYTE(0x185) = 1;
#endif

    SendInitFlowMessage("Initializing Actor Locations...");
    g_processManager.InitPackageLocations();
    pDataHandler->UpdateAutoCalcNPCs();

    SendInitFlowMessage("Loading initial area...");
    bool bCell = strlen(sStartingCell.uValue.str) != 0;
    if (bCell || (strlen(sStartingCellX.uValue.str)
            && strlen(sStartingCellY.uValue.str)))
    {
        TESObjectCELL* pCell = 0;
        if (bCell)
        {
            pCell = pDataHandler->GetCellByEditorID(sStartingCell.uValue.str);
            if (!pCell)
            {
                SInt32 iX = 0;
                SInt32 iY = 0;
                TESWorldSpace* pWorld = pDataHandler->GetExtCellDataFromFileByEditorID(sStartingCell.uValue.str, iX, iY);
                if (pWorld)
                {
                    tes->SetWorldSpace(pWorld);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    kPos.x = (float)(iX << 12) + 2048.0f;
                    kPos.y = (float)(iY << 12) + 2048.0f;
#else
                    kPos.x = (float)(iX << 12) + 2048.0;
                    kPos.y = (float)(iY << 12) + 2048.0;
#endif
                    kPos.z = 0.0f;
                    tes->LeaveInterior(&kPos);
                    pCell = pDataHandler->GetCellFromCellCoord(iX, iY, pWorld, 0);
                }
            }
        }
        else
        {
            SInt32 iX = atol(sStartingCellX.uValue.str);
            SInt32 iY = atol(sStartingCellY.uValue.str);
            BSSimpleList<TESWorldSpace*>* pNode = pDataHandler->GetWorldSpaceList();
            TESWorldSpace* pWorld = pNode->m_item;
            while (pNode)
            {
                if (!pNode->m_pkNext && !pNode->m_item)
                    break;
                TESWorldSpace* pItem = (TESWorldSpace*)pNode->m_item;
                if (!_stricmp(pItem->GetFormEditorID(), sStartingWorld.uValue.str))
                {
                    pWorld = pItem;
                    break;
                }
                pNode = pNode->m_pkNext;
            }
            if (pWorld)
            {
                pCell = pWorld->LoadCell(iX, iY);
                if (!pCell)
                    pCell = pDataHandler->GetCellFromCellCoord(iX, iY, pWorld, 1);
            }
        }
        if (pCell)
        {
            if (pCell->GetInterior())
                tes->LoadInterior(pCell, &kPos);
            else
            {
                tes->SetWorldSpace(pCell->GetWorldSpace());
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                kPos.x = (float)(pCell->GetDataX() << 12) + 2048.0f;
                kPos.y = (float)(pCell->GetDataY() << 12) + 2048.0f;
#else
                kPos.x = (float)(pCell->GetDataX() << 12) + 2048.0;
                kPos.y = (float)(pCell->GetDataY() << 12) + 2048.0;
#endif
                kPos.z = 0.0f;
            }
        }
        else if (sStartingCell.uValue.str && *sStartingCell.uValue.str)
            Warning("Could not find starting cell '%s'.", sStartingCell.uValue.str);
        else if (sStartingCellX.uValue.str && sStartingCellY.uValue.str
            && *sStartingCellX.uValue.str && *sStartingCellY.uValue.str)
        {
            if (sStartingWorld.uValue.str && *sStartingWorld.uValue.str)
                Warning("Could not find starting cell (%s, %s) in worldspace '%s'.",
                    sStartingCellX.uValue.str, sStartingCellY.uValue.str,
                    sStartingWorld.uValue.str);
            else
                Warning("Could not find starting cell (%s, %s) in default Tamriel worldspace",
                    sStartingCellX.uValue.str, sStartingCellY.uValue.str);
        }
        else
            Warning("Could not find starting cell for INI data.");
        pDataHandler->SetMasterFileLargeBuffer((UInt32)-1);
        tes->InitGridCells(&kPos, true);
        tes->GetGridCellA()->AttachAllLand3D();
    }

    SendInitFlowMessage("Placing player...");
    TESObjectCELL* pStartCell = tes->GetInterior();
    NiPoint3 kRot;
    kRot.x = NiPoint3::ZERO.x;
    kRot.y = NiPoint3::ZERO.y;
    kRot.z = NiPoint3::ZERO.z;
    if (!pStartCell)
    {
        UInt32 uiCenter = uGridsToLoad.uValue.u >> 1;
        pStartCell = tes->GetGridCell(uiCenter, uiCenter)->pCell;
    }
    if (pStartCell)
        pStartCell->GetCOCPlacementInfo(kPos, kRot);
    pPlayer->SetHeading(kRot.z);
    pPlayer->SetPosition(kPos);
    if (pStartCell)
    {
        pStartCell->AddReference(pPlayer);
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
        pPlayer->Get3D(false)->UpdateProperties();
        BSShaderManager::GetShadowSceneNode(0)->AddShadowLight(pPlayer->Get3D(false));
    }
    pPlayer->InitScript();
    NiAVObject* pChild = Main::spWorldRoot->GetCameraRoot();
    pChild->SetTranslate(kPos);
    pChild = Main::spWorldRoot->GetCameraRoot();
    pChild->m_kLocal.m_Rotate = pPlayer->GetOrientation();
    pChild = Main::spWorldRoot->GetCameraRoot();
    pChild->Update(0.0f, true);
    Interface::InitSecond();
    for (BSSimpleList<SpellItem*>* pSpell = pPlayer->GetActorBase(false)->GetSpellList(); pSpell;
         pSpell = pSpell->m_pkNext)
    {
        if (!pSpell->m_pkNext && !pSpell->m_item)
            break;
        SpellItem* pItem = pSpell->m_item;
        if (((MagicItem*)pItem)->GetAssociatedSkill() == ActorValue::RESTORATION)
        {
            pPlayer->SetSelectedScroll(0);
            pPlayer->SetSelectedSpell(pItem ? (MagicItem*)pItem : 0);
            break;
        }
    }
    pPlayer->SaveInitialState();
    appMain->bOnIdle = 1;
    ArchiveManager::SetStartupFinished();
    if (!pPlayer->GetParentCell())
    {
        pDataHandler->SetMasterFileLargeBuffer((UInt32)-1);
        tes->ShowLoadingMenu(false, false, 0);
        MainMenu::Create();
        MoviePlayer::WaitForSequenceToEnd();
        BSRenderedTexture::Start(7, 0);
        EndAndDisplayFrame();
        BSShader_vfunc_26_True(false);
        MainMenu::PlayMainMenuMusic();
        MoviePlayer::Play(MoviePlayer::sMainMenuMovieIntro.uValue.str, true, true, false, false, false, false);
        MainMenu::StartTitleFade();
        MoviePlayer::bSuspendRendererForMovieLoad = false;
        BSShader_vfunc_26_True(true);
    }
    else
        MoviePlayer::WaitForSequenceToEnd();

    SendInitFlowMessage("Begin Idle loop...");
#ifndef VIBLIVION_SDL
    MSG kMsg;
    memset(&kMsg, 0, sizeof(kMsg));
    HWND hMainWnd = (HWND)appMain->GetWindow();
#endif
    for (;;)
    {
#ifdef VIBLIVION_SDL
        port::PumpEvents();
        if (appMain->bQuitGame)
            break;
        if (!port::IsWindowActive() && !tes->bRunningCellTests && !tes->bRunningCellTests2
#else
        while (PeekMessageA(&kMsg, 0, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&kMsg);
            DispatchMessageA(&kMsg);
        }
        if (GetActiveWindow() != hMainWnd && !tes->bRunningCellTests && !tes->bRunningCellTests2
#endif
            && !spcameraPath
#ifdef VIBLIVION
            && !FpsUnlock::QAlwaysActive()
#endif
            )
            Sleep(50);
        else if (((NiD3DRenderer*)NiRenderer::GetRenderer())->GetD3DDevice()->TestCooperativeLevel() < 0)
        {
            NiD3DRenderer* pRenderer = ((NiD3DRenderer*)NiRenderer::GetRenderer());
            if (pRenderer->GetOffScreenFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME && pRenderer->GetFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME && pRenderer->Do_BeginFrame())
                pRenderer->m_eOffScreenFrameState = NiRenderer::FRAMESTATE_INSIDE_FRAME;
            pRenderer = ((NiD3DRenderer*)NiRenderer::GetRenderer());
            if (pRenderer->GetOffScreenFrameState() == NiRenderer::FRAMESTATE_INSIDE_FRAME && pRenderer->GetFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME && pRenderer->Do_EndFrame())
                pRenderer->m_eOffScreenFrameState = NiRenderer::FRAMESTATE_OUTSIDE_FRAME;
            if (((NiD3DRenderer*)NiRenderer::GetRenderer())->GetD3DDevice()->TestCooperativeLevel() >= 0
                && tes->pWaterSystem && TESWaterSystem::GetWaterEnabled() && !pSaveLoadGame->GetLoading())
                ((TESWaterSystem*)tes->GetWaterSystem())->UpdateWaterDepth();
            Sleep(50);
        }
        else
            appMain->OnIdle();

        if (appMain->bQuitGame)
            break;
        if (!appMain->bResetGame)
            continue;

        // Back to the main menu: unload the world and restore the player's starting state.
        Repro::OnWorldReplaced();
        appMain->GetAudioManager()->MediaClose();
        if (pPlayer->GetParentCell())
            pPlayer->GetParentCell()->RemoveReference(pPlayer);
        ReleaseModelRoot(pPlayer->Get3D(true));
        ReleaseModelRoot(pPlayer->Get3D(false));
        tes->ClearAllCells(false, false);
        tes->iCurrentGridX = 0x7FFFFFFF;
        tes->iCurrentGridY = 0x7FFFFFFF;
        UInt32 uiFlags = pSaveLoadGame->GetChangeFlags(pPlayer, 0);
        pSaveLoadGame->SetLoading(true);
        pSaveLoadGame->RevertCurrentChanges(false);
        pPlayer->Set3D(0);
        ((TESNPC*)pPlayer->GetObjectReference())->ClearHead();
        pPlayer->ClearProcessItems();
        if (pPlayer->pCurrentProcess)
            pPlayer->pCurrentProcess->SetLightingShaderProperty(0);
        pPlayer->RestoreInitialState(uiFlags);
        pSaveLoadGame->CleanupMaps();
        pSaveLoadGame->PerformDeferredDeletions();
        pSaveLoadGame->SetLoading(false);
        pSaveLoadGame->PerformDeferredInitActorPackages();
        g_processManager.InitPackageLocations();
        pDataHandler->UpdateAutoCalcNPCs();
        Interface::CloseAllSupportMenus(false);
        MainMenu::PlayMainMenuMusic();
        MainMenu::Create();
        appMain->SetGame();
    }

    // Shutdown.
    Repro::Shutdown();   // a running repro script's settings must not reach the INI written below
    appMain->bOnIdle = 0;
    if (NiParallelUpdateTaskManager::ms_pkManager)
        NiParallelUpdateTaskManager::Shutdown();
    pModelLoader->CancelAllFiles();
    MoviePlayer::Shutdown();
    AStarWorld::Release();
    PathBuilder::Release();
    PathHigh::ClearCachedStraightPaths();
    PathHigh::ClearCachedStandPoints();
    Main::FreeMenuRootNode();
    Main::FreeMenuRootNode3D();
    SpectatorEventsRunning.RemoveAllSpectatorEvents();
    Interface::Free();
    QuickKeysMenu::FreeQuickKeys();
    if (tes->GetSky())
        tes->GetSky()->DeleteInstance();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    appMain->GetAudioManager()->KillAllOfType((UInt32)-1);
    NiObjectGarbage::ClearAll();
#endif
    delete tes;
    appMain->FreeAudioManager();
    BSFaceGenManager::DestroySystem();
    DestroyTreeManager();
    EffectSettingCollection::DeleteInstance();
    ActiveEffect::FreeActiveEffects();
    delete pFaderManager;
    if (appMain)
    {
        delete appMain;
    }
    appMain = 0;
    ((SettingCollection<Setting>*)&SettingT<INISettingCollection>::stCollection)->WriteSettingsToFile(SettingT<INISettingCollection>::stCollection.pSettingFile);
    WriteBlendSettings();
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->RemoveResetNotificationFunc((NiDX9Renderer::RESETNOTIFYFUNC)Main::ResetDeviceCallback);
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->RemoveLostDeviceNotificationFunc(
        (NiDX9Renderer::LOSTDEVICENOTIFYFUNC)BSShader_vfunc_26_True);
    Renderer::Kill(true);
    FileFinder::Close();
    spTexturePalette = 0;
    NiStaticDataManager::Shutdown();
#if defined(_WIN32) && defined(VIBLIVION_SDL)
    rhi::ShutdownForExit();
    port::ShutdownPlatform();
#endif
#if defined(_WIN32) && defined(VIBLIVION)
    // NiStaticDataManager::Shutdown has torn down the pools and critical sections that the remaining static
    // destructors (light lists, buffer lists, smart pointers) still touch; letting the C runtime run them crashed on
    // every quit. Everything worth keeping is written above: flush the C streams and end the process here.
    fflush(nullptr);
    ExitProcess(0);
#endif
    return 0;
}
#else
// Xbox secondary heap: a MemoryHeap with its own lock that can chain a smaller child heap.
// Type location src: inferred.
class SecondaryMemoryHeap : public MemoryHeap
{
public:
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    inline void* operator new(size_t aSize) { return g_formHeap.Allocate(aSize, true); }
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    inline void operator delete(void* apMem) { g_formHeap.Free(apMem); }

    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821123C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    SecondaryMemoryHeap(UInt32 auiSize, UInt32 auiChildSize, UInt32 auiPools);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82112480 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    ~SecondaryMemoryHeap();
    // Allocates auiSize bytes plus an auiAlignment header whose last word holds the header size.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82112768 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void* AllocateAligned(UInt32 auiAlignment, UInt32 auiSize);
    // Allocates a page-aligned block, giving the slack before and after the page back to the heap.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821127E0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void* AllocatePage(UInt32 auiAlignment, UInt32 auiSize);
    // XMemAlloc for physical memory: small-pool requests go to the child heap.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82112538 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void* XAllocate(UInt32 auiSize, DWORD adwAttributes);
    // XMemSize for physical memory.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821126D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    SIZE_T XSize(void* apMem, DWORD adwAttributes);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool Contains(void* apMem) { return (uintptr_t)apMem >= pMemHeap && (uintptr_t)apMem < pMemHeap + uiHeapSize; }

    UInt32 uiFlags;            // 170 bit 0 set, pool count in bits 2-3. Name src: inferred
    UInt32 uiPools;            // 174. Name src: inferred
    BSCriticalSection kLock;   // 180. Name src: inferred
    SecondaryMemoryHeap* pChild;      // 200 optional smaller heap. Name src: inferred
};
// NiFile read error callback (BSDiscErrorThread.cpp).
void BSDiscReadErrorFunction();
// MoviePlayer.cpp. Name src: RAD Bink SDK
// MoviePlayer.cpp. Name src: RAD Bink SDK
// Xbox-only globals WinMain reads or writes, defined in other units.
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A6FC28 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Forces the utility drive to be formatted. Name src: inferred
extern bool g_bFormatUtilityDrive;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A6FBD8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bStartupDisableA;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A6FBE0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bStartupDisableB;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A6FBE8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Enables the parallel scene graph update. Name src: inferred
extern bool g_bUseParallelUpdate;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A86064 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bStartupOptionA;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A86451 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bStartupOptionB;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1529 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bParallelUpdateEnabled;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF159B PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern bool g_bInitialLoadPending;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A71B84 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred. Path whose folder holds the idle animations
extern const char* g_pIdleAnimsBasePath;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF10FC PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Secondary heap. Name src: inferred
SecondaryMemoryHeap* g_pSecondaryHeap;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821123C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SecondaryMemoryHeap::SecondaryMemoryHeap(UInt32 auiSize, UInt32 auiChildSize, UInt32 auiPools)
{
    uiPools = auiPools;
    uiFlags = 0;
    uiFlags = (uiFlags & ~0x0F000000) | 0x4000;
    uiFlags = (uiFlags & ~0x30000000) | ((uiPools << 28) & 0x30000000) | 0x80000000;
    InitHeap(auiSize, true);
    pChild = 0;
    if (auiChildSize)
        pChild = new SecondaryMemoryHeap(auiChildSize, 0, 2);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82112480 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SecondaryMemoryHeap::~SecondaryMemoryHeap()
{
    if (pChild)
        delete pChild;
    DeleteHeap();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82112768 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void* SecondaryMemoryHeap::AllocateAligned(UInt32 auiAlignment, UInt32 auiSize)
{
    char* pMem;
    if (((uiFlags >> 28) & 3) == uiPools)
        pMem = (char*)Allocate(auiAlignment + auiSize, true);
    else
        pMem = (char*)AllocateOverflow(auiAlignment + auiSize, 0, true);
    pMem += auiAlignment;
    ((UInt16*)pMem)[-1] = (UInt16)auiAlignment;
    return pMem;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821127E0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void* SecondaryMemoryHeap::AllocatePage(UInt32 auiAlignment, UInt32 auiSize)
{
    char* pMem = (char*)AllocateAligned(auiAlignment, auiSize);
    char* pBlockMem = pMem - ((UInt16*)pMem)[-1];
    if (!Contains(pBlockMem))
        return pMem;
    UInt32 uiBefore = pMem - pBlockMem;
    UInt32 uiAfter = auiAlignment - uiBefore;
    Block* pBlock = (Block*)(pBlockMem - BLOCK_HEADER_SIZE);
    Block* pPage = 0;
    Block* pRest = 0;
    // Split the slack before the page off as its own block.
    if (uiBefore > 0x13)
    {
        pPage = (Block*)(pMem - 0xC);
        *pPage = *pBlock;
        ((UInt16*)pMem)[-1] = 4;
        iNumBlocks++;
        pPage->pPrevious = pBlock;
        pPage->size = auiSize + 4;
        pBlock->size = uiBefore - 0xC;
    }
    // Split the slack after the page off too, or leave it on the page.
    if (uiAfter < 0x10)
    {
        if (pPage)
            pPage->size += uiAfter;
        else
            pBlock->size += uiAfter;
    }
    else
    {
        pRest = (Block*)(pMem + auiSize);
        *pRest = *pBlock;
        iNumBlocks++;
        pRest->size = uiAfter - BLOCK_HEADER_SIZE;
        if (pPage)
            pRest->pPrevious = pPage;
        else
        {
            pRest->pPrevious = pBlock;
            pBlock->size = uiBefore + auiSize;
        }
    }
    Block* pLast = pRest ? pRest : pPage;
    if (!pLast)
        return pMem;
    if (pBlock == pBlockTail)
        pBlockTail = pLast;
    else
        pLast->Next()->pPrevious = pLast;
    if (pRest)
        Free(pRest->GetMem(0));
    if (pPage && pBlockMem)
        Free(pBlockMem);
    return pMem;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82112538 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void* SecondaryMemoryHeap::XAllocate(UInt32 auiSize, DWORD adwAttributes)
{
    g_kHeapLock.Enter("na");
    uiFlags = adwAttributes;
    if ((adwAttributes & 0x30000000) == 0x20000000 && uiPools != 2)
    {
        void* pMem = pChild->XAllocate(auiSize, adwAttributes);
        g_kHeapLock.Leave();
        return pMem;
    }
    void* pMem;
    switch ((adwAttributes >> 24) & 0xF)
    {
    case XALLOC_ALIGNMENT_DEFAULT:
    case XALLOC_PHYSICAL_ALIGNMENT_4K:
        pMem = AllocatePage(0x1000, auiSize);
        break;
    case XALLOC_PHYSICAL_ALIGNMENT_4:
        pMem = AllocateAligned(4, auiSize);
        break;
    case XALLOC_PHYSICAL_ALIGNMENT_8:
        pMem = AllocateAligned(8, auiSize);
        break;
    case XALLOC_PHYSICAL_ALIGNMENT_16:
        pMem = AllocateAligned(0x10, auiSize);
        break;
    case XALLOC_PHYSICAL_ALIGNMENT_32:
        pMem = AllocateAligned(0x20, auiSize);
        break;
    case XALLOC_PHYSICAL_ALIGNMENT_64:
        pMem = AllocateAligned(0x40, auiSize);
        break;
    case XALLOC_PHYSICAL_ALIGNMENT_128:
        pMem = AllocateAligned(0x80, auiSize);
        break;
    }
    if (adwAttributes & 0x40000000)
        memset(pMem, 0, auiSize);
    if (adwAttributes & 0x2000)
        XSetAttributesOnHeapAlloc(pMem, adwAttributes);
    g_kHeapLock.Leave();
    return pMem;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821126D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SIZE_T SecondaryMemoryHeap::XSize(void* apMem, DWORD adwAttributes)
{
    g_kHeapLock.Enter("na");
    uiFlags = adwAttributes;
    SIZE_T uiSize;
    if (!Contains(apMem) || (uiSize = ((UInt32*)apMem)[-1] & 0x0FFFFFFF) == 0)
        uiSize = XMemSizeDefault(apMem, adwAttributes);
    g_kHeapLock.Leave();
    return uiSize;
}

// Allocates from the form heap with an alignment header whose last byte holds the header size.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82111B08 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static void* AllocateFormAligned(UInt8 aucAlignment, UInt32 auiSize)
{
    char* pMem = (char*)g_formHeap.Allocate(aucAlignment + auiSize, true);
    UInt8 ucOffset = aucAlignment - ((aucAlignment - 1) & (uintptr_t)pMem);
    pMem[ucOffset - 1] = ucOffset;
    return pMem + ucOffset;
}

// XPhysicalAlloc that frees memory and retries until it succeeds.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82111AA8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
LPVOID XPhysicalAllocRetry(SIZE_T dwSize, ULONG_PTR ulPhysicalAddress, ULONG_PTR ulAlignment, DWORD flProtect)
{
    LPVOID pMem = XPhysicalAlloc(dwSize, ulPhysicalAddress, ulAlignment, flProtect);
    if (!pMem)
    {
        bool bProblem = MemoryHeap::MemoryProblem(dwSize);
        pMem = XPhysicalAllocRetry(dwSize, ulPhysicalAddress, ulAlignment, flProtect);
        MemoryHeap::EndMemoryProblem(bProblem);
    }
    return pMem;
}

extern bool g_bDeviceAcquired;

// False when the loading thread holds the render device and this thread does not own it.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82111B60 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool CanUseRenderDevice()
{
    if (g_bDeviceAcquired)
    {
        DWORD uiOwner = ((NiXenonRenderer*)(NiRenderer*)Renderer::GetNIRenderer())->GetD3DDevice()->QueryThreadOwnership();
        if (GetCurrentThreadId() != uiOwner)
            return false;
    }
    return true;
}

// The game's XMemAlloc: physical memory from the secondary heap, the rest from the form heap.
// Name src: XDK.
// FUNCTION PC1.2.1 - XB1.2.1 0x821118B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
LPVOID WINAPI XMemAlloc(SIZE_T dwSize, DWORD dwAllocAttributes)
{
    g_kHeapLock.Enter("na");
    if (dwAllocAttributes & 0x80000000)
    {
        void* pMem = g_pSecondaryHeap->XAllocate(dwSize, dwAllocAttributes);
        g_kHeapLock.Leave();
        return pMem;
    }
    void* pMem = 0;
    switch ((dwAllocAttributes >> 24) & 0xF)
    {
    case XALLOC_ALIGNMENT_DEFAULT:
    case XALLOC_ALIGNMENT_16:
        pMem = AllocateFormAligned(0x10, dwSize);
        break;
    case XALLOC_ALIGNMENT_4:
        pMem = AllocateFormAligned(4, dwSize);
        break;
    case XALLOC_ALIGNMENT_8:
        pMem = AllocateFormAligned(8, dwSize);
        break;
    }
    if (dwAllocAttributes & 0x40000000)
        memset(pMem, 0, dwSize);
    if (dwAllocAttributes & 0x2000)
        XSetAttributesOnHeapAlloc(pMem, dwAllocAttributes);
    g_kHeapLock.Leave();
    return pMem;
}

// The game's XMemFree.
// Name src: XDK.
// FUNCTION PC1.2.1 - XB1.2.1 0x821119B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
VOID WINAPI XMemFree(PVOID pAddress, DWORD dwAllocAttributes)
{
    g_kHeapLock.Enter("na");
    SecondaryMemoryHeap* pHeap = g_pSecondaryHeap;
    if (!(dwAllocAttributes & 0x80000000))
    {
        UInt32 uiAlignment = (dwAllocAttributes >> 24) & 0xF;
        if ((uiAlignment < 3 || uiAlignment == 4) && pAddress)
            g_formHeap.Free((char*)pAddress - ((UInt8*)pAddress)[-1]);
    }
    else if (pAddress)
    {
        g_kHeapLock.Enter("na");
        pHeap->uiFlags = dwAllocAttributes;
        char* pBlock = (char*)pAddress - ((UInt16*)pAddress)[-1];
        if ((dwAllocAttributes & 0x30000000) == 0x20000000 && pHeap->uiPools != 2)
            pHeap->pChild->Free(pBlock);
        else
            pHeap->Free(pBlock);
        g_kHeapLock.Leave();
    }
    g_kHeapLock.Leave();
}

// The game's XMemSize.
// Name src: XDK.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SIZE_T WINAPI XMemSize(PVOID pAddress, DWORD dwAllocAttributes)
{
    return g_pSecondaryHeap->XSize(pAddress, dwAllocAttributes);
}
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1123 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Set when the video mode runs at 50 Hz. Name src: inferred
bool g_bPALVideoMode;

// Moves the storage state object from one state to the next.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static inline void SetFileCacheState(SInt32 aiFrom1, SInt32 aiFrom2, SInt32 aiTo)
{
    SInt32 iState = pXFileCache->eState;
    if (iState == aiFrom1 || iState == aiFrom2)
        pXFileCache->eState = aiTo;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821139A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
int WINAPI WinMain(HINSTANCE hInInstance, HINSTANCE hPrevInstance, LPSTR pCmdLine, int nCmdShow)
{
    SYSTEMTIME kTime;
    GetLocalTime(&kTime);
    SeedRandom(kTime.wMilliseconds);
    XSetFileCacheSize(0x20000);
    // Pools of the form heap: block size, pool size and name.
    g_formHeap.CreatePool(8, 0xC00000, "Default Pool 8");
    g_formHeap.CreatePool(12, 0x800000, "Default Pool 12");
    g_formHeap.CreatePool(16, 0x400000, "Default Pool 16");
    g_formHeap.CreatePool(20, 0x400000, "Default Pool 20");
    g_formHeap.CreatePool(24, 0x800000, "Default Pool 24");
    g_formHeap.CreatePool(28, 0x400000, "Default Pool 28");
    g_formHeap.CreatePool(32, 0x800000, "Default Pool 32");
    g_formHeap.CreatePool(36, 0x400000, "Default Pool 36");
    g_formHeap.CreatePool(40, 0x400000, "Default Pool 40");
    g_formHeap.CreatePool(44, 0x400000, "Default Pool 44");
    g_formHeap.CreatePool(56, 0x2000000, "Default Pool 56");
    g_formHeap.CreatePool(68, 0x400000, "Default Pool 68");
    g_formHeap.CreatePool(72, 0x800000, "Default Pool 72");
    g_formHeap.CreatePool(96, 0x800000, "Default Pool 96");
    g_formHeap.CreatePool(100, 0x800000, "Default Pool 100");
    g_formHeap.CreatePool(48, 0x200000, "Default Pool 48");
    g_formHeap.CreatePool(52, 0x400000, "Default Pool 52");
    g_formHeap.CreatePool(64, 0x400000, "Default Pool 64");
    g_formHeap.CreatePool(80, 0x400000, "Default Pool 80");
    g_formHeap.CreatePool(92, 0x400000, "Default Pool 92");
    g_formHeap.CreatePool(108, 0x400000, "Default Pool 108");
    g_formHeap.CreatePool(120, 0x400000, "Default Pool 120");
    g_formHeap.CreatePool(200, 0x800000, "Default Pool 200");
    g_formHeap.CreatePool(0xD8, 0x400000, "NiGeometry Pool");
    g_formHeap.CreatePool(0xF4, 0x400000, "NiNode Pool");
    g_formHeap.CreatePool(0x100, 0x800000, "Default Pool 256");
    g_formHeap.CreatePool(0x108, 0x400000, "BSFadeNode Pool");
    g_formHeap.pfnCallback = (void*)HandleOutOfMemory;
    g_pSecondaryHeap = new SecondaryMemoryHeap(0x3700000, 0x69000, 3);
    g_pSecondaryHeap->pfnCallback = (void*)HandleOutOfMemory;
    MemoryHeap* pChild = g_pSecondaryHeap->pChild;
    if (pChild)
        pChild->pfnCallback = (void*)HandleOutOfMemory;
    NiStaticDataManager::Init();
    NiSourceTexture::ms_bDestroyAppData = true;
    NiFile::SetFileReadErrorFunc(BSDiscReadErrorFunction);
    BSStream::InitLoaders();
    BSSearchPath::InitCallback();
    new SoundCollisionListener;
    new FileFinder;
    FileFinder::AddPath("D:\\Data");
    spTexturePalette = new BSTexturePalette(0x3F1);
    NiTexturePalette::k_pGlobalPalette = spTexturePalette;
    AllIniFiles.LoadIniFiles();
    g_kRegSettingCollection.ReadSettingsFromFile("Software\\Bethesda Softworks\\Oblivion");
    SettingT<INISettingCollection>::stCollection.ReadSettingsFromFile(pAppININame);
    ReadBlendSettings();
    g_uiFileCacheBufferSize = 0x800000;
    XINPUT_STATE kInput;
    XInputGetState(0, &kInput);
    bool bMounted = false;
    bool bFormatUtility = kInput.Gamepad.wButtons || g_bFormatUtilityDrive;
    if (!bFormatUtility && !XMountUtilityDrive(FALSE, 0x2000, 0xFF000))
        bMounted = true;
    if (bFormatUtility && !XMountUtilityDrive(TRUE, 0x2000, 0xFF000))
        bMounted = true;
    pXFileCache = new XFileCache(bMounted);
    pXFileCache->StartThread();
    ArchiveManager::OpenMasterArchives();
    char acPatchPath[0x104];
    if (FileFinder::pFinder && FileFinder::pFinder->Exist("update:\\OblivionPatchTextures.bsa", acPatchPath, 1, (UInt32)-1))
        ArchiveManager::OpenArchive("update:\\OblivionPatchTextures.bsa", 0, 1);
    XNotifyListener::Instance();
    XGamerProfile::Init();

    appMain = new Main(0, 0);
    DWORD uiLaunchSize = 0;
    if (!XGetLaunchDataSize(&uiLaunchSize))
    {
        void* pLaunchData = FormHeap_Allocate(uiLaunchSize);
        if (!XGetLaunchData(pLaunchData, uiLaunchSize))
            appMain->pLaunchData = pLaunchData;
    }
    pFaderManager = new FaderManager;

    Renderer::Init((HWND)appMain->uiUnkXenon10[0], (HINSTANCE)appMain->uiUnkXenon10[1]);
    NiTexture::bLoadDirectToRenderer = true;
    BSFaceGenManager::InitializeSystem();

    g_pfnShaderLog = 0;
    BSShaderManager::pTimerFunction = ShaderTimer;
    BSShaderManager::bImageSpaceEffects = Renderer::QDoImageSpaceEffects();
    g_pTexturePalette = spTexturePalette;
    BSShaderManager::SetGethitShaderParam(Renderer::fIniGetHitShader_HitTexOffset.uValue.f, Renderer::fIniGetHitShader_BlockedTexOffset.uValue.f,
        Renderer::fIniGetHitShader_BlurAmount.uValue.f);
    BSShaderManager::fLocalTreeMipMapLODBias = fLocalTreeMipMapLODBiasINI.uValue.f;
    g_bShaderCacheFallback = bUseHardDriveCache.uValue.b;
    BSShaderManager::fLODTreeMipMapLODBias = fLODTreeMipMapLODBiasINI.uValue.f;
    BSShaderManager::bDisplayLODLand = bDisplayLODLandINI.uValue.b;
    g_bUseLocalMapShader = Renderer::bUseLocalMapShader.uValue.b;
    if (BSShaderManager::bHDR)
    {
        BlurShader::iBlendType = (BlurShader::eBlendType)Renderer::iIniBlendTypeHDR.uValue.u;
        g_fSpeedTreeSpecMult = Renderer::fIniSISpecularMultHDR.uValue.f;
        HDRShader::iBlurPasses = Renderer::iIniBlurPassesHDR.uValue.i;
        g_fSIEmitMult = Renderer::fIniSIEmmisiveMultHDR.uValue.f;
        HDRShader::iBlurPassesInterior = Renderer::iIniBlurPassesHDRInterior.uValue.i;
        HDRShader::fBlurRadius = Renderer::fIniBlurRadiusHDR.uValue.f;
        HDRShader::fBlurRadiusInterior = Renderer::fIniBlurRadiusHDRInterior.uValue.f;
        HDRShader::fBrightClamp = Renderer::fBrightClamp.uValue.f;
        HDRShader::fBrightClampInterior = Renderer::fBrightClampInterior.uValue.f;
        HDRShader::fBrightScale = Renderer::fBrightScale.uValue.f;
        HDRShader::fBrightScaleInterior = Renderer::fBrightScaleInterior.uValue.f;
        HDRShader::fEyeAdaptSpeed = Renderer::fEyeAdaptSpeed.uValue.f;
        HDRShader::fEyeAdaptSpeedInterior = Renderer::fEyeAdaptSpeedInterior.uValue.f;
        HDRShader::fEmissiveHDRMult = Renderer::fEmissiveHDRMult.uValue.f;
        HDRShader::fEmissiveHDRMultInterior = Renderer::fEmissiveHDRMultInterior.uValue.f;
        HDRShader::fUpperLUMClamp = Renderer::fUpperLUMClamp.uValue.f;
        HDRShader::fUpperLUMClampInterior = Renderer::fUpperLUMClampInterior.uValue.f;
        HDRShader::fTargetLUM = Renderer::fTargetLUM.uValue.f;
        HDRShader::fTargetLUMInterior = Renderer::fTargetLUMInterior.uValue.f;
        SkyShader::fSunBrightness = Renderer::fIniSunBrightnessHDR.uValue.f;
        SkyShader::fSkyBrightness = Renderer::fIniSkyBrightnessHDR.uValue.f;
    }
    else
    {
        BSShaderManager::SetImageSpaceGlowParam(Renderer::iIniBlendType.uValue.u, Renderer::iIniBlurPasses.uValue.u,
            Renderer::fIniBlurRadius.uValue.f, Renderer::fIniAlphaAddInterior.uValue.f,
            Renderer::fIniAlphaAddExterior.uValue.f, Renderer::iIniBlurTexSize.uValue.u);
        SkyShader::fSunBrightness = Renderer::fIniSunBrightness.uValue.f;
        SkyShader::fSkyBrightness = Renderer::fIniSkyBrightness.uValue.f;
        g_fSpeedTreeSpecMult = Renderer::fIniSISpecularMult.uValue.f;
        g_fSIEmitMult = Renderer::fIniSIEmmisiveMult.uValue.f;
    }
#ifdef VIBLIVION
    Main::ApplyBloomOverHDR();
#endif

    appMain->InitSceneGraph();
    appMain->SetActive(true);
    InitBinkSound();
    NiXenonRenderer* pRenderer = (NiXenonRenderer*)((NiRenderer*)Renderer::spRenderer.m_pObject);
    Create_Bink_shaders(pRenderer->m_pkD3DDevice9);
    XVIDEO_MODE kMode;
    memset(&kMode, 0, sizeof(kMode));
    XGetVideoMode(&kMode);
    if (kMode.RefreshRate == 50.0f)
        g_bPALVideoMode = true;
    MoviePlayer::StartSequence(MoviePlayer::sIntroSequence.uValue.str, false, -1);
    BSFaceGenManager::SetCamera((NiCamera*)Main::WorldRootCamera());
    BSTreeManager::pWorldCamera = (NiCamera*)Main::WorldRootCamera();
    bool bParallelUpdate = false;
    if (g_bStartupDisableA)
        g_bStartupOptionA = false;
    if (g_bUseParallelUpdate)
    {
        g_bParallelUpdateEnabled = true;
        bParallelUpdate = true;
    }
    if (g_bStartupDisableB)
        g_bStartupOptionB = false;
    if (bParallelUpdate)
        NiParallelUpdateTaskManager::Initialize(0x7FFFFFFF);
    if (bParallelUpdate)
    {
        NiProcessorAffinity kAffinity;
        kAffinity.m_eIdealProcessor = 16;
        kAffinity.m_uiAffinityMask = 16;
        NiParallelUpdateTaskManager::ms_pkManager->SetAffinity(kAffinity);
    }
    AStarWorld::Initialize();
    PathBuilder::Initialize();
    Interface::Init(true);
    SetFileCacheState(1, 2, 3);
    appMain->InitTES(Main::spWorldRoot);
    SetFileCacheState(2, 3, 1);
    BSTreeManager::Create(false);

    NiPoint3 kPos;
    kPos.x = 2048.0f;
    kPos.y = 2048.0f;
    kPos.z = 128.0f;
    tes->SetWorldSpace((TESWorldSpace*)pDataHandler->GetWorldSpaceList()->m_item);
    char acIdlePath[0x104];
    strcpy(acIdlePath, g_pIdleAnimsBasePath);
    char* pSlash = strrchr(acIdlePath, '\\');
    if (pSlash)
        strcpy(pSlash + 1, "IdleAnims");
    pIdleManager->AddRootIdleArray(acIdlePath);
    ArchiveManager::CleanupArchiveStringsAfterStartup();
    TLS_BYTE(0x185) = 1;

    g_processManager.InitPackageLocations();
    pDataHandler->UpdateAutoCalcNPCs();

    if (strlen(sStartingCell.uValue.str) || (strlen(sStartingCellX.uValue.str)
            && strlen(sStartingCellY.uValue.str)))
    {
        TESObjectCELL* pCell = 0;
        if (strlen(sStartingCell.uValue.str))
        {
            pCell = pDataHandler->GetCellByEditorID(sStartingCell.uValue.str);
            if (!pCell)
            {
                SInt32 iX = 0;
                SInt32 iY = 0;
                TESWorldSpace* pWorld = pDataHandler->GetExtCellDataFromFileByEditorID(sStartingCell.uValue.str, iX, iY);
                if (pWorld)
                {
                    tes->SetWorldSpace(pWorld);
                    kPos.x = (float)(iX << 12) + 2048.0f;
                    kPos.y = (float)(iY << 12) + 2048.0f;
                    kPos.z = 0.0f;
                    tes->LeaveInterior(&kPos);
                    pCell = pDataHandler->GetCellFromCellCoord(iX, iY, pWorld, 0);
                }
            }
        }
        else if (strlen(sStartingCellX.uValue.str) && strlen(sStartingCellY.uValue.str))
        {
            SInt32 iX = atol(sStartingCellX.uValue.str);
            SInt32 iY = atol(sStartingCellY.uValue.str);
            BSSimpleList<TESWorldSpace*>* pNode = pDataHandler->GetWorldSpaceList();
            TESWorldSpace* pWorld = pNode->m_item;
            while (pNode)
            {
                if (!pNode->m_pkNext && !pNode->m_item)
                    break;
                TESWorldSpace* pItem = (TESWorldSpace*)pNode->m_item;
                if (!_stricmp(pItem->GetFormEditorID(), sStartingWorld.uValue.str))
                {
                    pWorld = pItem;
                    break;
                }
                pNode = pNode->m_pkNext;
            }
            if (pWorld)
            {
                pCell = pWorld->LoadCell(iX, iY);
                if (!pCell)
                    pCell = pDataHandler->GetCellFromCellCoord(iX, iY, pWorld, 1);
            }
        }
        if (pCell)
        {
            if (pCell->GetInterior())
                tes->LoadInterior(pCell, &kPos);
            else
            {
                tes->SetWorldSpace(pCell->GetWorldSpace());
                kPos.x = (float)(pCell->GetDataX() << 12) + 2048.0f;
                kPos.y = (float)(pCell->GetDataY() << 12) + 2048.0f;
                kPos.z = 0.0f;
            }
        }
        pDataHandler->SetMasterFileLargeBuffer((UInt32)-1);
        tes->InitGridCells(&kPos, true);
        tes->GetGridCellA()->AttachAllLand3D();
    }

    TESObjectCELL* pStartCell = tes->GetInterior();
    NiPoint3 kRot;
    kRot.x = NiPoint3::ZERO.x;
    kRot.y = NiPoint3::ZERO.y;
    kRot.z = NiPoint3::ZERO.z;
    if (!pStartCell)
    {
        UInt32 uiCenter = uGridsToLoad.uValue.u >> 1;
        pStartCell = tes->GetGridCell(uiCenter, uiCenter)->pCell;
    }
    if (pStartCell)
        pStartCell->GetCOCPlacementInfo(kPos, kRot);
    pPlayer->SetHeading(kRot.z);
    pPlayer->SetPosition(kPos);
    if (pStartCell)
    {
        pStartCell->AddReference(pPlayer);
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
        pPlayer->Get3D(false)->UpdateProperties();
        BSShaderManager::GetShadowSceneNode(0)->AddShadowLight(pPlayer->Get3D(false));
    }
    pPlayer->InitScript();
    NiAVObject* pCameraRoot = Main::spWorldRoot->GetCameraRoot();
    pCameraRoot->SetTranslate(kPos);
    pCameraRoot = Main::spWorldRoot->GetCameraRoot();
    pCameraRoot->m_kLocal.m_Rotate = pPlayer->GetOrientation();
    pCameraRoot = Main::spWorldRoot->GetCameraRoot();
    pCameraRoot->Update(0.0f, true);
    Interface::InitSecond();
    for (BSSimpleList<SpellItem*>* pSpell = pPlayer->GetActorBase(false)->GetSpellList(); pSpell;
         pSpell = pSpell->m_pkNext)
    {
        if (!pSpell->m_pkNext && !pSpell->m_item)
            break;
        SpellItem* pItem = pSpell->m_item;
        if (((MagicItem*)pItem)->GetAssociatedSkill() == ActorValue::RESTORATION)
        {
            pPlayer->SetSelectedScroll(0);
            pPlayer->SetSelectedSpell(pItem ? (MagicItem*)pItem : 0);
            break;
        }
    }
    pPlayer->SaveInitialState();
    ArchiveManager::SetStartupFinished();
    appMain->bOnIdle = 1;
    SetFileCacheState(1, 2, 3);
    if (!pPlayer->GetParentCell())
    {
        pDataHandler->SetMasterFileLargeBuffer((UInt32)-1);
        tes->ShowLoadingMenu(false, false, 0);
        MainMenu::Create();
        TESGameSound::PreloadSound(XENON_DATA_ROOT "data\\sound\\fx\\ui\\menu\\focus\\ui_menu_focus_01.xma");
        TESGameSound::PreloadSound(XENON_DATA_ROOT "data\\sound\\fx\\ui\\menu\\focus\\ui_menu_focus_02.xma");
        TESGameSound::PreloadSound(XENON_DATA_ROOT "data\\sound\\fx\\ui\\menu\\focus\\ui_menu_focus_03.xma");
        TESGameSound::PreloadSound(XENON_DATA_ROOT "data\\sound\\fx\\ui\\menu\\ui_menu_ok.xma");
        TESGameSound::PreloadSound(XENON_DATA_ROOT "data\\sound\\fx\\ui\\menu\\ui_menu_bracket.xma");
        TESGameSound::PreloadSound(XENON_DATA_ROOT "data\\sound\\fx\\ui\\ui_message.xma");
        TESGameSound::PreloadSound(XENON_DATA_ROOT "data\\Music\\Explore\\atmosphere_01.xma");
        SetFileCacheState(2, 3, 1);
        MoviePlayer::WaitForSequenceToEnd();
        BSRenderedTexture::Start(7, 0);
        EndAndDisplayFrame();
        BSShader_vfunc_26_True(false);
        SetFileCacheState(1, 2, 3);
        MainMenu::PlayMainMenuMusic();
        AudioManager* pAudio = appMain->GetAudioManager();
        if (pAudio && pAudio->pMediaHandle && pAudio->pMediaHandle->IsValid())
        {
            for (UInt32 i = 0; pAudio->pMediaHandle && pAudio->pMediaHandle->IsValid()
                    && !pAudio->pMediaHandle->IsPlaying() && i < 2000; i++)
            {
                pAudio->UpdateAudio(Interface::GetMenuMode(), false);
                Sleep(1);
            }
        }
        MoviePlayer::bSuspendRendererForMovieLoad = true;
        bool bOpened = MoviePlayer::Open(MoviePlayer::sMainMenuMovieIntro.uValue.str, true, true, true);
        SetFileCacheState(2, 3, 1);
        MoviePlayer::Play(MoviePlayer::sMainMenuMovieIntro.uValue.str, true, true, false, true, false, bOpened);
        MainMenu::StartTitleFade();
        MoviePlayer::bSuspendRendererForMovieLoad = false;
        BSShader_vfunc_26_True(true);
    }
    else
    {
        MoviePlayer::WaitForSequenceToEnd();
        SetFileCacheState(2, 3, 1);
        if (pXFileCache->eState == 1)
            pXFileCache->eState = 2;
    }

    while (!appMain->bQuitGame)
    {
        appMain->OnIdle();
        if (!appMain->bResetGame)
            continue;

        // Back to the main menu: unload the world and restore the player's starting state.
        Interface::LoadingPercent(Interface::eLoadingCellModels, 5.0f);
        appMain->GetAudioManager()->MediaClose();
        appMain->GetAudioManager()->KillAllOfType((UInt32)-1);
        Interface::LoadingPercent(Interface::eLoadingCellModels, 10.0f);
        if (pPlayer->GetParentCell())
            pPlayer->GetParentCell()->RemoveReference(pPlayer);
        Interface::LoadingPercent(Interface::eLoadingCellModels, 15.0f);
        ReleaseModelRoot(pPlayer->Get3D(true));
        Interface::LoadingPercent(Interface::eLoadingCellModels, 20.0f);
        ReleaseModelRoot(pPlayer->Get3D(false));
        Interface::LoadingPercent(Interface::eLoadingCellModels, 25.0f);
        tes->ClearAllCells(false, false);
        tes->iCurrentGridX = 0x7FFFFFFF;
        tes->iCurrentGridY = 0x7FFFFFFF;
        ((GridArray*)tes->pGridDistantA)->DetachAll();
        ((GridArray*)tes->pGridDistantA)->SetCenter(0x80000000, 0x80000000);
        pDataHandler->SetMasterFileLargeBuffer((UInt32)-3);
        UInt32 uiFlags = pSaveLoadGame->GetChangeFlags(pPlayer, 0);
        pSaveLoadGame->SetLoading(true);
        Interface::LoadingPercent(Interface::eLoadingCellGrid, 50.0f);
        pSaveLoadGame->RevertCurrentChanges(false);
        Interface::LoadingPercent(Interface::eLoadingCellGrid, 100.0f);
        pPlayer->Set3D(0);
        ((TESNPC*)pPlayer->GetObjectReference())->ClearHead();
        pPlayer->ClearProcessItems();
        if (pPlayer->pCurrentProcess)
            pPlayer->pCurrentProcess->SetLightingShaderProperty(0);
        Interface::LoadingPercent(Interface::eLoadingCellModels, 75.0f);
        pPlayer->RestoreInitialState(uiFlags);
        pSaveLoadGame->CleanupMaps();
        pSaveLoadGame->PerformDeferredDeletions();
        pSaveLoadGame->SetLoading(false);
        pSaveLoadGame->PerformDeferredInitActorPackages();
        g_processManager.InitPackageLocations();
        pDataHandler->UpdateAutoCalcNPCs();
        Interface::LoadingPercent(Interface::eLoadingCellModels, 85.0f);
        g_bInitialLoadPending = false;
        XNotifyListener::Instance()->uiDeviceID = (UInt32)-1;
        Interface::LoadingPercent(Interface::eLoadingCellModels, 90.0f);
        BSShaderManager::GetAccumulator()->ReleaseOcclusionQueries();
        pDataHandler->SetMasterFileLargeBuffer((UInt32)-1);
        Interface::LoadingPercent(Interface::eLoadingCellModels, 100.0f);
        tes->ShowLoadingMenu(false, false, 0);
        MainMenu::Create();
        appMain->SetGame();
        MainMenu::PlayMainMenuMusic();
    }

    // Shutdown.
    Repro::Shutdown();   // a running repro script's settings must not reach the INI written below
    appMain->bOnIdle = 0;
    if (NiParallelUpdateTaskManager::ms_pkManager)
        NiParallelUpdateTaskManager::Shutdown();
    pModelLoader->CancelAllFiles();
    MoviePlayer::Shutdown();
    Free_Bink_shaders();
    AStarWorld::Release();
    PathBuilder::Release();
    PathHigh::ClearCachedStraightPaths();
    PathHigh::ClearCachedStandPoints();
    Main::FreeMenuRootNode();
    Main::FreeMenuRootNode3D();
    SpectatorEventsRunning.RemoveAllSpectatorEvents();
    Interface::Free();
    QuickKeysMenu::FreeQuickKeys();
    if (tes->GetSky())
        tes->GetSky()->DeleteInstance();
    appMain->GetAudioManager()->KillAllOfType((UInt32)-1);
    NiObjectGarbage::ClearAll();
    delete tes;
    appMain->FreeAudioManager();
    BSFaceGenManager::DestroySystem();
    DestroyTreeManager();
    EffectSettingCollection::DeleteInstance();
    ActiveEffect::FreeActiveEffects();
    delete pFaderManager;
    if (appMain)
    {
        delete appMain;
    }
    appMain = 0;
    if (pXFileCache)
        delete pXFileCache;
    pXFileCache = 0;
    ((SettingCollection<Setting>*)&SettingT<INISettingCollection>::stCollection)->WriteSettingsToFile(SettingT<INISettingCollection>::stCollection.pSettingFile);
    WriteBlendSettings();
    Renderer::Kill(true);
    FileFinder::Close();
    spTexturePalette = 0;
    NiStaticDataManager::Shutdown();
    if (g_pSecondaryHeap)
        delete g_pSecondaryHeap;
    return 0;
}
#endif // !XENON

// Name src: inferred.
// FUNCTION PC1.2.1 0x00404FD0 XB1.2.1 0x82126818 PC1.2 0x00405000 PC1.1 0x00404F60 PC1.0 0x00404F40 XB1.0 ?.
UInt32 BSStringT<char>::GetLength() const
{
    return Length();
}

#ifndef XENON // the Xbox build compiles these messages out
// Name src: inferred.
// FUNCTION PC1.2.1 0x00404EE0 XB1.2.1 - PC1.2 0x00404F10 PC1.1 0x00404730 PC1.0 0x00404740 XB1.0 ?.
void SendInitFlowMessage(const char* format, ...)
{
#ifdef VIBLIVION
    // The boot screen's step (openspec: loading-screen), from the engine's own start-up messages.
    static const char* const kaSteps[][2] = {
        {"Initializing Renderer...", "Starting the renderer"}, {"Initializing Shader System...", "Preparing shaders"},
        {"Initializing Sky...", "Starting the game"},          {"Loading Files...", "Loading game data"},
        {"Initializing Player...", "Starting the game"},       {"Loading initial area...", "Starting the game"},
    };
    for (const auto& k : kaSteps)
        if (!strcmp(format, k[0]))
            rhi::BootStep(k[1]);
    if (!strcmp(format, "Begin Idle loop..."))
        rhi::BootDone();   // the intro or the main menu comes next
#endif
    va_list args;
    va_start(args, format);
    MessageHandler::VSend(M_INITFLOW, format, args);
    va_end(args);
}
#endif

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

extern void (Error)(const char* format, ...);

class NiAVObject;
class TESObjectREFR;

CRITICAL_SECTION* const g_pFaceGenCS = (CRITICAL_SECTION*)g_kRaw_00B39C00;

// Bounding box of a mobile object's avoidance phantom (PathAvoider.cpp).


void DoNothing();

void (Error)(const char* format, ...);

// Builds a box of the given extents in a colour.

#if OBLIVION_VERSION < OBLIVION_1_2_0214
static const float hkFactor = 0.142876729f;
#else
extern const double hkFactor;
#endif

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

#ifdef XENON
// Off the main thread a pass may need the D3D device or the scene graph: those passes map to ones that are
// safe there (the texture passes need to own the device, the detach passes jump to the last one).
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82113328 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static UInt32 GetThreadSafeMemoryPass(UInt32 auiPass)
{
    bool bOwnsDevice = Renderer::QCurrentThreadOwnsRenderer();
    switch (auiPass)
    {
    case 0:
        if (!bOwnsDevice)
            return 1;
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
    case 4:
        if (bOwnsDevice)
            break;
        return 6;
    case 5:
    case 6:
        return 6;
    case 7:
        return 7;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        return 16;
    }
    return auiPass;
}
#endif

// Out-of-memory handler: each pass frees more (textures, face models, interface textures, models, cells, spline
// caches, land LOD, distant objects by range, grass); returns the next pass, 0 once every pass failed.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00405D60 XB1.2.1 0x82113430 PC1.2 0x00405D30 PC1.1 0x004056D0 PC1.0 0x004056F0 XB1.0 ?.
UInt32 HandleOutOfMemory(void* apType, void* apSize, UInt32 auiPass, void* apReserved)
{
    bool ucSaved = MessageHandler::bDisableWarningMessageBox.uValue.b;
    MessageHandler::bDisableWarningMessageBox.uValue.b = 1;
    if (apType)
    {
        MessageHandler::bDisableWarningMessageBox.uValue.b = ucSaved;
        return 0;
    }
    DWORD uiThread = GetCurrentThreadId();
    // 1.2 change: the passes no longer log, and they were reordered and extended with the unshared geometry and
    // the first-problem passes.
#if OBLIVION_VERSION < OBLIVION_1_1_425
    if (!auiPass)
    {
        MEMORYSTATUS kStatus;
        GlobalMemoryStatus(&kStatus);
        MemoryHeap::Stats kStats;
        g_formHeap.GetStats(&kStats, true);
        MemoryWarning("%08X: MemoryProblem (%i bytes) Initial Pass:  Global Memory Free: %i  Heap Free: %i  Physical Heap Free: %i",
            uiThread, apSize, kStatus.dwAvailPhys, kStats.uiFreeBytes, -1);
        TESObjectCELL::ExteriorWorld()->StopBatchingRemovals(false);
    }
    switch (auiPass)
    {
    case 0:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Clean up unused textures", uiThread, 0);
        tes->CleanUpUnusedTextures(true);
        break;
    case 1:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Unload cached Facegen EGM and EGT data", uiThread, 1);
        if (!BSFaceGenManager::HasQueuedHeads())
        {
            BSFaceGenManager::UnloadAllCachedEGMAndEGTData();
            tes->CleanUpUnusedTextures(true);
        }
        break;
    case 2:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Clean up menu textures", uiThread, 2);
        Interface::ForceTextureRelease();
        break;
    case 3:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Unload unused models", uiThread, 3);
        pModelLoader->ClearUnusedModels();
        break;
    case 4:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Clear cell caches", uiThread, 4);
        tes->ClearAllCells(true, false);
        pModelLoader->ClearUnusedModels();
        tes->CleanUpUnusedTextures(true);
        CIdvBezierSpline::ClearCache();
        break;
    case 5:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Detach Distant Land", uiThread, 5);
        if (tes->GetWorldSpace() && tes->GetWorldSpace()->GetTerrainLODManager())
        {
            tes->GetWorldSpace()->GetTerrainLODManager();
            TESTerrainLODManager::SetLandLODEnabled(false);
            tes->GetWorldSpace()->GetTerrainLODManager();
            TESTerrainLODManager::UpdateLODTerrain(NiPoint3::ZERO, false);
            tes->CleanUpUnusedTextures(true);
        }
        break;
    case 6:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Downgrade Shaders", uiThread, 6);
        break;
    case 7:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Detach Small Trees Far", uiThread, 7);
        DetachLoadedCellTrees(true, -NI_INFINITY, 100.0f);
        break;
    case 8:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Detach Medium Trees Far", uiThread, 8);
        DetachLoadedCellTrees(true, 100.0f, 250.0f);
        break;
    case 9:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Detach Large Trees Far", uiThread, 9);
        DetachLoadedCellTrees(true, 250.0f, NI_INFINITY);
        break;
    case 10:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Clearing Grass", uiThread, 10);
        if (TESTerrainLODManager::pGrassNode && !TESTerrainLODManager::pGrassNode->GetAppCulled())
        {
            TESTerrainLODManager::pGrassNode->SetAppCulled(true);
            bUpdateShaderGrass = false;
            TallGrassShaderProperty::ClearStaticMaps();
            tes->CleanUpUnusedTextures(true);
        }
        break;
    case 11:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Detach Small Trees Close", uiThread, 11);
        DetachLoadedCellTrees(false, -NI_INFINITY, 100.0f);
        break;
    case 12:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Detach Medium Trees Close", uiThread, 12);
        DetachLoadedCellTrees(false, 100.0f, 250.0f);
        break;
    case 13:
        MemoryWarning("%08X: Out of Memory Error - Running Pass %i: Detach Large Trees Close", uiThread, 13);
        DetachLoadedCellTrees(false, 250.0f, NI_INFINITY);
        break;
    default:
        Error("%08X: Out of Memory Error - All passes failed.  The game will exit now.", uiThread);
        break;
    }
    MEMORYSTATUS kStatus;
    GlobalMemoryStatus(&kStatus);
    MemoryHeap::Stats kStats;
    g_formHeap.GetStats(&kStats, true);
    MemoryWarning("After MemoryProblem Pass %i:  Global Memory Free: %i  Heap Free: %i  Physical Heap Free: %i",
        auiPass, kStatus.dwAvailPhys, kStats.uiFreeBytes, -1);
    MessageHandler::bDisableWarningMessageBox.uValue.b = ucSaved;
    return auiPass + 1;
#else
    SInt32 iPass = auiPass;
#ifdef XENON
    if (uiThread != appMain->GetThread())
        iPass = GetThreadSafeMemoryPass(iPass);
#endif
    switch (iPass)
    {
    case 0:
        tes->CleanUpUnusedTextures(true);
        break;
    case 1:
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.2 change: the FaceGen data is unloaded even with head builds queued.
        if (BSFaceGenManager::HasQueuedHeads())
            break;
#endif
        BSFaceGenManager::UnloadAllCachedEGMAndEGTData();
        tes->CleanUpUnusedTextures(true);
        break;
#ifdef XENON // the Xbox turns the sound cache off first
    case 2:
        appMain->GetAudioManager()->ComposeMessage(ENABLE_SOUND_CACHE, 0, 0, 0, 0);
        Sleep(2);
        break;
#else
    case 2:
#endif
    case 3:
        if (!Interface::GetMenuMode() || Interface::GetLoadingMenuVisible())
            Interface::ForceTextureRelease();
        break;
    case 4:
        pModelLoader->ClearUnusedModels();
        break;
    case 5:
        tes->ClearAllCells(true, false);
        tes->GetGridDistantArray()->UnloadAll();
        pModelLoader->ClearUnusedModels();
        tes->CleanUpUnusedTextures(true);
        break;
    case 6:
#ifdef XENON
        NiObjectGarbage::ClearAll();
#endif
        CIdvBezierSpline::ClearCache();
        break;
    case 7:
#ifdef XENON // the Xbox shrinks the audio stream buffers instead
        if (!g_bAudioStreamBuffersLimited || g_uiFileCacheBufferSize > 0x2000)
        {
            g_iAudioStreamBufferCount = 3;
            g_uiFileCacheBufferSize = 0x2000;
            g_bAudioStreamBuffersLimited = true;
            appMain->GetAudioManager()->MediaClose();
        }
        Sleep(2);
        break;
#endif
    case 8:
        // 1.2 change: the passes that detach scene graph data are skipped while the world renders.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        if (g_bRenderingWorld)
            break;
#endif
        if (tes->GetWorldSpace() && tes->GetWorldSpace()->GetTerrainLODManager())
        {
            tes->GetWorldSpace()->GetTerrainLODManager();
            TESTerrainLODManager::SetLandLODEnabled(false);
            tes->GetWorldSpace()->GetTerrainLODManager();
            TESTerrainLODManager::UpdateLODTerrain(NiPoint3::ZERO, false);
            tes->CleanUpUnusedTextures(true);
        }
        break;
    case 9:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: skipped while the world renders.
        if (!g_bRenderingWorld)
#endif
            DetachLoadedCellTrees(true, -NI_INFINITY, 100.0f);
        break;
    case 10:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: skipped while the world renders.
        if (!g_bRenderingWorld)
#endif
            DetachLoadedCellTrees(true, 100.0f, 250.0f);
        break;
    case 11:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: skipped while the world renders.
        if (!g_bRenderingWorld)
#endif
            DetachLoadedCellTrees(true, 250.0f, NI_INFINITY);
        break;
    case 12:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: skipped while the world renders.
        if (g_bRenderingWorld)
            break;
#endif
        if (TESTerrainLODManager::pGrassNode && !TESTerrainLODManager::pGrassNode->GetAppCulled())
        {
            TESTerrainLODManager::pGrassNode->SetAppCulled(true);
            bUpdateShaderGrass = false;
            TallGrassShaderProperty::ClearStaticMaps();
            tes->CleanUpUnusedTextures(true);
        }
        break;
    case 13:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: skipped while the world renders.
        if (!g_bRenderingWorld)
#endif
            DetachLoadedCellTrees(false, -NI_INFINITY, 100.0f);
        break;
    case 14:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: skipped while the world renders.
        if (!g_bRenderingWorld)
#endif
            DetachLoadedCellTrees(false, 100.0f, 250.0f);
        break;
    case 15:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: skipped while the world renders.
        if (!g_bRenderingWorld)
#endif
            DetachLoadedCellTrees(false, 250.0f, NI_INFINITY);
        break;
    case 16:
        if (!g_bFirstMemoryProblem)
        {
            iPass = -1;
        }
#ifdef XENON // then the reserve block goes
        else if (appMain->pReserveMemory)
        {
            g_kHeapLock.Enter("HandleOutOfMemory");
            XPhysicalFree(appMain->pReserveMemory);
            appMain->pReserveMemory = 0;
            g_kHeapLock.Leave();
        }
#endif
        break;
    default:
#ifdef XENON // all passes failed: a repeated problem fails the allocation, the first one hangs
        if (!g_bFirstMemoryProblem)
        {
            iPass = -1;
            break;
        }
        for (;;)
        {
        }
#else
        Error("%08X: Out of Memory Error - All passes failed.  The game will exit now.", uiThread);
        break;
#endif
    }
    if (iPass != -1)
    {
        MEMORYSTATUS kStatus;
        GlobalMemoryStatus(&kStatus);
        MemoryHeap::Stats kStats;
        g_formHeap.GetStats(&kStats, true);
#ifdef XENON
        g_pSecondaryHeap->GetStats(&kStats, true);
        g_pSecondaryHeap->pChild->GetStats(&kStats, true);
#endif
    }
    MessageHandler::bDisableWarningMessageBox.uValue.b = ucSaved;
    return iPass + 1;
#endif
}

// Device lost/reset callback registered by the main loop: before the reset it
// releases the render resources (canopy shadow masks, the fade texture),
// afterwards it restarts the main menu movie and the water system.
#ifdef VIBLIVION
void Main::ApplyBloomOverHDR()
{
    // Bloom after the tone map; HDR keeps its blend type.
    if (BSShaderManager::bHDR && BSShaderManager::bBlurShader)
        BSShaderManager::SetImageSpaceGlowParam(Renderer::iIniBlendTypeHDR.uValue.u, Renderer::iIniBlurPasses.uValue.u,
            Renderer::fIniBlurRadius.uValue.f, Renderer::fIniAlphaAddInterior.uValue.f,
            Renderer::fIniAlphaAddExterior.uValue.f, Renderer::iIniBlurTexSize.uValue.u);
}

extern BSShaderManager::SDInfo* g_apShaderSDInfo[0x1C];
extern SettingT<INISettingCollection> bDisplayLODBuildings;
extern SettingT<INISettingCollection> bDisplayLODTrees;
extern SettingT<INISettingCollection> uGridDistantCount;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> iMinGrassSize;
extern SettingT<INISettingCollection> fGrassEndDistance;
extern SettingT<INISettingCollection> fGrassStartFadeDistance;
SettingT<INISettingCollection> iMaxAnisotropy("iMaxAnisotropy:Display", 0);

// What the running game was set up with, to tell which settings changed.
static bool s_bVideoSnapshot;
static bool s_bSnapLODBuildings, s_bSnapLODTrees;
static UInt32 s_uiSnapGridDistant;
static SInt32 s_iSnapMinGrass;
static float s_fSnapFOV;
static bool s_bSnapHDRSetting;
static uint64_t s_uiSavedIniHash;

// The ini settings' values, to tell whether there is anything to save.
static uint64_t IniSettingsHash()
{
    uint64_t uiHash = 1469598103934665603ull;
    INISettingCollection& kIni = SettingT<INISettingCollection>::stCollection;
    for (BSSimpleList<Setting*>* pNode = &kIni.SettingsA; pNode && pNode->m_item; pNode = pNode->m_pkNext)
    {
        Setting* pSetting = pNode->m_item;
        if (pSetting->DataType() == 6)   // a string
        {
            for (const char* p = pSetting->uValue.str; p && *p; ++p)
                uiHash = (uiHash ^ (UInt8)*p) * 1099511628211ull;
        }
        else
            uiHash = (uiHash ^ (uint64_t)pSetting->uValue.u) * 1099511628211ull;
    }
    return uiHash;
}

void Main::SnapshotVideoSettings()
{
    if (s_bVideoSnapshot)
        return;
    s_bVideoSnapshot = true;
    s_bSnapLODBuildings = bDisplayLODBuildings.uValue.b;
    s_bSnapLODTrees = bDisplayLODTrees.uValue.b;
    s_uiSnapGridDistant = uGridDistantCount.uValue.u;
    s_iSnapMinGrass = iMinGrassSize.uValue.i;
    s_fSnapFOV = SceneGraph::fDefaultFOV.uValue.f;
    s_bSnapHDRSetting = Renderer::GetHighDynamicRange();
    s_uiSavedIniHash = IniSettingsHash();
}

// The image-space settings as Renderer::Init and Main's start resolve them.
void Main::ApplyImageSpaceParams()
{
    if (BSShaderManager::bHDR)
    {
        g_fSpeedTreeSpecMult = Renderer::fIniSISpecularMultHDR.uValue.f;
        g_fSIEmitMult = Renderer::fIniSIEmmisiveMultHDR.uValue.f;
        BlurShader::iBlendType = (BlurShader::eBlendType)Renderer::iIniBlendTypeHDR.uValue.u;
        HDRShader::iBlurPasses = Renderer::iIniBlurPassesHDR.uValue.i;
        HDRShader::fBlurRadius = Renderer::fIniBlurRadiusHDR.uValue.f;
        HDRShader::iBlurPassesInterior = Renderer::iIniBlurPassesHDRInterior.uValue.i;
        HDRShader::fBlurRadiusInterior = Renderer::fIniBlurRadiusHDRInterior.uValue.f;
        HDRShader::fBrightClamp = Renderer::fBrightClamp.uValue.f;
        HDRShader::fBrightClampInterior = Renderer::fBrightClampInterior.uValue.f;
        HDRShader::fBrightScale = Renderer::fBrightScale.uValue.f;
        HDRShader::fBrightScaleInterior = Renderer::fBrightScaleInterior.uValue.f;
        HDRShader::fEyeAdaptSpeed = Renderer::fEyeAdaptSpeed.uValue.f;
        HDRShader::fEyeAdaptSpeedInterior = Renderer::fEyeAdaptSpeedInterior.uValue.f;
        HDRShader::fEmissiveHDRMult = Renderer::fEmissiveHDRMult.uValue.f;
        HDRShader::fEmissiveHDRMultInterior = Renderer::fEmissiveHDRMultInterior.uValue.f;
        HDRShader::fUpperLUMClamp = Renderer::fUpperLUMClamp.uValue.f;
        HDRShader::fUpperLUMClampInterior = Renderer::fUpperLUMClampInterior.uValue.f;
        HDRShader::fTargetLUM = Renderer::fTargetLUM.uValue.f;
        HDRShader::fTargetLUMInterior = Renderer::fTargetLUMInterior.uValue.f;
        SkyShader::fSunBrightness = Renderer::fIniSunBrightnessHDR.uValue.f;
        SkyShader::fSkyBrightness = Renderer::fIniSkyBrightnessHDR.uValue.f;
    }
    else
    {
        BSShaderManager::SetImageSpaceGlowParam(Renderer::iIniBlendType.uValue.u, Renderer::iIniBlurPasses.uValue.u,
            Renderer::fIniBlurRadius.uValue.f, Renderer::fIniAlphaAddInterior.uValue.f,
            Renderer::fIniAlphaAddExterior.uValue.f, Renderer::iIniBlurTexSize.uValue.u);
        SkyShader::fSunBrightness = Renderer::fIniSunBrightness.uValue.f;
        SkyShader::fSkyBrightness = Renderer::fIniSkyBrightness.uValue.f;
        g_fSpeedTreeSpecMult = Renderer::fIniSISpecularMult.uValue.f;
        g_fSIEmitMult = Renderer::fIniSIEmmisiveMult.uValue.f;
    }
    Main::ApplyBloomOverHDR();
    BSShaderManager::fSunlightDimmer = Renderer::GetHighDynamicRange() ? Renderer::GetSunlightDimmerHDR() : Renderer::fSunlightDimmer.uValue.f;
}

// HDR loads the other shader package; each shader reloads its programs from it.
static void ReloadShadersForHDR(bool abHDR)
{
    BSShaderManager::bHDR = abHDR;
    g_pkInitTable = new ShaderBuffer(ShaderBuffer::GetShaderBufferLevel());
    g_pkInitTable->Load(g_pkInitTable->pcFileName);
    if (!g_pkInitTable->pData)
    {
        delete g_pkInitTable;
        g_pkInitTable = 0;
    }
    for (int i = 1; i < 0x1C; i++)
    {
        BSShaderManager::SDInfo* pInfo = g_apShaderSDInfo[i];
        BSShader* pShader = pInfo ? (BSShader*)(NiD3DShader*)pInfo->spShader : 0;
        if (!pShader || (i == 8 && !abHDR))
            continue;   // HDRShader's programs exist only in the HDR packages; off, it leaves the image-space chain
        pShader->ReloadShaders();
    }
    if (abHDR)
        BSShaderManager::GetSDInfo(8);
    if (g_pkInitTable)
    {
        delete g_pkInitTable;
        g_pkInitTable = 0;
    }
    // The image-space chain picks HDR or bloom when it is made.
    if (g_pkShutdownCubeMapCameraData)
    {
        BSImageSpaceRenderer::Delete(g_pkShutdownCubeMapCameraData);
        g_pkShutdownCubeMapCameraData = new BSImageSpaceRenderer;
    }
}

// Re-reads every file texture at the current iTexMipMapSkip.
void Main::ReloadFileTextures()
{
    NiDX9Renderer* pRenderer = Renderer::spRenderer;
    if (!pRenderer)
        return;
    std::vector<NiPointer<NiTexture> > kTextures;
    NiTexture::ms_kTextureListCriticalSection.Lock();
    for (NiTexture* p = NiTexture::ms_pkHead; p; p = p->m_pkNext)
        if (p->GetRefCount())   // a texture at 0 is being destroyed on another thread
            kTextures.push_back(p);
    NiTexture::ms_kTextureListCriticalSection.Unlock();
    UInt32 uiReloaded = 0;
    for (NiTexture* p : kTextures)
    {
        NiSourceTexture* pSource = NiDynamicCast(NiSourceTexture, p);
        // Cube maps and textures built from pixel data (FaceGen, the map) have no file to read again.
        if (!pSource || NiIsKindOf(NiSourceCubeMap, pSource) || pSource->GetSourcePixelData() || !pSource->GetRendererData())
            continue;
        const char* pName = pSource->GetFilename();
        if (!pName || !*pName)
            continue;
        pRenderer->PurgeTexture(pSource);
        pRenderer->CreateSourceTextureRendererData(pSource);
        uiReloaded++;
    }
    rhi::Log("Display: %u textures reloaded at mip skip %d", uiReloaded, g_iTexMipMapSkip);
}

// Rebuilds and force-loads the distant grid, as SetLandLODEnableWithForceLoad does.
void Main::ReloadDistantLOD(bool abResize)
{
    GridDistantArray* pGrid = tes ? tes->GetGridDistantArray() : 0;
    if (!pGrid)
        return;
    if (abResize)
    {
        delete pGrid;   // cancels the pending distant loads (ClearItem)
        pGrid = new GridDistantArray;
        pGrid->Init();
        tes->pGridDistantA = pGrid;
    }
    else
        pGrid->DetachAll();
    bool bExterior = tes->GetWorldSpace() && pPlayer && pPlayer->GetParentCell() && !pPlayer->GetParentCell()->GetInterior();
    if (bExterior && TESTerrainLODManager::IsLandLODEnabled())
        TESTerrainLODManager::SetLandLODEnableWithForceLoad(true);
}

// The grass position buffers are sized for iMinGrassSize when the first LOD manager is made.
void Main::ApplyGrassDensity()
{
    SInt32 iMin = iMinGrassSize.uValue.i < 20 ? 20 : iMinGrassSize.uValue.i;
    iMinGrassSize.uValue.i = iMin;
    if (iMin < s_iSnapMinGrass)
    {
        SInt32 iCap = 0x800 / iMin;
        delete[] TESTerrainLODManager::pLowpositions;
        delete[] TESTerrainLODManager::pLowcolors;
        TESTerrainLODManager::pLowpositions = new NiPoint3[iCap * iCap];
        TESTerrainLODManager::pLowcolors = new float[iCap * iCap];
        s_iSnapMinGrass = iMin;   // the buffers now fit this size and anything sparser
    }
    TallGrassShaderProperty::RemoveAllGrass();   // remade around the camera by the per-frame grass update
}

#ifdef __SWITCH__
void Main::SwapSwitchProfile(bool abDocked)
{
    // Save first, so the outgoing profile keeps what was changed this session.
    INISettingCollection& kIni = SettingT<INISettingCollection>::stCollection;
    if (!Repro::bActive)
        ((SettingCollection<Setting>*)&kIni)->WriteSettingsToFile(kIni.pSettingFile);
    Main::SnapshotVideoSettings();
    if (!port::nx::SwapProfile(abDocked))
        return;
    for (unsigned long i = 0; i < port::nx::ProfileKeyCount(); i++)
    {
        // "Section:Key" in the ini, "Key:Section" as a setting name.
        const char* pKey = port::nx::ProfileKey(i);
        const char* pColon = pKey ? strchr(pKey, ':') : 0;
        if (!pColon)
            continue;
        char acName[128];
        snprintf(acName, sizeof(acName), "%s:%.*s", pColon + 1, (int)(pColon - pKey), pKey);
        Setting* pSetting = 0;
        if (kIni.Get(acName, pSetting) && pSetting)
            kIni.ReadSetting(*pSetting);
    }
    Main::ApplyVideoSettings(true);
}
#endif

void Main::ApplyVideoSettings(bool abFromIni)
{
#ifdef VIBLIVION
    // A change that reloads world data (distant LOD, grass, textures, the water's resolution) finishes in world updates,
    // which menu mode skips: drawing the world before then reads half-replaced cells. The menu background is drawn
    // again only for changes without one; the rest show once the menu closes, as before.
    bool bWorldReload = abFromIni;
#endif
    Main::SnapshotVideoSettings();
    if (abFromIni)
    {
        // What VideoMenu's Return hands to the engine itself.
        BSShaderManager::bDisplayLODLand = bDisplayLODLandINI.uValue.b;
        BSShaderManager::uiObjectTypeShadowMask = (Renderer::QDoActorShadows() ? 8 : 0) | (Renderer::QDoStaticAndArchShadows() ? 2 : 0);
        Renderer::SetSpecularStart(Renderer::fSpecularLODStartFade.uValue.f);
        SetShadowFilter(Renderer::iShadowFilter.uValue.i);
        tes->GetWaterSystem()->ToggleWaterResolution();
        BSShaderManager::bDynamicWindowReflections = Renderer::bDynamicWindowReflections.uValue.b;
        BSTreeManager::ResetTreeLODLimits();
    }
    // Image space first: the device's multisampling depends on HDR.
    bool bImageSpace = Renderer::QDoImageSpaceEffects() && BSShaderManager::eShaderLevel >= 2;
    bool bHDR = Renderer::GetHighDynamicRange() && bImageSpace && Renderer::bFloatBlend;
    bool bBlur = bImageSpace && Renderer::GetUseBlurShader();   // bloom runs after the HDR tone map when both are on
    BSShaderManager::bBlurShader = bBlur;
    // Only a changed setting swaps the shaders: startup may have resolved HDR differently (unsupported, say).
    if (Renderer::GetHighDynamicRange() != s_bSnapHDRSetting)
    {
        s_bSnapHDRSetting = Renderer::GetHighDynamicRange();
        if (bHDR != BSShaderManager::bHDR)
            ReloadShadersForHDR(bHDR);
    }
    ApplyImageSpaceParams();
    Renderer::ApplyDisplaySettings();
    rhi::SetAnisotropy(iMaxAnisotropy.uValue.i);
    if (Renderer::iTexMipMapSkip.uValue.i != g_iTexMipMapSkip)
    {
        g_iTexMipMapSkip = Renderer::iTexMipMapSkip.uValue.i;
        ReloadFileTextures();
#ifdef VIBLIVION
        bWorldReload = true;
#endif
    }
    UInt16 usShadow = (UInt16)Renderer::iShadowMapResolution.uValue.u;
    if (usShadow >= 128 && usShadow <= 4096 && usShadow != BSShaderManager::usShadowMapResolution && BSShaderManager::pTextureManager)
    {
        // Main::OnIdle refills the frustum shadow pool at the new size next frame.
        UInt16 usOld = BSShaderManager::usShadowMapResolution;
        BSShaderManager::pTextureManager->SetFrustumShadowTextureCount(NiRenderer::GetRenderer(), 0);
        BSShaderManager::usShadowMapResolution = usShadow;
        BSShaderManager::pTextureManager->ClearShadowDepthBuffer();
        BSShaderManager::pTextureManager->FreeUnusedSized(usOld, usOld);
    }
    if (iMinGrassSize.uValue.i != s_iSnapMinGrass || abFromIni)
    {
        ApplyGrassDensity();
#ifdef VIBLIVION
        bWorldReload = true;
#endif
    }
    bool bResize = uGridDistantCount.uValue.u != s_uiSnapGridDistant;
#ifdef VIBLIVION
    // The grid keeps the size it was built with; the snapshot can be taken after the range changed (the first-start
    // preset sets LOD Range before the first ApplyVideoSettings). A grid of another size puts its loaded centre in the
    // wrong slots, and the far models of the cells around the player stay drawn over their full models.
    if (GridDistantArray* pGrid = tes ? tes->GetGridDistantArray() : 0)
        if (pGrid->GetDimension() != uGridsToLoad.uValue.u + 2 * uGridDistantCount.uValue.u)
            bResize = true;
#endif
    if (bResize || bDisplayLODBuildings.uValue.b != s_bSnapLODBuildings || bDisplayLODTrees.uValue.b != s_bSnapLODTrees)
    {
        ReloadDistantLOD(bResize);
#ifdef VIBLIVION
        bWorldReload = true;
#endif
        s_uiSnapGridDistant = uGridDistantCount.uValue.u;
        s_bSnapLODBuildings = bDisplayLODBuildings.uValue.b;
        s_bSnapLODTrees = bDisplayLODTrees.uValue.b;
    }
    if (SceneGraph::fDefaultFOV.uValue.f != s_fSnapFOV && pPlayer)
    {
        s_fSnapFOV = SceneGraph::fDefaultFOV.uValue.f;
        pPlayer->SetFOV(s_fSnapFOV);
    }
#ifdef VIBLIVION
    if (Interface::GetMenuMode())
        s_iMenuBGRefreshFrames = bWorldReload ? 0 : 20;
#endif
    // Saved now when anything changed, not only at a clean quit.
    // Not while a repro script runs: its changes are undone when it ends.
    uint64_t uiHash = IniSettingsHash();
    if (uiHash != s_uiSavedIniHash && !Repro::bActive)
    {
        s_uiSavedIniHash = uiHash;
        INISettingCollection& kIni = SettingT<INISettingCollection>::stCollection;
        ((SettingCollection<Setting>*)&kIni)->WriteSettingsToFile(kIni.pSettingFile);
    }
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00405440 XB1.2.1 ? PC1.2 0x00405400 PC1.1 0x00406940 PC1.0 0x00406A70 XB1.0 ?.
bool Main::ResetDeviceCallback(bool abBeforeReset, void* apData)
{
	if (abBeforeReset)
	{
		if (MoviePlayer::GetPlayingSequence())
		{
			MoviePlayer::StopSequence();
			MoviePlayer::WaitForSequenceToEnd();
		}
		if (MoviePlayer::GetPlaying())
			MoviePlayer::Stop();
		BSShaderAccumulator* pPool = BSShaderManager::GetAccumulator();
		if (pPool)
			pPool->ClearAllQueries();

		SInt32 iSize = tes->GetGridCellA()->GetDimension();
		for (SInt32 x = 0; x < iSize; x++)
		{
			for (SInt32 y = 0; y < iSize; y++)
			{
				TESObjectCELL* pCell = tes->GetGridCell(x, y)->pCell;
				if (pCell)
				{
					NiRenderedTexture* pTexture;
					_D3DLOCKED_RECT* pRect;
					pCell->GetCanopyShadowMask(pTexture, pRect);
					if (pTexture && pRect && pRect->pBits)
						pRect->pBits = 0;
				}
			}
		}

		if (Main::spMenuBGTexture)
		{
			BSShaderManager::pTextureManager->ReturnRenderedTexture(Main::spMenuBGTexture);
			Main::spMenuBGTexture = 0;
			if (g_bMenuBGActive)
				g_fMenuBGBlendValue = 0.0f;
			g_bMenuBGActive = false;
		}
		Main::bMenuBGReady = false;
		return true;
	}

	if (!MoviePlayer::GetPlaying() &&
		Interface::IsMenuIDVisible(Interface::eMainMenu, 0))
		MoviePlayer::PlayBackground(MoviePlayer::sMainMenuMovie.uValue.str, true);
	if (BSShaderManager::bHDR)
		ReleaseHDRLumTexture();
	TESWaterSystem* pWater = (TESWaterSystem*)tes->GetWaterSystem();
	if (pWater && TESWaterSystem::GetWaterEnabled())
	{
		pWater->DisableWaterSystem(true);
		((TESWaterSystem*)tes->GetWaterSystem())->EnableWaterSystem();
	}
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
	if (BSShaderManager::GetShadowSceneNode(0))
		Sky::GetInstance()->bQueuedFullWindowUpdate = 1;
#endif
	return true;
}

// File name of Oblivion.ini.

// Name src: inferred.
// FUNCTION PC1.2.1 F0x006B9510 XB1.2.1 ? PC1.2 F0x006B8EF0 PC1.1 F0x006A0160 PC1.0 F0x006A0140 XB1.0 ?.
ProfileEntry* ProfileAverager::GetMaxFrame()
{
    return pMaxFrame;
}


// FUNCTION PC1.2.1 0x00404A00 XB1.2.1 0x82115B40 PC1.2 0x00404A10 PC1.1 0x00404BA0 PC1.0 0x00404B80 XB1.0 ?.
Main::Main(HWND__* ahWnd, HINSTANCE__* ahInstance)
{
    bQuitGame = 0;
    bResetGame = 0;
    bGameActive = 0;
    bOnIdle = 0;
    bReloadContent = 0;
    iMemoryPassesRun = 0;
    hWnd = ahWnd;
    hInstance = ahInstance;
    DWORD uiThreadID = GetCurrentThreadId();
    void** phThread = &hThreadHandle;
    iThreadID = uiThreadID;
    *phThread = 0;
    HANDLE hThread = GetCurrentThread();
    DuplicateHandle(0, hThread, 0, phThread, 0, 0, 0);
    SetThreadName(iThreadID, "Main");
    pControls = new Controls(ahInstance);
    pControls->LoadControls();
    pAudioManager = new AudioManager(hWnd);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00404B00 XB1.2.1 0x8211A4C0 PC1.2 0x00404B10 PC1.1 0x00404DC0 PC1.0 0x00404DA0 XB1.0 ?.
#ifdef XENON
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211A4C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool Main::LoadPluginsFromFile(FILE* pFile)
{
    char acLine[0x200];
    bool bFound = false;
#else
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00404B00 XB1.2.1 - PC1.2 0x00404B10 PC1.1 0x00404DC0 PC1.0 0x00404DA0 XB1.0 -.
bool Main::LoadPluginsFromFile(const char* pPath, const char* pFilename)
{
    char acPath[0x104];
    char acLine[0x200];
    bool bFound = false;
    strcpy(acPath, pPath);
    strcat(acPath, pFilename);
    FILE* pFile = fopen(acPath, "r");
    if (pFile)
#endif
    {
        while (fgets(acLine, 0x200, pFile))
        {
            UInt32 uiLen = strlen(acLine);
            if (acLine[0] != '#' && uiLen > 1)
            {
                if (acLine[uiLen - 1] == '\n')
                    acLine[uiLen - 1] = 0;
                if (TESFile* pPlugin = pDataHandler->GetListFile(acLine))
                {
                    pPlugin->SetChecked(true);
                    bFound = true;
                }
            }
        }
        fclose(pFile);
    }
    return bFound;
}

// INIT PC1.2.1 0x009D8290 XB1.2.1 ? PC1.2 0x009D7FB0 PC1.1 0x00999790 PC1.0 0x009989B0 XB1.0 ?.
// DEST PC1.2.1 0x00A16700 XB1.2.1 ? PC1.2 0x00A16420 PC1.1 0x009EF220 PC1.0 0x009DDBD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02C90 XB1.2.1 ? PC1.2 0x00B02C90 PC1.1 0x00AEAB70 PC1.0 0x00AD5260 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile1("sTestFile1:General", "");

// INIT PC1.2.1 0x009D82F0 XB1.2.1 ? PC1.2 0x009D8010 PC1.1 0x009997B0 PC1.0 0x009989D0 XB1.0 ?.
// DEST PC1.2.1 0x00A16730 XB1.2.1 ? PC1.2 0x00A16450 PC1.1 0x009EF230 PC1.0 0x009DDBE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02C98 XB1.2.1 ? PC1.2 0x00B02C98 PC1.1 0x00AEAAFC PC1.0 0x00AD51EC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile2("sTestFile2:General", "");

// INIT PC1.2.1 0x009D8350 XB1.2.1 ? PC1.2 0x009D8070 PC1.1 0x009997D0 PC1.0 0x009989F0 XB1.0 ?.
// DEST PC1.2.1 0x00A16760 XB1.2.1 ? PC1.2 0x00A16480 PC1.1 0x009EF240 PC1.0 0x009DDBF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CA0 XB1.2.1 ? PC1.2 0x00B02CA0 PC1.1 0x00AEAC18 PC1.0 0x00AD5308 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile3("sTestFile3:General", "");

// INIT PC1.2.1 0x009D83B0 XB1.2.1 ? PC1.2 0x009D80D0 PC1.1 0x009997F0 PC1.0 0x00998A10 XB1.0 ?.
// DEST PC1.2.1 0x00A16790 XB1.2.1 ? PC1.2 0x00A164B0 PC1.1 0x009EF250 PC1.0 0x009DDC00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CA8 XB1.2.1 ? PC1.2 0x00B02CA8 PC1.1 0x00AEAB38 PC1.0 0x00AD5228 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile4("sTestFile4:General", "");

// INIT PC1.2.1 0x009D8410 XB1.2.1 ? PC1.2 0x009D8130 PC1.1 0x00999810 PC1.0 0x00998A30 XB1.0 ?.
// DEST PC1.2.1 0x00A167C0 XB1.2.1 ? PC1.2 0x00A164E0 PC1.1 0x009EF260 PC1.0 0x009DDC10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CB0 XB1.2.1 ? PC1.2 0x00B02CB0 PC1.1 0x00AEABA8 PC1.0 0x00AD5298 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile5("sTestFile5:General", "");

// INIT PC1.2.1 0x009D8470 XB1.2.1 ? PC1.2 0x009D8190 PC1.1 0x00999830 PC1.0 0x00998A50 XB1.0 ?.
// DEST PC1.2.1 0x00A167F0 XB1.2.1 ? PC1.2 0x00A16510 PC1.1 0x009EF270 PC1.0 0x009DDC20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CB8 XB1.2.1 ? PC1.2 0x00B02CB8 PC1.1 0x00AEACA0 PC1.0 0x00AD5390 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile6("sTestFile6:General", "");

// INIT PC1.2.1 0x009D84D0 XB1.2.1 ? PC1.2 0x009D81F0 PC1.1 0x00999850 PC1.0 0x00998A70 XB1.0 ?.
// DEST PC1.2.1 0x00A16820 XB1.2.1 ? PC1.2 0x00A16540 PC1.1 0x009EF280 PC1.0 0x009DDC30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CC0 XB1.2.1 ? PC1.2 0x00B02CC0 PC1.1 0x00AEAC4C PC1.0 0x00AD533C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile7("sTestFile7:General", "");

// INIT PC1.2.1 0x009D8530 XB1.2.1 ? PC1.2 0x009D8250 PC1.1 0x00999870 PC1.0 0x00998A90 XB1.0 ?.
// DEST PC1.2.1 0x00A16850 XB1.2.1 ? PC1.2 0x00A16570 PC1.1 0x009EF290 PC1.0 0x009DDC40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CC8 XB1.2.1 ? PC1.2 0x00B02CC8 PC1.1 0x00AEACC4 PC1.0 0x00AD53B4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile8("sTestFile8:General", "");

// INIT PC1.2.1 0x009D8590 XB1.2.1 ? PC1.2 0x009D82B0 PC1.1 0x00999890 PC1.0 0x00998AB0 XB1.0 ?.
// DEST PC1.2.1 0x00A16880 XB1.2.1 ? PC1.2 0x00A165A0 PC1.1 0x009EF2A0 PC1.0 0x009DDC50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CD0 XB1.2.1 ? PC1.2 0x00B02CD0 PC1.1 0x00AEABD0 PC1.0 0x00AD52C0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile9("sTestFile9:General", "");

// INIT PC1.2.1 0x009D85F0 XB1.2.1 ? PC1.2 0x009D8310 PC1.1 0x009998B0 PC1.0 0x00998AD0 XB1.0 ?.
// DEST PC1.2.1 0x00A168B0 XB1.2.1 ? PC1.2 0x00A165D0 PC1.1 0x009EF2B0 PC1.0 0x009DDC60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CD8 XB1.2.1 ? PC1.2 0x00B02CD8 PC1.1 0x00AEAC80 PC1.0 0x00AD5370 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sTestFile10("sTestFile10:General", "");

// INIT PC1.2.1 0x009D8650 XB1.2.1 ? PC1.2 0x009D8370 PC1.1 0x009998D0 PC1.0 0x00998AF0 XB1.0 ?.
// DEST PC1.2.1 0x00A168E0 XB1.2.1 ? PC1.2 0x00A16600 PC1.1 0x009EF2C0 PC1.0 0x009DDC70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CE0 XB1.2.1 ? PC1.2 0x00B02CE0 PC1.1 0x00AEAC2C PC1.0 0x00AD531C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sStartingCell("sStartingCell:General", "");

// INIT PC1.2.1 0x009D86B0 XB1.2.1 ? PC1.2 0x009D83D0 PC1.1 0x009998F0 PC1.0 0x00998B10 XB1.0 ?.
// DEST PC1.2.1 0x00A16910 XB1.2.1 ? PC1.2 0x00A16630 PC1.1 0x009EF2D0 PC1.0 0x009DDC80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CE8 XB1.2.1 ? PC1.2 0x00B02CE8 PC1.1 0x00AEAB24 PC1.0 0x00AD5214 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseMyGamesDirectory("bUseMyGamesDirectory:General", true);

// INIT PC1.2.1 0x009D8710 XB1.2.1 ? PC1.2 0x009D8430 PC1.1 0x00999910 PC1.0 0x00998B30 XB1.0 ?.
// DEST PC1.2.1 0x00A16940 XB1.2.1 ? PC1.2 0x00A16660 PC1.1 0x009EF2E0 PC1.0 0x009DDC90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CF0 XB1.2.1 ? PC1.2 0x00B02CF0 PC1.1 0x00AEABC4 PC1.0 0x00AD52B4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sStartingWorld("sStartingWorld:General", "");

// INIT PC1.2.1 0x009D8770 XB1.2.1 ? PC1.2 0x009D8490 PC1.1 0x00999930 PC1.0 0x00998B50 XB1.0 ?.
// DEST PC1.2.1 0x00A16970 XB1.2.1 ? PC1.2 0x00A16690 PC1.1 0x009EF2F0 PC1.0 0x009DDCA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02CF8 XB1.2.1 ? PC1.2 0x00B02CF8 PC1.1 0x00AEABA0 PC1.0 0x00AD5290 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sStartingCellX("sStartingCellX:General", "");

// INIT PC1.2.1 0x009D87D0 XB1.2.1 ? PC1.2 0x009D84F0 PC1.1 0x00999950 PC1.0 0x00998B70 XB1.0 ?.
// DEST PC1.2.1 0x00A169A0 XB1.2.1 ? PC1.2 0x00A166C0 PC1.1 0x009EF300 PC1.0 0x009DDCB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D00 XB1.2.1 ? PC1.2 0x00B02D00 PC1.1 0x00AEAB68 PC1.0 0x00AD5258 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sStartingCellY("sStartingCellY:General", "");

// INIT PC1.2.1 0x009D8830 XB1.2.1 ? PC1.2 0x009D8550 PC1.1 0x00999970 PC1.0 0x00998B90 XB1.0 ?.
// DEST PC1.2.1 0x00A169D0 XB1.2.1 ? PC1.2 0x00A166F0 PC1.1 0x009EF310 PC1.0 0x009DDCC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D08 XB1.2.1 ? PC1.2 0x00B02D08 PC1.1 0x00AEAB60 PC1.0 0x00AD5250 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bRunVTuneTest("bRunVTuneTest:General", false);

// INIT PC1.2.1 0x009D8890 XB1.2.1 ? PC1.2 0x009D85B0 PC1.1 0x00999990 PC1.0 0x00998BB0 XB1.0 ?.
// DEST PC1.2.1 0x00A16A00 XB1.2.1 ? PC1.2 0x00A16720 PC1.1 0x009EF320 PC1.0 0x009DDCD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D10 XB1.2.1 ? PC1.2 0x00B02D10 PC1.1 0x00AEACD4 PC1.0 0x00AD53C4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iFPSClamp("iFPSClamp:General", 0);

// INIT PC1.2.1 0x009D88F0 XB1.2.1 ? PC1.2 0x009D8610 PC1.1 0x009999B0 PC1.0 0x00998BD0 XB1.0 ?.
// DEST PC1.2.1 0x00A16A30 XB1.2.1 ? PC1.2 0x00A16750 PC1.1 0x009EF330 PC1.0 0x009DDCE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D18 XB1.2.1 ? PC1.2 0x00B02D18 PC1.1 0x00AEABF8 PC1.0 0x00AD52E8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseThreadedParticleSystem("bUseThreadedParticleSystem:General", false);

// INIT PC1.2.1 0x009D8950 XB1.2.1 ? PC1.2 0x009D8670 PC1.1 0x009999D0 PC1.0 0x00998BF0 XB1.0 ?.
// DEST PC1.2.1 0x00A16A60 XB1.2.1 ? PC1.2 0x00A16780 PC1.1 0x009EF340 PC1.0 0x009DDCF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D20 XB1.2.1 ? PC1.2 0x00B02D20 PC1.1 0x00AEAC10 PC1.0 0x00AD5300 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseThreadedMorpher("bUseThreadedMorpher:General", false);

// INIT PC1.2.1 0x009D89B0 XB1.2.1 ? PC1.2 0x009D86D0 PC1.1 0x009999F0 PC1.0 0x00998C10 XB1.0 ?.
// DEST PC1.2.1 0x00A16A90 XB1.2.1 ? PC1.2 0x00A167B0 PC1.1 0x009EF350 PC1.0 0x009DDD00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D28 XB1.2.1 ? PC1.2 0x00B02D28 PC1.1 0x00AEACAC PC1.0 0x00AD539C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseThreadedTempEffects("bUseThreadedTempEffects:General", false);

// INIT PC1.2.1 0x009D8A10 XB1.2.1 ? PC1.2 0x009D8730 PC1.1 0x00999A10 PC1.0 0x00998C30 XB1.0 ?.
// DEST PC1.2.1 0x00A16AC0 XB1.2.1 ? PC1.2 0x00A167E0 PC1.1 0x009EF360 PC1.0 0x009DDD10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D30 XB1.2.1 ? PC1.2 0x00B02D30 PC1.1 0x00AEAB88 PC1.0 0x00AD5278 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDisplayBoundingVolumes("bDisplayBoundingVolumes:General", false);

// INIT PC1.2.1 0x009D8A70 XB1.2.1 ? PC1.2 0x009D8790 PC1.1 0x00999A30 PC1.0 0x00998C50 XB1.0 ?.
// DEST PC1.2.1 0x00A16AF0 XB1.2.1 ? PC1.2 0x00A16810 PC1.1 0x009EF370 PC1.0 0x009DDD20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D38 XB1.2.1 ? PC1.2 0x00B02D38 PC1.1 0x00AEAC00 PC1.0 0x00AD52F0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bEnableBoundingVolumeOcclusion("bEnableBoundingVolumeOcclusion:General", false);

// INIT PC1.2.1 0x009D8AD0 XB1.2.1 ? PC1.2 0x009D87F0 PC1.1 0x00999A50 PC1.0 0x00998C70 XB1.0 ?.
// DEST PC1.2.1 0x00A16B20 XB1.2.1 ? PC1.2 0x00A16840 PC1.1 0x009EF380 PC1.0 0x009DDD30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D40 XB1.2.1 ? PC1.2 0x00B02D40 PC1.1 0x00AEACBC PC1.0 0x00AD53AC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sCameraPathNif("sNif:CameraPath", "Test\\CameraPath.nif");

// INIT PC1.2.1 0x009D8B30 XB1.2.1 ? PC1.2 0x009D8850 PC1.1 0x00999A70 PC1.0 0x00998C90 XB1.0 ?.
// DEST PC1.2.1 0x00A16B50 XB1.2.1 ? PC1.2 0x00A16870 PC1.1 0x009EF390 PC1.0 0x009DDD40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D48 XB1.2.1 ? PC1.2 0x00B02D48 PC1.1 0x00AEAC6C PC1.0 0x00AD535C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iCameraPathFPS("iFPS:CameraPath", 60);

// INIT PC1.2.1 0x009D8B90 XB1.2.1 ? PC1.2 0x009D88B0 PC1.1 0x00999A90 PC1.0 0x00998CB0 XB1.0 ?.
// DEST PC1.2.1 0x00A16B80 XB1.2.1 ? PC1.2 0x00A168A0 PC1.1 0x009EF3A0 PC1.0 0x009DDD50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D50 XB1.2.1 ? PC1.2 0x00B02D50 PC1.1 0x00AEAC24 PC1.0 0x00AD5314 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sCameraPathDir("sDirectoryName:CameraPath", "TestCameraPath");

// INIT PC1.2.1 0x009D8BF0 XB1.2.1 ? PC1.2 0x009D8910 PC1.1 0x00999AB0 PC1.0 0x00998CD0 XB1.0 ?.
// DEST PC1.2.1 0x00A16BB0 XB1.2.1 ? PC1.2 0x00A168D0 PC1.1 0x009EF3B0 PC1.0 0x009DDD60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D58 XB1.2.1 ? PC1.2 0x00B02D58 PC1.1 0x00AEAC60 PC1.0 0x00AD5350 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iCameraPathTake("iTake:CameraPath", 0);

// INIT PC1.2.1 0x009D8C50 XB1.2.1 ? PC1.2 0x009D8970 PC1.1 0x00999AD0 PC1.0 0x00998CF0 XB1.0 ?.
// DEST PC1.2.1 0x00A16BE0 XB1.2.1 ? PC1.2 0x00A16900 PC1.1 0x009EF3C0 PC1.0 0x009DDD70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D60 XB1.2.1 ? PC1.2 0x00B02D60 PC1.1 0x00AEAB94 PC1.0 0x00AD5284 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseHardDriveCache("bUseHardDriveCache:General", false);

// INIT PC1.2.1 0x009D8CB0 XB1.2.1 ? PC1.2 0x009D89D0 PC1.1 0x00999AF0 PC1.0 0x00998D10 XB1.0 ?.
// DEST PC1.2.1 0x00A16C10 XB1.2.1 ? PC1.2 0x00A16930 PC1.1 0x009EF3D0 PC1.0 0x009DDD80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D68 XB1.2.1 ? PC1.2 0x00B02D68 PC1.1 0x00AEAD04 PC1.0 0x00AD53F4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODLandVerticalBias("fLODLandVerticalBias:LOD", 0.0f);

// INIT PC1.2.1 0x009D8D10 XB1.2.1 ? PC1.2 0x009D8A30 PC1.1 0x00999B10 PC1.0 0x00998D30 XB1.0 ?.
// DEST PC1.2.1 0x00A16C40 XB1.2.1 ? PC1.2 0x00A16960 PC1.1 0x009EF3E0 PC1.0 0x009DDD90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D70 XB1.2.1 ? PC1.2 0x00B02D70 PC1.1 0x00AEAB18 PC1.0 0x00AD5208 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDisplayLODLandINI("bDisplayLODLand:LOD", true);

// INIT PC1.2.1 0x009D8D70 XB1.2.1 ? PC1.2 0x009D8A90 PC1.1 0x00999B30 PC1.0 0x00998D50 XB1.0 ?.
// DEST PC1.2.1 0x00A16C70 XB1.2.1 ? PC1.2 0x00A16990 PC1.1 0x009EF3F0 PC1.0 0x009DDDA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D78 XB1.2.1 ? PC1.2 0x00B02D78 PC1.1 0x00AEACB4 PC1.0 0x00AD53A4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLocalTreeMipMapLODBiasINI("fLocalTreeMipMapLODBias:SpeedTree", -0.25f);

// INIT PC1.2.1 0x009D8DD0 XB1.2.1 ? PC1.2 0x009D8AF0 PC1.1 0x00999B50 PC1.0 0x00998D70 XB1.0 ?.
// DEST PC1.2.1 0x00A16CA0 XB1.2.1 ? PC1.2 0x00A169C0 PC1.1 0x009EF400 PC1.0 0x009DDDB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D80 XB1.2.1 ? PC1.2 0x00B02D80 PC1.1 0x00AEAC74 PC1.0 0x00AD5364 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODTreeMipMapLODBiasINI("fLODTreeMipMapLODBias:SpeedTree", -0.75f);

// INIT PC1.2.1 0x009D8E30 XB1.2.1 ? PC1.2 0x009D8B50 PC1.1 0x00999B70 PC1.0 0x00998D90 XB1.0 ?.
// DEST PC1.2.1 0x00A16CD0 XB1.2.1 ? PC1.2 0x00A169F0 PC1.1 0x009EF410 PC1.0 0x009DDDC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D88 XB1.2.1 0x82A6FC50 PC1.2 0x00B02D88 PC1.1 0x00AEAC98 PC1.0 0x00AD5388 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fMenuBGBlurRadius("fMenuBGBlurRadius:Interface", 2.0f);

// INIT PC1.2.1 0x009D8E90 XB1.2.1 ? PC1.2 0x009D8BB0 PC1.1 0x00999B90 PC1.0 0x00998DB0 XB1.0 ?.
// DEST PC1.2.1 0x00A16D00 XB1.2.1 ? PC1.2 0x00A16A20 PC1.1 0x009EF420 PC1.0 0x009DDDD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D90 XB1.2.1 ? PC1.2 0x00B02D90 PC1.1 0x00AEABB8 PC1.0 0x00AD52A8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutObjectMultComplex("fLODFadeOutObjectMultComplex:LOD", 1.0f);

// INIT PC1.2.1 0x009D8EF0 XB1.2.1 ? PC1.2 0x009D8C10 PC1.1 0x00999BB0 PC1.0 0x00998DD0 XB1.0 ?.
// DEST PC1.2.1 0x00A16D30 XB1.2.1 ? PC1.2 0x00A16A50 PC1.1 0x009EF430 PC1.0 0x009DDDE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02D98 XB1.2.1 ? PC1.2 0x00B02D98 PC1.1 0x00AEACDC PC1.0 0x00AD53CC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutItemMultComplex("fLODFadeOutItemMultComplex:LOD", 1.0f);

// INIT PC1.2.1 0x009D8F50 XB1.2.1 ? PC1.2 0x009D8C70 PC1.1 0x00999BD0 PC1.0 0x00998DF0 XB1.0 ?.
// DEST PC1.2.1 0x00A16D60 XB1.2.1 ? PC1.2 0x00A16A80 PC1.1 0x009EF440 PC1.0 0x009DDDF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DA0 XB1.2.1 ? PC1.2 0x00B02DA0 PC1.1 0x00AEAC3C PC1.0 0x00AD532C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutActorMultComplex("fLODFadeOutActorMultComplex:LOD", 1.0f);

// INIT PC1.2.1 0x009D8FB0 XB1.2.1 ? PC1.2 0x009D8CD0 PC1.1 0x00999BF0 PC1.0 0x00998E10 XB1.0 ?.
// DEST PC1.2.1 0x00A16D90 XB1.2.1 ? PC1.2 0x00A16AB0 PC1.1 0x009EF450 PC1.0 0x009DDE00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DA8 XB1.2.1 ? PC1.2 0x00B02DA8 PC1.1 0x00AEAB10 PC1.0 0x00AD5200 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutObjectMultCity("fLODFadeOutObjectMultCity:LOD", 1.0f);

// INIT PC1.2.1 0x009D9010 XB1.2.1 ? PC1.2 0x009D8D30 PC1.1 0x00999C10 PC1.0 0x00998E30 XB1.0 ?.
// DEST PC1.2.1 0x00A16DC0 XB1.2.1 ? PC1.2 0x00A16AE0 PC1.1 0x009EF460 PC1.0 0x009DDE10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DB0 XB1.2.1 ? PC1.2 0x00B02DB0 PC1.1 0x00AEAC34 PC1.0 0x00AD5324 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutItemMultCity("fLODFadeOutItemMultCity:LOD", 1.0f);

// INIT PC1.2.1 0x009D9070 XB1.2.1 ? PC1.2 0x009D8D90 PC1.1 0x00999C30 PC1.0 0x00998E50 XB1.0 ?.
// DEST PC1.2.1 0x00A16DF0 XB1.2.1 ? PC1.2 0x00A16B10 PC1.1 0x009EF470 PC1.0 0x009DDE20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DB8 XB1.2.1 ? PC1.2 0x00B02DB8 PC1.1 0x00AEAC44 PC1.0 0x00AD5334 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutActorMultCity("fLODFadeOutActorMultCity:LOD", 1.0f);

// INIT PC1.2.1 0x009D90D0 XB1.2.1 ? PC1.2 0x009D8DF0 PC1.1 0x00999C50 PC1.0 0x00998E70 XB1.0 ?.
// DEST PC1.2.1 0x00A16E20 XB1.2.1 ? PC1.2 0x00A16B40 PC1.1 0x009EF480 PC1.0 0x009DDE30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DC0 XB1.2.1 ? PC1.2 0x00B02DC0 PC1.1 0x00AEAB08 PC1.0 0x00AD51F8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutObjectMultInterior("fLODFadeOutObjectMultInterior:LOD", 1.0f);

// INIT PC1.2.1 0x009D9130 XB1.2.1 ? PC1.2 0x009D8E50 PC1.1 0x00999C70 PC1.0 0x00998E90 XB1.0 ?.
// DEST PC1.2.1 0x00A16E50 XB1.2.1 ? PC1.2 0x00A16B70 PC1.1 0x009EF490 PC1.0 0x009DDE40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DC8 XB1.2.1 ? PC1.2 0x00B02DC8 PC1.1 0x00AEAC88 PC1.0 0x00AD5378 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutItemMultInterior("fLODFadeOutItemMultInterior:LOD", 1.0f);

// INIT PC1.2.1 0x009D9190 XB1.2.1 ? PC1.2 0x009D8EB0 PC1.1 0x00999C90 PC1.0 0x00998EB0 XB1.0 ?.
// DEST PC1.2.1 0x00A16E80 XB1.2.1 ? PC1.2 0x00A16BA0 PC1.1 0x009EF4A0 PC1.0 0x009DDE50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DD0 XB1.2.1 ? PC1.2 0x00B02DD0 PC1.1 0x00AEAAF0 PC1.0 0x00AD51E0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODFadeOutActorMultInterior("fLODFadeOutActorMultInterior:LOD", 1.0f);

// INIT PC1.2.1 0x009D91F0 XB1.2.1 ? PC1.2 0x009D8F10 PC1.1 0x00999CB0 PC1.0 0x00998ED0 XB1.0 ?.
// DEST PC1.2.1 0x00A16EB0 XB1.2.1 ? PC1.2 0x00A16BD0 PC1.1 0x009EF4B0 PC1.0 0x009DDE60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DD8 XB1.2.1 ? PC1.2 0x00B02DD8 PC1.1 0x00AEAC08 PC1.0 0x00AD52F8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sCopyProtectionTitle("sCopyProtectionTitle:CopyProtectionStrings", "CD-ROM Drive Not Found");

// INIT PC1.2.1 0x009D9250 XB1.2.1 ? PC1.2 0x009D8F70 PC1.1 0x00999CD0 PC1.0 0x00998EF0 XB1.0 ?.
// DEST PC1.2.1 0x00A16EE0 XB1.2.1 ? PC1.2 0x00A16C00 PC1.1 0x009EF4C0 PC1.0 0x009DDE70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DE0 XB1.2.1 ? PC1.2 0x00B02DE0 PC1.1 0x00AEACF0 PC1.0 0x00AD53E0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sCopyProtectionMessage("sCopyProtectionMessage:CopyProtectionStrings", "Unable to find a CD-ROM/DVD drive on this computer.");

// INIT PC1.2.1 0x009D92B0 XB1.2.1 ? PC1.2 0x009D8FD0 PC1.1 0x00999CF0 PC1.0 0x00998F10 XB1.0 ?.
// DEST PC1.2.1 0x00A16F10 XB1.2.1 ? PC1.2 0x00A16C30 PC1.1 0x009EF4D0 PC1.0 0x009DDE80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DE8 XB1.2.1 ? PC1.2 0x00B02DE8 PC1.1 0x00AEABE4 PC1.0 0x00AD52D4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sCopyProtectionTitle2("sCopyProtectionTitle2:CopyProtectionStrings", "Oblivion Disc Not Found");

// INIT PC1.2.1 0x009D9310 XB1.2.1 ? PC1.2 0x009D9030 PC1.1 0x00999D10 PC1.0 0x00998F30 XB1.0 ?.
// DEST PC1.2.1 0x00A16F40 XB1.2.1 ? PC1.2 0x00A16C60 PC1.1 0x009EF4E0 PC1.0 0x009DDE90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DF0 XB1.2.1 ? PC1.2 0x00B02DF0 PC1.1 0x00AEACCC PC1.0 0x00AD53BC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sCopyProtectionMessage2("sCopyProtectionMessage2:CopyProtectionStrings", "Insert the Oblivion Disc.");

// INIT PC1.2.1 0x009D9370 XB1.2.1 ? PC1.2 0x009D9090 PC1.1 0x00999D30 PC1.0 0x00998F50 XB1.0 ?.
// DEST PC1.2.1 0x00A16F70 XB1.2.1 ? PC1.2 0x00A16C90 PC1.1 0x009EF4F0 PC1.0 0x009DDEA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02DF8 XB1.2.1 ? PC1.2 0x00B02DF8 PC1.1 0x00AEAB78 PC1.0 0x00AD5268 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseBackgroundFileLoader("bUseBackgroundFileLoader:BackgroundLoad", false);

// INIT PC1.2.1 0x009D93E0 XB1.2.1 ? PC1.2 0x009D9100 PC1.1 0x00999D90 PC1.0 0x00998FB0 XB1.0 ?.
// DEST PC1.2.1 0x00A16FA0 XB1.2.1 ? PC1.2 0x00A16CC0 PC1.1 0x009EF500 PC1.0 0x009DDEB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02E0C XB1.2.1 0x82A6FCB4 PC1.2 0x00B02E0C PC1.1 0x00AEAB80 PC1.0 0x00AD5270 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iDebugText("iDebugText:Display", 2);

// INIT PC1.2.1 0x009D9440 XB1.2.1 ? PC1.2 0x009D9160 PC1.1 0x00999DB0 PC1.0 0x00998FD0 XB1.0 ?.
// DEST PC1.2.1 0x00A16FD0 XB1.2.1 ? PC1.2 0x00A16CF0 PC1.1 0x009EF510 PC1.0 0x009DDEC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02E14 XB1.2.1 ? PC1.2 0x00B02E14 PC1.1 0x00AEAC90 PC1.0 0x00AD5380 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bShowMenuTextureUse("bShowMenuTextureUse:Display", true);

// INIT PC1.2.1 0x009D94A0 XB1.2.1 ? PC1.2 0x009D91C0 PC1.1 0x00999DD0 PC1.0 0x00998FF0 XB1.0 ?.
// DEST PC1.2.1 0x00A17000 XB1.2.1 ? PC1.2 0x00A16D20 PC1.1 0x009EF520 PC1.0 0x009DDED0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02E1C XB1.2.1 ? PC1.2 0x00B02E1C PC1.1 0x00AEAB54 PC1.0 0x00AD5244 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iDebugTextTopBottomOffset("iDebugTextTopBottomOffset:Display", 10);

// INIT PC1.2.1 0x009D9500 XB1.2.1 ? PC1.2 0x009D9220 PC1.1 0x00999DF0 PC1.0 0x00999010 XB1.0 ?.
// DEST PC1.2.1 0x00A17030 XB1.2.1 ? PC1.2 0x00A16D50 PC1.1 0x009EF530 PC1.0 0x009DDEE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02E24 XB1.2.1 ? PC1.2 0x00B02E24 PC1.1 0x00AEACF8 PC1.0 0x00AD53E8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iDebugTextLeftRightOffset("iDebugTextLeftRightOffset:Display", 10);

// INIT PC1.2.1 0x009D8200 XB1.2.1 ? PC1.2 0x009D7F20 PC1.1 0x00999700 PC1.0 0x00998920 XB1.0 ?.
// DEST PC1.2.1 0x00A16520 XB1.2.1 ? PC1.2 0x00A16240 PC1.1 0x009EF040 PC1.0 0x009DD9F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333CC XB1.2.1 0x82AF18F0 PC1.2 0x00B333CC PC1.1 0x00AEABEC PC1.0 0x00AD52DC XB1.0 ?. Name src: OR PDB
NiPointer<SceneGraph> Main::spWorldRoot;

// INIT PC1.2.1 0x009D8210 XB1.2.1 ? PC1.2 0x009D7F30 PC1.1 0x00999710 PC1.0 0x00998930 XB1.0 ?.
// DEST PC1.2.1 0x00A16550 XB1.2.1 ? PC1.2 0x00A16270 PC1.1 0x009EF070 PC1.0 0x009DDA20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333D0 XB1.2.1 ? PC1.2 0x00B333D0 PC1.1 0x00AEACE8 PC1.0 0x00AD53D4 XB1.0 ?. Name src: OR PDB
NiPointer<SceneGraph> Main::spMenuRoot;

// INIT PC1.2.1 0x009D8220 XB1.2.1 ? PC1.2 0x009D7F40 PC1.1 0x00999720 PC1.0 0x00998940 XB1.0 ?.
// DEST PC1.2.1 0x00A16580 XB1.2.1 ? PC1.2 0x00A162A0 PC1.1 0x009EF0A0 PC1.0 0x009DDA50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333D4 XB1.2.1 ? PC1.2 0x00B333D4 PC1.1 0x00AEABB0 PC1.0 0x00AD52A0 XB1.0 ?. Name src: OR PDB
NiPointer<SceneGraph> Main::sp3DMenuRoot;

// INIT PC1.2.1 0x009D8230 XB1.2.1 ? PC1.2 0x009D7F50 PC1.1 0x00999730 PC1.0 0x00998950 XB1.0 ?.
// DEST PC1.2.1 0x00A165B0 XB1.2.1 ? PC1.2 0x00A162D0 PC1.1 0x009EF0D0 PC1.0 0x009DDA80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333D8 XB1.2.1 ? PC1.2 0x00B333D8 PC1.1 0x00AEABC0 PC1.0 0x00AD52B0 XB1.0 ?. Name src: OR PDB
NiPointer<NiNode> Main::spSkyRoot;

// INIT PC1.2.1 0x009D8240 XB1.2.1 ? PC1.2 0x009D7F60 PC1.1 0x00999740 PC1.0 0x00998960 XB1.0 ?.
// DEST PC1.2.1 0x00A165E0 XB1.2.1 ? PC1.2 0x00A16300 PC1.1 0x009EF100 PC1.0 0x009DDAB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333DC XB1.2.1 ? PC1.2 0x00B333DC PC1.1 0x00AEAAF8 PC1.0 0x00AD51E8 XB1.0 ?. Name src: OR PDB
NiPointer<NiNode> Main::spWeatherRoot;

// INIT PC1.2.1 0x009D8250 XB1.2.1 ? PC1.2 0x009D7F70 PC1.1 0x00999750 PC1.0 0x00998970 XB1.0 ?.
// DEST PC1.2.1 0x00A16610 XB1.2.1 ? PC1.2 0x00A16330 PC1.1 0x009EF130 PC1.0 0x009DDAE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333E0 XB1.2.1 ? PC1.2 0x00B333E0 PC1.1 0x00AEABB4 PC1.0 0x00AD52A4 XB1.0 ?. Name src: OR PDB
NiPointer<NiWireframeProperty> Main::spWireframe;

// INIT PC1.2.1 0x009D8260 XB1.2.1 ? PC1.2 0x009D7F80 PC1.1 0x00999760 PC1.0 0x00998980 XB1.0 ?.
// DEST PC1.2.1 0x00A16640 XB1.2.1 ? PC1.2 0x00A16360 PC1.1 0x009EF160 PC1.0 0x009DDB10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333E4 XB1.2.1 ? PC1.2 0x00B333E4 PC1.1 0x00AEAB2C PC1.0 0x00AD521C XB1.0 ?. Name src: OR PDB
NiPointer<BSFogProperty> Main::spFog;

// INIT PC1.2.1 0x009D8270 XB1.2.1 ? PC1.2 0x009D7F90 PC1.1 0x00999770 PC1.0 0x00998990 XB1.0 ?.
// DEST PC1.2.1 0x00A16670 XB1.2.1 ? PC1.2 0x00A16390 PC1.1 0x009EF190 PC1.0 0x009DDB40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333E8 XB1.2.1 ? PC1.2 0x00B333E8 PC1.1 0x00AEABF4 PC1.0 0x00AD52E4 XB1.0 ?. Name src: OR PDB
NiPointer<BSRenderedTexture> Main::spMenuBGTexture;

// INIT PC1.2.1 0x009D8280 XB1.2.1 ? PC1.2 0x009D7FA0 PC1.1 0x00999780 PC1.0 0x009989A0 XB1.0 ?.
// DEST PC1.2.1 0x00A166A0 XB1.2.1 ? PC1.2 0x00A163C0 PC1.1 0x009EF1C0 PC1.0 0x009DDB70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333EC XB1.2.1 ? PC1.2 0x00B333EC PC1.1 0x00AEAB04 PC1.0 0x00AD51F4 XB1.0 ?. Name src: OR PDB
NiPointer<NiScreenElements> Main::spMenuBGGeometry;

// INIT PC1.2.1 0x009D93D0 XB1.2.1 ? PC1.2 0x009D90F0 PC1.1 0x00999D50 PC1.0 0x00998F70 XB1.0 ?.
// DEST PC1.2.1 0x00A166D0 XB1.2.1 ? PC1.2 0x00A163F0 PC1.1 0x009EF1F0 PC1.0 0x009DDBA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B333F0 XB1.2.1 ? PC1.2 0x00B333F0 PC1.1 0x00AEAC5C PC1.0 0x00AD534C XB1.0 ?. Name src: OR PDB
NiPointer<NiNode> spcameraPath;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00405B00 XB1.2.1 ? PC1.2 0x00405AD0 PC1.1 0x00405480 PC1.0 0x00405410 XB1.0 ?.
void Main::FreeMenuRootNode()
{
    Main::spMenuRoot = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00405B40 XB1.2.1 ? PC1.2 0x00405B10 PC1.1 0x004054C0 PC1.0 0x00405450 XB1.0 ?.
void Main::FreeMenuRootNode3D()
{
    Main::sp3DMenuRoot = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00405B80 XB1.2.1 ? PC1.2 0x00405B50 PC1.1 0x00405500 PC1.0 0x00405490 XB1.0 ?.
void Main::CreateMenuRootNode()
{
    Main::spMenuRoot = new SceneGraph("Menu", true, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00405C30 XB1.2.1 ? PC1.2 0x00405C00 PC1.1 0x004055A0 PC1.0 0x00405530 XB1.0 ?.
void Main::CreateMenuRootNode3D()
{
    Main::sp3DMenuRoot = new SceneGraph("3DMenu", false, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool GridCellArray::GetRecreateCanopyShadowMaskTexture()
{
    return bRecreateCanopyShadowMaskTexture;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SInt32 HighProcess::GetLastBoneLODIndex()
{
    return iLastBoneLOD;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool PlayerCharacter::GetLoadingFromMainMenu()
{
    return bLoadingFromMainMenu;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiTriShape* Sun::GetSunGlareGeo() const
{
    return spSunGlare;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESSaveLoadGame::GetAutosaveWhenFadedIn()
{
    return ((m_iSaveLoadStates >> 15) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetFadingInFromSaveGame(bool abSet)
{
    if (abSet) m_iSaveLoadStates |= 0x2000;
    else m_iSaveLoadStates &= ~0x2000;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 ? PC1.0 0x00404880 XB1.0 ?.
