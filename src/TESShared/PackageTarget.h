// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/PackageTarget.h).
#ifndef TESSHARED_PACKAGETARGET_H
#define TESSHARED_PACKAGETARGET_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/Package.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"

// Enum src: OR PDB
// Type location src: inferred.
enum PACK_TARG_TYPE
{
    PTT_NONE = -1,
    PTT_REFERENCE = 0,
    PTT_OBJECT = 1,
    PTT_TYPE = 2,
};

class TESObjectREFR;

class TESForm;

// What a package acts on (PTDT).
// Type location src: OR PDB.
// CLASS PackageTarget. Name src: OR PDB
class PackageTarget
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // FUNCTION PC1.2.1 0x00569E40 XB1.2.1 ? PC1.2 0x00569DC0 PC1.1 0x0055D590 PC1.0 0x0055DBE0 XB1.0 ?.
    PackageTarget();
    // Copies another target.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00569EF0 XB1.2.1 ? PC1.2 0x00569E70 PC1.1 0x0055D640 PC1.0 0x0055DC90 XB1.0 ?.
    void Copy(PackageTarget* other);
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A0A0 XB1.2.1 ? PC1.2 0x0056A020 PC1.1 0x0055DA20 PC1.0 0x0055E070 XB1.0 ?.
    PackageTarget(PACK_TARG_FILE* apPTFile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00569E90 XB1.2.1 ? PC1.2 0x00569E10 PC1.1 0x0055D5E0 PC1.0 0x0055DC30 XB1.0 ?.
    void SetTargType(PACK_TARG_TYPE type);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00569EC0 XB1.2.1 ? PC1.2 0x00569E40 PC1.1 0x0055D610 PC1.0 0x0055DC60 XB1.0 ?.
    void SetTargReference(TESObjectREFR* reference);
    // Sets the object of a type 1 (base object) target.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00569ED0 XB1.2.1 ? PC1.2 0x00569E50 PC1.1 0x0055D620 PC1.0 0x0055DC70 XB1.0 ?.
    void SetTargObject(TESForm* newObject);
    // Sets the object of a type 2 (object type) target.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00569EE0 XB1.2.1 ? PC1.2 0x00569E60 PC1.1 0x0055D630 PC1.0 0x0055DC80 XB1.0 ?.
    void SetTargObjectType(PACKAGE_OBJECT_TYPE newObject);
    // Shared with other setters of the field at 8.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTargValue(SInt32 aiValue);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A290 XB1.2.1 0x822C39C0 PC1.2 0x0056A210 PC1.1 0x0055D930 PC1.0 0x0055DF80 XB1.0 ?.
    void SaveGame();
    // Reads the target from the save game.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A020 XB1.2.1 0x822C3AC0 PC1.2 0x00569FA0 PC1.1 0x0055D9A0 PC1.0 0x0055DFF0 XB1.0 ?.
    void LoadGame();
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    ~PackageTarget();
    // Resolves the object form ID.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A080 XB1.2.1 ? PC1.2 0x0056A000 PC1.1 0x0055DA00 PC1.0 0x0055E050 XB1.0 ?.
    void InitLoadGame();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A140 XB1.2.1 ? PC1.2 0x0056A0C0 PC1.1 0x0055D7C0 PC1.0 0x0055DE10 XB1.0 ?.
    void InitItem(TESForm* apOwner);
    // Writes the PTDT subrecord.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A0F0 XB1.2.1 ? PC1.2 0x0056A070 PC1.1 0x0055D750 PC1.0 0x0055DDA0 XB1.0 ?.
    void Save();
    // Returns true when the targets differ.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00569F70 XB1.2.1 ? PC1.2 0x00569EF0 PC1.1 0x0055D6C0 PC1.0 0x0055DD10 XB1.0 ?.
    bool Compare(PackageTarget* apCompare);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A000 XB1.2.1 ? PC1.2 0x00569F80 PC1.1 0x0055D910 PC1.0 0x0055DF60 XB1.0 ?.
    UInt16 GetSaveSize();
    // Returns the reference of a reference target, or null.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00569E60 XB1.2.1 ? PC1.2 0x00569DE0 PC1.1 0x0055D5B0 PC1.0 0x0055DC00 XB1.0 ?.
    TESObjectREFR* GetTargReference();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00569E50 XB1.2.1 ? PC1.2 0x00569DD0 PC1.1 0x0055D5A0 PC1.0 0x0055DBF0 XB1.0 ?.
    PACK_TARG_TYPE GetTargType();
    // Returns the form of a type 1 (base object) target, or null.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00569E70 XB1.2.1 ? PC1.2 0x00569DF0 PC1.1 0x0055D5C0 PC1.0 0x0055DC10 XB1.0 ?.
    TESForm* GetTargObject();
    // Returns the object type of a type 2 target, or 0.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00569E80 XB1.2.1 ? PC1.2 0x00569E00 PC1.1 0x0055D5D0 PC1.0 0x0055DC20 XB1.0 ?.
    PACKAGE_OBJECT_TYPE GetTargObjectType();

private:
    UInt8 eTargType;               // 00. Name src: OR PDB
public:
    UInt8 pad01;                    // 01. Name src: inferred
    UInt16 pad02;                   // 02. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    SInt32 GetTargValue();

private:
    union
    {
        TESObjectREFR* pReference;        // 04 form, form ID or object type, by type. Name src: OR PDB
        TESForm* pObject;                 // 04. Name src: OR PDB
        TESForm* pRefOrObj;               // 04. Name src: OR PDB
        PACKAGE_OBJECT_TYPE eObjType;     // 04. Name src: OR PDB
    };
    SInt32 iValue;                   // 08. Name src: OR PDB
};

#endif
