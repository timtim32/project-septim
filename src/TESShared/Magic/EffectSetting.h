// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/EffectSetting.h).
#ifndef TESSHARED_EFFECTSETTING_H
#define TESSHARED_EFFECTSETTING_H

#include "TESShared/ActorValue.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESModel.h"

class TESObjectLIGH;
class TESEffectShader;
class TESSound;

// Magic effect (MGEF). Names follow xOBSE (obse/GameForms.h).
// Type location src: OR PDB.
// CLASS EffectSetting. Name src: EXE
class EffectSetting : public TESForm, public TESModel, public TESDescription,
      public TESFullName, public TESIcon
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend UInt32 GetBoundItemID(EffectSetting* setting);
    friend class Actor;
    friend class MagicCaster;
    friend class MagicItem;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum EffectFlag
    {
        HOSTILE = 1,
        RECOVER = 2,
        DETRIMENTAL = 4,
        MAGNITUDE_PERCENT = 8,
        RANGE_SELF = 16,
        RANGE_TOUCH = 32,
        RANGE_TARGET = 64,
        NO_DURATION = 128,
        NO_MAGNITUDE = 256,
        NO_AREA = 512,
        PERSIST = 1024,
        CREATE_SPELLMAKING = 2048,
        CREATE_ENCHANTING = 4096,
        NO_INGREDIENT = 8192,
        LIGHT_NEGATE = 16384,
        NO_RECAST = 32768,
        USE_ASSOCIATED_WEAPON = 65536,
        USE_ASSOCIATED_ARMOR = 131072,
        USE_ASSOCIATED_CREATURE = 262144,
        USE_ASSOCIATED_SKILL = 524288,
        USE_ASSOCIATED_ATTR = 1048576,
        PLAYER_KNOWS = 2097152,
        DISABLED = 4194304,
        MARKER_EFFECT = 8388608,
        FIXED_ACTOR_VALUE = 16777216,
        PROJECTILE_TYPE_BIT0 = 33554432,
        PROJECTILE_TYPE_BIT1 = 67108864,
        NO_HIT_EFFECT = 134217728,
        NO_DEATH_DISPEL = 268435456,
        HAVOK_EXPLOSION = 536870912,
        MAGNITUDE_LEVEL = 1073741824,
        MAGNITUDE_FEET = -2147483648,
    };
    EffectSetting();
    virtual ~EffectSetting();
    virtual bool Load(TESFile* apFile);               // 07
    virtual void Save();
    virtual void Copy(TESForm* apCopy);                 // 2D
    virtual bool Compare(TESForm* form);                // 2E
private:
    void SetCounterEffects(UInt16 count, MagicSystem::EffectID* effects);
public:
    // Name + args src: OR PDB
    void SetCounterEffects(UInt16 aiCount, va_list aCounterEffects);   // char* in retail (MSVC va_list)
private:
public:
    virtual void InitItem();                         // 1B

    bool (*pFilterValidationFunction)(EffectSetting*, void*); // 50. Name src: OR PDB
    void* pFilterValidationItem;        // 54. Name src: OR PDB

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFlagSet(EffectFlag aeFlag) { return IsFlagSetAny(aeFlag); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlag(EffectFlag aeFlag, bool abSet) { if (abSet) data.iFlags |= aeFlag; else data.iFlags &= ~aeFlag; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFlagSetAny(UInt32 auiFlags) { return (data.iFlags & auiFlags) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFlagSetAll(UInt32 auiFlags) { return (data.iFlags & auiFlags) == auiFlags; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsDisabled() { return IsFlagSet(DISABLED); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Disable() { SetFlag(DISABLED, true); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Enable() { SetFlag(DISABLED, false); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSStringT<char> GetEffectName() const { return cFullName.m_data; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsActorValueUsed() { return (data.iFlags & (USE_ASSOCIATED_SKILL | USE_ASSOCIATED_ATTR | FIXED_ACTOR_VALUE)) != 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsAssociatedItemUsed() { return (data.iFlags & (USE_ASSOCIATED_WEAPON | USE_ASSOCIATED_ARMOR | USE_ASSOCIATED_CREATURE)) != 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetAssociatedItemID() { return data.iAssociatedItem; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MagicSystem::School GetMagicSchool() { return data.iMagicSchool; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MagicSystem::EffectID GetEffectID() { return iEffectID; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsScriptEffect() { return GetEffectID() == 'FFES'; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetBaseCost() { return data.fBaseCost; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectLIGH* GetLight() { return data.pLight; }
    SInt32 GetNumCounterEffects();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetConstantEffectEnchantmentFactor() { return data.fCEEnchantFactor; }
    // Combines effect flags 25 and 26 into a two-bit projectile type.
    MagicSystem::ProjectileType GetProjectileType();

    // Record data (DATA subrecord) of a magic effect.
    // Type location src: FNV PDB.
    // CLASS EffectSetting::EffectSettingData. Name src: OR PDB
    struct EffectSettingData
    {
        UInt32 iFlags;                      // 00. Name src: OR PDB
        float fBaseCost;                    // 04. Name src: OR PDB
        UInt32 iAssociatedItem;             // 08 bound item or actor value. Name src: OR PDB
        MagicSystem::School iMagicSchool;   // 0C. Name src: OR PDB
        ActorValue::Index iResistVariable;  // 10. Name src: OR PDB
        SInt16 iNumCounterEffects;          // 14. Name src: OR PDB
        UInt16 pad16;                       // 16. Name src: inferred
        TESObjectLIGH* pLight;              // 18. Name src: OR PDB
        float fSpeed;                       // 1C. Name src: OR PDB
        TESEffectShader* pEffectShader;     // 20. Name src: OR PDB
        TESEffectShader* pEnchantEffect;    // 24. Name src: OR PDB
        TESSound* pCastSound;               // 28. Name src: OR PDB
        TESSound* pBoltSound;               // 2C. Name src: OR PDB
        TESSound* pHitSound;                // 30. Name src: OR PDB
        TESSound* pAreaSound;               // 34. Name src: OR PDB
        float fCEEnchantFactor;             // 38. Name src: OR PDB
        float fCEBarterFactor;              // 3C. Name src: OR PDB
    };

protected:
    EffectSettingData data;             // 58. Name src: OR PDB
    MagicSystem::EffectID iEffectID;  // 98. Name src: OR PDB
    MagicSystem::EffectID* pCounterEffects; // 9C. Name src: OR PDB
    SInt32 iEffectLoadedCount;          // A0. Name src: OR PDB
    SInt32 iAssociatedItemLoadedCount;  // A4. Name src: OR PDB
public:
    // Marks the associated item as queued.
    SInt32 QueueEffect();
    // Marks the effect as queued.
    SInt32 QueueAssociatedItem();
    // Blank effect used as a search filter (flags 0, any school).
    static EffectSetting* CreateFilter();
    // Tests this effect against a filter effect: its callback (pFilterValidationFunction, arg pFilterValidationItem),
    // its flags (any or all), excluded flags and school (6 = any).
    bool FilterCompare(EffectSetting* apFilter, bool abAnyFlags, UInt32 aiFlagsNotSet);
    bool IsAssociatedItemLoaded();
    SInt32 IncAssociatedItemLoadedCount();
    SInt32 IncEffectLoadedCount();
    SInt32 DecAssociatedItemLoadedCount();
    SInt32 DecEffectLoadedCount();
    SInt32 QueueAssociatedItemFinished();
    // Copy of the full name.
    BSStringT<char> GetEffectName();
    // Sets the full name unless it already matches, ignoring case.
    void SetEffectName(const char* apEffectName);
    SInt32 QueueEffectFinished();
    bool IsAssociatedItemQueued();
    bool IsEffectLoaded();
    bool IsEffectQueued();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESSound* GetBoltSound() { return data.pBoltSound; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESEffectShader* GetEnchantEffectShader() { return data.pEnchantEffect; }
    TESSound* GetCastSound();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESSound* GetHitSound() { return data.pHitSound; }
    MagicSystem::EffectID* GetCounterEffects();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESEffectShader* GetEffectShader() { return data.pEffectShader; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetProjectileSpeed() { return data.fSpeed; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESSound* GetAreaSound() { return data.pAreaSound; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEffectID(MagicSystem::EffectID aEffectID) { iEffectID = aEffectID; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetConstantEffectBarterFactor() { return data.fCEBarterFactor; }
    void SetBaseCost(float afCost);
    void SetAssociatedItemID(UInt32 aiID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMagicSchool(MagicSystem::School aeSchool) { data.iMagicSchool = aeSchool; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ActorValue::Index GetResistanceVariable() { return data.iResistVariable; }
    void SetResistanceVariable(ActorValue::Index aeValue);
private:
friend class EffectSettingCollection;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFlags() { return data.iFlags; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlags(UInt32 auiFlags) { data.iFlags = auiFlags; }
};

// Shield type of an effect code; 0 for other effects.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool MagicSystem::CheckFlareFlag(MagicSystem::FlareType aeFlareType, UInt32 auiFlags)
{ return (auiFlags & aeFlareType) > 0; }

// Damage shield type of an effect code; 0 for other effects.

#endif
