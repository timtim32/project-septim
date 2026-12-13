// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Tes.h).
#ifndef GAME_TES_H
#define GAME_TES_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/GridCell.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESObjectCELL.h"
#include "Types.h"
#include "TESShared/IOManager.h"
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
class NiTexture;
#endif
#include "BSHavok/bhkCharacterListener.h"
// Enum src: OR PDB
// Type location src: inferred.
enum MODEL_COUNT_TYPE
{
    MODEL_COUNT_PRELOAD = 0,
    MODEL_COUNT_NO_GRID_CELL = 1,
};

class GridCellArray;

class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
template <class T> class BSStringT;
class NiPoint3;
class NiAVObject;
class NiCloningProcess;
class BSCloningProcess;
class NiPoint3;
class Sky;
class bhkPickData;
class NiPick;
class NiNode;

// The game world manager. Only the members used so far are declared.
// CLASS TES. Name src: EXE
class NiSourceTexture;

class NiColorA;
// Type location src: OR PDB.
class TES
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend UInt32 HandleOutOfMemory(void* apType, void* apSize, UInt32 auiPass, void* apReserved);
    friend void DetachLoadedCellTrees(bool abNearOnly, float afNear, float afFar);
    friend class TESObjectLAND;
    friend class InterfaceManager;
    friend class TESObjectREFR;
    friend class ExteriorCellLoader;
    friend class ExteriorCellLoaderTask;
    friend class LoadingMenu;
    friend class Main;
    friend class PlayerCharacter;
    friend class TESDataHandler;
    friend class TESWaterSystem;
    friend class TESObjectCELL;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetUpdateGridString() { bUpdateGridString = true; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetCollisionDisableFlag(bool a) { bCollisionDisable = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool QCollisionDisableFlag() { return bCollisionDisable; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool DoTintMipMaps() { return bTintMipMaps.uValue.b; }
    class ParticleObjectCache;

    // GLOBAL PC1.2.1 0x00B05254 XB1.2.1 ? PC1.2 0x00B05254 PC1.1 0x00AED42C PC1.0 0x00AD73D4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iOMPThreads;
    // GLOBAL PC1.2.1 0x00B0524C XB1.2.1 ? PC1.2 0x00B0524C PC1.1 0x00AED458 PC1.0 0x00AD7400 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iOMPLevel;
protected:
    // GLOBAL PC1.2.1 0x00B33A34 XB1.2.1 ? PC1.2 0x00B33A34 PC1.1 0x00AED364 PC1.0 0x00AD730C XB1.0 ?. Name src: OR PDB
    static bool bCollisionDisable;
    // GLOBAL PC1.2.1 0x00B05244 XB1.2.1 ? PC1.2 0x00B05244 PC1.1 0x00AED424 PC1.0 0x00AD73CC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bTintMipMaps;
    // GLOBAL PC1.2.1 0x00B0525C XB1.2.1 ? PC1.2 0x00B0525C PC1.1 0x00AED3CC PC1.0 0x00AD7374 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bSelectivePurgeUnusedOnFastTravel;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043FD20 XB1.2.1 ? PC1.2 0x0043FFC0 PC1.1 0x0043AA80 PC1.0 0x0043AAA0 XB1.0 ?.
    UInt32 GetExteriorBufferSize();
    // Starts or stops testing all cells.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00445DF0 XB1.2.1 0x8215F1B0 PC1.2 0x00446090 PC1.1 0x00440AE0 PC1.0 0x00440B70 XB1.0 ?.
    void TestAllCells(SInt32 aiControl, TESFile* apFile);
    // Runs the per frame animations of the current cell or of the exterior grid.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00440400 XB1.2.1 ? PC1.2 0x004406A0 PC1.1 0x0043B030 PC1.0 0x0043B050 XB1.0 ?.
    void RunAnimations();
    // Drops a cell from the exterior buffer, shifting the others down.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004400A0 XB1.2.1 0x8215EC10 PC1.2 0x00440340 PC1.1 0x0043ADE0 PC1.0 0x0043AE00 XB1.0 ?.
    void RemoveCellFromExteriorBuffer(TESObjectCELL* apCell, bool abUnload);
    // Drops every buffered exterior cell of a worldspace.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004426F0 XB1.2.1 ? PC1.2 0x00442990 PC1.1 0x0043C560 PC1.0 0x0043C570 XB1.0 ?.
    void ClearCellsForWorld(TESWorldSpace* apWorld);
    // Drops a cell from the interior buffer, shifting the others down.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00440120 XB1.2.1 0x8215ED58 PC1.2 0x004403C0 PC1.1 0x0043AE60 PC1.0 0x0043AE80 XB1.0 ?.
    void RemoveCellFromInteriorBuffer(TESObjectCELL* apCell);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004447F0 XB1.2.1 ? PC1.2 0x00444A90 PC1.1 0x0043ED30 PC1.0 0x0043ED40 XB1.0 ?.
    void ToggleCollision();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00444740 XB1.2.1 0x8224B458 PC1.2 0x004449E0 PC1.1 0x0043EC90 PC1.0 0x0043ECA0 XB1.0 ?.
    void SaveWorld(const char* apFileName);
    // Map name at a position of a world space (the current one by default). The only vtable slot.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0043F280 XB1.2.1 0x821618C0 PC1.2 0x0043F520 PC1.1 0x0043B240 PC1.0 0x0043B260 XB1.0 ?.
    virtual bool GetMapNameForLocation(BSStringT<char>& apOut, NiPoint3 akPos, TESWorldSpace* apWorld);
    // Removes a texture from the palette when only the given number of extra users hold it.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00440420 XB1.2.1 0x8215FAD0 PC1.2 0x004406C0 PC1.1 0x0043C800 PC1.0 0x0043C810 XB1.0 ?.
    bool RemoveTextureImage(const char* apfilename, UInt32 aiOtherRefs);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00440530 XB1.2.1 0x8215FE10 PC1.2 0x004407D0 PC1.1 0x0043B070 PC1.0 0x0043B090 XB1.0 ?.
    void ShowLandBorders(bool abShow);
    // Shows or culls one cell node type.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00442A30 XB1.2.1 0x8215FEF8 PC1.2 0x00442CD0 PC1.1 0x0043C8D0 PC1.0 0x0043C8E0 XB1.0 ?.
    void ShowCellNode(SInt32 aiNode, bool abShow, bool abActiveCellsOnly);
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum PICKWORLD_NODE
    {
        PICKWORLD_ACTORS = 1,
        PICKWORLD_MARKERS = 2,
        PICKWORLD_LAND = 4,
        PICKWORLD_STATIC = 8,
        PICKWORLD_ACTIVE = 16,
        PICKWORLD_ALL = 31,
    };
    // Called after a save is loaded.
    // Whether a position is in the loaded area.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043F840 XB1.2.1 0x8215AF70 PC1.2 0x0043FAE0 PC1.1 0x0043A740 PC1.0 0x0043A760 XB1.0 ?.
    bool IsCoordInLoadedArea(const NiPoint3& apPos);
    // Returns whether a cell is one of the loaded exterior/interior cells.
    // Resets the loaded cells.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00443300 XB1.2.1 0x821623F8 PC1.2 0x004435A0 PC1.1 0x0043DC90 PC1.0 0x0043DCA0 XB1.0 ?.
    void Revert();
    // Names unknown.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00440F20 XB1.2.1 0x82161C08 PC1.2 0x004411C0 PC1.1 - PC1.0 - XB1.0 ?.
    void ClearDeadCountList();
    // Adds to the kill count of a base form.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00440FA0 XB1.2.1 0x82161C90 PC1.2 0x00441240 PC1.1 0x0043D720 PC1.0 0x0043D730 XB1.0 ?.
    void AddDeadCount(TESActorBase* apObject, SInt16 ascount);
protected:
    // Reads the kill counts from a save game.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004425D0 XB1.2.1 0x8215D628 PC1.2 0x00442870 PC1.1 0x0043C460 PC1.0 0x0043C480 XB1.0 ?.
    void DetachGridCells();
public:
    // Unloads the loaded cells and frees the world managers and the data handler.
    // FUNCTION PC1.2.1 0x004466F0 XB1.2.1 0x8215A628 PC1.2 0x00446990 PC1.1 0x00441600 PC1.0 0x00441690 XB1.0 ?.
    ~TES();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00441970 XB1.2.1 0x8215A108 PC1.2 0x00441C10 PC1.1 0x0043F600 PC1.0 0x0043F670 XB1.0 ?.
    TES(char* apPathname, NiNode* apRoot, NiNode* apLandRoot, Sky* apSky);
protected:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0043FE30 XB1.2.1 0x8215E8E0 PC1.2 0x004400D0 PC1.1 0x0043AB80 PC1.0 0x0043ABA0 XB1.0 ?.
    UInt32 FreeInteriorBuffer(bool abKeepCurrent);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004406A0 XB1.2.1 0x82160720 PC1.2 0x00440940 PC1.1 0x0043CF50 PC1.0 0x0043CF60 XB1.0 ?.
    bool GetLandNormal(const NiPoint3& aCoord, NiPoint3& aNormal, NiPoint3& aFaceNormal);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004407A0 XB1.2.1 0x821608B8 PC1.2 0x00440A40 PC1.1 0x0043D050 PC1.0 0x0043D060 XB1.0 ?.
    bool GetLandColor(const NiPoint3& acoord, NiColorA& acolor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00440970 XB1.2.1 0x82160C30 PC1.2 0x00440C10 PC1.1 0x0043D220 PC1.0 0x0043D230 XB1.0 ?.
    class TESLandTexture* GetLandTexture(const NiPoint3& aCoord);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0043F8C0 XB1.2.1 0x8215B010 PC1.2 0x0043FB60 PC1.1 0x0043A7C0 PC1.0 0x0043A7E0 XB1.0 ?.
    bool IsCellLoaded(TESObjectCELL* apCell, bool abArg);
    // Whether a reference may get its 3D now.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00441E90 XB1.2.1 0x8215BC58 PC1.2 0x00442130 PC1.1 0x0043BCC0 PC1.0 0x0043BCE0 XB1.0 ?.
    int CanAttach3D(TESObjectREFR* apRef);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0043FBA0 XB1.2.1 0x8215BB88 PC1.2 0x0043FE40 PC1.1 0x0043BC40 PC1.0 0x0043BC60 XB1.0 ?.
    static void __stdcall CleanTemp3D(TESObjectREFR* apRef);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0043F240 XB1.2.1 ? PC1.2 0x0043F4E0 PC1.1 0x0043AA50 PC1.0 0x0043AA70 XB1.0 ?.
    void PreCloneMove(TESObjectREFR* apRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043F270 XB1.2.1 ? PC1.2 0x0043F510 PC1.1 0x0043B230 PC1.0 0x0043B250 XB1.0 ?.
    TESWorldSpace* GetWorldSpace();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043F720 XB1.2.1 ? PC1.2 0x0043F9C0 PC1.1 0x0043A6A0 PC1.0 0x0043A6C0 XB1.0 ?.
    void GetLoadedAreaRect(struct tagRECT& aOutRect, float afOffsetInside);
    // Moves a position across the loaded exterior grid.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043F7C0 XB1.2.1 0x8215AEB0 PC1.2 0x0043FA60 PC1.1 0x0043BB50 PC1.0 0x0043BB70 XB1.0 ?.
    TESObjectCELL* LineIntersectsLoadedCells(const NiPoint3& aStartPt, const NiPoint3& aEndPt, NiPoint3& aOutputIntersectPt, float afOffsetInside);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00441EF0 XB1.2.1 0x8215BD08 PC1.2 0x00442190 PC1.1 0x0043BD20 PC1.0 0x0043BD40 XB1.0 ?.
    void AttachModel(TESObjectREFR* apRef, TESObjectCELL* apCell, NiAVObject* apObject, bool abMoved);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00440C80 XB1.2.1 0x82161928 PC1.2 0x00440F20 PC1.1 0x0043B290 PC1.0 0x0043B2B0 XB1.0 ?.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    IO_TASK_PRIORITY GetCellPriority(TESObjectCELL* cell, class NiPoint3* apPos);
#else
    // 1.2 change: cell priorities became IO task priorities; before, they were raw queue priorities.
    UInt8 GetCellPriority(TESObjectCELL* cell, class NiPoint3* apPos);
#endif
    // Shows a debug object for a time.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00440E60 XB1.2.1 0x82161B48 PC1.2 0x00441100 PC1.1 0x0043B3A0 PC1.0 0x0043B3C0 XB1.0 ?.
    void AddTempDebugObject(NiAVObject* apObject, float afTime);
    // Land height below a position of the loaded grid.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00440590 XB1.2.1 0x82160598 PC1.2 0x00440830 PC1.1 0x0043CE40 PC1.0 0x0043CE50 XB1.0 ?.
    bool GetLandHeight(const NiPoint3& apPos, float& apZ);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00440AC0 XB1.2.1 0x82160DF8 PC1.2 0x00440D60 PC1.1 0x0043D360 PC1.0 0x0043D370 XB1.0 ?.
    MATERIAL_TYPE GetLandMaterialType(const NiPoint3& arPoint);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00440AF0 XB1.2.1 0x82161120 PC1.2 0x00440D90 PC1.1 0x0043B0A0 PC1.0 0x0043B0C0 XB1.0 ?.
    bool ShowLoadingMenu(bool abShow, bool abForceBar, TESForm* apForceRefPos);
    // Loads a texture file.
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00442890 XB1.2.1 0x8215FB68 PC1.2 0x00442B30 PC1.1 0x0043EB20 PC1.0 0x0043EB30 XB1.0 ?.
    NiPointer<NiSourceTexture> CreateTextureImage(const char* apfilename, bool abNoFileOK, bool abArchiveOnly);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    GridCellArray* GetGridCellA() { return pGridCellA; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    GridCell* GetGridCell(SInt32 aiX, SInt32 aiY) { return pGridCellA->Get(aiX, aiY); }

protected:
    class GridDistantArray* pGridDistantA; // 04. Name src: OR PDB
    GridCellArray* pGridCellA;      // 08. Name src: OR PDB
    class NiNode* pObjRoot;         // 0C. Name src: OR PDB
    class NiNode* pObjLandRoot;     // 10. Name src: OR PDB
    class NiNode* pTempNodeManager; // 14 BSTempNodeManager. Name src: OR PDB
    class NiDirectionalLight* pObjLight; // 18. Name src: OR PDB
    class NiFogProperty* pObjFog;      // 1C. Name src: OR PDB
    SInt32 iCurrentGridX;                   // 20. Name src: OR PDB
    SInt32 iCurrentGridY;                   // 24. Name src: OR PDB
    SInt32 iCurrentQueuedX;                   // 28. Name src: OR PDB
    SInt32 iCurrentQueuedY;                   // 2C. Name src: OR PDB
    TESObjectCELL* pLastTestCell;           // 30. Name src: OR PDB
    TESObjectCELL* pInteriorCell;           // 34 current interior cell. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectCELL* GetInterior() { return pInteriorCell; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDirectionalLight* GetLight() { return pObjLight; }
protected:
    TESObjectCELL** pInteriorBuffer; // 38 uInterior Cell Buffer entries. Name src: OR PDB
    TESObjectCELL** pExteriorBuffer; // 3C uExterior Cell Buffer entries. Name src: OR PDB

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043FD40 XB1.2.1 ? PC1.2 0x0043FFE0 PC1.1 0x0043AAA0 PC1.0 0x0043AAC0 XB1.0 ?.
    bool IsInteriorBuffered(TESObjectCELL* apCell);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0043FEA0 XB1.2.1 ? PC1.2 0x00440140 PC1.1 0x0043ABF0 PC1.0 0x0043AC10 XB1.0 ?.
    bool IsExteriorBuffered(TESObjectCELL* apCell);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline bool IsBuffered(TESObjectCELL* apCell);
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESObjectCELL*>* GetLastLoadedExteriors() { return &listLastLoadedExteriors; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class TESWaterSystem* GetWaterSystem() { return pWaterSystem; }
    friend int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd);
    friend class Script;
    friend class TESObjectCELL;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00404F20 XB1.2.1 ? PC1.2 0x00404F50 PC1.1 0x00404770 PC1.0 0x00404760 XB1.0 ?.
    bool CellTestRunning();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004418A0 XB1.2.1 ? PC1.2 0x00441B40 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearBedChairList();
protected:
    UInt32 iTempInteriorBufferSize; // 40. Name src: OR PDB
    UInt32 iTempExteriorBufferSize; // 44. Name src: OR PDB
    SInt32 iSaveGridX;                   // 48. Name src: OR PDB
    SInt32 iSaveGridY;                   // 4C. Name src: OR PDB
    bool bCollisionBoxes;                    // 50. Name src: OR PDB
    bool bRunningCellTests;                     // 51. Name src: OR PDB
    bool bRunningCellTests2;                     // 52. Name src: OR PDB
    bool bShowLANDborders;                    // 53. Name src: OR PDB
    class TESWaterSystem* pWaterSystem;    // 54. Name src: OR PDB
    class TESWater* pInteriorWater;         // 58. Name src: OR PDB
    Sky* pSky;                       // 5C. Name src: OR PDB
    UInt32 iTotalToLoad;            // 60. Name src: OR PDB
    UInt32 iLoaded;                 // 64. Name src: OR PDB
    bool bDisablePercentageUpdate;  // 68. Name src: OR PDB
    bool bUpdateGridString;                    // 69. Name src: OR PDB
public:
    UInt8 pad6A[2];                 // 6A. Name src: inferred
protected:
    float fCell_delta_x;                    // 6C distance left to the grid edge in x. Name src: OR PDB
    float fCell_delta_y;                    // 70 distance left to the grid edge in y. Name src: OR PDB
    TESWorldSpace* pWorldSpace;           // 74. Name src: OR PDB
    BSSimpleList<TESObjectCELL*> listLastLoadedExteriors;      // 78. Name src: OR PDB
    BSSimpleList<TESObjectREFR*> ListofBedsAndChairs; // 80. Name src: OR PDB
    BSSimpleList<TESObjectREFR*>* pRunScriptOnceRefList; // 88 run-script-once references. Name src: OR PDB
    BSSimpleList<struct DeadCountObject*> DeadCount; // 8C. Name src: OR PDB
    NiPointer<NiSourceTexture> BloodDecalPreload1; // 94 blood decal textures. Name src: OR PDB
    NiPointer<NiSourceTexture> BloodDecalPreload2; // 98. Name src: OR PDB
    NiPointer<NiSourceTexture> BloodDecalPreload3; // 9C. Name src: OR PDB
    BSSimpleList<ParticleObjectCache*> TempParticlesCache; // A0. Name src: OR PDB
    bool bFadeWhenLoading;                    // A8. Name src: OR PDB
    bool bAllowUnusedPurge;                    // A9. Name src: OR PDB
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 only.
    NiTPointerMap<NiTexture*, NiPointer<NiTexture> >* pTextureMap; // AC. Name src: inferred
    class NiCriticalSection* pTextureMapLock; // B0 guards pTextureMap. Name src: inferred
#endif
public:
    // Size of the save game data of the world.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00441000 XB1.2.1 0x82161D68 PC1.2 0x004412A0 PC1.1 0x0043D780 PC1.0 0x0043D790 XB1.0 ?.
    UInt16 GetSaveSize();
    // Writes the entries of the list at 0x8C to the save game.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0043F2D0 XB1.2.1 ? PC1.2 0x0043F570 PC1.1 0x0043B610 PC1.0 0x0043B630 XB1.0 ?.
    void SetAllowUnusedPurge(bool abAllow);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043F560 XB1.2.1 0x8215A900 PC1.2 0x0043F800 PC1.1 0x0043A510 PC1.0 0x0043A530 XB1.0 ?.
    void InitializeWater();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043F6E0 XB1.2.1 0x8215AAE0 PC1.2 0x0043F980 PC1.1 0x0043B9C0 PC1.0 0x0043B9E0 XB1.0 ?.
    void FreeWater();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00440200 XB1.2.1 ? PC1.2 0x004404A0 PC1.1 0x0043AF40 PC1.0 0x0043AF60 XB1.0 ?.
    void MoveWater();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MoveInteriorWater();
    // Name src: OR PDB
    void MoveInteriorWater(const NiPoint3&);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetIndexInBuffer(TESObjectCELL* apCell) const;
public:
    // Sets the sky mode for a cell.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00440190 XB1.2.1 ? PC1.2 0x00440430 PC1.1 0x0043AED0 PC1.0 0x0043AEF0 XB1.0 ?.
    void SetAtmosphere(TESObjectCELL* apCell);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00441670 XB1.2.1 0x821625A0 PC1.2 0x00441910 PC1.1 0x0043DD40 PC1.0 0x0043DD50 XB1.0 ?.
    void AddRunScriptOnceRef(TESObjectREFR* apRef);
    // Returns the first active item (state 1) of the entry with the given key.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00441760 XB1.2.1 0x821639F0 PC1.2 0x00441A00 PC1.1 0x0043E1D0 PC1.0 0x0043E1E0 XB1.0 ?.
    NiAVObject* GetUnusedCachedParticleObject(NiAVObject* apModel);
protected:
    // Interior and exterior halves of AddToBuffer.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0043FD70 XB1.2.1 0x8215E790 PC1.2 0x00440010 PC1.1 0x0043AAD0 PC1.0 0x0043AAF0 XB1.0 ?.
    void AddToInteriorBuffer(TESObjectCELL* apCell);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0043FED0 XB1.2.1 0x8215E9C8 PC1.2 0x00440170 PC1.1 0x0043AC20 PC1.0 0x0043AC40 XB1.0 ?.
    void AddToExteriorBuffer(TESObjectCELL* apCell);
protected:
    // Whether every grid cell around the player is loaded and kept in the exterior buffer.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00442410 XB1.2.1 0x8215CE88 PC1.2 0x004426B0 PC1.1 0x0043C2B0 PC1.0 0x0043C2D0 XB1.0 ?.
    bool AllCellsInGridLoaded();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00442740 XB1.2.1 ? PC1.2 0x004429E0 PC1.1 0x0043C5B0 PC1.0 0x0043C5C0 XB1.0 ?.
    void AddToBuffer(TESObjectCELL* apCell);
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004416F0 XB1.2.1 0x82162668 PC1.2 0x00441990 PC1.1 0x0043B590 PC1.0 0x0043B5B0 XB1.0 ?.
    void QueueReferencesForAttachedCells();
    // Removes a reference from the loaded lists.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004416D0 XB1.2.1 ? PC1.2 0x00441970 PC1.1 0x0043DDA0 PC1.0 0x0043DDB0 XB1.0 ?.
    void RemoveRunScriptOnceRef(TESObjectREFR* ref);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00442630 XB1.2.1 0x8215D6B8 PC1.2 0x004428D0 PC1.1 0x0043C4C0 PC1.0 0x0043C4E0 XB1.0 ?.
    void ClearAllCells(bool abBufferedonly, bool abDoNotSetInterior);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0043FC20 XB1.2.1 0x8215C4A0 PC1.2 0x0043FEC0 PC1.1 0x0043C1F0 PC1.0 0x0043C210 XB1.0 ?.
    void CleanUpUnusedTextures(bool abWaitForCompletion);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 archive texture preload: when the background loader runs, hands the file entry to it unless the
    // texture palette already holds the texture; with selective purge on, keeps a held source texture alive in
    // pTextureMap instead. Name src: inferred
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043F470 PC1.0 0x0043F480 XB1.0 ?.
    void PreloadTextureEntry(struct BSFileEntry* apEntry);
    // 1.0/1.1: adds a texture to pTextureMap under pTextureMapLock. Name src: inferred
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043E240 PC1.0 0x0043E250 XB1.0 ?.
    void AddToTextureMap(NiTexture* apTexture);
    // Empties pTextureMap under pTextureMapLock.
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043E2B0 PC1.0 0x0043E2C0 XB1.0 ?.
    void ClearTextureMap();
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00446A10 XB1.2.1 0x82161840 PC1.2 0x00446CB0 PC1.1 0x004418F0 PC1.0 0x00441970 XB1.0 ?.
    NiAVObject* Pick(bhkPickData& arResult);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004415C0 XB1.2.1 ? PC1.2 0x00441860 PC1.1 0x0043B4F0 PC1.0 0x0043B510 XB1.0 ?.
    void ClearPersistentRef3DInLoadedCells();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043FCD0 XB1.2.1 ? PC1.2 0x0043FF70 PC1.1 - PC1.0 - XB1.0 ?.
    void UpdateCellLOD();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetRoot() { return pObjRoot; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetLandRoot() { return pObjLandRoot; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    GridDistantArray* GetGridDistantArray() { return this->pGridDistantA; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetCurrentGridX() { return iCurrentGridX; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectCELL* GetExteriorBufferCellByIndex(UInt32 auiIndex) { return pExteriorBuffer[auiIndex]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectCELL* GetInteriorBufferCellByIndex(UInt32 auiIndex) { return pInteriorBuffer[auiIndex]; }
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043FA40 XB1.2.1 0x8215B768 PC1.2 0x0043FCE0 PC1.1 0x0043BBD0 PC1.0 0x0043BBF0 XB1.0 ?.
    TESObjectCELL* GetGridCellCell(SInt32 aiCellX, SInt32 aiCellY);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00440880 XB1.2.1 0x82160A18 PC1.2 0x00440B20 PC1.1 0x0043D130 PC1.0 0x0043D140 XB1.0 ?.
    NiGeometry* GetLandGeometry(const NiPoint3& acoord);
    // Grid slot holding a loaded exterior cell, or 0.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0043FAB0 XB1.2.1 0x8215B7F8 PC1.2 0x0043FD50 PC1.1 0x0043A960 PC1.0 0x0043A980 XB1.0 ?.
    GridCell* GetGridCellForCell(TESObjectCELL* apCell);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00440270 XB1.2.1 ? PC1.2 0x00440510 PC1.1 0x0043AFB0 PC1.0 0x0043AFD0 XB1.0 ?.
    void CheckForExteriorWater();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004431F0 XB1.2.1 0x821615E8 PC1.2 0x00443490 PC1.1 0x0043D600 PC1.0 0x0043D610 XB1.0 ?.
    void SetWorldSpace(TESWorldSpace* apWorldSpace);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00440560 XB1.2.1 0x821603F8 PC1.2 0x00440800 PC1.1 0x0043CD20 PC1.0 0x0043CD30 XB1.0 ?.
    TESObjectCELL* GetCurrentCell();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043F900 XB1.2.1 0x8215B588 PC1.2 0x0043FBA0 PC1.1 0x0043A810 PC1.0 0x0043A830 XB1.0 ?.
    GridCell* FindFirstGridCellWithWater();
    // Resets the loaded grid bounds.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043F220 XB1.2.1 ? PC1.2 0x0043F4C0 PC1.1 0x0043A680 PC1.0 0x0043A6A0 XB1.0 ?.
    void InitVars();
    // Clones a model for a form's 3D.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004430C0 XB1.2.1 ? PC1.2 0x00443360 PC1.1 0x0043D4D0 PC1.0 0x0043D4E0 XB1.0 ?.
    NiAVObject* CreateDeepCopySameTextures(NiAVObject* apObject, BSCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x007016A0 XB1.2.1 ? PC1.2 F0x004C1420 PC1.1 - PC1.0 - XB1.0 ?.
    void AddTemporaryParticleObjectToCache(NiAVObject* apObject);
    // Queues the particle, blood texture and marker models for loading.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00443550 XB1.2.1 0x82162A70 PC1.2 0x004437F0 PC1.1 0x0043EF50 PC1.0 0x0043EF60 XB1.0 ?.
    void PreloadTemporaryParticleEffects();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00444A10 XB1.2.1 0x821634A8 PC1.2 0x00444CB0 PC1.1 0x00441160 PC1.0 0x004411F0 XB1.0 ?.
    void SetupTemporaryParticleCache();
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00444C70 XB1.2.1 0x8215B078 PC1.2 0x00444F10 PC1.1 0x0043FA20 PC1.0 0x0043FA90 XB1.0 ?.
    void ReloadGridCells(const NiPoint3* apPos, bool abFullreload);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void HideInteriorWater();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00445A10 XB1.2.1 0x8215DFB8 PC1.2 0x00445CB0 PC1.1 0x00440720 PC1.0 0x004407B0 XB1.0 ?.
    void LeaveInterior(NiPoint3* apPos);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004455E0 XB1.2.1 0x8215D7F8 PC1.2 0x00445880 PC1.1 0x004402E0 PC1.0 0x00440370 XB1.0 ?.
    void LoadInterior(TESObjectCELL* apNewInterior, const NiPoint3* apPos);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00444FB0 XB1.2.1 0x8215C660 PC1.2 0x00445250 PC1.1 0x0043FD70 PC1.0 0x0043FDE0 XB1.0 ?.
    SInt32 UpdateCurrentGridCell(const NiPoint3* apPos, bool abAllowPartialRemovals);
#ifdef VIBLIVION
    void PrefetchGridRow(const NiPoint3* apPos, float afLoadDistance, double afHalf);
#endif
protected:
    // Names unknown.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0043FFF0 XB1.2.1 0x8215EAE8 PC1.2 0x00440290 PC1.1 0x0043AD40 PC1.0 0x0043AD60 XB1.0 ?.
    UInt32 FreeExteriorBuffer(bool abFlag, TESWorldSpace* apWorld);
public:
    // Moves the loaded grid to a position, or reloads it around the current center.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00444EC0 XB1.2.1 0x8215B460 PC1.2 0x00445160 PC1.1 0x0043FC80 PC1.0 0x0043FCF0 XB1.0 ?.
    void InitGridCells(const NiPoint3* apPos, bool abFullreload);
protected:
    // Starts/ends batched collision add or remove for the loaded cells and shows or hides land.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00441D50 XB1.2.1 0x8215ABE8 PC1.2 0x00441FF0 PC1.1 0x0043BA00 PC1.0 0x0043BA20 XB1.0 ?.
    void CullGridCells(bool abRemove, NiPoint3* apPos);
public:
    // Counts the vertices of the geometry under a node, optionally skipping culled ones.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00442770 XB1.2.1 0x8215F980 PC1.2 0x00442A10 PC1.1 0x0043C6F0 PC1.0 0x0043C700 XB1.0 ?.
    SInt32 GetFaceCount(NiNode* apNode, bool abIncludeCulled);
    // Picks against the loaded cells with a cleared pick root.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00442E70 XB1.2.1 0x82160468 PC1.2 0x00443110 PC1.1 0x0043CD50 PC1.0 0x0043CD60 XB1.0 ?.
    bool PickWorldDistance(NiPick* apPick, const NiPoint3& aOrigin, const NiPoint3& aDir, float afDistance, char acNodeFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004430F0 XB1.2.1 0x82160F80 PC1.2 0x00443390 PC1.1 0x0043D500 PC1.0 0x0043D510 XB1.0 ?.
    void InitModelsToLoad(MODEL_COUNT_TYPE aeType);
protected:
    // Loads the exterior cell at grid coordinates and sets it up.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004441A0 XB1.2.1 0x8215B8D0 PC1.2 0x00444440 PC1.1 0x0043E5B0 PC1.0 0x0043E5C0 XB1.0 ?.
    void LoadGridCell(SInt32 aiGridX, SInt32 aiGridY, SInt32 aiCellX, SInt32 aiCellY);
public:
    // Name src: OR PDB
    void LoadGridCell(TESObjectCELL*);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00444340 XB1.2.1 0x8215CFF8 PC1.2 0x004445E0 PC1.1 0x0043E750 PC1.0 0x0043E760 XB1.0 ?.
    void GridArrayLoad();
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00441610 XB1.2.1 0x82162518 PC1.2 0x004418B0 PC1.1 0x0043B530 PC1.0 0x0043B550 XB1.0 ?.
    void CreateFurnitureList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004402F0 XB1.2.1 0x8215EFA0 PC1.2 0x00440590 PC1.1 0x0043C5E0 PC1.0 0x0043C5F0 XB1.0 ?.
    void RunScripts();
    // Number of dead actors of a base form.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00440F70 XB1.2.1 ? PC1.2 0x00441210 PC1.1 0x0043D6F0 PC1.0 0x0043D700 XB1.0 ?.
    SInt16 GetDeadCount(TESActorBase* apBase);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00440510 XB1.2.1 0x8215FD10 PC1.2 0x004407B0 PC1.1 0x0043B050 PC1.0 0x0043B070 XB1.0 ?.
    void ToggleCollisionGeometry();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00444840 XB1.2.1 0x82162740 PC1.2 0x00444AE0 PC1.1 0x0043ED80 PC1.0 0x0043ED90 XB1.0 ?.
    void RunCellTest(UInt32 aiOptions);
    // Moves the player to the cell and logs the time.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004433A0 XB1.2.1 0x821629B8 PC1.2 0x00443640 PC1.1 0x0043DDC0 PC1.0 0x0043DDD0 XB1.0 ?.
    void TestCell(class TESObjectCELL* apCell, UInt32 aiOptions, UInt32 aiTestStartTime);
    // Attaches the lights of the loaded grid cells.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043FB40 XB1.2.1 ? PC1.2 0x0043FDE0 PC1.1 0x0043A9F0 PC1.0 0x0043AA10 XB1.0 ?.
    void UpdateGridLights();
    // Shows the loading-area message and renders a frame.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00440C40 XB1.2.1 0x82161588 PC1.2 0x00440EE0 PC1.1 0x0043B1F0 PC1.0 0x0043B210 XB1.0 ?.
    void ShowLoadingMenu();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004424D0 XB1.2.1 0x8215D508 PC1.2 0x00442770 PC1.1 0x0043C370 PC1.0 0x0043C390 XB1.0 ?.
    void UpdateCellAnimations(float afValue);
    // Creates the interior water when it is missing.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateWater();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0043FF80 XB1.2.1 ? PC1.2 0x00440220 PC1.1 0x0043ACD0 PC1.0 0x0043ACF0 XB1.0 ?.
    void MoveToEndOfExteriorBuffer(TESObjectCELL* apCell);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004464F0 XB1.2.1 0x82163AC8 PC1.2 0x00446790 PC1.1 0x004413E0 PC1.0 0x00441470 XB1.0 ?.
    void CleanupTemporaryParticleCache();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00443C70 XB1.2.1 0x82163158 PC1.2 0x00443F10 PC1.1 0x0043DF90 PC1.0 0x0043DFA0 XB1.0 ?.
    void UnloadTemporaryParticleEffects();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004410D0 XB1.2.1 0x82161E60 PC1.2 0x00441370 PC1.1 0x0043D850 PC1.0 0x0043D860 XB1.0 ?.
    void SaveGame();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00441280 XB1.2.1 0x82162028 PC1.2 0x00441520 PC1.1 0x0043DA00 PC1.0 0x0043DA10 XB1.0 ?.
    void LoadGame();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00441510 XB1.2.1 0x82162298 PC1.2 0x004417B0 PC1.1 0x0043B450 PC1.0 0x0043B470 XB1.0 ?.
    void FinishLoad();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetUpdateGridString() { return bUpdateGridString; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Sky* GetSky() { return pSky; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetShowLandBorders() { return bShowLANDborders ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetTempNodeManager() { return pTempNodeManager; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAllowUnusedPurge() { return bAllowUnusedPurge; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetCurrentGridY() { return iCurrentGridY; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetShowLandBorders(bool aShowLandBorders) { bShowLANDborders = aShowLandBorders; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCurrentGridX(SInt32 aCurrentGridX) { iCurrentGridX = aCurrentGridX; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCurrentGridY(SInt32 aCurrentGridY) { iCurrentGridY = aCurrentGridY; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectCELL* GetLastTestCell() { return pLastTestCell; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class TESWater* GetInteriorWater() { return pInteriorWater; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool CellTestRunning2() { return bRunningCellTests2; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESObjectREFR*>* GetBedChairList() { return &ListofBedsAndChairs; }
};

// Entry of the TES +0xA0 list: a cached particle model and five clones of it.
// CLASS TES::ParticleObjectCache. Name src: OR PDB
class TES::ParticleObjectCache
{
public:
    ParticleObjectCache();
    ~ParticleObjectCache();

    NiPointer<NiAVObject> spModel;  // 00 Cached source model. Name src: OR PDB
    NiPointer<NiAVObject>* pspClones; // 04 Five clones of the model. Name src: OR PDB
};

// GLOBAL PC1.2.1 0x00B333A0 XB1.2.1 0x82AF1108 PC1.2 0x00B333A0 PC1.1 0x00AEAAC0 PC1.0 0x00AD51B0 XB1.0 ?. Name src: OR PDB
extern TES* tes;
extern UInt32 iFlameNodeFormID[21];

// uGridsToLoad.
// GLOBAL PC1.2.1 0x00B06A2C XB1.2.1 0x82A704CC PC1.2 0x00B06A2C PC1.1 0x00AEF1F0 PC1.0 0x00AD84C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> uGridsToLoad;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TES::IsBuffered(TESObjectCELL* apCell)
{
    return apCell ? (apCell->GetInterior() ? IsInteriorBuffered(apCell) : IsExteriorBuffered(apCell)) : false;
}

extern float fCellAppTime;

// Name src: inferred.
// FUNCTION PC1.2.1 0x00441850 XB1.2.1 ? PC1.2 0x00441AF0 PC1.1 0x0043B920 PC1.0 0x0043B940 XB1.0 ?.
void SetGlobalCanopyShadowMaskTexture(NiTexture* apTexture);
// Name src: inferred.
// FUNCTION PC1.2.1 0x0043F4D0 XB1.2.1 0x82164178 PC1.2 0x0043F770 PC1.1 0x0043A450 PC1.0 0x0043A4A0 XB1.0 ?.
bool IsWaterImageSpaceEnabled();
// Name src: inferred.
// FUNCTION PC1.2.1 0x0043FD30 XB1.2.1 ? PC1.2 0x0043FFD0 PC1.1 0x0043AA90 PC1.0 0x0043AAB0 XB1.0 ?.
UInt32 TES_GetInteriorCellBufferSize();

#endif
