# 3b. SkyMP: a server-authoritative reference

Research date: 2026-12-18. Source: SkyMP (Skyrim Multiplayer), shallow clone at commit `9fb3913` (2026-12-02), kept
outside this repository. Nothing was built or run. Paths prefixed `SKYMP:` are relative to the SkyMP root; paths
prefixed `TE:` are relative to the TiltedEvolution root (commit `13ff0b5`). For brevity, server files cited without a
directory (`WorldState.cpp`, `script_classes/...`) live in `SKYMP:skymp5-server/cpp/server_guest_lib/`; `ScampServer.cpp`
is in `SKYMP:skymp5-server/cpp/addon/`, networking headers in `.../cpp/mp_common/`, message files in `.../cpp/messages/`,
and short client paths (`sendInputsService.ts`) in `SKYMP:skymp5-client/src/`. Evidence labels as in
[the research plan](00-research-plan.md): **[verified]**, **[published]**, **[estimate]**, **[assumption]**.

## 3b.1 Why a second reference

TiltedEvolution (documents 2 and 3) is a relay: the server forwards what the game clients do. SkyMP is the opposite
design. Its server keeps the world state itself, reads the game's plugin files, runs Papyrus bytecode and decides
damage, loot, doors and containers. It does all of that **without the game engine**, because the engine only exists
inside the clients. That makes SkyMP a measurement of one question that matters for us: *what does it cost to
re-create game logic outside the engine?* Our host runs the full engine, so most of that cost should fall away; what
remains is the parts of SkyMP's model that are worth copying.

The short answer:

- The **server-side world model** (a form table, change-form deltas, a cell grid for interest management) is clean
  and directly relevant.
- The **server-side game logic** is shallow after ten years of work: about 128 native Papyrus functions, 16 condition
  functions, no quest stages, no dialogue, no NPC AI. Vanilla scripts are switched off in exteriors.
- **NPC AI still runs on a client** ("hoster"), exactly as in TiltedEvolution. Server authority stops at the
  state that the server can compute without an engine.

## 3b.2 Process model and transport

| Aspect | SkyMP | Evidence |
|---|---|---|
| Server process | Node.js program (`skymp5-server/ts`) that loads a C++ addon (`ScampServer`), which owns `PartOne` (world state, packet handling) | **[verified]** `SKYMP:skymp5-server/ts/index.ts:184-233`, `SKYMP:skymp5-server/cpp/addon/ScampServer.cpp:176-189` |
| Gamemode layer | JavaScript gamemode file, hot-reloaded on change | **[verified]** `SKYMP:skymp5-server/ts/index.ts:150-181` |
| Server tick | No fixed rate: `server.tick()` in a loop with a 1 ms `setTimeout` between ticks | **[verified]** `SKYMP:skymp5-server/ts/index.ts:221-233` |
| Client | TypeScript (`skymp5-client`) running inside Skyrim through SkyrimPlatform, an SKSE plugin that embeds Node (`libnode`) and Chromium | **[verified]** `SKYMP:skyrim-platform/src/platform_se/CMakeLists.txt:10-14`; **[published]** `SKYMP:README.md:10` |
| Transport | SLikeNet (RakNet fork) over UDP, one ordering channel, `MEDIUM_PRIORITY`; server sends `RELIABLE_ORDERED` or `UNRELIABLE` | **[verified]** `SKYMP:vcpkg.json` (`slikenet`), `SKYMP:skymp5-server/cpp/mp_common/Networking.cpp:157-181` |
| Port | UDP 7777 for game traffic, HTTP 3000 for UI assets | **[published]** `SKYMP:docs/docs_server_ports_usage.md:5-20` |
| Message format | 33 message types; each can be JSON (`"t"` key) or a binary BitStream encoding, sniffed per packet | **[verified]** `SKYMP:skymp5-server/cpp/messages/MsgType.h:4-44`, `MessageSerializerFactory.cpp:32-69` |
| Send rates | Movement every 130 ms (~7.7 Hz), unreliable; actor values on change, at most every 2 s | **[verified]** `SKYMP:skymp5-client/src/services/services/sendInputsService.ts:120-131,160-165` |
| Host model | Dedicated server only; Windows builds only; servers announce themselves to a master list | **[verified]** `SKYMP:skymp5-server/ts/index.ts:194-199`; **[published]** `SKYMP:docs/docs_running_a_server.md:17` |

Notes:

- There is **no listen-server mode**. An earlier internal version ("SkyMP 20") could start a server from the game
  interface, but was never released **[published]** `SKYMP:docs/docs_project_history.md:70-80`.
- The networking layer is an interface (`IServer`, `IClient`) with a real SLikeNet implementation, a mock, and a
  "combined" server that merges several backends behind one user-id space **[verified]**
  `SKYMP:skymp5-server/cpp/mp_common/NetworkingInterface.h:29-64`, `NetworkingCombined.h:14-60`,
  `ScampServer.cpp:349-353`. This is the right shape for us too: a loopback backend for the host's own player and a
  UDP backend for remote players.
- The largest real-world test peaked at about 70 players **[published]** `SKYMP:docs/docs_project_history.md:90`.

## 3b.3 World state on the server

### Forms and lazy instantiation from the plugin files

`WorldState` owns a map from form ID to `MpForm` (`MpObjectReference`, `MpActor`) **[verified]**
`SKYMP:skymp5-server/cpp/server_guest_lib/WorldState.h:296`. References are created **lazily from the ESM/ESP files**
when a player's interest area first touches a chunk: `GetNeighborsByPosition` loads every record of the 3x3 chunks
around the position, once per chunk **[verified]** `WorldState.cpp:840-877`. `libespm` (about 6,000 lines) parses
only the record types the server needs (REFR, ACHR, NPC_, CONT, DOOR, WEAP, ARMO, QUST header data, ...) **[verified]**
`SKYMP:libespm/`.

Only a subset of references becomes a server form **[verified]** `WorldState.cpp:391-445`:

| Instantiated | Skipped |
|---|---|
| NPCs (only when `npcEnabled`), furniture, activators, items, doors, containers, harvestable flora and trees | Statics, lights, markers and every other base type; dead-at-start actors; initially disabled refs; deleted refs |

NPC filtering is much stricter **[verified]** `WorldState.cpp:447-537`, `WorldState.h:249-267`:

- `npcEnabled` defaults to **false** **[published]** `SKYMP:docs/docs_server_configuration_reference.md:346-355`.
- Essential, protected and unique NPCs are skipped, which removes every named quest NPC.
- Members of the crime-faction list (guards) are skipped, as are NPCs of playable races.

The client meanwhile **deletes the game's own actors** that the server did not create, one random actor at a time
**[verified]** `SKYMP:skymp5-client/src/services/services/worldCleanerService.ts:37-107`. In other words, SkyMP does
not reconcile the client's simulated world with the server's; it empties the client's world and repopulates it.

### Change forms and persistence

The persistence unit is a **change form per reference**, `MpChangeFormREFR`: position, cell, inventory, open/harvested/
disabled/dead flags, actor values (as percentages), equipment, appearance, magic effects, factions, a reloot time and
free-form dynamic fields **[verified]** `MpChangeForms.h:57-133`. This mirrors the change-form model of Bethesda save
games.

- References are named by `FormDesc` = (plugin file name, local ID), so stored data survives load-order changes
  **[verified]** `FormDesc.h:12-39`. Runtime-created forms get IDs from `0xff000000` upward **[verified]**
  `WorldState.cpp:50,1077-1083`.
- A change marks the form dirty (`RequestSave`); each tick the dirty set is handed to an asynchronous storage
  (`Upsert`), with re-queueing on failure **[verified]** `WorldState.cpp:290-308,701-790`.
- Change forms for references that are not loaded yet are kept and applied when the chunk loads **[verified]**
  `WorldState.cpp:212-222,687-693`.
- Storage drivers: one JSON file per form (default), a zip, MongoDB, and a migration driver **[verified]**
  `database_drivers/FileDatabase.cpp:36-41`; **[published]** `SKYMP:docs/docs_database_drivers.md`. The docs
  explicitly call the file driver the one for "a couple of your friends you play in coop with" (line 22).
- Containers and flora reloot on timers per record type **[verified]** `WorldState.cpp:258-288`.

### Interest management

Every reference sits on a grid of 4096-unit chunks (one Skyrim exterior cell) per worldspace or interior cell
**[verified]** `MpObjectReference.cpp:151-153`. Neighbours are the 3x3 chunks around a reference **[verified]**
`Grid.h:75-104`. When a reference changes chunk, its listener and emitter sets are diffed and subscribe/unsubscribe
messages are sent **[verified]** `MpObjectReference.cpp:537-545,683-724`. Movement and animation packets are relayed
only to listeners **[verified]** `ActionListener.cpp:88-93`. Interiors use the same mechanism keyed by the cell form.

The first time a player subscribes to a reference, the server fires the Papyrus events `OnInit`, `OnCellLoad` and
`OnLoad` on it **[verified]** `MpObjectReference.cpp:986-992`: the server's notion of "loaded" is "some player is
near", not the engine's cell attach.

## 3b.4 Server-side Papyrus VM

`papyrus-vm` is a small interpreter for compiled `.pex` bytecode (about 3,900 lines) **[verified]** `SKYMP:papyrus-vm/`.
Scripts are read from `data/scripts` or from BSA archives, so vanilla `.pex` files can be loaded **[verified]**
`script_storages/ScriptStorageFactory.cpp:5-60`. Scripts are attached to a reference from its record's VMAD data
**[verified]** `MpObjectReference.cpp:1722-1835`.

What it can do:

- Run events (`SendEvent`), methods and statics, with latent functions (`Utility.Wait`, `WaitGameTime`) implemented as
  promises on server timers **[verified]** `papyrus-vm/include/papyrus-vm/VirtualMachine.h:56-134`,
  `script_classes/PapyrusUtility.cpp:185-208`.
- Call about **128 native functions** in 19 classes, re-implemented in C++ against `WorldState` **[verified]**
  (count of `AddMethod`/`AddStatic` in `script_classes/*.cpp`). Vanilla Skyrim declares well over a thousand native
  functions **[estimate]**.
- Forward natives that need a real game (effects, sounds, messages, camera) to a client as an RPC ("SpSnippet") and
  await the result **[verified]** `SpSnippet.h`; 29 call sites in `script_classes/`.

What it cannot do, and how SkyMP copes:

| Problem | SkyMP's answer | Evidence |
|---|---|---|
| `Game.GetPlayer()` has no meaning with many players | A heuristic: the actor that triggered the current event (activator, trigger enterer, hit aggressor); warns when unknown | **[verified]** `script_compatibility_policies/HeuristicPolicy.cpp:22-75`, `PapyrusGame.cpp:131-142` |
| Quest functions | `Quest.GetStage`/`GetCurrentStageID` return 0 with a "Not implemented" warning; `SetStage` does not exist | **[verified]** `script_classes/PapyrusQuest.cpp:5-38` |
| Vanilla scripts in the open world | Hard-coded off: in exteriors only scripts named `Sweet*` (their own gamemode) run | **[verified]** `WorldState.h:254`, `MpObjectReference.cpp:1785-1805` |
| Scripts that break | A hard-coded deny list (`DA06PreRitualSceneTriggerScript`, `CritterSpawn`) | **[verified]** `MpObjectReference.cpp:1807-1820` |
| Trigger volumes (no physics on the server) | Box "primitives" from record bounds, point-in-polygon tests, `OnTriggerEnter/Leave` | **[verified]** `MpObjectReference.cpp:576,726-731`, `skymp5-server/cpp/geo/` |
| Condition functions (CTDA) | 16 implemented (`GetItemCount`, `GetIsRace`, `HasSpell`, ...) | **[verified]** `condition_functions/` |
| Script variables across restarts | Not preserved | **[published]** `SKYMP:ROADMAP.md:25` |

The VM is real and works, but each vanilla script needs its natives, its events and its conditions re-created
first. The ROADMAP lists "Linked Refs" activation propagation (levers opening doors), traps and puzzles as TODO
**[published]** `SKYMP:ROADMAP.md:36,65`. That is the cost of running game logic without the engine.

## 3b.5 Actors and NPCs

### Who simulates NPCs: the hoster

The server has **no NPC AI, no pathfinding and no navmesh**: `libespm` names NAVM but the server never builds or
queries a navmesh **[verified]** (only form-type tables reference `NAVM`: `script_classes/PapyrusForm.cpp:261`).
Instead, each NPC is simulated by one client, its **hoster**:

1. The client sees a server NPC in its own cell whose movement has not changed for 1.5 s and asks to host it
   (at most once per second per NPC) **[verified]** `SKYMP:skymp5-client/src/view/formView.ts:403-416,648-662`.
2. The server grants it if there is no hoster or the hoster's last update is older than 2 s; it tells the old hoster
   to stop, equips the NPC's best weapon and pushes its health **[verified]** `ActionListener.cpp:653-738`.
3. The hoster's game runs the NPC's AI; the client sends its movement, animation, equipment and actor values exactly
   as for the player **[verified]** `sendInputsService.ts:93-111`.
4. Updates for an actor from anyone but its hoster are rejected with `HostStop` **[verified]**
   `ActionListener.cpp:58-86`.

This is the same split as TiltedEvolution's ownership model: **authority over data on the server, authority over
behaviour on a client**. Host migration is "first client to ask after a 2 s silence"; the ROADMAP still lists
"make sure that the host change works" and "NPCs should spawn normally (...) behave according to packages" as TODO
**[published]** `SKYMP:ROADMAP.md:48`.

### Movement and animation

- Movement is relayed to listeners and stored on the server; a jump of 4096 units or a cell change in one update is
  rejected and the player is teleported back **[verified]** `ActionListener.cpp:116-184`,
  `MovementValidation.cpp:10-35`.
- Animation sync replays animation-graph events: the client hooks `sendAnimationEvent` and the receiver calls
  `Debug.sendAnimationEvent` **[verified]** `SKYMP:skymp5-client/src/sync/animation.ts:180,212-215`. The server only
  inspects the events of a player's own actor (for stamina etc.) **[verified]** `ActionListener.cpp:200-206`.
- ROADMAP: movement lacks lag compensation; animation events are delayed by a frame queue **[published]**
  `SKYMP:ROADMAP.md:16,18`.

### Combat: server-side damage

- The client reports a hit (aggressor, target, weapon, power/sneak/bash flags). An NPC aggressor is accepted only from
  its hoster **[verified]** `ActionListener.cpp:1006-1033`.
- The server computes damage through a chain of formulas: `TES5DamageFormula` (weapon damage and armour only), then
  configurable multipliers **[verified]** `ScampServer.cpp:377-388`; **[published]**
  `SKYMP:docs/docs_onhit_and_damage.md:23-47` ("not fully implemented yet").
- Validation: attack-speed rate limit, splash limit, same cell, range at most one cell (4096 units). The proper reach
  check is commented out **[verified]** `ActionListener.cpp:1063-1074,1269-1334`.
- Block is decided on the server from the block state and shield **[verified]** `ActionListener.cpp:1340-1385`.
- Health is stored as a percentage and broadcast **[verified]** `ActionListener.cpp:1387-1400`, `MpChangeForms.h:96-98`.

### Death, respawn, loot

`Kill` sets the death state, fires a gamemode event and adds the NPC's leveled death item **[verified]**
`MpActor.cpp:1327-1349`. Every actor respawns after a delay (25 s default for players) **[verified]**
`MpActor.cpp:1351-1380`, `MpChangeForms.h:109`. Looting dead NPCs is a ROADMAP TODO **[published]**
`SKYMP:ROADMAP.md:49`.

### Activation: doors, containers, furniture

Activation runs on the server **[verified]** `MpObjectReference.cpp:440-502,1419-1560`:

- **Doors**: load-door teleports are resolved from the plugin data and sent to the client; other doors toggle open.
- **Containers**: one occupant at a time within 512 units; the server sends the inventory and owns take/put.
  ROADMAP wants "2 or more players should be able to loot a container at the same time" **[published]**
  `SKYMP:ROADMAP.md:20`.
- **Furniture**: one occupant within 256 units.
- Then the Papyrus `OnActivate` event runs.

### Joining the world

The client spawns the player by **writing a synthetic save file** (from a template, patched with position, time,
weather and the player's NPC record) and loading it **[verified]**
`SKYMP:skyrim-platform/src/platform_se/skyrim_platform/LoadGame.cpp:70-119`,
`SKYMP:skymp5-client/src/services/services/remoteServer.ts:580-582`. That is how the `savefile` library (5,700 lines)
is used: as a teleport tool on the client, not as server persistence.

## 3b.6 Quests and dialogue

Quests and dialogue are **not synchronised and not simulated**:

- `MpChangeFormREFR` has an optional `quests` field, but nothing in the server writes it **[verified]**
  `MpChangeForms.h:129` (no writers found); `Quest.h` is a struct with its intended API commented out.
- `Quest.GetStage` returns 0 (section 3b.4).
- ROADMAP: dialogue and quests are TODO, "Probably not the priority since ST exists" **[published]**
  `SKYMP:ROADMAP.md:51,53`.
- Content is the project's own gamemode ("SweetPie": custom scripts, damage formulas, chat, perks) **[verified]**
  `ScampServer.cpp:361-388`, `SKYMP:docs/docs_server_configuration_reference.md:297-336`.

SkyMP is in practice a persistent PvP/role-play sandbox on Skyrim's map, not a way to play Skyrim's story together.

## 3b.7 Stated goals and limitations

From `SKYMP:ROADMAP.md` **[published]**:

| Status | Features |
|---|---|
| Done | Appearance, health/magicka/stamina, death, inventory, forge crafting |
| Partial | Movement, character creation, animation events, damage, containers, equipment, item pickup, torches, scripts, console |
| TODO | NPCs, loot, dialogue, quests, magic effects, spells, shouts, dragons, horses, alchemy, enchanting, lockpicking, skills, perks, physics, weather, time, wait/sleep, dungeons (traps, puzzles), linked refs, sounds, lip sync |

Notable TODO wording: physics needs "a host switching mechanism"; wait/sleep "if all players on the server are willing";
time is "UTC time like everything" **[published]** `SKYMP:ROADMAP.md:34,59-60`. The project started in 2015 and
SkyMP 5 has been developed since April 2020 **[published]** `SKYMP:docs/docs_project_history.md:3,84-90`.

## 3b.8 Code size

Raw `wc -l` of `.cpp/.h` (C++) and `.ts/.tsx/.js` (TypeScript), including comments and blank lines **[verified]**:

| Area | Lines | Notes |
|---|---:|---|
| Server game logic (`skymp5-server/cpp/server_guest_lib`) | 24,332 | world state, actors, activation, packets |
| of which Papyrus natives (`script_classes`) | 3,924 | about 128 functions |
| of which condition functions / formulas / DB drivers | 1,302 / 1,011 / 1,113 | |
| Server addon, messages, networking, geometry | 7,448 | `addon`, `messages`, `mp_common`, `geo` |
| Server TypeScript (`skymp5-server/ts`) | 1,605 | login, master list, metrics |
| Papyrus VM (`papyrus-vm`) | 3,889 | |
| Plugin parser (`libespm`) | 6,004 | |
| Save file reader/writer (`savefile`) | 5,735 | client-side |
| Serialization, utilities (`serialization`, `viet`) | 2,359 | |
| Client (`skymp5-client`) | 10,999 | sync, views, services |
| SkyrimPlatform (`skyrim-platform`) | 28,885 | the in-game scripting runtime |
| Browser UI (`skymp5-front`) | 4,924 | |
| Unit tests (`unit`) | 8,485 | |
| **Total** | **≈ 106,000** | |

About 32,000 server lines plus 10,000 Papyrus/ESM lines buy the feature level of section 3b.7 **[estimate]**.

## 3b.9 SkyMP and TiltedEvolution compared

| Axis | SkyMP | TiltedEvolution |
|---|---|---|
| Authority | Server owns data (inventory, health, doors, containers, damage) **[verified]** | Clients own their entities; the server relays and tracks ownership **[verified]** `TE:Code/server/Components/OwnerComponent.h:8` |
| Server runs game logic? | Partly, re-implemented: ESM parsing, Papyrus VM, damage formula, activation **[verified]** | No game data parsing seen in the server **[assumption]** (see documents 2-3) |
| NPC AI | On a hoster client; server grants hosting **[verified]** | On the owning client **[assumption]** (see document 3) |
| Quests | None **[verified]** | Stage/status relayed to the party **[verified]** `TE:Code/server/Services/QuestService.cpp:113` |
| Scripts | Server-side Papyrus VM, vanilla scripts off in exteriors **[verified]** | Run in each client's game **[assumption]** |
| Persistence | Change forms per reference in file/zip/MongoDB **[verified]** | Each player's own save **[assumption]** |
| Transport | SLikeNet/RakNet, UDP **[verified]** | SteamNetworkingSockets **[verified]** `TE:Code/client/Services/Generic/TransportService.cpp:190` |
| Tick | Free-running loop, movement sent at ~7.7 Hz **[verified]** | 30 or 60 Hz server tick **[verified]** `TE:Code/server/GameServer.cpp:134-137` |
| Host model | Dedicated Node server, master list **[verified]** | Dedicated server process **[verified]** `TE:Code/server_runner/DediRunner.cpp` |
| Story play | Not supported | Supported, with known desyncs (document 3) |

Both projects arrive at the same split for NPCs: **a game client must simulate them**, because only a running engine
can. SkyMP adds a server that can say "no".

## 3b.10 Lessons for an engine-level design

### Copy

1. **A host-side world model of change forms.** SkyMP's `MpChangeFormREFR` and dirty-set flushing are the right
   replication unit, and Oblivion's own save system already has change forms with change flags. Our host should
   replicate deltas of the *engine's* change forms rather than invent a parallel model (document 6).
2. **Load-order-independent IDs** (`FormDesc` = file + local ID) on the wire, and a reserved range for runtime forms.
   All players must agree on IDs for dynamically created references.
3. **Interest management by cell grid**: 3x3 cells around each player, subscribe/unsubscribe diffs on cell change,
   relay only to listeners. Oblivion's exterior cells and its own grid of loaded cells map onto this directly
   **[assumption]** (document 4).
4. **An explicit per-actor simulation owner** with server-validated updates (`hosters`, `HostStop`). For us the
   default owner is the host, with optional handover to a client for actors near that client.
5. **Server-decided outcomes for shared objects**: container occupancy, door state, damage application, death and
   loot all decided in one place. With a full engine on the host these become "the host's engine decides".
6. **A networking interface with several backends** (real UDP, loopback/mock, combined), so the host's own player is
   just another connection.
7. **Packet history recording and playback** for debugging (`PartOne::SetPacketHistoryRecording`) **[verified]**
   `PartOne.h:126-130`.

### Falls away for us, because the host runs the full engine

| SkyMP component | Why it exists | Our equivalent |
|---|---|---|
| `libespm` on the server | No engine to load plugins | The host's engine loads them |
| Server-side Papyrus VM and ~128 re-written natives | No engine to run scripts | Oblivion's script engine runs on the host, unchanged |
| Condition-function re-implementations | Same | The engine's condition evaluator |
| Damage formula re-implementation | Same | The engine's combat code on the host |
| Trigger primitives and polygon tests | No physics on the server | Havok trigger volumes on the host |
| `Game.GetPlayer()` heuristic | Scripts assume one player | Still a problem, but solved inside the engine (document 6) |
| Deleting the client's own NPCs | Client world must not simulate on its own | Clients still must not run AI/scripts for host-owned actors: an engine switch, not a cleaner |
| Synthetic save to spawn a player | No API to place the player | Engine-level join: stream the host's change forms and place the player directly |

### Hard problems they hit (and we will meet too)

- **Single-player assumptions in scripts.** `GetPlayer`, player-only conditions and menus. SkyMP guessed; we can
  change the engine, but every script call site still needs a defined meaning in co-op.
- **NPC ownership churn.** "First to ask after 2 s silence" gives jitter and fights between clients; their ROADMAP
  still lists host change as unverified. A host-owns-by-default rule avoids most of this.
- **Animation sync by replaying graph events** works for players but is fragile for AI; frame-queue delays are a
  known issue. Oblivion uses KF animation groups rather than Behavior graphs, so our sync unit differs **[assumption]**.
- **Hit validation without engine geometry** forced a one-cell range check; the proper reach check is commented out.
  On our host, the engine's own hit detection can be authoritative for host-owned actors.
- **Quests and dialogue never got done** even with a server VM. This is the strongest evidence that story co-op
  requires running the original engine logic in one place: the host.
- **Containers with one occupant** and inventory as a server-owned list worked; concurrent looting did not.
- **Time, weather and wait/sleep** are unresolved in a shared world. These are gameplay rules (document 10).
