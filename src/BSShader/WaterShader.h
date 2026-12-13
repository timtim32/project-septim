// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/WaterShader.h).
#ifndef GAMEBRYO_WATERSHADER_H
#define GAMEBRYO_WATERSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Types.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"

// Type location src: OR PDB.
// CLASS WaterShader. Name src: EXE
class WaterShader : public BSShader
{
public:
    // Sets the noise texture.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00499310 XB1.2.1 ? PC1.2 F0x007D4410 PC1.1 F0x00492270 PC1.0 F0x004925A0 XB1.0 ?.
    void SetWaterShaderNoiseMap(NiTexture* apTexture);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007DD1E0 XB1.2.1 0x826F84B0 PC1.2 0x007EC1E0 PC1.1 0x008841B0 PC1.0 0x00885D20 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // GLOBAL PC1.2.1 0x00B45DBC XB1.2.1 ? PC1.2 0x00BA193C PC1.1 0x00B6BDFC PC1.0 0x00B5271C XB1.0 ?. Name src: OR PDB
    static SInt32 iDepthTextureSize;
    // GLOBAL PC1.2.1 0x00B45DD0 XB1.2.1 ? PC1.2 0x00BA1950 PC1.1 0x00B6BE0C PC1.0 0x00B5272C XB1.0 ?. Name src: OR PDB
    static bool bUseEditorWater;
    // GLOBAL PC1.2.1 0x00B45DC4 XB1.2.1 ? PC1.2 0x00BA1944 PC1.1 0x00B6BE04 PC1.0 0x00B52724 XB1.0 ?. Name src: OR PDB
    static float fFresnelAmount;
    // Set while the interior reflection cube map replaces the water reflection.
    // GLOBAL PC1.2.1 0x00B45DB8 XB1.2.1 ? PC1.2 0x00BA1938 PC1.1 0x00B6BDF8 PC1.0 0x00B52718 XB1.0 ?. Name src: OR PDB
    static bool bInterior;
    // Copied from TESWaterSystem::bUnderWater each frame.
    // GLOBAL PC1.2.1 0x00B45DBB XB1.2.1 ? PC1.2 0x00BA193B PC1.1 0x00B6BE01 PC1.0 0x00B52721 XB1.0 ?. Name src: OR PDB
    static bool bUnderWater;
    // GLOBAL PC1.2.1 0x00B45DB9 XB1.2.1 ? PC1.2 0x00BA1939 PC1.1 0x00B6BDF9 PC1.0 0x00B52719 XB1.0 ?. Name src: OR PDB
    static bool bDepth;
    // GLOBAL PC1.2.1 0x00B45DC0 XB1.2.1 ? PC1.2 0x00BA1940 PC1.1 0x00B6BE02 PC1.0 0x00B52722 XB1.0 ?. Name src: OR PDB
    static bool bNoReflections;
    // GLOBAL PC1.2.1 0x00B45DBA XB1.2.1 ? PC1.2 0x00BA193A PC1.1 0x00B6BE00 PC1.0 0x00B52720 XB1.0 ?. Name src: OR PDB
    static bool bUseLavaPass;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007DB490 XB1.2.1 0x826F71F0 PC1.2 0x007EA490 PC1.1 0x00882370 PC1.0 0x00883F00 XB1.0 ?.
    NiDeclareRTTI;
    // GLOBAL PC1.2.1 0x00B45DD4 XB1.2.1 ? PC1.2 0x00BA1954 PC1.1 0x00B6BE10 PC1.0 0x00B52730 XB1.0 ?. Name src: OR PDB
    static NiColorA pEyeDir;
    // GLOBAL PC1.2.1 0x00B45DF4 XB1.2.1 ? PC1.2 0x00BA1974 PC1.1 0x00B6BE30 PC1.0 0x00B52750 XB1.0 ?. Name src: OR PDB
    static NiColorA pSunDir;
    // GLOBAL PC1.2.1 0x00B45E04 XB1.2.1 ? PC1.2 0x00BA1984 PC1.1 0x00B6BE40 PC1.0 0x00B52760 XB1.0 ?. Name src: OR PDB
    static NiColorA pSunColor;
    // GLOBAL PC1.2.1 0x00B45E14 XB1.2.1 ? PC1.2 0x00BA1994 PC1.1 0x00B6BE70 PC1.0 0x00B52790 XB1.0 ?. Name src: OR PDB
    static NiColorA pShallowColor;
    // GLOBAL PC1.2.1 0x00B45E24 XB1.2.1 ? PC1.2 0x00BA19A4 PC1.1 0x00B6BE50 PC1.0 0x00B52770 XB1.0 ?. Name src: OR PDB
    static NiColorA pDeepColor;
    // GLOBAL PC1.2.1 0x00B45E34 XB1.2.1 ? PC1.2 0x00BA19B4 PC1.1 0x00B6BE60 PC1.0 0x00B52780 XB1.0 ?. Name src: OR PDB
    static NiColorA pReflectionColor;
    // GLOBAL PC1.2.1 0x00B45E44 XB1.2.1 ? PC1.2 0x00BA19C4 PC1.1 0x00B6BE80 PC1.0 0x00B527A0 XB1.0 ?. Name src: OR PDB
    static NiColorA pVarAmounts;
    // GLOBAL PC1.2.1 0x00B45E64 XB1.2.1 ? PC1.2 0x00BA19E4 PC1.1 0x00B6BEA0 PC1.0 0x00B527C0 XB1.0 ?. Name src: OR PDB
    static NiColorA pScrollSpeed;
    // GLOBAL PC1.2.1 0x00B45E74 XB1.2.1 ? PC1.2 0x00BA19F4 PC1.1 0x00B6BEB0 PC1.0 0x00B527D0 XB1.0 ?. Name src: OR PDB
    static NiColorA pFogParam;
    // GLOBAL PC1.2.1 0x00B45E84 XB1.2.1 ? PC1.2 0x00BA1A04 PC1.1 0x00B6BEC0 PC1.0 0x00B527E0 XB1.0 ?. Name src: OR PDB
    static NiColorA pFogColor;
    // GLOBAL PC1.2.1 0x00B45E94 XB1.2.1 ? PC1.2 0x00BA1A14 PC1.1 0x00B6BE40 PC1.0 0x00B52760 XB1.0 ?. Name src: OR PDB
    static NiColorA pFresnelRI;
    // GLOBAL PC1.2.1 0x00B45EB4 XB1.2.1 ? PC1.2 0x00BA1A34 PC1.1 0x00B6BEF0 PC1.0 0x00B52810 XB1.0 ?. Name src: OR PDB
    static NiColorA pBlendRadius;
    // GLOBAL PC1.2.1 0x00B45EC4 XB1.2.1 ? PC1.2 0x00BA1A44 PC1.1 0x00B6BEA0 PC1.0 0x00B527C0 XB1.0 ?. Name src: OR PDB
    static NiColorA pNormalOffset;
    // GLOBAL PC1.2.1 0x00B45ED4 XB1.2.1 ? PC1.2 0x00BA1A54 PC1.1 0x00B6BE70 PC1.0 0x00B52790 XB1.0 ?. Name src: OR PDB
    static NiColorA pQPosAdjust;
    // GLOBAL PC1.2.1 0x00B45EE4 XB1.2.1 ? PC1.2 0x00BA1A64 PC1.1 0x00B6BF20 PC1.0 0x00B52840 XB1.0 ?. Name src: OR PDB
    static NiColorA pDepthOffset;
    // FUNCTION PC1.2.1 0x007DC9A0 XB1.2.1 0x826F7050 PC1.2 0x007EB9A0 PC1.1 0x008838E0 PC1.0 0x00885450 XB1.0 ?.
    WaterShader();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007DC970 XB1.2.1 0x826F7008 PC1.2 0x007EB970 PC1.1 0x008838B0 PC1.0 0x00885420 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007DB4A0 XB1.2.1 0x82831F40 PC1.2 0x007EA4A0 PC1.1 0x00806170 PC1.0 0x00806050 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007DD370 XB1.2.1 0x826F8628 PC1.2 0x007EC370 PC1.1 0x00884330 PC1.0 0x00885EA0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007DB1B0 XB1.2.1 0x826F6F30 PC1.2 0x007EA1B0 PC1.1 0x008820C0 PC1.0 0x00883C50 XB1.0 ?.
    virtual UInt32 SetupTransformations(NiGeometry* geometry, const NiSkinInstance* skin, const NiSkinPartition::Partition* partition, NiGeometryData::RendererData* rendererData, const NiPropertyState* state, const NiDynamicEffectState* effects, const NiTransform& world, const NiBound& worldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007DB160 XB1.2.1 ? PC1.2 0x007EA160 PC1.1 0x00882070 PC1.0 0x00883C00 XB1.0 ?.
    virtual UInt32 PostRender(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiSkinPartition::Partition* apPartition, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007DB4B0 XB1.2.1 0x826F62F8 PC1.2 0x007EA4B0 PC1.1 0x00882380 PC1.0 0x00883F10 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007DC8D0 XB1.2.1 0x826F7D28 PC1.2 0x007EB8D0 PC1.1 0x00883810 PC1.0 0x00885380 XB1.0 ?.
    virtual bool Initialize();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007DC8C0 XB1.2.1 0x826F7CF0 PC1.2 0x007EB8C0 PC1.1 0x00883800 PC1.0 0x00885370 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007DB840 XB1.2.1 0x826F6930 PC1.2 0x007EA840 PC1.1 0x00882750 PC1.0 0x008842E0 XB1.0 ?.
    void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007DC1A0 XB1.2.1 0x826F75A0 PC1.2 0x007EB1A0 PC1.1 0x008830E0 PC1.0 0x00884C70 XB1.0 ?.
    bool LoadStagesAndPasses();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007DCBD0 XB1.2.1 0x826F7E40 PC1.2 0x007EBBD0 PC1.1 0x00883B30 PC1.0 0x008856A0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
#ifdef VIBLIVION
    // Screen-space reflections: at the first draw of the world draw whose pass samples the rendered exterior
    // reflection, sends g_kWaterSSR to the backend with the view, the projection and that reflection texture.
    void SendScreenSpaceReflections(NiD3DPass* apPass);
#endif
    // FUNCTION PC1.2.1 0x007DB260 XB1.2.1 0x826F7200 PC1.2 0x007EA260 PC1.1 0x00882160 PC1.0 0x00883CF0 XB1.0 ?.
    virtual ~WaterShader();

    // Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004992C0 XB1.2.1 ? PC1.2 0x00499190 PC1.1 0x00492220 PC1.0 0x00492550 XB1.0 ?.
    void SetWaterShaderNormalMapTexture(NiTexture* apTexture);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00499270 XB1.2.1 ? PC1.2 0x00499140 PC1.1 - PC1.0 - XB1.0 ?.
    void SetWaterShaderReflectionTexture(NiTexture* apTexture);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00499360 XB1.2.1 ? PC1.2 0x004991E0 PC1.1 0x004922C0 PC1.0 0x004925F0 XB1.0 ?.
    void SetWaterShaderInteriorReflectionTexture(NiTexture* apTexture);

    NiD3DPassPtr spPass[16];           // 7C. Name src: FNV PDB
    NiPointer<NiD3DVertexShader> spWaterVertexShader;       // BC. Name src: FNV PDB
    NiPointer<NiRefObject> spWaterVertexShader_Vc;                      // C0. Name src: FNV PDB
    NiPointer<NiD3DPixelShader> spWaterPixelShader[16];  // C4. Name src: FNV PDB
    NiPointer<NiTexture> pNormalMapTexture;              // 104. Name src: FNV PDB
    NiPointer<NiTexture> pReflectionTexture;              // 108. Name src: FNV PDB
    NiPointer<NiTexture> pRefractionTexture;              // 10C. Name src: FNV PDB
    NiPointer<NiTexture> pInteriorReflectionTexture;              // 110. Name src: FNV PDB
    NiPointer<NiTexture> pNoiseMap;              // 114. Name src: FNV PDB
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007DF570 XB1.2.1 ? PC1.2 F0x00808DE0 PC1.1 F0x00886FC0 PC1.0 F0x00888B00 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // GLOBAL PC1.2.1 0x00B45EA4 XB1.2.1 ? PC1.2 0x00BA1A24 PC1.1 0x00B6BE60 PC1.0 0x00B52780 XB1.0 ?. Name src: OR PDB
    static NiColorA fTile;
};

extern float g_afWaterScrollRate[2];
extern WaterShader* g_pkWaterShader;
#ifdef VIBLIVION
// Screen-space reflections (RHI/Vulkan/VkSSR.cpp), written into the water's own reflection texture before the water
// samples it, so the water shader's waves, Fresnel term, tint and fog apply to them as to the game's reflection.
// Main::DrawWorld fills the request around the world draw; WaterShader::SendScreenSpaceReflections sends it once, at
// the first draw of reflective exterior water (pStatus: why it did not, null when sent). Interior water samples a
// fixed cube map instead: there the first surface draw sends a march only (bComposite), and Main blends its hits over
// the water after the world draw.
struct WaterSSRRequest
{
    bool bOn;              // asked for this world draw
    bool bSent;            // sent, or decided against, this world draw
    float fIntensity;      // 0..3: the share of the game's reflection the hits replace (capped at 1 per pixel)
    int iQuality;          // 1..3
    int iDebug;            // 0..3
    float fCameraZ;        // the world camera's world z
    bool bInteriorWater;   // the camera is in an interior cell with water, at fInteriorWaterZ (world z)
    float fInteriorWaterZ;
    bool bComposite;       // an interior march was sent: Main composites it after the world draw
    const char* pStatus;   // why nothing was sent, or null
};
extern WaterSSRRequest g_kWaterSSR;
// The world z of the plane the exterior reflection was last rendered for (TESWaterSystem::RenderWaterGroupStencil).
extern float g_fWaterReflectionHeight;
#endif

#endif
