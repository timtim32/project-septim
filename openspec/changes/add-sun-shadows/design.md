# Design

## Context

See proposal.md and docs/rendering-research/04-technique-research.md (S1). The engine already selects shadow casters
and renders frustum depth maps for actors (UpdateDynamicShadows / RenderFrustumDepthMap) and an orthographic canopy
mask; receivers get an extra projection pass per caster today. The sun is an NiDirectionalLight whose elevation never
goes below the horizon.

## Goals / Non-Goals

**Goals:** stable, cached cascaded sun shadows in exteriors, shadowing only the sun term, within about 2–3 ms on High.
**Non-Goals:** point-light shadows (a later interior-shadows change); terrain heightmap shadows beyond the last cascade
(later); volumetric shadows (froxel fog, later); virtual or ray-traced shadow maps (unavailable or unfit, research
section 4.2).

## Decisions

- **Cascades rendered by the engine**, not replayed by the backend: an ortho NiCamera per cascade, the engine's culler,
  and a depth-only pass list (no lighting, no fog passes; alpha test only for alpha-tested materials).
- **Stable fit**: bounding-sphere cascades with texel snapping; split distances log/uniform blend; quality presets
  2×1024² (medium), 3×2048² (high), 4×2048² with PCSS in cascade 0 (ultra).
- **Caching**: cascades 0–1 every frame, the others every N frames or when the quantised sun direction changes or the
  camera leaves the cached region.
- **Sun steps**: the direction is quantised (about every few game minutes) and cross-faded over a short time, so
  shadows do not crawl continuously.
- **Depth format** D16 or D32 in a 2D array, stored and sampled with a comparison sampler; cleared with CLEAR, stored
  only because receivers read it later.
- **Receivers**: the replacement shaders multiply only the sun's diffuse and specular contribution; ambient and point
  lights are unshadowed, so shadowed areas keep the weather's ambient colour.
- **Interaction with existing shadows**: in exteriors with sun shadows on, actor shadow passes and the canopy mask are
  disabled (actors cast into the cascades); interiors keep the original actor shadows.
- **Fallback if add-replacement-shaders is a no-go**: a screen-space shadow mask from the cascades, multiplied into the
  lit colour with the sun's share estimated from the weather's sun and ambient colours. Ambient gets darkened too,
  so the strength is lower; this is recorded as the degraded path.

## Risks / Trade-offs

- [Alpha-tested foliage in the shadow pass is expensive on TBDR] -> lower-detail tree casters, no grass, cached far cascades.
- [Engine CPU cost of extra culling] -> measured per cascade in the benchmark suite; caching keeps most cascades idle.
- [Shadow acne and peter-panning] -> slope-scaled bias per cascade, tuned on the benchmark scenes.
- [Shadows too dark against the flat ambient] -> tuned together with add-sky-ambient; ambient stays the floor.
