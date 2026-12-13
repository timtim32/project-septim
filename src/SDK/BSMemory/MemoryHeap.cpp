// File src: FNV PDB (d:/_fallout3/platforms/common/code/bscore/memoryheap.cpp).
#include "OblivionVersion.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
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
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/BSMemory/MemoryPool.h"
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
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Renderer.h"
#include "Oblivion/Misc/Main.h"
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

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401F00 XB1.2.1 ? PC1.2 0x00401F10 PC1.1 0x00401FA0 PC1.0 0x00401EA0 XB1.0 ?.
void* FormHeap_Allocate(size_t size)
{
    return g_formHeap.Allocate(size, 1);
}

#ifndef _WIN32
// ELF exports these to shared libraries, whose static initialisers run before g_formHeap is built: plain malloc
// and free until its vtable is set. Free hands blocks it does not own to free() later on.
static inline bool FormHeapReady() { return *(void* const*)&g_formHeap != 0; }
#define FORM_HEAP_OR(expr) if (!FormHeapReady()) return expr
#else
#define FORM_HEAP_OR(expr)
#endif

// Name src: EXE. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00401F00 XB1.2.1 ? PC1.2 F0x00401F10 PC1.1 F0x00401FA0 PC1.0 F0x00401EA0 XB1.0 ?.
void* operator new(size_t Size)
{
    FORM_HEAP_OR(malloc(Size));
    return g_formHeap.Allocate(Size, 1);
}

// Name src: EXE. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00401F00 XB1.2.1 ? PC1.2 F0x00401F10 PC1.1 F0x00401FA0 PC1.0 F0x00401EA0 XB1.0 ?.
void* operator new[](size_t Size)
{
    FORM_HEAP_OR(malloc(Size));
    return g_formHeap.Allocate(Size, 1);
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00401F20 XB1.2.1 ? PC1.2 F0x00401F30 PC1.1 F0x00401FC0 PC1.0 F0x00401EC0 XB1.0 ?.
void FormHeap_Free(void* ptr)
{
    if (ptr)
        g_formHeap.Free(ptr);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00401F20 XB1.2.1 ? PC1.2 0x00401F30 PC1.1 0x00401FC0 PC1.0 0x00401EC0 XB1.0 ?.
void operator delete(void* Ptr) throw()
{
    FORM_HEAP_OR(free(Ptr));
    if (Ptr)
        g_formHeap.Free(Ptr);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00401F20 XB1.2.1 ? PC1.2 F0x00401F30 PC1.1 F0x00401FC0 PC1.0 F0x00401EC0 XB1.0 ?.
void operator delete[](void* Ptr) throw()
{
    FORM_HEAP_OR(free(Ptr));
    if (Ptr)
        g_formHeap.Free(Ptr);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401E20 XB1.2.1 ? PC1.2 0x00401E30 PC1.1 0x00401EB0 PC1.0 0x00401DB0 XB1.0 ?.
void* MemoryHeap::AllocateMemory(size_t size, bool abRetry)
{
    return Allocate(size, abRetry);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401E40 XB1.2.1 0x82110FB8 PC1.2 0x00401E50 PC1.1 0x00401ED0 PC1.0 0x00401DD0 XB1.0 ?.
void MemoryHeap::FreeIfNotNull(void* ptr)
{
    if (ptr)
        Free(ptr);
}


// Allocation callback, invoked as (1, size, 0) after each tracked allocation.
// GLOBAL PC1.2.1 0x00B02184 XB1.2.1 ? PC1.2 0x00B02184 PC1.1 0x00AC4024 PC1.0 0x00AAEAA4 XB1.0 ?. Name src: inferred
MemoryHeapCallback g_memoryHeapCallback;

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401540 XB1.2.1 0x82110F50 PC1.2 0x00401550 PC1.1 0x00401580 PC1.0 0x00401430 XB1.0 ?.
void MemoryHeap::UpdateAllocStats(UInt32 size)
{
    iAllocatedSize += size;
    if (size > 0)
    {
        iAllocCount++;
        if (iAllocatedSize > iPeakSize)
            iPeakSize = iAllocatedSize;
#ifdef XENON  // Xbox keeps the callback in the form heap
        if (g_formHeap.pfnCallback)
            ((MemoryHeapCallback)g_formHeap.pfnCallback)(1, size, 0);
#elif OBLIVION_VERSION >= OBLIVION_1_2_0214
        if (g_memoryHeapCallback)
            g_memoryHeapCallback(1, size, 0);
#else
        if (pfnCallback)
            ((MemoryHeapCallback)pfnCallback)(1, size, 0);
#endif
    }
    else
        iAllocCount--;
}

// GLOBAL PC1.2.1 0x00B32B08 XB1.2.1 ? PC1.2 0x00B32B08 PC1.1 0x00000010 PC1.0 0x00000010 XB1.0 ?. Name src: inferred
UInt32 g_uiMemoryProblemSize;
// GLOBAL PC1.2.1 0x00B32B04 XB1.2.1 0x82AF10F4 PC1.2 0x00B32B04 PC1.1 0x0000016C PC1.0 0x0000016C XB1.0 ?. Name src: inferred
UInt32 g_uiMemoryProblemResult;
// GLOBAL PC1.2.1 0x00B32B00 XB1.2.1 0x82AF10F0 PC1.2 0x00B32B00 PC1.1 0x00000169 PC1.0 0x00000169 XB1.0 ?. Name src: inferred
UInt8 g_bInMemoryProblem;
// INIT PC1.2.1 0x009D7E90 XB1.2.1 ? PC1.2 0x009D7BB0 PC1.1 0x00998870 PC1.0 0x00998430 XB1.0 ?.
// DEST PC1.2.1 0x00A163F0 XB1.2.1 ? PC1.2 0x00A16110 PC1.1 0x009EEFB0 PC1.0 0x009DD960 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B32C00 XB1.2.1 0x82AF1780 PC1.2 0x00B32C00 PC1.1 0x00AE9F80 PC1.0 0x00AD4880 XB1.0 ?. Name src: inferred
BSCriticalSection g_kMemoryProblemLock;

typedef UInt32 (*MemoryProblemCallback)(UInt32 auiType, UInt32 auiSize, UInt32 auiLastPass);

// Name src: EXE.
// FUNCTION PC1.2.1 0x004014A0 XB1.2.1 0x82110D40 PC1.2 0x004014B0 PC1.1 0x004014A0 PC1.0 0x00401340 XB1.0 ?.
bool MemoryHeap::MemoryProblem(UInt32 size)
{
    g_uiMemoryProblemSize = size;
    UInt32 mainThreadID = appMain->GetThread();
    bool mainThread = mainThreadID == GetCurrentThreadId();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (!g_uiMemoryProblemResult)
        g_bFirstMemoryProblem = 1;
#else
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    if (!uiProblemResult)
        bFirstMemoryProblem = 1;
#endif
#endif
    bool result = false;
    if (mainThread || Renderer::QCanResume())
        result = SetDeviceThreadMode(3);
    g_kMemoryProblemLock.Enter("MemoryHeap::MemoryProblem");
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    g_bInMemoryProblem = 1;
#ifdef XENON  // Xbox keeps the callback in the form heap
    if (g_formHeap.pfnCallback)
        g_uiMemoryProblemResult = ((MemoryProblemCallback)g_formHeap.pfnCallback)(0, size, g_uiMemoryProblemResult);
#else
    if (g_memoryHeapCallback)
        g_uiMemoryProblemResult = ((MemoryProblemCallback)g_memoryHeapCallback)(0, size, g_uiMemoryProblemResult);
#endif
    else
        g_uiMemoryProblemResult = 0;
#else
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    bInMemoryProblem = 1;
#endif
    if (pfnCallback)
        uiProblemResult = ((MemoryProblemCallback)pfnCallback)(0, size, uiProblemResult);
    else
        uiProblemResult = 0;
#endif
    return result;
}

// Lock for the pool table.
// INIT PC1.2.1 0x009D7E70 XB1.2.1 ? PC1.2 0x009D7B90 PC1.1 0x00998850 PC1.0 0x00998410 XB1.0 ?.
// DEST PC1.2.1 0x00A163E0 XB1.2.1 ? PC1.2 0x00A16100 PC1.1 0x009EEFA0 PC1.0 0x009DD950 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B32B80 XB1.2.1 0x82AF1700 PC1.2 0x00B32B80 PC1.1 0x00AEA080 PC1.0 0x00AD4980 XB1.0 ?. Name src: inferred
BSCriticalSection g_kHeapLock;

// All pools, by size class.
// GLOBAL PC1.2.1 0x00B33080 XB1.2.1 ? PC1.2 0x00B33080 PC1.1 0x00AEA168 PC1.0 0x00AD4A10 XB1.0 ?. Name src: FNV PDB
MemoryPool* MemoryPool::pMemoryPoolsBySize[0x81];

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401F40 XB1.2.1 0x82111748 PC1.2 0x00401F50 PC1.1 0x00401FE0 PC1.0 0x00401F60 XB1.0 ?.
void MemoryHeap::CreatePool(UInt32 blockSize, UInt32 poolSize, const char* name)
{
#ifdef VIBLIVION
    if (bNoPools)
        return;   // a failed pool's destructor frees its never-set page table
#endif
    if (blockSize >= 8)
    {
        UInt32 align = iDefaultAlignment;
        if (blockSize & (align - 1))
            blockSize = (blockSize + align) & ~(align - 1);
        MemoryPool* pool = new MemoryPool(blockSize, poolSize, name);
        if (!pool->pHeap)
        {
            pool->~MemoryPool();
            g_formHeap.Free(pool);
        }
    }
}

// Clears the pool table.

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401210 XB1.2.1 ? PC1.2 0x00401210 PC1.1 0x00401630 PC1.0 0x004014E0 XB1.0 ?.
UInt32 MemoryHeap::GetAvailablePhysicalMemory()
{
    MEMORYSTATUS kStatus;
    GlobalMemoryStatus(&kStatus);
    return kStatus.dwAvailPhys;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401260 XB1.2.1 0x821102D0 PC1.2 0x00401270 PC1.1 0x00401210 PC1.0 0x004010B0 XB1.0 ?.
void MemoryHeap::InitHeap(size_t size, bool abNoPools)
{
#ifdef VIBLIVION
    // Block heap and pools assume 32-bit addresses (28-bit sizes, pool table by address >> 24). Leave the heap
    // empty: with uiHeapSize == 0 every call falls through to the 16-byte aligned CRT heap.
    memset(&iDefaultAlignment, 0, (char*)&bDeleted + 1 - (char*)&iDefaultAlignment);
    iDefaultAlignment = 16;
    MinFreeBlockSize = 0x10;
    bNoPools = 1;
    return;
#endif
    bDeleted = 0;
    MEMORYSTATUS status;
    GlobalMemoryStatus(&status);
    uiStartupUsedPhys = status.dwTotalPhys - status.dwAvailPhys;
    iDefaultAlignment = 4;
    pfnCallback = 0;
    MinFreeBlockSize = 0x10;
    pBlockPageList = 0;
    uiReserved58 = 0;
#ifdef VIBLIVION
    // One contiguous 768 MB reservation can fail around system DLLs (retail silently exit(0)s): retry top-down,
    // then smaller, and log to MemoryHeap.log.
    pMemHeap = (uintptr_t)DoHeapAllocation(size);
    if (!pMemHeap)
    {
        DWORD ierr = GetLastError();
        size_t itry = size;
        pMemHeap = (uintptr_t)VirtualAlloc(0, itry, MEM_COMMIT | MEM_RESERVE | MEM_TOP_DOWN, PAGE_READWRITE);
        while (!pMemHeap && itry > (256u << 20))
        {
            itry -= 128u << 20;
            pMemHeap = (uintptr_t)VirtualAlloc(0, itry, MEM_COMMIT | MEM_RESERVE | MEM_TOP_DOWN, PAGE_READWRITE);
        }
        FILE* plog = fopen("MemoryHeap.log", "a");
        if (plog)
        {
            fprintf(plog, "heap: %u MB reservation failed (error %lu); got %u MB\n", (unsigned)(size >> 20), (unsigned long)ierr,
                pMemHeap ? (unsigned)(itry >> 20) : 0u);
            fclose(plog);
        }
        size = itry;
    }
    uiHeapSize = size;
    if (!pMemHeap)
        exit(0);
#else
    uiHeapSize = size;
    pMemHeap = (uintptr_t)DoHeapAllocation(size);
    if (!pMemHeap)
        exit(0);
#endif
    iNumSmallFreeLists = 0x400;
    pSmallFreeList = (FreeHeapBlockList*)DoInternalAllocation(0x2000);
    pLastSmallList = &pSmallFreeList[iNumSmallFreeLists - 1];
    pSubBuckets = (HeapFreeSubBucket*)DoInternalAllocation(0x80);
    // The original groups the sixteen size classes four at a time.  Keeping
    // that source shape matters here: VC8 otherwise strength-reduces this to a
    // single sixteen-iteration loop with different register allocation.
    UInt32 i = 0;
    UInt32 groupCount = 0;
    do
    {
        pSubBuckets[i + 0].iCount = 0;
        SInt32 index = (iDefaultAlignment * 1024 / 16 * i + iDefaultAlignment) / iDefaultAlignment - 1;
        FreeHeapBlockList* list;
        if (index >= iNumSmallFreeLists)
            list = &LargeFreeList;
        else
            list = &pSmallFreeList[index];
        pSubBuckets[i + 0].pFirst = list;

        pSubBuckets[i + 1].iCount = 0;
        index = (iDefaultAlignment * 1024 / 16 * (i + 1) + iDefaultAlignment) / iDefaultAlignment - 1;
        if (index >= iNumSmallFreeLists)
            list = &LargeFreeList;
        else
            list = &pSmallFreeList[index];
        pSubBuckets[i + 1].pFirst = list;

        pSubBuckets[i + 2].iCount = 0;
        index = (iDefaultAlignment * 1024 / 16 * (i + 2) + iDefaultAlignment) / iDefaultAlignment - 1;
        if (index >= iNumSmallFreeLists)
            list = &LargeFreeList;
        else
            list = &pSmallFreeList[index];
        pSubBuckets[i + 2].pFirst = list;

        pSubBuckets[i + 3].iCount = 0;
        index = (iDefaultAlignment * 1024 / 16 * (i + 3) + iDefaultAlignment) / iDefaultAlignment - 1;
        if (index >= iNumSmallFreeLists)
            list = &LargeFreeList;
        else
            list = &pSmallFreeList[index];
        pSubBuckets[i + 3].pFirst = list;

        i += 4;
    }
    while (++groupCount < 4);
    memset(pSmallFreeList, 0, iNumSmallFreeLists * sizeof(FreeHeapBlockList));
    memset(&LargeFreeList, 0, sizeof(LargeFreeList));
    MEMORYSTATUS status2;
    GlobalMemoryStatus(&status2);
    uiMinFreePhys = status2.dwAvailPhys;
    iCurrentSize = 0;
    iMaxCurrentSize = 0;
    iAllocCount = 0;
    iAllocatedSize = 0;
    iPeakSize = 0;
    iNumBlocks = 0;
    pBlockHead = 0;
    pBlockTail = 0;
    iNumFreeBlocks = 0;
    iMaxNumFreeBlocks = 0;
#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.2 change: the memory-problem state moved to globals.
    uiProblemResult = 0;
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    bInMemoryProblem = false;
#endif
#endif
    pBucketPageList = 0;
    ucReserved64 = 0;
    bNoPools = abNoPools;
    if (!bNoPools)
        MemoryPool::InitPools();
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00401FF0 XB1.2.1 0x82111BD8 PC1.2 0x00402000 PC1.1 0x00402080 PC1.0 0x00402000 XB1.0 ?.
MemoryHeap::Stats* MemoryHeap::GetStats(Stats* __restrict out, bool walkBlocks)
{
    memset(out, 0, sizeof(Stats));
    g_kHeapLock.Enter("MemoryHeap::GetStats");
    if (walkBlocks)
    {
        Block* block = (Block*)pBlockHead;
        if (block)
        {
            Block* last = (Block*)pBlockTail;
            do
            {
                SInt32 size = block->GetSize();
                if (block->IsFree())
                {
                    out->uiFreeBytes += size + BLOCK_HEADER_SIZE;
                    if (size > out->iLargestFree)
                        out->iLargestFree = size;
                    out->uiFreeCount++;
                    out->uiBlockCount++;
                }
                else
                {
                    out->uiUsedBytes += size + BLOCK_HEADER_SIZE;
                    if (size > out->iLargestUsed)
                        out->iLargestUsed = size;
                    out->uiBlockCount++;
                }
                if (block == last)
                    break;
                block = (Block*)block->GetMem(size);
            }
            while (block);
        }
        out->uiReserved3C = 0;
    }
    else
    {
        out->uiFreeCount = iNumFreeBlocks;
        out->uiBlockCount = iNumBlocks;
    }
    out->uiMaxFreeCount = iMaxNumFreeBlocks;
    out->uiHeapSize = uiHeapSize;
    out->uiHeaderBytes = out->uiBlockCount * 8;
    out->uiCurrentSize = iCurrentSize;
    out->iAllocatedSize = iAllocatedSize;
    out->uiMaxCurrentSize = iMaxCurrentSize;
    out->iPeakSize = iPeakSize;
    out->iAllocCount = iAllocCount;
    out->uiFreeListBytes = iNumSmallFreeLists * 8 + 0x80;
    g_kHeapLock.Leave();

    MEMORYSTATUS status;
    GlobalMemoryStatus(&status);
    if (status.dwAvailPhys < uiMinFreePhys)
        uiMinFreePhys = status.dwAvailPhys;
    out->uiTotalPhys = status.dwTotalPhys;
    out->uiUsedPhys = status.dwTotalPhys - status.dwAvailPhys;
    out->uiPeakUsedPhys = status.dwTotalPhys - uiMinFreePhys;
    if (!bNoPools)
    {
        for (UInt32 i = 0; i < 0x81; i++)
        {
            if (MemoryPool::pMemoryPoolsBySize[i])
                out->uiPoolBytes += MemoryPool::pMemoryPoolsBySize[i]->iNumCommittedPages << 12;
        }
    }
    return out;
}

#ifdef VIBLIVION
// VIBLIVION_GUARD_HEAP, or its old name TES4_GUARD_HEAP.
static DWORD GuardHeapEnv(char* apBuf, DWORD auiSize)
{
    DWORD uiLen = GetEnvironmentVariableA("VIBLIVION_GUARD_HEAP", apBuf, auiSize);
    return uiLen ? uiLen : GetEnvironmentVariableA("TES4_GUARD_HEAP", apBuf, auiSize);
}

// Page heap, enabled by VIBLIVION_GUARD_HEAP=1: each block ends at a guard page and freed pages are never reused, so
// overruns and use-after-free fault at the culprit. Overruns inside the 16-byte rounding are caught on free.
namespace GuardHeap
{
    static const size_t kPage = 0x1000;
    static const size_t kArena = (size_t)1 << 40;      // 1 TB of address space, reserved only
    static const UInt32 kMagic = 0x47554152;            // 'GUAR'
    static const UInt8 kFill = 0xAB;
    struct Header { void* apCaller[6]; UInt32 uiMagic; UInt32 uiPages; size_t uiSize; };   // 64 bytes: keeps 16-byte alignment
    static char* pArena = 0;
    static volatile LONG64 iNextPage = 0;
    static int iEnabled = -1;

    static bool Enabled()
    {
        if (iEnabled < 0)
        {
            char buf[8] = {0};
            bool on = GuardHeapEnv(buf, sizeof(buf)) && buf[0] == '1';
            if (on)
                pArena = (char*)VirtualAlloc(0, kArena, MEM_RESERVE, PAGE_NOACCESS);
            iEnabled = (on && pArena) ? 1 : 0;
        }
        return iEnabled == 1;
    }
    static bool Owns(const void* p) { return pArena && (const char*)p >= pArena && (const char*)p < pArena + kArena; }
    static Header* HeaderOf(void* p)
    {
        Header* h = (Header*)((char*)p - sizeof(Header));
        if (h->uiMagic != kMagic)
        {
            // Interior pointer (e.g. new[]/delete mismatch): log the enclosing block.
            FILE* f = fopen("GuardHeap.log", "a");
            if (f)
            {
                fprintf(f, "bad free %p:", p);
                for (char* q = (char*)(((uintptr_t)p & ~(uintptr_t)15) - sizeof(Header)); q > (char*)p - 64 * kPage; q -= 16)
                {
                    MEMORY_BASIC_INFORMATION mbi;
                    if (!VirtualQuery(q, &mbi, sizeof(mbi)) || mbi.State != MEM_COMMIT)
                        break;
                    if (((Header*)q)->uiMagic == kMagic)
                    {
                        fprintf(f, " inside block %p (size %llu) at offset %lld", q + sizeof(Header),
                            (unsigned long long)((Header*)q)->uiSize, (long long)((char*)p - (q + sizeof(Header))));
                        HMODULE hexe = GetModuleHandleA(0);
                        fprintf(f, "; allocated from (rva):");
                        for (int i = 0; i < 6; ++i)
                            fprintf(f, " %llx", (unsigned long long)((char*)((Header*)q)->apCaller[i] - (char*)hexe));
                        break;
                    }
                }
                fprintf(f, "\n");
                fclose(f);
            }
            __debugbreak();                              // not a live guard block: double free or wild pointer
        }
        return h;
    }
    static void* Alloc(size_t size)
    {
        size_t rounded = (size + 15) & ~(size_t)15;
        if (!rounded)
            rounded = 16;
        size_t pages = (rounded + sizeof(Header) + kPage - 1) / kPage;
        LONG64 first = InterlockedExchangeAdd64(&iNextPage, (LONG64)(pages + 1)); // +1: the guard page
        if ((size_t)(first + pages + 1) * kPage > kArena)
            __debugbreak();                              // arena exhausted
        char* base = pArena + (size_t)first * kPage;
        if (!VirtualAlloc(base, pages * kPage, MEM_COMMIT, PAGE_READWRITE))
            __debugbreak();
        char* user = base + pages * kPage - rounded;
        Header* h = (Header*)(user - sizeof(Header));
        h->uiMagic = kMagic;
        h->uiPages = (UInt32)pages;
        h->uiSize = size;
        memset(h->apCaller, 0, sizeof(h->apCaller));
        RtlCaptureStackBackTrace(2, 6, h->apCaller, 0);
        memset(user + size, kFill, rounded - size);
        return user;
    }
    static size_t Size(void* p) { return HeaderOf(p)->uiSize; }
    static void Free(void* p)
    {
        Header* h = HeaderOf(p);
        size_t rounded = (h->uiSize + 15) & ~(size_t)15;
        if (!rounded)
            rounded = 16;
        for (size_t i = h->uiSize; i < rounded; ++i)
            if (((UInt8*)p)[i] != kFill)
                __debugbreak();                          // small overrun past the requested size
        char* base = (char*)p + rounded - (size_t)h->uiPages * kPage;
        VirtualFree(base, (size_t)h->uiPages * kPage, MEM_DECOMMIT);
    }
}
// VIBLIVION_GUARD_HEAP=2: canaries, a poisoned quarantine of freed blocks, allocating stacks; damage to GuardHeap.log.
namespace CanaryHeap
{
    static const UInt32 kMagic = 0x43414E41;            // 'CANA'
    static const UInt32 kDead = 0x44454144;             // 'DEAD'
    static const size_t kTail = 32;
    static const UInt8 kFill = 0xAB, kPoison = 0xDD;
    struct Header { void* apCaller[6]; UInt32 uiMagic; UInt32 uiPad; size_t uiSize; };
    static int iEnabled = -1;
    static CRITICAL_SECTION kLock;
    static const UInt32 kQuarantine = 1 << 16;
    static Header* apQuarantine[kQuarantine];
    static void* aapFreedBy[kQuarantine][6];
    static UInt32 uiQNext;
    static size_t uiQBytes;

    static bool Enabled()
    {
        if (iEnabled < 0)
        {
            char buf[8] = {0};
            iEnabled = GuardHeapEnv(buf, sizeof(buf)) && buf[0] == '2';
            if (iEnabled)
                InitializeCriticalSection(&kLock);
        }
        return iEnabled == 1;
    }
    static size_t Rounded(size_t size) { return ((size ? size : 1) + 15) & ~(size_t)15; }
    static void Report(const char* what, Header* h, size_t off)
    {
        FILE* f = fopen("GuardHeap.log", "a");
        if (f)
        {
            HMODULE hexe = GetModuleHandleA(0);
            fprintf(f, "%s: block %p size %llu, first bad byte at offset %lld; allocated from (rva):", what, (char*)(h + 1),
                (unsigned long long)h->uiSize, (long long)off);
            for (int i = 0; i < 6; ++i)
                fprintf(f, " %llx", (unsigned long long)((char*)h->apCaller[i] - (char*)hexe));
            fprintf(f, "\n");
            fclose(f);
        }
        __debugbreak();
    }
    static bool Is(void* p)
    {
        return iEnabled == 1 && p && (((Header*)p - 1)->uiMagic == kMagic || ((Header*)p - 1)->uiMagic == kDead);
    }
    static void* Alloc(size_t size)
    {
        Header* h = (Header*)malloc(sizeof(Header) + Rounded(size) + kTail);
        if (!h)
            return 0;
        memset(h->apCaller, 0, sizeof(h->apCaller));
        RtlCaptureStackBackTrace(2, 6, h->apCaller, 0);
        h->uiMagic = kMagic;
        h->uiPad = 0;
        h->uiSize = size;
        memset((char*)(h + 1) + size, kFill, Rounded(size) - size + kTail);
        return h + 1;
    }
    static size_t Size(void* p) { size_t n = ((Header*)p - 1)->uiSize; return n ? n : 1; }   // 0 would send Reallocate to realloc()
    static void Release(Header* h)
    {
        UInt8* pu = (UInt8*)(h + 1);
        size_t n = Rounded(h->uiSize) + kTail;
        for (size_t i = 0; i < n; ++i)
            if (pu[i] != kPoison)
                Report("write after free", h, (size_t)i);
        uiQBytes -= n;
        free(h);
    }
    static void Free(void* p)
    {
        Header* h = (Header*)p - 1;
        UInt8* pu = (UInt8*)p;
        if (h->uiMagic == kDead)
        {
            FILE* f = fopen("GuardHeap.log", "a");
            if (f)
            {
                HMODULE hexe = GetModuleHandleA(0);
                fprintf(f, "double free: block %p size %llu; allocated from (rva):", p, (unsigned long long)h->uiSize);
                for (int i = 0; i < 6; ++i)
                    fprintf(f, " %llx", (unsigned long long)((char*)h->apCaller[i] - (char*)hexe));
                for (UInt32 q = 0; q < kQuarantine; ++q)
                    if (apQuarantine[q] == h)
                    {
                        fprintf(f, "; first freed from (rva):");
                        for (int i = 0; i < 6; ++i)
                            fprintf(f, " %llx", (unsigned long long)((char*)aapFreedBy[q][i] - (char*)hexe));
                        break;
                    }
                fprintf(f, "\n");
                fclose(f);
            }
            __debugbreak();
        }
        size_t n = Rounded(h->uiSize) + kTail;
        for (size_t i = h->uiSize; i < n; ++i)
            if (pu[i] != kFill)
                Report("overrun", h, (size_t)i);
        h->uiMagic = kDead;
        memset(pu, kPoison, n);
        EnterCriticalSection(&kLock);
        Header* pold = apQuarantine[uiQNext];
        apQuarantine[uiQNext] = h;
        memset(aapFreedBy[uiQNext], 0, sizeof(aapFreedBy[0]));
        RtlCaptureStackBackTrace(2, 6, aapFreedBy[uiQNext], 0);
        uiQNext = (uiQNext + 1) % kQuarantine;
        uiQBytes += n;
        if (pold)
            Release(pold);
        LeaveCriticalSection(&kLock);
    }
}
#endif

// Pools indexed by the top byte of an address.
// GLOBAL PC1.2.1 0x00B32C80 XB1.2.1 ? PC1.2 0x00B32C80 PC1.1 0x00AEA370 PC1.0 0x00AD4C18 XB1.0 ?. Name src: inferred
MemoryPool* g_apPoolsByAddress[256];

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00401580 XB1.2.1 ? PC1.2 0x00401590 PC1.1 0x004015C0 PC1.0 0x00401470 XB1.0 ?.
size_t MemoryHeap::Size(void* apPointer)
{
    uintptr_t address = (uintptr_t)apPointer;
#ifdef VIBLIVION
    if (GuardHeap::Owns(apPointer))
        return GuardHeap::Size(apPointer);
    if (CanaryHeap::Is(apPointer))
        return CanaryHeap::Size(apPointer);
#endif
    if (!bNoPools)
    {
        MemoryPool* pool = g_apPoolsByAddress[address >> 24];
        if (pool && address >= pool->pHeap && address < pool->iPoolSize + pool->pHeap)
            return pool->iAlignedBlockSize;
    }
    if (address >= pMemHeap && address < uiHeapSize + pMemHeap)
        return *(UInt32*)(address - 4) & 0x0FFFFFFF;
    return _msize(apPointer);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401170 XB1.2.1 0x82110798 PC1.2 0x00401170 PC1.1 0x00401440 PC1.0 0x004012E0 XB1.0 ?.
void* MemoryHeap::DoHeapAllocation(size_t size)
{
#ifdef XENON
    return VirtualAlloc(0, size, MEM_COMMIT | MEM_LARGE_PAGES | MEM_NOZERO, PAGE_READWRITE);
#else
    return VirtualAlloc(0, size, MEM_COMMIT, PAGE_READWRITE);
#endif
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401480 XB1.2.1 0x821107B0 PC1.2 0x00401490 PC1.1 0x00401460 PC1.0 0x00401300 XB1.0 ?.
void* MemoryHeap::DoSystemAllocation(size_t size)
{
    return malloc(size);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401720 XB1.2.1 ? PC1.2 0x00401730 PC1.1 F0x0047AA40 PC1.0 0x004015F0 XB1.0 ?.
void* MemoryHeap::DoInternalAllocation(size_t size)
{
    return DoSystemAllocation(size);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401190 XB1.2.1 0x821107B8 PC1.2 0x00401190 PC1.1 0x00401470 PC1.0 0x00401310 XB1.0 ?.
void MemoryHeap::DoHeapFree(void* ptr)
{
    VirtualFree(ptr, 0, MEM_RELEASE);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401490 XB1.2.1 0x821129F8 PC1.2 0x004014A0 PC1.1 0x00401490 PC1.0 0x00401330 XB1.0 ?.
void MemoryHeap::DoSystemFree(void* ptr)
{
    free(ptr);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401730 XB1.2.1 ? PC1.2 0x00401740 PC1.1 0x006542A0 PC1.0 0x00401600 XB1.0 ?.
void MemoryHeap::DoInternalFree(void* ptr)
{
    DoSystemFree(ptr);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401740 XB1.2.1 0x82111BD0 PC1.2 0x00401750 PC1.1 0x00401680 PC1.0 0x00401610 XB1.0 ?.
UInt32 MemoryHeap::GetSystemSize(void* ptr)
{
    return _msize(ptr);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401E60 XB1.2.1 0x82111180 PC1.2 0x00401E70 PC1.1 0x00401EF0 PC1.0 0x00401DF0 XB1.0 ?.
void* MemoryHeap::Reallocate(void* ptr, size_t size)
{
    SInt32 oldSize = Size(ptr);
    if (oldSize)
    {
        size_t newSize = size;
        if (newSize < 8)
            newSize = 8;
        UInt32 align = iDefaultAlignment;
        if (newSize & (align - 1))
            newSize = (newSize + align) & ~(align - 1);
        void* result = g_formHeap.Allocate(newSize, 1);
        if (oldSize > (SInt32)newSize)
            oldSize = newSize;
        memcpy(result, ptr, oldSize);
        if (ptr)
            g_formHeap.Free(ptr);
        return result;
    }
    UInt32 freed = _msize(ptr);
    UpdateAllocStats(-(SInt32)freed);
    UpdateAllocStats(size);
    return realloc(ptr, size);
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00401D40 XB1.2.1 0x82110FC8 PC1.2 0x00401D50 PC1.1 0x00401DE0 PC1.0 0x00401CC0 XB1.0 ?.
void MemoryHeap::Free(void* ptr)
{
    if (!ptr)
        return;
#ifdef VIBLIVION
    if (GuardHeap::Owns(ptr))
        return GuardHeap::Free(ptr);
    if (CanaryHeap::Is(ptr))
        return CanaryHeap::Free(ptr);
#endif
    if (!uiHeapSize)
        return DoSystemFree(ptr);
    bool inHeap = (uintptr_t)ptr >= pMemHeap && (uintptr_t)ptr < pMemHeap + uiHeapSize;
    if (!bDeleted)
        g_kHeapLock.Enter("MemoryHeap::Free");
    if (!inHeap)
    {
        MemoryPool* pool;
        if (!bNoPools && (pool = g_apPoolsByAddress[(uintptr_t)ptr >> 24]) != 0 && pool->PointerInPool(ptr))
            pool->Free(ptr);
        else
        {
            SInt32 size = GetSystemSize(ptr);
            DoSystemFree(ptr);
            UpdateAllocStats(-size);
        }
        if (!bDeleted)
            g_kHeapLock.Leave();
    }
    else
    {
        Block* block = (Block*)((uintptr_t)ptr - BLOCK_HEADER_SIZE);
#if OBLIVION_VERSION < OBLIVION_1_1_425
        // 1.0 fills freed heap blocks with the 0xCD debug pattern.
        memset(block->GetMem(0), 0xCD, block->size);
#endif
        AddBlockToFreeList(block);
        TryAndDefragment(block);
        if (!bDeleted)
            g_kHeapLock.Leave();
    }
}

// Returns a block from a size class pool, the first fitting free block, or
// new space at the top of the heap.
// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00401AA0 XB1.2.1 0x821107D8 PC1.2 0x00401AB0 PC1.1 0x00401B30 PC1.0 0x00401A10 XB1.0 ?.
void* MemoryHeap::Allocate(size_t aSize, bool __formal)
{
    if (!uiHeapSize)
    {
#ifdef VIBLIVION
        if (GuardHeap::Enabled())
            return GuardHeap::Alloc(aSize);
        if (CanaryHeap::Enabled())
            return CanaryHeap::Alloc(aSize);
#endif
        return malloc(aSize);
    }
    if (aSize < 8)
        aSize = 8;
    if (aSize & (iDefaultAlignment - 1))
        aSize = (iDefaultAlignment + aSize) & ~(iDefaultAlignment - 1);
    g_kHeapLock.Enter("MemoryHeap::Allocate");
    if (!bNoPools && aSize <= 0x200)
    {
        MemoryPool* pool = MemoryPool::pMemoryPoolsBySize[aSize >> 2];
        if (pool)
        {
            void* result = pool->Allocate();
            if (result)
            {
                g_kHeapLock.Leave();
                return result;
            }
        }
    }

    SInt32 index = aSize / iDefaultAlignment - 1;
    FreeHeapBlockList* list = index >= iNumSmallFreeLists ? &LargeFreeList : &pSmallFreeList[index];
    if (!list->pTail)
    {
        if (list != &LargeFreeList)
        {
            list = &list[MinFreeBlockSize / iDefaultAlignment];
            FreeHeapBlockList* last = pLastSmallList;
            if (list > last)
                list = &LargeFreeList;
            else
            {
                SInt32 i = GetSubBucketIndex(MinFreeBlockSize + aSize);
                for (; i < 16; i++)
                {
                    if (pSubBuckets[i].iCount)
                    {
                        if (pSubBuckets[i].pFirst > list)
                            list = pSubBuckets[i].pFirst;
                        break;
                    }
                }
                if (i == 16)
                    list = &LargeFreeList;
                if (list != &LargeFreeList)
                {
                    while (!list->pTail)
                    {
                        if (list == last)
                        {
                            list = &LargeFreeList;
                            break;
                        }
                        if (i < 15 && list == pSubBuckets[i + 1].pFirst)
                        {
                            i++;
                            list = last;
                            for (; i < 16; i++)
                            {
                                if (pSubBuckets[i].iCount)
                                {
                                    list = pSubBuckets[i].pFirst;
                                    break;
                                }
                            }
                        }
                        else
                            list = &list[1];
                    }
                }
            }
        }
    }

    if (list->pTail)
    {
        for (Block* block = list->pHead; block; block = block->pNextFree)
        {
            UInt32 blockSize = block->GetSize();
            if (blockSize - aSize == 0 || (SInt32)(blockSize - aSize) >= (SInt32)MinFreeBlockSize)
            {
                RemoveBlockFromFreeList(list, block);
                SInt32 extra = blockSize - aSize;
                if (extra)
                {
                    FreeHeapBlock* rest = (FreeHeapBlock*)block->GetMem(aSize);
                    rest->pPrevFree = 0;
                    rest->pNextFree = 0;
                    rest->iMemSize = blockSize - (aSize + BLOCK_HEADER_SIZE);
                    rest->pPrevious = block;
                    if (block == pBlockTail)
                        pBlockTail = rest;
                    else
                        ((FreeHeapBlock*)block->Next())->pPrevious = rest;
                    iNumBlocks++;
                    AddBlockToFreeList((Block*)rest);
                    TryAndDefragment((Block*)rest);
                }
                ((FreeHeapBlock*)block)->iMemSize = (((FreeHeapBlock*)block)->iMemSize & 0xF0000000) | aSize;
                g_kHeapLock.Leave();
                return block->GetMem(0);
            }
        }
    }

    if (iCurrentSize + aSize + BLOCK_HEADER_SIZE > uiHeapSize)
    {
        void* result = AllocateOverflow(aSize, 0, __formal);
        g_kHeapLock.Leave();
        return result;
    }
    FreeHeapBlock* block = (FreeHeapBlock*)(pMemHeap + iCurrentSize);
    block->iMemSize = aSize;
    block->pPrevious = 0;
    if (pBlockTail)
        block->pPrevious = pBlockTail;
    else
        pBlockHead = block;
    pBlockTail = block;
    iNumBlocks++;
    iCurrentSize += aSize + BLOCK_HEADER_SIZE;
    if ((SInt32)iCurrentSize > (SInt32)iMaxCurrentSize)
        iMaxCurrentSize = iCurrentSize;
    g_kHeapLock.Leave();
    return (void*)((uintptr_t)block + BLOCK_HEADER_SIZE);
}

// Whether the block lies in the pool's pages.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x004011B0 XB1.2.1 ? PC1.2 0x004011B0 PC1.1 0x004011E0 PC1.0 0x00401030 XB1.0 ?.
bool MemoryPool::PointerInPool(void* ptr)
{
    return (uintptr_t)ptr >= pHeap && (uintptr_t)ptr < iPoolSize + pHeap;
}

// Size class of a free block size: one class per 256 bytes up to 4 KB.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00401230 XB1.2.1 ? PC1.2 0x00401240 PC1.1 0x00401650 PC1.0 0x00401510 XB1.0 ?.
SInt32 MemoryHeap::GetSubBucketIndex(UInt32 size)
{
    if ((SInt32)size > 0x1000)
        return -1;
    return ((SInt32)size - iDefaultAlignment) / 256;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401E30 XB1.2.1 ? PC1.2 0x00401E40 PC1.1 0x00401EC0 PC1.0 0x00401DC0 XB1.0 ?.
void* MemoryHeap::AllocateNoRetry(size_t size)
{
    return Allocate(size, 0);
}

// Free list insert: the block goes to the tail of the list for its size.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004015F0 XB1.2.1 ? PC1.2 0x00401600 PC1.1 0x00401750 PC1.0 0x00401620 XB1.0 ?.
void MemoryHeap::AddBlockToFreeList(Block* block)
{
    block->pNextFree = 0;
    block->pPrevFree = 0;
    ((FreeHeapBlock*)block)->iMemSize |= 0x40000000;
    FreeHeapBlockList* list = GetFreeList(block->size);
    Block* last = list->pTail;
    if (last)
    {
        block->pPrevFree = last;
        block->pNextFree = last->pNextFree;
        if (block->pNextFree)
            block->pNextFree->pPrevFree = block;
        last->pNextFree = block;
    }
    else
        list->pHead = block;
    list->pTail = block;
    iNumFreeBlocks++;
    if ((SInt32)iNumFreeBlocks > (SInt32)iMaxNumFreeBlocks)
        iMaxNumFreeBlocks = iNumFreeBlocks;
    SInt32 sizeClass = GetSubBucketIndex(block->size);
    if (sizeClass != -1)
        pSubBuckets[sizeClass].iCount++;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401690 XB1.2.1 ? PC1.2 0x004016A0 PC1.1 0x00401800 PC1.0 0x004016D0 XB1.0 ?.
void MemoryHeap::RemoveBlockFromFreeList(FreeHeapBlockList* list, Block* block)
{
    Block* next = block->pNextFree;
    Block* prev = block->pPrevFree;
    if (prev)
        prev->pNextFree = block->pNextFree;
    if (block->pNextFree)
        block->pNextFree->pPrevFree = block->pPrevFree;
    ((FreeHeapBlock*)block)->iMemSize &= ~0x40000000;
    block->pNextFree = 0;
    block->pPrevFree = 0;
    if (block == list->pHead)
        list->pHead = next;
    if (block == list->pTail)
        list->pTail = prev;
    SInt32 sizeClass = GetSubBucketIndex(block->size);
    if (sizeClass != -1)
        pSubBuckets[sizeClass].iCount--;
    iNumFreeBlocks--;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401750 XB1.2.1 0x821105F8 PC1.2 0x00401760 PC1.1 0x00401880 PC1.0 0x00401760 XB1.0 ?.
void MemoryHeap::DeleteHeap()
{
    bDeleted = 1;
    if (!bNoPools)
        MemoryPool::DeletePools();
    HeapBlockPage* pBlockPage = pBlockPageList;
    while (pBlockPage)
    {
        HeapBlockPage* pCur = pBlockPage;
        pBlockPage = pCur->pNext;
        DoInternalFree(pCur);
    }
    pBlockPageList = 0;
    HeapBucketPage* pBucketPage = pBucketPageList;
    while (pBucketPage)
    {
        HeapBucketPage* pCur = pBucketPage;
        pBucketPage = pCur->pNext;
        DoInternalFree(pCur);
    }
    pBucketPageList = 0;
    for (SInt32 i = 0; i < iNumSmallFreeLists; i++)
    {
        FreeHeapBlockList* list = &pSmallFreeList[i];
        while (list->pTail)
            RemoveBlockFromFreeList(list, list->pTail);
    }
    iNumSmallFreeLists = 0;
    while (LargeFreeList.pTail)
        RemoveBlockFromFreeList(&LargeFreeList, LargeFreeList.pTail);
    DoInternalFree(pSmallFreeList);
    pSmallFreeList = 0;
    DoInternalFree(pSubBuckets);
    pSubBuckets = 0;
    DoHeapFree((void*)pMemHeap);
    pMemHeap = 0;
    uiHeapSize = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004018F0 XB1.2.1 0x82111320 PC1.2 0x00401900 PC1.1 0x00401960 PC1.0 0x00401840 XB1.0 ?.
void MemoryHeap::MergeFreeBlocks(Block* a, Block* b)
{
    RemoveBlockFromFreeList(GetFreeList(a->size), a);
    RemoveBlockFromFreeList(GetFreeList(b->size), b);
    ((FreeHeapBlock*)a)->iMemSize = (b->size + a->size + BLOCK_HEADER_SIZE) | (((FreeHeapBlock*)a)->iMemSize & 0xF0000000);
    if (b == pBlockTail)
        pBlockTail = a;
    else
        ((FreeHeapBlock*)((uintptr_t)b + b->size + BLOCK_HEADER_SIZE))->pPrevious = a;
    iNumBlocks--;
    AddBlockToFreeList(a);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004019A0 XB1.2.1 0x82111420 PC1.2 0x004019B0 PC1.1 0x00401A20 PC1.0 0x00401900 XB1.0 ?.
void MemoryHeap::CleanEnd()
{
    Block* block = (Block*)pBlockTail;
    while (block)
    {
        UInt8 state = block->state;
        if (!(state & 1))
            return;
        if ((uintptr_t)block + block->size + BLOCK_HEADER_SIZE != pMemHeap + iCurrentSize)
            return;
        RemoveBlockFromFreeList(GetFreeList(block->size), block);
        iCurrentSize -= block->size + BLOCK_HEADER_SIZE;
        iNumBlocks--;
        if (pBlockHead == pBlockTail)
        {
            pBlockTail = 0;
            pBlockHead = 0;
            return;
        }
        block = block->pPrevious;
        pBlockTail = block;
    }
}

// Joins a freed block with its free neighbours.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00401A30 XB1.2.1 0x82111510 PC1.2 0x00401A40 PC1.1 0x00401AC0 PC1.0 0x004019A0 XB1.0 ?.
void MemoryHeap::TryAndDefragment(Block* block)
{
#ifdef VIBLIVION
    // Heap over 256 MB: skip merges that would overflow the 28-bit size field.
    while (block && block->Prev() && block->Prev()->IsFree()
        && block->Prev()->size + block->size + BLOCK_HEADER_SIZE <= 0x0FFFFFFF)
    {
        Block* prev = block->Prev();
        MergeFreeBlocks(prev, block);
        block = prev;
    }
    while (block && block != pBlockTail && block->Next()->IsFree()
        && block->size + block->Next()->size + BLOCK_HEADER_SIZE <= 0x0FFFFFFF)
        MergeFreeBlocks(block, block->Next());
#else
    while (block && block->Prev() && block->Prev()->IsFree())
    {
        Block* prev = block->Prev();
        MergeFreeBlocks(prev, block);
        block = prev;
    }
    while (block && block != pBlockTail && block->Next()->IsFree())
        MergeFreeBlocks(block, block->Next());
#endif
    CleanEnd();
}

// Main thread id of the memory problem being handled.
// GLOBAL PC1.2.1 0x00B0201C XB1.2.1 ? PC1.2 0x00B0201C PC1.1 0x00AC3EBC PC1.0 - XB1.0 ?. Name src: inferred
UInt32 g_uiPendingProblemResult = 0xFFFFFFFF;

// Ends the memory problem started by MemoryProblem.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004011E0 XB1.2.1 0x82110E98 PC1.2 0x004011E0 PC1.1 0x00401550 PC1.0 - XB1.0 ?.
void MemoryHeap::EndMemoryProblem(bool abRetry)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    g_bInMemoryProblem = 0;
    g_bFirstMemoryProblem = 0;
#else
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    bInMemoryProblem = 0;
    bFirstMemoryProblem = 0;
#endif
#endif
    g_kMemoryProblemLock.Leave();
    if (abRetry)
        SetDeviceThreadMode(2);
}

#ifdef XENON
extern bool g_bDeviceShared;
extern Main* appMain;
#endif
// Name src: inferred.
// FUNCTION PC1.2.1 0x00401830 XB1.2.1 0x82110B88 PC1.2 0x00401840 PC1.1 0x00401690 PC1.0 - XB1.0 ?.
void* MemoryHeap::AllocateOverflow(size_t size, UInt32 auiUnused, bool abRetry)
{
#ifdef XENON // low physical memory: free memory first unless this is the loading thread holding the device
    MEMORYSTATUS kStatus;
    GlobalMemoryStatus(&kStatus);
    DWORD uiMainThread = appMain->GetThread();
    DWORD uiThread = GetCurrentThreadId();
    if (kStatus.dwAvailPhys <= 0x700000)
    {
        bool bLoadingThread = g_bDeviceShared
            && GetCurrentThreadId() == ((NiXenonRenderer*)(NiRenderer*)Renderer::GetNIRenderer())->GetD3DDevice()->QueryThreadOwnership()
            && GetCurrentThreadId() != appMain->GetThread();
        if (!bLoadingThread && (!g_bDeviceShared || uiThread == uiMainThread || kStatus.dwAvailPhys <= 0x200000)
            && g_uiPendingProblemResult != g_uiMemoryProblemResult)
            goto problem;
    }
    {
        void* result = DoSystemAllocation(size);
        if (result)
        {
            UpdateAllocStats(size);
            return result;
        }
    }
problem:
    {
        LONG recursion = g_kHeapLock.CriticalSectionO.RecursionCount;
        void* result;
        if (!pfnCallback || !abRetry)
            result = 0;
        else
        {
            g_kHeapLock.CriticalSectionO.RecursionCount = 1;
            g_kHeapLock.Leave();
            g_uiPendingProblemResult = g_uiMemoryProblemResult;
            abRetry = MemoryProblem(size);
            g_uiPendingProblemResult = -1;
            result = Allocate(size, 1);
            EndMemoryProblem(abRetry);
            g_kHeapLock.Enter("na");
        }
        g_kHeapLock.CriticalSectionO.RecursionCount = recursion;
        return result;
    }
#else
    void* result = DoSystemAllocation(size);
    if (!result)
    {
        if (!pfnCallback || !abRetry)
            return 0;
        LONG recursion = g_kHeapLock.CriticalSectionO.RecursionCount;
        g_kHeapLock.CriticalSectionO.RecursionCount = 1;
        g_kHeapLock.Leave();
#if OBLIVION_VERSION >= OBLIVION_1_1_425
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        g_uiPendingProblemResult = g_uiMemoryProblemResult;
#else
        g_uiPendingProblemResult = uiProblemResult;
#endif
        abRetry = MemoryProblem(size);
        g_uiPendingProblemResult = -1;
        result = Allocate(size, 1);
        EndMemoryProblem(abRetry);
#else
        // 1.0: the memory-problem bracket is written out here (no MemoryProblem or
        // EndMemoryProblem in 1.0), without the main-thread test or the retry flag.
        SetDeviceThreadMode(3);
        g_kMemoryProblemLock.Enter("MemoryHeap::MemoryProblem");
        UInt32 uiLast = uiProblemResult;
        MemoryProblemCallback pfnProblem = (MemoryProblemCallback)pfnCallback;
        g_uiPendingProblemResult = uiLast;
        uiProblemResult = pfnProblem ? pfnProblem(0, size, uiLast) : 0;
        g_uiPendingProblemResult = -1;
        result = Allocate(size, true);
        g_kMemoryProblemLock.Leave();
        SetDeviceThreadMode(2);
#endif
        g_kHeapLock.Enter("na");
        g_kHeapLock.CriticalSectionO.RecursionCount = recursion;
        return result;
    }
    UpdateAllocStats(size);
    return result;
#endif
}

// Heap size in megabytes; defined in another unit, so it is read at run time.
// GLOBAL PC1.2.1 0x00A2FC24 XB1.2.1 ? PC1.2 0x00A2FC24 PC1.1 0x009FC7C0 PC1.0 0x009EB620 XB1.0 ?. Name src: inferred
extern const UInt32 g_uiFormHeapSizeMB;

// INIT PC1.2.1 0x009D7E40 XB1.2.1 ? PC1.2 0x009D7B60 PC1.1 0x00998820 PC1.0 0x009983E0 XB1.0 ?.
// DEST PC1.2.1 0x00A16400 XB1.2.1 ? PC1.2 0x00A16120 PC1.1 0x009EEFC0 PC1.0 0x009DD970 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B02020 XB1.2.1 ? PC1.2 0x00B02020 PC1.1 0x00AC3EC0 PC1.0 0x00AAE940 XB1.0 ?. Name src: inferred
MemoryHeap g_formHeap(g_uiFormHeapSizeMB << 20, false);

// Declarations of code that stayed in its original file.

class MemoryPool;
// GLOBAL PC1.2.1 0x00B32C80 XB1.2.1 ? PC1.2 0x00B32C80 PC1.1 0x00AEA370 PC1.0 0x00AD4C18 XB1.0 ?. Name src: inferred
extern MemoryPool* g_apPoolsByAddress[256];

// Name src: inferred.
// FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
UInt8 MemoryHeap::IsMemoryLow(UInt32 auiUnused)
{
    return 0;
}
