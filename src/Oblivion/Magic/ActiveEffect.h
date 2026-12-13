// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/ActiveEffect.h).
#ifndef TESSHARED_ACTIVEEFFECT_H
#define TESSHARED_ACTIVEEFFECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "Types.h"

class MagicItem;
class EffectItem;
class TESBoundObject;
class MagicTarget;
class MagicCaster;
class TESForm;
class MagicHitEffect;
class TESGameSoundHandle;
class Actor;
class ActiveEffect;

typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// An effect of a magic item applied to a target. Virtuals are named by slot.
// Type location src: OR PDB.
// CLASS ActiveEffect. Name src: EXE
class ActiveEffect
{
    friend class MagicCaster;
    friend class MagicTarget;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068E060 XB1.2.1 0x824471C0 PC1.2 0x0068DA50 PC1.1 0x00677970 PC1.0 0x00677C00 XB1.0 ?.
    static void FinishInitLoadGameActiveEffectList(BSSimpleList<ActiveEffect*>* apActiveEffectList, Actor* apActor);
protected:
    // GLOBAL PC1.2.1 0x00B15A0C XB1.2.1 0x82A75138 PC1.2 0x00B15A0C PC1.1 0x00AFED90 PC1.0 0x00AE54B8 XB1.0 ?. Name src: OR PDB
    static NiTPointerMap<MagicSystem::EffectID, ActiveEffectCreateFn> pActivationMap;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068EDA0 XB1.2.1 0x82446A60 PC1.2 0x0068E7E0 PC1.1 0x00678260 PC1.0 0x006784F0 XB1.0 ?.
    static ActiveEffect* LoadActiveEffect(Actor* apLoadArg);
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ActiveEffectFlags
    {
        NO_HITEFFECT_FORCED = 1,
        NO_HITEFFECT_SHADER = 2,
        NO_HITEFFECT_NIF = 4,
        NO_SOUND = 8,
        NO_INTIAL_FLARE = 16,
        DEFERRED_SOUND = 32,
        DEFERRED_HITEFFECT = 64,
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MagicItem* GetSpell() { return pSpell; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    EffectItem* GetEffectItem() { return pEffect; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MagicTarget* GetTarget() { return pTarget; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class EffectSetting* GetEffectSetting();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetMagnitude() { return fMagnitude; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetDuration() { return fDuration; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFlagSet(ActiveEffectFlags aeFlag) { return (iFlags & aeFlag) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlag(ActiveEffectFlags aeFlag) { iFlags |= aeFlag; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearFlag(ActiveEffectFlags aeFlag) { iFlags &= ~aeFlag; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ForceNoHitEffect() { SetFlag((ActiveEffectFlags)(NO_HITEFFECT_SHADER | NO_HITEFFECT_NIF)); }
    // Thrown for an effect code without a factory.
    class exUnregisteredActiveEffect;
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068D7A0 XB1.2.1 0x824451E0 PC1.2 0x0068D190 PC1.1 0x00676BD0 PC1.0 0x00676EF0 XB1.0 ?.
    ActiveEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem);
    // FUNCTION PC1.2.1 0x0068D970 XB1.2.1 0x824452D0 PC1.2 0x0068D360 PC1.1 0x00676E80 PC1.0 0x00677110 XB1.0 ?.
    virtual ~ActiveEffect();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068EA10 XB1.2.1 ? PC1.2 0x0068E400 PC1.1 0x00677EE0 PC1.0 0x00678170 XB1.0 ?.
    void Dispel(bool abNow);
protected:
    // Advances the effect by the frame time.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068E670 XB1.2.1 0x82445488 PC1.2 0x0068E060 PC1.1 0x00677AE0 PC1.0 0x00677D70 XB1.0 ?.
    void UpdateEffect(float afSecondsElapsed);
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068D820 XB1.2.1 0x82445388 PC1.2 0x0068D210 PC1.1 0x00676C50 PC1.0 0x00676F70 XB1.0 ?.
    virtual ActiveEffect* Copy();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void Update(float afSecondsElapsed)
    {
    }
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068DA40 XB1.2.1 0x82446168 PC1.2 0x0068D430 PC1.1 0x00677110 PC1.0 0x006773A0 XB1.0 ?.
    virtual UInt16 GetSaveSize(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068DAD0 XB1.2.1 0x82446258 PC1.2 0x0068D4C0 PC1.1 0x00677190 PC1.0 0x00677420 XB1.0 ?.
    virtual void SaveGame(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068E3A0 XB1.2.1 0x82446480 PC1.2 0x0068DD90 PC1.1 0x00677350 PC1.0 0x006775E0 XB1.0 ?.
    virtual void LoadGame(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068DC90 XB1.2.1 0x824467A8 PC1.2 0x0068D680 PC1.1 0x006775B0 PC1.0 0x00677840 XB1.0 ?.
    virtual void InitLoadGame(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068E600 XB1.2.1 0x824468A0 PC1.2 0x0068DFF0 PC1.1 0x00677650 PC1.0 0x006778E0 XB1.0 ?.
    virtual void FinishInitLoadGame(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void Revert(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068DEB0 XB1.2.1 0x82446CB8 PC1.2 0x0068D8A0 PC1.1 0x006777B0 PC1.0 0x00677A40 XB1.0 ?.
    static void SaveActiveEffectList(BSSimpleList<ActiveEffect*>* apActiveEffectList, Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068DA30 XB1.2.1 ? PC1.2 0x0068D420 PC1.1 0x00677100 PC1.0 0x00677390 XB1.0 ?.
    static void FreeActiveEffects();
    // Links the effects of a list targeting an actor after loading.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068E030 XB1.2.1 0x82447130 PC1.2 0x0068DA20 PC1.1 0x00677940 PC1.0 0x00677BD0 XB1.0 ?.
    static void InitLoadGameActiveEffectList(BSSimpleList<ActiveEffect*>* list, Actor* actor);
    // Frees the effects of a list targeting an actor.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068E0B0 XB1.2.1 0x82447280 PC1.2 0x0068DAA0 PC1.1 0x006779C0 PC1.0 0x00677C50 XB1.0 ?.
    static void RevertActiveEffectList(BSSimpleList<ActiveEffect*>* apActiveEffectList, Actor* apActor);
    // Clears the caster if it matches.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068D900 XB1.2.1 0x82447310 PC1.2 0x0068D2F0 PC1.1 0x00676DD0 PC1.0 0x006770F0 XB1.0 ?.
    virtual bool CheckDeletedCaster(MagicCaster* apCaster);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsCausingDamage(void) { return false; }
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068D8A0 XB1.2.1 ? PC1.2 0x0068D290 PC1.1 0x00676CC0 PC1.0 0x00676FE0 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool CheckCast(class MagicCaster * apCaster) { return true; }
    // ValueModifierEffect returns this in eax, but most other overrides (SoulTrap, Frenzy,
    // CommandHumanoid) return a bool in al, so those can't match while the type is shared.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool CheckTarget(class MagicTarget * apTarget) { return true; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void Start(void)
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void Finish(void)
    {
    }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068D9F0 XB1.2.1 ? PC1.2 0x0068D3E0 PC1.1 0x00676D20 PC1.0 0x00677040 XB1.0 ?.
    bool FromWornEnchantment();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068E170 XB1.2.1 0x82445A58 PC1.2 0x0068DB60 PC1.1 0x00676F00 PC1.0 0x00677190 XB1.0 ?.
    void AdjustEffectiveness(float afMultiplier);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068E210 XB1.2.1 0x82445F80 PC1.2 0x0068DC00 PC1.1 0x00676F70 PC1.0 0x00677200 XB1.0 ?.
    void StartSound();
public:
    // Saves one effect of a list with its size, spell and effect index.
    // Name src: OR PDB. Args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x0068DD30 XB1.2.1 0x82446970 PC1.2 0x0068D720 PC1.1 0x00676D40 PC1.0 0x00677060 XB1.0 ?.
    static void SaveActiveEffect(ActiveEffect* apEffect, Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt16 GetActiveEffectSaveSize(ActiveEffect* apEffect, Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068DDC0 XB1.2.1 0x82446BA0 PC1.2 0x0068D7B0 PC1.1 0x006776C0 PC1.0 0x00677950 XB1.0 ?.
    static UInt16 GetActiveEffectListSaveSize(BSSimpleList<ActiveEffect*>* apEffects,
                                              Actor* apActor);

protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float fElapsedSeconds;              // 04. Name src: OR PDB
    MagicItem* pSpell;                // 08. Name src: OR PDB
    EffectItem* pEffect;         // 0C. Name src: OR PDB
    bool bStarted;                  // 10. Name src: OR PDB
    bool bFinished;               // 11. Name src: OR PDB
    bool bDone;                       // 12. Name src: OR PDB
    bool bWornEnchantment;            // 13. Name src: OR PDB
    SInt32 iFlags;                    // 14. Name src: OR PDB
    float fMagnitude;                // 18. Name src: OR PDB
    float fDuration;                 // 1C. Name src: OR PDB
    MagicTarget* pTarget;            // 20. Name src: OR PDB
    MagicCaster* pCaster;            // 24. Name src: OR PDB
    MagicSystem::SpellType eSpellType;               // 28. Name src: OR PDB
    TESGameSoundHandle* pPersistentSound;                // 2C. Name src: OR PDB
    TESBoundObject* pSource;                 // 30. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveHitEffect(MagicHitEffect* apEffect);
protected:
    BSSimpleList<MagicHitEffect*>* pHitEffects; // 34 hit effects linked in saves. Name src: OR PDB
#ifdef VIBLIVION
    double dElapsedSeconds;
    float fLastElapsedSeconds;
    bool bHasElapsedSeconds;
#endif
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068EE90 XB1.2.1 0x82446E38 PC1.2 0x0068E8D0 PC1.1 0x00678330 PC1.0 0x006785C0 XB1.0 ?.
    static void LoadActiveEffectList(BSSimpleList<ActiveEffect*>* apActiveEffectList, Actor* apActor);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068EA50 XB1.2.1 0x82445B00 PC1.2 0x0068E490 PC1.1 0x00677F20 PC1.0 0x006781B0 XB1.0 ?.
    static ActiveEffect* Activate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffectItem, TESBoundObject* apSource);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MagicSystem::SpellType GetSpellType() { return this->eSpellType; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MagicCaster* GetCaster() { return this->pCaster; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetElapsedTime() { return fElapsedSeconds; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsStarted();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESBoundObject* GetEnchantmentSource() { return pSource; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEnchantmentSource(TESBoundObject* apSource) { pSource = apSource; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMagnitude(float afMagnitude) { fMagnitude = afMagnitude; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068DA10 XB1.2.1 ? PC1.2 0x0068D400 PC1.1 0x006770E0 PC1.0 0x00677370 XB1.0 ?.
    static bool RegisterActiveEffect(MagicSystem::EffectID aeEffectID, ActiveEffectCreateFn apInstantiateFunction);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFinished() { return bFinished; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDuration(float aDuration) { fDuration = aDuration; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCaster(MagicCaster* aCaster) { pCaster = aCaster; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTarget(MagicTarget* aTarget) { pTarget = aTarget; }
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline EffectSetting* ActiveEffect::GetEffectSetting() { return pEffect->GetEffectSetting(); }

#endif
