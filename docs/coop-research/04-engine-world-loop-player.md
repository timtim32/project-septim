# 4. Engine assessment: world, main loop and the player

Research date: 2026-12-18. Track Q3 of the [research plan](00-research-plan.md). Nothing in the game was changed and
nothing was built or run. File references are relative to `src/`. Evidence labels: **[verified]** (read in this
repository's source), **[estimate]** (reasoned number or effort, not measured), **[assumption]** (believed, not
checked).

This section answers one question: which engine structures decide how host-based co-op (one player hosts as a listen
server, 2–4 players) can work, and which of them assume a single player in a single place.

## 4.1 Summary

| Structure | What the engine assumes today | Co-op impact |
|---|---|---|
| Main loop | One thread, one variable-length frame: input, scripts, AI, player, grid, physics, UI, render | A network tick fits cleanly at two points of `Main::OnIdle` |
| Loaded world | Exactly one interior **or** one exterior grid around one centre (`TES`) | The hard blocker for players in different places |
| Physics | One active Havok world (the exterior or the current interior) | Same blocker; the exterior broadphase is a moving ~36-cell window |
| Process levels | Chosen from the cell's load state, not from distance | Follows automatically if more areas are loaded |
| The player | A global `pPlayer`, 3,539 uses in 164 files | Local uses are fine per machine; ~650 identity checks need a "players" notion |
| Menu mode | Any modal menu freezes AI, game time, physics and the player | Must be per player in co-op |
| Game time | Five `TESGlobal` forms advanced by the frame delta; sleep/fast travel run hours in a loop | Easy to replicate; time skips are a design question |
| Networking/threads | A localhost JSON control channel (dev builds) and a task-thread loader; no game networking | A reusable pattern, not a network layer |

## 4.2 Main loop and frame order

### 4.2.1 One frame

`Main::OnIdle` (`Oblivion/Misc/Main.cpp:2695`) is the whole game frame; `WinMain` calls it in a loop
(`Main.cpp:8630`, `Main.cpp:9423`) **[verified]**. Everything below runs on the main thread, in this order
**[verified]**:

| # | Step | Where (`Oblivion/Misc/Main.cpp`) | Runs in menu mode? |
|---|---|---|---|
| 1 | Frame cap, high-resolution timer, Havok step planning | `2757-2759` | yes |
| 2 | Debug overlay and `vibctl` commands at a "safe point" | `2762`, `2638-2683` | yes |
| 3 | Repro scripts | `2768` | yes |
| 4 | Input poll (`pControls->Poll`) | `2778` | yes |
| 5 | IO manager post-processing of finished background loads | `2784` | yes |
| 6 | Faders | `2912` | yes |
| 7 | Game calendar, reference animations (`TES::RunAnimations`) | `2916-2922` | **no** |
| 8 | Audio | `2927` | yes |
| 9 | Quest and cell scripts (`TES::RunScripts`) | `2936` | **yes** |
| 10 | Process-level changes, process lists (AI), followers | `2941-2950` | **no** (except fade to black) |
| 11 | Player update (`pPlayer->Update`) and cell crossing | `2958-2976` | **no** |
| 12 | SpeedTree update | `2985` | yes |
| 13 | Grid recentre on the player (`TES::UpdateCurrentGridCell`) | `2989-2991` | **no** |
| 14 | Temp effects, cell animations and **Havok step** (`UpdateCellAnimations`) | `3004-3008` | only in dialogue |
| 15 | Magic projectiles | `3010-3011` | **no** |
| 16 | Sleep/wait hour step | `3014` | (it is a menu) |
| 17 | Interface idle (menus, HUD) | `3024-3027` | yes |
| 18 | `Swap`: world render and present | `3043` | yes |

The Havok step is not a separate stage: `TES::UpdateCellAnimations` (`TESShared/TES.cpp:4218`) calls
`UpdateManagedNodes` on the current interior or the grid, which calls `bhkWorld::Update`
(`TESShared/TESObjectCELL.cpp:995-1003`, `TESShared/GridCell.cpp:254-256`), which runs the planned steps
(`BSHavok/bhkWorld.cpp:1292-1330`) **[verified]**.

### 4.2.2 Timestep

- **Game logic uses a variable timestep.** `appTimer.fDelta` is the real frame time, clamped to 0.166 s and scaled by
  `fGlobalTimeMultiplier` (`TESShared/BSTimer.cpp:55-98`) **[verified]**. AI, the player, animation and the calendar
  all take this delta.
- **Physics uses fixed steps.** `bhkWorld::SetDeltaTime` (`BSHavok/bhkWorld.cpp:2434`) splits the frame delta plus the
  last remainder into steps of `fMaxTime` (default 1/60 s, `TESShared/TESObjectCELL.cpp:6823`), at most 2–3 per frame
  in the original **[verified]**.
- **The FPS unlock** (`FpsUnlock.h:1-8`, `FpsUnlock.cpp:144-147`) adds `bPhysicsInterpolation`: whole 1/60 s steps
  only, up to 4 catch-up steps, and an interpolation alpha for rendering (`bhkWorld.cpp:2447-2468`); `iMaxFPS` caps
  the frame in `FpsUnlock::LimitFrame` before the timer sample **[verified]**. It does not decouple the simulation
  from the render frame: logic still runs once per rendered frame with the frame's delta **[verified]**.
- Havok runs single-threaded by default (`iNumHavokThreads` = 1, `TESObjectCELL.cpp:6838`) **[verified]**.

**Consequence:** there is no fixed simulation tick to synchronise on. A host at 144 fps and a client at 40 fps run
different numbers of AI and animation updates **[verified by the structure above]**. That is normal for
state-replication games (TiltedEvolution has the same property) and is not a blocker, but it rules out lockstep or
deterministic replay as the main model **[estimate]**.

### 4.2.3 Where a network tick fits

| Point | Place | Purpose |
|---|---|---|
| **Receive** | After step 5 (`Main.cpp:2784`), beside the `vibctl` safe point | Apply remote input and state before scripts, AI and the player run |
| **Send** | After step 15 (`Main.cpp:3011`), before the interface and `Swap` | Snapshot the frame's final positions, animations and events |

The safe point already exists: `DebugOverlayTick` runs queued socket commands at `Main.cpp:2762` and its comment calls
it "a safe point of the frame" **[verified]**. A network tick can run at a fixed rate (for example 20–30 Hz) inside
these hooks, independent of the frame rate **[estimate]**.

## 4.3 World and cell loading

### 4.3.1 One loaded area, one centre

The `TES` singleton (`extern TES* tes`, `TESShared/TES.h:661`) owns the loaded world **[verified]**:

| Member | Line (`TES.h`) | Meaning |
|---|---|---|
| `pGridCellA` | `254` | The one exterior grid, `uGridsToLoad` × `uGridsToLoad` (default 5, `TESShared/GridCell.cpp:50`) |
| `iCurrentGridX/Y` | `260-261` | The one grid centre |
| `pInteriorCell` | `265` | The one current interior (null outdoors) |
| `pInteriorBuffer`, `pExteriorBuffer` | `274-275` | Recently left cells kept loaded but not attached (3 interiors; `(5+2)×5+1` = 36 exterior, `TES.cpp:398-402`) |
| `pWorldSpace` | `323` | The one current worldspace |
| `pSky`, `pWaterSystem` | `313`, `311` | One sky/weather and one water system |

The grid follows **only the player**. `Main::OnIdle` calls `tes->UpdateCurrentGridCell(&pPlayer->...Location)`
(`Main.cpp:2991`) **[verified]**. Inside it (`TES.cpp:3531`):

1. While the player is inside the centre cell's load distance, finished background loads are posted and the next
   row is queued in `ExteriorCellLoader` (`TES.cpp:3566-3613`; `bBackgroundCellLoads`, on by default,
   `TESShared/ExteriorCellLoader.cpp:30`) **[verified]**.
2. On crossing, the IO manager is paused, the grid and the distant LOD grid re-centre (`TES.cpp:3627-3697`), cells
   entering the grid are loaded and attached (`GridArrayLoad`, `TES.cpp:3707`), Havok adds and removals are batched,
   and the player's quest targets are recomputed (`TES.cpp:3728`) **[verified]**.

Interiors are not streamed. Only the player's teleport loads them: `PlayerCharacter::PositionPlayer` calls
`tes->LoadInterior` or `tes->LeaveInterior` (`Oblivion/AI/PlayerCharacter.cpp:10690`, `10727`) **[verified]**.
`TES::LoadInterior` (`TES.cpp:1130`) **[verified]**:

- disables the exterior Havok world (`TES.cpp:1145`) and culls the grid (`1198`), keeping it loaded for the return;
- detaches the previous interior (`1179`), which pushes it to the interior buffer;
- shows the loading screen and **blocks** on the IO queue (`1210-1223`), then places actors in beds, on horses,
  etc.;
- sets `pInteriorCell` (`1191`), the single "current interior".

### 4.3.2 Cell states and what happens to actors

A cell is `CS_NOTLOADED`, `LOADING`, `LOADED` (in a buffer), `DETACHING`, `ATTACHING` or `ATTACHED` (in the scene and
in Havok) (`TESShared/TESObjectCELL.h:241-249`) **[verified]**. `TESObjectCELL::Detach` (`TESObjectCELL.cpp:3411`)
cancels queued models, removes lights and Havok, unhooks the 3D from the scene, sets the cell to `LOADED` and calls
`ChangeProcessLevel` on all its references (`TESObjectCELL.cpp:3435`) **[verified]**. Actors in it are therefore
**demoted**, not deleted: they keep their form, inventory and package state and continue at a lower AI level
(section 4.7).

### 4.3.3 Can more than one area be loaded and simulated?

**Not today.** Every per-frame consumer reads "the" area **[verified]**:

- `TES::RunAnimations` and `TES::UpdateCellAnimations` run on `pInteriorCell` **or** the grid, never both
  (`TES.cpp:2216-2222`, `4218-4239`).
- `TES::RunScripts` runs object scripts in `pInteriorCell` **or** the attached grid cells (`TES.cpp:3064-3082`).
  Quest scripts are global (`TES.cpp:3057-3063`).
- Only the current interior's Havok world is stepped (`TESObjectCELL.cpp:999-1003` is reached only through the
  current interior); entering an interior disables the exterior world (`TES.cpp:1145`).
- `TES::IsCoordInLoadedArea` answers for one grid or "true" in any interior (`TES.cpp:1711-1724`); it and
  `tes->GetInterior()` (107 uses), `tes->GetWorldSpace()` (69) and `tes->IsCellLoaded` (54) are read across AI,
  magic, pathing and UI **[verified count, `grep` over `Oblivion/`, `TESShared/`, `BSHavok/`]**.

There are useful foundations **[verified]**:

- Each interior already owns a separate Havok world in its extra data (`TESObjectCELL::GetBHKWorld`,
  `TESObjectCELL.h:1101-1104`); only the update and the "current" pointer are single.
- The engine already holds non-current cells in memory (the interior and exterior buffers) with their actors at
  middle-high process.
- The exterior Havok world (`bhkWorldM`) has a broadphase of 21,068 Havok units, about 147,000 game units or ~36
  cells, that re-centres when the grid moves more than ~15 cells from its origin
  (`TESObjectCELL.cpp:6710-6729`, `BSHavok/bhkWorldM.cpp:93-130`, scale `BSHavok/bhkConvert.h:217`) **[verified]**.
  Two players within roughly ±18 cells of one origin could share it; further apart they cannot **[estimate]**.

**What a multi-area host would need [estimate]:**

| Piece | Work |
|---|---|
| A `LoadedArea` object (grid or interior, centre, worldspace, Havok world, buffers) | Split `TES` state out of the singleton; one area per player location, merged when players are close |
| Per-area update | Run `RunAnimations`, `RunScripts`, `UpdateManagedNodes` and the Havok step for every area |
| Per-area queries | Replace `tes->GetInterior()`, `IsCoordInLoadedArea`, `GetWorldSpace()` uses with "the area of this reference" (≈230 call sites, above) |
| Exterior physics | A second `bhkWorldM` (or a wider broadphase) for a second exterior area; two exterior worlds in the same worldspace need a rule for objects that cross between them |
| Loading | Load a remote player's area without a loading screen and without stalling the host (today `LoadInterior` blocks) |
| Rendering | Keep a non-local area out of the scene graph, the shadow scene node and the light lists; today `AttachToWorld` hangs every attached cell under the one root (`TES.cpp:1211`) |

A "simulation-only" load is possible in principle but not free. Havok collision, skeletons and animation come from
the NIF files, so the models must still load; only GPU upload and drawing can be skipped **[estimate]**. A second
5×5 exterior area roughly doubles the main-thread cost of AI, animation and physics and adds the memory of 25 cells
(tens to a few hundred MB depending on textures) **[estimate]**. On a modern 8-core CPU with today's single-threaded
frame this is affordable for 2–4 players only if area updates can be made parallel or the remote areas run at a
reduced tick **[estimate]**.

**The cheaper alternative [estimate]:** each client keeps simulating its own area (its own `TES` centred on its own
player), and the host stays the authority for global state (quests, globals, time, the save) and for actors in areas
where the host is present. This matches the engine's single-area design and is what TiltedEvolution does; the price
is ownership hand-over of NPCs when players meet or part (covered by the TiltedEvolution analysis). The
choice belongs to the architecture document; this section only notes that the engine favours it.

## 4.4 The player singleton

### 4.4.1 How big the assumption is

The player is a global `PlayerCharacter* pPlayer` (`Oblivion/Misc/Main.cpp:3110`), created once with form ID `0x14`
(`Main.cpp:3242-3243`) **[verified]**. `PlayerCharacter` derives from `Character`, the NPC class
(`Oblivion/AI/PlayerCharacter.h:476`) **[verified]**.

| Scope (whole-word `pPlayer`) | Occurrences | Files |
|---|---|---|
| `Oblivion/AI` | 1,064 | 20 |
| `Oblivion/Interface` | 991 | 39 |
| `TESShared` (scripts, conditions, save, references) | 890 | 48 |
| `Oblivion/Misc` | 194 | 7 |
| `Oblivion/Magic` | 152 | 23 |
| `OBSE`, `DevTools`, root files, other `Oblivion/` folders | 248 | 27 |
| **Total** (excluding `ThirdParty`) | **3,539** | **164** |

**[verified, `grep -rwo pPlayer` over `*.cpp` and `*.h`]**. The biggest users by line count: `Actor.cpp` (345),
`TESScriptFunctions.cpp` (211), `HighProcess.cpp` (170), `RaceSexMenu.cpp` (140), `Main.cpp` (130),
`PlayerCharacter.cpp` (116), `TESSaveLoadGame.cpp` (92) **[verified]**. About 654 are identity comparisons
(`== pPlayer`, `!= pPlayer`) in `Oblivion/` and `TESShared/` **[verified]**; these are the ones that ask "is this the
player?".

### 4.4.2 What depends on "the" player

| System | How it uses the player | Evidence |
|---|---|---|
| Input | `PlayerCharacter::Update` reads `appMain->GetControls()` (mouse, sticks, user actions) directly | `PlayerCharacter.cpp:4882`, `4992` **[verified]** |
| Camera | `PlayerCharacter::UpdateCamera`, first/third person, FOV, 1st-person model and light are player members | `PlayerCharacter.cpp:10880`; `PlayerCharacter.h:1523`, `1563` **[verified]** |
| World loading | The grid centre and interiors follow `pPlayer` only | `Main.cpp:2991`, `PlayerCharacter.cpp:10690` **[verified]** |
| AI distance and LOD | High-process actors measure distance to `pPlayer`; the "actors close to player" list (max 20) drives shadow updates and complex-scene limits | `ProcessLists.cpp:3831`, `3868`, `1557`; `TESShared/AIFormulas.cpp:1023` **[verified]** |
| Detection, combat, crime | `HighProcess::RunDetection` starts with the player's combat list, disposition and detection of the player, then other actors | `HighProcess.cpp:10747-10764` **[verified]** |
| Crime records | `Crime` objects take any `Character` as criminal; bounty, fame and infamy live on the player | `Character.cpp:995-1541`; `PlayerCharacter.h:1614-1615` **[verified]** |
| Quests | Quest log, active quest, quest targets, known topics are player members; target paths recomputed on grid moves | `PlayerCharacter.h:1569-1570`; `TES.cpp:3728` **[verified]** |
| Level scaling | "PC level offset" actors add the player's base level; leveled lists, locks and bribes use `pPlayer->GetLevel()` (17 sites) | `TESShared/TESActorBaseData.cpp:419-433`; `TESLevCreature.cpp:402`, `ExtraDataObjects.cpp:521` **[verified]** |
| Skills and levelling | Skill usage, level-up state, specialisation counts are player members | `PlayerCharacter.h:1491` **[verified]** |
| Barter and dialogue | `binBarter`, barter container, greeting state are player members; dialogue freezes the world (4.5) | `PlayerCharacter.h:1486` **[verified]** |
| Sleep | `IsSleepingorResting()` (33 uses) freezes process-level changes and switches AI to hour steps | `MobileObject.cpp:545-548`, `ProcessLists.cpp:1828` **[verified]** |
| Scripts | Script and condition functions name `pPlayer` 225 and 38 times; mods and quests reference `PlayerRef` (`0x14`) directly | `TESScriptFunctions.cpp`, `TESConditionFunctions.cpp` **[verified count]**; content use **[assumption]** |
| Audio, sky, music | Listener position, music type and weather follow the player's cell | `Oblivion/Audio/AudioManager.cpp:2364`, `3177`; `TESShared/Sky/Sky.cpp` (8 uses) **[verified]** |
| HUD and menus | Health bars, compass, inventory, stats, map read `pPlayer` (991 uses in `Interface/`) | **[verified count]** |

### 4.4.3 Can a remote player be a normal `Character`?

On each machine `pPlayer` stays the **local** player; camera, input, HUD, menus and audio then need no change
**[estimate]**. Remote players appear as additional actors. The engine has what such a proxy needs **[verified]**:

- `Character` is the NPC class `PlayerCharacter` already extends; it has a Havok character controller, biped,
  animation and inventory.
- `Actor::Process` returns early when `bProcessMe` is off (`Oblivion/AI/Actor.cpp:4811-4818`); the dev tools use the
  same switch to freeze an actor's AI, movement and animation (`DevTools/World.cpp:1-8`). A proxy can switch off AI
  and be driven from network state instead.
- Movement, attacks and casting go through `Actor` and `Character` code paths shared with NPCs.

What it lacks **[estimate]**: a form (the player's base `TESNPC` and reference `0x14` are unique, so remote players
need runtime-created base and reference forms), player-only behaviour such as the first-person model, levelling and
the quest log, and a defined meaning in the ~654 "is this the player?" checks. Each of those checks must be sorted into
**local player** (keep `pPlayer`), **any player** (a new `IsPlayer(actor)` test) or **nearest/owning player** (a new
lookup). Sorting is mechanical but large: on the order of weeks for one engineer, plus a long tail of behaviour bugs
**[estimate]**.

## 4.5 Menu mode and pausing

### 4.5.1 How a pause is implemented

There is **no pause flag on the world**. The interface has a menu-mode state `cMenuMode` (1 = gameplay, anything
else = menu mode; `Oblivion/Interface/InterfaceManager.h:537`), read through `Interface::GetMenuMode`
(`Interface.cpp:1775`) **[verified]**. A menu enters menu mode when its XML `stackingtype` is 102, 103, 6006 or 6007:
`Menu::SetMenuTile` then pushes it on the enter stack (`Oblivion/Interface/Menu.cpp:730-740`,
`InterfaceManager.cpp:518-555`) **[verified]**. Whether a menu pauses is therefore data in its menu file
**[verified]**. `Main::OnIdle` then skips work with `if (!Interface::GetMenuMode())` checks (table in 4.2.1)
**[verified]**; `Interface::GetMenuMode()` appears 81 times in the engine **[verified count]**.

| In menu mode | State |
|---|---|
| Calendar (game time), reference animations | stopped (`Main.cpp:2916-2922`) |
| Process lists (all AI), level changes | stopped unless fading to black (`Main.cpp:2943`) |
| Player update | stopped; only `ForceBowHold` (`Main.cpp:2958-2959`) |
| Grid recentre | stopped (`Main.cpp:2989`) |
| Havok, temp effects | stopped, **except in dialogue**, where they run with a zero animation delta (`Main.cpp:3004-3008`) |
| Projectiles | stopped (`Main.cpp:3010`) |
| Quest and cell scripts | **running** (`Main.cpp:2936`; Oblivion scripts have `MenuMode` blocks) |
| Audio, faders, IO, interface | running |

Which menus pause is not listed here per menu: all modal menus (inventory, magic, map, stats, container, barter,
dialogue, persuasion, lockpicking, sleep/wait, the console, level-up, alchemy and others) use one of the pausing
stacking types **[assumption, from the mechanism; not checked per XML file]**. Loading screens are not a pause but a
**block**: `LoadInterior`, the grid's full reload and fast travel run synchronously inside one call
(`TES.cpp:1210-1223`, `PlayerCharacter.cpp:7993-8036`) **[verified]**.

### 4.5.2 What a running world during menus takes

1. **Decouple "the local UI is open" from "the simulation runs".** On a client this is cheap: the client's world is a
   view of the host's, so it can keep receiving and interpolating while its own menu is up. On the host, the
   simulation gates among the 18 `GetMenuMode` checks in `OnIdle` (the rest serve the menu background) become "is the
   simulation paused?", true only in single-player **[verified count; estimate: low–medium]**.
2. **Sort the other ~60 menu-mode checks** (AI, magic, HUD, audio) into UI-only and simulation **[estimate: medium]**.
3. **Make menu-bound gameplay safe while the world runs:** dialogue (the NPC must stand still or be held), barter,
   lockpicking, persuasion and containers all assume time stands still and the player cannot be attacked
   **[estimate: medium–high, mostly gameplay design]**.
4. **Remove host-side blocking loads.** A host that enters an interior today stops its frame for the duration of the
   load, which freezes every client **[verified mechanism, estimated impact]**.

## 4.6 Game time

- The calendar is `Calendar appCalendar` (`Oblivion/Misc/calendar.cpp:11`). Its state is five `TESGlobal` forms:
  `GameYear` `0x35`, `GameMonth` `0x36`, `GameDay` `0x37`, `GameHour` `0x38`, `GameDaysPassed` `0x39`, plus
  `TimeScale` `0x3A` (`calendar.cpp:26-31`) **[verified]**. Being forms, they are already saved and can be replicated
  like any global.
- `Calendar::Update` adds `TimeScale × seconds / 3600` hours each frame outside menu mode (`calendar.cpp:99-173`,
  `Main.cpp:2921`); the port accumulates in double and resyncs when a script or the console sets `GameHour`
  **[verified]**.
- A second clock, `ProcessLists::fSystemTimeClock` (real seconds, `ProcessLists.cpp:550-601`), drives AI process
  timing **[verified]**.
- **Sleep/wait:** `SleepWaitMenu::UpdateSleeping` steps one game hour per real second: it runs scripts and
  `PlayerCharacter::PlayerSleep` (`SleepWaitMenu.cpp:338-339`), which advances both clocks by one hour, updates all
  four process lists with a 3,600 s delta and restores the player's stats (`PlayerCharacter.cpp:1529-1565`)
  **[verified]**. While the player sleeps, no actor changes process level (`MobileObject.cpp:545-548`).
- **Fast travel:** `PlayerCharacter::FastTravel` computes hours from the path length and run speed, then loops the
  same hour step synchronously behind the loading screen (`PlayerCharacter.cpp:7973-8017`), moves followers and the
  horse, and teleports the player (`8036`) **[verified]**.
- **AI schedules** compare the game hour to packages; middle-high actors re-evaluate every 0.15 game hours
  (`ProcessLists.cpp:493`) and `ProcessActors` catches an actor up by the hours since it was last processed when its
  cell attaches (`ProcessLists.cpp:1768-1780`) **[verified]**.

**Co-op reading:** replicating time is easy (the host owns six globals). Time skips are not: sleep, wait and fast
travel advance the **shared** world clock and run the whole world forward, so they need a group rule (all players
agree, or only the host may skip) **[estimate]**.

## 4.7 Process lists

`ProcessLists g_processManager` keeps four lists (`Oblivion/AI/ProcessLists.h`) **[verified]**:

| Level | Who | Update |
|---|---|---|
| High | Actors with 3D in an **attached** cell | Every frame: full AI, detection, combat, Havok, animation (`ProcessLists.cpp:3814`) |
| Middle-high | Actors with 3D or queued in a **loaded, not attached** cell (the buffers) | Every 0.15 game hours: packages and scripts, no detection (`ProcessLists.cpp:454-493`) |
| Middle-low | Actors in cells marked "lowest process middle-low" or loaded cells without 3D | Coarse, skipped when the scene is complex or the frame rate is low |
| Low | Everyone else | Coarse schedule moves between cells |

The level is chosen by `MobileObject::GetDesiredProcessLevel` from the **cell state**, not from a distance to the
player (`Oblivion/AI/MobileObject.cpp:543-559`) **[verified]**. Low and middle lists are throttled under 50 fps and
skipped under 10 fps for up to a second (`ProcessLists.cpp:595-633`) **[verified]**. Distance to the player is used
only inside the high list: detection timing, the 20-actor "close to player" list and shadow-update distance
(`ProcessLists.cpp:3831-3868`) **[verified]**.

**Co-op reading [estimate]:**

- Because the level follows the cell state, actors around a second player become high-process **automatically** once
  that player's cells are attached on the simulating machine. No distance logic needs to change.
- The "close to player" list and detection timing must use the nearest player, or each player's own list.
- The low/middle levels already simulate the off-screen world globally, independent of where the player is. That
  coarse simulation needs one owner (the host) and no per-player change.

## 4.8 Existing networking, threading and IPC

| Component | What it is | Reusable for co-op? |
|---|---|---|
| `DevTools/Server.cpp` (`vibctl`) | Dev builds only: a thread listens on 127.0.0.1, queues JSON-line requests, and the main thread runs them at the frame's safe point (`Server.cpp:1-8`, `275`; `Main.cpp:2681-2682`) | The **pattern** (socket thread, queue, main-thread apply) is right; the code is localhost-only TCP JSON and not a game transport **[verified]** |
| `DevTools/World.cpp` | Per-actor freeze (`bProcessMe`) and a world hold through `BSTimer` (`World.cpp:1-8`) | Useful for proxies and for a "hold the world while loading" feature **[verified]** |
| `Repro.cpp` | Scripted console lines and held inputs through key injection (`Repro.h:1-35`) | Shows input can be injected, but only into the one global `Controls` **[verified]** |
| `BSThread`, `BSTaskManager`, `IOManager`, `ExteriorCellLoader`, `BackgroundLoaderThread` | Background file and cell loading; results posted on the main thread (`TESShared/BSTaskManager.cpp:28`, `IOManager.h:34`, `ExteriorCellLoader.h:49`) | The loader needed for streaming a remote player's area **[verified]** |
| Havok multithreading | Supported (`BSHavok/bhkWorld.cpp:189-248`), off by default (1 thread) | Could parallelise physics of several areas **[verified, estimate]** |
| RHI/Vulkan worker threads | Shader compilation, pipeline prewarm | Not relevant |
| Game networking | **None** in `Oblivion/`, `TESShared/` | A transport, session and NAT layer must be added (see the networking document) **[verified]** |

## 4.9 Implications for co-op

### Hard blockers

| # | Blocker | Why | Difficulty |
|---|---|---|---|
| B1 | **One loaded area per process** | `TES` has one grid, one interior, one worldspace; animation, scripts and Havok run only there (4.3) | **very high** if the host simulates every player's area; **high** if clients own their own areas and NPC ownership is handed over |
| B2 | **The player as the only player** | ~654 identity checks and player-only systems (detection, crime, quests, level scaling) (4.4) | **high** (large, mechanical, long bug tail) |
| B3 | **Global pause in menus and dialogue** | Menu mode stops AI, time, the player and physics on the machine that opened the menu (4.5) | **medium** on clients, **medium–high** on the host |
| B4 | **Blocking loads on the host** | Interior entry, full grid reload and fast travel stop the host's frame (4.3.1, 4.6) | **high** |
| B5 | **Shared time skips** | Sleep, wait and fast travel run the whole world forward (4.6) | **medium** (mostly a design rule) |

### Easy wins

| # | Win | Why it is easy | Difficulty |
|---|---|---|---|
| E1 | Network tick placement | Two clear points in `Main::OnIdle` and an existing safe-point pattern (4.2.3) | **low** |
| E2 | Game time replication | Six `TESGlobal` forms owned by the host (4.6) | **low** |
| E3 | Process levels for extra areas | Chosen from cell state, so they follow loaded areas without change (4.7) | **low** |
| E4 | Remote player proxies | `Character` plus the `bProcessMe` switch; AI off, network-driven movement (4.4.3) | **medium** |
| E5 | Local-only systems | Camera, input, HUD, menus, audio keep using the local `pPlayer` on each machine (4.4.3) | **low** |
| E6 | Background loading | The task-thread cell loader already streams exterior cells (4.3.1) | **medium** to extend to remote areas and interiors |

### Difficulty per item

| Item | Difficulty |
|---|---|
| Network tick in the main loop | low |
| Game-time sync | low |
| Remote player as a `Character` proxy | medium |
| Per-player "close to player" and detection lists | medium |
| Menus without a world pause (clients) | medium |
| Menus without a world pause (host), dialogue and barter rules | medium–high |
| Sorting the ~654 player identity checks | high |
| Quest, level-scaling and crime semantics for several players | high (design and code) |
| Non-blocking interior and fast-travel loads on the host | high |
| Client-owned areas with NPC ownership hand-over | high |
| Host simulating several areas at once (multi-area `TES`, several Havok worlds) | very high |

**Bottom line [estimate]:** the main loop and the time model are friendly to co-op. The world model is not: the
engine was written around one player in one loaded area, and the most expensive decision of the whole project is
whether to break that (host simulates every area) or to keep it per machine (each client simulates its own area,
the host owns global state). The engine's structure favours the second, and owning the source makes the second much
more robust than a hook-based mod can make it.
