// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/SkyShader.h).
#ifndef GAMEBRYO_SKYSHADER_H
#define GAMEBRYO_SKYSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Types.h"

// CLASS SkyShader. Name src: EXE
class NiTriShape;

// Type location src: FNV PDB.
class SkyShader : public BSShader
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007BD920 XB1.2.1 0x826D9568 PC1.2 0x007CC4D0 PC1.1 0x00857F30 PC1.0 0x00855C60 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Enum src: OR PDB.
    // Type location src: FNV PDB.
    enum SKYSHADER_BLENDVALUE
    {
        SS_BLENDVALUE_MAIN = 0,
        SS_BLENDVALUE_BLEND = 1,
        SS_BLENDVALUE_COUNT = 2,
    };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007BA950 XB1.2.1 ? PC1.2 0x007C9500 PC1.1 0x00854ED0 PC1.0 0x00852BF0 XB1.0 ?.
    NiDeclareRTTI;
    // GLOBAL PC1.2.1 0x00B2C73C XB1.2.1 ? PC1.2 0x00B275CC PC1.1 0x00AE7654 PC1.0 0x00AD203C XB1.0 ?. Name src: OR PDB
    static float pLUMRamp[2];
    // GLOBAL PC1.2.1 0x00B431A8 XB1.2.1 ? PC1.2 0x00B9ECE8 PC1.1 0x00B690FC PC1.0 0x00B4F444 XB1.0 ?. Name src: OR PDB
    static NiColorA pSkyColor[3];
    // GLOBAL PC1.2.1 0x00B43164 XB1.2.1 ? PC1.2 0x00B9ECA4 PC1.1 0x00B690F8 PC1.0 0x00B4F440 XB1.0 ?. Name src: OR PDB
    static bool bUnderWater;
    // GLOBAL PC1.2.1 0x00B4314C XB1.2.1 ? PC1.2 0x00B9EC8C PC1.1 0x00B690E4 PC1.0 0x00B4F42C XB1.0 ?. Name src: OR PDB
    static float fPlayerDepth;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007BA960 XB1.2.1 ? PC1.2 0x007C9510 PC1.1 F0x00817D30 PC1.0 0x00852C00 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007BDAC0 XB1.2.1 0x826D9708 PC1.2 0x007CC670 PC1.1 0x008580C0 PC1.0 0x00855DF0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007BD0A0 XB1.2.1 0x826D8BA8 PC1.2 0x007CBC50 PC1.1 0x008575F0 PC1.0 0x00855320 XB1.0 ?.
    virtual bool Initialize();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007BB080 XB1.2.1 0x826D71B8 PC1.2 0x007C9C30 PC1.1 0x00855590 PC1.0 0x008532C0 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007BD090 XB1.2.1 0x826D8B70 PC1.2 0x007CBC40 PC1.1 0x008575E0 PC1.0 0x00855310 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007BD330 XB1.2.1 0x826D7AF0 PC1.2 0x007CBEE0 PC1.1 0x00857900 PC1.0 0x00855630 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007BD3D0 XB1.2.1 0x826D8FC8 PC1.2 0x007CBF80 PC1.1 0x00857990 PC1.0 0x008556C0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007BB280 XB1.2.1 0x826D74A0 PC1.2 0x007C9E30 PC1.1 0x008557E0 PC1.0 0x00853510 XB1.0 ?.
    void LoadShaders();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x007BC1B0 XB1.2.1 0x826D8378 PC1.2 0x007CAD60 PC1.1 0x008566E0 PC1.0 0x00854410 XB1.0 ?.
    bool LoadStagesAndPasses();
    // FUNCTION PC1.2.1 0x007BA440 XB1.2.1 0x826D7E20 PC1.2 0x007C8FF0 PC1.1 0x008549E0 PC1.0 0x00852700 XB1.0 ?.
    SkyShader();
    // FUNCTION PC1.2.1 0x007BA970 XB1.2.1 0x827013E0 PC1.2 0x007C9520 PC1.1 0x00854EE0 PC1.0 0x00852C10 XB1.0 ?.
    virtual ~SkyShader();

    NiPointer<NiRefObject> spSkyVertexShader;             // 7C. Name src: inferred
    NiPointer<NiD3DVertexShader> spSkyTexVertexShader;             // 80. Name src: inferred
    NiPointer<NiRefObject> spSkyQuadVertexShader;             // 84. Name src: inferred
    NiPointer<NiD3DVertexShader> spSkyHorizFadeVertexShader;             // 88. Name src: inferred
    NiPointer<NiD3DVertexShader> spSkyOcclusionVertexShader;             // 8C. Name src: inferred
    NiPointer<NiD3DVertexShader> spSkyCloudsVertexShader;             // 90. Name src: inferred
    NiPointer<NiD3DVertexShader> spSkyCloudsFadeVertexShader;             // 94. Name src: inferred
    NiPointer<NiD3DPixelShader> spSkyTexPixelShader;             // 98. Name src: inferred
    NiPointer<NiRefObject> spSkyTexFadePixelShader;             // 9C. Name src: inferred
    NiPointer<NiRefObject> spSkyPixelShader;             // A0. Name src: inferred
    NiPointer<NiD3DPixelShader> spSkySunOcclusionPixelShader;             // A4. Name src: inferred
    NiPointer<NiD3DPixelShader> spSkyHorizFadePixelShader;             // A8. Name src: inferred
    NiD3DPassPtr spPassAC;                // AC. Name src: inferred
    NiD3DPassPtr spPassB0;                // B0. Name src: inferred
    NiD3DPassPtr spPassB4;                // B4. Name src: inferred
    NiD3DPassPtr spPassB8;                // B8. Name src: inferred
    NiD3DPassPtr spPassBC;                // BC. Name src: inferred
    NiD3DPassPtr spPassC0;                // C0. Name src: inferred
    NiPointer<NiRefObject> spSkyFarVertexShader;             // C4. Name src: inferred
    NiPointer<NiD3DVertexShader> spSkyCloudsSIVertexShader;             // C8. Name src: inferred
    NiPointer<NiD3DVertexShader> spSkyQuadSIVertexShader;             // CC. Name src: inferred
    NiPointer<NiD3DPixelShader> spSkySIPixelShader;             // D0. Name src: inferred
    NiPointer<NiD3DPixelShader> spSkySISunPixelShader;             // D4. Name src: inferred
    NiPointer<NiD3DPixelShader> spSkySICloudsPixelShader;             // D8. Name src: inferred
    float pVSParam;                  // DC. Name src: FNV PDB
    float pPSParam[2];               // E0. Name src: FNV PDB
#ifdef VIBLIVION
    float afParamPad[2];             // port: the "Params" constants upload whole 16-byte registers from here
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007BD0D0 XB1.2.1 0x826D8C10 PC1.2 0x007CBC80 PC1.1 0x00857620 PC1.0 0x00855350 XB1.0 ?.
    static NiPointer<NiTriShape> CreateSkyQuad();
public:
    // GLOBAL PC1.2.1 0x00B43158 XB1.2.1 ? PC1.2 0x00B9EC98 PC1.1 0x00B690EC PC1.0 0x00B4F434 XB1.0 ?. Name src: FNV PDB
    static float fSkyBrightness;
public:
    // GLOBAL PC1.2.1 0x00B43154 XB1.2.1 ? PC1.2 0x00B9EC94 PC1.1 0x00B690E8 PC1.0 0x00B4F430 XB1.0 ?. Name src: FNV PDB
    static float fSunBrightness;
};

extern NiColorA g_akHDRBlurData[16];

#endif
