// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESPathGrid.h).
#ifndef TESSHARED_TESPATHGRID_H
#define TESSHARED_TESPATHGRID_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/TESChildCell.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESLand.h"

// A PGRP point record: a point and its connection count (path grids and roads).
// Type location src: inferred.
// CLASS PT_DATA. Name src: OR PDB
struct PT_DATA
{
    NiPoint3 PointCoord;            // 00. Name src: OR PDB
    UInt8 iNumConnections;          // 0C. Name src: OR PDB
};

// The DATA subrecord of a PGRP record: the point count.
// Type location src: inferred.
// CLASS GRID_DATA. Name src: OR PDB
struct GRID_DATA
{
    UInt16 sNumPoints;              // 00. Name src: OR PDB
};

class TESFile;
class Actor;

class NiNode;
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
class NiCriticalSection;

class TESObjectCELL;

// CLASS TESPathGrid. Name src: EXE
// A connection from a grid point to a point in a neighbouring cell.
// Type location src: inferred.
// CLASS INTERGRID_CONNECTION. Name src: OR PDB
struct INTERGRID_CONNECTION
{
    UInt16 sPointIndex; // 00 index into the point array. Name src: OR PDB
    UInt16 pad02;       // 02. Name src: inferred
    NiPoint3 ConnectionCoord; // 04 position of the connected point. Name src: OR PDB
};

class NiProperty;

class TESPathGridPoint;
// Out of line in TESPathGrid.cpp.
template <>
NiTPointerMap<TESObjectREFR*, BSSimpleList<TESPathGridPoint*>*>::~NiTPointerMap();
template <>
NiTPointerMap<UInt32, BSSimpleList<TESPathGridPoint*>*>::~NiTPointerMap();

// Type location src: OR PDB.
class TESPathGrid : public TESForm, public TESChildCell
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E5320 XB1.2.1 0x82227D98 PC1.2 0x004E5170 PC1.1 0x004DB100 PC1.0 0x004DB340 XB1.0 ?.
    static UInt32 GetKeyForWorldCoord(const NiPoint3& apPos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt32 GetKeyForGridCoord(SInt32 aiX, SInt32 aiY);
protected:
    // GLOBAL PC1.2.1 0x00B35F84 XB1.2.1 0x82AF13E7 PC1.2 0x00B35F84 PC1.1 0x00AF37C4 PC1.0 0x00ADB544 XB1.0 ?. Name src: OR PDB
    static bool bDrawGrids;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E4940 XB1.2.1 0x82225780 PC1.2 0x004E4940 PC1.1 0x004DAA60 PC1.0 0x004DAC10 XB1.0 ?.
    virtual TESForm* CreateDuplicateForm(bool autoEditorID, NiTPointerMap<TESForm*, TESForm*>* cloneMap);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E4C20 XB1.2.1 0x82225478 PC1.2 0x004E4B70 PC1.1 0x004DA990 PC1.0 0x004DAB40 XB1.0 ?.
    virtual bool SavesBefore(TESForm* apForm);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x004E4D00 XB1.2.1 ? PC1.2 F0x004C0070 PC1.1 F0x004B6410 PC1.0 F0x004B6540 XB1.0 ?.
    virtual bool SavesBefore(FORM* apGroupFORM);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004BF110 XB1.2.1 ? PC1.2 F0x004E4970 PC1.1 F0x004DAA90 PC1.0 F0x004DAC40 XB1.0 ?.
    virtual void SetAltered(bool abVal);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x004E4D70 XB1.2.1 ? PC1.2 F0x004C00E0 PC1.1 F0x004DABC0 PC1.0 F0x004DAD70 XB1.0 ?.
    virtual bool BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004E4E00 XB1.2.1 ? PC1.2 F0x004E4C50 PC1.1 F0x004B6480 PC1.0 0x004DADF0 XB1.0 ?.
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    virtual TESObjectCELL* GetSaveParentCell() { return (TESObjectCELL*)pParentCell; }
    // FUNCTION PC1.2.1 0x004E6070 XB1.2.1 0x82225170 PC1.2 0x004E5EC0 PC1.1 0x004DD2F0 PC1.0 0x004DD510 XB1.0 ?.
    TESPathGrid();
    // Inline constructor used only to emit the vtable (EmitTESPathGridVtable).
    // FUNCTION PC1.2.1 0x004E7820 XB1.2.1 0x822252E0 PC1.2 0x004E7670 PC1.1 0x004DD6F0 PC1.0 0x004DD910 XB1.0 ?.
    virtual ~TESPathGrid();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E5170 XB1.2.1 0x82227AC0 PC1.2 0x004E4FC0 PC1.1 0x004DAF40 PC1.0 0x004DB180 XB1.0 ?.
    void EnableLinkedPoints(TESObjectREFR* apRef, bool abEnable);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E51F0 XB1.2.1 0x82227BB8 PC1.2 0x004E5040 PC1.1 0x004DAFB0 PC1.0 0x004DB1F0 XB1.0 ?.
    static void EnableLinkedPointsAll(TESObjectREFR* apRef, bool abEnable);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E7690 XB1.2.1 0x82226E00 PC1.2 0x004E74E0 PC1.1 0x004DD600 PC1.0 0x004DD820 XB1.0 ?.
    void UnLoadGrid();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E4980 XB1.2.1 ? PC1.2 0x004E49C0 PC1.1 0x004DAAE0 PC1.0 0x004DAC90 XB1.0 ?.
    static bool GetDrawGridsFlag();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E5550 XB1.2.1 ? PC1.2 0x004E53A0 PC1.1 0x004DB410 PC1.0 0x004DB650 XB1.0 ?.
    void ShowGrid();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E54D0 XB1.2.1 ? PC1.2 0x004E5320 PC1.1 0x004DB3A0 PC1.0 0x004DB5E0 XB1.0 ?.
    void HideGrid();
    // Reads the path grid from the save game.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E5CC0 XB1.2.1 0x82228E98 PC1.2 0x004E5B10 PC1.1 0x004DBB60 PC1.0 0x004DBD90 XB1.0 ?.
    void LoadGame();

    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E5F10 XB1.2.1 ? PC1.2 0x004E5D60 PC1.1 0x004DBDB0 PC1.0 0x004DBFE0 XB1.0 ?.
    void Revert();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E55A0 XB1.2.1 ? PC1.2 0x004E53F0 PC1.1 0x004DB460 PC1.0 0x004DB6A0 XB1.0 ?.
    void ClearAStarNodeData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E4970 XB1.2.1 ? PC1.2 0x004E49B0 PC1.1 0x004DAAD0 PC1.0 0x004DAC80 XB1.0 ?.
    UInt16 GetPointCount();
    // Writes the path grid to the save game.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E5B10 XB1.2.1 0x82228CE0 PC1.2 0x004E5960 PC1.1 0x004DB9B0 PC1.0 0x004DBBF0 XB1.0 ?.
    void SaveGame();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E5A40 XB1.2.1 0x82228BE0 PC1.2 0x004E5890 PC1.1 0x004DB8E0 PC1.0 0x004DBB20 XB1.0 ?.
    UInt16 GetSaveSize();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E74B0 XB1.2.1 0x82225428 PC1.2 0x004E7300 PC1.1 0x004DD420 PC1.0 0x004DD640 XB1.0 ?.
    virtual void ClearData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E4BD0 XB1.2.1 0x822253C8 PC1.2 0x004E4B20 PC1.1 0x004DAB80 PC1.0 0x004DAD30 XB1.0 ?.
    virtual void InitializeData();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E74E0 XB1.2.1 0x82226198 PC1.2 0x004E7330 PC1.1 0x004DD450 PC1.0 0x004DD670 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E7950 XB1.2.1 0x822257D8 PC1.2 0x004E77A0 PC1.1 0x004DD810 PC1.0 0x004DDA30 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E61C0 XB1.2.1 0x82225BE0 PC1.2 0x004E6010 PC1.1 0x004DBF90 PC1.0 0x004DC1B0 XB1.0 ?.
    virtual void Save();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E7610 XB1.2.1 0x82226CF8 PC1.2 0x004E7460 PC1.1 0x004DD580 PC1.0 0x004DD7A0 XB1.0 ?.
    bool LoadGrid();
    // Links the points to the neighbouring cells.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E6F30 XB1.2.1 0x82227468 PC1.2 0x004E6D80 PC1.1 0x004DCD20 PC1.0 0x004DCF40 XB1.0 ?.
    void LinkInterGridConnections();
    // Builds the debug geometry of the grid.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E71A0 XB1.2.1 0x82228140 PC1.2 0x004E6FF0 PC1.1 0x004DCFA0 PC1.0 0x004DD1C0 XB1.0 ?.
    void DrawGrid();
    // Sets the cell of the path grid. Shares its code with TESRegionPointList::SetDistanceInsideAtMax.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6D70 XB1.2.1 ? PC1.2 0x006A2B90 PC1.1 F0x0068B340 PC1.0 F0x0066ACA0 XB1.0 ?.
    void SetParentCell(TESObjectCELL* cell);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E65B0 XB1.2.1 0x82226358 PC1.2 0x004E6400 PC1.1 0x004DC3C0 PC1.0 0x004DC5E0 XB1.0 ?.
    bool LoadPointsAndConnections(TESFile* apFile);

    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004E5400 XB1.2.1 0x822284A0 PC1.2 0x004E5250 PC1.1 0x004DB2D0 PC1.0 0x004DB510 XB1.0 ?.
    void ClearGrid3D();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E6CA0 XB1.2.1 0x82226ED8 PC1.2 0x004E6AF0 PC1.1 0x004DCAC0 PC1.0 0x004DCCE0 XB1.0 ?.
    void ClearPointArray();
    // Index of a point in the point array, or -1.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004E4E90 XB1.2.1 ? PC1.2 0x004E4CE0 PC1.1 0x004DAC40 PC1.0 0x004DAE80 XB1.0 ?.
    SInt32 GetPointIndex(TESPathGridPoint* apPoint);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E4F70 XB1.2.1 0x82227080 PC1.2 0x004E4DC0 PC1.1 0x004DAD20 PC1.0 0x004DAF60 XB1.0 ?.
    bool HasInterGridConnection(TESPathGridPoint* apPoint, const NiPoint3& apPos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E4FE0 XB1.2.1 0x822271E0 PC1.2 0x004E4E30 PC1.1 0x004DAD90 PC1.0 0x004DAFD0 XB1.0 ?.
    void AddInterGridConnection(TESPathGridPoint* apPoint, const NiPoint3& apPos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E4F20 XB1.2.1 ? PC1.2 0x004E4D70 PC1.1 0x004DACD0 PC1.0 0x004DAF10 XB1.0 ?.
    void UnLinkInterGridConnections();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E5040 XB1.2.1 0x82227910 PC1.2 0x004E4E90 PC1.1 0x004DADF0 PC1.0 0x004DB030 XB1.0 ?.
    void ClearLinkedPointMap();
    // Index of a point in the point array, -1 when absent. Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 FindIndex(TESPathGridPoint* apPoint);
    // Closest reachable point to a search point.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E5730 XB1.2.1 0x822287E8 PC1.2 0x004E5580 PC1.1 0x004DB5D0 PC1.0 0x004DB810 XB1.0 ?.
    TESPathGridPoint* GetLowestCostPoint(TESPathGridPoint* apPoint, Actor* apActor, bool abOnlyReachable, BSSimpleList<TESPathGridPoint*>* apExcludePoints, bool* apFound);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E5A10 XB1.2.1 0x82228B68 PC1.2 0x004E5860 PC1.1 0x004DB8B0 PC1.0 0x004DBAF0 XB1.0 ?.
    TESPathGridPoint* GetRandomPoint();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E55E0 XB1.2.1 ? PC1.2 0x004E5430 PC1.1 0x004DB4A0 PC1.0 0x004DB6E0 XB1.0 ?.
    TESPathGridPoint* GetClosestInterGridConnection(const NiPoint3& arPos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E4ED0 XB1.2.1 0x82227C90 PC1.2 0x004E4D20 PC1.1 0x004DAC80 PC1.0 0x004DAEC0 XB1.0 ?.
    void ClearInterGridConnectionList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E5280 XB1.2.1 0x822273D0 PC1.2 0x004E50D0 PC1.1 0x004DB040 PC1.0 0x004DB280 XB1.0 ?.
    void ClearGridPointMap();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E5380 XB1.2.1 0x82234DF8 PC1.2 0x004E51D0 PC1.1 0x004DB160 PC1.0 0x004DB3A0 XB1.0 ?.
    void AddPointToGridPointMap(TESPathGridPoint* apPoint);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E50E0 XB1.2.1 0x822279E0 PC1.2 0x004E4F30 PC1.1 0x004DAEB0 PC1.0 0x004DB0F0 XB1.0 ?.
    void AddLinkedPoint(TESObjectREFR* apRef, TESPathGridPoint* apPoint);
    // Point of the grid map at a position (within 2 units).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESPathGridPoint*>* GetPointListForCoord(const NiPoint3& apCoord);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E6D60 XB1.2.1 ? PC1.2 0x004E6BB0 PC1.1 0x004DCB50 PC1.0 0x004DCD70 XB1.0 ?.
    TESPathGridPoint* GetPointFromCoord(const NiPoint3& arPointCoord);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsLoaded();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTArray<TESPathGridPoint*>* GetPointArray();

protected:
    NiPointer<NiNode> sp3Dnode;     // 1C debug geometry. Name src: OR PDB
    TESObjectCELL* pParentCell;                   // 20. Name src: OR PDB
    NiTArray<TESPathGridPoint*>* pPointArray; // 24 Name src: OR PDB. Name src: OR PDB
    BSSimpleList<INTERGRID_CONNECTION*> InterGridConnections; // 28 Name src: OR PDB. Name src: OR PDB
    UInt16 sNumPoints;              // 30 Name src: OR PDB. Name src: OR PDB
public:
    UInt16 pad32;                   // 32. Name src: inferred
protected:
    NiTPointerMap<TESObjectREFR*, BSSimpleList<TESPathGridPoint*>*> LinkedPoints; // 34 Name src: OR PDB. Name src: OR PDB
    NiTPointerMap<UInt32, BSSimpleList<TESPathGridPoint*>*> GridPointMap; // 44 Name src: OR PDB. Name src: OR PDB
    // GLOBAL PC1.2.1 0x00B35F88 XB1.2.1 0x82AF2198 PC1.2 0x00B35F88 PC1.1 0x00AF3804 PC1.0 0x00ADB584 XB1.0 ?. Name src: OR PDB
    static NiPointer<NiNode> spRootDrawNode;
public:
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // GLOBAL PC1.2.1 0x00B36000 XB1.2.1 ? PC1.2 0x00B36000 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
    static NiCriticalSection PointArrayCrit;
#endif
protected:
    // GLOBAL PC1.2.1 0x00B35F8C XB1.2.1 ? PC1.2 0x00B35F8C PC1.1 0x00AF37F0 PC1.0 0x00ADB570 XB1.0 ?. Name src: OR PDB
    static NiPointer<NiVertexColorProperty> spVCProperty;
    // GLOBAL PC1.2.1 0x00B35F80 XB1.2.1 ? PC1.2 0x00B35F80 PC1.1 0x00AF37C0 PC1.0 0x00ADB540 XB1.0 ?. Name src: OR PDB
    static UInt32 iGridCount;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E70B0 XB1.2.1 0x82228088 PC1.2 0x004E6F00 PC1.1 0x004DB1E0 PC1.0 0x004DB420 XB1.0 ?.
    static NiVertexColorProperty* GetVertexColorProperty();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004E7D10 XB1.2.1 0x82227E80 PC1.2 0x004E7B60 PC1.1 0x004DD650 PC1.0 0x004DD870 XB1.0 ?.
    static void ToggleDrawnGrids();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E76D0 XB1.2.1 0x82227F68 PC1.2 0x004E7520 PC1.1 0x004DCE60 PC1.0 0x004DD080 XB1.0 ?.
    static void SetDrawGridsFlag(bool abVal);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004E6DF0 XB1.2.1 ? PC1.2 0x004E6C40 PC1.1 0x004DCBE0 PC1.0 0x004DCE00 XB1.0 ?.
    static TESPathGridPoint* GetPointFromCoordWorld(const NiPoint3* aPointCoord, TESWorldSpace* apWorld, TESPathGrid** apOutParentGrid, TESPathGrid* apNotGrid);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTArray<TESPathGridPoint*>* TESPathGrid::GetPointArray()
{
    return pPointArray;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESPathGrid::IsLoaded()
{
    return pPointArray != 0;
}

#endif
