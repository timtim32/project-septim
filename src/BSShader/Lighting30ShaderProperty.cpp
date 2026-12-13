// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/lighting30shaderproperty.cpp).
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/HairShaderProperty.h"
#include "BSShader/Lighting30ShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderProperty.h"

// FUNCTION PC1.2.1 0x00863700 XB1.2.1 0x8276D500 PC1.2 0x00872B40 PC1.1 0x0090AEE0 PC1.0 0x0090A9C0 XB1.0 ?.

// INIT PC1.2.1 0x00A11F80 XB1.2.1 ? PC1.2 0x00A05550 PC1.1 0x009EEC00 PC1.0 0x009DD570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47860 XB1.2.1 0x82A8BD7C PC1.2 0x00BA33E0 PC1.1 0x00B6D82C PC1.0 0x00B53B94 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(Lighting30ShaderProperty, BSShaderPPLightingProperty);

// FUNCTION PC1.2.1 0x00863480 XB1.2.1 0x8276D458 PC1.2 0x008728C0 PC1.1 0x0090AC90 PC1.0 0x0090A770 XB1.0 ?.
Lighting30ShaderProperty::~Lighting30ShaderProperty()
{
    spHairLayerMap = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00863540 XB1.2.1 ? PC1.2 0x00872980 PC1.1 0x0090AD40 PC1.0 0x0090A820 XB1.0 ?.
void Lighting30ShaderProperty::CopyMembers(Lighting30ShaderProperty* pDest, NiCloningProcess& arCloneData)
{
    BSShaderPPLightingProperty::CopyMembers(pDest, arCloneData);
    pDest->kHairTintColor = kHairTintColor;
    pDest->spHairLayerMap = spHairLayerMap;
}

// FUNCTION PC1.2.1 0x00863430 XB1.2.1 0x8276D3E0 PC1.2 0x00872860 PC1.1 0x0090AC40 PC1.0 0x0090A720 XB1.0 ?.
Lighting30ShaderProperty::Lighting30ShaderProperty()
{
}

// Builds "<path><suffix><ext>" from a texture path.
// Loads a texture by path into the smart pointer and returns it.

// Name src: inferred.
// FUNCTION PC1.2.1 0x008635E0 XB1.2.1 0x8276E428 PC1.2 0x00872A20 PC1.1 0x0090ADD0 PC1.0 0x0090A8B0 XB1.0 ?.
void Lighting30ShaderProperty::LoadTextures(const char* apDiffuse, bool abLoad, const char* apGlow)
{
    BSShaderPPLightingProperty::LoadTextures(apDiffuse, abLoad, apGlow);
    if (BSShaderManager::eShaderLevel >= 2)
    {
        char szPath[MAX_PATH];
        BSShaderManager::GetModifiedTextureFilename(szPath, apDiffuse, "_hl");
        if (szPath[0])
        {
            spHairLayerMap = BSShaderManager::GetTexture(szPath, abLoad, 1);
        }
    }
    if (spHairLayerMap)
    {
        ulFlags |= 0x40000;
        iLastRenderPassState = 0;
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00864400 XB1.2.1 0x8278AB90 PC1.2 0x00873840 PC1.1 0x0092A980 PC1.0 0x0090B780 XB1.0 ?.
bool Lighting30ShaderProperty::SetupGeometry(NiGeometry* apGeometry)
{
    bool bResult = BSShaderPPLightingProperty::SetupGeometry(apGeometry);
    NiProperty* pvcprop = apGeometry->GetProperty(NiProperty::VERTEX_COLOR);
    if (pvcprop)
        apGeometry->DetachProperty(pvcprop);
    return bResult;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00863400 XB1.2.1 0x8276D398 PC1.2 0x00872830 PC1.1 0x00929C20 PC1.0 0x00929750 XB1.0 ?.
UInt16 Lighting30ShaderProperty::GetNumberofPasses(NiGeometry* apGeometry)
{
    UInt32 uiPassCount = 0;
    GetRenderPasses(apGeometry, 0x2F, &uiPassCount, 0);
    return (UInt16)uiPassCount;
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008643B0 XB1.2.1 0x8276E4D8 PC1.2 0x008737F0 PC1.1 0x0090BC30 PC1.0 0x0090B730 XB1.0 ?.
void Lighting30ShaderProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSShaderPPLightingProperty::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(HairShaderProperty::ms_RTTI.GetName()));
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00863720 XB1.2.1 0x8276E550 PC1.2 0x00872B60 PC1.1 0x0090AF00 PC1.0 0x0090A9E0 XB1.0 ?.
NiObject* Lighting30ShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    Lighting30ShaderProperty* pClone = new Lighting30ShaderProperty;
    CopyMembers(pClone, arCloneData);
    return pClone;
}

// Shader model 3 pass list: the mode 5/6 single-pass lists, then the environment fade from the camera distance and, when the
// pass state changed, the rebuilt base, per-light and specular pass list.

// GLOBAL PC1.2.1 0x00B43074 XB1.2.1 ? PC1.2 0x00B9EBB4 PC1.1 0x00B69021 PC1.0 0x00B4F369 XB1.0 ?. Name src: inferred
extern bool g_bHDRPassSelect;
// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);
#if OBLIVION_VERSION < OBLIVION_1_1_425
bool BSShaderManager_IsRefractionEnabled();
#endif

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x008637D0 XB1.2.1 0x8276D550 PC1.2 0x00872C10 PC1.1 0x0090AFA0 PC1.0 0x0090AA80 XB1.0 ?.
BSShaderProperty::RenderPassList* Lighting30ShaderProperty::GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* asCount, bool abUpdateList)
{
    UInt32 uiState = ((UInt16)BSShaderManager::usRenderMode << 8) | aiEnabledPasses;
    NiPropertyState* pState = ((NiGeometry*)apGeom)->GetPropertyState();
    bool bSkinned = (ulFlags & 2) > 0;
    bool bFade = (ulFlags & 0x100000) > 0;
    bool bVisible = !bFade || BSShaderManager::bLiteBrite;
    if ((UInt16)BSShaderManager::usRenderMode == 5)
    {
        GetFirstActiveLight();
        if (pDepthMapRenderPassList.GetSize())
        {
            RenderPass* pPass = pDepthMapRenderPassList.GetHead();
            if (pPass->ucMaxNumLights > 0)
                pPass->ppSceneLights[0] = BSShaderManager::pShadowMapLight;
        }
        if (!pDepthMapRenderPassList.GetSize())
        {
            pDepthMapRenderPassList.RemoveAll();
            RenderPass* pPass = !bSkinned ? new RenderPass(apGeom, BSSM_3XDEPTHMAP, 1, 1, BSShaderManager::pShadowMapLight) : new RenderPass(apGeom, BSSM_3XDEPTHMAP_S, 1, 1, BSShaderManager::pShadowMapLight);
            pDepthMapRenderPassList.AddTail(pPass);
        }
        return &pDepthMapRenderPassList;
    }
    if ((UInt16)BSShaderManager::usRenderMode == 6)
    {
        if (!pLocalMapRenderPassList.GetSize())
        {
            RenderPass* pPass;
            if (bFade)
                pPass = new RenderPass(apGeom, BSSM_3XLOCALMAP_CLEAR, 1, 0, 0);
            else
                pPass = !bSkinned ? new RenderPass(apGeom, BSSM_3XLOCALMAP, 1, 0, 0) : new RenderPass(apGeom, BSSM_3XLOCALMAP_S, 1, 0, 0);
            pLocalMapRenderPassList.AddTail(pPass);
        }
        return &pLocalMapRenderPassList;
    }
    bool bLOD = (ulFlags & 0x8000) > 0;
    bool bMultiTex = (ulFlags & 0x10000) > 0;
    bool bParallax = (ulFlags & 0x800) > 0;
    bool bFlag400 = (ulFlags & 0x400) > 0;
    bool bHasGlowMap = GetGlowTexture(0) != 0;
    // Shadowed variants of the lighting passes.
    bool bShadow = !g_bHDRPassSelect && g_spCanopyShadowTexture && (BSShaderManager::iEnabledPasses & 0x20) && BSShaderManager::eShaderLevel >= 2
        && !(ulFlags & 0x2000) && GetShadowDistance() && (UInt8)(ulFlags >> 28) != 1;
    bool bEnv = (ulFlags & 0x80) > 0;
    bool bEyeEnv = (ulFlags & 0x20000) > 0;
    bool bGlow = (ulFlags & 0x200000) > 0;
    bool bVertexColors = apGeom->GetModelData()->GetColors() != 0;
    if (spTexEffectData)
        bShadow = false;
    if (ulFlags & 0x80000)
    {
        float fMatAlpha = apGeom->GetPropertyState()->GetMaterial()->GetAlpha();
        NiAlphaProperty* pAlpha = pState->GetAlpha();
        if (fMatAlpha == 1.0f)
        {
            if (pAlpha->GetAlphaBlending())
            {
                pAlpha->SetAlphaBlending(false);
                iLastRenderPassState = 0;
            }
        }
        else if (0.0f < fMatAlpha && !pAlpha->GetAlphaBlending())
        {
            pAlpha->SetAlphaBlending(true);
            iLastRenderPassState = 0;
        }
        fAlpha = fMatAlpha;
    }
    float fEnvironment = fEnvMapLODFade;
    if (bEnv && 0.0f < BSShaderManager::fEyeEnvMapLODEnd)
    {
        fEnvironment = 1.0f;
        NiBound kbound = apGeom->GetWorldBound();
        NiPoint3 keye(BSShaderLightingProperty::pShaderLightConstants[28].r, BSShaderLightingProperty::pShaderLightConstants[28].g, BSShaderLightingProperty::pShaderLightConstants[28].b);
        NiPoint3 keyepos = kbound.m_kCenter - keye;
        float fDist = keyepos.Length() - kbound.m_fRadius;
        if (bEyeEnv)
        {
            if (BSShaderManager::fEyeEnvMapLODStartFade <= fDist)
            {
                float fT = (fDist - BSShaderManager::fEyeEnvMapLODStartFade) / (BSShaderManager::fEyeEnvMapLODEnd - BSShaderManager::fEyeEnvMapLODStartFade);
                fEnvironment = 1.0f - (1.0f < fT ? 1.0f : fT);
            }
        }
        else
        {
            if (BSShaderManager::fEnvMapLODStartFade <= fDist && BSShaderManager::fEnvMapLODEnd != 0.0f)
            {
                float fT = (fDist - BSShaderManager::fEnvMapLODStartFade) / (BSShaderManager::fEnvMapLODEnd - BSShaderManager::fEnvMapLODStartFade);
                fEnvironment = 1.0f - (1.0f < fT ? 1.0f : fT);
            }
        }
        if ((fEnvironment == 0.0f) != (fEnvMapLODFade == 0.0f))
            iLastRenderPassState = 0;
    }
    fEnvMapLODFade = fEnvironment;
    if (fEnvironment == 0.0f)
        bEnv = false;
    if (iLastRenderPassState == uiState)
        return &pRenderPassList;
    ClearRenderPasses();
    if (0.0f == fAlpha)
        return &pRenderPassList;
    if (!bVisible)
        return &pRenderPassList;
    if (bLOD)
    {
#if OBLIVION_VERSION < OBLIVION_1_1_425
        // 1.1 change: the LOD pass is no longer gated on refraction being enabled.
        if (BSShaderManager_IsRefractionEnabled())
#endif
        {
            RenderPass* pPass = new RenderPass(apGeom, BSSM_ZONLY, 1, 0, 0);
            pPass->usPassEnum = bSkinned ? 0x157 : 0x156;
            pRenderPassList.AddHead(pPass);
        }
    }
    else if (bMultiTex)
    {
#if OBLIVION_VERSION < OBLIVION_1_1_425
        // 1.1 change: the multitexture pass is no longer gated on refraction being enabled.
        if (BSShaderManager_IsRefractionEnabled())
#endif
        {
            RenderPass* pPass = new RenderPass(apGeom, BSSM_ZONLY, 1, 0, 0);
            pPass->usPassEnum = 0x158;
            pRenderPassList.AddHead(pPass);
        }
    }
    else
    {
        // The lighting pass: the sun first, then every light that is not a shadow caster.
        ShadowSceneLight* pSun = BSShaderManager::GetShadowSceneNode((UInt8)(ulFlags >> 28))->pSunLight;
        RenderPass* pPass = new RenderPass(apGeom, BSSM_ZONLY, 1, 0, 0);
        pPass->ucMaxNumLights = 1;
        for (ShadowSceneLight* pLight = GetFirstActiveLight(); pLight; pLight = GetNextActiveLight())
        {
            if (!pLight->bCastShadow)
                pPass->ucMaxNumLights++;
        }
        if (pPass->ucMaxNumLights > 0)
        {
            pPass->ppSceneLights = new ShadowSceneLight*[pPass->ucMaxNumLights];
            pPass->ppSceneLights[0] = pSun;
            UInt32 uiCount = 1;
            for (ShadowSceneLight* pLight = GetFirstActiveLight(); pLight; pLight = GetNextActiveLight())
            {
                if (!pLight->bCastShadow)
                    pPass->ppSceneLights[uiCount++] = pLight;
            }
            pPass->ucMaxNumLights = (UInt8)uiCount;
        }
        else
            pPass->ppSceneLights = 0;
        SetFlag(0x1000000, false);
        if (ulFlags & 0x40000)
            pPass->usPassEnum = bShadow ? 0x13C : 0x12F;
        else if (!bSkinned)
        {
            if (bParallax)
                pPass->usPassEnum = bVertexColors ? (bShadow ? 0x144 : 0x137) : (bShadow ? 0x13D : 0x130);
            else if (bFlag400)
                pPass->usPassEnum = bShadow ? 0x13E : 0x131;
            else if (bHasGlowMap)
                pPass->usPassEnum = bVertexColors ? (bShadow ? 0x145 : 0x138) : (bShadow ? 0x140 : 0x133);
            else
                pPass->usPassEnum = bVertexColors ? (bShadow ? 0x142 : 0x135) : (bShadow ? 0x13A : 0x12D);
        }
        else if (bParallax)
        {
            if (g_pfnShaderLog)
                g_pfnShaderLog("SHADER ERROR : no shader to handle BSSM_3x_SPx ( skinned & parallax )", 0);
        }
        else if (bFlag400)
            pPass->usPassEnum = bShadow ? 0x13F : 0x132;
        else if (bHasGlowMap)
            pPass->usPassEnum = bVertexColors ? (bShadow ? 0x146 : 0x139) : (bShadow ? 0x141 : 0x134);
        else
            pPass->usPassEnum = bVertexColors ? (bShadow ? 0x143 : 0x136) : (bShadow ? 0x13B : 0x12E);
        pRenderPassList.AddHead(pPass);
        if (1.0f > fAlpha && BSShaderManager::GetAccumulator()->IsGroupingAlphas())
        {
            pPass = new RenderPass(apGeom, BSSM_ZONLY, 1, 0, 0);
            pPass->usPassEnum = bSkinned ? 5 : 4;
            pRenderPassList.AddHead(pPass);
        }
        if (spTexEffectData)
        {
            pPass = new RenderPass(apGeom, BSSM_ZONLY, 1, 0, 0);
            pPass->usPassEnum = bSkinned ? 0x15F : 0x15E;
            pRenderPassList.AddTail(pPass);
        }
        if (bEnv)
        {
            if (bEyeEnv)
            {
                // Falls back to the sun when no light is active, so the pass always has a light.
                ShadowSceneLight* pLight = GetFirstActiveLight();
                RenderPass* pEye = pLight ? new RenderPass(apGeom, BSSM_ZONLY, 0, 1, pLight) : new RenderPass(apGeom, BSSM_ZONLY, 0, 1, pSun);
                pEye->usPassEnum = 0x14D;
                pRenderPassList.AddTail(pEye);
            }
            else
            {
                UInt16 usEnvType;
                if (g_bHDRPassSelect && !bGlow)
                    usEnvType = bSkinned ? 0x14B + bVertexColors : 0x148 + 2 * bVertexColors;
                else
                    usEnvType = bSkinned ? 0x14B + bVertexColors : 0x147 + 2 * bVertexColors;
                RenderPass* pEnv = new RenderPass(apGeom, BSSM_ZONLY, 0, 0, 0);
                pEnv->usPassEnum = usEnvType;
                pRenderPassList.AddTail(pEnv);
            }
        }
        for (SInt32 iDecals = kDecals.GetSize(); iDecals > 0; iDecals -= g_iDecalMax)
        {
            if (!((ulFlags & 0x100) > 0))
            {
                if ((UInt8)abUpdateList == 1)
                    pRenderPassList.AddTail(new RenderPass(apGeom, BSSM_3XDECAL, 0, 0, 0));
                else
                    ++*(UInt16*)asCount;
            }
            else
            {
                if ((UInt8)abUpdateList == 1)
                    pRenderPassList.AddTail(new RenderPass(apGeom, BSSM_3XDECAL_A, 0, 0, 0));
                else
                    ++*(UInt16*)asCount;
            }
        }
    }
    iLastRenderPassState = ((UInt16)BSShaderManager::usRenderMode << 8) | aiEnabledPasses;
    return &pRenderPassList;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x007F4F90 XB1.2.1 ? PC1.2 0x008728B0 PC1.1 F0x008427D0 PC1.0 F0x00803DE0 XB1.0 ?.
SInt32 Lighting30ShaderProperty::GetShaderPropertyType()
{
    return 10;
}
