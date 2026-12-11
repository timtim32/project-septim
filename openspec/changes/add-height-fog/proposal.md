# Proposal

## Why

Oblivion's fog is purely distance based, so valleys at dawn look the same as hilltops. Height fog gives morning mist over water and in low ground at almost no cost.

## What Changes

- Exponential height fog applied at the AO point from world depth, camera height and the view direction, before HDR (so it is lit like the scene).
- Colour from the weather's current fog colour; stronger at dawn and in rain/fog weathers, off in interiors.
- Density, height falloff and base height in the overlay; on/off row in the Video menu.

Verify in game: at dawn on the shore of Lake Rumare and on a hill above it: the lake and low ground sit in mist, the hilltop is clear; interiors are unchanged; turning it off restores the original image.

## Capabilities

### New Capabilities

- `height-fog`: fog that thickens toward the ground and in valleys, on top of the game's distance fog.

### Modified Capabilities

(none)

## Impact

- src/RHI (fog pass), Main::DrawWorld (camera position, view rotation, weather fog colour and time of day), Main.cpp settings, VideoMenu.cpp row.
