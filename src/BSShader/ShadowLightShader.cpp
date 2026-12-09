// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/shadowlightshader.cpp).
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
#include "BSShader/HairShaderProperty.h"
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
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSBound.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtility.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAmbientLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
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
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <windows.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/TESScript.h"
#include "Oblivion/Misc/Main.h"

// INIT PC1.2.1 0x00A113E0 XB1.2.1 ? PC1.2 0x00A049B0 PC1.1 0x009EE2F0 PC1.0 0x009DCCA0 XB1.0 ?.
// DEST PC1.2.1 0x00A275B0 XB1.2.1 ? PC1.2 0x00A26C50 PC1.1 0x009FB040 PC1.0 0x009E99D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B45088 XB1.2.1 0x82A897D0 PC1.2 0x00BA0C08 PC1.1 0x00B6B438 PC1.0 0x00B517B8 XB1.0 ?. Name src: FNV PDB
NiPointer<NiD3DPixelShader> ShadowLightShader::pPixelShader[SHADOWLIGHT_PIXEL_SHADER_COUNT];

// INIT PC1.2.1 0x00A11440 XB1.2.1 ? PC1.2 0x00A04A10 PC1.1 0x009EE350 PC1.0 0x009DCD00 XB1.0 ?.
// DEST PC1.2.1 0x00A275F0 XB1.2.1 ? PC1.2 0x00A26C90 PC1.1 0x009FB080 PC1.0 0x009E9A10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B455A0 XB1.2.1 ? PC1.2 0x00BA1120 PC1.1 0x00B6B6F8 PC1.0 0x00B51A78 XB1.0 ?. Name src: FNV PDB
NiD3DPassPtr ShadowLightShader::spPass[BSSM_SHADOWLIGHT_PASS_COUNT];

// INIT PC1.2.1 0x00A11470 XB1.2.1 ? PC1.2 0x00A04A40 PC1.1 0x009EE380 PC1.0 0x009DCD30 XB1.0 ?.
// DEST PC1.2.1 0x00A27610 XB1.2.1 ? PC1.2 0x00A26CB0 PC1.1 0x009FB0A0 PC1.0 0x009E9A30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B45018 XB1.2.1 ? PC1.2 0x00BA0B98 PC1.1 0x00B6B3C8 PC1.0 0x00B51748 XB1.0 ?. Name src: FNV PDB
ShadowLightShader::ConstantMapEntryPtr ShadowLightShader::pVertexConstantMapEntry[27];

// INIT PC1.2.1 0x00A114A0 XB1.2.1 ? PC1.2 0x00A04A70 PC1.1 0x009EE3B0 PC1.0 0x009DCD60 XB1.0 ?.
// DEST PC1.2.1 0x00A27630 XB1.2.1 ? PC1.2 0x00A26CD0 PC1.1 0x009FB0C0 PC1.0 0x009E9A50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B45518 XB1.2.1 ? PC1.2 0x00BA1098 PC1.1 0x00B6B168 PC1.0 0x00B514E8 XB1.0 ?. Name src: FNV PDB
ShadowLightShader::ConstantMapEntryPtr ShadowLightShader::pPixelConstantMapEntry[17];

// INIT PC1.2.1 0x00A114D0 XB1.2.1 ? PC1.2 0x00A04AA0 PC1.1 0x009EE3E0 PC1.0 0x009DCD90 XB1.0 ?.
// DEST PC1.2.1 0x00A27650 XB1.2.1 ? PC1.2 0x00A26CF0 PC1.1 0x009FB0E0 PC1.0 0x009E9A70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B45084 XB1.2.1 ? PC1.2 0x00BA0C04 PC1.1 0x00B6B3B0 PC1.0 0x00B51730 XB1.0 ?. Name src: inferred
NiPointer<NiD3DShaderConstantMapEntry> g_SLEntry_00B45084;

// INIT PC1.2.1 0x00A114E0 XB1.2.1 ? PC1.2 0x00A04AB0 PC1.1 0x009EE3F0 PC1.0 0x009DCDA0 XB1.0 ?.
// DEST PC1.2.1 0x00A27680 XB1.2.1 ? PC1.2 0x00A26D20 PC1.1 0x009FB110 PC1.0 0x009E9AA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B44F8C XB1.2.1 ? PC1.2 0x00BA0B0C PC1.1 0x00B6B3B8 PC1.0 0x00B51738 XB1.0 ?. Name src: inferred
NiPointer<NiD3DShaderConstantMapEntry> g_SLEntry_00B44F8C;

// INIT PC1.2.1 0x00A114F0 XB1.2.1 ? PC1.2 0x00A04AC0 PC1.1 0x009EE400 PC1.0 0x009DCDB0 XB1.0 ?.
// DEST PC1.2.1 0x00A276B0 XB1.2.1 ? PC1.2 0x00A26D50 PC1.1 0x009FB140 PC1.0 0x009E9AD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B44F88 XB1.2.1 ? PC1.2 0x00BA0B08 PC1.1 0x00B6B3B4 PC1.0 0x00B51734 XB1.0 ?. Name src: inferred
NiPointer<NiD3DShaderConstantMapEntry> g_SLEntry_00B44F88;

// INIT PC1.2.1 0x00A11500 XB1.2.1 ? PC1.2 0x00A04AD0 PC1.1 0x009EE410 PC1.0 0x009DCDC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B44F90 XB1.2.1 0x82A8A2E8 PC1.2 0x00BA0B10 PC1.1 0x00B6B3BC PC1.0 0x00B5173C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(ShadowLightShader, NiD3DDefaultShader);

// FUNCTION PC1.2.1 0x007D1EB0 XB1.2.1 0x826EADF8 PC1.2 0x007E0CE0 PC1.1 0x00867090 PC1.0 0x00866E70 XB1.0 ? ShadowLightShader::`scalar deleting destructor'.

// Shared vertex shader programs of the shadow light shaders.
// Shared pixel shader programs of the shadow light shaders.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007C90B0 XB1.2.1 0x826E1358 PC1.2 0x007D7EE0 PC1.1 0x00871530 PC1.0 0x00871320 XB1.0 ?.
void ShadowLightShader::RecreateRendererData()
{
    if (m_spShaderDecl)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        for (UInt32 i = 0; i < 128; ++i)
#else
        for (UInt32 i = 0; i < 129; ++i)
#endif
        {
            if (ShadowLightShader::pVertexShader[i])
                ShadowLightShader::pVertexShader[i]->RecreateRendererData();
        }
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    for (UInt32 i = 0; i < 128; ++i)
#else
    for (UInt32 i = 0; i < SHADOWLIGHT_PIXEL_SHADER_COUNT; ++i)
#endif
    {
        if (ShadowLightShader::pPixelShader[i])
            ShadowLightShader::pPixelShader[i]->RecreateRendererData();
    }
    NiD3DShader::RecreateRendererData();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0080B190 XB1.2.1 ? PC1.2 0x007E0D00 PC1.1 0x0087AA00 PC1.0 0x0087A830 XB1.0 ?.
bool ShadowLightShader::SetupGeometry(NiGeometry* apGeometry)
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

// Shared shader resources released on reset.
// INIT PC1.2.1 0x00A11410 XB1.2.1 ? PC1.2 0x00A049E0 PC1.1 0x009EE320 PC1.0 0x009DCCD0 XB1.0 ?.
// DEST PC1.2.1 0x00A275D0 XB1.2.1 ? PC1.2 0x00A26C70 PC1.1 0x009FB060 PC1.0 0x009E99F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B45290 XB1.2.1 ? PC1.2 0x00BA0E10 PC1.1 0x00B6B1B0 PC1.0 0x00B51530 XB1.0 ?. Name src: FNV PDB
NiPointer<NiD3DVertexShader> ShadowLightShader::pVertexShader[129];

// Four tables of per-pass-type words, indexed by eBSSMPassEnum. They are separate arrays: the Xbox build
// addresses each one from its own base (key and flag tables live in ParallaxShader.cpp).
// GLOBAL PC1.2.1 0x00B43490 XB1.2.1 ? PC1.2 0x00B9F010 PC1.1 0x00B69610 PC1.0 0x00B4F990 XB1.0 ?. Name src: inferred
UInt32 g_auiPassTable0[0x1A4];
// GLOBAL PC1.2.1 0x00B44840 XB1.2.1 ? PC1.2 0x00BA03C0 PC1.1 0x00B6A9A8 PC1.0 0x00B50D28 XB1.0 ?. Name src: inferred
UInt32 g_auiPassTable3[0x1A4];

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007C8F50 XB1.2.1 0x826E4F60 PC1.2 0x007D7D80 PC1.1 0x008713F0 PC1.0 0x008711E0 XB1.0 ?.
bool ShadowLightShader::Initialize()
{
    BSShader::Initialize();
    for (int i = 0; i < 129; i++)
        ShadowLightShader::pVertexShader[i] = 0;
    for (int i = 0; i < SHADOWLIGHT_PIXEL_SHADER_COUNT; i++)
        ShadowLightShader::pPixelShader[i] = 0;
    for (int i = 0; i < BSSM_SHADOWLIGHT_PASS_COUNT; i++)
        ShadowLightShader::spPass[i] = 0;
    for (int i = 0; i < 27; i++)
        ShadowLightShader::pVertexConstantMapEntry[i] = 0;
    for (int i = 0; i < 17; i++)
        ShadowLightShader::pPixelConstantMapEntry[i] = 0;
    memset(g_auiPassKey, 0, BSSM_SHADOWLIGHT_PASS_COUNT * sizeof(UInt32));
    memset(g_auiPassValue, 0, BSSM_SHADOWLIGHT_PASS_COUNT * sizeof(UInt32));
    memset(g_auiPassTable0, 0, BSSM_SHADOWLIGHT_PASS_COUNT * sizeof(UInt32));
    memset(g_auiPassTable3, 0, BSSM_SHADOWLIGHT_PASS_COUNT * sizeof(UInt32));
    return true;
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C88B0 XB1.2.1 0x826E4750 PC1.2 0x007D76E0 PC1.1 0x00870DB0 PC1.0 0x00870BA0 XB1.0 ?.
ShadowLightShader::ShadowLightShader(NiD3DShaderDeclaration* apShaderDecl, NiRefObject* apSkinnedShaderDecl, NiRefObject* apModelSpaceNormShaderDecl, NiRefObject* apSplatTexturingShaderDecl)
{
    m_spShaderDecl = apShaderDecl;
    m_spDecl7C = apShaderDecl;
    spSkinnedShaderDecl = apSkinnedShaderDecl;
    spModelSpaceNormShaderDecl = apModelSpaceNormShaderDecl;
    spSplatTexturingShaderDecl = apSplatTexturingShaderDecl;
    spTexEffectVConstantMap = 0;
    spTexEffectPConstantMap = 0;
    spDefaultVertexConstantMap = 0;
    spDefaultPixelConstantMap = 0;
    ePass = 0xFFFFFFFF;
}

// GLOBAL PC1.2.1 0x00B2C2BC XB1.2.1 ? PC1.2 0x00B2712C PC1.1 0x00AE773C PC1.0 0x00AD212C XB1.0 ?. Name src: inferred
float g_fSpeedTreeSpecMult = 1.0f;
// GLOBAL PC1.2.1 0x00B2C2C0 XB1.2.1 ? PC1.2 0x00B27130 PC1.1 0x00AE7740 PC1.0 0x00AD2130 XB1.0 ?. Name src: inferred
float g_fSIEmitMult = 1.0f;

// 1.0/1.1 have no LANDLO land shader, so the SLS2 table is one entry shorter.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
#define SLS2_LANDLO 1
#else
#define SLS2_LANDLO 0
#endif

// The original leaves eax untouched on return.
#pragma warning(disable: 4716)
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007CD090 XB1.2.1 0x826E1590 PC1.2 0x007DBEC0 PC1.1 0x00875CE0 PC1.0 0x00875AD0 XB1.0 ?.
bool ShadowLightShader::LoadVertexShaders()
{
    char szBuf0[8];
    _itoa(g_iDecalMax, szBuf0, 10);
    BSShader::tshader akC[75 + SLS2_LANDLO];
    BSShader::tshader akB[22];
    BSShader::tshader akA[31];
    akA[0].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akA[0].pMacros[0].Name = 0;
    memset(&akA[0].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[1].pFilename = 0;
    akA[1].pMacros[0].Name = 0;
    memset(&akA[1].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[2].pFilename = 0;
    akA[2].pMacros[0].Name = 0;
    memset(&akA[2].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[3].pFilename = "lighting\\1x\\v\\diffusePt.v.hlsl";
    akA[3].pMacros[0].Name = 0;
    memset(&akA[3].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[4].pFilename = "lighting\\1x\\v\\diffuseDir.v.hlsl";
    akA[4].pMacros[0].Name = 0;
    memset(&akA[4].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[5].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akA[5].pMacros[0].Name = 0;
    memset(&akA[5].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[6].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akA[6].pMacros[0].Name = "VC";
    akA[6].pMacros[0].Definition = "";
    akA[6].pMacros[1].Name = 0;
    memset(&akA[6].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[7].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akA[7].pMacros[0].Name = "FACEGENBLEND";
    akA[7].pMacros[0].Definition = "";
    akA[7].pMacros[1].Name = 0;
    memset(&akA[7].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[8].pFilename = "lighting\\1x\\v\\specularPt.v.hlsl";
    akA[8].pMacros[0].Name = 0;
    memset(&akA[8].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[9].pFilename = "lighting\\1x\\v\\specularDir.v.hlsl";
    akA[9].pMacros[0].Name = 0;
    memset(&akA[9].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[10].pFilename = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    akA[10].pMacros[0].Name = 0;
    memset(&akA[10].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[11].pFilename = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    akA[11].pMacros[0].Name = "FOG";
    akA[11].pMacros[0].Definition = "";
    akA[11].pMacros[1].Name = 0;
    memset(&akA[11].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[12].pFilename = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    akA[12].pMacros[0].Name = "VC";
    akA[12].pMacros[0].Definition = "";
    akA[12].pMacros[1].Name = 0;
    memset(&akA[12].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[13].pFilename = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    akA[13].pMacros[0].Name = "FOG";
    akA[13].pMacros[0].Definition = "";
    akA[13].pMacros[1].Name = "VC";
    akA[13].pMacros[1].Definition = "";
    akA[13].pMacros[2].Name = 0;
    memset(&akA[13].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[14].pFilename = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    akA[14].pMacros[0].Name = "FACEGENBLEND";
    akA[14].pMacros[0].Definition = "";
    akA[14].pMacros[1].Name = 0;
    memset(&akA[14].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[15].pFilename = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    akA[15].pMacros[0].Name = "FACEGENBLEND";
    akA[15].pMacros[0].Definition = "";
    akA[15].pMacros[1].Name = "FOG";
    akA[15].pMacros[1].Definition = "";
    akA[15].pMacros[2].Name = 0;
    memset(&akA[15].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[16].pFilename = "lighting\\1x\\v\\ambDiffuseDirAndPt.v.hlsl";
    akA[16].pMacros[0].Name = 0;
    memset(&akA[16].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[17].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akA[17].pMacros[0].Name = "FOG";
    akA[17].pMacros[0].Definition = "";
    akA[17].pMacros[1].Name = 0;
    memset(&akA[17].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[18].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akA[18].pMacros[0].Name = "FOG";
    akA[18].pMacros[0].Definition = "";
    akA[18].pMacros[1].Name = "TEX";
    akA[18].pMacros[1].Definition = "";
    akA[18].pMacros[2].Name = 0;
    memset(&akA[18].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[19].pFilename = "lighting\\1x\\v\\envmap.v.hlsl";
    akA[19].pMacros[0].Name = 0;
    memset(&akA[19].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[20].pFilename = "lighting\\1x\\v\\vertDir.v.hlsl";
    akA[20].pMacros[0].Name = 0;
    memset(&akA[20].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[21].pFilename = "lighting\\1x\\v\\vertDir.v.hlsl";
    akA[21].pMacros[0].Name = "VC";
    akA[21].pMacros[0].Definition = "";
    akA[21].pMacros[1].Name = 0;
    memset(&akA[21].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[22].pFilename = "lighting\\1x\\v\\vertDirAndPt.v.hlsl";
    akA[22].pMacros[0].Name = 0;
    memset(&akA[22].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[23].pFilename = "lighting\\1x\\v\\vertDirAndPt.v.hlsl";
    akA[23].pMacros[0].Name = "VC";
    akA[23].pMacros[0].Definition = "";
    akA[23].pMacros[1].Name = 0;
    memset(&akA[23].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[24].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akA[24].pMacros[0].Name = "SI";
    akA[24].pMacros[0].Definition = "";
    akA[24].pMacros[1].Name = 0;
    memset(&akA[24].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[25].pFilename = "lighting\\1x\\v\\land.v.hlsl";
    akA[25].pMacros[0].Name = 0;
    memset(&akA[25].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[26].pFilename = "lighting\\1x\\v\\land.v.hlsl";
    akA[26].pMacros[0].Name = "LANDALPHA";
    akA[26].pMacros[0].Definition = "";
    akA[26].pMacros[1].Name = 0;
    memset(&akA[26].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[27].pFilename = "lighting\\1x\\v\\land.v.hlsl";
    akA[27].pMacros[0].Name = "LANDALPHA";
    akA[27].pMacros[0].Definition = "";
    akA[27].pMacros[1].Name = "SI";
    akA[27].pMacros[1].Definition = "";
    akA[27].pMacros[2].Name = 0;
    memset(&akA[27].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[28].pFilename = "lighting\\1x\\v\\land.v.hlsl";
    akA[28].pMacros[0].Name = "PTLIGHT";
    akA[28].pMacros[0].Definition = "";
    akA[28].pMacros[1].Name = 0;
    memset(&akA[28].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[29].pFilename = "lighting\\1x\\v\\land.v.hlsl";
    akA[29].pMacros[0].Name = "LANDALPHA";
    akA[29].pMacros[0].Definition = "";
    akA[29].pMacros[1].Name = "PTLIGHT";
    akA[29].pMacros[1].Definition = "";
    akA[29].pMacros[2].Name = 0;
    memset(&akA[29].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[30].pFilename = 0;
    akA[30].pMacros[0].Name = 0;
    memset(&akA[30].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akB[0].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akB[0].pMacros[0].Name = "SKIN";
    akB[0].pMacros[0].Definition = "";
    akB[0].pMacros[1].Name = 0;
    memset(&akB[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[1].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akB[1].pMacros[0].Name = "SKIN";
    akB[1].pMacros[0].Definition = "";
    akB[1].pMacros[1].Name = "FOG";
    akB[1].pMacros[1].Definition = "";
    akB[1].pMacros[2].Name = 0;
    memset(&akB[1].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[2].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akB[2].pMacros[0].Name = "SKIN";
    akB[2].pMacros[0].Definition = "";
    akB[2].pMacros[1].Name = "FOG";
    akB[2].pMacros[1].Definition = "";
    akB[2].pMacros[2].Name = "TEX";
    akB[2].pMacros[2].Definition = "";
    akB[2].pMacros[3].Name = 0;
    memset(&akB[2].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akB[3].pFilename = "lighting\\1x\\v\\diffusePt.v.hlsl";
    akB[3].pMacros[0].Name = "SKIN";
    akB[3].pMacros[0].Definition = "";
    akB[3].pMacros[1].Name = 0;
    memset(&akB[3].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[4].pFilename = "lighting\\1x\\v\\diffuseDir.v.hlsl";
    akB[4].pMacros[0].Name = "SKIN";
    akB[4].pMacros[0].Definition = "";
    akB[4].pMacros[1].Name = 0;
    memset(&akB[4].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[5].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akB[5].pMacros[0].Name = "SKIN";
    akB[5].pMacros[0].Definition = "";
    akB[5].pMacros[1].Name = 0;
    memset(&akB[5].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[6].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akB[6].pMacros[0].Name = "SKIN";
    akB[6].pMacros[0].Definition = "";
    akB[6].pMacros[1].Name = "VC";
    akB[6].pMacros[1].Definition = "";
    akB[6].pMacros[2].Name = 0;
    memset(&akB[6].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[7].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akB[7].pMacros[0].Name = "SKIN";
    akB[7].pMacros[0].Definition = "";
    akB[7].pMacros[1].Name = "FACEGENBLEND";
    akB[7].pMacros[1].Definition = "";
    akB[7].pMacros[2].Name = 0;
    memset(&akB[7].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[8].pFilename = "lighting\\1x\\v\\specularPt.v.hlsl";
    akB[8].pMacros[0].Name = "SKIN";
    akB[8].pMacros[0].Definition = "";
    akB[8].pMacros[1].Name = 0;
    memset(&akB[8].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[9].pFilename = "lighting\\1x\\v\\specularDir.v.hlsl";
    akB[9].pMacros[0].Name = "SKIN";
    akB[9].pMacros[0].Definition = "";
    akB[9].pMacros[1].Name = 0;
    memset(&akB[9].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[10].pFilename = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    akB[10].pMacros[0].Name = "SKIN";
    akB[10].pMacros[0].Definition = "";
    akB[10].pMacros[1].Name = 0;
    memset(&akB[10].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[11].pFilename = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    akB[11].pMacros[0].Name = "SKIN";
    akB[11].pMacros[0].Definition = "";
    akB[11].pMacros[1].Name = "VC";
    akB[11].pMacros[1].Definition = "";
    akB[11].pMacros[2].Name = 0;
    memset(&akB[11].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[12].pFilename = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    akB[12].pMacros[0].Name = "SKIN";
    akB[12].pMacros[0].Definition = "";
    akB[12].pMacros[1].Name = "FOG";
    akB[12].pMacros[1].Definition = "";
    akB[12].pMacros[2].Name = 0;
    memset(&akB[12].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[13].pFilename = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    akB[13].pMacros[0].Name = "SKIN";
    akB[13].pMacros[0].Definition = "";
    akB[13].pMacros[1].Name = "FOG";
    akB[13].pMacros[1].Definition = "";
    akB[13].pMacros[2].Name = "VC";
    akB[13].pMacros[2].Definition = "";
    akB[13].pMacros[3].Name = 0;
    memset(&akB[13].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akB[14].pFilename = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    akB[14].pMacros[0].Name = "SKIN";
    akB[14].pMacros[0].Definition = "";
    akB[14].pMacros[1].Name = "FACEGENBLEND";
    akB[14].pMacros[1].Definition = "";
    akB[14].pMacros[2].Name = 0;
    memset(&akB[14].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[15].pFilename = "lighting\\1x\\v\\ambDiffuseDirTexture.v.hlsl";
    akB[15].pMacros[0].Name = "SKIN";
    akB[15].pMacros[0].Definition = "";
    akB[15].pMacros[1].Name = "FACEGENBLEND";
    akB[15].pMacros[1].Definition = "";
    akB[15].pMacros[2].Name = "FOG";
    akB[15].pMacros[2].Definition = "";
    akB[15].pMacros[3].Name = 0;
    memset(&akB[15].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akB[16].pFilename = "lighting\\1x\\v\\ambDiffuseDirAndPt.v.hlsl";
    akB[16].pMacros[0].Name = "SKIN";
    akB[16].pMacros[0].Definition = "";
    akB[16].pMacros[1].Name = 0;
    memset(&akB[16].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[17].pFilename = "lighting\\1x\\v\\envmap.v.hlsl";
    akB[17].pMacros[0].Name = "SKIN";
    akB[17].pMacros[0].Definition = "";
    akB[17].pMacros[1].Name = 0;
    memset(&akB[17].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[18].pFilename = 0;
    akB[18].pMacros[0].Name = 0;
    memset(&akB[18].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akB[19].pFilename = 0;
    akB[19].pMacros[0].Name = 0;
    memset(&akB[19].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akB[20].pFilename = "lighting\\1x\\v\\base.v.hlsl";
    akB[20].pMacros[0].Name = "SKIN";
    akB[20].pMacros[0].Definition = "";
    akB[20].pMacros[1].Name = "SI";
    akB[20].pMacros[1].Definition = "";
    akB[20].pMacros[2].Name = 0;
    memset(&akB[20].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[21].pFilename = 0;
    akB[21].pMacros[0].Name = 0;
    memset(&akB[21].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akC[0].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[0].pMacros[0].Name = 0;
    memset(&akC[0].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akC[1].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[1].pMacros[0].Name = "MODELSPACENORM";
    akC[1].pMacros[0].Definition = "";
    akC[1].pMacros[1].Name = "LODLANDCLIP";
    akC[1].pMacros[1].Definition = "";
    akC[1].pMacros[2].Name = 0;
    memset(&akC[1].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[2].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[2].pMacros[0].Name = "SKIN";
    akC[2].pMacros[0].Definition = "";
    akC[2].pMacros[1].Name = 0;
    memset(&akC[2].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[3].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[3].pMacros[0].Name = "PROJ_SHADOW";
    akC[3].pMacros[0].Definition = "";
    akC[3].pMacros[1].Name = 0;
    memset(&akC[3].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[4].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[4].pMacros[0].Name = "MODELSPACENORM";
    akC[4].pMacros[0].Definition = "";
    akC[4].pMacros[1].Name = "PROJ_SHADOW";
    akC[4].pMacros[1].Definition = "";
    akC[4].pMacros[2].Name = "LODLANDCLIP";
    akC[4].pMacros[2].Definition = "";
    akC[4].pMacros[3].Name = 0;
    memset(&akC[4].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akC[5].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[5].pMacros[0].Name = "SKIN";
    akC[5].pMacros[0].Definition = "";
    akC[5].pMacros[1].Name = "PROJ_SHADOW";
    akC[5].pMacros[1].Definition = "";
    akC[5].pMacros[2].Name = 0;
    memset(&akC[5].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[6].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[6].pMacros[0].Name = "STBB";
    akC[6].pMacros[0].Definition = "";
    akC[6].pMacros[1].Name = 0;
    memset(&akC[6].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[7].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[7].pMacros[0].Name = "LIGHTS";
    akC[7].pMacros[0].Definition = "2";
    akC[7].pMacros[1].Name = 0;
    memset(&akC[7].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[8].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[8].pMacros[0].Name = "LIGHTS";
    akC[8].pMacros[0].Definition = "2";
    akC[8].pMacros[1].Name = "SKIN";
    akC[8].pMacros[1].Definition = "";
    akC[8].pMacros[2].Name = 0;
    memset(&akC[8].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[9].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[9].pMacros[0].Name = "LIGHTS";
    akC[9].pMacros[0].Definition = "2";
    akC[9].pMacros[1].Name = "PROJ_SHADOW";
    akC[9].pMacros[1].Definition = "";
    akC[9].pMacros[2].Name = 0;
    memset(&akC[9].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[10].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[10].pMacros[0].Name = "LIGHTS";
    akC[10].pMacros[0].Definition = "2";
    akC[10].pMacros[1].Name = "SKIN";
    akC[10].pMacros[1].Definition = "";
    akC[10].pMacros[2].Name = "PROJ_SHADOW";
    akC[10].pMacros[2].Definition = "";
    akC[10].pMacros[3].Name = 0;
    memset(&akC[10].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akC[11].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[11].pMacros[0].Name = "SPECULAR";
    akC[11].pMacros[0].Definition = "";
    akC[11].pMacros[1].Name = 0;
    memset(&akC[11].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[12].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[12].pMacros[0].Name = "SPECULAR";
    akC[12].pMacros[0].Definition = "";
    akC[12].pMacros[1].Name = "SKIN";
    akC[12].pMacros[1].Definition = "";
    akC[12].pMacros[2].Name = 0;
    memset(&akC[12].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[13].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[13].pMacros[0].Name = "SPECULAR";
    akC[13].pMacros[0].Definition = "";
    akC[13].pMacros[1].Name = "PROJ_SHADOW";
    akC[13].pMacros[1].Definition = "";
    akC[13].pMacros[2].Name = 0;
    memset(&akC[13].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[14].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[14].pMacros[0].Name = "SPECULAR";
    akC[14].pMacros[0].Definition = "";
    akC[14].pMacros[1].Name = "SKIN";
    akC[14].pMacros[1].Definition = "";
    akC[14].pMacros[2].Name = "PROJ_SHADOW";
    akC[14].pMacros[2].Definition = "";
    akC[14].pMacros[3].Name = 0;
    memset(&akC[14].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akC[15].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[15].pMacros[0].Name = "SPECULAR";
    akC[15].pMacros[0].Definition = "";
    akC[15].pMacros[1].Name = "LIGHTS";
    akC[15].pMacros[1].Definition = "2";
    akC[15].pMacros[2].Name = 0;
    memset(&akC[15].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[16].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[16].pMacros[0].Name = "SPECULAR";
    akC[16].pMacros[0].Definition = "";
    akC[16].pMacros[1].Name = "LIGHTS";
    akC[16].pMacros[1].Definition = "2";
    akC[16].pMacros[2].Name = "SKIN";
    akC[16].pMacros[2].Definition = "";
    akC[16].pMacros[3].Name = 0;
    memset(&akC[16].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akC[17].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[17].pMacros[0].Name = "SPECULAR";
    akC[17].pMacros[0].Definition = "";
    akC[17].pMacros[1].Name = "LIGHTS";
    akC[17].pMacros[1].Definition = "2";
    akC[17].pMacros[2].Name = "PROJ_SHADOW";
    akC[17].pMacros[2].Definition = "";
    akC[17].pMacros[3].Name = 0;
    memset(&akC[17].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akC[18].pFilename = "lighting\\2x\\v\\ADTS.v.hlsl";
    akC[18].pMacros[0].Name = "SPECULAR";
    akC[18].pMacros[0].Definition = "";
    akC[18].pMacros[1].Name = "LIGHTS";
    akC[18].pMacros[1].Definition = "2";
    akC[18].pMacros[2].Name = "SKIN";
    akC[18].pMacros[2].Definition = "";
    akC[18].pMacros[3].Name = "PROJ_SHADOW";
    akC[18].pMacros[3].Definition = "";
    akC[18].pMacros[4].Name = 0;
    memset(&akC[18].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akC[19].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akC[19].pMacros[0].Name = "LIGHTS";
    akC[19].pMacros[0].Definition = "2";
    akC[19].pMacros[1].Name = 0;
    memset(&akC[19].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[20].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akC[20].pMacros[0].Name = "LIGHTS";
    akC[20].pMacros[0].Definition = "2";
    akC[20].pMacros[1].Name = "SKIN";
    akC[20].pMacros[1].Definition = "";
    akC[20].pMacros[2].Name = 0;
    memset(&akC[20].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[21].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akC[21].pMacros[0].Name = "LIGHTS";
    akC[21].pMacros[0].Definition = "2";
    akC[21].pMacros[1].Name = "PROJ_SHADOW";
    akC[21].pMacros[1].Definition = "";
    akC[21].pMacros[2].Name = 0;
    memset(&akC[21].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[22].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akC[22].pMacros[0].Name = "LIGHTS";
    akC[22].pMacros[0].Definition = "2";
    akC[22].pMacros[1].Name = "SKIN";
    akC[22].pMacros[1].Definition = "";
    akC[22].pMacros[2].Name = "PROJ_SHADOW";
    akC[22].pMacros[2].Definition = "";
    akC[22].pMacros[3].Name = 0;
    memset(&akC[22].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akC[23].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akC[23].pMacros[0].Name = "LIGHTS";
    akC[23].pMacros[0].Definition = "3";
    akC[23].pMacros[1].Name = 0;
    memset(&akC[23].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[24].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akC[24].pMacros[0].Name = "LIGHTS";
    akC[24].pMacros[0].Definition = "3";
    akC[24].pMacros[1].Name = "SKIN";
    akC[24].pMacros[1].Definition = "";
    akC[24].pMacros[2].Name = 0;
    memset(&akC[24].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[25].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akC[25].pMacros[0].Name = "LIGHTS";
    akC[25].pMacros[0].Definition = "3";
    akC[25].pMacros[1].Name = "PROJ_SHADOW";
    akC[25].pMacros[1].Definition = "";
    akC[25].pMacros[2].Name = 0;
    memset(&akC[25].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[26].pFilename = "lighting\\2x\\v\\AD.v.hlsl";
    akC[26].pMacros[0].Name = "LIGHTS";
    akC[26].pMacros[0].Definition = "3";
    akC[26].pMacros[1].Name = "SKIN";
    akC[26].pMacros[1].Definition = "";
    akC[26].pMacros[2].Name = "PROJ_SHADOW";
    akC[26].pMacros[2].Definition = "";
    akC[26].pMacros[3].Name = 0;
    memset(&akC[26].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akC[27].pFilename = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    akC[27].pMacros[0].Name = "LIGHTS";
    akC[27].pMacros[0].Definition = "2";
    akC[27].pMacros[1].Name = 0;
    memset(&akC[27].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[28].pFilename = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    akC[28].pMacros[0].Name = "LIGHTS";
    akC[28].pMacros[0].Definition = "2";
    akC[28].pMacros[1].Name = "SKIN";
    akC[28].pMacros[1].Definition = "";
    akC[28].pMacros[2].Name = 0;
    memset(&akC[28].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[29].pFilename = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    akC[29].pMacros[0].Name = "LIGHTS";
    akC[29].pMacros[0].Definition = "3";
    akC[29].pMacros[1].Name = 0;
    memset(&akC[29].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[30].pFilename = "lighting\\2x\\v\\DiffusePt.v.hlsl";
    akC[30].pMacros[0].Name = "LIGHTS";
    akC[30].pMacros[0].Definition = "3";
    akC[30].pMacros[1].Name = "SKIN";
    akC[30].pMacros[1].Definition = "";
    akC[30].pMacros[2].Name = 0;
    memset(&akC[30].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[31].pFilename = "lighting\\2x\\v\\Specular.v.hlsl";
    akC[31].pMacros[0].Name = 0;
    memset(&akC[31].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akC[32].pFilename = "lighting\\2x\\v\\Specular.v.hlsl";
    akC[32].pMacros[0].Name = "SKIN";
    akC[32].pMacros[0].Definition = "";
    akC[32].pMacros[1].Name = 0;
    memset(&akC[32].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[33].pFilename = "lighting\\2x\\v\\Specular.v.hlsl";
    akC[33].pMacros[0].Name = "PROJ_SHADOW";
    akC[33].pMacros[0].Definition = "";
    akC[33].pMacros[1].Name = 0;
    memset(&akC[33].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[34].pFilename = "lighting\\2x\\v\\Specular.v.hlsl";
    akC[34].pMacros[0].Name = "SKIN";
    akC[34].pMacros[0].Definition = "";
    akC[34].pMacros[1].Name = "PROJ_SHADOW";
    akC[34].pMacros[1].Definition = "";
    akC[34].pMacros[2].Name = 0;
    memset(&akC[34].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[35].pFilename = "lighting\\2x\\v\\Specular.v.hlsl";
    akC[35].pMacros[0].Name = "POINT";
    akC[35].pMacros[0].Definition = "";
    akC[35].pMacros[1].Name = 0;
    memset(&akC[35].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[36].pFilename = "lighting\\2x\\v\\Specular.v.hlsl";
    akC[36].pMacros[0].Name = "SKIN";
    akC[36].pMacros[0].Definition = "";
    akC[36].pMacros[1].Name = "POINT";
    akC[36].pMacros[1].Definition = "";
    akC[36].pMacros[2].Name = 0;
    memset(&akC[36].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[37].pFilename = "lighting\\2x\\v\\EnvMap.v.hlsl";
    akC[37].pMacros[0].Name = "ENVMAP";
    akC[37].pMacros[0].Definition = "";
    akC[37].pMacros[1].Name = 0;
    memset(&akC[37].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[38].pFilename = "lighting\\2x\\v\\EnvMap.v.hlsl";
    akC[38].pMacros[0].Name = "SKIN";
    akC[38].pMacros[0].Definition = "";
    akC[38].pMacros[1].Name = "ENVMAP";
    akC[38].pMacros[1].Definition = "";
    akC[38].pMacros[2].Name = 0;
    memset(&akC[38].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[39].pFilename = "lighting\\2x\\v\\EnvMap.v.hlsl";
    akC[39].pMacros[0].Name = "ENVMAP";
    akC[39].pMacros[0].Definition = "";
    akC[39].pMacros[1].Name = "EYE";
    akC[39].pMacros[1].Definition = 0;
    akC[39].pMacros[2].Name = 0;
    memset(&akC[39].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[40].pFilename = "lighting\\2x\\v\\decal.v.hlsl";
    akC[40].pMacros[0].Name = "DECAL";
    akC[40].pMacros[0].Definition = "";
    akC[40].pMacros[1].Name = "MAXDECALS";
    akC[40].pMacros[1].Definition = szBuf0;
    akC[40].pMacros[2].Name = 0;
    memset(&akC[40].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[41].pFilename = "lighting\\2x\\v\\decal.v.hlsl";
    akC[41].pMacros[0].Name = "DECAL";
    akC[41].pMacros[0].Definition = "";
    akC[41].pMacros[1].Name = "ALPHA";
    akC[41].pMacros[1].Definition = "";
    akC[41].pMacros[2].Name = "MAXDECALS";
    akC[41].pMacros[2].Definition = szBuf0;
    akC[41].pMacros[3].Name = 0;
    memset(&akC[41].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akC[42].pFilename = "lighting\\2x\\v\\land.v.hlsl";
    akC[42].pMacros[0].Name = "PROJ_SHADOW";
    akC[42].pMacros[0].Definition = "";
    akC[42].pMacros[1].Name = 0;
    memset(&akC[42].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[43].pFilename = "lighting\\2x\\v\\land.v.hlsl";
    akC[43].pMacros[0].Name = "LANDALPHA";
    akC[43].pMacros[0].Definition = "";
    akC[43].pMacros[1].Name = "PROJ_SHADOW";
    akC[43].pMacros[1].Definition = "";
    akC[43].pMacros[2].Name = 0;
    memset(&akC[43].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[44].pFilename = "lighting\\2x\\v\\landlighting.v.hlsl";
    akC[44].pMacros[0].Name = "DIFF";
    akC[44].pMacros[0].Definition = "";
    akC[44].pMacros[1].Name = "PTLIGHT";
    akC[44].pMacros[1].Definition = "";
    akC[44].pMacros[2].Name = 0;
    memset(&akC[44].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[45].pFilename = "lighting\\2x\\v\\landlighting.v.hlsl";
    akC[45].pMacros[0].Name = "SPECULAR";
    akC[45].pMacros[0].Definition = "";
    akC[45].pMacros[1].Name = 0;
    memset(&akC[45].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[46].pFilename = 0;
    memset(&akC[46].pMacros[0].Name, 0, BSSHADER_MACRO_TAIL(0, Name));
    akC[47].pFilename = "lighting\\2x\\v\\landlighting.v.hlsl";
    akC[47].pMacros[0].Name = "LANDALPHA";
    akC[47].pMacros[0].Definition = "";
    akC[47].pMacros[1].Name = "DIFF";
    akC[47].pMacros[1].Definition = "";
    akC[47].pMacros[2].Name = "PTLIGHT";
    akC[47].pMacros[2].Definition = "";
    akC[47].pMacros[3].Name = 0;
    memset(&akC[47].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akC[48].pFilename = "lighting\\2x\\v\\landlighting.v.hlsl";
    akC[48].pMacros[0].Name = "LANDALPHA";
    akC[48].pMacros[0].Definition = "";
    akC[48].pMacros[1].Name = "SPECULAR";
    akC[48].pMacros[1].Definition = "";
    akC[48].pMacros[2].Name = 0;
    memset(&akC[48].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[49].pFilename = 0;
    memset(&akC[49].pMacros[0].Name, 0, BSSHADER_MACRO_TAIL(0, Name));
    akC[50].pFilename = "lighting\\2x\\v\\landlighting.v.hlsl";
    akC[50].pMacros[0].Name = "SPECULAR";
    akC[50].pMacros[0].Definition = "";
    akC[50].pMacros[1].Name = "PROJ_SHADOW";
    akC[50].pMacros[1].Definition = "";
    akC[50].pMacros[2].Name = 0;
    memset(&akC[50].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[51].pFilename = "lighting\\2x\\v\\landlighting.v.hlsl";
    akC[51].pMacros[0].Name = "LANDALPHA";
    akC[51].pMacros[0].Definition = "";
    akC[51].pMacros[1].Name = "SPECULAR";
    akC[51].pMacros[1].Definition = "";
    akC[51].pMacros[2].Name = "PROJ_SHADOW";
    akC[51].pMacros[2].Definition = "";
    akC[51].pMacros[3].Name = 0;
    memset(&akC[51].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akC[52].pFilename = "lighting\\2x\\v\\depthmap.v.hlsl";
    akC[52].pMacros[0].Name = "DEPTHMAP";
    akC[52].pMacros[0].Definition = "";
    akC[52].pMacros[1].Name = 0;
    memset(&akC[52].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[53].pFilename = "lighting\\2x\\v\\depthmap.v.hlsl";
    akC[53].pMacros[0].Name = "DEPTHMAP";
    akC[53].pMacros[0].Definition = "";
    akC[53].pMacros[1].Name = "ALPHATEST";
    akC[53].pMacros[1].Definition = "";
    akC[53].pMacros[2].Name = 0;
    memset(&akC[53].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[54].pFilename = "lighting\\2x\\v\\depthmap.v.hlsl";
    akC[54].pMacros[0].Name = "DEPTHMAP";
    akC[54].pMacros[0].Definition = "";
    akC[54].pMacros[1].Name = "SKIN";
    akC[54].pMacros[1].Definition = "";
    akC[54].pMacros[2].Name = 0;
    memset(&akC[54].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[55].pFilename = "lighting\\2x\\v\\depthmap.v.hlsl";
    akC[55].pMacros[0].Name = "DEPTHMAP";
    akC[55].pMacros[0].Definition = "";
    akC[55].pMacros[1].Name = "SKIN";
    akC[55].pMacros[1].Definition = "";
    akC[55].pMacros[2].Name = "ALPHATEST";
    akC[55].pMacros[2].Definition = "";
    akC[55].pMacros[3].Name = 0;
    memset(&akC[55].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akC[56].pFilename = "lighting\\2x\\v\\depthmap.v.hlsl";
    akC[56].pMacros[0].Name = "DEPTHMAP";
    akC[56].pMacros[0].Definition = "";
    akC[56].pMacros[1].Name = "WATERDEPTH";
    akC[56].pMacros[1].Definition = "";
    akC[56].pMacros[2].Name = 0;
    memset(&akC[56].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[57].pFilename = "lighting\\2x\\v\\renderNormals.v.hlsl";
    akC[57].pMacros[0].Name = 0;
    memset(&akC[57].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akC[58].pFilename = "lighting\\2x\\v\\renderNormals.v.hlsl";
    akC[58].pMacros[0].Name = "SKIN";
    akC[58].pMacros[0].Definition = "";
    akC[58].pMacros[1].Name = 0;
    memset(&akC[58].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[59].pFilename = "lighting\\2x\\v\\renderNormals.v.hlsl";
    akC[59].pMacros[0].Name = "FIRE";
    akC[59].pMacros[0].Definition = "";
    akC[59].pMacros[1].Name = 0;
    memset(&akC[59].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[60].pFilename = "lighting\\2x\\v\\renderNormals.v.hlsl";
    akC[60].pMacros[0].Name = "CLEAR";
    akC[60].pMacros[0].Definition = "";
    akC[60].pMacros[1].Name = 0;
    memset(&akC[60].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[61].pFilename = "lighting\\2x\\v\\renderNormals.v.hlsl";
    akC[61].pMacros[0].Name = "CLEAR";
    akC[61].pMacros[0].Definition = "";
    akC[61].pMacros[1].Name = "SKIN";
    akC[61].pMacros[1].Definition = "";
    akC[61].pMacros[2].Name = 0;
    memset(&akC[61].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[62].pFilename = "lighting\\2x\\v\\land.v.hlsl";
    akC[62].pMacros[0].Name = 0;
    memset(&akC[62].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akC[63].pFilename = "lighting\\2x\\v\\land.v.hlsl";
    akC[63].pMacros[0].Name = "LANDALPHA";
    akC[63].pMacros[0].Definition = "";
    akC[63].pMacros[1].Name = 0;
    memset(&akC[63].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    akC[64].pFilename = "lighting\\2x\\v\\land.v.hlsl";
    akC[64].pMacros[0].Name = "LANDALPHA";
    akC[64].pMacros[0].Definition = "";
    akC[64].pMacros[1].Name = "LANDLO";
    akC[64].pMacros[1].Definition = "";
    akC[64].pMacros[2].Name = 0;
    memset(&akC[64].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
#endif
    akC[64 + SLS2_LANDLO].pFilename = "lighting\\2x\\v\\land.v.hlsl";
    akC[64 + SLS2_LANDLO].pMacros[0].Name = "LANDALPHA";
    akC[64 + SLS2_LANDLO].pMacros[0].Definition = "";
    akC[64 + SLS2_LANDLO].pMacros[1].Name = "SI";
    akC[64 + SLS2_LANDLO].pMacros[1].Definition = "";
    akC[64 + SLS2_LANDLO].pMacros[2].Name = 0;
    memset(&akC[64 + SLS2_LANDLO].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[65 + SLS2_LANDLO].pFilename = "lighting\\2x\\v\\land.v.hlsl";
    akC[65 + SLS2_LANDLO].pMacros[0].Name = "PTLIGHT";
    akC[65 + SLS2_LANDLO].pMacros[0].Definition = "";
    akC[65 + SLS2_LANDLO].pMacros[1].Name = 0;
    memset(&akC[65 + SLS2_LANDLO].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[66 + SLS2_LANDLO].pFilename = "lighting\\2x\\v\\land.v.hlsl";
    akC[66 + SLS2_LANDLO].pMacros[0].Name = "LANDALPHA";
    akC[66 + SLS2_LANDLO].pMacros[0].Definition = "";
    akC[66 + SLS2_LANDLO].pMacros[1].Name = "PTLIGHT";
    akC[66 + SLS2_LANDLO].pMacros[1].Definition = "";
    akC[66 + SLS2_LANDLO].pMacros[2].Name = 0;
    memset(&akC[66 + SLS2_LANDLO].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[67 + SLS2_LANDLO].pFilename = "lighting\\2x\\v\\localMap.v.hlsl";
    akC[67 + SLS2_LANDLO].pMacros[0].Name = 0;
    memset(&akC[67 + SLS2_LANDLO].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akC[68 + SLS2_LANDLO].pFilename = "lighting\\2x\\v\\localMap.v.hlsl";
    akC[68 + SLS2_LANDLO].pMacros[0].Name = "SKIN";
    akC[68 + SLS2_LANDLO].pMacros[0].Definition = "";
    akC[68 + SLS2_LANDLO].pMacros[1].Name = 0;
    memset(&akC[68 + SLS2_LANDLO].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[69 + SLS2_LANDLO].pFilename = "lighting\\2x\\v\\localMap.v.hlsl";
    akC[69 + SLS2_LANDLO].pMacros[0].Name = "CLEAR";
    akC[69 + SLS2_LANDLO].pMacros[0].Definition = "";
    akC[69 + SLS2_LANDLO].pMacros[1].Name = 0;
    memset(&akC[69 + SLS2_LANDLO].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[70 + SLS2_LANDLO].pFilename = "lighting\\1x\\v\\texEffect.v.hlsl";
    akC[70 + SLS2_LANDLO].pMacros[0].Name = 0;
    memset(&akC[70 + SLS2_LANDLO].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akC[71 + SLS2_LANDLO].pFilename = "lighting\\1x\\v\\texEffect.v.hlsl";
    akC[71 + SLS2_LANDLO].pMacros[0].Name = "SKIN";
    akC[71 + SLS2_LANDLO].pMacros[0].Definition = "";
    akC[71 + SLS2_LANDLO].pMacros[1].Name = 0;
    memset(&akC[71 + SLS2_LANDLO].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[72 + SLS2_LANDLO].pFilename = "lighting\\2x\\v\\SimpleShadow.v.hlsl";
    akC[72 + SLS2_LANDLO].pMacros[0].Name = "SHADOWMAP";
    akC[72 + SLS2_LANDLO].pMacros[0].Definition = "";
    akC[72 + SLS2_LANDLO].pMacros[1].Name = 0;
    memset(&akC[72 + SLS2_LANDLO].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akC[73 + SLS2_LANDLO].pFilename = "lighting\\2x\\v\\SimpleShadow.v.hlsl";
    akC[73 + SLS2_LANDLO].pMacros[0].Name = "SHADOWMAP";
    akC[73 + SLS2_LANDLO].pMacros[0].Definition = "";
    akC[73 + SLS2_LANDLO].pMacros[1].Name = "SKIN";
    akC[73 + SLS2_LANDLO].pMacros[1].Definition = "";
    akC[73 + SLS2_LANDLO].pMacros[2].Name = 0;
    memset(&akC[73 + SLS2_LANDLO].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akC[74 + SLS2_LANDLO].pFilename = "lighting\\2x\\v\\SimpleShadow.v.hlsl";
    akC[74 + SLS2_LANDLO].pMacros[0].Name = "SHADOWMAP";
    akC[74 + SLS2_LANDLO].pMacros[0].Definition = "";
    akC[74 + SLS2_LANDLO].pMacros[1].Name = "LAND";
    akC[74 + SLS2_LANDLO].pMacros[1].Definition = "";
    akC[74 + SLS2_LANDLO].pMacros[2].Name = "VC";
    akC[74 + SLS2_LANDLO].pMacros[2].Definition = "";
    akC[74 + SLS2_LANDLO].pMacros[3].Name = 0;
    memset(&akC[74 + SLS2_LANDLO].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    char ptempFName[0x104];
    char pcacheFName
[0x104];
    for (SInt32 i = 0; i < 0x1f; ++i)
    {
        if (akA[i].pFilename)
        {
            BSShader::MakePath(akA[i].pFilename, ptempFName);
            sprintf(pcacheFName
, "SLS1%03i.vso", i);
            ShadowLightShader::pVertexShader[i] = BSShader::CompileVertexShaderHLSL(ptempFName, akA[i].pMacros, "vs_1_1", pcacheFName
, 0, 0);
        }
    }
    for (SInt32 i = 0; i < 0x16; ++i)
    {
        if (akB[i].pFilename)
        {
            BSShader::MakePath(akB[i].pFilename, ptempFName);
            sprintf(pcacheFName
, "SLS1S%03i.vso", i);
            ShadowLightShader::pVertexShader[0x1f + i] = BSShader::CompileVertexShaderHLSL(ptempFName, akB[i].pMacros, "vs_1_1", pcacheFName
, 0, 0);
        }
    }
    if (BSShaderManager::eShaderLevel >= 2)
    {
        for (SInt32 i = 0; i < 0x4b + SLS2_LANDLO; ++i)
        {
            if (!(akC[i].pFilename))
            {
                ShadowLightShader::pVertexShader[0x35 + i] = 0;
            }
            else
            {
                BSShader::MakePath(akC[i].pFilename, ptempFName);
                sprintf(pcacheFName
, "SLS2%03i.vso", i);
                ShadowLightShader::pVertexShader[0x35 + i] = BSShader::CompileVertexShaderHLSL(ptempFName, akC[i].pMacros, "vs_2_0", pcacheFName
, 0, 0);
            }
        }
    }
#ifdef TES4_PTR64
    return true;   // retail falls off the end; callers ignore the result
#endif
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007CEFD0 XB1.2.1 0x826E2DF8 PC1.2 0x007DDE00 PC1.1 0x00877B80 PC1.0 0x00877970 XB1.0 ?.
void ShadowLightShader::LoadPixelShaders()
{
    char szBuf1[349];
    char szBuf2[349];
    char szBuf0[8];
    _gcvt(g_fSpeedTreeSpecMult, 12, szBuf1);
    _gcvt(g_fSIEmitMult, 12, szBuf2);
    _itoa(g_iDecalMax, szBuf0, 10);
    BSShader::tshader akA[47];
    BSShader::tshader akB[81 + SLS2_LANDLO];
    akA[0].pFilename = "lighting\\1x\\p\\base.p.hlsl";
    akA[0].pMacros[0].Name = 0;
    memset(&akA[0].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[1].pFilename = "lighting\\1x\\p\\diffusePt.p.hlsl";
    akA[1].pMacros[0].Name = 0;
    memset(&akA[1].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[2].pFilename = "lighting\\1x\\p\\diffuseDir.p.hlsl";
    akA[2].pMacros[0].Name = 0;
    memset(&akA[2].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[3].pFilename = "lighting\\1x\\p\\base.p.hlsl";
    akA[3].pMacros[0].Name = "TEX";
    akA[3].pMacros[0].Definition = "";
    akA[3].pMacros[1].Name = 0;
    memset(&akA[3].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[4].pFilename = "lighting\\1x\\p\\base.p.hlsl";
    akA[4].pMacros[0].Name = "TEX";
    akA[4].pMacros[0].Definition = "";
    akA[4].pMacros[1].Name = "VC";
    akA[4].pMacros[1].Definition = "";
    akA[4].pMacros[2].Name = 0;
    memset(&akA[4].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[5].pFilename = "lighting\\1x\\p\\base.p.hlsl";
    akA[5].pMacros[0].Name = "TEX";
    akA[5].pMacros[0].Definition = "";
    akA[5].pMacros[1].Name = "FACEGENBLEND";
    akA[5].pMacros[1].Definition = "";
    akA[5].pMacros[2].Name = 0;
    memset(&akA[5].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[6].pFilename = "lighting\\1x\\p\\base.p.hlsl";
    akA[6].pMacros[0].Name = "TEX";
    akA[6].pMacros[0].Definition = "";
    akA[6].pMacros[1].Name = "HAIR";
    akA[6].pMacros[1].Definition = "";
    akA[6].pMacros[2].Name = 0;
    memset(&akA[6].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[7].pFilename = "lighting\\1x\\p\\specularPt.p.hlsl";
    akA[7].pMacros[0].Name = "SPECMULT";
    akA[7].pMacros[0].Definition = szBuf1;
    akA[7].pMacros[1].Name = 0;
    memset(&akA[7].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[8].pFilename = "lighting\\1x\\p\\specularDir.p.hlsl";
    akA[8].pMacros[0].Name = "SPECMULT";
    akA[8].pMacros[0].Definition = szBuf1;
    akA[8].pMacros[1].Name = 0;
    memset(&akA[8].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[9].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[9].pMacros[0].Name = 0;
    memset(&akA[9].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[10].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[10].pMacros[0].Name = "FOG";
    akA[10].pMacros[0].Definition = "";
    akA[10].pMacros[1].Name = 0;
    memset(&akA[10].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[11].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[11].pMacros[0].Name = "ALPHA";
    akA[11].pMacros[0].Definition = "";
    akA[11].pMacros[1].Name = 0;
    memset(&akA[11].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[12].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[12].pMacros[0].Name = "ALPHA";
    akA[12].pMacros[0].Definition = "";
    akA[12].pMacros[1].Name = "FOG";
    akA[12].pMacros[1].Definition = "";
    akA[12].pMacros[2].Name = 0;
    memset(&akA[12].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[13].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[13].pMacros[0].Name = "VC";
    akA[13].pMacros[0].Definition = "";
    akA[13].pMacros[1].Name = 0;
    memset(&akA[13].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[14].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[14].pMacros[0].Name = "VC";
    akA[14].pMacros[0].Definition = "";
    akA[14].pMacros[1].Name = "FOG";
    akA[14].pMacros[1].Definition = "";
    akA[14].pMacros[2].Name = 0;
    memset(&akA[14].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[15].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[15].pMacros[0].Name = "VC";
    akA[15].pMacros[0].Definition = "";
    akA[15].pMacros[1].Name = "ALPHA";
    akA[15].pMacros[1].Definition = "";
    akA[15].pMacros[2].Name = 0;
    memset(&akA[15].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[16].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[16].pMacros[0].Name = "VC";
    akA[16].pMacros[0].Definition = "";
    akA[16].pMacros[1].Name = "ALPHA";
    akA[16].pMacros[1].Definition = "";
    akA[16].pMacros[2].Name = "FOG";
    akA[16].pMacros[2].Definition = "";
    akA[16].pMacros[3].Name = 0;
    memset(&akA[16].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akA[17].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[17].pMacros[0].Name = "FACEGENBLEND";
    akA[17].pMacros[0].Definition = "";
    akA[17].pMacros[1].Name = 0;
    memset(&akA[17].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[18].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[18].pMacros[0].Name = "FACEGENBLEND";
    akA[18].pMacros[0].Definition = "";
    akA[18].pMacros[1].Name = "FOG";
    akA[18].pMacros[1].Definition = "";
    akA[18].pMacros[2].Name = 0;
    memset(&akA[18].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[19].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[19].pMacros[0].Name = "FACEGENBLEND";
    akA[19].pMacros[0].Definition = "";
    akA[19].pMacros[1].Name = "ALPHA";
    akA[19].pMacros[1].Definition = "";
    akA[19].pMacros[2].Name = 0;
    memset(&akA[19].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[20].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[20].pMacros[0].Name = "FACEGENBLEND";
    akA[20].pMacros[0].Definition = "";
    akA[20].pMacros[1].Name = "FOG";
    akA[20].pMacros[1].Definition = "";
    akA[20].pMacros[2].Name = "ALPHA";
    akA[20].pMacros[2].Definition = "";
    akA[20].pMacros[3].Name = 0;
    memset(&akA[20].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akA[21].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[21].pMacros[0].Name = "SI";
    akA[21].pMacros[0].Definition = "";
    akA[21].pMacros[1].Name = 0;
    memset(&akA[21].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[22].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[22].pMacros[0].Name = "SI";
    akA[22].pMacros[0].Definition = "";
    akA[22].pMacros[1].Name = "FOG";
    akA[22].pMacros[1].Definition = "";
    akA[22].pMacros[2].Name = 0;
    memset(&akA[22].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[23].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[23].pMacros[0].Name = "SI";
    akA[23].pMacros[0].Definition = "";
    akA[23].pMacros[1].Name = "ALPHA";
    akA[23].pMacros[1].Definition = "";
    akA[23].pMacros[2].Name = 0;
    memset(&akA[23].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[24].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[24].pMacros[0].Name = "SI";
    akA[24].pMacros[0].Definition = "";
    akA[24].pMacros[1].Name = "ALPHA";
    akA[24].pMacros[1].Definition = "";
    akA[24].pMacros[2].Name = "FOG";
    akA[24].pMacros[2].Definition = "";
    akA[24].pMacros[3].Name = 0;
    memset(&akA[24].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akA[25].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[25].pMacros[0].Name = "SI";
    akA[25].pMacros[0].Definition = "";
    akA[25].pMacros[1].Name = "VC";
    akA[25].pMacros[1].Definition = "";
    akA[25].pMacros[2].Name = 0;
    memset(&akA[25].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[26].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[26].pMacros[0].Name = "SI";
    akA[26].pMacros[0].Definition = "";
    akA[26].pMacros[1].Name = "VC";
    akA[26].pMacros[1].Definition = "";
    akA[26].pMacros[2].Name = "FOG";
    akA[26].pMacros[2].Definition = "";
    akA[26].pMacros[3].Name = 0;
    memset(&akA[26].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akA[27].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[27].pMacros[0].Name = "SI";
    akA[27].pMacros[0].Definition = "";
    akA[27].pMacros[1].Name = "VC";
    akA[27].pMacros[1].Definition = "";
    akA[27].pMacros[2].Name = "ALPHA";
    akA[27].pMacros[2].Definition = "";
    akA[27].pMacros[3].Name = 0;
    memset(&akA[27].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akA[28].pFilename = "lighting\\1x\\p\\ambDiffDirTexture.p.hlsl";
    akA[28].pMacros[0].Name = "SI";
    akA[28].pMacros[0].Definition = "";
    akA[28].pMacros[1].Name = "VC";
    akA[28].pMacros[1].Definition = "";
    akA[28].pMacros[2].Name = "ALPHA";
    akA[28].pMacros[2].Definition = "";
    akA[28].pMacros[3].Name = "FOG";
    akA[28].pMacros[3].Definition = "";
    akA[28].pMacros[4].Name = 0;
    memset(&akA[28].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akA[29].pFilename = "lighting\\1x\\p\\ambDiffDirAndPt.p.hlsl";
    akA[29].pMacros[0].Name = 0;
    memset(&akA[29].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[30].pFilename = "lighting\\1x\\p\\base.p.hlsl";
    akA[30].pMacros[0].Name = "FOG";
    akA[30].pMacros[0].Definition = "";
    akA[30].pMacros[1].Name = 0;
    memset(&akA[30].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[31].pFilename = "lighting\\1x\\p\\base.p.hlsl";
    akA[31].pMacros[0].Name = "FOG";
    akA[31].pMacros[0].Definition = "";
    akA[31].pMacros[1].Name = "TEX";
    akA[31].pMacros[1].Definition = "";
    akA[31].pMacros[2].Name = 0;
    memset(&akA[31].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[32].pFilename = "lighting\\1x\\p\\envmap.p.hlsl";
    akA[32].pMacros[0].Name = 0;
    memset(&akA[32].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[33].pFilename = "lighting\\1x\\p\\envmap.p.hlsl";
    akA[33].pMacros[0].Name = "VC";
    akA[33].pMacros[0].Definition = "";
    akA[33].pMacros[1].Name = 0;
    memset(&akA[33].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[34].pFilename = "lighting\\1x\\p\\vertDir.p.hlsl";
    akA[34].pMacros[0].Name = 0;
    memset(&akA[34].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[35].pFilename = "lighting\\1x\\p\\vertDirAndPt.p.hlsl";
    akA[35].pMacros[0].Name = 0;
    memset(&akA[35].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[36].pFilename = "lighting\\1x\\p\\SI.p.hlsl";
    akA[36].pMacros[0].Name = "AMBIENT";
    akA[36].pMacros[0].Definition = "";
    akA[36].pMacros[1].Name = "EMMITMULT";
    akA[36].pMacros[1].Definition = szBuf2;
    akA[36].pMacros[2].Name = 0;
    memset(&akA[36].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[37].pFilename = "lighting\\1x\\p\\SI.p.hlsl";
    akA[37].pMacros[0].Name = "EMMITMULT";
    akA[37].pMacros[0].Definition = szBuf2;
    akA[37].pMacros[1].Name = 0;
    memset(&akA[37].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[38].pFilename = "lighting\\1x\\p\\SI.p.hlsl";
    akA[38].pMacros[0].Name = "SIBLOCK";
    akA[38].pMacros[0].Definition = 0;
    akA[38].pMacros[1].Name = 0;
    memset(&akA[38].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[39].pFilename = "lighting\\1x\\p\\base.p.hlsl";
    akA[39].pMacros[0].Name = 0;
    memset(&akA[39].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[40].pFilename = "lighting\\1x\\p\\land.p.hlsl";
    akA[40].pMacros[0].Name = 0;
    memset(&akA[40].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akA[41].pFilename = "lighting\\1x\\p\\land.p.hlsl";
    akA[41].pMacros[0].Name = "LANDALPHA";
    akA[41].pMacros[0].Definition = "";
    akA[41].pMacros[1].Name = 0;
    memset(&akA[41].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[42].pFilename = "lighting\\1x\\p\\land.p.hlsl";
    akA[42].pMacros[0].Name = "SI";
    akA[42].pMacros[0].Definition = "";
    akA[42].pMacros[1].Name = 0;
    memset(&akA[42].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[43].pFilename = "lighting\\1x\\p\\land.p.hlsl";
    akA[43].pMacros[0].Name = "LANDALPHA";
    akA[43].pMacros[0].Definition = "";
    akA[43].pMacros[1].Name = "SI";
    akA[43].pMacros[1].Definition = "";
    akA[43].pMacros[2].Name = 0;
    memset(&akA[43].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[44].pFilename = "lighting\\1x\\p\\land.p.hlsl";
    akA[44].pMacros[0].Name = "PTLIGHT";
    akA[44].pMacros[0].Definition = "";
    akA[44].pMacros[1].Name = 0;
    memset(&akA[44].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akA[45].pFilename = "lighting\\1x\\p\\land.p.hlsl";
    akA[45].pMacros[0].Name = "LANDALPHA";
    akA[45].pMacros[0].Definition = "";
    akA[45].pMacros[1].Name = "PTLIGHT";
    akA[45].pMacros[1].Definition = "";
    akA[45].pMacros[2].Name = 0;
    memset(&akA[45].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akA[46].pFilename = 0;
    memset(&akA[46].pMacros[0].Name, 0, BSSHADER_MACRO_TAIL(0, Name));
    akB[0].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[0].pMacros[0].Name = 0;
    memset(&akB[0].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akB[1].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[1].pMacros[0].Name = "MODELSPACENORM";
    akB[1].pMacros[0].Definition = "";
    akB[1].pMacros[1].Name = "LODLANDCLIP";
    akB[1].pMacros[1].Definition = "";
    akB[1].pMacros[2].Name = 0;
    memset(&akB[1].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[2].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[2].pMacros[0].Name = "SI";
    akB[2].pMacros[0].Definition = "";
    akB[2].pMacros[1].Name = 0;
    memset(&akB[2].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[3].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[3].pMacros[0].Name = "PROJ_SHADOW";
    akB[3].pMacros[0].Definition = "";
    akB[3].pMacros[1].Name = 0;
    memset(&akB[3].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[4].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[4].pMacros[0].Name = "MODELSPACENORM";
    akB[4].pMacros[0].Definition = "";
    akB[4].pMacros[1].Name = "PROJ_SHADOW";
    akB[4].pMacros[1].Definition = "";
    akB[4].pMacros[2].Name = "LODLANDCLIP";
    akB[4].pMacros[2].Definition = "";
    akB[4].pMacros[3].Name = 0;
    memset(&akB[4].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akB[5].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[5].pMacros[0].Name = "SI";
    akB[5].pMacros[0].Definition = "";
    akB[5].pMacros[1].Name = "PROJ_SHADOW";
    akB[5].pMacros[1].Definition = "";
    akB[5].pMacros[2].Name = 0;
    memset(&akB[5].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[6].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[6].pMacros[0].Name = "STBB";
    akB[6].pMacros[0].Definition = "";
    akB[6].pMacros[1].Name = 0;
    memset(&akB[6].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[7].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[7].pMacros[0].Name = "HAIR";
    akB[7].pMacros[0].Definition = "";
    akB[7].pMacros[1].Name = 0;
    memset(&akB[7].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[8].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[8].pMacros[0].Name = "HAIR";
    akB[8].pMacros[0].Definition = "";
    akB[8].pMacros[1].Name = "PROJ_SHADOW";
    akB[8].pMacros[1].Definition = "";
    akB[8].pMacros[2].Name = 0;
    memset(&akB[8].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[9].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[9].pMacros[0].Name = "LIGHTS";
    akB[9].pMacros[0].Definition = "2";
    akB[9].pMacros[1].Name = 0;
    memset(&akB[9].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[10].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[10].pMacros[0].Name = "LIGHTS";
    akB[10].pMacros[0].Definition = "2";
    akB[10].pMacros[1].Name = "SI";
    akB[10].pMacros[1].Definition = "";
    akB[10].pMacros[2].Name = 0;
    memset(&akB[10].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[11].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[11].pMacros[0].Name = "LIGHTS";
    akB[11].pMacros[0].Definition = "2";
    akB[11].pMacros[1].Name = "HAIR";
    akB[11].pMacros[1].Definition = "";
    akB[11].pMacros[2].Name = 0;
    memset(&akB[11].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[12].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[12].pMacros[0].Name = "LIGHTS";
    akB[12].pMacros[0].Definition = "2";
    akB[12].pMacros[1].Name = "PROJ_SHADOW";
    akB[12].pMacros[1].Definition = "";
    akB[12].pMacros[2].Name = 0;
    memset(&akB[12].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[13].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[13].pMacros[0].Name = "LIGHTS";
    akB[13].pMacros[0].Definition = "2";
    akB[13].pMacros[1].Name = "SI";
    akB[13].pMacros[1].Definition = "";
    akB[13].pMacros[2].Name = "PROJ_SHADOW";
    akB[13].pMacros[2].Definition = "";
    akB[13].pMacros[3].Name = 0;
    memset(&akB[13].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akB[14].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[14].pMacros[0].Name = "LIGHTS";
    akB[14].pMacros[0].Definition = "2";
    akB[14].pMacros[1].Name = "HAIR";
    akB[14].pMacros[1].Definition = "";
    akB[14].pMacros[2].Name = "PROJ_SHADOW";
    akB[14].pMacros[2].Definition = "";
    akB[14].pMacros[3].Name = 0;
    memset(&akB[14].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akB[15].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[15].pMacros[0].Name = "SPECULAR";
    akB[15].pMacros[0].Definition = "";
    akB[15].pMacros[1].Name = 0;
    memset(&akB[15].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[16].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[16].pMacros[0].Name = "SPECULAR";
    akB[16].pMacros[0].Definition = "";
    akB[16].pMacros[1].Name = "SI";
    akB[16].pMacros[1].Definition = "";
    akB[16].pMacros[2].Name = 0;
    memset(&akB[16].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[17].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[17].pMacros[0].Name = "SPECULAR";
    akB[17].pMacros[0].Definition = "";
    akB[17].pMacros[1].Name = "HAIR";
    akB[17].pMacros[1].Definition = "";
    akB[17].pMacros[2].Name = 0;
    memset(&akB[17].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[18].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[18].pMacros[0].Name = "SPECULAR";
    akB[18].pMacros[0].Definition = "";
    akB[18].pMacros[1].Name = "PROJ_SHADOW";
    akB[18].pMacros[1].Definition = "";
    akB[18].pMacros[2].Name = 0;
    memset(&akB[18].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[19].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[19].pMacros[0].Name = "SPECULAR";
    akB[19].pMacros[0].Definition = "";
    akB[19].pMacros[1].Name = "SI";
    akB[19].pMacros[1].Definition = "";
    akB[19].pMacros[2].Name = "PROJ_SHADOW";
    akB[19].pMacros[2].Definition = "";
    akB[19].pMacros[3].Name = 0;
    memset(&akB[19].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akB[20].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[20].pMacros[0].Name = "SPECULAR";
    akB[20].pMacros[0].Definition = "";
    akB[20].pMacros[1].Name = "HAIR";
    akB[20].pMacros[1].Definition = "";
    akB[20].pMacros[2].Name = "PROJ_SHADOW";
    akB[20].pMacros[2].Definition = "";
    akB[20].pMacros[3].Name = 0;
    memset(&akB[20].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akB[21].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[21].pMacros[0].Name = "SPECULAR";
    akB[21].pMacros[0].Definition = "";
    akB[21].pMacros[1].Name = "LIGHTS";
    akB[21].pMacros[1].Definition = "2";
    akB[21].pMacros[2].Name = 0;
    memset(&akB[21].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[22].pFilename = "lighting\\2x\\p\\ADTS.p.hlsl";
    akB[22].pMacros[0].Name = "SPECULAR";
    akB[22].pMacros[0].Definition = "";
    akB[22].pMacros[1].Name = "LIGHTS";
    akB[22].pMacros[1].Definition = "2";
    akB[22].pMacros[2].Name = "SI";
    akB[22].pMacros[2].Definition = "";
    akB[22].pMacros[3].Name = 0;
    memset(&akB[22].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akB[23].pFilename = 0;
    memset(&akB[23].pMacros[0].Name, 0, BSSHADER_MACRO_TAIL(0, Name));
    akB[24].pFilename = 0;
    memset(&akB[24].pMacros[0].Name, 0, BSSHADER_MACRO_TAIL(0, Name));
    akB[25].pFilename = 0;
    memset(&akB[25].pMacros[0].Name, 0, BSSHADER_MACRO_TAIL(0, Name));
    akB[26].pFilename = 0;
    memset(&akB[26].pMacros[0].Name, 0, BSSHADER_MACRO_TAIL(0, Name));
    akB[27].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akB[27].pMacros[0].Name = "LIGHTS";
    akB[27].pMacros[0].Definition = "2";
    akB[27].pMacros[1].Name = 0;
    memset(&akB[27].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[28].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akB[28].pMacros[0].Name = "LIGHTS";
    akB[28].pMacros[0].Definition = "2";
    akB[28].pMacros[1].Name = "SI";
    akB[28].pMacros[1].Definition = "";
    akB[28].pMacros[2].Name = 0;
    memset(&akB[28].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[29].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akB[29].pMacros[0].Name = "LIGHTS";
    akB[29].pMacros[0].Definition = "2";
    akB[29].pMacros[1].Name = "PROJ_SHADOW";
    akB[29].pMacros[1].Definition = "";
    akB[29].pMacros[2].Name = 0;
    memset(&akB[29].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[30].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akB[30].pMacros[0].Name = "LIGHTS";
    akB[30].pMacros[0].Definition = "2";
    akB[30].pMacros[1].Name = "SI";
    akB[30].pMacros[1].Definition = "";
    akB[30].pMacros[2].Name = "PROJ_SHADOW";
    akB[30].pMacros[2].Definition = "";
    akB[30].pMacros[3].Name = 0;
    memset(&akB[30].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akB[31].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akB[31].pMacros[0].Name = "LIGHTS";
    akB[31].pMacros[0].Definition = "3";
    akB[31].pMacros[1].Name = 0;
    memset(&akB[31].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[32].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akB[32].pMacros[0].Name = "LIGHTS";
    akB[32].pMacros[0].Definition = "3";
    akB[32].pMacros[1].Name = "SI";
    akB[32].pMacros[1].Definition = "";
    akB[32].pMacros[2].Name = 0;
    memset(&akB[32].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[33].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akB[33].pMacros[0].Name = "LIGHTS";
    akB[33].pMacros[0].Definition = "3";
    akB[33].pMacros[1].Name = "PROJ_SHADOW";
    akB[33].pMacros[1].Definition = "";
    akB[33].pMacros[2].Name = 0;
    memset(&akB[33].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[34].pFilename = "lighting\\2x\\p\\AD.p.hlsl";
    akB[34].pMacros[0].Name = "LIGHTS";
    akB[34].pMacros[0].Definition = "3";
    akB[34].pMacros[1].Name = "SI";
    akB[34].pMacros[1].Definition = "";
    akB[34].pMacros[2].Name = "PROJ_SHADOW";
    akB[34].pMacros[2].Definition = "";
    akB[34].pMacros[3].Name = 0;
    memset(&akB[34].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akB[35].pFilename = "lighting\\2x\\p\\DiffusePt.p.hlsl";
    akB[35].pMacros[0].Name = "LIGHTS";
    akB[35].pMacros[0].Definition = "2";
    akB[35].pMacros[1].Name = 0;
    memset(&akB[35].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[36].pFilename = "lighting\\2x\\p\\DiffusePt.p.hlsl";
    akB[36].pMacros[0].Name = "LIGHTS";
    akB[36].pMacros[0].Definition = "3";
    akB[36].pMacros[1].Name = 0;
    memset(&akB[36].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[37].pFilename = "lighting\\2x\\p\\Specular.p.hlsl";
    akB[37].pMacros[0].Name = 0;
    memset(&akB[37].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akB[38].pFilename = "lighting\\2x\\p\\Specular.p.hlsl";
    akB[38].pMacros[0].Name = "HAIR";
    akB[38].pMacros[0].Definition = "";
    akB[38].pMacros[1].Name = 0;
    memset(&akB[38].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[39].pFilename = "lighting\\2x\\p\\Specular.p.hlsl";
    akB[39].pMacros[0].Name = "PROJ_SHADOW";
    akB[39].pMacros[0].Definition = "";
    akB[39].pMacros[1].Name = 0;
    memset(&akB[39].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[40].pFilename = "lighting\\2x\\p\\Specular.p.hlsl";
    akB[40].pMacros[0].Name = "PROJ_SHADOW";
    akB[40].pMacros[0].Definition = "";
    akB[40].pMacros[1].Name = "HAIR";
    akB[40].pMacros[1].Definition = "";
    akB[40].pMacros[2].Name = 0;
    memset(&akB[40].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[41].pFilename = "lighting\\2x\\p\\Specular.p.hlsl";
    akB[41].pMacros[0].Name = "POINT";
    akB[41].pMacros[0].Definition = "";
    akB[41].pMacros[1].Name = 0;
    memset(&akB[41].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[42].pFilename = "lighting\\2x\\p\\Specular.p.hlsl";
    akB[42].pMacros[0].Name = "POINT";
    akB[42].pMacros[0].Definition = "";
    akB[42].pMacros[1].Name = "HAIR";
    akB[42].pMacros[1].Definition = "";
    akB[42].pMacros[2].Name = 0;
    memset(&akB[42].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[43].pFilename = "lighting\\2x\\p\\EnvMap.p.hlsl";
    akB[43].pMacros[0].Name = 0;
    memset(&akB[43].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akB[44].pFilename = "lighting\\2x\\p\\EnvMap.p.hlsl";
    akB[44].pMacros[0].Name = "WINDOW";
    akB[44].pMacros[0].Definition = "";
    akB[44].pMacros[1].Name = 0;
    memset(&akB[44].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[45].pFilename = "lighting\\2x\\p\\EnvMap.p.hlsl";
    akB[45].pMacros[0].Name = "EYE";
    akB[45].pMacros[0].Definition = 0;
    akB[45].pMacros[1].Name = 0;
    memset(&akB[45].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[46].pFilename = "lighting\\2x\\p\\decal.p.hlsl";
    akB[46].pMacros[0].Name = "DECAL";
    akB[46].pMacros[0].Definition = "";
    akB[46].pMacros[1].Name = "MAXDECALS";
    akB[46].pMacros[1].Definition = szBuf0;
    akB[46].pMacros[2].Name = 0;
    memset(&akB[46].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[47].pFilename = "lighting\\2x\\p\\decal.p.hlsl";
    akB[47].pMacros[0].Name = "DECAL";
    akB[47].pMacros[0].Definition = "";
    akB[47].pMacros[1].Name = "ALPHA";
    akB[47].pMacros[1].Definition = "";
    akB[47].pMacros[2].Name = "MAXDECALS";
    akB[47].pMacros[2].Definition = szBuf0;
    akB[47].pMacros[3].Name = 0;
    memset(&akB[47].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akB[48].pFilename = "lighting\\2x\\p\\land.p.hlsl";
    akB[48].pMacros[0].Name = "PROJ_SHADOW";
    akB[48].pMacros[0].Definition = "";
    akB[48].pMacros[1].Name = 0;
    memset(&akB[48].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[49].pFilename = "lighting\\2x\\p\\land.p.hlsl";
    akB[49].pMacros[0].Name = "PROJ_SHADOW";
    akB[49].pMacros[0].Definition = "";
    akB[49].pMacros[1].Name = "LANDALPHA";
    akB[49].pMacros[1].Definition = "";
    akB[49].pMacros[2].Name = 0;
    memset(&akB[49].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[50].pFilename = "lighting\\2x\\p\\landlighting.p.hlsl";
    akB[50].pMacros[0].Name = "DIFF";
    akB[50].pMacros[0].Definition = "";
    akB[50].pMacros[1].Name = "PTLIGHT";
    akB[50].pMacros[1].Definition = "";
    akB[50].pMacros[2].Name = 0;
    memset(&akB[50].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[51].pFilename = "lighting\\2x\\p\\landlighting.p.hlsl";
    akB[51].pMacros[0].Name = "SPECULAR";
    akB[51].pMacros[0].Definition = "";
    akB[51].pMacros[1].Name = 0;
    memset(&akB[51].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[52].pFilename = 0;
    memset(&akB[52].pMacros[0].Name, 0, BSSHADER_MACRO_TAIL(0, Name));
    akB[53].pFilename = "lighting\\2x\\p\\landlighting.p.hlsl";
    akB[53].pMacros[0].Name = "LANDALPHA";
    akB[53].pMacros[0].Definition = "";
    akB[53].pMacros[1].Name = "DIFF";
    akB[53].pMacros[1].Definition = "";
    akB[53].pMacros[2].Name = "PTLIGHT";
    akB[53].pMacros[2].Definition = "";
    akB[53].pMacros[3].Name = 0;
    memset(&akB[53].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akB[54].pFilename = "lighting\\2x\\p\\landlighting.p.hlsl";
    akB[54].pMacros[0].Name = "LANDALPHA";
    akB[54].pMacros[0].Definition = "";
    akB[54].pMacros[1].Name = "SPECULAR";
    akB[54].pMacros[1].Definition = "";
    akB[54].pMacros[2].Name = 0;
    memset(&akB[54].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[55].pFilename = 0;
    memset(&akB[55].pMacros[0].Name, 0, BSSHADER_MACRO_TAIL(0, Name));
    akB[56].pFilename = "lighting\\2x\\p\\landlighting.p.hlsl";
    akB[56].pMacros[0].Name = "SPECULAR";
    akB[56].pMacros[0].Definition = "";
    akB[56].pMacros[1].Name = "PROJ_SHADOW";
    akB[56].pMacros[1].Definition = "";
    akB[56].pMacros[2].Name = 0;
    memset(&akB[56].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[57].pFilename = "lighting\\2x\\p\\landlighting.p.hlsl";
    akB[57].pMacros[0].Name = "LANDALPHA";
    akB[57].pMacros[0].Definition = "";
    akB[57].pMacros[1].Name = "SPECULAR";
    akB[57].pMacros[1].Definition = "";
    akB[57].pMacros[2].Name = "PROJ_SHADOW";
    akB[57].pMacros[2].Definition = "";
    akB[57].pMacros[3].Name = 0;
    memset(&akB[57].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akB[58].pFilename = "lighting\\2x\\p\\depthmap.p.hlsl";
    akB[58].pMacros[0].Name = "DEPTHMAP";
    akB[58].pMacros[0].Definition = "";
    akB[58].pMacros[1].Name = 0;
    memset(&akB[58].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[59].pFilename = "lighting\\2x\\p\\depthmap.p.hlsl";
    akB[59].pMacros[0].Name = "DEPTHMAP";
    akB[59].pMacros[0].Definition = "";
    akB[59].pMacros[1].Name = "ALPHATEST";
    akB[59].pMacros[1].Definition = "";
    akB[59].pMacros[2].Name = 0;
    memset(&akB[59].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[60].pFilename = "lighting\\2x\\p\\depthmap.p.hlsl";
    akB[60].pMacros[0].Name = "DEPTHMAP";
    akB[60].pMacros[0].Definition = "";
    akB[60].pMacros[1].Name = "SKIN";
    akB[60].pMacros[1].Definition = "";
    akB[60].pMacros[2].Name = 0;
    memset(&akB[60].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[61].pFilename = "lighting\\2x\\p\\depthmap.p.hlsl";
    akB[61].pMacros[0].Name = "DEPTHMAP";
    akB[61].pMacros[0].Definition = "";
    akB[61].pMacros[1].Name = "SKIN";
    akB[61].pMacros[1].Definition = "";
    akB[61].pMacros[2].Name = "ALPHATEST";
    akB[61].pMacros[2].Definition = "";
    akB[61].pMacros[3].Name = 0;
    memset(&akB[61].pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    akB[62].pFilename = "lighting\\2x\\p\\depthmap.p.hlsl";
    akB[62].pMacros[0].Name = "DEPTHMAP";
    akB[62].pMacros[0].Definition = "";
    akB[62].pMacros[1].Name = "WATERDEPTH";
    akB[62].pMacros[1].Definition = "";
    akB[62].pMacros[2].Name = 0;
    memset(&akB[62].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[63].pFilename = "lighting\\2x\\p\\renderNormals.p.hlsl";
    akB[63].pMacros[0].Name = 0;
    memset(&akB[63].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akB[64].pFilename = "lighting\\2x\\p\\renderNormals.p.hlsl";
    akB[64].pMacros[0].Name = "FIRE";
    akB[64].pMacros[0].Definition = "";
    akB[64].pMacros[1].Name = 0;
    memset(&akB[64].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[65].pFilename = "lighting\\2x\\p\\renderNormals.p.hlsl";
    akB[65].pMacros[0].Name = "CLEAR";
    akB[65].pMacros[0].Definition = "";
    akB[65].pMacros[1].Name = 0;
    memset(&akB[65].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[66].pFilename = "lighting\\2x\\p\\land.p.hlsl";
    akB[66].pMacros[0].Name = 0;
    memset(&akB[66].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akB[67].pFilename = "lighting\\2x\\p\\land.p.hlsl";
    akB[67].pMacros[0].Name = "LANDALPHA";
    akB[67].pMacros[0].Definition = "";
    akB[67].pMacros[1].Name = 0;
    memset(&akB[67].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    akB[68].pFilename = "lighting\\2x\\p\\land.p.hlsl";
    akB[68].pMacros[0].Name = "LANDALPHA";
    akB[68].pMacros[0].Definition = "";
    akB[68].pMacros[1].Name = "LANDLO";
    akB[68].pMacros[1].Definition = "";
    akB[68].pMacros[2].Name = 0;
    memset(&akB[68].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
#endif
    akB[68 + SLS2_LANDLO].pFilename = "lighting\\2x\\p\\land.p.hlsl";
    akB[68 + SLS2_LANDLO].pMacros[0].Name = "SI";
    akB[68 + SLS2_LANDLO].pMacros[0].Definition = "";
    akB[68 + SLS2_LANDLO].pMacros[1].Name = 0;
    memset(&akB[68 + SLS2_LANDLO].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[69 + SLS2_LANDLO].pFilename = "lighting\\2x\\p\\land.p.hlsl";
    akB[69 + SLS2_LANDLO].pMacros[0].Name = "LANDALPHA";
    akB[69 + SLS2_LANDLO].pMacros[0].Definition = "";
    akB[69 + SLS2_LANDLO].pMacros[1].Name = "SI";
    akB[69 + SLS2_LANDLO].pMacros[1].Definition = "";
    akB[69 + SLS2_LANDLO].pMacros[2].Name = 0;
    memset(&akB[69 + SLS2_LANDLO].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[70 + SLS2_LANDLO].pFilename = "lighting\\2x\\p\\land.p.hlsl";
    akB[70 + SLS2_LANDLO].pMacros[0].Name = "PTLIGHT";
    akB[70 + SLS2_LANDLO].pMacros[0].Definition = "";
    akB[70 + SLS2_LANDLO].pMacros[1].Name = 0;
    memset(&akB[70 + SLS2_LANDLO].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[71 + SLS2_LANDLO].pFilename = "lighting\\2x\\p\\land.p.hlsl";
    akB[71 + SLS2_LANDLO].pMacros[0].Name = "LANDALPHA";
    akB[71 + SLS2_LANDLO].pMacros[0].Definition = "";
    akB[71 + SLS2_LANDLO].pMacros[1].Name = "PTLIGHT";
    akB[71 + SLS2_LANDLO].pMacros[1].Definition = "";
    akB[71 + SLS2_LANDLO].pMacros[2].Name = 0;
    memset(&akB[71 + SLS2_LANDLO].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    akB[72 + SLS2_LANDLO].pFilename = "lighting\\2x\\p\\localMap.p.hlsl";
    akB[72 + SLS2_LANDLO].pMacros[0].Name = 0;
    memset(&akB[72 + SLS2_LANDLO].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akB[73 + SLS2_LANDLO].pFilename = "lighting\\2x\\p\\localMap.p.hlsl";
    akB[73 + SLS2_LANDLO].pMacros[0].Name = "CLEAR";
    akB[73 + SLS2_LANDLO].pMacros[0].Definition = "";
    akB[73 + SLS2_LANDLO].pMacros[1].Name = 0;
    memset(&akB[73 + SLS2_LANDLO].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[74 + SLS2_LANDLO].pFilename = "lighting\\1x\\p\\texEffect.p.hlsl";
    akB[74 + SLS2_LANDLO].pMacros[0].Name = "HQ";
    akB[74 + SLS2_LANDLO].pMacros[0].Definition = "";
    akB[74 + SLS2_LANDLO].pMacros[1].Name = 0;
    memset(&akB[74 + SLS2_LANDLO].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akB[75 + SLS2_LANDLO].pFilename = "lighting\\2x\\p\\SimpleShadow.p.hlsl";
    akB[75 + SLS2_LANDLO].pMacros[0].Name = "SHADOWMAP";
    akB[75 + SLS2_LANDLO].pMacros[0].Definition = "";
    akB[75 + SLS2_LANDLO].pMacros[1].Name = "DEPTHBIAS";
    akB[75 + SLS2_LANDLO].pMacros[1].Definition = "-0.1";
    akB[75 + SLS2_LANDLO].pMacros[2].Name = "SAMPLE";
    akB[75 + SLS2_LANDLO].pMacros[2].Definition = "1";
    akB[75 + SLS2_LANDLO].pMacros[3].Name = "PASSES";
    akB[75 + SLS2_LANDLO].pMacros[3].Definition = "1";
    akB[75 + SLS2_LANDLO].pMacros[4].Name = 0;
    memset(&akB[75 + SLS2_LANDLO].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akB[76 + SLS2_LANDLO].pFilename = "lighting\\2x\\p\\SimpleShadow.p.hlsl";
    akB[76 + SLS2_LANDLO].pMacros[0].Name = "SHADOWMAP";
    akB[76 + SLS2_LANDLO].pMacros[0].Definition = "";
    akB[76 + SLS2_LANDLO].pMacros[1].Name = "DEPTHBIAS";
    akB[76 + SLS2_LANDLO].pMacros[1].Definition = "-0.1";
    akB[76 + SLS2_LANDLO].pMacros[2].Name = "SAMPLE";
    akB[76 + SLS2_LANDLO].pMacros[2].Definition = "1";
    akB[76 + SLS2_LANDLO].pMacros[3].Name = "PASSES";
    akB[76 + SLS2_LANDLO].pMacros[3].Definition = "1";
    akB[76 + SLS2_LANDLO].pMacros[4].Name = "ALPHATEST";
    akB[76 + SLS2_LANDLO].pMacros[4].Definition = "";
    akB[76 + SLS2_LANDLO].pMacros[5].Name = 0;
    memset(&akB[76 + SLS2_LANDLO].pMacros[5].Definition, 0, BSSHADER_MACRO_TAIL(5, Definition));
    akB[77 + SLS2_LANDLO].pFilename = "lighting\\2x\\p\\SimpleShadow.p.hlsl";
    akB[77 + SLS2_LANDLO].pMacros[0].Name = "SHADOWMAP";
    akB[77 + SLS2_LANDLO].pMacros[0].Definition = "";
    akB[77 + SLS2_LANDLO].pMacros[1].Name = "DEPTHBIAS";
    akB[77 + SLS2_LANDLO].pMacros[1].Definition = "-0.1";
    akB[77 + SLS2_LANDLO].pMacros[2].Name = "SAMPLE";
    akB[77 + SLS2_LANDLO].pMacros[2].Definition = "4";
    akB[77 + SLS2_LANDLO].pMacros[3].Name = "PASSES";
    akB[77 + SLS2_LANDLO].pMacros[3].Definition = "1";
    akB[77 + SLS2_LANDLO].pMacros[4].Name = 0;
    memset(&akB[77 + SLS2_LANDLO].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akB[78 + SLS2_LANDLO].pFilename = "lighting\\2x\\p\\SimpleShadow.p.hlsl";
    akB[78 + SLS2_LANDLO].pMacros[0].Name = "SHADOWMAP";
    akB[78 + SLS2_LANDLO].pMacros[0].Definition = "";
    akB[78 + SLS2_LANDLO].pMacros[1].Name = "DEPTHBIAS";
    akB[78 + SLS2_LANDLO].pMacros[1].Definition = "-0.1";
    akB[78 + SLS2_LANDLO].pMacros[2].Name = "SAMPLE";
    akB[78 + SLS2_LANDLO].pMacros[2].Definition = "4";
    akB[78 + SLS2_LANDLO].pMacros[3].Name = "PASSES";
    akB[78 + SLS2_LANDLO].pMacros[3].Definition = "1";
    akB[78 + SLS2_LANDLO].pMacros[4].Name = "ALPHATEST";
    akB[78 + SLS2_LANDLO].pMacros[4].Definition = "";
    akB[78 + SLS2_LANDLO].pMacros[5].Name = 0;
    memset(&akB[78 + SLS2_LANDLO].pMacros[5].Definition, 0, BSSHADER_MACRO_TAIL(5, Definition));
    akB[79 + SLS2_LANDLO].pFilename = "lighting\\2x\\p\\SimpleShadow.p.hlsl";
    akB[79 + SLS2_LANDLO].pMacros[0].Name = "SHADOWMAP";
    akB[79 + SLS2_LANDLO].pMacros[0].Definition = "";
    akB[79 + SLS2_LANDLO].pMacros[1].Name = "DEPTHBIAS";
    akB[79 + SLS2_LANDLO].pMacros[1].Definition = "-0.1";
    akB[79 + SLS2_LANDLO].pMacros[2].Name = "SAMPLE";
    akB[79 + SLS2_LANDLO].pMacros[2].Definition = "4";
    akB[79 + SLS2_LANDLO].pMacros[3].Name = "PASSES";
    akB[79 + SLS2_LANDLO].pMacros[3].Definition = "2";
    akB[79 + SLS2_LANDLO].pMacros[4].Name = 0;
    memset(&akB[79 + SLS2_LANDLO].pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    akB[80 + SLS2_LANDLO].pFilename = "lighting\\2x\\p\\SimpleShadow.p.hlsl";
    akB[80 + SLS2_LANDLO].pMacros[0].Name = "SHADOWMAP";
    akB[80 + SLS2_LANDLO].pMacros[0].Definition = "";
    akB[80 + SLS2_LANDLO].pMacros[1].Name = "DEPTHBIAS";
    akB[80 + SLS2_LANDLO].pMacros[1].Definition = "-0.1";
    akB[80 + SLS2_LANDLO].pMacros[2].Name = "SAMPLE";
    akB[80 + SLS2_LANDLO].pMacros[2].Definition = "4";
    akB[80 + SLS2_LANDLO].pMacros[3].Name = "PASSES";
    akB[80 + SLS2_LANDLO].pMacros[3].Definition = "2";
    akB[80 + SLS2_LANDLO].pMacros[4].Name = "ALPHATEST";
    akB[80 + SLS2_LANDLO].pMacros[4].Definition = "";
    akB[80 + SLS2_LANDLO].pMacros[5].Name = 0;
    memset(&akB[80 + SLS2_LANDLO].pMacros[5].Definition, 0, BSSHADER_MACRO_TAIL(5, Definition));
    char ptempFName[0x104];
    char pcacheFName
[0x104];
    for (SInt32 i = 0; i < 0x2f; ++i)
    {
        if (akA[i].pFilename)
        {
            BSShader::MakePath(akA[i].pFilename, ptempFName);
            sprintf(pcacheFName
, "SLS1%03i.pso", i);
            ShadowLightShader::pPixelShader[i] = BSShader::CompilePixelShaderHLSL(ptempFName, akA[i].pMacros, "ps_2_0", pcacheFName
, 0, 1);
        }
    }
    SInt32 iQuality = BSShaderManager::eShaderLevel;
    if (iQuality >= 2)
    {
#if OBLIVION_VERSION < OBLIVION_1_1_511
        // 1.0 points the shadow DEPTHBIAS macros at iQuality's bytes for ps_2_b / ps_3_0 alternates.
        if (g_uiShaderModelAlternate == 6 || g_uiShaderModelAlternate == 4)
        {
            for (SInt32 i = 75; i < 81; ++i)
                akB[i].pMacros[1].Definition = (const char*)&iQuality;
        }
#endif
        for (SInt32 i = 0; i < 0x51 + SLS2_LANDLO; ++i)
        {
            if (!akB[i].pFilename)
                ShadowLightShader::pPixelShader[0x2f + i] = 0;
            else
            {
                if (i > 0x4c + SLS2_LANDLO && iQuality < 5)
                    continue;
                BSShader::MakePath(akB[i].pFilename, ptempFName);
                sprintf(pcacheFName
, "SLS2%03i.pso", i);
                ShadowLightShader::pPixelShader[0x2f + i] = BSShader::CompilePixelShaderHLSL(ptempFName, akB[i].pMacros, "ps_2_0", pcacheFName
, 0, 1);
            }
        }
    }
}

// Values handed to the slot 25 setter.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007D1C60 XB1.2.1 0x826E4598 PC1.2 0x007E0A90 PC1.1 0x0087A770 PC1.0 0x0087A5A0 XB1.0 ?.
void ShadowLightShader::ClearPassStages()
{
    for (SInt32 i = 0; i < BSSM_SHADOWLIGHT_PASS_COUNT; i++)
        ClearPass(ShadowLightShader::spPass[i]);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007C8710 XB1.2.1 0x826E44C8 PC1.2 0x007D74B0 PC1.1 0x00870C00 PC1.0 0x008709F0 XB1.0 ?.
void ShadowLightShader::ReloadShaders()
{
    LoadShaders();
    PresetZOnlyPasses_1x();
    PresetAmbientPasses_1x();
    PresetAmbDiffTexPasses_1x();
    PresetAmbDiffDirAndPtPasses_1x();
    PresetDiffuseLightPasses_1x();
    PresetTexturePasses_1x();
    PresetSpecularPasses_1x();
    PresetEnvMapPasses_1x();
    PresetFogPasses_1x();
    PresetTextureEffectPasses_1x();
    if (BSShaderManager::eShaderLevel >= 2)
    {
        PresetADPasses_2x();
        PresetADTPasses_2x();
        PresetADTSShadowPasses_2x();
        PresetADTSPasses_2x();
        PresetDiffusePtPasses_2x();
        PresetSpecularPasses_2x();
        PresetEnvMapPasses_2x();
        PresetLandscape_2x();
        PresetRenderNormalsPasses_2x();
        PresetDepthPasses_2x();
        PresetTextureEffectPasses_2x();
    }
    else
        PresetLandscape_1x();
}

// GLOBAL PC1.2.1 0x00B45560 XB1.2.1 ? PC1.2 0x00BA10E0 PC1.1 0x00B6B6B8 PC1.0 0x00B51A38 XB1.0 ?. Name src: inferred
D3DXMATRIX g_kShadowLightMatrix;

// Name src: inferred.
// FUNCTION PC1.2.1 0x007C8680 XB1.2.1 ? PC1.2 0x007D7420 PC1.1 0x00870B70 PC1.0 0x00870960 XB1.0 ?.
void SetShadowLightMatrix(const NiTransform* apTransform)
{
    D3DXMATRIX kMatrix;
    kMatrix._11 = apTransform->m_Rotate.GetEntry(0, 0);
    kMatrix._12 = apTransform->m_Rotate.GetEntry(0, 1);
    kMatrix._13 = apTransform->m_Rotate.GetEntry(0, 2);
    kMatrix._14 = apTransform->m_Translate.x;
    kMatrix._21 = apTransform->m_Rotate.GetEntry(1, 0);
    kMatrix._22 = apTransform->m_Rotate.GetEntry(1, 1);
    kMatrix._23 = apTransform->m_Rotate.GetEntry(1, 2);
    kMatrix._24 = apTransform->m_Translate.y;
    kMatrix._31 = apTransform->m_Rotate.GetEntry(2, 0);
    kMatrix._32 = apTransform->m_Rotate.GetEntry(2, 1);
    kMatrix._33 = apTransform->m_Rotate.GetEntry(2, 2);
    kMatrix._34 = apTransform->m_Translate.z;
    kMatrix._41 = 0.0f;
    kMatrix._42 = 0.0f;
    kMatrix._43 = 0.0f;
    kMatrix._44 = apTransform->m_fScale;
    g_kShadowLightMatrix = kMatrix;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007D1170 XB1.2.1 0x826E9E60 PC1.2 0x007DFFA0 PC1.1 0x00879C50 PC1.0 0x00879A80 XB1.0 ?.
bool ShadowLightShader::LoadStagesAndPasses()
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    for (UInt32 i = 0; i < 0x1A2; i++)
#else
    for (UInt32 i = 0; i < BSSM_SHADOWLIGHT_PASS_COUNT; i++)
#endif
    {
        ShadowLightShader::spPass[i] = NiD3DPass::CreateNewPass();
        ShadowLightShader::spPass[i]->SetVertexShader(ShadowLightShader::pVertexShader[0]);
    }
    PresetZOnlyPasses_1x();
    PresetAmbientPasses_1x();
    PresetAmbDiffTexPasses_1x();
    PresetAmbDiffDirAndPtPasses_1x();
    PresetDiffuseLightPasses_1x();
    PresetTexturePasses_1x();
    PresetSpecularPasses_1x();
    PresetEnvMapPasses_1x();
    PresetFogPasses_1x();
    PresetTextureEffectPasses_1x();
    if (BSShaderManager::eShaderLevel >= 2)
    {
        PresetADPasses_2x();
        PresetADTPasses_2x();
        PresetADTSShadowPasses_2x();
        PresetADTSPasses_2x();
        PresetDiffusePtPasses_2x();
        PresetSpecularPasses_2x();
        PresetEnvMapPasses_2x();
        PresetLandscape_2x();
        PresetRenderNormalsPasses_2x();
        PresetDepthPasses_2x();
        PresetTextureEffectPasses_2x();
    }
    else
    {
        PresetLandscape_1x();
    }
    return true;
}

// Cached shader constant map entries and constant data of the shadow light shaders.
#define SLMAP(p) ((NiD3DShaderConstantMap*)(p).m_pObject)
// GLOBAL PC1.2.1 0x00B44ED0 XB1.2.1 ? PC1.2 0x00BA0A50 PC1.1 0x00B6B030 PC1.0 0x00B513B0 XB1.0 ?. Name src: inferred
float g_SL_00B44ED0;
// GLOBAL PC1.2.1 0x00B44ED4 XB1.2.1 ? PC1.2 0x00BA0A54 PC1.1 0x00B6B034 PC1.0 0x00B513B4 XB1.0 ?. Name src: inferred
float g_SL_00B44ED4;
// GLOBAL PC1.2.1 0x00B44ED8 XB1.2.1 ? PC1.2 0x00BA0A58 PC1.1 0x00B6B038 PC1.0 0x00B513B8 XB1.0 ?. Name src: inferred
float g_SL_00B44ED8[1];
// GLOBAL PC1.2.1 0x00B44EDC XB1.2.1 ? PC1.2 0x00BA0A5C PC1.1 0x00B6B03C PC1.0 0x00B513BC XB1.0 ?. Name src: inferred
float g_fSceneSkySunValue;
// GLOBAL PC1.2.1 0x00B44EE0 XB1.2.1 ? PC1.2 0x00BA0A60 PC1.1 0x00B6B040 PC1.0 0x00B513C0 XB1.0 ?. Name src: inferred
float g_fSceneSkyGlowValue;
D3DXVECTOR4 ShadowLightShader::ShadowProjData;
D3DXVECTOR4 ShadowLightShader::ShadowProjTransform;
NiColorA ShadowLightShader::pEyePosition;
NiColorA ShadowLightShader::pEyeVector;
NiColorA ShadowLightShader::pWorldBoundCenter;
NiColorA ShadowLightShader::FillColor;
NiColorA ShadowLightShader::RimColor;
NiColorA ShadowLightShader::fVars;
NiColorA ShadowLightShader::TexEffectFogColor;
NiColorA ShadowLightShader::TexEffectFogParam;
D3DXMATRIX ShadowLightShader::ShadowProjMatrix;
// GLOBAL PC1.2.1 0x00B45498 XB1.2.1 ? PC1.2 0x00BA1018 PC1.1 0x00B6B638 PC1.0 0x00B519B8 XB1.0 ?. Name src: inferred
D3DXMATRIX g_kShadowLightViewProj;
// GLOBAL PC1.2.1 0x00B4615C XB1.2.1 ? PC1.2 0x00BA1CDC PC1.1 0x00B6C110 PC1.0 0x00B52158 XB1.0 ?. Name src: inferred
float g_afDecalCount[4];
// GLOBAL PC1.2.1 0x00B46298 XB1.2.1 ? PC1.2 0x00BA1E18 PC1.1 0x00B6C480 PC1.0 0x00B524C8 XB1.0 ?. Name src: inferred
float g_afDecalProjections[128];

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007CC280 XB1.2.1 0x826E8998 PC1.2 0x007DB0B0 PC1.1 0x00874800 PC1.0 0x008745F0 XB1.0 ?.
void ShadowLightShader::CreateConstantMaps()
{
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddPredefinedEntry("WorldViewProjTranspose", 0x20000009, 0, "");
        m_spVertexConstantMap->AddPredefinedEntry("SkinWorldViewProjTranspose", 0x20000009, 1, "");
        m_spVertexConstantMap->AddEntry("ShadowProj", 0x10000009, 0, 0x1c, 4, "", 0x40, 4, &g_kShadowLightMatrix, false);
        m_spVertexConstantMap->AddEntry("SkinWorldTranspose", 0x10000009, 0, 9, 4, "", 0x40, 4, &ShadowLightShader::ShadowProjMatrix, false);
        m_spVertexConstantMap->AddEntry("WorldTranspose", 0x10000009, 0, 8, 4, "", 0x40, 4, &g_kShadowLightViewProj, false);
        m_spVertexConstantMap->AddEntry("ShadowProjData", 0x10000007, 0, 0x20, 1, "", 0x10, 4, &ShadowLightShader::ShadowProjData, false);
        m_spVertexConstantMap->AddEntry("ShadowProjTransform", 0x10000007, 0, 0x21, 1, "", 0x10, 4, &ShadowLightShader::ShadowProjTransform, false);
        m_spVertexConstantMap->AddEntry("HighDetailRange", 0x10000007, 0, 0xc, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[32], false);
        m_spVertexConstantMap->AddEntry("DirectronalLightDir0", 0x10000007, 0, 0xd, 1, "", 0x10, 4, &g_akShadowLightLightDirs[0].r, false);
        m_spVertexConstantMap->AddEntry("DirectronalLightDir1", 0x10000007, 0, 0xe, 1, "", 0x10, 4, &g_akShadowLightLightDirs[1].r, false);
        m_spVertexConstantMap->AddEntry("PointLightPos0", 0x10000007, 0, 0x10, 1, "", 0x10, 4, &ShadowLightShader::pLightData[0].r, false);
        m_spVertexConstantMap->AddEntry("PointLightPos1", 0x10000007, 0, 0x11, 1, "", 0x10, 4, &ShadowLightShader::pLightData[1], false);
        m_spVertexConstantMap->AddEntry("PointLightPos2", 0x10000007, 0, 0x12, 1, "", 0x10, 4, &ShadowLightShader::pLightData[2], false);
        m_spVertexConstantMap->AddEntry("DiffuseColor0", 0x10000007, 0, 0x13, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[1], false);
        m_spVertexConstantMap->AddEntry("DiffuseColor1", 0x10000007, 0, 0x14, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[2], false);
        m_spVertexConstantMap->AddEntry("DiffuseColor2", 0x10000007, 0, 0x15, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[3], false);
        m_spVertexConstantMap->AddEntry("FogParam | ShadowVolumeFatness", 0x10000007, 0, 0x17, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[26], false);
        m_spVertexConstantMap->AddEntry("FogColor | ShadowVolumeExtrudeDistance", 0x10000007, 0, 0x18, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[27], false);
        m_spVertexConstantMap->AddEntry("EyePosition", 0x10000007, 0, 0x19, 1, "", 0x10, 4, &ShadowLightShader::pEyePosition, false);
        m_spVertexConstantMap->AddEntry("BoundCenter", 0x10000007, 0, 0x2e, 1, "", 0x10, 4, &ShadowLightShader::pWorldBoundCenter, false);
        m_spVertexConstantMap->AddEntry("LODLandFlags", 0x10000007, 0, 0x2f, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[34], false);
        m_spVertexConstantMap->AddEntry("BoneMatrix3", 0x20000009, 0x120000, 0x2a, 0x36, 0, 0, 0, 0, false);
        m_spVertexConstantMap->AddPredefinedEntry("WorldViewTranspose", 0x20000009, 4, "");
        m_spVertexConstantMap->AddPredefinedEntry("SkinWorldViewTranspose", 0x20000009, 5, "");
        m_spVertexConstantMap->AddEntry("Time", 0x10000004, 0, 0x16, 1, "", 4, 4, &g_fSceneSkyGlowValue, false);
        NiD3DShaderConstantMapEntry* pkEntry = m_spVertexConstantMap->GetEntry("WorldViewProjTranspose");
        ShadowLightShader::pVertexConstantMapEntry[0] = pkEntry;
        ShadowLightShader::pVertexConstantMapEntry[1] = m_spVertexConstantMap->GetEntry("WorldTranspose");
        ShadowLightShader::pVertexConstantMapEntry[20] = m_spVertexConstantMap->GetEntry("SkinWorldTranspose");
        ShadowLightShader::pVertexConstantMapEntry[2] = m_spVertexConstantMap->GetEntry("SkinWorldViewProjTranspose");
        ShadowLightShader::pVertexConstantMapEntry[3] = m_spVertexConstantMap->GetEntry("ShadowProj");
        ShadowLightShader::pVertexConstantMapEntry[4] = m_spVertexConstantMap->GetEntry("ShadowProjData");
        ShadowLightShader::pVertexConstantMapEntry[5] = m_spVertexConstantMap->GetEntry("ShadowProjTransform");
        ShadowLightShader::pVertexConstantMapEntry[24] = m_spVertexConstantMap->GetEntry("HighDetailRange");
        ShadowLightShader::pVertexConstantMapEntry[6] = m_spVertexConstantMap->GetEntry("DirectronalLightDir0");
        ShadowLightShader::pVertexConstantMapEntry[7] = m_spVertexConstantMap->GetEntry("DirectronalLightDir1");
        ShadowLightShader::pVertexConstantMapEntry[8] = m_spVertexConstantMap->GetEntry("DirectronalLightDir2");
        ShadowLightShader::pVertexConstantMapEntry[9] = m_spVertexConstantMap->GetEntry("DirectronalLightDir3");
        ShadowLightShader::pVertexConstantMapEntry[10] = m_spVertexConstantMap->GetEntry("PointLightPos0");
        ShadowLightShader::pVertexConstantMapEntry[11] = m_spVertexConstantMap->GetEntry("PointLightPos1");
        ShadowLightShader::pVertexConstantMapEntry[12] = m_spVertexConstantMap->GetEntry("PointLightPos2");
        ShadowLightShader::pVertexConstantMapEntry[13] = m_spVertexConstantMap->GetEntry("PointLightPos3");
        ShadowLightShader::pVertexConstantMapEntry[14] = m_spVertexConstantMap->GetEntry("FogParam | ShadowVolumeFatness");
        ShadowLightShader::pVertexConstantMapEntry[15] = m_spVertexConstantMap->GetEntry("FogColor | ShadowVolumeExtrudeDistance");
        ShadowLightShader::pVertexConstantMapEntry[16] = m_spVertexConstantMap->GetEntry("EyePosition");
        ShadowLightShader::pVertexConstantMapEntry[17] = m_spVertexConstantMap->GetEntry("BoneMatrix3");
        ShadowLightShader::pVertexConstantMapEntry[21] = m_spVertexConstantMap->GetEntry("WorldViewTranspose");
        ShadowLightShader::pVertexConstantMapEntry[22] = m_spVertexConstantMap->GetEntry("SkinWorldViewTranspose");
        ShadowLightShader::pVertexConstantMapEntry[23] = m_spVertexConstantMap->GetEntry("Time");
        ShadowLightShader::pVertexConstantMapEntry[25] = m_spVertexConstantMap->GetEntry("BoundCenter");
        ShadowLightShader::pVertexConstantMapEntry[26] = m_spVertexConstantMap->GetEntry("LODLandFlags");
        if (BSShaderManager::eShaderLevel >= 2)
        {
            m_spVertexConstantMap->AddEntry("DecalCount", 0x10000007, 0, 0x1e, 1, "", 0x10, 4, g_afDecalCount, false);
            ShadowLightShader::pVertexConstantMapEntry[18] = m_spVertexConstantMap->GetEntry("DecalCount");
            m_spVertexConstantMap->AddEntry("decal fade", 0x10000009, 0, 0x1f, 8, "", 0x80, 4, &g_akDecalFade[0].r, false);
            g_SLEntry_00B45084 = m_spVertexConstantMap->GetEntry("decal fade");
            m_spVertexConstantMap->AddEntry("decal proj", 0x10000009, 0, 0x28, 0x20, "", 0x200, 4, g_afDecalProjections, false);
            g_SLEntry_00B44F8C = m_spVertexConstantMap->GetEntry("decal proj");
        }
        spDefaultVertexConstantMap = m_spVertexConstantMap;
    }
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("eye dir", 0x10000007, 0, 0, 1, "", 0x10, 4, &ShadowLightShader::pEyeVector, false);
        m_spPixelConstantMap->AddEntry("Ambient Color", 0x10000007, 0, 1, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[0].r, false);
        m_spPixelConstantMap->AddEntry("Light Color 0", 0x10000007, 0, 2, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[1], false);
        m_spPixelConstantMap->AddEntry("Light Color 1", 0x10000007, 0, 3, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[2], false);
        m_spPixelConstantMap->AddEntry("Light Color 2", 0x10000007, 0, 4, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[3], false);
        m_spPixelConstantMap->AddEntry("Light Color 3", 0x10000007, 0, 5, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[4], false);
        m_spPixelConstantMap->AddEntry("Emittance Color", 0x10000007, 0, 6, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[25], false);
        m_spPixelConstantMap->AddEntry("Toggles", 0x10000007, 0, 7, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[31], false);
        m_spPixelConstantMap->AddEntry("HairTint", 0x10000007, 0, 0x18, 1, "", 0x10, 4, ((float*)&BSShaderLightingProperty::pHairTint), false);
        m_spPixelConstantMap->AddEntry("STBBColorConstants", 0x10000007, 0, 0x1a, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[33], false);
        m_spPixelConstantMap->AddEntry("RefractionPower", 0x10000004, 0, 0x19, 1, "", 4, 4, &g_fSceneSkySunValue, false);
        ShadowLightShader::pPixelConstantMapEntry[15] = m_spPixelConstantMap->GetEntry("HairTint");
        NiD3DShaderConstantMapEntry* pkEntry = m_spPixelConstantMap->GetEntry("eye dir");
        ShadowLightShader::pPixelConstantMapEntry[0] = pkEntry;
        ShadowLightShader::pPixelConstantMapEntry[1] = m_spPixelConstantMap->GetEntry("Ambient Color");
        ShadowLightShader::pPixelConstantMapEntry[2] = m_spPixelConstantMap->GetEntry("Light Color 0");
        ShadowLightShader::pPixelConstantMapEntry[3] = m_spPixelConstantMap->GetEntry("Light Color 1");
        ShadowLightShader::pPixelConstantMapEntry[4] = m_spPixelConstantMap->GetEntry("Light Color 2");
        ShadowLightShader::pPixelConstantMapEntry[5] = m_spPixelConstantMap->GetEntry("Light Color 3");
        ShadowLightShader::pPixelConstantMapEntry[6] = m_spPixelConstantMap->GetEntry("Emittance Color");
        ShadowLightShader::pPixelConstantMapEntry[7] = m_spPixelConstantMap->GetEntry("Toggles");
        ShadowLightShader::pPixelConstantMapEntry[16] = m_spPixelConstantMap->GetEntry("RefractionPower");
        if (BSShaderManager::eShaderLevel >= 2)
        {
            m_spPixelConstantMap->AddEntry("DecalCount", 0x10000007, 0, 0xe, 1, "", 0x10, 4, g_afDecalCount, false);
            ShadowLightShader::pPixelConstantMapEntry[14] = m_spPixelConstantMap->GetEntry("DecalCount");
            m_spPixelConstantMap->AddEntry("decal offset", 0x10000009, 0, 0xf, 8, "", 0x80, 4, g_afDecalOffset, false);
            g_SLEntry_00B44F88 = m_spPixelConstantMap->GetEntry("decal offset");
        }
        spDefaultPixelConstantMap = m_spPixelConstantMap;
    }
    if (spTexEffectVConstantMap == 0)
    {
        spTexEffectVConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        SLMAP(spTexEffectVConstantMap)->AddPredefinedEntry("WorldViewProjTranspose", 0x20000009, 0, "");
        SLMAP(spTexEffectVConstantMap)->AddPredefinedEntry("SkinWorldViewProjTranspose", 0x20000009, 4, "");
        SLMAP(spTexEffectVConstantMap)->AddEntry("BoneMatrix3", 0x20000009, 0x120000, 0xe, 0x36, 0, 0, 0, 0, false);
        SLMAP(spTexEffectVConstantMap)->AddEntry("EyePosition", 0x10000007, 0, 8, 1, "", 0x10, 4, &ShadowLightShader::pEyePosition, false);
        SLMAP(spTexEffectVConstantMap)->AddEntry("U Offset", 0x10000004, 0, 9, 1, "", 4, 4, &g_SL_00B44ED0, false);
        SLMAP(spTexEffectVConstantMap)->AddEntry("V Offset", 0x10000004, 0, 0xa, 1, "", 4, 4, &g_SL_00B44ED4, false);
        SLMAP(spTexEffectVConstantMap)->AddEntry("Z scaler", 0x10000004, 0, 0xb, 1, "", 4, 4, g_SL_00B44ED8, false);
        SLMAP(spTexEffectVConstantMap)->AddEntry("FogParam", 0x10000007, 0, 0xc, 1, "", 0x10, 4, &ShadowLightShader::TexEffectFogParam, false);
        SLMAP(spTexEffectVConstantMap)->AddEntry("FogColor", 0x10000007, 0, 0xd, 1, "", 0x10, 4, &ShadowLightShader::TexEffectFogColor, false);
    }
    if (!spTexEffectPConstantMap)
    {
        spTexEffectPConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        SLMAP(spTexEffectPConstantMap)->AddEntry("Fill Color", 0x10000007, 0, 0, 1, "", 0x10, 4, &ShadowLightShader::FillColor, false);
        SLMAP(spTexEffectPConstantMap)->AddEntry("Rim Color", 0x10000007, 0, 1, 1, "", 0x10, 4, &ShadowLightShader::RimColor, false);
        SLMAP(spTexEffectPConstantMap)->AddEntry("fVars", 0x10000007, 0, 2, 1, "", 0x10, 4, &ShadowLightShader::fVars, false);
    }
}

// GLOBAL PC1.2.1 0x00A37CC8 XB1.2.1 0x820BD940 PC1.2 0x00A37D50 PC1.1 0x00A06F1C PC1.0 0x009F61D4 XB1.0 ?. Name src: inferred
float g_fShaderSlotDefaultScale = 30.0f;
extern void SetLightColorSlot(UInt16 ausSlot, NiColorA akValue);

// Type location src: inferred.
struct ShadowLightConstantEntry : public NiRefObject
{
    UInt8 ucEnabled;  // 08. Name src: inferred
};

#define SL_MASK2(i) (g_auiPassTable0[i])
#define SL_MASK3(i) (g_auiPassTable3[i])

// Enables the constant-map entries selected by a pass key's masks.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007D1800 XB1.2.1 0x826EA570 PC1.2 0x007E0630 PC1.1 0x0087A2F0 PC1.0 0x0087A120 XB1.0 ?.
void EnableConstantsForPassKey(UInt16 ausKey)
{
    if (SL_MASK2(ausKey))
    {
        for (UInt32 i = 0; i < 27; i++)
        {
            ShadowLightConstantEntry* pEntry = (ShadowLightConstantEntry*)(NiRefObject*)ShadowLightShader::pVertexConstantMapEntry[i];
            if (pEntry && pEntry->ucEnabled)
                pEntry->ucEnabled = (SL_MASK2(ausKey) & (1 << (i + 1))) == 0;
        }
        NiPointer<ShadowLightShader>* pspShader = (NiPointer<ShadowLightShader>*)&BSShaderManager::GetSDInfo(1)->spShader;
        (*pspShader)->m_spVertexConstantMap->SortByEnabled();
    }
    if (SL_MASK3(ausKey))
    {
        for (int i = 0; i < 17; i++)
        {
            ShadowLightConstantEntry* pEntry = (ShadowLightConstantEntry*)(NiRefObject*)ShadowLightShader::pPixelConstantMapEntry[i];
            if (pEntry && pEntry->ucEnabled)
                pEntry->ucEnabled = (SL_MASK3(ausKey) & (1 << (i + 1))) == 0;
        }
        NiPointer<ShadowLightShader>* pspShader = (NiPointer<ShadowLightShader>*)&BSShaderManager::GetSDInfo(1)->spShader;
        (*pspShader)->m_spPixelConstantMap->SortByEnabled();
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D1C90 XB1.2.1 0x826EABA8 PC1.2 0x007E0AC0 PC1.1 0x0087A7A0 PC1.0 0x0087A5D0 XB1.0 ?.
void ShadowLightShader::UpdateTexEffectConstants(NiGeometry* apGeometry, BSShaderProperty* apProp)
{
    if (!apProp)
        return;
    BSShaderPPLightingProperty::TextureEffectData* pData = ((BSShaderPPLightingProperty*)apProp)->spTexEffectData;
    if (pData)
    {
        ShadowLightShader::FillColor = pData->CurrentFillColor;
        ShadowLightShader::RimColor = pData->CurrentRimColor;
        g_SL_00B44ED0 = pData->fTextureUOffset;
        g_SL_00B44ED4 = pData->fTextureVOffset;
        ShadowLightShader::fVars.r = pData->fEdgeExponent;
        ShadowLightShader::fVars.g = 1.0f;
    }
    ShadowLightShader::TexEffectFogColor = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
    ShadowLightShader::TexEffectFogParam = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
    if (apGeometry)
    {
        NiPropertyState* pState = apGeometry->GetPropertyState();
        BSFogProperty* pFog = (BSFogProperty*)pState->GetAt(NiProperty::FOG);
        if (pFog)
        {
            float fA = pFog->Start;
            float fB = pFog->End;
            if (0.0f != fB || fA != 0.0f)
            {
                NiColor kfogcolor = pFog->GetFogColor();
                ShadowLightShader::TexEffectFogParam = NiColorA(fB, fB - fA, 1.0f, 0.0f);
                ShadowLightShader::TexEffectFogColor = NiColorA(kfogcolor.r, kfogcolor.g, kfogcolor.b, 0.0f);
            }
        }
    }
}

// GLOBAL PC1.2.1 0x00B2C718 XB1.2.1 ? PC1.2 0x00B275A8 PC1.1 0x00AE7634 PC1.0 0x00AD201C XB1.0 ?. Name src: OR PDB
NiColorA BSShaderManager::LODLandFlags(0.0f, 1.0f, 0.0f, 0.0f);

// Quality specific pass setup.
extern void EnableEntriesForPass(UInt32 auiPass);
extern void UpdateEntriesForPass(UInt16 ausPass);

// Applies the shared constant maps, render states and clamp modes for one lighting pass.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D1320 XB1.2.1 0x826E9FC0 PC1.2 0x007E0150 PC1.1 0x00879E00 PC1.0 0x00879C30 XB1.0 ?.
void ShadowLightShader::EnableConstantsForPass(UInt32 auiPassEnum, bool abAlphaPass)
{
    ShadowLightShader* pShaderA = (ShadowLightShader*)(NiD3DShader*)BSShaderManager::GetSDInfo(1)->spShader;
    ShadowLightShader* pShaderB = (ShadowLightShader*)(NiD3DShader*)BSShaderManager::GetSDInfo(0xE)->spShader;
    ShadowLightShader* pShaderC = (ShadowLightShader*)(NiD3DShader*)BSShaderManager::GetSDInfo(0xF)->spShader;
    ShadowLightShader* pShaderD = (ShadowLightShader*)(NiD3DShader*)BSShaderManager::GetSDInfo(0xD)->spShader;
    if ((UInt16)auiPassEnum >= BSSM_TEXEFFECT && (UInt16)auiPassEnum <= BSSM_2x_TEXEFFECT_S)
    {
        if (pShaderA)
        {
            pShaderA->m_spPixelConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderA->spTexEffectPConstantMap;
            pShaderA->m_spVertexConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderA->spTexEffectVConstantMap;
        }
        if (pShaderB)
        {
            pShaderB->m_spPixelConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderB->spTexEffectPConstantMap;
            pShaderB->m_spVertexConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderB->spTexEffectVConstantMap;
        }
        if (pShaderC)
        {
            pShaderC->m_spPixelConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderC->spTexEffectPConstantMap;
            pShaderC->m_spVertexConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderC->spTexEffectVConstantMap;
        }
        if (pShaderD)
        {
            pShaderD->m_spPixelConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderD->spTexEffectPConstantMap;
            pShaderD->m_spVertexConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderD->spTexEffectVConstantMap;
        }
    }
    else
    {
        if (pShaderA)
        {
            pShaderA->m_spPixelConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderA->spDefaultPixelConstantMap;
            pShaderA->m_spVertexConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderA->spDefaultVertexConstantMap;
        }
        if (pShaderB)
        {
            pShaderB->m_spPixelConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderB->spDefaultPixelConstantMap;
            pShaderB->m_spVertexConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderB->spDefaultVertexConstantMap;
        }
        if (pShaderC)
        {
            pShaderC->m_spPixelConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderC->spDefaultPixelConstantMap;
            pShaderC->m_spVertexConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderC->spDefaultVertexConstantMap;
        }
        if (pShaderD)
        {
            pShaderD->m_spPixelConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderD->spDefaultPixelConstantMap;
            pShaderD->m_spVertexConstantMap = *(NiPointer<NiD3DShaderConstantMap>*)&pShaderD->spDefaultVertexConstantMap;
        }
        if (BSShaderManager::eShaderLevel >= 2)
            EnableEntriesForPass(auiPassEnum);
        else if (BSShaderManager::eShaderLevel == 1)
            UpdateEntriesForPass(auiPassEnum);
    }
    if ((UInt16)auiPassEnum < BSSM_SHADOWLIGHT_PASS_COUNT)
    {
        UInt32 uiIndex = (UInt16)auiPassEnum;
        {
            NiD3DPass* pPass = ShadowLightShader::spPass[uiIndex];
            if (!pPass->m_pkRenderStateGroup)
                pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
#ifndef XENON
            pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_FOGENABLE, 0, false);
#endif
        }
        UInt16 usPass = (UInt16)auiPassEnum;
        if ((usPass >= BSSM_RENDERNORMALS && usPass <= BSSM_RENDERNORMALS_CLEAR_S) || (UInt16)(usPass - BSSM_LOCALMAP) <= 2)
            ShadowLightShader::spPass[uiIndex]->SetRenderState(D3DRS_COLORWRITEENABLE, 0xF, false);
        else if ((UInt16)auiPassEnum >= 0x10F && (UInt16)auiPassEnum <= 0x129)
            ShadowLightShader::spPass[uiIndex]->SetRenderState(D3DRS_COLORWRITEENABLE, 0xF, false);
        else if (usPass == BSSM_SELFILLUMALPHA || usPass == BSSM_SELFILLUMALPHA_S || usPass == BSSM_SELFILLUMALPHABLOCK || usPass == BSSM_SELFILLUMALPHABLOCK_S)
            ShadowLightShader::spPass[uiIndex]->SetRenderState(D3DRS_COLORWRITEENABLE, 8, false);
        else if (usPass <= 2)
            ShadowLightShader::spPass[uiIndex]->SetRenderState(D3DRS_COLORWRITEENABLE, 0, false);
        else if (usPass == 3)
            ShadowLightShader::spPass[BSSM_AMBIENT_OCCLUSION]->SetRenderState(D3DRS_COLORWRITEENABLE, 0, false);
        else
            ShadowLightShader::spPass[uiIndex]->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
        if ((UInt16)BSShaderManager::usRenderMode == 4)
        {
            ShadowLightShader::spPass[uiIndex]->SetRenderState(D3DRS_STENCILENABLE, 1, false);
            ShadowLightShader::spPass[uiIndex]->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS, false);
            ShadowLightShader::spPass[uiIndex]->SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_INCR, false);
            ShadowLightShader::spPass[uiIndex]->SetRenderState(D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP, false);
            ShadowLightShader::spPass[uiIndex]->SetRenderState(D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP, false);
        }
        else
            ShadowLightShader::spPass[uiIndex]->SetRenderState(D3DRS_STENCILENABLE, 0, false);
        if (usPass != BSSM_ADT_Sbb)
        {
            for (UInt32 i = 0; i < ShadowLightShader::spPass[uiIndex]->m_uiStageCount; ++i)
            {
                NiD3DTextureStage* pStage = (NiD3DTextureStage*)ShadowLightShader::spPass[uiIndex]->m_kStages.GetAt(i);
                if (pStage)
                {
                    NiTexture* pFound = pStage->GetTexture();
                    if (pFound && pFound != g_spAttenuationXY && i != 7)
                        pStage->SetClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
                }
            }
        }
    }
    if ((UInt16)auiPassEnum == BSSM_ADT_Mn || (UInt16)auiPassEnum == BSSM_ADT_MnShp)
    {
        NiColorA kValue;
        kValue.r = g_kShadowLightFog.r - NiRenderer::PosAdjust[0];
        kValue.g = g_kShadowLightFog.g - NiRenderer::PosAdjust[1];
        kValue.b = g_kShadowLightFog.b - 15.0;
        kValue.a = g_kShadowLightFog.a - 15.0;
        SetLightColorSlot(0x20, kValue);
        SetLightColorSlot(0x22, BSShaderManager::LODLandFlags);
    }
    if ((UInt16)auiPassEnum == BSSM_ADT_Sbb)
        SetLightColorSlot(0x21, g_kShadowLightSlot21);
}

// GLOBAL PC1.2.1 0x00B43074 XB1.2.1 ? PC1.2 0x00B9EBB4 PC1.1 0x00B69021 PC1.0 0x00B4F369 XB1.0 ?. Name src: inferred
extern bool g_bHDRPassSelect;
// GLOBAL PC1.2.1 0x00B46924 XB1.2.1 ? PC1.2 0x00BA24A4 PC1.1 0x00B6C8D4 PC1.0 0x00B52C4C XB1.0 ?. Name src: inferred
extern float g_fShadowLightFade;

#define SL_BITS(f) (*(UInt32*)&(f))

// Cached transform constants shared by the lighting shaders.
// GLOBAL PC1.2.1 0x00B44EE4 XB1.2.1 ? PC1.2 0x00BA0A64 PC1.1 0x00B6B044 PC1.0 0x00B513C4 XB1.0 ?. Name src: inferred
float g_fShadowLightFogScale;

// Sets up the world, view and light constants for a lit pass.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007C9230 XB1.2.1 0x826E5490 PC1.2 0x007D8060 PC1.1 0x008716A0 PC1.0 0x00871490 XB1.0 ?.
UInt32 ShadowLightShader::SetupTransformations(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiSkinPartition::Partition* apPartition, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetShade();
    bool bSkinned = false;
    if (pProperty)
    {
        bSkinned = (pProperty->ulFlags & 2) > 0;
        if (bSkinned)
        {
            if (!apPartition)
                return 0;
            if (!m_uiCurrentPass)
                BSShaderManager::pRenderer->CalculateBoneMatrices((NiSkinInstance*)apSkin, arWorld, false, 3, true);
            m_pkD3DRenderState->SetBoneCount(apPartition->m_usBonesPerVertex);
        }
    }
    m_pkD3DRenderer->SetModelTransform(arWorld, false);
    float fFogScale = g_fShadowLightFogScale;
    SInt32 iPassType = g_iShaderMode;
    if ((UInt16)BSShaderManager::usRenderMode == 5 && fFogScale == 0.0f)
    {
        ShadowSceneLight** ppLight = BSShaderManager::pCurrentRenderPass->ppSceneLights;
        if (!*ppLight)
            return 0;
        float fRadius = ((NiLight*)(*ppLight)->GetLight())->GetSpecularColor().r; // radius in the specular slot
        if (!apSkin)
            fRadius /= arWorld.m_fScale;
        ShadowLightShader::pLightData[0].a = fRadius;
        return 0;
    }
    if (iPassType >= 6 && iPassType <= 9)
    {
        if (fFogScale > 0.0f)
        {
            // The lighting property (kinds 1..10) narrowed to the parallax kinds (5..10); its A0 value is read without a null test.
            BSShaderProperty* pState = (BSShaderProperty*)apState->GetShade();
            SInt32 bLight = pState && (SInt32)pState->GetShaderPropertyType() >= 1 && (SInt32)pState->GetShaderPropertyType() <= 10;
            BSShaderProperty* pLight = bLight ? pState : 0;
            BSShaderPPLightingProperty* pParallax = 0;
            if (pLight)
            {
                SInt32 bParallax = pState && (SInt32)pState->GetShaderPropertyType() >= 5 && (SInt32)pState->GetShaderPropertyType() <= 10;
                pParallax = bParallax ? (BSShaderPPLightingProperty*)pState : 0;
            }
            float fParallax = pParallax->fWaterDepth;
            float fScale = g_fShadowLightFogScale;
            if (!apSkin)
                fScale /= arWorld.m_fScale;
            ShadowLightShader::pLightData[0] = NiColorA(0.0f, 0.0f, fParallax, fScale);
            return 0;
        }
        ShadowLightShader::pLightData[0] = NiColorA(0.0f, 0.0f, 0.0f, BSShaderLightingProperty::pShaderLightConstants[17].r);
        return 0;
    }
    D3DXMATRIXA16 kWorld;
    D3DXMATRIXA16 kInverse;
    D3DXMatrixIdentity(&kInverse);
    D3DXMatrixIdentity(&kWorld);
    if (bSkinned && apSkin)
    {
        const float* pBones = (const float*)apSkin->GetSkinToWorldWorldToSkinMatrix();
        kWorld._11 = pBones[0];
        kWorld._12 = pBones[1];
        kWorld._13 = pBones[2];
        kWorld._21 = pBones[4];
        kWorld._22 = pBones[5];
        kWorld._23 = pBones[6];
        kWorld._31 = pBones[8];
        kWorld._32 = pBones[9];
        kWorld._33 = pBones[10];
        kWorld._41 = pBones[12] + NiRenderer::PosAdjust[0];
        kWorld._42 = pBones[13] + NiRenderer::PosAdjust[1];
        kWorld._43 = pBones[14] + NiRenderer::PosAdjust[2];
        kWorld._14 = pBones[3];
        kWorld._24 = pBones[7];
        kWorld._34 = pBones[11];
        kWorld._44 = pBones[15];
        D3DXMatrixInverse(&kInverse, 0, &kWorld);
    }
    else
    {
        NiTransform kInvert;
        arWorld.Invert(kInvert);
        kInverse._11 = kInvert.m_Rotate.GetEntry(0, 0) * kInvert.m_fScale;
        kInverse._12 = kInvert.m_Rotate.GetEntry(1, 0) * kInvert.m_fScale;
        kInverse._13 = kInvert.m_Rotate.GetEntry(2, 0) * kInvert.m_fScale;
        kInverse._21 = kInvert.m_Rotate.GetEntry(0, 1) * kInvert.m_fScale;
        kInverse._22 = kInvert.m_Rotate.GetEntry(1, 1) * kInvert.m_fScale;
        kInverse._23 = kInvert.m_Rotate.GetEntry(2, 1) * kInvert.m_fScale;
        kInverse._31 = kInvert.m_Rotate.GetEntry(0, 2) * kInvert.m_fScale;
        kInverse._32 = kInvert.m_Rotate.GetEntry(1, 2) * kInvert.m_fScale;
        kInverse._33 = kInvert.m_Rotate.GetEntry(2, 2) * kInvert.m_fScale;
        kInverse._41 = kInvert.m_Translate.x;
        kInverse._42 = kInvert.m_Translate.y;
        kInverse._43 = kInvert.m_Translate.z;
        kInverse._44 = 1.0f;
    }
    if (ShadowLightShader::pVertexConstantMapEntry[6]->m_bActive)
    {
        for (SInt32 i = 0; i < 2; ++i)
        {
            D3DXVECTOR3 kIn(-BSShaderLightingProperty::pShaderLightConstants[17+i].r, -BSShaderLightingProperty::pShaderLightConstants[17+i].g, -BSShaderLightingProperty::pShaderLightConstants[17+i].b);
            D3DXVECTOR3 kOut;
            D3DXVec3TransformNormal(&kOut, &kIn, &kInverse);
            D3DXVec3Normalize(&kOut, &kOut);
            g_akShadowLightLightDirs[i].r = kOut.x;
            g_akShadowLightLightDirs[i].g = kOut.y;
            g_akShadowLightLightDirs[i].b = kOut.z;
            g_akShadowLightLightDirs[i].a = 0.0f;
        }
    }
    UpdatePointLights(&kInverse, arWorld.m_fScale, iPassType, apSkin);
    if (iPassType >= BSSM_ENVMAP && iPassType <= BSSM_2x_ENVMAP_EYE)
    {
        D3DXVECTOR3 kSource(BSShaderLightingProperty::pShaderLightConstants[28].r, BSShaderLightingProperty::pShaderLightConstants[28].g, BSShaderLightingProperty::pShaderLightConstants[28].b);
        NiPoint3 kDirection;
        kDirection.x = kSource.x - arWorld.m_Translate.x;
        kDirection.y = kSource.y - arWorld.m_Translate.y;
        kDirection.z = kSource.z - arWorld.m_Translate.z;
        kDirection.Unitize();
        ShadowLightShader::pEyeVector = NiColorA(kDirection.x, kDirection.y, kDirection.z, 0.0f);
        ShadowLightShader::pEyePosition.r = kSource.x - NiRenderer::PosAdjust[0];
        ShadowLightShader::pEyePosition.g = kSource.y - NiRenderer::PosAdjust[1];
        ShadowLightShader::pEyePosition.b = kSource.z - NiRenderer::PosAdjust[2];
        ShadowLightShader::pEyePosition.a = 1.0f;
    }
    else
    {
        D3DXVECTOR3 kSource(BSShaderLightingProperty::pShaderLightConstants[28].r, BSShaderLightingProperty::pShaderLightConstants[28].g, BSShaderLightingProperty::pShaderLightConstants[28].b);
        D3DXVECTOR3 kOut;
        D3DXVec3TransformCoord(&kOut, &kSource, &kInverse);
        ShadowLightShader::pEyePosition.r = kOut.x;
        ShadowLightShader::pEyePosition.g = kOut.y;
        ShadowLightShader::pEyePosition.b = kOut.z;
        ShadowLightShader::pEyePosition.a = 1.0f;
    }
    if (ShadowLightShader::pVertexConstantMapEntry[1]->m_bActive)
    {
        ShadowSceneLight** ppLight = BSShaderManager::pCurrentRenderPass->ppSceneLights;
        if (ppLight && !(*ppLight)->bCubeShadowMap && !(iPassType >= BSSM_ENVMAP && iPassType <= BSSM_2x_ENVMAP_EYE) && iPassType != BSSM_ADT_Mn && iPassType != BSSM_ADT_MnShp)
        {
            D3DXMATRIX kModel;
            D3DXMatrixIdentity(&kModel);
            D3DXMATRIX kTransposed;
            D3DXMatrixIdentity(&kTransposed);
            if (apSkin)
                kModel = *(const D3DXMATRIX*)apSkin->GetSkinToWorldWorldToSkinMatrix();
            else
                NiD3DUtility::GetD3DFromNi(kModel, arWorld);
            kModel._41 += NiRenderer::PosAdjust[0];
            kModel._42 += NiRenderer::PosAdjust[1];
            kModel._43 += NiRenderer::PosAdjust[2];
            D3DXMATRIX kProduct;
            D3DXMatrixMultiply(&kProduct, &kModel, (const D3DXMATRIX*)BSShaderManager::pCurrentRenderPass->ppSceneLights[0]->kViewProjection);
            kTransposed = kProduct;
            D3DXMatrixTranspose(&kTransposed, &kTransposed);
            g_kShadowLightViewProj = kTransposed;
        }
        else
        {
            D3DXMATRIX kCamera = m_pkD3DRenderer->m_kD3DMat;
            D3DXMatrixTranspose(&g_kShadowLightViewProj, &kCamera);
        }
    }
    BSShaderProperty* pWorldProperty;
    if (ShadowLightShader::pVertexConstantMapEntry[3]->m_bActive && (pWorldProperty = (BSShaderProperty*)apState->GetShade()) != 0
        && pWorldProperty->GetShaderPropertyType() != -1)
    {
        UInt8 ucSceneIndex = pWorldProperty->ulFlags >> 28;
        if (((UInt8*)BSShaderManager::GetShadowSceneNode(ucSceneIndex)))
        {
            // Both branches build the 4x4 constant in a local and copy it out.
            D3DXMATRIX kConstant;
            if (bSkinned && apSkin)
            {
                NiPoint3 kOrigin = NiRenderer::PosAdjust;
                kConstant._11 = 1.0f;
                kConstant._12 = 0.0f;
                kConstant._13 = 0.0f;
                kConstant._14 = kOrigin.x;
                kConstant._21 = 0.0f;
                kConstant._22 = 1.0f;
                kConstant._23 = 0.0f;
                kConstant._24 = kOrigin.y;
                kConstant._31 = 0.0f;
                kConstant._32 = 0.0f;
                kConstant._33 = 1.0f;
                kConstant._34 = kOrigin.z;
                kConstant._41 = 0.0f;
                kConstant._42 = 0.0f;
                kConstant._43 = 0.0f;
                kConstant._44 = 1.0f;
            }
            else
            {
                const float* pWorld = (const float*)&arWorld;
                kConstant._11 = pWorld[0];
                kConstant._12 = pWorld[1];
                kConstant._13 = pWorld[2];
                kConstant._14 = pWorld[9];
                kConstant._21 = pWorld[3];
                kConstant._22 = pWorld[4];
                kConstant._23 = pWorld[5];
                kConstant._24 = pWorld[10];
                kConstant._31 = pWorld[6];
                kConstant._32 = pWorld[7];
                kConstant._33 = pWorld[8];
                kConstant._34 = pWorld[11];
                kConstant._41 = 0.0f;
                kConstant._42 = 0.0f;
                kConstant._43 = 0.0f;
                kConstant._44 = pWorld[12];
            }
            g_kShadowLightMatrix = kConstant;
        }
    }
    if (ShadowLightShader::pVertexConstantMapEntry[20]->m_bActive && apSkin)
    {
        D3DXMATRIX kProjection = *(const D3DXMATRIX*)apSkin->GetSkinToWorldWorldToSkinMatrix();
        D3DXMatrixTranspose(&kProjection, &kProjection);
        ShadowLightShader::ShadowProjMatrix = kProjection;
    }
    if ((UInt32)(iPassType - BSSM_2x_SIMPLESHADOW) <= 3)
    {
        rhi::Device* pDevice = ((NiD3DRenderer*)BSShaderManager::pRenderer)->m_pkD3DDevice9;
        ShadowSceneLight* pFrustum = *BSShaderManager::pCurrentRenderPass->ppSceneLights;
        if (!pFrustum->bClipSpacePlanesReady)
        {
            D3DXMATRIX kView;
            D3DXMATRIX kProj;
            D3DXMATRIX kProduct;
            D3DXMATRIX kInverseProduct;
            float afPlanes[6][4];
            // Builds the six clip planes of the light frustum: the renderer view (its translation rebuilt around the origin)
            // times the renderer projection, inverted and transposed for D3DXPlaneTransform.
            kView = m_pkD3DRenderer->m_kD3DView;
            float fDot = (NiRenderer::PosAdjust[1] * kView._21 + NiRenderer::PosAdjust[0] * kView._11) + NiRenderer::PosAdjust[2] * kView._31;
            kView._41 = -fDot;
            fDot = (NiRenderer::PosAdjust[0] * kView._12 + NiRenderer::PosAdjust[1] * kView._22) + NiRenderer::PosAdjust[2] * kView._32;
            kView._42 = -fDot;
            fDot = (NiRenderer::PosAdjust[1] * kView._23 + NiRenderer::PosAdjust[0] * kView._13) + NiRenderer::PosAdjust[2] * kView._33;
            kView._43 = -fDot;
            kProj = *(const D3DXMATRIX*)&m_pkD3DRenderer->m_kD3DProj;
            D3DXMatrixMultiply(&kProduct, &kView, &kProj);
            D3DXMatrixInverse(&kInverseProduct, 0, &kProduct);
            D3DXMatrixTranspose(&kProduct, &kInverseProduct);
            for (SInt32 i = 0; i < 6; ++i)
            {
                const NiPlane& kSource = pFrustum->kShadowCameraPlanes[i];
                NiPoint3 kNormal = kSource.m_kNormal;
                D3DXPLANE kPlane(kNormal.x, kNormal.y, kNormal.z, -kSource.m_fConstant);
                D3DXPlaneNormalize(&kPlane, &kPlane);
                D3DXPLANE kOut;
                D3DXPlaneTransform(&kOut, &kPlane, &kProduct);
                afPlanes[i][0] = kOut.a;
                afPlanes[i][1] = kOut.b;
                afPlanes[i][2] = kOut.c;
                afPlanes[i][3] = kOut.d;
                pDevice->SetClipPlane(i, afPlanes[i]);
            }
            memcpy(pFrustum->pfClipSpacePlanes, afPlanes, sizeof(afPlanes));
            pFrustum->bClipSpacePlanesReady = 1;
        }
        else
        {
            for (SInt32 i = 0; i < 6; ++i)
                pDevice->SetClipPlane(i, pFrustum->pfClipSpacePlanes[i]);
        }
    }
    return 0;
}

// Per-light weights of the bounding box blend.

// Returns the shared pixel shader of a table index.
extern NiRefObject* GetShadowLightPixelShader(UInt32 auiIndex);

// Builds a group of shadow light passes.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00828280 XB1.2.1 0x8273AC28 PC1.2 0x008376B0 PC1.1 0x008D2BB0 PC1.0 0x008D2990 XB1.0 ?.
void ShadowLightShader::PresetADTSShadowPasses_2x()
{
    NiPointer<NiD3DPass> spPass;
    NiPointer<NiD3DTextureStage> spStage;
    spStage = 0;
    spPass = ShadowLightShader::spPass[BSSM_ADTS];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[64]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[62]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS] = 0x38082;
    g_auiPassValue[BSSM_ADTS] = 0x10c;
    g_auiPassTable0[BSSM_ADTS] = 0x18000;
    g_auiPassTable3[BSSM_ADTS] = 0x8;
    spPass = ShadowLightShader::spPass[BSSM_ADTS_G];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[64]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[63]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_G] = 0x38082;
    g_auiPassValue[BSSM_ADTS_G] = 0x18c;
    g_auiPassTable0[BSSM_ADTS_G] = 0x18000;
    g_auiPassTable3[BSSM_ADTS_G] = 0xc;
    spPass = ShadowLightShader::spPass[BSSM_ADTS_H];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[64]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[64]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_H] = 0x38082;
    g_auiPassValue[BSSM_ADTS_H] = 0x18c;
    g_auiPassTable0[BSSM_ADTS_H] = 0x18000;
    g_auiPassTable3[BSSM_ADTS_H] = 0xc;
    spPass = ShadowLightShader::spPass[BSSM_ADTS_S];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[65]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[62]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_S] = 0x78088;
    g_auiPassValue[BSSM_ADTS_S] = 0x10c;
    g_auiPassTable0[BSSM_ADTS_S] = 0x18000;
    g_auiPassTable3[BSSM_ADTS_S] = 0x8;
    spPass = ShadowLightShader::spPass[BSSM_ADTS_SG];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[65]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[63]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_SG] = 0x78088;
    g_auiPassValue[BSSM_ADTS_SG] = 0x18c;
    g_auiPassTable0[BSSM_ADTS_SG] = 0x18000;
    g_auiPassTable3[BSSM_ADTS_SG] = 0xc;
    spPass = ShadowLightShader::spPass[BSSM_ADTS_SH];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[65]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[64]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_SH] = 0x78088;
    g_auiPassValue[BSSM_ADTS_SH] = 0x18c;
    g_auiPassTable0[BSSM_ADTS_SH] = 0x18000;
    g_auiPassTable3[BSSM_ADTS_SH] = 0xc;
    spPass = ShadowLightShader::spPass[BSSM_ADTS_Shp];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[66]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[65]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_Shp] = 0x380f2;
    g_auiPassValue[BSSM_ADTS_Shp] = 0x10c;
    g_auiPassTable0[BSSM_ADTS_Shp] = 0x18060;
    g_auiPassTable3[BSSM_ADTS_Shp] = 0x8;
    spPass = ShadowLightShader::spPass[BSSM_ADTS_GShp];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[66]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[66]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_GShp] = 0x380f2;
    g_auiPassValue[BSSM_ADTS_GShp] = 0x18c;
    g_auiPassTable0[BSSM_ADTS_GShp] = 0x18060;
    g_auiPassTable3[BSSM_ADTS_GShp] = 0xc;
    spPass = ShadowLightShader::spPass[BSSM_ADTS_HShp];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[66]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[67]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_HShp] = 0x380f2;
    g_auiPassValue[BSSM_ADTS_HShp] = 0x18c;
    g_auiPassTable0[BSSM_ADTS_HShp] = 0x18060;
    g_auiPassTable3[BSSM_ADTS_HShp] = 0xc;
    spPass = ShadowLightShader::spPass[BSSM_ADTS_SShp];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[67]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[65]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_SShp] = 0x780f8;
    g_auiPassValue[BSSM_ADTS_SShp] = 0x10c;
    g_auiPassTable0[BSSM_ADTS_SShp] = 0x18060;
    g_auiPassTable3[BSSM_ADTS_SShp] = 0x8;
    spPass = ShadowLightShader::spPass[BSSM_ADTS_SGShp];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[67]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[66]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_SGShp] = 0x780f8;
    g_auiPassValue[BSSM_ADTS_SGShp] = 0x18c;
    g_auiPassTable0[BSSM_ADTS_SGShp] = 0x18060;
    g_auiPassTable3[BSSM_ADTS_SGShp] = 0xc;
    spPass = ShadowLightShader::spPass[BSSM_ADTS_SHShp];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[67]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[67]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_SHShp] = 0x780f8;
    g_auiPassValue[BSSM_ADTS_SHShp] = 0x18c;
    g_auiPassTable0[BSSM_ADTS_SHShp] = 0x18060;
    g_auiPassTable3[BSSM_ADTS_SHShp] = 0xc;
    spPass = ShadowLightShader::spPass[BSSM_ADTS2];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[68]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[68]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS2] = 0x39082;
    g_auiPassValue[BSSM_ADTS2] = 0x11c;
    g_auiPassTable0[BSSM_ADTS2] = 0x18000;
    g_auiPassTable3[BSSM_ADTS2] = 0x8;
    spPass = ShadowLightShader::spPass[BSSM_ADTS2_G];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[68]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[69]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS2_G] = 0x39082;
    g_auiPassValue[BSSM_ADTS2_G] = 0x19c;
    g_auiPassTable0[BSSM_ADTS2_G] = 0x18000;
    g_auiPassTable3[BSSM_ADTS2_G] = 0xc;
    spPass = ShadowLightShader::spPass[BSSM_ADTS2_H];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[68]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[70]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS2_H] = 0x39082;
    g_auiPassValue[BSSM_ADTS2_H] = 0x19c;
    g_auiPassTable0[BSSM_ADTS2_H] = 0x18000;
    g_auiPassTable3[BSSM_ADTS2_H] = 0xc;
    spPass = ShadowLightShader::spPass[BSSM_ADTS2_S];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[69]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[68]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassValue[BSSM_ADTS2_S] = 0x11c;
    g_auiPassKey[BSSM_ADTS2_S] = 0x79088;
    g_auiPassTable0[BSSM_ADTS2_S] = 0x18000;
    g_auiPassTable3[BSSM_ADTS2_S] = 0x8;
    spPass = ShadowLightShader::spPass[BSSM_ADTS2_SG];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[69]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[69]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS2_SG] = 0x79088;
    g_auiPassValue[BSSM_ADTS2_SG] = 0x19c;
    g_auiPassTable0[BSSM_ADTS2_SG] = 0x18000;
    g_auiPassTable3[BSSM_ADTS2_SG] = 0xc;
    spPass = ShadowLightShader::spPass[BSSM_ADTS2_SH];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[69]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[70]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS2_SH] = 0x79088;
    g_auiPassValue[BSSM_ADTS2_SH] = 0x19c;
    g_auiPassTable0[BSSM_ADTS2_SH] = 0x18000;
    g_auiPassTable3[BSSM_ADTS2_SH] = 0xc;
    spPass = ShadowLightShader::spPass[BSSM_2x_SIMPLESHADOW];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[126]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[123]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    spPass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    spPass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
#ifdef XENON
    spPass->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, 1, false);
#endif
    spPass->SetRenderState(D3DRS_CLIPPLANEENABLE, 63, true);
    g_auiPassKey[BSSM_2x_SIMPLESHADOW] = 0x8806;
    g_auiPassValue[BSSM_2x_SIMPLESHADOW] = 0x8;
    g_auiPassTable0[BSSM_2x_SIMPLESHADOW] = 0x8000;
    spPass = ShadowLightShader::spPass[BSSM_2x_SIMPLESHADOW_S];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[127]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[123]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    spPass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    spPass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
#ifdef XENON
    spPass->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, 1, false);
#endif
    spPass->SetRenderState(D3DRS_CLIPPLANEENABLE, 63, true);
    g_auiPassKey[BSSM_2x_SIMPLESHADOW_S] = 0x4880c;
    g_auiPassValue[BSSM_2x_SIMPLESHADOW_S] = 0x8;
    g_auiPassTable0[BSSM_2x_SIMPLESHADOW_S] = 0x8000;
    spPass = ShadowLightShader::spPass[BSSM_2x_SIMPLESHADOW_LAND];
    if (spPass->GetStageCount() < 8)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(0, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(1, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(2, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(3, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(4, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spStage->SetTexture(g_spAttenuationXY);
        spPass->SetStage(5, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spPass->SetStage(6, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spPass->SetStage(7, spStage);
    }
    spPass->SetVertexShader(ShadowLightShader::pVertexShader[128]);
    spPass->SetPixelShader(ShadowLightShader::pPixelShader[123]);
    spPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    spPass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    spPass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    spPass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPass->SetRenderState(D3DRS_ZENABLE, 1, false);
    spPass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    spPass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    spPass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
#ifdef XENON
    spPass->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, 1, false);
#endif
    spPass->SetRenderState(D3DRS_CLIPPLANEENABLE, 63, true);
    g_auiPassKey[BSSM_2x_SIMPLESHADOW_LAND] = 0x8806;
    g_auiPassValue[BSSM_2x_SIMPLESHADOW_LAND] = 0x8;
    g_auiPassTable0[BSSM_2x_SIMPLESHADOW_LAND] = 0x8000;
}

// GLOBAL PC1.2.1 0x00B43074 XB1.2.1 ? PC1.2 0x00B9EBB4 PC1.1 0x00B69021 PC1.0 0x00B4F369 XB1.0 ?. Name src: inferred
extern bool g_bHDRPassSelect;

// FUNCTION PC1.2.1 0x007C8B30 XB1.2.1 0x826E4858 PC1.2 0x007D7960 PC1.1 0x00871010 PC1.0 0x00870E00 XB1.0 ?.
ShadowLightShader::~ShadowLightShader()
{
    // The shared shader programs and passes are released with the shader.
    SInt32 i;
    for (i = 0; i < 129; ++i)
        ShadowLightShader::pVertexShader[i] = 0;
    for (i = 0; i < SHADOWLIGHT_PIXEL_SHADER_COUNT; ++i)
        ShadowLightShader::pPixelShader[i] = 0;
    for (i = 0; i < BSSM_SHADOWLIGHT_PASS_COUNT; ++i)
        ShadowLightShader::spPass[i] = 0;
    for (i = 0; i < 27; ++i)
        ShadowLightShader::pVertexConstantMapEntry[i] = 0;
    for (i = 0; i < 17; ++i)
        ShadowLightShader::pPixelConstantMapEntry[i] = 0;
    m_spShaderDecl = 0;
    m_spDecl7C = 0;
    spSkinnedShaderDecl = 0;
    spModelSpaceNormShaderDecl = 0;
    spSplatTexturingShaderDecl = 0;
    spTexEffectVConstantMap = 0;
    spTexEffectPConstantMap = 0;
    spDefaultVertexConstantMap = 0;
    spDefaultPixelConstantMap = 0;
}

// Binds the textures of one pass and adds it to the render list.
// Fog-of-world offset written by the pass below.

// Binds the textures of one pass and adds it to the render list.

// Binds the textures of one pass and adds it to the render list. Names unknown.

// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);

// Name src: inferred.
// FUNCTION PC1.2.1 0x008453F0 XB1.2.1 0x82755538 PC1.2 0x00854820 PC1.1 0x008EFB40 PC1.0 0x008EF920 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_DECAL(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* pPass = ShadowLightShader::spPass[BSSM_DECAL];
    UpdateTogglesConstant(apGeometry, 0, 0);
    NiD3DTextureStage* pStage = pPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pStage, apBSSProp);
    pStage = pPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)g_spLighting30TargetE;
    {
        BSShaderLightingProperty* pOwner = (BSShaderLightingProperty*)apBSSProp;
        SInt32 i = 0;
        DECAL_DATA* pDecal = pOwner->GetNextDecal();
        if (!pDecal)
            pDecal = pOwner->GetFirstDecal();
        float* pProjection = &g_afDecalProjections[0 * 16];
        while (pDecal)
        {
            {
                if (i >= g_iDecalMax)
                    break;
                NiTransform kCopy = pDecal->pProjection;
                float* d = (float*)&kCopy;
                D3DXMATRIX kMatrix;
                float* afMatrix = (float*)&kMatrix;
                afMatrix[0] = d[0];
                afMatrix[1] = d[1];
                afMatrix[2] = d[2];
                afMatrix[3] = d[9];
                afMatrix[4] = d[3];
                afMatrix[5] = d[4];
                afMatrix[6] = d[5];
                afMatrix[7] = d[10];
                afMatrix[8] = d[6];
                afMatrix[9] = d[7];
                afMatrix[10] = d[8];
                afMatrix[11] = d[11];
                afMatrix[12] = 0.0f;
                afMatrix[13] = 0.0f;
                afMatrix[14] = 0.0f;
                afMatrix[15] = d[12];
                *(D3DXMATRIX*)pProjection = kMatrix;
                float fPower = pow(pDecal->fTimer, 5);
                g_akDecalFade[i].r = 1.0f - fPower;
                NiColorA* pOffset = &g_afDecalOffset[i];
                switch (pDecal->cSubTexture)
                {
                case 0:
                    *pOffset = NiColorA(0.0f, 0.5f, 0.0f, 0.5f);
                    break;
                case 1:
                    *pOffset = NiColorA(0.5f, 0.5f, 0.0f, 0.5f);
                    break;
                case 2:
                    *pOffset = NiColorA(0.0f, 0.5f, 0.5f, 0.5f);
                    break;
                case 3:
                    *pOffset = NiColorA(0.5f, 0.5f, 0.5f, 0.5f);
                    break;
                default:
                    if (g_pfnShaderLog)
                        g_pfnShaderLog("Invalid sub texture in decal", 0);
                    break;
                }
                ++i;
                pProjection += 16;
                if (i < g_iDecalMax)
                    pDecal = pOwner->GetNextDecal();
            }
        }
        g_afDecalCount[0] = (float)i;
    }
    m_kPasses.SetAt(m_uiPassCount++, pPass);
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00845870 XB1.2.1 0x82755900 PC1.2 0x00854CA0 PC1.1 0x008EFFA0 PC1.0 0x008EFD80 XB1.0 ?.
void ShadowLightShader::UpdatePipeline1x_DECAL_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp)
{
    NiD3DPass* pPass = ShadowLightShader::spPass[BSSM_DECAL_A];
    UpdateTogglesConstant(apGeometry, 0, 0);
    NiD3DTextureStage* pStage = pPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pStage, apBSSProp);
    pStage = pPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)g_spLighting30TargetE;
    {
        BSShaderLightingProperty* pOwner = (BSShaderLightingProperty*)apBSSProp;
        SInt32 i = 1;
        DECAL_DATA* pDecal = pOwner->GetNextDecal();
        if (!pDecal)
            pDecal = pOwner->GetFirstDecal();
        float* pProjection = &g_afDecalProjections[1 * 16];
        while (pDecal)
        {
            {
                if (i >= g_iDecalMax)
                    break;
                NiTransform kCopy = pDecal->pProjection;
                float* d = (float*)&kCopy;
                D3DXMATRIX kMatrix;
                kMatrix.m[0][0] = d[0];
                kMatrix.m[0][1] = d[1];
                kMatrix.m[0][2] = d[2];
                kMatrix.m[0][3] = d[9];
                kMatrix.m[1][0] = d[3];
                kMatrix.m[1][1] = d[4];
                kMatrix.m[1][2] = d[5];
                kMatrix.m[1][3] = d[10];
                kMatrix.m[2][0] = d[6];
                kMatrix.m[2][1] = d[7];
                kMatrix.m[2][2] = d[8];
                kMatrix.m[2][3] = d[11];
                kMatrix._41 = 0.0f;
                kMatrix._42 = 0.0f;
                kMatrix._43 = 0.0f;
                kMatrix._44 = d[12];
                *(D3DXMATRIX*)pProjection = kMatrix;
                float fPower = pow(pDecal->fTimer, 10);
                g_akDecalFade[i].r = 1.0f - fPower;
                NiColorA* pOffset = &g_afDecalOffset[i];
                switch (pDecal->cSubTexture)
                {
                case 0:
                    *pOffset = NiColorA(0.0f, 0.5f, 0.0f, 0.5f);
                    break;
                case 1:
                    *pOffset = NiColorA(0.5f, 0.5f, 0.0f, 0.5f);
                    break;
                case 2:
                    *pOffset = NiColorA(0.0f, 0.5f, 0.5f, 0.5f);
                    break;
                case 3:
                    *pOffset = NiColorA(0.5f, 0.5f, 0.5f, 0.5f);
                    break;
                default:
                    if (g_pfnShaderLog)
                        g_pfnShaderLog("Invalid sub texture in decal", 0);
                    break;
                }
                ++i;
                pProjection += 16;
                if (i < g_iDecalMax)
                    pDecal = pOwner->GetNextDecal();
            }
        }
        g_afDecalCount[0] = (float)i;
    }
    m_kPasses.SetAt(m_uiPassCount++, pPass);
}

// Binds the textures of one pass and adds it to the render list.
// Light position copied into the first light slot before the pass.

// GLOBAL PC1.2.1 0x00B2C684 XB1.2.1 ? PC1.2 0x00B27514 PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
int g_iLoadedGridSize = 5;
// GLOBAL PC1.2.1 0x00B2C67E XB1.2.1 ? PC1.2 0x00B2750E PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
bool g_bLODLandPass = true;

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00846DC0 XB1.2.1 0x827568F8 PC1.2 0x008561F0 PC1.1 0x008F1160 PC1.0 0x008F0F40 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_LAND2xSPECDIR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    UInt32 uiIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiD3DPass* pPass = ShadowLightShader::spPass[BSSM_LAND2xSPECDIR];
    {
        NiColorA kValue = NiColorA::BLACK;
        kValue.r = 1.0f;
        kValue.b = (float)((BSShaderPPLightingProperty*)apBSSProp)->pSpecularExponent[uiIdx];
        SetLightColorSlot(0x1F, kValue);
    }
    NiD3DTextureStage* pStage = pPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(uiIdx);
    ShadowLightShader::SetTextureMode(pStage, apBSSProp);
    pStage = pPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, uiIdx);
    ShadowLightShader::SetTextureMode(pStage, apBSSProp);
    if (abAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, pPass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00846F90 XB1.2.1 0x82756A88 PC1.2 0x008563C0 PC1.1 0x008F1320 PC1.0 0x008F1100 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_LAND2xSPEC(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    UInt32 uiIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiD3DPass* pPass = ShadowLightShader::spPass[BSSM_LAND2xSPEC];
    {
        NiColorA kValue = NiColorA::BLACK;
        kValue.r = 1.0f;
        kValue.b = (float)((BSShaderPPLightingProperty*)apBSSProp)->pSpecularExponent[uiIdx];
        SetLightColorSlot(0x1F, kValue);
    }
    NiD3DTextureStage* pStage = pPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(uiIdx);
    ShadowLightShader::SetTextureMode(pStage, apBSSProp);
    pStage = pPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, uiIdx);
    ShadowLightShader::SetTextureMode(pStage, apBSSProp);
    if (abAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, pPass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00847400 XB1.2.1 0x82756E08 PC1.2 0x00856830 PC1.1 0x008F1760 PC1.0 0x008F1540 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_LAND2xSPECDIR_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    UInt32 uiIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiD3DPass* pPass = ShadowLightShader::spPass[BSSM_LAND2xSPECDIR_A];
    {
        NiColorA kValue = NiColorA::BLACK;
        kValue.r = 1.0f;
        kValue.b = (float)((BSShaderPPLightingProperty*)apBSSProp)->pSpecularExponent[uiIdx];
        SetLightColorSlot(0x1F, kValue);
    }
    NiD3DTextureStage* pStage = pPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(uiIdx);
    ShadowLightShader::SetTextureMode(pStage, apBSSProp);
    pStage = pPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, uiIdx);
    ShadowLightShader::SetTextureMode(pStage, apBSSProp);
    {
        UInt32 uiBase = 1 - 1;
        float fW = (uiIdx == uiBase + 4) ? 1.0f : 0.0f;
        float fZ = (uiIdx == uiBase + 3) ? 1.0f : 0.0f;
        float fY = (uiIdx == uiBase + 2) ? 1.0f : 0.0f;
        float fX = (uiIdx == uiBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(2, NiColorA(fX, fY, fZ, fW));
    }
    {
        UInt32 uiBase = 5 - 1;
        float fW = (uiIdx == uiBase + 4) ? 1.0f : 0.0f;
        float fZ = (uiIdx == uiBase + 3) ? 1.0f : 0.0f;
        float fY = (uiIdx == uiBase + 2) ? 1.0f : 0.0f;
        float fX = (uiIdx == uiBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(3, NiColorA(fX, fY, fZ, fW));
    }
    if (abAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, pPass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008476F0 XB1.2.1 0x82757078 PC1.2 0x00856B20 PC1.1 0x008F1A40 PC1.0 0x008F1820 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_LAND2xSPEC_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    UInt32 uiIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    NiD3DPass* pPass = ShadowLightShader::spPass[BSSM_LAND2xSPEC_A];
    {
        NiColorA kValue = NiColorA::BLACK;
        kValue.r = 1.0f;
        kValue.b = (float)((BSShaderPPLightingProperty*)apBSSProp)->pSpecularExponent[uiIdx];
        SetLightColorSlot(0x1F, kValue);
    }
    NiD3DTextureStage* pStage = pPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(uiIdx);
    ShadowLightShader::SetTextureMode(pStage, apBSSProp);
    pStage = pPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, uiIdx);
    ShadowLightShader::SetTextureMode(pStage, apBSSProp);
    {
        UInt32 uiBase = 1 - 1;
        float fW = (uiIdx == uiBase + 4) ? 1.0f : 0.0f;
        float fZ = (uiIdx == uiBase + 3) ? 1.0f : 0.0f;
        float fY = (uiIdx == uiBase + 2) ? 1.0f : 0.0f;
        float fX = (uiIdx == uiBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(2, NiColorA(fX, fY, fZ, fW));
    }
    {
        UInt32 uiBase = 5 - 1;
        float fW = (uiIdx == uiBase + 4) ? 1.0f : 0.0f;
        float fZ = (uiIdx == uiBase + 3) ? 1.0f : 0.0f;
        float fY = (uiIdx == uiBase + 2) ? 1.0f : 0.0f;
        float fX = (uiIdx == uiBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(3, NiColorA(fX, fY, fZ, fW));
    }
    if (abAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, pPass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008479E0 XB1.2.1 0x827572E8 PC1.2 0x00856E10 PC1.1 0x008F1D20 PC1.0 0x008F1B00 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_LAND2xSPECDIR_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    NiD3DPass* pPass = ShadowLightShader::spPass[BSSM_LAND2xSPECDIR_Shp];
    UInt32 uiIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    {
        NiColorA kValue = NiColorA::BLACK;
        kValue.r = 1.0f;
        kValue.b = (float)((BSShaderPPLightingProperty*)apBSSProp)->pSpecularExponent[uiIdx];
        SetLightColorSlot(0x1F, kValue);
    }
    NiD3DTextureStage* pStage = pPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(uiIdx);
    ShadowLightShader::SetTextureMode(pStage, apBSSProp);
    pStage = pPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, uiIdx);
    ShadowLightShader::SetTextureMode(pStage, apBSSProp);
    pStage = pPass->m_kStages.GetAt(2);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = pPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    {
        UInt32 uiBase = 1 - 1;
        float fW = (uiIdx == uiBase + 4) ? 1.0f : 0.0f;
        float fZ = (uiIdx == uiBase + 3) ? 1.0f : 0.0f;
        float fY = (uiIdx == uiBase + 2) ? 1.0f : 0.0f;
        float fX = (uiIdx == uiBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(2, NiColorA(fX, fY, fZ, fW));
    }
    {
        UInt32 uiBase = 5 - 1;
        float fW = (uiIdx == uiBase + 4) ? 1.0f : 0.0f;
        float fZ = (uiIdx == uiBase + 3) ? 1.0f : 0.0f;
        float fY = (uiIdx == uiBase + 2) ? 1.0f : 0.0f;
        float fX = (uiIdx == uiBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(3, NiColorA(fX, fY, fZ, fW));
    }
    if (abAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, pPass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00847D50 XB1.2.1 0x82757588 PC1.2 0x00857180 PC1.1 0x008F2080 PC1.0 0x008F1E60 XB1.0 ?.
void ShadowLightShader::UpdatePipeline2x_LAND2xSPECDIR_AShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd)
{
    NiD3DPass* pPass = ShadowLightShader::spPass[BSSM_LAND2xSPECDIR_AShp];
    UInt32 uiIdx = BSShaderManager::pCurrentRenderPass->ucNumLights;
    {
        NiColorA kValue = NiColorA::BLACK;
        kValue.r = 1.0f;
        kValue.b = (float)((BSShaderPPLightingProperty*)apBSSProp)->pSpecularExponent[uiIdx];
        SetLightColorSlot(0x1F, kValue);
    }
    NiD3DTextureStage* pStage = pPass->m_kStages.GetAt(0);
    pStage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apBSSProp)->GetDiffuseTexture(uiIdx);
    ShadowLightShader::SetTextureMode(pStage, apBSSProp);
    pStage = pPass->m_kStages.GetAt(1);
    pStage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apBSSProp, uiIdx);
    ShadowLightShader::SetTextureMode(pStage, apBSSProp);
    pStage = pPass->m_kStages.GetAt(2);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pStage = pPass->m_kStages.GetAt(3);
    pStage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    {
        UInt32 uiBase = 1 - 1;
        float fW = (uiIdx == uiBase + 4) ? 1.0f : 0.0f;
        float fZ = (uiIdx == uiBase + 3) ? 1.0f : 0.0f;
        float fY = (uiIdx == uiBase + 2) ? 1.0f : 0.0f;
        float fX = (uiIdx == uiBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(2, NiColorA(fX, fY, fZ, fW));
    }
    {
        UInt32 uiBase = 5 - 1;
        float fW = (uiIdx == uiBase + 4) ? 1.0f : 0.0f;
        float fZ = (uiIdx == uiBase + 3) ? 1.0f : 0.0f;
        float fY = (uiIdx == uiBase + 2) ? 1.0f : 0.0f;
        float fX = (uiIdx == uiBase + 1) ? 1.0f : 0.0f;
        SetLightColorSlot(3, NiColorA(fX, fY, fZ, fW));
    }
    if (abAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, pPass);
        ++m_uiPassCount;
    }
}

// Calls the pass builder that belongs to the given pass enum without queueing its pass.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007F6150 XB1.2.1 0x82711068 PC1.2 0x008053B0 PC1.1 0x008B8C80 PC1.0 0x008B8A70 XB1.0 ?.
void BSBatchRenderer::UpdateLandPipeline(NiGeometry* apGeometry, UInt16 ausPassEnum, const NiPropertyState* apState, BSShaderProperty* apProperty, ShadowLightShader* apShader)
{
    switch (ausPassEnum)
    {
    case BSSM_LANDAD_Shp:
        apShader->UpdatePipeline2x_LANDAD_Shp(apGeometry, 0, apState, apProperty, 0);
        break;
    case BSSM_LANDAD:
        apShader->UpdatePipeline1x_LANDAD(apGeometry, 0, apState, apProperty, 0);
        break;
    case BSSM_LANDDIFF:
        apShader->UpdatePipeline1x_LANDDIFF(apGeometry, 0, apState, apProperty, 0);
        break;
    case BSSM_LANDAD_A:
        apShader->UpdatePipeline1x_LANDAD_A(apGeometry, 0, apState, apProperty, 0);
        break;
    case BSSM_LAND_G:
        apShader->UpdatePipeline1x_LAND_G(apGeometry, 0, apState, apProperty, 0);
        break;
    case BSSM_LAND_GA:
        apShader->UpdatePipeline1x_LAND_GA(apGeometry, 0, apState, apProperty, 0);
        break;
    case BSSM_LANDDIFF_A:
        apShader->UpdatePipeline1x_LANDDIFF_A(apGeometry, 0, apState, apProperty, 0);
        break;
    case BSSM_LANDAD_AShp:
        apShader->UpdatePipeline2x_LANDAD_AShp(apGeometry, 0, apState, apProperty, 0);
        break;
    case BSSM_LAND2xDIFF:
        apShader->UpdatePipeline2x_LAND2xDIFF(apGeometry, 0, apState, apProperty, 0);
        break;
    case BSSM_LAND2xSPECDIR:
        apShader->UpdatePipeline2x_LAND2xSPECDIR(apGeometry, 0, apState, apProperty, 0);
        break;
    case BSSM_LAND2xSPEC:
        apShader->UpdatePipeline2x_LAND2xSPEC(apGeometry, 0, apState, apProperty, 0);
        break;
    case BSSM_LAND2xDIFF_A:
        apShader->UpdatePipeline2x_LAND2xDIFF_A(apGeometry, 0, apState, apProperty, 0);
        break;
    case BSSM_LAND2xSPECDIR_A:
        apShader->UpdatePipeline2x_LAND2xSPECDIR_A(apGeometry, 0, apState, apProperty, 0);
        break;
    case BSSM_LAND2xSPEC_A:
        apShader->UpdatePipeline2x_LAND2xSPEC_A(apGeometry, 0, apState, apProperty, 0);
        break;
    case BSSM_LAND2xSPECDIR_Shp:
        apShader->UpdatePipeline2x_LAND2xSPECDIR_Shp(apGeometry, 0, apState, apProperty, 0);
        break;
    case BSSM_LAND2xSPECDIR_AShp:
        apShader->UpdatePipeline2x_LAND2xSPECDIR_AShp(apGeometry, 0, apState, apProperty, 0);
        break;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    case BSSM_LANDLO_A:
        apShader->UpdatePipeline2x_LANDLO_A(apGeometry, 0, apState, apProperty, 0);
        break;
#endif
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007C9110 XB1.2.1 0x826E5130 PC1.2 0x007D7F40 PC1.1 0x00871590 PC1.0 0x00871380 XB1.0 ?.
UInt32 ShadowLightShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    m_pkD3DRenderState->ApplyStencil((NiStencilProperty*)pkState->GetAt(5));
    m_pkD3DRenderState->ApplyWireframe((NiWireframeProperty*)pkState->GetAt(8));
    return 0;
}

// Applies one light to a slot, picking the writer by the current mode.
void SetSceneLight(SInt32 aiSlot, ShadowSceneLight* apLight, float afScale);

// Applies every light of one slot list when it differs from another list.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007F60F0 XB1.2.1 0x82711748 PC1.2 0x00805350 PC1.1 0x008B8C20 PC1.0 0x008B8A10 XB1.0 ?.
void BSBatchRenderer::UpdatePassLights(UInt16 ausUnused, BSShaderProperty::RenderPass* apNew, BSShaderLightingProperty* apSource, BSShaderProperty::RenderPass* apOld)
{
    float fScale = apSource->fForcedDarkness;
    for (UInt8 ucIndex = 0; ucIndex < apNew->ucMaxNumLights; ucIndex++)
    {
        ShadowSceneLight* pLight = apNew->ppSceneLights[ucIndex];
        if (!apOld || ucIndex >= apOld->ucMaxNumLights || pLight != apOld->ppSceneLights[ucIndex])
            SetSceneLight(ucIndex, pLight, fScale);
    }
}

// Sets the used flag of one constant entry for a light combination.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void SetShadowLightEntryUsed(NiD3DShaderConstantMapEntry* apEntry, SInt32 aiShift, UInt32 auiWant, UInt32 auiHave, bool abFlag, UInt32 auiMask)
{
    if (apEntry)
    {
        UInt32 uiBit = 1 << aiShift;
        if ((auiWant & uiBit) && !(auiHave & uiBit))
            apEntry->m_bActive = (abFlag && !(auiMask & uiBit)) ? (UInt8)0 : (UInt8)1;
    }
}

// Enables the constant entries used by one light combination and refreshes both maps.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007F68C0 XB1.2.1 0x82711998 PC1.2 0x00805B50 PC1.1 0x008B9470 PC1.0 0x008B9260 XB1.0 ?.
void BSBatchRenderer::EnableLightConstantsForPass(UInt16 ausIndex, bool abFlag, UInt32 auiMaskA, UInt32 auiMaskB, ShadowLightShader* apShader)
{
    UInt32 uiHave = g_auiPassTable0[ausIndex];
    UInt32 uiWant = g_auiPassKey[ausIndex];
    for (UInt32 i = 0; i < 27; i += 3)
    {
        SetShadowLightEntryUsed(ShadowLightShader::pVertexConstantMapEntry[i], i + 1, uiWant, uiHave, abFlag, auiMaskA);
        SetShadowLightEntryUsed(ShadowLightShader::pVertexConstantMapEntry[i + 1], i + 2, uiWant, uiHave, abFlag, auiMaskA);
        SetShadowLightEntryUsed(ShadowLightShader::pVertexConstantMapEntry[i + 2], i + 3, uiWant, uiHave, abFlag, auiMaskA);
    }
    apShader->m_spVertexConstantMap->SortByEnabled();
    uiHave = g_auiPassTable3[ausIndex];
    uiWant = g_auiPassValue[ausIndex];
    SInt32 iShift = 1;
    ShadowLightShader::ConstantMapEntryPtr* ppEntry = ShadowLightShader::pPixelConstantMapEntry;
    for (SInt32 iCount = 17; iCount; iCount--)
    {
        SetShadowLightEntryUsed(*ppEntry, iShift, uiWant, uiHave, abFlag, auiMaskB);
        iShift++;
        ppEntry++;
    }
    apShader->m_spPixelConstantMap->SortByEnabled();
}

// Returns the name of the current shader model version.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007B7070 XB1.2.1 ? PC1.2 0x007C5B70 PC1.1 0x00851800 PC1.0 0x0084F600 XB1.0 ?.
const char* BSShaderManager::GetShaderLevelString()
{
    switch (BSShaderManager::eShaderLevel)
    {
    case 0:
        return "BSSM_SV_NONE";
    case 1:
        return "BSSM_SV_1_X";
    case 2:
        return "BSSM_SV_2_0";
    case 3:
        return "BSSM_SV_2_A96";
    case 4:
        return "BSSM_SV_2_B96";
    case 5:
        return "BSSM_SV_2_A";
    case 6:
        return "BSSM_SV_2_B";
    case 7:
        return "BSSM_SV_3_0";
    }
    return "???";
}

// FUNCTION PC1.2.1 0x007B7170 XB1.2.1 0x826CBAF8 PC1.2 0x007C5C70 PC1.1 0x00851940 PC1.0 0x0084F760 XB1.0 ?.
BSShaderManager::SDInfo::~SDInfo()
{
    spShaderDecl = 0;
    spShader = 0;
}

// GLOBAL PC1.2.1 0x00B42EC0 XB1.2.1 ? PC1.2 0x00B9EA00 PC1.1 0x00B68E68 PC1.0 0x00B4F1B0 XB1.0 ?. Name src: inferred
extern BSShaderManager::SDInfo* g_apShaderSDInfo[28];

extern void FreeParticleGeometry();
extern void FreeBoltGeometry();

// GLOBAL PC1.2.1 0x00B43118 XB1.2.1 ? PC1.2 0x00B9EC58 PC1.1 0x00B690D0 PC1.0 0x00B4F418 XB1.0 ?. Name src: inferred
extern NiPointer<NiRefObject> g_spShadowOverlay;
// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);
extern UInt32 GetGeometryShaderType(NiGeometry* apGeometry, bool abFaceGenModel, bool abSkipPreCache);

// GLOBAL PC1.2.1 0x00B09AE5 XB1.2.1 ? PC1.2 0x00B09AE5 PC1.1 0x00ACAC43 PC1.0 0x00AB5643 XB1.0 ?. Name src: inferred
bool g_bWaterShadowFlag = true;

// Stores the flag and flips the first two components of the LOD land flags.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004EA010 XB1.2.1 ? PC1.2 0x004E9FE0 PC1.1 0x004DFD20 PC1.0 0x004DFF40 XB1.0 ?.
void SetWaterShadowFlag(bool abFlag, float afUnused)
{
    g_bWaterShadowFlag = abFlag;
    NiColorA kSlot = BSShaderManager::GetLODLandFlags();
    if (abFlag)
    {
        kSlot.r = 0.0f;
        kSlot.g = 1.0f;
    }
    else
    {
        kSlot.r = 1.0f;
        kSlot.g = 0.0f;
    }
    BSShaderManager::SetLODLandFlags(kSlot);
}

// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);
extern UInt8 GetCurrentAccumulationHint();
extern float CeilF(float afValue);

// Builds the passes of the current pass type and sets their alpha, depth bias and scissor state.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007C9F30 XB1.2.1 0x826E63C0 PC1.2 0x007D8D60 PC1.1 0x008724D0 PC1.0 0x008722C0 XB1.0 ?.
UInt32 ShadowLightShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    SInt32 iPass = g_iShaderMode;
    NiPointer<NiRefObject> spUnused;
    bool bBlend = false;
    bool bAlphaTest = false;
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetShade();
    int bLighting = pProperty && (SInt32)pProperty->GetShaderPropertyType() >= 1 && (SInt32)pProperty->GetShaderPropertyType() <= 10;
    BSShaderProperty* pLightProperty = bLighting ? pProperty : 0;
    BSShaderProperty* pLight = 0;
    if (pLightProperty)
    {
        int bPPLighting = pProperty && (SInt32)pProperty->GetShaderPropertyType() >= 5 && (SInt32)pProperty->GetShaderPropertyType() <= 10;
        pLight = bPPLighting ? pProperty : 0;
    }
    if (!pProperty)
    {
        if (g_pfnShaderLog)
            g_pfnShaderLog("Attempting to render geometry with a shader, but no shader property", pProperty);
        return 0;
    }
    UpdateSkyConstants((BSShaderPPLightingProperty*)pLight, (NiMaterialProperty*)apState->GetMaterial(), iPass);
    bool bSkinned = (pProperty->ulFlags & 2) > 0;
    bool bForceBlend = (pProperty->ulFlags & 0x100) > 0;
    NiAlphaProperty* pAlpha = apState->GetAlpha();
    if (pAlpha)
    {
        if (pAlpha->GetAlphaTesting())
            bAlphaTest = true;
        if (pProperty->GetAlpha() < 1.0f || (pAlpha->GetAlphaBlending() && bForceBlend))
            bBlend = true;
        else
            pProperty->SetAlpha(1.0f);
    }
    else
        pProperty->SetAlpha(1.0f);
    float* pAmbient = &BSShaderLightingProperty::pShaderLightConstants[0].r;
    float fAlpha = pProperty->GetAlpha();
    NiColorA kAmbient = *(const NiColorA*)pAmbient;
    *(NiColorA*)pAmbient = NiColorA(kAmbient.r, kAmbient.g, kAmbient.b, fAlpha);
#ifndef XENON
    // Pass/light-count debug colouring is not in the Xbox build.
    if (pLight)
    {
        switch ((UInt16)BSShaderManager::usRenderMode)
        {
        case 2:
        {
            UInt16 usCount = ((BSShaderPPLightingProperty*)pLight)->GetNumberofPasses(apGeometry);
            if (usCount > 0x10)
                usCount = 0x10;
            SetLightColorSlot(0, g_akBranchColorsA[usCount]);
            SetLightColorSlot(0x19, NiColorA::BLACK);
            break;
        }
        case 1:
        {
            UInt16 usCount = ((BSShaderLightingProperty*)pLight)->GetNumberofActiveLights();
            if (usCount > 0xA)
                usCount = 0xA;
            SetLightColorSlot(0, g_akBranchColorsB[usCount]);
            SetLightColorSlot(0x19, NiColorA::BLACK);
            break;
        }
        }
    }
#endif
    NiRefObject* pDecl;
    if (bSkinned)
        pDecl = spSkinnedShaderDecl;
    else if (pLight && (pLight->ulFlags & 0x1000) > 0)
        pDecl = spModelSpaceNormShaderDecl;
    else if (iPass == 0x48 || iPass == 0x49 || (iPass >= 0x168 && iPass <= 0x175))
        pDecl = spSplatTexturingShaderDecl;
    else
        pDecl = (NiRefObject*)(NiD3DShaderDeclaration*)m_spDecl7C;
    m_spShaderDecl = (NiD3DShaderDeclaration*)pDecl;
    if (BSShaderManager::bLiteBrite)
    {
        NiColorA kWhite;
        kWhite.r = 1.0f;
        kWhite.g = 1.0f;
        kWhite.b = 1.0f;
        kWhite.a = 1.0f;
        SetLightColorSlot(0, kWhite);
    }
    switch (iPass)
    {
    case BSSM_DEPTHMAP:
        UpdatePipeline2x_DEPTHMAP(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_DEPTHMAP_At:
        UpdatePipeline2x_DEPTHMAP_At(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_DEPTHMAP_S:
        UpdatePipeline2x_DEPTHMAP_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_DEPTHMAP_SAt:
        UpdatePipeline2x_DEPTHMAP_SAt(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ZONLY:
        UpdatePipeline1x_BSSM_ZONLY(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ZONLY_S:
        UpdatePipeline1x_BSSM_ZONLY_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBIENT_OCCLUSION:
        UpdatePipeline1x_AMBIENT_OCCLUSION(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBIENT:
        UpdatePipeline1x_AMBIENT(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBIENT_G:
        UpdatePipeline1x_AMBIENT_G(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBIENT_At:
        UpdatePipeline1x_AMBIENT_At(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBIENT_GAt:
        UpdatePipeline1x_AMBIENT_GAt(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBIENT_S:
        UpdatePipeline1x_AMBIENT_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBIENT_SG:
        UpdatePipeline1x_AMBIENT_SG(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBIENT_SAt:
        UpdatePipeline1x_AMBIENT_SAt(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBIENT_SGAt:
        UpdatePipeline1x_AMBIENT_SGAt(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_FOG:
        UpdatePipeline1x_FOG(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_FOG_A:
        UpdatePipeline1x_FOG_A(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_FOG_S:
        UpdatePipeline1x_FOG_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_FOG_SA:
        UpdatePipeline1x_FOG_SA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ENVMAP:
        UpdatePipeline1x_ENVMAP(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ENVMAP_Vc:
        UpdatePipeline1x_ENVMAP_Vc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ENVMAP_S:
        UpdatePipeline1x_ENVMAP_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ENVMAP_SVc:
        UpdatePipeline1x_ENVMAP_SVc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_DIFFUSEDIR:
        UpdatePipeline1x_DIFFUSEDIR(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_DIFFUSEPT:
        UpdatePipeline1x_DIFFUSEPT(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_DIFFUSEDIR_S:
        UpdatePipeline1x_DIFFUSEDIR_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_DIFFUSEPT_S:
        UpdatePipeline1x_DIFFUSEPT_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_TEXTURE:
        UpdatePipeline1x_TEXTURE(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_TEXTURE_Fg:
        UpdatePipeline1x_TEXTURE_Fg(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_TEXTURE_H:
        UpdatePipeline1x_TEXTURE_H(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_TEXTURE_S:
        UpdatePipeline1x_TEXTURE_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_TEXTURE_Vc:
        UpdatePipeline1x_TEXTURE_Vc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_TEXTURE_SVc:
        UpdatePipeline1x_TEXTURE_SVc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_TEXTURE_SFg:
        UpdatePipeline1x_TEXTURE_SFg(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_SPECULARDIR:
        UpdatePipeline1x_SPECULARDIR(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_SPECULARPT:
        UpdatePipeline1x_SPECULARPT(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_SPECULARDIR_S:
        UpdatePipeline1x_SPECULARDIR_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_SPECULARPT_S:
        UpdatePipeline1x_SPECULARPT_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX:
        UpdatePipeline1x_AMBDIFFTEX(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_Vc:
        UpdatePipeline1x_AMBDIFFTEX_Vc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_F:
        UpdatePipeline1x_AMBDIFFTEX_F(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_FVc:
        UpdatePipeline1x_AMBDIFFTEX_FVc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_G:
        UpdatePipeline1x_AMBDIFFTEX_G(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_GVc:
        UpdatePipeline1x_AMBDIFFTEX_GVc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_FG:
        UpdatePipeline1x_AMBDIFFTEX_FG(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_FGVc:
        UpdatePipeline1x_AMBDIFFTEX_FGVc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_Fg:
        UpdatePipeline1x_AMBDIFFTEX_Fg(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_A:
        UpdatePipeline1x_AMBDIFFTEX_A(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_AVc:
        UpdatePipeline1x_AMBDIFFTEX_AVc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_FA:
        UpdatePipeline1x_AMBDIFFTEX_FA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_FAVc:
        UpdatePipeline1x_AMBDIFFTEX_FAVc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_GA:
        UpdatePipeline1x_AMBDIFFTEX_GA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_GAVc:
        UpdatePipeline1x_AMBDIFFTEX_GA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_FgA:
        UpdatePipeline1x_AMBDIFFTEX_FgA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_FFg:
        UpdatePipeline1x_AMBDIFFTEX_FFg(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_FGA:
        UpdatePipeline1x_AMBDIFFTEX_FGA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_FGAVc:
        UpdatePipeline1x_AMBDIFFTEX_FGAVc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_GFgA:
        UpdatePipeline1x_AMBDIFFTEX_GFgA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_FGFgA:
        UpdatePipeline1x_AMBDIFFTEX_FGFgA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_S:
        UpdatePipeline1x_AMBDIFFTEX_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SVc:
        UpdatePipeline1x_AMBDIFFTEX_SVc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SF:
        UpdatePipeline1x_AMBDIFFTEX_SF(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SFVc:
        UpdatePipeline1x_AMBDIFFTEX_SFVc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SG:
        UpdatePipeline1x_AMBDIFFTEX_SG(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SGVc:
        UpdatePipeline1x_AMBDIFFTEX_SG(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SFG:
        UpdatePipeline1x_AMBDIFFTEX_SFG(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SFGVc:
        UpdatePipeline1x_AMBDIFFTEX_SFGVc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SFg:
        UpdatePipeline1x_AMBDIFFTEX_SFg(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SFFg:
        UpdatePipeline1x_AMBDIFFTEX_SFFg(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SFA:
        UpdatePipeline1x_AMBDIFFTEX_SFA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SFAVc:
        UpdatePipeline1x_AMBDIFFTEX_SFAVc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SGA:
        UpdatePipeline1x_AMBDIFFTEX_SGA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SGAVc:
        UpdatePipeline1x_AMBDIFFTEX_SGAVc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SFgA:
        UpdatePipeline1x_AMBDIFFTEX_SFgA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SFGA:
        UpdatePipeline1x_AMBDIFFTEX_SFGA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SFGAVc:
        UpdatePipeline1x_AMBDIFFTEX_SFGAVc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SGFgA:
        UpdatePipeline1x_AMBDIFFTEX_SGFgA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SFGFgA:
        UpdatePipeline1x_AMBDIFFTEX_SFGFgA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SA:
        UpdatePipeline1x_AMBDIFFTEX_SA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFTEX_SAVc:
        UpdatePipeline1x_AMBDIFFTEX_SAVc(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFDIRANDPT:
        UpdatePipeline1x_AMBDIFFDIRANDPT(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AMBDIFFDIRANDPT_S:
        UpdatePipeline1x_AMBDIFFDIRANDPT_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_TEXEFFECT:
        UpdatePipeline1x_TEXEFFECT(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_TEXEFFECT_S:
        UpdatePipeline1x_TEXEFFECT_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_TEXEFFECT:
        UpdatePipeline2x_TEXEFFECT(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_TEXEFFECT_S:
        UpdatePipeline2x_TEXEFFECT_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_LANDAD:
        UpdatePipeline1x_LANDAD(apGeometry, apSkin, apState, pLight, true);
        break;
    case BSSM_LANDAD_A:
        UpdatePipeline1x_LANDAD_A(apGeometry, apSkin, apState, pLight, true);
        break;
    case BSSM_LAND_G:
        UpdatePipeline1x_LAND_G(apGeometry, apSkin, apState, pLight, true);
        break;
    case BSSM_LAND_GA:
        UpdatePipeline1x_LAND_GA(apGeometry, apSkin, apState, pLight, true);
        break;
    case BSSM_LANDDIFF:
        UpdatePipeline1x_LANDDIFF(apGeometry, apSkin, apState, pLight, true);
        break;
    case BSSM_LANDDIFF_A:
        UpdatePipeline1x_LANDDIFF_A(apGeometry, apSkin, apState, pLight, true);
        break;
    case BSSM_LANDAD_Shp:
        UpdatePipeline2x_LANDAD_Shp(apGeometry, apSkin, apState, pLight, true);
        break;
    case BSSM_LANDAD_AShp:
        UpdatePipeline2x_LANDAD_AShp(apGeometry, apSkin, apState, pLight, true);
        break;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    case BSSM_LANDLO_A:
        UpdatePipeline2x_LANDLO_A(apGeometry, apSkin, apState, pLight, true);
        break;
#endif
    case BSSM_LAND2xDIFF:
        UpdatePipeline2x_LAND2xDIFF(apGeometry, apSkin, apState, pLight, true);
        break;
    case BSSM_LAND2xSPECDIR:
        UpdatePipeline2x_LAND2xSPECDIR(apGeometry, apSkin, apState, pLight, true);
        break;
    case BSSM_LAND2xSPEC:
        UpdatePipeline2x_LAND2xSPEC(apGeometry, apSkin, apState, pLight, true);
        break;
    case BSSM_LAND2xDIFF_A:
        UpdatePipeline2x_LAND2xDIFF_A(apGeometry, apSkin, apState, pLight, true);
        break;
    case BSSM_LAND2xSPECDIR_A:
        UpdatePipeline2x_LAND2xSPECDIR_A(apGeometry, apSkin, apState, pLight, true);
        break;
    case BSSM_LAND2xSPEC_A:
        UpdatePipeline2x_LAND2xSPEC_A(apGeometry, apSkin, apState, pLight, true);
        break;
    case BSSM_LAND2xSPECDIR_Shp:
        UpdatePipeline2x_LAND2xSPECDIR_Shp(apGeometry, apSkin, apState, pLight, true);
        break;
    case BSSM_LAND2xSPECDIR_AShp:
        UpdatePipeline2x_LAND2xSPECDIR_AShp(apGeometry, apSkin, apState, pLight, true);
        break;
    case BSSM_AD2:
        UpdatePipeline2x_AD2(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AD2_G:
        UpdatePipeline2x_AD2_G(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AD2_S:
        UpdatePipeline2x_AD2_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AD2_SG:
        UpdatePipeline2x_AD2_SG(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AD2_Shp:
        UpdatePipeline2x_AD2_Shp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AD2_GShp:
        UpdatePipeline2x_AD2_GShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AD2_SShp:
        UpdatePipeline2x_AD2_SShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AD2_SGShp:
        UpdatePipeline2x_AD2_SGShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AD3:
        UpdatePipeline2x_AD3(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AD3_G:
        UpdatePipeline2x_AD3_G(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AD3_S:
        UpdatePipeline2x_AD3_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AD3_SG:
        UpdatePipeline2x_AD3_SG(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AD3_Shp:
        UpdatePipeline2x_AD3_Shp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AD3_GShp:
        UpdatePipeline2x_AD3_GShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AD3_SShp:
        UpdatePipeline2x_AD3_SShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_AD3_SGShp:
        UpdatePipeline2x_AD3_SGShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT:
        UpdatePipeline2x_ADT(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT_Mn:
        UpdatePipeline2x_ADT_Mn(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT_G:
        UpdatePipeline2x_ADT_G(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT_H:
        UpdatePipeline2x_ADT_H(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT_S:
        UpdatePipeline2x_ADT_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT_SG:
        UpdatePipeline2x_ADT_SG(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT_SH:
        UpdatePipeline2x_ADT_SH(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT_Sbb:
        UpdatePipeline2x_ADT_Sbb(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT2:
        UpdatePipeline2x_ADT2(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT2_G:
        UpdatePipeline2x_ADT2_G(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT2_H:
        UpdatePipeline2x_ADT2_H(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT2_S:
        UpdatePipeline2x_ADT2_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT2_SG:
        UpdatePipeline2x_ADT2_SG(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT2_SH:
        UpdatePipeline2x_ADT2_SH(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT_Shp:
        UpdatePipeline2x_ADT_Shp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT_MnShp:
        UpdatePipeline2x_ADT_MnShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT_GShp:
        UpdatePipeline2x_ADT_GShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT_HShp:
        UpdatePipeline2x_ADT_HShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT_SShp:
        UpdatePipeline2x_ADT_SShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT_SGShp:
        UpdatePipeline2x_ADT_SGShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT_SHShp:
        UpdatePipeline2x_ADT_SHShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT2_Shp:
        UpdatePipeline2x_ADT2_Shp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT2_GShp:
        UpdatePipeline2x_ADT2_GShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT2_HShp:
        UpdatePipeline2x_ADT2_HShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT2_SShp:
        UpdatePipeline2x_ADT2_SShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT2_SGShp:
        UpdatePipeline2x_ADT2_SGShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADT2_SHShp:
        UpdatePipeline2x_ADT2_SHShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS:
        UpdatePipeline2x_ADTS(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS_G:
        UpdatePipeline2x_ADTS_G(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS_H:
        UpdatePipeline2x_ADTS_H(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS_S:
        UpdatePipeline2x_ADTS_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS_SG:
        UpdatePipeline2x_ADTS_SG(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS_SH:
        UpdatePipeline2x_ADTS_SH(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS2:
        UpdatePipeline2x_ADTS2(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS2_G:
        UpdatePipeline2x_ADTS2_G(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS2_H:
        UpdatePipeline2x_ADTS2_H(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS2_S:
        UpdatePipeline2x_ADTS2_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS2_SG:
        UpdatePipeline2x_ADTS2_SG(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS2_SH:
        UpdatePipeline2x_ADTS2_SH(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS_Shp:
        UpdatePipeline2x_ADTS_Shp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS_GShp:
        UpdatePipeline2x_ADTS_GShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS_HShp:
        UpdatePipeline2x_ADTS_HShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS_SShp:
        UpdatePipeline2x_ADTS_SShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS_SGShp:
        UpdatePipeline2x_ADTS_SGShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS_SHShp:
        UpdatePipeline2x_ADTS_SHShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS2_Shp:
        UpdatePipeline2x_ADTS2_Shp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS2_GShp:
        UpdatePipeline2x_ADTS2_GShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS2_HShp:
        UpdatePipeline2x_ADTS2_HShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS2_SShp:
        UpdatePipeline2x_ADTS2_SShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS2_SGShp:
        UpdatePipeline2x_ADTS2_SGShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_ADTS2_SHShp:
        UpdatePipeline2x_ADTS2_SHShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_DIFFUSEPT2:
        UpdatePipeline2x_DIFFUSEPT2(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_DIFFUSEPT2_S:
        UpdatePipeline2x_DIFFUSEPT2_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_DIFFUSEPT3:
        UpdatePipeline2x_DIFFUSEPT3(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_DIFFUSEPT3_S:
        UpdatePipeline2x_DIFFUSEPT3_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_SPECULARDIR:
        UpdatePipeline2x_SPECULARDIR(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_SPECULARDIR_H:
        UpdatePipeline2x_SPECULARDIR_H(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_SPECULARDIR_S:
        UpdatePipeline2x_SPECULARDIR_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_SPECULARDIR_SH:
        UpdatePipeline2x_SPECULARDIR_SH(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_SPECULARDIR_Shp:
        UpdatePipeline2x_SPECULARDIR_Shp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_SPECULARDIR_HShp:
        UpdatePipeline2x_SPECULARDIR_HShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_SPECULARDIR_SShp:
        UpdatePipeline2x_SPECULARDIR_SShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_SPECULARDIR_SHShp:
        UpdatePipeline2x_SPECULARDIR_SHShp(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_SPECULARPT:
        UpdatePipeline2x_SPECULARPT(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_SPECULARPT_H:
        UpdatePipeline2x_SPECULARPT_H(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_SPECULARPT_S:
        UpdatePipeline2x_SPECULARPT_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_SPECULARPT_SH:
        UpdatePipeline2x_SPECULARPT_SH(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_ENVMAP:
        UpdatePipeline2x_ENVMAP(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_ENVMAP_S:
        UpdatePipeline2x_ENVMAP_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_ENVMAP_W:
        UpdatePipeline2x_ENVMAP_W(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_ENVMAP_EYE:
        UpdatePipeline2x_ENVMAP_EYE(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_DECAL:
        UpdatePipeline1x_DECAL(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_DECAL_A:
        UpdatePipeline1x_DECAL_A(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_SIMPLESHADOW:
        UpdatePipeline2x_SIMPLESHADOW(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_SIMPLESHADOW_S:
        UpdatePipeline2x_SIMPLESHADOW_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_2x_SIMPLESHADOW_LAND:
        UpdatePipeline2x_SIMPLESHADOW_LAND(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_SELFILLUMALPHA:
        UpdatePipeline1x_SELFILLUMALPHA(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_SELFILLUMALPHA_S:
        UpdatePipeline1x_SELFILLUMALPHA_S(apGeometry, apSkin, apState, pLight);
        break;
    
    case BSSM_SELFILLUMALPHABLOCK:
        UpdatePipeline1x_SELFILLUMALPHABLOCK(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_SELFILLUMALPHABLOCK_S:
        UpdatePipeline1x_SELFILLUMALPHABLOCK_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_RENDERNORMALS:
        UpdatePipeline2x_RENDERNORMALS(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_RENDERNORMALS_S:
        UpdatePipeline2x_RENDERNORMALS_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_RENDERNORMALS_FIRE:
        UpdatePipeline2x_RENDERNORMALS_FIRE(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_RENDERNORMALS_CLEAR:
        UpdatePipeline2x_RENDERNORMALS_CLEAR(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_RENDERNORMALS_CLEAR_S:
        UpdatePipeline2x_RENDERNORMALS_CLEAR_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_LOCALMAP:
        UpdatePipeline2x_LOCALMAP(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_LOCALMAP_S:
        UpdatePipeline2x_LOCALMAP_S(apGeometry, apSkin, apState, pLight);
        break;
    case BSSM_LOCALMAP_CLEAR:
        UpdatePipeline2x_LOCALMAP_CLEAR(apGeometry, apSkin, apState, pLight);
        break;
    default:
        return 0;
    }
    if ((iPass >= 0x34 && iPass <= BSSM_FOG_Sb) && !(iPass >= 0x160 && iPass <= 0x167) && !(iPass >= BSSM_DECAL && iPass <= BSSM_2x_TEXEFFECT_S))
    {
        if (GetCurrentAccumulationHint())
        {
            if (!bBlend && pLight->GetAlpha() == 1.0f)
            {
                ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
                if (!bAlphaTest)
                    ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
                else
                {
                    ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
                    ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHAREF, apState->GetAlpha()->GetTestRef(), false);
                    UInt32 uiAlphaFunc;
                    switch (apState->GetAlpha()->GetTestMode())
                    {
                    case 0: uiAlphaFunc = 8; break;
                    case 1: uiAlphaFunc = 2; break;
                    case 2: uiAlphaFunc = 3; break;
                    case 3: uiAlphaFunc = 4; break;
                    case 4: uiAlphaFunc = 5; break;
                    case 5: uiAlphaFunc = 6; break;
                    case 6: uiAlphaFunc = 7; break;
                    default: uiAlphaFunc = 1; break;
                    }
                    ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHAFUNC, uiAlphaFunc, false);
                }
            }
            else
            {
                ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
                m_pkD3DRenderState->ApplyAlpha((NiAlphaProperty*)apState->GetAlpha());
                if (!bAlphaTest)
                    ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
                else
                {
                    ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
                    ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHAREF, apState->GetAlpha()->GetTestRef(), false);
                    UInt32 uiAlphaFunc;
                    switch (apState->GetAlpha()->GetTestMode())
                    {
                    case 0: uiAlphaFunc = 8; break;
                    case 1: uiAlphaFunc = 2; break;
                    case 2: uiAlphaFunc = 3; break;
                    case 3: uiAlphaFunc = 4; break;
                    case 4: uiAlphaFunc = 5; break;
                    case 5: uiAlphaFunc = 6; break;
                    case 6: uiAlphaFunc = 7; break;
                    default: uiAlphaFunc = 1; break;
                    }
                    ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHAFUNC, uiAlphaFunc, false);
                }
            }
            ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
            ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
        }
        else
        {
            ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
            ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
            ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
            if (bAlphaTest)
                ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ZFUNC, 3, false);
            else
                ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ZFUNC, 4, false);
        }
    }
    else if (iPass >= 6 && iPass <= 9)
    {
        m_pkD3DRenderState->ApplyAlpha(apState->GetAlpha());
        if (apState->GetAlpha()->GetAlphaBlending())
        {
            m_pkD3DRenderState->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
            if (!apState->GetAlpha()->GetAlphaTesting())
            {
                m_pkD3DRenderState->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
                m_pkD3DRenderState->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
                m_pkD3DRenderState->SetRenderState(D3DRS_ALPHAREF, 0x80, false);
            }
        }
    }
    else if (iPass >= 4 && iPass <= 222)
    {
        if (bBlend)
        {
            ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
            ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
        }
        else if (bAlphaTest)
        {
            ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
            ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
        }
        else
        {
            ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
            ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
        }
    }
    if (pLight && (pLight->ulFlags & 0x80000) > 0)
    {
        float fSlopeBias = 1.0f;
        ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, *(UInt32*)&fSlopeBias, false);
        float fBias = -0.0005f;
        ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_DEPTHBIAS, *(UInt32*)&fBias, false);
    }
    // Vanilla 1.2.0416 applied D3DRS_DEPTHBIAS = -0.0001f (~1,678 24-bit ULPs) to BSSM_2x_SIMPLESHADOW..+3,
    // pulling occluded actor geometry through front surfaces (#31). Setting 0.0f (#81) caused clip-plane Z-fighting
    // on large world triangles clipped by the shadow frustum's 6 user clip planes (D3DRS_CLIPPLANEENABLE = 63).
    // -2 ULPs constant (-2.0f / 16777215.0f, 839x smaller than vanilla) plus -1.0f slope-scaled bias covers both
    // flat and steep/close-up clipped triangles across D24S8/D32F without reintroducing #31 pull-through;
    // bSave = true restores 0.0f on pass exit so depth bias never leaks to subsequent shaders.
    else if (iPass >= BSSM_2x_SIMPLESHADOW && iPass <= BSSM_2x_SIMPLESHADOW + 3)
    {
        float fSlopeBias = -1.0f;
        ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, *(UInt32*)&fSlopeBias, true);
        float fBias = -2.0f / 16777215.0f;
        ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_DEPTHBIAS, *(UInt32*)&fBias, true);
    }
    else
    {
        float fSlopeBias = 0.0f;
        ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, *(UInt32*)&fSlopeBias, false);
        float fBias = 0.0f;
        ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_DEPTHBIAS, *(UInt32*)&fBias, false);
    }
    BSShaderProperty::RenderPass* pState = BSShaderManager::pCurrentRenderPass;
    if (pState && !pState->bFirstPass)
        BSShaderLightingProperty::pShaderLightConstants[31].g = 0.0f;
    if ((iPass >= 0x123 && iPass <= 0x129) && BSShaderManager::bLightScissor)
    {
        ShadowSceneLight* pSceneLight = *pState->ppSceneLights;
        NiBound kBound;
        kBound.m_kCenter = ((NiLight*)pSceneLight->GetLight())->GetWorldTranslate();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        kBound.m_fRadius = (float)(((NiLight*)pSceneLight->GetLight())->GetSpecularColor().r * 1.2f);
#else
        kBound.m_fRadius = (float)(((NiLight*)pSceneLight->GetLight())->GetSpecularColor().r * 1.2);
#endif
        NiPoint3 kMin;
        NiPoint3 kMax;
        ((NiCamera*)(NiRefObject*)g_spShadowSceneCamera)->ScreenSpaceBoundBound(kBound, kMin, kMax, 1e-05f);
        SInt32 iWidth = BSShaderManager::pRenderer->GetBackbufferWidth();
        SInt32 iHeight = BSShaderManager::pRenderer->GetBackbufferHeight();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        double dX = (kMin.x + 1.0f) * 0.5f;
#else
        double dX = (kMin.x + 1.0) * 0.5;
#endif
        RECT kRect;
        kRect.left = (SInt32)FloorValue((float)iWidth * (0.0 < dX ? dX : 0.0));
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        double dY = (kMax.y + 1.0f) * 0.5f;
        kRect.top = iHeight - (SInt32)CeilF((float)iHeight * (dY < 1.0f ? dY : 1.0f));
        dX = (kMax.x + 1.0f) * 0.5f;
        kRect.right = (SInt32)CeilF((dX < 1.0f ? dX : 1.0f) * (float)iWidth);
        dY = (kMin.y + 1.0f) * 0.5f;
#else
        double dY = (kMax.y + 1.0) * 0.5;
        kRect.top = iHeight - (SInt32)CeilF((float)iHeight * (dY < 1.0 ? dY : 1.0));
        dX = (kMax.x + 1.0) * 0.5;
        kRect.right = (SInt32)CeilF((dX < 1.0 ? dX : 1.0) * (float)iWidth);
        dY = (kMin.y + 1.0) * 0.5;
#endif
        kRect.bottom = iHeight - (SInt32)FloorValue((0.0 < dY ? dY : 0.0) * (float)iHeight);
        ((NiD3DRenderer*)BSShaderManager::pRenderer)->GetD3DDevice()->SetScissorRect(&kRect);
    }
    else
        ShadowLightShader::spPass[iPass]->SetRenderState(D3DRS_SCISSORTESTENABLE, 0, false);
    return 0;
}

// Enables the shared shader entries that belong to a pass type.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0083AC70 XB1.2.1 ? PC1.2 0x0084A0A0 PC1.1 0x008E5980 PC1.0 0x008E5760 XB1.0 ?.
void EnableEntriesForPass(UInt32 auiPass)
{
    UInt16 usPass = (UInt16)auiPass;
    UpdateEntriesForPass(auiPass);
    if ((UInt16)(usPass - BSSM_DECAL) <= 1)
    {
        if (BSShaderManager::eShaderLevel >= 2)
        {
            g_SLEntry_00B44F8C->m_bActive = 1;
            g_SLEntry_00B45084->m_bActive = 1;
            g_SLEntry_00B44F88->m_bActive = 1;
        }
        ShadowLightShader::pVertexConstantMapEntry[18]->m_bActive = 1;
        ShadowLightShader::pPixelConstantMapEntry[14]->m_bActive = 1;
    }
    else if (BSShaderManager::eShaderLevel >= 2)
    {
        g_SLEntry_00B44F8C->m_bActive = 0;
        g_SLEntry_00B45084->m_bActive = 0;
        g_SLEntry_00B44F88->m_bActive = 0;
        ShadowLightShader::pVertexConstantMapEntry[18]->m_bActive = 0;
        ShadowLightShader::pPixelConstantMapEntry[14]->m_bActive = 0;
    }
    if (usPass == BSSM_ADTS_ONELIGHT || usPass == BSSM_ADTS_DIRANDPT)
        ShadowLightShader::pPixelConstantMapEntry[15]->m_bActive = 1;
    else
        ShadowLightShader::pPixelConstantMapEntry[15]->m_bActive = 0;
    if (ShadowLightShader::pPixelConstantMapEntry[8])
        ShadowLightShader::pPixelConstantMapEntry[8]->m_bActive = 0;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x008715C0 PC1.0 0x008713B0 XB1.0 ?.
void ShadowLightShader::UpdatePointLights(const D3DXMATRIX* apMatrix, float afScale, SInt32 auiType, const NiSkinInstance* apSkin)
#else
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007C9140 XB1.2.1 0x826E13F8 PC1.2 0x007D7F70 PC1.1 - PC1.0 - XB1.0 -.
void ShadowLightShader::UpdatePointLights(const D3DXMATRIX* apMatrix, float afScale, UInt32 auiType, const NiSkinInstance* apSkin)
#endif
{
    for (int i = 0; i < 3; i++)
    {
        if (!ShadowLightShader::pVertexConstantMapEntry[10 + i]->m_bActive)
            continue;
        D3DXVECTOR3 kIn(BSShaderLightingProperty::pShaderLightConstants[9+i].r, BSShaderLightingProperty::pShaderLightConstants[9+i].g, BSShaderLightingProperty::pShaderLightConstants[9+i].b);
        D3DXVECTOR3 kOut;
        D3DXVec3TransformCoord(&kOut, &kIn, apMatrix);
        float fW = BSShaderLightingProperty::pShaderLightConstants[17+i].r;
        if (!apSkin)
        {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            if (auiType >= 0x177 && auiType <= 0x179)
#else
            // 1.2 change: pass 0x176 was added, shifting the later pass ids up by one.
            if (auiType >= 0x176 && auiType <= 0x178)
#endif
            {
                kOut.x *= afScale;
                kOut.y *= afScale;
                kOut.z *= afScale;
            }
            else
                fW /= afScale;
        }
        ShadowLightShader::pLightData[i].r = kOut.x;
        ShadowLightShader::pLightData[i].g = kOut.y;
        ShadowLightShader::pLightData[i].b = kOut.z;
        ShadowLightShader::pLightData[i].a = fW;
    }
}

// Calls the pass builder that belongs to the given pass enum and queues its pass.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007F63D0 XB1.2.1 ? PC1.2 0x00805630 PC1.1 0x008B8F00 PC1.0 0x008B8CF0 XB1.0 ?.
void BSBatchRenderer::UpdateSpeedTreeBranchPipeline(NiGeometry* apGeometry, UInt16 ausPassEnum, const NiPropertyState* apState, BSShaderProperty* apProperty, SpeedTreeBranchShader* apShader)
{
    switch (ausPassEnum)
    {
    case BSSM_AMBIENT_Sb:
        apShader->UpdatePipeline1x_AMBIENT(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_AMBDIFFTEX_Sb:
        apShader->UpdatePipeline1x_AMBDIFFTEX(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_AMBDIFFTEX_SbF:
        apShader->UpdatePipeline1x_AMBDIFFTEX_F(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_AMBDIFFDIRANDPT_Sb:
        apShader->UpdatePipeline1x_AMBDIFFDIRANDPT(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_DIFFUSEDIR_Sb:
        apShader->UpdatePipeline1x_DIFFUSEDIR(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_DIFFUSEPT_Sb:
        apShader->UpdatePipeline1x_DIFFUSEPT(apGeometry, 0, apState, apProperty, 1);
        break;
    case 0x113:
        apShader->UpdatePipeline2x_3XRENDERNORMALS_FIRE(apGeometry, 0, apState, apProperty, 1);
        break;
    case 0x114:
        apShader->UpdatePipeline2x_3XRENDERNORMALS_CLEAR(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_TEXTURE_Sb:
        apShader->UpdatePipeline1x_TEXTURE(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_AD2_Sb:
        apShader->UpdatePipeline2x_AD2(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_AD2_SbShp:
        apShader->UpdatePipeline2x_AD2_Shp(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_AD3_Sb:
        apShader->UpdatePipeline2x_AD3(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_AD3_SbShp:
        apShader->UpdatePipeline2x_AD3_Shp(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_ADT_Sb:
        apShader->UpdatePipeline2x_ADT(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_ADT_SbShp:
        apShader->UpdatePipeline2x_ADT_Shp(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_ADT2_Sb:
        apShader->UpdatePipeline2x_ADT2(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_ADT2_SbShp:
        apShader->UpdatePipeline2x_ADT2_Shp(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_ADTS_Sb:
        apShader->UpdatePipeline2x_ADTS(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_ADTS_SbShp:
        apShader->UpdatePipeline2x_ADTS_Shp(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_ADTS2_Sb:
        apShader->UpdatePipeline2x_ADTS2(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_ADTS2_SbShp:
        apShader->UpdatePipeline2x_ADTS2_Shp(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_DIFFUSEPT2_Sb:
        apShader->UpdatePipeline2x_DIFFUSEPT2(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_DIFFUSEPT3_Sb:
        apShader->UpdatePipeline2x_DIFFUSEPT3(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_2x_SPECULARDIR_Sb:
        apShader->UpdatePipeline2x_SPECULARDIR(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_FOG_Sb:
        apShader->UpdatePipeline2x_TEXEFFECT(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_2x_SPECULARPT_Sb:
        apShader->UpdatePipeline2x_SPECULARPT(apGeometry, 0, apState, apProperty, 1);
        break;
    case BSSM_2x_SPECULARDIR_SbShp:
        apShader->UpdatePipeline2x_SPECULARDIR_Shp(apGeometry, 0, apState, apProperty, 1);
        break;
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007CBDC0 XB1.2.1 0x826E8328 PC1.2 0x007DABF0 PC1.1 0x008743A0 PC1.0 0x00874190 XB1.0 ?.
BSShaderManager::SDInfo* ShadowLightShader::CreateShader()
{
    ShadowLightShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 6, 1);
    NiDX9ShaderDeclaration* pB = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 8, 1);
    NiDX9ShaderDeclaration* pC = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 4, 1);
    NiDX9ShaderDeclaration* pD = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 8, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 3, 3, 2, 0);
    pPair->spShaderDecl->SetEntry(2, 5, 4, 3, 0);
    pPair->spShaderDecl->SetEntry(3, 7, 5, 1, 0);
    pPair->spShaderDecl->SetEntry(0, 4, 0xe, 0x80000000, 2, 6, 0, 0);
    pPair->spShaderDecl->SetEntry(0, 5, 0xf, 0x80000001, 2, 7, 0, 0);
    pB->SetEntry(0, 0, 0, 2, 0);
    pB->SetEntry(1, 1, 1, 3, 0);
    pB->SetEntry(2, 2, 2, 4, 0);
    pB->SetEntry(3, 3, 3, 2, 0);
    pB->SetEntry(4, 5, 4, 3, 0);
    pB->SetEntry(5, 7, 5, 1, 0);
    pB->SetEntry(0, 6, 0xe, 0x80000000, 2, 6, 0, 0);
    pB->SetEntry(0, 7, 0xf, 0x80000001, 2, 7, 0, 0);
    pC->SetEntry(0, 0, 0, 2, 0);
    pC->SetEntry(1, 3, 3, 2, 0);
    pC->SetEntry(2, 5, 4, 3, 0);
    pC->SetEntry(3, 7, 5, 1, 0);
    pD->SetEntry(0, 0, 0, 2, 0);
    pD->SetEntry(1, 3, 3, 2, 0);
    pD->SetEntry(2, 5, 4, 3, 0);
    pD->SetEntry(3, 7, 5, 1, 0);
    pD->SetEntry(0, 4, 0xe, 0x80000000, 2, 6, 0, 0);
    pD->SetEntry(0, 5, 0xf, 0x80000001, 2, 7, 0, 0);
    pD->SetEntry(0, 6, 8, 0x80000002, 3, 5, 1, 0);
    pD->SetEntry(0, 7, 9, 0x80000003, 3, 5, 2, 0);
    NiObject* pRaw = (NiObject*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    NiObject* pDecl;
    pDecl = pRaw;
    if (!pRaw)
    {
        pDecl = pRaw;
    }
    else
    {
        bool bKind = pRaw->IsKindOf(&NiObject::ms_RTTI);
        pDecl = bKind ? pRaw : 0;
    }
    bool bKindB = ((NiObject*)pB)->IsKindOf(&NiObject::ms_RTTI);
    NiObject* pDeclB = bKindB ? (NiObject*)pB : 0;
    bool bKindC = ((NiObject*)pC)->IsKindOf(&NiObject::ms_RTTI);
    NiObject* pDeclC = bKindC ? (NiObject*)pC : 0;
    bool bKindD = ((NiObject*)pD)->IsKindOf(&NiObject::ms_RTTI);
    NiObject* pDeclD = bKindD ? (NiObject*)pD : 0;
    pshader = new ShadowLightShader((NiD3DShaderDeclaration*)pDecl, (NiRefObject*)pDeclB, (NiRefObject*)pDeclC, (NiRefObject*)pDeclD);
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pshader->PreparePasses();
    pshader->CreateConstantMaps();
    pPair->spShader = pshader;
    ((ShadowLightShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// INIT PC1.2.1 0x00A11300 XB1.2.1 ? PC1.2 0x00A048D0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B44FD8 XB1.2.1 ? PC1.2 0x00BA0B58 PC1.1 0x00B6B074 PC1.0 0x00B513F4 XB1.0 ?. Name src: FNV PDB
NiColorA ShadowLightShader::pLightData[4];

// INIT PC1.2.1 0x00A11370 XB1.2.1 ? PC1.2 0x00A04940 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B454D8 XB1.2.1 ? PC1.2 0x00BA1058 PC1.1 0x00B6B0A8 PC1.0 0x00B51428 XB1.0 ?. Name src: inferred
NiColorA g_akShadowLightLightDirs[4];

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007FAA90 XB1.2.1 0x82724EA0 PC1.2 0x0081A6F0 PC1.1 0x008A9080 PC1.0 0x008927C0 XB1.0 ?.
void ShadowLightShader::LoadShaders()
{
    LoadVertexShaders();
    LoadPixelShaders();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0091FEA0 XB1.2.1 ? PC1.2 F0x0060E1E0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
SInt32 ShadowLightShader::GetShaderType()
{
    return 1;
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool ShadowLightShader::PreparePasses()
{
    return true;
}
