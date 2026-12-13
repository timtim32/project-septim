// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/LipSyncBackgroundManager.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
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
#include "Oblivion/AI/LipSyncBackgroundManager.h"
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
#include "TESShared/LipSynchAnim.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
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
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuestTarget.h"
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
#include <windows.h>
#include <xmmintrin.h>

// FUNCTION PC1.2.1 0x006429C0 XB1.2.1 ? PC1.2 0x00642880 PC1.1 0x0062FBF0 PC1.0 0x0062FE30 XB1.0 ?.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0062FC10 PC1.0 0x0062FE50 XB1.0 ?.
#endif


#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// FUNCTION PC1.2.1 0x00642FB0 XB1.2.1 ? PC1.2 0x00642BD0 PC1.1 - PC1.0 - XB1.0 -.
LockFreeMap<Actor*, NiPointer<LipTask> >::~LockFreeMap()
{
    RemoveAll(true);
    operator delete((void*)pBuckets);
    delete pReferencedNodes;
}

typedef LockFreeMap<Actor*, NiPointer<LipTask> > LipMap;

// FUNCTION PC1.2.1 0x00643230 XB1.2.1 0x823E4DF8 PC1.2 0x00642E40 PC1.1 - PC1.0 - XB1.0 -.
LipSyncBackgroundManager::~LipSyncBackgroundManager()
{
    LockFreeMap<Actor*, NiPointer<LipTask> >::LockFreeMapIterator iterator;
    do
    {
        Actor* pKey = 0;
        NiPointer<LipTask> sptask = 0;
        if (LipMap.GetNext(iterator, pKey, sptask, true))
        {
            LipTask* pTask = sptask;
            RemoveTask(pKey);
            ((IOManager*)pIOManager)->CancelTask(pTask);
        }
    } while (!(iterator.cFlags & 2));
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// FUNCTION PC1.2.1 0x006428F0 XB1.2.1 ? PC1.2 0x006427B0 PC1.1 - PC1.0 - XB1.0 -.
LipTask::LipTask(LipSyncBackgroundManager* apOwner, Actor* apActor, const char* apFileName)
    : QueuedFileEntry(IO_TASK_PRIORITY_CRITICAL)
{
    pActor = apActor;
    pOwner = apOwner;
    pLipSynicAnim = 0;
    SetFileName(apFileName);
    LookupFileEntry(ARCHIVE_TYPE_INDEX_VOICES, false);
}
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: inferred.
// FOLDED: byte-identical to SkyTextureManager::~SkyTextureManager and shares PC1.0 0x0062FC50 (ICF).
LipSyncBackgroundManager::~LipSyncBackgroundManager()
{
    for (BSSimpleList<LipTask*>* pNode = &TaskList; pNode; pNode = pNode->GetNext())
    {
        if (pNode->GetItem())
            delete pNode->GetItem();
    }
    TaskList.RemoveAll();
}
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x00642970 XB1.2.1 0x823E4C70 PC1.2 0x00642830 PC1.1 0x0062FA00 PC1.0 0x0062FC30 XB1.0 ?.
void LipTask::Run()
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (kFileName.String())
        pLipSynicAnim = LipSynchAnim::LoadFromFile(kFileName);
#else
    BSFile* pfile = GetFile(ARCHIVE_TYPE_INDEX_VOICES, ARCHIVE_TYPE_VOICES);
    pLipSynicAnim = LipSynchAnim::LoadFromFile(pfile);
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006429E0 XB1.2.1 0x823E4CE0 PC1.2 0x006428A0 PC1.1 0x0062F9A0 PC1.0 0x0062FBD0 XB1.0 ?.
void LipTask::Finish()
{
    if (pActor->GetCurrentAIProcess())
    {
        pActor->GetCurrentAIProcess()->SetLipAnim((LipSynchAnim*)pLipSynicAnim);
        pActor->GetCurrentAIProcess()->SetWaitingforLipFile(0);
        if (!pLipSynicAnim)
            pActor->GetCurrentAIProcess()->SetLipFileFailed(1);
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    pOwner->LipMap.RemoveAt(pActor);
#else
    if (pCallback)
        pCallback(pLipSynicAnim);
#endif
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00642A40 XB1.2.1 0x823E4D88 PC1.2 0x00642900 PC1.1 - PC1.0 - XB1.0 -.
void LipTask::Cancel(bool abFinished)
{
    QueuedFile::Cancel(abFinished);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (!abFinished)
        pOwner->LipMap.RemoveAt(pActor);
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00642990 XB1.2.1 0x823E4DE8 PC1.2 0x00642850 PC1.1 - PC1.0 - XB1.0 -.
bool LipTask::GetDescription(char* apDescription)
{
    return QueuedFileEntry::GetDescription(apDescription, "liptask");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006429B0 XB1.2.1 ? PC1.2 0x00642870 PC1.1 - PC1.0 - XB1.0 -.
UInt8 LipTask::GetFileIndex()
{
    return 3;
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00642A70 XB1.2.1 0x823E4EE8 PC1.2 0x00642930 PC1.1 - PC1.0 - XB1.0 -.
void LipSyncBackgroundManager::BuildLipSynicFile(Actor* apActor, const char* apFilename)
{
    LipTask* pnewtask = new LipTask(this, apActor, apFilename);
    LipMap.SetAt(apActor, pnewtask, false);
    apActor->GetCurrentAIProcess()->SetLipFileFailed(0);
    ((IOManager*)pIOManager)->AddTask((BSTask<__int64>*)pnewtask);
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00642B40 XB1.2.1 0x823E5038 PC1.2 0x00642B20 PC1.1 0x0062FA70 PC1.0 0x0062FCB0 XB1.0 -.
void LipSyncBackgroundManager::CancelLipFile(Actor* apActor)
{
    NiPointer<LipTask> sptask;
    if (LipMap.GetAt(apActor, sptask))
    {
        RemoveTask(apActor);
        ((IOManager*)pIOManager)->CancelTask(sptask);
    }
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: FNV PDB. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x004BD140 XB1.2.1 0x8214C200 PC1.2 F0x004BCE60 PC1.1 - PC1.0 - XB1.0 -.
Actor* LockFreeMap<Actor*,NiPointer<LipTask> >::CopyKey(Actor* aKey)
{
    return aKey;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x00438A20 XB1.2.1 0x822B7F30 PC1.2 F0x00438810 PC1.1 - PC1.0 - XB1.0 -.
void LockFreeMap<Actor*,NiPointer<LipTask> >::DecrementCount()
{
    InterlockedDecrement((volatile LONG*)&iCount);
}

// Name src: FNV PDB. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 - PC1.0 - XB1.0 -.
void LockFreeMap<Actor*,NiPointer<LipTask> >::DeleteKey(Actor* aKey)
{
}

// Name src: FNV PDB. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E3E0 XB1.2.1 0x821584C0 PC1.2 F0x0043E730 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<Actor*,NiPointer<LipTask> >::GetAt(Actor* aKey, NiPointer<LipTask>& arData)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::GetAt(reinterpret_cast<TESObjectREFR*>(aKey), reinterpret_cast<NiPointer<QueuedReference>&>(arData));
}

// Name src: FNV PDB. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00438C10 XB1.2.1 0x82158A68 PC1.2 F0x00438C60 PC1.1 - PC1.0 - XB1.0 -.
unsigned int LockFreeMap<Actor*,NiPointer<LipTask> >::GetBucketForKey(Actor* aKey)
{
#ifdef VIBLIVION
    return (UInt32)((uintptr_t)aKey % iNumBuckets);
#else
    return (UInt32)(uintptr_t)aKey % iNumBuckets;
#endif
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x004324C0 XB1.2.1 0x82157F08 PC1.2 F0x004BCE70 PC1.1 - PC1.0 - XB1.0 -.
void LockFreeMap<Actor*,NiPointer<LipTask> >::IncrementCount()
{
    InterlockedIncrement((volatile LONG*)&iCount);
}

// Name src: FNV PDB. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00642FF0 XB1.2.1 0x82158148 PC1.2 F0x00438AA0 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<Actor*,NiPointer<LipTask> >::IsKeyGreaterOrEqual(Actor* aKey1, Actor* aKey2)
{
#ifdef VIBLIVION
    return aKey1 >= aKey2;
#else
    return (UInt32)(uintptr_t)aKey1 >= (UInt32)(uintptr_t)aKey2;
#endif
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x0043D630 XB1.2.1 0x82157EA0 PC1.2 F0x0043D790 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<Actor*,NiPointer<LipTask> >::Remove(unsigned int aiBucket, NiPointer<LipTask> aValue)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::Remove(aiBucket, reinterpret_cast<NiPointer<QueuedReference>&>(aValue));
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x00438C20 XB1.2.1 0x82158160 PC1.2 F0x00432330 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<Actor*,NiPointer<LipTask> >::Remove(NiPointer<LipTask> aValue)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::Remove(reinterpret_cast<NiPointer<QueuedReference>&>(aValue));
}

// Name src: FNV PDB. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x004BDBD0 XB1.2.1 ? PC1.2 0x004BE710 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<Actor*,NiPointer<LipTask> >::RemoveAt(Actor* aKey)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::RemoveAt(reinterpret_cast<TESObjectREFR*>(aKey));
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x00643180 XB1.2.1 0x823E5150 PC1.2 F0x00642D90 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<Actor*,NiPointer<LipTask> >::SetAt(unsigned int auiThread, Actor* aKey, NiPointer<LipTask> aValue, bool abReplace)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::SetAt(auiThread, reinterpret_cast<TESObjectREFR*>(aKey), reinterpret_cast<NiPointer<QueuedReference>&>(aValue), abReplace);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x0043E430 XB1.2.1 0x82158428 PC1.2 F0x0043E680 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<Actor*,NiPointer<LipTask> >::SetAt(Actor* aKey, NiPointer<LipTask> aValue, bool abReplace)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::SetAt(reinterpret_cast<TESObjectREFR*>(aKey), reinterpret_cast<NiPointer<QueuedReference>&>(aValue), abReplace);
}


// Name src: FNV PDB. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00763E80 XB1.2.1 0x825E2850 PC1.2 F0x008F8640 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<Actor*,NiPointer<LipTask> >::IsKeyEqual(Actor* aKey1, Actor* aKey2)
{
    return aKey1 == aKey2;
}
#endif


// Drops the queued task of an actor.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
void LipSyncBackgroundManager::RemoveTask(Actor* apActor)
{
    LipMap.RemoveAt(apActor);
}
#endif

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0062FAC0 PC1.0 0x0062FD00 XB1.0 ?.
LipTask::LipTask(Actor* apActor, const char* apFileName, void (*apCallback)(LipSynchAnim* apAnim))
{
    pActor = apActor;
    kFileName.Set(apFileName, 0);
    pCallback = apCallback;
    pLipSynicAnim = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x0062FA70 PC1.0 F0x0062FCB0 XB1.0 ?.
void LipSyncBackgroundManager::CancelLipFile(Actor* apActor)
{
    for (BSSimpleList<LipTask*>* pNode = &TaskList; pNode; pNode = pNode->m_pkNext)
    {
        if (!pNode->m_item)
            return;
        LipTask* sptask = TaskList.m_item;
        if (sptask->pActor == apActor)
        {
            sptask->WaitAndComplete();
            delete sptask;
            pNode->Remove(sptask);
            return;
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0062FB60 PC1.0 0x0062FDA0 XB1.0 ?.
void LipSyncBackgroundManager::BuildLipSynicFile(Actor* apActor, const char* apFilename, LipSynchAnim* apLipAnim)
{
    LipTask* pnewtask = new LipTask(apActor, apFilename, (void (*)(LipSynchAnim*))apLipAnim);
    TaskList.Append(pnewtask);
    BackgroundTaskManager::Get()->AddTask(pnewtask);
    apActor->GetCurrentAIProcess()->SetLipFileFailed(0);
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00642FF0 XB1.2.1 0x82158148 PC1.2 F0x00438AA0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<AnimIdle*,NiPointer<QueuedAnimIdle> >::IsKeyGreaterOrEqual(AnimIdle* aKey1, AnimIdle* aKey2)
{
    return aKey1 >= aKey2;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00642FF0 XB1.2.1 0x82158148 PC1.2 F0x00438AA0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,BSTreeNode*>::IsKeyGreaterOrEqual(TESObjectREFR* aKey1, TESObjectREFR* aKey2)
{
    return aKey1 >= aKey2;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00642FF0 XB1.2.1 0x82158148 PC1.2 F0x00438AA0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,NiPointer<QueuedHelmet> >::IsKeyGreaterOrEqual(TESObjectREFR* aKey1, TESObjectREFR* aKey2)
{
    return aKey1 >= aKey2;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00642FF0 XB1.2.1 0x82158148 PC1.2 F0x00438AA0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<const char*,KFModel*>::IsKeyGreaterOrEqual(const char* aKey1, const char* aKey2)
{
    return aKey1 >= aKey2;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00642FF0 XB1.2.1 0x82158148 PC1.2 F0x00438AA0 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<const char*,Model*>::IsKeyGreaterOrEqual(const char* aKey1, const char* aKey2)
{
    return aKey1 >= aKey2;
}
