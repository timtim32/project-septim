# Design

## Context

See proposal.md (Why). The facts below were checked in the code and shape the approach.

- **Commands.** `vibctl` commands run on the main thread at the frame's safe point (`src/DevTools/Commands.cpp`,
  table `kCommands`). A command that needs later frames returns `CMD_PENDING` with a poll (`mark`, `wait`, `shot`).
  `focus` already resolves a hex form ID to a loaded `TESObjectREFR` (`GetFormByNumericID`, `dynamic_cast`,
  `Get3D()` and `GetParentCell()` checks). The new commands reuse that.
- **Console and references.** `CmdConsole` calls `FpsUnlock::RunCommand`. For anything that is not a harness command,
  that runs `Script::CompileAndRun(compiler, SYSTEM_WINDOW_COMPILER, 0)` (`src/FpsUnlock.cpp`), so there is never a
  calling reference.
  - The game's own console passes `InterfaceManager::pPickRef` instead (`MenuConsole.cpp:916`).
  - `prid` (`Script::PickRefByIDFunction`) sets that pointer through `Interface::SetTargetREFR`.

  So `prid` does carry over in game state; only the harness path ignores it.
- **Actor processing.** `Actor::bProcessMe` is the per-actor switch that `tai <actor>` and `SetActorsAI` flip.
  - With it off, `Actor::Process` returns early, after updating only magic effects (`Actor.cpp:4804`). That skips
    packages, pathing and the high-process update.
  - `TESObjectCELL::RunAnimations` skips `UpdateAnimation` for such an actor (`TESObjectCELL.cpp:530`).
  - The flag is written to the save (`Actor.cpp:3421`, `SaveGameData(&bProcessMe, 1)`) and read back on load.
  - The global switch is `g_processManager.bRunScheduals` (`tai` with no actor; F10 Cheats > AI).
- **Moving references.** The game functions available:
  - `Script::SetPosFunction` sets `SetLocationOnReference`, the character controller's position and the 3D's
    translate directly, so it works on an actor whose processing is off. It does not change the parent cell.
  - `PositionWorld` for a non-player reference uses `SetLocationOnReference` then
    `TESObjectREFR::MoveRefToNewSpace(ref, cell, world)`.
  - `MoveTo` (`MoveToFunctionBase`) also stops combat and alarm. A memory note says `player.moveto <marker>` did
    nothing in this port. So the move command does not rely on `moveto`.
- **Marks.** `CmdMark` reads `Viblivion-marks.txt` (`name | world|interior PLACE | x y z | heading pitch | hour |
  mode`).
  - For another place it runs `coc PLACE` (interior) or `player.positionworld x y z h PLACE` (world), then polls
    until in the world plus 30 settle frames, with a 60 s limit.
  - `PositionWorldFunction` loads the cell and calls `PlayerCharacter::PositionPlayer`.
  - `coc` and `cow` (`CenterOnWorldFunction`) go through `PlayerCharacter::CenterOnCell`, the path that worked in the
    hair-sun run. `cow` takes a worldspace and cell coordinates, and loads or creates the cell if needed.
  - F10 Cheats > Teleport (`Main.cpp`, `CheatTeleport`) uses `coc` for bench scenes and `positionworld` only within
    Tamriel.
- **Crosshair.** The HUD's crosshair target is `HUDInfoMenu`'s last object, which OBSE's `GetCrosshairRef` reads
  (`src/OBSE/Commands_Game.cpp:446`; VIBLIVION_OBSE is on in every build). It only names objects within activation
  reach and is empty in the free camera. A ray from the camera is available through `TES::Pick(bhkPickData&)`.
- **Head bone.** The game finds `Bip01 Head` by name in an actor's 3D (`Actor.cpp:13307`, `GetObjectByName`).

## Goals / Non-Goals

**Goals:**
- Single references and the player can be placed, and single actors held still, from `vibctl` and check files, with
  numbers to prove both.
- Nothing vibctl does to the world leaks into a save.

**Non-Goals:**
- Freezing time, weather, wind, shader time or all AI at once. That is add-frozen-ab-compare's global `freeze on|off`.
- Spawning, deleting, enabling or disabling references, and changing equipment or animation groups.
  `console --ref` covers one-off needs such as `--ref <NPC> "disable"`.
- Moving a non-player reference into another worldspace or interior. A mark target in another place fails.
- Release builds. As with every channel command, none of this is compiled in.

## Decisions

### Freeze = actor processing off, tracked by DevTools
`freeze` sets `bProcessMe = 0` and remembers each actor with its previous value, in a list held as form IDs, not
pointers, so an unloaded actor is skipped. `unfreeze` restores the previous value.
- Why this switch: it stops AI, movement and animation together with game code that already exists (the user chose
  this over `SetRestrained`, which keeps idles playing).
- The pose is held as it is. When a later run needs natural idles, `console --ref <NPC> "setrestrained 1"` remains
  possible.

### Save guard in TESSaveLoadGame::SaveGame
Under the development-build define, `SaveGame` calls `devtools::BeforeSave()` before writing and
`devtools::AfterSave()` after.
- `BeforeSave` restores the saved processing values; `AfterSave` sets them to 0 again.
- `HarnessQuit` (`src/FpsUnlock.cpp`), which both `vibctl quit` and the run's time limit go through, releases
  every frozen actor first. The game writes no save on quit, so this only keeps the in-memory state clean.
- Alternative considered: patching the byte in the save stream. That is fragile and tied to one save layout.

### Move through the game's own position setters
`move` sets the position with the same calls as `SetPosFunction`: location, character controller, 3D translate,
`ResetSim`, `Update`. It sets the heading as `SetAngle z` does.
- When the target cell (from the position, or the interior) is not the reference's parent cell, it calls
  `MoveRefToNewSpace` as `PositionWorld` does for non-player references.
- For `player` it uses the same `setpos`/`setangle` lines as `ApplyMark` and leaves collision as it is.
- Targets:
  - `--to player`: the player's location and heading.
  - `--to mark NAME`: the mark's x y z and heading, only when the mark's place is the player's current worldspace or
    interior.
  - `--to crosshair`: `TES::Pick` along the camera's centre ray (free camera or player view), up to 10000 units,
    ignoring the moved reference itself. The heading faces the camera.
- Alternative considered: `MoveTo`/`PositionCell` script lines. They fail silently in places (the moveto note) and
  `MoveTo` changes combat state, so a reply could not report what happened.

### `crosshair` as REF
`crosshair` is `HUDInfoMenu`'s last object, the same reference OBSE's `GetCrosshairRef` returns.
- In the free camera it is empty, so the command fails with "nothing under the crosshair (free camera: use `refs` or
  `pick`)".
- Not built: a fallback to the reference `pick` gives at the screen centre. `pick` is asynchronous (a probe
  capture) and the resolver is not; `pick` already prints the form ID, which every command takes.

### Console reference: optional argument on RunCommand
`FpsUnlock::RunCommand(const char*, TESObjectREFR* apRef = nullptr)` passes `apRef` to `CompileAndRun`.
- `CmdConsole` passes the resolved `--ref`, else `InterfaceManager::Instance(false, true)->pPickRef`.
- The harness timeline and `ApplyMark` keep passing nothing, so bench scenes behave exactly as before.
- Harness-specific commands (FlyCam, Heading, ...) ignore the reference.
- `prid` itself runs through `CompileAndRun` and sets `pPickRef`, so `prid` then a plain call works with no extra
  state in DevTools.

### Marks across worldspaces with `cow`
When the mark is a world mark and the player is not in that worldspace, `CmdMark` runs
`cow <worldspace> <floor(x/4096)> <floor(y/4096)>` instead of `player.positionworld`, then polls as today and runs
`ApplyMark`. Interior marks keep `coc`.
- The poll limit becomes 30 s for the load (the requirement) and still waits 30 settle frames.
- Why `cow`: it takes the `CenterOnCell` path that `coc ICMarketDistrict01` took in the hair-sun run, and needs only
  what the mark file holds (worldspace editor ID and position).
- The cause of the `positionworld` stall is not pursued here (the user chose `cow`).

### Queries
- `ref` writes the fields in the spec. The head bone is `GetObjectByName("Bip01 Head")` on `Get3D()`, reported as
  world translate when found and omitted otherwise.
- The head bone falls back to `Bip01 Neck`, `Spine2`, `Spine1`, `Spine`, `Pelvis` and names the bone used; the mud
  crab has none of these, so its `ref` has no `head`.
- `refs` walks the references of the loaded cells: the interior cell, or `GridCellArray` for exteriors. It takes no
  cell lock (`CellRefLockEnter` is protected): it runs on the main thread at the frame's safe point.
  - Without `--all` it keeps actors only, and skips disabled, deleted and the player.
  - Distance is measured from the camera position `GetCameraInfo` gives. The list is sorted nearest first and capped
    at 100 entries; the reply says how many were left out.

### Command words
`move`, `freeze`, `unfreeze`, `ref`, `refs` are top-level commands, like `cam` and `focus`. `freeze on|off` stays
reserved for add-frozen-ab-compare: `freeze` answers `on`/`off` with "global freeze is add-frozen-ab-compare" until
that lands. Form IDs are 8 hex digits, so they never collide with these words.

## Risks / Trade-offs

- [Animation may not fully stop: face animation or a running idle's blend could advance outside the paths that check
  `bProcessMe`] → The freeze check compares head-bone positions 2 s apart (spec). If they drift, add a skip of the
  actor's face/animation update for frozen actors in the same change, and record which path it was.
- [A frozen actor in a cell that unloads and loads again keeps `bProcessMe = 0` in its saved cell state] → The list
  holds form IDs and `unfreeze all` restores by form ID, also after a reload. Quit always releases.
- [`move` of an actor with processing on: its package walks it back] → Expected; checks run `move` then `freeze`. The
  reply notes when the actor is not frozen.
- [`cow` lands at the cell's centre first, and `ApplyMark` then places the player; the cell may need more than 30
  frames to attach on a slow load] → The poll already waits for in-world plus 30 frames. The 30 s limit fails clearly
  instead of the silent stall seen today.
- [`pPickRef` as the default makes a plain `vibctl console "setpos z 0"` act on the selected reference instead of
  failing] → Same as the game's console. The reply names the calling reference, so it is visible.
- [The crosshair target is empty in the free camera, which is where render checks usually are] → `refs` and, with
  add-render-probes, `pick` cover that case.
