// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESModel.h).
#ifndef TESSHARED_TESMODEL_H
#define TESSHARED_TESMODEL_H

#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSString.h"
#include "Types.h"
#include "BSShared/BSArchive.h"
#include "TESShared/TESTextureList.h"

// Archive entries of the textures a model uses (MODT / NIFT subrecords).
// Type location src: OR PDB.
// CLASS TESTextureList. Name src: OR PDB
class TESTextureList
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    friend class TESModel; // 1.0/1.1 TESModel::InitializeDataComponent zeroes the list in place
#endif
public:
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    // 1.0/1.1 zero the list in TESModel::InitializeDataComponent instead.
    TESTextureList() {}
#else
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    TESTextureList() : cTextureCount(0), pTextureOffsetArray(0) {}
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D480 XB1.2.1 ? PC1.2 0x0046D360 PC1.1 - PC1.0 - XB1.0 ?.
    ~TESTextureList() { ClearData(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D450 XB1.2.1 0x821963C0 PC1.2 0x0046D330 PC1.1 - PC1.0 - XB1.0 ?.
    bool ClearData();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D610 XB1.2.1 0x82196420 PC1.2 0x0046D4F0 PC1.1 - PC1.0 - XB1.0 ?.
    void LoadFromBuffer(BSHashData* apBuffer, UInt32 aiCount, TESForm* apParentForm, const char* apModelName);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D750 XB1.2.1 0x82196518 PC1.2 0x0046D630 PC1.1 - PC1.0 - XB1.0 ?.
    void Load(TESFile* apFile, TESForm* apParentForm, const char* apModelName);
#endif

protected:
    UInt8 cTextureCount;                        // 00. Name src: OR PDB
public:
    UInt8 pad01[3];                             // 01. Name src: inferred
protected:
    BSFileEntry** pTextureOffsetArray;          // 04. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetTextureCount() { return cTextureCount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSFileEntry** GetTextureOffsetArray() { return pTextureOffsetArray; }
};

class TESFile;
class TESForm;
class TESBoundObject;
class TESObject;

// Type location src: OR PDB.
// CLASS TESModel. Name src: EXE
class TESModel : public BaseFormComponent
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class TESObjectREFR;
    friend class BSFaceGenManager;
    friend class BSTreeManager;
    friend class BoundItemEffect;
    friend class InvisibilityEffect;
    friend class MagicProjectile;
    friend class Precipitation;
    friend class ModelLoader;
    friend class QueuedMagicItem;
    friend class QueuedModel;
    friend class QueuedTreeModel;
    friend class Script;
    friend class TES;
    friend class TESBipedModelForm;
    friend class TESCreature;
    friend class TESDataHandler;
    friend class TESRace;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetModelBoundSize(float a) { fBoundSize = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00449190 XB1.2.1 ? PC1.2 0x00449370 PC1.1 0x004432C0 PC1.0 0x00418900 XB1.0 ?.
    UInt32 GetModelLength() const;
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046DA90 XB1.2.1 0x821961B8 PC1.2 0x0046D970 PC1.1 0x00467320 PC1.0 0x00467380 XB1.0 ?.
    static UInt32 GetModelLength(TESForm* apObj);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D5C0 XB1.2.1 0x82196328 PC1.2 0x0046D4A0 PC1.1 0x004670D0 PC1.0 0x00467130 XB1.0 ?.
    static const float GetModelBoundSize(TESForm* apObj);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float GetModelBoundSize() { return fBoundSize; }
    // Writes the model subrecords with the given types.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D8B0 XB1.2.1 0x82195D68 PC1.2 0x0046D790 PC1.1 0x00467120 PC1.0 0x00467180 XB1.0 ?.
    void Save(CHUNK_ID aeModelID, CHUNK_ID aeBoundID, CHUNK_ID aeTextureID);
    // Reads one of the model subrecords.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046DB00 XB1.2.1 0x82195E50 PC1.2 0x0046D9E0 PC1.1 0x00467190 PC1.0 0x004671F0 XB1.0 ?.
    static void LoadModelChunk(TESModel* apModel, TESFile* apFile);
    // Whether a subrecord type is a model path (MODL, MODB, MODT).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D3D0 XB1.2.1 ? PC1.2 0x0046D2B0 PC1.1 0x00466E90 PC1.0 0x00466ED0 XB1.0 ?.
    static bool IsModelChunk(CHUNK_ID aChunk);
    // Reads the MODT hash subrecord.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D940 XB1.2.1 0x82195F40 PC1.2 0x0046D820 PC1.1 0x00466EB0 PC1.0 0x00466EF0 XB1.0 ?.
    static void LoadModelTextureChunk(TESModel* apModel, TESFile* apFile);
    
    // FUNCTION PC1.2.1 0x0046D7E0 XB1.2.1 0x82195B28 PC1.2 0x0046D6C0 PC1.1 0x004673C0 PC1.0 0x00467440 XB1.0 ?.
    TESModel();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D4A0 XB1.2.1 0x82195BF8 PC1.2 0x0046D380 PC1.1 0x00467390 PC1.0 0x004673F0 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D4D0 XB1.2.1 0x82195CA0 PC1.2 0x0046D3B0 PC1.1 0x00466DF0 PC1.0 0x00466E30 XB1.0 ?.
    virtual void ClearDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D570 XB1.2.1 0x82195FB8 PC1.2 0x0046D450 PC1.1 0x00467030 PC1.0 0x00467090 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D980 XB1.2.1 0x82196030 PC1.2 0x0046D860 PC1.1 0x00467220 PC1.0 0x00467280 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* apCompareFC);
    // FUNCTION PC1.2.1 0x0046D850 XB1.2.1 0x82195C40 PC1.2 0x0046D730 PC1.1 0x00467420 PC1.0 0x004674A0 XB1.0 ?.
    virtual ~TESModel();                                          // 04
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00412AB0 XB1.2.1 0x82124DC0 PC1.2 0x00412B40 PC1.1 0x00412390 PC1.0 0x00412540 XB1.0 ?.
    virtual const char* GetModel() const;                               // 05
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E080 XB1.2.1 0x82197D08 PC1.2 0x0046DF70 PC1.1 0x004677A0 PC1.0 0x00467420 XB1.0 ?.
    virtual void SetModel(const char* apModel);                   // 06
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D4F0 XB1.2.1 0x82195CA8 PC1.2 0x0046D3D0 PC1.1 0x00466E10 PC1.0 0x00466E50 XB1.0 ?.
    void GetDistantModelName(char* apModelName);
    // Writes the distant model path of a form that has a model.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D540 XB1.2.1 ? PC1.2 0x0046D420 PC1.1 0x00466E60 PC1.0 0x00466EA0 XB1.0 ?.
    static void GetDistantModelName(char* apModelName, TESForm* apForm);
    // Returns the model path of an object for loading.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046D3F0 XB1.2.1 0x82196280 PC1.2 0x0046D2D0 PC1.1 0x00467080 PC1.0 0x004670E0 XB1.0 ?.
    static const char* GetModel(TESForm* apObj);

protected:
    BSStringT<char> cModel;      // 04. Name src: OR PDB
    float fBoundSize;       // 0C. Name src: OR PDB
    TESTextureList TextureList;   // 10. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESTextureList* GetTextureList() { return &TextureList; }
};

#endif
