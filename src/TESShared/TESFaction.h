// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESFaction.h).
#ifndef TESSHARED_TESFACTION_H
#define TESSHARED_TESFACTION_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESNPCDef.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESReactionForm.h"
#include "TESShared/TESTexture.h"

// One rank of a faction (RNAM, MNAM, FNAM, INAM).
// Type location src: inferred.
// CLASS RANK_DATA. Name src: OR PDB
struct RANK_DATA
{
    // FUNCTION PC1.2.1 0x0051F570 XB1.2.1 ? PC1.2 0x0051F7B0 PC1.1 0x005145F0 PC1.0 0x00514B70 XB1.0 ?.
    RANK_DATA();
    // FUNCTION PC1.2.1 0x0051F2D0 XB1.2.1 ? PC1.2 0x0051F510 PC1.1 0x00514580 PC1.0 0x00514B00 XB1.0 ?.
    ~RANK_DATA();

    BSStringT<char> cMaleRankTitle;             // 00. Name src: OR PDB
    BSStringT<char> cFemaleRankTitle;           // 08. Name src: OR PDB
    TESTexture TextureInsignia;            // 10. Name src: OR PDB
};

// Type location src: FNV PDB.
// CLASS FACTION_DATA. Name src: OR PDB
struct FACTION_DATA
{
    char cFlags;          // 00. Name src: OR PDB
};

// Faction (FACT). Names follow xOBSE.
// Type location src: OR PDB.
// CLASS TESFaction. Name src: EXE
class TESFaction : public TESForm, public TESFullName, public TESReactionForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // FUNCTION PC1.2.1 0x0051F820 XB1.2.1 0x8226E938 PC1.2 0x0051FA60 PC1.1 0x005146F0 PC1.0 0x00514C70 XB1.0 ?.
    TESFaction();
    // Sets the reaction towards a form, marking the change.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F0C0 XB1.2.1 ? PC1.2 0x0051F300 PC1.1 0x00513F50 PC1.0 0x005144D0 XB1.0 ?.
    void SetFactionReaction(TESFaction* apTarget, SInt32 aiReaction);
    // Reaction towards a form.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F0B0 XB1.2.1 ? PC1.2 0x0051F2F0 PC1.1 0x00513F40 PC1.0 0x005144C0 XB1.0 ?.
    SInt32 GetFactionReaction(TESFaction* pFaction);
    // Adds to the reaction towards a form, marking the change.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F0F0 XB1.2.1 ? PC1.2 0x0051F330 PC1.1 0x00513F80 PC1.0 0x00514500 XB1.0 ?.
    void ModFactionReaction(TESFaction* apTarget, SInt32 aiDelta);
    // Adds an empty rank and returns its index.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F760 XB1.2.1 0x8226F7C0 PC1.2 0x0051F9A0 PC1.1 0x00514650 PC1.0 0x00514BD0 XB1.0 ?.
    SInt32 AddRankData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F120 XB1.2.1 0x8226F8B0 PC1.2 0x0051F360 PC1.1 0x00513FB0 PC1.0 0x00514530 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 aiFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F190 XB1.2.1 0x8226F9A8 PC1.2 0x0051F3D0 PC1.1 0x00514010 PC1.0 0x00514590 XB1.0 ?.
    virtual void LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F160 XB1.2.1 0x8226F938 PC1.2 0x0051F3A0 PC1.1 0x00513FE0 PC1.0 0x00514560 XB1.0 ?.
    virtual void SaveGame(UInt32 aiFlags);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F290 XB1.2.1 0x8226F288 PC1.2 0x0051F4D0 PC1.1 0x00513F10 PC1.0 0x00514490 XB1.0 ?.
    virtual void InitItem();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051FCC0 XB1.2.1 0x8226EAA8 PC1.2 0x0051FF00 PC1.1 0x00514B90 PC1.0 0x00515110 XB1.0 ?.
    virtual void ClearData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F090 XB1.2.1 0x8226EA90 PC1.2 0x0051F2E0 PC1.1 0x00513F00 PC1.0 0x00514480 XB1.0 ?.
    virtual void InitializeData();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F2C0 XB1.2.1 0x8226FA20 PC1.2 0x0051F500 PC1.1 0x00514050 PC1.0 0x005145D0 XB1.0 ?.
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F3C0 XB1.2.1 0x8226ECE8 PC1.2 0x0051F600 PC1.1 0x00514170 PC1.0 0x005146F0 XB1.0 ?.
    virtual void Save();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051FB50 XB1.2.1 0x8226F638 PC1.2 0x0051FD90 PC1.1 0x00514A20 PC1.0 0x00514FA0 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F8C0 XB1.2.1 0x8226EF48 PC1.2 0x0051FB00 PC1.1 0x00514790 PC1.0 0x00514D10 XB1.0 ?.
    virtual bool Load(TESFile* apFile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F5E0 XB1.2.1 0x8226F2D8 PC1.2 0x0051F820 PC1.1 0x00514310 PC1.0 0x00514890 XB1.0 ?.
    virtual bool Compare(TESForm* apCompare);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetHidden();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetEvil() { return (data.cFlags & 0x2) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSpecialCombat();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPCExpelled() { return (data.cFlags & 0x8) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPCExpelled(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPCSteal();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPCSteal(bool abSet) { if (abSet) data.cFlags |= 0x10; else data.cFlags &= ~0x10; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPCAttack();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPCAttack(bool abSet) { if (abSet) data.cFlags |= 0x20; else data.cFlags &= ~0x20; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPCMurder();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPCMurder(bool abSet) { if (abSet) data.cFlags |= 0x40; else data.cFlags &= ~0x40; }
    // Sets the flag and marks it changed for the save.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPCMurderChanged(bool abSet) { SetPCMurder(abSet); AddChange(4); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPCAttackChanged(bool abSet) { SetPCAttack(abSet); AddChange(4); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPCStealChanged(bool abSet) { SetPCSteal(abSet); AddChange(4); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPCSubmitAuthority();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPCSubmitAuthority(bool abSet);
protected:
    // Frees the rank names.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051FB00 XB1.2.1 0x8226EAE0 PC1.2 0x0051FD40 PC1.1 0x005149C0 PC1.0 0x00514F40 XB1.0 ?.
    void ClearRankDataList();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F210 XB1.2.1 0x8226EC20 PC1.2 0x0051F450 PC1.1 0x005140A0 PC1.0 0x00514620 XB1.0 ?.
    const char* GetRankName(SEX aiSex, RANK_DATA* apRankData);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F1D0 XB1.2.1 ? PC1.2 0x0051F410 PC1.1 0x00514060 PC1.0 0x005145E0 XB1.0 ?.
    RANK_DATA* GetRankData(SInt32 aiRank);
public:
    // Name of a rank index for a sex.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F350 XB1.2.1 ? PC1.2 0x0051F590 PC1.1 0x00514560 PC1.0 0x00514AE0 XB1.0 ?.
    const char* GetRankName(SInt32 aiRank, SEX aiSex);
    // Insignia texture path of a rank index, or null when it has none.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F370 XB1.2.1 ? PC1.2 0x0051F5B0 PC1.1 0x00514120 PC1.0 0x005146A0 XB1.0 ?.
    const char* GetRankInsignia(SInt32 aiRank);
    // Folded with TESCombatStyle::GetIdleMaxTime.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetCrimeGoldMultiplier();
    
    // FUNCTION PC1.2.1 0x0051FCD0 XB1.2.1 ? PC1.2 0x0051FF10 PC1.1 0x00514BA0 PC1.0 0x00515120 XB1.0 ?.
    virtual ~TESFaction();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FACTION_DATA* GetData() { return &data; }

protected:
    FACTION_DATA data;              // 34. Name src: OR PDB
public:
    UInt8 pad35[3];                 // 35. Name src: inferred
protected:
    float fCrimeGoldMult;      // 38. Name src: OR PDB
    BSSimpleList<RANK_DATA*> m_rankDataList; // 3C. Name src: OR PDB
};

#endif
