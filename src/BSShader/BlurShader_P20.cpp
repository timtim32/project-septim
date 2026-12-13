// File src: inferred.
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/DebugShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "BSShader/BlurShader.h"
#include "BSShader/BSShader.h"

// FUNCTION PC1.2.1 0x007EAC60 XB1.2.1 0x827286B0 PC1.2 0x007F9E70 PC1.1 0x00890D00 PC1.0 0x00890A70 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007EAC80 XB1.2.1 0x827291C8 PC1.2 0x007F9E90 PC1.1 0x00890D20 PC1.0 0x00890A90 XB1.0 ?.
UInt32 BlurShader_P20::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    NiPointer<NiD3DTextureStage> spStage;
    spStage = (NiD3DTextureStage*)spPass[0]->m_kStages.GetAt(0);
    spStage->m_pkTexture = spRenderedTexture7C->GetTexture();
    spPass[0]->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[uiMode];
    spPass[0]->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[uiMode];
    if (uiBlend == 3)
    {
        spPass[0]->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
        spPass[0]->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
        spPass[0]->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    }
    else
        spPass[0]->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    m_kPasses.SetAt(m_uiPassCount, spPass[0]);
    ++m_uiPassCount;
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007EA890 XB1.2.1 0x82728F58 PC1.2 0x007F9AA0 PC1.1 0x00890940 PC1.0 0x008906B0 XB1.0 ?.
bool BlurShader_P20::LoadStagesAndPasses()
{
    spPass[0] = NiD3DPass::CreateNewPass();
    NiPointer<NiD3DTextureStage> spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
    spPass[0]->SetStage(spPass[0]->m_uiCurrentStage, spStage);
    spStage = NiD3DTextureStage::CreateNewStage();
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spPass[0]->SetStage(spPass[0]->m_uiCurrentStage, spStage);
    NiD3DVertexShader* pVertexShader = apkVertexShaders[uiMode];
    spPass[0]->m_spVertexShader = pVertexShader;
    NiD3DPixelShader* pPixelShader = apkPixelShaders[uiMode];
    spPass[0]->m_spPixelShader = pPixelShader;
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
    }
    return true;
}

// GLOBAL PC1.2.1 0x00B2D888 XB1.2.1 ? PC1.2 0x00B28738 PC1.1 0x00AE7B40 PC1.0 0x00AD2530 XB1.0 ?. Name src: inferred
static float g_afBlurP20BlendW[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
// GLOBAL PC1.2.1 0x00B2D8B8 XB1.2.1 ? PC1.2 0x00B28768 PC1.1 0x00AE7B70 PC1.0 0x00AD2560 XB1.0 ?. Name src: inferred
static float g_afBlurP20Offset[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
// GLOBAL PC1.2.1 0x00B2D898 XB1.2.1 ? PC1.2 0x00B28748 PC1.1 0x00AE7B50 PC1.0 0x00AD2540 XB1.0 ?. Name src: inferred
static float g_afBlurP20Constant0[4] = { 1.0f, 1.0f, 0.0f, 0.0f };
// GLOBAL PC1.2.1 0x00B2D8A8 XB1.2.1 ? PC1.2 0x00B28758 PC1.1 0x00AE7B60 PC1.0 0x00AD2550 XB1.0 ?. Name src: inferred
static float g_afBlurP20Constant1[4] = { 1.0f, 1.0f, 0.0f, 0.0f };

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007E9C10 XB1.2.1 0x82728070 PC1.2 0x007F8E20 PC1.1 0x0088FCC0 PC1.0 0x0088FA30 XB1.0 ?.
bool BlurShader_P20::SetupGeometry(NiGeometry* apGeometry)
{
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("blendW", 0x10000007, 0, 0, 1, "", 0x10, 4, g_afBlurP20BlendW, false);
        m_spPixelConstantMap->AddEntry("blurParams", 0x10000007, 0, 1, 1, "", 0x10, 4, g_afBlurP20Offset, false);
        m_spPixelConstantMap->AddEntry("alphaAdd", 0x10000007, 0, 2, 1, "", 0x10, 4, afAlphaAdd, false);
    }
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("texRatio0", 0x10000007, 0, 6, 1, "", 0x10, 4, g_afBlurP20Constant0, false);
        m_spVertexConstantMap->AddEntry("texRatio1", 0x10000007, 0, 7, 1, "", 0x10, 4, g_afBlurP20Constant1, false);
    }
    return NiD3DShader::SetupGeometry(apGeometry);
}

// FUNCTION PC1.2.1 0x007EAB50 XB1.2.1 0x82728580 PC1.2 0x007F9D60 PC1.1 0x00890C00 PC1.0 0x00890970 XB1.0 ?.
BlurShader_P20::BlurShader_P20()
{
    uiBlend = 0;
    uiMode = 0;
    for (int i = 0; i < 5; ++i)
    {
        apkVertexShaders[i] = 0;
        apkPixelShaders[i] = 0;
    }
    m_bUsesNiRenderState = 1;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007EAE80 XB1.2.1 0x82728700 PC1.2 0x007FA090 PC1.1 0x00890F40 PC1.0 0x00890CB0 XB1.0 ?.
BSShaderManager::SDInfo* BlurShader_P20::CreateShader()
{
    BlurShader_P20* pShader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 2, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 7, 5, 1, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pShader = new BlurShader_P20;
    pShader->Initialize();
    pShader->LoadShaders();
    pShader->LoadStagesAndPasses();
    pPair->spShader = pShader;
    ((BSShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007EA510 XB1.2.1 0x827282A0 PC1.2 0x007F9720 PC1.1 0x008905D0 PC1.0 0x00890340 XB1.0 ?.
void BlurShader_P20::LoadShaders()
{
    char szPath[0x104];
    char szName[0x104];

    BSShader::tshader akVertex[5];
    akVertex[0].pFilename = "imagespace\\1x\\v\\base.v.hlsl";
    akVertex[0].pMacros[0].Name = 0;
    akVertex[0].pMacros[0].Definition = 0;
    akVertex[0].pMacros[1].Name = 0;
    memset(&akVertex[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akVertex[1].pFilename = "imagespace\\1x\\v\\base.v.hlsl";
    akVertex[1].pMacros[0].Name = 0;
    akVertex[1].pMacros[0].Definition = 0;
    akVertex[1].pMacros[1].Name = 0;
    memset(&akVertex[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akVertex[2].pFilename = "imagespace\\1x\\v\\base.v.hlsl";
    akVertex[2].pMacros[0].Name = 0;
    akVertex[2].pMacros[0].Definition = 0;
    akVertex[2].pMacros[1].Name = 0;
    memset(&akVertex[2].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akVertex[3].pFilename = "imagespace\\1x\\v\\base.v.hlsl";
    akVertex[3].pMacros[0].Name = "TEX2";
    akVertex[3].pMacros[0].Definition = "";
    akVertex[3].pMacros[1].Name = 0;
    akVertex[3].pMacros[1].Definition = 0;
    memset(&akVertex[3].pMacros[2].Name, 0, BSSHADER_MACRO_TAIL(2, Name));
    akVertex[4].pFilename = "imagespace\\1x\\v\\base.v.hlsl";
    akVertex[4].pMacros[0].Name = 0;
    akVertex[4].pMacros[0].Definition = 0;
    akVertex[4].pMacros[1].Name = 0;
    memset(&akVertex[4].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    BSShader::tshader akPixel[5];
    akPixel[0].pFilename = "imagespace\\1x\\p\\copy.p.hlsl";
    akPixel[0].pMacros[0].Name = "ALPHAMULT";
    akPixel[0].pMacros[0].Definition = "";
    akPixel[0].pMacros[1].Name = 0;
    akPixel[0].pMacros[1].Definition = 0;
    memset(&akPixel[0].pMacros[2].Name, 0, BSSHADER_MACRO_TAIL(2, Name));
    akPixel[1].pFilename = "imagespace\\1x\\p\\copy.p.hlsl";
    akPixel[1].pMacros[0].Name = 0;
    akPixel[1].pMacros[0].Definition = 0;
    akPixel[1].pMacros[1].Name = 0;
    memset(&akPixel[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[2].pFilename = "imagespace\\2x\\p\\blur_20.p.hlsl";
    akPixel[2].pMacros[0].Name = 0;
    akPixel[2].pMacros[0].Definition = 0;
    akPixel[2].pMacros[1].Name = 0;
    memset(&akPixel[2].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[3].pFilename = "imagespace\\2x\\p\\blend_P20.p.hlsl";
    akPixel[3].pMacros[0].Name = 0;
    akPixel[3].pMacros[0].Definition = 0;
    akPixel[3].pMacros[1].Name = 0;
    memset(&akPixel[3].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[4].pFilename = "imagespace\\1x\\p\\copy.p.hlsl";
    akPixel[4].pMacros[0].Name = "BLURDEBUG";
    akPixel[4].pMacros[0].Definition = "";
    akPixel[4].pMacros[1].Name = 0;
    akPixel[4].pMacros[1].Definition = 0;
    memset(&akPixel[4].pMacros[2].Name, 0, BSSHADER_MACRO_TAIL(2, Name));
    for (SInt32 i = 0; i < 5; ++i)
    {
        if (akVertex[i].pFilename)
        {
            BSShader::MakePath(akVertex[i].pFilename, szPath);
            sprintf(szName, "ISBLUR2%03i.vso", i);
            apkVertexShaders[i] = BSShader::CompileVertexShaderHLSL(szPath, akVertex[i].pMacros, "vs_1_1", szName, 0, 0);
        }
        if (akPixel[i].pFilename)
        {
            BSShader::MakePath(akPixel[i].pFilename, szPath);
            sprintf(szName, "ISBLUR2%03i.pso", i);
            apkPixelShaders[i] = BSShader::CompilePixelShaderHLSL(szPath, akPixel[i].pMacros, "ps_2_0", szName, 0, 0);
        }
    }
}

// GLOBAL PC1.2.1 0x00B2D898 XB1.2.1 ? PC1.2 0x00B28748 PC1.1 0x00AE7B50 PC1.0 0x00AD2540 XB1.0 ?. Name src: inferred
extern float g_afBlurP20Constant0[4];
// GLOBAL PC1.2.1 0x00B2D8A8 XB1.2.1 ? PC1.2 0x00B28758 PC1.1 0x00AE7B60 PC1.0 0x00AD2550 XB1.0 ?. Name src: inferred
extern float g_afBlurP20Constant1[4];
// GLOBAL PC1.2.1 0x00B2D888 XB1.2.1 ? PC1.2 0x00B28738 PC1.1 0x00AE7B40 PC1.0 0x00AD2530 XB1.0 ?. Name src: inferred
extern float g_afBlurP20BlendW[4];
// GLOBAL PC1.2.1 0x00B2D8B8 XB1.2.1 ? PC1.2 0x00B28768 PC1.1 0x00AE7B70 PC1.0 0x00AD2560 XB1.0 ?. Name src: inferred
extern float g_afBlurP20Offset[4];
// GLOBAL PC1.2.1 0x00B4610C XB1.2.1 ? PC1.2 0x00BA1C8C PC1.1 0x00B6C694 PC1.0 0x00B52A10 XB1.0 ?. Name src: inferred
bool g_bBlurP20Debug;

// Name src: inferred.
// FUNCTION PC1.2.1 0x007E9DB0 XB1.2.1 0x82728868 PC1.2 0x007F8FC0 PC1.1 0x0088FEB0 PC1.0 0x0088FC20 XB1.0 ?.
void BlurShader_P20::Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect)
{
    BSRenderedTexture* pTempA = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_BLUR20_BUFFER);
    UInt32 uiClear = BSShaderManager::bSLIMode ? 7 : 0;
    NiRect<float> kRect;
    kRect.m_left = 0.0f;
    kRect.m_right = 1.0f;
    kRect.m_top = 1.0f;
    kRect.m_bottom = 0.0f;
    float fRatioX;
    float fRatioY;
    if (g_bBlurP20Flag)
    {
        fRatioX = 1.0f;
        fRatioY = 1.0f;
    }
    else
    {
        NiRenderTargetGroup* pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
        fRatioX = (float)pGroup->GetWidth(0) / (float)(*appSource)->GetWidth();
        pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
        fRatioY = (float)pGroup->GetHeight(0) / (float)(*appSource)->GetHeight();
    }
    float fTexelSrcX = (float)(0.5f / (float)(*appSource)->GetWidth());
    float fTexelSrcY = (float)(0.5f / (float)(*appSource)->GetHeight());
    float fTexelTgtX = (float)(0.5f / (float)pTempA->GetWidth());
    float fTexelTgtY = (float)(0.5f / (float)pTempA->GetHeight());
    afAlphaAdd[0] = afAlphaAdd[1] = afAlphaAdd[2] = afAlphaAdd[3] = 0.0f;
    afAlphaAdd[1] = g_fBlurAlphaAddInterior;
    afAlphaAdd[2] = g_fBlurAlphaAddExterior;
    spPass[0]->m_kStages.GetAt(1)->m_pkTexture = 0;
    if (g_bBlurP20Debug)
    {
        BSRenderedTexture* pDebug = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, 0, 6, 0, 0);
        g_afBlurP20Constant0[0] = fRatioX;
        g_afBlurP20Constant0[1] = fRatioY;
        g_afBlurP20Constant0[2] = fTexelSrcX + 0.0f;
        g_afBlurP20Constant0[3] = fTexelSrcY + 0.0f;
        uiBlend = 0;
        uiMode = 4;
        SetRenderedTexture(*appSource);
        BSRenderedTexture::StartOffscreen(1, pDebug->GetRenderTargetGroup());
        NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
        pRenderer->SetScreenSpaceCameraData(0);
        ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
        BSRenderedTexture::StopOffscreen();
        NiTexture* pDebugTexture = pDebug->GetTexture();
        ((DebugShader*)(NiD3DShader*)BSShaderManager::GetSDInfo(9)->spShader)->SetTextureToRender(pDebugTexture);
        BSShaderManager::pTextureManager->ReturnRenderedTexture(pDebug);
    }
    BSRenderedTexture* pBlurSrc = *appSource;
    float fSrcX = fTexelSrcX + 0.0f;
    float fSrcY = fTexelSrcY + 0.0f;
    float fDownSrcX = fSrcX;
    float fDownSrcY = fSrcY;
#ifdef VIBLIVION
    // Progressive <=2x bilinear blit chain before BlurShader_P20's bright-pass into TEX_BLUR20_BUFFER
    // so high resolutions (1080p/1440p/4K -> 256x256) never skip source pixels and cause bloom Moire.
    // Using flags=0x106 (NODEPTH, non-precreated) avoids spSharedDepthBuffer and lets BSTextureManager::Update auto-evict on resize.
    UInt32 uiDstW = pTempA->GetWidth();
    UInt32 uiDstH = pTempA->GetHeight();
    if (fRatioX == 1.0f && fRatioY == 1.0f && uiDstW > 0 && uiDstH > 0)
    {
        NiD3DRenderer* pD3D = (NiD3DRenderer*)NiRenderer::GetRenderer();
        while (pBlurSrc->GetWidth() > uiDstW * 2u || pBlurSrc->GetHeight() > uiDstH * 2u)
        {
            UInt32 uiStepW = max(uiDstW, (pBlurSrc->GetWidth() + 1u) / 2u);
            UInt32 uiStepH = max(uiDstH, (pBlurSrc->GetHeight() + 1u) / 2u);
            BSRenderedTexture* pStep = BSShaderManager::pTextureManager->BorrowRenderedTexture(
                BSShaderManager::pRenderer, uiStepW, uiStepH, 0x106, 0, 0);
            if (!pStep)
                break;
            NiDX92DBufferData* pSrcBuf = (NiDX92DBufferData*)pBlurSrc->GetTexture()->GetBuffer()->GetRendererData();
            NiDX92DBufferData* pDstBuf = (NiDX92DBufferData*)pStep->GetTexture()->GetBuffer()->GetRendererData();
            if (!pSrcBuf || !pDstBuf)
            {
                BSShaderManager::pTextureManager->ReturnRenderedTexture(pStep);
                break;
            }
            pD3D->m_pkD3DDevice9->StretchRect(pSrcBuf->GetSurface(), 0, pDstBuf->GetSurface(), 0, D3DTEXF_LINEAR);
            if (pBlurSrc != *appSource)
                BSShaderManager::pTextureManager->ReturnRenderedTexture(pBlurSrc);
            pBlurSrc = pStep;
        }
    }
    fDownSrcX = (float)(0.5f / (float)pBlurSrc->GetWidth());
    fDownSrcY = (float)(0.5f / (float)pBlurSrc->GetHeight());
#endif
    g_afBlurP20Constant0[0] = fRatioX;
    g_afBlurP20Constant0[1] = fRatioY;
    g_afBlurP20Constant0[2] = fDownSrcX;
    g_afBlurP20Constant0[3] = fDownSrcY;
    uiBlend = 0;
    uiMode = 0;
    SetRenderedTexture(pBlurSrc);
    BSRenderedTexture::StartOffscreen(1, pTempA->GetRenderTargetGroup());
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    pRenderer->SetScreenSpaceCameraData(0);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    BSRenderedTexture::StopOffscreen();
#ifdef VIBLIVION
    if (pBlurSrc != *appSource)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(pBlurSrc);
#endif
    BSRenderedTexture* pTempB = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_BLUR20_BUFFER);
    g_afBlurP20Constant0[0] = 1.0f;
    g_afBlurP20Constant0[1] = 1.0f;
    g_afBlurP20Constant0[2] = 0.0f;
    g_afBlurP20Constant0[3] = 0.0f;
    for (UInt32 i = 0; i < g_uiBlurP20PassCount; ++i)
    {
        g_afBlurP20Offset[0] = 0.0f;
        g_afBlurP20Offset[1] = g_fBlurP20Radius + g_fBlurP20Radius;
        BSRenderedTexture::StartOffscreen(uiClear, pTempB->GetRenderTargetGroup());
        SetRenderedTexture(pTempA);
        uiBlend = 1;
        uiMode = 2;
        pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
        pRenderer->SetScreenSpaceCameraData(0);
        ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
        SetRenderedTexture(pTempB);
        BSRenderedTexture::StopOffscreen();
        BSRenderedTexture::StartOffscreen(uiClear, pTempA->GetRenderTargetGroup());
        g_afBlurP20Offset[0] = g_fBlurP20Radius + g_fBlurP20Radius;
        g_afBlurP20Offset[1] = 0.0f;
        uiBlend = 2;
        pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
        pRenderer->SetScreenSpaceCameraData(0);
        ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
        BSRenderedTexture::StopOffscreen();
    }
    BSShaderManager::pTextureManager->ReturnRenderedTexture(pTempB);
    uiBlend = 0;
    uiMode = 3;
    SetRenderedTexture(pTempA);
    NiRenderedTexture* pSourceTexture = (*appSource) ? (*appSource)->m_spRenderedTexture : NiPointer<NiRenderedTexture>(0);
    spPass[0]->m_kStages.GetAt(1)->m_pkTexture = pSourceTexture;
    g_afBlurP20Constant0[0] = 1.0f;
    g_afBlurP20Constant0[1] = 1.0f;
    g_afBlurP20Constant0[2] = fTexelTgtX + 0.0f;
    g_afBlurP20Constant0[3] = fTexelTgtY + 0.0f;
    g_afBlurP20Constant1[0] = fRatioX;
    g_afBlurP20Constant1[1] = fRatioY;
    g_afBlurP20Constant1[2] = fSrcX;
    g_afBlurP20Constant1[3] = fSrcY;
    switch (BlurShader::iBlendType)
    {
    case BlurShader::BLEND_BASE_ONLY:
        g_afBlurP20BlendW[0] = 0.0f;
        g_afBlurP20BlendW[1] = 1.0f;
        break;
    case BlurShader::BLEND_BLUR_ONLY:
        g_afBlurP20BlendW[0] = 1.0f;
        g_afBlurP20BlendW[1] = 0.0f;
        break;
    default:
        g_afBlurP20BlendW[0] = 1.0f;
        g_afBlurP20BlendW[1] = 1.0f;
        break;
    }
    if (!*appTarget)
    {
        kRect.m_right = 1.0f;
        kRect.m_top = 1.0f;
    }
    else
    {
        kRect.m_right = fRatioX;
        kRect.m_top = fRatioY;
    }
    if (*appTarget)
        BSRenderedTexture::StartOffscreen(1, (*appTarget)->GetRenderTargetGroup());
    else
        BSRenderedTexture::Start(1, 0);
    pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    pRenderer->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    if (*appTarget)
        BSRenderedTexture::StopOffscreen();
    spPass[0]->m_kStages.GetAt(1)->m_pkTexture = 0;
    BSShaderManager::pTextureManager->ReturnRenderedTexture(pTempA);
}

// FUNCTION PC1.2.1 0x007E9AF0 XB1.2.1 0x82727E98 PC1.2 0x007F8D10 PC1.1 0x0088FBB0 PC1.0 0x0088F930 XB1.0 ?.
BlurShader_P20::~BlurShader_P20()
{
    for (int i = 0; i < 5; i++)
    {
        apkVertexShaders[i] = 0;
        apkPixelShaders[i] = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007E9C00 XB1.2.1 ? PC1.2 F0x007BEA00 PC1.1 0x0088FCB0 PC1.0 F0x0085EA70 XB1.0 ?.
bool BlurShader_P20::IsActive() const
{
    return BSShaderManager::bBlurShader;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x007E9AE0 XB1.2.1 ? PC1.2 F0x007F8D00 PC1.1 F0x0088FBA0 PC1.0 F0x0088F920 XB1.0 ?.
void BlurShader_P20::ReloadShaders()
{
    LoadShaders();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
UInt32 BlurShader_P20::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    m_pkD3DRenderState->ApplyWireframe((const NiWireframeProperty*)((NiPropertyState*)pkState)->GetAt(8));
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x007AFE90 XB1.2.1 ? PC1.2 F0x007BEA10 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
SInt32 BlurShader_P20::GetShaderType()
{
    return 6;
}
