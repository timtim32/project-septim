# Proposal

## Why

Oblivion's ambient light is one flat colour per weather and time of day (exteriors) or per cell (interiors): a wall
facing the sky and the underside of a bridge get the same ambient. Together with the missing sun shadows this makes
scenes look flat, and once sun shadows exist, shadowed areas would show that flatness even more. The research
(docs/rendering-research/04-technique-research.md, L3) ranks directional ambient built from the game's own sky colours
as one of the best gains per millisecond: time of day and weather come for free, and the palette stays the weather's.

## What Changes

- Each frame, build a small irradiance representation (9-coefficient spherical harmonics) from the weather's sky
  upper, lower and horizon colours, the sun colour and direction, and the fog colour (FrameParams).
- The replacement lighting shaders use it for the ambient term: surfaces facing the sky get sky colour, downward
  faces get a ground-bounce colour, blended with the weather's flat ambient by a strength setting; the flat ambient
  remains the minimum so night and overcast keep their authored look.
- Ambient occlusion applies to this ambient term only on surfaces drawn by the replacement shaders (reprojected from
  the previous frame), instead of darkening the whole lit colour.
- Interiors keep the cell's ambient colour as the base, with only a mild up/down variation.
- Settings: strength (0 = original flat ambient), ground-bounce amount, and a debug view of the ambient term.

Verify in game: on Save 9 at noon, the upper walls of buildings are lit with the sky's blue and the undersides of eaves
and bridges are darker and warmer than before; at dusk and in rain the colours follow the weather; in Vilverin the
look is nearly unchanged; with strength 0 the image matches the original; the ambient term costs under 0.2 ms.

## Capabilities

### New Capabilities

- `sky-ambient`: ambient light that depends on surface direction and follows the weather's sky colours.

### Modified Capabilities

(none)

## Impact

- RHI: per-frame SH build (compute or CPU), a binding for replacement shaders, the AO-on-ambient path and a stencil or
  mask bit so the AO composite skips pixels that already applied it.
- Replacement SLS shaders (and later classes) use the SH ambient; Main.cpp settings and overlay.
- Depends on add-frame-params-and-depth-pyramid, add-replacement-shaders and improve-ambient-occlusion; tuned
  together with add-sun-shadows.
