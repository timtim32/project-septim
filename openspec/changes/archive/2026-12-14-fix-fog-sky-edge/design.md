# Design

## Context

See proposal.md (Why). Both passes run full-screen over the world depth at the height-fog point, before the
first-person clear and before HDR.

- **Analytic height fog** (`VkHeightFog.cpp`). The pass rebuilds each pixel's view vector from depth, integrates
  `a * exp(-b * h)` along it in closed form (`tau = a * exp(-h0) * L * g(b * dz)`), and blends the fog colour by
  `(F - f) / (1 - f)`. Here `F = 1 - exp(-tau)` and `f` is the engine's linear fog at that distance. Sky pixels
  (`d >= 0.999999`) `discard`.
- **Volumetric apply** (`VkVolumetric.cpp`, `kVolApply`). The pass reads the integrated volume (rgb in-scattered
  light, a transmittance) at the pixel's depth, clamped to the volume's far end (`vol.slices.y`, at most 30000 units).
  It composes `(1 - f) * L + f * fog * (1 - T)` with transmittance `T`. Sky pixels `discard`. The file comment gives
  the reason: the dome has its own lit air, and the horizon matched the engine-fogged terrain. A raised layer breaks
  that assumption.
- **Free slots.** Both passes have a free slot for one more parameter: `HfPushConstants.afPrm[3]`, and
  `VolumetricBlock.afMisc[0]` (`vol.misc.x`, unused).

## Goals / Non-Goals

**Goals:**
- No edge at fogged silhouettes in either pass.
- Sky share 0 is byte-identical to today's sky.
- Interiors are unchanged.

**Non-Goals:**
- A sky-coloured or sun-direction-aware fog colour for the sky. The palette stays the weather's fog colour.
- Changing the layer's density tuning.
- Fogging the sky in interiors.

## Decisions

- **Sky ray length: the weather's fog-far distance (analytic) and the volume's far end (volumetric).** The volumetric
  pass already clamps terrain depth to its far end, so a sky pixel that reads the last slice gets exactly what terrain
  beyond the volume gets: continuity by construction. For the analytic pass, fog far is where the engine fogs geometry
  completely, and terrain silhouettes lie within it. Because `tau` only grows with `L`, a ray past a silhouette never
  gets less fog than the silhouette.
  *Alternative:* integrate to infinity (`tau = a * exp(-h0) / (b * dir.z)` for upward rays). It is exact for upward
  rays, but infinite at and below the horizon, and it differs from what the volume can do. The closed form with a
  long `L` gives the same result for rays that climb out of the layer.
- **No engine-fog subtraction for sky pixels (f = 0).** This is an assumption: the game does not apply its own distance
  fog to the sky dome, because the dome is authored with horizon colours. Task 1.1 checks it. If the dome turns out to
  be fogged, sky pixels use `f` at their reach instead.
- **The sky share scales optical depth, not the blend.** For sky pixels, `F_sky = 1 - exp(-share * tau)`. Near the
  horizon, inside a thick layer, `tau` is much larger than 1, so the sky stays saturated and the silhouette keeps
  matching even at share < 1. Higher up, where `tau` is around 1, the haze thins with the share. Scaling the blend
  instead would bring back a partial edge at every share below 100%.
  For the volume, `T' = T^share` and `L' = L * (1 - T') / (1 - T)`, which is `L * share` as `T` approaches 1. This is
  the same scaling for a homogeneous segment (exact), and an approximation along a varying ray (assumption: close
  enough for haze).
- **Volumetric sky beyond the volume: the height layer, analytic, in the fog colour, up to fog far.** The volume ends
  at half the fog-far distance (at most 30000 units), and terrain beyond fog far is the engine's fog colour. In rain
  (fog far 10000, volume to 5000) the sky behind a ridge at the fog wall got only the first 5000 units of the layer, so
  a dark ridge stood against the lighter dome at any share (seen in the first rain run). Sky pixels therefore add the
  layer's closed form from the volume's far end to fog far, in the weather's fog colour: the colour the engine gives
  the ridge there.
  - **Strength.** The beyond part uses the full layer, four times the volume's extinction, which is what the analytic
    height fog would give at the same percent. The volume carries only a quarter because, for terrain, the game's own
    fog is the distant haze; the sky has none. No haze is added there: it fades with distance by design.
  - **Light.** The volume's light on the sky gives way to the fog colour by the beyond part's opacity:
    `rgb = mix(L', fog (1 - T'), 1 - tb) + T' (1 - tb) fog`. This is what the fog wall does to terrain (f = 1 drops
    the volume's light): the lit air in rain is much brighter than the fog colour. Where the ray climbs out of the
    layer, `tb` stays near 1 and the lit air and its sun glow stay.
  - **Alternatives tried (one smoke run each).** The volume's own extinction beyond it brought the sky above the rain
    ridge from (117, 130, 142) only to (88, 100, 108), against a ridge of (59, 71, 77). Leaving out the light mix kept
    the sky at the lit air's (116, 129, 140). Not tried: a deeper volume, which costs slices everywhere when the far
    part only ever matters for sky pixels.
- **One setting for both passes:** `iHeightFogSky:Display`, 0-100%, an overlay row "Sky" in "Water & sky/Height fog".
  Both passes already share Falloff and Base from that section. Main.cpp passes 0 in interiors. The starting default
  is 100; the smoke run settles the final default.
- **Discard kept for share 0:** with share 0 both shaders keep the early `discard` (a uniform branch), so the off
  state is today's image and costs nothing extra.

## Risks / Trade-offs

- [The zenith fogs too much at dawn with the default density: with fog far 12000 and falloff 600, the vertical optical
  depth at the base is about 1.7 (estimate), roughly 80% fog straight up] → Lower the default share. The share keeps
  the horizon saturated.
- [A blue fog colour against an orange dawn sky changes the horizon's look] → This is the colour the fogged hills
  already have; the in-game check judges it at dawn and dusk. Fallback: lower the default share.
- [Volumetric: darkening the dome by `T` where shadowed air sits in front of it turned sunset skies purple during
  add-volumetric-lighting] → The sun-glow scenario in the spec tests this. Fallback: for sky pixels use the in-scatter
  with transmittance from the layer only, without the shadow term, or clamp `T'` for sky pixels from below.
- [Effects that read the colour after the fog pass (SSR water reflections, bloom) now see the fogged sky] → This is
  consistent with the fogged terrain. Looked at in the smoke run.
- [Cost] → Sky pixels run a few more ALU operations in passes that already run full-screen; negligible (estimate).
  `gpu_fx_fog` and `gpu_fx_vol` are recorded in the smoke run.

## Open Questions

- The final default for the sky share. It is a tuning value from the smoke run; the specs hold for any value above 0.

## Implementation notes (tasks 1.1-3.2)

- **Engine fog on the dome (1.1).** The code does not settle it: the game's fog property hangs off the world root, and
  `SkyShader.cpp` sets no fog state of its own. By eye the dome keeps its authored gradient, clouds and stars at every
  fog distance seen (fog far 10000 in rain, 146160 in the user's clear-weather ini), so any engine fog on it is
  negligible. `f = 0` stays for sky pixels (verified by eye, not in code).
- **Analytic pass (1.3).** Sky pixels rebuild the view ray at unit depth, scale it to fog far and run the same closed
  form, with the optical depth times the share and `fe = 0`. The share is in `afPrm.w`; `discard` stays at share 0.
- **Volumetric pass (2.1).** Sky pixels read the last slice (`zr` = 1e30, clamped to the far end) with `f = 0`. Then
  `T' = T^share` and `L' = L (1 - T') / (1 - T)` (or `L x share` when 1 - T < 1e-4). The share is in `vol.misc.x`
  (`afMisc[0]`). The sun glow at dawn stayed, with no purple or darkened sky, so the design's fallback was not needed.
- **Smoke runs (measured, 2026-12-14).** All runs: City Isle, Save 9, user ini, 60 fps cap, sound off, Apple M5 Pro,
  MoltenVK, 860x345 window; screenshots in `build/macos/bench/*-fog-sky-{fix,final2,rain}`.
  - **Analytic, Falloff 5076, 7:00:** Sky 0 shows the old hard edge along the ridge's tree line. Sky 100 shows none,
    but the whole sky turns the fog colour: the layer is about 5000 units thick, so the sky behind it fogs as fully as
    the hills.
  - **Analytic, Falloff 600, 7:00:** Sky 100 adds a light haze to the low sky over the ridge; the zenith is as before.
  - **Volumetric (quality 3, extinction 2.0e-05 per unit), Falloff 5076, 7:00:** Sky 0 shows the edge. Sky 100 turns
    the low sky into a soft pink-grey haze that meets the hazed ridge; the trees stay visible as soft silhouettes
    instead of cut-outs, and the sun glow stays. Falloff 600 looks as before.
  - **Hours, interior:** noon and night (stars visible) look as before. Vilverin is unchanged: the share is 0 indoors.
  - **Rain, 10:00, fog -750..10000:** the analytic pass at Sky 100 fogs everything evenly, with no edge. Before 2.2
    the volumetric pass kept a dark ridge against the lighter rain sky at Sky 0 and at Sky 100. The ridge lies beyond
    the weather's fog far, so it is the engine's fog wall (the fog colour) against the authored dome, and the volume
    ends at 5000 units. Task 2.2 fixed this.
- **Beyond the volume (2.2, measured, run `*-fog-sky-beyond3`, rain at 10:00, Falloff 5076).** The sky just above
  the ridge is (62, 74, 80) at Sky 100, against a ridge of (59, 71, 77) and a Sky 0 dome of (110, 115, 119). The
  ridge melts into the sky; only nearer trees, which are not fully fogged, stand out.
  At dawn (clear, fog far 146160) a blue-grey band of the fog colour now sits on the horizon behind the ridge: sky
  (91, 99, 122) against a lit-air ridge of (98, 98, 107). The two are close in brightness but differ in hue, and there
  is no cut-out edge. The upper sky keeps its pink glow, and Falloff 600 looks as before.
  The final run (`*-fog-sky-final3`) showed dawn, noon, night (stars visible), rain and Vilverin as described, with
  no hard fog edge.
- **Default share: 100.** At the default falloff (600) it changes little. With a thick layer, the edge goes away only
  at full share: at 50% the optical depth near the ridge still saturates, but the sky above it keeps more of the old
  colour. Users who want the dome back can lower it.
- **Cost (measured, same runs, segment means over 3-4 s each).** `gpu_fx_fog` was 0.016-0.019 ms at share 0 and 100
  alike, and `gpu_fx_vol` 0.326-0.343 ms. The difference is within the run's noise (below 0.005 ms).
- **One crash (exit -5, SIGTRAP, no crash report)** happened right after loading in the first final run, with share 100
  from the first frame. The identical run repeated without a crash, and so did the rain run that started at share 0
  and switched to 100. It was not reproduced; the cause is unknown.
