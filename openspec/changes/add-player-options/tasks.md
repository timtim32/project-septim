# Tasks

## 1. Starting point and registry

- [ ] 1.1 Confirm the starting point: main contains `claude/procedural-hit-reactions` (commit c635eb7 and the hit
      reactions) and redesign-settings-menu is archived. Verify: `git merge-base --is-ancestor c635eb7 HEAD` succeeds
      and `openspec list` no longer shows redesign-settings-menu.
- [ ] 1.2 Build the feature inventory from `git diff upstream/main...HEAD` (every added SettingT) and sort each
      setting into a feature, a member list, or not registered (debug, log, harness), as in design decision 1.
      Verify: a table in design.md or a comment in PlayerOptions.cpp accounts for every added setting.
- [ ] 1.3 Add src/Oblivion/Misc/PlayerOptions.cpp/.h with the registry table (id, group, label, switch, strength,
      members with vanilla values) and the queries the menus and checks need. Verify: `ninja -C build/macos` builds,
      and the new file is listed in CMake sources and src/Oblivion.vcproj.
- [ ] 1.4 Add the registry self-check at the first open of a settings page (vanilla values present; code default ==
      High column; a Video row per graphics feature; rows per gameplay group), logging `player options: N features
      ok` or the first failure. Verify: the line reads "ok" in a run's log after `vibctl ui open video`.
- [ ] 1.5 Make existing check files and bench scenes set the settings they rely on explicitly. Replace
      toolchain/tools/bench/settings/off.ini with `General:bOriginalOblivion=1` (it takes effect in group 3). Verify:
      `vibctl check toolchain/tools/checks/smoke.chk` and `ab.chk` pass before and after group 2.

## 2. On by default and first-start preset

- [ ] 2.1 Set every registered graphics setting's code default to its High-preset value. Give grading and lens
      effects non-zero Medium/High/Ultra preset values (from known-good.ini). Make `.Default()` agree with them.
      Verify: the self-check's default == High assertion passes, and a run with an empty ini shows every feature on in
      `vibctl rows`.
- [ ] 2.2 Add Display:iPresetTier and Display:iPresetVersion, the hardware classes (Switch, Steam Deck, integrated,
      discrete/Apple) and the once-only, version-aware preset apply (design decision 4). Log the class and tier at
      start. Verify: a run with an empty ini on this Mac logs "Apple silicon -> High" and the Video menu shows High.
      A run with `SteamDeck=1` in the environment logs Medium.
- [ ] 2.3 Mark existing inis as already chosen at the first start after the update, so their values do not change.
      Verify: a run from a copy of the user's ini keeps every [Display] value as before (diff of `vibctl rows`).
- [ ] 2.4 Extend toolchain/switch/preset.txt with the registered features at Medium-like values and bump
      Switch:iPresetVersion. Verify: the self-check passes in a Switch build configuration
      (`cmake --preset switch` configures), and the preset file lists every registered graphics member.

## 3. Master switch

- [ ] 3.1 Add General:bOriginalOblivion with the swap on/off, the per-frame reconcile and the ini-write guard (design
      decision 2). Verify: with DOF off and camera shake 50, switch on: `vibctl get` shows the stored values, and the
      live values are vanilla. Switch off: both are back.
- [ ] 3.2 Apply a stored switch after the ini load, and keep the player's values on disk while it is on. Verify: quit
      with the switch on, and the run's Oblivion.ini holds the player's values. The next start has the switch on, and
      off restores them.
- [ ] 3.3 Add the "(Original Oblivion on)" overlay dependency to the F10 rows of every member. Verify: `vibctl rows`
      marks the members inactive while on, and a `vibctl set` of a member while on takes effect after off.
- [ ] 3.4 Leave the bug fixes out of the switch, and register two-sided shadows as a graphics feature. Verify:
      with the switch on, `get Display:bShadowTwoSided` is 0, and the menu-resize repro from the mod test notes still
      keeps the HUD bars right.

## 4. Gameplay groups and strength

- [ ] 4.1 Add the [GameFeel] group switches and strengths, and route every tuned value through the per-kind scaling
      helpers in GameFeel.cpp, HitReaction.cpp and WeaponSweep.cpp (design decision 5). Verify: at strength 100% the
      `events --type combat` press-to-hit times equal the values from before the change, in the Arena setup.
- [ ] 4.2 Make each group's switch off play its vanilla path (melee timing and impact, magic, movement, camera, hit
      reactions, the sweep's cone). Verify: with Melee Feel off and Camera Punch on, press-to-hit matches the vanilla
      baseline (docs/combat-feel-research.md section 6), and the camera still shakes (a camera event).
- [ ] 4.3 Check the halfway point: Melee Feel at 50% with the tuned values. Verify: the logged hit-stop is 23 ms and
      the wind-up factor 1.185 in the combat events.
- [ ] 4.4 Document the groups, strengths and scaling in docs/combat-feel-research.md (a new short section). Verify:
      the section names every group key and the scaling formula.

## 5. Menus

- [ ] 5.1 Add the Original Oblivion row above the preset row (SettingsPage Config::pMasterLabel) with its greying
      rule. Verify: in `vibctl ui list`, the row is on every tab of the Video menu. With it on, the preset row and Sun
      Shadows are greyed (user0 1), and Resolution is not.
- [ ] 5.2 Give every registered graphics feature its Video row (for example Two-Sided Shadows under Shadows) with at
      most one strength child. Verify: the self-check's row assertion passes, and `ui list` on the Lighting tab shows
      Two-Sided Shadows.
- [ ] 5.3 Add the Game Feel page (VideoMenu host, its own row table, one tab) with the Original Oblivion row, the six
      groups and the Strength children, Defaults (all on, 100%, switch unchanged) and Revert. Verify: `vibctl ui
      click` through the rows changes the [GameFeel] keys live. Defaults and Revert behave as in the spec scenarios.
- [ ] 5.4 Add the Game Feel button to the Options menu by cloning the Video button, with the fallback for modded
      options menus (design decision 6). Register the route for `vibctl ui open gamefeel`. Verify: `vibctl ui open
      gamefeel` opens the page from the world. With a modded options_menu.xml (the DarNified UI clone, if at hand),
      the page is still reachable.
- [ ] 5.5 Update the README: the Video menu section (Original Oblivion, Defaults), a Game Feel section, and the
      settings table with the new keys. Verify: the README names bOriginalOblivion, every [GameFeel] group key and
      iPresetTier.

## 6. Agent check and build

- [ ] 6.1 Write toolchain/tools/checks/add-player-options.chk (design decision 8): the frozen City Isle `ab` of the
      switch against the registry-generated all-vanilla settings and against the upstream-like ini; the
      stored-values round trip; the F10 change while on; the Arena timing with the switch on and at 50%; the restart
      with the switch on. The evidence goes in build/macos/review/add-player-options/. Verify: `vibctl check
      toolchain/tools/checks/add-player-options.chk` passes.
- [ ] 6.2 Run the check on the ultrawide window from the user's ini, with Save 9 at a 60 fps cap. Verify: it passes,
      and the shots of both pages with the switch on and off are in the evidence folder.
- [ ] 6.3 Add the user checks to openspec/changes/review-with-user/tasks.md: the feel of each group at 50% and 100%
      in the Arena, vanilla against Original Oblivion side by side, and the first-start preset on a Steam Deck or
      Windows PC, if one is at hand. Verify: the entries name the spots and the evidence.
- [ ] 6.4 Full build with `ninja -C build/macos` and a lint run. Verify: both succeed with no new warnings.

## Workflow follow-up

- Archive the change with `openspec archive add-player-options` after its tasks are done, and sync the
  `player-options`, `gameplay-settings-menu` and `video-settings-menu` specs.
- Then the launcher (profiles, DLC choice, mod overlay) can read the registry.
