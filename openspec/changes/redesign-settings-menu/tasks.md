# Tasks

## 1. Layout function and metrics

- [x] 1.1 Add the `kMetrics` table (margins, padding, row pitch, indent, gaps, arrow and value-box sizes, footer slots,
      panel min/max, frame max width, fit floor 0.8) to SettingsPage.cpp. Replace every literal size in the XML
      template with a `Replace` key filled from it. Verify: `ninja -C build/macos` builds, and a grep finds no
      numeric width/height/x/y left in the template string.
- [x] 1.2 Write `ComputeLayout(canvasW, canvasH, config)` with the wide, compact and stacked forms and the bounded
      fit (design decisions 1-2). Make `SettingsPage::Layout` only write its result into the tiles. Verify: the menu
      opens in a run, and `vibctl ui list` shows the frame, list, panel and footer tiles inside the canvas.
- [x] 1.3 Drop the `sp_frame` special case from InterfaceManager::QMenuFit (it returns 1 for settings pages), and
      apply the page's own fit factor to the frame. Verify: at 16:9/100% the fit is 1. At UI Scale 150% the retail
      menus (pause, options) look as before in a shot.
- [x] 1.4 Add the layout matrix to SelfCheck: 4:3, 16:10, 16:9, 21:9 and 32:9, times UI Scale 75/100/125/150. Assert
      everything inside the canvas, no overlaps, fit ≥ 0.8, fit = 1 at 16:9/100%, at least 9 rows at 16:9/150%, the
      same gaps on every tab and one value-column x. Log `settings layout: N canvases ok` or the first failure.
      Verify: the line reads "20 canvases ok" in the run's RHI/game log at the first open of the Video menu.
- [x] 1.5 Update the SettingsPage.h header comment for the new layout, metrics and fit. Verify: the comment names
      ComputeLayout, the three forms and the metrics table.

## 2. Rows, footer and focus

- [x] 2.1 Give every row the same control area: left arrow, value box, right arrow. A slider row shows its value in
      the value box and its track as a thin bar under it, with the drag area over the whole control area (design
      decision 4). Verify: in `vibctl ui list` on the Lighting tab, Shadow Map Resolution and Interior Shadows have
      value centres with the same x, and `vibctl ui click` on the arrows and a `--mouse` drag still change Interior
      Shadows.
- [x] 2.2 Put the footer buttons in four fixed slots (Defaults and Revert left, Apply/Keep and Return right; a hidden
      button keeps its slot). Verify: after a Resolution change, `ui list` shows sp_apply in its slot and sp_defaults,
      sp_revert and sp_return at unchanged positions. During the confirmation, sp_keep sits at sp_apply's position.
- [x] 2.3 Make `iFocus` the only source of the highlight and the panel: a mouse entering a row sets it, pad and keys
      move it, and the panel falls back to the tab's first row (design decision 6). Verify: `vibctl pad DOWN` then
      `ui hover "Sun Shadows"`, and `state` names Sun Shadows as focus with exactly one highlighted row. Right after
      `ui open video`, the panel text is the first Display row's description.
- [x] 2.4 Give Sun Shadow Range the names Short, Medium, Long, Very Long and Extreme, with the distances in its help
      text, and show "Custom" for a stored value off the row's steps. Verify: `vibctl set Display:iSunShadowDistance
      13474` shows "Custom" on the Lighting tab without changing the stored value, and a right-arrow click gives
      16000 / "Extreme".

## 3. Agent check, docs and build

- [x] 3.1 Write `toolchain/tools/checks/redesign-settings-menu.chk`: one short run from Save 9 (60 fps cap, sound
      off). It opens Options > Video at the native window and at a 1280x960 canvas (Resolution row, Apply, Keep),
      each at UI Scale 100% and 150%. It expects the self-check line, the value-column x, the scroll-bar gap, at
      least 9 visible rows at 150%, the footer slots and the panel text. It takes shots of the Lighting and Effects
      tabs into `build/macos/review/redesign-settings-menu/`, next to the 2026-12-17 shots. Verify:
      `vibctl check toolchain/tools/checks/redesign-settings-menu.chk` passes.
- [x] 3.2 Run the same check on the ultrawide window from the user's ini and confirm, with `ui list`, that the frame
      is at most its largest width and centred. Verify: the check passes, and the evidence is in
      build/macos/review/redesign-settings-menu/.
- [x] 3.3 Check the pad route: `vibctl pad` LB/RB through every tab, DOWN through a long tab in the stacked form
      (UI Scale 150% on the 1280x960 canvas), and A on an arrow. Verify: `state` follows the focus, and the footer
      buttons are unchanged in a shot. (Finding: the settings page's footer buttons never showed pad glyphs, before or
      after this change, because button_long shows them only with user20 > 1, which the page does not set.)
- [x] 3.4 Add the user checks to openspec/changes/review-with-user/tasks.md: the look of the new layout on the
      ultrawide window, at 4:3/150% (softness of the scaled font) and on a handheld, if one is at hand. Verify: the
      entries name the canvases and the evidence folder.
- [x] 3.5 Update the README's Video menu section (layout, Custom values, Sun Shadow Range names). Verify: the README
      describes the layout forms and "Custom".
- [x] 3.6 Full build with `ninja -C build/macos` and a lint run (as .github/workflows/lint.yml does). Verify: both
      succeed with no new warnings.

## Workflow follow-up

- Archive the change with `openspec archive redesign-settings-menu` after its tasks are done, and sync the
  `settings-page` and `video-settings-menu` specs.
- Then continue with add-player-options, whose Gameplay page uses this layout.
