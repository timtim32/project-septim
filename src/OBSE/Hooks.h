// Native OBSE: the game's calls into the OBSE runtime, at the places OBSE patched the retail exe.
// Only this header is included by game code; it needs nothing beyond Types.h.
#pragma once
#ifdef VIBLIVION_OBSE

#include "Types.h"
#include <stdarg.h>

struct SCRIPT_FUNCTION;
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class ScriptCompileData;
struct SCRIPT_LINE;
class TESForm;
class TESObjectREFR;
class ExtraDataList;
class Actor;
class ItemChange;
class MagicCaster;
class MagicItem;
class MagicTarget;
class TESQuestStageItem;

namespace OBSEHooks
{
    // WinMain: log, obse.ini, command table, serialization callbacks.
    void Init();
    // Main::OnIdle, once a frame: temp string/array cleanup, deferred tasks, events.
    void OnFrame();

    // ScriptCompiler::GetFunctionDef and GetFunction: OBSE's table (script functions and commands from 0x1400).
    SCRIPT_FUNCTION* GetFunctionDef(UInt32 auiOpcode);
    SCRIPT_FUNCTION* GetFunctionByName(const char* apName);
    // Harness DumpObseCommands: the command table for the smoke test generator.
    void DumpCommands(const char* apPath);
    // TESConditionItem and TESParameters: condition functions by index (opcode - 0x1000), OBSE's included.
    // Unknown indices give an empty function with no condition function and no parameters.
    SCRIPT_FUNCTION* ConditionFunction(UInt32 auiIndex);
    UInt32 ConditionFunctionCount();
    // ScriptCompiler::Compile, before compiling: checks loops and OBSE variable use.
    bool BeginCompile(ScriptCompileData* apData);
    // OBSE's compiler override ('begin _gamemode'): ScriptCompiler::CompileLine strips the '_' from the block
    // name, StandardCompile compiles the arguments as OBSE expressions, and the block is wrapped in
    // @PushExecutionContext / @PopExecutionContext.
    const char* CompileBlockName(const char* apName);
    // StandardCompile: a command nested in an OBSE expression skips the end-of-line check.
    bool ParsingNestedFunction();
    bool CompileOverrideParams(UInt16 ausCount, const SCRIPT_PARAMETER* apParams, SCRIPT_LINE* apLine, ScriptCompileData* apData, bool& abResult);
    bool CompileBlockBegun(ScriptCompileData* apData);
    bool CompileBlockEnd(ScriptCompileData* apData);

    // Script::ParseParameters, for arguments compiled by OBSE's expression parser (negative count).
    bool ExtractArgsOverride(SInt16 asNumArgs, const SCRIPT_PARAMETER* apParams, const char* apData, UInt32& auiOffset,
                             Script* apScript, ScriptLocals* apLocals, va_list aArgs);
    // Script::ParseParameters, string arguments: "$var" becomes the string_var's text, "%e" an empty string.
    void ResolveStringArg(char* apString, UInt32 auiLen, ScriptLocals* apLocals);

    // TESSaveLoadGame: the .obse co-save next to each .ess.
    void SaveGame(const char* apPath);
    void PreLoadGame(const char* apPath);
    void LoadGame(const char* apPath);
    void PostLoadGame(bool abLoaded);
    void DeleteGame(const char* apPath);
    void RenameGame(const char* apOldPath, const char* apNewPath);
    // MainMenu::ConfirmNewGame.
    void NewGame();

    // Event sources for SetEventHandler (OBSE patched each one).
    // Script::SetActionFlag: the game's script events (OnHit, OnDeath, OnActorEquip, OnPackageStart...).
    void GameEvent(UInt32 auiEventMask, ExtraDataList* apExtra, TESForm* apTarget);
    // TESObjectREFR::Activate.
    void Activate(TESObjectREFR* apActivated, TESObjectREFR* apActivator);
    // PlayerCharacter::AdvanceSkill.
    void SkillUp(UInt32 auiActorValue);
    // Script::ModPCSkillFunction (AdvSkill, ModPCSkill).
    void ScriptedSkillUp(UInt32 auiActorValue, SInt32 aiAmount);
    // TESQuest::SetCompleted.
    void QuestComplete(TESForm* apQuest);
    // RemoveItem, RemoveMe, Drop, DropMe: inventory references to the item go stale.
    void InvalidateInventoryRefs(TESObjectREFR* apContainer, TESForm* apItem);
    // PlayerCharacter::SetVampireFed(true).
    void VampireFeed();
    // HUDMainMenu::DoIdle and Script::ShowMap, when a hidden marker becomes visible.
    void MapMarkerAdd(TESObjectREFR* apMarker);
    // Actor::StartCast once the cast is allowed: OnSpellCast / OnScrollCast.
    void SpellCast(Actor* apCaster);
    // Actor::Move on landing.
    void FallImpact(Actor* apActor);
    // Actor::DrinkPotion and Actor::Eat when the item is used up.
    void DrinkPotion(Actor* apActor, TESForm* apPotion);
    void EatIngredient(Actor* apActor, TESForm* apIngredient);
    // Actor::HandleHealthDamage, before the damage can kill.
    void HealthDamage(Actor* apActor, Actor* apAttacker, float afDamage);
    // Actor::SetAnimAction on a change of action: OnAttack, OnBlock, OnRecoil...
    void ActionChange(Actor* apActor, SInt32 aeAction);
    // ItemChange::SetSoul records the gem, SoulTrapEffect::TrapSoul raises OnSoulTrap.
    void SoulGemFilled(ItemChange* apEntry, ExtraDataList* apExtra);
    void SoulTrap(Actor* apTrapped);
    // INISettingCollection::WriteSettings, before (false) and after a successful write (true).
    void SaveIni(bool abWritten);
    // RaceSexMenu::Close.
    void RaceSelectionComplete();
    // EnchantmentMenu, SpellMakingMenu and AlchemyMenu on creating an item: GetLast*Created* and
    // OnEnchant / OnCreateSpell / OnCreatePotion (abNew: a new base form, not a matching existing potion).
    enum { kCreated_Enchanted, kCreated_Spell, kCreated_Potion };
    void ItemCreated(UInt32 aeKind, TESForm* apForm, bool abNew);
    // TESObjectREFR::RemoveItem, after the inventory removal: GetPCLastDropped* and OnActorDrop.
    void ItemDropped(TESObjectREFR* apDropper, TESObjectREFR* apDropped);
    // PlayerCharacter::UpdateUFOCamera: step per frame (SetFlyCameraSpeedMult).
    float FlyCamSpeed();
    // ToggleSkillPerk: Block and Mercantile perks the game checks.
    bool SkillPerkEnabled(UInt32 auiActorValue, UInt32 auiMastery);
    // Actor::GetPickUpSoundName: EquipItemSilent / UnequipItemSilent.
    bool PickUpSoundSuppressed();
    // TESQuestStageItem::GetLogEntry: SetStageText.
    const char* QuestStageText(TESQuestStageItem* apItem);
    // MagicCaster::CastSpell and MagicTarget::CheckAddEffect when they succeed.
    void MagicCast(MagicCaster* apCaster, MagicItem* apSpell, MagicTarget* apTarget);
    void MagicApply(MagicTarget* apTarget, MagicCaster* apCaster, MagicItem* apSpell);
    // Actor::Update swim breath: max breath override, OnWaterDive/OnWaterSurface and breath overrides.
    // SwimBreath returns 0 for the game's own handling, else one of OBSE's kActorSwimBreath states.
    enum { kSwimBreath_Vanilla, kSwimBreath_CanBreathe, kSwimBreath_NoBreath, kSwimBreath_NoTick, kSwimBreath_Skip, kSwimBreath_SkipMenu };
    float MaxSwimBreath(Actor* apActor, float afVanilla);
    // ModPCMovementSpeed and ModPCSpellEffectiveness: the player's speed in Actor::Get*Speed and
    // PlayerCharacter::GetMagicEffectivenessModifier.
    SInt32 MovementSpeed(Actor* apActor, SInt32 aiSpeed);
    float PlayerSpellEffectiveness(float afBase);
    SInt32 SwimBreath(Actor* apActor, bool abCanBreathe, bool abUnderWater, float& arMaxBreath);

    // Interface::ShowText and PrintLine: commands that spam messages turn them off for a while.
    bool QUIMessagesSuppressed();
    bool QConsoleOutputSuppressed();

    // ScriptRunner, set statements: the variable being assigned while its expression runs. OBSE found it by
    // reading the retail stack; commands returning strings and arrays need its current value.
    struct SetTarget
    {
        TESForm* pGlobal;
        ScriptLocals* pLocals;
        UInt32 uiVarID;
        Script* pScript;
        void* pRunner;      // the runner and OBSE evaluator current at the set: commands in nested
        void* pEvaluator;   // scripts or OBSE expressions must not see this target
        SetTarget* pPrev;
        SetTarget(TESForm* apGlobal, ScriptLocals* apLocals, UInt32 auiVarID, Script* apScript);
        ~SetTarget();
        static SetTarget* Current();
    };

    // Calls PostLoadGame with the outcome when TESSaveLoadGame::LoadGame returns.
    struct LoadGameScope
    {
        bool bLoaded;
        LoadGameScope() : bLoaded(false) {}
        ~LoadGameScope() { PostLoadGame(bLoaded); }
    };
}

#endif
