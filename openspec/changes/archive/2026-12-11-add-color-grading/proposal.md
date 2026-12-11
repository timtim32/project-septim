# Proposal

## Why

Oblivion's palette is washed out and slightly green. ENB presets were mostly color grading; with the source we can offer it natively, plus LUTs so a look can be authored in any photo editor.

## What Changes

- Grading pass in the post stage (after AA): contrast, saturation, vibrance, temperature, tint, and a lift/gamma/gain trio.
- Optional 3D LUT from a PNG strip (`sColorLUT:Display`, path under Data/, 1024x32 or 4096x64) with a blend amount.
- All controls in the overlay; a single "Color Grading" on/off row in the Video menu.

Verify in game: stand outside the Imperial City at noon and in the Ayleid ruins of Vilverin. With defaults the image is unchanged; raising saturation and vibrance warms the grass without clipping skin tones; an identity LUT changes nothing; a graded LUT exported from an editor matches its preview.

## Capabilities

### New Capabilities

- `color-grading`: player-tunable color adjustments and LUT-based looks for the final image.

### Modified Capabilities

(none)

## Impact

- src/RHI post stage (grading shader, LUT texture), Main.cpp settings, VideoMenu.cpp row, README (LUT format).
- Depends on add-post-antialiasing for the post stage.
