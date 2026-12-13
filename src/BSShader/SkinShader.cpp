// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/skinshader.cpp).
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/SkinShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Oblivion/BSFogProperty.h"
#include "BSShader/GethitShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ParallaxShader.h"
#include "BSShader/SpeedTreeBranchShader.h"

// FUNCTION PC1.2.1 0x0080AE70 XB1.2.1 0x82724D18 PC1.2 0x0081A3C0 PC1.1 0x008A8C60 PC1.0 0x008A8110 XB1.0 ?.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080AE90 XB1.2.1 0x82724928 PC1.2 0x0081A3E0 PC1.1 0x008A8C80 PC1.0 0x008A8130 XB1.0 ?.
BSShaderManager::SDInfo* SkinShader::CreateShader()
{
    SkinShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 6, 1);
    NiDX9ShaderDeclaration* pSecond = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 8, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 3, 3, 2, 0);
    pPair->spShaderDecl->SetEntry(2, 5, 4, 3, 0);
    pPair->spShaderDecl->SetEntry(3, 7, 5, 1, 0);
    pPair->spShaderDecl->SetEntry(0, 4, 0xe, 0x80000000, 2, 6, 0, 0);
    pPair->spShaderDecl->SetEntry(0, 5, 0xf, 0x80000001, 2, 7, 0, 0);
    pSecond->SetEntry(0, 0, 0, 2, 0);
    pSecond->SetEntry(1, 1, 1, 3, 0);
    pSecond->SetEntry(2, 2, 2, 4, 0);
    pSecond->SetEntry(3, 3, 3, 2, 0);
    pSecond->SetEntry(4, 5, 4, 3, 0);
    pSecond->SetEntry(5, 7, 5, 1, 0);
    pSecond->SetEntry(0, 6, 0xe, 0x80000000, 2, 6, 0, 0);
    pSecond->SetEntry(0, 7, 0xf, 0x80000001, 2, 7, 0, 0);
    NiObject* pDecl = (NiObject*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
    {
        bool bKind = pDecl->IsKindOf(&NiObject::ms_RTTI);
        pDecl = bKind ? pDecl : 0;
    }
    bool bKindSecond = ((NiObject*)pSecond)->IsKindOf(&NiObject::ms_RTTI);
    NiObject* pDeclSecond = bKindSecond ? (NiObject*)pSecond : 0;
    pshader = new SkinShader((NiD3DShaderDeclaration*)pDecl, (NiRefObject*)pDeclSecond);
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pshader->PreparePasses();
    pshader->CreateConstantMaps();
    pPair->spShader = pshader;
    ((SkinShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// INIT PC1.2.1 0x00A11E70 XB1.2.1 ? PC1.2 0x00A05440 PC1.1 0x009EEA70 PC1.0 0x009DD420 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47768 XB1.2.1 0x82A8BCD0 PC1.2 0x00BA32E8 PC1.1 0x00B6D690 PC1.0 0x00B53A08 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(SkinShader, ShadowLightShader);

// Values handed to the slot 25 setter.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x00808DF0 XB1.2.1 ? PC1.2 0x0081A000 PC1.1 0x008A88D0 PC1.0 0x008A7D80 XB1.0 ?.
void SkinShader::CreateConstantMaps()
{
    ShadowLightShader** ppShared = (ShadowLightShader**)&BSShaderManager::GetSDInfo(1)->spShader;
    ShadowLightShader* pslsshader = *ppShared;
    NiPointer<NiD3DShaderConstantMap> ppixelshcmap = pslsshader->m_spPixelConstantMap;
    NiPointer<NiD3DShaderConstantMap> pvertexshcmap = pslsshader->m_spVertexConstantMap;
    m_spVertexConstantMap = pvertexshcmap;
    m_spPixelConstantMap = ppixelshcmap;
    spTexEffectPConstantMap = pslsshader->spTexEffectPConstantMap;
    spTexEffectVConstantMap = pslsshader->spTexEffectVConstantMap;
    spDefaultPixelConstantMap = pslsshader->spDefaultPixelConstantMap;
    spDefaultVertexConstantMap = pslsshader->spDefaultVertexConstantMap;
}

// SkinShader repeats ShadowLightShader's override: 1.0/1.1 keep both copies (own vtable slot), 1.2 folds them.
// FUNCTION PC1.2.1 0x0080B190 XB1.2.1 0x82724D68 PC1.2 F0x007E0D00 PC1.1 0x008A8F40 PC1.0 0x008A83F0 XB1.0 ?.
bool SkinShader::SetupGeometry(NiGeometry* apGeometry)
{
    BSShaderProperty* pProperty = (BSShaderProperty*)apGeometry->GetProperty(NiProperty::SHADE);
    if (!pProperty || (SInt32)pProperty->GetShaderPropertyType() < 5 || (SInt32)pProperty->GetShaderPropertyType() > 10)
    {
        if (pProperty)
        {
            apGeometry->RemoveProperty(4);
        }
        BSShaderPPLightingProperty* pNew = new BSShaderPPLightingProperty;
        apGeometry->AttachProperty(pNew);
        if (!pNew->SetupGeometry(apGeometry))
        {
            apGeometry->DetachProperty(pNew);
            apGeometry->m_spShader = 0;
            return false;
        }
        if (!pNew->GetNormalTexture(0))
            return false;
    }
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080AD10 XB1.2.1 0x827235F0 PC1.2 0x0081A260 PC1.1 0x008A8B10 PC1.0 0x008A7FC0 XB1.0 ?.
void SkinShader::ClearPassStages()
{
    for (SInt32 i = 0; i < 20; i++)
        ClearPass(g_aspSkinPasses[i]);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00809890 XB1.2.1 0x82722D58 PC1.2 0x00818B80 PC1.1 0x008A7390 PC1.0 0x008A6840 XB1.0 ?.
void SkinShader::RecreateRendererData()
{
    NiPointer<NiD3DVertexShader>* ppVertexShader = apkVertexShaders;
    UInt32 iCount = 0x14;
    do { if (*ppVertexShader) (*ppVertexShader)->RecreateRendererData(); ++ppVertexShader; } while (--iCount);
    NiPointer<NiD3DPixelShader>* ppPixelShader = apkPixelShaders;
    iCount = 0x0A;
    do { if (*ppPixelShader) (*ppPixelShader)->RecreateRendererData(); ++ppPixelShader; } while (--iCount);
    ShadowLightShader::RecreateRendererData();
}

// Shared passes released on reset.
// INIT PC1.2.1 0x00A11E40 XB1.2.1 ? PC1.2 0x00A05410 PC1.1 0x009EEA40 PC1.0 0x009DD3F0 XB1.0 ?.
// DEST PC1.2.1 0x00A279F0 XB1.2.1 ? PC1.2 0x00A27090 PC1.1 0x009FB4B0 PC1.0 0x009E9E40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47718 XB1.2.1 0x82A8BC80 PC1.2 0x00BA3298 PC1.1 0x00B6D698 PC1.0 0x00B53A10 XB1.0 ?. Name src: inferred
NiD3DPassPtr g_aspSkinPasses[20];

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008097D0 XB1.2.1 0x82723908 PC1.2 0x00818AC0 PC1.1 0x008A72E0 PC1.0 0x008A6790 XB1.0 ?.
bool SkinShader::Initialize()
{
    BSShader::Initialize();
    NiPointer<NiD3DVertexShader>* ppVertexShader = (NiPointer<NiD3DVertexShader>*)apkVertexShaders;
    UInt32 uiCount = 0x14;
    do
    {
        *ppVertexShader = 0;
        ++ppVertexShader;
    }
    while (--uiCount);
    NiPointer<NiD3DPixelShader>* ppPixelShader = (NiPointer<NiD3DPixelShader>*)apkPixelShaders;
    uiCount = 0xA;
    do
    {
        *ppPixelShader = 0;
        ++ppPixelShader;
    }
    while (--uiCount);
    for (int i = 0; i < 20; i++)
        g_aspSkinPasses[i] = 0;
    return true;
}

// The original leaves eax untouched on return.
#pragma warning(disable: 4716)
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080A180 XB1.2.1 0x82722DE0 PC1.2 0x00819470 PC1.1 0x008A7D60 PC1.0 0x008A7210 XB1.0 ?.
bool SkinShader::LoadVertexShaders()
{
    BSShader::tshader pvsShader[20];
    pvsShader[0].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    pvsShader[0].pMacros[0].Name = "FACEGENBLEND";
    pvsShader[0].pMacros[0].Definition = "";
    pvsShader[0].pMacros[1].Name = 0;
    memset(&pvsShader[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pvsShader[1].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    pvsShader[1].pMacros[0].Name = "SKIN";
    pvsShader[1].pMacros[0].Definition = "";
    pvsShader[1].pMacros[1].Name = "FACEGENBLEND";
    pvsShader[1].pMacros[1].Definition = "";
    pvsShader[1].pMacros[2].Name = 0;
    memset(&pvsShader[1].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvsShader[2].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    pvsShader[2].pMacros[0].Name = "FACEGENBLEND";
    pvsShader[2].pMacros[0].Definition = "";
    pvsShader[2].pMacros[1].Name = "PROJ_SHADOW";
    pvsShader[2].pMacros[1].Definition = "";
    pvsShader[2].pMacros[2].Name = 0;
    memset(&pvsShader[2].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvsShader[3].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    pvsShader[3].pMacros[0].Name = "SKIN";
    pvsShader[3].pMacros[0].Definition = "";
    pvsShader[3].pMacros[1].Name = "FACEGENBLEND";
    pvsShader[3].pMacros[1].Definition = "";
    pvsShader[3].pMacros[2].Name = "PROJ_SHADOW";
    pvsShader[3].pMacros[2].Definition = "";
    pvsShader[3].pMacros[3].Name = 0;
    memset(&pvsShader[3].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvsShader[4].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    pvsShader[4].pMacros[0].Name = "LIGHTS";
    pvsShader[4].pMacros[0].Definition = "2";
    pvsShader[4].pMacros[1].Name = "FACEGENBLEND";
    pvsShader[4].pMacros[1].Definition = "";
    pvsShader[4].pMacros[2].Name = 0;
    memset(&pvsShader[4].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvsShader[5].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    pvsShader[5].pMacros[0].Name = "SKIN";
    pvsShader[5].pMacros[0].Definition = "";
    pvsShader[5].pMacros[1].Name = "LIGHTS";
    pvsShader[5].pMacros[1].Definition = "2";
    pvsShader[5].pMacros[2].Name = "FACEGENBLEND";
    pvsShader[5].pMacros[2].Definition = "";
    pvsShader[5].pMacros[3].Name = 0;
    memset(&pvsShader[5].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvsShader[6].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    pvsShader[6].pMacros[0].Name = "LIGHTS";
    pvsShader[6].pMacros[0].Definition = "2";
    pvsShader[6].pMacros[1].Name = "FACEGENBLEND";
    pvsShader[6].pMacros[1].Definition = "";
    pvsShader[6].pMacros[2].Name = "PROJ_SHADOW";
    pvsShader[6].pMacros[2].Definition = "";
    pvsShader[6].pMacros[3].Name = 0;
    memset(&pvsShader[6].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvsShader[7].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    pvsShader[7].pMacros[0].Name = "SKIN";
    pvsShader[7].pMacros[0].Definition = "";
    pvsShader[7].pMacros[1].Name = "LIGHTS";
    pvsShader[7].pMacros[1].Definition = "2";
    pvsShader[7].pMacros[2].Name = "FACEGENBLEND";
    pvsShader[7].pMacros[2].Definition = "";
    pvsShader[7].pMacros[3].Name = "PROJ_SHADOW";
    pvsShader[7].pMacros[3].Definition = "";
    pvsShader[7].pMacros[4].Name = 0;
    memset(&pvsShader[7].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    pvsShader[8].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    pvsShader[8].pMacros[0].Name = "LIGHTS";
    pvsShader[8].pMacros[0].Definition = "2";
    pvsShader[8].pMacros[1].Name = "FACEGENBLEND";
    pvsShader[8].pMacros[1].Definition = "";
    pvsShader[8].pMacros[2].Name = 0;
    memset(&pvsShader[8].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvsShader[9].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    pvsShader[9].pMacros[0].Name = "SKIN";
    pvsShader[9].pMacros[0].Definition = "";
    pvsShader[9].pMacros[1].Name = "LIGHTS";
    pvsShader[9].pMacros[1].Definition = "2";
    pvsShader[9].pMacros[2].Name = "FACEGENBLEND";
    pvsShader[9].pMacros[2].Definition = "";
    pvsShader[9].pMacros[3].Name = 0;
    memset(&pvsShader[9].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvsShader[10].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    pvsShader[10].pMacros[0].Name = "LIGHTS";
    pvsShader[10].pMacros[0].Definition = "2";
    pvsShader[10].pMacros[1].Name = "FACEGENBLEND";
    pvsShader[10].pMacros[1].Definition = "";
    pvsShader[10].pMacros[2].Name = "PROJ_SHADOW";
    pvsShader[10].pMacros[2].Definition = "";
    pvsShader[10].pMacros[3].Name = 0;
    memset(&pvsShader[10].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvsShader[11].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    pvsShader[11].pMacros[0].Name = "SKIN";
    pvsShader[11].pMacros[0].Definition = "";
    pvsShader[11].pMacros[1].Name = "LIGHTS";
    pvsShader[11].pMacros[1].Definition = "2";
    pvsShader[11].pMacros[2].Name = "FACEGENBLEND";
    pvsShader[11].pMacros[2].Definition = "";
    pvsShader[11].pMacros[3].Name = "PROJ_SHADOW";
    pvsShader[11].pMacros[3].Definition = "";
    pvsShader[11].pMacros[4].Name = 0;
    memset(&pvsShader[11].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    pvsShader[12].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    pvsShader[12].pMacros[0].Name = "LIGHTS";
    pvsShader[12].pMacros[0].Definition = "3";
    pvsShader[12].pMacros[1].Name = "FACEGENBLEND";
    pvsShader[12].pMacros[1].Definition = "";
    pvsShader[12].pMacros[2].Name = 0;
    memset(&pvsShader[12].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvsShader[13].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    pvsShader[13].pMacros[0].Name = "SKIN";
    pvsShader[13].pMacros[0].Definition = "";
    pvsShader[13].pMacros[1].Name = "LIGHTS";
    pvsShader[13].pMacros[1].Definition = "3";
    pvsShader[13].pMacros[2].Name = "FACEGENBLEND";
    pvsShader[13].pMacros[2].Definition = "";
    pvsShader[13].pMacros[3].Name = 0;
    memset(&pvsShader[13].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvsShader[14].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    pvsShader[14].pMacros[0].Name = "LIGHTS";
    pvsShader[14].pMacros[0].Definition = "3";
    pvsShader[14].pMacros[1].Name = "FACEGENBLEND";
    pvsShader[14].pMacros[1].Definition = "";
    pvsShader[14].pMacros[2].Name = "PROJ_SHADOW";
    pvsShader[14].pMacros[2].Definition = "";
    pvsShader[14].pMacros[3].Name = 0;
    memset(&pvsShader[14].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvsShader[15].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    pvsShader[15].pMacros[0].Name = "SKIN";
    pvsShader[15].pMacros[0].Definition = "";
    pvsShader[15].pMacros[1].Name = "LIGHTS";
    pvsShader[15].pMacros[1].Definition = "3";
    pvsShader[15].pMacros[2].Name = "FACEGENBLEND";
    pvsShader[15].pMacros[2].Definition = "";
    pvsShader[15].pMacros[3].Name = "PROJ_SHADOW";
    pvsShader[15].pMacros[3].Definition = "";
    pvsShader[15].pMacros[4].Name = 0;
    memset(&pvsShader[15].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    pvsShader[16].pFilename = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    pvsShader[16].pMacros[0].Name = "LIGHTS";
    pvsShader[16].pMacros[0].Definition = "2";
    pvsShader[16].pMacros[1].Name = "FACEGENBLEND";
    pvsShader[16].pMacros[1].Definition = "";
    pvsShader[16].pMacros[2].Name = 0;
    memset(&pvsShader[16].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvsShader[17].pFilename = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    pvsShader[17].pMacros[0].Name = "LIGHTS";
    pvsShader[17].pMacros[0].Definition = "2";
    pvsShader[17].pMacros[1].Name = "SKIN";
    pvsShader[17].pMacros[1].Definition = "";
    pvsShader[17].pMacros[2].Name = "FACEGENBLEND";
    pvsShader[17].pMacros[2].Definition = "";
    pvsShader[17].pMacros[3].Name = 0;
    memset(&pvsShader[17].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    pvsShader[18].pFilename = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    pvsShader[18].pMacros[0].Name = "LIGHTS";
    pvsShader[18].pMacros[0].Definition = "3";
    pvsShader[18].pMacros[1].Name = "FACEGENBLEND";
    pvsShader[18].pMacros[1].Definition = "";
    pvsShader[18].pMacros[2].Name = 0;
    memset(&pvsShader[18].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pvsShader[19].pFilename = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    pvsShader[19].pMacros[0].Name = "LIGHTS";
    pvsShader[19].pMacros[0].Definition = "3";
    pvsShader[19].pMacros[1].Name = "SKIN";
    pvsShader[19].pMacros[1].Definition = "";
    pvsShader[19].pMacros[2].Name = "FACEGENBLEND";
    pvsShader[19].pMacros[2].Definition = "";
    pvsShader[19].pMacros[3].Name = 0;
    memset(&pvsShader[19].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    char ptempFName[0x104];
    char pcacheFName
[0x104];
    if (BSShaderManager::eShaderLevel >= 2)
    {
        for (SInt32 i = 0; i < 0x14; ++i)
        {
            BSShader::MakePath(pvsShader[i].pFilename, ptempFName);
            sprintf(pcacheFName
, "SKIN2%03i.vso", i);
            apkVertexShaders[i] = BSShader::CompileVertexShaderHLSL(ptempFName, pvsShader[i].pMacros, "vs_2_0", pcacheFName
, 0, 0);
        }
    }
#ifdef VIBLIVION
    return true;   // retail falls off the end; callers ignore the result
#endif
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0080A940 XB1.2.1 0x82723318 PC1.2 0x00819C30 PC1.1 0x008A8540 PC1.0 0x008A79F0 XB1.0 ?.
void SkinShader::LoadPixelShaders()
{
    BSShader::tshader ppsShader[10];
    ppsShader[0].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    ppsShader[0].pMacros[0].Name = "FACEGENBLEND";
    ppsShader[0].pMacros[0].Definition = "";
    ppsShader[0].pMacros[1].Name = 0;
    memset(&ppsShader[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    ppsShader[1].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    ppsShader[1].pMacros[0].Name = "FACEGENBLEND";
    ppsShader[1].pMacros[0].Definition = "";
    ppsShader[1].pMacros[1].Name = "PROJ_SHADOW";
    ppsShader[1].pMacros[1].Definition = "";
    ppsShader[1].pMacros[2].Name = 0;
    memset(&ppsShader[1].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    ppsShader[2].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    ppsShader[2].pMacros[0].Name = "LIGHTS";
    ppsShader[2].pMacros[0].Definition = "2";
    ppsShader[2].pMacros[1].Name = "FACEGENBLEND";
    ppsShader[2].pMacros[1].Definition = "";
    ppsShader[2].pMacros[2].Name = 0;
    memset(&ppsShader[2].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    ppsShader[3].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    ppsShader[3].pMacros[0].Name = "LIGHTS";
    ppsShader[3].pMacros[0].Definition = "2";
    ppsShader[3].pMacros[1].Name = "FACEGENBLEND";
    ppsShader[3].pMacros[1].Definition = "";
    ppsShader[3].pMacros[2].Name = "PROJ_SHADOW";
    ppsShader[3].pMacros[2].Definition = "";
    ppsShader[3].pMacros[3].Name = 0;
    memset(&ppsShader[3].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    ppsShader[4].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    ppsShader[4].pMacros[0].Name = "LIGHTS";
    ppsShader[4].pMacros[0].Definition = "2";
    ppsShader[4].pMacros[1].Name = "FACEGENBLEND";
    ppsShader[4].pMacros[1].Definition = "";
    ppsShader[4].pMacros[2].Name = 0;
    memset(&ppsShader[4].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    ppsShader[5].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    ppsShader[5].pMacros[0].Name = "LIGHTS";
    ppsShader[5].pMacros[0].Definition = "2";
    ppsShader[5].pMacros[1].Name = "FACEGENBLEND";
    ppsShader[5].pMacros[1].Definition = "";
    ppsShader[5].pMacros[2].Name = "PROJ_SHADOW";
    ppsShader[5].pMacros[2].Definition = "";
    ppsShader[5].pMacros[3].Name = 0;
    memset(&ppsShader[5].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    ppsShader[6].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    ppsShader[6].pMacros[0].Name = "LIGHTS";
    ppsShader[6].pMacros[0].Definition = "3";
    ppsShader[6].pMacros[1].Name = "FACEGENBLEND";
    ppsShader[6].pMacros[1].Definition = "";
    ppsShader[6].pMacros[2].Name = 0;
    memset(&ppsShader[6].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    ppsShader[7].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    ppsShader[7].pMacros[0].Name = "LIGHTS";
    ppsShader[7].pMacros[0].Definition = "3";
    ppsShader[7].pMacros[1].Name = "FACEGENBLEND";
    ppsShader[7].pMacros[1].Definition = "";
    ppsShader[7].pMacros[2].Name = "PROJ_SHADOW";
    ppsShader[7].pMacros[2].Definition = "";
    ppsShader[7].pMacros[3].Name = 0;
    memset(&ppsShader[7].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    ppsShader[8].pFilename = "lighting\\2x\\p\\DiffusePt.p.hlsl";
    ppsShader[8].pMacros[0].Name = "LIGHTS";
    ppsShader[8].pMacros[0].Definition = "2";
    ppsShader[8].pMacros[1].Name = "FACEGENBLEND";
    ppsShader[8].pMacros[1].Definition = "";
    ppsShader[8].pMacros[2].Name = 0;
    memset(&ppsShader[8].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    ppsShader[9].pFilename = "lighting\\2x\\p\\DiffusePt.p.hlsl";
    ppsShader[9].pMacros[0].Name = "LIGHTS";
    ppsShader[9].pMacros[0].Definition = "3";
    ppsShader[9].pMacros[1].Name = "FACEGENBLEND";
    ppsShader[9].pMacros[1].Definition = "";
    ppsShader[9].pMacros[2].Name = 0;
    memset(&ppsShader[9].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    if ((SInt32)BSShaderManager::eShaderLevel >= 2)
    {
        for (SInt32 i = 0; i < 10; ++i)
        {
            char ptempFName[0x104];
            char pcacheFName
[0x104];
            BSShader::MakePath(ppsShader[i].pFilename, ptempFName);
            sprintf(pcacheFName
, "SKIN2%03i.pso", i);
            apkPixelShaders[i] = BSShader::CompilePixelShaderHLSL(ptempFName, ppsShader[i].pMacros, "ps_2_0", pcacheFName
, 0, 0);
        }
    }
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0080AD40 XB1.2.1 0x82723640 PC1.2 0x0081A290 PC1.1 0x008A8B40 PC1.0 0x008A7FF0 XB1.0 ?.
SkinShader::SkinShader(NiD3DShaderDeclaration* apShaderDecl, NiRefObject* apSkinnedShaderDecl) : ShadowLightShader(apShaderDecl, apSkinnedShaderDecl, 0, 0)
{
    bFirstPass = false;
    m_spDecl7C = apShaderDecl;
    spSkinnedShaderDecl = apSkinnedShaderDecl;
    ePass = 0xFFFFFFFF;
}

// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008098E0 XB1.2.1 0x82723A48 PC1.2 0x00818BD0 PC1.1 0x008A73E0 PC1.0 0x008A6890 XB1.0 ?.
UInt32 SkinShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    SInt32 iPassType = g_iShaderMode;
    if (iPassType == BSSM_2x_SPECULARPT_S || iPassType == BSSM_2x_SPECULARPT)
        return ShadowLightShader::UpdatePipeline(apGeometry, apSkin, apRendererData, apState, apEffects, arWorld, arWorldBound);
    UInt16 uiPass = 0;
    NiPointer<NiRefObject> spUnused;
    bool bColorSet = false;
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetShade();
    int iLight = pProperty && (SInt32)pProperty->GetShaderPropertyType() >= 1
        && (SInt32)pProperty->GetShaderPropertyType() <= 10;
    BSShaderProperty* pLightProperty = iLight ? pProperty : 0;
    BSShaderProperty* pAlphaProperty = 0;
    if (pLightProperty)
    {
        int iAlpha = pProperty && (SInt32)pProperty->GetShaderPropertyType() >= 5
            && (SInt32)pProperty->GetShaderPropertyType() <= 10;
        pAlphaProperty = iAlpha ? pProperty : 0;
    }
    if (!pProperty)
    {
        if (g_pfnShaderLog)
            g_pfnShaderLog("Attempting to render geometry with a shader, but no shader property", 0);
        return 0;
    }
    bool bSkinned = pProperty->GetFlag(2);
    if (apState->GetAlpha() && ((NiAlphaProperty*)apState->GetAlpha())->GetAlphaBlending())
    {
        float fAlpha = pProperty->GetAlpha();
        NiColorA kColor = BSShaderLightingProperty::pShaderLightConstants[0];
        BSShaderLightingProperty::pShaderLightConstants[0] = NiColorA(kColor.r, kColor.g, kColor.b, fAlpha);
        bColorSet = true;
    }
    else
        pProperty->SetAlpha(1.0f);
#ifndef XENON
    // Pass/light-count debug colouring is not in the Xbox build.
    if (pLightProperty)
    {
        switch ((UInt16)BSShaderManager::usRenderMode)
        {
        case 1:
        {
            UInt16 usCount = ((BSShaderLightingProperty*)pLightProperty)->GetNumberofActiveLights();
            if (usCount > 10)
                usCount = 10;
            SetLightColorSlot(0, g_akBranchColorsB[usCount]);
            SetLightColorSlot(0x19, NiColorA::BLACK);
            break;
        }
        case 2:
        {
            UInt16 usCount = pLightProperty->GetNumberofPasses(apGeometry);
            if (usCount > 0x10)
                usCount = 0x10;
            SetLightColorSlot(0, g_akBranchColorsA[usCount]);
            SetLightColorSlot(0x19, NiColorA::BLACK);
            break;
        }
        }
    }
#endif
    ShadowLightShader* pShared = (ShadowLightShader*)(NiD3DShader*)BSShaderManager::GetSDInfo(1)->spShader;
    if (bSkinned)
        m_spShaderDecl = (NiD3DShaderDeclaration*)(NiRefObject*)pShared->spSkinnedShaderDecl;
    else
        m_spShaderDecl = (NiD3DShaderDeclaration*)pShared->m_spDecl7C;
    switch (iPassType)
    {
        case BSSM_TEXEFFECT_S:
            UpdatePipeline1x_TEXEFFECT_S(apGeometry, apSkin, apState, pAlphaProperty);
            break;
        case BSSM_2x_TEXEFFECT:
            UpdatePipeline2x_TEXEFFECT(apGeometry, apSkin, apState, pAlphaProperty);
            break;
        case BSSM_2x_TEXEFFECT_S:
            UpdatePipeline2x_TEXEFFECT_S(apGeometry, apSkin, apState, pAlphaProperty);
            break;
        case BSSM_TEXEFFECT:
            UpdatePipeline1x_TEXEFFECT(apGeometry, apSkin, apState, pAlphaProperty);
            break;
        case BSSM_AD2_Fg: UpdatePipeline2x_AD2_Fg(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 0; break;
        case BSSM_AD2_SFg: UpdatePipeline2x_AD2_SFg(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 1; break;
        case BSSM_AD3_Fg: UpdatePipeline2x_AD3_Fg(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 4; break;
        case BSSM_AD3_SFg: UpdatePipeline2x_AD3_SFg(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 5; break;
        case BSSM_ADT_Fg: UpdatePipeline2x_ADT_Fg(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 8; break;
        case BSSM_ADT_SFg: UpdatePipeline2x_ADT_SFg(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 9; break;
        case BSSM_ADT2_Fg: UpdatePipeline2x_ADT2_Fg(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 12; break;
        case BSSM_ADT2_SFg: UpdatePipeline2x_ADT2_SFg(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 13; break;
        case BSSM_DIFFUSEPT2_Fg: UpdatePipeline2x_DIFFUSEPT2_Fg(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 16; break;
        case BSSM_DIFFUSEPT2_SFg: UpdatePipeline2x_DIFFUSEPT2_SFg(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 17; break;
        case BSSM_DIFFUSEPT3_Fg: UpdatePipeline2x_DIFFUSEPT3_Fg(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 18; break;
        case BSSM_DIFFUSEPT3_SFg: UpdatePipeline2x_DIFFUSEPT3_SFg(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 19; break;
        case BSSM_AD2_FgShp: UpdatePipeline2x_AD2_FgShp(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 2; break;
        case BSSM_AD2_SFgShp: UpdatePipeline2x_AD2_SFgShp(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 3; break;
        case BSSM_AD3_FgShp: UpdatePipeline2x_AD3_FgShp(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 6; break;
        case BSSM_AD3_SFgShp: UpdatePipeline2x_AD3_SFgShp(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 7; break;
        case BSSM_ADT_FgShp: UpdatePipeline2x_ADT_FgShp(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 10; break;
        case BSSM_ADT_SFgShp: UpdatePipeline2x_ADT_SFgShp(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 11; break;
        case BSSM_ADT2_FgShp: UpdatePipeline2x_ADT2_FgShp(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 14; break;
        case BSSM_ADT2_SFgShp: UpdatePipeline2x_ADT2_SFgShp(apGeometry, apSkin, apState, pAlphaProperty); uiPass = 15; break;
        default:
            return ShadowLightShader::UpdatePipeline(apGeometry, apSkin, apRendererData, apState, apEffects, arWorld, arWorldBound);
    }
    if (iPassType >= 0 && iPassType < BSSM_SHADOWLIGHT_PASS_COUNT)
    {
#ifndef XENON
        g_aspSkinPasses[uiPass]->SetRenderState(D3DRS_FOGENABLE, 0, false);
        // No specular alpha-write or self-illum alpha-only colour masks on Xbox.
        if (iPassType >= BSSM_SPECULARDIR && iPassType <= BSSM_2x_SPECULARPT_Sb)
            g_aspSkinPasses[uiPass]->SetRenderState(D3DRS_COLORWRITEENABLE, 0xF, false);
        else if (iPassType == BSSM_SELFILLUMALPHA || iPassType == BSSM_SELFILLUMALPHA_S || iPassType == BSSM_SELFILLUMALPHABLOCK || iPassType == BSSM_SELFILLUMALPHABLOCK_S)
            g_aspSkinPasses[uiPass]->SetRenderState(D3DRS_COLORWRITEENABLE, 8, false);
        else
#endif
            g_aspSkinPasses[uiPass]->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
    }
    NiD3DPassPtr& pPass = g_aspSkinPasses[uiPass];
    if ((UInt16)BSShaderManager::usRenderMode == 4)
    {
        pPass->SetRenderState(D3DRS_STENCILENABLE, 1, false);
        pPass->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS, false);
        pPass->SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_INCR, false);
        pPass->SetRenderState(D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP, false);
        pPass->SetRenderState(D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP, false);
    }
    else
        pPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    if (iPassType >= BSSM_LIT_PASS_FIRST && iPassType <= BSSM_FOG_S)
    {
        if (GetCurrentAccumulationHint())
        {
            if (!bColorSet)
                pPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
            else
            {
                pPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
                m_pkD3DRenderState->ApplyAlpha((const NiAlphaProperty*)apState->GetAlpha());
            }
            pPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
            pPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
        }
        else
        {
            pPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
            pPass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
            pPass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
        }
    }
    else if (iPassType >= BSSM_AMBIENT_OCCLUSION && iPassType <= BSSM_ADTS2_SGPxShp)
    {
        if (bColorSet)
            pPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
        else
            pPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    }
    if (BSShaderManager::pCurrentRenderPass && !BSShaderManager::pCurrentRenderPass->bFirstPass)
        BSShaderLightingProperty::pShaderLightConstants[31].g = 0.0f;
    return 0;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0087FA20 XB1.2.1 0x82788600 PC1.2 0x0088EE80 PC1.1 0x009273C0 PC1.0 0x00926EF0 XB1.0 ?.
void SkinShader::UpdatePipeline2x_AD2_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[0];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0087FBD0 XB1.2.1 ? PC1.2 0x0088F030 PC1.1 0x00927560 PC1.0 0x00927090 XB1.0 ?.
void SkinShader::UpdatePipeline2x_AD2_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[1];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0087FD80 XB1.2.1 ? PC1.2 0x0088F1E0 PC1.1 0x00927700 PC1.0 0x00927230 XB1.0 ?.
void SkinShader::UpdatePipeline2x_AD2_FgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[2];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0087FFC0 XB1.2.1 ? PC1.2 0x0088F420 PC1.1 0x00927930 PC1.0 0x00927460 XB1.0 ?.
void SkinShader::UpdatePipeline2x_AD2_SFgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[3];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00880200 XB1.2.1 0x82788710 PC1.2 0x0088F660 PC1.1 0x00927B60 PC1.0 0x00927690 XB1.0 ?.
void SkinShader::UpdatePipeline2x_AD3_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[4];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008803B0 XB1.2.1 0x82788AB8 PC1.2 0x0088F810 PC1.1 0x00927D00 PC1.0 0x00927830 XB1.0 ?.
void SkinShader::UpdatePipeline2x_AD3_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[5];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00880560 XB1.2.1 0x82788CE8 PC1.2 0x0088F9C0 PC1.1 0x00927EA0 PC1.0 0x009279D0 XB1.0 ?.
void SkinShader::UpdatePipeline2x_AD3_FgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[6];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008807A0 XB1.2.1 0x82788E30 PC1.2 0x0088FC00 PC1.1 0x009280D0 PC1.0 0x00927C00 XB1.0 ?.
void SkinShader::UpdatePipeline2x_AD3_SFgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[7];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(4);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008809E0 XB1.2.1 0x82788F78 PC1.2 0x0088FE40 PC1.1 0x00928300 PC1.0 0x00927E30 XB1.0 ?.
void SkinShader::UpdatePipeline2x_ADT_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[8];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(2);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(1);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 1);
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00880C00 XB1.2.1 0x827890C8 PC1.2 0x00890060 PC1.1 0x00928510 PC1.0 0x00928040 XB1.0 ?.
void SkinShader::UpdatePipeline2x_ADT_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[9];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(2);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(1);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 1);
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00880E20 XB1.2.1 0x82789218 PC1.2 0x00890280 PC1.1 0x00928720 PC1.0 0x00928250 XB1.0 ?.
void SkinShader::UpdatePipeline2x_ADT_FgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[10];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(2);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(1);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 1);
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008810E0 XB1.2.1 0x82789398 PC1.2 0x00890540 PC1.1 0x009289C0 PC1.0 0x009284F0 XB1.0 ?.
void SkinShader::UpdatePipeline2x_ADT_SFgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[11];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(2);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(1);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 1);
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008813A0 XB1.2.1 0x82789518 PC1.2 0x00890800 PC1.1 0x00928C60 PC1.0 0x00928790 XB1.0 ?.
void SkinShader::UpdatePipeline2x_ADT2_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[12];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(2);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(1);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 1);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00881610 XB1.2.1 0x82789680 PC1.2 0x00890A70 PC1.1 0x00928EB0 PC1.0 0x009289E0 XB1.0 ?.
void SkinShader::UpdatePipeline2x_ADT2_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[13];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(2);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(1);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 1);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00881880 XB1.2.1 0x827897E8 PC1.2 0x00890CE0 PC1.1 0x00929100 PC1.0 0x00928C30 XB1.0 ?.
void SkinShader::UpdatePipeline2x_ADT2_FgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[14];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(2);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(1);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 1);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00881B80 XB1.2.1 0x82789980 PC1.2 0x00890FE0 PC1.1 0x009293F0 PC1.0 0x00928F20 XB1.0 ?.
void SkinShader::UpdatePipeline2x_ADT2_SFgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[15];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pStage = spPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(2);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(1);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 1);
    pStage = spPass->m_kStages.GetAt(5);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    pStage = spPass->m_kStages.GetAt(6);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = spPass->m_kStages.GetAt(7);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00881E80 XB1.2.1 0x82789B18 PC1.2 0x008912E0 PC1.1 0x009296E0 PC1.0 0x00929210 XB1.0 ?.
void SkinShader::UpdatePipeline2x_DIFFUSEPT2_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[16];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00881FD0 XB1.2.1 0x82789C00 PC1.2 0x00891430 PC1.1 0x00929830 PC1.0 0x00929360 XB1.0 ?.
void SkinShader::UpdatePipeline2x_DIFFUSEPT2_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[17];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00882120 XB1.2.1 0x82789CE8 PC1.2 0x00891580 PC1.1 0x00929980 PC1.0 0x009294B0 XB1.0 ?.
void SkinShader::UpdatePipeline2x_DIFFUSEPT3_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[18];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00882270 XB1.2.1 0x82789DD0 PC1.2 0x008916D0 PC1.1 0x00929AD0 PC1.0 0x00929600 XB1.0 ?.
void SkinShader::UpdatePipeline2x_DIFFUSEPT3_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* spPass = g_aspSkinPasses[19];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pStage = spPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    pStage = spPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)g_spAttenuationXY;
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
}

// FUNCTION PC1.2.1 0x00809680 XB1.2.1 0x827236E8 PC1.2 0x00818970 PC1.1 0x008A71A0 PC1.0 0x008A6640 XB1.0 ?.
SkinShader::~SkinShader()
{
    for (UInt32 i = 0; i < 20; ++i)
        apkVertexShaders[i] = 0;
    for (UInt32 i = 0; i < 10; ++i)
        apkPixelShaders[i] = 0;
    for (int i = 0; i < 20; i++)
        g_aspSkinPasses[i] = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x00809660 XB1.2.1 ? PC1.2 F0x00815AE0 PC1.1 F0x008A7180 PC1.0 F0x008A3550 XB1.0 ?.
void SkinShader::ReloadShaders()
{
    LoadShaders();
    PresetPasses();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0073DAA0 XB1.2.1 ? PC1.2 F0x00909940 PC1.1 F0x00418600 PC1.0 0x008A6780 XB1.0 ?.
SInt32 SkinShader::GetShaderType()
{
    return 4;
}
