# Proposal

## Why

Oblivion's fog is linear in distance only, so valleys at dawn look the same as hilltops. Height fog gives morning mist
over water and in low ground at almost no cost (under 0.3 ms estimated). The research
(docs/rendering-research/04-technique-research.md, A1) adds one condition: the weather's fog is authored art direction,
so the height fog must take its colour and its reach from the weather and must not move the game's fog wall.

## What Changes

- Exponential height fog computed at the AO point from the depth pyramid and FrameParams (camera position, view
  direction, weather fog colour, fog near/far, game hour), before HDR so it is lit like the scene.
- Palette lock: the fog colour is the weather's current fog colour; the density is derived from the weather's fog-far
  distance, so the height fog never reaches beyond where the game's own fog is already complete.
- Only the height-dependent part is added on top of the engine's distance fog, so fog is not applied twice.
- Stronger at dawn and in rain or fog weathers, off in interiors.
- Density, height falloff and base height (relative to the water level) in the overlay; on/off row in the Video menu.

Verify in game: at dawn on the shore of Lake Rumare and on a hill above it: the lake and low ground sit in mist, the
hilltop is clear; the horizon and distant fog wall look the same as without the change; interiors are unchanged;
turning it off restores the original image.

## Capabilities

### New Capabilities

- `height-fog`: fog that thickens toward the ground and in valleys, on top of the game's distance fog.

### Modified Capabilities

(none)

## Impact

- src/RHI (fog pass), Main.cpp settings, VideoMenu.cpp row.
- Depends on add-frame-params-and-depth-pyramid; measured with add-benchmark-suite. Later, the replacement shaders
  can evaluate it per vertex or pixel instead of as a pass.
