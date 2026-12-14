// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESWater.h).
#ifndef TESSHARED_TESWATER_H
#define TESSHARED_TESWATER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"

class NiCamera;
class NiNode;
class BSRenderedTexture;
class BSImageSpaceRenderer;
class TESObjectCELL;
class TESWaterForm;
class TESGameSoundHandle;
class MobileObject;

// Ripple state of a reference wading in water.
// CLASS WadingWaterData. Name src: OR PDB
class NiAVObject;
// Type location src: FNV PDB.
class WadingWaterData
{
public:
    // FUNCTION PC1.2.1 0x00634860 XB1.2.1 ? PC1.2 0x00634720 PC1.1 0x0061B530 PC1.0 0x0061B780 XB1.0 ?.
    WadingWaterData() throw();
    // FUNCTION PC1.2.1 0x004993B0 XB1.2.1 0x821C6FA0 PC1.2 0x00499230 PC1.1 0x00492310 PC1.0 0x00492640 XB1.0 ?.
    ~WadingWaterData();

    class Actor* pActor;                    // 00. Name src: OR PDB
    NiAVObject* pWadingWaterGeometry;       // 04. Name src: OR PDB
    NiPointer<BSRenderedTexture> spSimHeightMap;  // 08. Name src: OR PDB
    NiPointer<BSRenderedTexture> spSimNormalMap;  // 0C. Name src: OR PDB
    bool bRemoveMe;                         // 10. Name src: OR PDB
    UInt8 pad11[3];                         // 11. Name src: inferred
    float fTimer;                           // 14. Name src: OR PDB
    float fBlendRadius;                     // 18. Name src: OR PDB
    NiPoint2 fLastDisplaceOffset;           // 1C. Name src: OR PDB
};

// Water rendering state owned by TES. Only the members used so far are declared.
// Type location src: OR PDB.
// CLASS TESWaterSystem. Name src: OR PDB
class TESWaterSystem
{
#ifdef VIBLIVION
public:
    // [Water] uDepthRange: the depth map's range in world units (the replaced water shaders' shore, Main::SetWaterStyle).
    static SInt32 GetDepthRange();
private:
#endif
    // GLOBAL PC1.2.1 0x00B070E8 XB1.2.1 ? PC1.2 0x00B070E8 PC1.1 0x00AF0990 PC1.0 0x00AD97D8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iDepthRange;
    // GLOBAL PC1.2.1 0x00B070E0 XB1.2.1 ? PC1.2 0x00B070E0 PC1.1 0x00AF093C PC1.0 0x00AD9784 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iNumDepthGrids;
    // GLOBAL PC1.2.1 0x00B070D8 XB1.2.1 ? PC1.2 0x00B070D8 PC1.1 0x00AF09B8 PC1.0 0x00AD9800 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fNearWaterOutdoorTol;
    // GLOBAL PC1.2.1 0x00B070D0 XB1.2.1 ? PC1.2 0x00B070D0 PC1.1 0x00AF09C0 PC1.0 0x00AD9808 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fNearWaterIndoorTol;
    // GLOBAL PC1.2.1 0x00B070C8 XB1.2.1 ? PC1.2 0x00B070C8 PC1.1 0x00AF0A48 PC1.0 0x00AD9890 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fNearWaterUnderVolMult;
    // GLOBAL PC1.2.1 0x00B070C0 XB1.2.1 ? PC1.2 0x00B070C0 PC1.1 0x00AF0A0C PC1.0 0x00AD9854 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fNearWaterUnderFreq;
    // GLOBAL PC1.2.1 0x00B070B8 XB1.2.1 ? PC1.2 0x00B070B8 PC1.1 0x00AF0A34 PC1.0 0x00AD987C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iNearWaterPoints;
    // GLOBAL PC1.2.1 0x00B070B0 XB1.2.1 ? PC1.2 0x00B070B0 PC1.1 0x00AF09D4 PC1.0 0x00AD981C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iNearWaterRadius;
    // GLOBAL PC1.2.1 0x00B070A8 XB1.2.1 ? PC1.2 0x00B070A8 PC1.1 0x00AF0944 PC1.0 0x00AD978C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iAnimFPS;
public:
    // GLOBAL PC1.2.1 0x00B3522C XB1.2.1 ? PC1.2 0x00B3522C PC1.1 0x00AF0938 PC1.0 0x00AD9780 XB1.0 ?. Name src: OR PDB
    static bool bForceActiveWaterTypeUpdate;
    // GLOBAL PC1.2.1 0x00B3522B XB1.2.1 ? PC1.2 0x00B3522B PC1.1 0x00AF0937 PC1.0 0x00AD977F XB1.0 ?. Name src: OR PDB
    static bool bForceWaterSettings;
    // GLOBAL PC1.2.1 0x00B3522A XB1.2.1 ? PC1.2 0x00B3522A PC1.1 0x00AF0936 PC1.0 0x00AD977E XB1.0 ?. Name src: OR PDB
    static bool bDisplayWaterSoundPlacement;
private:
    // GLOBAL PC1.2.1 0x00B35224 XB1.2.1 ? PC1.2 0x00B35224 PC1.1 0x00AF0930 PC1.0 0x00AD9778 XB1.0 ?. Name src: OR PDB
    static TESObjectCELL* pLastWaterCell;
    // GLOBAL PC1.2.1 0x00B3521C XB1.2.1 ? PC1.2 0x00B3521C PC1.1 0x00AF092C PC1.0 0x00AD9774 XB1.0 ?. Name src: OR PDB
    static bool bUnderWater;
    // GLOBAL PC1.2.1 0x00B35228 XB1.2.1 ? PC1.2 0x00B35228 PC1.1 0x00AF0934 PC1.0 0x00AD977C XB1.0 ?. Name src: OR PDB
    static bool bSkipNextUpdate;
public:
    // GLOBAL PC1.2.1 0x00B07050 XB1.2.1 ? PC1.2 0x00B07050 PC1.1 0x00AF09A8 PC1.0 0x00AD97F0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseWaterShader;
    // GLOBAL PC1.2.1 0x00B07060 XB1.2.1 ? PC1.2 0x00B07060 PC1.1 0x00AF0A04 PC1.0 0x00AD984C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseWaterReflections;
    // GLOBAL PC1.2.1 0x00B07070 XB1.2.1 ? PC1.2 0x00B07070 PC1.1 0x00AF0950 PC1.0 0x00AD9798 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseWaterReflectionsTrees;
    // GLOBAL PC1.2.1 0x00B07078 XB1.2.1 ? PC1.2 0x00B07078 PC1.1 0x00AF09E0 PC1.0 0x00AD9828 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseWaterReflectionsStatics;
    // GLOBAL PC1.2.1 0x00B07080 XB1.2.1 ? PC1.2 0x00B07080 PC1.1 0x00AF09CC PC1.0 0x00AD9814 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseWaterReflectionsMisc;
    // GLOBAL PC1.2.1 0x00B07068 XB1.2.1 ? PC1.2 0x00B07068 PC1.1 0x00AF09F8 PC1.0 0x00AD9840 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseWaterReflectionsActors;
    // GLOBAL PC1.2.1 0x00B07098 XB1.2.1 ? PC1.2 0x00B07098 PC1.1 0x00AF0978 PC1.0 0x00AD97C0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseWaterLOD;
    // GLOBAL PC1.2.1 0x00B07058 XB1.2.1 ? PC1.2 0x00B07058 PC1.1 0x00AF0964 PC1.0 0x00AD97AC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseWaterHiRes;
    // GLOBAL PC1.2.1 0x00B07090 XB1.2.1 ? PC1.2 0x00B07090 PC1.1 0x00AF09A0 PC1.0 0x00AD97E8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseWaterDisplacements;
    // GLOBAL PC1.2.1 0x00B070A0 XB1.2.1 ? PC1.2 0x00B070A0 PC1.1 0x00AF0A14 PC1.0 0x00AD985C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseWaterDepth;
    // GLOBAL PC1.2.1 0x00B3521D XB1.2.1 0x82AF0465 PC1.2 0x00B3521D PC1.1 0x00AF0924 PC1.0 0x00AD976C XB1.0 ?. Name src: OR PDB
    static bool bUpdateCell;
private:
    // GLOBAL PC1.2.1 0x00B0703C XB1.2.1 ? PC1.2 0x00B0703C PC1.1 0x00AC87A4 PC1.0 0x00AB31A4 XB1.0 ?. Name src: OR PDB
    static bool bWaterEnabled;
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00498F40 XB1.2.1 ? PC1.2 0x00498E00 PC1.1 0x00492130 PC1.0 0x00492440 XB1.0 ?.
    void UpdateLastWaterHeight();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00498F30 XB1.2.1 ? PC1.2 0x00498DF0 PC1.1 0x00492120 PC1.0 0x00492430 XB1.0 ?.
    bool EnableWaterSystem();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0049A8B0 XB1.2.1 0x821C9318 PC1.2 0x0049A730 PC1.1 0x004942D0 PC1.0 0x004943D0 XB1.0 ?.
    bool DisableWaterSystem(bool bFreeMemory);
    // Hides the water root.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00499E20 XB1.2.1 ? PC1.2 0x00499CA0 PC1.1 0x00492A70 PC1.0 0x00492DB0 XB1.0 ?.
    void DisableLODWater();
    // Centers the water root on the current cell and updates it.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00499E40 XB1.2.1 0x821C99D0 PC1.2 0x00499CC0 PC1.1 0x00492A90 PC1.0 0x00492DD0 XB1.0 ?.
    static void UpdateLODWater();
    // Creates the four LOD water planes around the world.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049E280 XB1.2.1 0x821C9740 PC1.2 0x0049E100 PC1.1 0x004969D0 PC1.0 0x00496AD0 XB1.0 ?.
    void CreateWadingWaterGeometry();
    // Builds the triangle data of a subdivided water plane.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0049D2A0 XB1.2.1 0x821CAA48 PC1.2 0x0049D120 PC1.1 0x00495EF0 PC1.0 0x00495FF0 XB1.0 ?.
    class NiTriShapeData* CreateQuadData(float afMeshSizeWidth, float afMeshSizeHeight, UInt32 textureSize, UInt32 tile, bool bNormals, bool bColors);
    // Wraps triangle data in a new shape.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00498F70 XB1.2.1 0x821CA9E0 PC1.2 0x00498E30 PC1.1 0x00492160 PC1.0 0x00492470 XB1.0 ?.
    class NiTriShape* CreateQuadShape(class NiTriShapeData* data);
    // Updates the water surfaces of the loaded grid.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049A200 XB1.2.1 0x821C8130 PC1.2 0x0049A080 PC1.1 0x00492410 PC1.0 0x00492740 XB1.0 ?.
    void UpdateWaterDepth();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007AA860 XB1.2.1 ? PC1.2 F0x008D43B0 PC1.1 F0x004340B0 PC1.0 F0x006D28B0 XB1.0 ?.
    void UpdateWaterSystem(NiCamera* apCamera, NiNode* apScene);
    // Renders the water reflection texture.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0049BEF0 XB1.2.1 0x821CB8E0 PC1.2 0x0049BD70 PC1.1 0x00493390 PC1.0 0x004936D0 XB1.0 ?.
    void RenderWaterGroupStencil(NiCamera* apCamera, NiNode* apScene);
    // Updates the near water sound.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049AD00 XB1.2.1 0x821C9E70 PC1.2 0x0049AB80 PC1.1 0x004947C0 PC1.0 0x004948C0 XB1.0 ?.
    void UpdateWaterSounds();
    // Updates the water displacement render targets.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0049D7B0 XB1.2.1 0x821CC338 PC1.2 0x0049D630 PC1.1 0x00495440 PC1.0 0x00495540 XB1.0 ?.
    void UpdateWaterDisplacementSimulation(UInt32 auiArg);
    // Sets the water shader constants, blending towards a new water.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00499570 XB1.2.1 0x821C8A60 PC1.2 0x004993F0 PC1.1 0x00491A20 PC1.0 0x00491D30 XB1.0 ?.
    void UpdateWaterShaderProperties(class TESWaterForm* apNew, float afBlend, bool abForce);
    // FUNCTION PC1.2.1 0x0049CD10 XB1.2.1 0x821C7068 PC1.2 0x0049CB90 PC1.1 0x004959C0 PC1.0 0x00495AC0 XB1.0 ?.
    TESWaterSystem();
    // FUNCTION PC1.2.1 0x0049CFB0 XB1.2.1 0x821C7368 PC1.2 0x0049CE30 PC1.1 0x00495C60 PC1.0 0x00495D60 XB1.0 ?.
    ~TESWaterSystem();

private:
    NiPointer<NiCamera> spCamera;                           // 00. Name src: OR PDB
    NiPointer<BSRenderedTexture> spReflectionTexture;       // 04. Name src: OR PDB
    NiPointer<BSRenderedTexture> spWaterHeightMapTexture;   // 08. Name src: OR PDB
    NiPointer<BSRenderedTexture> spWaterHeightMapTextureFiltered; // 0C. Name src: OR PDB
    NiPointer<BSRenderedTexture> spWaterNormalMapTexture;   // 10. Name src: OR PDB
    NiPointer<BSRenderedTexture> spRainHeightMapTexture;    // 14. Name src: OR PDB
    float fBlendTimer;                                      // 18. Name src: OR PDB
    BSImageSpaceRenderer* WaterHeightMapRenderer;           // 1C. Name src: OR PDB
    TESWaterForm* pActiveWaterType;                         // 20. Name src: OR PDB
    TESWaterForm* pBlendToWaterType;                        // 24. Name src: OR PDB
    bool bUpdateWaterBlend;                                 // 28. Name src: OR PDB
    bool bForceWaterShaderUpdate;                           // 29. Name src: OR PDB
public:
    UInt8 pad2A[2];                                         // 2A. Name src: inferred
private:
    float fWaterTypeBlendAmount;                            // 2C. Name src: OR PDB
private:
    NiTPointerList<WadingWaterData*> WadingWaterList;       // 30. Name src: OR PDB
private:
    TESGameSoundHandle* pWaterSound;                        // 40. Name src: OR PDB
    float fLastWaterHeight;                                 // 44. Name src: OR PDB
    NiPointer<BSRenderedTexture> spDepthMapTexture;         // 48. Name src: OR PDB

    static NiPointer<NiNode> spLODWaterRoot;
private:
    // GLOBAL PC1.2.1 0x00B35230 XB1.2.1 ? PC1.2 0x00B35230 PC1.1 0x00AF0998 PC1.0 0x00AD97E0 XB1.0 ?. Name src: OR PDB
    static NiPointer<NiNode> spWaterRoot;
public:
    // Empties and releases the water root node. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049B6C0 XB1.2.1 ? PC1.2 0x0049B540 PC1.1 0x00495130 PC1.0 0x00495230 XB1.0 ?.
    static void ClearWaterRoot();
private:
    // GLOBAL PC1.2.1 0x00B35220 XB1.2.1 ? PC1.2 0x00B35220 PC1.1 0x00AF0928 PC1.0 0x00AD9770 XB1.0 ?. Name src: OR PDB
    static TESWaterForm* pCurrentWaterType;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004994C0 XB1.2.1 0x821C8978 PC1.2 0x00499340 PC1.1 0x00491990 PC1.0 0x00491CA0 XB1.0 ?.
    static TESWaterForm* GetActiveWaterType();
private:
    // Whether the water root is shown.
    // GLOBAL PC1.2.1 0x00B35229 XB1.2.1 ? PC1.2 0x00B35229 PC1.1 0x00AF0935 PC1.0 0x00AD977D XB1.0 ?. Name src: OR PDB
    static bool bLODWaterEnabled;

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049A140 XB1.2.1 ? PC1.2 0x00499FC0 PC1.1 0x00492E40 PC1.0 0x00493180 XB1.0 ?.
    static NiNode* GetWaterRoot();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00499EF0 XB1.2.1 ? PC1.2 0x00499D70 PC1.1 0x00492B40 PC1.0 0x00492E80 XB1.0 ?.
    void ToggleWaterResolution();
    // Creates the wake geometry node.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0049E750 XB1.2.1 0x821CB1C8 PC1.2 0x0049E5D0 PC1.1 0x00496D10 PC1.0 0x00496E10 XB1.0 ?.
    NiAVObject* CreateWadingWaterQuad(void* apSource, float afScale);
private:
    // Takes a render target and clears it to gray.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049CB40 XB1.2.1 0x821CCFF0 PC1.2 0x0049C9C0 PC1.1 0x00494080 PC1.0 0x00494160 XB1.0 ?.
    BSRenderedTexture* InitializeGreyTexture();
public:
    // Sets up the render targets and geometry of a wake.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049E7F0 XB1.2.1 ? PC1.2 0x0049E670 PC1.1 0x00496DC0 PC1.0 0x00496EC0 XB1.0 ?.
    void InitializeWadingWater(WadingWaterData* apData);
    // Adds a wake to the wading water list.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00634890 XB1.2.1 ? PC1.2 0x00634750 PC1.1 0x0062AD70 PC1.0 0x0062AFA0 XB1.0 ?.
    void AddWadingWater(WadingWaterData* apData);
    // Moves, fades and renders the displacement of a wake.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049B930 XB1.2.1 0x821CB2C8 PC1.2 0x0049B7B0 PC1.1 0x00492E50 PC1.0 0x00493190 XB1.0 ?.
    void UpdateWadingWaterGeometry(WadingWaterData* apData, bool abRender);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetWaterEnabled() { return bWaterEnabled; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiNode* GetWaterLODRoot();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static TESObjectCELL* GetLastWaterCell();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetLastWaterCell(TESObjectCELL* apCell);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SkipNextUpdate();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetPlayerUnderwater();

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 NumWadingWater();
};

class TESObjectCELL;
class NiTexture;
class NiFlipController;
class NiTexturingProperty;
class NiAlphaProperty;

// Water plane of the active cell. Only the members used so far are declared.
// Type location src: OR PDB.
// CLASS TESWater. Name src: OR PDB
class TESWater
{
	friend class TESWaterSystem;
public:

    // GLOBAL PC1.2.1 0x00B07088 XB1.2.1 ? PC1.2 0x00B07088 PC1.1 0x00AF0984 PC1.0 0x00AD97CC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iSurfaceFrameCount;
    // GLOBAL PC1.2.1 0x00B07048 XB1.2.1 ? PC1.2 0x00B07048 PC1.1 0x00AF09B0 PC1.0 0x00AD97F8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fTileTextureDivisor;
    // GLOBAL PC1.2.1 0x00B07040 XB1.2.1 ? PC1.2 0x00B07040 PC1.1 0x00AF0A3C PC1.0 0x00AD9884 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fSurfaceTileSize;
    // FUNCTION PC1.2.1 0x0049D140 XB1.2.1 ? PC1.2 0x0049CFC0 PC1.1 0x00494660 PC1.0 0x00494760 XB1.0 ?.
    TESWater();
    // FUNCTION PC1.2.1 0x0049E500 XB1.2.1 0x8215AB50 PC1.2 0x0049E380 PC1.1 0x00495DF0 PC1.0 0x00495EF0 XB1.0 ?.
    ~TESWater();
protected:
    // Sizes the plane grid and creates the water root node.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0049DD00 XB1.2.1 0x821CCA20 PC1.2 0x0049DB80 PC1.1 0x00496490 PC1.0 0x00496590 XB1.0 ?.
    void CreateWaterGeometry(NiNode* pParentNode, float fMeshSize);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0049E610 XB1.2.1 0x821CA858 PC1.2 0x0049E490 PC1.1 0x00496BF0 PC1.0 0x00496CF0 XB1.0 ?.
    void Initialize(float meshSize, char* apName);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0049B710 XB1.2.1 0x821CAFC8 PC1.2 0x0049B590 PC1.1 0x00495180 PC1.0 0x00495280 XB1.0 ?.
    void CreateWaterNode(char* apName);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetParent(NiNode* apParent);
    // Moves the water plane to a cell and updates its visibility. Name src: inferred
    // Advances the flip (animated texture) controller unless the water shader draws it.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049A100 XB1.2.1 0x821CA7D0 PC1.2 0x00499F80 PC1.1 0x00492E00 PC1.0 0x00493140 XB1.0 ?.
    void Update(NiCamera* apCamera, NiNode* apRoot, bool abForce);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0049A000 XB1.2.1 0x821C9CA0 PC1.2 0x00499E80 PC1.1 0x00492CF0 PC1.0 0x00493030 XB1.0 ?.
    void UpdateFromCell(TESObjectCELL* apCell);
    // Moves the water root to a grid cell, or to the current interior cell.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0049B5F0 XB1.2.1 0x821CA698 PC1.2 0x0049B470 PC1.1 0x00495060 PC1.0 0x00495160 XB1.0 ?.
    void Move(SInt32 cellX, SInt32 cellY);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049CA50 XB1.2.1 0x821CC960 PC1.2 0x0049C8D0 PC1.1 0x00493F90 PC1.0 0x00494070 XB1.0 ?.
    void DeleteWaterGeometry();
public:
    // Releases everything the water built once it is shown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049D1A0 XB1.2.1 0x821C9BB0 PC1.2 0x0049D020 PC1.1 0x004946C0 PC1.0 0x004947C0 XB1.0 ?.
    void Unload();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0049AC60 XB1.2.1 0x821C9AF0 PC1.2 0x0049AAE0 PC1.1 0x00492C40 PC1.0 0x00492F80 XB1.0 ?.
    void Load();

    // Marks the water as absent and culls its root. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00499FF0 XB1.2.1 ? PC1.2 0x00499E70 PC1.1 0x00492CE0 PC1.0 0x00493020 XB1.0 ?.
    void Hide();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Show();

protected:
    bool bOn;                 // 00. Name src: OR PDB
public:
    UInt8 pad01[3];                 // 01. Name src: inferred
protected:
    NiPointer<NiNode> spWaterNode;  // 04. Name src: OR PDB
    NiPointer<NiAVObject>* spaWaterGeometry; // 08 uiGridSize*uiGridSize planes. Name src: OR PDB
    char* pSurfaceTextureName;                   // 0C. Name src: OR PDB
    NiPointer<NiTexture> spSurfaceTexture; // 10. Name src: OR PDB
    TESObjectCELL* pWaterCell;           // 14. Name src: OR PDB
    UInt32 iSurfaceTileCount;              // 18. Name src: OR PDB
    NiPointer<NiFlipController> spFlipControl; // 1C. Name src: OR PDB
    NiPointer<NiTexturingProperty> spWaterTexture; // 20. Name src: OR PDB
    NiPointer<NiAlphaProperty> spWaterAlphaProp; // 24. Name src: OR PDB
    float fAnimStart;                   // 28. Name src: OR PDB
    float fAnimEnd;                   // 2C. Name src: OR PDB
    float fAnimTime;                   // 30. Name src: OR PDB
    bool bLoaded;                    // 34. Name src: OR PDB
public:
    UInt8 pad35[3];                 // 35. Name src: inferred
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESWater::SetParent(NiNode* apParent)
{
    apParent->AttachChild(spWaterNode, true);
}

#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"

// Culling process used when rendering water reflections; filters out object
// types that are switched off for reflections and anything behind the plane.
// Type location src: inferred.
// CLASS TESWaterCullingProcess. Name src: EXE
class TESWaterCullingProcess : public NiCullingProcess
{
public:
    // FUNCTION PC1.2.1 0x004990A0 XB1.2.1 ? PC1.2 0x00498F60 PC1.1 0x004917C0 PC1.0 0x00491AE0 XB1.0 ?.
    TESWaterCullingProcess(NiVisibleArray* visibleSet);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0049CBF0 XB1.2.1 0x821CD178 PC1.2 0x0049CA70 PC1.1 0x00494140 PC1.0 0x00494220 XB1.0 ?.
    virtual void Process(NiAVObject* object);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A2FC0 XB1.2.1 ? PC1.2 F0x009008D0 PC1.1 F0x0068B350 PC1.0 F0x00668AE0 XB1.0 ?.
    virtual void SetCamera(NiCamera* camera);

    NiPlane WaterPlane;              // 90. Name src: OR PDB
};

#endif
