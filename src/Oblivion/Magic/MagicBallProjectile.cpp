// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicBallProjectile.cpp).
#include "Oblivion/Misc/GameFeel.h"
#include "DevTools/DevTools.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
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
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSTestObjects.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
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
#include "Oblivion/Magic/bhkCharacterListenerSpell.h"
#include "Oblivion/Magic/MagicBallProjectile.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicLight.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "TESShared/GlobalFunc.h"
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
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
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

// FUNCTION PC1.2.1 0x00694CF0 XB1.2.1 ? PC1.2 0x006948D0 PC1.1 0x0067DCE0 PC1.0 0x0067E000 XB1.0 ?.
MagicBallProjectile::MagicBallProjectile() : pSound(0), pLight(0)
{
}
#include "Oblivion/Magic/MagicProjectile.inl"

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00694E20 XB1.2.1 0x8244FCB8 PC1.2 0x00694A10 PC1.1 0x0067DD10 PC1.0 0x0067E030 XB1.0 ?.
bool MagicBallProjectile::IsActive()
{
    return eState != 2 && !GetDelete();
}

// FUNCTION PC1.2.1 0x00694FF0 XB1.2.1 0x8244EA78 PC1.2 0x00694BE0 PC1.1 0x0067EA10 PC1.0 0x0067ED30 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00738500 XB1.2.1 ? PC1.2 0x00694900 PC1.1 F0x0044A7A0 PC1.0 0x00772FC0 XB1.0 ?.
bool MagicBallProjectile::CheckAddTarget(MagicTarget* apTarget, ActiveEffect* apEffect)
{
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00694E40 XB1.2.1 0x8244FCE8 PC1.2 0x00694A30 PC1.1 0x0067DD30 PC1.0 0x0067E050 XB1.0 ?.
UInt16 MagicBallProjectile::GetSaveSize(UInt32 aiFlags)
{
    UInt16 size = MagicProjectile::GetSaveSize(aiFlags);
    size += 8;
    if (pSaveLoadGame->GetCurrentVersion() < 0x64)
        size += 4;
    size += 8;
    if (eState == 2)
        size += 4;
    return size;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00694E80 XB1.2.1 0x8244FD68 PC1.2 0x00694A70 PC1.1 0x0067DD70 PC1.0 0x0067E090 XB1.0 ?.
void MagicBallProjectile::SaveGame(UInt32 aiFlags)
{
    MagicProjectile::SaveGame(aiFlags);
    SaveGameData(&fExplodingAge, 4);
    SaveGameData(&fSpeed, 4);
    if (pSaveLoadGame->GetCurrentVersion() < 0x64)
        SaveGameData(&fDistanceMoved, 4);
    pSaveLoadGame->SaveGameData(&eState, 4);
    SaveGameData(&fScale, 4);
    if (eState == 2)
    {
        float ffadeTimer = 0.0f;
        if (pLight)
            ffadeTimer = pLight->GetFadeTimer();
        SaveGameData(&ffadeTimer, 4);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00694F20 XB1.2.1 0x8244FE40 PC1.2 0x00694B10 PC1.1 0x0067DE10 PC1.0 0x0067E130 XB1.0 ?.
void MagicBallProjectile::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    InitHavok();
    MagicProjectile::LoadGame(aiFlags, aiCurrentFlags);
    LoadGameData(&fExplodingAge, 4);
    LoadGameData(&fSpeed, 4);
    if (pSaveLoadGame->GetCurrentVersion() < 0x64)
        LoadGameData(&fDistanceMoved, 4);
    pSaveLoadGame->LoadGameData(&eState, 4);
    LoadGameData(&fScale, 4);
    if (eState == 2)
    {
        LoadGameData(&aiCurrentFlags, 4);
        pLight = (MagicLight*)(uintptr_t)aiCurrentFlags;
    }
}

// GLOBAL PC1.2.1 0x00B38108 XB1.2.1 ? PC1.2 0x00B38108 PC1.1 0x00AF71B0 PC1.0 0x00ADE2D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTrackingMultBall;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00695A50 XB1.2.1 0x8244FF38 PC1.2 0x006953B0 PC1.1 0x0067E6D0 PC1.0 0x0067E9F0 XB1.0 ?.
void MagicBallProjectile::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    MagicProjectile::InitLoadGame(aiFlags, aiOldFlags);
    Init3D();
    GetParentCell()->AddReference(this);
    if (eState != 2 && GetAVEffect()->GetBoltSound())
    {
        EffectSetting* effect = GetAVEffect();
        UInt32 isoundFileID = effect->GetBoltSound()->GetFormID();
        if (pSound)
        {
            delete pSound;
            pSound = 0;
        }
        pSound = PlaySoundA(isoundFileID, 1, 0x102, 1);
    }
    if (Get3D())
    {
        float ffadeTimer = fScale;
        NiNode* node = (NiNode*)Get3D();
        node->SetScale(ffadeTimer);
    }
    UInt32 savedTimer = *(UInt32*)&pLight;
    pLight = 0;
    if (Get3D() && GetAVEffect()->GetLight())
    {
        pLight = new MagicLight(GetAVEffect()->GetLight()->GetFormID(), Get3D());
        if (eState == 2 && pLight)
        {
            NiNode* node = (NiNode*)Get3D();
            NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI, node ? node->GetControllers() : 0);
            if (pmanager)
            {
                NiControllerSequence* pseqArea = pmanager->GetSequenceByName("SpecialIdle_AreaEffect");
                if (pseqArea)
                {
                    pLight->Fade(false, pseqArea->GetEndKeyTime() * 0.75f);
                    pLight->SetFadeTimer(*(float*)&savedTimer);
                }
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00695C40 XB1.2.1 0x82450148 PC1.2 0x006955A0 PC1.1 0x0067E8A0 PC1.0 0x0067EBC0 XB1.0 ?.
void MagicBallProjectile::FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    MobileObject::FinishInitLoadGame(aiFlags, aiOldFlags);
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
    {
        UInt32 igroup;
        MagicCaster* caster = GetCaster();
        TESObjectREFR* pcaster = caster ? (TESObjectREFR*)caster->GetCasterStatsObject() : 0;
        if (pcaster)
        {
            TESObjectREFR* pref = (TESObjectREFR*)GetCaster()->GetCasterStatsObject();
            Actor* pactor = pref->IsActor() ? (Actor*)pref : 0;
            if (pactor)
                igroup = pactor->GetCollisionFilter().GetGroup();
            else
            {
                bhkCollisionObject* pcol = FindFirstCollisionObject(pref->Get3D());
                if (pcol && pcol->spWorldObject)
                    igroup = pcol->GetWorldObject()->GetCollisionFilter().GetGroup();
                else
                    igroup = GetNewCollisionSystemGroup();
            }
        }
        else
        {
            bhkCollisionObject* pcol = FindFirstCollisionObject(Get3D());
            if (pcol && pcol->spWorldObject)
            {
                hkCollidable* collidable = pcol->spWorldObject->GetCollidable();
                igroup = (collidable ? collidable->getCollisionFilterInfo() : 0) >> 16;
            }
            else
            {
                igroup = bhkCollisionFilter::GetNewSystemGroup();
            }
        }
        {
            CFilter filter = pcon->GetCollisionFilter();
            UInt32 uiFilter = filter.iFilter & 0xFFC0 | 7;
            pcon->SetCollisionFilter(CFilter(igroup << 16 | uiFilter));
        }
    }
    AddTrackedProjectile(fMagicTrackingMultBall.uValue.f);
}

// GLOBAL PC1.2.1 0x00B37E88 XB1.2.1 ? PC1.2 0x00B37E88 PC1.1 0x00AF7458 PC1.0 0x00ADE478 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicProjectileMaxDistance;

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00695140 XB1.2.1 0x8244F450 PC1.2 0x00694D30 PC1.1 0x0067E0E0 PC1.0 0x0067E400 XB1.0 ?.
void MagicBallProjectile::Update(float afDelta)
{
    if (afDelta >= 60.0f)
        SetDelete(true);
    if (afDelta >= 0.0f)
    {
        switch (eState)
        {
        case 2:
        {
            NiNode* root = (NiNode*)Get3D();
            NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI, root ? root->GetControllers() : 0);
            if (pmanager)
            {
                NiControllerSequence* pseqStop;
                if (!pmanager->m_kStringMap.GetAt("SpecialIdle_AreaEffect", pseqStop) || !pseqStop
                    || pseqStop->GetLastTime() > pseqStop->GetEndKeyTime() || pseqStop->GetState() == 0)
                {
                    pmanager->DeactivateAll(0.0f);
                    SetDisabled(true);
                    SetDelete(true);
                }
            }
            else
            {
                SetDelete(true);
                SetDisabled(true);
            }
            if (pLight)
                pLight->Update(afDelta);
            break;
        }
        case 0:
            eState = MagicBallProjectile::BALL_STATE_FLYING;
        case 1:
        {
            if (GetDelete())
                return;
            float height = HK2NI(GetCharController()->fWaterHeight);
            if (height >= GetLocationOnReference().z)
            {
                Collide(GetLocationOnReference(), 0, 0, 1);
            }
            // Game feel: a hard launch easing to a cruise speed (1 with the pack off), in a straight line.
            GameFeelKeepProjectileLine(GetCharController(), this, GetAge());
            NiPoint3 move( 0.0f, fSpeed * GameFeel::ProjectileSpeedMult(GetAge()) * afDelta, 0.0f );
            NiPoint3 old = GetLocationOnReference();
            Move(afDelta, move, 0xF);
            if (IsActive())
            {
                NiPoint3 now = GetLocationOnReference();
                if (Get3D())
                    Get3D()->SetTranslate(now);
                NiPoint3 delta( now.x - old.x, now.y - old.y, now.z - old.z );
                fDistanceMoved = delta.Length() + fDistanceMoved;
                if (this->fDistanceMoved > fMagicProjectileMaxDistance.uValue.f)
                    SetDelete(true);
                if (pLight)
                    pLight->Update(afDelta);
            }
            break;
        }
        }
    }
}

template <class T> class SettingT;
class GameSettingCollection;
// GLOBAL PC1.2.1 0x00B37DB8 XB1.2.1 0x82A72D84 PC1.2 0x00B37DB8 PC1.1 0x00AF7400 PC1.0 0x00ADE338 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006957C0 XB1.2.1 0x824585A8 PC1.2 F0x0069C750 PC1.1 0x0067EE40 PC1.0 0x0067F160 XB1.0 ?.
void MagicBallProjectile::BuildAreaEffectGeometry()
{
    NiNode* pav = (NiNode*)Get3D();
    if (!pav || pav->GetObjectByName("MagicAreaDisplay"))
        return;
    NiNode* pnode = pav->IsNode();
    if (!pnode)
        return;
    float farea = (float)GetDominantEffect()->GetArea() * fMagicUnitsPerFoot.uValue.f / pav->GetScale();
    NiTriShape* pdebugSphere = (NiTriShape*)BSTestObjects::CreateSphere(farea, 10, 10, 0);
    pdebugSphere->SetName("MagicAreaDisplay");
    pdebugSphere->SetTranslate(NiPoint3::ZERO);
    NiVertexColorProperty* pvp = new NiVertexColorProperty;
    pvp->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pvp->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    pdebugSphere->AttachProperty(pvp);
    NiZBufferProperty* pzp = new NiZBufferProperty;
    pzp->SetZBufferTest(true);
    pzp->SetZBufferWrite(true);
    pdebugSphere->AttachProperty(pzp);
    NiWireframeProperty* pwp = new NiWireframeProperty;
    pwp->SetWireframe(true);
    pdebugSphere->AttachProperty(pwp);
    NiColor clr;
    bhkCollisionFilter::GetDebugColor(GetCollisionFilter(), clr);
    NiMaterialProperty* pmat = new NiMaterialProperty;
    pmat->SetAmbientColor(NiColor::WHITE);
    pmat->SetDiffuseColor(NiColor::WHITE);
    pmat->SetEmittance(clr);
    pdebugSphere->AttachProperty(pmat);
    pnode->AttachChild(pdebugSphere, false);
    pnode->UpdateProperties();
}

// GLOBAL PC1.2.1 0x00B37ED0 XB1.2.1 ? PC1.2 0x00B37ED0 PC1.1 0x00AF75A0 PC1.0 0x00ADE678 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicAreaScale;
// GLOBAL PC1.2.1 0x00B37ED8 XB1.2.1 ? PC1.2 0x00B37ED8 PC1.1 0x00AF7510 PC1.0 0x00ADE5F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicAreaScaleMax;
// GLOBAL PC1.2.1 0x00B37EE0 XB1.2.1 ? PC1.2 0x00B37EE0 PC1.1 0x00AF71D8 PC1.0 0x00ADE2B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicAreaScaleMin;
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00695400 XB1.2.1 0x8244F7D8 PC1.2 0x00694FF0 PC1.1 0x0067E370 PC1.0 0x0067E690 XB1.0 ?.
void MagicBallProjectile::Collide(NiPoint3 aContactPoint, bhkRigidBody* apTargetBody, TESObjectREFR* apCollidee, bool abFizzle)
{
    devtools::Event(devtools::EV_COMBAT, "proj-hit kind=ball target=%08X at=%.0f,%.0f,%.0f fizzle=%d", apCollidee ? apCollidee->GetFormID() : 0,
                    aContactPoint.x, aContactPoint.y, aContactPoint.z, (int)abFizzle);
    TESObjectREFR* target = (TESObjectREFR*)apCollidee;
    if (target && target->IsActor())
    {
        Actor* pact = (Actor*)target;
        if (pact->GetGhost())
            return;
    }
    fScale = (float)GetDominantEffect()->GetArea() * fMagicAreaScale.uValue.f;
    if (fScale > fMagicAreaScaleMax.uValue.f)
        fScale = fMagicAreaScaleMax.uValue.f;
    else if (fScale < fMagicAreaScaleMin.uValue.f)
        fScale = fMagicAreaScaleMin.uValue.f;
    SetLocationOnReference(aContactPoint);
    NiNode* root = (NiNode*)Get3D();
    if (root)
    {
        ApplyCollisionForce(aContactPoint, root->GetWorldTransform().m_Rotate * NiPoint3::UNIT_Y, apTargetBody);
        if (!abFizzle)
        {
            root->SetTranslate(aContactPoint);
            NiAVObject* pareaParticles = root->GetObjectByName("AreaEffect");
            if (pareaParticles)
                pareaParticles->SetScale(fScale);
        }
    }
    if (pSound)
        pSound->Stop();
    UInt8 noEffect = abFizzle;
    if (GetCharController() && !noEffect)
    {
        if (GetCharController()->GetFlags() & bhkCharacterController::DEBUGDISP)
            BuildAreaEffectGeometry();
        CFilter info = GetCharController()->GetCollisionFilter();
        UInt32 filterInfo = info.iFilter | 0x4000;
        bhkCharacterController* controller = GetCharController();
        bhkWorldObject* worldObject = (bhkWorldObject*)(bhkShapePhantom*)controller->GetShapePhantom();
        if (worldObject)
        {
            worldObject->SetCollisionFilter(CFilter(filterInfo));
            worldObject->UpdateCFilter();
        }
    }
    eState = MagicBallProjectile::BALL_STATE_EXPLODING;
    if (!noEffect)
    {
        MagicItem* item = GetSpell();
        MagicCaster* caster = GetCaster();
        caster->FindTargets(item, GetParentCell(), GetLocationOnReference(), this, apCollidee, 0, 1.0f, 1.0f);
        // Game feel: a hostile ball hitting an actor reacts at the contact point, along the flight direction.
        if (apCollidee && apCollidee->IsActor() && GetDominantEffect() && GetDominantEffect()->IsHostile() && root)
            GameFeel::OnSpellHit(caster ? caster->GetCasterStatsObject() : 0, (Actor*)apCollidee, aContactPoint,
                                 root->GetWorldTransform().m_Rotate * NiPoint3::UNIT_Y, (float)GetDominantEffect()->GetMagnitude());
    }
    NiNode* node = (NiNode*)Get3D();
    if (GetAVEffect() && GetAVEffect()->GetEffectID() == 'GDIF')
        ResetAllParticleSystems(node);
    NiTimeController* controllers;
    if (node && (controllers = node->GetControllers()) != 0)
    {
        NiControllerManager* pmanager = controllers->IsKindOf(&NiControllerManager::ms_RTTI) ? (NiControllerManager*)controllers : 0;
        if (pmanager)
        {
            NiControllerSequence* value;
            NiControllerSequence* seq;
            if (pmanager->m_kStringMap.GetAt("SpecialIdle_AreaEffect", value) && (seq = (NiControllerSequence*)value) != 0)
            {
                pmanager->DeactivateAll(0.0f);
                seq->Activate(0, false, 1.0f, 0.0f, 0, false);
                pmanager->SetActive(true);
                seq->SetOffset(-NI_INFINITY);
                if (pLight)
                    pLight->Fade(false, (float)(seq->GetEndKeyTime() * 0.75f));
            }
        }
    }
    AudioManager* paudioManager = appMain->GetAudioManager();
    if (paudioManager && GetAVEffect()->GetAreaSound() && !noEffect)
    {
        UInt32 soundID = GetAVEffect()->GetAreaSound()->GetFormID();
        TESGameSoundHandle* psoundHand = paudioManager->GetSoundHandle(soundID, 0x102, 1);
        if (psoundHand)
        {
            NiPoint3 loc = GetLocationOnReference();
            psoundHand->SetPosition(loc.x, loc.y, loc.z);
            psoundHand->Play(0);
            delete psoundHand;
        }
    }
}

// FUNCTION PC1.2.1 0x00694D20 XB1.2.1 0x8244ECB8 PC1.2 0x00694910 PC1.1 0x0067DEE0 PC1.0 0x0067E200 XB1.0 ?.
MagicBallProjectile::~MagicBallProjectile()
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    if ((GetCaster() ? (TESObjectREFR*)GetCaster()->GetCasterStatsObject() : 0) != pPlayer)
    {
        MagicProjectile::RemoveTrackedProjectile(fMagicTrackingMultBall.uValue.f);
    }
    if (pSound)
    {
        pSound->Stop();
        if (pSound)
        {
            delete pSound;
            pSound = 0;
        }
    }
    delete pLight;
    pLight = 0;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00481810 XB1.2.1 0x821ACFB8 PC1.2 0x00481630 PC1.1 0x0047A3C0 PC1.0 0x0047A510 XB1.0 ?.
template class NiTMap<unsigned int,VertexDist>;

// Constant below the lowest water height.

// Creates the character controller of the ball: a unit sphere phantom at the ball's position in the Havok world of its cell, with the
// spell listener attached; its collision group is the caster's, else that of the ball's own 3D.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00695DC0 XB1.2.1 0x8244EF38 PC1.2 0x00695720 PC1.1 0x0067EA30 PC1.0 0x0067ED50 XB1.0 ?.
void MagicBallProjectile::InitHavok()
{
    if (!pCurrentProcess || pCurrentProcess->GetProcessLevel())
        return;
    bhkCharacterController* pcon = GetCharController();
    TESObjectCELL* pcell = GetParentCell();
    bhkWorld* pw;
    if (pcell)
    {
        if (pcell->GetInterior())
            pw = (bhkWorld*)pcell->GetExtra()->GetBHKWorld();
        else
            pw = TESObjectCELL::ExteriorWorld();
    }
    else
        pw = 0;
    if (!pcon)
    {
        bhkCharacterControllerCinfo info(true);
        info.SetAcrobatics(1.0f);
        info.SetObject(Get3D());
        info.SetPosition(GetLocationOnReference());
        info.pWorld = (bhkWorld*)pw;
        info.SetGravity(0.0f);
        info.SetShape(new bhkSphereShape(1.0f, true));
        info.SetAvoidBox(false);
        if (!pSaveLoadGame->GetLoading())
        {
            UInt32 igroup;
            MagicCaster* pMagicCaster = GetCaster();
            TESObjectREFR* pcasterObject;
            if (pMagicCaster && (pcasterObject = (TESObjectREFR*)pMagicCaster->GetCasterStatsObject()) != 0)
            {
                if (pcasterObject->IsActor())
                    igroup = ((Actor*)pcasterObject)->GetCollisionFilter().GetGroup();
                else
                {
                    bhkCollisionObject* pcol = FindFirstCollisionObject(pcasterObject->Get3D());
                    if (pcol && pcol->spWorldObject)
                        igroup = pcol->GetWorldObject()->GetCollisionFilter().GetGroup();
                    else
                        igroup = GetNewCollisionSystemGroup();
                }
            }
            else
            {
                bhkCollisionObject* pcol = FindFirstCollisionObject(Get3D());
                if (pcol && pcol->spWorldObject)
                    igroup = pcol->GetWorldObject()->GetCollisionFilter().GetGroup();
                else
                    igroup = GetNewCollisionSystemGroup();
            }
            info.SetColFilter(L_SPELL, igroup);
        }
        else
            info.SetColFilter(L_SPELL, 0);
        info.SetStartState(HK_CHARACTER_USER_STATE_1);
        pcon = new bhkCharacterListenerSpell(&info, this);
        pcon->fFallTime = 1.0f;
        pcon->SetQuickSimulate(Main::GetSceneIsComplex());
        pcon->iFlags |= 0x80000;
        this->pCurrentProcess->SetCharController(pcon);
        pcon->SetMOBObject(this);
    }
    if (pcell && pw)
        pcon->fWaterHeight = pcell->GetWaterHeight() * 0.1428767293691635f;
    else
        pcon->fWaterHeight = -4.8618427e+37f;
    hkCharacterProxy* pHkObject = (hkCharacterProxy*)pcon->GethkObject();
    ahkWorld* pWorldObject = (ahkWorld*)(pHkObject ? pHkObject->getShapePhantom() : 0)->getWorld();
    bhkWorld* poldW;
    if (pWorldObject)
        poldW = (bhkWorld*)pWorldObject->getUserData();
    else
        poldW = 0;
    pcon->SetWorld(pw);
    NiNode* pNode = (NiNode*)Get3D();
    if (pcon->GetNiObject() != pNode)
    {
        pcon->SetNiObject(pNode);
        if (pw && pw->bDebugDisplay)
            pcon->BuildDisplayGeometry(0);
        bhkBlendCollisionObject::MoveBipToNonAccum(pNode);
        bhkWorld::SetMotion(pNode, hkMotion::MOTION_KEYFRAMED, true, false);
    }
    NiPoint3 pos = GetLocationOnReference();
    if (poldW != pw)
    {
        if (poldW)
            bhkWorld::RemoveObjects(pNode, true, false);
        pos.z += 8.0f;
    }
    if (pw)
    {
        pcon->SetPosition(pos);
        CFilter kLayer = pcon->GetCollisionFilter();
        pw->AddObjects(pNode, 1, 0, kLayer.iFilter >> 16, 0);
    }
}

namespace BSUtilities { void ProcessSelectiveUpdate(NiAVObject* object); }

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00695010 XB1.2.1 0x8244EDA8 PC1.2 0x00694C00 PC1.1 0x0067DFE0 PC1.0 0x0067E300 XB1.0 ?.
void MagicBallProjectile::Init3D()
{
    NiNode* pn = (NiNode*)Get3D();
    if (!pn)
        return;
    pn->SetScale(fScale);
    pn->SetTranslate(GetLocationOnReference());
    NiPoint3 angle = data.Angle;
    NiMatrix3 rot;
    rot.FromEulerAnglesZXY(angle.z, angle.x, angle.y);
    pn->SetRotate(rot);
    BSUtilities::ProcessSelectiveUpdate(pn);
    NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI,
    pn->GetControllers());
    if (!pmanager)
        return;
    NiControllerSequence* pseq;
    if (!pmanager->m_kStringMap.GetAt("SpecialIdle_Projectile", pseq) || !pseq)
        return;
    pmanager->DeactivateAll(0.0f);
    pseq->Activate(0, 0, 1.0f, 0.0f, 0, 0);
    pmanager->SetActive(true);
    pseq->SetOffset(-NI_INFINITY);
    pn->Update((float)(fCellAppTime - 0.1f), true);
}

// GLOBAL PC1.2.1 0x00B37EE8 XB1.2.1 ? PC1.2 0x00B37EE8 PC1.1 0x00AF75E4 PC1.0 0x00ADE6C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicProjectileBaseSpeed;

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00696250 XB1.2.1 0x8244EAD8 PC1.2 0x00695BB0 PC1.1 0x0067F0C0 PC1.0 0x0067F3E0 XB1.0 ?.
MagicBallProjectile::MagicBallProjectile(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apDominantEffect,
    EffectSetting* apAVEffect, NiPoint3 aOrigin, NiPoint3 aRotation, NiAVObject* apData3D, MagicLight* apLight)
    : MagicProjectile(apCaster, apSpell, apDominantEffect, apAVEffect, aOrigin, aRotation)
{
    MagicLight* pNewLight = apLight;
    fSpeed = GetAVEffect()->GetProjectileSpeed() * fMagicProjectileBaseSpeed.uValue.f;
    eState = MagicBallProjectile::BALL_STATE_CREATION;
    fExplodingAge = 0.0f;
    fScale = 1.0f;
    pSound = 0;
    pLight = 0;
    if (apData3D)
        Set3DSimple(apData3D);
    else
        MagicProjectile::Load3D();
    Init3D();
    MagicBallProjectile::InitHavok();
    hkVector4 initVelocity;
    initVelocity.set(-NI_INFINITY, 0.0f, 0.0f, 0.0f);
    bhkCharacterController* pController = GetCharController();
    hkCharacterProxy* pProxy;
    if (pController && (pProxy = static_cast<hkCharacterProxy*>(pController->GethkObject())) != 0)
        pProxy->setLinearVelocity(initVelocity);
    GetParentCell()->AddReference(this);
    if (GetAVEffect()->GetBoltSound())
    {
        UInt32 isoundFileID = GetAVEffect()->GetBoltSound()->GetFormID();
        if (pSound)
        {
            delete pSound;
            pSound = 0;
        }
        pSound = PlaySoundA(isoundFileID, 1, 0x102, 1);
    }
    if (pNewLight)
    {
        pNewLight->Transfer(this);
        pLight = pNewLight;
    }
    CheckShotBehindWall();
    AddTrackedProjectile(fMagicTrackingMultBall.uValue.f);
    AddChange(CHANGE_REFR_ANIMATION);
}


// Game feel (GameFeel.h): the controller's projectile state keeps the velocity of the previous frame: the vertical
// part always, and for fog projectiles (no gain) the horizontal part too. With a changing speed the kept velocity is
// scaled along here, so the flight stays on its aim line and follows the curve.
void GameFeelKeepProjectileLine(bhkCharacterController* apController, const void* apProjectile, float afAge)
{
    float fratio = GameFeel::ProjectileSpeedRatio(apProjectile, afAge);
    hkCharacterProxy* pproxy;
    if (fratio == 1.0f || !apController || (pproxy = static_cast<hkCharacterProxy*>(apController->GethkObject())) == 0)
        return;
    hkVector4 kvelocity = pproxy->getLinearVelocity();
    if (kvelocity(0) < -100000000.0f)   // the first frame's marker: no velocity yet
        return;
    kvelocity.mul4(fratio);
    pproxy->setLinearVelocity(kvelocity);
}
