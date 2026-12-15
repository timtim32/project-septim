# Proposal

## Why

Render checks need a still scene, and today `vibctl` can only move the camera. In run 20261215-130708-hair-sun the
agent checked NPC hair in sun shadow at the Market District, and the NPC kept walking away. There was no way to put
her back on the spot or hold her still:
- `vibctl console` runs every call with no reference, so `prid 0001C4BC` does not carry over to the next call and
  `moveto player` fails with "requires a reference";
- `0001C4BC.moveto player` does not compile either.

The mark that should have set up the scene also failed. `vibctl start --mark ICMarketDistrict-130024` from a City Isle
save stalled on the load screen: `player.positionworld` into the ICMarketDistrict worldspace drew 16 draws per frame
for over 60 s. `console "coc ICMarketDistrict01"` worked.

The user asked for "more tools so you can move objects and NPCs and optionally freeze them in place". With these tools
a check can set up a scene, keep it still and read it as numbers, for example `vibctl pick` (add-render-probes) on the
hair of an NPC that stays put.

## What Changes

- **`vibctl move REF TARGET`** puts a reference somewhere in the loaded world. The target is one of:
  - `x y z [heading]`;
  - `--to player`;
  - `--to mark NAME`: a mark's position and heading;
  - `--to crosshair`: the ground under the camera's crosshair.

  REF is a form ID in hex, `player` or `crosshair`. The reply gives the reference's new position.
- **`vibctl freeze REF` / `vibctl unfreeze REF|all`** turn a single actor's processing off and on. This is the same
  switch `tai` flips for one actor: AI, movement and animation stop, and the actor holds its current pose. The game
  keeps a list of what vibctl froze:
  - `unfreeze all` and quitting release them;
  - a save writes them unfrozen, so a frozen NPC never ends up in a save.
- **`vibctl ref REF`** reports a reference's position, angle, cell, base object, frozen and processing state, and the
  world position of its head bone. The head bone moves with animation, so two `ref` calls a second apart show in
  numbers whether the actor is still.
- **`vibctl refs [--radius R] [--all]`** lists the actors near the camera (with `--all`, every reference) with their
  form ID, name, base object and distance, so a form ID need not be found by hand.
- **`crosshair` as REF**: `move`, `freeze`, `unfreeze`, `ref` and `focus` accept the reference under the crosshair,
  which is the object the HUD names.
- **`vibctl console --ref REF "COMMAND"`** runs the command on that reference. A call without `--ref` uses the
  console's selected reference, as the game's own console does, so `prid` carries over from one call to the next.
  The harness timeline (`sHarnessConsole`) keeps running its commands with no reference.
- **Marks in another worldspace load reliably.** For a world mark in a worldspace the player is not in, `mark` (and
  `start --mark`) goes there with `cow <world> <cell x> <cell y>`, the path `coc` takes, then places the player as
  today.

Goal and check in game (one short run each, Save 9, 60 fps cap, sound off):
- City Isle: `refs` lists a nearby NPC. `move` puts it at the player, then `ref` reports the player's position. After
  `freeze`, two `ref` calls 2 s apart give the same position and head-bone position (within 0.5 units). After
  `unfreeze`, the NPC walks off again.
- Market District, from a City Isle save: `vibctl start --mark ICMarketDistrict-130024` arrives (`state` shows
  worldspace ICMarketDistrict and the mark's position) within 30 s. In that run `move <NPC> --to mark
  ICMarketDistrict-130024`, `freeze`, `focus --angle 45` and two `pick`s on her hair a few seconds apart name the same
  reference at the same pixel.
- `console "prid <NPC>"` then `console "getpos x"` prints the NPC's x, and `console --ref <NPC> "getpos x"` prints
  the same value.

## Capabilities

### New Capabilities
- `world-control`: moving references and the player, freezing and releasing single actors, querying and listing
  references, and the `crosshair` reference.

### Modified Capabilities
- `live-control`: console commands on a chosen reference (`--ref`, and the selected reference carrying over), and
  marks in another worldspace loading through `cow`. These are added as new requirements, because the console and
  mark requirements are still in the unarchived add-live-control-channel change.

## Impact

- `src/DevTools/Commands.cpp`: new `move`, `freeze`, `unfreeze`, `ref` and `refs` commands; `console` takes `ref`;
  `mark` uses `cow` for another worldspace; `focus` accepts `crosshair`. The frozen list is released at quit.
- `src/FpsUnlock.cpp`: `RunCommand` gets an optional reference that is passed to `Script::CompileAndRun`. Harness
  callers keep passing none.
- `src/TESShared/TESSaveLoadGame.cpp` (`SaveGame`): a development-build hook that releases frozen actors while the save
  is written and freezes them again afterwards.
- `toolchain/tools/vibctl/vibctl.py`: argument parsing and compact output for the new commands and `console --ref`.
- README "Live control": the new commands.
- Relation to add-frozen-ab-compare: that change keeps the global `vibctl freeze on|off` (time, weather, wind, shader
  time and all AI). `on` and `off` are reserved words for it, so they cannot be confused with a REF. Its AI part can
  reuse this change's frozen list.
- Depends on add-live-control-channel. `pick` in the Market District check needs add-render-probes; without it, that
  step uses `ref` only.
