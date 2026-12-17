# Proposal

## Why

There will be one viblivion release, and it carries everything this project added: the graphics work (effects,
shadows, replacement shaders, water) and, after the merge of `claude/procedural-hit-reactions` into main, the combat
and movement feel and the procedural hit reactions. A player who wants the original game must be able to get it.

Today almost every feature has its own switch. They do not add up to a way to play vanilla, for three reasons:
- **Defaults are mixed.** Most effects are 0 (off) in code and are only turned on by a Video menu preset. The
  replacement shaders, sky ambient and depth of field are on in code.
- **Gameplay settings are not in any menu.** Combat feel, hit reactions and weapon sweep only show in the F10 overlay.
- **There is no single "original" state.** toolchain/tools/bench/settings/off.ini tries to be one but misses shaders,
  shadows, fog, volumetrics and sky ambient.

The user decided on 2026-12-17: every feature is on by default, the player can switch each one off, one switch turns
everything to vanilla, and turning that switch off again brings back the player's own choices.

## What Changes

- **Feature registry.** Every player-facing feature this project added declares itself once: its group (graphics or
  gameplay), its on/off switch, its strength or quality setting, its vanilla value and its default. The menus, the
  master switch and the checks all read from the registry. A check fails when a feature has no vanilla value.
- **Master switch "Original Oblivion".** One setting that overrides every registered feature to its vanilla value
  while it is on. It does not change the player's stored values. Turning it off brings back exactly what the player
  had, for example depth of field off and camera shake 50%.
- **On by default, quality by hardware.** Every feature is on by default. At the first start, without a stored
  choice, a quality preset is chosen for the hardware: High on a desktop GPU, a lighter level on handhelds (Switch,
  Steam Deck; building on toolchain/tools/presets/handheld.txt). "On" means the feature is on, not that it runs at its
  heaviest level.
- **Game Feel page.** A new Game Feel button in the Options menu (user's choice, 2026-12-17) opens a settings page built
  on SettingsPage, with the layout from redesign-settings-menu. Per group it has an on/off row and one strength row:
  melee feel, hit reactions, weapon sweep (on/off only), magic feel, movement feel and camera punch. A strength scales
  how far the group's values lie from vanilla. 100% is the tuned default.
- **Video menu.** Every graphics feature has an on/off or quality row and at most one strength row. The quality
  presets stay Low, Medium, High and Ultra. No separate "Original" preset is added: the master switch covers it.
- **The master switch's place.** Original Oblivion is the top row of both the Video menu and the Game Feel page. It is
  the same setting on both (user's choice, 2026-12-17).
- **Unchanged:**
  - The F10 overlay keeps every fine-tuning value, for players who want to tweak.
  - Bug fixes and the port's base (64-bit, the loading-screen, menu-resize, shadow-leak and crash fixes) are always on
    and are not affected by the master switch.
  - Fixes that change what the player sees, such as two-sided shadow casters (bShadowTwoSided), count as graphics
    features and follow the master switch.

Visual goal and how to verify it in game: at City Isle (Save 9) and in the Arena, turn on Original Oblivion. Compare
against the original renderer with `vibctl ab` (all features at their vanilla values against the master switch on,
expecting no difference). Melee swing timing (`vibctl events --type combat`) must match the vanilla baseline from
docs/combat-feel-research.md. Turn the switch off again and check, with `vibctl get`, that every value the player had
changed is back.

## Capabilities

### New Capabilities
- `player-options`: the feature registry, the master switch and its override behaviour, on-by-default values, the
  first-start quality preset by hardware, and the rule that bug fixes are always on.
- `gameplay-settings-menu`: the Game Feel page, with its groups, on/off and strength rows, and how a strength scales
  the group's values.

### Modified Capabilities
- `video-settings-menu`:
  - the Original Oblivion row, and rows greyed with a reason while it is on;
  - a row for every graphics feature;
  - Defaults resets to the first-start preset's values, so every feature is on.

The combat-feel and movement-feel specs live in the open add-combat-feel change and are not main specs yet. The
group switches and strengths are therefore specified in `gameplay-settings-menu`, not as deltas on those specs.

## Impact

- Depends on:
  - the merge of `claude/procedural-hit-reactions` into main (it carries the combat-feel commit c635eb7 and the open
    add-combat-feel change);
  - redesign-settings-menu, for the layout of the Gameplay page.
- Code:
  - a registry next to the ini settings;
  - the code defaults of the [Display] and [GameFeel] settings;
  - src/Oblivion/Interface/Menus/VideoMenu.cpp (presets, first start, greyed rows);
  - a new Game Feel page host and its button in the Options menu;
  - src/Oblivion/Misc/GameFeel.cpp and HitReaction.cpp (strength scaling, master switch).
- toolchain/tools/bench/settings/off.ini is replaced by the master switch (`Display:bOriginal`-style setting; the
  name is decided in design).
- Existing check files and bench runs that rely on code defaults being off must set their settings explicitly.
- The later launcher can read the same registry to show the switches before the game starts.
