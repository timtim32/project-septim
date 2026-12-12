// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/bsshadermanager.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/DebugShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/Magic/DarknessEffect.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/BSTexturePalette.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include <windows.h>
#include "BSShader/BlurShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/BSShader.h"
#include "BSShader/CopyShader.h"
#include "BSShader/DistantLODShader.h"
#include "BSShader/GeometryDecalShader.h"
#include "BSShader/GethitShader.h"
#include "BSShader/HairShader.h"
#include "BSShader/HDRShader.h"
#include "BSShader/Lighting30Shader.h"
#include "BSShader/MapShader.h"
#include "BSShader/MenuBGShader.h"
#include "BSShader/ParallaxShader.h"
#include "BSShader/ParticleShader.h"
#include "BSShader/PrecipitationShader.h"
#include "BSShader/RefractionShader.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <string.h>
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkRigidBody.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <io.h>
#include <mbstring.h>
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include <stdexcept>
#include <string>
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/TESWater.h"
#include "Types.h"
#include <vector>
#include <xmmintrin.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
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
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "TESShared/DistantLODLoader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include <time.h>
#include "xmmintrin.h"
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
#include "TESShared/CombatFormulas.h"
#include "OblivionVersion.h"
#include "Oblivion/Interface/Menus/SleepWaitMenu.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include <hkcollide/shape/List/hkListShape.h>
#include <hkcollide/shape/Transform/hkTransformShape.h>
#include "BSShared/BSTPersistentList.h"
#include "SDK/zlib/zlib121/zlib.h"
#include "BSShader/WaterShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBackToFrontAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/ParticleShaderProperty.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSWindModifier.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX92DBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/Animation.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/TESScriptCompiler.h"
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
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectMISC.h"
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
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "BSShader/HairShaderProperty.h"
#include "BSShader/SpeedTreeBranchShaderProperty.h"
#include "BSShader/SpeedTreeFrondShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBinaryExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/BSPackedAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <stdarg.h>
#include "BSShared/BSBound.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtility.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAmbientLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSShared/BSCloningProcess.h"
#include "BSShared/BSXFlags.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/Misc/calendar.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "Oblivion/Interface/Menus/LoadMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/PauseMenu.h"
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/NightEyeEffect.h"
#include "Oblivion/Magic/ShieldEffect.h"
#include "Oblivion/Magic/SunDamageEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Misc/MoviePlayer.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "TESShared/ActorValue.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSUtilities.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Oblivion/AI/DefaultCombatStyle.h"
#include "Oblivion/Magic/MagicLight.h"
#include "Oblivion/Magic/ReanimateEffect.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESObjectDOOR.h"
#include "Oblivion/Interface/QuantityMenu.h"
#include "BSHavok/bhkBlendCollisionObjectAddRotation.h"
#include "TESShared/Renderer.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/TESIconTree.h"
#include "BSShared/WildCard.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESObjectANIO.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESLeveledList.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "SDK/FaceGen/binaryFile.hpp"
#include "TESShared/FaceGen/BSFaceGenMorphData.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "Oblivion/Misc/SeenData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDefaultAVObjectPalette.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKeyExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendAccumTransformInterpolator.h"
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include <locale>
#include <streambuf>
#include <fstream>
#include "TESShared/BSTaskManager.h"
#include "BSHavok/bhkBinaryAction.h"
#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkListShape.h"
#include "BSHavok/bhkTransformShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Oblivion/AI/BSDoorHavokController.h"
#include "Oblivion/AI/BSPlayerDistanceCheckController.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/Magic/NonActorMagicCaster.h"
#include "Oblivion/Magic/NonActorMagicTarget.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/BSTimer.h"
#include "TESShared/Havok/WeaponObject.h"
#include "TESShared/Message.h"
#include "TESShared/RagDollData.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESAttributes.h"
#include "TESShared/TESKey.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESModelList.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESProduceForm.h"
#include "TESShared/TESRaceForm.h"
#include "TESShared/TESReactionForm.h"
#include "TESShared/TESSoundFile.h"
#include "TESShared/TESSpellList.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESLevSpell.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTask.h"

extern NiPoint3 g_akBillboardBinormals[4];

extern NiPoint3 g_akBillboardNormals[4];

extern NiPoint3 g_akBillboardTangents[4];

// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);

extern NiFile* (*g_pFileCreateCallback)(const char*, NiFile::OpenMode, UInt32);

extern BSShaderManager::SDInfo* g_apShaderSDInfo[0x1C];

// GLOBAL PC1.2.1 0x00B42F3C XB1.2.1 ? PC1.2 0x00B9EA7C PC1.1 0x00B68EE8 PC1.0 0x00B4F230 XB1.0 ?. Name src: FNV PDB
bool BSShaderManager::bVisibleShadowVolumes;

// GLOBAL PC1.2.1 0x00B2D80C XB1.2.1 0x82A50C78 PC1.2 0x00B286BC PC1.1 0x00AE7B38 PC1.0 0x00AD2528 XB1.0 ?. Name src: FNV PDB
float ParticleShader::fFOVAdjust = 1.0f;

// Releases a reference-counted global.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> static inline void ClearGlobalRef(T** appObject)
{
    NiRefObject*& rpObject = *(NiRefObject**)appObject;
    if (rpObject)
    {
        rpObject->DecRefCount();
        rpObject = 0;
    }
}
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> static inline void ClearGlobalRef(NiPointer<T>* apObject)
{
    ClearGlobalRef((T**)apObject);
}

// Shader manager file-open callback; forwards to NiFile::GetFile.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B4150 XB1.2.1 ? PC1.2 0x007C2C50 PC1.1 0x0084EC50 PC1.0 0x0084CA40 XB1.0 ?.
NiFile* BSShaderManager::DefaultFileCreateFunc(const char* apName, NiFile::OpenMode aeMode, UInt32 auiSize)
{
    return NiFile::GetFile(apName, aeMode, auiSize);
}

// Applies a field of view to the first person camera.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B70E0 XB1.2.1 0x826CBA58 PC1.2 0x007C5BE0 PC1.1 0x00851870 PC1.0 0x0084F670 XB1.0 ?.
void BSShaderManager::SetFOV(float afFOV)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    afFOV = afFOV * 0.5 * 0.01745329238474369;
#else
    // 1.0/1.1 scale in single precision, one factor at a time.
    afFOV *= 0.5f;
    afFOV *= 0.01745329238474369f;
#endif
    float s = sin(afFOV);
    float c = cos(afFOV);
    float t = s / c;
    float s2 = sin(0.6544984579086304);
    float c2 = cos(0.6544984579086304);
    ParticleShader::fFOVAdjust = t / (s2 / c2);
}

extern bool g_bRenderSpecular;

extern bool g_bFirstPass;

extern bool g_bShaderRendering;

extern bool g_bShaderManagerReset;

extern bool g_bShaderSupport;

extern UInt32 g_uiShaderManagerCountA;

extern UInt32 g_uiShaderManagerCountB;

extern UInt32 g_iSelfIllumCount;

// GLOBAL PC1.2.1 0x00B42F31 XB1.2.1 ? PC1.2 0x00B9EA71 PC1.1 0x00B68EDD PC1.0 0x00B4F225 XB1.0 ?. Name src: inferred
static bool g_bShaderManagerInitialized;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline int IsLightingShaderType(BSShaderProperty* apProperty)
{
    return (SInt32)apProperty->GetShaderPropertyType() >= 1 && (SInt32)apProperty->GetShaderPropertyType() <= 10;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B8440 XB1.2.1 0x826CD450 PC1.2 0x007C6F40 PC1.1 0x00852C50 PC1.0 0x00850A60 XB1.0 ?.
void BSShaderManager::RecursiveSetForcedDarkness(NiNode* apObj, float afForcedDarkness)
{
    BSShaderProperty* pProperty = (BSShaderProperty*)apObj->GetProperty(NiProperty::SHADE);
    if (pProperty)
    {
        BSShaderLightingProperty* pLighting = IsLightingShaderType(pProperty)
            ? (BSShaderLightingProperty*)pProperty : 0;
        if (pLighting)
            pLighting->fForcedDarkness = afForcedDarkness;
    }
    if (apObj->IsNode())
    {
        for (UInt32 i = 0; i < apObj->GetArrayCount(); i++)
        {
            NiAVObject* pChild = apObj->GetAt(i);
            if (pChild)
                BSShaderManager::RecursiveSetForcedDarkness((NiNode*)pChild, afForcedDarkness);
        }
    }
}

// Draws through the debug shader, creating it on first use.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007B8400 XB1.2.1 0x826CB958 PC1.2 0x007C6F00 PC1.1 0x00852C10 PC1.0 0x00850A30 XB1.0 ?.
void RenderDebugShader()
{
    if (!g_apShaderSDInfo[9])
    {
        g_apShaderSDInfo[9] = DebugShader::CreateShader();
        if (!g_apShaderSDInfo[9])
            return;
    }
    DebugShader* pShader = (DebugShader*)(NiD3DShader*)g_apShaderSDInfo[9]->spShader;
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    // 1.0: no assert.
    if (!pShader)
        BSShaderManagerAssert(0, ".\\BSShaderManager.cpp", OBLIVION_SRC_LINE(0xCA4, 0xC8B, 0xC8B));
#endif
    pShader->RenderEffect(0);
}

// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);

// GLOBAL PC1.2.1 0x00B42D40 XB1.2.1 ? PC1.2 0x00B9E878 PC1.1 0x00B69208 PC1.0 0x00B4F588 XB1.0 ?. Name src: inferred
bool g_bUseLocalMapShader;

// GLOBAL PC1.2.1 0x00B2C674 XB1.2.1 ? PC1.2 0x00B27504 PC1.1 0x00AE7594 PC1.0 0x00AD1F7C XB1.0 ?. Name src: OR PDB
UInt32 BSShaderManager::iMaxLandTextures = 8;

// GLOBAL PC1.2.1 0x00B2C678 XB1.2.1 ? PC1.2 0x00B27508 PC1.1 0x00AE7598 PC1.0 0x00AD1F80 XB1.0 ?. Name src: OR PDB
UInt32 BSShaderManager::uiObjectTypeShadowMask = 255;

// GLOBAL PC1.2.1 0x00B42EA8 XB1.2.1 ? PC1.2 0x00B9E9E8 PC1.1 0x00B68E44 PC1.0 0x00B4F18C XB1.0 ?. Name src: OR PDB
float BSShaderManager::fTreeDimmer;

// GLOBAL PC1.2.1 0x00B42EAC XB1.2.1 0x82A87418 PC1.2 0x00B9E9EC PC1.1 0x00B68E4C PC1.0 0x00B4F194 XB1.0 ?. Name src: OR PDB
BSShaderManager::etRenderMode BSShaderManager::usRenderMode;

// GLOBAL PC1.2.1 0x00B42F3E XB1.2.1 0x82A8740F PC1.2 0x00B9EA7E PC1.1 0x00B68EF1 PC1.0 0x00B4F239 XB1.0 ?. Name src: OR PDB
bool BSShaderManager::bImageSpaceEffects;

// GLOBAL PC1.2.1 0x00B43073 XB1.2.1 0x82A876ED PC1.2 0x00B9EBB3 PC1.1 0x00B69020 PC1.0 0x00B4F368 XB1.0 ?. Name src: FNV PDB
bool BSShaderManager::bBlurShader;

// GLOBAL PC1.2.1 0x00B43075 XB1.2.1 ? PC1.2 0x00B9EBB5 PC1.1 0x00B69022 PC1.0 0x00B4F36A XB1.0 ?. Name src: FNV PDB
bool BSShaderManager::bSLIMode;

// GLOBAL PC1.2.1 0x00B4307C XB1.2.1 ? PC1.2 0x00B9EBBC PC1.1 0x00B69024 PC1.0 0x00B4F36C XB1.0 ?. Name src: FNV PDB
float BSShaderManager::fLightLODStartFade;

// GLOBAL PC1.2.1 0x00B43080 XB1.2.1 ? PC1.2 0x00B9EBC0 PC1.1 0x00B69028 PC1.0 0x00B4F370 XB1.0 ?. Name src: FNV PDB
float BSShaderManager::fLightLODEnd;

// GLOBAL PC1.2.1 0x00B43084 XB1.2.1 ? PC1.2 0x00B9EBC4 PC1.1 0x00B6902C PC1.0 0x00B4F374 XB1.0 ?. Name src: FNV PDB
float BSShaderManager::fShadowLODStartFade;

// GLOBAL PC1.2.1 0x00B43088 XB1.2.1 ? PC1.2 0x00B9EBC8 PC1.1 0x00B69030 PC1.0 0x00B4F378 XB1.0 ?. Name src: FNV PDB
float BSShaderManager::fShadowLODEnd;

// GLOBAL PC1.2.1 0x00B43094 XB1.2.1 ? PC1.2 0x00B9EBD4 PC1.1 0x00B6903C PC1.0 0x00B4F384 XB1.0 ?. Name src: FNV PDB
float BSShaderManager::fEnvMapLODStartFade;

// GLOBAL PC1.2.1 0x00B43098 XB1.2.1 ? PC1.2 0x00B9EBD8 PC1.1 0x00B69040 PC1.0 0x00B4F388 XB1.0 ?. Name src: FNV PDB
float BSShaderManager::fEnvMapLODEnd;

// GLOBAL PC1.2.1 0x00B4309C XB1.2.1 ? PC1.2 0x00B9EBDC PC1.1 0x00B69044 PC1.0 0x00B4F38C XB1.0 ?. Name src: FNV PDB
float BSShaderManager::fEyeEnvMapLODStartFade;

// GLOBAL PC1.2.1 0x00B430A0 XB1.2.1 ? PC1.2 0x00B9EBE0 PC1.1 0x00B69048 PC1.0 0x00B4F390 XB1.0 ?. Name src: FNV PDB
float BSShaderManager::fEyeEnvMapLODEnd;

// GLOBAL PC1.2.1 0x00B430A4 XB1.2.1 0x82A87724 PC1.2 0x00B9EBE4 PC1.1 0x00B6904C PC1.0 0x00B4F394 XB1.0 ?. Name src: OR PDB
float BSShaderManager::fLODTreeMipMapLODBias;

// GLOBAL PC1.2.1 0x00B430A8 XB1.2.1 0x82A87728 PC1.2 0x00B9EBE8 PC1.1 0x00B69050 PC1.0 0x00B4F398 XB1.0 ?. Name src: OR PDB
float BSShaderManager::fLocalTreeMipMapLODBias;

// GLOBAL PC1.2.1 0x00B430AC XB1.2.1 ? PC1.2 0x00B9EBEC PC1.1 0x00B69055 PC1.0 0x00B4F39D XB1.0 ?. Name src: FNV PDB
UInt8 BSShaderManager::bCreateNewShaderPackage;

// GLOBAL PC1.2.1 0x00B430B8 XB1.2.1 ? PC1.2 0x00B9EBF8 PC1.1 0x00B69060 PC1.0 0x00B4F3A8 XB1.0 ?. Name src: inferred
ShaderBuffer* g_pkInitTable;

#ifdef XENON
// The Xbox creates the shaders and frees the package through a task run in place.
// Type location src: inferred.
// CLASS BSShaderManagerInitTask. Name src: inferred
class BSShaderManagerInitTask : public NiTask
{
public:
    // FUNCTION PC1.2.1 - XB1.2.1 0x826CBBE0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void DoTask()
    {
        for (int i = 1; i < 0x1C; i++)
            BSShaderManager::GetSDInfo(i);
        if (g_pkInitTable)
        {
            delete g_pkInitTable;
            g_pkInitTable = 0;
        }
        SetStatus(COMPLETED);
    }
};
#endif

// Render-side one-time initialisation.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007BA0F0 XB1.2.1 0x826CEE88 PC1.2 0x007C8CA0 PC1.1 0x00854540 PC1.0 0x00852260 XB1.0 ?.
void BSShaderManager::Initialize()
{
    if (g_bShaderManagerInitialized)
        return;

    BSShaderManager::pTextureManager = new BSTextureManager;

#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: the package loads as a background task; queue it and wait.
    ShaderBuffer* pTable = new ShaderBuffer(ShaderBuffer::GetShaderBufferLevel());
    g_pkInitTable = pTable;
    BackgroundTaskManager::Get()->AddTask(pTable);
    pTable->WaitFinished();
#else
    g_pkInitTable = new ShaderBuffer(ShaderBuffer::GetShaderBufferLevel());
    g_pkInitTable->Load(g_pkInitTable->pcFileName);
#endif
    if (g_pkInitTable->pData == 0)
    {
        delete g_pkInitTable;
        g_pkInitTable = 0;
    }

    BSShaderAccumulator* pNew = BSShaderManager::GetAccumulator();
    g_spShaderAccumulator = pNew;

#ifndef XENON
    BSShaderAccumulator::EnableOverdrawVisualization(1);
#endif
    BSShaderManager::GenerateNormalizationCubeMap();

    BSShaderLightingProperty::pHairTint = NiColorA(0.5f, 0.5f, 0.5f, 1.0f);

    if (((NiD3DRenderer*)BSShaderManager::pRenderer))
    {
#ifdef XENON
        BSShaderManagerInitTask kTask;
        kTask.DoTask();
#else
        for (int i = 1; i < 0x1C; i++)
            BSShaderManager::GetSDInfo(i);
        if (g_pkInitTable)
        {
            delete g_pkInitTable;
            g_pkInitTable = 0;
        }
#endif
        if (((NiD3DRenderer*)BSShaderManager::pRenderer) && BSShaderManager::bImageSpaceEffects)
        {
            g_pkShutdownCubeMapCameraData = new BSImageSpaceRenderer;
        }
    }
    g_bShaderManagerInitialized = true;
}

// GLOBAL PC1.2.1 0x00B42EB8 XB1.2.1 0x82A874BC PC1.2 0x00B9E9F8 PC1.1 0x00B68E60 PC1.0 0x00B4F1A8 XB1.0 ?. Name src: FNV PDB
BSShaderProperty::RenderPass* BSShaderManager::pCurrentRenderPass;

// Rebuilds the shared render-side state after a device reset.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007BA2F0 XB1.2.1 ? PC1.2 0x007C8EA0 PC1.1 0x00854730 PC1.0 0x00852450 XB1.0 ?.
void BSShaderManager::Reinitialize()
{
    if (!g_bShaderManagerInitialized)
    {
        BSShaderManager::Initialize();
        return;
    }
    BSShaderManager::ClearAllShaderPassStages();
    g_pTexturePalette->RemoveAll();
    FreeParticleGeometry();
    FreeBoltGeometry();
    if (g_pkShutdownCubeMapCameraData)
    {
        BSImageSpaceRenderer::Delete(g_pkShutdownCubeMapCameraData);
        g_pkShutdownCubeMapCameraData = 0;
    }
    if (BSShaderManager::pTextureManager)
    {
        delete BSShaderManager::pTextureManager;
        BSShaderManager::pTextureManager = 0;
    }
    BSShaderAccumulator::EnableOverdrawVisualization(0);
    BSShaderManager::pCurrentRenderPass = 0;
    BSShaderManager::pTextureManager = new BSTextureManager;
    BSShaderManager::pTextureManager->PrecreateTextures(BSShaderManager::pRenderer);
    BSShaderAccumulator::EnableOverdrawVisualization(1);
    if (((NiD3DRenderer*)BSShaderManager::pRenderer) && BSShaderManager::bImageSpaceEffects)
        g_pkShutdownCubeMapCameraData = new BSImageSpaceRenderer;
}

// Loads a texture through the shader texture cache; rejects textures without mipmaps when asked.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007B8200 XB1.2.1 0x826CD230 PC1.2 0x007C6D00 PC1.1 0x00852A20 PC1.0 0x00850840 XB1.0 ?.
NiPointer<NiTexture> BSShaderManager::GetTexture(const char* apFilename, bool abLoad, bool abRequireMipmaps)
{
    NiPointer<NiTexture> spTexture;
    if (g_pTexturePalette)
        spTexture = g_pTexturePalette->GetTexture(apFilename, 0);
    if (abLoad || !g_pTexturePalette)
    {
        if (!spTexture && NiFile::Access(apFilename, NiFile::READ_ONLY))
        {
            spTexture = NiSourceTexture::Create(apFilename);
            if (g_pTexturePalette)
                g_pTexturePalette->SetTexture(apFilename, spTexture);
        }
        if (abLoad && abRequireMipmaps && spTexture)
        {
            NiSourceTexture* pSource = NiDynamicCast(NiSourceTexture, spTexture);
            NiDX9TextureData* pData = (NiDX9TextureData*)spTexture->GetRendererData();
            if (pData && pData->GetLevels() <= 1)
            {
                char acMessage[500];
                if (pSource)
                    sprintf(acMessage, "TEXTURE ERROR : texture does not contain mipmaps & will not be used : %s", pSource->GetPlatformSpecificFilename());
                else
                    sprintf(acMessage, "TEXTURE ERROR : texture does not contain mipmaps & will not be used : NOTASOURCETEXTURE");
                if (g_pfnShaderLog)
                    g_pfnShaderLog(acMessage, 0);
                return 0;
            }
        }
    }
    return spTexture;
}

// Default textures created by the shader manager.

// GLOBAL PC1.2.1 0x00B43118 XB1.2.1 ? PC1.2 0x00B9EC58 PC1.1 0x00B690D0 PC1.0 0x00B4F418 XB1.0 ?. Name src: inferred
extern NiPointer<NiRefObject> g_spShadowOverlay;

// Builds the dirty-flags/property setup of a distant tree node.
typedef UInt32 (*PrepareObjectCallback)(NiAVObject* apObject);

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007B8940 XB1.2.1 0x826CDD90 PC1.2 0x007C74B0 PC1.1 0x00853110 PC1.0 0x00850F20 XB1.0 ?.
bool BSShaderManager::PrepareObject(NiAVObject* apObject, UInt32 auiIndex, bool abFaceGenModel, bool abSkipPreCache)
{
    if (apObject)
    {
        apObject->UpdateProperties();
        UInt32 uiResult = 0;
        if (BSShaderManager::pObjectTypeCallback)
            uiResult = BSShaderManager::pObjectTypeCallback(apObject);
        bool bResult = BSShaderManager::PrepareObjectRecurse(apObject, auiIndex, abFaceGenModel, abSkipPreCache, uiResult);
        apObject->UpdateProperties();
        return bResult;
    }
    return false;
}

// Creates the default textures and environment maps of the shader system.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007B8990 XB1.2.1 0x826CDE18 PC1.2 0x007C7500 PC1.1 0x00853160 PC1.0 0x00850F70 XB1.0 ?.
void BSShaderManager::GenerateNormalizationCubeMap()
{
    NiPixelFormat kFormat(NiPixelFormat::BGRA8888);
    NiPixelData* apFaces[6];
    UInt8* pPixels;
    UInt8* pPixel;
    NiPixelData* pData;
    apFaces[0] = new NiPixelData(0x80, 0x80, kFormat, 1, 1);
    pPixels = apFaces[0]->GetPixels();
    for (SInt32 y = 0; y < 128.0; ++y)
    {
        float fU = 0.0f;
        for (SInt32 x = 0; fU < 128.0f; fU = (float)++x)
        {
            float fX = 64.0;
            float fY = 64.0 - y;
            float fZ = 64.0 - fU;
            float fLength = fX * fX + fY * fY + fZ * fZ;
            fLength = sqrt((double)fLength);
            float fInv = 1.0 / fLength;
            fX *= fInv;
            fY *= fInv;
            fZ *= fInv;
            UInt8* pPixel = &pPixels[(y * 128 + x) * 4];
            pPixel[2] = (UInt8)(UInt32)((fX + 1.0) * 0.5 * 255.0);
            pPixel[1] = (UInt8)(UInt32)((fY + 1.0) * 0.5 * 255.0);
            pPixel[0] = (UInt8)(UInt32)((fZ + 1.0) * 0.5 * 255.0);
            pPixel[3] = 0;
        }
    }
    apFaces[0]->MarkAsChanged();
    apFaces[1] = new NiPixelData(0x80, 0x80, kFormat, 1, 1);
    pPixels = apFaces[1]->GetPixels();
    for (SInt32 y = 0; y < 128.0; ++y)
    {
        float fU = 0.0f;
        for (SInt32 x = 0; fU < 128.0f; fU = (float)++x)
        {
            float fX = -64.0;
            float fY = 64.0 - y;
            float fZ = fU - 64.0;
            float fLength = fX * fX + fY * fY + fZ * fZ;
            fLength = sqrt((double)fLength);
            float fInv = 1.0 / fLength;
            fX *= fInv;
            fY *= fInv;
            fZ *= fInv;
            UInt8* pPixel = &pPixels[(y * 128 + x) * 4];
            pPixel[2] = (UInt8)(UInt32)((fX + 1.0) * 0.5 * 255.0);
            pPixel[1] = (UInt8)(UInt32)((fY + 1.0) * 0.5 * 255.0);
            pPixel[0] = (UInt8)(UInt32)((fZ + 1.0) * 0.5 * 255.0);
            pPixel[3] = 0;
        }
    }
    apFaces[1]->MarkAsChanged();
    apFaces[2] = new NiPixelData(0x80, 0x80, kFormat, 1, 1);
    pPixels = apFaces[2]->GetPixels();
    for (SInt32 y = 0; y < 128.0; ++y)
    {
        float fU = 0.0f;
        for (SInt32 x = 0; fU < 128.0f; fU = (float)++x)
        {
            float fX = fU - 64.0;
            float fY = 64.0;
            float fZ = y - 64.0;
            float fLength = fX * fX + fY * fY + fZ * fZ;
            fLength = sqrt((double)fLength);
            float fInv = 1.0 / fLength;
            fX *= fInv;
            fY *= fInv;
            fZ *= fInv;
            UInt8* pPixel = &pPixels[(y * 128 + x) * 4];
            pPixel[2] = (UInt8)(UInt32)((fX + 1.0) * 0.5 * 255.0);
            pPixel[1] = (UInt8)(UInt32)((fY + 1.0) * 0.5 * 255.0);
            pPixel[0] = (UInt8)(UInt32)((fZ + 1.0) * 0.5 * 255.0);
            pPixel[3] = 0;
        }
    }
    apFaces[2]->MarkAsChanged();
    apFaces[3] = new NiPixelData(0x80, 0x80, kFormat, 1, 1);
    pPixels = apFaces[3]->GetPixels();
    for (SInt32 y = 0; y < 128.0; ++y)
    {
        float fU = 0.0f;
        for (SInt32 x = 0; fU < 128.0f; fU = (float)++x)
        {
            float fX = fU - 64.0;
            float fY = -64.0;
            float fZ = 64.0 - y;
            float fLength = fX * fX + fY * fY + fZ * fZ;
            fLength = sqrt((double)fLength);
            float fInv = 1.0 / fLength;
            fX *= fInv;
            fY *= fInv;
            fZ *= fInv;
            UInt8* pPixel = &pPixels[(y * 128 + x) * 4];
            pPixel[2] = (UInt8)(UInt32)((fX + 1.0) * 0.5 * 255.0);
            pPixel[1] = (UInt8)(UInt32)((fY + 1.0) * 0.5 * 255.0);
            pPixel[0] = (UInt8)(UInt32)((fZ + 1.0) * 0.5 * 255.0);
            pPixel[3] = 0;
        }
    }
    apFaces[3]->MarkAsChanged();
    apFaces[4] = new NiPixelData(0x80, 0x80, kFormat, 1, 1);
    pPixels = apFaces[4]->GetPixels();
    for (SInt32 y = 0; y < 128.0; ++y)
    {
        float fU = 0.0f;
        for (SInt32 x = 0; fU < 128.0f; fU = (float)++x)
        {
            float fX = fU - 64.0;
            float fY = 64.0 - y;
            float fZ = 64.0;
            float fLength = fX * fX + fY * fY + fZ * fZ;
            fLength = sqrt((double)fLength);
            float fInv = 1.0 / fLength;
            fX *= fInv;
            fY *= fInv;
            fZ *= fInv;
            UInt8* pPixel = &pPixels[(y * 128 + x) * 4];
            pPixel[2] = (UInt8)(UInt32)((fX + 1.0) * 0.5 * 255.0);
            pPixel[1] = (UInt8)(UInt32)((fY + 1.0) * 0.5 * 255.0);
            pPixel[0] = (UInt8)(UInt32)((fZ + 1.0) * 0.5 * 255.0);
            pPixel[3] = 0;
        }
    }
    apFaces[4]->MarkAsChanged();
    apFaces[5] = new NiPixelData(0x80, 0x80, kFormat, 1, 1);
    pPixels = apFaces[5]->GetPixels();
    for (SInt32 y = 0; y < 128.0; ++y)
    {
        float fU = 0.0f;
        for (SInt32 x = 0; fU < 128.0f; fU = (float)++x)
        {
            float fX = 64.0 - fU;
            float fY = 64.0 - y;
            float fZ = -64.0;
            float fLength = fX * fX + fY * fY + fZ * fZ;
            fLength = sqrt((double)fLength);
            float fInv = 1.0 / fLength;
            fX *= fInv;
            fY *= fInv;
            fZ *= fInv;
            UInt8* pPixel = &pPixels[(y * 128 + x) * 4];
            pPixel[2] = (UInt8)(UInt32)((fX + 1.0) * 0.5 * 255.0);
            pPixel[1] = (UInt8)(UInt32)((fY + 1.0) * 0.5 * 255.0);
            pPixel[0] = (UInt8)(UInt32)((fZ + 1.0) * 0.5 * 255.0);
            pPixel[3] = 0;
        }
    }
    apFaces[5]->MarkAsChanged();
    g_spShaderNormalizationCubeMap = NiSourceCubeMap::Create(apFaces[0], apFaces[1], apFaces[2], apFaces[3], apFaces[4], apFaces[5], (NiRenderer*)BSShaderManager::pRenderer, NiSourceTexture::ms_kDefaultPrefs);
    if (!g_spShaderNormalizationCubeMap)
        BSShaderManagerAssert(0, ".\\BSShaderManager.cpp", 0x97C);
    pData = new NiPixelData(0x10, 0x10, NiPixelFormat::RGB24);
    pPixel = pData->GetPixels();
    for (UInt32 y = 0; y < 0x10; ++y)
    {
        UInt32 x = 0;
        do
        {
            pPixel[0] = 0x80;
            pPixel[1] = 0x80;
            pPixel[2] = 0xFF;
            pPixel += 3;
        } while (++x < 0x10);
    }
    pData->MarkAsChanged();
    g_spShaderFlatNormalTexture = NiSourceTexture::Create(pData, NiSourceTexture::ms_kDefaultPrefs);
    if (!g_spShaderFlatNormalTexture)
        BSShaderManagerAssert(0, ".\\BSShaderManager.cpp", 0x98C);
    pData = new NiPixelData(0x10, 0x10, NiPixelFormat::RGBA32);
    pPixel = pData->GetPixels();
    for (UInt32 y = 0; y < 0x10; ++y)
    {
        UInt32 x = 0;
        do
        {
            pPixel[0] = 0x80;
            pPixel[1] = 0x80;
            pPixel[2] = 0xFF;
            pPixel[3] = 0x40;
            pPixel += 4;
        } while (++x < 0x10);
    }
    pData->MarkAsChanged();
    g_spShaderGreyTexture = NiSourceTexture::Create(pData, NiSourceTexture::ms_kDefaultPrefs);
    if (!g_spShaderGreyTexture)
        BSShaderManagerAssert(0, ".\\BSShaderManager.cpp", 0x9AF);
    pData = new NiPixelData(0x10, 0x10, NiPixelFormat::RGB24);
    pPixel = pData->GetPixels();
    for (UInt32 y = 0; y < 0x10; ++y)
    {
        UInt32 x = 0;
        do
        {
            pPixel[0] = 0;
            pPixel[1] = 0;
            pPixel[2] = 0;
            pPixel += 3;
        } while (++x < 0x10);
    }
    pData->MarkAsChanged();
    g_spShaderBlackTexture = NiSourceTexture::Create(pData, NiSourceTexture::ms_kDefaultPrefs);
    if (!g_spShaderBlackTexture)
        BSShaderManagerAssert(0, ".\\BSShaderManager.cpp", 0x9C0);
    g_spCubeTargetA = BSShaderManager::GetTexture("Data\\Textures\\Effects\\WindowEnvironmentMap01.dds", true, true);
    g_spCubeTargetB = BSShaderManager::GetTexture("Data\\Textures\\Effects\\WindowEnvironmentMap02.dds", true, true);
    {
        NiPixelData* pSecret = new NiPixelData(4, 4, NiPixelFormat::RGBA32);
        if (g_bUseLocalMapShader && BSShaderManager::bImageSpaceEffects && BSShaderManager::eShaderLevel >= 2)
        {
                pPixel = pSecret->GetPixels();
                for (UInt32 y = 0; y < 4; ++y)
                {
                    UInt32 x = 0;
                    do
                    {
                        pPixel[0] = 0xE6;
                        pPixel[1] = 0xD4;
                        pPixel[2] = 0xB8;
                        pPixel[3] = 0x40;
                        pPixel += 4;
                    } while (++x < 4);
                }
        }
        else
        {
                pPixel = pSecret->GetPixels();
                for (UInt32 y = 0; y < 4; ++y)
                {
                    UInt32 x = 0;
                    do
                    {
                        pPixel[0] = 0;
                        pPixel[1] = 0;
                        pPixel[2] = 0;
                        pPixel[3] = 0x40;
                        pPixel += 4;
                    } while (++x < 4);
                }
        }
        pSecret->MarkAsChanged();
        g_spHideSecretTexture = NiSourceTexture::Create(pSecret, NiSourceTexture::ms_kDefaultPrefs);
    }
    if (!g_spHideSecretTexture)
        BSShaderManagerAssert(0, ".\\BSShaderManager.cpp", 0x9E5);
    pData = new NiPixelData(4, 4, NiPixelFormat::RGBA32);
    pPixel = pData->GetPixels();
    for (UInt32 y = 0; y < 4; ++y)
    {
        UInt32 x = 0;
        do
        {
            pPixel[0] = 0;
            pPixel[1] = 0;
            pPixel[2] = 0;
            pPixel[3] = 0xFF;
            pPixel += 4;
        } while (++x < 4);
    }
    pData->MarkAsChanged();
    g_spShaderWhiteTexture = NiSourceTexture::Create(pData, NiSourceTexture::ms_kDefaultPrefs);
    if (!g_spShaderWhiteTexture)
        BSShaderManagerAssert(0, ".\\BSShaderManager.cpp", 0x9F6);
    char szPath[0x104];
    sprintf(szPath, "%seyereflection.dds", "Data\\Textures\\Effects\\");
    g_spShaderEyeReflectionMap = NiSourceCubeMap::Create(szPath, szPath, szPath, szPath, szPath, szPath, (NiRenderer*)BSShaderManager::pRenderer, NiSourceTexture::ms_kDefaultPrefs);
    if (!g_spShaderEyeReflectionMap)
        BSShaderManagerAssert(0, ".\\BSShaderManager.cpp", 0xA00);
    sprintf(szPath, "%sreflection.dds", "Data\\Textures\\Effects\\");
    g_spShaderReflectionMap = NiSourceCubeMap::Create(szPath, szPath, szPath, szPath, szPath, szPath, (NiRenderer*)BSShaderManager::pRenderer, NiSourceTexture::ms_kDefaultPrefs);
    if (!g_spShaderReflectionMap)
        BSShaderManagerAssert(0, ".\\BSShaderManager.cpp", 0xA05);
    sprintf(szPath, "%saniso.dds", "Data\\Textures\\Effects\\");
    g_spLighting30TargetD = NiSourceTexture::Create(szPath, NiSourceTexture::ms_kDefaultPrefs, false);
    sprintf(szPath, "%sblooddecal.dds", "Data\\Textures\\Effects\\");
    g_spLighting30TargetE = NiSourceTexture::Create(szPath, NiSourceTexture::ms_kDefaultPrefs, false);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: terrain noise texture
    sprintf(szPath, "%sterrainnoise.dds", "Data\\Textures\\Effects\\");
    g_spShaderTerrainNoiseTexture = NiSourceTexture::Create(szPath, NiSourceTexture::ms_kDefaultPrefs, false);
#endif
    // Radial falloff: squared distance from the centre, clamped to [0, 1], inverted at quality 1.
    NiPixelData* pFalloff = new NiPixelData(0x80, 0x80, NiPixelFormat::RGB24, 1, 1);
    pPixel = pFalloff->GetPixels();
    for (SInt32 y = 0; y < 0x80; ++y)
    {
        for (SInt32 x = 0; x < 0x80; ++x)
        {
            float fX = (float)x;
            float fY = (float)y;
            float fDX = fX < 63.5f ? 1.0f - fX / 63.5f : (fX - 63.5f) / 63.5f;
            float fDY = fY < 63.5f ? 1.0f - fY / 63.5f : (fY - 63.5f) / 63.5f;
            float fValue = fDX * fDX + fDY * fDY;
            if (fValue > 1.0f)
                fValue = 1.0f;
            if (fValue < 0.0f)
                fValue = 0.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            if (BSShaderManager::eShaderLevel == 1)  // 1.0/1.1 read the level directly
#else
            if (BSShaderManager::GetShaderLevel(0) == 1)
#endif
                fValue = 1.0f - fValue;
            UInt8 ucValue = (UInt8)(SInt32)floor(fValue * 255.0);
            pPixel[0] = ucValue;
            pPixel[1] = ucValue;
            pPixel[2] = ucValue;
            pPixel += 3;
        }
    }
    pFalloff->MarkAsChanged();
    g_spAttenuationXY = NiSourceTexture::Create(pFalloff, NiSourceTexture::ms_kDefaultPrefs);
    g_spAttenuationZ = g_spAttenuationXY;
    g_spShadowOverlay = (NiRefObject*)BSShaderAccumulator::CreateShadowOverlay();
}

// Globals the code reaches by their executable address.

// Switches the shader render mode, toggling the mode-4 state when entering or leaving it.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B4890 XB1.2.1 ? PC1.2 0x007C3390 PC1.1 0x0084F380 PC1.0 0x0084D180 XB1.0 ?.
void BSShaderManager::SetRenderMode(UInt16 auiRenderMode)
{
    if (BSShaderManager::usRenderMode != 4)
    {
        if (auiRenderMode == 4)
            BSShaderAccumulator::EnableOverdrawVisualization(1);
    }
    else if (auiRenderMode != 4)
    {
        BSShaderAccumulator::EnableOverdrawVisualization(0);
    }
    BSShaderManager::usRenderMode = (BSShaderManager::etRenderMode)auiRenderMode;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007B7650 XB1.2.1 0x826CC480 PC1.2 0x007C6150 PC1.1 0x00851E20 PC1.0 0x0084FC40 XB1.0 ?.
BSShaderAccumulator* BSShaderManager::GetAccumulator()
{
    if (!g_spShaderAccumulator)
    {
        BSShaderAccumulator* pAccum = new BSShaderAccumulator;
        g_spShaderAccumulator = pAccum;
    }
    return g_spShaderAccumulator;
}

// Releases the shader slots and the shared shader resources.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B8530 XB1.2.1 0x826CD528 PC1.2 0x007C70A0 PC1.1 0x00852D50 PC1.0 0x00850B60 XB1.0 ?.
void BSShaderManager::Free(bool abFinal)
{
    if (abFinal)
    {
        g_pTexturePalette = 0;
        TallGrassShaderProperty::ClearStaticMaps();
        DistantLODShaderProperty::ClearStaticMaps();
        for (SInt32 i = 0; i < 28; i++)
        {
            if (g_apShaderSDInfo[i])
            {
                UInt32 uiCount = g_apShaderSDInfo[i]->spShader->GetRefCount();
                if (uiCount > 1)
                    Warning("Shader %i is leaking.  There are %i references to it on shutdown.", i, uiCount);
                if (g_apShaderSDInfo[i])
                    delete g_apShaderSDInfo[i];
                g_apShaderSDInfo[i] = 0;
            }
        }
        FreeParticleGeometry();
        FreeBoltGeometry();
        g_spShaderNormalizationCubeMap = 0;
        g_spShaderFlatNormalTexture = 0;
        g_spShaderGreyTexture = 0;
        g_spShaderBlackTexture = 0;
        g_spCubeTargetA = 0;
        g_spCubeTargetB = 0;
        g_spHideSecretTexture = 0;
        g_spShaderWhiteTexture = 0;
        g_spLighting30TargetD = 0;
        g_spAttenuationXY = 0;
        g_spAttenuationZ = 0;
        g_spLighting30TargetE = 0;
        g_spShaderEyeReflectionMap = 0;
        g_spShaderReflectionMap = 0;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: terrain noise texture
        g_spShaderTerrainNoiseTexture = 0;
#endif
        g_spShadowOverlay = 0;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        g_spShadowSceneCamera = 0;  // 1.2 addition
#endif
        if (g_pkShutdownCubeMapCameraData)
        {
            BSImageSpaceRenderer::Delete(g_pkShutdownCubeMapCameraData);
            g_pkShutdownCubeMapCameraData = 0;
        }
        if (BSShaderManager::pTextureManager)
        {
            delete BSShaderManager::pTextureManager;
            BSShaderManager::pTextureManager = 0;
        }
        g_spShaderAccumulator = 0;
#ifndef XENON
        BSShaderAccumulator::EnableOverdrawVisualization(0);
#endif
        g_bShaderManagerInitialized = false;
    }
    BSShaderManager::pRenderer = 0;
    BSShaderManager::pCurrentRenderPass = 0;
}

// GLOBAL PC1.2.1 0x00B430AD XB1.2.1 ? PC1.2 0x00B9EBED PC1.1 0x00B69056 PC1.0 0x00B4F39E XB1.0 ?. Name src: OR PDB
bool BSShaderManager::bDynamicWindowReflections;

// GLOBAL PC1.2.1 0x00B430B0 XB1.2.1 ? PC1.2 0x00B9EBF0 PC1.1 0x00B69058 PC1.0 0x00B4F3A0 XB1.0 ?. Name src: FNV PDB
UInt32 BSShaderManager::iShadowFilter;

// GLOBAL PC1.2.1 0x00B42F40 XB1.2.1 0x82A874AC PC1.2 0x00B9EA80 PC1.1 0x00B68EEC PC1.0 0x00B4F234 XB1.0 ?. Name src: OR PDB
SInt32 BSShaderManager::iEnabledPasses;

// GLOBAL PC1.2.1 0x00B42F44 XB1.2.1 ? PC1.2 0x00B9EA84 PC1.1 0x00B68EF4 PC1.0 0x00B4F23C XB1.0 ?. Name src: OR PDB
float BSShaderManager::fGrassDimmer;

// GLOBAL PC1.2.1 0x00B42F4C XB1.2.1 ? PC1.2 0x00B9EA8C PC1.1 0x00B68EFC PC1.0 0x00B4F244 XB1.0 ?. Name src: OR PDB
float BSShaderManager::fSunlightDimmer;

// GLOBAL PC1.2.1 0x00B43070 XB1.2.1 0x82A50764 PC1.2 0x00B9EBB0 PC1.1 0x00B6901D PC1.0 0x00B4F365 XB1.0 ?. Name src: OR PDB
bool BSShaderManager::bHDR;

// GLOBAL PC1.2.1 0x00B43076 XB1.2.1 ? PC1.2 0x00B9EBB6 PC1.1 0x00B69023 PC1.0 0x00B4F36B XB1.0 ?. Name src: OR PDB
bool BSShaderManager::bLightScissor;

// GLOBAL PC1.2.1 0x00B43077 XB1.2.1 ? PC1.2 0x00B9EBB7 PC1.1 0x00B69054 PC1.0 0x00B4F39C XB1.0 ?. Name src: OR PDB
bool BSShaderManager::bDisplayLODLand;

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// GLOBAL PC1.2.1 0x00B43078 XB1.2.1 ? PC1.2 0x00B9EBB8 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
float BSShaderManager::kfGriddArrayLerpStart;
#endif

// GLOBAL PC1.2.1 0x00B4308C XB1.2.1 ? PC1.2 0x00B9EBCC PC1.1 0x00B69034 PC1.0 0x00B4F37C XB1.0 ?. Name src: OR PDB
float BSShaderManager::fSpecularLODStartFade;

// GLOBAL PC1.2.1 0x00B43090 XB1.2.1 ? PC1.2 0x00B9EBD0 PC1.1 0x00B69038 PC1.0 0x00B4F380 XB1.0 ?. Name src: OR PDB
float BSShaderManager::fSpecularLODEnd;

// GLOBAL PC1.2.1 0x00B2C67C XB1.2.1 ? PC1.2 0x00B2750C PC1.1 0x00AE759C PC1.0 0x00AD1F84 XB1.0 ?. Name src: FNV PDB
UInt16 BSShaderManager::usShadowMapResolution = 1024;

// GLOBAL PC1.2.1 0x00B2C680 XB1.2.1 ? PC1.2 0x00B27510 PC1.1 0x00AE75A0 PC1.0 0x00AD1F88 XB1.0 ?. Name src: FNV PDB
float BSShaderManager::fShadowFadeTime = 1.0f;

// GLOBAL PC1.2.1 0x00B42E84 XB1.2.1 ? PC1.2 0x00B9E9C4 PC1.1 0x00B68E20 PC1.0 0x00B4F168 XB1.0 ?. Name src: FNV PDB
bool BSShaderManager::bUseRefractionShader;

// Name src: FNV PDB. Resets the shader manager statics
// FUNCTION PC1.2.1 0x007B7250 XB1.2.1 0x826CBCD8 PC1.2 0x007C5D50 PC1.1 0x00851A10 PC1.0 0x0084F830 XB1.0 ?.
BSShaderManager::BSShaderManager()
{
    for (int i = 0; i < 28; i++)
        g_apShaderSDInfo[i] = 0;
    g_acShaderDirectory[0] = 0;
    g_acShaderNameBuffer[0] = 0;
    g_bShaderSupport = true;
    g_iShaderMode = -1;
    BSShaderManager::pCurrentRenderPass = 0;
    g_bSeparateAmbientLight = true;
    g_bSeparateSpecularColor = false;
    BSShaderManager::iEnabledPasses = 0x2f;
    g_pFileCreateCallback = BSShaderManager::DefaultFileCreateFunc;
    BSShaderManager::pTimerFunction = 0;
    BSShaderManager::pObjectTypeCallback = 0;
    g_bShaderRendering = true;
    g_bShaderManagerInitialized = false;
    g_bFirstPass = false;
    BSShaderManager::bLiteBrite = false;
    g_pTexturePalette = 0;
    BSShaderManager::eShaderLevel = 0;
    g_uiShaderModelAlternate = 0;
    g_bRenderSpecular = true;
    g_bShaderManagerReset = false;
    ClearGlobalRef(&g_spShaderNormalizationCubeMap);
    ClearGlobalRef(&g_spShaderFlatNormalTexture);
    ClearGlobalRef(&g_spShaderGreyTexture);
    ClearGlobalRef(&g_spShaderBlackTexture);
    ClearGlobalRef(&g_spCubeTargetA);
    ClearGlobalRef(&g_spCubeTargetB);
    ClearGlobalRef(&g_spHideSecretTexture);
    ClearGlobalRef(&g_spShaderWhiteTexture);
    ClearGlobalRef(&g_spLighting30TargetD);
    ClearGlobalRef(&g_spAttenuationXY);
    ClearGlobalRef(&g_spAttenuationZ);
    ClearGlobalRef(&g_spShaderEyeReflectionMap);
    ClearGlobalRef(&g_spShaderReflectionMap);
    g_uiShaderManagerCountB = 0;
    g_uiShaderManagerCountA = 0;
    g_cSceneGraph = false;
    BSShaderManager::bVisibleShadowVolumes = false;
    BSShaderManager::bImageSpaceEffects = false;
    g_iSelfIllumCount = 0;
    ClearGlobalRef(&g_spShaderAccumulator);
    BSShaderManager::bOcclusionQuery = false;
    BSShaderManager::SetFOV(75.0f);
    BSShaderManager::bAllow20ShaderHair = false;
    BSShaderManager::bReportBadTangentSpace = false;
    ClearGlobalRef(&g_spLighting30TargetE);
    BSShaderManager::bUseRefractionShader = false;
    ClearGlobalRef(&g_spShadowSceneCamera);
    BSShaderManager::b30Shaders = false;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.0/1.1-only shader-light reference, released with the pass stages.
// DEST PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x009FB220 PC1.0 0x009E9B20 XB1.0 ?.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00B6C478 PC1.0 0x00B524C0 XB1.0 ?. Name src: inferred
NiPointer<NiRefObject> g_spShaderLightRef;
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007B84E0 XB1.2.1 0x826CB9B8 PC1.2 0x007C6FE0 PC1.1 0x00852CE0 PC1.0 0x00850AF0 XB1.0 ?.
void BSShaderManager::ClearAllShaderPassStages()
{
    for (SInt32 i = 0; i < 28; ++i)
    {
        if (g_apShaderSDInfo[i] && g_apShaderSDInfo[i]->spShader)
        {
            BSShader* pShader = ((NiShader*)(NiD3DShader*)g_apShaderSDInfo[i]->spShader)->GetShaderType() == -1 ? 0 : (BSShader*)(NiD3DShader*)g_apShaderSDInfo[i]->spShader;
            if (pShader)
                pShader->ClearPassStages();
        }
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    g_spShaderLightRef = 0;
#endif
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// INIT PC1.2.1 0x00A11040 XB1.2.1 ? PC1.2 0x00A04610 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4312C XB1.2.1 ? PC1.2 0x00B9EC6C PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
NiPoint2 BSShaderManager::kOldGridArrayCenter = NiPoint2::ZERO;
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// INIT PC1.2.1 0x00A11060 XB1.2.1 ? PC1.2 0x00A04630 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43134 XB1.2.1 ? PC1.2 0x00B9EC74 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
NiPoint2 BSShaderManager::kGridArrayCenter = NiPoint2::ZERO;
#endif

// INIT PC1.2.1 0x00A11080 XB1.2.1 ? PC1.2 0x00A04650 PC1.1 0x009EE110 PC1.0 0x009DCA40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4313C XB1.2.1 ? PC1.2 0x00B9EC7C PC1.1 0x00B6909C PC1.0 0x00B4F3E4 XB1.0 ?. Name src: inferred
NiColorA g_kShadowLightFog = NiColorA::BLACK;

// INIT PC1.2.1 0x00A10ED0 XB1.2.1 ? PC1.2 0x00A044A0 PC1.1 0x009EDFB0 PC1.0 0x009DC8E0 XB1.0 ?.
// DEST PC1.2.1 0x00A27160 XB1.2.1 ? PC1.2 0x00A26800 PC1.1 0x009FABA0 PC1.0 0x009E9500 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43104 XB1.2.1 0x82A87750 PC1.2 0x00B9EC44 PC1.1 0x00B690C8 PC1.0 0x00B4F410 XB1.0 ?. Name src: OR PDB
NiPointer<NiD3DRenderer> BSShaderManager::pRenderer;
// GLOBAL PC1.2.1 0x00B42F50 XB1.2.1 0x82A87410 PC1.2 0x00B9EA90 PC1.1 0x00B68F00 PC1.0 0x00B4F248 XB1.0 ?. Name src: FNV PDB
BSTextureManager* BSShaderManager::pTextureManager;
// GLOBAL PC1.2.1 0x00B42D78 XB1.2.1 ? PC1.2 0x00B9E8B8 PC1.1 0x00B68E5C PC1.0 0x00B4F1A4 XB1.0 ?. Name src: FNV PDB
BSShaderManager::FPTIMERFUNC BSShaderManager::pTimerFunction;
// GLOBAL PC1.2.1 0x00B42F48 XB1.2.1 0x82A87424 PC1.2 0x00B9EA88 PC1.1 0x00B68EF8 PC1.0 0x00B4F240 XB1.0 ?. Name src: FNV PDB
SInt32 BSShaderManager::eShaderLevel;
// GLOBAL PC1.2.1 0x00B42D60 XB1.2.1 ? PC1.2 0x00B9E8A0 PC1.1 0x00B68CD8 PC1.0 0x00B4F4C0 XB1.0 ?. Name src: inferred
UInt32 g_iDistantLODVertexUsed;
// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
void (*g_pfnShaderLog)(const char*, ...);
// GLOBAL PC1.2.1 0x00B42E90 XB1.2.1 0x82A874C0 PC1.2 0x00B9E9D0 PC1.1 0x00B68E2C PC1.0 0x00B4F174 XB1.0 ?. Name src: inferred
SInt32 g_iShaderMode;

// Debug name of a shader pass enum. The default case formats the number into a local buffer but still returns "???".
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B4920 XB1.2.1 0x826C8868 PC1.2 0x007C3420 PC1.1 0x0084F410 PC1.0 0x0084D210 XB1.0 ?.
const char* BSShaderManager::GetPassName(UInt32 passNo)
{
    char acBuffer[12];
    switch (passNo)
    {
    case BSSM_ZONLY:
        return "BSSM_ZONLY";
    case BSSM_ZONLY_At:
        return "BSSM_ZONLY_At";
    case BSSM_ZONLY_S:
        return "BSSM_ZONLY_S";
    case BSSM_AMBIENT_OCCLUSION:
        return "BSSM_AMBIENT_OCCLUSION";
    case BSSM_DEPTHMAP:
        return "BSSM_DEPTHMAP";
    case BSSM_DEPTHMAP_At:
        return "BSSM_DEPTHMAP_At";
    case BSSM_DEPTHMAP_S:
        return "BSSM_DEPTHMAP_S";
    case BSSM_DEPTHMAP_SAt:
        return "BSSM_DEPTHMAP_SAt";
    case BSSM_GRASS_NOALPHABLEND:
        return "BSSM_GRASS_NOALPHABLEND";
    case BSSM_GRASSPT_NOALPHABLEND:
        return "BSSM_GRASSPT_NOALPHABLEND";
    case BSSM_LEAVES:
        return "BSSM_LEAVES";
    case BSSM_FRONDS:
        return "BSSM_FRONDS";
    case BSSM_AMBIENT:
        return "BSSM_AMBIENT";
    case BSSM_AMBIENT_G:
        return "BSSM_AMBIENT_G";
    case BSSM_AMBIENT_At:
        return "BSSM_AMBIENT_At";
    case BSSM_AMBIENT_GAt:
        return "BSSM_AMBIENT_GAt";
    case BSSM_AMBIENT_S:
        return "BSSM_AMBIENT_S";
    case BSSM_AMBIENT_SG:
        return "BSSM_AMBIENT_SG";
    case BSSM_AMBIENT_SAt:
        return "BSSM_AMBIENT_SAt";
    case BSSM_AMBIENT_SGAt:
        return "BSSM_AMBIENT_SGAt";
    case BSSM_AMBIENT_Sb:
        return "BSSM_AMBIENT_Sb";
    case BSSM_AMBDIFFTEX:
        return "BSSM_AMBDIFFTEX";
    case BSSM_AMBDIFFTEX_Vc:
        return "BSSM_AMBDIFFTEX_Vc";
    case BSSM_AMBDIFFTEX_F:
        return "BSSM_AMBDIFFTEX_F";
    case BSSM_AMBDIFFTEX_FVc:
        return "BSSM_AMBDIFFTEX_FVc";
    case BSSM_AMBDIFFTEX_G:
        return "BSSM_AMBDIFFTEX_G";
    case BSSM_AMBDIFFTEX_GVc:
        return "BSSM_AMBDIFFTEX_GVc";
    case BSSM_AMBDIFFTEX_FG:
        return "BSSM_AMBDIFFTEX_FG";
    case BSSM_AMBDIFFTEX_FGVc:
        return "BSSM_AMBDIFFTEX_FGVc";
    case BSSM_AMBDIFFTEX_Fg:
        return "BSSM_AMBDIFFTEX_Fg";
    case BSSM_AMBDIFFTEX_A:
        return "BSSM_AMBDIFFTEX_A";
    case BSSM_AMBDIFFTEX_AVc:
        return "BSSM_AMBDIFFTEX_AVc";
    case BSSM_AMBDIFFTEX_FA:
        return "BSSM_AMBDIFFTEX_FA";
    case BSSM_AMBDIFFTEX_FAVc:
        return "BSSM_AMBDIFFTEX_FAVc";
    case BSSM_AMBDIFFTEX_GA:
        return "BSSM_AMBDIFFTEX_GA";
    case BSSM_AMBDIFFTEX_GAVc:
        return "BSSM_AMBDIFFTEX_GAVc";
    case BSSM_AMBDIFFTEX_FgA:
        return "BSSM_AMBDIFFTEX_FgA";
    case BSSM_AMBDIFFTEX_FFg:
        return "BSSM_AMBDIFFTEX_FFg";
    case BSSM_AMBDIFFTEX_FGA:
        return "BSSM_AMBDIFFTEX_FGA";
    case BSSM_AMBDIFFTEX_FGAVc:
        return "BSSM_AMBDIFFTEX_FGAVc";
    case BSSM_AMBDIFFTEX_GFgA:
        return "BSSM_AMBDIFFTEX_GFgA";
    case BSSM_AMBDIFFTEX_FGFgA:
        return "BSSM_AMBDIFFTEX_FGFgA";
    case BSSM_AMBDIFFTEX_S:
        return "BSSM_AMBDIFFTEX_S";
    case BSSM_AMBDIFFTEX_SVc:
        return "BSSM_AMBDIFFTEX_SVc";
    case BSSM_AMBDIFFTEX_SF:
        return "BSSM_AMBDIFFTEX_SF";
    case BSSM_AMBDIFFTEX_SFVc:
        return "BSSM_AMBDIFFTEX_SFVc";
    case BSSM_AMBDIFFTEX_SG:
        return "BSSM_AMBDIFFTEX_SG";
    case BSSM_AMBDIFFTEX_SGVc:
        return "BSSM_AMBDIFFTEX_SGVc";
    case BSSM_AMBDIFFTEX_SFG:
        return "BSSM_AMBDIFFTEX_SFG";
    case BSSM_AMBDIFFTEX_SFGVc:
        return "BSSM_AMBDIFFTEX_SFGVc";
    case BSSM_AMBDIFFTEX_SFg:
        return "BSSM_AMBDIFFTEX_SFg";
    case BSSM_AMBDIFFTEX_SFFg:
        return "BSSM_AMBDIFFTEX_SFFg";
    case BSSM_AMBDIFFTEX_SA:
        return "BSSM_AMBDIFFTEX_SA";
    case BSSM_AMBDIFFTEX_SAVc:
        return "BSSM_AMBDIFFTEX_SAVc";
    case BSSM_AMBDIFFTEX_SFA:
        return "BSSM_AMBDIFFTEX_SFA";
    case BSSM_AMBDIFFTEX_SFAVc:
        return "BSSM_AMBDIFFTEX_SFAVc";
    case BSSM_AMBDIFFTEX_SGA:
        return "BSSM_AMBDIFFTEX_SGA";
    case BSSM_AMBDIFFTEX_SGAVc:
        return "BSSM_AMBDIFFTEX_SGAVc";
    case BSSM_AMBDIFFTEX_SFgA:
        return "BSSM_AMBDIFFTEX_SFgA";
    case BSSM_AMBDIFFTEX_SFGA:
        return "BSSM_AMBDIFFTEX_SFGA";
    case BSSM_AMBDIFFTEX_SFGAVc:
        return "BSSM_AMBDIFFTEX_SFGAVc";
    case BSSM_AMBDIFFTEX_SGFgA:
        return "BSSM_AMBDIFFTEX_SGFgA";
    case BSSM_AMBDIFFTEX_SFGFgA:
        return "BSSM_AMBDIFFTEX_SFGFgA";
    case BSSM_AMBDIFFTEX_Sb:
        return "BSSM_AMBDIFFTEX_Sb";
    case BSSM_AMBDIFFTEX_SbF:
        return "BSSM_AMBDIFFTEX_SbF";
    case BSSM_AMBDIFFDIRANDPT:
        return "BSSM_AMBDIFFDIRANDPT";
    case BSSM_AMBDIFFDIRANDPT_S:
        return "BSSM_AMBDIFFDIRANDPT_S";
    case BSSM_AMBDIFFDIRANDPT_Sb:
        return "BSSM_AMBDIFFDIRANDPT_Sb";
    case BSSM_LANDAD:
        return "BSSM_LANDAD";
    case BSSM_AD2:
        return "BSSM_AD2";
    case BSSM_AD2_G:
        return "BSSM_AD2_G";
    case BSSM_AD2_Px:
        return "BSSM_AD2_Px";
    case BSSM_AD2_GPx:
        return "BSSM_AD2_GPx";
    case BSSM_AD2_Fg:
        return "BSSM_AD2_Fg";
    case BSSM_AD2_S:
        return "BSSM_AD2_S";
    case BSSM_AD2_SPx:
        return "BSSM_AD2_SPx";
    case BSSM_AD2_SG:
        return "BSSM_AD2_SG";
    case BSSM_AD2_SGPx:
        return "BSSM_AD2_SGPx";
    case BSSM_AD2_SFg:
        return "BSSM_AD2_SFg";
    case BSSM_AD2_Sb:
        return "BSSM_AD2_Sb";
    case BSSM_AD2_Shp:
        return "BSSM_AD2_Shp";
    case BSSM_AD2_GShp:
        return "BSSM_AD2_GShp";
    case BSSM_AD2_PxShp:
        return "BSSM_AD2_PxShp";
    case BSSM_AD2_GPxShp:
        return "BSSM_AD2_GPxShp";
    case BSSM_AD2_FgShp:
        return "BSSM_AD2_FgShp";
    case BSSM_AD2_SShp:
        return "BSSM_AD2_SShp";
    case BSSM_AD2_SPxShp:
        return "BSSM_AD2_SPxShp";
    case BSSM_AD2_SGShp:
        return "BSSM_AD2_SGShp";
    case BSSM_AD2_SGPxShp:
        return "BSSM_AD2_SGPxShp";
    case BSSM_AD2_SFgShp:
        return "BSSM_AD2_SFgShp";
    case BSSM_AD2_SbShp:
        return "BSSM_AD2_SbShp";
    case BSSM_AD3:
        return "BSSM_AD3";
    case BSSM_AD3_G:
        return "BSSM_AD3_G";
    case BSSM_AD3_Px:
        return "BSSM_AD3_Px";
    case BSSM_AD3_GPx:
        return "BSSM_AD3_GPx";
    case BSSM_AD3_Fg:
        return "BSSM_AD3_Fg";
    case BSSM_AD3_S:
        return "BSSM_AD3_S";
    case BSSM_AD3_SPx:
        return "BSSM_AD3_SPx";
    case BSSM_AD3_SG:
        return "BSSM_AD3_SG";
    case BSSM_AD3_SGPx:
        return "BSSM_AD3_SGPx";
    case BSSM_AD3_SFg:
        return "BSSM_AD3_SFg";
    case BSSM_AD3_Sb:
        return "BSSM_AD3_Sb";
    case BSSM_AD3_Shp:
        return "BSSM_AD3_Shp";
    case BSSM_AD3_GShp:
        return "BSSM_AD3_GShp";
    case BSSM_AD3_PxShp:
        return "BSSM_AD3_PxShp";
    case BSSM_AD3_GPxShp:
        return "BSSM_AD3_GPxShp";
    case BSSM_AD3_FgShp:
        return "BSSM_AD3_FgShp";
    case BSSM_AD3_SShp:
        return "BSSM_AD3_SShp";
    case BSSM_AD3_SPxShp:
        return "BSSM_AD3_SPxShp";
    case BSSM_AD3_SGShp:
        return "BSSM_AD3_SGShp";
    case BSSM_AD3_SGPxShp:
        return "BSSM_AD3_SGPxShp";
    case BSSM_AD3_SFgShp:
        return "BSSM_AD3_SFgShp";
    case BSSM_AD3_SbShp:
        return "BSSM_AD3_SbShp";
    case BSSM_ADT:
        return "BSSM_ADT";
    case BSSM_ADT_Mn:
        return "BSSM_ADT_Mn";
    case BSSM_ADT_G:
        return "BSSM_ADT_G";
    case BSSM_ADT_Fg:
        return "BSSM_ADT_Fg";
    case BSSM_ADT_Px:
        return "BSSM_ADT_Px";
    case BSSM_ADT_GPx:
        return "BSSM_ADT_GPx";
    case BSSM_ADT_H:
        return "BSSM_ADT_H";
    case BSSM_ADT_S:
        return "BSSM_ADT_S";
    case BSSM_ADT_SG:
        return "BSSM_ADT_SG";
    case BSSM_ADT_SFg:
        return "BSSM_ADT_SFg";
    case BSSM_ADT_SPx:
        return "BSSM_ADT_SPx";
    case BSSM_ADT_SGPx:
        return "BSSM_ADT_SGPx";
    case BSSM_ADT_Sb:
        return "BSSM_ADT_Sb";
    case BSSM_ADT_SH:
        return "BSSM_ADT_SH";
    case BSSM_ADT_Shp:
        return "BSSM_ADT_Shp";
    case BSSM_ADT_MnShp:
        return "BSSM_ADT_MnShp";
    case BSSM_ADT_GShp:
        return "BSSM_ADT_GShp";
    case BSSM_ADT_FgShp:
        return "BSSM_ADT_FgShp";
    case BSSM_ADT_PxShp:
        return "BSSM_ADT_PxShp";
    case BSSM_ADT_GPxShp:
        return "BSSM_ADT_GPxShp";
    case BSSM_ADT_HShp:
        return "BSSM_ADT_HShp";
    case BSSM_ADT_SShp:
        return "BSSM_ADT_SShp";
    case BSSM_ADT_SGShp:
        return "BSSM_ADT_SGShp";
    case BSSM_ADT_SFgShp:
        return "BSSM_ADT_SFgShp";
    case BSSM_ADT_SPxShp:
        return "BSSM_ADT_SPxShp";
    case BSSM_ADT_SGPxShp:
        return "BSSM_ADT_SGPxShp";
    case BSSM_ADT_SbShp:
        return "BSSM_ADT_SbShp";
    case BSSM_ADT_SHShp:
        return "BSSM_ADT_SHShp";
    case BSSM_ADT2:
        return "BSSM_ADT2";
    case BSSM_ADT2_G:
        return "BSSM_ADT2_G";
    case BSSM_ADT2_Fg:
        return "BSSM_ADT2_Fg";
    case BSSM_ADT2_Px:
        return "BSSM_ADT2_Px";
    case BSSM_ADT2_GPx:
        return "BSSM_ADT2_GPx";
    case BSSM_ADT2_H:
        return "BSSM_ADT2_H";
    case BSSM_ADT2_S:
        return "BSSM_ADT2_S";
    case BSSM_ADT2_SG:
        return "BSSM_ADT2_SG";
    case BSSM_ADT2_SFg:
        return "BSSM_ADT2_SFg";
    case BSSM_ADT2_SPx:
        return "BSSM_ADT2_SPx";
    case BSSM_ADT2_SGPx:
        return "BSSM_ADT2_SGPx";
    case BSSM_ADT2_Sb:
        return "BSSM_ADT2_Sb";
    case BSSM_ADT2_SH:
        return "BSSM_ADT2_SH";
    case BSSM_ADT2_Shp:
        return "BSSM_ADT2_Shp";
    case BSSM_ADT2_GShp:
        return "BSSM_ADT2_GShp";
    case BSSM_ADT2_FgShp:
        return "BSSM_ADT2_FgShp";
    case BSSM_ADT2_PxShp:
        return "BSSM_ADT2_PxShp";
    case BSSM_ADT2_GPxShp:
        return "BSSM_ADT2_GPxShp";
    case BSSM_ADT2_HShp:
        return "BSSM_ADT2_HShp";
    case BSSM_ADT2_SShp:
        return "BSSM_ADT2_SShp";
    case BSSM_ADT2_SGShp:
        return "BSSM_ADT2_SGShp";
    case BSSM_ADT2_SFgShp:
        return "BSSM_ADT2_SFgShp";
    case BSSM_ADT2_SPxShp:
        return "BSSM_ADT2_SPxShp";
    case BSSM_ADT2_SGPxShp:
        return "BSSM_ADT2_SGPxShp";
    case BSSM_ADT2_SbShp:
        return "BSSM_ADT2_SbShp";
    case BSSM_ADT2_SHShp:
        return "BSSM_ADT2_SHShp";
    case BSSM_ADTS:
        return "BSSM_ADTS";
    case BSSM_ADTS_G:
        return "BSSM_ADTS_G";
    case BSSM_ADTS_H:
        return "BSSM_ADTS_H";
    case BSSM_ADTS_Fg:
        return "BSSM_ADTS_Fg";
    case BSSM_ADTS_Px:
        return "BSSM_ADTS_Px";
    case BSSM_ADTS_GPx:
        return "BSSM_ADTS_GPx";
    case BSSM_ADTS_S:
        return "BSSM_ADTS_S";
    case BSSM_ADTS_SG:
        return "BSSM_ADTS_SG";
    case BSSM_ADTS_SH:
        return "BSSM_ADTS_SH";
    case BSSM_ADTS_SFg:
        return "BSSM_ADTS_SFg";
    case BSSM_ADTS_SPx:
        return "BSSM_ADTS_SPx";
    case BSSM_ADTS_SGPx:
        return "BSSM_ADTS_SGPx";
    case BSSM_ADTS_Sb:
        return "BSSM_ADTS_Sb";
    case BSSM_ADTS_Shp:
        return "BSSM_ADTS_Shp";
    case BSSM_ADTS_GShp:
        return "BSSM_ADTS_GShp";
    case BSSM_ADTS_HShp:
        return "BSSM_ADTS_HShp";
    case BSSM_ADTS_FgShp:
        return "BSSM_ADTS_FgShp";
    case BSSM_ADTS_PxShp:
        return "BSSM_ADTS_PxShp";
    case BSSM_ADTS_GPxShp:
        return "BSSM_ADTS_GPxShp";
    case BSSM_ADTS_SShp:
        return "BSSM_ADTS_SShp";
    case BSSM_ADTS_SGShp:
        return "BSSM_ADTS_SGShp";
    case BSSM_ADTS_SHShp:
        return "BSSM_ADTS_SHShp";
    case BSSM_ADTS_SFgShp:
        return "BSSM_ADTS_SFgShp";
    case BSSM_ADTS_SPxShp:
        return "BSSM_ADTS_SPxShp";
    case BSSM_ADTS_SGPxShp:
        return "BSSM_ADTS_SGPxShp";
    case BSSM_ADTS_SbShp:
        return "BSSM_ADTS_SbShp";
    case BSSM_ADTS2:
        return "BSSM_ADTS2";
    case BSSM_ADTS2_G:
        return "BSSM_ADTS2_G";
    case BSSM_ADTS2_H:
        return "BSSM_ADTS2_H";
    case BSSM_ADTS2_Fg:
        return "BSSM_ADTS2_Fg";
    case BSSM_ADTS2_Px:
        return "BSSM_ADTS2_Px";
    case BSSM_ADTS2_GPx:
        return "BSSM_ADTS2_GPx";
    case BSSM_ADTS2_S:
        return "BSSM_ADTS2_S";
    case BSSM_ADTS2_SG:
        return "BSSM_ADTS2_SG";
    case BSSM_ADTS2_SH:
        return "BSSM_ADTS2_SH";
    case BSSM_ADTS2_SFg:
        return "BSSM_ADTS2_SFg";
    case BSSM_ADTS2_SPx:
        return "BSSM_ADTS2_SPx";
    case BSSM_ADTS2_SGPx:
        return "BSSM_ADTS2_SGPx";
    case BSSM_ADTS2_Sb:
        return "BSSM_ADTS2_Sb";
    case BSSM_ADTS2_Shp:
        return "BSSM_ADTS2_Shp";
    case BSSM_ADTS2_GShp:
        return "BSSM_ADTS2_GShp";
    case BSSM_ADTS2_HShp:
        return "BSSM_ADTS2_HShp";
    case BSSM_ADTS2_FgShp:
        return "BSSM_ADTS2_FgShp";
    case BSSM_ADTS2_PxShp:
        return "BSSM_ADTS2_PxShp";
    case BSSM_ADTS2_GPxShp:
        return "BSSM_ADTS2_GPxShp";
    case BSSM_ADTS2_SShp:
        return "BSSM_ADTS2_SShp";
    case BSSM_ADTS2_SGShp:
        return "BSSM_ADTS2_SGShp";
    case BSSM_ADTS2_SHShp:
        return "BSSM_ADTS2_SHShp";
    case BSSM_ADTS2_SFgShp:
        return "BSSM_ADTS2_SFgShp";
    case BSSM_ADTS2_SPxShp:
        return "BSSM_ADTS2_SPxShp";
    case BSSM_ADTS2_SGPxShp:
        return "BSSM_ADTS2_SGPxShp";
    case BSSM_ADTS2_SbShp:
        return "BSSM_ADTS2_SbShp";
    case BSSM_ADTS_ONELIGHT:
        return "BSSM_ADTS_ONELIGHT";
    case BSSM_ADTS_DIRANDPT:
        return "BSSM_ADTS_DIRANDPT";
    case BSSM_DIFFUSEDIR:
        return "BSSM_DIFFUSEDIR";
    case BSSM_DIFFUSEPT:
        return "BSSM_DIFFUSEPT";
    case BSSM_DIFFUSEDIR_S:
        return "BSSM_DIFFUSEDIR_S";
    case BSSM_DIFFUSEPT_S:
        return "BSSM_DIFFUSEPT_S";
    case BSSM_DIFFUSEDIR_Sb:
        return "BSSM_DIFFUSEDIR_Sb";
    case BSSM_DIFFUSEPT_Sb:
        return "BSSM_DIFFUSEPT_Sb";
    case BSSM_DIFFUSEPT2:
        return "BSSM_DIFFUSEPT2";
    case BSSM_DIFFUSEPT2_Fg:
        return "BSSM_DIFFUSEPT2_Fg";
    case BSSM_DIFFUSEPT2_Px:
        return "BSSM_DIFFUSEPT2_Px";
    case BSSM_DIFFUSEPT2_S:
        return "BSSM_DIFFUSEPT2_S";
    case BSSM_DIFFUSEPT2_SFg:
        return "BSSM_DIFFUSEPT2_SFg";
    case BSSM_DIFFUSEPT2_SPx:
        return "BSSM_DIFFUSEPT2_SPx";
    case BSSM_DIFFUSEPT2_Sb:
        return "BSSM_DIFFUSEPT2_Sb";
    case BSSM_DIFFUSEPT2_Shp:
        return "BSSM_DIFFUSEPT2_Shp";
    case BSSM_DIFFUSEPT2_FgShp:
        return "BSSM_DIFFUSEPT2_FgShp";
    case BSSM_DIFFUSEPT2_PxShp:
        return "BSSM_DIFFUSEPT2_PxShp";
    case BSSM_DIFFUSEPT2_SShp:
        return "BSSM_DIFFUSEPT2_SShp";
    case BSSM_DIFFUSEPT2_SFgShp:
        return "BSSM_DIFFUSEPT2_SFgShp";
    case BSSM_DIFFUSEPT2_SPxShp:
        return "BSSM_DIFFUSEPT2_SPxShp";
    case BSSM_DIFFUSEPT2_SbShp:
        return "BSSM_DIFFUSEPT2_SbShp";
    case BSSM_DIFFUSEPT3:
        return "BSSM_DIFFUSEPT3";
    case BSSM_DIFFUSEPT3_Fg:
        return "BSSM_DIFFUSEPT3_Fg";
    case BSSM_DIFFUSEPT3_Px:
        return "BSSM_DIFFUSEPT3_Px";
    case BSSM_DIFFUSEPT3_S:
        return "BSSM_DIFFUSEPT3_S";
    case BSSM_DIFFUSEPT3_SFg:
        return "BSSM_DIFFUSEPT3_SFg";
    case BSSM_DIFFUSEPT3_SPx:
        return "BSSM_DIFFUSEPT3_SPx";
    case BSSM_DIFFUSEPT3_Sb:
        return "BSSM_DIFFUSEPT3_Sb";
    case BSSM_DIFFUSEPT3_Shp:
        return "BSSM_DIFFUSEPT3_Shp";
    case BSSM_DIFFUSEPT3_FgShp:
        return "BSSM_DIFFUSEPT3_FgShp";
    case BSSM_DIFFUSEPT3_PxShp:
        return "BSSM_DIFFUSEPT3_PxShp";
    case BSSM_DIFFUSEPT3_SShp:
        return "BSSM_DIFFUSEPT3_SShp";
    case BSSM_DIFFUSEPT3_SFgShp:
        return "BSSM_DIFFUSEPT3_SFgShp";
    case BSSM_DIFFUSEPT3_SPxShp:
        return "BSSM_DIFFUSEPT3_SPxShp";
    case BSSM_DIFFUSEPT3_SbShp:
        return "BSSM_DIFFUSEPT3_SbShp";
    case BSSM_TEXTURE:
        return "BSSM_TEXTURE";
    case BSSM_TEXTURE_Fg:
        return "BSSM_TEXTURE_Fg";
    case BSSM_TEXTURE_H:
        return "BSSM_TEXTURE_H";
    case BSSM_TEXTURE_S:
        return "BSSM_TEXTURE_S";
    case BSSM_TEXTURE_Vc:
        return "BSSM_TEXTURE_Vc";
    case BSSM_TEXTURE_SVc:
        return "BSSM_TEXTURE_SVc";
    case BSSM_TEXTURE_SFg:
        return "BSSM_TEXTURE_SFg";
    case BSSM_TEXTURE_Sb:
        return "BSSM_TEXTURE_Sb";
    case BSSM_TEXTURE_SH:
        return "BSSM_TEXTURE_SH";
    case BSSM_TEXTURE_Px:
        return "BSSM_TEXTURE_Px";
    case BSSM_TEXTURE_SPx:
        return "BSSM_TEXTURE_SPx";
    case BSSM_SPECULARDIR:
        return "BSSM_SPECULARDIR";
    case BSSM_SPECULARPT:
        return "BSSM_SPECULARPT";
    case BSSM_SPECULARDIR_S:
        return "BSSM_SPECULARDIR_S";
    case BSSM_SPECULARPT_S:
        return "BSSM_SPECULARPT_S";
    case BSSM_2x_SPECULARDIR:
        return "BSSM_2x_SPECULARDIR";
    case BSSM_2x_SPECULARDIR_H:
        return "BSSM_2x_SPECULARDIR_H";
    case BSSM_2x_SPECULARDIR_Px:
        return "BSSM_2x_SPECULARDIR_Px";
    case BSSM_2x_SPECULARDIR_S:
        return "BSSM_2x_SPECULARDIR_S";
    case BSSM_2x_SPECULARDIR_SH:
        return "BSSM_2x_SPECULARDIR_SH";
    case BSSM_2x_SPECULARDIR_SPx:
        return "BSSM_2x_SPECULARDIR_SPx";
    case BSSM_2x_SPECULARDIR_Sb:
        return "BSSM_2x_SPECULARDIR_Sb";
    case BSSM_2x_SPECULARDIR_Shp:
        return "BSSM_2x_SPECULARDIR_Shp";
    case BSSM_2x_SPECULARDIR_HShp:
        return "BSSM_2x_SPECULARDIR_HShp";
    case BSSM_2x_SPECULARDIR_PxShp:
        return "BSSM_2x_SPECULARDIR_PxShp";
    case BSSM_2x_SPECULARDIR_SShp:
        return "BSSM_2x_SPECULARDIR_SShp";
    case BSSM_2x_SPECULARDIR_SHShp:
        return "BSSM_2x_SPECULARDIR_SHShp";
    case BSSM_2x_SPECULARDIR_SPxShp:
        return "BSSM_2x_SPECULARDIR_SPxShp";
    case BSSM_2x_SPECULARDIR_SbShp:
        return "BSSM_2x_SPECULARDIR_SbShp";
    case BSSM_2x_SPECULARPT:
        return "BSSM_2x_SPECULARPT";
    case BSSM_2x_SPECULARPT_H:
        return "BSSM_2x_SPECULARPT_H";
    case BSSM_2x_SPECULARPT_Px:
        return "BSSM_2x_SPECULARPT_Px";
    case BSSM_2x_SPECULARPT_S:
        return "BSSM_2x_SPECULARPT_S";
    case BSSM_2x_SPECULARPT_SH:
        return "BSSM_2x_SPECULARPT_SH";
    case BSSM_2x_SPECULARPT_SPx:
        return "BSSM_2x_SPECULARPT_SPx";
    case BSSM_2x_SPECULARPT_Sb:
        return "BSSM_2x_SPECULARPT_Sb";
    case BSSM_LANDAD_Shp:
        return "BSSM_LANDAD_Shp";
    case BSSM_LANDDIFF:
        return "BSSM_LANDDIFF";
    case BSSM_LAND2xDIFF:
        return "BSSM_LAND2xDIFF";
    case BSSM_LAND2xSPECDIR:
        return "BSSM_LAND2xSPECDIR";
    case BSSM_LAND2xSPEC:
        return "BSSM_LAND2xSPEC";
    case BSSM_LAND_G:
        return "BSSM_LAND_G";
    case BSSM_LANDAD_A:
        return "BSSM_LANDAD_A";
    case BSSM_LANDAD_AShp:
        return "BSSM_LANDAD_AShp";
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    case BSSM_LANDLO_A:
        return "BSSM_LANDLO_A";
#endif
    case BSSM_LAND_GA:
        return "BSSM_LAND_GA";
    case BSSM_LANDDIFF_A:
        return "BSSM_LANDDIFF_A";
    case BSSM_LAND2xDIFF_A:
        return "BSSM_LAND2xDIFF_A";
    case BSSM_LAND2xSPECDIR_A:
        return "BSSM_LAND2xSPECDIR_A";
    case BSSM_LAND2xSPEC_A:
        return "BSSM_LAND2xSPEC_A";
    case BSSM_LAND2xSPECDIR_Shp:
        return "BSSM_LAND2xSPECDIR_Shp";
    case BSSM_LAND2xSPECDIR_AShp:
        return "BSSM_LAND2xSPECDIR_AShp";
    case BSSM_2x_SIMPLESHADOW:
        return "BSSM_2x_SIMPLESHADOW";
    case BSSM_2x_SIMPLESHADOW_S:
        return "BSSM_2x_SIMPLESHADOW_S";
    case BSSM_2x_SIMPLESHADOW_LAND:
        return "BSSM_2x_SIMPLESHADOW_LAND";
    case BSSM_2x_SIMPLESHADOW_Sb:
        return "BSSM_2x_SIMPLESHADOW_Sb";
    case BSSM_ADT_Sbb:
        return "BSSM_ADT_Sbb";
    case BSSM_3XOCCLUSION:
        return "BSSM_3XOCCLUSION";
    case BSSM_3XZONLY:
        return "BSSM_3XZONLY";
    case BSSM_3XZONLY_S:
        return "BSSM_3XZONLY_S";
    case BSSM_3XLIGHTING:
        return "BSSM_3XLIGHTING";
    case BSSM_3XLIGHTING_S:
        return "BSSM_3XLIGHTING_S";
    case BSSM_3XLIGHTING_HAIR:
        return "BSSM_3XLIGHTING_HAIR";
    case BSSM_3XLIGHTING_Px:
        return "BSSM_3XLIGHTING_Px";
    case BSSM_3XLIGHTING_Fg:
        return "BSSM_3XLIGHTING_Fg";
    case BSSM_3XLIGHTING_SFg:
        return "BSSM_3XLIGHTING_SFg";
    case BSSM_3XLIGHTING_G:
        return "BSSM_3XLIGHTING_G";
    case BSSM_3XLIGHTING_SG:
        return "BSSM_3XLIGHTING_SG";
    case BSSM_3XLIGHTING_Vc:
        return "BSSM_3XLIGHTING_Vc";
    case BSSM_3XLIGHTING_VcS:
        return "BSSM_3XLIGHTING_VcS";
    case BSSM_3XLIGHTING_VcPx:
        return "BSSM_3XLIGHTING_VcPx";
    case BSSM_3XLIGHTING_VcG:
        return "BSSM_3XLIGHTING_VcG";
    case BSSM_3XLIGHTING_VcSG:
        return "BSSM_3XLIGHTING_VcSG";
    case BSSM_3XLIGHTING_Shp:
        return "BSSM_3XLIGHTING_Shp";
    case BSSM_3XLIGHTING_SShp:
        return "BSSM_3XLIGHTING_SShp";
    case BSSM_3XLIGHTING_HAIRShp:
        return "BSSM_3XLIGHTING_HAIRShp";
    case BSSM_3XLIGHTING_PxShp:
        return "BSSM_3XLIGHTING_PxShp";
    case BSSM_3XLIGHTING_FgShp:
        return "BSSM_3XLIGHTING_FgShp";
    case BSSM_3XLIGHTING_SFgShp:
        return "BSSM_3XLIGHTING_SFgShp";
    case BSSM_3XLIGHTING_GShp:
        return "BSSM_3XLIGHTING_GShp";
    case BSSM_3XLIGHTING_SGShp:
        return "BSSM_3XLIGHTING_SGShp";
    case BSSM_3XLIGHTING_VcShp:
        return "BSSM_3XLIGHTING_VcShp";
    case BSSM_3XLIGHTING_VcSShp:
        return "BSSM_3XLIGHTING_VcSShp";
    case BSSM_3XLIGHTING_VcPxShp:
        return "BSSM_3XLIGHTING_VcPxShp";
    case BSSM_3XLIGHTING_VcGShp:
        return "BSSM_3XLIGHTING_VcGShp";
    case BSSM_3XLIGHTING_VcSGShp:
        return "BSSM_3XLIGHTING_VcSGShp";
    case BSSM_3XENVMAP:
        return "BSSM_3XENVMAP";
    case BSSM_3XENVMAP_W:
        return "BSSM_3XENVMAP_W";
    case BSSM_3XENVMAP_Vc:
        return "BSSM_3XENVMAP_Vc";
    case BSSM_3XENVMAP_WVc:
        return "BSSM_3XENVMAP_WVc";
    case BSSM_3XENVMAP_S:
        return "BSSM_3XENVMAP_S";
    case BSSM_3XENVMAP_SVc:
        return "BSSM_3XENVMAP_SVc";
    case BSSM_3XENVMAP_EYE:
        return "BSSM_3XENVMAP_EYE";
    case BSSM_3XLIGHTING_SIMPLESHADOW:
        return "BSSM_3XLIGHTING_SIMPLESHADOW";
    case BSSM_3XLIGHTING_SIMPLESHADOW_Vc:
        return "BSSM_3XLIGHTING_SIMPLESHADOW_Vc";
    case BSSM_3XLIGHTING_SIMPLESHADOW_S:
        return "BSSM_3XLIGHTING_SIMPLESHADOW_S";
    case BSSM_3XLIGHTING_SIMPLESHADOW_VcS:
        return "BSSM_3XLIGHTING_SIMPLESHADOW_VcS";
    case BSSM_3XDECAL:
        return "BSSM_3XDECAL";
    case BSSM_3XDECAL_A:
        return "BSSM_3XDECAL_A";
    case BSSM_3XDEPTHMAP:
        return "BSSM_3XDEPTHMAP";
    case BSSM_3XDEPTHMAP_S:
        return "BSSM_3XDEPTHMAP_S";
    case BSSM_3XRENDERNORMALS:
        return "BSSM_3XRENDERNORMALS";
    case BSSM_3XRENDERNORMALS_S:
        return "BSSM_3XRENDERNORMALS_S";
    case BSSM_3XRENDERNORMALS_FIRE:
        return "BSSM_3XRENDERNORMALS_FIRE";
    case BSSM_3XRENDERNORMALS_CLEAR:
        return "BSSM_3XRENDERNORMALS_CLEAR";
    case BSSM_3XRENDERNORMALS_CLEAR_S:
        return "BSSM_3XRENDERNORMALS_CLEAR_S";
    case BSSM_3XLOCALMAP:
        return "BSSM_3XLOCALMAP";
    case BSSM_3XLOCALMAP_S:
        return "BSSM_3XLOCALMAP_S";
    case BSSM_3XLOCALMAP_CLEAR:
        return "BSSM_3XLOCALMAP_CLEAR";
    case BSSM_3XTEXEFFECT:
        return "BSSM_3XTEXEFFECT";
    case BSSM_3XTEXEFFECT_S:
        return "BSSM_3XTEXEFFECT_S";
    case BSSM_SKYBASEPRE:
        return "BSSM_SKYBASEPRE";
    case BSSM_WATER_WADING:
        return "BSSM_WATER_WADING";
    case BSSM_WATER:
        return "BSSM_WATER";
    case BSSM_WATER_LAVA:
        return "BSSM_WATER_LAVA";
    case BSSM_WATER_LOD:
        return "BSSM_WATER_LOD";
    case BSSM_PRECIPITATION_RAIN:
        return "BSSM_PRECIPITATION_RAIN";
    case BSSM_GRASS:
        return "BSSM_GRASS";
    case BSSM_GRASSPT:
        return "BSSM_GRASSPT";
    case BSSM_GRASS_SIMPLESHADOW:
        return "BSSM_GRASS_SIMPLESHADOW";
    case BSSM_PARTICLE:
        return "BSSM_PARTICLE";
    case BSSM_BOLT:
        return "BSSM_BOLT";
    case BSSM_ENVMAP:
        return "BSSM_ENVMAP";
    case BSSM_ENVMAP_Vc:
        return "BSSM_ENVMAP_Vc";
    case BSSM_ENVMAP_S:
        return "BSSM_ENVMAP_S";
    case BSSM_ENVMAP_SVc:
        return "BSSM_ENVMAP_SVc";
    case BSSM_2x_ENVMAP:
        return "BSSM_2x_ENVMAP";
    case BSSM_2x_ENVMAP_S:
        return "BSSM_2x_ENVMAP_S";
    case BSSM_2x_ENVMAP_W:
        return "BSSM_2x_ENVMAP_W";
    case BSSM_2x_ENVMAP_EYE:
        return "BSSM_2x_ENVMAP_EYE";
    case BSSM_TEXEFFECT:
        return "BSSM_TEXEFFECT";
    case BSSM_TEXEFFECT_S:
        return "BSSM_TEXEFFECT_S";
    case BSSM_2x_TEXEFFECT:
        return "BSSM_2x_TEXEFFECT";
    case BSSM_2x_TEXEFFECT_S:
        return "BSSM_2x_TEXEFFECT_S";
    case BSSM_GEOMDECAL:
        return "BSSM_GEOMDECAL";
    case BSSM_GEOMDECAL_S:
        return "BSSM_GEOMDECAL_S";
    case BSSM_DECAL:
        return "BSSM_DECAL";
    case BSSM_DECAL_A:
        return "BSSM_DECAL_A";
    case BSSM_FOG:
        return "BSSM_FOG";
    case BSSM_FOG_A:
        return "BSSM_FOG_A";
    case BSSM_FOG_S:
        return "BSSM_FOG_S";
    case BSSM_FOG_SA:
        return "BSSM_FOG_SA";
    case BSSM_FOG_Sb:
        return "BSSM_FOG_Sb";
    case BSSM_SKYBASEPOST:
        return "BSSM_SKYBASEPOST";
    case BSSM_SELFILLUM_SKY:
        return "BSSM_SELFILLUM_SKY";
    case BSSM_SELFILLUMALPHA:
        return "BSSM_SELFILLUMALPHA";
    case BSSM_SELFILLUMALPHA_S:
        return "BSSM_SELFILLUMALPHA_S";
    case BSSM_SELFILLUMALPHABLOCK:
        return "BSSM_SELFILLUMALPHABLOCK";
    case BSSM_SELFILLUMALPHABLOCK_S:
        return "BSSM_SELFILLUMALPHABLOCK_S";
    case BSSM_SHADOWVOLUME_BACK:
        return "BSSM_SHADOWVOLUME_BACK";
    case BSSM_SHADOWVOLUME_FRONT:
        return "BSSM_SHADOWVOLUME_FRONT";
    case BSSM_SHADOWVOLUME_WIRE:
        return "BSSM_SHADOWVOLUME_WIRE";
    case BSSM_RENDERNORMALS:
        return "BSSM_RENDERNORMALS";
    case BSSM_RENDERNORMALS_S:
        return "BSSM_RENDERNORMALS_S";
    case BSSM_RENDERNORMALS_FIRE:
        return "BSSM_RENDERNORMALS_FIRE";
    case BSSM_RENDERNORMALS_CLEAR:
        return "BSSM_RENDERNORMALS_CLEAR";
    case BSSM_RENDERNORMALS_CLEAR_S:
        return "BSSM_RENDERNORMALS_CLEAR_S";
    case BSSM_LOCALMAP:
        return "BSSM_LOCALMAP";
    case BSSM_LOCALMAP_S:
        return "BSSM_LOCALMAP_S";
    case BSSM_LOCALMAP_CLEAR:
        return "BSSM_LOCALMAP_CLEAR";
    }
    sprintf(acBuffer, "??? %d", passNo);
    return "???";
}

// Casts the shader held by an object to the default shader type.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007B8150 XB1.2.1 0x826CD170 PC1.2 0x007C6C50 PC1.1 0x00852960 PC1.0 0x00850780 XB1.0 ?.
NiD3DDefaultShader* GetDefaultShader(NiGeometry* apOwner)
{
    NiObject* pShader = (NiObject*)(NiShader*)apOwner->GetShader();
    if (pShader)
    {
        NiD3DShader* pD3DShader = pShader->IsKindOf(&NiD3DShader::ms_RTTI) ? (NiD3DShader*)pShader : 0;
        if (!pD3DShader)
            return (NiD3DDefaultShader*)pD3DShader;
        return (NiD3DDefaultShader*)NiObject::DynamicCast(&NiD3DDefaultShader::ms_RTTI, pShader);
    }
    return 0;
}

#ifdef XENON
// The Xbox reloads the shaders through a task run in place.
// Type location src: inferred.
// CLASS BSShaderManagerReloadTask. Name src: inferred
class BSShaderManagerReloadTask : public NiTask
{
public:
    // FUNCTION PC1.2.1 - XB1.2.1 0x826CBC50 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void DoTask()
    {
        for (int i = 0; i < 28; i++)
        {
            if (g_apShaderSDInfo[i] && g_apShaderSDInfo[i]->spShader.m_pObject)
            {
                NiObject* pShader = (NiObject*)g_apShaderSDInfo[i]->spShader.m_pObject;
                NiObject* pObject = pShader->IsKindOf(&NiD3DDefaultShader::ms_RTTI) ? pShader : 0;
                if (pObject)
                    ((BSShader*)pObject)->ReloadShaders();
            }
        }
        SetStatus(COMPLETED);
    }
};
#endif

// Reloads every default shader held in the slot table.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007B81A0 XB1.2.1 0x826CD1E0 PC1.2 0x007C6CA0 PC1.1 0x008529C0 PC1.0 0x008507E0 XB1.0 ?.
void ReloadAllShaders()
{
#ifdef XENON
    BSShaderManagerReloadTask kTask;
    kTask.DoTask();
#else
    for (int i = 0; i < 28; i++)
    {
        if (g_apShaderSDInfo[i] && g_apShaderSDInfo[i]->spShader.m_pObject)
        {
            NiObject* pShader = (NiObject*)g_apShaderSDInfo[i]->spShader.m_pObject;
            NiObject* pObject = pShader->IsKindOf(&NiD3DDefaultShader::ms_RTTI) ? pShader : 0;
            if (pObject)
                ((BSShader*)pObject)->ReloadShaders();
        }
    }
#endif
}

// Assigns shaders to an object tree by shader index and returns whether any changed.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007B7FC0 XB1.2.1 0x826CCF28 PC1.2 0x007C6AC0 PC1.1 0x008527E0 PC1.0 0x00850600 XB1.0 ?.
bool BSShaderManager::PrepareObjectRecurse(NiAVObject* apObject, SInt32 aiIndex, bool abFaceGenModel, bool abSkipPreCache, UInt32 auiValue)
{
    bool bResult = false;
    if (!BSShaderManager::eShaderLevel)
        return false;
    if (apObject)
    {
        if (apObject->IsGeometry())
        {
            NiGeometry* pGeometry = (NiGeometry*)apObject;
            NiProperty* pProperty = apObject->GetProperty(NiProperty::SHADE);
            NiShader* pShader = pGeometry->m_spShader.m_pObject;
            BSShaderProperty* pShaderProperty = !pProperty ? 0
                : (((BSShaderProperty*)pProperty)->GetShaderPropertyType() != (UInt32)-1 ? (BSShaderProperty*)pProperty : 0);
            NiShader* pKnown = !pShader ? 0 : (pShader->GetShaderType() != -1 ? pShader : 0);
            if (pShaderProperty && pShader)
            {
                bResult = pKnown->SetupGeometry(pGeometry);
                pShaderProperty->uiObjectType = auiValue;
                return bResult;
            }
            UInt32 uiIndex = aiIndex;
            if (aiIndex < 0 || aiIndex > 0x1C)
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("Object prepared with invalid shader index", 0);
                uiIndex = 1;
            }
            switch (aiIndex)
            {
            case 1:
                uiIndex = GetGeometryShaderType(pGeometry, abFaceGenModel, abSkipPreCache);
                break;
            }
            if (!uiIndex)
                return false;
            BSShaderManager::SDInfo* pEntry = BSShaderManager::GetSDInfo(uiIndex);
            if (!pEntry)
                return false;
            pGeometry->SetShader((NiShader*)(NiD3DShader*)pEntry->spShader);
            bResult = ((NiShader*)(NiD3DShader*)pEntry->spShader)->SetupGeometry(pGeometry);
            NiProperty* pNewProperty = apObject->GetProperty(NiProperty::SHADE);
            if (pNewProperty)
                ((BSShaderProperty*)pNewProperty)->uiObjectType = auiValue;
            return bResult;
        }
        if (apObject->IsNode())
        {
            bResult = false;
            NiNode* pNode = (NiNode*)apObject;
            for (UInt32 i = 0; i < pNode->GetArrayCount(); i++)
            {
                NiAVObject* pChild = pNode->GetAt(i);
                if (pChild)
                    bResult |= BSShaderManager::PrepareObjectRecurse(pChild, aiIndex, abFaceGenModel, abSkipPreCache, auiValue);
            }
        }
    }
    return bResult;
}

// ---- moved from Main.cpp: exe layout puts these in this TU ----
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B48E0 XB1.2.1 ? PC1.2 0x007C33E0 PC1.1 0x0084F3D0 PC1.0 0x0084D1D0 XB1.0 ?.
void BSShaderManager::RenderImageSpaceEffects(NiRenderer* apRenderer, BSRenderedTexture* apScreenBuffer, BSRenderedTexture* apDestinationBuffer)
{
    g_pkShutdownCubeMapCameraData->RenderEffects(apRenderer, apScreenBuffer, apDestinationBuffer);
}

// Builds the tangent space of a geometry from its extra data or its triangles.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B7710 XB1.2.1 0x826CC4F0 PC1.2 0x007C6210 PC1.1 0x00851ED0 PC1.0 0x0084FCF0 XB1.0 ?.
BSShaderPPLightingProperty::TangentSpaceData* BSShaderManager::CreateTangentSpaceSimple(NiGeometry* apGeom)
{
    bool bBillboard = false;
    const char* pcName = apGeom->GetName();
    if (pcName && !_strnicmp(pcName, "STBB", 4))
        bBillboard = true;
    BSShaderPPLightingProperty::TangentSpaceData* pData = new BSShaderPPLightingProperty::TangentSpaceData(true);
    if (bBillboard)
    {
        NiPoint3* pTangents = (NiPoint3*)FormHeap_Allocate(4 * sizeof(NiPoint3));
        NiPoint3* pBinormals = (NiPoint3*)FormHeap_Allocate(4 * sizeof(NiPoint3));
        memcpy(pTangents, g_akBillboardTangents, sizeof(g_akBillboardTangents));
        memcpy(pBinormals, g_akBillboardBinormals, sizeof(g_akBillboardBinormals));
        pData->pTangentExtraData = pTangents;
        pData->pBinormalExtraData = pBinormals;
        memcpy(apGeom->GetModelData()->GetNormals(), g_akBillboardNormals, sizeof(g_akBillboardNormals));
        return pData;
    }
    NiExtraData* pextradata = apGeom->GetExtraData("Tangent space (binormal & tangent vectors)");
    if (pextradata)
    {
        UInt32 uiVerts = apGeom->GetModelData()->GetVertexCount();
        // The extra data holds the binormals first, then the tangents.
        UInt32 uiSize;
        char* pcData;
        ((NiBinaryExtraData*)pextradata)->GetValue(uiSize, pcData);
        NiPoint3* pSource = (NiPoint3*)pcData;
        NiPoint3* pSourceB = pSource + uiVerts;
        pData->pTangentExtraData = new NiPoint3[uiVerts];
        pData->pBinormalExtraData = new NiPoint3[uiVerts];
        memcpy(pData->pTangentExtraData, pSourceB, uiVerts * sizeof(NiPoint3));
        memcpy(pData->pBinormalExtraData, pSource, uiVerts * sizeof(NiPoint3));
        apGeom->RemoveExtraData("Tangent space (binormal & tangent vectors)");
        return pData;
    }
    if (apGeom->GetName() && strncmp(apGeom->GetName(), "Block", 5))
        SendProgramFlowMessage("WARNING: Creating tangent space for non-land object named '%s'", apGeom->GetName());
    else if (!apGeom->GetName())
    {
        if (apGeom->GetParent())
            SendProgramFlowMessage("Creating tangent space for a nameless object, parent='%s'.", apGeom->GetParent()->GetName());
        else
            SendProgramFlowMessage("Creating tangent space for a nameless parentless object");
    }
    if (!apGeom->IsTriBasedGeom())
    {
        SendProgramFlowMessage("BSShaderManager::CreateTangentSpaceSimple(): Trying to create a tangent space for NiGeom that isn't triangle-based.  Aborted.");
        return 0;
    }
    NiTriBasedGeom* ptriGeom = apGeom->IsTriBasedGeom();
    UInt32 uiVerts = ptriGeom->GetVertexCount();
    UInt32 uiTris = ptriGeom->GetTriangleCount();
    NiPoint3* pkVertex = ptriGeom->GetVertices();
    NiPoint3* pkNormal = ptriGeom->GetNormals();
    NiPoint2* ptexuv = ptriGeom->GetTextures();
    bool bStrips = NiRTTI::IsKindOf(&NiTriStrips::ms_RTTI, (NiObject*)ptriGeom);
    UInt16* pusStrip = 0;
    if (bStrips)
        pusStrip = ((NiTriStripsData*)ptriGeom->GetModelData())->GetStripLists();
    if (!pkNormal)
    {
        SendProgramFlowMessage("BSShaderManager::CreateTangentSpaceSimple(): Trying to create a tangent space for a trigeom with no normals.  Aborted.");
        return 0;
    }
    NiPoint3* pAccum = new NiPoint3[uiVerts * 2];
    NiPoint3* pAccumB = pAccum + uiVerts;
    memset(pAccum, 0, uiVerts * 2 * sizeof(NiPoint3));
    NiPoint3* pTangents = new NiPoint3[uiVerts];
    NiPoint3* pBinormals = new NiPoint3[uiVerts];
    bool bFlip = false;
    for (UInt16 i = 0; i < uiTris; ++i)
    {
        UInt16 i0, i1, i2;
        if (bStrips)
        {
            i0 = pusStrip[i];
            i1 = pusStrip[i + 1];
            i2 = pusStrip[i + 2];
            if (bFlip)
            {
                UInt16 temp = i2;
                i2 = i0;
                i0 = temp;
            }
            bFlip = !bFlip;
        }
        else
        {
            ptriGeom->GetTriangleIndices(i, i0, i1, i2);
        }
        if (i0 == i1 || i1 == i2 || i0 == i2)
            continue;
        const NiPoint3& p0 = pkVertex[i0];
        const NiPoint3& p1 = pkVertex[i1];
        const NiPoint3& p2 = pkVertex[i2];
        double fX1 = p1.x - p0.x, fY1 = p1.y - p0.y, fZ1 = p1.z - p0.z;
        float fX2 = p2.x - p0.x, fY2 = p2.y - p0.y, fZ2 = p2.z - p0.z;
        float fS1 = ptexuv[i1].x - ptexuv[i0].x, fT1 = ptexuv[i1].y - ptexuv[i0].y;
        float fS2 = ptexuv[i2].x - ptexuv[i0].x, fT2 = ptexuv[i2].y - ptexuv[i0].y;
        float fDet = fS1 * fT2 - fS2 * fT1;
        float fR = 1.0f / fDet;
        NiPoint3 kT((fT2 * fX1 - fT1 * fX2) * fR, (fT2 * fY1 - fT1 * fY2) * fR, (fT2 * fZ1 - fT1 * fZ2) * fR);
        NiPoint3 kB((fS1 * fX2 - fS2 * fX1) * fR, (fS1 * fY2 - fS2 * fY1) * fR, (fS1 * fZ2 - fS2 * fZ1) * fR);
        pAccum[i0] += kT;
        pAccum[i1] += kT;
        pAccum[i2] += kT;
        pAccumB[i0] += kB;
        pAccumB[i1] += kB;
        pAccumB[i2] += kB;
    }
    for (UInt16 i = 0; i < uiVerts; ++i)
    {
        pTangents[i] = pAccum[i] - pkNormal[i] * (pkNormal[i] * pAccum[i]);
        pBinormals[i] = pkNormal[i].Cross(pTangents[i]);
        pTangents[i].Unitize();
        pBinormals[i].Unitize();
    }
    pData->pTangentExtraData = pTangents;
    pData->pBinormalExtraData = pBinormals;
    ::operator delete(pAccum);
    return pData;
}

// Sets a shader property value over a node tree.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007B7F00 XB1.2.1 0x826CCE18 PC1.2 0x007C6A00 PC1.1 0x00852730 PC1.0 0x00850550 XB1.0 ?.
void BSShaderManager::SetObjectTypeRecurse(NiAVObject* node, UInt32 arg)
{
    if (!node)
        return;
    if (node->IsGeometry())
    {
        BSShaderProperty* pProperty = (BSShaderProperty*)node->GetProperty(NiProperty::SHADE);
        NiShader* pShader = ((NiGeometry*)node)->GetShader();
        BSShaderProperty* pShaderProperty = !pProperty ? 0 : (pProperty->GetShaderPropertyType() != -1 ? pProperty : 0);
        if (pShader)
            pShader->GetShaderType();
        if (pShaderProperty && pShader)
            pShaderProperty->uiObjectType = arg;
    }
    else if (node->IsNode())
    {
        for (UInt32 i = 0; i < ((NiNode*)node)->GetArrayCount(); i++)
        {
            NiAVObject* pChild = ((NiNode*)node)->GetAt(i);
            if (pChild)
                BSShaderManager::SetObjectTypeRecurse(pChild, arg);
        }
    }
}

// Sets up an object with the object callback.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B8910 XB1.2.1 0x826CDD30 PC1.2 0x007C7480 PC1.1 0x008530E0 PC1.0 0x00850EF0 XB1.0 ?.
void BSShaderManager::SetObjectType(NiAVObject* apObject)
{
    if (apObject)
    {
        UInt32 uiResult = 0;
        if (BSShaderManager::pObjectTypeCallback)
            uiResult = BSShaderManager::pObjectTypeCallback(apObject);
        BSShaderManager::SetObjectTypeRecurse(apObject, uiResult);
    }
}

class NiTexture;
class Unk_007B7650Result;
class BSShaderAccumulator;
class NiTexture;
// GLOBAL PC1.2.1 0x00B42D70 XB1.2.1 ? PC1.2 0x00B9E8B0 PC1.1 0x00B68D10 PC1.0 0x00B4F058 XB1.0 ?. Name src: inferred
NiFile* (*g_pFileCreateCallback)(const char*, NiFile::OpenMode, UInt32);
// GLOBAL PC1.2.1 0x00B42E85 XB1.2.1 ? PC1.2 0x00B9E9C5 PC1.1 0x00B68E21 PC1.0 0x00B4F169 XB1.0 ?. Name src: inferred
bool g_bSeparateSpecularColor;

// GLOBAL PC1.2.1 0x00B42E86 XB1.2.1 ? PC1.2 0x00B9E9C6 PC1.1 0x00B68E22 PC1.0 0x00B4F16A XB1.0 ?. Name src: OR PDB
bool BSShaderManager::bLiteBrite;
// GLOBAL PC1.2.1 0x00B42E87 XB1.2.1 ? PC1.2 0x00B9E9C7 PC1.1 0x00B68E30 PC1.0 0x00B4F178 XB1.0 ?. Name src: inferred
bool g_bRenderSpecular;
// GLOBAL PC1.2.1 0x00B42E94 XB1.2.1 ? PC1.2 0x00B9E9D4 PC1.1 0x00B68E31 PC1.0 0x00B4F179 XB1.0 ?. Name src: inferred
bool g_bFirstPass;
// GLOBAL PC1.2.1 0x00B42E95 XB1.2.1 ? PC1.2 0x00B9E9D5 PC1.1 0x00B68E48 PC1.0 0x00B4F190 XB1.0 ?. Name src: inferred
bool g_bShaderRendering;

// GLOBAL PC1.2.1 0x00B42E97 XB1.2.1 0x82A873F3 PC1.2 0x00B9E9D7 PC1.1 0x00B68E55 PC1.0 0x00B4F19D XB1.0 ?. Name src: OR PDB
bool BSShaderManager::bOcclusionQuery;
#ifdef TES4_PTR64
bool BSShaderManager::bSunShadowPass;
#endif
// GLOBAL PC1.2.1 0x00B42EA5 XB1.2.1 ? PC1.2 0x00B9E9E5 PC1.1 0x00B68E64 PC1.0 0x00B4F1AC XB1.0 ?. Name src: OR PDB
bool BSShaderManager::b30Shaders;
// GLOBAL PC1.2.1 0x00B42EA6 XB1.2.1 ? PC1.2 0x00B9E9E6 PC1.1 0x00B68E65 PC1.0 0x00B4F1AD XB1.0 ?. Name src: FNV PDB
bool BSShaderManager::bReportBadTangentSpace;
// GLOBAL PC1.2.1 0x00B42EA7 XB1.2.1 ? PC1.2 0x00B9E9E7 PC1.1 0x00B68E66 PC1.0 0x00B4F1AE XB1.0 ?. Name src: inferred
bool g_bSeparateAmbientLight;
// GLOBAL PC1.2.1 0x00B42EB4 XB1.2.1 0x82A874C4 PC1.2 0x00B9E9F4 PC1.1 0x00B68E58 PC1.0 0x00B4F1A0 XB1.0 ?. Name src: FNV PDB
BSShaderManager::OBJECTTYPEFUNC BSShaderManager::pObjectTypeCallback;
// GLOBAL PC1.2.1 0x00B42EBC XB1.2.1 ? PC1.2 0x00B9E9FC PC1.1 0x00B68ED8 PC1.0 0x00B4F220 XB1.0 ?. Name src: inferred
class BSTexturePalette* g_pTexturePalette;
// GLOBAL PC1.2.1 0x00B42EC0 XB1.2.1 ? PC1.2 0x00B9EA00 PC1.1 0x00B68E68 PC1.0 0x00B4F1B0 XB1.0 ?. Name src: inferred
extern BSShaderManager::SDInfo* g_apShaderSDInfo[28];
// GLOBAL PC1.2.1 0x00B42F30 XB1.2.1 ? PC1.2 0x00B9EA70 PC1.1 0x00B68ED8 PC1.0 0x00B4F220 XB1.0 ?. Name src: inferred
UInt8 g_cSceneGraph;
// GLOBAL PC1.2.1 0x00B42F32 XB1.2.1 ? PC1.2 0x00B9EA72 PC1.1 0x00B68EDE PC1.0 0x00B4F226 XB1.0 ?. Name src: FNV PDB
bool BSShaderManager::bAllow20ShaderHair;
// GLOBAL PC1.2.1 0x00B42F33 XB1.2.1 ? PC1.2 0x00B9EA73 PC1.1 0x00B68EDF PC1.0 0x00B4F227 XB1.0 ?. Name src: inferred
bool g_bShaderManagerReset;
// GLOBAL PC1.2.1 0x00B42F34 XB1.2.1 ? PC1.2 0x00B9EA74 PC1.1 0x00B68EE0 PC1.0 0x00B4F228 XB1.0 ?. Name src: inferred
UInt32 g_uiShaderManagerCountA;
// GLOBAL PC1.2.1 0x00B42F38 XB1.2.1 ? PC1.2 0x00B9EA78 PC1.1 0x00B68EE4 PC1.0 0x00B4F22C XB1.0 ?. Name src: inferred
UInt32 g_uiShaderManagerCountB;
// GLOBAL PC1.2.1 0x00B42F3F XB1.2.1 ? PC1.2 0x00B9EA7F PC1.1 0x00B6901C PC1.0 0x00B4F364 XB1.0 ?. Name src: inferred
bool g_bShaderSupport;
// GLOBAL PC1.2.1 0x00B42F60 XB1.2.1 ? PC1.2 0x00B9EAA0 PC1.1 0x00B68F10 PC1.0 0x00B4F258 XB1.0 ?. Name src: inferred
UInt32 g_iSelfIllumCount;
// INIT PC1.2.1 0x00A10F80 XB1.2.1 ? PC1.2 0x00A04550 PC1.1 0x009EE060 PC1.0 0x009DC990 XB1.0 ?.
// DEST PC1.2.1 0x00A27370 XB1.2.1 ? PC1.2 0x00A26A10 PC1.1 0x009FADB0 PC1.0 0x009E9710 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B430D4 XB1.2.1 ? PC1.2 0x00B9EC14 PC1.1 0x00B69098 PC1.0 0x00B4F3E0 XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spAttenuationZ;
// INIT PC1.2.1 0x00A10F10 XB1.2.1 ? PC1.2 0x00A044E0 PC1.1 0x009EDFF0 PC1.0 0x009DC920 XB1.0 ?.
// DEST PC1.2.1 0x00A27220 XB1.2.1 ? PC1.2 0x00A268C0 PC1.1 0x009FAC60 PC1.0 0x009E95C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B430E0 XB1.2.1 ? PC1.2 0x00B9EC20 PC1.1 0x00B6907C PC1.0 0x00B4F3C4 XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spShaderBlackTexture;
// INIT PC1.2.1 0x00A10F30 XB1.2.1 ? PC1.2 0x00A04500 PC1.1 0x009EE010 PC1.0 0x009DC940 XB1.0 ?.
// DEST PC1.2.1 0x00A27280 XB1.2.1 ? PC1.2 0x00A26920 PC1.1 0x009FACC0 PC1.0 0x009E9620 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B430E4 XB1.2.1 ? PC1.2 0x00B9EC24 PC1.1 0x00B69094 PC1.0 0x00B4F3DC XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spCubeTargetB;
// INIT PC1.2.1 0x00A10EE0 XB1.2.1 ? PC1.2 0x00A044B0 PC1.1 0x009EDFC0 PC1.0 0x009DC8F0 XB1.0 ?.
// DEST PC1.2.1 0x00A27190 XB1.2.1 ? PC1.2 0x00A26830 PC1.1 0x009FABD0 PC1.0 0x009E9530 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B430EC XB1.2.1 ? PC1.2 0x00B9EC2C PC1.1 0x00B690B4 PC1.0 0x00B4F3FC XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spShaderNormalizationCubeMap;
// INIT PC1.2.1 0x00A10F60 XB1.2.1 ? PC1.2 0x00A04530 PC1.1 0x009EE040 PC1.0 0x009DC970 XB1.0 ?.
// DEST PC1.2.1 0x00A27310 XB1.2.1 ? PC1.2 0x00A269B0 PC1.1 0x009FAD50 PC1.0 0x009E96B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B430F8 XB1.2.1 ? PC1.2 0x00B9EC38 PC1.1 0x00B690B0 PC1.0 0x00B4F3F8 XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spLighting30TargetD;
// INIT PC1.2.1 0x00A10F20 XB1.2.1 ? PC1.2 0x00A044F0 PC1.1 0x009EE000 PC1.0 0x009DC930 XB1.0 ?.
// DEST PC1.2.1 0x00A27250 XB1.2.1 ? PC1.2 0x00A268F0 PC1.1 0x009FAC90 PC1.0 0x009E95F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43100 XB1.2.1 ? PC1.2 0x00B9EC40 PC1.1 0x00B690C4 PC1.0 0x00B4F40C XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spCubeTargetA;
// INIT PC1.2.1 0x00A10F40 XB1.2.1 ? PC1.2 0x00A04510 PC1.1 0x009EE020 PC1.0 0x009DC950 XB1.0 ?.
// DEST PC1.2.1 0x00A272B0 XB1.2.1 ? PC1.2 0x00A26950 PC1.1 0x009FACF0 PC1.0 0x009E9650 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4311C XB1.2.1 ? PC1.2 0x00B9EC5C PC1.1 0x00B690C0 PC1.0 0x00B4F408 XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spHideSecretTexture;
// INIT PC1.2.1 0x00A10F50 XB1.2.1 ? PC1.2 0x00A04520 PC1.1 0x009EE030 PC1.0 0x009DC960 XB1.0 ?.
// DEST PC1.2.1 0x00A272E0 XB1.2.1 ? PC1.2 0x00A26980 PC1.1 0x009FAD20 PC1.0 0x009E9680 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43120 XB1.2.1 ? PC1.2 0x00B9EC60 PC1.1 0x00B69084 PC1.0 0x00B4F3CC XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spShaderWhiteTexture;
// INIT PC1.2.1 0x00A10FA0 XB1.2.1 ? PC1.2 0x00A04570 PC1.1 0x009EE080 PC1.0 0x009DC9B0 XB1.0 ?.
// DEST PC1.2.1 0x00A273D0 XB1.2.1 ? PC1.2 0x00A26A70 PC1.1 0x009FAE10 PC1.0 0x009E9770 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43128 XB1.2.1 ? PC1.2 0x00B9EC68 PC1.1 0x00B690DC PC1.0 0x00B4F424 XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spLighting30TargetE;

#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: terrain noise texture
// INIT PC1.2.1 0x00A11030 XB1.2.1 ? PC1.2 0x00A04600 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A27520 XB1.2.1 ? PC1.2 0x00A26BC0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B430E8 XB1.2.1 ? PC1.2 0x00B9EC28 PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spShaderTerrainNoiseTexture;
#endif

// INIT PC1.2.1 0x00A11020 XB1.2.1 ? PC1.2 0x00A045F0 PC1.1 0x009EE100 PC1.0 0x009DCA30 XB1.0 ?.
// DEST PC1.2.1 0x00A274F0 XB1.2.1 ? PC1.2 0x00A26B90 PC1.1 0x009FAF30 PC1.0 0x009E9890 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B430FC XB1.2.1 ? PC1.2 0x00B9EC3C PC1.1 0x00B690BC PC1.0 0x00B4F404 XB1.0 ?. Name src: inferred
NiPointer<BSShaderAccumulator> g_spShaderAccumulator;

// INIT PC1.2.1 0x00A11010 XB1.2.1 ? PC1.2 0x00A045E0 PC1.1 0x009EE0F0 PC1.0 0x009DCA20 XB1.0 ?.
// DEST PC1.2.1 0x00A274C0 XB1.2.1 ? PC1.2 0x00A26B60 PC1.1 0x009FAF00 PC1.0 0x009E9860 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4310C XB1.2.1 0x82A877A0 PC1.2 0x00B9EC4C PC1.1 0x00B69080 PC1.0 0x00B4F3C8 XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spCanopyShadowMaskTexture;

// INIT PC1.2.1 0x00A11000 XB1.2.1 ? PC1.2 0x00A045D0 PC1.1 0x009EE0E0 PC1.0 0x009DCA10 XB1.0 ?.
// DEST PC1.2.1 0x00A27490 XB1.2.1 ? PC1.2 0x00A26B30 PC1.1 0x009FAED0 PC1.0 0x009E9830 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43108 XB1.2.1 ? PC1.2 0x00B9EC48 PC1.1 0x00B690CC PC1.0 0x00B4F414 XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spCanopyShadowTexture;

// INIT PC1.2.1 0x00A10FE0 XB1.2.1 ? PC1.2 0x00A045B0 PC1.1 0x009EE0C0 PC1.0 0x009DC9F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B430CC XB1.2.1 ? PC1.2 0x00B9EC0C PC1.1 0x00B69088 PC1.0 0x00B4F3D0 XB1.0 ?. Name src: FNV PDB
NiPoint2 BSShaderManager::WindDirection = NiPoint2::UNIT_Y;

// INIT PC1.2.1 0x00A10FD0 XB1.2.1 ? PC1.2 0x00A045A0 PC1.1 0x009EE0B0 PC1.0 0x009DC9E0 XB1.0 ?.
// DEST PC1.2.1 0x00A27460 XB1.2.1 ? PC1.2 0x00A26B00 PC1.1 0x009FAEA0 PC1.0 0x009E9800 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43124 XB1.2.1 ? PC1.2 0x00B9EC64 PC1.1 0x00B690E0 PC1.0 0x00B4F428 XB1.0 ?. Name src: inferred
NiPointer<NiCamera> g_spShadowSceneCamera;

// INIT PC1.2.1 0x00A10FC0 XB1.2.1 ? PC1.2 0x00A04590 PC1.1 0x009EE0A0 PC1.0 0x009DC9D0 XB1.0 ?.
// DEST PC1.2.1 0x00A27430 XB1.2.1 ? PC1.2 0x00A26AD0 PC1.1 0x009FAE70 PC1.0 0x009E97D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B430F4 XB1.2.1 ? PC1.2 0x00B9EC34 PC1.1 0x00B690AC PC1.0 0x00B4F3F4 XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spShaderReflectionMap;

// INIT PC1.2.1 0x00A10FB0 XB1.2.1 ? PC1.2 0x00A04580 PC1.1 0x009EE090 PC1.0 0x009DC9C0 XB1.0 ?.
// DEST PC1.2.1 0x00A27400 XB1.2.1 ? PC1.2 0x00A26AA0 PC1.1 0x009FAE40 PC1.0 0x009E97A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43114 XB1.2.1 ? PC1.2 0x00B9EC54 PC1.1 0x00B690D4 PC1.0 0x00B4F41C XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spShaderEyeReflectionMap;

// INIT PC1.2.1 0x00A10F90 XB1.2.1 ? PC1.2 0x00A04560 PC1.1 0x009EE070 PC1.0 0x009DC9A0 XB1.0 ?.
// DEST PC1.2.1 0x00A273A0 XB1.2.1 ? PC1.2 0x00A26A40 PC1.1 0x009FADE0 PC1.0 0x009E9740 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43118 XB1.2.1 ? PC1.2 0x00B9EC58 PC1.1 0x00B690D0 PC1.0 0x00B4F418 XB1.0 ?. Name src: inferred
NiPointer<NiRefObject> g_spShadowOverlay;

// INIT PC1.2.1 0x00A10F70 XB1.2.1 ? PC1.2 0x00A04540 PC1.1 0x009EE050 PC1.0 0x009DC980 XB1.0 ?.
// DEST PC1.2.1 0x00A27340 XB1.2.1 ? PC1.2 0x00A269E0 PC1.1 0x009FAD80 PC1.0 0x009E96E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43110 XB1.2.1 0x82A87778 PC1.2 0x00B9EC50 PC1.1 0x00B690D8 PC1.0 0x00B4F420 XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spAttenuationXY;

// INIT PC1.2.1 0x00A10F00 XB1.2.1 ? PC1.2 0x00A044D0 PC1.1 0x009EDFE0 PC1.0 0x009DC910 XB1.0 ?.
// DEST PC1.2.1 0x00A271F0 XB1.2.1 ? PC1.2 0x00A26890 PC1.1 0x009FAC30 PC1.0 0x009E9590 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B430F0 XB1.2.1 ? PC1.2 0x00B9EC30 PC1.1 0x00B690B8 PC1.0 0x00B4F400 XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spShaderGreyTexture;

// INIT PC1.2.1 0x00A10EF0 XB1.2.1 ? PC1.2 0x00A044C0 PC1.1 0x009EDFD0 PC1.0 0x009DC900 XB1.0 ?.
// DEST PC1.2.1 0x00A271C0 XB1.2.1 ? PC1.2 0x00A26860 PC1.1 0x009FAC00 PC1.0 0x009E9560 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B430DC XB1.2.1 ? PC1.2 0x00B9EC1C PC1.1 0x00B69090 PC1.0 0x00B4F3D8 XB1.0 ?. Name src: inferred
NiPointer<NiTexture> g_spShaderFlatNormalTexture;

// INIT PC1.2.1 0x00A10EB0 XB1.2.1 ? PC1.2 0x00A04480 PC1.1 0x009EDF90 PC1.0 0x009DC8C0 XB1.0 ?.
// DEST PC1.2.1 0x00A27150 XB1.2.1 ? PC1.2 0x00A267F0 PC1.1 0x009FAB90 PC1.0 0x009E94F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B430D8 XB1.2.1 ? PC1.2 0x00B9EC18 PC1.1 0x00B69078 PC1.0 0x00B4F3C0 XB1.0 ?. Name src: FNV PDB
BSShaderManager BSShaderManager::Instance;

// GLOBAL PC1.2.1 0x00B42F54 XB1.2.1 ? PC1.2 0x00B9EA94 PC1.1 0x00B68F04 PC1.0 0x00B4F24C XB1.0 ?. Name src: inferred
static ShadowSceneNode* g_apShadowSceneNodes[3];
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007B4270 XB1.2.1 0x826C8588 PC1.2 0x007C2D70 PC1.1 0x0084ED70 PC1.0 0x0084CB60 XB1.0 ?.
void BSShaderAccumulator::SetShadowSceneNode(UInt32 auiIndex, void* apNode)
{
    g_apShadowSceneNodes[auiIndex] = (ShadowSceneNode*)apNode;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x007B4280 XB1.2.1 ? PC1.2 0x007C2D80 PC1.1 0x0084ED80 PC1.0 0x0084CB70 XB1.0 ?.
ShadowSceneNode* BSShaderManager::GetShadowSceneNode(SInt32 aiIndex)
{
    return g_apShadowSceneNodes[aiIndex];
}
