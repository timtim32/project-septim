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

## Spike results (task 1.1)

City Isle (benchmark scene B1, Save 9, 15:00, quality high: 3 × 2048², shadow distance 8000). One run per
configuration, run `ss-ab2` against `ss-ab0` (sun shadows off), 2026-12-12.

| cascade | covers to | radius | texel | casters | engine CPU |
|---|---|---|---|---|---|
| 0 | 609 | 832 | 0.81 | 135–216 | 0.14–0.17 ms |
| 1 | 1757 | 2368 | 2.31 | 459–533 | 0.29–0.35 ms |
| 2 | 8000 | 10624 | 10.38 | 2187–3584 | 1.62–2.34 ms |

- Casters and CPU time are measured: the accumulator's object count and the wall time of each cascade's cull,
  accumulate and submit on the engine thread, logged every 600 frames (three samples per cascade in the run). Distances
  are world units.
- Draws went from 1219 to 4714 per frame on average (measured). GPU frame time went from 7.64 ms to 7.92 ms, and the
  "other" bucket, which holds the cascade passes, went from 2.27 ms to 2.81 ms (measured, one run, frames 200 onwards;
  basic check, measure-render-costs measures properly).
- The far cascade dominates: about 80% of the casters and of the CPU time (measured). Caching it (task 2.2) is the
  main lever. Its 10-unit texels are coarse, so only large shapes cast there.
- Image: posts and planks on the pier receive soft post shadows with no visible acne at 1.5 texels of normal offset
  and one texel of depth bias (inspected in the A/B screenshots).
- Not covered yet: terrain does not receive (the terrain shaders SLS2048/2049/2066–2068 are not replaced), and
  SpeedTree trees and grass do not cast (their shader property has no depth pass list). Both are follow-ups after this
  change; the receivers are the surfaces lit by the replacement shaders.
- Implementation differs from the decisions above in one respect: each cascade is an engine rendered texture (R32F
  colour, which the depth shaders write and the debug view shows) with its own depth buffer, and the receivers sample
  that depth buffer with a comparison sampler. The engine's depth-only shaders divide view depth by a radius that does
  not follow object scale, so their colour output is not a reliable depth; the hardware depth of an orthographic
  projection is linear. The cascades are separate images rather than a 2D array and use push-descriptor sampler slots
  s8–s11 (comparison) and s12–s15 (plain) of the pixel stage, which the SLS shaders do not use.
- Casters are filtered to what the world view draws. The distant land and reference LOD (`LODRoot`) is left out: it
  lies below or around the loaded terrain and stamped wavy shadows with no visible caster on the City Isle pier. The
  third person body is left out in first person, as in the original actor shadows. Fading stays off in the cascade
  pass, but fade nodes that the world camera has faded out are skipped (`BSFadeNode::pShadowViewCamera`), so
  invisible objects cast no shadow. Measured after these filters at the same spot (run `ss-ident4`): 158 / 516 /
  1718 casters and 0.16 / 0.30 / 0.97 ms; the far cascade's cost about halved.
- SpeedTree branches are left out (`BSShaderManager::bSunShadowPass`): branches and trunks have depth passes but leaves
  and fronds do not, so trees cast a bare branch skeleton under a full crown (seen as arcs and wavy bands with no
  visible caster on the pier). Trees cast nothing until a tree caster pass with leaves exists.
- Loaded terrain casts (hiding it in the pass drops 12 / 29 / 68 casters at City Isle, 18:00, measured) but does not
  receive, so rocks and buildings on the ground show no shadow there; most rocks also use SLS variants outside the
  seven replaced ones.

## Caching and sun steps (task 2.2)

- Cascades 0 and 1 are redrawn every frame. Cascades 2 and 3 are spheres around the camera that reach the slice's far
  corners, with 8% margin, so turning never invalidates them. They are redrawn on a light step, when the camera
  leaves the margin, or every 4 frames (cascade 2) or 8 frames (cascade 3), for moving casters. The periodic redraws
  are staggered so the two never redraw in the same frame. A cached cascade does no culling or submitting in frames it
  is not redrawn. The receivers use the matrices it was drawn with. Quality presets: medium caches nothing, high
  caches cascade 2, ultra caches cascades 2 and 3.
- Trade-off: the camera-centred far cascade is coarser than a slice sphere on wide views (ultra at 3024×1834:
  radius 14400, texel 14.1 units, against 10624 and 10.4 for the slice sphere on high). Measured once, one run.
- Sun steps: the direction the cascades use stays fixed until the sun has turned 0.5° from it, then slides to the new
  direction over 0.3 s (smoothstep). Jumps over 5° (waiting, sleeping, fast travel) snap. At timescale 30 that is a
  step about every 4 s [estimate from 0.125° per real second]. Deviation from the spec's "cross-faded steps": a
  cross-fade would need a second set of cascade maps (up to 4 × 2048² more depth) and up to four more comparison
  samplers, and only s13–s15 are free under Metal's 16. A 0.3 s slide of a 0.5° step reads the same. All cascades
  redraw during a slide.
- Measured (run `ss-cache1`: City Isle 15:00, ultra, 60 fps cap, timescale 30, walking 100 units/s and turning
  10°/s; three log periods of 600 frames):

  | cascade | redrawn | engine CPU per frame | per redraw |
  |---|---|---|---|
  | 0 | 600 of 600 | 0.07–0.11 ms | 0.07–0.11 ms |
  | 1 | 600 of 600 | 0.13–0.17 ms | 0.13–0.17 ms |
  | 2 | 175–192 of 600 | 0.17–0.23 ms | 0.57–0.72 ms |
  | 3 | 104–124 of 600 | 0.21–0.28 ms | 1.19–1.37 ms |

  In total about 0.6–0.8 ms per frame on the engine thread, against about 2.2 ms when every cascade redraws every
  frame [estimate: the per-redraw costs summed].
- GPU, the same run with frames grouped by draw count (an approximation: draw counts also vary with the view):
  frames with no far redraw (1561 frames, about 1350 draws) have 0.44 ms in the "other" bucket, which holds the
  cascade passes. Frames that redraw cascade 2 (636 frames, about 2310 draws) have 0.68 ms. Frames that redraw
  cascade 3 (466 frames, about 3460 draws) have 0.87 ms [measured]. Frames that do not redraw a cached cascade pay
  nothing for it.

## Filtering (task 2.3)

- **PCF** in every cascade: a 3×3 grid of bilinear comparisons, r texels apart, with r = max(1, softness × cascade 0's
  texel / this cascade's texel). The softness stays about the same in world units across cascades.
- **PCSS** in cascade 0 on ultra:
  - The sun is a disc of angular radius 0.5° × softness. The real sun is 0.27°; the wider disc reads better at this
    scale.
  - A 16-tap blocker search over the raw depth (s12) covers up to 1500 units of caster height, 2 to 32 texels.
  - The penumbra is the blocker distance × the disc's tangent. It is filtered with 16 Poisson taps, rotated per
    pixel.
  - At the City Isle pier, PCSS and PCF agree pixel for pixel where the penumbra is small, with no fringes
    (debug view, run `ss-pcssdbg2`).
  - On stepped receivers (the pier's steps) the search counts the steps as blockers. That only narrows the penumbra.
- **Only the sun is shadowed.** Run `ss-pcss1`: a 40×30 patch in a post's shadow on the pier, high, 15:00
  [measured, screenshot sRGB].
  - In the shadow: RGB 42/48/52, chroma 0.295/0.338/0.367.
  - The same patch with sun shadows off: 83.5/86.9/82.2, chroma 0.331/0.344/0.325.
  - The shadow keeps about half the brightness and shifts toward the ambient's blue, with the warm sun removed. It
    does not go black.
  - A lit patch nearby is unchanged: 109.4/114.0/122.5 against 112.3/116.7/124.9.
- **Seen, not fixed:**
  - On ultra, cascade 1 (texel 1.38) loses the post shadow close to its contact point to the bias (1 texel of depth,
    1.5 texels of normal offset). High's cascade 0 (texel 0.81) keeps it.
  - Contact shadows on the sun term (task 2.4) cover that scale.
  - The switch from PCSS to PCF at cascade 0's far edge is not blended.

## Contact shadows with the cascades (task 2.4)

- **Deviation from the task.** The contact shadow term cannot be sampled in the SLS shaders. The term is computed
  from the finished depth buffer after the world draw, and those shaders run during it. The receivers instead write
  a per-pixel record, and the contact shadow composite reads it:
  - **The record:** one uint per pixel of the world target, a storage buffer at binding 50. It is cleared to ~0
    when the receivers turn on, once per frame.
  - **Each receiver fragment** stores the nearest of (view depth as half, sun visibility, sun share) with
    atomicMin. The sun visibility is the cascades × the actor or canopy shadow map. The sun share is the sun term's
    luminance over the light's.
  - **The composite** uses a pixel's record only when its depth matches the depth buffer (0.4%). Otherwise the
    nearest surface was not a receiver, and the composite darkens it as before.
  - **On record pixels** it multiplies by 1 − setting × share × max(0, 1 − contact / visibility). The darker of
    the two shadows wins. Inside a cascade shadow the contact term adds nothing, and the exact share replaces the
    estimate from the sun and ambient colours.
- **MoltenVK:** `.length()` of a runtime array read as 0 under push descriptors, so the first version never wrote
  or read the record. Bounds now come from the record stride and the viewport.
- **Measured** (City Isle sewer, 15:00, high; record shown in the contact debug view, run `ss-csrec6`):
  - 3.13 M of 5.55 M pixels are receivers with a valid record.
  - 0.50 M are in a cascade shadow (visibility < 0.2), and 0.39 M of those have a contact term below 0.9.
  - On those pixels the composite removes a share of the colour of p50 0, p99 0.066, max 0.257. The max is at
    penumbra edges with visibility close to 0.2.
  - The old composite would have removed up to 0.68 × facing × (1 − contact) there.
  - A pixel never ends up darker than full shadow: ambient only.
- **Measured** (City Isle pier, run `ss-csrec3`): a patch in a post's cascade shadow with contact shadows at 100%
  against 0%: RGB 42.2/48.2/52.2 against 42.4/48.5/52.5. Contact shadows still darken lit receivers and other
  surfaces: a crate, a beam, the bush.
- **Cost:** a 22 MB fill per frame at 3024×1834 plus one atomic per receiver fragment [estimate: about 0.1 ms for
  the fill; not measured, left to measure-render-costs].
- One run (`ss-csrec1`) showed no cascade shadow in one shot. Three later runs with the same timeline did not
  repeat it.

## Tree casters (task 2.5)

- **Trees now cast with their crowns.** This supersedes the branch exclusion from the spike.
  - **Branches** use their own depth passes again (`BSShaderPPLightingProperty`).
  - **Leaves and fronds** have no depth passes. In the sun pass they draw with their own shaders, alpha tested, and
    their depth is what the cascades keep; the colour output is ignored.
  - **Leaves** already queue their `BSSM_LEAVES` pass in render mode 5.
  - **Fronds** get their main pass's list in the sun pass, through `BSShaderProperty::GetRenderPasses` with
    property type 8. Otherwise they get the empty depth list.
  - **The accumulator** draws the `BSSM_LEAVES` and `BSSM_ZONLY` lists after the depth-map lists in the sun pass.
    No other property queues those lists in render mode 5.
- **Measured** (City Isle, quality high, run `ss-tree1`):
  - At 15:00 a crown west of the pier shades the whole pier. Small sunlit flecks remain on posts and planks, so the
    leaf cards are alpha tested, not solid quads.
  - At 12:00 the pier is lit again and only the posts' short shadows remain (run `ss-tree2`).
  - There is no bare branch skeleton.
- **Cost:** casters at the pier view were 193/478/1995 against 183/445/1865 with branches excluded (run `ss-ident5`,
  ultra there). Engine CPU per redraw was 0.16 / 0.31 / 1.46–1.56 ms. Measured, one run; the GPU share is left to
  measure-render-costs.
- **Known limits:**
  - SpeedTree leaf cards face the main camera (leaf maps set per frame for it). Seen from the sun, their footprint
    shifts a little as the player turns, and wind moves it too. A leaf-map set aimed at the sun for the sun pass
    would fix that. Not done.
  - Terrain still receives nothing (extend-replacement-shaders), so crown shadows show only on replaced surfaces.

## Shimmer (task 2.1)

- Checked in game by the user on 2026-12-12 (walking and turning at City Isle): no shimmer worth fixing. The
  automated burst shots earlier were inconclusive because of user input during the runs.

## Terrain and the original shadows (task 3.1, 2026-12-13)

- **Terrain**: the sun-shadow block (uniforms, cascade samplers, filtering, the record writer `ssh_record`) is now one
  shared string, `kSunShadowPS`, spliced in front of the SLS source and the land.p source (`kLandPS`) when the
  backend can bind the cascades. The land source multiplies its `sun` hook by the visibility before the canopy
  term, tints in the debug view and writes the contact-shadow record like SLS. landlighting.p (point lights only)
  takes no cascades.
- **Original shadows**: when the cascades were drawn the previous frame and both receiver classes are on in an
  exterior (`SunShadowsOwnExterior`, Main.cpp), the actor shadow count is set to 0 (no actor shadow-map passes) and
  the canopy mask bit (0x20 of `iEnabledPasses`) is held off; the actors cast into the cascades. Interiors, night,
  quality 0, or either class off restore both. RHI.log logs each switch.
- **Smoke run** (`sun31-smoke1`, one run, 60 fps cap): comparison with quality 0 and the hook compiled in: 9 logged
  frames, all 0.000000 [measured]. Quality 3 at City Isle 15:00: the switch logged ("the cascades replace actor
  shadows and the canopy mask"); the ground under the pier's tree now lies in the cascade shadow together with the
  pier [observed, screenshot]. Market District: the switch stays on, no doubled shadow or projection blob seen; the
  NPCs in view stood in a building's shadow, so one shadow per NPC could not be judged from the shot [observed].
  Anvil Castle hall: switched back ("original actor shadows and canopy mask"), the hall looks as before [observed].
  Cascade CPU per frame at City Isle: 0.41 / 0.51 / 0.33 / 0.20 ms for cascades 0–3 [measured].
- **Limits**: grass is not a replaced class, so with the canopy mask off it loses the trees' canopy shading and
  receives no cascade shadow yet (a later grass class). One shadow per NPC still needs an in-game look in third
  person.

## Settings (task 3.2, 2026-12-13)

- Ini and overlay rows (quality, distance, softness, debug view) were in place since task 2.1. The Video menu gains
  three rows next to Shadow Map: Sun Shadows (Off, Medium, High, Ultra), Sun Shadow Range (4000, 6000, 8000, 12000,
  16000 units) and Sun Shadow Softness (0–300%). The debug view stays in the F10 overlay: it is not a player option.
  All are live from the next frame and saved with the ini.
- **Quality 0 is the original image** (smoke run `sun32-smoke1`, City Isle 15:00, one run): a shot at quality 0, then
  quality 3, then 0 again. Quality 0 before and after: |diff| 8.2 7.5 6.2, p99 57, mean RGB within 0.6 [measured],
  the scene's own motion (a butterfly, water, clouds); quality 0 against 3: |diff| 24.6 25.0 16.4, p99 110
  [measured]. The log shows the switch to the cascades and back to "original actor shadows and canopy mask", and no
  cascade is drawn at quality 0 ("off (quality 0)"). The replacement comparison with the hook compiled in and
  quality 0 stays at 0.000000 (task 3.1 run), so the shaders draw the original values.

## Basic cost (task 4.1, 2026-12-13)

One smoke run (`sun41-cost`): City Isle 15:00, heading 71, 60 fps cap, on AC power (battery 95%, charging), the
Mac warm from earlier runs; quality stepped 0 → 1 → 2 → 3 every 8 s. Windows from the "sun shadows with N cascades
from frame" log lines, the first 30 frames after each switch left out. Contact shadows were off. All [measured],
one run, so differences under about 0.3 ms are noise.

| Preset | Frames | GPU mean (p50) | Δ vs off | Scene (receivers) | Other (cascade passes) | Engine CPU, cascades |
|---|---:|---:|---:|---:|---:|---:|
| Off | 546 | 6.38 (6.38) ms | – | 3.38 ms | 0.17 ms | – |
| Medium (2 × 1024) | 446 | 8.47 (8.27) ms | +2.09 | 5.03 ms | 0.61 ms | not logged (window < 600 frames) |
| High (3 × 2048) | 450 | 8.86 (8.79) ms | +2.48 | 5.10 ms | 0.89 ms | 1.44 ms per frame |
| Ultra (4 × 2048, PCSS) | 1079 | 10.17 (10.12) ms | +3.79 | 6.45 ms | 0.99 ms | 0.58–0.68 ms per frame |

- High stays inside the 2–3 ms goal. Most of the cost is in the receivers (the scene bucket: the 9-tap PCF per
  pixel, plus the PCSS blocker search on ultra), not in drawing the cascades; the cached cascades 2 and 3 keep the
  pass cost under 1 ms.
- The engine CPU per frame on High is higher than on Ultra because High's cascade 1 covers a wider slice (radius
  2368 against 1408) with more casters per redraw; it redraws every frame.
- The ms limits per preset and the receiver cost per resolution are for measure-render-costs.

## Measured cost (measure-render-costs, 2026-12-16)

High over quality 0, sky ambient 0, volumetric lighting off (it draws the cascades itself): 1.27 ms at native in B1 City Isle (pairs 1.33 1.39 1.09) and 1.43 ms on the ultrawide window the spec names, against 1.5 ms: pass. Native 3024x1834, mains power, representative runs, three off/on pairs; details in docs/rendering-research/appendix-c-effect-costs.md.
