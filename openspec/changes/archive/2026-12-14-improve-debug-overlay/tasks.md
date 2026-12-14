# Tasks

## 1. Panel fits the screen

- [x] 1.1 In `BuildPanel`, cap the window size to `DisplaySize` minus twice the margin with
  `SetNextWindowSizeConstraints`, move the window back inside with `SetWindowPos` when it sticks out, give the outer
  window `NoScrollbar`, and put each tab's body in a child region (`AutoResizeX|Y`, min width 360 x font scale, max =
  window width and the height left) that scrolls. Verify: builds; the in-game check is 5.3.

## 2. Tabs

- [x] 2.1 Split section names on the first `/` into tab and header (no `/` = *Other*), add `overlay::AddTab(name)` for
  the declared order (declared tabs first, then first-use order, *Other* last, empty tabs hidden), and draw the tabs
  with `BeginTabBar` (`FittingPolicyScroll`) above the scroll region; add `AddTab` to the no-SDL stubs. Verify: builds.
- [x] 2.2 Give the 16 section names in `Main.cpp` their tab prefix as in design.md (decision 2's table). Verify: builds;
  no other code compares section names (grep); the in-game check is 5.3.

## 3. Button row

- [x] 3.1 Add `overlay::AddButton(section, label, fn, ctx, bSameLine = false)` and `overlay::RunActions()`: a `BUTTON`
  row drawn with `ImGui::Button` (row index as ImGui ID, `SameLine` when asked); a click appends `{fn, ctx}` to a
  pending list; `RunActions` swaps the list out under the mutex and calls the actions after releasing it; add both to
  the no-SDL stubs. Verify: builds with no new warnings.
- [x] 3.2 Add `overlay::AddToggle(section, label, state, action, ctx, bSameLine)`: a `TOGGLE` row drawn as a checkbox
  from `state(ctx)` every frame, whose click queues `action` like a button; add it to the no-SDL stubs. Verify: builds.

## 4. Cheats tab

- [x] 4.1 Add `RunConsoleLines(lines)` (split on `;`, one temporary `Script` per line, one session `ScriptCompiler`, as
  `FpsUnlock::HarnessTick` does) and the world check (player in a cell, not loading); call `DebugOverlayTick()`
  (tab order and Cheats registration once, then `overlay::RunActions()` and the pending-teleport tick) right after
  `FpsUnlock::HarnessTick()` in the main loop. Verify: builds.
- [x] 4.2 Add the teleport table (Pier, Sunset glint, Cell border; Market District, Great Forest, Jerall vista, Weye
  shore, Vilverin, Anvil castle hall, Oblivion plane) and its action as in design.md decision 5: `tcl` only when the
  collision state differs; `setpos` + `setangle` in Tamriel; otherwise `positionworld` or `coc`, then `setpos` +
  `setangle` once arrived. Verify: smoke run, `setpos z 300` holds the height over the lake (positionworld alone gave
  z -243) and `coc WeyeExterior` + `setangle z 90` faces east.
- [x] 4.3 Add the time, weather, player-and-camera and render tables and register them as `Cheats/Time`,
  `Cheats/Weather`, `Cheats/Player and camera` and `Cheats/Render`, with a new-row flag per entry; the toggles as
  `AddToggle` rows with a state getter each (design.md decision 6; inline getters `PlayerCharacter::IsFlyCam` and
  `CombatController::IsCombatAIOn`). Verify: smoke run, every line compiles and runs (Harness.log shows each, the
  toggles print their new state); builds and links with the getters.

## 5. Check and document

- [x] 5.1 Build with `ninja -C build/macos`.
- [x] 5.2 Smoke run: one short City Isle run on Save 9 at 60 fps, audio muted, with the cheat lines as harness console
  commands. Verify: Harness.log shows each line ran, positions as in 4.2, the run ends normally at 59.8 fps (capped).
- [x] 5.3 In-game check of the panel, on the ultrawide window and on a 1280x720 window: all five tabs, the longest tab
  scrolls to its last section, the panel dragged half off screen comes back, a switch to the smaller window keeps it
  inside, a slider in each tab still changes its effect. Verify: every step behaves as in the debug-overlay spec.
- [x] 5.4 In-game check of the Cheats tab on the ultrawide window, by clicking: Pier from City Isle and from an
  interior; Sunset glint twice (collision stays off), then Pier (collision on, standing); Weye shore and Vilverin;
  18:00 + Time scale 1 (dusk holds); Rain then Clear (immediate); HUD twice; Water twice; every toggle's box matches its
  state, also after `tgm` typed in the console. Verify: every step behaves as in the debug-cheats spec.
- [x] 5.5 Update the F10 paragraph in README.md: the panel's tabs, the Cheats tab (teleport viewpoints, time of day,
  weather, toggles), where the preset table lives, and that a section name's `Tab/` prefix picks its tab. Verify:
  README names the tabs and the Cheats tab.
