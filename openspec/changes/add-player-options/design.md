# Design

## Context

See proposal.md (Why). The state this design builds on:
- **Settings.** Features are ini settings (`SettingT<INISettingCollection>`): [Display] for graphics, [GameFeel] for
  the combat and movement pack after the merge. They are read directly as `x.uValue.i` all over the renderer and
  game code. F10 rows hold a pointer to that same int (`overlay::AddInt(..., &x.uValue.i, ...)`). `vibctl set` and the
  console write the setting too. The ini is written by `INISettingCollection::WriteSettings`
  (src/TESShared/Settings/XINISetting.cpp).
- **Code defaults are mixed.** Most [Display] effects are 0 in code and are turned on by the Video menu presets
  (`.Preset(low, medium, high, ultra)` per row). The replacement shaders, sky ambient and DOF are on in code. The
  [GameFeel] values are on in code (iGFEnabled 1, iGFHREnabled 1, iGFSweep 1).
- **The feel pack.** It has one master gate, `GameFeel::On()` = iGFEnabled. Hit reactions and weapon sweep have their
  own. There are no per-group switches for melee, magic, movement or camera.
- **Presets.** The Switch already has a preset applied when Oblivion.ini is created, versioned by
  Switch:iPresetVersion (src/Port/Switch/SwitchIni.cpp, toolchain/switch/preset.txt). Desktops have none.
- **Menus.** The Video menu is hosted by VideoMenu on SettingsPage. The Options menu is the retail OptionsMenu with
  options_menu.xml, which UI mods (DarNified UI) replace.
- **Order.** redesign-settings-menu lands first, so new rows and the Game Feel page use its layout.

## Goals / Non-Goals

**Goals:**
- One registry, which the menus, the master switch, the first-start preset, the self-check and later the launcher all
  read.
- The master switch without touching every read site of every setting.
- The vanilla state is provably the original: an image A/B and the combat timing baseline.

**Non-Goals:**
- Changing F10 or removing any fine value from it.
- Per-save options. The options are global, as the ini is.
- The launcher. It reads the registry later.

## Decisions

### 1. A static registry of features over existing settings
A table (src/Oblivion/Misc/PlayerOptions.cpp) lists each feature. Each entry holds:
- an id;
- a group (graphics or gameplay) and a label;
- its switch setting, with its vanilla value (the off value);
- an optional strength setting, with its vanilla value;
- the list of *member settings* that the master switch forces, each with its vanilla value. A feature's fine values
  are members too, so the switch is complete even if a read site skips the feature's own gate.

Inventory (built in task 1.1 from the fork's diff against upstream and the merged branch):
- **Graphics:** AO, contact shadows, height fog, volumetric lighting, sun shafts, SSR, the replacement shader families
  (SLS, land, water, parallax, skin, vegetation), water style, sun shadows, point-light shadows, two-sided shadows,
  sky ambient, post AA, sharpening, color grading/LUT, lens effects (vignette, grain, CA), DOF, tonemapping, the bloom
  style.
- **Gameplay:** melee feel, hit reactions, weapon sweep, magic feel, movement feel, camera punch.
- **Not registered:** debug views (`*Debug`, iProbeView, iDepthPyramid*), logs, harness keys and bAlwaysActive. They
  are no gameplay or look change, or they are already off by default.

Why member lists and not only the switch: several effects read their fine values without checking the switch
first. Forcing every member to vanilla gives the original image without relying on that.

Alternative considered: a flag per read site (`PlayerOptions::Effective(x)`). It is exact, but means hundreds of
edits across the renderer and game code, and every new read site is a chance to forget it.

### 2. The master switch swaps live values and reconciles every frame
`General:bOriginalOblivion` is the switch. The registry keeps a *stored* copy of every member value:
- **On:** each member's live value is copied to its stored copy, and the live value is set to vanilla.
- **Off:** the stored copies are written back to the live values.
- **While on**, a per-frame reconcile runs (about 150 int compares). Any member whose live value is not vanilla was
  written by F10, vibctl or the console. The reconcile moves that value into the stored copy and puts vanilla back.
  This is what makes "an F10 change while on takes effect after off" work, without F10 knowing about the switch.
- **Saving the ini:** WriteSettings, called while the switch is on, temporarily writes the stored copies into the
  live members, writes the file, and restores vanilla. So the player's values are what lands on disk.
- **At load,** with the switch stored as on, the read values are the player's. The switch is applied after the ini
  load, exactly like turning it on.

F10 rows of members get an overlay dependency (`overlay::SetDependency`, the existing "(needs HDR)" mechanism) that
reads "(Original Oblivion on)". The rows stay editable.

Alternative considered: writing vanilla into the ini and remembering the player's values elsewhere. That gives two
sources of truth, and an ini edited by hand while the switch is on would be lost.

### 3. On by default: code defaults become the High-tier values
Every registered setting's code default becomes its High-preset value. The `.Default()` of its Video row and its
preset column agree with it. A new ini, or a missing key, then gives every feature on. The presets' High column is
the single source: a check asserts code default == High column for every graphics member.
- Gameplay defaults are already the tuned values. The new group switches default to 1 and the strengths to 100.
- The presets that leave grading and lens effects off today (Preset 0,0,0,0) get non-zero Medium/High/Ultra values
  chosen with the user's known-good settings. They are recorded in toolchain/tools/bench/settings/known-good.ini.
- Decided with the user (2026-12-17): the High column follows known-good. SSR is on at High (100), Bloom Style is
  Soft, Color Grading is on, and Vignette and Film Grain are at 25 (the step nearest the known-good 17 and 19).
  Tonemapping, Chromatic Aberration and Sun Shafts stay off at High (the original curve, the user's 0, and Volumetric
  in place of the shafts). Their features carry a "default off" mark, so the self-check accepts them.
- Also decided: the Video menu's existing child rows stay. Only rows this change adds get at most one strength child.

### 4. First-start preset: a desktop version of the Switch mechanism
`Display:iPresetTier` (0 = not chosen yet) and `Display:iPresetVersion` sit next to the existing Switch keys. At start,
after the ini load:
- if the tier is 0, the hardware class is detected and that preset is applied once;
- a newer preset version replaces only the values still as the old preset wrote them, as SwitchIni does.

Hardware class:
- **Switch:** the existing Switch preset, extended with the registered features at Medium-like values.
- **Steam Deck:** the `SteamDeck=1` environment variable, or a GPU name of AMD Custom GPU 0405/0932. Gets Medium.
- **Integrated GPU** (VkPhysicalDeviceType INTEGRATED, not Apple): Medium.
- **Discrete GPU or Apple silicon:** High.

Ultra is never chosen. The Low preset is never chosen either (it turns Enhanced Lighting off). The Video menu's
Defaults use the tier's values (spec: Defaults).

### 5. Gameplay groups and strength
New [GameFeel] keys:
- per group: iGFMelee, iGFMagic, iGFMovement, iGFCamera (0/1);
- strengths: iGFMeleeStrength, iGFHRStrength, iGFMagicStrength, iGFMovementStrength, iGFCameraStrength (0-150, in
  steps of 10).

iGFEnabled stays as the pack's gate for F10 A/B, and is a member of every gameplay group.

Every read of a tuned value goes through one helper per value kind. For a tuned value v with vanilla value b and
strength s:
- a percentage or factor gives `b + (v - b) * s`, for example a wind-up of 137% at 50% gives 118.5%;
- a duration whose vanilla is 0 gives `v * s`;
- a value whose vanilla is a game setting (blend 100 ms, knockback 1000 ms) uses that setting's value as b.

The group switch off is s = 0 plus the group's own vanilla code path where one exists, for example the weapon sweep
off means the vanilla cone. The helpers live in GameFeel.cpp. HitReaction.cpp and WeaponSweep.cpp use them.

### 6. The Game Feel page reuses the VideoMenu host with a second page config
The Game Feel page is a SettingsPage with its own row table and a single tab, hosted by the same Menu class as the
Video menu: `VideoMenu::Create(Page::GameFeel)`. It uses the generated XML from video_menu.xml's route and needs no
new menu type or Interface id.
- The **Options button** is added at menu creation by cloning the Video button's tile ("Game Feel", id after the
  retail ids) and moving the buttons below it by one pitch.
- With a modded options_menu.xml whose shape is not the retail one, the clone is placed after the last button. If no
  Video button is found, the Game Feel page is reachable from a "Game Feel" footer link on the Video menu instead.
- As built: the button is added to the file's text before it is read (OptionsMenu.cpp `WithGameFeelButton`), not by
  cloning tiles: a copy of the Video button's rect right under it (id 10), the buttons below one place down, the pad's
  up/down chain through it, the visible count and the background one button taller. The retail menu and DarNified UI's
  (same shape) both take it. A file without an `options_video_button` rect loads as it is, without the button; the
  Video-menu footer link was dropped, since such a menu has no way to the Video menu either.

Alternative considered: a new Menu class and an Interface id. That means more retail plumbing (menu ids, GamepadUI
layout lists, harness `ui open` routes) for no visible gain.

### 7. The Original Oblivion row
A fixed row above the preset row, drawn by SettingsPage like the preset row (`Config::pMasterLabel`). It is shown on
both pages and on every tab. Its rule greys the registered rows and the preset row with "Original Oblivion is on".

### 8. Checking
- **Self-check at the first open of a page.** It asserts:
  - every feature has vanilla values for its switch and members;
  - code default == High column for every graphics member;
  - every graphics feature has a Video row;
  - every gameplay group has its rows.

  It logs `player options: N features ok` or the first failure.
- **One vibctl run** (toolchain/tools/checks/add-player-options.chk), from Save 9 at City Isle:
  - `freeze world`, then `ab` with every member forced to vanilla (a settings file generated from the registry)
    against `General:bOriginalOblivion 1`, expecting no difference in the final buffer;
  - set DOF off and camera shake 50, switch on, `get` shows the stored values unchanged, switch off, both are back;
  - an F10-style `set` while on is stored and applied after off;
  - Arena with the restrained opponent: `events --type combat` press-to-hit with the switch on matches the vanilla
    baseline, and Melee Feel at 50% gives the expected halfway timing;
  - a restart with the switch on keeps it on, and the ini on disk holds the player's values.
- toolchain/tools/bench/settings/off.ini becomes a one-line `General:bOriginalOblivion=1`. bench.py baselines use it.

## Risks / Trade-offs

- [A member is missed, so the switch on is not fully vanilla] → The image A/B against the registry-generated
  all-vanilla file only proves the registry is consistent with itself. To catch a missing member, the check also
  compares the switch on against a run with an **upstream-like ini** (every fork key absent and the code defaults of
  upstream, written by a helper from the upstream diff), at the same frozen spot.
- [A per-frame reconcile fights a setting that a feature changes itself at run time] → Members are only player
  settings, never state the engine writes. The self-check asserts no member is written by the engine during a 10 s
  idle run with the switch off.
- [New code defaults change existing check files and bench numbers] → Check files and bench scenes set what they rely
  on explicitly, and the bench baseline uses off.ini (the switch). Task 1.5 updates them before the defaults change.
- [Hardware detection is wrong on an unknown device] → It only chooses the first preset. The player can change it,
  and the tier is logged at start.
- [Modded options menus] → The fallback route is through the Video menu (decision 6). It is checked with the DarNified
  UI test setup from the mod test memory, if it is at hand.
- [Strength scaling changes the tuned feel at 100%] → At s = 1 the helpers return v exactly. The check compares the
  combat events at 100% with the values from before the change.

## Migration Plan

- Existing inis keep their values. A key that is present wins over the new code default, so a player's off stays off.
- The first-start preset only runs where Display:iPresetTier is absent. For existing inis it is written as "chosen"
  (the current preset) at the first start after the update, so no values change.
- Rollback: revert the change. Inis keep working, and the extra keys are ignored by an older build.

## Open Questions

- The exact Medium values of grading and lens effects for handhelds. They are tuned in the check run and recorded in
  known-good.ini, without changing the approach.
