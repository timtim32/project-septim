# Proposal

## Why

The Video menu has grown into one scrolling list of 59 rows: the 27 retail rows with 32 port rows spliced in
(VideoMenu.cpp `kaVideoRows`). The list has no grouping and mixes retail and port systems that overlap, such as the
retail exterior and canopy shadows next to sun shadows. It shows a debug row (Volumetric Debug). It also hides how the
settings depend on each other. MSAA silently turns off every depth effect, tonemapping does nothing without HDR, and
sun shafts switch off while volumetric lighting runs. A player cannot tell why a setting has no visible effect. The
rendering research's quality presets (docs/rendering-research/08, section 8.3) have nowhere to live.

## What Changes

- **A modern layout in Oblivion's own art.** The menu keeps the parchment, the Oblivion font, the shared arrows and the
  selection bars. It gains:
  - a tab bar: Display, Graphics, Lighting, Effects, Detail, Interface;
  - section headings within a tab;
  - a description panel beside the list that follows the selected row;
  - a preset selector at the top;
  - a footer with Defaults, Revert, Apply and Return.

  The layout uses the width of a wide window.
- **One table of rows.** The port generates the whole menu from a single row table: category, section, label,
  description, setting and steps, parent row, enabled-if rule, disabled reason and preset values. It no longer patches
  the retail `video_menu.xml` list. The retail rows (resolution, view distance, LOD, fades, grass, shadows, water,
  blood, texture size, gamma) become ordinary rows in that table.
- **Dependencies are shown.** A row whose prerequisite is not met stays visible, greyed. The description panel says
  why, for example "Requires HDR", "Does not work with MSAA" or "Replaced by Volumetric Lighting". Child rows are
  indented under their parent.
- **Merged rows.**
  - One Anti-Aliasing row (Off, FXAA, SMAA, MSAA 2x, MSAA 4x) replaces the retail MSAA row and the Post AA row.
  - One Lighting Mode row (Off, Bloom, HDR) replaces the retail HDR and Bloom buttons.
  - The replacement shaders get a menu row, "Enhanced Lighting".
- **Debug rows and fine knobs go to the F10 overlay only.** Volumetric Debug and Volumetric Anisotropy leave the menu.
- **Quality presets.** The levels are Low, Medium, High and Ultra.
  - A preset sets the rows of the Graphics, Lighting, Effects and Detail tabs. It never touches Display, Interface or
    Resolution Scale.
  - The menu shows "Custom" when the current values match no preset. This is derived from the values and not stored.
  - The initial values follow the research's preset table, mapped onto the existing ini keys.
- **Live changes with Revert.**
  - Most changes apply from the next frame.
  - Revert restores every row to its value when the menu opened.
  - Resolution, Window Mode and MSAA wait for Apply. A 15-second "keep these settings?" confirmation reverts them
    unless confirmed.
- **Controls.** LB and RB on the pad, and Q and E on the keyboard, switch tabs. A mouse click on a tab works too.
  Up/down, left/right and A work on rows as today.

Verify in game:

- Open Options, Video at City Isle (Save 9) by day.
- Step through the tabs with the mouse, then with the pad.
- Set Anti-Aliasing to MSAA 4x and check that Ambient Occlusion, Height Fog and Volumetric Lighting turn grey, with
  the reason in the panel.
- Pick High, then Low, and compare the world behind the menu.
- Change one row and check that the preset reads Custom.
- Press Revert and check that the image returns to how it looked when the menu opened.
- Change the resolution, wait 15 seconds without confirming, and check that it reverts.

## Capabilities

### New Capabilities

- `video-settings-menu`: the in-game Video menu. It covers the layout in tabs, sections and a description panel, the
  rows and their dependency rules, quality presets, and how changes apply, revert and confirm.

### Modified Capabilities

(none). The menu requirements in `post-antialiasing`, `ambient-occlusion`, `image-sharpening` and `tonemapping` still
hold:

- AA, AO strength and sharpening stay live from the Video menu.
- "Bloom selected instead of HDR" becomes the Lighting Mode row.

## Impact

- `src/Oblivion/Interface/Menus/VideoMenu.cpp` and `.h`:
  - The row table, the XML generator and the tab, preset and revert logic replace the port-row splice and the
    per-tile retail handlers.
  - The settings code (Renderer, Main::ApplyVideoSettings, the water and LOD setters) is reused.
- `src/Oblivion/Misc/Main.cpp` and `Main.h`: the video settings snapshot grows into a snapshot of every row, for
  Revert.
- The F10 overlay keeps every setting. Rows that leave the menu stay reachable there.
- The Switch build hides desktop-only rows (Resolution, Window Mode, VSync), as today.
- A mod's own `video_menu.xml` (one that is not the retail shape) loads as it is, without the new layout, as the port
  rows do today.
- Related changes:
  - `measure-render-costs` tunes the preset values afterwards.
  - Each later effect change (DOF, motion blur) adds its row and preset column to the table.
- The Gameplay, Audio and Controls menus are out of scope.
