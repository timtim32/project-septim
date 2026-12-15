# Proposal

## Why

A missing shadow cannot be explained today. The Market District's outer wall casts no shadow, and nothing says
whether the wall is in the cascade caster set at all, or why not. Possible reasons:
- it hangs under an excluded root (LOD/VWD, sky, water, grass, first person);
- the engine culled it against the cascade frustum;
- it is outside the cascade bounds or `fBack`;
- it was alpha-tested and dropped;
- it sits in a cascade that is redrawn only one frame in four.

The log has caster counts per cascade and `iSunShadowDebug=2` shows a small depth-map inset that is hard to match to
the world. The point-light shadows have the same gap per light slot. The answer should come as data per reference.

## What Changes

- **`vibctl casters REF|pick|crosshair`** answers per sun cascade (0/1/2) and per shadowed point-light slot whether
  the reference was drawn into that shadow map this frame. If it was not, it gives the first reason:
  - an excluded root, and which one;
  - culled by the shadow frustum;
  - outside the bounds or `fBack`;
  - alpha-tested and dropped;
  - cascade not redrawn this frame, with the frame it was last drawn;
  - light out of range, or the slot not assigned.
- **`vibctl casters --dump FILE`** writes every caster reference per cascade and per light slot for the current frame.
- **`vibctl refs near R | crosshair | pick X Y`** is a scene query: form ID, base object, model path, cell, bounds,
  distance, LOD/VWD flag and parent root, for references around the player or under a pixel. `pick` comes from
  add-render-probes.
- The same reasons appear in the F10 light/shadow section for the reference under the crosshair.

Goal and check in game:
- Market District, at the user's mark for the outer wall and their hour. `casters crosshair` on the wall says for each
  cascade whether it is drawn, and if not why. That settles the open question whether the wall is LOD/VWD and excluded
  or culled.
- City Isle at 13:00: a tree whose shadow is visible reports "drawn" in the cascade covering it. The sky and the water
  report "excluded root".
- Interior with a shadowed torch (Vilverin): a wall next to the torch reports "drawn" in that light's slot; an object
  beyond its radius reports "light out of range".

## Capabilities

### New Capabilities
- `shadow-caster-inspector`: the per-reference caster answers with reasons, for the sun cascades and the point-light
  slots; the caster dump; the scene reference query.

### Modified Capabilities
None.

## Impact

- The sun cascade caster collection and the point-light shadow caster collection (`src/Oblivion/Misc/Main.cpp`,
  `src/RHI/Vulkan/VkPointShadows.cpp` and the cascade code): they record, in a debug-only table, which references were
  considered and the reason each was rejected.
- Scene graph walk for `refs`: the reference, base form and model from NiNode/TESObjectREFR.
- `vibctl`: the casters and refs commands, and `expect` on their fields in check files.
- Depends on add-live-control-channel. `pick` and crosshair-by-pixel use add-render-probes.
