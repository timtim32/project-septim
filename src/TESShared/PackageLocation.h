// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/PackageLocation.h).
#ifndef TESSHARED_PACKAGELOCATION_H
#define TESSHARED_PACKAGELOCATION_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/Package.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"

// Enum src: OR PDB
// Type location src: inferred.
enum PACK_LOC_TYPE
{
    PLT_NONE = -1,
    PLT_REFERENCE = 0,
    PLT_CELL = 1,
    PLT_CURRLOC = 2,
    PLT_EDITORLOC = 3,
    PLT_OBJECT = 4,
    PLT_TYPE = 5,
};

class TESObjectCELL;
class TESObjectREFR;

class TESForm;

// Where a package takes place (PLDT).
// Type location src: OR PDB.
// CLASS PackageLocation. Name src: OR PDB
class PackageLocation
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // FUNCTION PC1.2.1 0x005696B0 XB1.2.1 ? PC1.2 0x00569630 PC1.1 0x0055CDF0 PC1.0 0x0055D440 XB1.0 ?.
    PackageLocation();
    // Copies another location.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00569840 XB1.2.1 0x822C3230 PC1.2 0x005697C0 PC1.1 0x0055CF80 PC1.0 0x0055D5D0 XB1.0 ?.
    void Copy(PackageLocation* other, bool force);
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x005696C0 XB1.2.1 ? PC1.2 0x00569640 PC1.1 0x0055CE00 PC1.0 0x0055D450 XB1.0 ?.
    PackageLocation(PACK_LOC_FILE* apPLFile);
    // Resets the location rather than freeing anything.
    // FUNCTION PC1.2.1 0x00569730 XB1.2.1 ? PC1.2 0x005696B0 PC1.1 0x0055CE70 PC1.0 0x0055D4C0 XB1.0 ?.
    ~PackageLocation();
    // Resolves the object form ID.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00569AB0 XB1.2.1 ? PC1.2 0x00569A30 PC1.1 0x0055D490 PC1.0 0x0055DAE0 XB1.0 ?.
    void InitLoadGame();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00569750 XB1.2.1 0x822C31A0 PC1.2 0x005696D0 PC1.1 0x0055CE90 PC1.0 0x0055D4E0 XB1.0 ?.
    void SetLocType(PACK_LOC_TYPE newType);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005697F0 XB1.2.1 ? PC1.2 0x00569770 PC1.1 0x0055CF30 PC1.0 0x0055D580 XB1.0 ?.
    void SetLocReference(TESObjectREFR* reference);
    // Reference of a type 0 location, else null.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005697E0 XB1.2.1 0x822C3210 PC1.2 0x00569760 PC1.1 0x0055CF20 PC1.0 0x0055D570 XB1.0 ?.
    TESObjectREFR* GetLocReference();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00569740 XB1.2.1 ? PC1.2 0x005696C0 PC1.1 0x0055CE80 PC1.0 0x0055D4D0 XB1.0 ?.
    PACK_LOC_TYPE GetLocType();
    // Cell of a type 1 location, else null.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00569800 XB1.2.1 ? PC1.2 0x00569780 PC1.1 0x0055CF40 PC1.0 0x0055D590 XB1.0 ?.
    TESObjectCELL* GetLocCell();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00569810 XB1.2.1 ? PC1.2 0x00569790 PC1.1 0x0055CF50 PC1.0 0x0055D5A0 XB1.0 ?.
    void SetLocCell(TESObjectCELL* apCell);
    // Sets the radius unless the location is none or type 1.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005697C0 XB1.2.1 ? PC1.2 0x00569740 PC1.1 0x0055CF00 PC1.0 0x0055D550 XB1.0 ?.
    void SetRadius(UInt32 newRadius);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00569CF0 XB1.2.1 0x822C36D8 PC1.2 0x00569C70 PC1.1 0x0055D3B0 PC1.0 0x0055DA00 XB1.0 ?.
    void SaveGame();
    // Reads the location from the save game.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00569A40 XB1.2.1 0x822C37D8 PC1.2 0x005699C0 PC1.1 0x0055D420 PC1.0 0x0055DA70 XB1.0 ?.
    void LoadGame();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00569B20 XB1.2.1 0x822C3550 PC1.2 0x00569AA0 PC1.1 0x0055D1B0 PC1.0 0x0055D800 XB1.0 ?.
    void InitItem(TESForm* apOwner);
    // Writes the PLDT subrecord.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00569AD0 XB1.2.1 ? PC1.2 0x00569A50 PC1.1 0x0055D160 PC1.0 0x0055D7B0 XB1.0 ?.
    void Save();
    // Returns true when the locations differ.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00569940 XB1.2.1 ? PC1.2 0x005698C0 PC1.1 0x0055D090 PC1.0 0x0055D6E0 XB1.0 ?.
    bool Compare(PackageLocation* other);
    // Radius, or 0 for none and type 1.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005697A0 XB1.2.1 ? PC1.2 0x00569720 PC1.1 0x0055CEE0 PC1.0 0x0055D530 XB1.0 ?.
    UInt32 GetRadius();
    // Stores the object when the location is of that type. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLocObject(TESForm* apObj);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLocObjectType(PACKAGE_OBJECT_TYPE aeType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00569A20 XB1.2.1 ? PC1.2 0x005699A0 PC1.1 0x0055D390 PC1.0 0x0055D9E0 XB1.0 ?.
    UInt16 GetSaveSize();
    // Whether the location type is above 3 (an object, object ID or object type).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00569A10 XB1.2.1 ? PC1.2 0x00569990 PC1.1 0x0055D380 PC1.0 0x0055D9D0 XB1.0 ?.
    bool IsLocationGeneric();
    // Object form of a type 4 location.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00569820 XB1.2.1 ? PC1.2 0x005697A0 PC1.1 0x0055CF60 PC1.0 0x0055D5B0 XB1.0 ?.
    TESForm* GetLocObject();
    // Object type of a type 5 location.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00569830 XB1.2.1 ? PC1.2 0x005697B0 PC1.1 0x0055CF70 PC1.0 0x0055D5C0 XB1.0 ?.
    PACKAGE_OBJECT_TYPE GetLocObjectType();

private:
    char eLocType;             // 00 0xFF = none. Name src: OR PDB
public:
    UInt8 pad01;                    // 01. Name src: inferred
    UInt8 pad02;                    // 02. Name src: inferred
    UInt8 pad03;                    // 03. Name src: inferred
private:
    UInt32 iRad;                  // 04. Name src: OR PDB
    union
    {
        TESForm* pObject;                 // 08 form or form ID, by type. Name src: OR PDB
        PACKAGE_OBJECT_TYPE eObjType;     // 08. Name src: OR PDB
        TESObjectREFR* pRef;              // 08. Name src: OR PDB
        TESObjectCELL* pCell;             // 08. Name src: OR PDB
        TESForm* pLocForm;                // 08. Name src: OR PDB
    };
};

#endif
