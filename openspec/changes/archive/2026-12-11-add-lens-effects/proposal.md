# Proposal

## Why

Small cinematic touches that many ENB presets used; cheap to add once the post stage exists.

## What Changes

- Vignette (strength, radius), film grain (strength, animated), chromatic aberration (strength); all off by default.
- Settings in the overlay only (no Video menu rows).

Verify in game: anywhere outdoors: raise each effect in the overlay; the corners darken, grain moves every frame, colour fringes appear toward the screen edges; the HUD is untouched.

## Capabilities

### New Capabilities

- `lens-effects`: optional camera-lens style effects at the end of the post stage.

### Modified Capabilities

(none)

## Impact

- src/RHI post stage (one combined pass), Main.cpp settings.
- Depends on add-post-antialiasing for the post stage.
