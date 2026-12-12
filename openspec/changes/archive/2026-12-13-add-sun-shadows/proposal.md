# Proposal

## Why

Oblivion has no sun shadows on terrain, buildings or trees: only up to a few actors get a small shadow map, and trees
stamp a blurry canopy mask on the ground (docs/rendering-research/02-renderer-assessment.md, section 2.4). This is the
largest single reason the game looks flat, and the research ranks it as the biggest visual upgrade. Because the
engine source is ours and it already renders depth maps from light cameras for actor shadows, real cascaded sun
shadows are engine work, not a hack.

## What Changes

- The engine renders 2–4 sun shadow cascades per frame from orthographic light cameras, using its own culling and a
  depth-only path: stable fitting with texel snapping, far cascades cached and only redrawn on a sun step or camera
  move, the sun direction quantised into small steps with a short cross-fade.
- Casters: terrain, statics and architecture, trees (lower-detail where available), actors; grass does not cast
  (contact shadows cover it).
- Receivers sample the cascades in the replacement lighting shaders (add-replacement-shaders) with PCF, and soft
  PCSS-style filtering in the nearest cascade at the highest quality. Only the sun term is shadowed; ambient is not.
- In exteriors with sun shadows on, the per-actor shadow passes and the canopy mask are turned off so nothing is
  shadowed twice; interiors are unchanged.
- Settings: quality (0 = off, then presets for cascade count and resolution), shadow distance, softness, and a
  cascade debug view.

Verify in game: on Save 9 at 16:00 and in the Imperial City Market District at noon, buildings, walls and trees cast
shadows that move with the sun, NPCs cast one shadow each, no shimmer when walking; with quality 0 the image is the
original; the benchmark suite shows the High preset's shadow cost within its budget (about 2–3 ms at native).

## Capabilities

### New Capabilities

- `sun-shadows`: shadows cast by the sun from terrain, buildings, trees and actors in exterior cells.

### Modified Capabilities

- `contact-shadows`: on surfaces drawn by the replacement shaders, contact shadows reduce only the sunlight and do not
  darken cascade shadows further (moved here from add-contact-shadows, which had no cascades to combine with).

## Impact

- Engine: ShadowSceneNode / ShadowSceneLight area (cascade cameras, caster selection, depth-only rendering),
  Main::DrawWorld_UpdateOffscreenBuffers, Renderer settings, canopy and actor shadow toggles.
- RHI: cascade depth array, comparison sampler and bindless binding for replacement shaders, timing columns.
- Replacement SLS shaders (and later terrain, SpeedTree and LOD replacements) sample the cascades.
- Depends on add-frame-params-and-depth-pyramid and add-replacement-shaders; measured with add-benchmark-suite.
