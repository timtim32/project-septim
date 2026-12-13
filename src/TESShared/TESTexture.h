// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESTexture.h).
#ifndef TESSHARED_TESTEXTURE_H
#define TESSHARED_TESTEXTURE_H

#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSString.h"

class TESFile;

class TESForm;
class Actor;
class TESObjectREFR;
class NiAVObject;
// Type location src: OR PDB.
// CLASS TESTexture. Name src: EXE
class TESTexture : public BaseFormComponent
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend void LoadSkyLayerTexture(NiAVObject* apLayer, const TESTexture* apTexture, void* apCallback, bool abHide);
    friend class AlchemyMenu;
    friend class BSFaceGenManager;
    friend class MagicMenu;
    friend class SigilStoneMenu;
    friend class TESCreature;
    friend class TESRace;
    friend class TESRegionDataLandscape;
    friend class TESWaterForm;
public:
    // Writes the texture path subrecord.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00470070 XB1.2.1 0x82198DB8 PC1.2 0x0046FF70 PC1.1 0x00469410 PC1.0 0x00469510 XB1.0 ?.
    void Save(CHUNK_ID type);
    // Reads the texture path from the current subrecord.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004700E0 XB1.2.1 0x82198E48 PC1.2 0x0046FFE0 PC1.1 0x004695B0 PC1.0 0x004696B0 XB1.0 ?.
    static void LoadTextureChunk(TESTexture* apTexture, TESFile* apFile);
    // Whether a subrecord type is the texture path (ICON).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046FF00 XB1.2.1 ? PC1.2 0x0046FE00 PC1.1 0x004693F0 PC1.0 0x004694F0 XB1.0 ?.
    static bool IsTextureChunk(CHUNK_ID auiChunkID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046FF20 XB1.2.1 0x821990F0 PC1.2 0x0046FE20 PC1.1 0x00469660 PC1.0 0x00469760 XB1.0 ?.
    static const char* GetAsNormalFile(BSStringT<char>& arNormalFile, const char* apTextureName);
#ifdef XENON
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821991C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static const char* GetAsSpecularFile(BSStringT<char>* apSpecularFile, const char* apTextureName);
#endif
    
    // FUNCTION PC1.2.1 0x0046FFD0 XB1.2.1 0x82198D60 PC1.2 0x0046FED0 PC1.1 0x00469700 PC1.0 0x00469800 XB1.0 ?.
    TESTexture();
    // FUNCTION PC1.2.1 0x00470040 XB1.2.1 ? PC1.2 0x0046FF40 PC1.1 0x00469760 PC1.0 0x00469860 XB1.0 ?.
    ~TESTexture();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTextureName(const char* apName) { TextureName.Set(apName, 0); }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x005A6A20 XB1.2.1 ? PC1.2 F0x005A68F0 PC1.1 F0x00429B60 PC1.0 F0x0050D630 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00470170 XB1.2.1 0x82198ED0 PC1.2 0x00470070 PC1.1 0x00469620 PC1.0 0x00469720 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004701B0 XB1.2.1 0x82198F40 PC1.2 0x004700B0 PC1.1 0x00469480 PC1.0 0x00469580 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004702B0 XB1.2.1 0x821990C8 PC1.2 0x004701B0 PC1.1 0x00469790 PC1.0 0x00469890 XB1.0 ?.
    virtual const char* GetAsNormalFile(BSStringT<char>& arNormalFile) const;          // 04
#ifdef XENON
    // Xbox only (slot 5; the PC build has no specular maps). Name src: FNV PDB
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821991A0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual const char* GetAsSpecularFile(BSStringT<char>* apSpecularFile);
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046FF10 XB1.2.1 0x82199278 PC1.2 F0x0046C9A0 PC1.1 0x00469400 PC1.0 0x00469500 XB1.0 ?.
    virtual char* GetDefaultPath() const;                         // 05

    // Length of the texture path.
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x00449190 XB1.2.1 ? PC1.2 F0x00449370 PC1.1 F0x004432C0 PC1.0 F0x00418900 XB1.0 ?.
    UInt32 GetPathLength();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetTextureName() const { return TextureName.String() ? TextureName.m_data : ""; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetTextureNameLength() const { return TextureName.Length(); }
    // Name src: OR PDB
    static UInt32 GetTextureNameLength(TESForm*);
    // Icon file of an item: its texture, or the biped icon of a reference.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004702D0 XB1.2.1 0x82199288 PC1.2 0x004701D0 PC1.1 0x00469570 PC1.0 0x00469670 XB1.0 ?.
    static const char* GetTextureName(TESForm* apForm, TESObjectREFR* apRef);

protected:
    BSStringT<char> TextureName; // 04. Name src: OR PDB
};

#endif
