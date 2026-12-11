// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/HDRShader.h).
#ifndef GAMEBRYO_HDRSHADER_H
#define GAMEBRYO_HDRSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Types.h"

// Type location src: inferred.
// CLASS HDRShader. Name src: EXE
class HDRShader : public BSImageSpaceShader
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007C0B80 XB1.2.1 0x826D1858 PC1.2 0x007CF730 PC1.1 0x00870770 PC1.0 0x00870560 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Filmic tonemapping (Main.cpp): the mode (0 = the game's own final combine) and, for modes above 0, the call that
    // maps the unclipped combine result in the given float target into the current render target.
    static int (*pfnTonemapMode)();
    static void (*pfnTonemapApply)(BSRenderedTexture* apHdr);
    // Mip-chain bloom (Main.cpp): the mode (0 = the game's blur passes) and, for mode 1, the call that turns the
    // bright pass in the given target (bound as the render target) into the glow the final combine reads.
    static int (*pfnBloomMode)();
    static void (*pfnBloomApply)(BSRenderedTexture* apBright);
    // GLOBAL PC1.2.1 0x00B431E4 XB1.2.1 ? PC1.2 0x00B9ED24 PC1.1 0x00B694C0 PC1.0 0x00B4F840 XB1.0 ?. Name src: OR PDB
    static bool bShowDebugTextures;
    // GLOBAL PC1.2.1 0x00B4321C XB1.2.1 ? PC1.2 0x00B9ED5C PC1.1 0x00B694F8 PC1.0 0x00B4F878 XB1.0 ?. Name src: OR PDB
    static float fTargetLUMInterior;
    // GLOBAL PC1.2.1 0x00B43218 XB1.2.1 ? PC1.2 0x00B9ED58 PC1.1 0x00B694F4 PC1.0 0x00B4F874 XB1.0 ?. Name src: OR PDB
    static float fTargetLUM;
    // GLOBAL PC1.2.1 0x00B43214 XB1.2.1 ? PC1.2 0x00B9ED54 PC1.1 0x00B694F0 PC1.0 0x00B4F870 XB1.0 ?. Name src: OR PDB
    static float fUpperLUMClampInterior;
    // GLOBAL PC1.2.1 0x00B43210 XB1.2.1 ? PC1.2 0x00B9ED50 PC1.1 0x00B694EC PC1.0 0x00B4F86C XB1.0 ?. Name src: OR PDB
    static float fUpperLUMClamp;
    // GLOBAL PC1.2.1 0x00B4320C XB1.2.1 ? PC1.2 0x00B9ED4C PC1.1 0x00B694E8 PC1.0 0x00B4F868 XB1.0 ?. Name src: OR PDB
    static float fEmissiveHDRMultInterior;
    // GLOBAL PC1.2.1 0x00B43208 XB1.2.1 ? PC1.2 0x00B9ED48 PC1.1 0x00B694E4 PC1.0 0x00B4F864 XB1.0 ?. Name src: OR PDB
    static float fEmissiveHDRMult;
    // GLOBAL PC1.2.1 0x00B43204 XB1.2.1 ? PC1.2 0x00B9ED44 PC1.1 0x00B694E0 PC1.0 0x00B4F860 XB1.0 ?. Name src: OR PDB
    static float fEyeAdaptSpeedInterior;
    // GLOBAL PC1.2.1 0x00B43200 XB1.2.1 ? PC1.2 0x00B9ED40 PC1.1 0x00B694DC PC1.0 0x00B4F85C XB1.0 ?. Name src: OR PDB
    static float fEyeAdaptSpeed;
    // GLOBAL PC1.2.1 0x00B431F4 XB1.2.1 ? PC1.2 0x00B9ED34 PC1.1 0x00B694D0 PC1.0 0x00B4F850 XB1.0 ?. Name src: OR PDB
    static float fBrightScaleInterior;
    // GLOBAL PC1.2.1 0x00B431F0 XB1.2.1 ? PC1.2 0x00B9ED30 PC1.1 0x00B694CC PC1.0 0x00B4F84C XB1.0 ?. Name src: OR PDB
    static float fBrightScale;
    // GLOBAL PC1.2.1 0x00B431EC XB1.2.1 ? PC1.2 0x00B9ED2C PC1.1 0x00B694C8 PC1.0 0x00B4F848 XB1.0 ?. Name src: OR PDB
    static float fBrightClampInterior;
    // GLOBAL PC1.2.1 0x00B431E8 XB1.2.1 ? PC1.2 0x00B9ED28 PC1.1 0x00B694C4 PC1.0 0x00B4F844 XB1.0 ?. Name src: OR PDB
    static float fBrightClamp;
    // GLOBAL PC1.2.1 0x00B431FC XB1.2.1 ? PC1.2 0x00B9ED3C PC1.1 0x00B694D8 PC1.0 0x00B4F858 XB1.0 ?. Name src: OR PDB
    static float fBlurRadiusInterior;
    // GLOBAL PC1.2.1 0x00B431F8 XB1.2.1 ? PC1.2 0x00B9ED38 PC1.1 0x00B694D4 PC1.0 0x00B4F854 XB1.0 ?. Name src: OR PDB
    static float fBlurRadius;
    // GLOBAL PC1.2.1 0x00B43224 XB1.2.1 ? PC1.2 0x00B9ED64 PC1.1 0x00B69500 PC1.0 0x00B4F880 XB1.0 ?. Name src: OR PDB
    static SInt32 iBlurPassesInterior;
    // GLOBAL PC1.2.1 0x00B43220 XB1.2.1 ? PC1.2 0x00B9ED60 PC1.1 0x00B694FC PC1.0 0x00B4F87C XB1.0 ?. Name src: OR PDB
    static SInt32 iBlurPasses;
    // GLOBAL PC1.2.1 0x00B2C7A4 XB1.2.1 ? PC1.2 0x00B27634 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
    static float fBrightMult;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x008000F0 XB1.2.1 ? PC1.2 F0x007BD5F0 PC1.1 F0x0085FF90 PC1.0 F0x00898D40 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsActive() const;
    // FUNCTION PC1.2.1 0x007C0330 XB1.2.1 0x826D1198 PC1.2 0x007CEEE0 PC1.1 0x0086FEB0 PC1.0 0x0086FCA0 XB1.0 ?.
    HDRShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007BDDF0 XB1.2.1 0x826D0A78 PC1.2 0x007CC9A0 PC1.1 0x0086D9F0 PC1.0 0x0086D7E0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C02B0 XB1.2.1 0x826D1100 PC1.2 0x007CEE60 PC1.1 0x0086FE30 PC1.0 0x0086FC20 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007C0560 XB1.2.1 0x826D33F0 PC1.2 0x007CF110 PC1.1 0x008700B0 PC1.0 0x0086FEA0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007BED40 XB1.2.1 0x826D0CF0 PC1.2 0x007CD8F0 PC1.1 0x0086E8A0 PC1.0 0x0086E690 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007BF1B0 XB1.2.1 0x826D26F0 PC1.2 0x007CDD60 PC1.1 0x0086ECE0 PC1.0 0x0086EAD0 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007BFD90 XB1.2.1 0x826D3230 PC1.2 0x007CE940 PC1.1 0x0086F8C0 PC1.0 0x0086F6B0 XB1.0 ?.
    virtual void SetPassShaders();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007BDFC0 XB1.2.1 0x826D19C0 PC1.2 0x007CCB70 PC1.1 0x0086DC10 PC1.0 0x0086DA00 XB1.0 ?.
    void Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect) throw();
    // FUNCTION PC1.2.1 0x007BDBD0 XB1.2.1 0x826D1438 PC1.2 0x007CC780 PC1.1 0x0086D7E0 PC1.0 0x0086D5D0 XB1.0 ?.
    virtual ~HDRShader();

    NiPointer<NiD3DVertexShader> apkVertexShaders[8]; // 90. Name src: inferred
    NiPointer<NiD3DPixelShader> apkPixelShaders[8]; // B0. Name src: inferred
    UInt32 uiCurrentPass;                                        // D0. Name src: inferred
    NiD3DPassPtr aspPasses[13];                            // D4. Name src: inferred
    float afHDRParam[4];                                    // 108. Name src: inferred
    NiPointer<NiTexture> spSourceTexture;                         // 118. Name src: inferred
    NiPointer<NiTexture> spLuminanceTexture;                         // 11C. Name src: inferred
    UInt8 ucAnisoDownsample;                                        // 120. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00419750 XB1.2.1 ? PC1.2 F0x004195D0 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
    virtual SInt32 GetShaderType();
};

#endif
