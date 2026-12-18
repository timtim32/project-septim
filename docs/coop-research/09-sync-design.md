# 9. System-by-system sync design

Per game system: what is replicated, who owns it, how it travels (channels of
[section 8.5](08-proposed-architecture.md)), what changes in the engine, how TiltedEvolution (TE) or others did it,
and the difficulty. Difficulty uses the scale of section 5.12: **S** days, **M** 1–3 weeks, **L** 1–2 months,
**XL** more, for one engineer who knows the codebase **[estimate]**. All designs assume the **tethered** area model (section 8.4) unless stated.

## 9.1 Overview

| # | System | Owner | Channel | Engine change | Difficulty |
|---|---|---|---|---|---|
| 1 | Remote players | owning client | player state, animation events | `Character` puppet, runtime base form | M |
| 2 | "The player" in behaviour code | host | – | player set instead of `pPlayer` in detection, crime, greetings, music, level | L–XL |
| 3 | NPC and creature movement | host | actor snapshots | puppets on clients (AI off) | M |
| 4 | Animation | simulation owner | animation events | `ForceSection` replay, idle IDs, variant | M |
| 5 | Melee and ranged combat | host decides, client predicts | requests, world events | split `AttackHandling` into resolve and present | L |
| 6 | Projectiles | host | world events | spawn and impact events, cosmetic flight on clients | M |
| 7 | Magic | host | requests, world events | effects as events, rolls on the host | M–L |
| 8 | Actor values, death | host | world events | change flags already exist per modifier list | S–M |
| 9 | Ragdolls, clutter physics | host | actor snapshots (settled pose) | host-owned bodies, local cosmetic debris | M |
| 10 | Inventory, equipment, containers | host | requests, world events | item transfer as requests, change forms out | M |
| 11 | Doors, locks, activators | host | requests, world events | activation as a request | S–M |
| 12 | Quests, journal, globals | host | world events | quest change forms out; client journal read-only | see 9.12 |
| 13 | Scripts | host / sim owner | world events | script side effects captured at one choke point | see 9.13 |
| 14 | Dialogue | host | requests, world events | remote dialogue menu driven by host | M–L |
| 15 | Time and weather | host | world events | six globals plus `Sky` state | S |
| 16 | Randomness | host | – | a separate gameplay RNG on the host | S |
| 17 | Level scaling | host | – | `PartyLevel()` | S–M |
| 18 | Created forms | host | world events | host is the only allocator | M |
| 19 | Join snapshot, saves | host | session | in-memory save plus character records | see 9.19 |

## 9.2 Remote players

**What.** Each remote player exists on every other machine as a `Character` reference with a runtime-created NPC base
form carrying race, appearance (FaceGen), equipment and stats. AI is switched off with the existing
`bProcessMe`/`SetActorsAI` path (section 5.4); `Actor::Update` must still run in reduced form, because that switch
also skips it (section 5.1).

**How.** The owner sends player state at 30 Hz. Receivers drive the character controller by velocity toward the
interpolated position and snap when the error exceeds a threshold (section 5.5). The playback clock follows TE's
jitter-adaptive design (section 2.7, 3.3).

**Not:** a second `PlayerCharacter`. `PlayerCharacter` owns input, camera and the grid (section 4.4); a remote player
needs none of that. TE also spawns remote players with `Actor::Create` (section 2.7). **Difficulty: M.**

## 9.3 "The player" in behaviour code

`pPlayer` is used about 3,539 times in 164 files, with about 654 identity checks (section 4.4). They fall into three
groups, and each needs a different fix:

| Group | Example | Fix |
|---|---|---|
| Local presentation | camera, HUD, menus, audio listener, input | unchanged: on every machine `pPlayer` is the local player |
| Any player | detection (`RunDetection` starts from the player), greetings, combat music, hostility, "is the target a player" | `IsAnyPlayer(actor)` and iteration over a **player set** |
| One specific player | quest reward to "the player", bounty, crime witness, level scaling | an **acting player** in context (scripts) or a per-player record (bounty, fame) |

The work is mechanical but long and has a bug tail: every site must be read and classified. It can be phased:
detection and combat targeting first (needed for fighting together), then crime, then the rest (section 5.12, item 3).
**Difficulty: L–XL** (largest single work item after the area model).

## 9.4 NPC and creature movement

The host simulates all NPCs. Clients receive actor snapshots and drive puppets exactly like remote players (9.2).
Combat targeting is already actor-generic: `GetFacingTarget` scans the whole high process list (section 5.1), so
remote players as real `Character` references are valid targets and allies without extra work. Pathfinding runs only
on the host; it already builds paths on a background thread (section 5.4). **Difficulty: M.**

## 9.5 Animation

Replicate the five animation sections as events: group code, action, sequence variant and time, applied with
`Animation::ForceSection` (section 5.6). The sequence variant is chosen at random (`Animation.cpp:432`) and must travel
with the event. Idle animations are chosen by walking `TESIdleForm` condition trees that may use `GetRandomPercent`,
so the simulation owner picks and the idle form ID travels (section 5.6). Text-key side effects (sounds, footsteps)
play locally; text keys with gameplay effects (`Hit`, cast release) fire only on the host (9.5, 9.6). TE needs action
replay plus per-graph variable tables because Skyrim has behaviour graphs; Oblivion's KF groups make this much
simpler (sections 3.3, 3.17). **Difficulty: M.**

## 9.6 Melee and ranged combat

**Fact.** Gameplay fires from the machine that plays the attacker's animation: the `Hit` text key calls
`AttackHandling` / `ReleaseCast` (`Actor.cpp:14970-15024`); `AttackHandling` (`Actor.cpp:6815-7314`) mixes rules with
sounds, UI and the fork's Game Feel calls (section 5.7).

**Design.**

1. Split `AttackHandling` into **resolve** (hit test, damage, block, stagger, disarm, knockdown, death, all random
   rolls) and **present** (sound, blood, flinch, hit-stop, camera shake, Game Feel).
2. **Local player attacks:** the client plays the swing and runs the hit test locally at the `Hit` key (it has the
   best view of where the target was), then sends a **hit request** (attacker, target, weapon, power attack, hit
   position). It plays the presentation immediately.
3. **Host:** checks plausibility (range, target alive, attack in progress, trusted friends so no anti-cheat) and runs
   **resolve**. The result (damage, stagger, death) goes out as world events. Everyone plays the presentation for
   NPC-caused hits from the host's events.
4. **NPC attacks** run entirely on the host; clients see the animation and the result.

This is the "client-predicted hit, host-confirmed damage" model of section 7.4.2. TE lets the attacker's client compute
damage and sends health as deltas that never resynchronise (section 3.4); SkyMP decides damage on its server with a
simplified formula (section 3b.5). We keep the game's own formula on the host. **Difficulty: L** (the split touches
the fork's Game Feel code as well).

## 9.7 Projectiles

Arrows and spell projectiles are spawned by the simulation owner of the shooter. The spawn event carries origin,
direction, speed and the projectile's form; clients fly a cosmetic copy. Impacts that count are decided on the host
(for a local player's arrow: the client's local impact becomes a hit request, as in 9.6). TE needs a forced launch
origin to make projectiles line up (section 3.5). **Difficulty: M.**

## 9.8 Magic

Casting is an animation event plus a cast request; the host applies effects with the game's own code, including the
random rolls for resist, absorb and reflect (`Actor.cpp:3003-3024`, section 5.8). Active effects belong to the target
and tick in `MagicTarget::UpdateTarget` even with AI off (section 5.8); on clients that ticking must not change values,
only drive shaders, lights and sounds. Summons are host-created actors; script effects run on the host. TE keeps a
growing list of exceptions (summons, slow time, detect life) because effects are replayed per client (section 3.5).
**Difficulty: M–L.**

## 9.9 Actor values and death

Actor values are a base on the form plus three modifier lists (script, game/damage, magic), and each list already has
its own save change flag (section 5.3.3). The host sends **absolute values** on change (never deltas; TE's delta-only
health drifts permanently, section 3.4). Death is a host event with the killing blow's impulse; the ragdoll result is
host-owned (9.10). **Difficulty: S–M.**

## 9.10 Ragdolls and loose physics

Physics is not deterministic across machines; lockstep is ruled out (sections 5.9, 7.4). Havok steps at a fixed 1/60 s
with at most four steps per frame (`bhkWorld.cpp:2448`). **Design:** the host owns ragdolls and moving clutter; it sends
the transforms of moving bodies at a low rate and the settled pose when they come to rest, so a body lies in the same
place for everyone. Flinches, debris, blood and the fork's hit reactions stay local and cosmetic. A player pushing
clutter sends a request; the host simulates the push. **Difficulty: M** (host-owned); owner transfer for player-pushed
objects would be **L** and is not needed for the first version.

## 9.11 Inventory, equipment, containers, doors and locks

All are host data. Every client action is a request: take, put, equip, drop, activate, pick a lock (the minigame is
local, the outcome is the request, section 10.9). The host applies it with the engine's own functions and sends the
change form deltas. Containers grant one user at a time (as SkyMP does, section 3b.5). TE only tracks doors and
containers, sets their state from whichever client reports first, and loses it when the cell empties (section 3.7);
with one host and the change-form system there is no such gap. **Difficulty: M** for inventory and equipment,
**S–M** for doors, locks and activators.

## 9.12 Quests, journal and globals

**Fact.** Per quest the state is a flags byte, the current stage, a done bit per stage, a 4-byte log date per stage
item and the quest variables; a quest's change record averages about 22 bytes in the user's saves (section 6.3).
`SetStage` marks `CHANGE_QUEST_FLAGS` and `CHANGE_QUEST_STAGES`, resolves each stage item against `pPlayer`, adds
journal entries to **the player's** quest log and runs the result script with `pPlayer` as owner
(`TESQuestStage.cpp:47-70`, section 6.3). Global variables have no change mark (section 6.7).

**Design.**

- Quest scripts and stage result scripts run **only on the host**. Clients never call `SetStage`.
- The host sends quest change forms (flags, stage, done bits, log dates, variables) as world events.
- Each client keeps a **read-only mirror** of the journal: when a quest stage item resolves on the host, every client
  adds the same entry to its local `PlayerCharacter::listQuestLog`. Shown quest targets are computed locally from the
  replicated quest state; the active quest is a local choice.
- Globals: the host diffs the ~95 globals each network tick (under 1 KB in total) and sends changes.

TE relays stages and re-runs them with `ScriptSetStage` on every client, with a large special case for scenes, and
gives joiners no catch-up (section 3.8). TES3MP's FAQ says quests break without a shared journal (section 7.2.5). With
the host as the only runner and the save as the join snapshot, both problems disappear. **Difficulty: S–M** for the
state; the hard part is "who is the player" (9.13).

## 9.13 Scripts and "the player"

**Fact.** Scripts cannot run on every machine: they share a time-seeded global RNG, use local frame time, run only for
references loaded on that machine, see a different "player" on every machine and allocate created form IDs locally
(section 6.2.6). Every command goes through `ScriptCompiler::GetFunctionDef`, and the execute callback has exactly four
callers (section 6.2.4). There is already a per-command flag (`bInvalidatesCellList`) that is a precedent for a
replication class per command.

**Design.**

1. **Where scripts run.** Host only, for quest, object, magic-effect, dialogue-result and package scripts. Clients run
   none (gate at the four dispatch callers). In the tethered model every script-carrying reference near any player is
   loaded on the host, so nothing is skipped (section 6.9 notes this dependency on the area model).
2. **How effects reach clients.** By **resulting state**, not by replaying commands: replaying `AddItem` with a leveled
   list would roll a different item on the client (`TESScriptFunctions.cpp:881`, section 6.2.4). World state flows
   through the change-form path (9.19). **Presentation commands** (`MessageBox`, `Message`, `PlaySound`, fades,
   `DisablePlayerControls`, menus) get a replication class in the command table and are routed to the client of the
   player concerned. `MessageBox` answers come back as a request; the single static button-owner pair
   (`TESScript.h:177-179`) becomes per player.
3. **Client events.** A client activating, picking up or hitting something sends a request; the host sets the action
   reference and runs the `OnActivate`/`OnHit`/... block itself.
4. **Who is "the player".** This is the hardest decision in the script layer:

| Option | Meaning | Cost | Effect in play |
|---|---|---|---|
| **P1. Host is the player** | `pPlayer` on the host is the host's character; remote players are like companions. TE's de-facto model | **medium** | Quest rewards and dialogue rewards (`player.additem`) go to the host; scripted checks such as `GetDistance player` only see the host |
| **P2. P1 plus any-player semantics** | As P1, but a curated set of conditions and functions treats every player as "the player": `GetIsID player`, `IsActionRef player`, `GetDistance player` (nearest player), `GetDetected`, `GetLOS`, trigger zones, and rewards in dialogue go to the talking player | **high** | Most quests work wherever a client stands; rewards go to whoever earned them in dialogue |
| **P3. Full acting-player context** | Every call has an explicit player: the activator, the speaker, the attacker, else the nearest player | **very high** (58 player-named functions, 92 command implementations and 31 condition functions read `pPlayer`, section 6.2.5) | Closest to "everyone is the hero" |

**Recommendation: P1 for the first playable version, then P2**, function by function, driven by quest testing. P3 is
not worth its cost: Oblivion's quest data was written for one hero, and P2 covers the visible cases. Note that `pPlayer`
cannot simply be swapped to a remote player during a script call: remote players are `Character` puppets, not
`PlayerCharacter` (9.2). **Difficulty: M (P1), L–XL (P2).**

## 9.14 Dialogue

**Fact.** Dialogue runs through the `MenuTopicManager` singleton, builds the topic list from the player's known topics,
evaluates info conditions with `GetMatchingInfo(…, speaker, pPlayer)`, runs result scripts on the speaker and adds new
topics to the player. `GetMatchingInfo` already takes the target as a parameter, and disposition is already stored per
target actor (section 6.4). Dialogue enters menu mode, which pauses the host (section 4.5).

**Design.** The client that starts a conversation owns the **UI**; the host owns the **NPC**. The client sends "talk
to X"; the host marks the NPC busy, evaluates greeting and topic infos for the talking player (P1: still against the
host's player for most conditions; P2: passes the talking player as the target, which `GetMatchingInfo` already
accepts), and sends the lines to show (info IDs, voice file, subtitle). Topic choices come back as requests. Result
scripts run on the host. Known topics are mirrored to every player, like the journal. The host's world keeps running
during the conversation (rule 1 of section 10). **Difficulty: M–L.**

## 9.15 Time and weather

The host owns the six time globals (`GameYear`, `GameMonth`, `GameDay`, `GameHour`, `GameDaysPassed`, `TimeScale`) and
the `Sky` weather state (current, default and override weather; the climate pick is random, section 6.7). It sends the
time once per second plus on every skip, and weather on change with the transition progress. Clients do not advance
their calendar or pick weather. TE has to follow the furthest-ahead player's date because there is no single owner
(section 3.10). **Difficulty: S.**

## 9.16 Randomness

On PC, `Random()` is CRT `rand()` seeded with `time(0)`, shared by 148 `Random(` and 42 `rand()` call sites and reseeded
by persuasion, lockpicking and gameplay formulas (section 6.8). Under host authority this does not matter for
correctness: only the host rolls gameplay results, and clients receive results. Two small changes are still worth it:
a **separate gameplay RNG on the host** so that cosmetic draws on the host do not change gameplay streams (useful for
reproducing bugs), and replication of the rolls that feed presentation (animation variant, idle choice; 9.5).
**Difficulty: S.**

## 9.17 Level scaling

Introduce a host-owned `PartyLevel()` and replace the `pPlayer->GetLevel()` reads in leveled lists, PC-level NPCs and
container loot (at least 7 sites, section 5.11; 17 `GetLevel` sites in total per section 4.4). The policy is the
host's level (decided, section 10.6). Leveled creatures resolve once at spawn on the host, so
clients simply receive the resolved actor. **Difficulty: S–M.**

## 9.18 Created forms

The host is the only allocator of persistent `0xFF` form IDs (one counter from `0xFF000800`, `TESDataHandler.cpp:1169`,
section 6.6). Clients that create a spell, potion or enchantment, or drop an item, send a request; the host creates the
form and sends it as a world event, including the full form data so the client can construct it. Client-only
temporary objects (cosmetic projectiles, effects) use a separate range that is never saved. **Difficulty: M.**

## 9.19 Join snapshot, delta state and saves

**Fact.** The user's saves are 703–839 KB, 228–246 KB after zlib; about 55 % is about 1,950 actor change records
(section 6.5.3). `TESForm::AddChange` feeds the save's change map from 171 call sites in 28 files, 35 classes have
their own `SaveGame(flags)`/`LoadGame(flags)`, and `UnloadForm` already serialises form state during play. The change
map only grows and is never cleared; globals and script locals change without a mark. The load-order check compares
plugin file names only (section 6.5, 6.6).

**Design.**

- **Join:** the host writes an in-memory save (plus the OBSE co-save), **strips the player records** (`0x14`, the
  player's base NPC `0x7`, and the `0xFEFFFFFF` record) so the client keeps its own character, compresses it and sends
  it. A late-game save of 2–5 MB is a few seconds on a home connection [estimate]. The client loads it behind a load
  screen. A load-order hash (names, sizes, CRC) replaces the name-only check.
- **During play:** `AddChange` also marks a **network dirty set** (separate from the save's growing map). Each network
  tick the host serialises the dirty forms with their own `SaveGame(flags)` using raw form IDs
  (`SetUseNumericIDArray`) and sends them as world events; clients apply them with `LoadGame(flags)`. This covers the
  slow-changing state: doors, locks, containers, ownership, enable state, quests, factions. Globals and script
  variables are diffed instead.
- **Not for fast state:** movement, AI and combat use the snapshot and event channels of section 8.5.
- **Risk:** `LoadGame(flags)` was written for loading, not for live forms with attached 3D. Making it safe for live
  references is the first thing a prototype must test (section 11).
- **Saves:** only the host saves; client characters are stored as extra player records in the host's save and
  exported to the client (section 10.11).

**Difficulty: M** for the join transfer, **M–L** for delta replication through the change-form serialisers (the
live-`LoadGame` risk dominates).

## 9.20 What a prototype must prove first

The designs above rest on four assumptions that only a prototype can check [assumption]:

1. A `Character` puppet with AI off can be driven smoothly by received movement without the character controller or
   `Actor::Update` fighting it (9.2, 9.4).
2. `ForceSection` replay reproduces combat animations closely enough (9.5).
3. `LoadGame(flags)` can be applied to live, 3D-attached references (9.19).
4. The host's main loop can run the world while its own player is in a menu (section 10.2).

[Section 11](11-roadmap-effort-risks.md) puts these in milestone 0.
