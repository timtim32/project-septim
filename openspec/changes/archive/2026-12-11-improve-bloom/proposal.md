# Proposal

## Why

The game's HDR bloom is a few box blurs of a bright pass: narrow and blotchy, and it smears over the whole image in bright scenes. A downsample/upsample chain gives a wide, smooth, energy-conserving glow.

## What Changes

- Replace the blur stages of the HDR chain with a mip-chain bloom (13-tap downsample, tent upsample), keeping the game's bright pass and combine.
- `iBloom:Display` mode (0 game bloom, 1 new bloom), intensity, threshold and radius in the overlay.

Verify in game: at night in the Imperial City with torches and at noon on a bright beach near Anvil: torches get a wide soft halo, the daytime scene does not turn milky; mode 0 matches the original.

## Capabilities

### New Capabilities

- `bloom`: the glow around bright light sources, its shape, threshold and strength.

### Modified Capabilities

(none)

## Impact

- src/BSShader/HDRShader.cpp (blur stages), src/RHI (bloom chain), Main.cpp settings.
- Coordinate with add-filmic-tonemapping, which replaces the final combine of the same chain.
