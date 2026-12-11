# Proposal

## Why

Oblivion's textures are low resolution and post AA softens the image further. Contrast-adaptive sharpening restores texture detail without the halos of a plain unsharp mask.

## What Changes

- AMD FidelityFX CAS (MIT) as a pass in the post stage, after color grading and before lens effects.
- `iSharpen:Display` strength 0-100 (0 = off), in the overlay and as a Video menu row.

Verify in game: stand in the Imperial City Market District looking at the stone walls and shop signs; step sharpening 0, 50, 100. Texture detail increases; edges show no bright or dark halos; the HUD is unchanged.

## Capabilities

### New Capabilities

- `image-sharpening`: adaptive sharpening of the final world image.

### Modified Capabilities

(none)

## Impact

- src/RHI post stage (new pass and shader), Main.cpp setting, VideoMenu.cpp row.
- Depends on add-post-antialiasing for the post stage.
