# Proposal

## Why

The F10 overlay has grown to 16 sections in one long column. On a normal window it runs past the bottom of the screen,
so the lower sections can't be reached, and finding a setting means scrolling past every effect. On top of that,
comparing render effects (now: the water styles) means standing at the same spot at several times of day and in
several weathers. Today that takes typed console lines (`player.setpos x 47450`, `set gamehour to 18`, `fw 38eee`, ...)
for each viewpoint, which is slow and easy to get wrong.

## What Changes

- **The panel always fits on screen.** Its height and width are capped to the window, it is pushed back inside when it
  is dragged off or the window gets smaller, and a tab's content scrolls when it is taller than the space left. The
  frame-rate line and the tab bar stay visible.
- **Tabs.** Sections are grouped into tabs: *Image* (post processing, color grading, tonemapping, bloom, lens effects),
  *Lighting* (ambient occlusion, contact shadows, sun shadows, sky ambient, replacement shaders), *Water & sky*
  (water reflections, height fog, sun shafts, volumetric lighting), *Debug* (frame data, depth pyramid) and *Cheats*. A
  section that names no tab lands in a last tab, *Other*, so a section added on another branch still shows up.
- **Button and toggle rows.** A labelled button, or a checkbox showing a live state, that runs an action when clicked. The click is queued and the action runs on the
  main thread at the start of the next game frame, not while the overlay is being drawn.
- **Cheats tab** with five sections of buttons:
  - **Teleport**: one button per named viewpoint, from a table where a new viewpoint is one line. Lake Rumare spots
    on City Isle, reached from anywhere (also from an interior), with heading, pitch and no-collision fly on or off as
    the preset says: *Pier* (47450 82946 199, heading 71), *Sunset glint* (fly, 47450 85500 300, heading 287, pitch 8)
    and *Cell border* (fly, 49100 82946 150, heading 90, pitch 20). The benchmark scenes, by cell: *Market District*,
    *Great Forest*, *Jerall vista*, *Weye shore*, *Vilverin*, *Anvil castle hall* and *Oblivion plane*.
  - **Time**: 0:00, 3:00, 6:00, 9:00, 13:00, 15:00, 18:00, 20:00 and 23:00; "Time scale 1", which makes the clock run
    nearly still, and "Time scale 30" (the game's default) to let it run again.
  - **Weather**: Clear, Cloudy, Overcast, Fog, Rain, Storm and Snow, forced at once as with the console's `fw`.
  - **Player and camera**: God mode, Collision, Free camera, HUD, AI, Combat AI.
  - **Render**: Grass, Trees, Leaves, Sky, Water, Distant land, Wireframe, Occlusion.
  - The player, camera and render toggles are checkboxes that show whether each is on; a click flips it, as the
    console command does.
- The cheat actions run as console lines through the game's own script compiler, the same path the benchmark harness
  already uses (`sHarnessConsole`), so they behave exactly like typing the command.
- No new ini settings: the overlay layout and the cheats store nothing. Existing settings keep their keys and values.

Verify in game:
- On the ultrawide window (3440x1378) and on a small window (1280x720), press F10: the whole panel is on screen, the tab
  bar shows the five tabs, and every section of the longest tab can be reached by scrolling. Drag the panel half off
  screen and switch to a smaller window size: it comes back inside.
- Load Save 9 (City Isle), open the Cheats tab, click *Pier*: the player stands on the pier looking out over the lake.
  Click 18:00 then Time scale 1: the sky turns to dusk and stays there. Click Rain, then Clear: the weather changes at
  once each time. Click *Sunset glint*: the player floats above the water with collision off; click *Pier* again:
  collision is back on and the player stands on the pier.
- Every slider in the other tabs still changes its effect and is kept in Oblivion.ini as before.

## Capabilities

### New Capabilities

- `debug-cheats`: overlay buttons that move the player to named viewpoints, set the time of day and the weather, and
  flip the console's player, camera and render toggles, for testing render features without the console.

### Modified Capabilities

- `debug-overlay`: the panel stays on screen and scrolls, sections are grouped in tabs, and rows can also be buttons
  whose action runs at a safe point in the next frame.

## Impact

- `src/RHI/DebugOverlay.h/.cpp`: tab grouping (a `Tab/Section` name), `overlay::AddTab` for the tab order, size and
  position limits with a scrolling tab body, `overlay::AddButton` and a queue of clicked actions drained by
  `overlay::RunActions()`; the no-SDL stubs get the new functions.
- `src/Oblivion/Misc/Main.cpp`: every existing section name gets its tab prefix; the tab order; the cheat tables and
  button registration; one `overlay::RunActions()` call in the main loop next to `FpsUnlock::HarnessTick()`.
- README.md: the F10 paragraph names the tabs and the Cheats tab.
- No render code changes. The water-shading branch's new section shows under *Other* until its name gets the
  `Water & sky/` prefix.
