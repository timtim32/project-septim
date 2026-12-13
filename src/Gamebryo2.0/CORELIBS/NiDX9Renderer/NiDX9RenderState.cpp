// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9RenderState.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9RenderState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "SDK/DirectX9/D3D9Device.h"



// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B710 XB1.2.1 ? PC1.2 0x008BAEE0 PC1.1 0x006E04A0 PC1.0 0x006E0500 XB1.0 ?.
void NiDX9RenderState::SaveShaderState()
{
    m_uiPreviousFVF = m_uiCurrentFVF;
    m_hPreviousVertexDeclaration = m_hCurrentVertexDeclaration;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B730 XB1.2.1 ? PC1.2 0x008BAF00 PC1.1 0x006E04C0 PC1.0 0x006E0520 XB1.0 ?.
void NiDX9RenderState::RestoreShaderState()
{
    RestoreFVF();
    RestoreDeclaration();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+((void)0);).
// FUNCTION PC1.2.1 0x0077B350 XB1.2.1 ? PC1.2 0x008BAB10 PC1.1 0x006E0100 PC1.0 0x006E0150 XB1.0 ?.
void NiDX9RenderState::SetVertexShader(NiD3DVertexShaderHandle hShader, bool bSave)
{
    if (bSave)
        m_hPreviousVertexShader = m_hCurrentVertexShader;
    if (m_hCurrentVertexShader != hShader)
    {
        m_hCurrentVertexShader = hShader;
        m_pkD3DDevice->SetVertexShader(m_hCurrentVertexShader);
        ((void)0);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B3A0 XB1.2.1 ? PC1.2 0x008BAB60 PC1.1 0x006E0150 PC1.0 0x006E01A0 XB1.0 ?.
void NiDX9RenderState::RestoreVertexShader()
{
    SetVertexShader(m_hPreviousVertexShader);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077B3C0 XB1.2.1 ? PC1.2 0x008BAB80 PC1.1 0x006E0170 PC1.0 0x006E01C0 XB1.0 ?.
void NiDX9RenderState::ClearVertexShader(NiD3DShaderBits value)
{
    if (m_uiVertexShader == value)
    {
        // We need to clear this!
        m_hCurrentVertexShader = 0;
        m_pkD3DDevice->SetVertexShader(0);
        ((void)0);
    }
    if (m_uiSavedVertexShader == value)
        m_uiSavedVertexShader = 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B410 XB1.2.1 ? PC1.2 0x008BABD0 PC1.1 0x006E01C0 PC1.0 0x006E0210 XB1.0 ?.
void NiDX9RenderState::SetFVF(UInt32 uiFVF, bool bSave)
{
    if (uiFVF != 0 && (m_bDeclaration || m_uiCurrentFVF != uiFVF))
    {
        m_bDeclaration = false;
        if (bSave)
            m_uiPreviousFVF = m_uiCurrentFVF;
        m_uiCurrentFVF = uiFVF;
        m_pkD3DDevice->SetFVF(m_uiCurrentFVF);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B470 XB1.2.1 ? PC1.2 0x008BAC30 PC1.1 0x006E0220 PC1.0 0x006E0270 XB1.0 ?.
UInt32 NiDX9RenderState::GetFVF()
{
    if (m_bDeclaration)
        return 0;
    else
        return m_uiCurrentFVF;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B490 XB1.2.1 ? PC1.2 0x008BAC50 PC1.1 0x006E0240 PC1.0 0x006E0290 XB1.0 ?.
void NiDX9RenderState::RestoreFVF()
{
    SetFVF(m_uiPreviousFVF);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B4B0 XB1.2.1 ? PC1.2 0x008BAC70 PC1.1 0x006E0260 PC1.0 0x006E02B0 XB1.0 ?.
void NiDX9RenderState::ClearFVF(UInt32 uiFVF)
{
    if (uiFVF == 0 || m_bDeclaration)
        return;

    if (m_uiCurrentFVF == uiFVF)
    {
        // We need to clear this!
        m_uiCurrentFVF = D3DFVF_XYZ;
        m_pkD3DDevice->SetFVF(D3DFVF_XYZ);
    }

    if (m_uiPreviousFVF == uiFVF)
    {
        // This is likely a bad thing to have happening
        // If someone calls restore on this, they will have lost what
        // was happening
        m_uiPreviousFVF = D3DFVF_XYZ;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B510 XB1.2.1 ? PC1.2 0x008BACD0 PC1.1 0x006E02B0 PC1.0 0x006E0300 XB1.0 ?.
void NiDX9RenderState::SetDeclaration(NiD3DVertexDeclaration hDeclaration, bool bSave)
{
    if (hDeclaration != NULL && 
        (!m_bDeclaration || m_hCurrentVertexDeclaration != hDeclaration))
    {
        m_bDeclaration = true;
        if (bSave)
            m_hPreviousVertexDeclaration = m_hCurrentVertexDeclaration;
        m_hCurrentVertexDeclaration = hDeclaration;
        m_pkD3DDevice->SetVertexDeclaration(m_hCurrentVertexDeclaration);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B570 XB1.2.1 ? PC1.2 0x008BAD30 PC1.1 0x006E0310 PC1.0 0x006E0360 XB1.0 ?.
NiD3DVertexDeclaration NiDX9RenderState::GetDeclaration()
{
    if (m_bDeclaration)
        return m_hCurrentVertexDeclaration;
    else
        return NULL;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B590 XB1.2.1 ? PC1.2 0x008BAD50 PC1.1 0x006E0330 PC1.0 0x006E0380 XB1.0 ?.
void NiDX9RenderState::RestoreDeclaration()
{
    SetDeclaration(m_hPreviousVertexDeclaration);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B5B0 XB1.2.1 ? PC1.2 0x008BAD70 PC1.1 0x006E0350 PC1.0 0x006E03A0 XB1.0 ?.
void NiDX9RenderState::ClearDeclaration(NiD3DVertexDeclaration hDeclaration)
{
    if (hDeclaration == NULL || !m_bDeclaration)
        return;

    if (m_hCurrentVertexDeclaration == hDeclaration)
    {
        // We need to clear this!
        m_hCurrentVertexDeclaration = 0;
        m_pkD3DDevice->SetVertexDeclaration(0);
    }

    if (m_hPreviousVertexDeclaration == hDeclaration)
    {
        // This is likely a bad thing to have happening
        // If someone calls restore on this, they will have lost what
        // if happening
        m_hPreviousVertexDeclaration = 0;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077B610 XB1.2.1 ? PC1.2 0x008BADD0 PC1.1 0x006E03A0 PC1.0 0x006E03F0 XB1.0 ?.
void NiDX9RenderState::SetSamplerState(UInt32 sampler, UInt32 state, UInt32 value,
    bool save)
{
    const UInt16 mapped = NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex[state];
    if (mapped < 5)
    {
        NiRenderStateSetting& entry = m_akSamplerStateSettings[sampler][mapped];
        if (entry.m_uiCurrValue != value)
        {
            if (save)
                entry.m_uiPrevValue = m_akSamplerStateSettings[sampler][mapped].m_uiCurrValue;
            entry.m_uiCurrValue = value;
            static_cast<rhi::Device*>(m_pkD3DDevice)->SetSamplerState(
                sampler, (D3DSAMPLERSTATETYPE)state, value);
#ifdef VIBLIVION
            TouchStage(sampler);
#endif
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077B670 XB1.2.1 ? PC1.2 0x008BAE30 PC1.1 0x006E0400 PC1.0 0x006E0450 XB1.0 ?.
UInt32 NiDX9RenderState::GetSamplerState(UInt32 sampler, UInt32 state)
{
    const UInt16 mapped = NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex[state];
    if (mapped < 5)
    {
        NiRenderStateSetting* entry = &m_akSamplerStateSettings[sampler][mapped];
        return entry->m_uiCurrValue;
    }
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077B6A0 XB1.2.1 ? PC1.2 0x008BAE60 PC1.1 0x006E0430 PC1.0 0x006E0480 XB1.0 ?.
void NiDX9RenderState::RestoreSamplerState(UInt32 sampler, UInt32 state)
{
    const UInt16 mapped = NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex[state];
    if (mapped < 5)
    {
        NiRenderStateSetting* entry = &m_akSamplerStateSettings[sampler][mapped];
        SetSamplerState(sampler, state, entry->m_uiPrevValue, false);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077B750 XB1.2.1 ? PC1.2 0x008BAF20 PC1.1 0x006E04E0 PC1.0 0x006E0540 XB1.0 ?.
void NiDX9RenderState::SetSoftwareVertexProcessing(UInt8 value)
{
    if (value != m_bUsingSoftwareVP &&
        m_pkRenderer->m_bMixedVertexProcessing)
    {
        m_bUsingSoftwareVP = value;
        m_pkD3DDevice->SetSoftwareVertexProcessing(value);
        ClearVertexShader(m_uiVertexShader);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B7A0 XB1.2.1 ? PC1.2 0x008BAF70 PC1.1 0x006E0530 PC1.0 0x006E0590 XB1.0 ?.
UInt8 NiDX9RenderState::GetSoftwareVertexProcessing()
{
    return m_bUsingSoftwareVP;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077B7B0 XB1.2.1 ? PC1.2 0x008BAF80 PC1.1 0x006E0540 PC1.0 0x006E05A0 XB1.0 ?.
void NiDX9RenderState::InitRenderModes()
{
    InitRenderState();
    InitShaderState();
    InitTextureStageState();
    InitTextures();
    m_kMaterials.Initialize();
    SetRenderState(D3DRS_CULLMODE, D3DCULL_CW, false);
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
    SetRenderState(D3DRS_FOGVERTEXMODE, 3, false);
    SetRenderState(D3DRS_RANGEFOGENABLE, 0, false);
    SetRenderState(D3DRS_FOGCOLOR, 0, false);
    SetRenderState(D3DRS_NORMALIZENORMALS, 1, false);
    SetRenderState(D3DRS_ZENABLE, 1, false);
    SetRenderState(D3DRS_COLORVERTEX, 1, false);
    *reinterpret_cast<NiColor*>(&m_fFogColorR) = NiColor::BLACK;
    const UInt32 red = static_cast<UInt8>(m_fFogColorR * 255.0f);
    const UInt32 green = static_cast<UInt8>(m_fFogColorG * 255.0f);
    const UInt32 blue = static_cast<UInt8>(m_fFogColorB * 255.0f);
    m_uiCurrentFogColor = 0xFF000000 | (red << 16) | (green << 8) | blue;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077BA10 XB1.2.1 ? PC1.2 0x008BB1E0 PC1.1 0x006E0710 PC1.0 0x006E0770 XB1.0 ?.
void NiDX9RenderState::ReadRenderStateCaps()
{
    if ((m_kD3DCaps9.RasterCaps & 0x100) && (m_kD3DCaps9.RasterCaps & 0x100000))
        m_uiStateFlags |= 1;
    else
        m_uiStateFlags &= ~1;

    m_uiAlphaBlendMask1 = 0;
    m_uiAlphaBlendMask0 = 0;
    for (UInt32 i = 0; i < 11; ++i)
    {
        if (m_auiAlphaBlendModes[i] & m_kD3DCaps9.SrcBlendCaps)
            m_uiAlphaBlendMask0 |= 1 << i;
        if (m_auiAlphaBlendModes[i] & m_kD3DCaps9.DestBlendCaps)
            m_uiAlphaBlendMask1 |= 1 << i;
    }

    if (m_kD3DCaps9.TextureAddressCaps & 0x10)
        m_uiStateFlags |= 4;
    else
        m_uiStateFlags &= ~4;

    UInt32 value;
    if (m_pkRenderer->m_bSoftwareVertexProcessing &&
        !m_pkRenderer->m_bMixedVertexProcessing)
        value = 1;
    else
        value = 0;
    m_bUsingSoftwareVP = (UInt8)value;
}

// FUNCTION PC1.2.1 0x0077BAD0 XB1.2.1 ? PC1.2 0x008BB2A0 PC1.1 0x006E07E0 PC1.0 0x006E0840 XB1.0 ?.

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077B6E0 XB1.2.1 ? PC1.2 0x008BAEB0 PC1.1 0x006E0470 PC1.0 0x006E04D0 XB1.0 ?.
void NiDX9RenderState::InitShaderState()
{
    m_bDeclaration = false;
    m_uiCurrentFVF = 0;
    m_uiPreviousFVF = 1;
    m_hCurrentVertexDeclaration = (NiD3DVertexDeclaration)0;
    m_hPreviousVertexDeclaration = (NiD3DVertexDeclaration)1;

    NiD3DRenderState::InitShaderState();
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiDX9RenderState::NiDX9RenderState(NiDX9Renderer* renderer, const void* caps)
    : NiD3DRenderState(renderer), m_bUsingSoftwareVP(false)
{
    memcpy(&m_kD3DCaps9, caps, sizeof(m_kD3DCaps9));
}

// Table of default render-state records, four (type, value) pairs per block,
// terminated by a type of -1.
// Type location src: inferred.
struct NiDX9RenderStateDefaultBlock
{
    // Type location src: inferred.
    struct Entry
    {
        int m_iType;  // Name src: inferred
        UInt32 m_uiValue;  // Name src: inferred
    } m_akEntries[4];
};
extern NiDX9RenderStateDefaultBlock g_akRenderStateDefaults[64];

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0077BB00 XB1.2.1 ? PC1.2 0x008BB2D0 PC1.1 - PC1.0 - XB1.0 ?.
NiDX9RenderState* NiDX9RenderState::Create(NiDX9Renderer* pkRenderer, const void* kD3DCaps9, bool bZBuffer)
{
    NiDX9RenderState* state = new NiDX9RenderState(pkRenderer, kD3DCaps9);
    state->ReadRenderStateCaps();

    for (UInt32 i = 0; i < 256; i++)
    {
        if (ms_akInitialRenderStateSettings[i].m_eType == 0xFFFFFFFF)
            break;
        else if (ms_akInitialRenderStateSettings[i].m_eType == D3DRS_ZENABLE)
            ms_akInitialRenderStateSettings[i].m_uiValue = bZBuffer ? 1 : 0;
    }

    if (bZBuffer)
        state->m_uiStateFlags |= 2;
    state->m_spShaderConstantManager = NiDX9ShaderConstantManager::Create(
        pkRenderer, *(const D3DCAPS9*)kD3DCaps9);
    return state;
}
