// File src: inferred.
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/DebugShader.h"
#include "BSShader/HDRShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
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
#include "TESShared/TESScript.h"
#include "TESShared/TESObjectTREE.h"
#include <windows.h>
#include "BSShader/BlurShader.h"
#include "BSShader/BSShader.h"
#include "BSShader/SkyShader.h"
// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);

// FUNCTION PC1.2.1 0x007C0540 XB1.2.1 0x826D33A0 PC1.2 0x007CF0F0 PC1.1 0x00870090 PC1.0 0x0086FE80 XB1.0 ?.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007C02B0 XB1.2.1 0x826D1100 PC1.2 0x007CEE60 PC1.1 0x0086FE30 PC1.0 0x0086FC20 XB1.0 ?.
void HDRShader::ClearPassStages()
{
    for (UInt32 i = 0; i < 13; ++i)
        ClearPass(aspPasses[i]);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007C0B80 XB1.2.1 0x826D1858 PC1.2 0x007CF730 PC1.1 0x00870770 PC1.0 0x00870560 XB1.0 ?.
BSShaderManager::SDInfo* HDRShader::CreateShader()
{
    HDRShader* pShader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 2, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 7, 5, 1, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pShader = new HDRShader;
    pShader->Initialize();
    pShader->LoadShaders();
    pShader->LoadStagesAndPasses();
    pPair->spShader = pShader;
    ((BSShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// GLOBAL PC1.2.1 0x00B2C794 XB1.2.1 ? PC1.2 0x00B27624 PC1.1 0x00AE77B0 PC1.0 0x00AD21A0 XB1.0 ?. Name src: inferred
float g_afHDRBlurScale[4] = { 1.0f, 1.0f, 0.0f, 0.0f };
// GLOBAL PC1.2.1 0x00B2C774 XB1.2.1 ? PC1.2 0x00B27604 PC1.1 0x00AE7790 PC1.0 0x00AD2180 XB1.0 ?. Name src: inferred
float g_afHDRTexRatio0[4] = { 1.0f, 1.0f, 0.0f, 0.0f };
// GLOBAL PC1.2.1 0x00B2C784 XB1.2.1 ? PC1.2 0x00B27614 PC1.1 0x00AE77A0 PC1.0 0x00AD2190 XB1.0 ?. Name src: inferred
float g_afHDRTexRatio1[4] = { 1.0f, 1.0f, 0.0f, 0.0f };

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007BDDF0 XB1.2.1 0x826D0A78 PC1.2 0x007CC9A0 PC1.1 0x0086D9F0 PC1.0 0x0086D7E0 XB1.0 ?.
bool HDRShader::SetupGeometry(NiGeometry* apGeometry)
{
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("timingdata", 0x10000007, 0, 0, 1, "", 0x10, 4, afTimingData, false);
        m_spPixelConstantMap->AddEntry("hdrparam", 0x10000007, 0, 1, 1, "", 0x10, 4, afHDRParam, false);
        m_spPixelConstantMap->AddEntry("blurscale", 0x10000007, 0, 2, 1, "", 0x10, 4, g_afHDRBlurScale, false);
        m_spPixelConstantMap->AddEntry("blurdata", 0x10000009, 0, 3, 0x10, "", 0x100, 4, (float*)g_akHDRBlurData, false);
    }
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("texRatio0", 0x10000007, 0, 6, 1, "", 0x10, 4, g_afHDRTexRatio0, false);
        m_spVertexConstantMap->AddEntry("texRatio1", 0x10000007, 0, 7, 1, "", 0x10, 4, g_afHDRTexRatio1, false);
    }
    return NiD3DShader::SetupGeometry(apGeometry);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007BED40 XB1.2.1 0x826D0CF0 PC1.2 0x007CD8F0 PC1.1 0x0086E8A0 PC1.0 0x0086E690 XB1.0 ?.
void HDRShader::LoadShaders()
{
    BSShader::tshader akVertex[8];
    akVertex[0].pFilename = "imagespace\\2x\\v\\HDRbase.v.hlsl";
    akVertex[0].pMacros[0].Name = 0;
    memset(&akVertex[0].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akVertex[1].pFilename = "imagespace\\2x\\v\\HDRbase.v.hlsl";
    akVertex[1].pMacros[0].Name = 0;
    memset(&akVertex[1].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akVertex[2].pFilename = "imagespace\\2x\\v\\HDRbase.v.hlsl";
    akVertex[2].pMacros[0].Name = 0;
    memset(&akVertex[2].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akVertex[3].pFilename = "imagespace\\2x\\v\\HDRbase.v.hlsl";
    akVertex[3].pMacros[0].Name = 0;
    memset(&akVertex[3].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akVertex[4].pFilename = "imagespace\\2x\\v\\HDRbase.v.hlsl";
    akVertex[4].pMacros[0].Name = "TEX2";
    akVertex[4].pMacros[0].Definition = 0;
    akVertex[4].pMacros[1].Name = 0;
    memset(&akVertex[4].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akVertex[5].pFilename = "imagespace\\2x\\v\\HDRbase.v.hlsl";
    akVertex[5].pMacros[0].Name = 0;
    memset(&akVertex[5].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akVertex[6].pFilename = "imagespace\\2x\\v\\HDRbase.v.hlsl";
    akVertex[6].pMacros[0].Name = 0;
    memset(&akVertex[6].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akVertex[7].pFilename = "imagespace\\2x\\v\\HDRbase.v.hlsl";
    akVertex[7].pMacros[0].Name = 0;
    memset(&akVertex[7].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    BSShader::tshader akPixel[8];
    akPixel[0].pFilename = "imagespace\\2x\\p\\HDRblur.p.hlsl";
    akPixel[0].pMacros[0].Name = "TEXTAP";
    akPixel[0].pMacros[0].Definition = "16";
    akPixel[0].pMacros[1].Name = 0;
    memset(&akPixel[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[1].pFilename = "imagespace\\2x\\p\\HDRblur.p.hlsl";
    akPixel[1].pMacros[0].Name = "TEXTAP";
    akPixel[1].pMacros[0].Definition = "9";
    akPixel[1].pMacros[1].Name = 0;
    memset(&akPixel[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[2].pFilename = "imagespace\\2x\\p\\HDRblur.p.hlsl";
    akPixel[2].pMacros[0].Name = "TEXTAP";
    akPixel[2].pMacros[0].Definition = "15";
    akPixel[2].pMacros[1].Name = 0;
    memset(&akPixel[2].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[3].pFilename = "imagespace\\2x\\p\\HDRblur.p.hlsl";
    akPixel[3].pMacros[0].Name = 0;
    memset(&akPixel[3].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akPixel[4].pFilename = "imagespace\\2x\\p\\HDRblur.p.hlsl";
    akPixel[4].pMacros[0].Name = "SHBLEND";
    akPixel[4].pMacros[0].Definition = 0;
    akPixel[4].pMacros[1].Name = "TONEMAP";
    akPixel[4].pMacros[1].Definition = 0;
    akPixel[4].pMacros[2].Name = "SWFILTER";
    akPixel[4].pMacros[2].Definition = 0;
    akPixel[4].pMacros[3].Name = 0;
    memset(&akPixel[4].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akPixel[5].pFilename = "imagespace\\2x\\p\\HDRblur.p.hlsl";
    akPixel[5].pMacros[0].Name = "BRIGHTFILTER";
    akPixel[5].pMacros[0].Definition = 0;
    akPixel[5].pMacros[1].Name = 0;
    memset(&akPixel[5].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[6].pFilename = "imagespace\\2x\\p\\HDRblur.p.hlsl";
    akPixel[6].pMacros[0].Name = "ADAPT";
    akPixel[6].pMacros[0].Definition = 0;
    akPixel[6].pMacros[1].Name = 0;
    memset(&akPixel[6].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[7].pFilename = "imagespace\\2x\\p\\HDRblur.p.hlsl";
    akPixel[7].pMacros[0].Name = "LUMCLAMP";
    akPixel[7].pMacros[0].Definition = 0;
    akPixel[7].pMacros[1].Name = 0;
    memset(&akPixel[7].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    char szPath[0x104];
    char szName[0x104];
    for (SInt32 i = 0; i < 8; ++i)
    {
        if (akVertex[i].pFilename)
        {
            BSShader::MakePath(akVertex[i].pFilename, szPath);
            sprintf(szName, "HDR%03i.vso", i);
            apkVertexShaders[i] = BSShader::CompileVertexShaderHLSL(szPath, akVertex[i].pMacros, "vs_1_1", szName, 0, 0);
        }
        if (akPixel[i].pFilename)
        {
            char szTap[2] = "4";
            if (i == 0)
            {
                if (BSShaderManager::bFPFiltering)
                    akPixel[0].pMacros[0].Definition = szTap;
            }
            else if (i == 4)
            {
                if (BSShaderManager::bFPFiltering)
                    akPixel[4].pMacros[2].Name = 0;
            }
            BSShader::MakePath(akPixel[i].pFilename, szPath);
            sprintf(szName, "HDR%03i.pso", i);
            apkPixelShaders[i] = BSShader::CompilePixelShaderHLSL(szPath, akPixel[i].pMacros, "ps_2_0", szName, 0, 0);
        }
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007BF1B0 XB1.2.1 0x826D26F0 PC1.2 0x007CDD60 PC1.1 0x0086ECE0 PC1.0 0x0086EAD0 XB1.0 ?.
bool HDRShader::LoadStagesAndPasses()
{
    NiPointer<NiD3DTextureStage> spStage;
    aspPasses[0] = NiD3DPass::CreateNewPass();
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    aspPasses[0]->SetStage(aspPasses[0]->m_uiCurrentStage, spStage);
    aspPasses[1] = NiD3DPass::CreateNewPass();
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    aspPasses[1]->SetStage(aspPasses[1]->m_uiCurrentStage, spStage);
    aspPasses[2] = NiD3DPass::CreateNewPass();
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    aspPasses[2]->SetStage(aspPasses[2]->m_uiCurrentStage, spStage);
    aspPasses[3] = NiD3DPass::CreateNewPass();
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode((NiTexturingProperty::FilterMode)(BSShaderManager::bFPFiltering != 0));
    aspPasses[3]->SetStage(aspPasses[3]->m_uiCurrentStage, spStage);
    aspPasses[4] = 0;
    aspPasses[5] = 0;
    aspPasses[6] = 0;
    if (ucAnisoDownsample)
    {
        aspPasses[7] = NiD3DPass::CreateNewPass();
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spStage->m_pkTextureStageGroup->SetSamplerState(D3DSAMP_MAGFILTER, D3DTEXF_LINEAR, 0, 0);
        spStage->m_pkTextureStageGroup->SetSamplerState(D3DSAMP_MINFILTER, D3DTEXF_ANISOTROPIC, 0, 0);
        spStage->m_pkTextureStageGroup->SetSamplerState(D3DSAMP_MIPFILTER, D3DTEXF_NONE, 0, 0);
        aspPasses[7]->SetStage(aspPasses[7]->m_uiCurrentStage, spStage);
    }
    else
    {
        aspPasses[7] = 0;
    }
    aspPasses[8] = NiD3DPass::CreateNewPass();
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    aspPasses[8]->SetStage(aspPasses[8]->m_uiCurrentStage, spStage);
    aspPasses[9] = NiD3DPass::CreateNewPass();
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode((NiTexturingProperty::FilterMode)(BSShaderManager::bFPFiltering != 0));
    aspPasses[9]->SetStage(aspPasses[9]->m_uiCurrentStage, spStage);
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    aspPasses[9]->SetStage(aspPasses[9]->m_uiCurrentStage, spStage);
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    aspPasses[9]->SetStage(aspPasses[9]->m_uiCurrentStage, spStage);
    aspPasses[10] = NiD3DPass::CreateNewPass();
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    aspPasses[10]->SetStage(aspPasses[10]->m_uiCurrentStage, spStage);
    aspPasses[11] = NiD3DPass::CreateNewPass();
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    aspPasses[11]->SetStage(aspPasses[11]->m_uiCurrentStage, spStage);
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    aspPasses[11]->SetStage(aspPasses[11]->m_uiCurrentStage, spStage);
    aspPasses[12] = NiD3DPass::CreateNewPass();
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    aspPasses[12]->SetStage(aspPasses[12]->m_uiCurrentStage, spStage);
    NiD3DPassPtr* ppPass = aspPasses;
    for (SInt32 i = 0; i < 13; ++i, ++ppPass)
    {
        if (*ppPass != 0)
        {
            NiD3DPass* pPass = *ppPass;
            if (!pPass->m_pkRenderStateGroup)
                pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
            pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, 0, false);
            pPass = *ppPass;
            if (!pPass->m_pkRenderStateGroup)
                pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
            pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
            pPass = *ppPass;
            if (!pPass->m_pkRenderStateGroup)
                pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
            pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
            pPass = *ppPass;
            if (!pPass->m_pkRenderStateGroup)
                pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
            pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
            pPass = *ppPass;
            if (!pPass->m_pkRenderStateGroup)
                pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
            pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
        }
    }
    SetPassShaders();
    return true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007BFD90 XB1.2.1 0x826D3230 PC1.2 0x007CE940 PC1.1 0x0086F8C0 PC1.0 0x0086F6B0 XB1.0 ?.
void HDRShader::SetPassShaders()
{
    aspPasses[0]->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[3];
    aspPasses[0]->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[3];
    aspPasses[1]->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[2];
    aspPasses[1]->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[2];
    aspPasses[2]->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[2];
    aspPasses[2]->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[2];
    aspPasses[3]->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[0];
    aspPasses[3]->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[0];
    if (aspPasses[7])
    {
        aspPasses[7]->SetVertexShader(apkVertexShaders[3]);
        aspPasses[7]->SetPixelShader(apkPixelShaders[3]);
    }
    aspPasses[8]->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[3];
    aspPasses[8]->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[3];
    aspPasses[9]->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[4];
    aspPasses[9]->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[4];
    aspPasses[10]->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[5];
    aspPasses[10]->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[5];
    aspPasses[11]->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[6];
    aspPasses[11]->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[6];
    aspPasses[12]->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[7];
    aspPasses[12]->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[7];
}

// GLOBAL PC1.2.1 0x00B43074 XB1.2.1 ? PC1.2 0x00B9EBB4 PC1.1 0x00B69021 PC1.0 0x00B4F369 XB1.0 ?. Name src: inferred
extern bool g_bHDRPassSelect;

#define HDR_RENDER(clear, target, rect) \
    do { \
        BSRenderedTexture::StartOffscreen(clear, (target)->GetRenderTargetGroup()); \
        NiD3DRenderer* pR = (NiD3DRenderer*)NiRenderer::GetRenderer(); \
        pR->SetScreenSpaceCameraData(rect); \
        ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer()); \
        BSRenderedTexture::StopOffscreen(); \
    } while (0)

// Blur kernel tables.
// GLOBAL PC1.2.1 0x00A8F918 XB1.2.1 ? PC1.2 0x00A8AD98 PC1.1 0x00A69AB0 PC1.0 0x00A58E68 XB1.0 ?. Name src: inferred
float g_aafHDRKernelTable[7][60] = {
    { -7.0f, -7.0f, 0.0f, 0.0f, -6.0f, -6.0f, 0.0f, 0.0f, -5.0f, -5.0f, 0.0f, 0.0f, -4.0f, -4.0f, 0.0f, 0.0f, -3.0f, -3.0f, 0.0f, 0.0f, -2.0f, -2.0f, 0.0f, 0.0f, -1.0f, -1.0f, 0.135335f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.135335f, 0.0f, 2.0f, 2.0f, 0.0f, 0.0f, 3.0f, 3.0f, 0.0f, 0.0f, 4.0f, 4.0f, 0.0f, 0.0f, 5.0f, 5.0f, 0.0f, 0.0f, 6.0f, 6.0f, 0.0f, 0.0f, 7.0f, 7.0f, 0.0f, 0.0f },
    { -7.0f, -7.0f, 0.0f, 0.0f, -6.0f, -6.0f, 0.0f, 0.0f, -5.0f, -5.0f, 0.0f, 0.0f, -4.0f, -4.0f, 0.0f, 0.0f, -3.0f, -3.0f, 0.0f, 0.0f, -2.0f, -2.0f, 0.135335f, 0.0f, -1.0f, -1.0f, 0.606531f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.606531f, 0.0f, 2.0f, 2.0f, 0.135335f, 0.0f, 3.0f, 3.0f, 0.0f, 0.0f, 4.0f, 4.0f, 0.0f, 0.0f, 5.0f, 5.0f, 0.0f, 0.0f, 6.0f, 6.0f, 0.0f, 0.0f, 7.0f, 7.0f, 0.0f, 0.0f },
    { -7.0f, -7.0f, 0.0f, 0.0f, -6.0f, -6.0f, 0.0f, 0.0f, -5.0f, -5.0f, 0.0f, 0.0f, -4.0f, -4.0f, 0.0f, 0.0f, -3.0f, -3.0f, 0.135335f, 0.0f, -2.0f, -2.0f, 0.411112f, 0.0f, -1.0f, -1.0f, 0.800737f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.800737f, 0.0f, 2.0f, 2.0f, 0.411112f, 0.0f, 3.0f, 3.0f, 0.135335f, 0.0f, 4.0f, 4.0f, 0.0f, 0.0f, 5.0f, 5.0f, 0.0f, 0.0f, 6.0f, 6.0f, 0.0f, 0.0f, 7.0f, 7.0f, 0.0f, 0.0f },
    { -7.0f, -7.0f, 0.0f, 0.0f, -6.0f, -6.0f, 0.0f, 0.0f, -5.0f, -5.0f, 0.0f, 0.0f, -4.0f, -4.0f, 0.135335f, 0.0f, -3.0f, -3.0f, 0.324652f, 0.0f, -2.0f, -2.0f, 0.606531f, 0.0f, -1.0f, -1.0f, 0.882497f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.882497f, 0.0f, 2.0f, 2.0f, 0.606531f, 0.0f, 3.0f, 3.0f, 0.324652f, 0.0f, 4.0f, 4.0f, 0.135335f, 0.0f, 5.0f, 5.0f, 0.0f, 0.0f, 6.0f, 6.0f, 0.0f, 0.0f, 7.0f, 7.0f, 0.0f, 0.0f },
    { -7.0f, -7.0f, 0.0f, 0.0f, -6.0f, -6.0f, 0.0f, 0.0f, -5.0f, -5.0f, 0.135335f, 0.0f, -4.0f, -4.0f, 0.278037f, 0.0f, -3.0f, -3.0f, 0.486752f, 0.0f, -2.0f, -2.0f, 0.726149f, 0.0f, -1.0f, -1.0f, 0.923116f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.923116f, 0.0f, 2.0f, 2.0f, 0.726149f, 0.0f, 3.0f, 3.0f, 0.486752f, 0.0f, 4.0f, 4.0f, 0.278037f, 0.0f, 5.0f, 5.0f, 0.135335f, 0.0f, 6.0f, 6.0f, 0.0f, 0.0f, 7.0f, 7.0f, 0.0f, 0.0f },
    { -7.0f, -7.0f, 0.0f, 0.0f, -6.0f, -6.0f, 0.135335f, 0.0f, -5.0f, -5.0f, 0.249352f, 0.0f, -4.0f, -4.0f, 0.411112f, 0.0f, -3.0f, -3.0f, 0.606531f, 0.0f, -2.0f, -2.0f, 0.800737f, 0.0f, -1.0f, -1.0f, 0.945959f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.945959f, 0.0f, 2.0f, 2.0f, 0.800737f, 0.0f, 3.0f, 3.0f, 0.606531f, 0.0f, 4.0f, 4.0f, 0.411112f, 0.0f, 5.0f, 5.0f, 0.249352f, 0.0f, 6.0f, 6.0f, 0.135335f, 0.0f, 7.0f, 7.0f, 0.0f, 0.0f },
    { -7.0f, -7.0f, 0.135335f, 0.0f, -6.0f, -6.0f, 0.230066f, 0.0f, -5.0f, -5.0f, 0.360448f, 0.0f, -4.0f, -4.0f, 0.52045f, 0.0f, -3.0f, -3.0f, 0.692569f, 0.0f, -2.0f, -2.0f, 0.849366f, 0.0f, -1.0f, -1.0f, 0.960005f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.960005f, 0.0f, 2.0f, 2.0f, 0.849366f, 0.0f, 3.0f, 3.0f, 0.692569f, 0.0f, 4.0f, 4.0f, 0.52045f, 0.0f, 5.0f, 5.0f, 0.360448f, 0.0f, 6.0f, 6.0f, 0.230066f, 0.0f, 7.0f, 7.0f, 0.135335f, 0.0f },
};
// GLOBAL PC1.2.1 0x00A8F8F8 XB1.2.1 ? PC1.2 0x00A8AD78 PC1.1 0x00A69A90 PC1.0 0x00A58E48 XB1.0 ?. Name src: inferred
float g_afHDRKernelNorm[8] = { 1.270671f, 2.483732f, 3.69437f, 4.898031f, 6.09878f, 7.298055f, 8.49648f, 0.0f };
// GLOBAL PC1.2.1 0x00B2C8E8 XB1.2.1 ? PC1.2 0x00B27778 PC1.1 0x00AE7900 PC1.0 0x00AD22F0 XB1.0 ?. Name src: inferred
float g_afHDRKernelSix[36] = { 0.5f, 0.0f, 0.08f, 0.0f, 1.5f, 0.0f, 0.08f, 0.0f, 2.5f, 0.0f, 0.04f, 0.0f, 0.5f, 1.0f, 0.16f, 0.0f, 1.5f, 1.0f, 0.16f, 0.0f, 2.5f, 1.0f, 0.08f, 0.0f, 0.5f, 2.0f, 0.16f, 0.0f, 1.5f, 2.0f, 0.16f, 0.0f, 2.5f, 2.0f, 0.08f, 0.0f };
// GLOBAL PC1.2.1 0x00B2C7E8 XB1.2.1 ? PC1.2 0x00B27678 PC1.1 0x00AE7800 PC1.0 0x00AD21F0 XB1.0 ?. Name src: inferred
float g_afHDRKernelHigh[64] = { 2.5f, 2.5f, 0.0625f, 0.0f, 1.5f, 2.5f, 0.0625f, 0.0f, 1.5f, 1.5f, 0.0625f, 0.0f, 2.5f, 1.5f, 0.0625f, 0.0f, 3.5f, 2.5f, 0.0625f, 0.0f, 3.5f, 3.5f, 0.0625f, 0.0f, 2.5f, 3.5f, 0.0625f, 0.0f, 1.5f, 3.5f, 0.0625f, 0.0f, 0.5f, 3.5f, 0.0625f, 0.0f, 0.5f, 2.5f, 0.0625f, 0.0f, 0.5f, 1.5f, 0.0625f, 0.0f, 0.5f, 0.5f, 0.0625f, 0.0f, 1.5f, 0.5f, 0.0625f, 0.0f, 2.5f, 0.5f, 0.0625f, 0.0f, 3.5f, 0.5f, 0.0625f, 0.0f, 3.5f, 1.5f, 0.0625f, 0.0f };
// GLOBAL PC1.2.1 0x00B2C7A8 XB1.2.1 ? PC1.2 0x00B27638 PC1.1 0x00AE77C0 PC1.0 0x00AD21B0 XB1.0 ?. Name src: inferred
float g_afHDRKernelLow[16] = { 3.0f, 3.0f, 0.25f, 0.0f, 1.0f, 3.0f, 0.25f, 0.0f, 1.0f, 1.0f, 0.25f, 0.0f, 3.0f, 1.0f, 0.25f, 0.0f };

#ifdef TES4_FPS_UNLOCK
// Per-pass blur texel stride (integer texel steps for FILTER_NEAREST) and luminance downsample step override.
static UInt32 s_uiHDRBlurStride = 1u;
static float s_afHDRLuminanceStepScale[2] = { 0.0f, 0.0f };

// Build a compact variance-conserving integer stride schedule so sum(stride^2) ~= aiPasses * (blurH / 256)^2
// in a single pass sequence (always starting with stride 1 under FILTER_NEAREST to prevent ringing).
static UInt32 BuildHDRBlurSchedule(UInt32 auiBlurH, SInt32 aiPasses, UInt32* apuiStrides, UInt32 auiMaxPasses)
{
    if (!apuiStrides || auiMaxPasses == 0 || aiPasses <= 0)
        return 0;
    UInt32 uiScale = auiBlurH > 256u ? (auiBlurH / 256u) : 1u;
    if (uiScale <= 1u)
    {
        UInt32 uiN = (UInt32)aiPasses < auiMaxPasses ? (UInt32)aiPasses : auiMaxPasses;
        for (UInt32 i = 0; i < uiN; ++i)
            apuiStrides[i] = 1u;
        return uiN;
    }
    UInt32 uiTarget = (UInt32)aiPasses * uiScale * uiScale;
    UInt32 uiCount = 0;
    apuiStrides[uiCount++] = 1u;
    UInt32 uiVar = 1u;
    UInt32 uiNext = 2u;
    while (uiVar * 100u < uiTarget * 85u && uiCount < auiMaxPasses)
    {
        UInt32 uiCand = uiNext < uiScale ? uiNext : uiScale;
        UInt32 uiBest = 0;
        for (UInt32 s = uiCand; s >= 1u; --s)
        {
            if (uiVar + s * s <= uiTarget + s)
            {
                uiBest = s;
                break;
            }
        }
        if (uiBest == 0 || (uiBest == 1u && uiVar * 100u >= uiTarget * 85u))
            break;
        apuiStrides[uiCount++] = uiBest;
        uiVar += uiBest * uiBest;
        if (uiBest == uiNext && uiNext < uiScale)
            ++uiNext;
    }
    return uiCount;
}
#endif

// Return 1D separable blur texel step using the current integer stride so every tap lands on
// exact texel centers under FILTER_NEAREST without tap-gap ringing.
static float ComputeHDRBlurTexelStep(BSRenderedTexture* apTex, bool abVertical)
{
    if (!apTex)
        return 0.0f;
    UInt32 uiAxis = abVertical ? apTex->GetHeight() : apTex->GetWidth();
    if (uiAxis == 0)
        return 0.0f;
#ifdef TES4_FPS_UNLOCK
    UInt32 uiStride = s_uiHDRBlurStride ? s_uiHDRBlurStride : 1u;
    return (float)uiStride / (float)uiAxis;
#else
    return 1.0f / (float)uiAxis;
#endif
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007C0560 XB1.2.1 0x826D33F0 PC1.2 0x007CF110 PC1.1 0x008700B0 PC1.0 0x0086FEA0 XB1.0 ?.
UInt32 HDRShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    NiPointer<NiD3DPass> spPass;
    NiPointer<NiD3DTextureStage> spStage;
    SInt32 iLevel;
    switch (uiCurrentPass)
    {
    case 0:
        spPass = aspPasses[0];
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        break;
    case 1:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        {
            SInt32 iKernel = (SInt32)GetHDRBlurRadius();
            iLevel = max(0, min(6, iKernel - 1));
        }
#else
        // 1.2 change: the blur radius was re-read inside the clamp macros.
        iLevel = max(0, min(6, (SInt32)GetHDRBlurRadius() - 1));
#endif
        spPass = aspPasses[1];
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        g_afHDRBlurScale[0] = ComputeHDRBlurTexelStep(spRenderedTexture7C, false);
        g_afHDRBlurScale[1] = 0.0f;
        memcpy((float*)g_akHDRBlurData, g_aafHDRKernelTable[iLevel], sizeof(float) * 60);
        for (SInt32 i = 0; i < 15; ++i)
            g_akHDRBlurData[i].b /= g_afHDRKernelNorm[iLevel];
        break;
    case 2:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        {
            SInt32 iKernel = (SInt32)GetHDRBlurRadius();
            iLevel = max(0, min(6, iKernel - 1));
        }
#else
        // 1.2 change: the blur radius was re-read inside the clamp macros.
        iLevel = max(0, min(6, (SInt32)GetHDRBlurRadius() - 1));
#endif
        spPass = aspPasses[2];
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        g_afHDRBlurScale[0] = 0.0f;
        g_afHDRBlurScale[1] = ComputeHDRBlurTexelStep(spRenderedTexture7C, true);
        memcpy((float*)g_akHDRBlurData, g_aafHDRKernelTable[iLevel], sizeof(float) * 60);
        for (SInt32 i = 0; i < 15; ++i)
            g_akHDRBlurData[i].b /= g_afHDRKernelNorm[iLevel];
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        spPass = aspPasses[3];
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        if (uiCurrentPass == 3 || uiCurrentPass == 4)
        {
            if (!BSShaderManager::bFPFiltering)
                memcpy((float*)g_akHDRBlurData, g_afHDRKernelHigh, sizeof(float) * 64);
            else
                memcpy((float*)g_akHDRBlurData, g_afHDRKernelLow, sizeof(float) * 16);
            spPass->SetVertexShader(apkVertexShaders[0]);
            spPass->SetPixelShader(apkPixelShaders[0]);
        }
        else if (uiCurrentPass == 6)
        {
            memcpy((float*)g_akHDRBlurData, g_afHDRKernelSix, sizeof(float) * 36);
            spPass->SetVertexShader(apkVertexShaders[1]);
            spPass->SetPixelShader(apkPixelShaders[1]);
        }
#ifdef TES4_FPS_UNLOCK
        if (uiCurrentPass == 3 && s_afHDRLuminanceStepScale[0] > 0.0f)
        {
            g_afHDRBlurScale[0] = s_afHDRLuminanceStepScale[0];
            g_afHDRBlurScale[1] = s_afHDRLuminanceStepScale[1];
        }
        else
        {
            g_afHDRBlurScale[0] = 1.0f / (float)spRenderedTexture7C->GetWidth();
            g_afHDRBlurScale[1] = 1.0f / (float)spRenderedTexture7C->GetHeight();
        }
#else
        g_afHDRBlurScale[0] = 1.0f / (float)spRenderedTexture7C->GetWidth();
        g_afHDRBlurScale[1] = 1.0f / (float)spRenderedTexture7C->GetHeight();
#endif
        break;
    case 7:
        spPass = aspPasses[7];
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        break;
    case 8:
        spPass = aspPasses[8];
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        break;
    case 9:
        afHDRParam[0] = GetHDRTargetLUM();
        spPass = aspPasses[9];
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(1);
        spStage->SetTexture(spSourceTexture);
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(2);
        spStage->SetTexture(spLuminanceTexture);
        break;
    case 10:
        afHDRParam[0] = GetHDRBrightClamp();
        afHDRParam[1] = GetHDRBrightScale();
        spPass = aspPasses[10];
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        break;
    case 11:
    {
#define HDR_BRIGHTNESS() (BSShaderManager::GetTimer(1, 1) * 15.0f)
#define HDR_MAX0(x) ((x) < 0.0f ? 0.0f : (x))
        afTimingData[2] = (float)(1.0 < HDR_MAX0(HDR_BRIGHTNESS()) ? 1.0 : HDR_MAX0(HDR_BRIGHTNESS()));
#undef HDR_MAX0
#undef HDR_BRIGHTNESS
        afHDRParam[2] = GetHDREyeAdaptSpeed();
        afHDRParam[3] = GetHDRUpperLUMClamp();
        spPass = aspPasses[11];
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(1);
        spStage->SetTexture(spSourceTexture);
        break;
    }
    case 12:
        afHDRParam[0] = GetHDRUpperLUMClamp();
        spPass = aspPasses[12];
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        break;
    default:
        break;
    }
    if (spPass != 0)
    {
        m_kPasses.SetAt(m_uiPassCount, spPass);
        ++m_uiPassCount;
    }
    return 0;
}

// GLOBAL PC1.2.1 0x00B2C7A4 XB1.2.1 ? PC1.2 0x00B27634 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
float HDRShader::fBrightMult = 1.0f;

int (*HDRShader::pfnTonemapMode)() = 0;
void (*HDRShader::pfnTonemapApply)(BSRenderedTexture* apHdr) = 0;
int (*HDRShader::pfnBloomMode)() = 0;
void (*HDRShader::pfnBloomApply)(BSRenderedTexture* apBright) = 0;

// GLOBAL PC1.2.1 0x00B431E4 XB1.2.1 ? PC1.2 0x00B9ED24 PC1.1 0x00B694C0 PC1.0 0x00B4F840 XB1.0 ?. Name src: OR PDB
bool HDRShader::bShowDebugTextures;

// GLOBAL PC1.2.1 0x00B431E8 XB1.2.1 ? PC1.2 0x00B9ED28 PC1.1 0x00B694C4 PC1.0 0x00B4F844 XB1.0 ?. Name src: OR PDB
float HDRShader::fBrightClamp;

// GLOBAL PC1.2.1 0x00B431EC XB1.2.1 ? PC1.2 0x00B9ED2C PC1.1 0x00B694C8 PC1.0 0x00B4F848 XB1.0 ?. Name src: OR PDB
float HDRShader::fBrightClampInterior;

// GLOBAL PC1.2.1 0x00B431F0 XB1.2.1 ? PC1.2 0x00B9ED30 PC1.1 0x00B694CC PC1.0 0x00B4F84C XB1.0 ?. Name src: OR PDB
float HDRShader::fBrightScale;

// GLOBAL PC1.2.1 0x00B431F4 XB1.2.1 ? PC1.2 0x00B9ED34 PC1.1 0x00B694D0 PC1.0 0x00B4F850 XB1.0 ?. Name src: OR PDB
float HDRShader::fBrightScaleInterior;

// GLOBAL PC1.2.1 0x00B431F8 XB1.2.1 ? PC1.2 0x00B9ED38 PC1.1 0x00B694D4 PC1.0 0x00B4F854 XB1.0 ?. Name src: OR PDB
float HDRShader::fBlurRadius;

// GLOBAL PC1.2.1 0x00B431FC XB1.2.1 ? PC1.2 0x00B9ED3C PC1.1 0x00B694D8 PC1.0 0x00B4F858 XB1.0 ?. Name src: OR PDB
float HDRShader::fBlurRadiusInterior;

// GLOBAL PC1.2.1 0x00B43200 XB1.2.1 ? PC1.2 0x00B9ED40 PC1.1 0x00B694DC PC1.0 0x00B4F85C XB1.0 ?. Name src: OR PDB
float HDRShader::fEyeAdaptSpeed;

// GLOBAL PC1.2.1 0x00B43204 XB1.2.1 ? PC1.2 0x00B9ED44 PC1.1 0x00B694E0 PC1.0 0x00B4F860 XB1.0 ?. Name src: OR PDB
float HDRShader::fEyeAdaptSpeedInterior;

// GLOBAL PC1.2.1 0x00B43208 XB1.2.1 ? PC1.2 0x00B9ED48 PC1.1 0x00B694E4 PC1.0 0x00B4F864 XB1.0 ?. Name src: OR PDB
float HDRShader::fEmissiveHDRMult;

// GLOBAL PC1.2.1 0x00B4320C XB1.2.1 ? PC1.2 0x00B9ED4C PC1.1 0x00B694E8 PC1.0 0x00B4F868 XB1.0 ?. Name src: OR PDB
float HDRShader::fEmissiveHDRMultInterior;

// GLOBAL PC1.2.1 0x00B43210 XB1.2.1 ? PC1.2 0x00B9ED50 PC1.1 0x00B694EC PC1.0 0x00B4F86C XB1.0 ?. Name src: OR PDB
float HDRShader::fUpperLUMClamp;

// GLOBAL PC1.2.1 0x00B43214 XB1.2.1 ? PC1.2 0x00B9ED54 PC1.1 0x00B694F0 PC1.0 0x00B4F870 XB1.0 ?. Name src: OR PDB
float HDRShader::fUpperLUMClampInterior;

// GLOBAL PC1.2.1 0x00B43218 XB1.2.1 ? PC1.2 0x00B9ED58 PC1.1 0x00B694F4 PC1.0 0x00B4F874 XB1.0 ?. Name src: OR PDB
float HDRShader::fTargetLUM;

// GLOBAL PC1.2.1 0x00B4321C XB1.2.1 ? PC1.2 0x00B9ED5C PC1.1 0x00B694F8 PC1.0 0x00B4F878 XB1.0 ?. Name src: OR PDB
float HDRShader::fTargetLUMInterior;

// GLOBAL PC1.2.1 0x00B43220 XB1.2.1 ? PC1.2 0x00B9ED60 PC1.1 0x00B694FC PC1.0 0x00B4F87C XB1.0 ?. Name src: OR PDB
SInt32 HDRShader::iBlurPasses;

// GLOBAL PC1.2.1 0x00B43224 XB1.2.1 ? PC1.2 0x00B9ED64 PC1.1 0x00B69500 PC1.0 0x00B4F880 XB1.0 ?. Name src: OR PDB
SInt32 HDRShader::iBlurPassesInterior;

// Name src: inferred.
// FUNCTION PC1.2.1 0x007BDFC0 XB1.2.1 0x826D19C0 PC1.2 0x007CCB70 PC1.1 0x0086DC10 PC1.0 0x0086DA00 XB1.0 ?.
void HDRShader::Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect) throw()
{
    g_afHDRTexRatio0[0] = 1.0f;
    g_afHDRTexRatio0[1] = 1.0f;
    g_afHDRTexRatio0[2] = 0.0f;
    g_afHDRTexRatio0[3] = 0.0f;
    NiRenderTargetGroup* pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    UInt32 uiSourceWidth = (*appSource)->GetWidth();
    float fRatioX = (float)pGroup->GetWidth(0) / (float)uiSourceWidth;
    NiRenderTargetGroup* pGroup2 = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    UInt32 uiSourceHeight = (*appSource)->GetHeight();
    float fRatioY = (float)pGroup2->GetHeight(0) / (float)uiSourceHeight;
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup()->GetWidth(0);
    NiRect<float> kRect;
    kRect.m_left = 0.0f;
    kRect.m_right = 1.0f;
    kRect.m_top = 1.0f;
    kRect.m_bottom = 0.0f;
    if (g_bBlurP20Flag)
    {
        fRatioX = 1.0f;
        fRatioY = 1.0f;
    }
    UInt32 uiClear = BSShaderManager::bSLIMode ? 7 : 0;
    BSRenderedTexture* pTempA = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_HDR_DOWNSAMPLE);
    UInt32 uiWidth = pTempA->GetWidth();
    UInt32 uiHeight = pTempA->GetHeight();
    BSRenderedTexture* pSource = *appSource;
    if (ucAnisoDownsample)
    {
        SetRenderedTexture(pSource);
        kRect.m_right = 1.0f / fRatioX;
        kRect.m_top = 1.0f / fRatioY;
        UInt32 uiW = pSource->GetWidth();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        g_afHDRTexRatio0[2] = 0.5f / (float)uiW + 0.0;
#else
        g_afHDRTexRatio0[2] = 0.5 / (float)uiW + 0.0;
#endif
        UInt32 uiH = pSource->GetHeight();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        g_afHDRTexRatio0[3] = 0.5f / (float)uiH + 0.0;
#else
        g_afHDRTexRatio0[3] = 0.5 / (float)uiH + 0.0;
#endif
        uiCurrentPass = 7;
        NiD3DRenderer* pR = (NiD3DRenderer*)NiRenderer::GetRenderer();
        pR->GetD3DDevice()->SetSamplerState(0, D3DSAMP_MAXANISOTROPY, 8);
        BSRenderedTexture* pSmall = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_HDR_DOWNSAMPLE_ANISOINTERMEDIATE);
        BSRenderedTexture::StartOffscreen(uiClear, pSmall->GetRenderTargetGroup());
        pR = (NiD3DRenderer*)NiRenderer::GetRenderer();
        pR->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
        ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
        BSRenderedTexture::StopOffscreen();
        SetRenderedTexture(pSmall);
        uiH = pTempA->GetHeight();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        g_afHDRTexRatio0[3] = 0.5f / (float)uiH + 0.0;
#else
        g_afHDRTexRatio0[3] = 0.5 / (float)uiH + 0.0;
#endif
        HDR_RENDER(uiClear, pTempA, 0);
        BSShaderManager::pTextureManager->ReturnRenderedTexture(pSmall);
        pR = (NiD3DRenderer*)NiRenderer::GetRenderer();
        pR->GetD3DDevice()->SetSamplerState(0, D3DSAMP_MAXANISOTROPY, 1);
        g_afHDRTexRatio0[2] = 0.0f;
        g_afHDRTexRatio0[3] = 0.0f;
    }
    else
    {
        kRect.m_right = 1.0f / fRatioX;
        kRect.m_top = 1.0f / fRatioY;
#ifdef TES4_FPS_UNLOCK
        // Progressive 4x4 box downsample: never exceed 4x per pass so 720p/1440p/4K+ never skip pixels.
        BSRenderedTexture* pCur = pSource;
        const NiRect<float>* pCurRect = (const NiRect<float>*)&kRect;
        while (pCur->GetWidth() > uiWidth * 4u || pCur->GetHeight() > uiHeight * 4u)
        {
            UInt32 uiStepW = max(uiWidth, (pCur->GetWidth() + 3u) / 4u);
            UInt32 uiStepH = max(uiHeight, (pCur->GetHeight() + 3u) / 4u);
            BSRenderedTexture* pStep = BSShaderManager::pTextureManager->BorrowRenderedTexture(
                BSShaderManager::pRenderer, uiStepW, uiStepH, 0x104, 0x71, 0);
            if (!pStep)
                break;
            uiCurrentPass = 3;
            SetRenderedTexture(pCur);
            HDR_RENDER(uiClear, pStep, pCurRect);
            if (pCur != pSource)
                BSShaderManager::pTextureManager->ReturnRenderedTexture(pCur);
            pCur = pStep;
            pCurRect = 0;
        }
        uiCurrentPass = (pCur == pSource && uiWidth == 0x100u && pCur->GetWidth() == 0x280u && pCur->GetHeight() == 0x1E0u) ? 6 : 3;
        SetRenderedTexture(pCur);
        HDR_RENDER(uiClear, pTempA, pCurRect);
        if (pCur != pSource)
            BSShaderManager::pTextureManager->ReturnRenderedTexture(pCur);
#else
        UInt32 uiType = pSource->GetWidth();
        if (uiType == 0x400)
            uiCurrentPass = 4;
        else if (pSource->GetWidth() == 0x280)
            uiCurrentPass = 6;
        else
            uiCurrentPass = 3;
        SetRenderedTexture(pSource);
        HDR_RENDER(uiClear, pTempA, (const NiRect<float>*)&kRect);
#endif
    }
    if (pSource != *appSource)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(pSource);
    BSRenderedTexture* pFinal = pTempA;
    if (HDRShader::bShowDebugTextures)
    {
        NiTexture* pTex = (*appSource)->GetTexture();
        ((DebugShader*)(NiD3DShader*)BSShaderManager::GetSDInfo(9)->spShader)->SetTextureToRender(pTex);
    }
#ifdef TES4_FPS_UNLOCK
    // Step down to the largest power-of-4 strictly smaller than the larger axis first so 512x512 / ultrawide
    // targets transition cleanly onto the symmetric 4:1 pyramid (256 -> 64 -> 16 -> 4 -> 1) without 2x2 bias.
    while ((SInt32)uiWidth > 1 || (SInt32)uiHeight > 1)
    {
        UInt32 uiMaxDim = uiWidth > uiHeight ? uiWidth : uiHeight;
        UInt32 uiNext = 1u;
        while (uiNext * 4u < uiMaxDim)
            uiNext *= 4u;
        uiWidth = uiNext;
        uiHeight = uiNext;
        BSRenderedTexture* pNext = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, uiWidth, uiHeight, 4, 0x71, 0);
        uiCurrentPass = 3;
        SetRenderedTexture(pFinal);
        s_afHDRLuminanceStepScale[0] = 0.25f / (float)uiWidth;
        s_afHDRLuminanceStepScale[1] = 0.25f / (float)uiHeight;
        HDR_RENDER(uiClear, pNext, 0);
        s_afHDRLuminanceStepScale[0] = 0.0f;
        s_afHDRLuminanceStepScale[1] = 0.0f;
        if (pFinal != *appSource && pFinal != pTempA)
            BSShaderManager::pTextureManager->ReturnRenderedTexture(pFinal);
        pFinal = pNext;
    }
#else
    while ((SInt32)uiWidth > 1 && (SInt32)uiHeight > 1)
    {
        uiWidth = (SInt32)uiWidth / 4;
        if ((SInt32)uiWidth < 1)
            uiWidth = 1;
        uiHeight = (SInt32)uiHeight / 4;
        if ((SInt32)uiHeight < 1)
            uiHeight = 1;
        BSRenderedTexture* pNext = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, uiWidth, uiHeight, 4, 0x71, 0);
        uiCurrentPass = 3;
        SetRenderedTexture(pFinal);
        HDR_RENDER(uiClear, pNext, 0);
        if (pFinal != *appSource && pFinal != pTempA)
            BSShaderManager::pTextureManager->ReturnRenderedTexture(pFinal);
        pFinal = pNext;
    }
#endif
    BSRenderedTexture* pSaved = g_spHDRLuminanceTexture;
    if (!pSaved)
    {
        UInt32 uiFinalWidth = pFinal->GetWidth();
        BSRenderedTexture* pLum = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, uiFinalWidth, 4, 0x71, 0);
        uiCurrentPass = 0xC;
        SetRenderedTexture(pFinal);
        HDR_RENDER(uiClear, pLum, 0);
        g_spHDRLuminanceTexture = pLum;
    }
    else
    {
        UInt32 uiPrevWidth = pSaved->GetWidth();
        BSRenderedTexture* pLum = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, uiPrevWidth, 4, 0x71, 0);
        uiCurrentPass = 0xB;
        SetRenderedTexture(g_spHDRLuminanceTexture);
        spSourceTexture = pFinal->GetTexture();
        HDR_RENDER(uiClear, pLum, 0);
        BSShaderManager::pTextureManager->ReturnRenderedTexture(g_spHDRLuminanceTexture);
        g_spHDRLuminanceTexture = pLum;
    }
    BSRenderedTexture* pTempC = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_HDR_BLURSWAP);
    uiCurrentPass = 0xA;
    SetRenderedTexture(pTempA);
    g_afHDRTexRatio0[0] = 1.0f;
    g_afHDRTexRatio0[1] = 1.0f;
    UInt32 uiW = pTempA->GetWidth();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    g_afHDRTexRatio0[2] = 0.5f / (float)uiW + 0.0;
#else
    g_afHDRTexRatio0[2] = 0.5 / (float)uiW + 0.0;
#endif
    UInt32 uiH = pTempA->GetHeight();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    g_afHDRTexRatio0[3] = 0.5f / (float)uiH + 0.0;
#else
    g_afHDRTexRatio0[3] = 0.5 / (float)uiH + 0.0;
#endif
    HDR_RENDER(uiClear, pTempC, 0);
    SInt32 iCount = g_bHDRPassSelect ? HDRShader::iBlurPassesInterior : HDRShader::iBlurPasses;
    iCount = abs(iCount);
    // Mip-chain bloom: the bright pass in pTempC becomes the glow in place, instead of the blur passes below.
    if (pfnBloomMode && pfnBloomApply && pfnBloomMode() > 0)
    {
        BSRenderedTexture::StartOffscreen(0, pTempC->GetRenderTargetGroup());
        pfnBloomApply(pTempC);
        BSRenderedTexture::StopOffscreen();
        iCount = 0;
    }
#ifdef TES4_FPS_UNLOCK
    UInt32 auiStrides[64];
    UInt32 uiSubPasses = BuildHDRBlurSchedule(pTempC ? pTempC->GetHeight() : 256u, iCount, auiStrides, 64u);
    for (UInt32 s = 0; s < uiSubPasses; ++s)
    {
        s_uiHDRBlurStride = auiStrides[s];
        uiCurrentPass = 1;
        SetRenderedTexture(pTempC);
        HDR_RENDER(uiClear, pTempA, 0);
        uiCurrentPass = 2;
        SetRenderedTexture(pTempA);
        HDR_RENDER(uiClear, pTempC, 0);
    }
    s_uiHDRBlurStride = 1u;
#else
    for (SInt32 i = 0; i < iCount; ++i)
    {
        uiCurrentPass = 1;
        SetRenderedTexture(pTempC);
        HDR_RENDER(uiClear, pTempA, 0);
        uiCurrentPass = 2;
        SetRenderedTexture(pTempA);
        HDR_RENDER(uiClear, pTempC, 0);
    }
#endif
    uiCurrentPass = BlurShader::iBlendType == BlurShader::BLEND_BASE_BLUR ? 9 : 0;
    SetRenderedTexture(pTempC);
    NiRenderedTexture* pSourceTexture = (*appSource) ? (*appSource)->m_spRenderedTexture : NiPointer<NiRenderedTexture>(0);
    spSourceTexture = pSourceTexture;
    NiRenderedTexture* pPreviousTexture = g_spHDRLuminanceTexture ? g_spHDRLuminanceTexture->m_spRenderedTexture : NiPointer<NiRenderedTexture>(0);
    spLuminanceTexture = pPreviousTexture;
    g_afHDRTexRatio1[0] = 1.0f;
    g_afHDRTexRatio1[1] = 1.0f;
    uiW = (*appSource)->GetWidth();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    g_afHDRTexRatio1[2] = 0.5f / (float)uiW + 0.0;
#else
    g_afHDRTexRatio1[2] = 0.5 / (float)uiW + 0.0;
#endif
    uiH = (*appSource)->GetHeight();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    g_afHDRTexRatio1[3] = 0.5f / (float)uiH + 0.0;
#else
    g_afHDRTexRatio1[3] = 0.5 / (float)uiH + 0.0;
#endif
    if (abFullRect)
    {
        kRect.m_right = 1.0f;
        kRect.m_top = 1.0f;
    }
    else
    {
        kRect.m_right = fRatioX;
        kRect.m_top = fRatioY;
    }
    // Filmic tonemapping: the final combine draws unchanged into a float target of the destination's size (so nothing
    // clips), then pfnTonemapApply maps it into the destination. Mode 0 keeps the game's path as it was.
    BSRenderedTexture* pTone = 0;
    if (uiCurrentPass == 9 && pfnTonemapMode && pfnTonemapApply && pfnTonemapMode() > 0)
    {
        UInt32 uiToneW = *appTarget ? (*appTarget)->GetWidth() : pGroup->GetWidth(0);
        UInt32 uiToneH = *appTarget ? (*appTarget)->GetHeight() : pGroup->GetHeight(0);
        pTone = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, uiToneW, uiToneH, 0x22, 0x71, 0);
    }
    if (pTone)
        BSRenderedTexture::StartOffscreen(7, pTone->GetRenderTargetGroup());
    else if (*appTarget)
        BSRenderedTexture::StartOffscreen(7, (*appTarget)->GetRenderTargetGroup());
    else
        BSRenderedTexture::Start(7, 0);
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    pRenderer->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    if (pTone)
    {
        BSRenderedTexture::StopOffscreen();
        if (*appTarget)
            BSRenderedTexture::StartOffscreen(7, (*appTarget)->GetRenderTargetGroup());
        else
            BSRenderedTexture::Start(7, 0);
        pfnTonemapApply(pTone);
        if (*appTarget)
            BSRenderedTexture::StopOffscreen();
        BSShaderManager::pTextureManager->ReturnRenderedTexture(pTone);
    }
    else if (*appTarget)
        BSRenderedTexture::StopOffscreen();
    if (HDRShader::bShowDebugTextures)
    {
        NiRenderedTexture* pFinalTex = pFinal ? pFinal->m_spRenderedTexture : NiPointer<NiRenderedTexture>(0);
        ((DebugShader*)(NiD3DShader*)BSShaderManager::GetSDInfo(9)->spShader)->SetTextureToRender(pFinalTex);
        NiRenderedTexture* pLumTex = g_spHDRLuminanceTexture ? g_spHDRLuminanceTexture->m_spRenderedTexture : NiPointer<NiRenderedTexture>(0);
        ((DebugShader*)(NiD3DShader*)BSShaderManager::GetSDInfo(9)->spShader)->SetTextureToRender(pLumTex);
    }
#if defined(TES4_FPS_UNLOCK) && defined(TES4_PTR64)
    static UInt32 s_uiLastBlurW = 0, s_uiLastBlurH = 0;
    UInt32 uiCurBlurW = pTempA ? pTempA->GetWidth() : 0;
    UInt32 uiCurBlurH = pTempA ? pTempA->GetHeight() : 0;
#endif
    BSShaderManager::pTextureManager->ReturnRenderedTexture(pTempA);
    BSShaderManager::pTextureManager->ReturnRenderedTexture(pTempC);
#if defined(TES4_FPS_UNLOCK) && defined(TES4_PTR64)
    if (s_uiLastBlurH != 0 && (s_uiLastBlurW != uiCurBlurW || s_uiLastBlurH != uiCurBlurH))
    {
        if (s_uiLastBlurW > 256u || s_uiLastBlurH > 256u)
            BSShaderManager::pTextureManager->FreeUnusedSized(s_uiLastBlurW, s_uiLastBlurH, 0x71);
    }
    s_uiLastBlurW = uiCurBlurW;
    s_uiLastBlurH = uiCurBlurH;
#endif
    if (pFinal != g_spHDRLuminanceTexture)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(pFinal);
    if (BSShaderManager::bSLIMode)
    {
        BSShaderManager::pTextureManager->ReturnRenderedTexture(g_spHDRLuminanceTexture);
        g_spHDRLuminanceTexture = 0;
    }
    spSourceTexture = 0;
    spLuminanceTexture = 0;
}

// FUNCTION PC1.2.1 0x007BDBD0 XB1.2.1 0x826D1438 PC1.2 0x007CC780 PC1.1 0x0086D7E0 PC1.0 0x0086D5D0 XB1.0 ?.
HDRShader::~HDRShader()
{
    for (UInt32 i = 0; i < 8; ++i)
    {
        apkVertexShaders[i] = 0;
        apkPixelShaders[i] = 0;
    }
    for (UInt32 i = 0; i < 13; ++i)
        aspPasses[i] = 0;
    BSShaderManager::pTextureManager->ReturnRenderedTexture(g_spHDRLuminanceTexture);
    spSourceTexture = 0;
    spLuminanceTexture = 0;
    g_spHDRLuminanceTexture = 0;
}

// FUNCTION PC1.2.1 0x007C0330 XB1.2.1 0x826D1198 PC1.2 0x007CEEE0 PC1.1 0x0086FEB0 PC1.0 0x0086FCA0 XB1.0 ?.
HDRShader::HDRShader()
{
    uiCurrentPass = 0;
    for (SInt32 i = 0; i < 8; ++i)
    {
        apkVertexShaders[i] = 0;
        apkPixelShaders[i] = 0;
    }
    for (SInt32 j = 0; j < 13; ++j)
        aspPasses[j] = 0;
    m_bUsesNiRenderState = true;
    spSourceTexture = 0;
    spLuminanceTexture = 0;
    g_spHDRLuminanceTexture = 0;
#if defined(XENON) || defined(TES4_FPS_UNLOCK)
    // Hardware anisotropic minification on a 1-mip FP16 render target (maxLod=0.25) undersamples
    // high-res scenes and creates Moire shimmering on bright periodic geometry; use progressive 4x4 box filtering.
    ucAnisoDownsample = 0;
#else
    UInt32 uiEnabled = BSShaderManager::bFPFiltering && BSShaderManager::bAnisoMinFiltering;
    ucAnisoDownsample = (UInt8)uiEnabled;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool HDRShader::IsActive() const
{
    return 1;
}

// Globals the resource factory touches (declared in ShaderUnknowns.cpp / Main.cpp).

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C1EE0 XB1.2.1 0x826E0170 PC1.2 0x007D08E0 PC1.1 0x0086CE40 PC1.0 0x0086CC30 XB1.0 ?.
void BSTextureManager::ReturnRenderedTexture(BSRenderedTexture* apTexToReturn)
{
    if (!apTexToReturn)
        return;
    BSTextureManager::RenderedTextureData* pfoundTexData = 0;
    NiTListItem<BSTextureManager::RenderedTextureData*>* it = usedRTPool.GetHeadPos();
    while (it && !pfoundTexData)
    {
        BSTextureManager::RenderedTextureData* pEntry = it->m_element;
        if ((BSRenderedTexture*)pEntry->spRenderedTexture == apTexToReturn)
            pfoundTexData = pEntry;
        else
            it = it->m_pkNext;
    }
    if (pfoundTexData)
    {
        unusedRTPool.AddTail(pfoundTexData);
        usedRTPool.RemovePos(it);
    }
}

// Frees the unlocked cache entries and clears the usage flag of the rest.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C1F50 XB1.2.1 0x826E0228 PC1.2 0x007D0950 PC1.1 0x0086CEB0 PC1.0 0x0086CCA0 XB1.0 ?.
void BSTextureManager::Update(NiCamera* apCamera, bool abMenuMode)
{
    NiTListItem<BSTextureManager::RenderedTextureData*>* it = usedRTPool.GetHeadPos();
    while (it)
    {
        if (!abMenuMode)
            it->m_element->bUsedThisFrame = 0;
        it = it->m_pkNext;
    }
    it = unusedRTPool.GetHeadPos();
    while (it)
    {
        BSTextureManager::RenderedTextureData* pEntry = it->m_element;
        if (!abMenuMode)
        {
            if (!pEntry->bUsedThisFrame && !(pEntry->uFlags & 0x20))
            {
                unusedRTPool.RemovePos(it);
                delete pEntry;
                continue;
            }
            pEntry->bUsedThisFrame = 0;
        }
        it = it->m_pkNext;
    }
}

// Template code of the four pool lists; the ctor/dtor below emit it.
// FUNCTION PC1.2.1 0x007C1300 XB1.2.1 ? PC1.2 0x007CFEB0 PC1.1 0x0086C270 PC1.0 0x0086C0A0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C1320 XB1.2.1 ? PC1.2 0x007CFED0 PC1.1 0x0086C2A0 PC1.0 0x0086C0D0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C1310 XB1.2.1 ? PC1.2 0x007CFEC0 PC1.1 F0x0086C260 PC1.0 F0x0086C090 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C1340 XB1.2.1 ? PC1.2 0x007CFEF0 PC1.1 0x0086C280 PC1.0 0x0086C0B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C1920 XB1.2.1 ? PC1.2 0x007D0320 PC1.1 0x0086C8B0 PC1.0 0x0086C6A0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C1910 XB1.2.1 ? PC1.2 0x007D0310 PC1.1 F0x0086C5F0 PC1.0 F0x0086C420 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C1940 XB1.2.1 ? PC1.2 0x007D0340 PC1.1 0x0086C8D0 PC1.0 0x0086C6C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C15F0 XB1.2.1 ? PC1.2 0x007D0240 PC1.1 0x0086C640 PC1.0 0x0086C470 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C1650 XB1.2.1 ? PC1.2 0x007D02A0 PC1.1 0x0086C5F0 PC1.0 0x0086C420 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C1900 XB1.2.1 ? PC1.2 0x007D0300 PC1.1 F0x0086C640 PC1.0 F0x0086C470 XB1.0 ?.

// Creates the render target for an id using its size, format and type.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C23C0 XB1.2.1 0x826E0C68 PC1.2 0x007D0DC0 PC1.1 0x0086D360 PC1.0 0x0086D150 XB1.0 ?.
BSRenderedTexture* BSTextureManager::BorrowRenderedTexture(NiRenderer* apRenderer, eTextureType aeType)
{
    UInt32 uiWidth;
    UInt32 uiHeight;
    UInt32 uiType;
    UInt32 uiFormat;
    UInt32 uiArg;
    LookupTextureParameters(apRenderer, aeType, &uiWidth, &uiHeight, &uiFormat, &uiArg, &uiType);
    return BorrowRenderedTexture(apRenderer, uiWidth, uiHeight, uiType, uiFormat, uiArg);
}

// Creates a resource with the height used for both dimensions of the cache key.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C15C0 XB1.2.1 ? PC1.2 0x007D0210 PC1.1 0x0086C5C0 PC1.0 0x0086C3F0 XB1.0 ?.
BSRenderedTexture* BSTextureManager::CreateRenderedTexture(NiRenderer* apRenderer, UInt32 auiHeight, UInt32 auiB, UInt32 auiFlags, UInt32 auiC)
{
    return CreateRenderedTexture(apRenderer, auiHeight, auiHeight, auiB, auiFlags, auiC);
}

// Per-format enable switches checked before falling back from D3DFMT_A16B16G16R16 to the float format.
extern bool g_abPassTypeEnabled[13];
// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x008000F0 XB1.2.1 ? PC1.2 F0x007BD5F0 PC1.1 F0x0085FF90 PC1.0 F0x00898D40 XB1.0 ?.
void HDRShader::ReloadShaders()
{
    LoadShaders();
    SetPassShaders();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
UInt32 HDRShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    m_pkD3DRenderState->ApplyWireframe((const NiWireframeProperty*)((NiPropertyState*)pkState)->GetAt(8));
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00419750 XB1.2.1 ? PC1.2 F0x004195D0 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
SInt32 HDRShader::GetShaderType()
{
    return 8;
}
