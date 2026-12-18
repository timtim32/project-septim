// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/GridDistant.h).
#ifndef TESSHARED_GRIDDISTANT_H
#define TESSHARED_GRIDDISTANT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/GridArray.h"
#include "Types.h"

class BSFadeNode;
class NiAVObject;
class NiNode;

// One slot of the distant LOD grid.
// Type location src: OR PDB.
struct GridDistant
{
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum LoadType
    {
        LOAD_NOTHING = 0,
        LOAD_TREES = 1,
        LOAD_OBJECTS = 2,
        LOAD_BOTH = 4,
    };
    bool bAttached;                   // 00. Name src: OR PDB
    bool bHasTrees;                   // 01. Name src: OR PDB
    NiPointer<NiNode> spNode;   // 04. Name src: OR PDB
    SInt32 iX;                      // 08. Name src: OR PDB
    SInt32 iY;                      // 0C. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS GridDistantArray. Name src: EXE
class GridDistantArray : public GridArray
{
    friend class DistantLODShader;
    friend class DistantLODLoader;
    friend class QueuedTreeBillboard;
    friend class TESTerrainLODManager;
protected:
    // GLOBAL PC1.2.1 0x00B2C338 XB1.2.1 ? PC1.2 0x00B271A8 PC1.1 0x00AE758C PC1.0 0x00AD2048 XB1.0 ?. Name src: OR PDB
    static float fFadeEnd;
    // GLOBAL PC1.2.1 0x00B2C334 XB1.2.1 ? PC1.2 0x00B271A4 PC1.1 0x00AE7588 PC1.0 0x00AD2044 XB1.0 ?. Name src: OR PDB
    static float fFadeStart;
    // GLOBAL PC1.2.1 0x00B3441C XB1.2.1 ? PC1.2 0x00B3441C PC1.1 0x00AEF224 PC1.0 0x00AD84F4 XB1.0 ?. Name src: OR PDB
    static UInt32 iGridDistantTreeRange;
    // GLOBAL PC1.2.1 0x00B34418 XB1.2.1 ? PC1.2 0x00B34418 PC1.1 0x00AEF220 PC1.0 0x00AD84F0 XB1.0 ?. Name src: OR PDB
    static UInt32 iGridDistantCount;
    // GLOBAL PC1.2.1 0x00B34424 XB1.2.1 0x82AF1C28 PC1.2 0x00B34424 PC1.1 0x00AEF2A8 PC1.0 0x00AD8578 XB1.0 ?. Name src: OR PDB
    static NiPointer<NiNode> spDistant3DNode;
public:
    // Rebuilds the distant grid for a worldspace.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00483D60 XB1.2.1 0x821AF988 PC1.2 0x00483B80 PC1.1 0x0047CBA0 PC1.0 0x0047CD10 XB1.0 ?.
    void UpdateDistant3DForWorld(class TESWorldSpace* apWorld);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Asks the file loader to preload the archive entry of a cell's DistantLOD\<world>_<x>_<y>.lod (of
    // the parent world when there is one).
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0047CA80 PC1.0 0x0047CBF0 XB1.0 ?.
    void RequestDistantLODEntry(class TESWorldSpace* apWorld, SInt32 aiX, SInt32 aiY);
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00483850 XB1.2.1 ? PC1.2 0x00483670 PC1.1 0x0047C4D0 PC1.0 0x0047C610 XB1.0 ?.
    static UInt32 GetCurrentGridCount();
    // Drops the distant LOD while the player is in an interior (the out-of-memory handler's cell pass); empty on PC.
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 0x821B0048 PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    void UnloadAll();
#ifdef XENON
    // Set once UnloadAll dropped the LOD; the next exterior rebuilds it.
    // GLOBAL PC1.2.1 - XB1.2.1 0x82AF129B PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
    static bool bLODUnloaded;
#endif
    // FUNCTION PC1.2.1 0x00483AA0 XB1.2.1 0x821AF3F8 PC1.2 0x004838C0 PC1.1 0x0047C9B0 PC1.0 0x0047CB20 XB1.0 ?.
    virtual ~GridDistantArray();
    // FUNCTION PC1.2.1 0x004838F0 XB1.2.1 0x821AF170 PC1.2 0x00483710 PC1.1 0x0047C830 PC1.0 0x0047C9A0 XB1.0 ?.
    GridDistantArray();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00483B60 XB1.2.1 0x821AF4F8 PC1.2 0x00483980 PC1.1 0x0047C560 PC1.0 0x0047C6D0 XB1.0 ?.
    virtual bool SetCenter(SInt32 aiX, SInt32 aiY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00483630 XB1.2.1 0x821AF550 PC1.2 0x00483450 PC1.1 0x0047C320 PC1.0 0x0047C460 XB1.0 ?.
    virtual void Detach(UInt32 aiX, UInt32 aiY);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00483680 XB1.2.1 0x821AF5C0 PC1.2 0x004834A0 PC1.1 0x0047C590 PC1.0 0x0047C700 XB1.0 ?.
    virtual void ClearItem(UInt32 aiX, UInt32 aiY);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00483B90 XB1.2.1 0x821AF6E8 PC1.2 0x004839B0 PC1.1 0x0047C660 PC1.0 0x0047C7D0 XB1.0 ?.
    virtual void MoveItem(UInt32 aiX1, UInt32 aiY1, UInt32 aiX2, UInt32 aiY2);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00483BF0 XB1.2.1 0x821AF758 PC1.2 0x00483A10 PC1.1 0x0047C6C0 PC1.0 0x0047C830 XB1.0 ?.
    virtual void SwapItem(UInt32 aiX1, UInt32 aiY1, UInt32 aiX2, UInt32 aiY2);
    // Copies an item into a grid slot, or clears the slot for a null item.
    // Inlined; no PC body.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    GridDistant* Get(UInt32 aiX, UInt32 aiY) { return &pGridDistantA[iDimension * aiX + aiY]; }
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00483870 XB1.2.1 0x821B00D8 PC1.2 0x00483690 PC1.1 0x0047C4F0 PC1.0 0x0047C630 XB1.0 ?.
    void Set(UInt32 aiX, UInt32 aiY, GridDistant* apItem);
    // Whether a grid slot lies inside the loaded LOD range.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004837C0 XB1.2.1 ? PC1.2 0x004835E0 PC1.1 0x0047C3E0 PC1.0 0x0047C520 XB1.0 ?.
    bool IsGridCoordWithinTreeRange(UInt32 aiX, UInt32 aiY);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsGridCoordDistant(UInt32 auiX, UInt32 auiY);
    // Culls or shows the LOD nodes of the loaded center of the grid.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00483CD0 XB1.2.1 0x821AF8A8 PC1.2 0x00483AF0 PC1.1 0x0047C7A0 PC1.0 0x0047C910 XB1.0 ?.
    void SetLocalDLODCellsCulled(bool abCulled);
#ifdef VIBLIVION
    // Harness DumpLOD: what is drawn around the player, read from the scene graph. Per loaded cell its distant LOD
    // node (attached, culled), every far model drawn within afRadius of the player, and the nearest full models with
    // or without their 3D. A far model drawn inside the loaded cells is the "low LOD house up close" case.
    void HarnessDump(float afRadius, void (*apLog)(const char*));
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00483750 XB1.2.1 0x821AF810 PC1.2 0x00483570 PC1.1 0x0047C370 PC1.0 0x0047C4B0 XB1.0 ?.
    void UpdateEmptyIndexes();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00483590 XB1.2.1 ? PC1.2 0x004833B0 PC1.1 0x0047C470 PC1.0 0x0047C5B0 XB1.0 ?.
    static void InitLODFadeNodeRange(BSFadeNode* apNode);

    // GLOBAL PC1.2.1 0x00B34410 XB1.2.1 ? PC1.2 0x00B34410 PC1.1 0x00AEF218 PC1.0 0x00AD84E8 XB1.0 ?. Name src: inferred
    static float fLODFadeNear;
    // GLOBAL PC1.2.1 0x00B34414 XB1.2.1 ? PC1.2 0x00B34414 PC1.1 0x00AEF21C PC1.0 0x00AD84EC XB1.0 ?. Name src: inferred
    static float fLODFadeFar;
protected:
    // GLOBAL PC1.2.1 0x00B34420 XB1.2.1 ? PC1.2 0x00B34420 PC1.1 0x00AEF228 PC1.0 0x00AD84F8 XB1.0 ?. Name src: OR PDB
    static bool bIsCitySpace;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004835D0 XB1.2.1 ? PC1.2 0x004833F0 PC1.1 0x0047C4A0 PC1.0 0x0047C5E0 XB1.0 ?.
    static void UpdateCityFlag(TESWorldSpace* apSourceWorld, TESWorldSpace* apTargetWorld);

protected:
    GridDistant* pGridDistantA;         // 10. Name src: OR PDB
};

#endif
