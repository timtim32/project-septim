// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DRenderState.h).
#ifndef GAMEBRYO_NID3DRENDERSTATE_H
#define GAMEBRYO_NID3DRENDERSTATE_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9MaterialManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Types.h"

class NiPropertyState;
class NiAlphaProperty;
class NiDitherProperty;
class NiFogProperty;
class NiShadeProperty;
class NiSpecularProperty;
class NiStencilProperty;
class NiWireframeProperty;
class NiZBufferProperty;
class NiMaterialProperty;
class NiTransform;

// Oblivion's embedded Gamebryo 2.0.1.1 render-state ABI has 67 virtual
// slots. It is intermediate between the 1.2 NiD3DRenderState hierarchy and
// the 2.3 NiDX9RenderState consolidation, so unproven slots retain measured
// slot names. The two typed state operations below are established both by
// their bodies and by NiD3DRenderStateGroup call sites.

// Integer view of a shader handle.
#ifdef VIBLIVION
typedef uintptr_t NiD3DShaderBits;
#else
typedef UInt32 NiD3DShaderBits;
#endif
// Type location src: Gamebryo 1.2.2.6.
// CLASS NiD3DRenderState. Name src: EXE
class NiD3DRenderState : public NiRefObject
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780780 XB1.2.1 ? PC1.2 0x008C1AF0 PC1.1 0x006E55F0 PC1.0 0x006E5780 XB1.0 ?.
    virtual ~NiD3DRenderState();                         // slot 00
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00780840 XB1.2.1 ? PC1.2 0x008C1BB0 PC1.1 0x006E56B0 PC1.0 0x006E5840 XB1.0 ?.
    virtual void UpdateRenderState(const NiPropertyState* state); // slot 01
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077F8B0 XB1.2.1 ? PC1.2 0x008C0C30 PC1.1 0x006E47F0 PC1.0 0x006E4990 XB1.0 ?.
    virtual void ApplyAlpha(const NiAlphaProperty* property);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077F970 XB1.2.1 ? PC1.2 0x008C0CF0 PC1.1 0x006E48B0 PC1.0 0x006E4A50 XB1.0 ?.
    virtual void ApplyDitherMode(const NiDitherProperty* property);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077F990 XB1.2.1 ? PC1.2 0x008C0D10 PC1.1 0x006E48D0 PC1.0 0x006E4A70 XB1.0 ?.
    virtual void ApplyFog(const NiFogProperty* property);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077FBD0 XB1.2.1 ? PC1.2 0x008C0F50 PC1.1 0x006E4AB0 PC1.0 0x006E4C50 XB1.0 ?.
    virtual void ApplyMaterial(const NiMaterialProperty* property);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077FC00 XB1.2.1 ? PC1.2 0x008C0F80 PC1.1 0x006E4AE0 PC1.0 0x006E4C80 XB1.0 ?.
    virtual void ApplyShading(const NiShadeProperty* property);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077FC30 XB1.2.1 ? PC1.2 0x008C0FB0 PC1.1 0x006E4B10 PC1.0 0x006E4CB0 XB1.0 ?.
    virtual void ApplySpecular(const NiSpecularProperty* property);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077FC50 XB1.2.1 ? PC1.2 0x008C0FD0 PC1.1 0x006E4B30 PC1.0 0x006E4CD0 XB1.0 ?.
    virtual void ApplyStencil(const NiStencilProperty* property);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077FD50 XB1.2.1 ? PC1.2 0x008C10D0 PC1.1 0x006E4C30 PC1.0 0x006E4DD0 XB1.0 ?.
    virtual void ApplyWireframe(const NiWireframeProperty* property);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077FD70 XB1.2.1 ? PC1.2 0x008C10F0 PC1.1 0x006E4C50 PC1.0 0x006E4DF0 XB1.0 ?.
    virtual void ApplyZBuffer(const NiZBufferProperty* property);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077BAC0 XB1.2.1 ? PC1.2 0x008BB290 PC1.1 F0x006E07D0 PC1.0 F0x006E0830 XB1.0 ?.
    virtual void DisableAlpha();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077AF50 XB1.2.1 ? PC1.2 0x008BA700 PC1.1 0x006DFD40 PC1.0 0x006DFD80 XB1.0 ?.
    virtual void SetBoneCount(UInt16 boneCount);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077FDE0 XB1.2.1 ? PC1.2 0x008C1160 PC1.1 0x006E4CC0 PC1.0 0x006E4E60 XB1.0 ?.
    virtual void SetModelTransform(const NiTransform& transform);
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetAntiAlias(bool on);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00629290 XB1.2.1 ? PC1.2 0x008BA720 PC1.1 F0x0061B8F0 PC1.0 0x006DFDA0 XB1.0 ?.
    virtual float GetMaxFogValue();
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077AF70 XB1.2.1 ? PC1.2 0x008BA730 PC1.1 0x006DFD60 PC1.0 0x006DFDB0 XB1.0 ?.
    virtual void SetMaxFogValue(float fogValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077AFB0 XB1.2.1 ? PC1.2 0x008BA770 PC1.1 0x006DFDA0 PC1.0 0x006DFDF0 XB1.0 ?.
    virtual void SetCameraNearAndFar(float nearValue, float farValue);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077AFD0 XB1.2.1 ? PC1.2 0x008BA790 PC1.1 F0x006DFDC0 PC1.0 F0x006DFE10 XB1.0 ?.
    virtual bool GetLeftHanded();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077AFE0 XB1.2.1 ? PC1.2 0x008BA7A0 PC1.1 0x006DFDD0 PC1.0 0x006DFE20 XB1.0 ?.
    virtual void SetLeftHanded(bool enabled);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077FE40 XB1.2.1 ? PC1.2 0x008BAEA0 PC1.1 F0x006E4D20 PC1.0 F0x006E04C0 XB1.0 ?.
    virtual void PurgeMaterial(const NiMaterialProperty* property);
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077FE50 XB1.2.1 ? PC1.2 0x008C11C0 PC1.1 0x006E4D30 PC1.0 0x006E4EC0 XB1.0 ?.
    virtual void InitRenderState();
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077FEA0 XB1.2.1 ? PC1.2 0x008C1210 PC1.1 0x006E4D80 PC1.0 0x006E4F10 XB1.0 ?.
    virtual void SaveRenderState();
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077FEC0 XB1.2.1 ? PC1.2 0x008C1230 PC1.1 0x006E4DA0 PC1.0 0x006E4F30 XB1.0 ?.
    virtual void RestoreRenderState();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077B060 XB1.2.1 ? PC1.2 0x008BA820 PC1.1 0x006DFE50 PC1.0 0x006DFEA0 XB1.0 ?.
    virtual void RestoreRenderState(UInt32 state);       // slot 17
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077B000 XB1.2.1 - PC1.2 0x008BA7C0 PC1.1 0x006DFDF0 PC1.0 0x006DFE40 XB1.0 ?.
    virtual void SetRenderState(UInt32 state, UInt32 value, bool save = false);                                      // slot 19
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077B050 XB1.2.1 ? PC1.2 0x008BA810 PC1.1 F0x006DFE40 PC1.0 F0x006DFE90 XB1.0 ?.
    virtual UInt32 GetRenderState(UInt32 state);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077FEE0 XB1.2.1 ? PC1.2 0x008C1250 PC1.1 0x006E4DC0 PC1.0 0x006E4F50 XB1.0 ?.
    virtual void InitShaderState();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077FF00 XB1.2.1 ? PC1.2 0x008C1270 PC1.1 0x006E4DE0 PC1.0 0x006E4F70 XB1.0 ?.
    virtual void SaveShaderState();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077FF20 XB1.2.1 ? PC1.2 0x008C1290 PC1.1 0x006E4E00 PC1.0 0x006E4F90 XB1.0 ?.
    virtual void RestoreShaderState();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B080 XB1.2.1 ? PC1.2 0x008BA840 PC1.1 0x006DFE70 PC1.0 0x006DFEC0 XB1.0 ?.
    virtual void SetPixelShader(NiD3DPixelShaderHandle hShader, bool bSave = false);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B0C0 XB1.2.1 ? PC1.2 0x008BA880 PC1.1 F0x006DFEB0 PC1.0 F0x006DFF00 XB1.0 ?.
    virtual NiD3DPixelShaderHandle GetPixelShader();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B0D0 XB1.2.1 ? PC1.2 0x008BA890 PC1.1 F0x006DFEC0 PC1.0 F0x006DFF10 XB1.0 ?.
    virtual void RestorePixelShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077B0F0 XB1.2.1 ? PC1.2 0x008BA8B0 PC1.1 0x006DFED0 PC1.0 0x006DFF20 XB1.0 ?.
    virtual void ClearPixelShader(NiD3DShaderBits value);
    virtual void SetVertexShader(NiD3DVertexShaderHandle hShader, bool bSave = false) = 0;
    virtual NiD3DVertexShaderHandle GetVertexShader() = 0;
    virtual void RestoreVertexShader() = 0;
    virtual void ClearVertexShader(NiD3DShaderBits value) = 0;
    virtual void SetFVF(UInt32 value, bool save = false) = 0;
    virtual UInt32 GetFVF() = 0;
    virtual void RestoreFVF() = 0;
    virtual void ClearFVF(UInt32 value) = 0;
    virtual void SetDeclaration(NiD3DVertexDeclaration value, bool save = false) = 0;
    virtual NiD3DVertexDeclaration GetDeclaration() = 0;
    virtual void RestoreDeclaration() = 0;
    virtual void ClearDeclaration(NiD3DVertexDeclaration value) = 0;
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077FF40 XB1.2.1 ? PC1.2 0x008C12B0 PC1.1 0x006E4E20 PC1.0 0x006E4FB0 XB1.0 ?.
    virtual void InitTextureStageState();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00780060 XB1.2.1 ? PC1.2 0x008C13D0 PC1.1 0x006E4F60 PC1.0 0x006E50F0 XB1.0 ?.
    virtual void SaveTextureStageState();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0077B1D0 XB1.2.1 ? PC1.2 0x008BA990 PC1.1 0x006DFFB0 PC1.0 0x006E0000 XB1.0 ?.
    virtual void RestoreTextureStageStateEntry(UInt32 stage, UInt32 state);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007800E0 XB1.2.1 ? PC1.2 0x008C1450 PC1.1 0x006E4FE0 PC1.0 0x006E5170 XB1.0 ?.
    virtual void RestoreTextureStageState();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077B140 XB1.2.1 ? PC1.2 0x008BA900 PC1.1 0x006DFF20 PC1.0 0x006DFF70 XB1.0 ?.
    virtual void SetTextureStageState(UInt32 stage, UInt32 state, UInt32 value, bool save = false);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077B1A0 XB1.2.1 ? PC1.2 0x008BA960 PC1.1 0x006DFF80 PC1.0 0x006DFFD0 XB1.0 ?.
    virtual UInt32 GetTextureStageState(UInt32 stage, UInt32 state);
    virtual void SetSamplerState(UInt32 sampler, UInt32 state, UInt32 value, bool save = false) = 0;
    virtual UInt32 GetSamplerState(UInt32 sampler, UInt32 state) = 0;
#ifdef VIBLIVION
    // Stage groups (NiD3DTextureStageGroup.cpp): whether a stage state or sampler state (by its settings index) already
    // holds a value, without the setter's virtual call. The setters change nothing in that case.
    bool QTextureStageStateIs(UInt32 stage, UInt32 mapped, UInt32 value) const
    {
        return stage < 16 && mapped < 8 && m_akTextureStageStateSettings[stage][mapped].m_uiCurrValue == value;
    }
    bool QSamplerStateIs(UInt32 sampler, UInt32 mapped, UInt32 value) const
    {
        return sampler < 16 && mapped < 5 && m_akSamplerStateSettings[sampler][mapped].m_uiCurrValue == value;
    }
    // The setters' equality tests, inline: true when the call would change nothing.
    bool QStageStateIs(UInt32 stage, UInt32 state, UInt32 value) const;
    bool QTextureIs(UInt32 stage, const void* texture) const { return stage < 16 && m_apkTextureStageTextures[stage] == texture; }
    // Change stamps from one counter: per stage (its stage and sampler states) and for all render states.
    static UInt32 ms_uiStateStamp;
    static UInt32 ms_auiStageStamp[16];
    static UInt32 ms_uiRenderStateStamp;
    static void TouchStage(UInt32 stage)
    {
        if (stage < 16)
            ms_auiStageStamp[stage] = ++ms_uiStateStamp;
    }
#endif
    // Name src: inferred
    virtual void RestoreSamplerState(UInt32 sampler, UInt32 state) = 0;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077B210 XB1.2.1 ? PC1.2 0x008BA9D0 PC1.1 0x006DFFF0 PC1.0 0x006E0040 XB1.0 ?.
    virtual void InitTextures();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0077B280 XB1.2.1 ? PC1.2 0x008BAA40 PC1.1 0x006E0030 PC1.0 0x006E0080 XB1.0 ?.
    virtual void SetTexture(UInt32 sampler, void* texture);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B2B0 XB1.2.1 ? PC1.2 0x008BAA70 PC1.1 F0x006E0060 PC1.0 F0x006E00B0 XB1.0 ?.
    virtual void* GetTexture(UInt32 sampler);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0077B2C0 XB1.2.1 ? PC1.2 0x008BAA80 PC1.1 0x006E0070 PC1.0 0x006E00C0 XB1.0 ?.
    virtual void ClearTexture(void* texture);
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetSoftwareVertexProcessing(UInt8 value);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual UInt8 GetSoftwareVertexProcessing();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B310 XB1.2.1 ? PC1.2 0x008BAAD0 PC1.1 F0x006E00C0 PC1.0 F0x006E0110 XB1.0 ?.
    virtual void SetForceNormalizeNormals(UInt8 value);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B320 XB1.2.1 ? PC1.2 0x008BAAE0 PC1.1 F0x006E00D0 PC1.0 F0x006E0120 XB1.0 ?.
    virtual UInt8 GetForceNormalizeNormals();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B330 XB1.2.1 ? PC1.2 0x008BAAF0 PC1.1 F0x006E00E0 PC1.0 F0x006E0130 XB1.0 ?.
    virtual void SetInternalNormalizeNormals(UInt8 value);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077B340 XB1.2.1 ? PC1.2 0x008BAB00 PC1.1 F0x006E00F0 PC1.0 F0x006E0140 XB1.0 ?.
    virtual UInt8 GetInternalNormalizeNormals();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00780140 XB1.2.1 ? PC1.2 0x008C14B0 PC1.1 0x006E5030 PC1.0 0x006E51C0 XB1.0 ?.
    virtual void InitRenderModes();
    virtual void ReadRenderStateCaps() = 0;

    // Args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007802D0 XB1.2.1 ? PC1.2 0x008C1640 PC1.1 0x006E5190 PC1.0 0x006E5320 XB1.0 ?.
    explicit NiD3DRenderState(NiD3DRenderer* renderer = 0);

    UInt32 m_uiStateFlags;                // 08. Name src: inferred
    UInt32 m_aD3DVertexBlendMappings[5];  // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_auiAlphaBlendModes[11];      // 20. Name src: inferred
    UInt32 m_auiAlphaTestModes[8];        // 4C. Name src: inferred
    UInt32 m_uiAlphaBlendMask0;           // 6C. Name src: inferred
    UInt32 m_uiAlphaBlendMask1;           // 70. Name src: inferred
    NiPointer<NiAlphaProperty> m_spDisabledAlphaProperty;    // 74. Name src: Gamebryo 1.2.2.6
    float m_fCameraNear;                         // 78. Name src: Gamebryo 1.2.2.6
    float m_fCameraFar;                         // 7C. Name src: Gamebryo 1.2.2.6
    float m_fCameraDepthRange;                         // 80. Name src: Gamebryo 1.2.2.6
    float m_fMaxFogFactor;               // 84. Name src: Gamebryo 1.2.2.6
    float m_fMaxFogValue;                // 88. Name src: Gamebryo 1.2.2.6
    union { float m_fFogColorR; UInt32 m_uiFogColorRBits; }; // 8C. Name src: inferred
    union { float m_fFogColorG; UInt32 m_uiFogColorGBits; }; // 90. Name src: inferred
    union { float m_fFogColorB; UInt32 m_uiFogColorBBits; }; // 94. Name src: inferred
    UInt32 m_uiCurrentFogColor;                        // 98. Name src: Gamebryo 1.2.2.6
    UInt32 m_auiStencilTestModes[8];      // 9C. Name src: inferred
    UInt32 m_auiStencilActions[6];        // BC. Name src: inferred
    UInt32 m_auiCullModes[8];             // D4. Name src: inferred
    UInt32 m_uiLeftHanded;                        // F4. Name src: Gamebryo 1.2.2.6
    NiDX9MaterialManager m_kMaterials; // F8. Name src: Gamebryo 1.2.2.6
    UInt32 m_auiCompareFunctions[8];      // 100. Name src: inferred
    // Type location src: inferred.
    // CLASS NiD3DRenderState::NiRenderStateSetting. Name src: Gamebryo 1.2.2.6
    class NiRenderStateSetting
    {
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiRenderStateSetting() : m_uiCurrValue(0x7FFFFFFF), m_uiPrevValue(0x7FFFFFFF) {}
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetValue(unsigned int uiValue, bool bSave)
        {
            if (bSave)
                m_uiPrevValue = m_uiCurrValue;
            m_uiCurrValue = uiValue;
        }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void InitValue(unsigned int uiValue)
        {
            m_uiCurrValue = uiValue;
            m_uiPrevValue = uiValue;
        }
        unsigned int m_uiCurrValue;  // Name src: Gamebryo 1.2.2.6
        unsigned int m_uiPrevValue;  // Name src: Gamebryo 1.2.2.6
    };
    // Type location src: inferred.
    // CLASS NiD3DRenderState::RenderStateInitialValue. Name src: Gamebryo 1.2.2.6
    class RenderStateInitialValue
    {
    public:
        D3DRENDERSTATETYPE m_eType;  // Name src: Gamebryo 1.2.2.6
        unsigned int m_uiValue;  // Name src: Gamebryo 1.2.2.6
    };
    // GLOBAL PC1.2.1 0x00B29FB8 XB1.2.1 ? PC1.2 0x00B2AB58 PC1.1 0x00AE4488 PC1.0 0x00ACEE78 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static RenderStateInitialValue ms_akInitialRenderStateSettings[];
    // Type location src: inferred.
    // CLASS NiD3DRenderState::TextureStageStateInitialValue. Name src: Gamebryo 1.2.2.6
    class TextureStageStateInitialValue
    {
    public:
        D3DTEXTURESTAGESTATETYPE m_eType;  // Name src: Gamebryo 1.2.2.6
        unsigned int m_uiValue;  // Name src: Gamebryo 1.2.2.6
    };
    // GLOBAL PC1.2.1 0x00B2A7C0 XB1.2.1 ? PC1.2 0x00B2B360 PC1.1 0x00AE4C90 PC1.0 0x00ACF680 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static TextureStageStateInitialValue ms_akInitialTextureStageStateSettings[];
    // Type location src: inferred.
    // CLASS NiD3DRenderState::SamplerStateInitialValue. Name src: Gamebryo 1.2.2.6
    class SamplerStateInitialValue
    {
    public:
        unsigned int m_eType;  // Name src: Gamebryo 1.2.2.6
        unsigned int m_uiValue;  // Name src: Gamebryo 1.2.2.6
    };
    // GLOBAL PC1.2.1 0x00B2A808 XB1.2.1 ? PC1.2 0x00B2B3A8 PC1.1 0x00000010 PC1.0 0x00000010 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static SamplerStateInitialValue ms_akInitialSamplerStateSettings[];
    NiRenderStateSetting m_akRenderStateSettings[256]; // 120. Name src: Gamebryo 1.2.2.6
    NiRenderStateSetting m_akTextureStageStateSettings[16][8]; // 920. Name src: Gamebryo 1.2.2.6
    NiRenderStateSetting m_akSamplerStateSettings[16][5]; // D20. Name src: Gamebryo 1.2.2.6
#ifdef VIBLIVION  // the integer view must be pointer-sized
    union { uintptr_t m_apkTextures[16]; D3DBaseTexturePtr m_apkTextureStageTextures[16]; }; // FA0. Name src: inferred
#else
    union { UInt32 m_apkTextures[16]; D3DBaseTexturePtr m_apkTextureStageTextures[16]; }; // FA0. Name src: inferred
#endif
#ifdef VIBLIVION
    union { uintptr_t m_uiVertexShader; NiD3DVertexShaderHandle m_hCurrentVertexShader; };      // FE0. Name src: inferred
#else
    union { UInt32 m_uiVertexShader; NiD3DVertexShaderHandle m_hCurrentVertexShader; };      // FE0. Name src: inferred
#endif
#ifdef VIBLIVION
    union { uintptr_t m_uiSavedVertexShader; NiD3DVertexShaderHandle m_hPreviousVertexShader; }; // FE4. Name src: inferred
#else
    union { UInt32 m_uiSavedVertexShader; NiD3DVertexShaderHandle m_hPreviousVertexShader; }; // FE4. Name src: inferred
#endif
#ifdef VIBLIVION
    union { uintptr_t m_uiPixelShader; NiD3DPixelShaderHandle m_hCurrentPixelShader; };         // FE8. Name src: inferred
#else
    union { UInt32 m_uiPixelShader; NiD3DPixelShaderHandle m_hCurrentPixelShader; };         // FE8. Name src: inferred
#endif
#ifdef VIBLIVION
    union { uintptr_t m_uiSavedPixelShader; NiD3DPixelShaderHandle m_hPreviousPixelShader; };   // FEC. Name src: inferred
#else
    union { UInt32 m_uiSavedPixelShader; NiD3DPixelShaderHandle m_hPreviousPixelShader; };   // FEC. Name src: inferred
#endif
    NiPointer<NiD3DShaderConstantManager> m_spShaderConstantManager; // FF0. Name src: Gamebryo 1.2.2.6
    UInt8 m_bForceNormalizeNormals;                        // FF4. Name src: Gamebryo 1.2.2.6
    UInt8 m_bInternalNormalizeNormals;                        // FF5. Name src: Gamebryo 1.2.2.6
    D3DDevicePtr m_pkD3DDevice;                                // FF8. Name src: Gamebryo 1.2.2.6
    union { NiD3DRenderer* m_pkRenderer; NiD3DRenderer* m_pkD3DRenderer; }; // FFC. Name src: inferred

public:
    // Donor API declarations (NiD3DRenderState; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Type location src: Gamebryo 1.2.2.6.
    enum NiD3DRenderStateCaps { CAPS_TABLE_FOG = 0x00000001, CAPS_HW = 0x00000002, CAPS_STENCIL = 0x00000004, CAPS_ZBUFFER = 0x00000008, CAPS_WBUFFER = 0x00000010, CAPS_IND_UV_WRAP = 0x00000020 };
    // Type location src: Gamebryo 1.2.2.6.
    enum NiD3DSamplerState { NISAMP_INVALID = -1, NISAMP_ADDRESSU = 0, NISAMP_ADDRESSV, NISAMP_ADDRESSW, NISAMP_BORDERCOLOR, NISAMP_MAGFILTER, NISAMP_MINFILTER, NISAMP_MIPFILTER, NISAMP_MIPMAPLODBIAS, NISAMP_MAXMIPLEVEL, NISAMP_MAXANISOTROPY, NISAMP_SRGBTEXTURE, NISAMP_ELEMENTINDEX, NISAMP_DMAPOFFSET, NISAMP_ALPHAKILL, NISAMP_COLORKEYOP, NISAMP_COLORSIGN, NISAMP_COLORKEYCOLOR, NISAMP_TOTAL_COUNT, };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetD3DDevice(D3DDevicePtr pkD3DDevice)
    {
        if (m_pkD3DDevice)
            D3D_POINTER_RELEASE(m_pkD3DDevice);
        m_pkD3DDevice = pkD3DDevice;
        if (m_pkD3DDevice)
            D3D_POINTER_REFERENCE(m_pkD3DDevice);
    }
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077F840 XB1.2.1 ? PC1.2 0x008C0BC0 PC1.1 0x006E4790 PC1.0 0x006E4930 XB1.0 ?.
    void SetD3DRenderer(NiD3DRenderer* pkD3DRenderer);
    unsigned int GetSrcAlphaCaps();
    unsigned int GetDestAlphaCaps();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SetVertexShaderConstantB(unsigned int uiStartRegister, const BOOL* pbConstantData, unsigned int uiBoolCount, bool bSave = false);
    bool GetVertexShaderConstantB(unsigned int uiStartRegister, BOOL* pbConstantData, unsigned int uiBoolCount);
    bool RestoreVertexShaderConstantB(unsigned int uiStartRegister, unsigned int uiBoolCount);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SetVertexShaderConstantF(unsigned int uiStartRegister, const float* pfConstantData, unsigned int uiFloat4Count, bool bSave = false);
    bool GetVertexShaderConstantF(unsigned int uiStartRegister, float* pfConstantData, unsigned int uiFloat4Count);
    bool RestoreVertexShaderConstantF(unsigned int uiStartRegister, unsigned int uiFloat4Count);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SetVertexShaderConstantI(unsigned int uiStartRegister, const int* piConstantData, unsigned int uiInt4Count, bool bSave = false);
    bool GetVertexShaderConstantI(unsigned int uiStartRegister, int* piConstantData, unsigned int uiInt4Count);
    bool RestoreVertexShaderConstantI(unsigned int uiStartRegister, unsigned int uiInt4Count);
    bool SetVertexShaderConstant(unsigned int uiStartRegister, const float* pfConstantData, unsigned int uiFloat4Count, bool bSave = false);
    bool GetVertexShaderConstant(unsigned int uiStartRegister, float* pfConstantData, unsigned int uiFloat4Count);
    bool RestoreVertexShaderConstant(unsigned int uiStartRegister, unsigned int uiFloat4Count);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SetPixelShaderConstantB(unsigned int uiStartRegister, const BOOL* pbConstantData, unsigned int uiBoolCount, bool bSave = false);
    bool GetPixelShaderConstantB(unsigned int uiStartRegister, BOOL* pbConstantData, unsigned int uiBoolCount);
    bool RestorePixelShaderConstantB(unsigned int uiStartRegister, unsigned int uiBoolCount);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SetPixelShaderConstantF(unsigned int uiStartRegister, const float* pfConstantData, unsigned int uiFloat4Count, bool bSave = false);
    bool GetPixelShaderConstantF(unsigned int uiStartRegister, float* pfConstantData, unsigned int uiFloat4Count);
    bool RestorePixelShaderConstantF(unsigned int uiStartRegister, unsigned int uiFloat4Count);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool SetPixelShaderConstantI(unsigned int uiStartRegister, const int* piConstantData, unsigned int uiInt4Count, bool bSave = false);
    bool GetPixelShaderConstantI(unsigned int uiStartRegister, int* piConstantData, unsigned int uiInt4Count);
    bool RestorePixelShaderConstantI(unsigned int uiStartRegister, unsigned int uiInt4Count);
    bool SetPixelShaderConstant(unsigned int uiStartRegister, const float* pfConstantData, unsigned int uiFloat4Count, bool bSave = false);
    bool GetPixelShaderConstant(unsigned int uiStartRegister, float* pfConstantData, unsigned int uiFloat4Count);
    bool RestorePixelShaderConstant(unsigned int uiStartRegister, unsigned int uiFloat4Count);
    const unsigned int GetFlags();
    static unsigned int GetSamplerStateMapping(unsigned int uiSamplerState);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CommitShaderConstants() { m_spShaderConstantManager->CommitChanges(); }
    void ClearFlags();
    void ClearFlag(unsigned int uiFlag);
    void SetFlag(unsigned int uiFlag);
    void ToggleFlag(unsigned int uiFlag);
    void CopyFlag(unsigned int uiFlag, bool bSet);
    bool IsFlag(unsigned int uiFlag);
    bool IsNotFlag(unsigned int uiFlag);
    static unsigned int ms_auiSamplesStateMappings[NISAMP_TOTAL_COUNT];
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiD3DRenderState::SetVertexShaderConstantB(unsigned int uiStartRegister,
    const BOOL* pbConstantData, unsigned int uiBoolCount, bool bSave)
{
    return SUCCEEDED(m_pkD3DDevice->SetVertexShaderConstantB(uiStartRegister,
        pbConstantData, uiBoolCount));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiD3DRenderState::SetVertexShaderConstantF(unsigned int uiStartRegister,
    const float* pfConstantData, unsigned int uiFloat4Count, bool bSave)
{
    return SUCCEEDED(m_pkD3DDevice->SetVertexShaderConstantF(uiStartRegister,
        pfConstantData, uiFloat4Count));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiD3DRenderState::SetVertexShaderConstantI(unsigned int uiStartRegister,
    const int* piConstantData, unsigned int uiInt4Count, bool bSave)
{
    return SUCCEEDED(m_pkD3DDevice->SetVertexShaderConstantI(uiStartRegister,
        piConstantData, uiInt4Count));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiD3DRenderState::SetPixelShaderConstantB(unsigned int uiStartRegister,
    const BOOL* pbConstantData, unsigned int uiBoolCount, bool bSave)
{
    return SUCCEEDED(m_pkD3DDevice->SetPixelShaderConstantB(uiStartRegister,
        pbConstantData, uiBoolCount));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiD3DRenderState::SetPixelShaderConstantF(unsigned int uiStartRegister,
    const float* pfConstantData, unsigned int uiFloat4Count, bool bSave)
{
    return SUCCEEDED(m_pkD3DDevice->SetPixelShaderConstantF(uiStartRegister,
        pfConstantData, uiFloat4Count));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiD3DRenderState::SetPixelShaderConstantI(unsigned int uiStartRegister,
    const int* piConstantData, unsigned int uiInt4Count, bool bSave)
{
    return SUCCEEDED(m_pkD3DDevice->SetPixelShaderConstantI(uiStartRegister,
        piConstantData, uiInt4Count));
}

extern UInt16 g_auiTextureStageStateMap[];
#ifdef VIBLIVION
inline bool NiD3DRenderState::QStageStateIs(UInt32 stage, UInt32 state, UInt32 value) const
{
    return QTextureStageStateIs(stage, g_auiTextureStageStateMap[state], value);
}
#endif

extern UInt16 g_auiMappedTextureStageStates[];

extern UInt32 g_auiMappedSamplerStates[];

#endif
