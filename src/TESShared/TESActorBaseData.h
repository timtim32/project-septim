// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESActorBaseData.h).
#ifndef TESSHARED_TESACTORBASEDATA_H
#define TESSHARED_TESACTORBASEDATA_H

#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/Settings/Setting.h"

// Enum src: OR PDB
// Type location src: inferred.
enum PC_FACTION_FLAG
{
    PC_FACTIONFLAG_NONE = -1,
    PC_FACTIONFLAG_MURDER = 0,
    PC_FACTIONFLAG_ATTACK = 1,
    PC_FACTIONFLAG_STEAL = 2,
};

class TESLevItem;

class TESFaction;
class TESNPC;
class TESForm;

// GLOBAL PC1.2.1 0x00B371B0 XB1.2.1 0x82A7217C PC1.2 0x00B371B0 PC1.1 0x00AF6278 PC1.0 0x00ADD400 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sBloodParticleDefault;
// GLOBAL PC1.2.1 0x00B371C8 XB1.2.1 0x82A72194 PC1.2 0x00B371C8 PC1.1 0x00AF6120 PC1.0 0x00ADD2A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sBloodTextureDefault;

// ACBS subrecord of an actor base.
// Type location src: FNV PDB.
// CLASS ACTOR_BASE_DATA. Name src: OR PDB
struct ACTOR_BASE_DATA
{
    SInt32 iActorBaseFlags;         // 00. Name src: OR PDB
    UInt16 usSpellPoints;           // 04. Name src: OR PDB
    UInt16 usFatigue;               // 06. Name src: OR PDB
    UInt16 usBartergold;            // 08. Name src: OR PDB
    SInt16 sLevel;                  // 0A. Name src: OR PDB
    UInt16 sCalcLevelMin;           // 0C. Name src: OR PDB
    UInt16 sCalcLevelMax;           // 0E. Name src: OR PDB
#ifdef XENON
    // Xbox: byte-swaps the fields for the little-endian save.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Endian()
    {
        NiEndian::Swap32((char*)&iActorBaseFlags, 1);
        NiEndian::Swap16((char*)&usSpellPoints, 1);
        NiEndian::Swap16((char*)&usFatigue, 1);
        NiEndian::Swap16((char*)&usBartergold, 1);
        NiEndian::Swap16((char*)&sLevel, 1);
        NiEndian::Swap16((char*)&sCalcLevelMin, 1);
        NiEndian::Swap16((char*)&sCalcLevelMax, 1);
    }
#endif
};

// Type location src: FNV PDB.
// CLASS FACTION_RANK. Name src: OR PDB
struct FACTION_RANK
{
    TESFaction* pFaction;   // 00. Name src: OR PDB
    char cRank;             // 04. Name src: OR PDB
    UInt8 pad05[3];         // 05. Name src: inferred
};

// Stats and faction membership shared by NPC and creature bases.
// Virtual slots 04-0D and 0F/11 are not identified yet.
// Type location src: OR PDB.
// CLASS TESActorBaseData. Name src: EXE
class TESActorBaseData : public BaseFormComponent
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class HighProcess;
    friend class Actor;
    friend class Script;
    friend class TESNPC;
public:
    // Writes the ACBS and faction subrecords.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004673C0 XB1.2.1 0x8218DBE8 PC1.2 0x00467260 PC1.1 0x00460F70 PC1.0 0x00460F10 XB1.0 ?.
    void TESActorBaseData::Save();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlagBit(SInt32 aiFlag, bool abVal)
    {
        if (abVal)
            actorData.iActorBaseFlags |= aiFlag;
        else
            actorData.iActorBaseFlags &= ~aiFlag;
    }
    // Sets a flag bit and marks the component changed.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlag(UInt32 flag, bool set)
    {
        SetFlagBit(flag, set);
        AddChange(CHANGE_ACTOR_BASE_DATA);
    }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetFlagBit(SInt32 auiBit) { return (actorData.iActorBaseFlags & (1 << auiBit)) ? true : false; }
    // GetRunsInLow: the "no low level processing" flag (0x200) is clear.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetEssential() { return (actorData.iActorBaseFlags & (1 << 1)) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetRunsInLow() { return !((actorData.iActorBaseFlags & (1 << 9)) ? true : false); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetMatchesPCLevel() { return (actorData.iActorBaseFlags & (1 << 7)) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetRespawn() { return (actorData.iActorBaseFlags & (1 << 3)) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEssential(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRunsInLow(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82263D58 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMatchesPCLevel(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlags(SInt32 aiNewFlags) { actorData.iActorBaseFlags = aiNewFlags; AddChange(CHANGE_ACTOR_BASE_DATA); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetCalcLevelMin() { return actorData.sCalcLevelMin; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetCalcLevelMax() { return actorData.sCalcLevelMax; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCalcLevelMin(UInt16 asVal) { actorData.sCalcLevelMin = asVal; AddChange(CHANGE_ACTOR_BASE_DATA); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCalcLevelMax(UInt16 asVal) { actorData.sCalcLevelMax = asVal; AddChange(CHANGE_ACTOR_BASE_DATA); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool HasOwnCreatureSounds() { return (actorData.iActorBaseFlags & (1 << 8)) ? true : false; }
    
    // Actor level; with the PC level offset flag, relative to the player.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004677F0 XB1.2.1 0x8218E468 PC1.2 0x00467690 PC1.1 0x00460FC0 PC1.0 0x00460F60 XB1.0 ?.
    SInt16 GetLevel();
    // Strongest faction reaction towards another NPC, with its rank.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00467920 XB1.2.1 0x8218E648 PC1.2 0x004677C0 PC1.1 0x00461590 PC1.0 0x00461530 XB1.0 ?.
    SInt32 GetFactionReaction(class TESActorBase* other, SInt32& rank);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00467880 XB1.2.1 0x8218E530 PC1.2 0x00467720 PC1.1 - PC1.0 - XB1.0 ?.
    SInt32 GetFactionReaction(TESFaction* faction, class TESActorBase* other);
    
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00467240 XB1.2.1 0x8218DB28 PC1.2 0x004670E0 PC1.1 0x00460F40 PC1.0 0x00460EE0 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00468020 XB1.2.1 0x8218DB58 PC1.2 0x00467EC0 PC1.1 0x00461C50 PC1.0 0x00461BF0 XB1.0 ?.
    virtual void ClearDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004673F0 XB1.2.1 0x8218DCF0 PC1.2 0x00467290 PC1.1 0x004611C0 PC1.0 0x00461160 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468030 XB1.2.1 0x8218DF28 PC1.2 0x00467ED0 PC1.1 0x00461C60 PC1.0 0x00461C00 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool GetNoPersuasion(void) { return true; } // 04
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool GetAllowCorpseCheck(void) { return true; } // 05
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetNoLeftArm(void) { return false; } // 06
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetNoRightArm(void) { return false; } // 07
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetNoHead(void) { return false; } // 08
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetNoShadow(void) { return false; } // 09
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetNoBloodSpray();                               // 0A
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetNoBloodSpray(bool abVal);                       // 0B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetNoBloodDecal();                               // 0C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetNoBloodDecal(bool abVal);                       // 0D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004677D0 XB1.2.1 0x8218E448 PC1.2 0x00467670 PC1.1 0x00460FA0 PC1.0 0x00460F40 XB1.0 ?.
    virtual const char* GetBloodDecalTexture();                   // 0E
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetBloodDecalTexture(const char* path);          // 0F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004677E0 XB1.2.1 0x8218E458 PC1.2 0x00467680 PC1.1 0x00460FB0 PC1.0 0x00460F50 XB1.0 ?.
    virtual const char* GetBloodSprayModel();                     // 10
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetBloodSprayModel(const char* path);            // 11
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0051A9F0 XB1.2.1 0x8227ACC8 PC1.2 F0x0051AC50 PC1.1 0x00517470 PC1.0 0x004610F0 XB1.0 ?.
    virtual UInt16 GetSpellPoints();                              // 12
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00467360 XB1.2.1 0x8218EDD8 PC1.2 0x00467200 PC1.1 0x00461160 PC1.0 0x00461100 XB1.0 ?.
    virtual UInt16 GetFatigue();                                  // 13
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004672F0 XB1.2.1 0x8218E7B8 PC1.2 0x00467190 PC1.1 0x004610D0 PC1.0 0x00461070 XB1.0 ?.
    virtual void AddChange(UInt32 mask);                          // 14
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00467A20 XB1.2.1 0x8218E818 PC1.2 0x004678C0 PC1.1 0x00461690 PC1.0 0x00461630 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);                      // 15
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00467AF0 XB1.2.1 0x8218E910 PC1.2 0x00467990 PC1.1 0x00461760 PC1.0 0x00461700 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);                           // 16
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00467CA0 XB1.2.1 0x8218EB68 PC1.2 0x00467B40 PC1.1 0x00461910 PC1.0 0x004618B0 XB1.0 ?.
    virtual void LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags);               // 17

    // Resolves the faction form IDs after loading.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004676B0 XB1.2.1 0x8218E2D0 PC1.2 0x00467550 PC1.1 0x00461480 PC1.0 0x00461420 XB1.0 ?.
    void InitItem(TESForm* owner);
    // Adds a faction whose form ID is not resolved yet (SNAM).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004675E0 XB1.2.1 0x8218E1E0 PC1.2 0x00467480 PC1.1 0x004613B0 PC1.0 0x00461350 XB1.0 ?.
    void SetFactionRank(TESFaction* apFaction, char acRank);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00467290 XB1.2.1 ? PC1.2 0x00467130 PC1.1 0x00461070 PC1.0 0x00461010 XB1.0 ?.
    void SetSpellPoints(UInt16 spellPoints);
    // Sets the level and marks the form changed.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00467270 XB1.2.1 ? PC1.2 0x00467110 PC1.1 0x00461050 PC1.0 0x00460FF0 XB1.0 ?.
    void SetLevel(SInt16 level);
    // Sets the barter gold and marks the form changed.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004672D0 XB1.2.1 ? PC1.2 0x00467170 PC1.1 0x004610B0 PC1.0 0x00461050 XB1.0 ?.
    void SetBarterGold(UInt16 barterGold);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004672B0 XB1.2.1 ? PC1.2 0x00467150 PC1.1 0x00461090 PC1.0 0x00461030 XB1.0 ?.
    void SetFatigue(UInt16 fatigue);
    // Returns the rank in a faction, or -1.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00467510 XB1.2.1 0x8218E0F8 PC1.2 0x004673B0 PC1.1 0x004612D0 PC1.0 0x00461270 XB1.0 ?.
    SInt32 GetFactionRank(TESFaction* apFaction, bool abPC);
    // Whether any faction has flag 4 set.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004675A0 XB1.2.1 ? PC1.2 0x00467440 PC1.1 0x00461370 PC1.0 0x00461310 XB1.0 ?.
    bool IsInCombatantFaction();
    // Updates faction flags against the player's factions.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00467F80 XB1.2.1 ? PC1.2 0x00467E20 PC1.1 0x00461BA0 PC1.0 0x00461B40 XB1.0 ?.
    void SetPCFactionFlags(PC_FACTION_FLAG aeflag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00467560 XB1.2.1 0x8218E168 PC1.2 0x00467400 PC1.1 0x00461330 PC1.0 0x004612D0 XB1.0 ?.
    bool IsInEvilFactionsOnly();
protected:
    // Deletes every faction entry.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00467370 XB1.2.1 0x8218DB60 PC1.2 0x00467210 PC1.1 0x00461170 PC1.0 0x00461110 XB1.0 ?.
    void ClearFactionList();
public:
    // Flag 0x2000 (no rumors).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetNoRumors() { return (actorData.iActorBaseFlags & (1 << 13)) ? true : false; }
    // FUNCTION PC1.2.1 0x00467320 XB1.2.1 ? PC1.2 0x004671C0 PC1.1 0x00461120 PC1.0 0x004610B0 XB1.0 ?.
    TESActorBaseData();
    // FUNCTION PC1.2.1 0x00468140 XB1.2.1 ? PC1.2 0x00467FE0 PC1.1 0x00461D60 PC1.0 0x00461D00 XB1.0 ?.
    ~TESActorBaseData();
    // Changes the rank in a faction the actor belongs to, clamped at 0.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00467670 XB1.2.1 ? PC1.2 0x00467510 PC1.1 0x00461440 PC1.0 0x004613E0 XB1.0 ?.
    void ModFactionRank(TESFaction* faction, char delta, bool excludeHidden);

protected:
    ACTOR_BASE_DATA actorData;        // 04. Name src: OR PDB
    TESLevItem* pDeathItem;                                   // 14. Name src: OR PDB
private:
    BSSimpleList<FACTION_RANK*> listFactions;     // 18. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<FACTION_RANK*>* GetFactionList() { return &this->listFactions; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetBarterGold() { return actorData.usBartergold; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32* GetFlags() { return &actorData.iActorBaseFlags; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESLevItem* GetDeathItem();
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00467360 XB1.2.1 0x8218EDD8 PC1.2 0x00467200 PC1.1 0x00461160 PC1.0 0x00461100 XB1.0 ?.
inline UInt16 TESActorBaseData::GetFatigue()
{
    return actorData.usFatigue;
}

#endif
