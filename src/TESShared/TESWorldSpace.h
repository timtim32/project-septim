// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESWorldSpace.h).
#ifndef TESSHARED_TESWORLDSPACE_H
#define TESSHARED_TESWORLDSPACE_H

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

// Worldspace (WRLD).
// Default water.
// GLOBAL PC1.2.1 0x00B360AC XB1.2.1 0x82AF1494 PC1.2 0x00B360AC PC1.1 0x00AF3A80 PC1.0 0x00ADB6A0 XB1.0 ?. Name src: OR PDB
extern TESWaterForm* pDefaultWater;

// Enum src: OR PDB
// Type location src: inferred.
enum DistantLODFlags
{
    DLOD_HAS_TREES = 1,
    DLOD_HAS_OBJECTS = 2,
    DLOD_HAS_LAND = 4,
};

class TESWaterForm;
// Map of the exterior cells of a worldspace, keyed by packed grid coordinates.
// A NiTPointerMap instantiation; only the members used so far are declared.
class TESObjectCELL;
class TESRoad;
class NiPoint3;

// NiTMapBase part of the cell map, with its own vtable.
// Cells of a worldspace keyed by packed grid coordinates.
typedef NiTPointerMap<int, TESObjectCELL*> TESWorldSpaceCellMap;

class TESObjectLAND;
// Embedded worldspace member at 0x38 with a reference-counted shared buffer.
// Type unknown.
class TESTerrainLODQuadRoot;
// Out of line in TESRoad.cpp (0x4EA3C0).
template <>
NiTPointerMap<int, TESTerrainLODQuadRoot*>::~NiTPointerMap();

// CLASS TESTerrainLODManager. Name src: EXE
class NiNode;
class TESTerrainLODManager;
class TESTerrainLODQuad;

class TESWorldSpace;
// Entry of the LOD map: the quad of one LOD block and its coordinates.
// Type location src: inferred.
// CLASS TESTerrainLODQuadRoot. Name src: OR PDB
class TESTerrainLODQuadRoot
{
    friend class TESObjectLAND;
    friend class TESTerrainLODManager;
public:
    // FUNCTION PC1.2.1 0x004EA3A0 XB1.2.1 ? PC1.2 0x004EA370 PC1.1 0x004E0960 PC1.0 0x004E0B80 XB1.0 ?.
    TESTerrainLODQuadRoot(TESTerrainLODManager* apManager);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E9F50 XB1.2.1 0x8222DDE0 PC1.2 0x004E9EB0 PC1.1 0x004DFDA0 PC1.0 0x004DFFC0 XB1.0 ?.
    void InitializeData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearData();
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~TESTerrainLODQuadRoot();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESWorldSpace* GetWorldSpace();
    // Height and normal of the quad under a point. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetLODCoordInfo(const NiPoint3& arCoord, float& arOutHeight, NiPoint3& arOutNormal);

private:
    TESTerrainLODQuad* pLODRoot;    // 00. Name src: OR PDB
    TESTerrainLODManager* pManager; // 04. Name src: OR PDB
    SInt16 sXcoord;                 // 08. Name src: OR PDB
    SInt16 sYcoord;                 // 0A. Name src: OR PDB
    UInt32 iFileOffset;                   // 0C. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESTerrainLODManager* GetManager() { return pManager; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetManager(TESTerrainLODManager* aManager) { pManager = aManager; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt16 GetXCoord() { return sXcoord; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetXCoord(SInt16 aXCoord);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt16 GetYCoord() { return sYcoord; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetYCoord(SInt16 aYCoord);
};

#include "TESShared/TESTerrainLODManager.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESWorldSpace* TESTerrainLODQuadRoot::GetWorldSpace() { return pManager ? pManager->pWorldSpace : 0; }

// Out of line in TESWorldSpace.cpp (0x4F0EF0).
template <>
NiTPointerMap<UInt32, BSSimpleList<TESObjectREFR*>*>::~NiTPointerMap();

// Type location src: inferred.
// CLASS TESGrassAreaParam. Name src: EXE
class TESGrassAreaParam
{
public:
    TallGrassShaderProperty::GrassParam kGrassParam;  // 00. Name src: OR PDB
    float pfDensity[9];                             // 20. Name src: OR PDB
};

// Out of line in TESWorldSpace.cpp (0x4F0E80).
template <>
NiTPointerMap<UInt32, bool>::~NiTPointerMap();

// MNAM subrecord: the world map's usable size and its corner cells.
// Type location src: FNV PDB.
// CLASS WORLD_MAP_DATA. Name src: OR PDB
struct WORLD_MAP_DATA
{
    UInt32 iUsableWidth;    // 00. Name src: OR PDB
    UInt32 iUsableHeight;   // 04. Name src: OR PDB
    SInt16 sNWCellX;        // 08. Name src: OR PDB
    SInt16 sNWCellY;        // 0A. Name src: OR PDB
    SInt16 sSECellX;        // 0C. Name src: OR PDB
    SInt16 sSECellY;        // 0E. Name src: OR PDB
};

// CLASS TESWorldSpace. Name src: EXE
class BSCriticalSection;
// Type location src: OR PDB.
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AssignPersistentRefsToCells();
protected:
    // GLOBAL PC1.2.1 0x00B36100 XB1.2.1 0x82AF2300 PC1.2 0x00B36100 PC1.1 0x00AF3C80 PC1.0 0x00ADB780 XB1.0 ?. Name src: OR PDB
    static BSCriticalSection PersistentDataCritSection;
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004F00C0 XB1.2.1 0x82234778 PC1.2 0x004F0130 PC1.1 0x004E52F0 PC1.0 0x004E55C0 XB1.0 ?.
    static bool IsFixedRef(TESObjectREFR* ref);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004EFE40 XB1.2.1 ? PC1.2 0x004EFEB0 PC1.1 0x004E52B0 PC1.0 0x004E5580 XB1.0 ?.
    static SInt32 GetKeyForWorldCoord(const NiPoint3& aCoord);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF1D0 XB1.2.1 ? PC1.2 0x004EF1B0 PC1.1 0x004E52A0 PC1.0 0x004E5570 XB1.0 ?.
    static SInt32 GetKeyForCellCoord(SInt16 asX, SInt16 asY);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void GetCellCoordForKey(UInt32 aiKey, SInt16& asOutX, SInt16& asOutY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F1990 XB1.2.1 0x822335F0 PC1.2 0x004F19F0 PC1.1 - PC1.0 - XB1.0 ?.
    void LoadDistant3DForCell(SInt32 aiX, SInt32 aiY, NiTPointerMap<TESBoundObject*, DISTANT_3D_DATA*>* apDataMap, GridDistant::LoadType aiWhatToLoad, class BSFile* apFile);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 form without the file.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004E7350 PC1.0 F0x004E7750 XB1.0 ?.
    void LoadDistant3DForCell(SInt32 aiX, SInt32 aiY, NiTPointerMap<TESBoundObject*, DISTANT_3D_DATA*>* apDataMap, GridDistant::LoadType aiWhatToLoad);
#endif
    // Toggles the subspace debug display.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF2A0 XB1.2.1 ? PC1.2 0x004EF270 PC1.1 0x004E5400 PC1.0 0x004E56D0 XB1.0 ?.
    void DrawSubSpaces();
    // Map texture, taken from the parent worldspace if there is one.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F1A60 XB1.2.1 ? PC1.2 0x004F1AC0 PC1.1 0x004E54C0 PC1.0 0x004E57D0 XB1.0 ?.
    const char* GetWorldMapTextureName();
    // Collects the persistent static references.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF270 XB1.2.1 ? PC1.2 0x004EF240 PC1.1 0x004E53D0 PC1.0 0x004E56A0 XB1.0 ?.
    void BuildTeleportDoorList(BSSimpleList<TESObjectREFR*>* apOutList);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF2B0 XB1.2.1 ? PC1.2 0x004EF280 PC1.1 0x004E5410 PC1.0 0x004E56E0 XB1.0 ?.
    static bool IsFormTypeWorldChild(UInt8 aeType);
    // Registers the subspaces of the persistent cell.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF290 XB1.2.1 ? PC1.2 0x004EF260 PC1.1 0x004E53F0 PC1.0 0x004E56C0 XB1.0 ?.
    void FillSubSpaceList();
    // Registers a subspace reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F1AC0 XB1.2.1 ? PC1.2 0x004F1B20 PC1.1 0x004E7B30 PC1.0 0x004E7F70 XB1.0 ?.
    void AddSubSpace(TESObjectREFR* apRef);
    // Records the file offset of the worldspace's child group.
    // Worldspace music type.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF0F0 XB1.2.1 ? PC1.2 0x004EF0D0 PC1.1 0x004E51C0 PC1.0 0x004E5480 XB1.0 ?.
    CELL_MUSIC_TYPE GetMusicType();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF030 XB1.2.1 0x82232FB0 PC1.2 0x004EF010 PC1.1 0x004E50A0 PC1.0 0x004E5340 XB1.0 ?.
    void AdjustCellOffsets(SInt32 aiDelta);
    // Shared with other +0x7C getters.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 F0x005F7A40 PC1.0 F0x005F7B30 XB1.0 ?.
    TESWorldSpace* GetParent();
    // Name src: OR PDB. Inline per the Xbox signed null test (cmpwi) in FindLandDataInFile.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESWorldSpace* GetParentWorld() { return pParentWorld; }
    // Tests a worldspace flag.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF2D0 XB1.2.1 ? PC1.2 0x004EF2A0 PC1.1 0x004E5430 PC1.0 0x004E5700 XB1.0 ?.
    bool GetDistantLODFlag(DistantLODFlags aiFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF7E0 XB1.2.1 0x822337B8 PC1.2 0x004EF840 PC1.1 0x004E54A0 PC1.0 0x004E57B0 XB1.0 ?.
    class TESTerrainLODManager* GetTerrainLODManager();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF150 XB1.2.1 ? PC1.2 0x004EF130 PC1.1 0x004E5230 PC1.0 0x004E5500 XB1.0 ?.
    bool GetOblivion();
    // DATA flag 0x01.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF130 XB1.2.1 ? PC1.2 0x004EF110 PC1.1 0x004E5210 PC1.0 0x004E54D0 XB1.0 ?.
    bool GetSmallWorld();
    // DATA flag 0x02.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF140 XB1.2.1 ? PC1.2 0x004EF120 PC1.1 0x004E5220 PC1.0 0x004E54E0 XB1.0 ?.
    bool CantTravelFrom();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F1E00 XB1.2.1 0x822313C8 PC1.2 0x004F1E60 PC1.1 0x004E7720 PC1.0 0x004E7B20 XB1.0 ?.
    virtual void InitializeData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF3B0 XB1.2.1 0x82231468 PC1.2 0x004EF410 PC1.1 0x004E5450 PC1.0 0x004E5760 XB1.0 ?.
    virtual const char* GetFormEditorID();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF3C0 XB1.2.1 0x82231480 PC1.2 0x004EF420 PC1.1 0x004E6B00 PC1.0 0x004E6F00 XB1.0 ?.
    virtual bool SetFormEditorID(const char* apEditorID);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F0D70 XB1.2.1 0x82235B40 PC1.2 0x004F0DE0 PC1.1 0x004E6890 PC1.0 0x004E6C90 XB1.0 ?.
    virtual bool IsFormTypeChild(UInt8 type);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF740 XB1.2.1 0x822330A8 PC1.2 0x004EF7A0 PC1.1 0x004E5160 PC1.0 0x004E5420 XB1.0 ?.
    virtual bool FindInFileFast(TESFile* apFile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004EEF70 XB1.2.1 0x822325C0 PC1.2 0x004EEF50 PC1.1 0x004E4DB0 PC1.0 0x004E5030 XB1.0 ?.
    virtual bool SavesBefore(FORM* apGroupFORM);

    // Removes a persistent reference from the world space.
    // Adds a persistent reference to the persistent cell.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F03A0 XB1.2.1 0x82234BD0 PC1.2 0x004F0410 PC1.1 0x004E5F80 PC1.0 0x004E6340 XB1.0 ?.
    void AddPersistentRef(TESObjectREFR* apRef);
    // Returns the persistent cell, creating it if needed.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF1F0 XB1.2.1 0x82234BD0 PC1.2 0x004EF1C0 PC1.1 0x004E5350 PC1.0 0x004E5620 XB1.0 ?.
    TESObjectCELL* CreatePersistentCell();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F0120 XB1.2.1 0x82234868 PC1.2 0x004F0190 PC1.1 0x004E5D20 PC1.0 0x004E60E0 XB1.0 ?.
    void AddToPersistentRefData(TESObjectREFR* apRef);
    // Adds the persistent references that belong to a cell.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004F03F0 XB1.2.1 0x82234C78 PC1.2 0x004F0460 PC1.1 0x004E5FD0 PC1.0 0x004E6390 XB1.0 ?.
    void AssignPersistentRefsToCell(TESObjectCELL* apCell);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F01F0 XB1.2.1 0x82234998 PC1.2 0x004F0260 PC1.1 0x004E5DF0 PC1.0 0x004E61B0 XB1.0 ?.
    void RemoveFromPersistentRefData(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F06A0 XB1.2.1 0x82235348 PC1.2 0x004F0710 PC1.1 0x004E6280 PC1.0 0x004E6680 XB1.0 ?.
    TESObjectCELL* GetCellByEditorID(const char* apEditorID);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F0620 XB1.2.1 0x822351E0 PC1.2 0x004F0690 PC1.1 0x004E6200 PC1.0 0x004E6600 XB1.0 ?.
    BSSimpleList<TESObjectREFR*>* BuildMapMarkerList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddMapMarkersToList(BSSimpleList<TESObjectREFR*>* apList);
    // Adds a reference to the world space.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F03D0 XB1.2.1 ? PC1.2 0x004F0440 PC1.1 0x004E5FB0 PC1.0 0x004E6370 XB1.0 ?.
    void RemovePersistentRef(TESObjectREFR* ref);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF170 XB1.2.1 ? PC1.2 0x004EF150 PC1.1 0x004E5250 PC1.0 0x004E5520 XB1.0 ?.
    void SetHasBorderRegion(bool arg);
    // DATA flag 0x10.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF190 XB1.2.1 ? PC1.2 0x004EF170 PC1.1 0x004E5270 PC1.0 0x004E5540 XB1.0 ?.
    bool GetNoLODWater();
    // DATA flag 0x08.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF160 XB1.2.1 ? PC1.2 0x004EF140 PC1.1 0x004E5240 PC1.0 0x004E5510 XB1.0 ?.
    bool GetHasBorderRegion();
    // Seeks the record of an exterior cell.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF520 XB1.2.1 0x82232C88 PC1.2 0x004EF580 PC1.1 0x004E4E70 PC1.0 0x004E5110 XB1.0 ?.
    bool FindCellInFile(TESFile* apFile, SInt32 aiX, SInt32 aiY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F18B0 XB1.2.1 0x822334A0 PC1.2 0x004F1910 PC1.1 0x004E7270 PC1.0 0x004E7670 XB1.0 ?.
    bool FindLandDataInFile(SInt32 aiX, SInt32 aiY, TESFile*& apOutFile, UInt32& aiOutOffset);
    // FUNCTION PC1.2.1 0x004F0FB0 XB1.2.1 0x82231268 PC1.2 0x004F1010 PC1.1 0x004E75E0 PC1.0 0x004E79E0 XB1.0 ?.
    virtual ~TESWorldSpace();
    // FUNCTION PC1.2.1 0x004F2A10 XB1.2.1 0x82231078 PC1.2 0x004F2A70 PC1.1 0x004E8120 PC1.0 0x004E8560 XB1.0 ?.
    TESWorldSpace();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F0600 XB1.2.1 0x82235150 PC1.2 0x004F0670 PC1.1 0x004E61E0 PC1.0 0x004E65E0 XB1.0 ?.
    TESObjectREFR* GetSubSpaceForPoint(const NiPoint3& apPos);
    // Ref list of the cell holding a point.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F05A0 XB1.2.1 ? PC1.2 0x004F0610 PC1.1 0x004E6180 PC1.0 0x004E6580 XB1.0 ?.
    BSSimpleList<TESObjectREFR*>* GetSubSpaceList(const NiPoint3& apPos);
    // Replaces the road, deleting the old one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF100 XB1.2.1 ? PC1.2 0x004EF0E0 PC1.1 0x004E51E0 PC1.0 0x004E54A0 XB1.0 ?.
    void SetRoad(TESRoad* apRoad);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004CA790 XB1.2.1 ? PC1.2 F0x00899AF0 PC1.1 0x004E51D0 PC1.0 0x004E5490 XB1.0 ?.
    TESRoad* GetRoad();
    // Whether a cell is listed in the DistantLOD .cmp file; true without one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F0DA0 XB1.2.1 ? PC1.2 0x004F0E10 PC1.1 0x004E68C0 PC1.0 0x004E6CC0 XB1.0 ?.
    bool GetCellHasLODObjects(SInt16 aiX, SInt16 aiY);
    // Whether any loaded cell of the worldspace reaches a cell with an Oblivion gate.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F2770 XB1.2.1 0x822355E8 PC1.2 0x004F27D0 PC1.1 0x004E7EC0 PC1.0 0x004E8300 XB1.0 ?.
    bool RunOblivionPurge();
    // Resets the Oblivion cells of the worldspace and the cells behind their load doors.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F2630 XB1.2.1 0x82235438 PC1.2 0x004F2690 PC1.1 0x004E7D70 PC1.0 0x004E81B0 XB1.0 ?.
    void ResetWorld();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F02B0 XB1.2.1 0x82234AE0 PC1.2 0x004F0320 PC1.1 0x004E5EB0 PC1.0 0x004E6270 XB1.0 ?.
    void ClearPersistentRefData();
    // Cell at grid coordinates, if loaded.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004EFE80 XB1.2.1 0x82234498 PC1.2 0x004EFEF0 PC1.1 0x004E5AD0 PC1.0 0x004E5E90 XB1.0 ?.
    TESObjectCELL* GetCellFromCellCoord(SInt32 aiX, SInt32 aiY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F0750 XB1.2.1 0x822356F8 PC1.2 0x004F07C0 PC1.1 0x004E6330 PC1.0 0x004E6730 XB1.0 ?.
    void EnumReferencesCloseToPoint(const NiPoint3& aPoint1, float afRadius1, const NiPoint3& aPoint2, float afRadius2,
        bool (*apfnEnumFunc)(TESObjectREFR*, intptr_t), intptr_t aiEnumData);
    // Loaded cell containing a position (x, y).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F1A80 XB1.2.1 0x82234428 PC1.2 0x004F1AE0 PC1.1 0x004E7430 PC1.0 0x004E7830 XB1.0 ?.
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& pos);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F1630 XB1.2.1 0x82233148 PC1.2 0x004F1690 PC1.1 0x004E7000 PC1.0 0x004E7400 XB1.0 ?.
    TESObjectCELL* LoadCell(SInt32 aiX, SInt32 aiY);
    // Frees the map at 60 and its lists.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F04D0 XB1.2.1 0x82235050 PC1.2 0x004F0540 PC1.1 0x004E60B0 PC1.0 0x004E64B0 XB1.0 ?.
    void FreeSubSpaceList();
    // Name src: OR PDB. Locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x004F0030 XB1.2.1 0x822346A0 PC1.2 0x004F00A0 PC1.1 0x004E5C90 PC1.0 0x004E6050 XB1.0 ?.
    void ClearCellMap();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F1100 XB1.2.1 0x822319E8 PC1.2 0x004F1160 PC1.1 0x004E6B20 PC1.0 0x004E6F20 XB1.0 ?.
    virtual void Save();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F1E70 XB1.2.1 0x822314B0 PC1.2 0x004F1ED0 PC1.1 0x004E7780 PC1.0 0x004E7B80 XB1.0 ?.
    virtual bool Load(TESFile* apFile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F1510 XB1.2.1 0x82232B00 PC1.2 0x004F1570 PC1.1 0x004E6F50 PC1.0 0x004E7350 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF3E0 XB1.2.1 0x822323E0 PC1.2 0x004EF440 PC1.1 0x004E4C90 PC1.0 0x004E4F10 XB1.0 ?.
    virtual bool SavesBefore(TESForm* form);
    // Climate of the root worldspace.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF7A0 XB1.2.1 0x82233750 PC1.2 0x004EF800 PC1.1 0x004E5460 PC1.0 0x004E5770 XB1.0 ?.
    TESClimate* GetClimate();
    // Water of the root worldspace, or the default water.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF7C0 XB1.2.1 0x82233780 PC1.2 0x004EF820 PC1.1 0x004E5480 PC1.0 0x004E5790 XB1.0 ?.
    TESWaterForm* GetWaterType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF1B0 XB1.2.1 ? PC1.2 0x004EF190 PC1.1 0x004E5280 PC1.0 0x004E5550 XB1.0 ?.
    WORLD_MAP_DATA* GetWorldMapData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004F13D0 XB1.2.1 0x82232968 PC1.2 0x004F1430 PC1.1 0x004E6E10 PC1.0 0x004E7210 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F1240 XB1.2.1 0x82232720 PC1.2 0x004F12A0 PC1.1 0x004E6C60 PC1.0 0x004E7060 XB1.0 ?.
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, NiTPointerMap<TESForm*, TESForm*>* apCopyMap);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F2270 XB1.2.1 0x82233818 PC1.2 0x004F22D0 PC1.1 0x004E8970 PC1.0 0x004E8E30 XB1.0 ?.
    virtual bool GetMapNameForLocation(BSStringT<char>& aMapName, NiPoint3 aWorldLoc); // 37
    // Fills grass descriptions for an area.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF800 XB1.2.1 0x82233CA0 PC1.2 0x004EF870 PC1.1 0x004E54E0 PC1.0 0x004E57F0 XB1.0 ?.
    virtual void GetGrassForLocation(NiPoint2 aMinWorldLoc, NiPoint2 aMaxWorldLoc, TESGrassAreaParam* apGrassParams, UInt32 aiNumGrassParams); // 38
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EFEF0 XB1.2.1 0x82234508 PC1.2 0x004EFF60 PC1.1 0x004E5B50 PC1.0 0x004E5F10 XB1.0 ?.
    bool AddCell(TESObjectCELL* apCell);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F2C10 XB1.2.1 0x82231C20 PC1.2 0x004F2C70 PC1.1 0x004E8320 PC1.0 0x004E8760 XB1.0 ?.
    virtual void InitItem();
    // Index of a cell in the offset table, -1 outside it.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004EEEF0 XB1.2.1 0x82231B78 PC1.2 0x004EEED0 PC1.1 0x004E4C10 PC1.0 0x004E4E90 XB1.0 ?.
    SInt32 GetIndexForCellCoord(SInt32 x, SInt32 y);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EFFC0 XB1.2.1 0x822345E8 PC1.2 0x004F0030 PC1.1 0x004E5C20 PC1.0 0x004E5FE0 XB1.0 ?.
    void ReleaseCell(TESObjectCELL* cell);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004F1840 XB1.2.1 0x822333B8 PC1.2 0x004F18A0 PC1.1 0x004E7200 PC1.0 0x004E7600 XB1.0 ?.
    void UnLoadCell(TESObjectCELL* apCell);
    // Folded with other single-member getters.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF1E0 XB1.2.1 ? PC1.2 F0x00643390 PC1.1 F0x00630A90 PC1.0 F0x00630CB0 XB1.0 ?.
    TESObjectCELL* GetPersistentCell();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F28B0 XB1.2.1 0x82235B88 PC1.2 0x004F2910 PC1.1 0x004E7FF0 PC1.0 0x004E8430 XB1.0 ?.
    void LoadWhichCellsHaveLODFromExternalFile();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCellHasLODObjects(SInt16 asX, SInt16 asY, bool abHasLODObjects);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSmallWorld(bool abVal);
    // Resets the data a child world can share with its parent.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearSharableData();

protected:
    TESWorldSpaceCellMap* pCellMap;  // 30. Name src: OR PDB
    TESObjectCELL* pPersistentCell;  // 34. Name src: OR PDB
    TESTerrainLODManager TerrainLODManager;       // 38. Name src: OR PDB
    TESRoad* pRoad;                 // 54. Name src: OR PDB
    TESClimate* pClimate;           // 58 CNAM. Name src: OR PDB
    union
    {
        UInt8 cFlags;                // 5C DATA. Name src: OR PDB
        struct
        {
            UInt8 bSmallWorld : 1; // GetSmallWorld. Name src: inferred
            UInt8 bCantTravelFrom : 1; // CantTravelFrom. Name src: inferred
            UInt8 bOblivion : 1; // GetOblivion. Name src: inferred
            UInt8 bHasBorderRegion : 1; // GetHasBorderRegion / SetHasBorderRegion. Name src: inferred
            UInt8 cFlagBits4 : 4;  // Name src: inferred
        };
    };
public:
    UInt8 pad5D[0x60 - 0x5D];       // 5D. Name src: inferred
protected:
    NiTPointerMap<UInt32, BSSimpleList<TESObjectREFR*>*>* pSubSpaceMap; // 60. Name src: OR PDB
    NiTPointerMap<UInt32, BSSimpleList<TESObjectREFR*>*> FixedPersistentRefMap; // 64. Name src: OR PDB
    BSSimpleList<TESObjectREFR*> MobilePersistentRefList;   // 74. Name src: OR PDB
    TESWorldSpace* pParentWorld;          // 7C WNAM. Name src: OR PDB
    TESWaterForm* pWorldWater;                 // 80 NAM2. Name src: OR PDB
    WORLD_MAP_DATA WorldMapData;           // 84 MNAM. Name src: OR PDB
    CELL_MUSIC_TYPE eMusicType;                   // 94 SNAM. Name src: OR PDB
    NiPoint2 MinimumCoords;               // 98 NAM0. Name src: OR PDB
    NiPoint2 MaximumCoords;               // A0 NAM9. Name src: OR PDB
    UInt32* pCellFileOffsets;             // A8 OFST. Name src: OR PDB
    NiPoint2 OffsetMinCoords;           // AC NAM0 of the master file. Name src: OR PDB
    NiPoint2 OffsetMaxCoords;           // B4 NAM9 of the master file. Name src: OR PDB
    UInt32 iFileOffset;                   // BC. Name src: OR PDB
    BSStringT<char> cEditorID;             // C0. Name src: OR PDB
    NiTPointerMap<UInt32, bool> CellsWithLODObjects; // C8 cells listed in the DistantLOD .cmp file. Name src: OR PDB
    bool bFoundLODObjectsFile;      // D8 .cmp file loaded. Name src: OR PDB
    SInt32 iDistantLODFlags;        // DC last value of the .cmp file. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsParentForm();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0051ED30 XB1.2.1 ? PC1.2 F0x004EEEC0 PC1.1 F0x004A6FE0 PC1.0 F0x004A7150 XB1.0 ?.
    virtual void ClearData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetMinimumXCoord() { return MinimumCoords.x; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetMinimumYCoord() { return MinimumCoords.y; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetMaximumXCoord() { return MaximumCoords.x; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetMaximumYCoord() { return MaximumCoords.y; }
};

// LOD block holding a world point (8192 units per LOD cell, x truncated towards minus infinity by the -1 - trick).
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESTerrainLODQuadRoot* TESTerrainLODManager::GetLODObjectContainingWorldPoint(const NiPoint3& arPoint, bool abCreate)
{
    // Scales by a float 1/131072.
    SInt32 iX = -1 - (SInt32)(arPoint.x * -7.62939453125e-06f);
    SInt32 iY = (SInt32)(arPoint.y * 7.62939453125e-06f);
    return GetLODObjectByLODCoord(iX, iY, abCreate);
}

extern float g_afTallGrassFogSource[4];

#endif
