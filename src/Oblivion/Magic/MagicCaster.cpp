// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicCaster.cpp).
#include "Oblivion/Misc/GameFeel.h"
#include "DevTools/DevTools.h"
#include "BSHavok/bhkAabbPhantom.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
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
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkAabbPhantom.h>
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
#include "Oblivion/Magic/MagicLight.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/NonActorMagicCaster.h"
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
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/RegionSystem/TESRegion.h"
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
#include "TESShared/TempEffects/BSTempEffectParticle.h"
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
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuestTarget.h"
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
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/GlobalFunc.h"
extern SettingT<GameSettingCollection> fWortcraftFatigueMag;


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005E5630 XB1.2.1 ? PC1.2 0x005E1340 PC1.1 0x005D3C40 PC1.0 0x005D1C40 XB1.0 ?.
float MagicCaster::GetMagicEffectivenessModifier(bool abJustArmor, float afUseThisFatigue)
{
    return 1.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005EA2E0 XB1.2.1 ? PC1.2 0x0066AB60 PC1.1 F0x006542A0 PC1.0 F0x00401600 XB1.0 ?.
void MagicCaster::StartAim()
{
    EndAim();
}

// FUNCTION PC1.2.1 0x00699140 XB1.2.1 ? PC1.2 0x00698AA0 PC1.1 0x00681B20 PC1.0 0x00681E40 XB1.0 ?.
MagicCaster::MagicCaster()
{
    this->eState = MagicCaster::NO_SPELL;
    pLight = 0;
}

// FUNCTION PC1.2.1 0x00699160 XB1.2.1 0x82453248 PC1.2 0x00698AC0 PC1.1 0x006821D0 PC1.0 0x006824E0 XB1.0 ?.
MagicCaster::~MagicCaster()
{
    if (pLight)
        delete pLight;
    pLight = 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00699050 XB1.2.1 0x824532B0 PC1.2 0x006989B0 PC1.1 0x00681B40 PC1.0 0x00681E60 XB1.0 ?.
CPP_INLINE Actor* MagicCaster::GetCasterAsActor()
{
    TESObjectREFR* pref = (TESObjectREFR*)GetCasterStatsObject();
    return pref && pref->IsActor() ? static_cast<Actor*>(this) : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00699190 XB1.2.1 0x82453318 PC1.2 0x00698AF0 PC1.1 0x00682200 PC1.0 0x00682510 XB1.0 ?.
bool MagicCaster::CastSpell(MagicItem* apSpell, MagicTarget* apDesiredTarget, bool abLoadCast)
{
    if (apSpell->IsDisabled())
    {
        eState = MagicCaster::ERR_SPELL_DISABLED;
        return false;
    }
    switch (apSpell->GetSpellType())
    {
    case MagicSystem::DISEASE:
        TransferDisease(dynamic_cast<SpellItem*>(apSpell), (MagicTarget*)apDesiredTarget, abLoadCast);
#ifdef VIBLIVION_OBSE
        OBSEHooks::MagicCast(this, apSpell, apDesiredTarget);
#endif
        return true;
    case MagicSystem::ABILITY:
        CastAbility(dynamic_cast<SpellItem*>(apSpell), abLoadCast);
#ifdef VIBLIVION_OBSE
        OBSEHooks::MagicCast(this, apSpell, apDesiredTarget);
#endif
        return true;
    }
    if (GetCurrentSpell())
    {
        this->eState = MagicCaster::ERR_ALREADY_CASTING;
        return false;
    }
    SetCurrentSpell(apSpell);
    SetDesiredTarget(apDesiredTarget);
    if (apSpell->HasTargetEffect() && apDesiredTarget)
        StartAim();
    else
        StartCast();
#ifdef VIBLIVION_OBSE
    OBSEHooks::MagicCast(this, apSpell, apDesiredTarget);
#endif
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069BE00 XB1.2.1 0x82453558 PC1.2 0x0069B760 PC1.1 0x006843F0 PC1.0 0x00684700 XB1.0 ?.
void MagicCaster::CastAbility(SpellItem* apSpell, bool abLoadCast)
{
    if (apSpell->GetSpellType() == MagicSystem::ABILITY)
    {
        SetCurrentSpell(apSpell);
        FindTargets(0.0f, 0, abLoadCast);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069BE40 XB1.2.1 0x824535C8 PC1.2 0x0069B7A0 PC1.1 0x00684430 PC1.0 0x00684740 XB1.0 ?.
void MagicCaster::TransferDisease(SpellItem* apSpell, MagicTarget* apDesiredTarget, bool abLoadCast)
{
    if (apSpell->GetSpellType() == MagicSystem::DISEASE && apDesiredTarget)
    {
        SetCurrentSpell(apSpell);
        FindTargets(0.0f, 0, abLoadCast);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069BE90 XB1.2.1 0x82453640 PC1.2 0x0069B7F0 PC1.1 0x00684470 PC1.0 0x00684780 XB1.0 ?.
void MagicCaster::CastWornEnchantment(MagicItem* apSpell, TESBoundObject* apSource, bool abLoadCast)
{
    if (apSpell)
    {
        SetCurrentSpell(apSpell);
        FindTargets(0.0f, apSource, abLoadCast);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00699DA0 XB1.2.1 0x82453940 PC1.2 0x00699700 PC1.1 0x00682CD0 PC1.0 0x00682FE0 XB1.0 ?.
void MagicCaster::InterruptCast()
{
    Actor* pcasterActor = GetCasterAsActor();
    bool bremoved = false;
    if (pcasterActor)
    {
        NiNode* pnode = pcasterActor->GetMagicNode();
        if (pnode && pnode->m_kChildren.m_usESize > 0)
        {
            bremoved = true;
            pnode->RemoveAllChildren();
        }
        if (pLight)
            delete pLight;
        pLight = 0;
    }
    if (GetCurrentSpell())
    {
        eState = MagicCaster::ERR_CANNOT_CAST;
        SpellCast(GetCurrentSpell(), false);
        if (bremoved)
        {
            EffectSetting* pes = GetCurrentSpell()->GetAVEffect((MagicSystem::Range)0);
            if (pes && pes->cModel.Length() > 0)
                pModelLoader->ReleaseModel(pes->GetModel(), 0, 1);
        }
        SetCurrentSpell(0);
        SetDesiredTarget(0);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006992A0 XB1.2.1 0x82453AE0 PC1.2 0x00698C00 PC1.1 0x006822F0 PC1.0 0x00682600 XB1.0 ?.
bool MagicCaster::TargetSelf(ActiveEffect* apActiveEffect)
{
    bool bresult = false;
    MagicTarget* ptarget = dynamic_cast<MagicTarget*>(this);
    if (ptarget)
    {
        bresult = AddTarget(ptarget, NiPoint3::ZERO, GetCurrentSpell(), apActiveEffect, false);
    }
    return bresult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00699090 XB1.2.1 0x82453B70 PC1.2 0x006989F0 PC1.1 0x00681B80 PC1.0 0x00681EA0 XB1.0 ?.
ActiveEffect* MagicCaster::CreateActiveEffect(MagicItem* apSpell, EffectItem* apEffectItem, TESBoundObject* apSource)
{
    return ActiveEffect::Activate(this, apSpell, apEffectItem, apSource);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00699500 XB1.2.1 0x82455168 PC1.2 0x00698E60 PC1.1 0x00682540 PC1.0 0x00682850 XB1.0 ?.
MagicTarget* MagicCaster::GetTouchTarget()
{
    Actor* pactor = GetCasterAsActor();
    float freach = pactor ? pactor->GetReach() * pactor->GetScale() : fCombatDistance.uValue.f;
    TESObjectREFR* pcaster = pactor ? pactor : (TESObjectREFR*)GetCasterStatsObject();
    Actor* pclosestTarget = 0;
    float fclosestDelta = 3.402823466e38f;
    if (CombatController::GetDistanceBetweenFacingActors(pcaster, pPlayer, 0) <= freach)
    {
        float fdelta = 3.402823466e38f;
        if (!pactor || CombatController::IsTargetWithinStrikeAngle(pactor, pPlayer, &fdelta))
        {
            if (fdelta <= fclosestDelta)
            {
                pclosestTarget = pPlayer;
                fclosestDelta = fdelta;
            }
        }
    }
    BSSimpleList<MobileObject*>* plist = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
    while (plist && !plist->IsEmpty())
    {
        MobileObject* pmob = plist->m_item;
        Actor* ptargetActor = (Actor*)pmob;
        if (!ptargetActor || !ptargetActor->IsActor())
            ptargetActor = 0;
        plist = plist->m_pkNext;
        BSSimpleList<Actor*>* ptempfollower = 0;
        while (ptargetActor)
        {
            if (ptargetActor != pcaster && !ptargetActor->IsDead(false) && ptargetActor->Get3D()
                && CombatController::GetDistanceBetweenFacingActors(pcaster, ptargetActor, 0) <= freach)
            {
                float fdelta = 3.402823466e38f;
                if (!pactor || CombatController::IsTargetWithinStrikeAngle(pactor, ptargetActor, &fdelta))
                {
                    if (fdelta <= fclosestDelta)
                    {
                        pclosestTarget = ptargetActor;
                        fclosestDelta = fdelta;
                    }
                }
            }
            if (!ptempfollower || !ptempfollower->GetItem())
                break;
            ptargetActor = dynamic_cast<Character*>(ptempfollower->m_item);
            ptempfollower = ptempfollower->m_pkNext;
            while (ptargetActor)
            {
                if (ptargetActor->GetCurrentAIProcess() && !ptargetActor->GetCurrentAIProcess()->GetProcessLevel())
                    break;
                if (!ptempfollower)
                {
                    ptargetActor = 0;
                    break;
                }
                ptargetActor = dynamic_cast<Character*>(ptempfollower->GetItem());
                ptempfollower = ptempfollower->GetNext();
            }
        }
    }
    if (pclosestTarget)
        return pclosestTarget;
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00699C10 XB1.2.1 0x82459B70 PC1.2 0x00699570 PC1.1 0x00681FD0 PC1.0 0x006822F0 XB1.0 ?.
void MagicCaster::UpdateLight(float afDelta)
{
    if (pLight)
    {
        pLight->Update(afDelta);
        if (!GetCurrentSpell())
        {
            if (!pLight->IsFading())
            {
                delete pLight;
                pLight = 0;
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00699080 XB1.2.1 ? PC1.2 0x006989E0 PC1.1 0x00681B70 PC1.0 0x00681E90 XB1.0 ?.
void MagicCaster::UpdateCaster(float afSecondsElapsed)
{
    GetCurrentSpell();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00699C70 XB1.2.1 0x824566D0 PC1.2 0x006995D0 PC1.1 0x00682030 PC1.0 0x00682350 XB1.0 ?.
UInt32 MagicCaster::GetMagicCasterFormID()
{
    Actor* pactor = GetCasterAsActor();
    NonActorMagicCaster* pnonactorCaster = dynamic_cast<NonActorMagicCaster*>(this);
    if (pactor)
        return pactor->GetFormID();
    if (pnonactorCaster)
    {
        MagicCaster* base = pnonactorCaster;
        if (base->GetCasterStatsObject())
            return ((TESForm*)base->GetCasterStatsObject())->GetFormID();
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006990E0 XB1.2.1 0x82456780 PC1.2 0x00698A40 PC1.1 0x006820A0 PC1.0 0x006823C0 XB1.0 ?.
MagicCaster* MagicCaster::GetMagicCasterByNumericID(UInt32 aiFormID)
{
    TESForm* pform = TESForm::GetFormByNumericID(aiFormID);
    if (pform)
    {
        TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(pform);
        if (pref)
            return pref->GetMagicCaster();
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00699120 XB1.2.1 0x82456818 PC1.2 0x00698A80 PC1.1 0x006820E0 PC1.0 0x00682400 XB1.0 ?.
bool MagicCaster::CheckCast(MagicItem* apSpell, float* afEffectStrength, MagicItem::CannotCastReason* apReason, bool abUseBaseMagicka)
{
    if (afEffectStrength)
        *afEffectStrength = 1.0f;
    if (apReason)
        *apReason = MagicItem::NOCAST_OK;
    return true;
}

// GLOBAL PC1.2.1 0x00B37DB8 XB1.2.1 0x82A72D84 PC1.2 0x00B37DB8 PC1.1 0x00AF7400 PC1.0 0x00ADE338 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069AC50 XB1.2.1 0x82456848 PC1.2 0x0069A5B0 PC1.1 0x00683090 PC1.0 0x006833A0 XB1.0 ?.
void MagicCaster::FindExplosionLOS(MagicItem* apSpell, MagicSystem::Range aeRange, NiPoint3 aSpellLocation, BSSimpleList<MobileObject*>* apActorList)
{
    if (!apActorList)
        return;
    SInt32 ihighestArea = 0;
    if (!apSpell)
        return;
    EffectItemList* plist = apSpell;
    while (plist && !plist->IsEmpty())
    {
        EffectItem* peffect = plist->m_item;
        if (peffect && peffect->data.iRange == aeRange && peffect->GetArea() > ihighestArea)
            ihighestArea = peffect->GetArea();
        plist = static_cast<EffectItemList*>(plist->m_pkNext);
    }
    if (!ihighestArea)
        return;
    SpellItem* pspell = dynamic_cast<SpellItem*>(apSpell);
    bool bignoreLOS = pspell && (pspell->data.iFlags & SpellItem::IGNORE_LOS_CHECK);
    float farea = ihighestArea * fMagicUnitsPerFoot.uValue.f;
    Actor* pcasterActor = GetCasterAsActor();
    for (BSSimpleList<MobileObject*>* pmob = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); pmob; pmob = pmob->m_pkNext)
    {
        if (!pmob->GetItem())
            break;
        MobileObject* pitem = pmob->m_item;
        BSSimpleList<Actor*>* ptempfollower = 0;
        for (;;)
        {
            MagicTarget* ptarget = pitem->GetMagicTarget();
            bool bitemMatchesTarget = false;
            Actor* ptargetActor = dynamic_cast<Actor*>(pitem);
            if (pcasterActor)
                bitemMatchesTarget = ptargetActor == pcasterActor;
            if (ptarget && !bitemMatchesTarget && pitem->Get3D() && pitem->GetDistanceFromPoint(aSpellLocation) <= farea
                && !(ptargetActor && ptargetActor->GetGhost()) && (bignoreLOS || RunExplosionLOSPick(aSpellLocation, ptargetActor)))
                apActorList->AddHead(ptargetActor);
            if (!ptempfollower || !ptempfollower->GetItem())
                break;
            Character* pCharacter = dynamic_cast<Character*>(ptempfollower->m_item);
            ptempfollower = ptempfollower->m_pkNext;
            while (pCharacter)
            {
                if (pCharacter->GetCurrentAIProcess() && !pCharacter->GetCurrentAIProcess()->GetProcessLevel())
                    break;
                if (!ptempfollower)
                {
                    pCharacter = 0;
                    break;
                }
                Actor* pNextActor = ptempfollower->m_item;
                pCharacter = dynamic_cast<Character*>(pNextActor);
                ptempfollower = ptempfollower->m_pkNext;
            }
            if (!pCharacter)
                break;
            pitem = pCharacter;
        }
    }
    if (pPlayer != pcasterActor && pPlayer->Get3D() && pPlayer->GetDistanceFromPoint(aSpellLocation) <= farea && !pPlayer->GetGhost()
        && (bignoreLOS || RunExplosionLOSPick(aSpellLocation, pPlayer)))
        apActorList->AddHead(pPlayer);
}

// Converts a Havok vector to a Gamebryo point.

// GLOBAL PC1.2.1 0x00B37DB8 XB1.2.1 0x82A72D84 PC1.2 0x00B37DB8 PC1.1 0x00AF7400 PC1.0 0x00ADE338 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;
// GLOBAL PC1.2.1 0x00B37E98 XB1.2.1 ? PC1.2 0x00B37E98 PC1.1 0x00AF75CC PC1.0 0x00ADE2E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicExplosionPowerMax;
// GLOBAL PC1.2.1 0x00B37EC8 XB1.2.1 ? PC1.2 0x00B37EC8 PC1.1 0x00AF7204 PC1.0 0x00ADE320 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicExplosionClutterMult;

// Pushes a rigid body away from an effect origin.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00699760 XB1.2.1 0x82455BE8 PC1.2 0x006990C0 PC1.1 0x00681BC0 PC1.0 0x00681EE0 XB1.0 ?.
void MagicCaster::ExplodeRigidBody(hkRigidBody* apRigidBody, NiPoint3 aSourceLoc, EffectItem* apDominantEffect, float afSpellCost)
{
    NiPoint3 kPos;
    HK2NI(&kPos, &apRigidBody->getCenterOfMassInWorld());
    NiPoint3 direction = kPos - aSourceLoc;
    float fmagnitude = MagicFormulas::CheckExplosionStrength((SInt32)afSpellCost, (SInt32)(apDominantEffect->GetArea() * fMagicUnitsPerFoot.uValue.f), direction.Unitize(), 0, 0, 0.0f);
    if (!(fmagnitude > 0.0f))
        return;
    if (fmagnitude > fMagicExplosionPowerMax.uValue.f)
        fmagnitude = fMagicExplosionPowerMax.uValue.f;
    fmagnitude *= fMagicExplosionClutterMult.uValue.f;
    direction[2] += 0.5f;
    {
        NiPoint3 forceNI = direction * fmagnitude;
        hkVector4 forceHK;
        forceHK(0) = (float)(forceNI.x * 0.1428767293691635f);
        forceHK(1) = (float)(forceNI.y * 0.1428767293691635f);
        forceHK(2) = (float)(forceNI.z * 0.1428767293691635f);
        float fMass = apRigidBody->getRigidMotion()->getMass();
        forceHK.mul4(fMass);
        apRigidBody->activate();
        apRigidBody->activate();
        apRigidBody->getRigidMotion()->applyLinearImpulse(forceHK);
    }
}

// GLOBAL PC1.2.1 0x00B37E90 XB1.2.1 ? PC1.2 0x00B37E90 PC1.1 0x00AF72EC PC1.0 0x00ADE3F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicExplosionPowerMin;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00699EB0 XB1.2.1 0x82455448 PC1.2 0x00699810 PC1.1 0x00682780 PC1.0 0x00682A90 XB1.0 ?.
bool MagicCaster::CheckWillKill(MagicTarget* apTarget, MagicItem* apSpell)
{
    if (!apTarget || !apSpell)
        return false;
    if (!apTarget->GetTargetStatsObject())
        return false;
    if (!apTarget->GetTargetStatsObject()->IsActor())
        return false;
    if (!apTarget->GetTargetStatsObject()->Get3D())
        return false;
    if (!apSpell->IsHostile())
        return false;
    Actor* pcaster = GetCasterAsActor();
    Actor* pactor = (Actor*)apTarget->GetTargetStatsObject();
    float fcurrentHealth = pactor->GetHealth();
    BSSimpleList<ActiveEffect*>* plist = apTarget->GetActiveEffectList();
    float fdamage = 0.0f;
    while (plist && !plist->IsEmpty())
    {
        ActiveEffect* peffect = plist->GetItem();
        if (peffect && peffect->GetSpell() == apSpell)
        {
            EffectItem* pItem = peffect->GetEffectItem();
            EffectSetting* pes = pItem->GetEffectSetting();
            SInt32 eactorValue = pes->IsFlagSet(EffectSetting::FIXED_ACTOR_VALUE) ? pes->data.iAssociatedItem : pItem->GetActorValueIndex();
            if (eactorValue == ActorValue::HEALTH && pes->IsFlagSet(EffectSetting::DETRIMENTAL) && !pes->IsFlagSet(EffectSetting::RECOVER))
            {
                float famount = peffect->GetMagnitude();
                if (peffect->GetDuration() > 0.0f)
                    famount = NiMin(4.0f, NiMax(0.0f, peffect->GetDuration())) * famount;
                fdamage += famount;
            }
        }
        plist = plist->GetNext();
    }
    return -pactor->DifficultyLevelAdjustHealthModifier(-fdamage, pcaster) >= fcurrentHealth ? true : false;
}

// Applies the area knockback of an effect at a point: pushes the rigid bodies inside its radius away and hits
// every listed actor and the player in range (except the caster) with the explosion.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069A750 XB1.2.1 0x82455660 PC1.2 0x0069A0B0 PC1.1 0x00683370 PC1.0 0x00683680 XB1.0 ?.
void MagicCaster::DoExplosion(NiPoint3 aSourceLoc, TESObjectCELL* apCell, MagicItem* apSpell, EffectItem* apDominantEffect,
    BSSimpleList<MobileObject*>* aTargetList, float afPowerScale, float afAreaScale)
{
    if (!(((apDominantEffect->GetEffectSetting()->data.iFlags & EffectSetting::HAVOK_EXPLOSION) ? true : false)))
        return;
    float farea = apDominantEffect->GetArea() * fMagicUnitsPerFoot.uValue.f * afAreaScale;
    if (!(farea > 0.0f))
        return;
    float fspellCost = MagicFormulas::GetMagicEffectCost(apDominantEffect->GetEffectSetting()->GetBaseCost(), apDominantEffect->GetArea(),
        (SInt32)(apDominantEffect->GetDuration() * afPowerScale), (SInt32)(apDominantEffect->GetMagnitude() * afPowerScale), apDominantEffect->GetRange() == 2);
    float fareahalf = farea * 0.5f;
    hkAabbPhantomCinfo info;
    NiPoint3 kMin = aSourceLoc + NiPoint3(-fareahalf, -fareahalf, -fareahalf);
    info.aabb.m_min(0) = NI2HK(kMin.x);
    info.aabb.m_min(1) = NI2HK(kMin.y);
    info.aabb.m_min(2) = NI2HK(kMin.z);
    NiPoint3 kMax = aSourceLoc + NiPoint3(fareahalf, fareahalf, fareahalf);
    info.aabb.m_max(0) = NI2HK(kMax.x);
    info.aabb.m_max(1) = NI2HK(kMax.y);
    info.aabb.m_max(2) = NI2HK(kMax.z);
    info.m_collisionFilterInfo = (bhkCollisionFilter::GetNewSystemGroup() << 16) | 0x1E;
    bhkAabbPhantom pphantom(&info);
    bhkWorld* pw = apCell->GetInterior() ? (bhkWorld*)apCell->GetExtra()->GetBHKWorld() : ((bhkWorld*)TESObjectCELL::spExteriorWorld);
    pphantom.Add(pw);
    hkAabbPhantom* pHkPhantom = (hkAabbPhantom*)pphantom.GethkObject();
    hkArray<hkCollidable*>& kOverlaps = pHkPhantom ? pHkPhantom->getOverlappingCollidables()
        : *(hkArray<hkCollidable*>*)0;
    for (int i = 0; i < kOverlaps.getSize(); i++)
    {
        hkRigidBody* rb = hkGetRigidBody(kOverlaps[i]);
        if (rb)
            MagicCaster::ExplodeRigidBody(rb, aSourceLoc, apDominantEffect, fspellCost);
    }
    pphantom.Remove();
    BSSimpleList<MobileObject*>* pmob = aTargetList;
    Actor* pcasterActor = GetCasterAsActor();
    while (pmob && pmob->GetItem())
    {
        MobileObject* pitem = pmob->GetItem();
        Actor* ptargetActor = pitem->IsActor() ? (Actor*)pitem : 0;
        if (ptargetActor && ptargetActor != pcasterActor && ptargetActor->Get3D())
        {
            float fdistance = ptargetActor->GetDistanceFromPoint(aSourceLoc);
            if (fdistance <= farea && !ptargetActor->IsDead(false) && !ptargetActor->GetGhost() && CheckWillKill(ptargetActor, apSpell))
                ExplodeActor(ptargetActor, aSourceLoc, apDominantEffect, fspellCost);
        }
        pmob = pmob->GetNext();
    }
    if (pPlayer && pPlayer != pcasterActor && pPlayer->Get3D())
    {
        float fdistance = pPlayer->GetDistanceFromPoint(aSourceLoc);
        if (fdistance <= farea && !pPlayer->IsDead(false) && !pPlayer->GetGhost() && CheckWillKill(pPlayer, apSpell))
            ExplodeActor(pPlayer, aSourceLoc, apDominantEffect, fspellCost);
    }
}

// Knocks an actor back or hits it with an explosion.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00699900 XB1.2.1 0x82455E08 PC1.2 0x00699260 PC1.1 0x00681D10 PC1.0 0x00682030 XB1.0 ?.
void MagicCaster::ExplodeActor(Actor* apTargetActor, NiPoint3 aSourceLoc, EffectItem* apDominantEffect, float afSpellCost)
{
    float fActorHeight = apTargetActor->GetBoundMax().z - apTargetActor->GetBoundMin().z;
    NiPoint3 targetCenter = apTargetActor->GetLocationOnReference();
    targetCenter.z = fActorHeight * 0.75f + targetCenter.z;
    NiPoint3 direction;
    direction.x = targetCenter.x - aSourceLoc.x;
    direction.y = targetCenter.y - aSourceLoc.y;
    direction.z = targetCenter.z - aSourceLoc.z;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON) // 1.0/1.1: float length
    float fmagnitude = MagicFormulas::CheckExplosionStrength((SInt32)afSpellCost, (SInt32)(apDominantEffect->GetArea() * fMagicUnitsPerFoot.uValue.f),
        direction.Length(), apTargetActor->GetActorValue(ActorValue::AGILITY),
#else
    double dY = direction.y;
    double dX = direction.x;
    double dZ = direction.z;
    float fmagnitude = MagicFormulas::CheckExplosionStrength((SInt32)afSpellCost, (SInt32)(apDominantEffect->GetArea() * fMagicUnitsPerFoot.uValue.f),
        (float)sqrt((float)(dX * dX + dY * dY + dZ * dZ)), apTargetActor->GetActorValue(ActorValue::AGILITY),
#endif
        apTargetActor->GetActorValue(ActorValue::LUCK), apTargetActor->GetFatiguePercentage());
    if (fmagnitude > fMagicExplosionPowerMax.uValue.f)
        fmagnitude = fMagicExplosionPowerMax.uValue.f;
    if (fmagnitude > fMagicExplosionPowerMin.uValue.f)
        apTargetActor->GetCurrentAIProcess()->KnockExplosion(apTargetActor, aSourceLoc, fmagnitude);
    else
    {
        if (!(fmagnitude > 0.0f))
            return;
        Actor* pcasterActor = GetCasterAsActor();
        if (pcasterActor)
        {
            NiPoint3 transformedSourceLoc = NiPoint3::UNIT_Y;
            NiPoint3 transformedTargetLoc = NiPoint3::ZERO;
            NiNode* pNode = (NiNode*)pcasterActor->Get3D();
            if (pNode)
            {
                NiTransform t;
                pNode->GetWorldTransform().Invert(t);
                transformedSourceLoc = t * *(NiPoint3*)&aSourceLoc.x;
                transformedTargetLoc = t * targetCenter;
            }
            apTargetActor->HitMe(pcasterActor, fmagnitude * 2.0f, 0.0f, transformedTargetLoc, transformedSourceLoc);
        }
    }
    if (fmagnitude > 0.0f && CombatController::GetShowVerboseMessages())
        Interface::PrintLine("An explosion of %.1f magnitude hits %.20s!", (double)fmagnitude, apTargetActor->GetFullName());
}

// GLOBAL PC1.2.1 0x00B37EE8 XB1.2.1 ? PC1.2 0x00B37EE8 PC1.1 0x00AF75E4 PC1.0 0x00ADE6C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicProjectileBaseSpeed;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069BEC0 XB1.2.1 0x82453690 PC1.2 0x0069B820 PC1.1 0x006844A0 PC1.0 0x006847B0 XB1.0 ?.
void MagicCaster::ReleaseCast(TESBoundObject* apSource)
{
    if (!GetCurrentSpell())
        return;
    MagicItem::CannotCastReason ereason;
    float feffectStrength = 0.0f;
    MagicItem* pspell = GetCurrentSpell();
    IngredientItem* pingredient = dynamic_cast<IngredientItem*>(pspell);
    ereason = MagicItem::NOCAST_OK;
    if (!CheckCast((MagicItem*)GetCurrentSpell(), &feffectStrength, &ereason, false))
    {
        Actor* pcasterActor = GetCasterAsActor();
        EffectSetting* pavEffect = GetCurrentSpell()->GetAVEffect((MagicSystem::Range)0);
        if (pcasterActor && pavEffect)
        {
            TESSound* pfailSound = MagicSystem::GetMagicFailureSound(pavEffect->GetMagicSchool());
            if (pfailSound)
            {
                char* psoundFilename = (char*)pfailSound->GetFilename();
                if (!pingredient)
                    pcasterActor->PlaySound(psoundFilename ? psoundFilename : (char*)"", 0, 0x102);
            }
        }
        BSStringT<char> failureReason = GetCurrentSpell()->GetCannotCastString((MagicItem::CannotCastReason)ereason);
        if (pcasterActor && pcasterActor->IsPc() && (!pingredient || pingredient->IsFood()))
            Interface::ShowText(failureReason.String(), 0, 1, -1.0f);
        eState = MagicCaster::ERR_CANNOT_CAST;
        SpellCast(GetCurrentSpell(), false);
        SetCurrentSpell(0);
        SetDesiredTarget(0);
        return;
    }
    this->eState = MagicCaster::RELEASE;
    MagicItem* puseSpell = GetCurrentSpell();
    devtools::Event(devtools::EV_COMBAT, "cast-release ref=%08X", GetCasterStatsObject() ? GetCasterStatsObject()->GetFormID() : 0);
    FindTargets(feffectStrength, apSource, 0);
    SpellCast(puseSpell, true);
    GameFeel::OnCastRelease(GetCasterStatsObject());   // game feel: camera kick and FOV pulse for the player
    if (pLight)
        pLight->Fade(0, 0.75f);
}

// Applies the self-targeted teleport effects of the current spell and launches its projectile from the
// caster's magic node towards the desired target.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069A060 XB1.2.1 0x82456168 PC1.2 0x006999C0 PC1.1 0x00682900 PC1.0 0x00682C10 XB1.0 ?.
void MagicCaster::FireProjectile()
{
    if (!GetCurrentSpell())
        return;
    TESObjectREFR* pcasterObject = (TESObjectREFR*)GetCasterStatsObject();
    Actor* pcasterActor = GetCasterAsActor();
    TESObjectREFR* ptargetObject = GetDesiredTarget() ? ((MagicTarget*)GetDesiredTarget())->GetTargetStatsObject() : 0;
    EffectItem* pcostliestTargetEffect = GetCurrentSpell()->GetCostliestEffect((MagicSystem::Range)2, false);
    EffectSetting* pavEffect = GetCurrentSpell()->GetAVEffect((MagicSystem::Range)0);
    if (!pcostliestTargetEffect || !pcasterObject)
        return;
    bool blaunch = true;
    if (GetCurrentSpell()->HasEffect(MagicSystem::TELEKINESIS, ActorValue::ACTOR_VALUE_COUNT))
    {
        blaunch = false;
        MagicItem* pSpell = GetCurrentSpell();
        if (pSpell)
        {
            for (EffectItemList* plist = pSpell; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
            {
                EffectItem* pitem = plist->m_item;
                if (pitem)
                {
                    if (pitem->data.iEffectID == 'ELET')
                    {
                        ActiveEffect* pactiveEffect = CreateActiveEffect(GetCurrentSpell(), pitem, 0);
                        TargetSelf(pactiveEffect);
                    }
                    else
                        blaunch = true;
                }
            }
        }
    }
    NiPoint3 vect = NiPoint3::ZERO;
    NiPoint3 kRot = NiPoint3::ZERO;
    NiPoint3 origin;
    if (pcasterActor)
    {
        kRot.z = pcasterActor->GetHeading();
        kRot.x = pcasterActor->GetAngleX();
        origin = pcasterObject->GetLocationOnReference();
        float casterHeight = pcasterObject->GetBoundMax().z - pcasterObject->GetBoundMin().z;
        vect.z = casterHeight * 0.7f;
        origin += vect;
    }
    else
    {
        float fspeed = pavEffect->data.fSpeed * fMagicProjectileBaseSpeed.uValue.f;
        const NiPoint3& angle = pcasterObject->GetData()->Angle;
        kRot = CombatController::GetAngleToProjectedTarget(pcasterObject, ptargetObject, fspeed, 0.0f, ACTOR_SEGMENT_INVIEW_TOP) + angle;
        origin = pcasterObject->GetLocationOnReference();
        origin.z += (pcasterObject->GetBoundMax().z - pcasterObject->GetBoundMin().z) * 0.5f;
    }
    NiNode* pmagicNode = GetMagicNode();
    if (pmagicNode)
        origin = pmagicNode->GetWorldTranslate();
    if (this != (pPlayer ? static_cast<MagicCaster*>(pPlayer) : 0) && pcasterActor && ptargetObject)
    {
        float fspeed = (pavEffect ? pavEffect->data.fSpeed : 1.0f)
            * *fMagicProjectileBaseSpeed.GetFloatPtr();
        CombatController* pcombat = pcasterActor->GetCombatController();
        ACTOR_SEGMENT_INVIEW segment = pcombat ? pcombat->GetTargetSegmentInView() : (ACTOR_SEGMENT_INVIEW)1;
        kRot = CombatController::GetAngleToProjectedTarget(origin, ptargetObject, fspeed, 0.0f, segment);
    }
    if (blaunch)
    {
        devtools::Event(devtools::EV_COMBAT, "proj-launch speed=%.0f origin=%.0f,%.0f,%.0f pitch=%.1f heading=%.1f",
                        (pavEffect ? pavEffect->data.fSpeed : 1.0f) * *fMagicProjectileBaseSpeed.GetFloatPtr(), origin.x, origin.y, origin.z,
                        kRot.x * 57.29578f, kRot.z * 57.29578f);
        MagicProjectile::Launch(this, 0, pLight, GetCurrentSpell(), pcostliestTargetEffect, pavEffect, origin, kRot);
        pLight = 0;
    }
    if (pLight)
        delete pLight;
    pLight = 0;
}

// Whether an actor is in line of sight of a point: picks from the point to the middle of the actor in a world
// where the pick layer only collides with static geometry. True when nothing is in the way.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069A490 XB1.2.1 0x82456CB0 PC1.2 0x00699DF0 PC1.1 0x00682DD0 PC1.0 0x006830E0 XB1.0 ?.
bool MagicCaster::RunExplosionLOSPick(NiPoint3 aLocation, Actor* apTarget)
{
    if (!apTarget)
        return false;
    bhkWorld* pw = 0;
    if (apTarget->GetParentCell())
    {
        TESObjectCELL* pCell = apTarget->GetParentCell();
        if (pCell->GetInterior())
            pw = (bhkWorld*)pCell->GetExtra()->GetBHKWorld();
        else
            pw = (bhkWorld*)TESObjectCELL::spExteriorWorld;
    }
    if (!pw)
        return false;
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_STATIC, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_STAIRS, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_ANIMSTATIC, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_TRANSPARENT, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_CLUTTER, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_WEAPON, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_PROJECTILE, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_SPELL, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_BIPED, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_TREES, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_PROPS, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_WATER, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_TRIGGER, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_TERRAIN, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_TRAP, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_NONCOLLIDABLE, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_CLOUDTRAP, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_GROUND, true);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_PORTAL, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_CHARCONTROLLER, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_AVOIDBOX, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_CAMERA, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_LOS, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_PATHINGPICK, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_CUSTOMPICK1, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_CUSTOMPICK2, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_SPELLEXPLOSION, false);
    bhkCollisionFilter::SetLayerCollision(L_CUSTOMPICK1, L_DROPPINGPICK, false);
    NiPoint3 targetLocation = apTarget->GetLocationOnReference();
    targetLocation.z = (float)(apTarget->GetHeight() * 0.5f + targetLocation.z);
    bhkPickData pd;
    CFilter fltr(0x1C);
    if (apTarget->GetCharController())
        fltr.SetGroup(apTarget->GetCharController()->GetCollisionGroup());
    else
        fltr.SetGroup(bhkCollisionFilter::GetNewSystemGroup());
    pd.m_filterInfo = fltr.iFilter;
    pd.SetFrom(aLocation);
    pd.SetTo(targetLocation);
    return !pw->PickObject(pd);
}

// Casts the area effects of a magic item at a point: applies each target-range effect to the struck target
// (training the caster's skill once) and to every actor in the explosion, then spawns the fog cloud or the
// struck-actor area visual. Arguments named from use.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069BA90 XB1.2.1 0x82454D10 PC1.2 0x0069B3F0 PC1.1 0x006840B0 PC1.0 0x006843C0 XB1.0 ?.
void MagicCaster::FindTargets(MagicItem* apSpell, TESObjectCELL* apCell, NiPoint3 aLocation, MagicProjectile* apProjectile,
    TESObjectREFR* apCollidee, bool abLoadCast, float afPowerScale, float afAreaScale)
{
    MagicProjectile* pProjectile = (MagicProjectile*)apProjectile;
    TESObjectREFR* pexplosionTarget = (TESObjectREFR*)apCollidee;
    EffectItemList* plist = apSpell ? apSpell : 0;
    float fScale;
    if (!apSpell->GetSpellType())
        fScale = GetMagicEffectivenessModifier(false, 0.0f);
    else
        fScale = 1.0f;
    fScale = fScale * afPowerScale;
    EffectItem* pDominantTargetEffect = apSpell->GetCostliestEffect((MagicSystem::Range)2, false);
    BSSimpleList<MobileObject*> TargetList;
    TargetList.RemoveAll();
    FindExplosionLOS(apSpell, (MagicSystem::Range)2, aLocation, &TargetList);
    bool bskillUsed = false;
    while (plist)
    {
        EffectItem* peffect = plist->m_item;
        if (peffect && peffect->data.iRange == 2 && peffect->data.iEffectID != 'ELET')
        {
            ActiveEffect* pactiveEffect = CreateActiveEffect(apSpell, peffect, 0);
            if (peffect != pDominantTargetEffect)
            {
                pactiveEffect->ForceNoHitEffect();
                pactiveEffect->SetFlag(ActiveEffect::NO_SOUND);
            }
            pactiveEffect->AdjustEffectiveness(fScale);
            MagicTarget* ptarget;
            if (pexplosionTarget)
            {
                if (pexplosionTarget->GetMagicTarget() && pexplosionTarget != (TESObjectREFR*)GetCasterStatsObject()
                    && (!pProjectile || pProjectile->CheckAddTarget(pexplosionTarget->GetMagicTarget(), pactiveEffect))
                    && pexplosionTarget->GetMagicTarget()->AddTarget(this, apSpell, pactiveEffect, false))
                {
                    MagicCaster* pmagicCaster = pProjectile->GetCaster();
                    Actor* pcasterActor = pmagicCaster ? pmagicCaster->GetCasterAsActor() : 0;
                    if ((pcasterActor && !bskillUsed && !apSpell->GetSpellType()) || apSpell->GetSpellType() == MagicSystem::POISON)
                    {
                        bskillUsed = true;
                        pcasterActor->UseSkill(apSpell->GetAssociatedSkill(), SA_SPELLHIT, 0.0f);
                    }
                }
                ptarget = pexplosionTarget->GetMagicTarget();
            }
            else
                ptarget = 0;
            FindTargetsInArea(apSpell, pactiveEffect, apCell, aLocation, ptarget, pProjectile,
                &TargetList, bskillUsed, afAreaScale);
            if (pactiveEffect)
                delete pactiveEffect;
        }
        plist = static_cast<EffectItemList*>(plist->m_pkNext);
    }
    bool bFog = pProjectile->GetAVEffect()->GetProjectileType() == MagicSystem::FOG;
    EffectItem* pDominantArea = apSpell->GetCostliestEffect((MagicSystem::Range)2, true);
    if (!bFog)
    {
        if (pDominantArea)
            DoExplosion(aLocation, apCell, apSpell, pDominantArea, &TargetList, afPowerScale, afAreaScale);
        else if (pexplosionTarget && pexplosionTarget->IsActor() && pDominantTargetEffect && pDominantTargetEffect->GetEffectSetting()->IsFlagSet(EffectSetting::HAVOK_EXPLOSION)
            && CheckWillKill(static_cast<MagicTarget*>((Actor*)pexplosionTarget), apSpell))
            ExplodeActor((Actor*)pexplosionTarget, aLocation, pDominantTargetEffect, pDominantTargetEffect->GetRawCost());
    }
    TargetList.RemoveAll();
}

float RoundToMultiple(float value, float divisor);
// Magnitude and duration of an ingredient effect. Names unknown.
void CalculatePotionDurationMagnitude(float* apMag, float* apDur, float afCost, float afSkill, int aiCase, bool abHostile,
    float afRetort, float afAlembic, float afCalcinator, bool abNoApparatus);
void CalculatePotionMagnitude(float* apOut, float afDivisor, float afCost, int aiMode, bool abHarmful, float afRetort,
    float afAlembic, float afCalcinator, bool abNoBonus);
extern SettingT<GameSettingCollection> fMagicDefaultTouchDistance;
// GLOBAL PC1.2.1 0x00B37ED0 XB1.2.1 ? PC1.2 0x00B37ED0 PC1.1 0x00AF75A0 PC1.0 0x00ADE678 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicAreaScale;
// GLOBAL PC1.2.1 0x00B37ED8 XB1.2.1 ? PC1.2 0x00B37ED8 PC1.1 0x00AF7510 PC1.0 0x00ADE5F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicAreaScaleMax;
// GLOBAL PC1.2.1 0x00B37EE0 XB1.2.1 ? PC1.2 0x00B37EE0 PC1.1 0x00AF71D8 PC1.0 0x00ADE2B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicAreaScaleMin;

// Casts the current magic item: picks the touch target in reach, applies each effect to the caster (self), the
// touch target or the area around it (ingredients get magnitude and duration from the caster's skill), plays
// the area visual, launches the target-range projectile and trains the caster's skill when something was hit.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069AF30 XB1.2.1 0x82453B78 PC1.2 0x0069A890 PC1.1 0x006837C0 PC1.0 0x00683AD0 XB1.0 ?.
void MagicCaster::FindTargets(float afEffectStrength, TESBoundObject* apSource, bool abLoadCast)
{
    if (!GetCurrentSpell())
        return;
    eState = MagicCaster::FIND_TARGETS;
    TESObjectREFR* pcasterObject = (TESObjectREFR*)GetCasterStatsObject();
    Actor* pactor = GetCasterAsActor();
    MagicTarget* ptarget = 0;
    bool bpoisonPotion = GetCurrentSpell()->GetSpellType() == MagicSystem::POTION && GetCurrentSpell()->CanBePoison();
    if (GetCurrentSpell()->HasTouchEffect() || bpoisonPotion)
    {
        bool bAmmo = apSource ? apSource->GetFormType() == AMMO_ID : false;
        if (bAmmo || (!pactor && GetDesiredTarget())
            || !(ptarget = GetTouchTarget()))
        {
            ptarget = (MagicTarget*)GetDesiredTarget();
            if (ptarget && !apSource && ptarget->GetTargetStatsObject())
            {
                float fmaxTouchDistance = *fMagicDefaultTouchDistance.GetFloatPtr();
                if (pcasterObject->IsActor()
                    && (pcasterObject == pPlayer || !ptarget->GetTargetStatsObject()->IsActor()
                        || ptarget->GetTargetStatsObject()->GetSitSleepState() != SIT_SLEEP_IS_SLEEPING))
                {
                    Actor* pcasterActor = (Actor*)pcasterObject;
                    fmaxTouchDistance = pcasterActor->GetReach();
                }
                fmaxTouchDistance = NiMax(1.0f, pcasterObject->GetScale()) * fmaxTouchDistance;
                if (CombatController::GetDistanceBetweenFacingActors(pcasterObject, ptarget->GetTargetStatsObject(), false) > fmaxTouchDistance)
                    ptarget = 0;
            }
        }
    }
    bool bReleaseModel = false;
    NiNode* pmagicNode = GetMagicNode();
    if (pmagicNode && pmagicNode->m_kChildren.GetEffectiveSize() > 0 && !apSource)
        bReleaseModel = true;
    TESObjectREFR* pobject = ptarget ? ptarget->GetTargetStatsObject() : 0;
    bool bHit = false;
    MagicItem* puseSpell = GetCurrentSpell();
    IngredientItem* pingredient = dynamic_cast<IngredientItem*>(puseSpell);
    EffectItem* pDominantSelfEffect = puseSpell->GetCostliestEffect((MagicSystem::Range)0, false);
    EffectItem* pDominantTouchEffect = puseSpell->GetCostliestEffect((MagicSystem::Range)1, false);
    SpellItem* pspell = dynamic_cast<SpellItem*>(GetCurrentSpell());
    BSSimpleList<MobileObject*> TargetList;
    TargetList.m_item = 0;
    TargetList.m_pkNext = 0;
    TargetList.RemoveAll();
    if (pobject)
        FindExplosionLOS(puseSpell, (MagicSystem::Range)1, pobject->GetLocationOnReference(), &TargetList);
    else if (pactor && pspell && (pspell->data.iFlags & SpellItem::FORCE_TOUCH_EXPLODE))
        FindExplosionLOS(puseSpell, (MagicSystem::Range)1, pactor->GetLocationOnReference(), &TargetList);
    MagicItem* pCurrent = GetCurrentSpell();
    if (pCurrent)
    {
        for (EffectItemList* plist = pCurrent; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
        {
            EffectItem* pitem = plist->m_item;
            if (pitem && !(GetCurrentSpell()->GetSpellType() == MagicSystem::ENCHANTMENT && apSource
                && !EnchantmentItem::IsValidEffectForEnchantment(apSource, 0, pitem->GetEffectSetting(), 0)))
            {
                ActiveEffect* pactiveEffect =
                    CreateActiveEffect(GetCurrentSpell(), pitem, apSource);
                float fBaseCost = pactiveEffect->GetEffectItem()->GetEffectSetting()->GetBaseCost();
                if (abLoadCast)
                    pactiveEffect->SetFlag((ActiveEffect::ActiveEffectFlags)(ActiveEffect::NO_HITEFFECT_NIF | ActiveEffect::NO_INTIAL_FLARE));
                SInt32 quad = GetCurrentSpell()->GetSpellType();
                switch (quad)
                {
                case 0:
                    pactiveEffect->AdjustEffectiveness(GetMagicEffectivenessModifier(false, 0.0f));
                    break;
                case 8:
                {
                    if (pingredient && (pingredient->data.iFlags & 2))
                    {
                        pactiveEffect->SetDuration(1.0f);
                        pactiveEffect->SetMagnitude(fWortcraftFatigueMag.uValue.f);
                    }
                    else
                    {
                        EffectSetting* psetting = pactiveEffect->GetEffectItem()->GetEffectSetting();
                        float fMagnitude = 0.0f;
                        float fDuration = 0.0f;
                        if (!psetting->IsFlagSet(EffectSetting::NO_DURATION) && !psetting->IsFlagSet(EffectSetting::NO_MAGNITUDE))
                            CalculatePotionDurationMagnitude(&fMagnitude, &fDuration, fBaseCost, afEffectStrength, 6, 0, 0.0f, 0.0f, 0.0f, 0);
                        else if (!psetting->IsFlagSet(EffectSetting::NO_DURATION) && psetting->IsFlagSet(EffectSetting::NO_MAGNITUDE))
                            GamePlayFormulas::CalculatePotionDuration(fDuration, fBaseCost, afEffectStrength, 6, 0, 0.0f, 0.0f, 0.0f, 0);
                        else if (psetting->IsFlagSet(EffectSetting::NO_DURATION) && !psetting->IsFlagSet(EffectSetting::NO_MAGNITUDE))
                            CalculatePotionMagnitude(&fMagnitude, fBaseCost, afEffectStrength, 6, 0, 0.0f, 0.0f, 0.0f, 0);
                        fDuration = RoundToMultiple(fDuration, 1.0f);
                        fMagnitude = RoundToMultiple(fMagnitude, 1.0f);
                        pactiveEffect->SetDuration(fDuration);
                        pactiveEffect->SetMagnitude(fMagnitude);
                    }
                }
                    break;
                }
                if (!pitem->data.iRange && !bpoisonPotion)
                {
                    if (pitem != pDominantSelfEffect)
                        pactiveEffect->SetFlag((ActiveEffect::ActiveEffectFlags)(ActiveEffect::NO_HITEFFECT_SHADER | ActiveEffect::NO_HITEFFECT_NIF | ActiveEffect::NO_SOUND));
                    if (TargetSelf(pactiveEffect))
                        bHit = true;
                }
                else if (pitem->data.iRange == 1 || bpoisonPotion)
                {
                    EffectItem* pDominantTargetEffect;
                    if (pitem->data.iRange == 1)
                        pDominantTargetEffect = bpoisonPotion ? pDominantSelfEffect : pDominantTouchEffect;
                    else
                        pDominantTargetEffect = pDominantSelfEffect;
                    if (pitem != pDominantTargetEffect)
                        pactiveEffect->SetFlag((ActiveEffect::ActiveEffectFlags)(ActiveEffect::NO_HITEFFECT_SHADER | ActiveEffect::NO_HITEFFECT_NIF | ActiveEffect::NO_SOUND));
                    if (ptarget)
                    {
                        if (AddTarget(ptarget, NiPoint3::ZERO, GetCurrentSpell(), pactiveEffect, false))
                        {
                            bHit = true;
                            // Game feel: a hostile touch spell hits the target's chest along caster -> target.
                            TESObjectREFR* ptouchRef = ptarget->GetTargetStatsObject();
                            TESObjectREFR* pcasterRef = GetCasterStatsObject();
                            if (pitem == pDominantTouchEffect && pitem->IsHostile() && ptouchRef && ptouchRef->IsActor() && pcasterRef)
                            {
                                NiPoint3 kdir = ptouchRef->GetLocationOnReference() - pcasterRef->GetLocationOnReference();
                                kdir.z = 0.0f;
                                kdir.Unitize();
                                NiPoint3 kcontact = ptouchRef->GetLocationOnReference() + NiPoint3(0.0f, 0.0f, 90.0f) - kdir * 15.0f;
                                GameFeel::OnSpellHit(pcasterRef, (Actor*)ptouchRef, kcontact, kdir, (float)pitem->GetMagnitude());
                            }
                        }
                        if (pitem->GetArea() > 0 && pobject)
                        {
                            bool bResisted = false;
                            FindTargetsInArea(GetCurrentSpell(), pactiveEffect, pobject->GetParentCell(),
                                pobject->GetLocationOnReference(), ptarget, 0,
                                &TargetList, bResisted, 1.0f);
                            if (bResisted)
                                bHit = false;
                        }
                    }
                    else if (!bpoisonPotion && pspell && (pspell->data.iFlags & SpellItem::FORCE_TOUCH_EXPLODE) && pitem->GetArea() > 0 && pactor)
                    {
                        bool bResisted = false;
                        FindTargetsInArea(GetCurrentSpell(), pactiveEffect, pactor->GetParentCell(),
                            pactor->GetLocationOnReference(), 0, 0, &TargetList,
                            bResisted, 1.0f);
                        if (bResisted)
                            bHit = false;
                    }
                }
                delete pactiveEffect;
            }
            if (GetCurrentSpell()->GetSpellType() == MagicSystem::WORTCRAFT)
                break;
        }
    }
    EffectSetting* pAVEffect = GetCurrentSpell()->GetAVEffect((MagicSystem::Range)0);
    EffectItem* pDominantArea = GetCurrentSpell()->GetCostliestEffect((MagicSystem::Range)1, true);
    bool bSelfArea = pspell && (pspell->data.iFlags & SpellItem::FORCE_TOUCH_EXPLODE);
    TESObjectREFR* pexplosionTarget;
    if (pobject)
        pexplosionTarget = pobject;
    else if (pactor && bSelfArea)
        pexplosionTarget = pactor;
    else
        pexplosionTarget = 0;
    if (pexplosionTarget)
    {
        NiNode* pnode;
        const NiPoint3* pPos;
        if (pactor && !apSource && (pnode = static_cast<MagicCaster*>(pactor)->GetMagicNode()) != 0)
            pPos = &pnode->GetWorldTranslate();
        else
            pPos = (NiPoint3*)&pexplosionTarget->GetLocationOnReference();
        NiPoint3 origin = *pPos;
        if (pDominantArea)
        {
            DoExplosion(origin, pexplosionTarget->GetParentCell(), GetCurrentSpell(), pDominantArea, &TargetList, 1.0f, 1.0f);
            if (pAVEffect && pAVEffect->TESModel::GetModelLength())
            {
                float fAngle = -pexplosionTarget->GetData()->Angle.x;
                float fCos = cos(fAngle);
                NiPoint3 direction;
                direction.x = -(float)sin(fAngle);
                direction.y = fCos;
                direction.z = 0.0f;
                UInt32 uiQuadIndex = pexplosionTarget->GetParentCell()->GetQuadForRef(pobject);
                NiNode* pparentnode = pexplosionTarget->GetParentCell()->QuadNodeChild(uiQuadIndex, TESObjectCELL::QNC_ACTIVE);
                BSTempEffectParticle* pSpray = new BSTempEffectParticle(pexplosionTarget->GetParentCell(), 1.0f, pparentnode,
                    pAVEffect->GetModel(), direction, origin, 1.0f, 0);
                pSpray->PlaySequence("SpecialIdle_AreaEffect");
                if (pSpray->GetParticleObject())
                {
                    float fScale = (float)(pDominantArea->GetArea() * *fMagicAreaScale.GetFloatPtr());
                    if (fScale > *fMagicAreaScaleMax.GetFloatPtr())
                        fScale = *fMagicAreaScaleMax.GetFloatPtr();
                    else if (fScale < *fMagicAreaScaleMin.GetFloatPtr())
                        fScale = *fMagicAreaScaleMin.GetFloatPtr();
                    fScale = fabs(fScale);
                    ((NiAVObject*)(NiObject*)pSpray->GetParticleObject())->SetScale(fScale);
                }
                g_processManager.AddTempEffect((BSTempEffect*)pSpray);
            }
        }
        else if (pobject && pobject->IsActor() && pDominantTouchEffect
            && pDominantTouchEffect->GetEffectSetting()->IsFlagSet(EffectSetting::HAVOK_EXPLOSION)
            && CheckWillKill(static_cast<MagicTarget*>((Actor*)pobject), GetCurrentSpell()))
            ExplodeActor((Actor*)pobject, origin, pDominantTouchEffect, pDominantTouchEffect->GetRawCost());
    }
    TargetList.RemoveAll();
    if (GetCurrentSpell()->HasTargetEffect())
        FireProjectile();
    else if (bHit && pactor && (!GetCurrentSpell()->GetSpellType() || GetCurrentSpell()->GetSpellType() == MagicSystem::POISON))
        pactor->UseSkill(GetCurrentSpell()->GetAssociatedSkill(), SA_SPELLHIT, 0.0f);
    if (bReleaseModel && pAVEffect && pAVEffect->cModel.Length())
        pModelLoader->ReleaseModel(pAVEffect->GetModel(), 0, 1);
    SetCurrentSpell(0);
    SetDesiredTarget(0);
    this->eState = MagicCaster::NO_SPELL;
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
UInt32 MagicCaster::GetCastingState() const
{
    return this->eState;
}

// Names unknown.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006990B0 XB1.2.1 ? PC1.2 0x00698A10 PC1.1 0x00681BA0 PC1.0 0x00681EC0 XB1.0 ?.
bool MagicCaster::AddTarget(MagicTarget* apTarget, NiPoint3 aSourceLoc, MagicItem* apSpell, ActiveEffect* apActiveEffect, bool abAreaTarget)
{
    return apTarget->AddTarget(this, apSpell, apActiveEffect, abAreaTarget);
}

class NiAVObject;
class TESObjectREFR;

NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor);
// Builds a box of the given extents in a colour.

// Adds every reference of a list inside the area of an effect as a target of the cast, and trains the
// caster's skill once for a hostile spell.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x006992F0 XB1.2.1 0x82454A08 PC1.2 0x00698C50 PC1.1 0x00682340 PC1.0 0x00682650 XB1.0 ?.
void MagicCaster::FindTargetsInArea(MagicItem* apSpell, ActiveEffect* apActiveEffect,
                             TESObjectCELL* apCell, NiPoint3 aLocation, MagicTarget* apTarget, MagicProjectile* apProjectile,
                             BSSimpleList<MobileObject*>* aTargetList, bool& abSkillAlreadyUsed, float afAreaScale)
{
    if (!apCell)
        return;
    SInt32 iRadius = apActiveEffect->GetEffectItem()->GetArea();
    if (iRadius <= 0)
        return;
    iRadius = (SInt32)(fMagicUnitsPerFoot.uValue.f * afAreaScale * iRadius);
    Actor* pCaster = GetCasterAsActor();
    bool bSkillUsed = abSkillAlreadyUsed;
    for (BSSimpleList<MobileObject*>* pNode = aTargetList; pNode; pNode = pNode->m_pkNext)
    {
        MobileObject* pRef = pNode->m_item;
        if (!pRef)
            return;
        MagicTarget* pTarget = pRef->GetMagicTarget();
        bool bIsCaster = false;
        Actor* pActor = pTarget ? pTarget->GetTargetAsActor() : 0;
        if (pCaster)
            bIsCaster = pActor == pCaster;
        if (!pTarget || bIsCaster || pTarget == apTarget || !pRef->Get3D())
            continue;
        if (!(pRef->GetDistanceFromPoint(aLocation) <= iRadius))
            continue;
        if (pActor && pActor->GetGhost())
            continue;
        if (apProjectile && !apProjectile->CheckAddTarget(pTarget, apActiveEffect))
            continue;
        if (!AddTarget(pTarget, aLocation, apSpell, apActiveEffect, true))
            continue;
        if (apProjectile)
            apProjectile->AddAreaTarget(pTarget, apActiveEffect);
        if (!apTarget && !bSkillUsed && pCaster && (!apSpell->GetSpellType() || apSpell->GetSpellType() == MagicSystem::POISON))
        {
            abSkillAlreadyUsed = true;
            bSkillUsed = true;
            pCaster->UseSkill(((EffectItemList*)apSpell)->GetAssociatedSkill(), SA_SPELLHIT, 0.0f);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void MagicCaster::EndAim()
{
    StartCast();
}
