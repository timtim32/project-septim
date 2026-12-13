// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionPointList.h).
#ifndef TESSHARED_TESREGIONPOINTLIST_H
#define TESSHARED_TESREGIONPOINTLIST_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/RegionSystem/TESRegionDataList.h"
#include "TESShared/TESForm.h"

class TESFile;

class TESRegionPoint;

// One area (RPLI/RPLD) of a region.
// Type location src: OR PDB.
// CLASS TESRegionPointList. Name src: OR PDB
class TESRegionPointList
{
public:
    struct ScaleResult;
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6DE0 XB1.2.1 ? PC1.2 0x004A6C20 PC1.1 0x0049F680 PC1.0 0x0049F7B0 XB1.0 ?.
    TESRegionPointList(bool arg);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A6D70 XB1.2.1 ? PC1.2 F0x006A2B90 PC1.1 F0x0068B340 PC1.0 F0x0066ACA0 XB1.0 ?.
    void SetDistanceInsideAtMax(UInt32 aiDistance);
    // Out of line; shares its code with other +0x20 getters.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004B2360 XB1.2.1 ? PC1.2 F0x004A6BB0 PC1.1 F0x00771C90 PC1.0 0x0049F7A0 XB1.0 ?.
    UInt32 GetDistanceInsideAtMax() const;
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6F40 XB1.2.1 0x821D63D0 PC1.2 0x004A6D80 PC1.1 0x0049F810 PC1.0 0x0049F940 XB1.0 ?.
    bool LoadPoints(TESFile* apFile);
    // FUNCTION PC1.2.1 0x004A76F0 XB1.2.1 0x821D6178 PC1.2 0x004A7530 PC1.1 0x0049FF70 PC1.0 0x004A00D0 XB1.0 ?.
    ~TESRegionPointList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A70B0 XB1.2.1 ? PC1.2 0x004A6EF0 PC1.1 0x0049F9B0 PC1.0 0x0049FAE0 XB1.0 ?.
    void Clear();

    // Writes the RPLI and RPLD subrecords.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6E20 XB1.2.1 0x821D6248 PC1.2 0x004A6C60 PC1.1 0x0049F6C0 PC1.0 0x0049F7F0 XB1.0 ?.
    void Save();
    // Whether the area has enough points.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A78A0 XB1.2.1 ? PC1.2 0x004A76E0 PC1.1 0x004A0100 PC1.0 0x004A0260 XB1.0 ?.
    bool Validate(bool arg);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004A7270 XB1.2.1 0x821D67D8 PC1.2 0x004A70B0 PC1.1 0x0049FB30 PC1.0 0x0049FC60 XB1.0 ?.
    bool SelfIntersects(bool arg);
    // Copies the points into target, or into a new area when target is null.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A77F0 XB1.2.1 0x821D6698 PC1.2 0x004A7630 PC1.1 0x004A0060 PC1.0 0x004A01C0 XB1.0 ?.
    TESRegionPointList* Copy(TESRegionPointList* target);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A7710 XB1.2.1 0x821D6558 PC1.2 0x004A7550 PC1.1 0x0049FF90 PC1.0 0x004A00F0 XB1.0 ?.
    bool Add(TESRegionPoint* apPoint, float afMaxDelta);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A7330 XB1.2.1 0x821D68D0 PC1.2 0x004A7170 PC1.1 0x0049FBF0 PC1.0 0x0049FD20 XB1.0 ?.
    bool IsInsideRegion(TESRegionPoint* apTest);

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A74E0 XB1.2.1 0x821D6B10 PC1.2 0x004A7320 PC1.1 0x0049FD60 PC1.0 0x0049FEC0 XB1.0 ?.
    float GetScaleBasedOnLocation(TESRegionPoint* apTest, float afDistInsideAtMax);
    // Cached bounds of the points, else scanned.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A7130 XB1.2.1 ? PC1.2 0x004A6F70 PC1.1 0x0049FA30 PC1.0 0x0049FB60 XB1.0 ?.
    float GetMinX();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A7180 XB1.2.1 ? PC1.2 0x004A6FC0 PC1.1 0x0049FA70 PC1.0 0x0049FBA0 XB1.0 ?.
    float GetMaxX();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A71D0 XB1.2.1 ? PC1.2 0x004A7010 PC1.1 0x0049FAB0 PC1.0 0x0049FBE0 XB1.0 ?.
    float GetMinY();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A7220 XB1.2.1 ? PC1.2 0x004A7060 PC1.1 0x0049FAF0 PC1.0 0x0049FC20 XB1.0 ?.
    float GetMaxY();

#ifdef VIBLIVION
    uintptr_t uiHeadPoint;          // 00. Match BSSimpleList<TESRegionPoint*>::m_item size on x64 so m_pkNext does not alias pLastScaleResult
    uintptr_t uiHeadNext;           // 08. Match BSSimpleList<TESRegionPoint*>::m_pkNext
#else
    UInt32 uiHeadPoint;             // 00. Name src: inferred
    UInt32 uiHeadNext;              // 04. Name src: inferred
#endif
protected:
    // Member names src: OR PDB.
    ScaleResult* pLastScaleResult;  // 08. Name src: OR PDB
    bool bOwnsPointMemory;          // 0C. Name src: OR PDB
public:
    UInt8 pad0D[3];                 // 0D. Name src: inferred
protected:
    NiPoint2 Minimums;              // 10. Name src: OR PDB
    NiPoint2 Maximums;              // 18. Name src: OR PDB
    UInt32 iDistanceInsideAtMax;    // 20. Name src: OR PDB
    UInt32 iCount;                  // 24. Name src: OR PDB
};

#endif
