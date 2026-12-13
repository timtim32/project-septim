// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/MapMarkerData.h).
#ifndef TESSHARED_MAPMARKERDATA_H
#define TESSHARED_MAPMARKERDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/TESFullName.h"
#include "Types.h"

// Enum src: OR PDB
// Type location src: inferred.
enum MARKER_TYPE
{
    MARKER_NONE = 0,
    MARKER_CAMP = 1,
    MARKER_CAVE = 2,
    MARKER_CITY = 3,
    MARKER_ELVENRUIN = 4,
    MARKER_FORTRUIN = 5,
    MARKER_MINE = 6,
    MARKER_MOUNTAIN = 7,
    MARKER_TAVERN = 8,
    MARKER_SETTLEMENT = 9,
    MARKER_DAEDRICSHRINE = 10,
    MARKER_OBLIVIONGATE = 11,
    MARKER_DOOR = 12,
    MARKER_COUNT = 13,
};

class TESFile;

// Name, flags and icon type of a map marker.
// Type location src: OR PDB.
// CLASS MapMarkerData. Name src: OR PDB
class MapMarkerData
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlags(UInt8 a) { cFlags = a; }
    // FUNCTION PC1.2.1 0x0042B3F0 XB1.2.1 ? PC1.2 0x0042B200 PC1.1 0x00429B80 PC1.0 0x00429C70 XB1.0 ?.
    MapMarkerData();
    // Folded with the other TESFullName destructors.
    // FUNCTION PC1.2.1 F0x005A6A20 XB1.2.1 ? PC1.2 F0x005A68F0 PC1.1 0x00429B60 PC1.0 F0x0050D630 XB1.0 ?.
    ~MapMarkerData();
    // Whether the marker differs from another.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B2D0 XB1.2.1 ? PC1.2 0x0042B0E0 PC1.1 - PC1.0 - XB1.0 ?.
    bool Compare(MapMarkerData* apCompare);
    // Writes the map marker subrecords.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B380 XB1.2.1 ? PC1.2 0x0042B190 PC1.1 0x00429AF0 PC1.0 0x00429C00 XB1.0 ?.
    void Save();
    // Copies another marker.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B2A0 XB1.2.1 ? PC1.2 0x0042B0B0 PC1.1 0x00429A10 PC1.0 0x00429B20 XB1.0 ?.
    void Copy(MapMarkerData* other);
    // Reads the XMRK subrecords.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B200 XB1.2.1 0x82140F98 PC1.2 0x0042B010 PC1.1 0x00429970 PC1.0 0x00429A80 XB1.0 ?.
    bool Load(TESFile* file);
    // Whether the marker is shown on the map (flag 1).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B310 XB1.2.1 ? PC1.2 0x0042B120 PC1.1 0x00429A80 PC1.0 0x00429B90 XB1.0 ?.
    bool GetVisible();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B320 XB1.2.1 ? PC1.2 0x0042B130 PC1.1 0x00429A90 PC1.0 0x00429BA0 XB1.0 ?.
    void SetVisible(bool abSet);
    // Whether the player can fast travel to the marker (flag 2).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B340 XB1.2.1 ? PC1.2 0x0042B150 PC1.1 0x00429AB0 PC1.0 0x00429BC0 XB1.0 ?.
    bool GetTravelLoc();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B350 XB1.2.1 ? PC1.2 0x0042B160 PC1.1 0x00429AC0 PC1.0 0x00429BD0 XB1.0 ?.
    void SetTravelLoc(bool abVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B370 XB1.2.1 ? PC1.2 0x0042B180 PC1.1 0x00429AE0 PC1.0 0x00429BF0 XB1.0 ?.
    MARKER_TYPE GetMarkerType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetLocationName() { return LocationName.GetFullName(); }

    TESFullName LocationName; // 00. Name src: OR PDB
private:
    UInt8 cFlags;        // 0C. Name src: OR PDB
public:
    UInt8 pad0D;        // 0D. Name src: inferred
private:
    UInt16 sType;        // 0E. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetFlags() { return this->cFlags; }
};

#endif
