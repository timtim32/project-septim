// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/BSShaderManager.h).
#ifndef BSSHADERMANAGER_H
#define BSSHADERMANAGER_H
#include "BSShader/BSShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Types.h"

class NiPoint2;
class NiAVObject;
class ShadowSceneNode;
class BSShaderAccumulator;
class NiD3DShader;
class NiDX9ShaderDeclaration;
template <class T> class NiPointer;

class BSTextureManager;

// Global shader state; static only.
// Type location src: OR PDB.
// CLASS BSShaderManager. Name src: OR PDB
class BSShaderManager
{
public:
    // Shader manager file-open callback; forwards to NiFile::GetFile.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B4150 XB1.2.1 ? PC1.2 0x007C2C50 PC1.1 0x0084EC50 PC1.0 0x0084CA40 XB1.0 ?.
    static NiFile* DefaultFileCreateFunc(const char* apcName, NiFile::OpenMode aeMode, UInt32 auiBufferSize);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007B4870 XB1.2.1 ? PC1.2 0x007C3370 PC1.1 0x0084F360 PC1.0 0x0084D160 XB1.0 ?.
    static void SetGethitShaderParam(float afX, float afY, float afZ);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B4520 XB1.2.1 ? PC1.2 0x007C3020 PC1.1 0x0084F020 PC1.0 0x0084CE10 XB1.0 ?.
    static void SetLoadedRange(tagRECT* apRect);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B8200 XB1.2.1 0x826CD230 PC1.2 0x007C6D00 PC1.1 0x00852A20 PC1.0 0x00850840 XB1.0 ?.
    static NiPointer<NiTexture> GetTexture(const char* apPath, bool abLoad, bool abRequireMipmaps);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B48E0 XB1.2.1 ? PC1.2 0x007C33E0 PC1.1 0x0084F3D0 PC1.0 0x0084D1D0 XB1.0 ?.
    static void RenderImageSpaceEffects(NiRenderer* apOwner, BSRenderedTexture* apSource, BSRenderedTexture* apTarget);
    // Returns the shader quality level, or the alternate model.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00404F00 XB1.2.1 0x8211B9A8 PC1.2 0x00404F30 PC1.1 - PC1.0 - XB1.0 -.
    static SInt32 GetShaderLevel(UInt8 alternate);
    // Rebuilds the shared render-side state after a device reset.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007BA2F0 XB1.2.1 ? PC1.2 0x007C8EA0 PC1.1 0x00854730 PC1.0 0x00852450 XB1.0 ?.
    static void Reinitialize();
    // Name src: FNV PDB. Resets the shader manager statics
    // FUNCTION PC1.2.1 0x007B7250 XB1.2.1 0x826CBCD8 PC1.2 0x007C5D50 PC1.1 0x00851A10 PC1.0 0x0084F830 XB1.0 ?.
    BSShaderManager();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~BSShaderManager() {}
    static BSShaderManager Instance;
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B7070 XB1.2.1 ? PC1.2 0x007C5B70 PC1.1 0x00851800 PC1.0 0x0084F600 XB1.0 ?.
    static const char* GetShaderLevelString();
    // Whether shadows are on (SM3 and the shadow pass enabled).
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00405A80 XB1.2.1 ? PC1.2 0x00405A30 PC1.1 0x004053E0 PC1.0 0x004053F0 XB1.0 ?.
    static bool GetShadows() { return eShaderLevel >= 3 ? (iEnabledPasses & 0x10) > 0 : false; }
    // Pass being drawn; the light shaders read its lights.
    // GLOBAL PC1.2.1 0x00B42EB8 XB1.2.1 0x82A874BC PC1.2 0x00B9E9F8 PC1.1 0x00B68E60 PC1.0 0x00B4F1A8 XB1.0 ?. Name src: FNV PDB
    static BSShaderProperty::RenderPass* pCurrentRenderPass;
    // A shader with its vertex declaration, as the shader classes create them.
    // Type location src: inferred.
    // CLASS BSShaderManager::SDInfo. Name src: OR PDB
    class SDInfo
    {
    public:
        // FUNCTION PC1.2.1 0x007AED00 XB1.2.1 ? PC1.2 0x007BD7C0 PC1.1 0x00854940 PC1.0 0x00852660 XB1.0 ?.
        SDInfo() { spShaderDecl = 0; spShader = 0; }
        // FUNCTION PC1.2.1 0x007B7170 XB1.2.1 0x826CBAF8 PC1.2 0x007C5C70 PC1.1 0x00851940 PC1.0 0x0084F760 XB1.0 ?.
        ~SDInfo();

        NiPointer<NiDX9ShaderDeclaration> spShaderDecl; // 00. Name src: OR PDB
        NiPointer<NiD3DShader> spShader;      // 04. Name src: OR PDB
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum etShaderLevel
    {
        BSSM_SV_NONE = 0,
        BSSM_SV_1_X = 1,
        BSSM_SV_2_0 = 2,
        BSSM_SV_2_A96 = 3,
        BSSM_SV_2_B96 = 4,
        BSSM_SV_2_A = 5,
        BSSM_SV_2_B = 6,
        BSSM_SV_3_0 = 7,
        BSSM_SV_COUNT = 7,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum eSceneGraphEnum
    {
        BSSM_SSN_WORLD = 0,
        BSSM_SSN_UIPLAYER = 1,
        BSSM_SSN_PREVIEW = 2,
        BSSM_SSN_COUNT = 3,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum eObjectType
    {
        BSSM_OBJ_UNITIALIZED = 0,
        BSSM_OBJ_STATICARCHITECTURE = 1,
        BSSM_OBJ_FURNITURE = 2,
        BSSM_OBJ_ACTOR = 3,
        BSSM_OBJ_ITEMS = 4,
        BSSM_OBJ_MISC = 5,
        BSSM_OBJ_UNKNOWN = 6,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ShaderEnum
    {
        BSSM_SHADER_NOSHADER = 0,
        BSSM_SHADER_MP_SHADOWLIGHTSHADER = 1,
        BSSM_SHADER_TALLGRASSSHADER = 2,
        BSSM_SHADER_DISTANTLODSHADER = 3,
        BSSM_SHADER_STBRANCHSHADER = 4,
        BSSM_SHADER_STFRONDSHADER = 5,
        BSSM_SHADER_STLEAFSHADER = 6,
        BSSM_SHADER_IMAGESPACEBLUR = 7,
        BSSM_SHADER_HDR = 8,
        BSSM_SHADER_RENDERDEBUGTEXTURE = 9,
        BSSM_SHADER_SKY = 10,
        BSSM_SHADER_IMAGESPACEGETHIT = 11,
        BSSM_SHADER_IMAGESPACECOPY = 12,
        BSSM_SHADER_HAIR = 13,
        BSSM_SHADER_SKIN = 14,
        BSSM_SHADER_PARALLAX = 15,
        BSSM_SHADER_GEOMETRYDECAL = 16,
        BSSM_SHADER_WATER = 17,
        BSSM_SHADER_NIGHTEYE = 18,
        BSSM_SHADER_WATER_HEIGHTMAP = 19,
        BSSM_SHADER_WATER_DISPLACEMENT = 20,
        BSSM_SHADER_REFRACTION = 21,
        BSSM_SHADER_PARTICLE = 22,
        BSSM_SHADER_BOLT = 23,
        BSSM_SHADER_MAP = 24,
        BSSM_SHADER_MENUBG = 25,
        BSSM_SHADER_SM3LIGHTING = 26,
        BSSM_SHADER_PRECIPITATION = 27,
        BSSM_SHADER_COUNT = 28,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum PropertyTypeEnum
    {
        BSSM_PROPERTYTYPE_UNKNOWN = -1,
        BSSM_PROPERTYTYPE_BASE = 0,
        BSSM_PROPERTYTYPE_LIGHTING_FIRST = 1,
        BSSM_PROPERTYTYPE_LIGHTING = 1,
        BSSM_PROPERTYTYPE_DISTANTLOD = 2,
        BSSM_PROPERTYTYPE_GEOMETRYDECAL = 3,
        BSSM_PROPERTYTYPE_TALLGRASS = 4,
        BSSM_PROPERTYTYPE_PPLIGHTING_FIRST = 5,
        BSSM_PROPERTYTYPE_PPLIGHTING = 5,
        BSSM_PROPERTYTYPE_HAIR = 6,
        BSSM_PROPERTYTYPE_SPEEDTREEBRANCH = 7,
        BSSM_PROPERTYTYPE_SPEEDTREEFROND = 8,
        BSSM_PROPERTYTYPE_SPEEDTREELEAF = 9,
        BSSM_PROPERTYTYPE_LIGHTING30 = 10,
        BSSM_PROPERTYTYPE_PPLIGHTING_LAST = 10,
        BSSM_PROPERTYTYPE_LIGHTING_LAST = 10,
        BSSM_PROPERTYTYPE_SKY = 11,
        BSSM_PROPERTYTYPE_WATER = 12,
        BSSM_PROPERTYTYPE_BOLT = 13,
        BSSM_PROPERTYTYPE_PARTICLE = 14,
        BSSM_PROPERTYTYPE_PRECIPITATION = 15,
        BSSM_PROPERTYTYPE_COUNT = 16,
    };
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x007B4280 XB1.2.1 ? PC1.2 0x007C2D80 PC1.1 0x0084ED80 PC1.0 0x0084CB70 XB1.0 ?.
    static ShadowSceneNode* BSShaderManager::GetShadowSceneNode(SInt32 aiIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007B7650 XB1.2.1 0x826CC480 PC1.2 0x007C6150 PC1.1 0x00851E20 PC1.0 0x0084FC40 XB1.0 ?.
    static BSShaderAccumulator* GetAccumulator();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007B84E0 XB1.2.1 0x826CB9B8 PC1.2 0x007C6FE0 PC1.1 0x00852CE0 PC1.0 0x00850AF0 XB1.0 ?.
    static void ClearAllShaderPassStages();
    // GLOBAL PC1.2.1 0x00B42E97 XB1.2.1 0x82A873F3 PC1.2 0x00B9E9D7 PC1.1 0x00B68E55 PC1.0 0x00B4F19D XB1.0 ?. Name src: OR PDB
    static bool bOcclusionQuery;
#ifdef TES4_PTR64
    // Set while the sun shadow cascades render in mode 5 (Main::RenderSunShadows).
    static bool bSunShadowPass;
#endif
    // GLOBAL PC1.2.1 0x00B42EA5 XB1.2.1 ? PC1.2 0x00B9E9E5 PC1.1 0x00B68E64 PC1.0 0x00B4F1AC XB1.0 ?. Name src: OR PDB
    static bool b30Shaders;
    // Name src: OR PDB
    static NiColorA LODLandFlags;
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiColorA GetLODLandFlags() { return LODLandFlags; }
    // Name & args src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetLODLandFlags(NiColorA akFlags) { LODLandFlags = akFlags; }
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B70E0 XB1.2.1 0x826CBA58 PC1.2 0x007C5BE0 PC1.1 0x00851870 PC1.0 0x0084F670 XB1.0 ?.
    static void SetFOV(float afFOV);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B8910 XB1.2.1 0x826CDD30 PC1.2 0x007C7480 PC1.1 0x008530E0 PC1.0 0x00850EF0 XB1.0 ?.
    static void SetObjectType(NiAVObject* apObject);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007B4290 XB1.2.1 0x826CB640 PC1.2 0x007C2D90 PC1.1 0x0084ED90 PC1.0 0x0084CB80 XB1.0 ?.
    static SDInfo* GetSDInfo(UInt32 auiIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007B4900 XB1.2.1 0x826C8848 PC1.2 0x007C3400 PC1.1 0x0084F3F0 PC1.0 0x0084D1F0 XB1.0 ?.
    static void RenderImageSpaceEffect(class BSImageSpaceShader* apShader, NiD3DRenderer* apRenderer, class BSRenderedTexture* apTexture, class BSRenderedTexture* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007B4830 XB1.2.1 0x826C87C8 PC1.2 0x007C3330 PC1.1 0x0084F320 PC1.0 0x0084D120 XB1.0 ?.
    static void SetImageSpaceGlowParam(UInt32 auiBlendType, UInt32 auiBlurPasses, float afBlurRadius, float afAlphaAddInterior, float afAlphaAddExterior, SInt32 aiBlurTexSize);
    // GLOBAL PC1.2.1 0x00B42E86 XB1.2.1 ? PC1.2 0x00B9E9C6 PC1.1 0x00B68E22 PC1.0 0x00B4F16A XB1.0 ?. Name src: OR PDB
    static bool bLiteBrite;
    // GLOBAL PC1.2.1 0x00B42F44 XB1.2.1 ? PC1.2 0x00B9EA84 PC1.1 0x00B68EF4 PC1.0 0x00B4F23C XB1.0 ?. Name src: OR PDB
    static float fGrassDimmer;
    // GLOBAL PC1.2.1 0x00B42EA8 XB1.2.1 ? PC1.2 0x00B9E9E8 PC1.1 0x00B68E44 PC1.0 0x00B4F18C XB1.0 ?. Name src: OR PDB
    static float fTreeDimmer;
    // GLOBAL PC1.2.1 0x00B42F4C XB1.2.1 ? PC1.2 0x00B9EA8C PC1.1 0x00B68EFC PC1.0 0x00B4F244 XB1.0 ?. Name src: OR PDB
    static float fSunlightDimmer;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // GLOBAL PC1.2.1 0x00B43078 XB1.2.1 ? PC1.2 0x00B9EBB8 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
    static float kfGriddArrayLerpStart;
#endif
    // GLOBAL PC1.2.1 0x00B2C678 XB1.2.1 ? PC1.2 0x00B27508 PC1.1 0x00AE7598 PC1.0 0x00AD1F80 XB1.0 ?. Name src: OR PDB
    static UInt32 uiObjectTypeShadowMask;
    // GLOBAL PC1.2.1 0x00B42F40 XB1.2.1 0x82A874AC PC1.2 0x00B9EA80 PC1.1 0x00B68EEC PC1.0 0x00B4F234 XB1.0 ?. Name src: OR PDB
    static SInt32 iEnabledPasses;
    // Name src: OR PDB
    typedef UInt32 (*OBJECTTYPEFUNC)(NiAVObject*);
    // Name src: OR PDB
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    typedef float (*FPTIMERFUNC)(bool);
#else
    typedef float (*FPTIMERFUNC)(bool, bool);
#endif
    // GLOBAL PC1.2.1 0x00B42EB4 XB1.2.1 0x82A874C4 PC1.2 0x00B9E9F4 PC1.1 0x00B68E58 PC1.0 0x00B4F1A0 XB1.0 ?. Name src: inferred
    static OBJECTTYPEFUNC pObjectTypeCallback;
    // Name src: OR PDB
    // Type location src: OR PDB.
    enum etRenderMode
    {
        BSSM_RENDER_NORMAL = 0,
        BSSM_RENDER_NUMLIGHTS = 1,
        BSSM_RENDER_NUMPASSES = 2,
        BSSM_RENDER_SINGLEPASS = 3,
        BSSM_RENDER_OVERDRAW = 4,
        BSSM_RENDER_DEPTHMAP = 5,
        BSSM_RENDER_LOCALMAP = 6,
    };

    // Name src: OR PDB. Args src: FNV PDB. GLOBAL PC1.2.1 0x00B42EAC XB1.2.1 0x82A87418 PC1.2 0x00B9E9EC PC1.1 0x00B68E4C PC1.0 0x00B4F194 XB1.0 ?
    static etRenderMode usRenderMode;
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B4890 XB1.2.1 ? PC1.2 0x007C3390 PC1.1 0x0084F380 PC1.0 0x0084D180 XB1.0 ?.
    static void SetRenderMode(UInt16 ausMode);
    // GLOBAL PC1.2.1 0x00B43104 XB1.2.1 0x82A87750 PC1.2 0x00B9EC44 PC1.1 0x00B690C8 PC1.0 0x00B4F410 XB1.0 ?. Name src: OR PDB
    static NiPointer<NiD3DRenderer> pRenderer;
    // GLOBAL PC1.2.1 0x00B42F50 XB1.2.1 0x82A87410 PC1.2 0x00B9EA90 PC1.1 0x00B68F00 PC1.0 0x00B4F248 XB1.0 ?. Name src: FNV PDB
    static BSTextureManager* pTextureManager;
    // GLOBAL PC1.2.1 0x00B42D78 XB1.2.1 ? PC1.2 0x00B9E8B8 PC1.1 0x00B68E5C PC1.0 0x00B4F1A4 XB1.0 ?. Name src: FNV PDB
    static FPTIMERFUNC pTimerFunction;
    // Name + args src: OR PDB
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetTimer(bool abFrame, bool abGameTime);
    // GLOBAL PC1.2.1 0x00B42F48 XB1.2.1 0x82A87424 PC1.2 0x00B9EA88 PC1.1 0x00B68EF8 PC1.0 0x00B4F240 XB1.0 ?. Name src: FNV PDB
    static SInt32 eShaderLevel;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetRenderer(NiD3DRenderer* apRenderer);
    // GLOBAL PC1.2.1 0x00B43070 XB1.2.1 0x82A50764 PC1.2 0x00B9EBB0 PC1.1 0x00B6901D PC1.0 0x00B4F365 XB1.0 ?. Name src: OR PDB
    static bool bHDR;
    // GLOBAL PC1.2.1 0x00B43076 XB1.2.1 ? PC1.2 0x00B9EBB6 PC1.1 0x00B69023 PC1.0 0x00B4F36B XB1.0 ?. Name src: OR PDB
    static bool bLightScissor;
    static NiPoint2 WindDirection;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // GLOBAL PC1.2.1 0x00B4312C XB1.2.1 ? PC1.2 0x00B9EC6C PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
    static NiPoint2 kOldGridArrayCenter;
#endif
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // GLOBAL PC1.2.1 0x00B43134 XB1.2.1 ? PC1.2 0x00B9EC74 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
    static NiPoint2 kGridArrayCenter;
#endif
    // GLOBAL PC1.2.1 0x00B4308C XB1.2.1 ? PC1.2 0x00B9EBCC PC1.1 0x00B69034 PC1.0 0x00B4F37C XB1.0 ?. Name src: OR PDB
    static float fSpecularLODStartFade;
    // GLOBAL PC1.2.1 0x00B43090 XB1.2.1 ? PC1.2 0x00B9EBD0 PC1.1 0x00B69038 PC1.0 0x00B4F380 XB1.0 ?. Name src: OR PDB
    static float fSpecularLODEnd;
    // GLOBAL PC1.2.1 0x00B43077 XB1.2.1 ? PC1.2 0x00B9EBB7 PC1.1 0x00B69054 PC1.0 0x00B4F39C XB1.0 ?. Name src: OR PDB
    static bool bDisplayLODLand;
    // GLOBAL PC1.2.1 0x00B4307C XB1.2.1 ? PC1.2 0x00B9EBBC PC1.1 0x00B69024 PC1.0 0x00B4F36C XB1.0 ?. Name src: FNV PDB
    static float fLightLODStartFade;
    // GLOBAL PC1.2.1 0x00B43080 XB1.2.1 ? PC1.2 0x00B9EBC0 PC1.1 0x00B69028 PC1.0 0x00B4F370 XB1.0 ?. Name src: FNV PDB
    static float fLightLODEnd;
    // GLOBAL PC1.2.1 0x00B43084 XB1.2.1 ? PC1.2 0x00B9EBC4 PC1.1 0x00B6902C PC1.0 0x00B4F374 XB1.0 ?. Name src: FNV PDB
    static float fShadowLODStartFade;
    // GLOBAL PC1.2.1 0x00B43088 XB1.2.1 ? PC1.2 0x00B9EBC8 PC1.1 0x00B69030 PC1.0 0x00B4F378 XB1.0 ?. Name src: FNV PDB
    static float fShadowLODEnd;
    // GLOBAL PC1.2.1 0x00B43094 XB1.2.1 ? PC1.2 0x00B9EBD4 PC1.1 0x00B6903C PC1.0 0x00B4F384 XB1.0 ?. Name src: FNV PDB
    static float fEnvMapLODStartFade;
    // GLOBAL PC1.2.1 0x00B43098 XB1.2.1 ? PC1.2 0x00B9EBD8 PC1.1 0x00B69040 PC1.0 0x00B4F388 XB1.0 ?. Name src: FNV PDB
    static float fEnvMapLODEnd;
    // GLOBAL PC1.2.1 0x00B4309C XB1.2.1 ? PC1.2 0x00B9EBDC PC1.1 0x00B69044 PC1.0 0x00B4F38C XB1.0 ?. Name src: FNV PDB
    static float fEyeEnvMapLODStartFade;
    // GLOBAL PC1.2.1 0x00B430A0 XB1.2.1 ? PC1.2 0x00B9EBE0 PC1.1 0x00B69048 PC1.0 0x00B4F390 XB1.0 ?. Name src: FNV PDB
    static float fEyeEnvMapLODEnd;
    // GLOBAL PC1.2.1 0x00B42F32 XB1.2.1 ? PC1.2 0x00B9EA72 PC1.1 0x00B68EDE PC1.0 0x00B4F226 XB1.0 ?. Name src: FNV PDB
    static bool bAllow20ShaderHair;
    // GLOBAL PC1.2.1 0x00B42EA6 XB1.2.1 ? PC1.2 0x00B9E9E6 PC1.1 0x00B68E65 PC1.0 0x00B4F1AD XB1.0 ?. Name src: FNV PDB
    static bool bReportBadTangentSpace;
    // GLOBAL PC1.2.1 0x00B43073 XB1.2.1 0x82A876ED PC1.2 0x00B9EBB3 PC1.1 0x00B69020 PC1.0 0x00B4F368 XB1.0 ?. Name src: FNV PDB
    static bool bBlurShader;
    // GLOBAL PC1.2.1 0x00B430AC XB1.2.1 ? PC1.2 0x00B9EBEC PC1.1 0x00B69055 PC1.0 0x00B4F39D XB1.0 ?. Name src: FNV PDB
    static UInt8 bCreateNewShaderPackage;
    // GLOBAL PC1.2.1 0x00B430B0 XB1.2.1 ? PC1.2 0x00B9EBF0 PC1.1 0x00B69058 PC1.0 0x00B4F3A0 XB1.0 ?. Name src: FNV PDB
    static UInt32 iShadowFilter;
    // GLOBAL PC1.2.1 0x00B42F3E XB1.2.1 0x82A8740F PC1.2 0x00B9EA7E PC1.1 0x00B68EF1 PC1.0 0x00B4F239 XB1.0 ?. Name src: OR PDB
    static bool bImageSpaceEffects;
    // GLOBAL PC1.2.1 0x00B2C680 XB1.2.1 ? PC1.2 0x00B27510 PC1.1 0x00AE75A0 PC1.0 0x00AD1F88 XB1.0 ?. Name src: FNV PDB
    static float fShadowFadeTime;
    // GLOBAL PC1.2.1 0x00B2C674 XB1.2.1 ? PC1.2 0x00B27504 PC1.1 0x00AE7594 PC1.0 0x00AD1F7C XB1.0 ?. Name src: OR PDB
    static UInt32 iMaxLandTextures;
    // GLOBAL PC1.2.1 0x00B2C67C XB1.2.1 ? PC1.2 0x00B2750C PC1.1 0x00AE759C PC1.0 0x00AD1F84 XB1.0 ?. Name src: FNV PDB
    static UInt16 usShadowMapResolution;
    // GLOBAL PC1.2.1 0x00B430AD XB1.2.1 ? PC1.2 0x00B9EBED PC1.1 0x00B69056 PC1.0 0x00B4F39E XB1.0 ?. Name src: OR PDB
    static bool bDynamicWindowReflections;
    // GLOBAL PC1.2.1 0x00B42E84 XB1.2.1 ? PC1.2 0x00B9E9C4 PC1.1 0x00B68E20 PC1.0 0x00B4F168 XB1.0 ?. Name src: FNV PDB
    static bool bUseRefractionShader;
    // Name & args src: FNV PDB. GLOBAL PC1.2.1 0x00B43075 XB1.2.1 ? PC1.2 0x00B9EBB5 PC1.1 0x00B69022 PC1.0 0x00B4F36A XB1.0 ?
    static bool bSLIMode;
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B8530 XB1.2.1 0x826CD528 PC1.2 0x007C70A0 PC1.1 0x00852D50 PC1.0 0x00850B60 XB1.0 ?.
    static void Free(bool abFinal);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B7710 XB1.2.1 0x826CC4F0 PC1.2 0x007C6210 PC1.1 0x00851ED0 PC1.0 0x0084FCF0 XB1.0 ?.
    static BSShaderPPLightingProperty::TangentSpaceData* CreateTangentSpaceSimple(NiGeometry* apGeom);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007BA0F0 XB1.2.1 0x826CEE88 PC1.2 0x007C8CA0 PC1.1 0x00854540 PC1.0 0x00852260 XB1.0 ?.
    static void Initialize();
    // Render pass flags. Name + values src: OR PDB
    static const int BSS_AMBIENT = 1;
    static const int BSS_DIFFUSE = 2;
    static const int BSS_TEXTURE = 4;
    static const int BSS_SPECULAR = 8;
    static const int BSS_FULLMULTIPASSLIGHTING = 15;
    static const int BSS_SHADOW = 16;
    static const int BSS_SHADOW_PROJ = 32;
    static const int BSS_FULLMULTIPASSLIGHTING_PROJ = 47;
public:
    // GLOBAL PC1.2.1 0x00B430A4 XB1.2.1 0x82A87724 PC1.2 0x00B9EBE4 PC1.1 0x00B6904C PC1.0 0x00B4F394 XB1.0 ?. Name src: OR PDB
    static float fLODTreeMipMapLODBias;
    // GLOBAL PC1.2.1 0x00B430A8 XB1.2.1 0x82A87728 PC1.2 0x00B9EBE8 PC1.1 0x00B69050 PC1.0 0x00B4F398 XB1.0 ?. Name src: OR PDB
    static float fLocalTreeMipMapLODBias;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007B4160 XB1.2.1 0x826C8468 PC1.2 0x007C2C60 PC1.1 0x0084EC60 PC1.0 0x0084CA50 XB1.0 ?.
    static void GetModifiedTextureFilename(char* apOut, const char* apPath, const char* apSuffix);
public:
    // GLOBAL PC1.2.1 0x00B43071 XB1.2.1 0x82A50765 PC1.2 0x00B9EBB1 PC1.1 0x00B6901E PC1.0 0x00B4F366 XB1.0 ?. Name src: FNV PDB
    static bool bFPFiltering;
public:
    // GLOBAL PC1.2.1 0x00B43072 XB1.2.1 ? PC1.2 0x00B9EBB2 PC1.1 0x00B6901F PC1.0 0x00B4F367 XB1.0 ?. Name src: FNV PDB
    static bool bAnisoMinFiltering;
public:
    // GLOBAL PC1.2.1 0x00B42F3C XB1.2.1 ? PC1.2 0x00B9EA7C PC1.1 0x00B68EE8 PC1.0 0x00B4F230 XB1.0 ?. Name src: FNV PDB
    static bool bVisibleShadowVolumes;
public:
    // GLOBAL PC1.2.1 0x00B42EB0 XB1.2.1 0x82A873F4 PC1.2 0x00B9E9F0 PC1.1 0x00B68E50 PC1.0 0x00B4F198 XB1.0 ?. Name src: FNV PDB
    static ShadowSceneLight* pShadowMapLight;
public:
    // GLOBAL PC1.2.1 0x00B42F3D XB1.2.1 ? PC1.2 0x00B9EA7D PC1.1 0x00B68EF0 PC1.0 0x00B4F238 XB1.0 ?. Name src: FNV PDB
    static bool bPointLight;
public:
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B8440 XB1.2.1 0x826CD450 PC1.2 0x007C6F40 PC1.1 0x00852C50 PC1.0 0x00850A60 XB1.0 ?.
    static void RecursiveSetForcedDarkness(NiNode* apObj, float afForcedDarkness);
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B8990 XB1.2.1 0x826CDE18 PC1.2 0x007C7500 PC1.1 0x00853160 PC1.0 0x00850F70 XB1.0 ?.
    static void GenerateNormalizationCubeMap();
public:
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B4920 XB1.2.1 0x826C8868 PC1.2 0x007C3420 PC1.1 0x0084F410 PC1.0 0x0084D210 XB1.0 ?.
    static const char* GetPassName(UInt32 passNo);
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B7FC0 XB1.2.1 0x826CCF28 PC1.2 0x007C6AC0 PC1.1 0x008527E0 PC1.0 0x00850600 XB1.0 ?.
    static bool PrepareObjectRecurse(NiAVObject* apObject, SInt32 aiIndex, bool abFaceGenModel, bool abSkipPreCache, UInt32 auiValue);
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B7F00 XB1.2.1 0x826CCE18 PC1.2 0x007C6A00 PC1.1 0x00852730 PC1.0 0x00850550 XB1.0 ?.
    static void SetObjectTypeRecurse(NiAVObject* node, UInt32 arg);
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B8940 XB1.2.1 0x826CDD90 PC1.2 0x007C74B0 PC1.1 0x00853110 PC1.0 0x00850F20 XB1.0 ?.
    static bool PrepareObject(NiAVObject* apObject, UInt32 auiIndex, bool abFaceGenModel, bool abSkipPreCache);
};

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.2 calls it.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float BSShaderManager::GetTimer(bool abFrame, bool abGameTime)
{
    float result;
    if (BSShaderManager::pTimerFunction)
        result = BSShaderManager::pTimerFunction(abFrame);
    else
        result = 0.0f;
    return result;
}
#endif

// Names unknown.
class NiTexture;
class NiCamera;
class BSRenderedTexture;
extern NiPointer<NiTexture> g_spAttenuationZ;
extern NiPointer<NiTexture> g_spShaderFlatNormalTexture;
extern NiPointer<NiTexture> g_spCubeTargetB;
extern NiPointer<NiTexture> g_spShaderTerrainNoiseTexture;
extern NiPointer<NiTexture> g_spShaderNormalizationCubeMap;
extern NiPointer<NiTexture> g_spShaderGreyTexture;
extern NiPointer<NiTexture> g_spShaderBlackTexture;
extern NiPointer<NiTexture> g_spShaderReflectionMap;
extern NiPointer<NiTexture> g_spLighting30TargetD;
extern NiPointer<BSShaderAccumulator> g_spShaderAccumulator;
extern NiPointer<NiTexture> g_spCubeTargetA;
extern NiPointer<NiTexture> g_spCanopyShadowTexture;
extern NiPointer<NiTexture> g_spCanopyShadowMaskTexture;
extern NiPointer<NiTexture> g_spAttenuationXY;
extern NiPointer<NiTexture> g_spShaderEyeReflectionMap;
extern NiPointer<NiTexture> g_spHideSecretTexture;
extern NiPointer<NiTexture> g_spShaderWhiteTexture;
extern NiPointer<NiCamera> g_spShadowSceneCamera;
extern NiPointer<NiTexture> g_spLighting30TargetE;
extern NiPointer<BSRenderedTexture> g_spHDRLuminanceTexture;
extern NiPointer<BSRenderedTexture> g_spRefractionSource;
extern NiPointer<NiTexture> g_spCopyOverlayTexture;
extern NiPointer<NiTexture> g_spCopySourceTexture;

class ShaderBuffer;
// Stores a pointer in the table of shadow scene nodes.

// GLOBAL PC1.2.1 0x00B430B8 XB1.2.1 ? PC1.2 0x00B9EBF8 PC1.1 0x00B69060 PC1.0 0x00B4F3A8 XB1.0 ?. Name src: inferred
extern ShaderBuffer* g_pkInitTable;


class NiD3DDefaultShader;
class NiGeometry;
// Name src: inferred.
// FUNCTION PC1.2.1 0x007B8150 XB1.2.1 0x826CD170 PC1.2 0x007C6C50 PC1.1 0x00852960 PC1.0 0x00850780 XB1.0 ?.
NiD3DDefaultShader* GetDefaultShader(NiGeometry* apOwner);
// Name src: inferred.
// FUNCTION PC1.2.1 0x007B8400 XB1.2.1 0x826CB958 PC1.2 0x007C6F00 PC1.1 0x00852C10 PC1.0 0x00850A30 XB1.0 ?.
void RenderDebugShader();
// Name src: inferred.
// FUNCTION PC1.2.1 0x007B81A0 XB1.2.1 0x826CD1E0 PC1.2 0x007C6CA0 PC1.1 0x008529C0 PC1.0 0x008507E0 XB1.0 ?.
void ReloadAllShaders();

extern SInt32 g_iShaderMode;

extern bool g_bUseLocalMapShader;

extern UInt32 g_iDistantLODVertexUsed;

extern bool g_bSeparateAmbientLight;
extern bool g_bSeparateSpecularColor;
extern UInt8 g_cSceneGraph;

class BSTexturePalette;
extern class BSTexturePalette* g_pTexturePalette;

class NiColorA;
extern NiColorA g_kShadowLightFog;

#endif
