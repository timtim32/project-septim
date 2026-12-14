# Design

## Context

See proposal.md for why. What the code has today:

- **The overlay's layout** (`BuildPanel` in `src/RHI/DebugOverlay.cpp`): one window, `ImGuiWindowFlags_AlwaysAutoResize`,
  placed at (20, 20) x font scale on first use, width 380 x font scale; below the frame-rate line every section is a
  `CollapsingHeader`, open by default. Sixteen sections are registered in `Main.cpp` (Post processing, Color grading,
  Tonemapping (HDR), Bloom (HDR), Lens effects, Ambient occlusion (GTAO), Height fog, Contact shadows, Frame data,
  Depth pyramid, Sky ambient, Replacement shaders, Sun shadows, Reflections (water), Sun shafts, Volumetric lighting).
  Dear ImGui 1.91.9 clamps an auto-resized window's size to the viewport minus `DisplaySafeAreaPadding`
  (`imgui.cpp`, `CalcWindowAutoFitSize`), but not its position: at (20, 20) a full-height panel runs off the bottom,
  a dragged panel can be left off screen, and a window resize does not pull it back. The whole window scrolls, so the
  frame-rate line scrolls away too.
- **The overlay's rows** (`src/RHI/DebugOverlay.h/.cpp`) have four kinds: `AddInt` (slider), `AddBool` (checkbox),
  `AddChoice` (drop-down) and `AddText` (a line from a callback). Every row edits a value in place; there is no row that
  runs an action. The panel is built in `overlay::Frame`, which the Vulkan front end calls from `Present`
  (`VkFront.cpp`), under the overlay's own mutex. During the intro movies `Present` runs on the movie thread.
- **Registration pattern** (`src/Oblivion/Misc/Main.cpp`): each feature registers its rows once, the first time its
  function runs (`static bool s_bRegistered; ... overlay::AddInt(kSection, ...)`), with `static const char` section
  names and `static const char* const` name tables.
- **Running console lines**: the benchmark harness already runs arbitrary console text in the world from the main loop
  (`FpsUnlock::HarnessTick`, `src/FpsUnlock.cpp`): a temporary `Script` with `SetTemporary()`, `SetText(line)` and
  `CompileAndRun(compiler, SYSTEM_WINDOW_COMPILER, 0)`. `HarnessTick` is called at the very start of each game frame in
  the main loop (`Main.cpp`, right after the frame timer update), before AI, scripts, cell loading and rendering.
- **Game state used by the actions**: `tcl` toggles `TES::bCollisionDisable`, readable through
  `TES::QCollisionDisableFlag()`. GameHour is global 0x38. `fw` calls `Sky::ForceWeather(weather, override)`, which
  switches at once (no blend). Weather FormIDs, read from Oblivion.esm (verified): Clear `38EEE`, Cloudy `38EF0`, Rain
  `38EF2`, Fog `38EEF`, Thunderstorm `38EF1`.

## Goals / Non-Goals

**Goals:**
- The panel is usable on every window size the port supports, from 1280x720 to the ultrawide window.
- Tabs that group the existing sections without changing any setting, its key or its behaviour.
- A generic button row in the overlay that any later debug tool can use.
- Teleport, time, weather and toggle buttons that behave exactly like the console commands the user already uses.
- Lands on main on its own, without touching render code.

**Non-Goals:**
- No remembering of the open tab, panel position or size between runs (ImGui keeps them within a run; `IniFilename`
  stays off).
- No restyling of the rows themselves, no search box, no docking.
- No saving of presets from the game, no ini settings, no Video menu rows.
- No text field for free console input (the game's own console already does that).

## Decisions

### 1. The panel is fitted to the window every frame

Before `ImGui::Begin`, `BuildPanel` sets the limits from the current `io.DisplaySize` and the margin `m` (the current
20 x font scale):
- `SetNextWindowSizeConstraints(min, DisplaySize - 2m)`, so auto-resize never makes the panel larger than the window;
- after `Begin`, if the window's rectangle sticks out of `[m, DisplaySize - m]`, `SetWindowPos` moves it back inside
  (the size is already capped, so this always fits).

The body below the frame-rate line and the tab bar is a child region per tab (`BeginChild` with
`ImGuiChildFlags_AutoResizeX | AutoResizeY` and size constraints: at least 360 x font scale wide, at most the window
width and whatever height is left), so only the tab's content scrolls and the frame rate and tabs stay in view. The
outer window keeps `AlwaysAutoResize` and gets `NoScrollbar` and `NoScrollWithMouse`.

Why: this reuses ImGui's own sizing and needs no new state; the clamp runs every frame, so a window-mode change or a
drag is corrected at once. Alternative considered: a fixed panel height as a fraction of the screen. Rejected: short
tabs would get a large empty panel.

### 2. Tabs come from the section name

A section name may start with its tab: `"Lighting/Sun shadows"` puts the section *Sun shadows* under the tab
*Lighting*. The part after the first `/` is the header shown; a name without `/` goes to the tab *Other*. The existing
`AddInt`/`AddBool`/`AddChoice`/`AddText` signatures stay as they are; only the section strings in `Main.cpp` change.

`overlay::AddTab(name)` declares a tab's place: declared tabs are shown in declaration order, undeclared ones after them
in first-use order, and *Other* last. `Main.cpp` declares *Image*, *Lighting*, *Water & sky*, *Debug*, *Cheats* once, at
the first `overlay::RunActions` call, so the order does not depend on which feature registers first. Tabs with no
sections are not shown. The bar is a `BeginTabBar` with `ImGuiTabBarFlags_FittingPolicyScroll`, so the tabs stay
readable on a narrow panel. Sections inside a tab stay collapsing headers, open by default.

Why: a prefix keeps every existing call site to one string change and needs no extra registration call per section.
A section from a branch that does not know about tabs (the water-shading branch's *Water*) still appears, under
*Other*. Alternative considered: a tab argument on every `Add*` function. Rejected: it touches every row call (84 in Main.cpp)
for the same result. Alternative: `overlay::SetSectionTab(section, tab)`. Rejected: a second place to keep in step with
the section name.

Tab assignment of the existing sections:

| Tab | Sections |
|---|---|
| Image | Post processing, Color grading, Tonemapping (HDR), Bloom (HDR), Lens effects |
| Lighting | Ambient occlusion (GTAO), Contact shadows, Sun shadows, Sky ambient, Replacement shaders |
| Water & sky | Reflections (water), Height fog, Sun shafts, Volumetric lighting |
| Debug | Frame data, Depth pyramid |
| Cheats | Teleport, Time, Weather |

### 3. A button row that queues its click; the main loop runs it

`overlay::AddButton(section, label, void (*fn)(void*), void* ctx)` adds a `BUTTON` row drawn with `ImGui::Button`.
When it is clicked during `BuildPanel`, the overlay only appends `{fn, ctx}` to a pending list. A new
`overlay::RunActions()` swaps the list out under the mutex and calls each action **after** releasing it. Main.cpp calls
`overlay::RunActions()` once per frame right after `FpsUnlock::HarnessTick()`.

Why: `overlay::Frame` runs inside `Present`, in the middle of the render backend and under the overlay mutex, and on the
movie thread during intros. Moving the player or forcing the weather there would change game state between drawing and
presenting, and could deadlock if an action logs or draws. The start of the main loop is where the harness already runs
the same console lines safely. Calling outside the lock keeps an action free to register rows or do anything else.

Alternative considered: run the action straight from `BuildPanel`. Rejected for the reasons above. Alternative: Main.cpp
polls an `int* clicked` per button like the other rows edit values. Rejected: it needs a flag and a check per button,
and misses a double click within one frame.

Rows are told apart by `ImGui::PushID` on the row index, so two buttons with the same label cannot clash. Buttons in one group share a line (`ImGui::SameLine`) when a row says so (a `bSameLine`
argument, default false), so the time and weather buttons fit on one or two
lines.

### 4. Actions run console lines, not direct calls

Each action is one or more console lines run through the game's script compiler, as the harness does. A small helper
in Main.cpp, `RunConsoleLines(const char* lines)`, splits on `;` and runs each line with a temporary `Script` and one
`ScriptCompiler` kept for the session.

Why: the commands are the ones the user already trusts (`set gamehour to 18`, `fw 38eee`, `player.setangle x 8`); they
include the game's own side effects (the sky's hour update, weather override flags, player rotation and cell change) that
direct calls would have to repeat. The direct calls would also need the form lookups (`TESForm::GetFormByNumericID`)
and casts per command. A console line is one string per button, which also makes the preset table easy to read and
extend. The cost is a compile per click, which is negligible for a debug click.

Alternative considered: direct calls (`TESGlobal::SetValue` on 0x38, `Sky::ForceWeather`,
`PlayerCharacter::PositionPlayer`). Kept only for the collision check below, where a console line cannot express
"set" instead of "toggle".

### 5. Teleport: `setpos` in Tamriel, `positionworld` or `coc` to get there

A preset is one table row (`kaTeleports` in Main.cpp): a name, an optional cell, an optional position, heading, pitch,
fly and a new-row flag for the button layout. Its action, in order:
1. If `TES::QCollisionDisableFlag() != bFly`, run `tcl` (so the state is set, not flipped).
2. A spot in Tamriel while the player is already in Tamriel: run `player.setpos x|y|z` and `player.setangle z|x` at
   once. Measured in the smoke run: `player.positionworld ... 300 ...` put the player at z -243, on the lake bed
   (`PositionPlayer` drops to the ground), while `setpos z 300` kept 300. `setpos` is in the user's known-good list.
3. Otherwise run `player.positionworld x y z heading Tamriel` (Tamriel spot, from an interior or another worldspace) or
   `coc <cell>` (cell preset). Both load a cell, which takes frames, so the preset is kept as pending and
   `CheatTeleportTick` (called after `RunActions` every frame) runs the `setpos`/`setangle` lines once the player has
   arrived: in Tamriel for `positionworld`, in another cell than at the click for `coc` (or after 120 frames, for a
   `coc` into the cell the player is already in). A pending teleport is dropped after 600 frames.

Presets without a heading (interiors, the Oblivion plane) keep the facing `coc` gives.

### 6. Time, weather and toggles as fixed tables

`CheatLine { name, console lines, new row }` tables: time (0, 3, 6, 9, 13, 15, 18, 20, 23 hours, time scale 1 and 30),
weather (Clear `38eee`, Cloudy `38ef0`, Overcast `38eec`, Fog `38eef`, Rain `38ef2`, Storm `38ef1`, Snow `38eed`),
player and camera toggles (`tgm`, `tcl`, `tfc`, `tm`, `tai`, `tcai`) and render toggles (`tg`, `tt`, `tlv`, `ts`, `tws`,
`tll`, `twf`, `tocc`). The toggles are console toggles shown as checkboxes (`overlay::AddToggle`, a `TOGGLE` row): each
row has a state getter that reads the flag the console command flips (`PlayerCharacter::IsGodMode`,
`TES::QCollisionDisableFlag`, `PlayerCharacter::IsFlyCam` (new inline getter for `bUFOMode`), `bMenusOn`,
`g_processManager.bRunScheduals`, `CombatController::IsCombatAIOn` (new inline getter for `bProcessCombat`), the grass
node's app-cull flag, `BSTreeManager::AreTreesVisible`/`AreLeavesVisible`, `g_bSkyHidden`,
`TESWaterSystem::GetWaterEnabled`, `BSShaderManager::bDisplayLODLand`, `g_bWireframe`, `BSShaderManager::bOcclusionQuery`).
A click queues the command like a button; the box follows the real state, so a change from the console shows too.
Reading the flags in `BuildPanel` is safe: they are plain bools, and getters that need the world (trees, leaves, fly
camera) return false outside it.

`fw` without the override argument, as the user uses it: the chosen weather holds until the region picks its next
weather, which with time scale 1 is many real minutes away, and nothing is left behind in the save. Time scale 1 makes
the clock run at real time, slow enough to look still while comparing; Time scale 30 restores the default.

### 7. The Cheats tab, registered from the main loop

The buttons go in five sections of the *Cheats* tab: `"Cheats/Teleport"`, `"Cheats/Time"`, `"Cheats/Weather"`,
`"Cheats/Player and camera"` and `"Cheats/Render"`; each table row says whether it starts a new
row of buttons, so the sections stay narrow.
They are registered, together with the tab order, the first time `overlay::RunActions` is reached from Main.cpp,
through a small static `RegisterDebugRows()` with the usual `s_bRegistered` guard, so the tab exists from the main
menu on.

### 8. Only in the world

Every action first checks that the world is up: `pPlayer && pPlayer->GetParentCell() && !pSaveLoadGame->GetLoading()`
(the same check `HarnessTick` uses before it runs console lines). If not, the click is dropped.

## Risks / Trade-offs

- [A `coc` preset's heading is applied before the cell's own placement finishes and is overwritten] → The heading
  waits for the cell change; the smoke run measured *Weye shore* at heading 90 after arrival.
- [A checkbox shows the new state one frame after the click, since the command runs at the next frame start] →
  Invisible at 60 fps.
- [`tll` flips both `bDisplayLODLand` and the terrain LOD manager's flag, which could drift apart] → The box shows
  `bDisplayLODLand`, the setting the renderer reads.
- [A merge with the water-shading branch, which also adds a section in Main.cpp] → The section-name changes are on the
  `static const char k...[]` lines of the existing features, which that branch does not change; its own *Water*
  section shows under *Other* until it is renamed `"Water & sky/Water"` (one string, in that branch or after the
  merge).
- [`AutoResizeY` on a child measures its content one frame late, so the scroll region can flicker for one frame when a
  tab or header is switched] → Acceptable for a debug panel; if it shows, give the child a fixed height of the space
  left instead.
- [Six tab labels do not fit the default 380-unit width at font scale 1] → The scrolling tab bar keeps them readable;
  the panel can also be widened by the auto-resize from wider content.
- [Console output lines ("Collision -> Off") appear in the console history] → Harmless for a debug tool.

## Migration Plan

None: the overlay stores nothing, and every setting keeps its ini key and value; only the panel's layout changes.
Rollback is reverting the commit.
