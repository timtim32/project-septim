// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESWaterForm.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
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

// GLOBAL PC1.2.1 0x00B360AC XB1.2.1 0x82AF1494 PC1.2 0x00B360AC PC1.1 0x00AF3A80 PC1.0 0x00ADB6A0 XB1.0 ?. Name src: OR PDB
TESWaterForm* pDefaultWater;

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x004EDD90 XB1.2.1 ? PC1.2 0x004EDD60 PC1.1 0x004E39E0 PC1.0 0x004E3C10 XB1.0 ?.
const char* TESWaterForm::GetNoiseTextureName()
{
    return WaterTexture.GetTextureName();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004ED660 XB1.2.1 ? PC1.2 0x004ED630 PC1.1 0x004E37A0 PC1.0 0x004E39D0 XB1.0 ?.
float TESWaterForm::GetAlpha()
{
    return (float)(cAlpha / 100.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004ED680 XB1.2.1 ? PC1.2 0x004ED650 PC1.1 0x004E37C0 PC1.0 0x004E39F0 XB1.0 ?.
float TESWaterForm::GetBlend()
{
    return (float)(Data.cBlend / 100.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EDDA0 XB1.2.1 ? PC1.2 0x004EDD70 PC1.1 0x004E3C10 PC1.0 0x004E3E40 XB1.0 ?.
void TESWaterForm::SetWaterTexture(const char* apTexture)
{
    WaterTexture.SetTextureName(apTexture);
}

// FUNCTION PC1.2.1 0x004EDDC0 XB1.2.1 0x8222F000 PC1.2 0x004EDD90 PC1.1 0x004E3DB0 PC1.0 0x004E3FE0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004ED640 XB1.2.1 0x8222F938 PC1.2 0x004ED610 PC1.1 0x004E3780 PC1.0 0x004E39B0 XB1.0 ?.
bool TESWaterForm::GetDangerous()
{
    return (cFlags & 1) ? true : false;
}

#ifdef XENON
// Byte-swaps the little-endian file data; cBlend needs no swap.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8222F948 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void WaterShaderData::Endian()
{
    NiEndian::Swap32((char*)&fWindVelocity, 1);
    NiEndian::Swap32((char*)&fWindDirection, 1);
    NiEndian::Swap32((char*)&fWaveAmplitude, 1);
    NiEndian::Swap32((char*)&fWaveFrequency, 1);
    NiEndian::Swap32((char*)&fSunPower, 1);
    NiEndian::Swap32((char*)&fReflectionAmount, 1);
    NiEndian::Swap32((char*)&fFresnelAmount, 1);
    NiEndian::Swap32((char*)&fScrollSpeedX, 1);
    NiEndian::Swap32((char*)&fScrollSpeedY, 1);
    NiEndian::Swap32((char*)&fFogDistNear, 1);
    NiEndian::Swap32((char*)&fFogDistFar, 1);
    NiEndian::Swap32((char*)&iShallowWaterColor, 1);
    NiEndian::Swap32((char*)&iDeepWaterColor, 1);
    NiEndian::Swap32((char*)&iReflectionWaterColor, 1);
    NiEndian::Swap32((char*)&fRainForce, 1);
    NiEndian::Swap32((char*)&fRainVelocity, 1);
    NiEndian::Swap32((char*)&fRainFalloff, 1);
    NiEndian::Swap32((char*)&fRainDampener, 1);
    NiEndian::Swap32((char*)&fRainSize, 1);
    NiEndian::Swap32((char*)&fDisplacementForce, 1);
    NiEndian::Swap32((char*)&fDisplacementVelocity, 1);
    NiEndian::Swap32((char*)&fDisplacementFalloff, 1);
    NiEndian::Swap32((char*)&fDisplacementDampener, 1);
    NiEndian::Swap32((char*)&fDisplacementSize, 1);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004ED580 XB1.2.1 0x8222EE70 PC1.2 0x004ED550 PC1.1 0x004E35D0 PC1.0 0x004E3800 XB1.0 ?.
void WaterShaderData::Initialize()
{
    fWindVelocity = 0.1f;
    fWindDirection = 90.0f;
    fWaveAmplitude = 0.5f;
    fWaveFrequency = 1.0f;
    fSunPower = 50.0f;
    fReflectionAmount = 0.5f;
    fFresnelAmount = 0.025f;
    fScrollSpeedX = 0.0f;
    fScrollSpeedY = 0.0f;
    fFogDistNear = 27852.8f;
    fFogDistFar = 163840.0f;
    iShallowWaterColor = 0x808000;
    iDeepWaterColor = 0x190000;
    iReflectionWaterColor = 0xFFFFFF;
    cBlend = 50;
    fRainForce = 0.1f;
    fRainVelocity = 0.6f;
    fRainFalloff = 0.985f;
    fRainDampener = 2.0f;
    fRainSize = 0.01f;
    fDisplacementForce = 0.4f;
    fDisplacementVelocity = 0.6f;
    fDisplacementFalloff = 0.985f;
    fDisplacementDampener = 10.0f;
    fDisplacementSize = 0.05f;
}

// FUNCTION PC1.2.1 0x004EDE40 XB1.2.1 0x8222EF70 PC1.2 0x004EDE10 PC1.1 0x004E3D20 PC1.0 0x004E3F50 XB1.0 ?.
TESWaterForm::TESWaterForm()
{
    SetFormType(WATR_ID);
    InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004ED650 XB1.2.1 ? PC1.2 0x004ED620 PC1.1 0x004E3790 PC1.0 0x004E39C0 XB1.0 ?.
bool TESWaterForm::GetReflective()
{
    return (cFlags & 2) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const char* TESWaterForm::GetMaterialName() const
{
    return this->cMaterialID.c_str();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESWaterForm::SetMaterialName(const char* apName)
{
    cMaterialID.Set(apName, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EDDE0 XB1.2.1 0x8222F0B8 PC1.2 0x004EDDB0 PC1.1 0x004E3CC0 PC1.0 0x004E3EF0 XB1.0 ?.
void TESWaterForm::InitializeData()
{
    WaterTexture.TextureName.Free();
    cAlpha = 75;
    cFlags = 0;
    pWaterSound = 0;
    cMaterialID.Free();
    Data.Initialize();
    TESForm::InitializeData();
    pWaterWeatherControl[0] = 0;
    this->pWaterWeatherControl[1] = 0;
    pWaterWeatherControl[2] = 0;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004ED6A0 XB1.2.1 0x8222F138 PC1.2 0x004ED670 PC1.1 0x004E39F0 PC1.0 0x004E3C20 XB1.0 ?.
bool TESWaterForm::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != WATR_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'ATAD':
            LoadData(apFile, &Data, sizeof(Data));
#ifdef XENON
            Data.Endian();
#endif
            break;
        case 'MANA':
            apFile->GetChunkData(&cAlpha, 1);
            break;
        case 'MANF':
            apFile->GetChunkData(&cFlags, 1);
            break;
        case 'MANG':
#ifdef VIBLIVION  // three 32-bit form IDs on file
            {
                UInt32 auiIDs[3] = { 0, 0, 0 };
                apFile->GetChunkData(auiIDs, sizeof(auiIDs));
                for (UInt32 j = 0; j < 3; j++)
                    pWaterWeatherControl[j] = (TESWaterForm*)(uintptr_t)auiIDs[j];
            }
#else
            apFile->GetChunkData(pWaterWeatherControl, sizeof(pWaterWeatherControl));
#endif
            break;
        case 'MANM':
            {
                char* pmessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pmessage, 0);
                cMaterialID.Set(pmessage, 0);
            }
            break;
        case 'MANS':
            {
                UInt32 itempint = 0;
                apFile->GetChunkData(itempint);
                pWaterSound = (TESSound*)(uintptr_t)itempint;
            }
            break;
        case 'MANT':
            TESTexture::LoadTextureChunk(&WaterTexture, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004ED830 XB1.2.1 0x8222F398 PC1.2 0x004ED800 PC1.1 0x004E3670 PC1.0 0x004E38A0 XB1.0 ?.
void TESWaterForm::InitItem()
{
    if (!GetInitialized())
    {
        UInt32 itempint = (UInt32)(uintptr_t)pWaterSound;
        if (itempint)
        {
            AddCompileIndex(itempint, GetFile(-1));
            this->pWaterSound = dynamic_cast<TESSound*>(TESForm::GetFormByNumericID(itempint));
            if (!pWaterSound)
            {
                Warning("Could not find sound (%08X) for water type '%s' (%08X).",
                             itempint, GetFormEditorID(), GetFormID());
            }
        }
        for (SInt32 i = 0; i < 3; i++)
        {
            itempint = (UInt32)(uintptr_t)pWaterWeatherControl[i];
            if (itempint)
            {
                AddCompileIndex(itempint, GetFile(-1));
                this->pWaterWeatherControl[i] = dynamic_cast<TESWaterForm*>(TESForm::GetFormByNumericID(itempint));
                if (!pWaterWeatherControl[i])
                {
                    Warning("Could not find WaterForm (%08X) for water type '%s' (%08X).",
                                 itempint, GetFormEditorID(), GetFormID());
                }
            }
        }
        SetInitialized(1);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004ED9F0 XB1.2.1 0x8222F4D8 PC1.2 0x004ED9C0 PC1.1 0x004E37E0 PC1.0 0x004E3A10 XB1.0 ?.
void TESWaterForm::Save()
{
    StartForm();
    AddChunk(TNAM_ID, WaterTexture.GetTextureName(), WaterTexture.GetTextureNameLength() + 1);
    AddChunk(ANAM_ID, &cAlpha, 1);
    AddChunk(FNAM_ID, &cFlags, 1);
    AddChunk(MNAM_ID, (const void*)GetMaterialName(), cMaterialID.Length() + 1);
    if (pWaterSound)
        AddChunk(SNAM_ID, ((TESForm*)this->pWaterSound)->GetFormID());
    SaveData(&Data, sizeof(Data));
    UInt32 tmpid[3];
    if (pWaterWeatherControl[0])
        tmpid[0] = pWaterWeatherControl[0]->GetFormID();
    else
        tmpid[0] = 0;
    if (pWaterWeatherControl[1])
        tmpid[1] = pWaterWeatherControl[1]->GetFormID();
    else
        tmpid[1] = 0;
    if (pWaterWeatherControl[2])
        tmpid[2] = pWaterWeatherControl[2]->GetFormID();
    else
        tmpid[2] = 0;
    AddChunk(GNAM_ID, tmpid, sizeof(tmpid));
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004EDB40 XB1.2.1 0x8222F6E0 PC1.2 0x004EDB10 PC1.1 0x004E3B70 PC1.0 0x004E3DA0 XB1.0 ?.
void TESWaterForm::Copy(TESForm* apCopy)
{
    TESWaterForm* pcopy = dynamic_cast<TESWaterForm*>(apCopy);
    if (pcopy)
    {
        CopyAllComponents(pcopy);
        cFlags = pcopy->cFlags;
        cAlpha = pcopy->cAlpha;
        Data = pcopy->Data;
        pWaterSound = pcopy->pWaterSound;
        memcpy(pWaterWeatherControl, pcopy->pWaterWeatherControl, sizeof(pWaterWeatherControl));
        WaterTexture.CopyComponent(&pcopy->WaterTexture);
        SetMaterialName(pcopy->GetMaterialName());
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EDBE0 XB1.2.1 0x8222F7C8 PC1.2 0x004EDBB0 PC1.1 0x004E3920 PC1.0 0x004E3B50 XB1.0 ?.
bool TESWaterForm::Compare(TESForm* apCompare)
{
    TESWaterForm* pcomp = dynamic_cast<TESWaterForm*>(apCompare);
    if (!pcomp)
        return true;
    if (CompareAllComponents(pcomp))
        return true;
    if (cFlags != pcomp->cFlags || cAlpha != pcomp->cAlpha)
        return true;
    if (memcmp(&Data, &pcomp->Data, sizeof(Data)))
        return true;
    if (WaterTexture.CompareComponent(&pcomp->WaterTexture))
        return true;
    if (pWaterSound != pcomp->pWaterSound)
        return true;
    if (GetMaterialName() != pcomp->GetMaterialName())
        return true;
    bool differs = memcmp(pWaterWeatherControl, pcomp->pWaterWeatherControl, sizeof(pWaterWeatherControl)) != 0;
    return differs;
}

// FUNCTION PC1.2.1 0x004ED950 XB1.2.1 ? PC1.2 0x004ED920 PC1.1 0x004E3C30 PC1.0 0x004E3E60 XB1.0 ?.
TESWaterForm::~TESWaterForm()
{
    TESForm::ClearData();
}
