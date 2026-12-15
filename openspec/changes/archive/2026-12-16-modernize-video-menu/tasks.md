# Tasks

## 1. Groundwork

- [x] 1.1 Open Options > Video in game at City Isle (Save 9) and check whether the world is drawn behind the options
  menu. Record the answer in design.md (Risks). Verify with a screenshot of the open menu.
- [x] 1.2 Add the modern/retail mode flag to VideoMenu. Keep the retail path (the retail file loaded as it is, with
  `pTiles` and `IsWellFormedMenu`) unchanged behind it. Verify that a non-retail `video_menu.xml` placed in Data still
  opens with its own layout.

## 2. Row table

- [x] 2.1 Define the `VideoRow` table (design decision 3) with every row of the spec's tabs. This includes:
  - the merged Anti-Aliasing, Lighting Mode and Enhanced Lighting rows, with `Get` and `Set`;
  - the section headings and parent links;
  - the Pending and DesktopOnly flags (Resolution, Window Mode and VSync are desktop-only).

  Verify with a startup self-check: every row has `Get`/`Set` and a parent that comes before it, and `Get` after
  `Set(Get())` returns the same value for every row.
- [x] 2.2 Move each retail behaviour from `DoClick`, `DoIdle` and Return into the rows' `Set` or `Disabled`:
  - the gamma live preview;
  - the item/object fade cross-clamp;
  - distant land off below a view distance;
  - the shadow filter, water detail, blood decals and window reflections.

  List them in design.md as done. Verify each one in game against the retail menu's behaviour.
- [x] 2.3 Fill `Disabled` for every rule in the spec (MSAA, HDR-only, Enhanced Lighting, the sun shadow and volumetric
  rules, children of an off parent). Fill `aiPreset` from the design table, and choose the retail view distance, LOD,
  fade and grass values per level. Verify with the self-check: each preset, applied, reads back as itself through
  `CurrentPreset()`.

## 3. Generated menu

- [x] 3.1 Generate the menu XML from the table:
  - frame, parchment and the tab bar;
  - section headings and rows (Choice and Slider), with child indentation;
  - the description panel, the footer buttons and the confirmation strip;
  - pad navigation within each tab.

  Verify that the menu opens with the Display tab, that no XML warning reaches the log, and that rows scroll on the
  longest tab.
- [x] 3.2 Drive the display from `DoIdle`:
  - value texts and greyed state from `Disabled`;
  - the description text of the row under focus or the mouse;
  - clicks on a disabled row ignored.

  Verify in game that MSAA 4x greys AO, Contact Shadows, Height Fog, Volumetric and SSR with the reason in the panel.
- [x] 3.3 Switch tabs: click, LB/RB in `DoGamepad`, Q/E in `DoKey`, with wrap-around and focus on the first row.
  Verify with `vibctl click` on each tab, `vibctl key Q`/`E` and `vibctl pad LB`/`RB` (add-live-control-channel
  group 8): `state` names the tab and the focused first row after each, and both ends wrap. A real pad and mouse by
  hand moved to review-with-user.

  Verified (2026-12-16, video-menu.chk with `vibctl ui`): every tab by its text and by the mouse, LB/RB and Q/E with
  both ends wrapping (Display <-> Interface); the selected tab's highlight (`sp_tabN_sel` alpha 255) follows each, and
  after a pad switch the focus bar sits on the tab's first row.
- [x] 3.4 Remove `ReadWithPortRows`, `PortRowXML`, `SetPortRowText`, `DoPortClick` and their tables, and drop
  Volumetric Debug and Volumetric Anisotropy from the menu, keeping them in F10. Verify that it builds, and that both
  settings still change from the F10 overlay.

## 4. Presets, revert and apply

- [x] 4.1 Add the preset row: choosing a level applies it in table order, and the row shows the derived level or
  Custom. Verify:
  - High, then one Sharpening step, reads Custom;
  - an ini holding exactly the Medium values opens on Medium;
  - Resolution Scale and UI Scale do not change with a preset.
- [x] 4.2 Add the snapshot at open and the Revert button. Check that water detail and texture size behave when
  changed live; make either one a pending row if it misbehaves, and note that in design.md. Verify that Low followed
  by Revert restores the opening values and image.
- [x] 4.3 Add the pending rows (Resolution, Window Mode, MSAA), Apply, and the 15-second confirmation strip with Keep
  and Revert. Return with an open strip reverts. Verify that a new resolution left unanswered reverts after 15 s, and
  that a confirmed one survives a restart.
- [x] 4.4 Defaults resets only the current tab, through the same live and pending rules. Verify on the Effects tab
  that other tabs keep their values.

## 5. Finish

- [x] 5.1 Build with `ninja -C build/macos` and run one short smoke run at City Isle (Save 9, 60 fps cap, sound off).
  Switch presets through harness console commands within the run. Verify that the run ends cleanly and that the
  image changes between Low and High.
- [x] 5.2 Agent check on the ultrawide window, following the proposal's "Verify in game" steps with `vibctl key`,
  `pad` and `click`, written as `toolchain/tools/checks/video-menu.chk`: the menu opens on Display; each tab through
  click and pad; MSAA 4x greys AO, Height Fog and Volumetric with the reason (`state` focused tile and a shot of the
  panel); High then Low changes the world behind the menu (`region` difference); one row change reads Custom; Revert
  brings back the opening image (`region` equal to the shot at open); a new resolution left alone reverts after 15 s
  (`state` window size). Repeat the open, a tab switch and a shot at UI Scale 150 % in a 1920×1080 window
  (`--set` at start); the frame, rows and footer fit inside the window in the shot. Shots in
  `build/macos/review/modernize-video-menu/`. Using the menu by hand moved to review-with-user.

  Verified (2026-12-16, video-menu.chk, 48 expectations, 3024x1296 and 1920x1080 at UI Scale 150%): opens on
  Display, fits; MSAA 4x greys Height Fog, Volumetric Lighting, Screen-Space Reflections, Contact Shadows and Ambient
  Occlusion, the panel reads "Does not work with MSAA anti-aliasing. Choose FXAA or SMAA to use it."; Volumetric
  Lighting off changes the world behind the menu (0.021 mean difference outside the frame) and Revert brings the
  opening image back (0.0002); High then Low reads in the world (0.22 apart in mean + p95); one row reads Custom;
  Revert after the presets gives the opening world back (mean 0.4949 -> 0.4951); a new resolution (2560) reverts to
  3024x1296 after 15 s. The check found and fixed four faults:
  - The world behind the menu was a still taken when it opened, so live changes showed only after Return (the
    design's risk note was wrong): ApplyVideoSettings now has the menu background drawn again for 20 frames, except
    after a change that reloads world data (distant LOD, grass, textures, water resolution), which finishes in world
    updates that menu mode skips (drawing earlier crashed in TESWaterSystem on stale distant cells); those show after
    Return, as before.
  - The description panel and the tab hover never followed the mouse: they read the mouse-over target, which the
    game clears every frame while the mouse moves; they now fall back to the tile under the cursor.
  - At UI Scale 150% in 1080p (and in 4:3) the arrows ran over the row labels: the frame now keeps room for the
    longest label (at least 1480 wide) and the menu shrinks to fit (QMenuFit now at any UI scale, measuring a
    centred menu's reach on both sides, refit after the layout changes).
  - The menu cursor pick and the tile positions vibctl reports now agree at every UI scale.
  At 150% in 1080p the frame shows five rows at a time (it shrinks to the width); taller frames there are left for
  review-with-user.
- [x] 5.3 Update README.md Settings:
  - Use the new tab and row names in every "(Video menu: ...)" note.
  - Describe the presets, Custom, Revert and the confirmation.
  - Mark Volumetric Debug and Volumetric Anisotropy as F10 only.

  Verify that every row label in the table appears in the README exactly as shown in game.
