// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESCreature.h).
#ifndef TESSHARED_TESCREATURE_H
#define TESSHARED_TESCREATURE_H

#include "TESShared/ActorValue.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESModelList.h"
#include "TESShared/TESTexture.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/TESCreatureDef.h"

// One creature sound (CSDI) and its chance (CSDC).
// CLASS CREATURE_SOUND. Name src: OR PDB
class TESSound;
// Type location src: inferred.
struct CREATURE_SOUND
{
    TESSound* pSound;           // 00. Name src: OR PDB
    UInt8 iChance;              // 04. Name src: OR PDB
};

// Creature base form (CREA). Field names follow xOBSE (1.2 offsets).
// Sounds of a creature (CSDT/CSDI/CSDC). Only the destructor is declared.
class TESCreature;
class TESSound;
class TESFile;
#include "TESShared/CreatureSounds.h"

class Actor;
// DATA subrecord of a creature.
// Type location src: FNV PDB.
// CLASS CREATURE_DATA. Name src: OR PDB
struct CREATURE_DATA
{
    char eType;                     // 00. Name src: OR PDB
    UInt8 iCombat;                  // 01. Name src: OR PDB
    UInt8 iMagic;                   // 02. Name src: OR PDB
    UInt8 iStealth;                 // 03. Name src: OR PDB
    UInt16 iSoul;                   // 04. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS TESCreature. Name src: EXE
class TESCreature : public TESActorBase, public TESAttackDamageForm, public TESModelList
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class ImpactMixer;
    friend class Actor;
    friend class Creature;
    friend class DemoralizeEffect;
    friend class Script;
    friend class TESObjectREFR;
    friend class TurnUndeadEffect;
protected:
    // Start of the DATA record (the creature type).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CREATURE_DATA* GetData() { return &Data; }
public:
    // Whether the creature can wear an item: shields (armor in the shield slot), lights, weapons and ammo.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051D4C0 XB1.2.1 0x8226D6D8 PC1.2 0x0051D720 PC1.1 0x00512280 PC1.0 0x00512800 XB1.0 ?.
    bool CanWearItem(TESForm* apItem);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CC00 XB1.2.1 ? PC1.2 0x0051CE60 PC1.1 0x00511A30 PC1.0 0x00511FC0 XB1.0 ?.
    UInt8 GetCombatSkill();
    // Soul level; for a PC level offset creature, derived from its level.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CA50 XB1.2.1 0x8226C680 PC1.2 0x0051CCB0 PC1.1 0x005118E0 PC1.0 0x00511E70 XB1.0 ?.
    SOUL_LEVEL GetSoul();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CB80 XB1.2.1 ? PC1.2 0x0051CDE0 PC1.1 0x005119E0 PC1.0 0x00511F70 XB1.0 ?.
    UInt8 GetMagicSkill();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CB00 XB1.2.1 ? PC1.2 0x0051CD60 PC1.1 0x00511990 PC1.0 0x00511F20 XB1.0 ?.
    UInt8 GetStealthSkill();
    // Sets up the 3D of an actor using this creature.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051E240 XB1.2.1 0x8226D2B8 PC1.2 0x0051E4A0 PC1.1 0x00512C80 PC1.0 0x00513200 XB1.0 ?.
    void InitDefaultWorn(TESObjectREFR* apRef, bool abArmor, bool abWeapon, bool abAllowChanges);
    // Lets a middle-high process take over the items of a mobile reference.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051D460 XB1.2.1 ? PC1.2 0x0051D6C0 PC1.1 0x00512220 PC1.0 0x005127A0 XB1.0 ?.
    void InitWorn(TESObjectREFR* apRef);
    
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051DD00 XB1.2.1 0x8226BDD8 PC1.2 0x0051DF60 PC1.1 0x00512F80 PC1.0 0x00513500 XB1.0 ?.
    virtual bool Load(TESFile* apFile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051C7B0 XB1.2.1 0x8226B900 PC1.2 0x0051CA10 PC1.1 0x00511770 PC1.0 0x00511D00 XB1.0 ?.
    virtual void InitializeData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051C860 XB1.2.1 0x8226B9F0 PC1.2 0x0051CAC0 PC1.1 0x00512920 PC1.0 0x00512EA0 XB1.0 ?.
    virtual void ClearData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051DAC0 XB1.2.1 0x8226BA90 PC1.2 0x0051DD20 PC1.1 0x00512980 PC1.0 0x00512F00 XB1.0 ?.
    virtual void Save();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CF10 XB1.2.1 0x8226CCE0 PC1.2 0x0051D170 PC1.1 0x00511D70 PC1.0 0x005122F0 XB1.0 ?.
    virtual void InitItem();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051D0D0 XB1.2.1 0x8226CEF8 PC1.2 0x0051D330 PC1.1 0x00511F10 PC1.0 0x00512490 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051D600 XB1.2.1 0x8226DA78 PC1.2 0x0051D860 PC1.1 0x005123F0 PC1.0 0x00512970 XB1.0 ?.
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, bool abIdFlag, TESBoundObject* apObjecttoGet, SInt32 aicount);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0051CD60 XB1.2.1 0x8226CA20 PC1.2 0x0051CFC0 PC1.1 0x00511BB0 PC1.0 0x00512130 XB1.0 ?.
    void SetSoundCreature(TESCreature* source);
    // Returns the creature's own sound array, creating it.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CDE0 XB1.2.1 0x8226CAA0 PC1.2 0x0051D040 PC1.1 0x00511C40 PC1.0 0x005121C0 XB1.0 ?.
    CreatureSounds* CreateCreatureSounds();
    // The creature's own sounds, or null when they are inherited.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CDC0 XB1.2.1 ? PC1.2 0x0051D020 PC1.1 0x00511C20 PC1.0 0x005121A0 XB1.0 ?.
    CreatureSounds* GetCreatureSounds();
    // The creature the sounds are inherited from, or null.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CD40 XB1.2.1 ? PC1.2 0x0051CFA0 PC1.1 0x00511B90 PC1.0 0x00512110 XB1.0 ?.
    TESCreature* GetSoundCreature();
    // Random sound of a type.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CEC0 XB1.2.1 0x8226CBB8 PC1.2 0x0051D120 PC1.1 0x00511D20 PC1.0 0x005122A0 XB1.0 ?.
    const TESSound* PickCreatureSound(CREATURE_SOUND_TYPE aeType);
    // Random sound file of a type.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CE70 XB1.2.1 0x8226CBB8 PC1.2 0x0051D0D0 PC1.1 0x00511CD0 PC1.0 0x00512250 XB1.0 ?.
    const char* PickCreatureSoundFile(CREATURE_SOUND_TYPE aeType);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051D270 XB1.2.1 0x8226D0D8 PC1.2 0x0051D4D0 PC1.1 0x005120B0 PC1.0 0x00512630 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051D540 XB1.2.1 0x8226D7D8 PC1.2 0x0051D7A0 PC1.1 0x00512300 PC1.0 0x00512880 XB1.0 ?.
    virtual SInt32 GetActorValue(ActorValue::Index avCode);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051EAB0 XB1.2.1 0x8226E3E8 PC1.2 0x0051ED10 PC1.1 0x00513960 PC1.0 0x00513EE0 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051EB40 XB1.2.1 0x8226E3C0 PC1.2 0x0051EDA0 PC1.1 0x00513A00 PC1.0 0x00513F80 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051EAE0 XB1.2.1 0x8226E348 PC1.2 0x0051ED40 PC1.1 0x00513980 PC1.0 0x00513F00 XB1.0 ?.
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051D590 XB1.2.1 0x8226D9E0 PC1.2 0x0051D7F0 PC1.1 0x00512350 PC1.0 0x005128D0 XB1.0 ?.
    virtual void SetActorValue(ActorValue::Index avCode, SInt32 value);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051C640 XB1.2.1 0x8226C480 PC1.2 0x0051C8A0 PC1.1 0x00511820 PC1.0 0x00511DB0 XB1.0 ?.
    virtual NiAVObject* Clone3D(TESObjectREFR* ref);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051C8C0 XB1.2.1 0x8226C488 PC1.2 0x0051CB20 PC1.1 0x00512B90 PC1.0 0x00513110 XB1.0 ?.
    virtual void UnClone3D(TESObjectREFR* apRequester);             // 3C preloads the models
    enum
    {
        kType_Creature,
        kType_Daedra,
        kType_Undead,
        kType_Humanoid,
        kType_Horse,
        kType_Giant,
    };

    // FUNCTION PC1.2.1 0x0051EB80 XB1.2.1 0x8226B218 PC1.2 0x0051EDE0 PC1.1 0x00513A30 PC1.0 0x00513FB0 XB1.0 ?.
    TESCreature();
    // FUNCTION PC1.2.1 0x0051E9A0 XB1.2.1 0x8226B808 PC1.2 0x0051EC00 PC1.1 0x00513860 PC1.0 0x00513DE0 XB1.0 ?.
    virtual ~TESCreature();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051C980 XB1.2.1 0x8226C568 PC1.2 0x0051CBE0 PC1.1 0x00511830 PC1.0 0x00511DC0 XB1.0 ?.
    virtual UInt16 GetAttackDamage();                                         // E4:04
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051C6B0 XB1.2.1 0x8226DA60 PC1.2 0x0051C910 PC1.1 0x005123C0 PC1.0 0x00512940 XB1.0 ?.
    virtual TESCombatStyle* GetCombatStyle();                           // 48
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051C6C0 XB1.2.1 0x8226DA68 PC1.2 0x0051C920 PC1.1 0x005123D0 PC1.0 0x00512950 XB1.0 ?.
    virtual void SetCombatStyle(TESCombatStyle* style);                 // 49
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051EB30 XB1.2.1 0x8226E3F0 PC1.2 0x0051ED90 PC1.1 0x00513950 PC1.0 0x00513ED0 XB1.0 ?.
    virtual bool GetAllowCorpseCheck();                                  // 24:05
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CD00 XB1.2.1 0x8226C9E0 PC1.2 0x0051CF60 PC1.1 0x00511B50 PC1.0 0x005120E0 XB1.0 ?.
    virtual bool GetNoLeftArm();                                         // 24:06
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CD10 XB1.2.1 0x8226C9F0 PC1.2 0x0051CF70 PC1.1 0x00511B60 PC1.0 0x005120F0 XB1.0 ?.
    virtual bool GetNoRightArm();                                        // 24:07
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CD20 XB1.2.1 0x8226CA00 PC1.2 0x0051CF80 PC1.1 0x00511B70 PC1.0 0x0051BE40 XB1.0 ?.
    virtual bool GetNoHead();                                            // 24:08
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CD30 XB1.2.1 0x8226CA10 PC1.2 0x0051CF90 PC1.1 0x00511B80 PC1.0 0x00512100 XB1.0 ?.
    virtual bool GetNoShadow();                                          // 24:09
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CC80 XB1.2.1 0x8226C818 PC1.2 0x0051CEE0 PC1.1 0x00511A80 PC1.0 0x00512010 XB1.0 ?.
    virtual bool GetNoBloodSpray();                                      // 24:0A
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CC90 XB1.2.1 0x8226C828 PC1.2 0x0051CEF0 PC1.1 0x00511A90 PC1.0 0x00512020 XB1.0 ?.
    virtual void SetNoBloodSpray(bool set);                             // 24:0B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CCC0 XB1.2.1 0x8226C860 PC1.2 0x0051CF20 PC1.1 0x00511AC0 PC1.0 0x00512050 XB1.0 ?.
    virtual bool GetNoBloodDecal();                                      // 24:0C
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CCD0 XB1.2.1 0x8226C870 PC1.2 0x0051CF30 PC1.1 0x00511AD0 PC1.0 0x00512060 XB1.0 ?.
    virtual void SetNoBloodDecal(bool set);                             // 24:0D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051E1E0 XB1.2.1 0x8226C8A8 PC1.2 0x0051E440 PC1.1 0x00512C40 PC1.0 0x005131C0 XB1.0 ?.
    virtual const char* GetBloodDecalTexture();                         // 24:0E
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051E220 XB1.2.1 0x8226C930 PC1.2 0x0051E480 PC1.1 0x00513430 PC1.0 0x005139B0 XB1.0 ?.
    virtual void SetBloodDecalTexture(const char* path);                // 24:0F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051C650 XB1.2.1 0x8226C940 PC1.2 0x0051C8B0 PC1.1 0x00511B00 PC1.0 0x00512090 XB1.0 ?.
    virtual const char* GetBloodSprayModel();                           // 24:10
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051C690 XB1.2.1 0x8226C9C8 PC1.2 0x0051C8F0 PC1.1 0x00511B40 PC1.0 0x005120D0 XB1.0 ?.
    virtual void SetBloodSprayModel(const char* path);                  // 24:11
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CAA0 XB1.2.1 0x8226C728 PC1.2 0x0051CD00 PC1.1 0x00511930 PC1.0 0x00511EC0 XB1.0 ?.
    virtual UInt16 GetSpellPoints();                                    // 24:12
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CAD0 XB1.2.1 0x8226C7A0 PC1.2 0x0051CD30 PC1.1 0x00511960 PC1.0 0x00511EF0 XB1.0 ?.
    virtual UInt16 GetFatigue();                                        // 24:13
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0051CA10 XB1.2.1 0x8226C618 PC1.2 0x0051CC70 PC1.1 0x005118A0 PC1.0 0x00511E30 XB1.0 ?.
    virtual UInt32 GetFormHealth();                                         // 80:04

private:
    union
    {
        TESCreature* pSoundCreature;            // 100 the creature the sounds are inherited from. Name src: OR PDB
        CreatureSounds* pCreatureSounds;        // 100 own sounds (flag 0x100). Name src: OR PDB
    };                                          // sound array, or the creature sounds are inherited from. Name src: OR PDB
    CREATURE_DATA Data;               // 104. Name src: OR PDB
    UInt8 cHandReach;              // 10A. Name src: OR PDB
public:
    UInt8 pad10B;                   // 10B. Name src: inferred
private:
    float fTurnSpeed;             // 10C. Name src: OR PDB
    float fFootWeight;               // 110. Name src: OR PDB
    float fBaseScale;                // 114. Name src: OR PDB
    TESCombatStyle* pCombatStyle;    // 118. Name src: OR PDB
    TESModel BloodSprayModel;       // 11C. Name src: OR PDB
    TESTexture BloodDecalTexture;   // 134. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetBaseScale();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetFootWeight();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetHandReach();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetHandReach(UInt8 aHandReach) { cHandReach = aHandReach; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetTurnSpeed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTurnSpeed(float aTurnSpeed) { fTurnSpeed = aTurnSpeed; }
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline BSSimpleList<CREATURE_SOUND*>* CreatureSounds::GetCreatureSoundList(CREATURE_SOUND_TYPE aeType)
{
    BSSimpleList<CREATURE_SOUND*>* list = 0;
    if (aeType >= 0 && aeType < 10)
        list = pSoundListArray[aeType];
    return list;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051EB30 XB1.2.1 0x8226E3F0 PC1.2 0x0051ED90 PC1.1 0x00513950 PC1.0 0x00513ED0 XB1.0 ?.
inline bool TESCreature::GetAllowCorpseCheck()
{
    return !TESActorBaseData::GetFlagBit(20);
}

extern TESFaction* pCreatureFaction;

#endif
