// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESDescription.h).
#ifndef TESSHARED_TESDESCRIPTION_H
#define TESSHARED_TESDESCRIPTION_H

#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSString.h"

class TESForm;
class TESDescription;
class TESFile;

// Descriptions are not kept in memory: the text of the last one requested is read
// from the plugin file into one shared string.

// Thread-local flag that suppresses loading descriptions from disk.

// Type location src: OR PDB.
// CLASS TESDescription. Name src: EXE
class TESDescription : public BaseFormComponent
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    // GLOBAL PC1.2.1 0x00B33C04 XB1.2.1 ? PC1.2 0x00B33C04 PC1.1 0x00AEDD44 PC1.0 0x00AD7A8C XB1.0 ?. Name src: OR PDB
    static TESDescription* pCurrentDescription;
    // GLOBAL PC1.2.1 0x00B33C08 XB1.2.1 ? PC1.2 0x00B33C08 PC1.1 0x00AEDD80 PC1.0 0x00AD7A90 XB1.0 ?. Name src: OR PDB
    static BSStringT<char> cDescription;
public:
    // Writes the description of the given type.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046A440 XB1.2.1 0x82191988 PC1.2 0x0046A300 PC1.1 0x00463F00 PC1.0 0x00463F50 XB1.0 ?.
    static void SaveDescriptionData(TESDescription* apDescription, CHUNK_ID aeChunkID);
    // Records where the description is in the plugin.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046A390 XB1.2.1 ? PC1.2 0x0046A250 PC1.1 0x00463EE0 PC1.0 0x00463F30 XB1.0 ?.
    static void LoadDescriptionData(TESDescription* apDescription, TESFile* apFile);
    
    // Writes the DESC subrecord.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046A700 XB1.2.1 ? PC1.2 0x0046A5C0 PC1.1 0x004640B0 PC1.0 0x00464100 XB1.0 ?.
    void TESDescription::Save();

    // FUNCTION PC1.2.1 0x0046A400 XB1.2.1 0x821918D8 PC1.2 0x0046A2C0 PC1.1 0x00464210 PC1.0 0x00464260 XB1.0 ?.
    TESDescription();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046A360 XB1.2.1 0x82191938 PC1.2 0x0046A220 PC1.1 0x00464080 PC1.0 0x004640D0 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ClearDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046A3B0 XB1.2.1 0x82191A78 PC1.2 0x0046A270 PC1.1 0x004640C0 PC1.0 0x00464110 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046A4E0 XB1.2.1 0x82191B10 PC1.2 0x0046A3A0 PC1.1 0x00463F90 PC1.0 0x00463FE0 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046A710 XB1.2.1 0x82191CA0 PC1.2 0x0046A5D0 PC1.1 0x00464250 PC1.0 0x004642A0 XB1.0 ?.
    virtual const char* GetDescription(TESForm* apForm, CHUNK_ID aeChunk);   // 04

    // Reads the text into cDescription unless it is already there.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046A5F0 XB1.2.1 0x82191D30 PC1.2 0x0046A4B0 PC1.1 0x00464110 PC1.0 0x00464160 XB1.0 ?.
    void LoadDescription(TESForm* owner, CHUNK_ID chunkID);
    // Length of the loaded text; descriptions share one cache.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetDescriptionLength() { return cDescription.Length(); }
    // Name src: OR PDB
    static UInt32 GetDescriptionLength(TESForm*);
    // Text of the shared description cache. Name src: inferred

private:
    UInt32 lFileOffset;      // 04 offset of the description in the plugin file. Name src: OR PDB
};

#endif
