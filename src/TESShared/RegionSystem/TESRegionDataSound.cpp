// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataSound.cpp).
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
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataGrass.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionDataWeather.h"
#include "TESShared/RegionSystem/TESRegionGrassObject.h"
#include "TESShared/RegionSystem/TESRegionGrassObjectList.h"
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
#include "TESShared/TESGrass.h"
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
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "TESShared/DiskLayout.h"

// FUNCTION PC1.2.1 0x004A55C0 XB1.2.1 ? PC1.2 0x004A53D0 PC1.1 0x0049DFC0 PC1.0 0x0049E0D0 XB1.0 ?.
TESRegionDataSound::TESRegionDataSound()
{
    sounds.eType = CMT_DEFAULT;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0049DFE0 PC1.0 0x0049E0F0 XB1.0 ?.
TESRegionDataSound::~TESRegionDataSound()
{
    ClearSoundList();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A53F0 XB1.2.1 0x821D4388 PC1.2 0x004A5200 PC1.1 0x0049DF60 PC1.0 0x0049E070 XB1.0 ?.
TESRegionData* TESRegionDataSound::Copy() const
{
    TESRegionDataSound* pdata = new TESRegionDataSound(static_cast<const TESRegionData&>(*this));
    return pdata;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A5460 XB1.2.1 0x821D4450 PC1.2 0x004A5270 PC1.1 0x0049DA80 PC1.0 0x0049DB90 XB1.0 ?.
void TESRegionDataSound::BlendInto(const TESRegionData* apRegionData, UInt32 aiTotalBlending)
{
    if (!apRegionData || apRegionData->GetID() != REGION_DATA_SOUND_ID || !aiTotalBlending)
        return;
    const TESRegionDataSound* pdataIn = static_cast<const TESRegionDataSound*>(apRegionData);
    if (bIgnore)
    {
        bOverride = pdataIn->bOverride;
        SetPriority(pdataIn->cPriority);
        SetMusicType(pdataIn->GetMusicType());
        return;
    }
    if (pdataIn->bIgnore)
        return;
    if (bOverride)
    {
        if (pdataIn->bOverride && pdataIn->cPriority > cPriority)
        {
            bOverride = pdataIn->bOverride;
            SetPriority(pdataIn->cPriority);
            SetMusicType(pdataIn->GetMusicType());
        }
        return;
    }
    if (pdataIn->bOverride)
    {
        bOverride = pdataIn->bOverride;
        SetPriority(pdataIn->cPriority);
        SetMusicType(pdataIn->GetMusicType());
        return;
    }
    if (pdataIn->cPriority > cPriority)
        SetMusicType(pdataIn->GetMusicType());
    UInt32 thisPriority = cPriority;
    UInt32 otherPriority = pdataIn->cPriority;
    float fnewPriority = (float)(SInt32)((100 - thisPriority) * otherPriority + thisPriority * thisPriority);
    fnewPriority += (SInt32)((100 - otherPriority) * thisPriority + otherPriority * otherPriority);
    fnewPriority = fnewPriority * 0.005f;
    SetPriority((UInt8)(SInt32)FloorF(fnewPriority));
}

// FUNCTION PC1.2.1 0x004A55E0 XB1.2.1 0x821D3E78 PC1.2 0x004A53F0 PC1.1 0x0049E000 PC1.0 0x0049E110 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A50E0 XB1.2.1 0x821D3F80 PC1.2 0x004A4EF0 PC1.1 0x0049DC60 PC1.0 0x0049DD70 XB1.0 ?.
void TESRegionDataSound::Save()
{
    TESRegionData::Save();
    TESForm::AddChunk(RDMD_ID, static_cast<UInt32>(GetMusicType()));
    UInt32 count = sounds.soundList.ItemsInList();
    BSSimpleList<TESRegionSound*>* tmpList = &sounds.soundList;
    TESRegionSound* tmpSound = new TESRegionSound[count];
    SInt32 i = 0;
    for (; tmpList && tmpList->GetItem() && i < count; tmpList = tmpList->m_pkNext, i++)
        tmpSound[i] = *tmpList->m_item;
    TESForm::AddChunk(RDSD_ID, tmpSound, count * sizeof(TESRegionSound));
    delete[] tmpSound;
}

// FUNCTION PC1.2.1 0x004A5060 XB1.2.1 ? PC1.2 0x004A4E70 PC1.1 0x0049DBE0 PC1.0 0x0049DCF0 XB1.0 ?.
TESRegionDataSound::TESRegionDataSound(const TESRegionData& aData)
    : TESRegionData(aData)
{
    TESRegionDataSound::SetMusicType(static_cast<const TESRegionDataSound&>(aData).GetMusicType());
}

// Empty string-like init: +0 = 0, +4 = 0xF, +8 = 0.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004A5040 XB1.2.1 ? PC1.2 0x004A4E50 PC1.1 0x0049DA40 PC1.0 0x0049DB30 XB1.0 ?.
UInt32* __fastcall InitRegionSound(UInt32* apThis)
{
    apThis[0] = 0;
    apThis[1] = 0xF;
    apThis[2] = 0;
    return apThis;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004059C0 XB1.2.1 ? PC1.2 F0x004129A0 PC1.1 F0x00412350 PC1.0 F0x0079F2E0 XB1.0 ?.
REGION_DATA_ID TESRegionDataSound::GetID() const
{
    return REGION_DATA_SOUND_ID;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004A5040 XB1.2.1 ? PC1.2 F0x004A4E50 PC1.1 F0x0049DA40 PC1.0 F0x0049DB30 XB1.0 ?.
// FUNCTION PC1.2.1 0x004A51F0 XB1.2.1 0x821D4108 PC1.2 0x004A5000 PC1.1 0x0049DD50 PC1.0 0x0049DE60 XB1.0 ?.
bool TESRegionDataSound::LoadRegionDataSound(TESFile* apFile)
{
    if (apFile && (apFile->GetTESChunk() == 'DMDR' || apFile->GetTESChunk() == 'DSDR'))
    {
        if (apFile->GetTESChunk() == 'DMDR')
        {
            apFile->GetChunkData((UInt32&)sounds.eType);
            return true;
        }
        UInt32 uisize = apFile->GetChunkSize();
#ifdef VIBLIVION  // file entries are 12 bytes: sound ID, flags, chance
        UInt32 uicount = uisize / 12;
        if (uisize != 4)
        {
            static const DiskField kFields[] = { VIBLIVION_DISK_FIELD(TESRegionSound, pSound, 0),
                VIBLIVION_DISK_FIELD(TESRegionSound, uiFlags, 4), VIBLIVION_DISK_FIELD(TESRegionSound, uiChance, 8) };
            TESRegionSound* tmpArray = new TESRegionSound[uicount];
            UInt8* pdisk = new UInt8[uicount * 12 + 1];
            apFile->GetChunkData(pdisk, uicount * 12);
            for (UInt32 j = 0; j < uicount; j++)
                DiskToMem(&tmpArray[j], pdisk + j * 12, 12, kFields, VIBLIVION_DISK_COUNT(kFields));
            delete[] pdisk;
#else
        UInt32 uicount = uisize / sizeof(TESRegionSound);
        if (uisize != 4)
        {
            TESRegionSound* tmpArray = new TESRegionSound[uicount];
            apFile->GetChunkData(tmpArray, uicount * sizeof(TESRegionSound));
#endif
            UInt32 i = uicount;
            if (i > 0)
            {
                TESRegionSound* entry = tmpArray;
                do
                {
                    TESRegionSound* tmpSound = new TESRegionSound;
                    *tmpSound = *entry;
                    if (tmpSound->uiSoundID && pDataHandler->GetSound(tmpSound->uiSoundID))
                    {
                        TESSound* ptmpSound = pDataHandler->GetSound(tmpSound->uiSoundID);
                        tmpSound->pSound = ptmpSound;
                        sounds.soundList.Append(tmpSound);
                    }
                    else
                        delete tmpSound;
                    entry++;
                } while (--i);
            }
            delete[] tmpArray;
            return true;
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A5390 XB1.2.1 0x821D3ED8 PC1.2 0x004A51A0 PC1.1 0x0049DF00 PC1.0 0x0049E010 XB1.0 ?.
bool TESRegionDataSound::ClearSoundList() throw()
{
    BSSimpleList<TESRegionSound*>* list = &sounds.soundList;
    while (list)
    {
        if (!list->GetItem())
            break;
        TESRegionSound* sound = list->m_item;
        list->RemoveHead();
        delete sound;
        list = &sounds.soundList;
    }
    BSSimpleList<TESRegionSound*>* head = &sounds.soundList;
    return head->IsEmpty();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A4FE0 XB1.2.1 0x821D4358 PC1.2 0x004A4E10 PC1.1 0x0049DA60 PC1.0 0x0049DB50 XB1.0 ?.
bool TESRegionDataSound::SetMusicType(CELL_MUSIC_TYPE aeType)
{
    if (aeType < CMT_DEFAULT || aeType >= CMT_COUNT || aeType == sounds.eType)
        return false;
    sounds.eType = aeType;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A5020 XB1.2.1 0x821D4690 PC1.2 0x004A4E30 PC1.1 0x0049DBC0 PC1.0 0x0049DCD0 XB1.0 ?.
bool TESRegionDataSound::Validate() const
{
    return (sounds.eType >= 0 && sounds.eType < 3) ? true : false;
}
