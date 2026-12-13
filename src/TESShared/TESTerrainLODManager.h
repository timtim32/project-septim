// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESTerrainLODManager.h).
#ifndef TESSHARED_TESTERRAINLODMANAGER_H
#define TESSHARED_TESTERRAINLODMANAGER_H

#include "BSShader/BSShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include <string.h>
#include "TESShared/BSSimpleList.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESTexture.h"
#include "TESShared/ExtraDataList.h"

// Type location src: OR PDB.
class TESTerrainLODManager
{
    friend UInt32 HandleOutOfMemory(void* apType, void* apSize, UInt32 auiPass, void* apReserved);
    friend class GridDistantArray;
    friend class TESObjectCELL;
    friend class TESTerrainLODQuadRoot;
    friend class TESWaterSystem;
    friend class TESWorldSpace;
#ifdef VIBLIVION
    friend class Main;   // grass density resizes the position buffers live
#endif
protected:
    // GLOBAL PC1.2.1 0x00B3608D XB1.2.1 ? PC1.2 0x00B3608D PC1.1 0x00AF393D PC1.0 0x00ADB5B5 XB1.0 ?. Name src: OR PDB
    static bool bGrassInitialized;
    // GLOBAL PC1.2.1 0x00B360A0 XB1.2.1 ? PC1.2 0x00B360A0 PC1.1 0x00AF3954 PC1.0 0x00ADB5CC XB1.0 ?. Name src: OR PDB
    static SInt32 iManagerCount;
    // GLOBAL PC1.2.1 0x00B3609C XB1.2.1 ? PC1.2 0x00B3609C PC1.1 0x00AF3950 PC1.0 0x00ADB5C8 XB1.0 ?. Name src: OR PDB
    static float* pLowcolors;
    // GLOBAL PC1.2.1 0x00B36098 XB1.2.1 ? PC1.2 0x00B36098 PC1.1 0x00AF394C PC1.0 0x00ADB5C4 XB1.0 ?. Name src: OR PDB
    static NiPoint3* pLowpositions;
    // GLOBAL PC1.2.1 0x00B36094 XB1.2.1 ? PC1.2 0x00B36094 PC1.1 0x00AF3944 PC1.0 0x00ADB5BC XB1.0 ?. Name src: OR PDB
    static NiNode* pGrassNode;
    // GLOBAL PC1.2.1 0x00B36090 XB1.2.1 ? PC1.2 0x00B36090 PC1.1 0x00AF3940 PC1.0 0x00ADB5B8 XB1.0 ?. Name src: OR PDB
    static float fGrassRadius;
    // GLOBAL PC1.2.1 0x00B09B40 XB1.2.1 ? PC1.2 0x00B09B40 PC1.1 0x00AF39E0 PC1.0 0x00ADB658 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iLODTextureTiling;
    // GLOBAL PC1.2.1 0x00B09B38 XB1.2.1 ? PC1.2 0x00B09B38 PC1.1 0x00AF3958 PC1.0 0x00ADB5D0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iLODTextureSizePow2;
private:
    // GLOBAL PC1.2.1 0x00B3608F XB1.2.1 ? PC1.2 0x00B3608F PC1.1 0x00AF3948 PC1.0 0x00ADB5C0 XB1.0 ?. Name src: OR PDB
    static bool bLODDisplayed;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiNode* GetGrassNode() { return pGrassNode; }
    // FUNCTION PC1.2.1 0x004EA450 XB1.2.1 0x8222BA40 PC1.2 0x004EA420 PC1.1 0x004E1540 PC1.0 0x004E1770 XB1.0 ?.
    TESTerrainLODManager();
    // FUNCTION PC1.2.1 0x004EC590 XB1.2.1 0x8222BB90 PC1.2 0x004EC560 PC1.1 0x004E2390 PC1.0 0x004E25C0 XB1.0 ?.
    ~TESTerrainLODManager();
    // Marks every loaded quad as pending with its world position.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EBC00 XB1.2.1 0x8222BC18 PC1.2 0x004EBBD0 PC1.1 0x004E21F0 PC1.0 0x004E2420 XB1.0 ?.
    SInt32 InitLODLand();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SInt32 GetKeyForLODCoord(SInt16 asX, SInt16 asY);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool AddLOD(TESTerrainLODQuadRoot* apSpace);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EB1A0 XB1.2.1 0x8222C148 PC1.2 0x004EB170 PC1.1 0x004E1720 PC1.0 0x004E1950 XB1.0 ?.
    void ScanForLOD();
    // Frees the map entries.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EBD00 XB1.2.1 0x8222C058 PC1.2 0x004EBCD0 PC1.1 0x004E22E0 PC1.0 0x004E2510 XB1.0 ?.
    void ClearTerrainLODMap();

private:
    // Shows or hides the LOD terrain.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EA080 XB1.2.1 0x8222BF78 PC1.2 0x004EA050 PC1.1 0x004DFE00 PC1.0 0x004E0020 XB1.0 ?.
    void DisplayLOD(bool abShow);
public:
    // Hides the LOD terrain.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EA570 XB1.2.1 ? PC1.2 0x004EA540 PC1.1 0x004E0A50 PC1.0 0x004E0C70 XB1.0 ?.
    void UnloadAllLOD();
    // Entry of a LOD block, created on demand.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EA580 XB1.2.1 0x8222C290 PC1.2 0x004EA550 PC1.1 0x004E0A60 PC1.0 0x004E0C80 XB1.0 ?.
    TESTerrainLODQuadRoot* GetLODObjectByLODCoord(SInt32 aiX, SInt32 aiY, bool abCreate);
    // LOD block holding a world point, x rounded down. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESTerrainLODQuadRoot* GetLODObjectContainingWorldPoint(const NiPoint3& arPoint, bool abCreate);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EA670 XB1.2.1 ? PC1.2 0x004EA640 PC1.1 - PC1.0 - XB1.0 ?.
    TESTerrainLODQuadRoot* GetLODObjectContainingWorldPointFloor(const NiPoint3& arPoint, bool abCreate);
    // Height and normal of the LOD terrain under a point.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EB370 XB1.2.1 0x8222E0F8 PC1.2 0x004EB340 PC1.1 0x004E18D0 PC1.0 0x004E1B00 XB1.0 ?.
    bool GetLODCoordInfo(const NiPoint3& arCoord, float& arOutHeight, NiPoint3& arOutNormal);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EB0E0 XB1.2.1 0x8222BE30 PC1.2 0x004EB0B0 PC1.1 0x004E1660 PC1.0 0x004E1890 XB1.0 ?.
    static void SetLandLODEnabled(bool abEnable);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EBDA0 XB1.2.1 0x8222C780 PC1.2 0x004EBD70 PC1.1 0x004E1950 PC1.0 0x004E1B80 XB1.0 ?.
    static void UpdateGrass(NiPoint3 apCameraPosition, NiPoint3 apCameraDirection, float afUpdateAngle);
    // Turns the LOD terrain on or off and reloads around the player.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EBAE0 XB1.2.1 ? PC1.2 0x004EBAB0 PC1.1 0x004E20B0 PC1.0 0x004E22E0 XB1.0 ?.
    static void SetLandLODEnableWithForceLoad(bool abEnable);
    // Creates the grass node and attaches it to the shadow scene.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EA750 XB1.2.1 0x8222C638 PC1.2 0x004EA720 PC1.1 0x004E0BD0 PC1.0 0x004E0E00 XB1.0 ?.
    static void InitGrass();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004EA6E0 XB1.2.1 0x8222C308 PC1.2 0x004EA6B0 PC1.1 0x004E0B60 PC1.0 0x004E0D90 XB1.0 ?.
    static void UpdateLODTerrain(NiPoint3 pCameraPosition, bool abLoadTime);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A9030 XB1.2.1 ? PC1.2 F0x004BC8B0 PC1.1 F0x0072F660 PC1.0 F0x0072F910 XB1.0 ?.
    static void UpdateLODTerrainManager(NiPoint3 pCameraPosition, TESTerrainLODManager* pManager, bool abLoadTime);

private:
    NiTPointerMap<int, TESTerrainLODQuadRoot*> LODmap; // 00. Name src: OR PDB
    class TESWorldSpace* pWorldSpace; // 10. Name src: OR PDB
    BSSimpleList<struct TLODVert*> pAlteredList; // 14. Name src: OR PDB
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EA8A0 XB1.2.1 0x8222D5A8 PC1.2 0x004EA870 PC1.1 0x004E0120 PC1.0 0x004E0340 XB1.0 ?.
    static void CreateGrass(SInt32 aiCellx, SInt32 aiCelly, SInt32 aiBlock, TESObjectLAND* apLand, long aiSeed, const NiPoint3& aCoord, NiNode* apGrassNode, NiPoint3 apPosition, TallGrassShaderProperty::GrassParam* apGrassParam, float* apfDensity, float fFadeRange, float fMaxRange, UInt16 iHeightLimit, TESGrass::GRASS_WATER_STATE iWaterState, float afCellWaterHeight, UInt8 aiMinSlope, UInt8 aiMaxSlope);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EB3F0 XB1.2.1 0x8222CF68 PC1.2 0x004EB3C0 PC1.1 0x004E0D00 PC1.0 0x004E0F30 XB1.0 ?.
    static void UpdateGrassForCell(TESObjectCELL* apCell, NiNode* apGrassNode, NiPoint3 apCameraPosition, NiPoint3 apCameraDirection, float fFadeRange, float fMaxRange, float afUpdateAngle);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class TESWorldSpace* GetWorldSpace() { return pWorldSpace; }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E9F40 XB1.2.1 ? PC1.2 0x004E9EA0 PC1.1 0x004DFD90 PC1.0 0x004DFFB0 XB1.0 ?.
    static bool IsLandLODEnabled();
};

extern bool bUpdateShaderGrass;

#endif // TESSHARED_TESTERRAINLODMANAGER_H
