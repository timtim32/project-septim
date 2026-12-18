# 6. Engine assessment: scripts, quests, dialogue and saves

Research date: 2026-12-18. Track Q5 of the [research plan](00-research-plan.md). Nothing in the game was changed and
the game was not run. File references are relative to `src/`.

Evidence labels: **[verified]** checked in this repository's source (with `path:line`), or measured on the user's own
save files; **[estimate]** a reasoned number that a prototype must confirm; **[assumption]** a judgement that has not
been checked.

## 6.1 Short answer

- **Scripts must run on the host only.** Script state, the RNG and every player check are local to one process.
  Running scripts on every client duplicates side effects and gives different results on each machine.
- **The hardest problem is not quests. It is "player".** Scripts, conditions, quests and dialogue all mean "the one
  local `PlayerCharacter`" (form `0x14`). `pPlayer` appears 3,539 times in 164 files (whole word, `*.cpp` and `*.h`;
  breakdown in section 4.4.1) **[verified]**.
- **Quest state is small and easy to replicate:** a flags byte, the current stage, a done bit per stage, a date per
  log entry and the quest script's variables. Only the journal and the active quest live on the player.
- **The save system can be reused well for the join transfer**, with the player's own records stripped out. A typical
  save of the user is 0.70–0.84 MB, or 0.23–0.25 MB after zlib **[verified]**.
- **The save system is only partly usable for delta replication.** Reuse its per-form serialisers and its
  `AddChange` dirty hook. Do not reuse its change map, which only grows. Fast state such as movement, AI and combat
  needs its own path.

## 6.2 Script engine

### 6.2.1 Compiled format and storage

| Item | What it is | Evidence |
|---|---|---|
| `Script` (SCPT form) | Header, source text, compiled bytecode, referenced-object list and variable list | **[verified]** `TESShared/TESScript.h:152` |
| `SCRIPT_HEADER` | Variable count, ref count, data size, and `bIsQuestScript` / `bIsMagicEffectScript` flags | **[verified]** `TESShared/TESScript.h:129-145` |
| Quest delay | `fQuestScriptDelay` and `fQuestScriptGetSecondsBuffer` are stored on the `Script` itself | **[verified]** `TESShared/TESScript.h:325-326` |
| `ScriptLocals` | Per-owner variables (stored as doubles) and the pending event ("action") list | **[verified]** `TESShared/TESScript.h:2724-2800` |
| Reference variables | Hold a form ID in the low dword of the double | **[verified]** `TESShared/TESScript.h:188-191` |
| Command record | `SCRIPT_FUNCTION`: name, opcode, parameters, execute, compile and condition callbacks, and the flag `bInvalidatesCellList` | **[verified]** `TESShared/TESScript.h:95-114` |

Locals live on their owner. An object reference keeps them in its extra data (`ExtraScript`). A quest keeps them in
`TESQuest::pScriptLocals` **[verified]** `TESShared/TESQuest.h:120`. A magic effect keeps them on its active effect.
Literal `player` in a script is a referenced object that resolves to form `0x14`, the `PlayerCharacter` singleton
**[verified]** `Oblivion/Misc/Main.cpp:3243`.

### 6.2.2 When scripts run

| Kind | Trigger | Owner reference | Evidence |
|---|---|---|---|
| Quest scripts | Every frame, for each enabled quest, gated by the delay (default 5 s, or `fQuestDelayTime`) | none | **[verified]** `TESShared/TES.cpp:3052-3063`, `TESShared/TESScript.cpp:1191-1221`, `:327` |
| Object scripts | Every frame, for references in the loaded interior or the attached exterior grid that have 3D | the reference | **[verified]** `TESShared/TES.cpp:3064-3080`, `TESShared/TESObjectCELL.cpp:765-800` |
| Run-once refs | A queue that empties once per frame | the reference | **[verified]** `TESShared/TES.cpp:3084-3095` |
| Event blocks | `OnActivate`, `OnAdd`, `OnHit`, `OnDeath`, … set a flag on the owner's locals; the next run consumes it | the reference | **[verified]** `TESShared/TESScriptFunctions.cpp:11608-11640`, `TESShared/TESObjectREFR.cpp:1719` |
| Magic effect scripts | Effect start, update (with elapsed seconds) and finish | the effect target | **[verified]** `TESShared/TESScript.cpp:2181-2195` |
| Stage result scripts | When a stage's log entry resolves | **always `pPlayer`** | **[verified]** `TESShared/TESQuestStage.cpp:65-70` |
| Dialogue result scripts | When an info is said | the NPC speaker | **[verified]** `TESShared/TESTopicInfo.cpp:1086-1097` |
| Console | Compiled and run as a partial script | the selected reference | **[verified]** `TESShared/TESScript.cpp:1225-1235` |

The frame loop calls `TES::RunScripts` right after `appCalendar.Update` **[verified]**
`Oblivion/Misc/Main.cpp:2921-2936`. Two details depend on the single player:

- The cell loop stops for the frame as soon as the player's parent cell changes **[verified]**
  `TESShared/TESObjectCELL.cpp:792`.
- Object scripts only run for references that have 3D loaded **[verified]** `TESShared/TESObjectCELL.cpp:781`.
  If co-op players are in different cells, the host must keep every player's cells loaded. Otherwise the scripts in a
  client's cell do not run at all. This depends on the multi-area loading question in track Q3 **[assumption]**.

`ScriptRunner` cannot run nested scripts. A second `Run` while one is active is refused with a warning
**[verified]** `TESShared/TESScriptRunManager.cpp:91-96`.

### 6.2.3 Command table

| Table | Size | Evidence |
|---|---|---|
| Block types (`GameMode`, `OnActivate`, …) | 31 | **[verified]** `TESShared/TESScriptFunctions.cpp:11608` |
| Script functions (opcode `0x1000+`) | 370-entry array, about 365 named | **[verified]** `TESShared/TESScriptFunctions.cpp:11644` |
| Console functions (opcode `0x100+`) | 270-entry array | **[verified]** `TESShared/TESScriptFunctions.cpp:12031` |
| OBSE commands (opcode `0x1400+`) | about 1,500 registrations | **[verified]** `OBSE/CommandTable.cpp:196-237` and following |

About 184 of the 365 vanilla function names start with `Get`, `Is`, `Has`, `Can` or `Same`. These are mostly
read-only. The rest change state **[verified]** (name count, a heuristic). Ten functions already carry
`bInvalidatesCellList = true`, for example `Activate`, `PositionCell` and `MoveToMarker` **[verified]**. This shows
that per-command metadata already exists. A replication class per command fits the same pattern.

### 6.2.4 Dispatch choke points

Every command goes through `ScriptCompiler::GetFunctionDef` (OBSE's table first, then vanilla)
**[verified]** `TESShared/TESScriptCompiler.cpp:1678-1703`. The execute callback has exactly four callers:

| Site | Covers | Evidence |
|---|---|---|
| `ScriptRunner::EvaluateLine` | Statement commands (`player.additem …`, `setstage …`) | **[verified]** `TESShared/TESScriptRunManager.cpp:519-580` |
| `Script::GetValue` | Function calls inside `set`/`if` expressions | **[verified]** `TESShared/TESScript.cpp:1282`, `:1380` |
| OBSE `ExpressionEvaluator::Evaluate` | OBSE `let`/`eval` expressions | **[verified]** `OBSE/ExpressionEvaluator.cpp:749` |
| `FLOW_SET` | Writes to locals, quest variables and globals (`set x to …`) | **[verified]** `TESShared/TESScriptRunManager.cpp:374-430` |

Condition functions (used by dialogue, quest targets, packages) have their own `pConditionFunction` callback. They
are read-only **[verified]** `TESShared/TESScript.h:110`.

**Assessment:** a natural, narrow choke point exists, and since we own the engine it costs nothing to hook. It is
useful for **gating and routing**: deciding whether a command may run on this machine, and sending presentation
commands to the right player. It is **not** a good replication format on its own:

- Command results depend on local state. For example, `AddItem` with a leveled list rolls against
  `pPlayer->GetLevel()` **[verified]** `TESShared/TESScriptFunctions.cpp:881`. Replaying the command on a client can
  roll a different item.
- Commands that create forms (`PlaceAtMe`, `CreateFullActorCopy`) allocate `0xFF` IDs locally (see 6.6).
- Side effects of commands reach the save system through `AddChange` anyway (see 6.5).

So the host should replicate **resulting state**, not commands. The exception is presentation-only commands.

### 6.2.5 Player-centric commands

- **58** of the vanilla function names name the player directly **[verified]**. Examples are `GetPCInFaction`,
  `ModPCFame`, `PayFine`, `GoToJail`, `SetPCExpelled`, `AdvancePCSkill`, `GetPCMiscStat`, `IsPCSleeping` and
  `DisablePlayerControls`.
- **92** command implementations in `TESScriptFunctions.cpp` read `pPlayer`. Examples are `AddItem`, `MoveTo`,
  `PlaceAtMe`, `StartConversation`, `SetActiveWeather` and `ModFactionRank` **[verified]**.
- **31** condition functions do the same **[verified]**. Examples are `GetDetected`, `GetLOS`, `GetFame`,
  `IsInCombat` and `GetFactionRankDifference`.
- On top of that, every `GetDistance player`, `GetIsID Player`, `IsActionRef player` and `player.<cmd>` in data
  compares against form `0x14`. This sits in plugin data, not in engine code, so it cannot be counted from source
  **[assumption]**.

### 6.2.6 Scenario A: every client runs scripts locally

| What breaks | Why | Evidence |
|---|---|---|
| Duplicated side effects | `SetStage`, `AddItem`, `PlaceAtMe` and `MoveTo` run once per machine | design reasoning **[assumption]** |
| Divergence | `GetRandomPercent` uses the process-global CRT `rand()` with a time seed | **[verified]** `TESShared/TESConditionFunctions.cpp:771-778`, `TESShared/GlobalFunc.cpp:156-171` |
| Divergent timers | The quest delay and `GetSecondsPassed` use local wall-clock frame time | **[verified]** `TESShared/TESScript.cpp:1195-1200`, `TESShared/TESConditionFunctions.cpp:1797-1807` |
| Different script sets | Object scripts run only for refs whose 3D is loaded, which differs per client | **[verified]** `TESShared/TESObjectCELL.cpp:781` |
| Different "player" | Each machine's `0x14` is its own character, so conditions answer differently | **[verified]** `TESShared/TESQuestStage.cpp:54` |
| Form ID collisions | Each machine allocates `0xFF000800+` on its own | **[verified]** `TESShared/TESDataHandler.cpp:1169`, `:1632-1648` |

**Verdict:** not viable. Lockstep would need a shared RNG stream, a fixed timestep, identical cell sets and identical
player state. The engine was not built for any of these.

### 6.2.7 Scenario B: only the host runs scripts

The host runs every quest, object, effect and result script. Clients run no gameplay scripts. Effects reach clients
in three ways:

| Class | Examples | Path to the client |
|---|---|---|
| World state | `Enable`/`Disable`, `AddItem`, `SetStage`, `Lock`, `SetOwnership`, `SetPos`, `MoveTo`, `SetGlobal` | State replication (`AddChange` hook plus per-form serialiser, see 6.5) |
| Presentation | `MessageBox`, `Message`, `PlaySound`, `ShowXMenu`, fades, camera, `DisablePlayerControls` | Routed at the dispatch choke point to the target player's client |
| Events | A client activates, picks up, hits or kills something | Client sends an intent; the host sets the action flag and its script consumes it |

`MessageBox` needs extra care. The answer is a single static pair `m_iButtonOwner`/`m_cButtonValue`
**[verified]** `TESShared/TESScript.h:177-179`, `TESShared/TESScriptFunctions.cpp:9429-9437`, `:2970`. Only one box
can be open at a time, and the reply must travel back to the host before `GetButtonPressed` sees it.

## 6.3 Quests

Oblivion quests have stages, log entries and targets. They have no objectives (those came with Skyrim).

| State | Where | Size | Evidence |
|---|---|---|---|
| Flags: enabled `0x1`, completed `0x2`, repeat stages `0x8` | `TESQuest::data.ucFlags` | 1 B | **[verified]** `TESShared/TESQuest.h:38-44`, `:104` |
| Current stage | `cCurrentStage` | 1 B | **[verified]** `TESShared/TESQuest.h:121` |
| Done per stage | `TESQuestStage::m_Data.bIsDone` | 1 B each | **[verified]** `TESShared/TESQuestStage.h:64-67` |
| Log date per stage item | `TESQuestStageItem::m_pLogDate` | 4 B each | **[verified]** `TESShared/TESQuestStage.h:144` |
| Quest variables | `pScriptLocals` | 8 B per variable | **[verified]** `TESShared/TESQuest.h:120` |
| Targets (quest markers) | Condition list plus target ref; computed, not stored | derived | **[verified]** `TESShared/TESQuestTarget.h:49-54` |
| Journal, active quest, shown targets | `PlayerCharacter::listQuestLog`, `pActiveQuest` | per player | **[verified]** `Oblivion/AI/PlayerCharacter.h:1568-1570` |

How `SetStage` works **[verified]**:

1. `SetStageFunction` calls `TESQuest::SetStageDone` (`TESShared/TESScriptFunctions.cpp:3573-3584`).
2. `SetStageDone` sets the enabled flag and the current stage, then marks `CHANGE_QUEST_FLAGS` and
   `CHANGE_QUEST_STAGES` (`TESShared/TESQuest.cpp:423-445`).
3. `TESQuestStage::SetDone` resolves each stage item (`TESShared/TESQuestStage.cpp:161-174`). For every item whose
   conditions are true **for `pPlayer`**, `Resolve` does the following (`:47-70`):
   - stamps the game date;
   - completes the quest if the item ends it;
   - adds the entry to **the player's** journal;
   - runs the result script with **`pPlayer` as owner**.

Quest targets are also evaluated against `pPlayer`. The closest load door is computed from the player
**[verified]** `TESShared/TESQuest.cpp:391-412`.

**What to replicate per quest:** the flags, the current stage, the done bits, the log dates and the variables. A
quest's change record averages about 22 bytes (255–274 records, 5.4–5.9 KB in the user's saves) **[verified]**. That
is trivial. The real decisions are design questions:

- Does every player get the journal entry?
- Which player's conditions gate a stage item?
- Who is "player" in the result script?

The host-authoritative answer is: the host evaluates everything, and every client receives the journal entries
**[assumption]**.

## 6.4 Dialogue

| Step | What happens | Evidence |
|---|---|---|
| Start | `MenuTopicManager` (a singleton) is initialised with the speaker and an optional forced greeting | **[verified]** `Oblivion/Dialogue/MenuTopic.cpp:322-370` |
| Topic list | Built from **`pPlayer->GetTopicList()`**, the player's known topics | **[verified]** `Oblivion/Dialogue/MenuTopic.cpp:360-367`, `Oblivion/AI/PlayerCharacter.h:1568` |
| Info choice | `TESTopic::GetMatchingInfo(…, speaker, pPlayer)` evaluates the info conditions | **[verified]** `Oblivion/Dialogue/MenuTopic.cpp:342`, `:445` |
| Choice | `MenuTopicManager::Update` adds topics to the player, runs the result script on the speaker and follows choices | **[verified]** `Oblivion/Dialogue/MenuTopic.cpp:379-418` |
| Said once | `RunResult` sets `bSaidOnce` and `CHANGE_TOPIC_SAIDONCE` | **[verified]** `TESShared/TESTopicInfo.cpp:1093-1097` |
| New topics | `AddTopicList` calls `pPlayer->AddTopics` | **[verified]** `TESShared/TESTopicInfo.cpp:1079-1082` |
| Disposition | Stored per target actor (`DispModifierList`) | **[verified]** `Oblivion/AI/Actor.cpp:1004-1008`, `Oblivion/AI/Actor.h:1467`, `:1542` |
| Persuasion | The minigame reseeds the global RNG with the wall clock | **[verified]** `Oblivion/Interface/Menus/PersuasionMenu.cpp:431-436` |

Good news: `GetMatchingInfo` already takes the target as a parameter **[verified]** `TESShared/TESTopic.h:238-246`.
Disposition is already per target actor. The obstacles are:

- the singleton menu manager;
- the topic list owned by the player;
- the 31 condition functions that read `pPlayer` inside;
- menu mode, which pauses the game (track Q3/Q7).

**Who owns a conversation:** the host owns the NPC and runs conditions and result scripts. The client that started
the conversation owns the UI and sends its topic choices. Each NPC can talk to one player at a time. Conditions must
take "the talking player" as the target. That needs a per-call player context for the condition functions, not a
global **[assumption]**. NPC-to-NPC conversations (`Conversation`, `DialoguePackage`) are AI and run on the host.

## 6.5 Save system

### 6.5.1 How a form marks itself changed

- `TESForm::AddChange(flag)` calls `TESSaveLoadGame::AddChange`. That function ORs the flag into the `ChangesMap`
  entry for the form ID. Temporary forms are skipped, and so is everything while data is being cleared
  **[verified]** `TESShared/TESForm.cpp:682-685`, `TESShared/TESSaveLoadGame.cpp:501-516`.
- Flags are per form type. A bit can mean different things for doors, actors and cells
  **[verified]** `TESShared/Defines.h:13-90`. Examples are `CHANGE_REFR_MOVE`, `CHANGE_REFR_INVENTORY`,
  `CHANGE_REFR_DISABLE_STATE`, `CHANGE_ACTOR_LIFESTATE`, `CHANGE_QUEST_STAGES` and `CHANGE_TOPIC_SAIDONCE`.
- There are **171 `AddChange` call sites in 28 files** **[verified]**.
- **35 classes override `SaveGame(UInt32 flags)`**, with matching `GetSaveSize`/`LoadGame`. They range from
  `TESForm` up to `Actor`, `PlayerCharacter`, the process levels and the projectiles **[verified]**.
- Movement marks the change on every write: `SetLocationOnReference` and `SetAngleOnReference*` call
  `AddChange(CHANGE_REFR_MOVE)` **[verified]** `TESShared/TESObjectREFR.cpp:4806-4810`, `:1099-1119`.
- **Not everything marks a change.** `TESGlobal::SetValue` does not; all globals are saved wholesale
  (`TESShared/TESGlobal.h:53`, `TESShared/TESSaveLoadGame.cpp:5045-5091`). `ScriptLocals::SetVariable` does not
  either (`TESShared/TESScript.cpp:751-764`). Quest locals are instead force-marked once and stay marked
  (`TESShared/TESQuest.cpp:245`) **[verified]**.

### 6.5.2 File layout

Written by `TESSaveLoadGame::SaveGame` **[verified]** `TESShared/TESSaveLoadGame.cpp:899-1134`:

| Order | Section | Evidence |
|---|---|---|
| 1 | Header: player name, level, location, game date, play time, screenshot | **[verified]** `:6829` |
| 2 | Plugin list (file names only) | **[verified]** `:4098-4113` |
| 3 | Global data: next form ID, worldspace, grid, player location, globals, `TES`, process lists, spectator events, sky, created base objects, quick keys, HUD, interface, regions | **[verified]** `:7210-7265` |
| 4 | Change records: form ID, type, flags, version, size, then the form's `SaveGame(flags)` | **[verified]** `:937-1050` |
| 5 | Shivering Isles player record (`0xFEFFFFFF`) | **[verified]** `:1051-1074` |
| 6 | Temporary effects, form ID array, worldspace ID array | **[verified]** `:1077-1100` |
| 7 | OBSE co-save (`.obse`): mod list, OBSE globals, string and array variables | **[verified]** `:1106`, `OBSE/InternalSerialization.cpp:17`, `:98`, `:186-191` |

### 6.5.3 Measured save sizes

Parsed read-only from the user's 12 saves. Character level 1, 4–40 minutes of play. The parser's end offset matched
the file size exactly **[verified]**.

| Part | Range |
|---|---|
| Whole file | 703–839 KB |
| Header with screenshot | 78–128 KB |
| Globals | 94–95 entries, under 0.8 KB |
| Change records | 4,689–5,768 records, 599–695 KB |
| … of which actor refs (ACHR) | 1,912–2,042 records, 390–419 KB (about 55% of the file) |
| … NPC base records | 1,569–1,680 records, 96–103 KB |
| … object refs (REFR) | 464–1,228 records, 53–95 KB |
| … quests (QUST) | 255–274 records, 5.4–5.9 KB |
| Created base objects | 0 |
| `0xFF` change records | 0–18 |
| Compressed with zlib level 6 (whole file) | 228–246 KB |

Even a 4-minute save already holds about 1,900 actor change records **[verified]**. So the baseline is dominated by
the world's actors, not by play time. A late-game save with many created spells, potions and visited cells will be
larger: an estimated 2–5 MB raw, 1–2 MB compressed **[estimate]**. Either way it is a small join transfer on today's
connections **[estimate]**.

### 6.5.4 The serialiser already runs during play

- `UnloadForm` serialises a form's changes into its `ChangeData` buffer when its cell unloads. It skips the player
  **[verified]** `TESShared/TESSaveLoadGame.cpp:5838-5905`. It is called from cell, reference and actor unloading
  (`TESShared/TESObjectCELL.cpp:1642`, `Oblivion/AI/Actor.cpp:1778`).
- `LoadForm` applies a stored buffer to a form. It requires the loading state
  **[verified]** `TESShared/TESSaveLoadGame.cpp:827-886`. Exterior grid loads switch that state on during play to
  run the init pass **[verified]** `TESShared/TES.cpp:3419-3428`.
- `SetUseNumericIDArray` writes raw form IDs instead of indices into the save's form ID table
  **[verified]** `TESShared/TESSaveLoadGame.h:829`, `TESShared/TESSaveLoadGame.cpp:3966-3980`. Buffers written this
  way are self-contained, which is what a network message needs.
- `GetSimulatedSaveSize` runs the writer without a file to measure the size **[verified]**
  `TESShared/TESSaveLoadGame.h:1395`.

Limits:

- The writer uses one global buffer pointer and a critical section. It runs on the main thread only and cannot be
  re-entered **[verified]** `TESShared/TESSaveLoadGame.h:1619`, `TESShared/TESSaveLoadGame.cpp:836`.
- `LoadGame(flags)` was written for forms that are being built or reverted. Applying it to a live actor that has 3D,
  a high process and Havok has not been checked **[assumption: unsafe without work]**.

### 6.5.5 Reuse for (a) join transfer and (b) delta replication

**(a) Join transfer: yes, with changes.** The host writes a save into memory and the client loads it. This is the
cheapest correct way to transfer the whole world: change records, globals, sky, process lists, created forms and the
OBSE co-save. Changes needed **[assumption]**:

1. Strip or replace the player records: `0x14` `PlayerCharacter`, the `0x7` base NPC with skills, factions and
   spells, and the `0xFEFFFFFF` SI record. Otherwise every client becomes the host's character. Each client brings
   its own character, and the host spawns it as a remote-player actor.
2. Skip the screenshot. Use raw form IDs or keep the ID table.
3. Check the load order (see 6.6).

The cost is a full world revert and a load screen on the joining client. This is acceptable for drop-in.

**(b) Delta replication: partly.**

| Reuse | Do not reuse |
|---|---|
| `AddChange` as the dirty notification: one hook, 171 call sites already in place | `ChangesMap` itself: its flags accumulate from the start of the game and are never cleared (no per-tick delta) |
| Per-form `SaveGame(flags)`/`LoadGame(flags)` as the serialiser for slow-changing state: doors, locks, containers, ownership, disabled state, quests, factions, said-once topics | Fast-changing state: actor movement, AI process, animation, combat. `CHANGE_REFR_MOVE` fires on every position write, and an actor record averages about 200 B |
| The `0xFF` created-base-object records, which are plugin-format records, as the way to ship new enchantments and potions | Change flags as the only source: globals and script locals change without a mark and need value diffing |

## 6.6 Form IDs and created forms

| Topic | Finding | Evidence |
|---|---|---|
| Plugin forms | The top byte is the load-order index, remapped on load through `m_pFileIndexArray` | **[verified]** `TESShared/TESSaveLoadGame.cpp:1961-1973` |
| Load order check | Plugins are matched **by file name only**. A missing plugin only gives a warning. There is no checksum or hash | **[verified]** `TESShared/TESSaveLoadGame.cpp:5647-5705` |
| Created IDs | One counter from `0xFF000800`, skipping IDs in use or in the change map | **[verified]** `TESShared/TESDataHandler.cpp:1169`, `:1632-1670` |
| What gets `0xFF` | Created base objects (custom spells, enchanted items, potions) and created references (`PlaceAtMe`, dropped items and other runtime references): any new form without an ID takes the next one | **[verified]** `TESShared/TESForm.cpp:1610-1613`, `TESShared/TESDataHandler.cpp:1687-1737`, `TESShared/TESSaveLoadGame.cpp:2220` |

How host and client can agree **[assumption]**:

- **The host is the only allocator of persistent `0xFF` IDs.** Clients never create persistent forms; they send an
  intent instead, for example "enchant this" or "drop this".
- Client-only temporary visuals use a separate range, or a net-ID map that is never saved.
- The join handshake compares a **load-order hash**: file names, sizes and a CRC or modification time. Today's
  check, by name only, is too weak, because the same name with a different version desyncs silently. OBSE also
  saves its own mod list (`OBSE/InternalSerialization.cpp:17`).

## 6.7 Global state relevant to sync

| State | Where | Note | Evidence |
|---|---|---|---|
| Global variables | `TESGlobal::fValue`, 94–95 in the user's saves | No change mark; send all values (under 1 KB) or diff them | **[verified]** `TESShared/TESGlobal.h:43`, `:53` |
| Game time | Globals `GameYear`, `GameMonth`, `GameDay`, `GameHour`, `GameDaysPassed`, `TimeScale` | Advanced locally per frame, only outside menu mode | **[verified]** `Oblivion/Misc/calendar.h:58-63`, `Oblivion/Misc/calendar.cpp:99-125`, `Oblivion/Misc/Main.cpp:2919-2921` |
| Weather | `Sky::pCurrentWeather`, `pDefaultWeather`, `pOverrideWeather`; the climate picks at random | Host picks, clients receive | **[verified]** `TESShared/Sky/Sky.h:309-312`, `TESShared/Sky/Sky.cpp:2082`, `:817-830` |
| Crime gold | Per `Character` (`CHANGE_CHARACTER_EXTRA_CRIMEGOLD`) | Already per actor, so it can be per player | **[verified]** `Oblivion/AI/Character.cpp:481-496` |
| Faction rank | On the actor base (`CHANGE_ACTOR_BASE_FACTIONS`) | The player's ranks sit on the player's base NPC | **[verified]** `TESShared/TESActorBaseData.cpp:319-323` |
| Expelled and similar flags | On `TESFaction` (`CHANGE_FACTION_FLAGS`) | Global per faction: one shared state for all players | **[verified]** `Oblivion/AI/Character.cpp:1377` |
| Fame, infamy, misc stats, crime counts | `PlayerCharacter` (`iPCFame`, 28 misc stats) | Per player; decide whether to share | **[verified]** `Oblivion/AI/PlayerCharacter.cpp:2349-2361` |
| Map markers found | Extra data on marker refs (`CHANGE_MAPMARKER_EXTRA_FLAGS`) | World state, shared | **[verified]** `TESShared/ExtraDataList.cpp:668` |
| Known topics, journal, active quest | `PlayerCharacter` | Per player | **[verified]** `Oblivion/AI/PlayerCharacter.h:1568-1570` |

## 6.8 Determinism hazards

| Hazard | Detail | Evidence |
|---|---|---|
| Global RNG | On PC, `Random()` is CRT `rand()`, seeded with `time(0)`; 148 `Random(` and 42 `rand()` call sites share it | **[verified]** `TESShared/GlobalFunc.cpp:156-171` |
| Reseeding | Persuasion, lockpicking and gameplay formulas reseed the shared RNG | **[verified]** `Oblivion/Interface/Menus/PersuasionMenu.cpp:434`, `Oblivion/Interface/LockPickMenu.cpp:566`, `TESShared/GamePlayFormulas.cpp:1952` |
| `GetRandomPercent` | `Random() % 100` | **[verified]** `TESShared/TESConditionFunctions.cpp:771-778` |
| Frame time | `GetSecondsPassed` is the frame delta; scripts integrate it themselves | **[verified]** `TESShared/TESConditionFunctions.cpp:1797-1807` |
| Quest delay | Counts down in wall-clock seconds | **[verified]** `TESShared/TESScript.cpp:1195-1200` |
| Leveled lists | Rolled against the local player's level | **[verified]** `TESShared/TESScriptFunctions.cpp:881`, `:9916` |
| Script order | Quest list order, then cell reference list order; stops early on a cell change | **[verified]** `TESShared/TES.cpp:3052-3080` |

**Assessment:** with host authority none of these matter, because only one machine decides. They only rule out
lockstep **[assumption]**.

## 6.9 Implications for co-op

| Item | Approach | Difficulty |
|---|---|---|
| Script execution | Host only; clients run none. Gate at `GetFunctionDef`/`EvaluateLine` | **Medium** |
| Presentation commands | Classify commands with a field like `bInvalidatesCellList`; route `MessageBox`, sounds, menus and controls to the target client; make `MessageBox` state per player | **Medium** |
| Client events (activate, pick up, hit) | Client sends an intent; the host sets the action flag and runs the block | **Medium** |
| "player" identity in scripts, conditions, quests and dialogue | Choose (i) "player" means the host and remote players act as companions, as TiltedEvolution does, or (ii) engine-level per-call player context and "any player" semantics for selected functions (`GetIsID`, `GetDistance`, `IsActionRef`, conditions) | **Very high** for (ii), **Medium** for (i) |
| Object scripts in clients' cells | The host must keep every player's cells loaded and run them (depends on Q3) | **High** |
| Quest state | Replicate flags, stage, done bits, log dates and variables; mirror the journal to every client | **Low** |
| Stage conditions and result scripts | Evaluate on the host; decide which player's conditions count | **Medium** |
| Dialogue | Host owns the NPC; client UI; one speaker per player; player target passed explicitly; menu mode must not pause the host | **High** |
| Join transfer | In-memory save without the player records, plus the OBSE co-save, then a client load screen | **Medium** |
| Slow world-state deltas | `AddChange` hook into a network dirty set, serialised with `SaveGame(flags)` and raw IDs | **Medium** |
| Fast state (movement, AI, combat) | Own snapshot and interpolation path (tracks Q4/Q5); not the change forms | **High**, outside this track |
| Globals, time, weather | Host-authoritative broadcast; value diff for globals | **Low** |
| Form IDs | Host allocates all persistent `0xFF` IDs; load-order hash at join | **Medium** |
| Per-player stats (fame, crime, factions) | Decide shared or per player; faction flags are global today | **Medium** |
| OBSE scripts and co-save | Host only; include string and array variables in the join transfer | **Medium** |

### Verdict on reusing the save system for replication

- **Join transfer: reuse it.** The save writer already captures the complete world in a compact, versioned,
  load-order-aware format. It is under 1 MB raw and about 0.25 MB compressed for the user's saves **[verified]**.
  It needs a player-record filter and a load-order hash. It is the strongest reusable asset in this track.
- **Delta replication: reuse the parts, not the mechanism.**
  - Reuse `AddChange` as the dirty hook and `SaveGame(flags)`/`LoadGame(flags)` as the serialiser for slow-changing
    world state.
  - Build a separate network dirty set, because the save's `ChangesMap` only grows.
  - Diff globals and script variables, because they change without a mark.
  - Before relying on `LoadGame`, make it safe to apply to live, 3D-attached forms.
  - Do not use it for movement, AI or combat.
