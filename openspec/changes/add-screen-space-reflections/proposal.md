# Proposal

## Why

Oblivion's water reflects a low-detail planar reflection: nearby docks, boats, NPCs and the city walls are missing or blurry in it. Screen-space reflections add what is on screen at full detail.

## What Changes

- A water mask for the frame (which pixels are water surface), from the water pass.
- SSR ray march against the world depth copy for water pixels (normal up, perturbed by the water's normal map where available), blended over the game's reflection with a Fresnel term and edge fade.
- `iSSR:Display` intensity (0 = off) and quality in the overlay.

Verify in game: at the Imperial City waterfront docks and on the Anvil harbour: the docks, ships and walls reflect sharply near the camera; reflections fade out where the reflected point is off screen instead of cutting off.

## Capabilities

### New Capabilities

- `screen-space-reflections`: reflections of on-screen geometry in water surfaces.

### Modified Capabilities

(none)

## Impact

- src/RHI (SSR passes), the water pass (mask), Main::DrawWorld.
- Depends on add-depth-of-field for the shared world depth copy.
