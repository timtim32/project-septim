// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSFadeNode.cpp).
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
#include "BSShader/BSShaderAccumulator.h"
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
#include "BSShared/BSXFlags.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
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
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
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
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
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
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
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
#include "TESShared/GlobalFunc.h"

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A0760 XB1.2.1 0x821CE468 PC1.2 0x004A05E0 PC1.1 0x00498A80 PC1.0 0x00498B80 XB1.0 ?.
void ReparentSkinInstances(NiNode* apRoot, NiAVObject* apNewParent)
{
    if (!apRoot || !apNewParent)
        return;
    for (UInt32 i = 0; i < apRoot->GetArrayCount(); ++i)
    {
        NiAVObject* pav = apRoot->GetAt(i);
        if (!pav)
            continue;
        NiNode* pnode = pav->IsNode();
        if (pnode)
        {
            ReparentSkinInstances(pnode, apNewParent);
        }
        else
        {
            NiGeometry* pgeom = pav->IsGeometry();
            if (pgeom)
            {
                if (pgeom->GetSkinInstance())
                    pgeom->GetSkinInstance()->SetRootParent(apNewParent);
            }
        }
    }
}

// FUNCTION PC1.2.1 0x004A0F30 XB1.2.1 ? PC1.2 0x004A0DB0 PC1.1 0x00498E80 PC1.0 0x00498F80 XB1.0 ?.
BSFadeNode::BSFadeNode() : NiNode(0)
{
    Init();
}

// INIT PC1.2.1 0x009E0120 XB1.2.1 ? PC1.2 0x009DFE40 PC1.1 0x009A6300 PC1.0 0x0099EF00 XB1.0 ?.
// DEST PC1.2.1 0x00A1A690 XB1.2.1 ? PC1.2 0x00A1A3B0 PC1.1 0x009F0F20 PC1.0 0x009DF8A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35290 XB1.2.1 ? PC1.2 0x00B35290 PC1.1 0x00AF0C78 PC1.0 0x00AD99B8 XB1.0 ?. Name src: FNV PDB
NiPointer<NiAlphaProperty> BSFadeNode::spFadeAlpha;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A07E0 XB1.2.1 0x821CE980 PC1.2 0x004A0660 PC1.1 0x00498B00 PC1.0 0x00498C00 XB1.0 ?.
void BSFadeNode::Init()
{
    if (!spFadeAlpha)
    {
        spFadeAlpha = new NiAlphaProperty;
        spFadeAlpha->SetAlphaBlending(true);
    }
    fNearDistSqr = 0.0f;
    fFarDistSqr = 0.0f;
    cMultType = 0;
    fLastFade = 1.0f;
    bNodeEnabled = 1;
}

// INIT PC1.2.1 0x009E00A0 XB1.2.1 ? PC1.2 0x009DFDC0 PC1.1 0x009A62C0 PC1.0 0x0099EEC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35288 XB1.2.1 0x82AF1E30 PC1.2 0x00B35288 PC1.1 0x00AF0C64 PC1.0 0x00AD99A4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSFadeNode, NiNode);

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSFadeNode::CopyMembers(BSFadeNode* pDest, NiCloningProcess& arCloneData)
{
    NiNode::CopyMembers(pDest, arCloneData);
    pDest->fNearDistSqr = fNearDistSqr;
    pDest->fFarDistSqr = fFarDistSqr;
    pDest->cMultType = cMultType;
    pDest->bNodeEnabled = bNodeEnabled;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A0F90 XB1.2.1 0x821CEA38 PC1.2 0x004A0E10 PC1.1 0x00498ED0 PC1.0 0x00498FD0 XB1.0 ?.
NiObject* BSFadeNode::CreateClone(NiCloningProcess& arCloneData)
{
    BSFadeNode* pNode = new BSFadeNode;
    CopyMembers(pNode, arCloneData);
    pNode->UpdateWorldBound();
    pNode->UpdateNodeBound();
    return pNode;
}

// The two rendering/update overrides are retained as typed boundaries while
// their game-side visibility and fade-policy dependencies are recovered.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A08E0 XB1.2.1 ? PC1.2 0x004A0760 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void BSFadeNode::Shutdown()
{
    spFadeAlpha = 0;
}

// Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A0920 XB1.2.1 0x821CEC70 PC1.2 0x004A07A0 PC1.1 0x00498F80 PC1.0 0x00499080 XB1.0 ?.
void BSFadeNode::OnVisible(NiCullingProcess& arCuller)
{
    const NiCamera* apCamera = arCuller.GetCamera();
    bool bpop = false;
#ifdef TES4_PTR64
    if (!BSFadeNode::bFadeEnabled && BSFadeNode::pShadowViewCamera && cMultType != 7)
    {
        const NiCamera* pView = BSFadeNode::pShadowViewCamera;
        float fAdjust = pView->GetLODAdjust();
        switch (cMultType)
        {
        case 6:
            fAdjust = 0.0f;
            break;
        case 2:
            fAdjust /= NiBSLODNode::GetFadeOutMultItems();
            break;
        case 3:
            fAdjust /= NiBSLODNode::GetFadeOutMultActors();
            break;
        default:
            fAdjust /= NiBSLODNode::GetFadeOutMultObjects();
            break;
        }
        NiPoint3 kDiff = m_kWorld.m_Translate - pView->GetWorldTransform().m_Translate;
        float fDist = kDiff.Length() - m_kWorldBound.GetRadius();
        if (fDist < 0.0f)
            fDist = 0.0f;
        if (fAdjust * fAdjust * fDist * fDist > fFarDistSqr)
            return;
    }
#endif
    if (BSFadeNode::bFadeEnabled)
    {
        float ffadeAdjust = apCamera->GetLODAdjust();
        NiPoint3 kDiff = m_kWorld.m_Translate - apCamera->GetWorldTransform().m_Translate;
        UInt32 uiType = cMultType;
        switch (uiType)
        {
        case 7:
            NiNode::OnVisible(arCuller);
            return;
        case 6:
            ffadeAdjust = 0.0f;
            break;
        case 2:
            ffadeAdjust /= NiBSLODNode::GetFadeOutMultItems();
            break;
        case 3:
            if (pPlayer && (NiNode*)pPlayer->spInventoryPC == this)
            {
                NiNode::OnVisible(arCuller);
                return;
            }
            ffadeAdjust /= NiBSLODNode::GetFadeOutMultActors();
            break;
        default:
            ffadeAdjust /= NiBSLODNode::GetFadeOutMultObjects();
            break;
        }
        float fFadeDist = kDiff.Length() - m_kWorldBound.GetRadius();
        if (fFadeDist < 0.0f)
            fFadeDist = 0.0f;
        float fSqrDist = ffadeAdjust * ffadeAdjust * fFadeDist * fFadeDist;
        float fFadePercent = 1.0f;
        if (fSqrDist > fFarDistSqr)
        {
            fLastFade = 0.0f;
            return;
        }
        if (fSqrDist > fNearDistSqr)
        {
            float fdiff = this->fFarDistSqr - this->fNearDistSqr;
            fFadePercent = 1.0f - 1.0f / (fdiff / (fSqrDist - fNearDistSqr));
        }
#if OBLIVION_VERSION >= OBLIVION_1_1_425 // 1.1 addition
        UInt8 bSnap = 0;
        switch (uiType)
        {
        case 7:
        case 3:
            bSnap = NiBSLODNode::bLODPopActors.uValue.b;
            break;
        case 2:
            bSnap = NiBSLODNode::bLODPopItems.uValue.b;
            break;
        case 1:
            bSnap = NiBSLODNode::bLODPopObjects.uValue.b;
            break;
        }
        if (bSnap)
            fFadePercent = fFadePercent > 0.5f ? 1.0f : 0.0f;
#endif
        NiExtraData* pdata = GetExtraData("MAL");
        NiFloatExtraData* pMax = (NiFloatExtraData*)pdata;
        if (pMax)
        {
            fFadePercent = pMax->GetValue() * fFadePercent;
            if (fFadePercent < 1.0f)
            {
                NiAccumulator* paccum = NiRenderer::GetRenderer()->GetAccumulator();
                if (NiRTTI::IsObjectOfRTTIType(&BSShaderAccumulator::ms_RTTI, paccum))
                {
                    ((BSShaderAccumulator*)paccum)->StartGroupingAlphas(m_kWorldBound);
                    bpop = true;
                }
            }
        }
        if (bNodeEnabled)
        {
            if (fFadePercent == 1.0f)
            {
                if (GetProperty(NiProperty::ALPHA))
                {
                    RemoveProperty((UInt32)0);
                    RemoveProperty(2);
                    UpdateProperties();
                    NiBSLODNode::RecursiveSetMaterialAlpha(this, 1.0f);
                }
            }
            else if (fFadePercent >= 0.0f)
            {
                NiBSLODNode::RecursiveSetMaterialAlpha(this, fFadePercent);
                if (!GetProperty(NiProperty::ALPHA))
                {
                    RemoveProperty((UInt32)0);
                    AttachProperty(spFadeAlpha);
                    NiMaterialProperty* pmat = new NiMaterialProperty;
                    pmat->SetAlpha(fFadePercent);
                    AttachProperty(pmat);
                    UpdateProperties();
                }
                else
                {
                    ((NiMaterialProperty*)GetProperty(NiProperty::MATERIAL))->SetAlpha(fFadePercent);
                }
            }
        }
        this->fLastFade = fFadePercent;
    }
    NiNode::OnVisible(arCuller);
    if (bpop)
        ((BSShaderAccumulator*)NiRenderer::GetRenderer()->GetAccumulator())->StopGroupingAlphas();
}

// FUNCTION PC1.2.1 F0x004A05B0 XB1.2.1 ? PC1.2 F0x004A0430 PC1.1 F0x004989F0 PC1.0 F0x00498AE0 XB1.0 ?.
// Out-of-line copy emitted for the unwind code below.
// FUNCTION PC1.2.1 0x004A01E0 XB1.2.1 ? PC1.2 0x004A0060 PC1.1 0x00498730 PC1.0 0x00498820 XB1.0 ?.
// FUNCTION PC1.2.1 0x004A0200 XB1.2.1 ? PC1.2 0x004A0080 PC1.1 0x004986C0 PC1.0 0x004987B0 XB1.0 ?.
FadeNodeMaxAlphaExtraData::FadeNodeMaxAlphaExtraData()
    : NiFloatExtraData(1.0f)
{
    SetName("MAL");
}

// FUNCTION PC1.2.1 0x005E1570 XB1.2.1 ? PC1.2 0x005E1400 PC1.1 0x005D1B50 PC1.0 0x005D1CE0 XB1.0 ?.
FadeNodeMaxAlphaExtraData::FadeNodeMaxAlphaExtraData(float maxAlpha)
    : NiFloatExtraData(maxAlpha)
{
    SetName("MAL");
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A0D50 XB1.2.1 0x821CF098 PC1.2 0x004A0BD0 PC1.1 0x00498BF0 PC1.0 0x00498CF0 XB1.0 ?.
void BSFadeNode::UpdateSelectedDownwardPass(float afTime)
{
    if (afTime > 0.0f)
    {
        NiCollisionObject* pcol = bhkNiCollisionObject::GetbhkNiCollisionObject(this);
        if (!pcol)
        {
            BSXFlags* flags = BSXFlags::Find(this);
            SInt32 iHavok = flags ? flags->GetFlags(2) : 0;
            if (iHavok)
                pcol = FindFirstCollisionObject(GetAt(0));
        }
        bhkRigidBody* prb = static_cast<bhkRigidBody*>(NiObject::DynamicCast(&bhkRigidBody::ms_RTTI,
            pcol ? static_cast<bhkNiCollisionObject*>(pcol)->GetWorldObject() : 0));
        bool btestFrustum = false;
        if (prb)
            btestFrustum = prb->IsActive();
        if (!btestFrustum)
        {
            NiAVObject* pchild = GetAt(0);
            NiControllerManager* pmanager = 0;
            if (pchild && pchild->GetControllers())
                pmanager = static_cast<NiControllerManager*>(
                    NiObject::DynamicCast(&NiControllerManager::ms_RTTI, pchild->GetControllers()));
            if (!pmanager || !pmanager->GetActive())
            {
                if (!NodeInFrustum(this, (NiCamera*)Main::spWorldRoot->GetCamera()))
                    return;
            }
        }
    }
    NiNode::UpdateSelectedDownwardPass(afTime);
}

// INIT PC1.2.1 0x009E0130 XB1.2.1 ? PC1.2 0x009DFE50 PC1.1 0x009A6310 PC1.0 0x0099EF10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35294 XB1.2.1 0x82AF1E3C PC1.2 0x00B35294 PC1.1 0x00AF0CA8 PC1.0 0x00AD99E8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(FadeNodeMaxAlphaExtraData, NiFloatExtraData);

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A1050 XB1.2.1 0x821CEAF8 PC1.2 0x004A0ED0 PC1.1 0x00499800 PC1.0 0x00499890 XB1.0 ?.
void BSFadeNode::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiNode::GetViewerStrings(pkStrings);
    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    char* message = new char[0x20];
    sprintf(message, "fNearDistSqr = %.2f", fNearDistSqr);
    pkStrings->Add(message);
    message = new char[0x20];
    sprintf(message, "fFarDistSqr = %.2f", fFarDistSqr);
    pkStrings->Add(message);
    message = new char[0x20];
    sprintf(message, "cMultType = %d", cMultType);
    pkStrings->Add(message);
}

// Minimum fade distance (an int setting).
// GLOBAL PC1.2.1 0x00B07280 XB1.2.1 ? PC1.2 0x00B07280 PC1.1 0x00AF0CC0 PC1.0 0x00AD9A00 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iFadeNodeMinNearDistance;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A02A0 XB1.2.1 ? PC1.2 0x004A0120 PC1.1 0x00498750 PC1.0 0x00498840 XB1.0 ?.
void BSFadeNode::SetRange(float afNearDist, float afFarDist)
{
    float fMin = (float)iFadeNodeMinNearDistance.uValue.i;
    if (afNearDist < fMin)
    {
        afNearDist = fMin;
        if (afFarDist < fMin * 1.25f)
            afFarDist = fMin * 1.25f;
    }
    fNearDistSqr = afNearDist * afNearDist;
    fFarDistSqr = afFarDist * afFarDist;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A01B0 XB1.2.1 ? PC1.2 0x004A0030 PC1.1 0x004987B0 PC1.0 0x004988A0 XB1.0 ?.
void BSFadeNode::SetLODMultType(NiBSLODNode::ENUM_LOD_MULT aeMultType)
{
    UInt8 ucType = cMultType;
    if (ucType != 1 && aeMultType != ucType)
        this->cMultType = (UInt8)aeMultType;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A1180 XB1.2.1 0x821CF210 PC1.2 0x004A1000 PC1.1 0x00499930 PC1.0 0x004999C0 XB1.0 ?.
void FadeNodeMaxAlphaExtraData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("Alpha Value", GetValue()));
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A0400 XB1.2.1 0x821CF2B0 PC1.2 0x004A0280 PC1.1 0x00498CF0 PC1.0 0x00498DF0 XB1.0 ?.
NiObject* FadeNodeMaxAlphaExtraData::CreateClone(NiCloningProcess& arCloneData)
{
    FadeNodeMaxAlphaExtraData* pextra = new FadeNodeMaxAlphaExtraData;
    CopyMembers(pextra, arCloneData);
    return pextra;
}

// Fade distance scale factors. Names unknown.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004A0300 XB1.2.1 ? PC1.2 0x004A0180 PC1.1 0x004987D0 PC1.0 0x004988C0 XB1.0 ?.
bool BSFadeNode::ShouldUpdate(NiCamera* apCamera, float afDistMult)
{
    float fAdjust = apCamera->GetLODAdjust();
    if (cMultType == 3)
    {
        float fDivisor = NiBSLODNode::GetFadeOutMultActors();
        fAdjust = fAdjust / fDivisor;
    }
    NiPoint3 kDiff;
    kDiff.x = GetWorldTranslate().x - apCamera->GetWorldTranslate().x;
    kDiff.y = GetWorldTranslate().y - apCamera->GetWorldTranslate().y;
    kDiff.z = GetWorldTranslate().z - apCamera->GetWorldTranslate().z;
    float fDistance = kDiff.Length();
    fDistance = (fDistance - m_kWorldBound.m_fRadius) * afDistMult;
    if (fDistance < 0.0f)
        fDistance = 0.0f;
    float fScaled = fAdjust * fAdjust * fDistance * fDistance;
    if (fScaled > fFarDistSqr)
        return false;
    return true;
}

// GLOBAL PC1.2.1 0x00B0727C XB1.2.1 ? PC1.2 0x00B0727C PC1.1 0x00AC892B PC1.0 0x00AB332B XB1.0 ?. Name src: OR PDB
bool BSFadeNode::bFadeEnabled = true;
#ifdef TES4_PTR64
const NiCamera* BSFadeNode::pShadowViewCamera;
#endif

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A12E0 XB1.2.1 0x821CE528 PC1.2 0x004A1160 PC1.1 0x00499500 PC1.0 0x00499590 XB1.0 ?.
BSFadeNode::BSFadeNode(NiNode* apNode) : NiNode(0)
{
    NiNode* ppassedInNode = apNode;
    NiPointer<NiNode> sptmpnode;
    SetName(apNode->GetName());
    if (apNode->GetControllers() || NiObject::IsKindOf(&NiBillboardNode::ms_RTTI, apNode))
    {
        NiNode* pchild = apNode;
        sptmpnode = new NiNode(0);
        apNode = sptmpnode;
        apNode->AttachChild(pchild, false);
        pchild->SetName("FadeNode Anim");
    }
    else if (!(apNode->GetLocalTransform().m_Rotate == NiMatrix3::IDENTITY))
    {
        NiNode* pchild = apNode;
        sptmpnode = new NiNode(0);
        apNode = sptmpnode;
        apNode->AttachChild(pchild, false);
        pchild->SetName("FadeNode Rot");
    }
    else
    {
        SetCollisionObject(apNode->GetCollisionObject());
        apNode->SetCollisionObject(0);
    }
    for (UInt32 n = 0; n < apNode->GetArrayCount(); n++)
    {
        NiAVObject* pobj = apNode->GetAt(n);
        if (pobj)
            AttachChild(pobj, true);
    }
    ReparentSkinInstances(this, this);
    while (ppassedInNode->GetPropertyList().GetSize())
    {
        NiProperty* pproperty = ppassedInNode->GetPropertyList().m_pkHead->m_element;
        AttachProperty(pproperty);
        ppassedInNode->DetachProperty(pproperty);
    }
    while (ppassedInNode->GetEffectList().GetSize())
    {
        NiDynamicEffect* peffect = ppassedInNode->GetEffectList().m_pkHead->m_element;
        AttachEffect(peffect);
        ppassedInNode->DetachEffect(peffect);
    }
    m_kLocal.m_Translate = apNode->GetLocalTransform().m_Translate;
    m_kLocal.m_Rotate = apNode->GetLocalTransform().m_Rotate;
    m_kLocal.m_fScale = fabs(apNode->GetLocalTransform().m_fScale);
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1 lock the per-object section; 1.2 the static one
    m_kCriticalSection.Lock();
#else
    ExtraDataCrit.Lock();
#endif
    SetExtraDataSize(ppassedInNode->GetExtraDataSize());
    while (ppassedInNode->GetExtraDataSize())
    {
        AddExtraData(ppassedInNode->GetExtraDataAt(0));
        ppassedInNode->RemoveExtraDataAt((UInt16)0);
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1 lock the per-object section; 1.2 the static one
    m_kCriticalSection.Unlock();
#else
    ExtraDataCrit.Unlock();
#endif
    Init();
    UpdateWorldBound();
    UpdateNodeBound();
}

// INIT PC1.2.1 0x009E00C0 XB1.2.1 ? PC1.2 0x009DFDE0 PC1.1 0x009A62E0 PC1.0 0x0099EEE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A6C0 XB1.2.1 ? PC1.2 0x00A1A3E0 PC1.1 0x009F0F50 PC1.0 0x009DF8D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07280 XB1.2.1 ? PC1.2 0x00B07280 PC1.1 0x00AF0CC0 PC1.0 0x00AD9A00 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iFadeNodeMinNearDistance("iFadeNodeMinNearDistance:LOD", 400);
