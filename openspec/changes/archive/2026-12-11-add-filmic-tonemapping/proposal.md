# Proposal

## Why

With HDR on, Oblivion clips bright skies and lamps to flat white and its eye adaptation swings hard. A filmic curve keeps highlight detail and colour, which is most of what made ENB skies look good.

## What Changes

- `iTonemap:Display`: 0 = the game's original operator, 1 = ACES (Narkowicz fit), 2 = AgX (with its default look).
- Exposure bias and white point sliders in the overlay; the game's eye adaptation (adapted luminance) is reused.
- Applies only when HDR is on; Bloom mode and HDR off are unchanged.

Verify in game: with HDR on, stand on the Imperial City bridge at sunset and in the Market District at noon; switch the operator in the overlay. The sun's surroundings and bright clouds keep gradation instead of turning white; shadows keep detail; the original mode is identical to before the change.

## Capabilities

### New Capabilities

- `tonemapping`: how the HDR scene is mapped to the screen, selectable between the game's operator and filmic curves.

### Modified Capabilities

(none)

## Impact

- src/BSShader/HDRShader.cpp (final HDR combine pass), src/RHI (tonemap pass), Main.cpp settings, VideoMenu.cpp row.
