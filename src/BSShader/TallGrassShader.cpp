// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/tallgrassshader.cpp).
#include "Oblivion/BSFogProperty.h"
#include "BSShader/BlurShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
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
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtility.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include <math.h>
#include "Types.h"
#include "TESShared/TESWorldSpace.h"

// FUNCTION PC1.2.1 0x007E8DF0 XB1.2.1 0x82702998 PC1.2 0x007F8010 PC1.1 0x0088D110 PC1.0 0x0088EC60 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007E5E80 XB1.2.1 0x8285A7C0 PC1.2 0x007F4EA0 PC1.1 0x00816480 PC1.0 0x00816440 XB1.0 ?.
SInt32 TallGrassShader::GetShaderType()
{
    return 0x11;
}

// INIT PC1.2.1 0x00A11660 XB1.2.1 ? PC1.2 0x00A04C30 PC1.1 0x009EE570 PC1.0 0x009DCF80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46100 XB1.2.1 0x82A8A828 PC1.2 0x00BA1C80 PC1.1 0x00B6C0E8 PC1.0 0x00B52A08 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(TallGrassShader, NiD3DDefaultShader);

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007E8B80 XB1.2.1 0x82702740 PC1.2 0x007F7BA0 PC1.1 0x0088CED0 PC1.0 0x0088EA20 XB1.0 ?.
void TallGrassShader::ClearPassStages()
{
    for (UInt32 i = 0; i < 3; ++i)
        ClearPass(spPass[i]);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E5E90 XB1.2.1 0x82701610 PC1.2 0x007F4EB0 PC1.1 0x0088A0C0 PC1.0 0x0088BC10 XB1.0 ?.
void TallGrassShader::SetCurrentPass(UInt32 aPass, UInt8 aFirstPass)
{
    ePass = aPass;
    bFirstPass = aFirstPass;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080DD90 XB1.2.1 ? PC1.2 0x007FF350 PC1.1 0x008943F0 PC1.0 0x0088BAB0 XB1.0 ?.
void TallGrassShader::ReloadShaders()
{
    LoadShaders();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007E5EB0 XB1.2.1 0x82701620 PC1.2 0x007F4ED0 PC1.1 0x0088A0E0 PC1.0 0x0088BC30 XB1.0 ?.
void TallGrassShader::RecreateRendererData()
{
    if (m_spShaderDecl)
    {
        NiPointer<NiD3DVertexShader>* ppVertexShader = spVertexShaders;
        UInt32 iCount = 20;
        do
        {
            if (*ppVertexShader)
                (*ppVertexShader)->RecreateRendererData();
            ++ppVertexShader;
        }
        while (--iCount);
    }
    NiPointer<NiD3DPixelShader>* ppPixelShader = spPixelShaders;
    UInt32 iCount = 2;
    do
    {
        if (*ppPixelShader)
            (*ppPixelShader)->RecreateRendererData();
        ++ppPixelShader;
    }
    while (--iCount);
    NiD3DShader::RecreateRendererData();
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E6180 XB1.2.1 0x827029E8 PC1.2 0x007F51A0 PC1.1 0x0088A3E0 PC1.0 0x0088BF30 XB1.0 ?.
UInt32 TallGrassShader::PreProcessPipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apBuffData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& aWorld, const NiBound& aWorldBound)
{
    NiPropertyState* pState = (NiPropertyState*)apState;
    m_pkD3DRenderState->ApplyStencil((const NiStencilProperty*)pState->GetAt(5));
    m_pkD3DRenderState->ApplyZBuffer((const NiZBufferProperty*)pState->GetAt(9));
    m_pkD3DRenderState->ApplyWireframe((const NiWireframeProperty*)pState->GetAt(8));
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007E9A20 XB1.2.1 0x82704E80 PC1.2 0x007F8C40 PC1.1 0x0088DD20 PC1.0 0x0088F870 XB1.0 ?.
bool TallGrassShader::LoadStagesAndPasses()
{
    NiD3DPassPtr* pPass = spPass;
    UInt32 i = 3;
    do
    {
        *pPass = NiD3DPass::CreateNewPass();
        ++pPass;
    }
    while (--i);
    PresetStages();
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007E5F10 XB1.2.1 0x827016B8 PC1.2 0x007F4F30 PC1.1 0x0088A130 PC1.0 0x0088BC80 XB1.0 ?.
bool TallGrassShader::SetupGeometry(NiGeometry* apGeometry)
{
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("WorldViewProjTranspose", 0x20000009, 0, 9, 4, 0, 0, 0, 0, false);
        m_spVertexConstantMap->AddEntry("ShadowProjTransform", 0x10000007, 0, 0xD, 1, "", 0x10, 4, &ShadowLightShader::ShadowProjTransform, false);
        m_spVertexConstantMap->AddEntry("fogparam", 0x10000007, 0, 0xF, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[26], false);
        m_spVertexConstantMap->AddEntry("fogcolor", 0x10000007, 0, 0xE, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[27], false);
        m_spVertexConstantMap->AddEntry("grouped constants", 0x10000009, 0, 0, 9, "", 0x90, 4, &TallGrassShader::pGroupedVertexConstants[0].r, false);
        m_spVertexConstantMap->AddEntry("instance data", 0x10000009, 0, 0x14, iInstanceDataCount, "", iInstanceDataCount << 4, 4, pGrassInstanceData, false);
        pGrassInstanceDataEntry = m_spVertexConstantMap->GetEntry("instance data");
    }
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("point light color", 0x10000007, 0, 2, 1, "", 0x10, 4, pfPointLightColor, false);
        m_spPixelConstantMap->AddEntry("point light data", 0x10000007, 0, 4, 1, "", 0x10, 4, pfPointLightData, false);
        m_spPixelConstantMap->AddEntry("alpha test ref", 0x10000007, 0, 3, 1, "", 0x10, 4, pfAlphaTestRef, false);
    }
    return NiD3DShader::SetupGeometry(apGeometry);
}

// Compiles the grass shaders of the active quality level.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007E6B10 XB1.2.1 0x82701A20 PC1.2 0x007F5B30 PC1.1 0x0088AD50 PC1.0 0x0088C8A0 XB1.0 ?.
void TallGrassShader::LoadShaders()
{
    BSShader::tshader pps1Shader
[9];
    BSShader::tshader pvs1Shader[44];
    pvs1Shader[0].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[0].pMacros[0].Name = 0;
    memset(&pvs1Shader[0].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    pvs1Shader[1].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[1].pMacros[0].Name = "VERTLIT";
    pvs1Shader[1].pMacros[0].Definition = "";
    pvs1Shader[1].pMacros[1].Name = 0;
    memset(&pvs1Shader[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pvs1Shader[2].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[2].pMacros[0].Name = "FIT_TO_SLOPE";
    pvs1Shader[2].pMacros[0].Definition = "";
    pvs1Shader[2].pMacros[1].Name = 0;
    memset(&pvs1Shader[2].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pvs1Shader[3].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[3].pMacros[0].Name = "VERTLIT";
    pvs1Shader[3].pMacros[0].Definition = "";
    pvs1Shader[3].pMacros[1].Name = "FIT_TO_SLOPE";
    pvs1Shader[3].pMacros[1].Definition = "";
    pvs1Shader[3].pMacros[2].Name = 0;
    memset(&pvs1Shader[3].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvs1Shader[4].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[4].pMacros[0].Name = "PTLIGHT";
    pvs1Shader[4].pMacros[0].Definition = "";
    pvs1Shader[4].pMacros[1].Name = 0;
    memset(&pvs1Shader[4].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pvs1Shader[5].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[5].pMacros[0].Name = "PTLIGHT";
    pvs1Shader[5].pMacros[0].Definition = "";
    pvs1Shader[5].pMacros[1].Name = "VERTLIT";
    pvs1Shader[5].pMacros[1].Definition = "";
    pvs1Shader[5].pMacros[2].Name = 0;
    memset(&pvs1Shader[5].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvs1Shader[6].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[6].pMacros[0].Name = "PTLIGHT";
    pvs1Shader[6].pMacros[0].Definition = "";
    pvs1Shader[6].pMacros[1].Name = "FIT_TO_SLOPE";
    pvs1Shader[6].pMacros[1].Definition = "";
    pvs1Shader[6].pMacros[2].Name = 0;
    memset(&pvs1Shader[6].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvs1Shader[7].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[7].pMacros[0].Name = "PTLIGHT";
    pvs1Shader[7].pMacros[0].Definition = "";
    pvs1Shader[7].pMacros[1].Name = "VERTLIT";
    pvs1Shader[7].pMacros[1].Definition = "";
    pvs1Shader[7].pMacros[2].Name = "FIT_TO_SLOPE";
    pvs1Shader[7].pMacros[2].Definition = "";
    pvs1Shader[7].pMacros[3].Name = 0;
    memset(&pvs1Shader[7].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvs1Shader[8].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[8].pMacros[0].Name = "PROJ_SHADOW";
    pvs1Shader[8].pMacros[0].Definition = "";
    pvs1Shader[8].pMacros[1].Name = 0;
    memset(&pvs1Shader[8].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pvs1Shader[9].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[9].pMacros[0].Name = "VERTLIT";
    pvs1Shader[9].pMacros[0].Definition = "";
    pvs1Shader[9].pMacros[1].Name = "PROJ_SHADOW";
    pvs1Shader[9].pMacros[1].Definition = "";
    pvs1Shader[9].pMacros[2].Name = 0;
    memset(&pvs1Shader[9].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvs1Shader[10].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[10].pMacros[0].Name = "FIT_TO_SLOPE";
    pvs1Shader[10].pMacros[0].Definition = "";
    pvs1Shader[10].pMacros[1].Name = "PROJ_SHADOW";
    pvs1Shader[10].pMacros[1].Definition = "";
    pvs1Shader[10].pMacros[2].Name = 0;
    memset(&pvs1Shader[10].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvs1Shader[11].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[11].pMacros[0].Name = "VERTLIT";
    pvs1Shader[11].pMacros[0].Definition = "";
    pvs1Shader[11].pMacros[1].Name = "FIT_TO_SLOPE";
    pvs1Shader[11].pMacros[1].Definition = "";
    pvs1Shader[11].pMacros[2].Name = "PROJ_SHADOW";
    pvs1Shader[11].pMacros[2].Definition = "";
    pvs1Shader[11].pMacros[3].Name = 0;
    memset(&pvs1Shader[11].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvs1Shader[12].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[12].pMacros[0].Name = "PTLIGHT";
    pvs1Shader[12].pMacros[0].Definition = "";
    pvs1Shader[12].pMacros[1].Name = "PROJ_SHADOW";
    pvs1Shader[12].pMacros[1].Definition = "";
    pvs1Shader[12].pMacros[2].Name = 0;
    memset(&pvs1Shader[12].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvs1Shader[13].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[13].pMacros[0].Name = "PTLIGHT";
    pvs1Shader[13].pMacros[0].Definition = "";
    pvs1Shader[13].pMacros[1].Name = "VERTLIT";
    pvs1Shader[13].pMacros[1].Definition = "";
    pvs1Shader[13].pMacros[2].Name = "PROJ_SHADOW";
    pvs1Shader[13].pMacros[2].Definition = "";
    pvs1Shader[13].pMacros[3].Name = 0;
    memset(&pvs1Shader[13].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvs1Shader[14].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[14].pMacros[0].Name = "PTLIGHT";
    pvs1Shader[14].pMacros[0].Definition = "";
    pvs1Shader[14].pMacros[1].Name = "FIT_TO_SLOPE";
    pvs1Shader[14].pMacros[1].Definition = "";
    pvs1Shader[14].pMacros[2].Name = "PROJ_SHADOW";
    pvs1Shader[14].pMacros[2].Definition = "";
    pvs1Shader[14].pMacros[3].Name = 0;
    memset(&pvs1Shader[14].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvs1Shader[15].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[15].pMacros[0].Name = "PTLIGHT";
    pvs1Shader[15].pMacros[0].Definition = "";
    pvs1Shader[15].pMacros[1].Name = "VERTLIT";
    pvs1Shader[15].pMacros[1].Definition = "";
    pvs1Shader[15].pMacros[2].Name = "FIT_TO_SLOPE";
    pvs1Shader[15].pMacros[2].Definition = "";
    pvs1Shader[15].pMacros[3].Name = "PROJ_SHADOW";
    pvs1Shader[15].pMacros[3].Definition = "";
    pvs1Shader[15].pMacros[4].Name = 0;
    memset(&pvs1Shader[15].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    pvs1Shader[16].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[16].pMacros[0].Name = "BILLBOARD";
    pvs1Shader[16].pMacros[0].Definition = "";
    pvs1Shader[16].pMacros[1].Name = 0;
    memset(&pvs1Shader[16].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pvs1Shader[17].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[17].pMacros[0].Name = "BILLBOARD";
    pvs1Shader[17].pMacros[0].Definition = "";
    pvs1Shader[17].pMacros[1].Name = "FIT_TO_SLOPE";
    pvs1Shader[17].pMacros[1].Definition = "";
    pvs1Shader[17].pMacros[2].Name = 0;
    memset(&pvs1Shader[17].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvs1Shader[18].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[18].pMacros[0].Name = "BILLBOARD";
    pvs1Shader[18].pMacros[0].Definition = "";
    pvs1Shader[18].pMacros[1].Name = "PTLIGHT";
    pvs1Shader[18].pMacros[1].Definition = "";
    pvs1Shader[18].pMacros[2].Name = 0;
    memset(&pvs1Shader[18].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvs1Shader[19].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[19].pMacros[0].Name = "BILLBOARD";
    pvs1Shader[19].pMacros[0].Definition = "";
    pvs1Shader[19].pMacros[1].Name = "PTLIGHT";
    pvs1Shader[19].pMacros[1].Definition = "";
    pvs1Shader[19].pMacros[2].Name = "FIT_TO_SLOPE";
    pvs1Shader[19].pMacros[2].Definition = "";
    pvs1Shader[19].pMacros[3].Name = 0;
    memset(&pvs1Shader[19].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvs1Shader[20].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[20].pMacros[0].Name = "VS_2_0";
    pvs1Shader[20].pMacros[0].Definition = 0;
    pvs1Shader[20].pMacros[1].Name = 0;
    memset(&pvs1Shader[20].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pvs1Shader[21].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[21].pMacros[0].Name = "VS_2_0";
    pvs1Shader[21].pMacros[0].Definition = 0;
    pvs1Shader[21].pMacros[1].Name = "VERTLIT";
    pvs1Shader[21].pMacros[1].Definition = "";
    pvs1Shader[21].pMacros[2].Name = 0;
    memset(&pvs1Shader[21].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvs1Shader[22].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[22].pMacros[0].Name = "VS_2_0";
    pvs1Shader[22].pMacros[0].Definition = 0;
    pvs1Shader[22].pMacros[1].Name = "FIT_TO_SLOPE";
    pvs1Shader[22].pMacros[1].Definition = "";
    pvs1Shader[22].pMacros[2].Name = 0;
    memset(&pvs1Shader[22].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvs1Shader[23].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[23].pMacros[0].Name = "VS_2_0";
    pvs1Shader[23].pMacros[0].Definition = 0;
    pvs1Shader[23].pMacros[1].Name = "VERTLIT";
    pvs1Shader[23].pMacros[1].Definition = "";
    pvs1Shader[23].pMacros[2].Name = "FIT_TO_SLOPE";
    pvs1Shader[23].pMacros[2].Definition = "";
    pvs1Shader[23].pMacros[3].Name = 0;
    memset(&pvs1Shader[23].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvs1Shader[24].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[24].pMacros[0].Name = "VS_2_0";
    pvs1Shader[24].pMacros[0].Definition = 0;
    pvs1Shader[24].pMacros[1].Name = "PTLIGHT";
    pvs1Shader[24].pMacros[1].Definition = "";
    pvs1Shader[24].pMacros[2].Name = 0;
    memset(&pvs1Shader[24].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvs1Shader[25].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[25].pMacros[0].Name = "VS_2_0";
    pvs1Shader[25].pMacros[0].Definition = 0;
    pvs1Shader[25].pMacros[1].Name = "PTLIGHT";
    pvs1Shader[25].pMacros[1].Definition = "";
    pvs1Shader[25].pMacros[2].Name = "VERTLIT";
    pvs1Shader[25].pMacros[2].Definition = "";
    pvs1Shader[25].pMacros[3].Name = 0;
    memset(&pvs1Shader[25].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvs1Shader[26].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[26].pMacros[0].Name = "VS_2_0";
    pvs1Shader[26].pMacros[0].Definition = 0;
    pvs1Shader[26].pMacros[1].Name = "PTLIGHT";
    pvs1Shader[26].pMacros[1].Definition = "";
    pvs1Shader[26].pMacros[2].Name = "FIT_TO_SLOPE";
    pvs1Shader[26].pMacros[2].Definition = "";
    pvs1Shader[26].pMacros[3].Name = 0;
    memset(&pvs1Shader[26].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvs1Shader[27].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[27].pMacros[0].Name = "VS_2_0";
    pvs1Shader[27].pMacros[0].Definition = 0;
    pvs1Shader[27].pMacros[1].Name = "PTLIGHT";
    pvs1Shader[27].pMacros[1].Definition = "";
    pvs1Shader[27].pMacros[2].Name = "VERTLIT";
    pvs1Shader[27].pMacros[2].Definition = "";
    pvs1Shader[27].pMacros[3].Name = "FIT_TO_SLOPE";
    pvs1Shader[27].pMacros[3].Definition = "";
    pvs1Shader[27].pMacros[4].Name = 0;
    memset(&pvs1Shader[27].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    pvs1Shader[28].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[28].pMacros[0].Name = "VS_2_0";
    pvs1Shader[28].pMacros[0].Definition = 0;
    pvs1Shader[28].pMacros[1].Name = "PROJ_SHADOW";
    pvs1Shader[28].pMacros[1].Definition = "";
    pvs1Shader[28].pMacros[2].Name = 0;
    memset(&pvs1Shader[28].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvs1Shader[29].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[29].pMacros[0].Name = "VS_2_0";
    pvs1Shader[29].pMacros[0].Definition = 0;
    pvs1Shader[29].pMacros[1].Name = "VERTLIT";
    pvs1Shader[29].pMacros[1].Definition = "";
    pvs1Shader[29].pMacros[2].Name = "PROJ_SHADOW";
    pvs1Shader[29].pMacros[2].Definition = "";
    pvs1Shader[29].pMacros[3].Name = 0;
    memset(&pvs1Shader[29].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvs1Shader[30].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[30].pMacros[0].Name = "VS_2_0";
    pvs1Shader[30].pMacros[0].Definition = 0;
    pvs1Shader[30].pMacros[1].Name = "FIT_TO_SLOPE";
    pvs1Shader[30].pMacros[1].Definition = "";
    pvs1Shader[30].pMacros[2].Name = "PROJ_SHADOW";
    pvs1Shader[30].pMacros[2].Definition = "";
    pvs1Shader[30].pMacros[3].Name = 0;
    memset(&pvs1Shader[30].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvs1Shader[31].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[31].pMacros[0].Name = "VS_2_0";
    pvs1Shader[31].pMacros[0].Definition = 0;
    pvs1Shader[31].pMacros[1].Name = "VERTLIT";
    pvs1Shader[31].pMacros[1].Definition = "";
    pvs1Shader[31].pMacros[2].Name = "FIT_TO_SLOPE";
    pvs1Shader[31].pMacros[2].Definition = "";
    pvs1Shader[31].pMacros[3].Name = "PROJ_SHADOW";
    pvs1Shader[31].pMacros[3].Definition = "";
    pvs1Shader[31].pMacros[4].Name = 0;
    memset(&pvs1Shader[31].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    pvs1Shader[32].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[32].pMacros[0].Name = "VS_2_0";
    pvs1Shader[32].pMacros[0].Definition = 0;
    pvs1Shader[32].pMacros[1].Name = "PTLIGHT";
    pvs1Shader[32].pMacros[1].Definition = "";
    pvs1Shader[32].pMacros[2].Name = "PROJ_SHADOW";
    pvs1Shader[32].pMacros[2].Definition = "";
    pvs1Shader[32].pMacros[3].Name = 0;
    memset(&pvs1Shader[32].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvs1Shader[33].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[33].pMacros[0].Name = "VS_2_0";
    pvs1Shader[33].pMacros[0].Definition = 0;
    pvs1Shader[33].pMacros[1].Name = "PTLIGHT";
    pvs1Shader[33].pMacros[1].Definition = "";
    pvs1Shader[33].pMacros[2].Name = "VERTLIT";
    pvs1Shader[33].pMacros[2].Definition = "";
    pvs1Shader[33].pMacros[3].Name = "PROJ_SHADOW";
    pvs1Shader[33].pMacros[3].Definition = "";
    pvs1Shader[33].pMacros[4].Name = 0;
    memset(&pvs1Shader[33].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    pvs1Shader[34].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[34].pMacros[0].Name = "VS_2_0";
    pvs1Shader[34].pMacros[0].Definition = 0;
    pvs1Shader[34].pMacros[1].Name = "PTLIGHT";
    pvs1Shader[34].pMacros[1].Definition = "";
    pvs1Shader[34].pMacros[2].Name = "FIT_TO_SLOPE";
    pvs1Shader[34].pMacros[2].Definition = "";
    pvs1Shader[34].pMacros[3].Name = "PROJ_SHADOW";
    pvs1Shader[34].pMacros[3].Definition = "";
    pvs1Shader[34].pMacros[4].Name = 0;
    memset(&pvs1Shader[34].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    pvs1Shader[35].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[35].pMacros[0].Name = "VS_2_0";
    pvs1Shader[35].pMacros[0].Definition = 0;
    pvs1Shader[35].pMacros[1].Name = "PTLIGHT";
    pvs1Shader[35].pMacros[1].Definition = "";
    pvs1Shader[35].pMacros[2].Name = "VERTLIT";
    pvs1Shader[35].pMacros[2].Definition = "";
    pvs1Shader[35].pMacros[3].Name = "FIT_TO_SLOPE";
    pvs1Shader[35].pMacros[3].Definition = "";
    pvs1Shader[35].pMacros[4].Name = "PROJ_SHADOW";
    pvs1Shader[35].pMacros[4].Definition = "";
    pvs1Shader[35].pMacros[5].Name = 0;
    memset(&pvs1Shader[35].pMacros[5].Definition, 0, BSSHADER_MACRO_TAIL(5, Definition));
    pvs1Shader[36].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[36].pMacros[0].Name = "VS_2_0";
    pvs1Shader[36].pMacros[0].Definition = 0;
    pvs1Shader[36].pMacros[1].Name = "BILLBOARD";
    pvs1Shader[36].pMacros[1].Definition = "";
    pvs1Shader[36].pMacros[2].Name = 0;
    memset(&pvs1Shader[36].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvs1Shader[37].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[37].pMacros[0].Name = "VS_2_0";
    pvs1Shader[37].pMacros[0].Definition = 0;
    pvs1Shader[37].pMacros[1].Name = "BILLBOARD";
    pvs1Shader[37].pMacros[1].Definition = "";
    pvs1Shader[37].pMacros[2].Name = "FIT_TO_SLOPE";
    pvs1Shader[37].pMacros[2].Definition = "";
    pvs1Shader[37].pMacros[3].Name = 0;
    memset(&pvs1Shader[37].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvs1Shader[38].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[38].pMacros[0].Name = "VS_2_0";
    pvs1Shader[38].pMacros[0].Definition = 0;
    pvs1Shader[38].pMacros[1].Name = "BILLBOARD";
    pvs1Shader[38].pMacros[1].Definition = "";
    pvs1Shader[38].pMacros[2].Name = "PTLIGHT";
    pvs1Shader[38].pMacros[2].Definition = "";
    pvs1Shader[38].pMacros[3].Name = 0;
    memset(&pvs1Shader[38].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvs1Shader[39].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[39].pMacros[0].Name = "VS_2_0";
    pvs1Shader[39].pMacros[0].Definition = 0;
    pvs1Shader[39].pMacros[1].Name = "BILLBOARD";
    pvs1Shader[39].pMacros[1].Definition = "";
    pvs1Shader[39].pMacros[2].Name = "PTLIGHT";
    pvs1Shader[39].pMacros[2].Definition = "";
    pvs1Shader[39].pMacros[3].Name = "FIT_TO_SLOPE";
    pvs1Shader[39].pMacros[3].Definition = "";
    pvs1Shader[39].pMacros[4].Name = 0;
    memset(&pvs1Shader[39].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    pvs1Shader[40].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[40].pMacros[0].Name = "VS_2_0";
    pvs1Shader[40].pMacros[0].Definition = 0;
    pvs1Shader[40].pMacros[1].Name = "SHADOWMAP";
    pvs1Shader[40].pMacros[1].Definition = "";
    pvs1Shader[40].pMacros[2].Name = 0;
    memset(&pvs1Shader[40].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvs1Shader[41].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[41].pMacros[0].Name = "VS_2_0";
    pvs1Shader[41].pMacros[0].Definition = 0;
    pvs1Shader[41].pMacros[1].Name = "SHADOWMAP";
    pvs1Shader[41].pMacros[1].Definition = "";
    pvs1Shader[41].pMacros[2].Name = "FIT_TO_SLOPE";
    pvs1Shader[41].pMacros[2].Definition = "";
    pvs1Shader[41].pMacros[3].Name = 0;
    memset(&pvs1Shader[41].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvs1Shader[42].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[42].pMacros[0].Name = "VS_2_0";
    pvs1Shader[42].pMacros[0].Definition = 0;
    pvs1Shader[42].pMacros[1].Name = "SHADOWMAP";
    pvs1Shader[42].pMacros[1].Definition = "";
    pvs1Shader[42].pMacros[2].Name = "BILLBOARD";
    pvs1Shader[42].pMacros[2].Definition = "";
    pvs1Shader[42].pMacros[3].Name = 0;
    memset(&pvs1Shader[42].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvs1Shader[43].pFilename = "tallgrass\\1x\\v\\lowDetail.v.hlsl";
    pvs1Shader[43].pMacros[0].Name = "VS_2_0";
    pvs1Shader[43].pMacros[0].Definition = 0;
    pvs1Shader[43].pMacros[1].Name = "SHADOWMAP";
    pvs1Shader[43].pMacros[1].Definition = "";
    pvs1Shader[43].pMacros[2].Name = "BILLBOARD";
    pvs1Shader[43].pMacros[2].Definition = "";
    pvs1Shader[43].pMacros[3].Name = "FIT_TO_SLOPE";
    pvs1Shader[43].pMacros[3].Definition = "";
    pvs1Shader[43].pMacros[4].Name = 0;
    memset(&pvs1Shader[43].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    pps1Shader
[0].pFilename = "tallgrass\\1x\\p\\highDetail.p.hlsl";
    pps1Shader
[0].pMacros[0].Name = 0;
    memset(&pps1Shader
[0].pMacros[0].Definition, 0, 0x44);
    pps1Shader
[1].pFilename = "tallgrass\\1x\\p\\highDetail_1pt.p.hlsl";
    pps1Shader
[1].pMacros[0].Name = 0;
    memset(&pps1Shader
[1].pMacros[0].Definition, 0, 0x44);
    pps1Shader
[2].pFilename = "tallgrass\\1x\\p\\highDetail.p.hlsl";
    pps1Shader
[2].pMacros[0].Name = "PS_2_0";
    pps1Shader
[2].pMacros[0].Definition = 0;
    pps1Shader
[2].pMacros[1].Name = 0;
    memset(&pps1Shader
[2].pMacros[1].Definition, 0, 0x3c);
    pps1Shader
[3].pFilename = "tallgrass\\1x\\p\\highDetail_1pt.p.hlsl";
    pps1Shader
[3].pMacros[0].Name = "PS_2_0";
    pps1Shader
[3].pMacros[0].Definition = 0;
    pps1Shader
[3].pMacros[1].Name = 0;
    memset(&pps1Shader
[3].pMacros[1].Definition, 0, 0x3c);
    pps1Shader
[4].pFilename = "tallgrass\\1x\\p\\highDetail.p.hlsl";
    pps1Shader
[4].pMacros[0].Name = "PS_2_0";
    pps1Shader
[4].pMacros[0].Definition = 0;
    pps1Shader
[4].pMacros[1].Name = "PROJ_SHADOW";
    pps1Shader
[4].pMacros[1].Definition = "";
    pps1Shader
[4].pMacros[2].Name = 0;
    memset(&pps1Shader
[4].pMacros[2].Definition, 0, 0x34);
    pps1Shader
[5].pFilename = "tallgrass\\1x\\p\\highDetail_1pt.p.hlsl";
    pps1Shader
[5].pMacros[0].Name = "PS_2_0";
    pps1Shader
[5].pMacros[0].Definition = 0;
    pps1Shader
[5].pMacros[1].Name = "PROJ_SHADOW";
    pps1Shader
[5].pMacros[1].Definition = "";
    pps1Shader
[5].pMacros[2].Name = 0;
    memset(&pps1Shader
[5].pMacros[2].Definition, 0, 0x34);
    pps1Shader
[6].pFilename = "tallgrass\\1x\\p\\highDetail.p.hlsl";
    pps1Shader
[6].pMacros[0].Name = "PS_2_0";
    pps1Shader
[6].pMacros[0].Definition = 0;
    pps1Shader
[6].pMacros[1].Name = "SHADOWMAP";
    pps1Shader
[6].pMacros[1].Definition = "";
    pps1Shader
[6].pMacros[2].Name = "DEPTHBIAS";
    pps1Shader
[6].pMacros[2].Definition = "-0.7";
    pps1Shader
[6].pMacros[3].Name = "SAMPLE";
    pps1Shader
[6].pMacros[3].Definition = "1";
    pps1Shader
[6].pMacros[4].Name = "PASSES";
    pps1Shader
[6].pMacros[4].Definition = "1";
    pps1Shader
[6].pMacros[5].Name = 0;
    memset(&pps1Shader
[6].pMacros[5].Definition, 0, 0x1C);
    pps1Shader
[7].pFilename = "tallgrass\\1x\\p\\highDetail.p.hlsl";
    pps1Shader
[7].pMacros[0].Name = "PS_2_0";
    pps1Shader
[7].pMacros[0].Definition = 0;
    pps1Shader
[7].pMacros[1].Name = "SHADOWMAP";
    pps1Shader
[7].pMacros[1].Definition = "";
    pps1Shader
[7].pMacros[2].Name = "DEPTHBIAS";
    pps1Shader
[7].pMacros[2].Definition = "-0.7";
    pps1Shader
[7].pMacros[3].Name = "SAMPLE";
    pps1Shader
[7].pMacros[3].Definition = "4";
    pps1Shader
[7].pMacros[4].Name = "PASSES";
    pps1Shader
[7].pMacros[4].Definition = "1";
    pps1Shader
[7].pMacros[5].Name = 0;
    memset(&pps1Shader
[7].pMacros[5].Definition, 0, 0x1C);
    pps1Shader
[8].pFilename = "tallgrass\\1x\\p\\highDetail.p.hlsl";
    pps1Shader
[8].pMacros[0].Name = "PS_2_0";
    pps1Shader
[8].pMacros[0].Definition = 0;
    pps1Shader
[8].pMacros[1].Name = "SHADOWMAP";
    pps1Shader
[8].pMacros[1].Definition = "";
    pps1Shader
[8].pMacros[2].Name = "DEPTHBIAS";
    pps1Shader
[8].pMacros[2].Definition = "-0.7";
    pps1Shader
[8].pMacros[3].Name = "SAMPLE";
    pps1Shader
[8].pMacros[3].Definition = "4";
    pps1Shader
[8].pMacros[4].Name = "PASSES";
    pps1Shader
[8].pMacros[4].Definition = "2";
    pps1Shader
[8].pMacros[5].Name = 0;
    memset(&pps1Shader
[8].pMacros[5].Definition, 0, 0x1C);
    char ptempFName[0x104];
    char pcacheFName[0x104];
    if (BSShaderManager::eShaderLevel == 1)
    {
        for (SInt32 i = 0; i < 20; ++i)
        {
            BSShader::MakePath(pvs1Shader[i].pFilename, ptempFName);
            sprintf(pcacheFName, "GRASS1%03i.vso", i);
            spVertexShaders[i] = BSShader::CompileVertexShaderHLSL(ptempFName, pvs1Shader[i].pMacros, "vs_1_1", pcacheFName, 0, 0);
        }
        for (SInt32 i = 0; i < 2; ++i)
        {
            BSShader::MakePath(pps1Shader
[i].pFilename, ptempFName);
            sprintf(pcacheFName, "GRASS1%03i.pso", i);
            spPixelShaders[i] = BSShader::CompilePixelShaderHLSL(ptempFName, pps1Shader
[i].pMacros, "ps_1_3", pcacheFName, 0, 0);
        }
    }
    else
    {
        for (SInt32 i = 20; i < 44; ++i)
        {
            BSShader::MakePath(pvs1Shader[i].pFilename, ptempFName);
            sprintf(pcacheFName, "GRASS2%03i.vso", i);
            spVertexShaders[i] = BSShader::CompileVertexShaderHLSL(ptempFName, pvs1Shader[i].pMacros, "vs_2_0", pcacheFName, 0, 0);
        }
        for (SInt32 i = 2; i < 9; ++i)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            if (i >= 6 && BSShaderManager::eShaderLevel < 5)  // 1.0/1.1 read the level directly
#else
            if (i >= 6 && BSShaderManager::GetShaderLevel(0) < 5)
#endif
                continue;
            BSShader::MakePath(pps1Shader
[i].pFilename, ptempFName);
            sprintf(pcacheFName, "GRASS2%03i.pso", i);
            spPixelShaders[i] = BSShader::CompilePixelShaderHLSL(ptempFName, pps1Shader
[i].pMacros, "ps_2_0", pcacheFName, 0, 0);
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E6710 XB1.2.1 0x82703168 PC1.2 0x007F5730 PC1.1 0x0088A980 PC1.0 0x0088C4D0 XB1.0 ?.
UInt32 TallGrassShader::SetupTransformations(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiSkinPartition::Partition* apPartition, NiGeometryData::RendererData* apBuffData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& aWorld, const NiBound& aWorldBound)
{
    m_pkD3DRenderer->SetModelTransform(aWorld, false);
    D3DXMATRIX kInverse;
    D3DXMATRIX kMatrix;
    D3DXVECTOR3 kTransformed;
    SInt32 iMode = g_iShaderMode;
    kMatrix._11 = aWorld.m_fScale * aWorld.m_Rotate.GetEntry(0, 0);
    kMatrix._12 = aWorld.m_Rotate.GetEntry(1, 0) * aWorld.m_fScale;
    kMatrix._13 = aWorld.m_Rotate.GetEntry(2, 0) * aWorld.m_fScale;
    kMatrix._21 = aWorld.m_Rotate.GetEntry(0, 1) * aWorld.m_fScale;
    kMatrix._22 = aWorld.m_Rotate.GetEntry(1, 1) * aWorld.m_fScale;
    kMatrix._23 = aWorld.m_Rotate.GetEntry(2, 1) * aWorld.m_fScale;
    kMatrix._31 = aWorld.m_Rotate.GetEntry(0, 2) * aWorld.m_fScale;
    kMatrix._32 = aWorld.m_Rotate.GetEntry(1, 2) * aWorld.m_fScale;
    kMatrix._33 = aWorld.m_Rotate.GetEntry(2, 2) * aWorld.m_fScale;
    kMatrix._41 = aWorld.m_Translate.x;
    kMatrix._42 = aWorld.m_Translate.y;
    kMatrix._43 = aWorld.m_Translate.z;
    kMatrix._14 = 0.0f;
    kMatrix._24 = 0.0f;
    kMatrix._34 = 0.0f;
    kMatrix._44 = 1.0f;
    D3DXMatrixInverse(&kInverse, 0, &kMatrix);
    D3DXVECTOR3 kUp;
    kUp.x = 0.0f;
    kUp.y = 1.0f;
    kUp.z = 0.0f;
    D3DXVec3TransformNormal(&kTransformed, &kUp, &kInverse);
    D3DXVec3Normalize(&kUp, &kTransformed);
    TallGrassShader::pGroupedVertexConstants[4].r = kUp.x;
    TallGrassShader::pGroupedVertexConstants[4].g = kUp.y;
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetShade();
    int bMatch;
    if (!pProperty)
        bMatch = 0;
    else
        bMatch = pProperty->GetShaderPropertyType() == 4;
    BSShaderProperty* pShade = bMatch ? pProperty : 0;
    if (pShade)
    {
        UInt8 ucSceneIndex = pShade->ulFlags >> 28;
        ShadowSceneNode* pScene = BSShaderManager::GetShadowSceneNode(ucSceneIndex);
        NiLight* pLight = pScene->pSunLight->GetLight();
        if (pLight)
        {
            NiPoint3 ksundir = ((NiDirectionalLight*)pLight)->GetWorldDirection();
            ksundir.Unitize();
            NiColor kcolor = pLight->GetAmbientColor();
            TallGrassShader::pGroupedVertexConstants[6] = NiColorA(kcolor.r, kcolor.g, kcolor.b, 1.0f);
            kcolor = pLight->GetDiffuseColor();
            TallGrassShader::pGroupedVertexConstants[1] = NiColorA(kcolor.r, kcolor.g, kcolor.b, 1.0f);
            TallGrassShader::pGroupedVertexConstants[0] = NiColorA(-ksundir.x, -ksundir.y, -ksundir.z, 1.0f);
        }
        if (iMode == BSSM_GRASS_SIMPLESHADOW)
            UpdateShadowLights(apSkin, aWorld);
        else if (TallGrassShaderProperty::bPointLighting && (UInt16)((BSShaderLightingProperty*)pShade)->GetNumberofActiveNonShadowLights() > 0)
            UpdatePointLights(pShade, &kInverse, aWorld.m_fScale, iMode);
    }
    return NiD3DShader::SetupTransformations(apGeometry, apSkin, apPartition, apBuffData, apState, apEffects, aWorld, aWorldBound);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E6310 XB1.2.1 0x82702BC8 PC1.2 0x007F5330 PC1.1 0x0088A520 PC1.0 0x0088C070 XB1.0 ?.
void TallGrassShader::UpdateShadowLights(const NiSkinInstance* apSkin, const NiTransform& aWorld)
{
    D3DXMATRIXA16 kModel;
    D3DXMATRIXA16 kLight;
    D3DXMATRIXA16 kProduct;
    D3DXMATRIXA16 kTransposed;
    D3DXMatrixIdentity(&kModel);
    D3DXMatrixIdentity(&kTransposed);
    if (apSkin)
        kModel = *(const D3DXMATRIX*)apSkin->GetSkinToWorldWorldToSkinMatrix();
    else
        NiD3DUtility::GetD3DFromNi(kModel, aWorld.m_Rotate, aWorld.m_Translate, aWorld.m_fScale);
    kModel._41 = NiRenderer::PosAdjust[0] + kModel._41;
    kModel._42 = NiRenderer::PosAdjust[1] + kModel._42;
    kModel._43 = NiRenderer::PosAdjust[2] + kModel._43;
    kLight = *(const D3DXMATRIX*)BSShaderManager::pCurrentRenderPass->ppSceneLights[0]->kViewProjection;
    D3DXMatrixMultiply(&kProduct, &kModel, &kLight);
    kTransposed = kProduct;
    D3DXMatrixTranspose(&kTransposed, &kTransposed);
    const float* pSrc = &kTransposed._11;
    *TallGrassShader::pGroupedVertexConstants = NiColorA(pSrc[0], pSrc[1], pSrc[2], pSrc[3]);
    TallGrassShader::pGroupedVertexConstants[1] = NiColorA(pSrc[4], pSrc[5], pSrc[6], pSrc[7]);
    TallGrassShader::pGroupedVertexConstants[3] = NiColorA(pSrc[8], pSrc[9], pSrc[10], pSrc[11]);
    TallGrassShader::pGroupedVertexConstants[6] = NiColorA(pSrc[12], pSrc[13], pSrc[14], pSrc[15]);
    NiLight* plight = ((ShadowSceneLight*)(UInt8*)BSShaderManager::pCurrentRenderPass->ppSceneLights[0])->GetLight();
    NiColor kColor = plight->GetDiffuseColor();
    NiPoint3 kposition = plight->GetWorldTranslate();
    NiColor kRadius = plight->GetSpecularColor(); // radius in the specular slot
    *(NiColorA*)pfPointLightColor = NiColorA(kColor.r, kColor.g, kColor.b, 1.0f);
    *(NiColorA*)pfPointLightData = NiColorA(kposition.x, kposition.y, kposition.z, kRadius.r);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E61C0 XB1.2.1 0x82702A48 PC1.2 0x007F51E0 PC1.1 0x0088A420 PC1.0 0x0088BF70 XB1.0 ?.
void TallGrassShader::UpdatePointLights(void* apTGSProp, const D3DXMATRIX* d3dInvWorld, float afWorldScale, SInt32 apPass)
{
    ShadowSceneLight* psslight = ((BSShaderLightingProperty*)apTGSProp)->GetFirstActiveNonShadowLight();
    NiLight* plight = psslight->GetLight();
    NiColor plightcolor = plight->GetDiffuseColor();
    NiColorA kColorA(plightcolor.r, plightcolor.g, plightcolor.b, 1.0f);
    *(NiColorA*)pfPointLightColor = kColorA;
    NiPoint3 lightPosition = plight->GetWorldTranslate();
    D3DXVECTOR3 kPosition(lightPosition.x, lightPosition.y, lightPosition.z);
    D3DXVECTOR3 kTransformed;
    D3DXVec3TransformCoord(&kTransformed, &kPosition, d3dInvWorld);
    float fRadius = plight->GetSpecularColor().r;
    if (apPass != BSSM_GRASS_SIMPLESHADOW)
        fRadius = fRadius / afWorldScale;
    TallGrassShader::pGroupedVertexConstants[3].r = kTransformed.x;
    TallGrassShader::pGroupedVertexConstants[3].g = kTransformed.y;
    TallGrassShader::pGroupedVertexConstants[3].b = kTransformed.z;
    TallGrassShader::pGroupedVertexConstants[3].a = fRadius;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E6A90 XB1.2.1 0x82703568 PC1.2 0x007F5AB0 PC1.1 0x0088ACD0 PC1.0 0x0088C820 XB1.0 ?.
void TallGrassShader::SetupConstants(NiGeometry* apGeometry, TallGrassShaderProperty* apTgsProp)
{
    TallGrassGroup* pGroup = apTgsProp->pGroup;
    UInt32 uiCount = pGroup->iMaxInstanceCount;
    memcpy(pGrassInstanceData, pGroup->pInstanceData, uiCount << 4);
    UInt16 usActive = pGroup->iInstanceCount;
    NiTriBasedGeomData* pModel = (NiTriBasedGeomData*)((NiGeometry*)(NiAVObject*)pGroup->spGrassGeometry)->GetModelData();
    UInt16 usArg;
    if ((UInt32)usActive == uiCount)
        usArg = pModel->GetTriangleCount();
    else
        usArg = pGroup->spCachedGeometry->usInstanceTriCount * usActive;
    pModel->SetActiveTriangleCount(usArg);
    if (pGrassInstanceDataEntry)
        pGrassInstanceDataEntry->m_uiRegisterCount = pGroup->iInstanceCount;
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E8BB0 XB1.2.1 0x82702788 PC1.2 0x007F7DD0 PC1.1 0x0088CF00 PC1.0 0x0088EA50 XB1.0 ?.
TallGrassShader::TallGrassShader(NiD3DShaderDeclaration* apShaderDecl)
{
    for (int i = 0; i < 4; ++i)
        pfPointLightColor[i] = 0.0f;
    for (int i = 0; i < 4; ++i)
        pfPointLightData[i] = 0.0f;
    for (int i = 0; i < 4; ++i)
        pfAlphaTestRef[i] = 0.0f;
    for (int i = 0; i < 40; ++i)
        spVertexShaders[i] = 0;
    for (int i = 0; i < 2; ++i)
        spPixelShaders[i] = 0;
    m_spShaderDecl = apShaderDecl;
    fWindTimer = 0.0f;
    TallGrassShader::pGroupedVertexConstants[6] = NiColorA::BLACK;
    if (BSShaderManager::eShaderLevel >= 2)
        iInstanceDataCount = 0xE4;
    else
        iInstanceDataCount = 0x50;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pGrassInstanceData = NiAlloc(D3DXVECTOR4, iInstanceDataCount);
#else
    pGrassInstanceData = new D3DXVECTOR4[iInstanceDataCount];
#endif
    pGrassInstanceDataEntry = 0;
}

// GLOBAL PC1.2.1 0x00B43074 XB1.2.1 ? PC1.2 0x00B9EBB4 PC1.1 0x00B69021 PC1.0 0x00B4F369 XB1.0 ?. Name src: inferred
extern bool g_bHDRPassSelect;

// A constant in .rdata (1.2 too).
// GLOBAL PC1.2.1 0x00A8C690 XB1.2.1 0x820BD96C PC1.2 0x00A87640 PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern const float g_fDistantLODNoFog;

// Truncated shadow distance of the grass pass.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007E5D00 XB1.2.1 ? PC1.2 0x007F4D20 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 GetShadowDistance()
{
    return (UInt32)ShadowLightShader::ShadowProjTransform.w;
}

// Selects and configures the grass pass for the current geometry.
// GLOBAL PC1.2.1 0x00B2D860 XB1.2.1 ? PC1.2 0x00B28710 PC1.1 0x00AE7B3C PC1.0 0x00AD252C XB1.0 ?. Name src: inferred
float g_fCanopyShadowGrassMult = 1.0f;

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E8E10 XB1.2.1 0x82704318 PC1.2 0x007F8030 PC1.1 0x0088D130 PC1.0 0x0088EC80 XB1.0 ?.
UInt32 TallGrassShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apBuffData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& aWorld, const NiBound& aWorldBound)
{
    ResetPasses();
    BSShaderProperty* pShaderProp = (BSShaderProperty*)apState->GetShade();
    int iTallGrass;
    if (!pShaderProp)
        iTallGrass = 0;
    else
        iTallGrass = pShaderProp->GetShaderPropertyType() == 4;
    BSShaderProperty* pProperty = iTallGrass ? pShaderProp : 0;
    if (!pProperty)
        return 0;
    if (BSShaderManager::bLiteBrite)
    {
        NiColorA kOne;
        kOne.r = 1.0f;
        kOne.g = 1.0f;
        kOne.b = 1.0f;
        kOne.a = 1.0f;
        SetLightColorSlot(0, kOne);
    }
    TallGrassShader::pGroupedVertexConstants[5] = *(NiColorA*)g_afTallGrassFogSource;
    if (apState->GetAlpha())
    {
        float fAlphaRef = apState->GetAlpha()->GetTestRef();
        float fAlpha = fAlphaRef / 255.0;
        *(NiColorA*)pfAlphaTestRef = NiColorA(fAlpha, 0.0f, 0.0f, 0.0f);
    }
    else
    {
        *(NiColorA*)pfAlphaTestRef = NiColorA::BLACK;
    }
    BSFogProperty* pFog = (BSFogProperty*)apState->GetFog();
    if (pFog)
    {
        float fNear = pFog->Start;
        float fFar = pFog->End;
        float fRange = fFar - fNear;
        NiColorA kParam(fFar, fRange, 0.0f, 0.0f);
        NiColor kColor = pFog->GetFogColor();
        NiColorA kFogColor(kColor.r, kColor.g, kColor.b, 0.0f);
        BSShaderLightingProperty::pShaderLightConstants[26] = kParam;
        BSShaderLightingProperty::pShaderLightConstants[27] = kFogColor;
    }
    else
    {
        BSShaderLightingProperty::pShaderLightConstants[26] = NiColorA(g_fDistantLODNoFog, 0.0f, 0.0f, 0.0f);
        BSShaderLightingProperty::pShaderLightConstants[27] = NiColorA::BLACK;
    }
    TallGrassGroup* pGroup = ((TallGrassShaderProperty*)pProperty)->pGroup;
    float fTime;
    if (BSShaderManager::pTimerFunction)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        fTime = BSShaderManager::pTimerFunction(0);
#else
        fTime = BSShaderManager::pTimerFunction(0, 1);
#endif
    else
        fTime = 1.0f;
    fWindTimer = fTime / 3600.0 * 6.283180236816406 * pGroup->kGrassParam.fWavePeriod;
    if (fWindTimer >= 6.283180236816406)
    {
        fWindTimer = fmodf(fWindTimer, 6.283180236816406f);
    }
    TallGrassShader::pGroupedVertexConstants[4].a = fWindTimer;
    if ((pProperty->ulFlags & 0x800) > 0)
    {
        TallGrassShader::pGroupedVertexConstants[2].r = 1.0f;
        TallGrassShader::pGroupedVertexConstants[2].g = 1.0f;
    }
    else
    {
        TallGrassShader::pGroupedVertexConstants[2].r = 0.0f;
        TallGrassShader::pGroupedVertexConstants[2].g = 0.0f;
    }
    TallGrassShader::pGroupedVertexConstants[2].b = 1.0f;
    NiTexture* pTexture = ((TallGrassShaderProperty*)pProperty)->spBaseTexture; 
    ((TallGrassShaderProperty*)pProperty)->GetClampD3D();

    bool bFlag1B = (pProperty->ulFlags & 0x400) > 0;
    bool bFlag17 = (pProperty->ulFlags & 0x1000) > 0;
    bool bFlag16 = (pProperty->ulFlags & 0x2000) > 0;
    bool bShadow = !g_bHDRPassSelect && g_spCanopyShadowTexture && (BSShaderManager::iEnabledPasses & 0x20) && BSShaderManager::eShaderLevel >= 2 && (UInt32)ShadowLightShader::ShadowProjTransform.w != 0;
    SetupConstants(apGeometry, (TallGrassShaderProperty*)pProperty);
    if (BSShaderManager::bHDR)
        TallGrassShader::pGroupedVertexConstants[7].r = BSShaderManager::fGrassDimmer;
    UInt16 usQuality = 0;
    UInt16 usPixel = 0;
    if (BSShaderManager::eShaderLevel >= 2)
    {
        usQuality = 0x14;
        usPixel = 2;
    }
    NiD3DPassPtr spPass;
    NiPointer<NiD3DTextureStage> kStage;
    ShadowSceneLight** ppLights = BSShaderManager::pCurrentRenderPass->ppSceneLights;
    if (ppLights && (*ppLights)->bCastShadow == 1)
    {
        // Shadow-map pass of a shadow-casting light: projects the light's shadow texture on stage 1.
        spPass = TallGrassShader::spPass[2];
        spPass->SetVertexShader((NiD3DVertexShader*)(bFlag17 ? (bFlag16 ? (NiD3DPixelShader*)spPixelShaders[3] : (NiD3DPixelShader*)spPixelShaders[1]) : (bFlag16 ? (NiD3DPixelShader*)spPixelShaders[2] : (NiD3DPixelShader*)spPixelShaders[0])));
        spPass->SetPixelShader(spPixelShaders[6 + BSShaderManager::iShadowFilter]);
        spPass->SetRenderState(D3DRS_CLIPPLANEENABLE, 0x3F, true);
        float fSlopeBias = -1.0f;
        spPass->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, *(UInt32*)&fSlopeBias, true);
        float fBias = -2.0f / 16777215.0f;
        spPass->SetRenderState(D3DRS_DEPTHBIAS, *(UInt32*)&fBias, true);
        kStage =spPass->GetStage(0);
        kStage->SetTexture((NiTexture*)(pTexture));
        kStage =spPass->GetStage(1);
        kStage->SetTexture((NiTexture*)((*BSShaderManager::pCurrentRenderPass->ppSceneLights)->spDynamicShadowMap->GetTexture()));
    }
    else
    {
        bool bLOD = TallGrassShaderProperty::bPointLighting && (UInt16)((BSShaderLightingProperty*)pProperty)->GetNumberofActiveNonShadowLights() != 0;
        NiD3DPixelShader* pPixel;
        if (!bLOD)
        {
            spPass = TallGrassShader::spPass[0];
            kStage =spPass->GetStage(0);
            kStage->SetTexture((NiTexture*)(pTexture));
            if (bShadow)
            {
                kStage =spPass->GetStage(1);
                kStage->SetTexture((NiTexture*)(g_spCanopyShadowTexture));
                kStage =spPass->GetStage(2);
                kStage->SetTexture((NiTexture*)(g_spCanopyShadowMaskTexture));
            }
            if (bFlag1B)
            {
                if (bFlag17)
                {
                    if (!bShadow)
                        spPass->SetVertexShader(spVertexShaders[usQuality + 3]);
                    else
                        spPass->SetVertexShader(spVertexShaders[usQuality + 11]);
                }
                else
                {
                    if (!bShadow)
                        spPass->SetVertexShader(spVertexShaders[usQuality + 1]);
                    else
                        spPass->SetVertexShader(spVertexShaders[usQuality + 9]);
                }
            }
            else if (bFlag17)
            {
                if (bFlag16)
                    spPass->SetVertexShader(spVertexShaders[usQuality + 17]);
                else
                {
                    if (!bShadow)
                        spPass->SetVertexShader(spVertexShaders[usQuality + 2]);
                    else
                        spPass->SetVertexShader(spVertexShaders[usQuality + 10]);
                }
            }
            else
            {
                if (bFlag16)
                    spPass->SetVertexShader(spVertexShaders[usQuality + 16]);
                else
                {
                    if (!bShadow)
                        spPass->SetVertexShader(spVertexShaders[usQuality + 0]);
                    else
                        spPass->SetVertexShader(spVertexShaders[usQuality + 8]);
                }
            }
            if (bShadow && usPixel)
                pPixel = spPixelShaders[4];
            else
                pPixel = spPixelShaders[usPixel];
        }
        else
        {
            // Distant grass with baked shadows: the LOD texture on stage 1.
            spPass = TallGrassShader::spPass[1];
            kStage =spPass->GetStage(0);
            kStage->SetTexture((NiTexture*)(pTexture));
            if (BSShaderManager::eShaderLevel >= 2)
            {
                kStage =spPass->GetStage(1);
                kStage->SetTexture((NiTexture*)(g_spAttenuationXY));
                if (bShadow)
                {
                    kStage =spPass->GetStage(2);
                    kStage->SetTexture((NiTexture*)(g_spCanopyShadowTexture));
                    kStage =spPass->GetStage(3);
                    kStage->SetTexture((NiTexture*)(g_spCanopyShadowMaskTexture));
                }
            }
            else
            {
                kStage =spPass->GetStage(1);
                kStage->SetTexture((NiTexture*)(g_spAttenuationXY));
                kStage =spPass->GetStage(2);
                kStage->SetTexture((NiTexture*)(g_spAttenuationZ));
            }
            if (bFlag1B)
            {
                if (bFlag17)
                {
                    if (!bShadow)
                        spPass->SetVertexShader(spVertexShaders[usQuality + 7]);
                    else
                        spPass->SetVertexShader(spVertexShaders[usQuality + 15]);
                }
                else
                {
                    if (!bShadow)
                        spPass->SetVertexShader(spVertexShaders[usQuality + 5]);
                    else
                        spPass->SetVertexShader(spVertexShaders[usQuality + 13]);
                }
            }
            else if (bFlag17)
            {
                if (bFlag16)
                    spPass->SetVertexShader(spVertexShaders[usQuality + 19]);
                else
                {
                    if (!bShadow)
                        spPass->SetVertexShader(spVertexShaders[usQuality + 6]);
                    else
                        spPass->SetVertexShader(spVertexShaders[usQuality + 14]);
                }
            }
            else
            {
                if (bFlag16)
                    spPass->SetVertexShader(spVertexShaders[usQuality + 18]);
                else
                {
                    if (!bShadow)
                        spPass->SetVertexShader(spVertexShaders[usQuality + 4]);
                    else
                        spPass->SetVertexShader(spVertexShaders[usQuality + 12]);
                }
            }
            if (bShadow && usPixel)
                pPixel = spPixelShaders[5];
            else
                pPixel = spPixelShaders[1 + usPixel];
        }
        spPass->SetPixelShader(pPixel);
        if (bShadow && usPixel)
        {
            // Canopy shadow projection for the shadowed pixel shaders (grouped constant register 8).
            float fOriginX = ShadowLightShader::ShadowProjData.x;
            float fOriginY = ShadowLightShader::ShadowProjData.y;
            TallGrassShader::pGroupedVertexConstants[8].r = fOriginX;
            TallGrassShader::pGroupedVertexConstants[8].g = fOriginY;
            TallGrassShader::pGroupedVertexConstants[8].b = g_fCanopyShadowGrassMult;
            TallGrassShader::pGroupedVertexConstants[8].a = ShadowLightShader::ShadowProjData.w;
        }
        spPass->SetRenderState(D3DRS_CLIPPLANEENABLE, 0, false);
    }
    if ((UInt16)BSShaderManager::usRenderMode == 4)
    {
        spPass->SetRenderState(D3DRS_STENCILENABLE, 1, false);
        spPass->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS, false);
        spPass->SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_INCR, false);
        spPass->SetRenderState(D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP, false);
        spPass->SetRenderState(D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP, false);
    }
    else
        spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    if (BSShaderManager::eShaderLevel < 2 || !BSShaderManager::bHDR)
        spPass->SetRenderState(D3DRS_ALPHAREF, apState->GetAlpha()->GetTestRef(), false);
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
    return 0;
}

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x007E7F70 XB1.2.1 0x827037C0 PC1.2 0x007F6F90 PC1.1 0x0088C230 PC1.0 0x0088DD80 XB1.0 ?.
void TallGrassShader::PresetStages()
{
    NiPointer<NiD3DTextureStage> spTempD3DTextureStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spTempD3DTextureStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spPass[0]->SetStage(spPass[0]->m_uiCurrentStage, spTempD3DTextureStage);
    spTempD3DTextureStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spTempD3DTextureStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
    spPass[0]->SetStage(spPass[0]->m_uiCurrentStage, spTempD3DTextureStage);
    spTempD3DTextureStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spTempD3DTextureStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
    spPass[0]->SetStage(spPass[0]->m_uiCurrentStage, spTempD3DTextureStage);
    spPass[0]->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    if (BSShaderManager::eShaderLevel >= 2)
    {
        spPass[0]->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
        spPass[0]->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
        spPass[0]->SetRenderState(D3DRS_ALPHAREF, 10, false);
        if (BSShaderManager::bHDR)
        {
            spPass[0]->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
            spPass[0]->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
            spPass[0]->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    #ifdef XENON
            spPass[0]->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, 1, false);
    #endif
        }
    }
    else
    {
        spPass[0]->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    }
    spPass[0]->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass[0]->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass[0]->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass[0]->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
    #ifndef XENON
    spPass[0]->SetRenderState(D3DRS_FOGENABLE, 0, false);
    #endif
    spPass[0]->m_spVertexShader = (NiD3DVertexShader*)spVertexShaders[0];
    spPass[0]->m_spPixelShader = (NiD3DPixelShader*)spPixelShaders[0];

    spTempD3DTextureStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spTempD3DTextureStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spPass[1]->SetStage(spPass[1]->m_uiCurrentStage, spTempD3DTextureStage);
    if (BSShaderManager::eShaderLevel >= 2)
    {
        spTempD3DTextureStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spTempD3DTextureStage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spPass[1]->SetStage(spPass[1]->m_uiCurrentStage, spTempD3DTextureStage);
        spTempD3DTextureStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spTempD3DTextureStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass[1]->SetStage(spPass[1]->m_uiCurrentStage, spTempD3DTextureStage);
        spTempD3DTextureStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spTempD3DTextureStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass[1]->SetStage(spPass[1]->m_uiCurrentStage, spTempD3DTextureStage);
    }
    else
    {
        spTempD3DTextureStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spTempD3DTextureStage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spPass[1]->SetStage(spPass[1]->m_uiCurrentStage, spTempD3DTextureStage);
        spTempD3DTextureStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spTempD3DTextureStage, 2, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spPass[1]->SetStage(spPass[1]->m_uiCurrentStage, spTempD3DTextureStage);
    }
    spPass[1]->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    if (BSShaderManager::eShaderLevel >= 2)
    {
        spPass[1]->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
        spPass[1]->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
        spPass[1]->SetRenderState(D3DRS_ALPHAREF, 10, false);
        if (BSShaderManager::bHDR)
        {
            spPass[1]->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
            spPass[1]->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
            spPass[1]->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    #ifdef XENON
            spPass[1]->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, 1, false);
    #endif
        }
    }
    else
    {
        spPass[1]->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    }
    spPass[1]->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass[1]->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass[1]->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass[1]->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
    #ifndef XENON
    spPass[1]->SetRenderState(D3DRS_FOGENABLE, 0, false);
    #endif
    spPass[1]->m_spVertexShader = (NiD3DVertexShader*)spVertexShaders[4];
    spPass[1]->m_spPixelShader = (NiD3DPixelShader*)spPixelShaders[1];

    if (BSShaderManager::eShaderLevel >= 2)
    {
        spTempD3DTextureStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spTempD3DTextureStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spPass[2]->SetStage(spPass[2]->m_uiCurrentStage, spTempD3DTextureStage);
        spTempD3DTextureStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spTempD3DTextureStage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spPass[2]->SetStage(spPass[2]->m_uiCurrentStage, spTempD3DTextureStage);
        spPass[2]->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
        spPass[2]->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
        spPass[2]->SetRenderState(D3DRS_ALPHAREF, 10, false);
        spPass[2]->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
        spPass[2]->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
        spPass[2]->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
        spPass[2]->SetRenderState(D3DRS_ZENABLE, 1, false);
        spPass[2]->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
        spPass[2]->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
        spPass[2]->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
#ifdef XENON
        spPass[2]->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, 1, false);
#else
        spPass[2]->SetRenderState(D3DRS_FOGENABLE, 0, false);
#endif
        spPass[2]->SetVertexShader((NiD3DVertexShader*)(NiD3DPixelShader*)spPixelShaders[0]);
        spPass[2]->SetPixelShader((NiD3DPixelShader*)spPixelShaders[6]);
    }
}

// FUNCTION PC1.2.1 0x007E5D30 XB1.2.1 ? PC1.2 0x007F4D50 PC1.1 0x00889F70 PC1.0 0x0088BAC0 XB1.0 ?.
TallGrassShader::~TallGrassShader()
{
    for (UInt32 i = 0; i < 20; ++i)
        spVertexShaders[i] = 0;
    for (UInt32 i = 0; i < 2; ++i)
        spPixelShaders[i] = 0;
    pGrassInstanceDataEntry = 0;
    delete pGrassInstanceData;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007E9840 XB1.2.1 0x827035F0 PC1.2 0x007F8A60 PC1.1 0x0088DB60 PC1.0 0x0088F6B0 XB1.0 ?.
BSShaderManager::SDInfo* TallGrassShader::CreateShader()
{
    TallGrassShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 5, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 3, 3, 2, 0);
    pPair->spShaderDecl->SetEntry(2, 5, 4, 3, 0);
    pPair->spShaderDecl->SetEntry(3, 7, 5, 1, 0);
    pPair->spShaderDecl->SetEntry(0, 4, 6, 0x80000000, 0, 5, 1, 0);
    NiObject* pDecl = (NiObject*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
    {
        bool bKind = pDecl->IsKindOf(&NiObject::ms_RTTI);
        pDecl = bKind ? pDecl : 0;
    }
    pshader = new TallGrassShader((NiD3DShaderDeclaration*)pDecl);
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pPair->spShader = pshader;
    ((TallGrassShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// INIT PC1.2.1 0x00A11680 XB1.2.1 ? PC1.2 0x00A04C50 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46070 XB1.2.1 ? PC1.2 0x00BA1BF0 PC1.1 0x00B6C058 PC1.0 0x00B52978 XB1.0 ?. Name src: FNV PDB
NiColorA TallGrassShader::pGroupedVertexConstants[9];

// INIT PC1.2.1 0x00A11760 XB1.2.1 ? PC1.2 0x00A04D30 PC1.1 0x009EE590 PC1.0 0x009DCE30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46498 XB1.2.1 0x82A8A910 PC1.2 0x00BA2018 PC1.1 0x00B6C248 PC1.0 0x00B52290 XB1.0 ?. Name src: FNV PDB
NiColorA BSShaderLightingProperty::pShaderLightConstants[35];

// INIT PC1.2.1 0x00A11790 XB1.2.1 ? PC1.2 0x00A04D60 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46218 XB1.2.1 ? PC1.2 0x00BA1D98 PC1.1 0x00B6D188 PC1.0 0x00B53500 XB1.0 ?. Name src: inferred
NiColorA g_akDecalFade[8];

// INIT PC1.2.1 0x00A11860 XB1.2.1 ? PC1.2 0x00A04E30 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46198 XB1.2.1 ? PC1.2 0x00BA1D18 PC1.1 0x00B6C1A0 PC1.0 0x00B521E8 XB1.0 ?. Name src: inferred
NiColorA g_afDecalOffset[8];
