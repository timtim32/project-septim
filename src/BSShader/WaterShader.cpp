// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/watershader.cpp).
#include "BSShader/BlurShader.h"
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "RHI/RHI.h"
#endif
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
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
#include "BSShader/RefractionShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShader/WaterShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/BSFogProperty.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESWater.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x007DCBB0 XB1.2.1 0x826F7DF0 PC1.2 0x007EBBB0 PC1.1 0x00883B10 PC1.0 0x00885680 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007DB4A0 XB1.2.1 0x82831F40 PC1.2 0x007EA4A0 PC1.1 0x00806170 PC1.0 0x00806050 XB1.0 ?.
SInt32 WaterShader::GetShaderType()
{
    return 0x18;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007DC8C0 XB1.2.1 0x826F7CF0 PC1.2 0x007EB8C0 PC1.1 0x00883800 PC1.0 0x00885370 XB1.0 ?.
void WaterShader::ReloadShaders()
{
    LoadShaders();
    LoadStagesAndPasses();
}

// GLOBAL PC1.2.1 0x00B45F38 XB1.2.1 0x82A8A6C8 PC1.2 0x00BA1AB8 PC1.1 0x00B6BF70 PC1.0 0x00B52890 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(WaterShader, NiD3DDefaultShader);

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007DC970 XB1.2.1 0x826F7008 PC1.2 0x007EB970 PC1.1 0x008838B0 PC1.0 0x00885420 XB1.0 ?.
void WaterShader::ClearPassStages()
{
    for (UInt32 i = 0; i < 16; ++i)
        ClearPass(spPass[i]);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007DD370 XB1.2.1 0x826F8628 PC1.2 0x007EC370 PC1.1 0x00884330 PC1.0 0x00885EA0 XB1.0 ?.
bool WaterShader::SetupGeometry(NiGeometry* apGeometry)
{
    BSShaderProperty* pProperty = (BSShaderProperty*)apGeometry->GetProperty(NiProperty::SHADE);
    int iMatch = 0;
    if (pProperty)
        iMatch = pProperty->GetShaderPropertyType() == 0xC;
    if (!iMatch)
    {
        if (pProperty)
        {
            apGeometry->RemoveProperty(4);
        }
        BSShaderProperty* pNew = new WaterShaderProperty;
        NiProperty* pMaterial = apGeometry->GetProperty(NiProperty::MATERIAL);
        if (pMaterial && pMaterial->GetName() && !_stricmp(pMaterial->GetName(), "lava"))
            g_bWaterShaderFlag = true;
        apGeometry->AttachProperty(pNew);
        if (!pNew->SetupGeometry(apGeometry))
        {
            apGeometry->DetachProperty(pNew);
            return false;
        }
    }
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007DC8D0 XB1.2.1 0x826F7D28 PC1.2 0x007EB8D0 PC1.1 0x00883810 PC1.0 0x00885380 XB1.0 ?.
bool WaterShader::Initialize()
{
    bool bResult = BSShader::Initialize();
    spWaterVertexShader = 0;
    for (UInt32 i = 0; i < 16; ++i)
    {
        spWaterPixelShader[i] = 0;
        spPass[i] = 0;
    }
    return bResult;
}

// GLOBAL PC1.2.1 0x00B45DD4 XB1.2.1 ? PC1.2 0x00BA1954 PC1.1 0x00B6BE10 PC1.0 0x00B52730 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::pEyeDir;

// GLOBAL PC1.2.1 0x00B45DF4 XB1.2.1 ? PC1.2 0x00BA1974 PC1.1 0x00B6BE30 PC1.0 0x00B52750 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::pSunDir;

// GLOBAL PC1.2.1 0x00B45E04 XB1.2.1 ? PC1.2 0x00BA1984 PC1.1 0x00B6BE40 PC1.0 0x00B52760 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::pSunColor;

// GLOBAL PC1.2.1 0x00B45E14 XB1.2.1 ? PC1.2 0x00BA1994 PC1.1 0x00B6BE70 PC1.0 0x00B52790 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::pShallowColor;

// GLOBAL PC1.2.1 0x00B45E24 XB1.2.1 ? PC1.2 0x00BA19A4 PC1.1 0x00B6BE50 PC1.0 0x00B52770 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::pDeepColor;

// GLOBAL PC1.2.1 0x00B45E34 XB1.2.1 ? PC1.2 0x00BA19B4 PC1.1 0x00B6BE60 PC1.0 0x00B52780 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::pReflectionColor;

// GLOBAL PC1.2.1 0x00B45E44 XB1.2.1 ? PC1.2 0x00BA19C4 PC1.1 0x00B6BE80 PC1.0 0x00B527A0 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::pVarAmounts;

// GLOBAL PC1.2.1 0x00B45E64 XB1.2.1 ? PC1.2 0x00BA19E4 PC1.1 0x00B6BEA0 PC1.0 0x00B527C0 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::pScrollSpeed;

// GLOBAL PC1.2.1 0x00B45E74 XB1.2.1 ? PC1.2 0x00BA19F4 PC1.1 0x00B6BEB0 PC1.0 0x00B527D0 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::pFogParam;

// GLOBAL PC1.2.1 0x00B45E84 XB1.2.1 ? PC1.2 0x00BA1A04 PC1.1 0x00B6BEC0 PC1.0 0x00B527E0 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::pFogColor;

// GLOBAL PC1.2.1 0x00B45E94 XB1.2.1 ? PC1.2 0x00BA1A14 PC1.1 0x00B6BE40 PC1.0 0x00B52760 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::pFresnelRI;

// GLOBAL PC1.2.1 0x00B45EA4 XB1.2.1 ? PC1.2 0x00BA1A24 PC1.1 0x00B6BE60 PC1.0 0x00B52780 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::fTile;

// GLOBAL PC1.2.1 0x00B45EB4 XB1.2.1 ? PC1.2 0x00BA1A34 PC1.1 0x00B6BEF0 PC1.0 0x00B52810 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::pBlendRadius;

// GLOBAL PC1.2.1 0x00B45EC4 XB1.2.1 ? PC1.2 0x00BA1A44 PC1.1 0x00B6BEA0 PC1.0 0x00B527C0 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::pNormalOffset;

// GLOBAL PC1.2.1 0x00B45ED4 XB1.2.1 ? PC1.2 0x00BA1A54 PC1.1 0x00B6BE70 PC1.0 0x00B52790 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::pQPosAdjust;

// GLOBAL PC1.2.1 0x00B45EE4 XB1.2.1 ? PC1.2 0x00BA1A64 PC1.1 0x00B6BF20 PC1.0 0x00B52840 XB1.0 ?. Name src: OR PDB
NiColorA WaterShader::pDepthOffset;

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007DB4B0 XB1.2.1 0x826F62F8 PC1.2 0x007EA4B0 PC1.1 0x00882380 PC1.0 0x00883F10 XB1.0 ?.
void WaterShader::CreateConstantMaps()
{
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("Scroll", 0x10000007, 0, 0, 1, "", 0x10, 4, &WaterShader::pScrollSpeed, false);
        m_spPixelConstantMap->AddEntry("EyePos", 0x10000007, 0, 1, 1, "", 0x10, 4, &WaterShader::pEyeDir, false);
        m_spPixelConstantMap->AddEntry("SunDir", 0x10000007, 0, 2, 1, "", 0x10, 4, &WaterShader::pSunDir, false);
        m_spPixelConstantMap->AddEntry("SunColor", 0x10000007, 0, 3, 1, "", 0x10, 4, &WaterShader::pSunColor, false);
        m_spPixelConstantMap->AddEntry("NormalOffset", 0x10000007, 0, 4, 1, "", 0x10, 4, &WaterShader::pNormalOffset, false);
        m_spPixelConstantMap->AddEntry("ShallowColor", 0x10000007, 0, 5, 1, "", 0x10, 4, &WaterShader::pShallowColor, false);
        m_spPixelConstantMap->AddEntry("DeepColor", 0x10000007, 0, 6, 1, "", 0x10, 4, &WaterShader::pDeepColor, false);
        m_spPixelConstantMap->AddEntry("ReflectionColor", 0x10000007, 0, 7, 1, "", 0x10, 4, &WaterShader::pReflectionColor, false);
        m_spPixelConstantMap->AddEntry("VarAmounts", 0x10000007, 0, 8, 1, "", 0x10, 4, &WaterShader::pVarAmounts, false);
        m_spPixelConstantMap->AddEntry("FogParam", 0x10000007, 0, 9, 1, "", 0x10, 4, &WaterShader::pFogParam, false);
        m_spPixelConstantMap->AddEntry("FogColor", 0x10000007, 0, 0xa, 1, "", 0x10, 4, &WaterShader::pFogColor, false);
        m_spPixelConstantMap->AddEntry("FresnelRI", 0x10000007, 0, 0xb, 1, "", 0x10, 4, &WaterShader::pFresnelRI, false);
        m_spPixelConstantMap->AddEntry("BlendRadius", 0x10000007, 0, 0xc, 1, "", 0x10, 4, &WaterShader::pBlendRadius, false);
    }
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("WorldViewProjTranspose", 0x20000009, 0, 0, 4, 0, 0, 0, 0, false);
        m_spVertexConstantMap->AddPredefinedEntry("WorldTranspose", 0x20000009, 4, "");
        m_spVertexConstantMap->AddEntry("Tile", 0x10000007, 0, 8, 1, "", 0x10, 4, &WaterShader::fTile, false);
        m_spVertexConstantMap->AddEntry("QPosAdjust", 0x10000007, 0, 9, 1, "", 0x10, 4, &WaterShader::pQPosAdjust, false);
        m_spVertexConstantMap->AddEntry("DepthOffset", 0x10000007, 0, 0xa, 1, "", 0x10, 4, &WaterShader::pDepthOffset, false);
    }
}

// Type location src: inferred.
struct WaterFloat4
{
    float v[4];  // Name src: inferred
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007DB1B0 XB1.2.1 0x826F6F30 PC1.2 0x007EA1B0 PC1.1 0x008820C0 PC1.0 0x00883C50 XB1.0 ?.
UInt32 WaterShader::SetupTransformations(NiGeometry* geometry, const NiSkinInstance* skin, const NiSkinPartition::Partition* partition, NiGeometryData::RendererData* rendererData, const NiPropertyState* state, const NiDynamicEffectState* effects, const NiTransform& world, const NiBound& worldBound)
{
    m_pkD3DRenderer->SetModelTransform(world, false);
    WaterFloat4 kPosition = *(WaterFloat4*)&BSShaderLightingProperty::pShaderLightConstants[28];
    NiPoint3 kLocal = *(NiPoint3*)&kPosition - NiRenderer::PosAdjust;
    kPosition.v[0] = kLocal.x;
    kPosition.v[1] = kLocal.y;
    kPosition.v[2] = kLocal.z;
    kPosition.v[3] = 0.0f;
    (*(WaterFloat4*)&WaterShader::pEyeDir) = kPosition;
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007DB160 XB1.2.1 ? PC1.2 0x007EA160 PC1.1 0x00882070 PC1.0 0x00883C00 XB1.0 ?.
UInt32 WaterShader::PostRender(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiSkinPartition::Partition* apPartition, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->m_pkD3DRenderState->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    return BSShader::PostRender(apGeometry, apSkin, apPartition, apRendererData, apState, apEffects, arWorld, arWorldBound);
}

// GLOBAL PC1.2.1 0x00B45E54 XB1.2.1 ? PC1.2 0x00BA19D4 PC1.1 0x00B6BE90 PC1.0 0x00B527B0 XB1.0 ?. Name src: inferred
float g_afWaterScrollRate[2];

// GLOBAL PC1.2.1 0x00B45DB8 XB1.2.1 ? PC1.2 0x00BA1938 PC1.1 0x00B6BDF8 PC1.0 0x00B52718 XB1.0 ?. Name src: OR PDB
bool WaterShader::bInterior;

// GLOBAL PC1.2.1 0x00B45DB9 XB1.2.1 ? PC1.2 0x00BA1939 PC1.1 0x00B6BDF9 PC1.0 0x00B52719 XB1.0 ?. Name src: OR PDB
bool WaterShader::bDepth;

// GLOBAL PC1.2.1 0x00B45DBA XB1.2.1 ? PC1.2 0x00BA193A PC1.1 0x00B6BE00 PC1.0 0x00B52720 XB1.0 ?. Name src: OR PDB
bool WaterShader::bUseLavaPass;

// GLOBAL PC1.2.1 0x00B45DBB XB1.2.1 ? PC1.2 0x00BA193B PC1.1 0x00B6BE01 PC1.0 0x00B52721 XB1.0 ?. Name src: OR PDB
bool WaterShader::bUnderWater;

// GLOBAL PC1.2.1 0x00B45DBC XB1.2.1 ? PC1.2 0x00BA193C PC1.1 0x00B6BDFC PC1.0 0x00B5271C XB1.0 ?. Name src: OR PDB
SInt32 WaterShader::iDepthTextureSize;

// GLOBAL PC1.2.1 0x00B45DC0 XB1.2.1 ? PC1.2 0x00BA1940 PC1.1 0x00B6BE02 PC1.0 0x00B52722 XB1.0 ?. Name src: OR PDB
bool WaterShader::bNoReflections;

// GLOBAL PC1.2.1 0x00B45DC4 XB1.2.1 ? PC1.2 0x00BA1944 PC1.1 0x00B6BE04 PC1.0 0x00B52724 XB1.0 ?. Name src: OR PDB
float WaterShader::fFresnelAmount;

// GLOBAL PC1.2.1 0x00B45DD0 XB1.2.1 ? PC1.2 0x00BA1950 PC1.1 0x00B6BE0C PC1.0 0x00B5272C XB1.0 ?. Name src: OR PDB
bool WaterShader::bUseEditorWater;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
static inline float WaterTimeNow() { return BSShaderManager::pTimerFunction ? BSShaderManager::pTimerFunction(1) : 0.0f; }
#else
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
static inline float WaterTimeNow() { return BSShaderManager::pTimerFunction ? BSShaderManager::pTimerFunction(1, 1) : 0.0f; }
#endif
#ifdef VIBLIVION
WaterSSRRequest g_kWaterSSR = {};
float g_fWaterReflectionHeight = 0.0f;

void WaterShader::SendScreenSpaceReflections(NiD3DPass* apPass)
{
    // Once per world draw, at the first water draw that samples the rendered exterior reflection, or at the first
    // interior water surface draw: the opaque scene is in the colour and depth targets then, the water and what draws
    // after it not yet.
    if (!g_kWaterSSR.bOn || g_kWaterSSR.bSent || !rhi::g_pActiveDevice || WaterShader::bUnderWater)
        return;
    bool bInterior = WaterShader::bInterior;
    NiDX9TextureData* pData = 0;
    if (bInterior)
    {
        // The surface passes (0-5) and the wading passes (7-10); not under water, lava, LOD or editor water.
        bool bSurface = false;
        for (int i = 0; i <= 10; i++)
            if (i != 6 && (NiD3DPass*)spPass[i] == apPass)
                bSurface = true;
        if (!bSurface || !g_kWaterSSR.bInteriorWater)
            return;
    }
    else
    {
        if (!pReflectionTexture || apPass->m_kStages.GetAt(0)->m_pkTexture != (NiTexture*)pReflectionTexture)
            return;
        pData = (NiDX9TextureData*)pReflectionTexture->GetRendererData();
        if (!pData || !pData->GetD3DTexture())
            return;
    }
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    if (!pRenderer || pRenderer->GetD3DProj()[11] == 0.0f)
        return;
    g_kWaterSSR.bSent = true;
    float fPlane = (bInterior ? g_kWaterSSR.fInteriorWaterZ : g_fWaterReflectionHeight) - g_kWaterSSR.fCameraZ;
    if (fPlane >= 0.0f)
    {
        g_kWaterSSR.pStatus = "idle (camera at or below the reflection plane)";
        return;
    }
    rhi::ReflectionParams k;
    k.iMode = bInterior ? rhi::kReflectMarch : rhi::kReflectWrite;
    k.fFresnel = WaterShader::fFresnelAmount;
    k.fIntensity = g_kWaterSSR.fIntensity;
    k.iQuality = g_kWaterSSR.iQuality;
    k.iDebug = g_kWaterSSR.iDebug;
    k.pTarget = pData ? (rhi::Texture*)pData->GetD3DTexture() : 0;
    memcpy(k.afView, pRenderer->GetD3DView(), sizeof(k.afView));
    memcpy(k.afProj, pRenderer->GetD3DProj(), sizeof(k.afProj));
    k.fPlaneHeight = fPlane;
    rhi::g_pActiveDevice->ApplyReflections(k);
    g_kWaterSSR.pStatus = nullptr;
    g_kWaterSSR.bComposite = bInterior;
}
#endif

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007DCBD0 XB1.2.1 0x826F7E40 PC1.2 0x007EBBD0 PC1.1 0x00883B30 PC1.0 0x008856A0 XB1.0 ?.
UInt32 WaterShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    WaterShaderProperty* pProperty = (WaterShaderProperty*)apState->GetShade();
    bool bA = WaterShader::bNoReflections;
    NiD3DPass* pPass = 0;
    switch (g_iShaderMode)
    {
    case BSSM_WATER:
        if (bA)
        {
            if (WaterShader::bInterior)
                pPass = spPass[5];
            else
                pPass = spPass[2];
        }
        else if (WaterShader::bInterior)
            pPass = spPass[4];
        else
            pPass = spPass[0];
        break;
    case BSSM_WATER_WADING:
        if (WaterShader::bInterior)
        {
            if (bA)
                pPass = spPass[10];
            else
                pPass = spPass[9];
        }
        else if (bA)
            pPass = spPass[8];
        else
            pPass = spPass[7];
        break;
    case BSSM_WATER_LAVA:
        pPass = spPass[11];
        break;
    case BSSM_WATER_LOD:
        if (WaterShader::bUseLavaPass)
            pPass = spPass[14];
        else if (bA)
            pPass = spPass[13];
        else
            pPass = spPass[12];
        break;
    }
    if (!WaterShader::bDepth || !pRefractionTexture || !pProperty->bUseDepth)
    {
        if (pPass == spPass[0] || pPass == spPass[2])
        {
            if (bA)
                pPass = spPass[3];
            else
                pPass = spPass[1];
        }
    }
    bool bE = WaterShader::bUnderWater;
    if (bE)
        pPass = spPass[6];
    if (WaterShader::bUseLavaPass && !bE)
        pPass = spPass[11];
    if (pProperty->bLOD && !bE)
    {
        if (WaterShader::bUseLavaPass)
            pPass = spPass[14];
        else if (bA)
            pPass = spPass[13];
        else
            pPass = spPass[12];
    }
    if (WaterShader::bUseEditorWater)
        pPass = spPass[15];
    if (pPass == spPass[7] || pPass == spPass[9] || pPass == spPass[8] || pPass == spPass[10])
        WaterShader::pBlendRadius.r = pProperty->fBlendRadius;
    pBlendRadius.g = pProperty->fBlendNormalsAmount;
    pPass->m_kStages.GetAt(0)->m_pkTexture = 0;
    pPass->m_kStages.GetAt(1)->m_pkTexture = 0;
    pPass->m_kStages.GetAt(2)->m_pkTexture = 0;
    pPass->m_kStages.GetAt(3)->m_pkTexture = 0;
    pPass->m_kStages.GetAt(4)->m_pkTexture = 0;
    BSFogProperty* pExtent = (BSFogProperty*)apState->GetFog();
    if (pExtent)
    {
        float fLow = pExtent->Start;
        float fHigh = pExtent->End;
        float fRange = fHigh - fLow;
        NiColor kColor = pExtent->GetFogColor();
        WaterShader::pFogParam = NiColorA(fHigh, fRange, 0.0f, 0.0f);
        WaterShader::pFogColor = NiColorA(kColor.r, kColor.g, kColor.b, 0.0f);
    }
    if (pReflectionTexture && !WaterShader::bInterior)
        pPass->m_kStages.GetAt(0)->SetTexture(pReflectionTexture);
    else if (pInteriorReflectionTexture && WaterShader::bInterior)
        pPass->m_kStages.GetAt(0)->SetTexture(pInteriorReflectionTexture);
    else
        pPass->m_kStages.GetAt(0)->m_pkTexture = (NiTexture*)g_spShaderFlatNormalTexture;
    if (!pProperty->bLOD)
        pPass->m_kStages.GetAt(1)->SetTexture(pNormalMapTexture);
    if (pNoiseMap)
        pPass->m_kStages.GetAt(2)->SetTexture(pNoiseMap);
    if (WaterShader::bDepth)
    {
        if (pProperty->bUseDepth && pRefractionTexture)
        {
            pPass->m_kStages.GetAt(3)->SetTexture(pRefractionTexture);
            WaterShader::pDepthOffset.r = (float)pProperty->uwTexOffsetX;
            WaterShader::pDepthOffset.g = (float)pProperty->uwTexOffsetY;
        }
        else if (pRefractionTexture && (pPass == spPass[7] || pPass == spPass[8]))
            pPass->m_kStages.GetAt(3)->SetTexture(pRefractionTexture);
    }
    if (pProperty->bDisplacement && pProperty->pDisplacementNormalMap)
        pPass->m_kStages.GetAt(4)->SetTexture(pProperty->pDisplacementNormalMap);
    WaterShader::pScrollSpeed.r += WaterTimeNow() * g_afWaterScrollRate[0];
    WaterShader::pScrollSpeed.g += WaterTimeNow() * g_afWaterScrollRate[1];
    if (WaterShader::pScrollSpeed.r >= 1.0f)
        WaterShader::pScrollSpeed.r = 0.0f;
    if (WaterShader::pScrollSpeed.g >= 1.0f)
        WaterShader::pScrollSpeed.g = 0.0f;
    WaterShader::pFresnelRI.r = WaterShader::fFresnelAmount;
    NiPoint3 kO = NiRenderer::PosAdjust;
    WaterShader::pQPosAdjust.r = kO.x;
    WaterShader::pQPosAdjust.g = kO.y;
    WaterShader::pQPosAdjust.b = kO.z;
#ifdef VIBLIVION
    SendScreenSpaceReflections(pPass);
#endif
    m_kPasses.SetAt(m_uiPassCount, NiD3DPassPtr(pPass));
    ++m_uiPassCount;
    return 0;
}

// GLOBAL PC1.2.1 0x00B45DCC XB1.2.1 ? PC1.2 0x00BA194C PC1.1 0x00B6BE08 PC1.0 0x00B52728 XB1.0 ?. Name src: inferred
WaterShader* g_pkWaterShader;

// FUNCTION PC1.2.1 0x007DC9A0 XB1.2.1 0x826F7050 PC1.2 0x007EB9A0 PC1.1 0x008838E0 PC1.0 0x00885450 XB1.0 ?.
WaterShader::WaterShader()
{
    m_bUsesNiRenderState = 1;
    pReflectionTexture = 0;
    pInteriorReflectionTexture = 0;
    pNormalMapTexture = 0;
    pNoiseMap = 0;
    g_pkWaterShader = this;
    g_pkWaterShader = this;
    WaterShader::pScrollSpeed.r = 0.0f;
    WaterShader::pScrollSpeed.g = 0.0f;
    g_afWaterScrollRate[0] = 0.0f;
    g_afWaterScrollRate[1] = 0.0f;
    WaterShader::bUnderWater = false;
    WaterShader::bNoReflections = false;
    NiColorA kOffset(0.0f, 0.0f, 0.0f, 0.0f);
    WaterShader::pNormalOffset = kOffset;
    NiColorA kDepth(0.0f, 0.0f, 0.0f, 0.0f);
    WaterShader::pDepthOffset = kDepth;
    if (BSShaderManager::eShaderLevel <= 2)
        WaterShader::bDepth = false;
}

// Builds the sixteen water passes.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007DC1A0 XB1.2.1 0x826F75A0 PC1.2 0x007EB1A0 PC1.1 0x008830E0 PC1.0 0x00884C70 XB1.0 ?.
bool WaterShader::LoadStagesAndPasses()
{
    for (SInt32 i = 0; i < 16; ++i)
    {
        if (!(NiD3DPass*)spPass[i])
        {
            spPass[i] = NiD3DPass::CreateNewPass();
            NiPointer<NiD3DTextureStage> spStage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
            spStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
            spPass[i]->SetStage(spPass[i]->m_uiCurrentStage, spStage);
            spStage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
            spStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
            spPass[i]->SetStage(spPass[i]->m_uiCurrentStage, spStage);
            spStage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
            spStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
            spPass[i]->SetStage(spPass[i]->m_uiCurrentStage, spStage);
            spStage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
            spStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
            spPass[i]->SetStage(spPass[i]->m_uiCurrentStage, spStage);
            spStage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
            spStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
            spPass[i]->SetStage(spPass[i]->m_uiCurrentStage, spStage);
        }
        if (!(i == 7 || i == 9 || i == 8 || i == 10))
            spPass[i]->SetVertexShader(spWaterVertexShader);
        else
            spPass[i]->m_spVertexShader = (NiD3DVertexShader*)(NiRefObject*)spWaterVertexShader_Vc;
        spPass[i]->m_spPixelShader = (NiD3DPixelShader*)spWaterPixelShader[i];
    spPass[i]->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass[i]->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass[i]->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    spPass[i]->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    spPass[i]->SetRenderState(D3DRS_ALPHAREF, 0, false);
    spPass[i]->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
    spPass[i]->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
        if (i == 12)
        {
            spPass[12]->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
            spPass[12]->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
#ifdef XENON
            spPass[12]->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, 0, false);
#endif
        }
        else
        {
        spPass[i]->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    spPass[i]->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    spPass[i]->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    spPass[i]->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
#ifdef XENON
    spPass[i]->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, 1, false);
#endif
            if (i == 7 || i == 8 || i == 9 || i == 10)
            {
            spPass[i]->SetRenderState(D3DRS_STENCILENABLE, 1, false);
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    spPass[i]->SetRenderState(D3DRS_STENCILREF, 0, false); // not set by 1.0
#endif
    spPass[i]->SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_INCR, false);
#ifdef XENON
    // Xbox 360 only: the wading passes test the stencil for equality instead of always passing.
    spPass[i]->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_EQUAL, false);
#else
    spPass[i]->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS, false);
#endif
            }
            if (i == 0 || i == 2 || i == 1 || i == 3 || i == 4 || i == 5)
            {
            spPass[i]->SetRenderState(D3DRS_STENCILENABLE, 1, false);
    spPass[i]->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_EQUAL, false);
    spPass[i]->SetRenderState(D3DRS_STENCILREF, 0, false);
    spPass[i]->SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_KEEP, false);
            }
        }
    }
    return true;
}

// FUNCTION PC1.2.1 0x007DB260 XB1.2.1 0x826F7200 PC1.2 0x007EA260 PC1.1 0x00882160 PC1.0 0x00883CF0 XB1.0 ?.
WaterShader::~WaterShader()
{
    spWaterVertexShader = 0;
    for (UInt32 i = 0; i < 16; ++i)
    {
        spWaterPixelShader[i] = 0;
        spPass[i] = 0;
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007DB840 XB1.2.1 0x826F6930 PC1.2 0x007EA840 PC1.1 0x00882750 PC1.0 0x008842E0 XB1.0 ?.
void WaterShader::LoadShaders()
{
    BSShader::tshader kVertex0;
    BSShader::tshader kVertex1;
    kVertex0.pFilename = "water\\2_ab\\v\\water.v.hlsl";
    kVertex0.pMacros[0].Name = 0;
    kVertex0.pMacros[0].Definition = 0;
    kVertex0.pMacros[1].Name = 0;
    memset(&kVertex0.pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    kVertex1.pFilename = "water\\2_ab\\v\\water.v.hlsl";
    kVertex1.pMacros[0].Name = "WADING";
    kVertex1.pMacros[0].Definition = "";
    kVertex1.pMacros[1].Name = 0;
    memset(&kVertex1.pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    char pcacheFName
[0x104];
    char ptempFName[0x104];
    BSShader::MakePath(kVertex0.pFilename, ptempFName);
    sprintf(pcacheFName
, "WATER000.vso");
    spWaterVertexShader = BSShader::CompileVertexShaderHLSL(ptempFName, kVertex0.pMacros, "vs_1_1", pcacheFName
, 0, 0);
    BSShader::MakePath(kVertex1.pFilename, ptempFName);
    sprintf(pcacheFName
, "WATER001.vso");
    spWaterVertexShader_Vc = BSShader::CompileVertexShaderHLSL(ptempFName, kVertex1.pMacros, "vs_1_1", pcacheFName
, 0, 0);
    const char* pcProfile = "ps_1_3";
    if (BSShaderManager::eShaderLevel >= 2)
        pcProfile = "ps_2_0";
    char szPixelFile[0x100];
    if (BSShaderManager::eShaderLevel > 4)
        sprintf(szPixelFile, "water\\2_ab\\p\\water.p.hlsl");
    else
        sprintf(szPixelFile, "water\\2_0\\p\\water.p.hlsl");
    BSShader::tshader akPixel[16];
    akPixel[0].pFilename = szPixelFile;
    akPixel[0].pMacros[0].Name = "WATER";
    akPixel[0].pMacros[0].Definition = "";
    akPixel[0].pMacros[1].Name = "REFLECTIONS";
    akPixel[0].pMacros[1].Definition = "";
    akPixel[0].pMacros[2].Name = "DEPTH";
    akPixel[0].pMacros[2].Definition = "";
    akPixel[0].pMacros[3].Name = "FOG";
    akPixel[0].pMacros[3].Definition = "";
    akPixel[0].pMacros[4].Name = 0;
    memset(&akPixel[0].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akPixel[1].pFilename = szPixelFile;
    akPixel[1].pMacros[0].Name = "WATER";
    akPixel[1].pMacros[0].Definition = "";
    akPixel[1].pMacros[1].Name = "REFLECTIONS";
    akPixel[1].pMacros[1].Definition = "";
    akPixel[1].pMacros[2].Name = "FOG";
    akPixel[1].pMacros[2].Definition = "";
    akPixel[1].pMacros[3].Name = 0;
    memset(&akPixel[1].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akPixel[2].pFilename = szPixelFile;
    akPixel[2].pMacros[0].Name = "WATER";
    akPixel[2].pMacros[0].Definition = "";
    akPixel[2].pMacros[1].Name = "DEPTH";
    akPixel[2].pMacros[1].Definition = "";
    akPixel[2].pMacros[2].Name = "FOG";
    akPixel[2].pMacros[2].Definition = "";
    akPixel[2].pMacros[3].Name = 0;
    memset(&akPixel[2].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akPixel[3].pFilename = szPixelFile;
    akPixel[3].pMacros[0].Name = "WATER";
    akPixel[3].pMacros[0].Definition = "";
    akPixel[3].pMacros[1].Name = "FOG";
    akPixel[3].pMacros[1].Definition = "";
    akPixel[3].pMacros[2].Name = 0;
    memset(&akPixel[3].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akPixel[4].pFilename = szPixelFile;
    akPixel[4].pMacros[0].Name = "WATER";
    akPixel[4].pMacros[0].Definition = "";
    akPixel[4].pMacros[1].Name = "INTERIORWATER";
    akPixel[4].pMacros[1].Definition = "";
    akPixel[4].pMacros[2].Name = "REFLECTIONS";
    akPixel[4].pMacros[2].Definition = "";
    akPixel[4].pMacros[3].Name = "FOG";
    akPixel[4].pMacros[3].Definition = "";
    akPixel[4].pMacros[4].Name = 0;
    memset(&akPixel[4].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akPixel[5].pFilename = szPixelFile;
    akPixel[5].pMacros[0].Name = "WATER";
    akPixel[5].pMacros[0].Definition = "";
    akPixel[5].pMacros[1].Name = "INTERIORWATER";
    akPixel[5].pMacros[1].Definition = "";
    akPixel[5].pMacros[2].Name = "FOG";
    akPixel[5].pMacros[2].Definition = "";
    akPixel[5].pMacros[3].Name = 0;
    memset(&akPixel[5].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akPixel[6].pFilename = szPixelFile;
    akPixel[6].pMacros[0].Name = "UNDERWATER";
    akPixel[6].pMacros[0].Definition = "";
    akPixel[6].pMacros[1].Name = "FOG";
    akPixel[6].pMacros[1].Definition = "";
    akPixel[6].pMacros[2].Name = 0;
    memset(&akPixel[6].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akPixel[7].pFilename = szPixelFile;
    akPixel[7].pMacros[0].Name = "WATER";
    akPixel[7].pMacros[0].Definition = "";
    akPixel[7].pMacros[1].Name = "REFLECTIONS";
    akPixel[7].pMacros[1].Definition = "";
    akPixel[7].pMacros[2].Name = "WADING";
    akPixel[7].pMacros[2].Definition = "";
    akPixel[7].pMacros[3].Name = "DEPTH";
    akPixel[7].pMacros[3].Definition = "";
    akPixel[7].pMacros[4].Name = "FOG";
    akPixel[7].pMacros[4].Definition = "";
    akPixel[7].pMacros[5].Name = 0;
    memset(&akPixel[7].pMacros[5].Definition, 0, BSSHADER_MACRO_TAIL(5, Definition));
    akPixel[8].pFilename = szPixelFile;
    akPixel[8].pMacros[0].Name = "WATER";
    akPixel[8].pMacros[0].Definition = "";
    akPixel[8].pMacros[1].Name = "WADING";
    akPixel[8].pMacros[1].Definition = "";
    akPixel[8].pMacros[2].Name = "DEPTH";
    akPixel[8].pMacros[2].Definition = "";
    akPixel[8].pMacros[3].Name = "FOG";
    akPixel[8].pMacros[3].Definition = "";
    akPixel[8].pMacros[4].Name = 0;
    memset(&akPixel[8].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akPixel[9].pFilename = szPixelFile;
    akPixel[9].pMacros[0].Name = "WATER";
    akPixel[9].pMacros[0].Definition = "";
    akPixel[9].pMacros[1].Name = "INTERIORWATER";
    akPixel[9].pMacros[1].Definition = "";
    akPixel[9].pMacros[2].Name = "REFLECTIONS";
    akPixel[9].pMacros[2].Definition = "";
    akPixel[9].pMacros[3].Name = "WADING";
    akPixel[9].pMacros[3].Definition = "";
    akPixel[9].pMacros[4].Name = "FOG";
    akPixel[9].pMacros[4].Definition = "";
    akPixel[9].pMacros[5].Name = 0;
    memset(&akPixel[9].pMacros[5].Definition, 0, BSSHADER_MACRO_TAIL(5, Definition));
    akPixel[10].pFilename = szPixelFile;
    akPixel[10].pMacros[0].Name = "WATER";
    akPixel[10].pMacros[0].Definition = "";
    akPixel[10].pMacros[1].Name = "INTERIORWATER";
    akPixel[10].pMacros[1].Definition = "";
    akPixel[10].pMacros[2].Name = "WADING";
    akPixel[10].pMacros[2].Definition = "";
    akPixel[10].pMacros[3].Name = "FOG";
    akPixel[10].pMacros[3].Definition = "";
    akPixel[10].pMacros[4].Name = 0;
    memset(&akPixel[10].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akPixel[11].pFilename = szPixelFile;
    akPixel[11].pMacros[0].Name = "LAVA";
    akPixel[11].pMacros[0].Definition = "";
    akPixel[11].pMacros[1].Name = "FOG";
    akPixel[11].pMacros[1].Definition = "";
    akPixel[11].pMacros[2].Name = 0;
    memset(&akPixel[11].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akPixel[12].pFilename = szPixelFile;
    akPixel[12].pMacros[0].Name = "WATER";
    akPixel[12].pMacros[0].Definition = "";
    akPixel[12].pMacros[1].Name = "REFLECTIONS";
    akPixel[12].pMacros[1].Definition = "";
    akPixel[12].pMacros[2].Name = "LOD";
    akPixel[12].pMacros[2].Definition = "";
    akPixel[12].pMacros[3].Name = "FOG";
    akPixel[12].pMacros[3].Definition = "";
    akPixel[12].pMacros[4].Name = 0;
    memset(&akPixel[12].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akPixel[13].pFilename = szPixelFile;
    akPixel[13].pMacros[0].Name = "WATER";
    akPixel[13].pMacros[0].Definition = "";
    akPixel[13].pMacros[1].Name = "LOD";
    akPixel[13].pMacros[1].Definition = "";
    akPixel[13].pMacros[2].Name = "FOG";
    akPixel[13].pMacros[2].Definition = "";
    akPixel[13].pMacros[3].Name = 0;
    memset(&akPixel[13].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akPixel[14].pFilename = szPixelFile;
    akPixel[14].pMacros[0].Name = "LAVA";
    akPixel[14].pMacros[0].Definition = "";
    akPixel[14].pMacros[1].Name = "LOD_LAVA";
    akPixel[14].pMacros[1].Definition = "";
    akPixel[14].pMacros[2].Name = "FOG";
    akPixel[14].pMacros[2].Definition = "";
    akPixel[14].pMacros[3].Name = 0;
    memset(&akPixel[14].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akPixel[15].pFilename = szPixelFile;
    akPixel[15].pMacros[0].Name = "WATER";
    akPixel[15].pMacros[0].Definition = "";
    akPixel[15].pMacros[1].Name = "REFLECTIONS";
    akPixel[15].pMacros[1].Definition = "";
    akPixel[15].pMacros[2].Name = 0;
    memset(&akPixel[15].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    for (SInt32 i = 0; i < 16; ++i)
    {
        if (akPixel[i].pFilename)
        {
            BSShader::MakePath(akPixel[i].pFilename, ptempFName);
            sprintf(pcacheFName
, "WATER%03i.pso", i);
            spWaterPixelShader[i] = BSShader::CompilePixelShaderHLSL(ptempFName, akPixel[i].pMacros, pcProfile, pcacheFName
, 0, 1);
        }
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007DD1E0 XB1.2.1 0x826F84B0 PC1.2 0x007EC1E0 PC1.1 0x008841B0 PC1.0 0x00885D20 XB1.0 ?.
BSShaderManager::SDInfo* WaterShader::CreateShader()
{
    WaterShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 2, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 7, 5, 1, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pshader = new WaterShader;
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pshader->CreateConstantMaps();
    pshader->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    pPair->spShader = pshader;
    return pPair;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007DF570 XB1.2.1 ? PC1.2 F0x00808DE0 PC1.1 F0x00886FC0 PC1.0 F0x00888B00 XB1.0 ?.
UInt32 WaterShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    return NiD3DShader::PreProcessPipeline(pkGeometry, pkSkin, pkRendererData, pkState, pkEffects, kWorld, kWorldBound);
}
