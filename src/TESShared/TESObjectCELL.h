// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectCELL.h).
#ifndef TESSHARED_TESOBJECTCELL_H
#define TESSHARED_TESOBJECTCELL_H

#include "OblivionVersion.h"
#include "BSHavok/bhkWorldM.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/GridDistant.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESMemContextForm.h"

class TESObjectLAND;
template <class Key, class Value> class NiTPointerMap;
class NiAVObject;
class NiSourceTexture;
struct _D3DLOCKED_RECT;
class TESRegionPoint;
class TESRegionGrassObject;
class TESWorldSpace;
class TESWaterForm;
class TESRegionList;

class bhkWorld;

// Exterior cell grid position (XCLC).
// Defined in TESWorldSpace.h.
class TESTerrainLODQuadRoot;


// Type location src: FNV PDB.
// CLASS EXTERIOR_DATA. Name src: OR PDB
struct EXTERIOR_DATA
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    EXTERIOR_DATA()
    {
        iCellX = 0;
        iCellY = 0;
    }

    SInt32 iCellX;                       // 00. Name src: OR PDB
    SInt32 iCellY;                       // 04. Name src: OR PDB
};

// Interior lighting (XCLL).
// Type location src: FNV PDB.
// CLASS INTERIOR_DATA. Name src: OR PDB
struct INTERIOR_DATA
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    INTERIOR_DATA()
    {
        iAmbient = 0;
        iDirectional = 0;
        iFog = 0;
        fFogNear = 0.0f;
        fFogFar = 0.0f;
        iDirectionalXY = 0;
        iDirectionalZ = 0;
        fDirectionalFade = 1.0f;
        fClipDist = 0.0f;
        iInteriorOffset = 0;
    }

    UInt32 iAmbient;            // 00. Name src: OR PDB
    UInt32 iDirectional;        // 04. Name src: OR PDB
    UInt32 iFog;                // 08. Name src: OR PDB
    float fFogNear;                  // 0C. Name src: OR PDB
    float fFogFar;                   // 10. Name src: OR PDB
    UInt32 iDirectionalXY;           // 14. Name src: OR PDB
    UInt32 iDirectionalZ;            // 18. Name src: OR PDB
    float fDirectionalFade;          // 1C. Name src: OR PDB
    float fClipDist;              // 20. Name src: OR PDB
    UInt32 iInteriorOffset;                   // 24 passed to TESFile::SetOffset. Name src: OR PDB
};
class TESPathGrid;
class TESObjectREFR;
class Actor;
class NiNode;

#include "TESShared/ObjectThreadLock.h"


// Cell (CELL).
class DecalCaster;

class TESBoundObject;
struct DISTANT_3D_DATA;
// CLASS TESObjectCELL. Name src: EXE
class BSRenderedTexture;
class NiRenderedTexture;
// Type location src: OR PDB.
class TESObjectCELL : public TESForm, public TESFullName, public TESMemContextForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class HighProcess;
    friend class PlayerCharacter;
    friend class Actor;
    friend class ArrowProjectile;
    friend class GridCellArray;
    friend class MagicBallProjectile;
    friend class MagicBoltProjectile;
    friend class MagicCaster;
    friend class MagicFogProjectile;
    friend class MagicProjectile;
    friend class MobileObject;
    friend class Script;
    friend class SeenData;
    friend class SummonCreatureEffect;
    friend class TES;
    friend class TESObjectLAND;
    friend class TESObjectREFR;
    friend class TESSaveLoadGame;
    friend class TESTrapListener;
    friend class TESWorldSpace;
public:
#ifdef VIBLIVION
    // Harness DumpLOD (GridDistant.cpp): the cell's references, read only.
    const BSSimpleList<TESObjectREFR*>* HarnessReferences() const { return &listReferences; }
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char GetCellFlags() { return cCellFlags; }
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D1230 XB1.2.1 - PC1.2 0x004D1280 PC1.1 0x004CBF50 PC1.0 0x004CC0E0 XB1.0 -.
    void WriteInteriorLocalMapTextureToFile(BSRenderedTexture* apTexture, SInt32 auiX, SInt32 auiY);
protected:
    // GLOBAL PC1.2.1 0x00B35C08 XB1.2.1 ? PC1.2 0x00B35C08 PC1.1 0x00AF3408 PC1.0 0x00ADB188 XB1.0 ?. Name src: OR PDB
    static DecalCaster* pDecalCaster;
    // GLOBAL PC1.2.1 0x00B35C04 XB1.2.1 0x82AF1428 PC1.2 0x00B35C04 PC1.1 0x00AF3404 PC1.0 0x00ADB184 XB1.0 ?. Name src: OR PDB
    static SInt32 iDecalsThisFrame;
    // GLOBAL PC1.2.1 0x00B35C00 XB1.2.1 0x82AF1424 PC1.2 0x00B35C00 PC1.1 0x00AF3400 PC1.0 0x00ADB180 XB1.0 ?. Name src: OR PDB
    static SInt32 iNodeCullFlags;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum CELL_CULL_NODE
    {
        CCN_ACTOR = 0,
        CCN_MARKER = 1,
        CCN_LAND = 2,
        CCN_WATER = 3,
        CCN_STATIC = 4,
        CCN_ACTIVE = 5,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum CELLNODECHILD
    {
        CNC_ACTOR = 0,
        CNC_MARKER = 1,
        CNC_QUAD0 = 2,
        CNC_QUAD1 = 3,
        CNC_QUAD2 = 4,
        CNC_QUAD3 = 5,
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetNodeCulled(CELL_CULL_NODE auiIndex, bool abCulled)
    {
        if (abCulled)
            iNodeCullFlags |= (1 << auiIndex);
        else
            iNodeCullFlags &= ~(1 << auiIndex);
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsNodeCulled(CELL_CULL_NODE auiIndex) { return (((UInt32)iNodeCullFlags >> auiIndex) & 1) != 0; }
protected:
    // GLOBAL PC1.2.1 0x00B35C0C XB1.2.1 0x82A71184 PC1.2 0x00B35C0C PC1.1 0x00AF3610 PC1.0 0x00ADB390 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> sDefaultCellName;
    // GLOBAL PC1.2.1 0x00B35C1C XB1.2.1 ? PC1.2 0x00B35C1C PC1.1 0x00AF3630 PC1.0 0x00ADB3B0 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> iHoursToRespawnCell;
public:
    // Name src: OR PDB
    // Which of the four quads of the cell a reference stands in (0 for interiors).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9BE0 XB1.2.1 0x82204A88 PC1.2 0x004C9BF0 PC1.1 0x004C1160 PC1.0 0x004C1060 XB1.0 ?.
    static SInt32 GetQuadForRef(TESObjectREFR* apRef);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWaterHeight(float afHeight);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt32 GetHoursToRespawnCell() { return iHoursToRespawnCell.uValue.u; }
protected:
    // GLOBAL PC1.2.1 0x00B35C14 XB1.2.1 0x82A7118C PC1.2 0x00B35C14 PC1.1 0x00AF3450 PC1.0 0x00ADB1D0 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fSeenDataUpdateRadius;
public:
    // GLOBAL PC1.2.1 0x00B097D8 XB1.2.1 ? PC1.2 0x00B097D8 PC1.1 0x00AF3638 PC1.0 0x00ADB3B8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iNumHavokThreads;
    // GLOBAL PC1.2.1 0x00B097D0 XB1.2.1 ? PC1.2 0x00B097D0 PC1.1 0x00AF3434 PC1.0 0x00ADB1B4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iMaxDecalsPerFrame;
    // GLOBAL PC1.2.1 0x00B097C0 XB1.2.1 ? PC1.2 0x00B097C0 PC1.1 0x00AF3624 PC1.0 0x00ADB3A4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fMaxTime;
    // GLOBAL PC1.2.1 0x00B097C8 XB1.2.1 ? PC1.2 0x00B097C8 PC1.1 0x00AF3458 PC1.0 0x00ADB1D8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fDecalLifetime;
    // GLOBAL PC1.2.1 0x00B097B8 XB1.2.1 ? PC1.2 0x00B097B8 PC1.1 0x00AF3444 PC1.0 0x00ADB1C4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bHavokDebug;
protected:
    // GLOBAL PC1.2.1 0x00B35C80 XB1.2.1 0x82087050 PC1.2 0x00B35C80 PC1.1 0x00AF3480 PC1.0 0x00ADB200 XB1.0 ?. Name src: OR PDB
    static ObjectThreadLock CellRefObjectThreadLock;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CellRefLockEnter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CellRefLockLeave();
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CB2B0 XB1.2.1 0x82205318 PC1.2 0x004CB2D0 PC1.1 0x004C3210 PC1.0 0x004C3200 XB1.0 ?.
    void FillBarterContainer(TESObjectREFR* apActor, InventoryChanges* apBarterContainer);
    // Gets the cell spawn position and rotation.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D5D70 XB1.2.1 0x82206538 PC1.2 0x004D5DE0 PC1.1 0x004CCE50 PC1.0 0x004CD000 XB1.0 ?.
    void GetCOCPlacementInfo(NiPoint3& aOutPos, NiPoint3& aOutRot);
    // Lock count of the cell.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA030 XB1.2.1 ? PC1.2 0x004CA040 PC1.1 0x004C1AA0 PC1.0 0x004C19B0 XB1.0 ?.
    UInt32 GetRefListLocked();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum QUADNODECHILD
    {
        QNC_LAND = 0,
        QNC_WATER = 1,
        QNC_STATIC = 2,
        QNC_ACTIVE = 3,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum CELL_STATE
    {
        CS_NOTLOADED = 0,
        CS_UNLOADING = 1,
        CS_LOADING = 2,
        CS_LOADED = 3,
        CS_DETACHING = 4,
        CS_ATTACHING = 5,
        CS_ATTACHED = 6,
    };
    // Toggles the subspace debug display.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CBBF0 XB1.2.1 0x82263210 PC1.2 0x004CBC10 PC1.1 0x004C12F0 PC1.0 0x004C11F0 XB1.0 ?.
    void DrawSubSpaces();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D38F0 XB1.2.1 0x82204920 PC1.2 0x004D3960 PC1.1 0x004C72C0 PC1.0 0x004C73B0 XB1.0 ?.
    void AddReferenceSimple(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA010 XB1.2.1 ? PC1.2 0x004CA020 PC1.1 0x004C1810 PC1.0 0x004C1720 XB1.0 ?.
    static bool IsFormTypeCellChild(UInt8 aeType);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004CE460 XB1.2.1 0x82203B48 PC1.2 0x004CE4B0 PC1.1 0x004C28C0 PC1.0 0x004C27D0 XB1.0 ?.
    static SInt32 CreateCanopyShadowMaskForCell(TESObjectCELL* cell, class NiRenderedTexture*& texture, struct _D3DLOCKED_RECT*& rect);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C97A0 XB1.2.1 ? PC1.2 0x004C97A0 PC1.1 0x004C0730 PC1.0 0x004C0630 XB1.0 ?.
    static UInt32 CalcExtGroupBlockKey(SInt32 x, SInt32 y);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C97C0 XB1.2.1 ? PC1.2 0x004C97C0 PC1.1 0x004C0750 PC1.0 0x004C0650 XB1.0 ?.
    static UInt32 CalcExtGroupSubBlockKey(SInt32 x, SInt32 y);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9FF0 XB1.2.1 ? PC1.2 0x004CA000 PC1.1 0x004C1720 PC1.0 0x004C1630 XB1.0 ?.
    static bool GetLoadingTempData();
    // Whether the cell group the file is at holds a reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CC850 XB1.2.1 0x8220BE78 PC1.2 0x004CC870 PC1.1 0x004C15D0 PC1.0 0x004C14D0 XB1.0 ?.
    static bool FindReferenceInFile(TESFile* apFile, UInt32 aiRefID);
    // Picks the cell 3D subtrees selected by a mask (bit 0/1: first two children, bits 2-4: one child of
    // each of the five group nodes).
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004D1BA0 XB1.2.1 0x8220D4F0 PC1.2 0x004D1BF0 PC1.1 0x004C9520 PC1.0 0x004C9680 XB1.0 ?.
    bool PickWorldDistance(class NiPick* apPick, const NiPoint3& aOrigin, const NiPoint3& aDir, float afDistance, char acNodeFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D1990 XB1.2.1 0x8220BF98 PC1.2 0x004D19E0 PC1.1 0x004C8F80 PC1.0 0x004C9090 XB1.0 ?.
    static bool FindLandDataInFile(TESFile* apFile);
    // Whether a record or group belongs inside a cell group.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CCD00 XB1.2.1 0x8220DBD8 PC1.2 0x004CCD30 PC1.1 0x004C5560 PC1.0 0x004C5600 XB1.0 ?.
    static bool IsFormCellChild(FORM* apFORM);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA790 XB1.2.1 ? PC1.2 F0x00899AF0 PC1.1 F0x004E51D0 PC1.0 F0x004E5490 XB1.0 ?.
    NiNode* Get3D();
    // Hands the actors of the cell to the process manager.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CB040 XB1.2.1 ? PC1.2 0x004CB060 PC1.1 0x004C1280 PC1.0 0x004C1180 XB1.0 ?.
    void ProcessActors();
    // Container references that take dropped items. Names unknown.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CC910 XB1.2.1 0x8220C158 PC1.2 0x004CC930 PC1.1 0x004C50F0 PC1.0 0x004C5190 XB1.0 ?.
    TESObjectREFR* GetLootBag();
    // Moves the items of the cell into a loot bag, deleting their references.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CC660 XB1.2.1 0x8220B1E0 PC1.2 0x004CC680 PC1.1 0x004C4F20 PC1.0 0x004C4FC0 XB1.0 ?.
    void ClearLeveledCreatures();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004CC980 XB1.2.1 0x8220C428 PC1.2 0x004CC9A0 PC1.1 0x004C5160 PC1.0 0x004C5200 XB1.0 ?.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    bool FillLootBag(TESObjectREFR* apBag);
#else
    // 1.2 change: reports whether anything was moved into the bag.
    void FillLootBag(TESObjectREFR* apBag);
#endif
    // Sets a byte of the canopy shadow mask of the cell at a grid position.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004CE540 XB1.2.1 0x82203D28 PC1.2 0x004CE590 PC1.1 0x004C29A0 PC1.0 0x004C28B0 XB1.0 ?.
    void PlaceCanopyShadowInAdjacentCell(SInt32 aiX, SInt32 aiY, struct _D3DLOCKED_RECT*& apRect, SInt32 aiIndex, SInt32 aiValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CE610 XB1.2.1 0x82203EE0 PC1.2 0x004CE660 PC1.1 0x004C2A70 PC1.0 0x004C2980 XB1.0 ?.
    void PlaceCanopyShadow(NiPoint3 akPos, UInt32 auiRadius, float afUnused);
    // Marks the cell visited and resets the objects of the Oblivion cells behind its load doors.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CBE50 XB1.2.1 0x82208390 PC1.2 0x004CBE70 PC1.1 0x004C4200 PC1.0 0x004C42A0 XB1.0 ?.
    void ResetCell(NiTPointerMap<TESObjectCELL*, bool>* apResetCells);
    // Marks the cell visited and walks the interior cells behind its load doors; true if the player is reached.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CC070 XB1.2.1 0x82208710 PC1.2 0x004CC090 PC1.1 0x004C4410 PC1.0 0x004C44B0 XB1.0 ?.
    bool RunOblivionPurge(NiTPointerMap<TESObjectCELL*, bool>* apPurgedCells);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CCA60 XB1.2.1 0x8220C570 PC1.2 0x004CCA80 PC1.1 0x004C5230 PC1.0 0x004C52D0 XB1.0 ?.
    void SetLowestProcessToMiddleLow(bool abFlag);
    // Refreshes the light data of the light references.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CB6C0 XB1.2.1 0x82205998 PC1.2 0x004CB6E0 PC1.1 0x004C3600 PC1.0 0x004C35F0 XB1.0 ?.
    void UpdateLights();
    // Regions of the cell, created on request.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9B40 XB1.2.1 0x82203590 PC1.2 0x004C9B50 PC1.1 0x004C1080 PC1.0 0x004C0F80 XB1.0 ?.
    TESRegionList* GetRegionList(bool create);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA970 XB1.2.1 0x82202F88 PC1.2 0x004CA990 PC1.1 0x004C0CD0 PC1.0 0x004C0BD0 XB1.0 ?.
    TESForm* GetOwner();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA9B0 XB1.2.1 ? PC1.2 0x004CA9D0 PC1.1 0x004C0D10 PC1.0 0x004C0C10 XB1.0 ?.
    UInt32 GetDetachTime();
    // Sets the detach time and the matching changed flags.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA9C0 XB1.2.1 ? PC1.2 0x004CA9E0 PC1.1 0x004C0D20 PC1.0 0x004C0C20 XB1.0 ?.
    void SetDetachTime(UInt32 time);
    // SetDetachTime with the current game hour. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CAA30 XB1.2.1 0x82202FD0 PC1.2 0x004CAA50 PC1.1 0x004C0D90 PC1.0 0x004C0C90 XB1.0 ?.
    void SetDetachTime();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CAAC0 XB1.2.1 0x82203080 PC1.2 0x004CAAE0 PC1.1 0x004C0E00 PC1.0 0x004C0D00 XB1.0 ?.
    bool IsActorCellOwner(Actor* apActor);
    // Whether the cell has extra data of type 0x0D.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9FB0 XB1.2.1 ? PC1.2 0x004C9FC0 PC1.1 0x004C16E0 PC1.0 0x004C15F0 XB1.0 ?.
    bool GetLowestProcessMiddleLow();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9830 XB1.2.1 ? PC1.2 0x004C9830 PC1.1 0x004C07C0 PC1.0 0x004C06C0 XB1.0 ?.
    bool GetPublic();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9840 XB1.2.1 ? PC1.2 0x004C9840 PC1.1 0x004C07D0 PC1.0 0x004C06D0 XB1.0 ?.
    void SetPublic(bool abVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CAA10 XB1.2.1 ? PC1.2 0x004CAA30 PC1.1 0x004C0D70 PC1.0 0x004C0C70 XB1.0 ?.
    void SetCellOwnership(TESForm* pform);
    // Unloads the cell's references.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D1570 XB1.2.1 0x8220AF70 PC1.2 0x004D15C0 PC1.1 0x004C4DD0 PC1.0 0x004C4E70 XB1.0 ?.
    void UnLoadAllTempData();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CCDA0 XB1.2.1 0x8220E7A0 PC1.2 0x004CCDD0 PC1.1 0x004C59A0 PC1.0 0x004C5A40 XB1.0 ?.
    void ClearPersistentRef3D();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CB8C0 XB1.2.1 0x82205E30 PC1.2 0x004CB8E0 PC1.1 0x004C37F0 PC1.0 0x004C37E0 XB1.0 ?.
    bool RunScripts(bool bIgnore3D, bool bIgnoreActors);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D4E30 XB1.2.1 0x8220D798 PC1.2 0x004D4EA0 PC1.1 0x004C9790 PC1.0 0x004C98F0 XB1.0 ?.
    NiAVObject* Pick(class bhkPickData& arResult);
    // Blood decals.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D3B10 XB1.2.1 0x82206AC0 PC1.2 0x004D3B80 PC1.1 0x004CB000 PC1.0 0x004CB150 XB1.0 ?.
    void AddDecal(NiPoint3 apOrigin, NiPoint3 apDirection, const char* apTextureFile, TESObjectREFR* apObjRefr, SInt32 aiIndex, NiNode* apClone);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CF1A0 XB1.2.1 0x82207070 PC1.2 0x004CF1F0 PC1.1 0x004C75C0 PC1.0 0x004C76C0 XB1.0 ?.
    bool AddDecal(NiPoint3 apOrigin, NiPoint3 apDirection, const char* apTextureFile, NiAVObject* apAVObj, SInt32& aiIndex,
        NiNode* apClone, float afRotation, UInt8 acSubTex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00441800 XB1.2.1 0x82163FE0 PC1.2 0x00441AA0 PC1.1 0x0043B8D0 PC1.0 0x0043B8F0 XB1.0 ?.
    NiNode* QuadNodeChild(UInt32 aiIndex, TESObjectCELL::QUADNODECHILD aeIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* QuadNode(UInt32 aiIndex)
    {
        UInt32 index = aiIndex + 2;
        NiNode* root = Get3D();
        return root ? (NiNode*)root->GetAt(index) : 0;
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9C80 XB1.2.1 0x82204B88 PC1.2 0x004C9C90 PC1.1 0x004C11F0 PC1.0 0x004C10F0 XB1.0 ?.
    SInt32 TESObjectCELL::GetQuadForPoint(NiPoint3* pos);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CAFC0 XB1.2.1 0x82203AA8 PC1.2 0x004CAFE0 PC1.1 0x004C2890 PC1.0 0x004C27A0 XB1.0 ?.
    TESWaterForm* GetWaterType();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CEAD0 XB1.2.1 0x82204C50 PC1.2 0x004CEB20 PC1.1 0x004C73C0 PC1.0 0x004C74B0 XB1.0 ?.
    void AttachReference3DToQuad(TESObjectREFR* apRef);
    // Prepares the 3D of the cell before a reference is attached.
    // Child of the cell root node.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004417D0 XB1.2.1 ? PC1.2 0x00441A70 PC1.1 0x0043B8A0 PC1.0 0x0043B8C0 XB1.0 ?.
    NiNode* ChildNode(CELLNODECHILD index);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* ActorNode();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CCD40 XB1.2.1 0x8220DC70 PC1.2 0x004CCD70 PC1.1 0x004C55B0 PC1.0 0x004C5650 XB1.0 ?.
    virtual bool IsFormTypeChild(UInt8 arg);

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CDFF0 XB1.2.1 0x82202220 PC1.2 0x004CE040 PC1.1 0x004C22B0 PC1.0 0x004C2150 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Allocates the lighting or coordinates for the cell type.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA710 XB1.2.1 0x82202A60 PC1.2 0x004CA740 PC1.1 0x004C0860 PC1.0 0x004C0760 XB1.0 ?.
    void CreateCellData();
    // Sets or clears flag 1.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9800 XB1.2.1 ? PC1.2 0x004C9800 PC1.1 0x004C0790 PC1.0 0x004C0690 XB1.0 ?.
    void SetInterior(bool set);
    // Collects the enabled static references of the cell.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CBD30 XB1.2.1 0x82208188 PC1.2 0x004CBD50 PC1.1 0x004C40E0 PC1.0 0x004C4180 XB1.0 ?.
    void BuildTeleportDoorList(BSSimpleList<TESObjectREFR*>* apOutList);
    // First reference of the object list, read under the form lock.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CBA50 XB1.2.1 ? PC1.2 0x004CBA70 PC1.1 0x004C3B10 PC1.0 0x004C3B00 XB1.0 ?.
    TESObjectREFR* GetFirstRefr();
    // Name src: OR PDB
    TESObjectREFR* GetFirstRefr(char*, bool);
    // Cell flag 4, inverted for interiors; exteriors fall back to world space flag bit 1.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA6C0 XB1.2.1 0x82202968 PC1.2 0x004CA6F0 PC1.1 0x004C24F0 PC1.0 0x004C2400 XB1.0 ?.
    bool CantTravelFrom();
    // The global of the cell's ownership data.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA980 XB1.2.1 ? PC1.2 0x004CA9A0 PC1.1 0x004C0CE0 PC1.0 0x004C0BE0 XB1.0 ?.
    TESGlobal* GetOwnershipGlobal();
    // Counts the references whose base form has type 0x1A.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CB730 XB1.2.1 ? PC1.2 0x004CB750 PC1.1 0x004C3670 PC1.0 0x004C3660 XB1.0 ?.
    UInt32 GetLightCount();
    // First reference of a base form, optionally skipping deleted ones. Name + args src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CBA80 XB1.2.1 0x822063B0 PC1.2 0x004CBAA0 PC1.1 0x004C3B40 PC1.0 0x004C3B30 XB1.0 ?.
    TESObjectREFR* GetFirstRefr(TESObject* apBase, bool abSkipDeleted);
    // First reference whose base form has a type, optionally skipping deleted ones.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CBB20 XB1.2.1 0x82206478 PC1.2 0x004CBB40 PC1.1 0x004C3BD0 PC1.0 0x004C3BC0 XB1.0 ?.
    TESObjectREFR* GetFirstRefrType(UInt8 aType, bool abSkipDeleted);
    // Average position of the references of the cell.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004CB7F0 XB1.2.1 0x82205D18 PC1.2 0x004CB810 PC1.1 0x004C3720 PC1.0 0x004C3710 XB1.0 ?.
    void CalcRefCenterPoint(NiPoint3& apCenter);
    // Adds the load doors of the cell to a list.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CBDB0 XB1.2.1 0x82208248 PC1.2 0x004CBDD0 PC1.1 0x004C4160 PC1.0 0x004C4200 XB1.0 ?.
    void BuildLocalMapDoorList(BSSimpleList<TESObjectREFR*>* apList);
    // Form flag 0x80000 of the cell, or of the worldspace for exteriors.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA6A0 XB1.2.1 ? PC1.2 0x004CA6D0 PC1.1 0x004C24C0 PC1.0 0x004C23D0 XB1.0 ?.
    bool GetCantWaitHere();
    // Sets or clears the persistent form flag (0x400).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CCBA0 XB1.2.1 ? PC1.2 0x004CCBD0 PC1.1 0x004C1750 PC1.0 0x004C1660 XB1.0 ?.
    void SetLoadingTempData(bool abVal);
    // Worldspace of an exterior cell, null for interiors.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9CF0 XB1.2.1 ? PC1.2 0x004C9D00 PC1.1 0x004C1320 PC1.0 0x004C1220 XB1.0 ?.
    TESWorldSpace* GetWorldSpace();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CACE0 XB1.2.1 0x82203640 PC1.2 0x004CAD00 PC1.1 0x004C1120 PC1.0 0x004C1020 XB1.0 ?.
    float GetWaterHeight();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CBBB0 XB1.2.1 0x82206A68 PC1.2 0x004CBBD0 PC1.1 0x004C12B0 PC1.0 0x004C11B0 XB1.0 ?.
    TESObjectREFR* GetSubSpaceForPoint(const NiPoint3& apPos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool HasWater() { return ((SInt8)cCellFlags & 2) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetHasWater(bool abHasWater);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D2720 XB1.2.1 0x8220ECE8 PC1.2 0x004D2770 PC1.1 0x004C5A00 PC1.0 0x004C5AA0 XB1.0 ?.
    void UpdateSeenData(const NiPoint3& aCoord);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearSeenData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetFullySeen();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFullySeen(bool abSeen);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D5370 XB1.2.1 0x8220EA18 PC1.2 0x004D53E0 PC1.1 0x004CA060 PC1.0 0x004CA1C0 XB1.0 ?.
    static void UpdateSeenDataForPlayer();
protected:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D5600 XB1.2.1 ? PC1.2 0x004D5670 PC1.1 0x004CA450 PC1.0 0x004CA5B0 XB1.0 ?.
    static void InitStatics();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA390 XB1.2.1 ? PC1.2 0x004CA3C0 PC1.1 0x004C1EB0 PC1.0 0x004C1CD0 XB1.0 ?.
    static void KillStatics();
public:
    // Detaches the cell from the scene.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6450 XB1.2.1 0x8220CAC0 PC1.2 0x004D64C0 PC1.1 0x004CCA60 PC1.0 0x004CCBF0 XB1.0 ?.
    void Detach();
    // Resolves the actor results of every object in the cell and unlocks them.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D5A90 XB1.2.1 0x822055E8 PC1.2 0x004D5B00 PC1.1 0x004CAB90 PC1.0 0x004CACF0 XB1.0 ?.
    void SaveGameTest();
    // Per frame animation update.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CCC50 XB1.2.1 0x8220D430 PC1.2 0x004CCC80 PC1.1 0x004C5460 PC1.0 0x004C5500 XB1.0 ?.
    void RunAnimations();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D4970 XB1.2.1 0x8220C7F0 PC1.2 0x004D49E0 PC1.1 0x004C9080 PC1.0 0x004C91E0 XB1.0 ?.
    void UpdateManagedNodes(float afTime);
    // Turns the collision geometry of the cell on or off.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004D5320 XB1.2.1 ? PC1.2 0x004D5390 PC1.1 0x004CCB60 PC1.0 0x004CCCF0 XB1.0 ?.
    void SetActorCollisionGeometry(bool abEnable);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9780 XB1.2.1 0x82200A80 PC1.2 0x004C9780 PC1.1 0x004C0710 PC1.0 0x004C0610 XB1.0 ?.
    virtual void ClearData();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D1EB0 XB1.2.1 0x8220DD70 PC1.2 0x004D1F00 PC1.1 0x004C55D0 PC1.0 0x004C5670 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D2020 XB1.2.1 0x8220DF28 PC1.2 0x004D2070 PC1.1 0x004C56F0 PC1.0 0x004C5790 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA3D0 XB1.2.1 0x82200AD0 PC1.2 0x004CA400 PC1.1 0x004C1EF0 PC1.0 0x004C1D10 XB1.0 ?.
    virtual void Save();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D3460 XB1.2.1 0x82200B78 PC1.2 0x004D34D0 PC1.1 0x004CA4F0 PC1.0 0x004CA650 XB1.0 ?.
    virtual bool Save(TESFile* file);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D3570 XB1.2.1 0x82200D48 PC1.2 0x004D35E0 PC1.1 0x004CA600 PC1.0 0x004CA760 XB1.0 ?.
    virtual bool SaveEdit(TESFile* file);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CCBC0 XB1.2.1 0x8220C758 PC1.2 0x004CCBF0 PC1.1 0x004C1780 PC1.0 0x004C1690 XB1.0 ?.
    virtual const char* GetFormEditorID();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CCBF0 XB1.2.1 0x8220C8E8 PC1.2 0x004CCC20 PC1.1 0x004C17B0 PC1.0 0x004C16C0 XB1.0 ?.
    virtual void SetAltered(bool abAltered);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C97F0 XB1.2.1 ? PC1.2 0x004C97F0 PC1.1 0x004C0780 PC1.0 0x004C0680 XB1.0 ?.
    bool GetInterior();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA690 XB1.2.1 ? PC1.2 0x004CA6C0 PC1.1 0x004C0840 PC1.0 0x004C0740 XB1.0 ?.
    bool GetOffLimits();
    // Queues the references of the cell for loading. Name inferred.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CD090 XB1.2.1 0x8220FDF0 PC1.2 0x004CD0C0 PC1.1 0x004C6510 PC1.0 0x004C65B0 XB1.0 ?.
    void QueueReferences();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CB4D0 XB1.2.1 ? PC1.2 0x004CB4F0 PC1.1 0x004C3420 PC1.0 0x004C3410 XB1.0 ?.
    void ClearReference3D();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CB010 XB1.2.1 0x82204F60 PC1.2 0x004CB030 PC1.1 0x004C1250 PC1.0 0x004C1150 XB1.0 ?.
    void ChangeProcessLevel(bool abChangeLevel);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CE320 XB1.2.1 ? PC1.2 0x004CE370 PC1.1 0x004C7220 PC1.0 0x004C7310 XB1.0 ?.
    void Clear3D();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6560 XB1.2.1 ? PC1.2 0x004D65D0 PC1.1 0x004CCF10 PC1.0 0x004CD0C0 XB1.0 ?.
    bool ToggleCollisionGeometry();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D63A0 XB1.2.1 0x8220C978 PC1.2 0x004D6410 PC1.1 0x004CC9B0 PC1.0 0x004CCB40 XB1.0 ?.
    void AttachToWorld(NiNode* apRoot);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D58B0 XB1.2.1 0x82202BA0 PC1.2 0x004D5920 PC1.1 0x004CA660 PC1.0 0x004CA7C0 XB1.0 ?.
    NiNode* Load3D();
protected:
    // Builds a quad root node with four children.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA7A0 XB1.2.1 0x82202D90 PC1.2 0x004CA7C0 PC1.1 0x004C0B00 PC1.0 0x004C0A00 XB1.0 ?.
    NiNode* CreateQuadNode();
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D4D00 XB1.2.1 0x8220D328 PC1.2 0x004D4D70 PC1.1 0x004C93E0 PC1.0 0x004C9540 XB1.0 ?.
    void SetupMopp();
    // Loads the 3D of the cell and queues its references.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D5BD0 XB1.2.1 0x82205A78 PC1.2 0x004D5C40 PC1.1 0x004CACC0 PC1.0 0x004CAE20 XB1.0 ?.
    void AttachModels(bool abSetupMopp);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CFAF0 XB1.2.1 0x82208938 PC1.2 0x004CFB40 PC1.1 0x004C7E80 PC1.0 0x004C7F50 XB1.0 ?.
    void HandleExpiredReferences();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CB790 XB1.2.1 ? PC1.2 0x004CB7B0 PC1.1 0x004C36C0 PC1.0 0x004C36B0 XB1.0 ?.
    void UpdateReferences3DandProcess();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CB670 XB1.2.1 0x82205930 PC1.2 0x004CB690 PC1.1 0x004C35B0 PC1.0 0x004C35A0 XB1.0 ?.
    void AttachLights(bool abAttach);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CB590 XB1.2.1 0x822057F0 PC1.2 0x004CB5B0 PC1.1 0x004C34E0 PC1.0 0x004C34D0 XB1.0 ?.
    void AttachSounds(bool abAttach);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D1E40 XB1.2.1 0x8220DCA0 PC1.2 0x004D1E90 PC1.1 0x004C9BB0 PC1.0 0x004C9D10 XB1.0 ?.
    void SetCollisionGeometryDisplay(bool abTF);
    // Pushes a camera to the Havok visual debugger.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D4EB0 XB1.2.1 0x8220D868 PC1.2 0x004D4F20 PC1.1 0x004C9810 PC1.0 0x004C9970 XB1.0 ?.
    void UpdateHavokCamera(class NiCamera* apCamera);
    // Creates the Havok world of an interior cell and registers its trap listener.
    // Adds the map markers of the cell to a list.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CB520 XB1.2.1 0x82235298 PC1.2 0x004CB540 PC1.1 0x004C3470 PC1.0 0x004C3460 XB1.0 ?.
    void AddMapMarkersToList(BSSimpleList<TESObjectREFR*>* apList);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetDataAmbient();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetDataDirectional();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetDataFog();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetTempPublic();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9980 XB1.2.1 ? PC1.2 0x004C9980 PC1.1 0x004C09A0 PC1.0 0x004C08A0 XB1.0 ?.
    UInt32 GetDataDirectionalXY();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C99A0 XB1.2.1 ? PC1.2 0x004C99A0 PC1.1 0x004C09C0 PC1.0 0x004C08C0 XB1.0 ?.
    UInt32 GetDataDirectionalZ();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9A60 XB1.2.1 ? PC1.2 0x004C9A60 PC1.1 0x004C0A80 PC1.0 0x004C0980 XB1.0 ?.
    float GetDataClipDist();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA990 XB1.2.1 ? PC1.2 0x004CA9B0 PC1.1 0x004C0CF0 PC1.0 0x004C0BF0 XB1.0 ?.
    SInt32 GetOwnershipRank();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9F90 XB1.2.1 ? PC1.2 0x004C9FA0 PC1.1 0x004C16C0 PC1.0 0x004C15D0 XB1.0 ?.
    void SetHasTempData(bool abHasTempData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9860 XB1.2.1 ? PC1.2 0x004C9860 PC1.1 0x004C0800 PC1.0 0x004C0700 XB1.0 ?.
    void SetTempPublic(bool abPublic);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA6F0 XB1.2.1 ? PC1.2 0x004CA720 PC1.1 0x004C2520 PC1.0 0x004C2430 XB1.0 ?.
    bool GetOblivion();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CCE00 XB1.2.1 ? PC1.2 0x004CCE30 PC1.1 0x004C1870 PC1.0 0x004C1780 XB1.0 ?.
    float GetNorthRotation();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9AC0 XB1.2.1 ? PC1.2 0x004C9AC0 PC1.1 0x004C0AE0 PC1.0 0x004C09E0 XB1.0 ?.
    void SetDataCoord(SInt32 aiX, SInt32 aiY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA430 XB1.2.1 0x82202350 PC1.2 0x004CA460 PC1.1 0x004C2360 PC1.0 0x004C2240 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CCD60 XB1.2.1 0x8220E718 PC1.2 0x004CCD90 PC1.1 0x004C1830 PC1.0 0x004C1740 XB1.0 ?.
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9FC0 XB1.2.1 0x8220C700 PC1.2 0x004C9FD0 PC1.1 0x004C16F0 PC1.0 0x004C1600 XB1.0 ?.
    virtual bool SetFormEditorID(const char* apEditorID);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D2690 XB1.2.1 0x8220E5E0 PC1.2 0x004D26E0 PC1.1 0x004C5900 PC1.0 0x004C59A0 XB1.0 ?.
    virtual void Revert(UInt32 mask);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CC5D0 XB1.2.1 0x8220A930 PC1.2 0x004CC5F0 PC1.1 0x004C1540 PC1.0 0x004C1440 XB1.0 ?.
    virtual bool FindInFileFast(TESFile* apFile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CDEC0 XB1.2.1 0x82201D18 PC1.2 0x004CDF10 PC1.1 0x004C6E90 PC1.0 0x004C6EE0 XB1.0 ?.
    virtual bool SavesBefore(FORM* apGroupFORM);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CDC90 XB1.2.1 0x822019A0 PC1.2 0x004CDCE0 PC1.1 0x004C6C60 PC1.0 0x004C6CB0 XB1.0 ?.
    virtual bool SavesBefore(TESForm* form);                                              // 0D
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CE0A0 XB1.2.1 0x822024B8 PC1.2 0x004CE0F0 PC1.1 0x004C6FA0 PC1.0 0x004C7040 XB1.0 ?.
    virtual bool BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly); // 2F
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CE1A0 XB1.2.1 0x82202638 PC1.2 0x004CE1F0 PC1.1 0x004C70A0 PC1.0 0x004C7140 XB1.0 ?.
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);         // 30

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D56A0 XB1.2.1 0x82201F10 PC1.2 0x004D5710 PC1.1 0x004CCC70 PC1.0 0x004CCE00 XB1.0 ?.
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, NiTPointerMap<TESForm*, TESForm*>* apCopyMap);
    // Sets the worldspace of the cell.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D3A00 XB1.2.1 0x82205F40 PC1.2 0x004D3A70 PC1.1 0x004CAEF0 PC1.0 0x004CB040 XB1.0 ?.
    void AssignPersistentRefsToCellsInWorld(TESWorldSpace* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CD960 XB1.2.1 0x822016C8 PC1.2 0x004CD9B0 PC1.1 0x004C6940 PC1.0 0x004C6990 XB1.0 ?.
    virtual void InitItem();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CD600 XB1.2.1 0x82201140 PC1.2 0x004CD650 PC1.1 0x004C1F50 PC1.0 0x004C1DC0 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D2230 XB1.2.1 0x8220E1D8 PC1.2 0x004D2280 PC1.1 0x004C9C20 PC1.0 0x004C9D80 XB1.0 ?.
    virtual void LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags);
    // Names unknown.
    // Records the file offset of the cell's child group.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9D20 XB1.2.1 ? PC1.2 0x004C9D30 PC1.1 0x004C1340 PC1.0 0x004C1240 XB1.0 ?.
    void SetTempDataOffset(UInt32 aiOffset);
    // Sets the worldspace of an exterior cell.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9D00 XB1.2.1 ? PC1.2 0x004C9D10 PC1.1 0x004C1330 PC1.0 0x004C1230 XB1.0 ?.
    void SetWorldSpace(TESWorldSpace* newWorldSpace);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CC540 XB1.2.1 ? PC1.2 0x004CC560 PC1.1 0x004C14B0 PC1.0 0x004C13B0 XB1.0 ?.
    bool IsPointInCellExterior(const NiPoint3& pos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9820 XB1.2.1 ? PC1.2 0x004C9820 PC1.1 0x004C07B0 PC1.0 0x004C06B0 XB1.0 ?.
    bool GetFakeExterior();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CAF90 XB1.2.1 ? PC1.2 0x004CAFB0 PC1.1 0x004C2860 PC1.0 0x004C2770 XB1.0 ?.
    TESClimate* GetClimate();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004440C0 XB1.2.1 0x82164038 PC1.2 0x00444360 PC1.1 0x0043E4E0 PC1.0 0x0043E4F0 XB1.0 ?.
    bhkWorld* GetBHKWorld();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CE3C0 XB1.2.1 0x822033C8 PC1.2 0x004CE410 PC1.1 0x004C2540 PC1.0 0x004C2450 XB1.0 ?.
    TESObjectLAND* GetLand();
protected:
    // Out-of-line exterior / interior data getters. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C98A0 XB1.2.1 0x82202A20 PC1.2 0x004C98A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    EXTERIOR_DATA* GetExteriorData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C98B0 XB1.2.1 0x82202A40 PC1.2 0x004C98B0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    INTERIOR_DATA* GetInteriorData();
public:
    // Interior ambient, directional and fog colours as floats. Names unknown.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C98C0 XB1.2.1 ? PC1.2 0x004C98C0 PC1.1 0x004C08E0 PC1.0 0x004C07E0 XB1.0 ?.
    void GetDataAmbientColor(NiColor& apColor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9920 XB1.2.1 ? PC1.2 0x004C9920 PC1.1 0x004C0940 PC1.0 0x004C0840 XB1.0 ?.
    void GetDataDirectionalColor(NiColor& apColor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C99C0 XB1.2.1 ? PC1.2 0x004C99C0 PC1.1 0x004C09E0 PC1.0 0x004C08E0 XB1.0 ?.
    void GetDataFogColor(NiColor& apColor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9A20 XB1.2.1 ? PC1.2 0x004C9A20 PC1.1 0x004C0A40 PC1.0 0x004C0940 XB1.0 ?.
    float GetDataFogNearPlane();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9A40 XB1.2.1 ? PC1.2 0x004C9A40 PC1.1 0x004C0A60 PC1.0 0x004C0960 XB1.0 ?.
    float GetDataFogFarPlane();
    // Hands the subspace references of the cell to a worldspace.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CB980 XB1.2.1 ? PC1.2 0x004CB9A0 PC1.1 0x004C3880 PC1.0 0x004C3870 XB1.0 ?.
    void AddSubSpacesToWorld(class TESWorldSpace* apWorld);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9D30 XB1.2.1 ? PC1.2 0x004C9D40 PC1.1 0x004C1350 PC1.0 0x004C1250 XB1.0 ?.
    void SetInteriorOffset(UInt32 auiOffset);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9AE0 XB1.2.1 0x822034C0 PC1.2 0x004C9AE0 PC1.1 0x004C1020 PC1.0 0x004C0F20 XB1.0 ?.
    void SetLand(TESObjectLAND* newLand);
    // Shared with TESGrass::GetUnderwaterState.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004AF170 XB1.2.1 ? PC1.2 0x004C9B10 PC1.1 F0x004A7450 PC1.0 F0x004A75D0 XB1.0 ?.
    TESPathGrid* GetPathGrid();
    // Squared distance from a position to the cell bounds.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9DA0 XB1.2.1 0x8220A380 PC1.2 0x004C9DB0 PC1.1 0x004C1370 PC1.0 0x004C1270 XB1.0 ?.
    float GetDistanceFromPoint(const NiPoint3& aPos);
    // Runs a callback on the references near a point; false once the callback stops.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CBC20 XB1.2.1 0x82207FC8 PC1.2 0x004CBC40 PC1.1 0x004C3FA0 PC1.0 0x004C4040 XB1.0 ?.
    bool EnumReferencesCloseToPoint(const NiPoint3& aPoint1, float afRadius1, const NiPoint3& aPoint2, float afRadius2,
        bool (*apfnEnumFunc)(TESObjectREFR*, intptr_t), intptr_t aiEnumData);
    // Replaces the path grid, deleting the old one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9B10 XB1.2.1 0x82203530 PC1.2 0x004C9B20 PC1.1 0x004C1050 PC1.0 0x004C0F50 XB1.0 ?.
    void SetPathGrid(TESPathGrid* apGrid);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CD000 XB1.2.1 0x8220FD20 PC1.2 0x004CD030 PC1.1 0x004C6490 PC1.0 0x004C6530 XB1.0 ?.
    void UpdateTrees();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CFF80 XB1.2.1 ? PC1.2 0x004CFFD0 PC1.1 0x004CBAC0 PC1.0 0x004CBC10 XB1.0 ?.
    void GetLocalMapTexturePath(BSStringT<char>& apPath);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D0100 XB1.2.1 ? PC1.2 0x004D0150 PC1.1 0x004CBC20 PC1.0 0x004CBD90 XB1.0 ?.
    void GetInteriorLocalMapTextureName(BSStringT<char>& apPath, SInt32 aiX, SInt32 aiY);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D0040 XB1.2.1 ? PC1.2 0x004D0090 PC1.1 0x004CBB70 PC1.0 0x004CBCC0 XB1.0 ?.
    void GetExteriorLocalMapTextureName(BSStringT<char>& apPath);
    // Dumps the local map texture to Data\Textures\Maps.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D1130 XB1.2.1 - PC1.2 0x004D1180 PC1.1 0x004CBE60 PC1.0 0x004CBFF0 XB1.0 -.
    void WriteExteriorLocalMapTextureToFile(class BSRenderedTexture* apTexture);
    // Renders the local map of an exterior cell.
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x004D1A90 XB1.2.1 0x8220CDF0 PC1.2 0x004D1AE0 PC1.1 0x004C5360 PC1.0 0x004C5400 XB1.0 ?.
    void DetachTrees(float afMinSize, float afMaxSize);
protected:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004D0190 XB1.2.1 0x822091A0 PC1.2 0x004D01E0 PC1.1 0x004C4540 PC1.0 0x004C45E0 XB1.0 ?.
    NiPointer<BSRenderedTexture> TakeLocalMapPicture(class NiCamera* apCamera);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D06C0 XB1.2.1 0x822097B0 PC1.2 0x004D0710 PC1.1 0x004C82D0 PC1.0 0x004C83A0 XB1.0 ?.
    NiPointer<BSRenderedTexture> TakeExteriorLocalMapPicture();
protected:
    // Renders one local map tile of an interior cell.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D4DC0 XB1.2.1 ? PC1.2 0x004D4E30 PC1.1 0x004C94B0 PC1.0 0x004C9610 XB1.0 ?.
    void DetachHavok();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D41A0 XB1.2.1 0x822090A0 PC1.2 0x004D4210 PC1.1 0x004CBCA0 PC1.0 0x004CBE30 XB1.0 ?.
    NiPointer<NiTexture> GetExteriorLocalMapTexture();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D4250 XB1.2.1 0x82209120 PC1.2 0x004D42C0 PC1.1 0x004CBD80 PC1.0 0x004CBF10 XB1.0 ?.
    NiPointer<NiTexture> GetInteriorLocalMapTexture(SInt32 aiX, SInt32 aiY);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CCE20 XB1.2.1 0x8220E898 PC1.2 0x004CCE50 PC1.1 0x004C1890 PC1.0 0x004C17A0 XB1.0 ?.
    void AdjustCoordForNorthRotation(const NiPoint3& aStartCoord, NiPoint3& aOutCoord, bool abClockwise);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D35D0 XB1.2.1 0x82204458 PC1.2 0x004D3640 PC1.1 0x004CA850 PC1.0 0x004CA9B0 XB1.0 ?.
    void AddReference(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CECD0 XB1.2.1 0x822060E8 PC1.2 0x004CED20 PC1.1 0x004C3950 PC1.0 0x004C3940 XB1.0 ?.
    void RemoveReference(TESObjectREFR* ref);

    // Music type at a position, cached per cell and position.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CAD00 XB1.2.1 0x822036B8 PC1.2 0x004CAD20 PC1.1 0x004C25D0 PC1.0 0x004C24E0 XB1.0 ?.
    CELL_MUSIC_TYPE GetMusicType(NiPoint3* apLoc);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C97E0 XB1.2.1 ? PC1.2 0x004C97E0 PC1.1 0x004C0770 PC1.0 0x004C0670 XB1.0 ?.
    void SetCellFlags(char cVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9880 XB1.2.1 ? PC1.2 0x004C9880 PC1.1 0x004C0830 PC1.0 0x004C0730 XB1.0 ?.
    bool GetPublicState();
    // Cell state, references and extra data accessors.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetState(CELL_STATE aeState) { cCellState = (UInt8)aeState; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CELL_STATE GetState() { return (CELL_STATE)this->cCellState; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetLoaded() { return cCellState == CS_LOADED; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAttaching() { return cCellState == CS_ATTACHING; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAttached() { return cCellState == CS_ATTACHED; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetUnloading() { return cCellState == CS_UNLOADING; }
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ExtraDataList* GetExtra() { return &ExtraData; }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class CellMopp* GetCellMopp() { return this->ExtraData.GetCellMopp(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool HasReferences();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetReferenceCount() { return this->listReferences.ItemsInList(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPersistentCell();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9890 XB1.2.1 ? PC1.2 0x004C9890 PC1.1 0x004C0850 PC1.0 0x004C0750 XB1.0 ?.
    bool GetHideLand();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9F80 XB1.2.1 ? PC1.2 0x004C9F90 PC1.1 0x004C16B0 PC1.0 0x004C15C0 XB1.0 ?.
    bool GetHasTempData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9D10 XB1.2.1 0x82208370 PC1.2 0x004C9D20 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetTempDataOffset();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CAFF0 XB1.2.1 ? PC1.2 0x004CB010 PC1.1 0x004C1140 PC1.0 0x004C1040 XB1.0 ?.
    SInt32 GetCanopyShadowMask(class NiRenderedTexture*& apOutTex, struct _D3DLOCKED_RECT*& apOutRect);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CCED0 XB1.2.1 0x8220E970 PC1.2 0x004CCF00 PC1.1 0x004C1960 PC1.0 0x004C1870 XB1.0 ?.
    SeenData* GetSeenData();
    // Finds the seen-data block of an interior section, optionally creating it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CCEE0 XB1.2.1 0x8220FB70 PC1.2 0x004CCF10 PC1.1 0x004C1970 PC1.0 0x004C1880 XB1.0 ?.
    class IntSeenData* GetIntSeenSection(SInt32 aiSectionX, SInt32 aiSectionY, bool abCreate);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CABC0 XB1.2.1 0x822031F0 PC1.2 0x004CABE0 PC1.1 0x004C0F00 PC1.0 0x004C0E00 XB1.0 ?.
    bool CheckifTrespassing(Actor* apActor);

protected:
    union
    {
        char cCellFlags;            // 24 DATA, 1 = interior. Name src: OR PDB
        struct
        {
            UInt8 bInterior : 1;  // Name src: inferred
            UInt8 bHasWater : 1;  // Name src: inferred
            UInt8 bCantTravelFrom : 1;  // Name src: inferred
            UInt8 bHideLand : 1; // bit 3: 2006 GetHideLand / GetOblivion. Name src: inferred
            UInt8 bHasTempData : 1;  // Name src: inferred
            UInt8 bPublic : 1;  // Name src: inferred
            UInt8 bTempPublic : 1;  // Name src: inferred
            UInt8 bFakeExterior : 1;  // Name src: inferred
        };
    };
    char cCellGameFlags;                     // 25. Name src: OR PDB
    char cCellState;                // 26 CELL_STATE. Name src: OR PDB
public:
    UInt8 pad27;                    // 27. Name src: inferred
protected:
    ExtraDataList ExtraData;        // 28. Name src: OR PDB
    union                           // 3C
    {
        void* pCellData;            // Name src: OR PDB
        INTERIOR_DATA* lighting;     // interior (XCLL). Name src: inferred
        EXTERIOR_DATA* coords;    // exterior (XCLC). Name src: inferred
    };
    TESObjectLAND* pCellLand;       // 40. Name src: OR PDB
    TESPathGrid* pCellGrid;         // 44. Name src: OR PDB
    BSSimpleList<TESObjectREFR*> listReferences; // 48. Name src: OR PDB
    union                           // 50: same slot in Get/SetWorldSpace and SetTempDataOffset (interior flag picks)
    {
        TESWorldSpace* pWorldSpace;  // exterior. Name src: OR PDB
        UInt32 iTempDataOffset;      // interior. Name src: OR PDB
    };
    NiPointer<NiNode> spCell3D;               // 54. Name src: OR PDB
public:
    // FUNCTION PC1.2.1 0x004D55E0 XB1.2.1 0x822006C0 PC1.2 0x004D5650 PC1.1 0x004CCC50 PC1.0 0x004CCDE0 XB1.0 ?.
    TESObjectCELL();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void ClearOptimizationDataForCell(TESObjectCELL* apCell);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SendRefIDToResetInSave(TESObjectREFR* apRef);
public:
    // FUNCTION PC1.2.1 0x004D32C0 XB1.2.1 0x82200720 PC1.2 0x004D3330 PC1.1 0x004CA2D0 PC1.0 0x004CA430 XB1.0 ?.
    virtual ~TESObjectCELL();
    // Unloads the cell data before destruction.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CED70 XB1.2.1 0x822061F0 PC1.2 0x004CEDC0 PC1.1 0x004C39F0 PC1.0 0x004C39E0 XB1.0 ?.
    void ClearRefList();

    // File offset of an interior cell's record. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetInteriorOffset();
    // Out-of-line grid getters that check for interiors. Names unknown.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9A80 XB1.2.1 0x82202B40 PC1.2 0x004C9A80 PC1.1 0x004C0AA0 PC1.0 0x004C09A0 XB1.0 ?.
    SInt32 GetDataX();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9AA0 XB1.2.1 0x82202B70 PC1.2 0x004C9AA0 PC1.1 0x004C0AC0 PC1.0 0x004C09C0 XB1.0 ?.
    SInt32 GetDataY();

    // Finds the ground height under a position.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D1E10 XB1.2.1 ? PC1.2 0x004D1E60 PC1.1 0x004C5530 PC1.0 0x004C55D0 XB1.0 ?.
    bool GetLandHeight(const NiPoint3& pos, float& height);
    // Label of the exterior block or interior block group of the cell.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA5F0 XB1.2.1 0x82202810 PC1.2 0x004CA620 PC1.1 0x004C2420 PC1.0 0x004C2330 XB1.0 ?.
    UInt32 GetGroupBlockKey();
    // Label of the block group the cell is saved in.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA640 XB1.2.1 0x82202890 PC1.2 0x004CA670 PC1.1 0x004C2470 PC1.0 0x004C2380 XB1.0 ?.
    UInt32 GetGroupSubBlockKey();
protected:
    // Writes the child groups (references, path grid, land) of the cell.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CD3B0 XB1.2.1 0x82200DE0 PC1.2 0x004CD400 PC1.1 0x004C6710 PC1.0 0x004C6760 XB1.0 ?.
    void SaveReferences(TESFile* apFile);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CB9E0 XB1.2.1 0x82206028 PC1.2 0x004CBA00 PC1.1 0x004C38E0 PC1.0 0x004C38D0 XB1.0 ?.
    void AddFurnitureToList(BSSimpleList<TESObjectREFR*>* apList);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D4310 XB1.2.1 0x8220AA18 PC1.2 0x004D4380 PC1.1 0x004CC050 PC1.0 0x004CC1E0 XB1.0 ?.
    bool LoadAllTempData();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D1340 XB1.2.1 0x8220ABD0 PC1.2 0x004D1390 PC1.1 0x004C8D50 PC1.0 0x004C8E20 XB1.0 ?.
    bool LoadTempDataFromFile(TESFile* apFile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CEE90 XB1.2.1 0x82206660 PC1.2 0x004CEEE0 PC1.1 0x004C3C60 PC1.0 0x004C3C50 XB1.0 ?.
    void DetermineCOCPlacement(NiPoint3& aOutPos, NiPoint3& aOutRot);
protected:
    // GLOBAL PC1.2.1 0x00B35C24 XB1.2.1 ? PC1.2 0x00B35C24 PC1.1 0x00AF3414 PC1.0 0x00ADB194 XB1.0 ?. Name src: OR PDB
    static NiPointer<bhkWorldM> spExteriorWorld;
    // Moves the exterior world origin.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CCCC0 XB1.2.1 ? PC1.2 0x004CCCF0 PC1.1 0x004C54C0 PC1.0 0x004C5560 XB1.0 ?.
    static void MoveExteriorWorld(NiPoint3& arCenter);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsParentForm();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D5E30 XB1.2.1 0x822078D0 PC1.2 0x004D5EA0 PC1.1 0x004CB590 PC1.0 0x004CB6E0 XB1.0 ?.
    static bool EnumReferencesCloseToPointFromInterior(TESObjectCELL* apStartInt, const NiPoint3& aPoint1, float afRadius1, const NiPoint3& aPoint2, float afRadius2, bool (*apfnEnumFunc)(TESObjectREFR*, intptr_t), intptr_t aiEnumData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D2D00 XB1.2.1 0x8220F390 PC1.2 0x004D2D50 PC1.1 0x004C5FF0 PC1.0 0x004C6090 XB1.0 ?.
    static SInt32 GetSeenValue(const NiPoint3& aCoord);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D5000 XB1.2.1 0x8220D970 PC1.2 0x004D5070 PC1.1 0x004C9920 PC1.0 0x004C9A80 XB1.0 ?.
    static bhkWorldM* CreateWorld(NiPoint3& arCenter);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CC1A0 XB1.2.1 0x8220A4E0 PC1.2 0x004CC1C0 PC1.1 0x004C4A60 PC1.0 0x004C4B00 XB1.0 ?.
    float GetScaleBasedOnLocation(TESRegionPoint* apTest, REGION_DATA_ID aID, class TESRegionObjectBase* apObjectBase);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D0C20 XB1.2.1 0x82209E30 PC1.2 0x004D0C70 PC1.1 0x004C8850 PC1.0 0x004C8920 XB1.0 ?.
    NiPointer<BSRenderedTexture> TakeInteriorLocalMapPicture(SInt32 aiSectionX, SInt32 aiSectionY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D4790 XB1.2.1 0x8220C1E8 PC1.2 0x004D4800 PC1.1 0x004CC7F0 PC1.0 0x004CC980 XB1.0 ?.
    TESObjectREFR* CreateLootBagAtRef(TESObjectREFR* apRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D4A20 XB1.2.1 0x8220CF80 PC1.2 0x004D4A90 PC1.1 0x004C9120 PC1.0 0x004C9280 XB1.0 ?.
    void InitHavok();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D43F0 XB1.2.1 0x8220B8B8 PC1.2 0x004D4460 PC1.1 0x004CC470 PC1.0 0x004CC600 XB1.0 ?.
    static bool LoadDistant3DFromTESFile(TESFile* apFile, TESWorldSpace* apWorld, SInt16 asCellX, SInt16 asCellY, NiTPointerMap<TESBoundObject*, DISTANT_3D_DATA*>* apDataMap);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D16D0 XB1.2.1 0x8220B450 PC1.2 0x004D1720 PC1.1 - PC1.0 - XB1.0 ?.
    static bool LoadDistant3DFromExternalFile(BSFile* apFile, NiTPointerMap<TESBoundObject*, DISTANT_3D_DATA*>* apDataMap, GridDistant::LoadType aiWhatToLoad);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 form: builds the DistantLOD file name from the world and cell and opens the file itself.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004CC130 PC1.0 0x004CC2C0 XB1.0 ?.
    static bool LoadDistant3DFromExternalFile(TESWorldSpace* apWorld, SInt16 asCellX, SInt16 asCellY, NiTPointerMap<TESBoundObject*, DISTANT_3D_DATA*>* apDataMap, GridDistant::LoadType aiWhatToLoad);
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ExtraDataList* GetExtraDataList() { return &ExtraData; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bhkWorldM* ExteriorWorld() { return spExteriorWorld; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESObjectREFR*>* GetRefList() { return &listReferences; }
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CCCE0 XB1.2.1 ? PC1.2 0x004CCD10 PC1.1 0x004C5510 PC1.0 0x004C55B0 XB1.0 ?.
    static void UpdateExteriorWorld(float afTime);
public:
    // Name src: FNV PDB. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004CB070 XB1.2.1 0x82204FB8 PC1.2 0x004CB090 PC1.1 0x004C2FE0 PC1.0 0x004C2FD0 XB1.0 ?.
    static TESObjectREFR* PickRandomTeleportDoorInSpace(TESForm* apDoorSpace, TESForm* apTargetSpace, TESObjectREFR** appOutBackUp);
};

// File offset of an interior cell's record.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 TESObjectCELL::GetInteriorOffset()
{
    return lighting ? lighting->iInteriorOffset : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESObjectCELL::GetPersistentCell()
{
    if (GetFormFlags() & 0x400)
        return true;
    return false;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESObjectCELL::SetWaterHeight(float afWaterHeight)
{
    ExtraData.SetWaterHeight(afWaterHeight);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00441800 XB1.2.1 0x82163FE0 PC1.2 0x00441AA0 PC1.1 0x0043B8D0 PC1.0 0x0043B8F0 XB1.0 ?.
inline NiNode* TESObjectCELL::QuadNodeChild(UInt32 aiIndex, TESObjectCELL::QUADNODECHILD aeIndex)
{
    NiNode* node = QuadNode(aiIndex);
    if (node)
        return (NiNode*)node->GetAt(aeIndex);
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004440C0 XB1.2.1 0x82164038 PC1.2 0x00444360 PC1.1 0x0043E4E0 PC1.0 0x0043E4F0 XB1.0 ?.
inline bhkWorld* TESObjectCELL::GetBHKWorld()
{
    return GetInterior() ? (bhkWorld*)ExtraData.GetBHKWorld() : TESObjectCELL::spExteriorWorld;
}

#endif
