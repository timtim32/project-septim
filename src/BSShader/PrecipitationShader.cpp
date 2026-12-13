// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/precipitationshader.cpp).
#include "BSShader/BlurShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/CopyShader.h"
#include "BSShader/DebugShader.h"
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
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/PrecipitationShaderProperty.h"
#include "BSShader/RefractionShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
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
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <windows.h>

// FUNCTION PC1.2.1 0x007EF690 XB1.2.1 0x82709A78 PC1.2 0x007FE8F0 PC1.1 0x00893930 PC1.0 0x008936A0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008904B0 XB1.2.1 0x828E48A0 PC1.2 0x007FDAF0 PC1.1 0x00719210 PC1.0 0x0071A4C0 XB1.0 ?.
SInt32 PrecipitationShader::GetShaderType()
{
    return 0x1C;
}

// INIT PC1.2.1 0x00A11950 XB1.2.1 ? PC1.2 0x00A04F20 PC1.1 0x009EE5F0 PC1.0 0x009DCFA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B466F0 XB1.2.1 0x82A8AE7C PC1.2 0x00BA2270 PC1.1 0x00B6C6C8 PC1.0 0x00B52A44 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(PrecipitationShader, NiD3DDefaultShader);

// Value handed to the slot 25 setter.

// GLOBAL PC1.2.1 0x00B46710 XB1.2.1 ? PC1.2 0x00BA2290 PC1.1 0x00B6C6E8 PC1.0 0x00B52A64 XB1.0 ?. Name src: inferred
static float g_afPrecipitationEyePos[3];
// GLOBAL PC1.2.1 0x00B466F8 XB1.2.1 ? PC1.2 0x00BA2278 PC1.1 0x00B6C6DC PC1.0 0x00B52A58 XB1.0 ?. Name src: inferred
static float g_afPrecipitationCamUp[3];
// Resolves a shader slot index to its scene node.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007EEBD0 XB1.2.1 0x82709168 PC1.2 0x007FDE30 PC1.1 0x00892E70 PC1.0 0x00892BE0 XB1.0 ?.
UInt32 PrecipitationShader::SetupTransformations(NiGeometry* geometry, const NiSkinInstance* skin, const NiSkinPartition::Partition* partition, NiGeometryData::RendererData* rendererData, const NiPropertyState* state, const NiDynamicEffectState* effects, const NiTransform& world, const NiBound& worldBound)
{
    m_pkD3DRenderer->SetModelTransform(world, false);
    float afInverse[13];
    D3DXMATRIX kMatrix;
    D3DXMatrixIdentity(&kMatrix);
    world.Invert(*(NiTransform*)afInverse);
    float fScale = afInverse[12];
    kMatrix._11 = afInverse[0] * fScale;
    kMatrix._12 = afInverse[3] * fScale;
    kMatrix._13 = afInverse[6] * fScale;
    kMatrix._21 = afInverse[1] * fScale;
    kMatrix._22 = afInverse[4] * fScale;
    kMatrix._23 = afInverse[7] * fScale;
    kMatrix._31 = afInverse[2] * fScale;
    kMatrix._32 = afInverse[5] * fScale;
    kMatrix._33 = afInverse[8] * fScale;
    kMatrix._41 = afInverse[9];
    kMatrix._42 = afInverse[10];
    kMatrix._43 = afInverse[11];
    kMatrix._44 = 1.0f;
    D3DXVECTOR4 kDirection = *(const D3DXVECTOR4*)&BSShaderLightingProperty::pShaderLightConstants[28];
    D3DXVec3TransformCoord((D3DXVECTOR3*)&kDirection, &D3DXVECTOR3(kDirection.x, kDirection.y, kDirection.z), &kMatrix);
    *(NiPoint3*)g_afPrecipitationEyePos = NiPoint3(kDirection.x, kDirection.y, kDirection.z);
    *(NiPoint3*)g_afPrecipitationCamUp = g_spShadowSceneCamera->GetWorldUpVector();
    BSShaderProperty* pProperty = (BSShaderProperty*)state->GetShade();
    int iPrecipitation;
    if (!pProperty)
        iPrecipitation = 0;
    else
        iPrecipitation = pProperty->GetShaderPropertyType() == 0xF;
    BSShaderProperty* pShaderProperty = iPrecipitation ? pProperty : 0;
    if (pShaderProperty)
    {
        UInt8 ucSceneIndex = pShaderProperty->ulFlags >> 28;
        ShadowSceneNode* pScene = BSShaderManager::GetShadowSceneNode(ucSceneIndex);
        NiLight* pLight = pScene->pSunLight->GetLight();
        if (pLight)
        {
            AmbientColor = pLight->GetAmbientColor();
        }
    }
    return 0;
}

// Precipitation fall parameter.
// GLOBAL PC1.2.1 0x00B2DAEC XB1.2.1 ? PC1.2 0x00B2899C PC1.1 0x00AE7BB4 PC1.0 0x00AD25A4 XB1.0 ?. Name src: inferred
float g_fPrecipitationTimer = 10.0f;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007EF6B0 XB1.2.1 0x82709AC8 PC1.2 0x007FE910 PC1.1 0x00893950 PC1.0 0x008936C0 XB1.0 ?.
UInt32 PrecipitationShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    NiD3DPassPtr spPass;
    NiPointer<NiD3DTextureStage> spStage;
    if (g_iShaderMode == BSSM_PRECIPITATION_RAIN)
    {
        spPass = PrecipitationShader::spPass[0];
        if (spPass)
        {
            PrecipitationShaderProperty* pProperty = (PrecipitationShaderProperty*)apState->GetShade();
            bool bAlt = pProperty->ePrecipType == PrecipitationShaderProperty::PRECIPTYPE_SNOW;
            spStage =spPass->GetStage(0);
            ((NiD3DTextureStage*)spStage)->SetTexture((NiTexture*)(NiRefObject*)pProperty->spBaseTexture);
            SetStageAddressMode(spStage, pProperty->GetClampD3D());
            if (bAlt)
            {
                if (pProperty->eFaceMode == NiBillboardNode::ROTATE_ABOUT_UP)
                {
                    spPass->SetVertexShader(PrecipitationShader::spVertexShader[2]);
                    spPass->SetPixelShader(PrecipitationShader::spPixelShader[1]);
                }
                else
                {
                    spPass->SetVertexShader(PrecipitationShader::spVertexShader[3]);
                    spPass->SetPixelShader(PrecipitationShader::spPixelShader[1]);
                }
            }
            else
            {
                if (pProperty->eFaceMode != NiBillboardNode::ROTATE_ABOUT_UP)
                    spPass->SetVertexShader(PrecipitationShader::spVertexShader[1]);
                else
                    spPass->SetVertexShader(PrecipitationShader::spVertexShader[0]);
                spPass->SetPixelShader(PrecipitationShader::spPixelShader[0]);
            }
            fParams.x = g_fPrecipitationTimer;
            pProperty->GetParameters(kVelocity, kMin, kMax, fParams.z);
            m_kPasses.SetAt(m_uiPassCount, spPass);
            ++m_uiPassCount;
        }
    }
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007EF670 XB1.2.1 0x82708F00 PC1.2 0x007FE8D0 PC1.1 0x00893920 PC1.0 0x00893690 XB1.0 ?.
void PrecipitationShader::ClearPassStages()
{
    ClearPass(PrecipitationShader::spPass[0]);
}

// Shared shader resources released on reset.
// INIT PC1.2.1 0x00A119A0 XB1.2.1 ? PC1.2 0x00A04F70 PC1.1 0x009EE640 PC1.0 0x009DCFF0 XB1.0 ?.
// DEST PC1.2.1 0x00A277B0 XB1.2.1 ? PC1.2 0x00A26E50 PC1.1 0x009FB270 PC1.0 0x009E9C00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B466E0 XB1.2.1 ? PC1.2 0x00BA2260 PC1.1 0x00B6C6B8 PC1.0 0x00B52A34 XB1.0 ?. Name src: FNV PDB
NiPointer<NiD3DVertexShader> PrecipitationShader::spVertexShader[4];
// INIT PC1.2.1 0x00A119D0 XB1.2.1 ? PC1.2 0x00A04FA0 PC1.1 0x009EE670 PC1.0 0x009DD020 XB1.0 ?.
// DEST PC1.2.1 0x00A277D0 XB1.2.1 ? PC1.2 0x00A26E70 PC1.1 0x009FB290 PC1.0 0x009E9C20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46704 XB1.2.1 0x82A8AE9C PC1.2 0x00BA2284 PC1.1 0x00B6C6D8 PC1.0 0x00B52A54 XB1.0 ?. Name src: FNV PDB
NiD3DPassPtr PrecipitationShader::spPass[1];
// INIT PC1.2.1 0x00A11970 XB1.2.1 ? PC1.2 0x00A04F40 PC1.1 0x009EE610 PC1.0 0x009DCFC0 XB1.0 ?.
// DEST PC1.2.1 0x00A27790 XB1.2.1 ? PC1.2 0x00A26E30 PC1.1 0x009FB250 PC1.0 0x009E9BE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46708 XB1.2.1 ? PC1.2 0x00BA2288 PC1.1 0x00B6C6D0 PC1.0 0x00B52A4C XB1.0 ?. Name src: FNV PDB
NiPointer<NiD3DPixelShader> PrecipitationShader::spPixelShader[2];

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007EF5C0 XB1.2.1 0x82709940 PC1.2 0x007FE820 PC1.1 0x00893880 PC1.0 0x008935F0 XB1.0 ?.
bool PrecipitationShader::Initialize()
{
    bool bResult = BSShader::Initialize();
    for (int i = 0; i < 4; i++)
        PrecipitationShader::spVertexShader[i] = 0;
    for (int i = 0; i < 2; i++)
        PrecipitationShader::spPixelShader[i] = 0;
    for (int i = 0; i < 1; i++)
        PrecipitationShader::spPass[i] = 0;
    return bResult;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007EE7E0 XB1.2.1 0x82708968 PC1.2 0x007FDA30 PC1.1 0x00892A70 PC1.0 0x008927E0 XB1.0 ?.
void PrecipitationShader::ReloadShaders()
{
    LoadShaders();
    LoadStagesAndPasses();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007EF870 XB1.2.1 0x82709C98 PC1.2 0x007FEAD0 PC1.1 0x00893B40 PC1.0 0x008938B0 XB1.0 ?.
bool PrecipitationShader::SetupGeometry(NiGeometry* apGeometry)
{
    BSShaderProperty* pProperty = (BSShaderProperty*)apGeometry->GetProperty(NiProperty::SHADE);
    int iMatch = 0;
    if (pProperty)
        iMatch = pProperty->GetShaderPropertyType() == 0xF;
    if (!iMatch)
    {
        if (pProperty)
        {
            apGeometry->RemoveProperty(4);
        }
        BSShaderProperty* pNew = new PrecipitationShaderProperty;
        apGeometry->AttachProperty(pNew);
        if (!pNew->SetupGeometry(apGeometry))
        {
            apGeometry->DetachProperty(pNew);
            return false;
        }
    }
    else
    {
        pProperty->SetupGeometry(apGeometry);
    }
    return true;
}

// Precipitation tuning values.
// GLOBAL PC1.2.1 0x00B4672C XB1.2.1 ? PC1.2 0x00BA22AC PC1.1 0x00B6C700 PC1.0 0x00B52A78 XB1.0 ?. Name src: FNV PDB
float SpeedTreeLeafShader::fRockTime;
// GLOBAL PC1.2.1 0x00B46730 XB1.2.1 ? PC1.2 0x00BA22B0 PC1.1 0x00B6C704 PC1.0 0x00B52A7C XB1.0 ?. Name src: FNV PDB
float SpeedTreeLeafShader::fRustleTime;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void AssignVertexShader(NiD3DPass* apPass, NiD3DVertexShader* apShader)
{
    apPass->m_spVertexShader = apShader;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void AssignPixelShader(NiD3DPass* apPass, NiD3DPixelShader* apShader)
{
    apPass->m_spPixelShader = apShader;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007EF2F0 XB1.2.1 0x82709688 PC1.2 0x007FE550 PC1.1 0x008935A0 PC1.0 0x00893310 XB1.0 ?.
bool PrecipitationShader::LoadStagesAndPasses()
{
    NiPointer<NiD3DTextureStage> spStage;
    PrecipitationShader::spPass[0] = NiD3DPass::CreateNewPass();
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
    PrecipitationShader::spPass[0]->SetStage(PrecipitationShader::spPass[0]->m_uiCurrentStage, spStage);
    AssignVertexShader(PrecipitationShader::spPass[0], PrecipitationShader::spVertexShader[0]);
    AssignPixelShader(PrecipitationShader::spPass[0], PrecipitationShader::spPixelShader[0]);
    {
        NiD3DRenderStateGroup** ppGroup = &PrecipitationShader::spPass[0]->m_pkRenderStateGroup;
        if (!*ppGroup)
            *ppGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        (*ppGroup)->SetRenderState(D3DRS_ZENABLE, 1, false);
    }
    {
        NiD3DRenderStateGroup** ppGroup = &PrecipitationShader::spPass[0]->m_pkRenderStateGroup;
        if (!*ppGroup)
            *ppGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        (*ppGroup)->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    }
    {
        NiD3DRenderStateGroup** ppGroup = &PrecipitationShader::spPass[0]->m_pkRenderStateGroup;
        if (!*ppGroup)
            *ppGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        (*ppGroup)->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    }
    {
        NiD3DRenderStateGroup** ppGroup = &PrecipitationShader::spPass[0]->m_pkRenderStateGroup;
        if (!*ppGroup)
            *ppGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        (*ppGroup)->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    }
    {
        NiD3DRenderStateGroup** ppGroup = &PrecipitationShader::spPass[0]->m_pkRenderStateGroup;
        if (!*ppGroup)
            *ppGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        (*ppGroup)->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    }
    {
        NiD3DRenderStateGroup** ppGroup = &PrecipitationShader::spPass[0]->m_pkRenderStateGroup;
        if (!*ppGroup)
            *ppGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        (*ppGroup)->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    }
    {
        NiD3DRenderStateGroup** ppGroup = &PrecipitationShader::spPass[0]->m_pkRenderStateGroup;
        if (!*ppGroup)
            *ppGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        (*ppGroup)->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    }
    {
        NiD3DRenderStateGroup** ppGroup = &PrecipitationShader::spPass[0]->m_pkRenderStateGroup;
        if (!*ppGroup)
            *ppGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        (*ppGroup)->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
    }
#ifdef XENON
    {
        NiD3DRenderStateGroup** ppGroup = &PrecipitationShader::spPass[0]->m_pkRenderStateGroup;
        if (!*ppGroup)
            *ppGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        (*ppGroup)->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, 1, false);
    }
#endif
    return true;
}

// GLOBAL PC1.2.1 0x00B46710 XB1.2.1 ? PC1.2 0x00BA2290 PC1.1 0x00B6C6E8 PC1.0 0x00B52A64 XB1.0 ?. Name src: inferred
extern float g_afPrecipitationEyePos[3];
// GLOBAL PC1.2.1 0x00B466F8 XB1.2.1 ? PC1.2 0x00BA2278 PC1.1 0x00B6C6DC PC1.0 0x00B52A58 XB1.0 ?. Name src: inferred
extern float g_afPrecipitationCamUp[3];

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007EE9C0 XB1.2.1 0x827089B8 PC1.2 0x007FDC20 PC1.1 0x00892C20 PC1.0 0x00892990 XB1.0 ?.
void PrecipitationShader::CreateConstantMaps()
{
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("ambient color", 0x10000006, 0, 0, 1, "", 0xC, 4, &AmbientColor, false);
    }
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("WorldViewProjTranspose", 0x20000009, 0, 0, 4, 0, 0, 0, 0, false);
        m_spVertexConstantMap->AddEntry("eye pos", 0x10000006, 0, 8, 1, "", 0xC, 4, g_afPrecipitationEyePos, false);
        m_spVertexConstantMap->AddEntry("velocity", 0x10000006, 0, 9, 1, "", 0xC, 4, &kVelocity, false);
        m_spVertexConstantMap->AddEntry("min", 0x10000006, 0, 0xA, 1, "", 0xC, 4, &kMin, false);
        m_spVertexConstantMap->AddEntry("max", 0x10000006, 0, 0xB, 1, "", 0xC, 4, &kMax, false);
        m_spVertexConstantMap->AddEntry("params", 0x10000006, 0, 0xC, 1, "", 0xC, 4, &fParams, false);
        m_spVertexConstantMap->AddEntry("cam up", 0x10000006, 0, 0xD, 1, "", 0xC, 4, g_afPrecipitationCamUp, false);
    }
}

// FUNCTION PC1.2.1 0x007EE800 XB1.2.1 0x82708F18 PC1.2 0x007FDA50 PC1.1 0x00892A90 PC1.0 0x00892800 XB1.0 ?.
PrecipitationShader::PrecipitationShader()
{
    fParams = NiPoint3(0.0f, 0.0f, 0.0f);
    AmbientColor = NiColor::WHITE;
    m_bUsesNiRenderState = 1;
}

// Returns the shader directory prefix.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007EF1C0 XB1.2.1 0x82708E08 PC1.2 0x007FE420 PC1.1 0x00893470 PC1.0 0x008931E0 XB1.0 ?.
void PrecipitationShader::LoadPixelShaders()
{
    BSShader::tshader pshader[2];
    pshader[0].pFilename = "precipitation\\precipitation.p.hlsl";
    pshader[0].pMacros[0].Name = 0;
    memset(&pshader[0].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    pshader[1].pFilename = "precipitation\\precipitation.p.hlsl";
    pshader[1].pMacros[0].Name = "SNOW";
    pshader[1].pMacros[0].Definition = 0;
    pshader[1].pMacros[1].Name = 0;
    memset(&pshader[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    for (SInt32 i = 0; i < 2; ++i)
    {
        char ptempFName[0x104];
        char pcacheFName
[0x104];
        BSShader::MakePath(pshader[i].pFilename, ptempFName);
        sprintf(pcacheFName
, "PRECIP%03i.pso", i);
        PrecipitationShader::spPixelShader[i] = BSShader::CompilePixelShaderHLSL(ptempFName, pshader[i].pMacros, GetPixelShaderProfile(0), pcacheFName
, 0, 0);
    }
}

// Returns the vertex shader directory prefix.

#pragma warning(push)
#pragma warning(disable: 4716)
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007EF000 XB1.2.1 0x82708C98 PC1.2 0x007FE260 PC1.1 0x008932C0 PC1.0 0x00893030 XB1.0 ?.
bool PrecipitationShader::LoadVertexShaders()
{
    BSShader::tshader pshader[4];
    pshader[0].pFilename = "precipitation\\precipitation.v.hlsl";
    pshader[0].pMacros[0].Name = "BILLBOARD_UP";
    pshader[0].pMacros[0].Definition = 0;
    pshader[0].pMacros[1].Name = 0;
    memset(&pshader[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[1].pFilename = "precipitation\\precipitation.v.hlsl";
    pshader[1].pMacros[0].Name = "BILLBOARD_FACE";
    pshader[1].pMacros[0].Definition = 0;
    pshader[1].pMacros[1].Name = 0;
    memset(&pshader[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pshader[2].pFilename = "precipitation\\precipitation.v.hlsl";
    pshader[2].pMacros[0].Name = "BILLBOARD_UP";
    pshader[2].pMacros[0].Definition = 0;
    pshader[2].pMacros[1].Name = "SNOW";
    pshader[2].pMacros[1].Definition = 0;
    pshader[2].pMacros[2].Name = 0;
    memset(&pshader[2].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pshader[3].pFilename = "precipitation\\precipitation.v.hlsl";
    pshader[3].pMacros[0].Name = "BILLBOARD_FACE";
    pshader[3].pMacros[0].Definition = 0;
    pshader[3].pMacros[1].Name = "SNOW";
    pshader[3].pMacros[1].Definition = 0;
    pshader[3].pMacros[2].Name = 0;
    memset(&pshader[3].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    for (SInt32 i = 0; i < 4; ++i)
    {
        char ptempFName[0x104];
        char pcacheFName
[0x104];
        BSShader::MakePath(pshader[i].pFilename, ptempFName);
        sprintf(pcacheFName
, "PRECIP%03i.vso", i);
        PrecipitationShader::spVertexShader[i] = BSShader::CompileVertexShaderHLSL(ptempFName, pshader[i].pMacros, GetVertexShaderProfile(), pcacheFName
, 0, 0);
    }
    // The retail build falls off the end here (no return value is set).
#ifdef VIBLIVION
    return true;   // retail falls off the end; callers ignore the result
#endif
}
#pragma warning(pop)

// FUNCTION PC1.2.1 0x007EE8A0 XB1.2.1 0x82708FD0 PC1.2 0x007FDB00 PC1.1 0x00892B20 PC1.0 0x00892890 XB1.0 ?.
PrecipitationShader::~PrecipitationShader()
{
    for (int i = 0; i < 4; i++)
        PrecipitationShader::spVertexShader[i] = 0;
    for (int i = 0; i < 2; i++)
        PrecipitationShader::spPixelShader[i] = 0;
    for (int i = 0; i < 1; i++)
        PrecipitationShader::spPass[i] = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007EEE40 XB1.2.1 0x827094E8 PC1.2 0x007FE0A0 PC1.1 0x00893130 PC1.0 0x00892EA0 XB1.0 ?.
BSShaderManager::SDInfo* PrecipitationShader::CreateShader()
{
    PrecipitationShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 3, 2);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 7, 5, 1, 0);
    pPair->spShaderDecl->SetEntry(1, 0, 6, 0x80000000, 2, 5, 1, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pshader = new PrecipitationShader;
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pshader->CreateConstantMaps();
    pshader->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    pPair->spShader = pshader;
    return pPair;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
UInt32 PrecipitationShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    m_pkD3DRenderState->ApplyWireframe((const NiWireframeProperty*)((NiPropertyState*)pkState)->GetAt(8));
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x007FAA90 XB1.2.1 ? PC1.2 F0x0081A6F0 PC1.1 F0x008A9080 PC1.0 F0x008927C0 XB1.0 ?.
void PrecipitationShader::LoadShaders()
{
    LoadVertexShaders();
    LoadPixelShaders();
}
