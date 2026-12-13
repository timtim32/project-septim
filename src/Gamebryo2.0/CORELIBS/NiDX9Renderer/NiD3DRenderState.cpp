// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DRenderState.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9RenderState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDitherProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFogProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiShadeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSpecularProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "SDK/DirectX9/D3D9Device.h"
#define NI_D3D_RENDER_STATE_FUNCTIONS

// GLOBAL PC1.2.1 0x00B427E0 XB1.2.1 ? PC1.2 0x00BA3C18 PC1.1 0x00B00E00 PC1.0 0x00AE7180 XB1.0 ?. Name src: inferred
UInt16 g_auiTextureStageStateMap[34];
// GLOBAL PC1.2.1 0x00B427B0 XB1.2.1 0x82A846F8 PC1.2 0x00BA3BE8 PC1.1 0x00B00DD0 PC1.0 0x00AE7150 XB1.0 ?. Name src: FNV PDB
UInt16 NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex[14];
// GLOBAL PC1.2.1 0x00B427CC XB1.2.1 ? PC1.2 0x00BA3C04 PC1.1 0x00B00DEC PC1.0 0x00AE716C XB1.0 ?. Name src: inferred
UInt32 g_auiMappedSamplerStates[5];
// GLOBAL PC1.2.1 0x00A88D38 XB1.2.1 ? PC1.2 0x00A7F168 PC1.1 0x00A47648 PC1.0 0x00A36AC0 XB1.0 ?. Name src: inferred
extern float g_fNormalizeUpperBound;
// GLOBAL PC1.2.1 0x00A88D40 XB1.2.1 ? PC1.2 0x00A796A8 PC1.1 0x00A46974 PC1.0 0x00A35DC4 XB1.0 ?. Name src: inferred
extern double g_dNormalizeLowerBound;
// GLOBAL PC1.2.1 0x00B42824 XB1.2.1 ? PC1.2 0x00BA3C5C PC1.1 0x00B00E44 PC1.0 0x00AE71C4 XB1.0 ?. Name src: inferred
UInt16 g_auiMappedTextureStageStates[8];

// GLOBAL PC1.2.1 0x00B29FB8 XB1.2.1 ? PC1.2 0x00B2AB58 PC1.1 0x00AE4488 PC1.0 0x00ACEE78 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiD3DRenderState::RenderStateInitialValue NiD3DRenderState::ms_akInitialRenderStateSettings[257] =
{
    { D3DRS_ZENABLE, 0 },
    { D3DRS_FILLMODE, 3 },
    { D3DRS_SHADEMODE, 2 },
    { D3DRS_ZWRITEENABLE, 1 },
    { D3DRS_ALPHATESTENABLE, 0 },
    { D3DRS_LASTPIXEL, 1 },
    { D3DRS_SRCBLEND, 2 },
    { D3DRS_DESTBLEND, 1 },
    { D3DRS_CULLMODE, 3 },
    { D3DRS_ZFUNC, 4 },
    { D3DRS_ALPHAREF, 0 },
    { D3DRS_ALPHAFUNC, 8 },
    { D3DRS_DITHERENABLE, 0 },
    { D3DRS_ALPHABLENDENABLE, 0 },
    { D3DRS_FOGENABLE, 0 },
    { D3DRS_SPECULARENABLE, 0 },
    { D3DRS_FOGCOLOR, 0 },
    { D3DRS_FOGTABLEMODE, 0 },
    { D3DRS_FOGSTART, 0 },
    { D3DRS_FOGEND, 0x3F800000 },
    { D3DRS_FOGDENSITY, 0x3F800000 },
    { D3DRS_RANGEFOGENABLE, 0 },
    { D3DRS_STENCILENABLE, 0 },
    { D3DRS_STENCILFAIL, 1 },
    { D3DRS_STENCILZFAIL, 1 },
    { D3DRS_STENCILPASS, 1 },
    { D3DRS_STENCILFUNC, 8 },
    { D3DRS_STENCILREF, 0 },
    { D3DRS_STENCILMASK, 0xFFFFFFFF },
    { D3DRS_STENCILWRITEMASK, 0xFFFFFFFF },
    { D3DRS_TEXTUREFACTOR, 0xFFFFFFFF },
    { D3DRS_WRAP0, 0 },
    { D3DRS_WRAP1, 0 },
    { D3DRS_WRAP2, 0 },
    { D3DRS_WRAP3, 0 },
    { D3DRS_WRAP4, 0 },
    { D3DRS_WRAP5, 0 },
    { D3DRS_WRAP6, 0 },
    { D3DRS_WRAP7, 0 },
    { D3DRS_CLIPPING, 1 },
    { D3DRS_LIGHTING, 1 },
    { D3DRS_AMBIENT, 0 },
    { D3DRS_FOGVERTEXMODE, 0 },
    { D3DRS_COLORVERTEX, 1 },
    { D3DRS_LOCALVIEWER, 1 },
    { D3DRS_NORMALIZENORMALS, 0 },
    { D3DRS_DIFFUSEMATERIALSOURCE, 1 },
    { D3DRS_SPECULARMATERIALSOURCE, 2 },
    { D3DRS_AMBIENTMATERIALSOURCE, 0 },
    { D3DRS_EMISSIVEMATERIALSOURCE, 0 },
    { D3DRS_VERTEXBLEND, 0 },
    { D3DRS_CLIPPLANEENABLE, 0 },
    { D3DRS_POINTSIZE, 0x3F800000 },
    { D3DRS_POINTSIZE_MIN, 0x3F800000 },
    { D3DRS_POINTSPRITEENABLE, 0 },
    { D3DRS_POINTSCALEENABLE, 0 },
    { D3DRS_POINTSCALE_A, 0x3F800000 },
    { D3DRS_POINTSCALE_B, 0 },
    { D3DRS_POINTSCALE_C, 0 },
    { D3DRS_MULTISAMPLEANTIALIAS, 1 },
    { D3DRS_MULTISAMPLEMASK, 0xFFFFFFFF },
    { D3DRS_PATCHEDGESTYLE, 0 },
    { D3DRS_DEBUGMONITORTOKEN, 0 },
    { D3DRS_POINTSIZE_MAX, 0x42800000 },
    { D3DRS_INDEXEDVERTEXBLENDENABLE, 0 },
    { D3DRS_COLORWRITEENABLE, 15 },
    { D3DRS_TWEENFACTOR, 0 },
    { D3DRS_BLENDOP, 1 },
    { D3DRS_POSITIONDEGREE, 3 },
    { D3DRS_NORMALDEGREE, 1 },
    { D3DRS_SCISSORTESTENABLE, 0 },
    { D3DRS_SLOPESCALEDEPTHBIAS, 0 },
    { D3DRS_ANTIALIASEDLINEENABLE, 0 },
    { D3DRS_MINTESSELLATIONLEVEL, 0x3F800000 },
    { D3DRS_MAXTESSELLATIONLEVEL, 0x3F800000 },
    { D3DRS_ADAPTIVETESS_X, 0 },
    { D3DRS_ADAPTIVETESS_Y, 0 },
    { D3DRS_ADAPTIVETESS_Z, 0x3F800000 },
    { D3DRS_ADAPTIVETESS_W, 0 },
    { D3DRS_ENABLEADAPTIVETESSELLATION, 0 },
    { D3DRS_TWOSIDEDSTENCILMODE, 0 },
    { D3DRS_CCW_STENCILFAIL, 1 },
    { D3DRS_CCW_STENCILZFAIL, 1 },
    { D3DRS_CCW_STENCILPASS, 1 },
    { D3DRS_CCW_STENCILFUNC, 8 },
    { D3DRS_COLORWRITEENABLE1, 15 },
    { D3DRS_COLORWRITEENABLE2, 15 },
    { D3DRS_COLORWRITEENABLE3, 15 },
    { D3DRS_BLENDFACTOR, 0xFFFFFFFF },
    { D3DRS_SRGBWRITEENABLE, 0 },
    { D3DRS_DEPTHBIAS, 0 },
    { D3DRS_WRAP8, 0 },
    { D3DRS_WRAP9, 0 },
    { D3DRS_WRAP10, 0 },
    { D3DRS_WRAP11, 0 },
    { D3DRS_WRAP12, 0 },
    { D3DRS_WRAP13, 0 },
    { D3DRS_WRAP14, 0 },
    { D3DRS_WRAP15, 0 },
    { D3DRS_SEPARATEALPHABLENDENABLE, 0 },
    { D3DRS_SRCBLENDALPHA, 2 },
    { D3DRS_DESTBLENDALPHA, 1 },
    { D3DRS_BLENDOPALPHA, 1 },
    { (D3DRENDERSTATETYPE)0xFFFFFFFF, 0xFFFFFFFF },
};
// GLOBAL PC1.2.1 0x00B2A7C0 XB1.2.1 ? PC1.2 0x00B2B360 PC1.1 0x00AE4C90 PC1.0 0x00ACF680 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiD3DRenderState::TextureStageStateInitialValue NiD3DRenderState::ms_akInitialTextureStageStateSettings[9] =
{
    { D3DTSS_COLOROP, 4 },
    { D3DTSS_COLORARG1, 2 },
    { D3DTSS_COLORARG2, 1 },
    { D3DTSS_ALPHAOP, 2 },
    { D3DTSS_ALPHAARG1, 2 },
    { D3DTSS_ALPHAARG2, 1 },
    { D3DTSS_BUMPENVMAT00, 0 },
    { (D3DTEXTURESTAGESTATETYPE)0xFFFFFFFF, 0xFFFFFFFF },
};
// GLOBAL PC1.2.1 0x00B2A808 XB1.2.1 ? PC1.2 0x00B2B3A8 PC1.1 0x00000010 PC1.0 0x00000010 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiD3DRenderState::SamplerStateInitialValue NiD3DRenderState::ms_akInitialSamplerStateSettings[6] =
{
    { D3DSAMP_ADDRESSU, 1 },
    { D3DSAMP_ADDRESSV, 1 },
    { D3DSAMP_MAGFILTER, 1 },
    { D3DSAMP_MINFILTER, 1 },
    { D3DSAMP_MIPFILTER, 0 },
    { (unsigned int)0xFFFFFFFF, 0xFFFFFFFF },
};

// Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007802D0 XB1.2.1 ? PC1.2 0x008C1640 PC1.1 0x006E5190 PC1.0 0x006E5320 XB1.0 ?.
NiD3DRenderState::NiD3DRenderState(NiD3DRenderer* pkD3DRenderer) :
    m_spDisabledAlphaProperty(0),
    m_fFogColorR(0.0f),
    m_fFogColorG(0.0f),
    m_fFogColorB(0.0f),
    m_spShaderConstantManager(0),
    m_pkD3DDevice(0),
    m_pkD3DRenderer(0)
{
    SetD3DRenderer(pkD3DRenderer);

    m_aD3DVertexBlendMappings[0] = D3DVBF_DISABLE;
    m_aD3DVertexBlendMappings[1] = D3DVBF_1WEIGHTS;
    m_aD3DVertexBlendMappings[2] = D3DVBF_1WEIGHTS;
    m_aD3DVertexBlendMappings[3] = D3DVBF_2WEIGHTS;
    m_aD3DVertexBlendMappings[4] = D3DVBF_3WEIGHTS;

    m_uiAlphaBlendMask0 = 0;
    m_uiAlphaBlendMask1 = 0;

    m_spDisabledAlphaProperty = new NiAlphaProperty;

    m_auiAlphaBlendModes[NiAlphaProperty::ALPHA_ONE] = D3DBLEND_ONE;
    m_auiAlphaBlendModes[NiAlphaProperty::ALPHA_ZERO] = D3DBLEND_ZERO;
    m_auiAlphaBlendModes[NiAlphaProperty::ALPHA_SRCCOLOR] = D3DBLEND_SRCCOLOR;
    m_auiAlphaBlendModes[NiAlphaProperty::ALPHA_INVSRCCOLOR] =
        D3DBLEND_INVSRCCOLOR;
    m_auiAlphaBlendModes[NiAlphaProperty::ALPHA_DESTCOLOR] = D3DBLEND_DESTCOLOR;
    m_auiAlphaBlendModes[NiAlphaProperty::ALPHA_INVDESTCOLOR] =
        D3DBLEND_INVDESTCOLOR;
    m_auiAlphaBlendModes[NiAlphaProperty::ALPHA_SRCALPHA] = D3DBLEND_SRCALPHA;
    m_auiAlphaBlendModes[NiAlphaProperty::ALPHA_INVSRCALPHA] =
        D3DBLEND_INVSRCALPHA;
    m_auiAlphaBlendModes[NiAlphaProperty::ALPHA_DESTALPHA] = D3DBLEND_DESTALPHA;
    m_auiAlphaBlendModes[NiAlphaProperty::ALPHA_INVDESTALPHA] =
        D3DBLEND_INVDESTALPHA;
    m_auiAlphaBlendModes[NiAlphaProperty::ALPHA_SRCALPHASAT] =
        D3DBLEND_SRCALPHASAT;

    m_auiAlphaTestModes[NiAlphaProperty::TEST_ALWAYS] = D3DCMP_ALWAYS;
    m_auiAlphaTestModes[NiAlphaProperty::TEST_LESS] = D3DCMP_LESS;
    m_auiAlphaTestModes[NiAlphaProperty::TEST_EQUAL] = D3DCMP_EQUAL;
    m_auiAlphaTestModes[NiAlphaProperty::TEST_LESSEQUAL] = D3DCMP_LESSEQUAL;
    m_auiAlphaTestModes[NiAlphaProperty::TEST_GREATER] = D3DCMP_GREATER;
    m_auiAlphaTestModes[NiAlphaProperty::TEST_NOTEQUAL] = D3DCMP_NOTEQUAL;
    m_auiAlphaTestModes[NiAlphaProperty::TEST_GREATEREQUAL] =
        D3DCMP_GREATEREQUAL;
    m_auiAlphaTestModes[NiAlphaProperty::TEST_NEVER] = D3DCMP_NEVER;

    m_auiStencilTestModes[7] = D3DCMP_ALWAYS;
    m_auiStencilTestModes[1] = D3DCMP_LESS;
    m_auiStencilTestModes[2] = D3DCMP_EQUAL;
    m_auiStencilTestModes[3] = D3DCMP_LESSEQUAL;
    m_auiStencilTestModes[4] = D3DCMP_GREATER;
    m_auiStencilTestModes[5] = D3DCMP_NOTEQUAL;
    m_auiStencilTestModes[6] = D3DCMP_GREATEREQUAL;
    m_auiStencilTestModes[0] = D3DCMP_NEVER;

    m_auiStencilActions[0] = D3DSTENCILOP_KEEP;
    m_auiStencilActions[1] = D3DSTENCILOP_ZERO;
    m_auiStencilActions[2] = D3DSTENCILOP_REPLACE;
    m_auiStencilActions[3] = D3DSTENCILOP_INCRSAT;
    m_auiStencilActions[4] = D3DSTENCILOP_DECRSAT;
    m_auiStencilActions[5] = D3DSTENCILOP_INVERT;

    m_auiCullModes[0] = D3DCULL_CW;
    m_auiCullModes[2] = D3DCULL_CW;
    m_auiCullModes[4] = D3DCULL_CCW;
    m_auiCullModes[6] = D3DCULL_NONE;
    m_auiCullModes[1] = D3DCULL_CCW;
    m_auiCullModes[3] = D3DCULL_CCW;
    m_auiCullModes[5] = D3DCULL_CW;
    m_auiCullModes[7] = D3DCULL_NONE;

    m_uiLeftHanded = 0;

    m_fCameraNear = 0.0f;
    m_fCameraFar = 0.0f;
    m_fCameraDepthRange = 0.0f;
    m_fMaxFogFactor = 0.0f;
    m_fMaxFogValue = 1.0f;

    *reinterpret_cast<NiColor*>(&m_fFogColorR) = NiColor::BLACK;
    m_uiCurrentFogColor = D3DCOLOR_XRGB(
        (unsigned char)(255.0f * m_fFogColorR),
        (unsigned char)(255.0f * m_fFogColorG),
        (unsigned char)(255.0f * m_fFogColorB));

    m_uiStateFlags = 0;

    m_auiCompareFunctions[0] = D3DCMP_ALWAYS;
    m_auiCompareFunctions[1] = D3DCMP_LESS;
    m_auiCompareFunctions[2] = D3DCMP_EQUAL;
    m_auiCompareFunctions[3] = D3DCMP_LESSEQUAL;
    m_auiCompareFunctions[4] = D3DCMP_GREATER;
    m_auiCompareFunctions[5] = D3DCMP_NOTEQUAL;
    m_auiCompareFunctions[6] = D3DCMP_GREATEREQUAL;
    m_auiCompareFunctions[7] = D3DCMP_NEVER;

    m_bForceNormalizeNormals = false;
    m_bInternalNormalizeNormals = false;

    memset(g_auiTextureStageStateMap, 0xFFFF, 33 * sizeof(UInt16));
    g_auiTextureStageStateMap[D3DTSS_COLOROP] = 0;
    g_auiTextureStageStateMap[D3DTSS_COLORARG1] = 1;
    g_auiTextureStageStateMap[D3DTSS_COLORARG2] = 2;
    g_auiTextureStageStateMap[D3DTSS_ALPHAOP] = 3;
    g_auiTextureStageStateMap[D3DTSS_ALPHAARG1] = 4;
    g_auiTextureStageStateMap[D3DTSS_ALPHAARG2] = 5;
    g_auiTextureStageStateMap[D3DTSS_BUMPENVMAT00] = 6;
    g_auiTextureStageStateMap[D3DTSS_TEXTURETRANSFORMFLAGS] = 7;
    g_auiMappedTextureStageStates[0] = D3DTSS_COLOROP;
    g_auiMappedTextureStageStates[1] = D3DTSS_COLORARG1;
    g_auiMappedTextureStageStates[2] = D3DTSS_COLORARG2;
    g_auiMappedTextureStageStates[3] = D3DTSS_ALPHAOP;
    g_auiMappedTextureStageStates[4] = D3DTSS_ALPHAARG1;
    g_auiMappedTextureStageStates[5] = D3DTSS_ALPHAARG2;
    g_auiMappedTextureStageStates[6] = D3DTSS_BUMPENVMAT00;
    g_auiMappedTextureStageStates[7] = D3DTSS_TEXTURETRANSFORMFLAGS;

    memset(NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex, 0xFFFF, 14 * sizeof(UInt16));
    NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex[D3DSAMP_ADDRESSU] = 0;
    NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex[D3DSAMP_ADDRESSV] = 1;
    NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex[D3DSAMP_MAGFILTER] = 2;
    NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex[D3DSAMP_MINFILTER] = 3;
    NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex[D3DSAMP_MIPFILTER] = 4;
    g_auiMappedSamplerStates[0] = D3DSAMP_ADDRESSU;
    g_auiMappedSamplerStates[1] = D3DSAMP_ADDRESSV;
    g_auiMappedSamplerStates[2] = D3DSAMP_MAGFILTER;
    g_auiMappedSamplerStates[3] = D3DSAMP_MINFILTER;
    g_auiMappedSamplerStates[4] = D3DSAMP_MIPFILTER;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00780840 XB1.2.1 ? PC1.2 0x008C1BB0 PC1.1 0x006E56B0 PC1.0 0x006E5840 XB1.0 ?.
void NiD3DRenderState::UpdateRenderState(const NiPropertyState* state)
{
    ApplyWireframe(reinterpret_cast<const NiWireframeProperty*>(state->GetAt(8)));
    ApplyShading(reinterpret_cast<const NiShadeProperty*>(state->GetAt(4)));
    ApplyAlpha(reinterpret_cast<const NiAlphaProperty*>(state->GetAt(0)));
    ApplyZBuffer(reinterpret_cast<const NiZBufferProperty*>(state->GetAt(9)));
    ApplyStencil(reinterpret_cast<const NiStencilProperty*>(state->GetAt(5)));
    ApplyMaterial(reinterpret_cast<const NiMaterialProperty*>(state->GetAt(2)));
}

// GameBryo 2.3 routes these deprecated NiD3DRenderState names through the
// DX9 render-state implementation.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077F8B0 XB1.2.1 ? PC1.2 0x008C0C30 PC1.1 0x006E47F0 PC1.0 0x006E4990 XB1.0 ?.
void NiD3DRenderState::ApplyAlpha(const NiAlphaProperty* property)
{
    if (property->GetAlphaBlending())
    {
        SetRenderState(D3DRS_ALPHABLENDENABLE, true);
        SetRenderState(D3DRS_SRCBLEND,
            m_auiAlphaBlendModes[property->GetSrcBlendMode()], false);
        SetRenderState(D3DRS_DESTBLEND,
            m_auiAlphaBlendModes[property->GetDestBlendMode()], false);
    }
    else
    {
        SetRenderState(D3DRS_ALPHABLENDENABLE, false);
    }

    if (property->GetAlphaTesting())
    {
        SetRenderState(D3DRS_ALPHATESTENABLE, true);
        SetRenderState(D3DRS_ALPHAFUNC,
            m_auiAlphaTestModes[property->GetTestMode()], false);
        SetRenderState(D3DRS_ALPHAREF, property->GetTestRef(), false);
    }
    else
    {
        SetRenderState(D3DRS_ALPHATESTENABLE, false);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077F970 XB1.2.1 ? PC1.2 0x008C0CF0 PC1.1 0x006E48B0 PC1.0 0x006E4A50 XB1.0 ?.
void NiD3DRenderState::ApplyDitherMode(const NiDitherProperty* pkNew)
{
    SetRenderState(D3DRS_DITHERENABLE, pkNew->GetDithering());
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt32 NiFloatBits(float value)
{
    return *reinterpret_cast<UInt32*>(&value);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077F990 XB1.2.1 ? PC1.2 0x008C0D10 PC1.1 0x006E48D0 PC1.0 0x006E4A70 XB1.0 ?.
void NiD3DRenderState::ApplyFog(const NiFogProperty* property)
{
    if (property->GetFog())
    {
    SetRenderState(D3DRS_FOGENABLE, 1, false);
    float fogRange = m_fCameraDepthRange * property->GetDepth();
    float fogStart = m_fCameraFar - fogRange;
    float fogEnd = m_fCameraFar + fogRange * m_fMaxFogFactor;
    float fogDensity = 1.0f / fogRange;
    SetRenderState(D3DRS_FOGDENSITY, NiFloatBits(fogDensity), false);
    SetRenderState(D3DRS_FOGSTART, NiFloatBits(fogStart), false);
    SetRenderState(D3DRS_FOGEND, NiFloatBits(fogEnd), false);

    if (property->GetFogFunction() == NiFogProperty::FOG_Z_LINEAR)
    {
        if (*reinterpret_cast<UInt8*>(&m_uiStateFlags) & 1)
        {
                SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_LINEAR);
#if !defined(_XBOX)
                SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_NONE);
#endif  //#if !defined(_XBOX)
        }

#if !defined(_XBOX)
            SetRenderState(D3DRS_RANGEFOGENABLE, FALSE);
#endif  //#if !defined(_XBOX)
    }
    else if (property->GetFogFunction() == NiFogProperty::FOG_RANGE_SQ)
    {
        if (*reinterpret_cast<UInt8*>(&m_uiStateFlags) & 1)
        {
#if defined(_XBOX)
                SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_EXP);
#else   //#if defined(_XBOX)
                SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_NONE);

                SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
#endif  //#if defined(_XBOX)
        }

#if !defined(_XBOX)
            SetRenderState(D3DRS_RANGEFOGENABLE, TRUE);
#endif  //#if !defined(_XBOX)
    }
    else
    {
            // This turns off fogging if fog vertex alpha is supported
            SetRenderState(D3DRS_FOGENABLE, FALSE);
    }

    const NiColor& kFogColor = property->GetFogColor();
    if (!(kFogColor == *reinterpret_cast<NiColor*>(&m_fFogColorR)))
    {
        const UInt32 red = static_cast<UInt8>(kFogColor.r * 255.0f);
        const UInt32 green = static_cast<UInt8>(kFogColor.g * 255.0f);
        const UInt32 blue = static_cast<UInt8>(kFogColor.b * 255.0f);
        m_uiCurrentFogColor = 0xFF000000 | (red << 16) | (green << 8) | blue;
        *reinterpret_cast<NiColor*>(&m_fFogColorR) = kFogColor;
    }

        // Always set render state with the last known fog color, in case
        // the fog color has been changed outside of this function
        // (due to a shader or application changing the render state).
        // Redundant state changes will be caught by the standard mechanism.
        SetRenderState(D3DRS_FOGCOLOR, m_uiCurrentFogColor);
    }
    else
    {
        SetRenderState(D3DRS_FOGENABLE, FALSE);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077FBD0 XB1.2.1 ? PC1.2 0x008C0F50 PC1.1 0x006E4AB0 PC1.0 0x006E4C50 XB1.0 ?.
void NiD3DRenderState::ApplyMaterial(const NiMaterialProperty* property)
{
    m_kMaterials.SetCurrentMaterial(*const_cast<NiMaterialProperty*>(property));
    m_kMaterials.UpdateToDevice(m_pkD3DDevice);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077FC00 XB1.2.1 ? PC1.2 0x008C0F80 PC1.1 0x006E4AE0 PC1.0 0x006E4C80 XB1.0 ?.
void NiD3DRenderState::ApplyShading(const NiShadeProperty* pkNew)
{
    SetRenderState(D3DRS_SHADEMODE, 
        (pkNew->GetSmooth() ? D3DSHADE_GOURAUD : D3DSHADE_FLAT));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077FC30 XB1.2.1 ? PC1.2 0x008C0FB0 PC1.1 0x006E4B10 PC1.0 0x006E4CB0 XB1.0 ?.
void NiD3DRenderState::ApplySpecular(const NiSpecularProperty* pkNew)
{
    SetRenderState(D3DRS_SPECULARENABLE, pkNew->GetSpecular());
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077FC50 XB1.2.1 ? PC1.2 0x008C0FD0 PC1.1 0x006E4B30 PC1.0 0x006E4CD0 XB1.0 ?.
void NiD3DRenderState::ApplyStencil(const NiStencilProperty* property)
{
    if (property->GetEnabled())
    {
        SetRenderState(D3DRS_STENCILENABLE, TRUE);
        SetRenderState(D3DRS_STENCILFUNC,
            m_auiStencilTestModes[property->GetStencilFunction()], false);
        SetRenderState(D3DRS_STENCILREF, property->GetStencilReference(), false);
        SetRenderState(D3DRS_STENCILMASK, property->GetStencilMask(), false);
        SetRenderState(D3DRS_STENCILFAIL,
            m_auiStencilActions[property->GetStencilFailAction()], false);
        SetRenderState(D3DRS_STENCILZFAIL,
            m_auiStencilActions[property->GetStencilPassZFailAction()], false);
        SetRenderState(D3DRS_STENCILPASS,
            m_auiStencilActions[property->GetStencilPassAction()], false);
    }
    else
    {
        SetRenderState(D3DRS_STENCILENABLE, FALSE);
    }

    SetRenderState(D3DRS_CULLMODE,
        m_auiCullModes[m_uiLeftHanded + property->GetDrawMode() * 2], false);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077FD50 XB1.2.1 ? PC1.2 0x008C10D0 PC1.1 0x006E4C30 PC1.0 0x006E4DD0 XB1.0 ?.
void NiD3DRenderState::ApplyWireframe(const NiWireframeProperty* pkNew)
{
    SetRenderState(D3DRS_FILLMODE, 
        (pkNew->GetWireframe() ? D3DFILL_WIREFRAME : D3DFILL_SOLID));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077FD70 XB1.2.1 ? PC1.2 0x008C10F0 PC1.1 0x006E4C50 PC1.0 0x006E4DF0 XB1.0 ?.
void NiD3DRenderState::ApplyZBuffer(const NiZBufferProperty* property)
{
    if (property->GetZBufferTest())
    {
        SetRenderState(D3DRS_ZENABLE, 1, false);
        SetRenderState(D3DRS_ZFUNC,
            m_auiCompareFunctions[property->GetTestFunction()], false);
    }
    else
    {
        SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
    }

    SetRenderState(D3DRS_ZWRITEENABLE, property->GetZBufferWrite(), false);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077BAC0 XB1.2.1 ? PC1.2 0x008BB290 PC1.1 0x006E07D0 PC1.0 0x006E0830 XB1.0 ?.
void NiD3DRenderState::DisableAlpha()
{
    ApplyAlpha(m_spDisabledAlphaProperty);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077AF50 XB1.2.1 ? PC1.2 0x008BA700 PC1.1 0x006DFD40 PC1.0 0x006DFD80 XB1.0 ?.
void NiD3DRenderState::SetBoneCount(UInt16 usNumBones)
{
    SetRenderState(D3DRS_VERTEXBLEND, m_aD3DVertexBlendMappings[usNumBones]);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077FDE0 XB1.2.1 ? PC1.2 0x008C1160 PC1.1 0x006E4CC0 PC1.0 0x006E4E60 XB1.0 ?.
void NiD3DRenderState::SetModelTransform(const NiTransform& kXform)
{
    if (((kXform.m_fScale >= 0.99f) && (kXform.m_fScale <= 1.01f)) &&
        !m_bInternalNormalizeNormals && !m_bForceNormalizeNormals)
    {
        SetRenderState(D3DRS_NORMALIZENORMALS, FALSE);
    }
    else
    {
        SetRenderState(D3DRS_NORMALIZENORMALS, TRUE);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077AFB0 XB1.2.1 ? PC1.2 0x008BA770 PC1.1 0x006DFDA0 PC1.0 0x006DFDF0 XB1.0 ?.
void NiD3DRenderState::SetCameraNearAndFar(float fNear, float fFar)
{
    m_fCameraNear = fNear;
    m_fCameraFar = fFar;
    m_fCameraDepthRange = fFar - fNear;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077AFD0 XB1.2.1 ? PC1.2 0x008BA790 PC1.1 0x006DFDC0 PC1.0 0x006DFE10 XB1.0 ?.
bool NiD3DRenderState::GetLeftHanded()
{
    return m_uiLeftHanded ? true : false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077AFE0 XB1.2.1 ? PC1.2 0x008BA7A0 PC1.1 0x006DFDD0 PC1.0 0x006DFE20 XB1.0 ?.
void NiD3DRenderState::SetLeftHanded(bool bLeft)
{
    m_uiLeftHanded = bLeft ? 1 : 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077FE40 XB1.2.1 ? PC1.2 0x008BAEA0 PC1.1 0x006E4D20 PC1.0 0x006E04C0 XB1.0 ?.
void NiD3DRenderState::PurgeMaterial(const NiMaterialProperty* property)
{
    m_kMaterials.PurgeMaterial(const_cast<NiMaterialProperty*>(property));
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077FE50 XB1.2.1 ? PC1.2 0x008C11C0 PC1.1 0x006E4D30 PC1.0 0x006E4EC0 XB1.0 ?.
void NiD3DRenderState::InitRenderState()
{
#ifdef VIBLIVION
    ms_uiRenderStateStamp = ++ms_uiStateStamp;
#endif
    NiD3DRenderState::RenderStateInitialValue* pkInit =
        &ms_akInitialRenderStateSettings[0];
    unsigned int uiIndex = 0;
    while (pkInit->m_eType != 0xFFFFFFFF)
    {
        m_akRenderStateSettings[pkInit->m_eType].InitValue(
            pkInit->m_uiValue);
        m_pkD3DDevice->SetRenderState(pkInit->m_eType,
            pkInit->m_uiValue);
        uiIndex++;
        pkInit = &ms_akInitialRenderStateSettings[uiIndex];
    }
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077FEA0 XB1.2.1 ? PC1.2 0x008C1210 PC1.1 0x006E4D80 PC1.0 0x006E4F10 XB1.0 ?.
void NiD3DRenderState::SaveRenderState()
{
    NiRenderStateSetting* entry = m_akRenderStateSettings;
    for (UInt32 i = 0; i < 256; ++i, ++entry)
        entry->m_uiPrevValue = entry->m_uiCurrValue;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077B060 XB1.2.1 ? PC1.2 0x008BA820 PC1.1 0x006DFE50 PC1.0 0x006DFEA0 XB1.0 ?.
void NiD3DRenderState::RestoreRenderState(UInt32 state)
{
    SetRenderState(state, m_akRenderStateSettings[state].m_uiPrevValue, false);
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077FEC0 XB1.2.1 ? PC1.2 0x008C1230 PC1.1 0x006E4DA0 PC1.0 0x006E4F30 XB1.0 ?.
void NiD3DRenderState::RestoreRenderState()
{
    for (UInt32 i = 0; i < 256; ++i)
        RestoreRenderState(i);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077B050 XB1.2.1 ? PC1.2 0x008BA810 PC1.1 0x006DFE40 PC1.0 0x006DFE90 XB1.0 ?.
UInt32 NiD3DRenderState::GetRenderState(UInt32 state)
{
    return m_akRenderStateSettings[state].m_uiCurrValue;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077B000 XB1.2.1 - PC1.2 0x008BA7C0 PC1.1 0x006DFDF0 PC1.0 0x006DFE40 XB1.0 ?.
void NiD3DRenderState::SetRenderState(UInt32 state, UInt32 value, bool save)
{
    NiRenderStateSetting& entry = m_akRenderStateSettings[state];
    if (entry.m_uiCurrValue != value)
    {
        m_pkD3DDevice->SetRenderState((D3DRENDERSTATETYPE)state, value);
#ifdef VIBLIVION
        ms_uiRenderStateStamp = ++ms_uiStateStamp;
#endif
    }
    if (save)
        entry.m_uiPrevValue = entry.m_uiCurrValue;
    entry.m_uiCurrValue = value;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077FEE0 XB1.2.1 ? PC1.2 0x008C1250 PC1.1 0x006E4DC0 PC1.0 0x006E4F50 XB1.0 ?.
void NiD3DRenderState::InitShaderState()
{
    m_hCurrentVertexShader = (NiD3DVertexShaderHandle)0;
    m_hPreviousVertexShader = (NiD3DVertexShaderHandle)1;
    m_hCurrentPixelShader = (NiD3DPixelShaderHandle)0;
    m_hPreviousPixelShader = (NiD3DPixelShaderHandle)1;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077FF00 XB1.2.1 ? PC1.2 0x008C1270 PC1.1 0x006E4DE0 PC1.0 0x006E4F70 XB1.0 ?.
void NiD3DRenderState::SaveShaderState()
{
    m_hPreviousVertexShader = m_hCurrentVertexShader;
    m_hPreviousPixelShader = m_hCurrentPixelShader;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077FF20 XB1.2.1 ? PC1.2 0x008C1290 PC1.1 0x006E4E00 PC1.0 0x006E4F90 XB1.0 ?.
void NiD3DRenderState::RestoreShaderState()
{
    RestorePixelShader();
    RestoreVertexShader();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B080 XB1.2.1 ? PC1.2 0x008BA840 PC1.1 0x006DFE70 PC1.0 0x006DFEC0 XB1.0 ?.
void NiD3DRenderState::SetPixelShader(NiD3DPixelShaderHandle hShader,
    bool bSave)
{
    if (bSave)
        m_hPreviousPixelShader = m_hCurrentPixelShader;
    if (m_hCurrentPixelShader != hShader)
    {
        m_hCurrentPixelShader = hShader;
        m_pkD3DDevice->SetPixelShader(m_hCurrentPixelShader);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B0C0 XB1.2.1 ? PC1.2 0x008BA880 PC1.1 0x006DFEB0 PC1.0 0x006DFF00 XB1.0 ?.
NiD3DPixelShaderHandle NiD3DRenderState::GetPixelShader()
{
    return m_hCurrentPixelShader;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B0D0 XB1.2.1 ? PC1.2 0x008BA890 PC1.1 0x006DFEC0 PC1.0 0x006DFF10 XB1.0 ?.
void NiD3DRenderState::RestorePixelShader()
{
    SetPixelShader(m_hPreviousPixelShader);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077B140 XB1.2.1 ? PC1.2 0x008BA900 PC1.1 0x006DFF20 PC1.0 0x006DFF70 XB1.0 ?.
void NiD3DRenderState::SetTextureStageState(UInt32 stage, UInt32 state, UInt32 value,
    bool save)
{
    const UInt16 mapped = g_auiTextureStageStateMap[state];
    if (mapped < 8)
    {
        NiRenderStateSetting* entry = &m_akTextureStageStateSettings[stage][mapped];
        if (entry->m_uiCurrValue != value)
        {
            m_pkD3DDevice->SetTextureStageState(stage, (D3DTEXTURESTAGESTATETYPE)state, value);
#ifdef VIBLIVION
            TouchStage(stage);
#endif
        }
        if (save)
            entry->m_uiPrevValue = entry->m_uiCurrValue;
        entry->m_uiCurrValue = value;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077B1A0 XB1.2.1 ? PC1.2 0x008BA960 PC1.1 0x006DFF80 PC1.0 0x006DFFD0 XB1.0 ?.
UInt32 NiD3DRenderState::GetTextureStageState(UInt32 stage, UInt32 state)
{
    const UInt16 mapped = g_auiTextureStageStateMap[state];
    if (mapped < 8)
    {
        NiRenderStateSetting* entry = &m_akTextureStageStateSettings[stage][mapped];
        return entry->m_uiCurrValue;
    }
    return 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0077B1D0 XB1.2.1 ? PC1.2 0x008BA990 PC1.1 0x006DFFB0 PC1.0 0x006E0000 XB1.0 ?.
void NiD3DRenderState::RestoreTextureStageStateEntry(UInt32 stage, UInt32 state)
{
    const UInt16 mapped = g_auiTextureStageStateMap[state];
    if (mapped < 8)
    {
        NiRenderStateSetting* entry = &m_akTextureStageStateSettings[stage][mapped];
        SetTextureStageState(stage, state, entry->m_uiPrevValue, false);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00780060 XB1.2.1 ? PC1.2 0x008C13D0 PC1.1 0x006E4F60 PC1.0 0x006E50F0 XB1.0 ?.
void NiD3DRenderState::SaveTextureStageState()
{
    UInt32 sampler = 0;
    if (sampler < NiD3DPass::ms_uiMaxTextureBlendStages)
    {
        // Walk the m_uiPrevValue word of each stage's second setting; [-3]/[-2] reach setting 0.
        UInt32* texture = &m_akSamplerStateSettings[0][1].m_uiPrevValue;
        UInt32* stage = &m_akTextureStageStateSettings[0][1].m_uiPrevValue;
        do
        {
            stage[-2] = stage[-3];
            stage[0] = stage[-1];
            stage[2] = stage[1];
            stage[4] = stage[3];
            stage[6] = stage[5];
            stage[8] = stage[7];
            stage[10] = stage[9];
            stage[12] = stage[11];
            texture[-2] = texture[-3];
            texture[0] = texture[-1];
            texture[2] = texture[1];
            texture[4] = texture[3];
            texture[6] = texture[5];
            ++sampler;
            stage += 16;
            texture += 10;
        }
        while (sampler < NiD3DPass::ms_uiMaxTextureBlendStages);
    }
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077FF40 XB1.2.1 ? PC1.2 0x008C12B0 PC1.1 0x006E4E20 PC1.0 0x006E4FB0 XB1.0 ?.
void NiD3DRenderState::InitTextureStageState()
{
#ifdef VIBLIVION
    for (UInt32 i = 0; i < 16; i++)
        TouchStage(i);
#endif
    for (unsigned int i = 0; i < NiD3DPass::ms_uiMaxTextureBlendStages; i++)
    {
        unsigned int uiIndex = 0;
        TextureStageStateInitialValue* pkTSSInit = &ms_akInitialTextureStageStateSettings[0];
        D3DTEXTURESTAGESTATETYPE eTSSType = pkTSSInit->m_eType;
        while (eTSSType != 0xFFFFFFFF)
        {
            if (eTSSType == D3DTSS_TEXCOORDINDEX)
            {
                pkTSSInit->m_uiValue = i;
            }
            else if (eTSSType == D3DTSS_COLOROP || eTSSType == D3DTSS_ALPHAOP)
            {
                if (i != 0)
                    pkTSSInit->m_uiValue = D3DTOP_DISABLE;
            }
            m_akTextureStageStateSettings[i][g_auiTextureStageStateMap[eTSSType]].InitValue(pkTSSInit->m_uiValue);
            m_pkD3DDevice->SetTextureStageState(i, eTSSType, pkTSSInit->m_uiValue);
            uiIndex++;
            pkTSSInit = &ms_akInitialTextureStageStateSettings[uiIndex];
            eTSSType = pkTSSInit->m_eType;
        }

        uiIndex = 0;
        SamplerStateInitialValue* pkSSInit = &ms_akInitialSamplerStateSettings[0];
        UInt32 eSSType = pkSSInit->m_eType;
        while (eSSType != 0xFFFFFFFF)
        {
            m_akSamplerStateSettings[i][NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex[eSSType]].InitValue(pkSSInit->m_uiValue + 1);
            SetSamplerState(i, eSSType, pkSSInit->m_uiValue);
            uiIndex++;
            pkSSInit = &ms_akInitialSamplerStateSettings[uiIndex];
            eSSType = pkSSInit->m_eType;
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007800E0 XB1.2.1 ? PC1.2 0x008C1450 PC1.1 0x006E4FE0 PC1.0 0x006E5170 XB1.0 ?.
void NiD3DRenderState::RestoreTextureStageState()
{
    for (UInt32 sampler = 0;
        sampler < NiD3DPass::ms_uiMaxTextureBlendStages; ++sampler)
    {
        for (UInt32 state = 0; state < 8; ++state)
            RestoreTextureStageStateEntry(sampler, state);
        for (UInt32 state = 0; state < 5; ++state)
            RestoreSamplerState(sampler, g_auiMappedSamplerStates[state]);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00780140 XB1.2.1 ? PC1.2 0x008C14B0 PC1.1 0x006E5030 PC1.0 0x006E51C0 XB1.0 ?.
void NiD3DRenderState::InitRenderModes()
{
    InitRenderState();
    InitShaderState();
    InitTextureStageState();
    InitTextures();
#if defined(_XBOX)
    InitPalettes();
#endif  //#if defined(_XBOX)

    m_kMaterials.Initialize();
    SetRenderState(D3DRS_CULLMODE, D3DCULL_CW, false);
    SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, 0, false);
    SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID, false);
    SetRenderState(D3DRS_SHADEMODE, 2, false);
    SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    SetRenderState(D3DRS_SRCBLEND, m_auiAlphaBlendModes[6], false);
    SetRenderState(D3DRS_DESTBLEND, m_auiAlphaBlendModes[7], false);
    SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS, false);
    SetRenderState(D3DRS_ALPHAREF, 0, false);
    SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS, false);
    SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    SetRenderState(D3DRS_DITHERENABLE, 0, false);
    SetRenderState(D3DRS_SPECULARENABLE, 0, false);
    SetRenderState(D3DRS_FOGENABLE, 0, false);
    SetRenderState(D3DRS_FOGTABLEMODE,
        (*reinterpret_cast<UInt8*>(&m_uiStateFlags) & 1) ? 3 : 0, false);
    SetRenderState(D3DRS_RANGEFOGENABLE, 0, false);
    SetRenderState(D3DRS_FOGCOLOR, 0, false);
    SetRenderState(D3DRS_NORMALIZENORMALS, 1, false);
    SetRenderState(D3DRS_ZENABLE, 1, false);
    SetRenderState(D3DRS_COLORVERTEX, 1, false);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077B210 XB1.2.1 ? PC1.2 0x008BA9D0 PC1.1 0x006DFFF0 PC1.0 0x006E0040 XB1.0 ?.
void NiD3DRenderState::InitTextures()
{
    m_apkTextureStageTextures[0] = 0;
    m_apkTextureStageTextures[1] = 0;
    m_apkTextureStageTextures[2] = 0;
    m_apkTextureStageTextures[3] = 0;
    m_apkTextureStageTextures[4] = 0;
    m_apkTextureStageTextures[5] = 0;
    m_apkTextureStageTextures[6] = 0;
    m_apkTextureStageTextures[7] = 0;
    m_apkTextureStageTextures[8] = 0;
    m_apkTextureStageTextures[9] = 0;
    m_apkTextureStageTextures[10] = 0;
    m_apkTextureStageTextures[11] = 0;
    m_apkTextureStageTextures[12] = 0;
    m_apkTextureStageTextures[13] = 0;
    m_apkTextureStageTextures[14] = 0;
    m_apkTextureStageTextures[15] = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077B0F0 XB1.2.1 ? PC1.2 0x008BA8B0 PC1.1 0x006DFED0 PC1.0 0x006DFF20 XB1.0 ?.
void NiD3DRenderState::ClearPixelShader(NiD3DShaderBits value)
{
    if (m_uiPixelShader == value)
    {
        // We need to clear this!
        m_hCurrentPixelShader = 0;
        m_pkD3DDevice->SetPixelShader(0);
    }
    if (m_uiSavedPixelShader == value)
        m_uiSavedPixelShader = 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B390 XB1.2.1 ? PC1.2 0x008BAB50 PC1.1 0x006E0140 PC1.0 0x006E0190 XB1.0 ?.
NiD3DVertexShaderHandle NiDX9RenderState::GetVertexShader()
{
    return m_hCurrentVertexShader;
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void NiD3DRenderState::SetAntiAlias(bool on)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00629290 XB1.2.1 ? PC1.2 0x008BA720 PC1.1 F0x0061B8F0 PC1.0 0x006DFDA0 XB1.0 ?.
float NiD3DRenderState::GetMaxFogValue()
{
    return m_fMaxFogValue;
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077AF70 XB1.2.1 ? PC1.2 0x008BA730 PC1.1 0x006DFD60 PC1.0 0x006DFDB0 XB1.0 ?.
void NiD3DRenderState::SetMaxFogValue(float fFogVal)
{
    if (fFogVal <= 0.0f)
        fFogVal = 1e-5f;

    m_fMaxFogValue = fFogVal;
    m_fMaxFogFactor = 1.0f / fFogVal - 1.0f;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0077B280 XB1.2.1 ? PC1.2 0x008BAA40 PC1.1 0x006E0030 PC1.0 0x006E0080 XB1.0 ?.
void NiD3DRenderState::SetTexture(UInt32 sampler, void* texture)
{
    if (m_apkTextureStageTextures[sampler] != texture)
    {
        m_apkTextureStageTextures[sampler] = static_cast<D3DBaseTexturePtr>(texture);
        static_cast<rhi::Device*>(
            static_cast<NiDX9RenderState*>(this)->m_pkD3DDevice)->SetTexture(
            sampler, (rhi::BaseTexture *)(texture));
    }
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B2B0 XB1.2.1 ? PC1.2 0x008BAA70 PC1.1 0x006E0060 PC1.0 0x006E00B0 XB1.0 ?.
void* NiD3DRenderState::GetTexture(UInt32 uiStage)
{
    assert(uiStage < NI_MAX_TEXTURE_STAGES);
    return m_apkTextureStageTextures[uiStage];
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0077B2C0 XB1.2.1 ? PC1.2 0x008BAA80 PC1.1 0x006E0070 PC1.0 0x006E00C0 XB1.0 ?.
void NiD3DRenderState::ClearTexture(void* texture)
{
    if (!texture)
        return;
    for (UInt32 sampler = 0; sampler < 16; ++sampler)
    {
        if (m_apkTextureStageTextures[sampler] == texture)
        {
            m_apkTextureStageTextures[sampler] = 0;
            static_cast<rhi::Device*>(
                static_cast<NiDX9RenderState*>(this)->m_pkD3DDevice)->
                SetTexture(sampler, 0);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B310 XB1.2.1 ? PC1.2 0x008BAAD0 PC1.1 0x006E00C0 PC1.0 0x006E0110 XB1.0 ?.
void NiD3DRenderState::SetForceNormalizeNormals(UInt8 bSet)
{
    m_bForceNormalizeNormals = bSet;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B320 XB1.2.1 ? PC1.2 0x008BAAE0 PC1.1 0x006E00D0 PC1.0 0x006E0120 XB1.0 ?.
UInt8 NiD3DRenderState::GetForceNormalizeNormals()
{
    return m_bForceNormalizeNormals;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B330 XB1.2.1 ? PC1.2 0x008BAAF0 PC1.1 0x006E00E0 PC1.0 0x006E0130 XB1.0 ?.
void NiD3DRenderState::SetInternalNormalizeNormals(UInt8 bSet)
{
    m_bInternalNormalizeNormals = bSet;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B340 XB1.2.1 ? PC1.2 0x008BAB00 PC1.1 0x006E00F0 PC1.0 0x006E0140 XB1.0 ?.
UInt8 NiD3DRenderState::GetInternalNormalizeNormals()
{
    return m_bInternalNormalizeNormals;
}

// FUNCTION PC1.2.1 0x007808A0 XB1.2.1 ? PC1.2 0x008C1C10 PC1.1 0x006E5700 PC1.0 0x006E5890 XB1.0 ?.

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077F840 XB1.2.1 ? PC1.2 0x008C0BC0 PC1.1 0x006E4790 PC1.0 0x006E4930 XB1.0 ?.
void NiD3DRenderState::SetD3DRenderer(NiD3DRenderer* pkD3DRenderer)
{
    m_pkD3DRenderer = pkD3DRenderer;
    if (m_pkD3DRenderer)
        SetD3DDevice(m_pkD3DRenderer->GetD3DDevice());
    else
        SetD3DDevice(0);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780780 XB1.2.1 ? PC1.2 0x008C1AF0 PC1.1 0x006E55F0 PC1.0 0x006E5780 XB1.0 ?.
NiD3DRenderState::~NiD3DRenderState()
{
#if defined(_XBOX)
    delete [] m_pkStreamSources;
#endif  //#if defined(_XBOX)
    m_spDisabledAlphaProperty = 0;
    SetD3DRenderer(0);
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void NiD3DRenderState::SetSoftwareVertexProcessing(unsigned char)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
unsigned char NiD3DRenderState::GetSoftwareVertexProcessing(void)
{
    return 0;
}

#ifdef VIBLIVION
UInt32 NiD3DRenderState::ms_uiStateStamp;
UInt32 NiD3DRenderState::ms_auiStageStamp[16];
UInt32 NiD3DRenderState::ms_uiRenderStateStamp;
#endif
