# Design

## Context

See proposal.md (Why) and the specs. What exists today (facts from the code, file:line on 2026-12-14):

- **Light slots per pass.** `BSShaderPPLightingProperty::GetRenderPasses_2x` builds each geometry's passes from its
  light list (sorted by distance over radius, `BSShaderLightingProperty::IsAttachedToLight`). Slot 0 is the sun (or
  the interior's directional light) in the ambient passes: `ADTS2`/`ADT2`/`AD2` take (sun, point 0), `AD3` (sun,
  point 0, point 1); the extra lights go to `DIFFUSEPT2/3` (points only) and one specular pass per light; the terrain's
  `LAND2xDIFF` takes three points. Per draw, `SetSceneLight(slot, light)` → `SetLight1x2x` writes the slot's
  colour, `[9+i]` position and `[17+i]` radius (BSShaderLightingProperty.cpp:569-674); the current pass is
  `BSShaderManager::pCurrentRenderPass`, its lights `ppSceneLights[slot]`.
- **Which shaders draw point lights** (run `plsurvey`, `bShaderUsageLog`, City Isle 22:00 then Vilverin, one run,
  package 010 names) [measured]:

  | Shader | Source and permutation | Draws | Lights | Replaced today |
  |---|---|---:|---|---|
  | SLS2012 | ADTS LIGHTS=2 PROJ_SHADOW | 27885 | sun, point in slot 1 (`c3`, t2, t4) | yes (SLS, `POINT_LIGHT`) |
  | SLS2009 | ADTS LIGHTS=2 | 26367 | sun, point in slot 1 | no (interior) |
  | SLS2021 | ADTS SPECULAR LIGHTS=2 | 8680 | sun, point in slot 1, both with specular | no (interior) |
  | SLS2031 | AD LIGHTS=3 (lighting only; the texture is a later multiply pass) | 36162 | sun, points in slots 1 and 2 (`c3`, `c4`) | no (interior) |
  | SLS2041 | Specular POINT (additive specular of one point light) | 76665 | point in slot 0 | no |
  | SLS2050/2053 | landlighting (three points, `c2`–`c4`, t2–t4) | 11000 | points in slots 0–2 | yes (land) |
  | SLS2080 | SimpleShadow (the projected actor shadows' receivers) | 42265 | – | no |

  So Vilverin's torches light through SLS2009, 2021 and 2031, none of which the replacement shaders cover yet.
- **Sun cascades** (Main.cpp `RenderSunShadows`) render orthographic depth maps with the engine's culler and render
  mode 5 (the depth-map pass lists), and the receivers reconstruct the view position from `gl_FragCoord` and the
  SunShadow block (VkSunShadows.cpp, binding 49). The cascades take pixel sampler slots s8–s12; s13 is free, s14 is
  the water depth chain (water draws only), s15 the sky ambient's occlusion (research 14.3).
- **Projected actor shadows** are set up in `Main::DrawWorld_UpdateOffscreenBuffers`; the sun shadows already turn
  them off outdoors by forcing the actor shadow count to 0 there.
- **The disabled cube shadow code** (`ShadowSceneLight` `bCubeShadowMap`, `RenderCubeDepthMap`, `BSCubeMapCamera`
  in render mode 5) draws only the light's own `lGeomList` into a cube target and has no receivers; it is not used.
- **The player's torch** is an `NiPointLight` under the player's torch bone (`FindAndCullLight`), with no flag of its
  own on `ShadowSceneLight`.

## Goals / Non-Goals

**Goals:** shadows from the nearest, brightest point lights on the receivers that light with them, one atlas on
every platform, the same image with the setting at 0, and a cost that stays near zero by day outdoors.

**Non-Goals:**
- Shadowing the additive specular pass (SLS2041) and the `DIFFUSEPT2/3` passes: SLS2041 is a later task if its
  highlights show in shadow; `DIFFUSEPT2/3` did not draw in the survey.
- Point-light shadows in the froxel volume (add-volumetric-lighting can take the atlas later), on grass, on water,
  on trees' leaves and on distant LOD.
- Spot lights as such: they are point lights to the engine and get a full cube.
- The desktop measurement of the budget (cross-platform review X7: measure-render-costs, on a desktop GPU).

## Decisions

### 1. Atlas: one depth-only image owned by the backend

- **One allocation**, `D16_UNORM` when it supports depth attachment, sampling and linear filtering
  (`SAMPLED_IMAGE_FILTER_LINEAR`, so the comparison sampler filters), else `D32_SFLOAT`, else the feature stays off
  with a log line. No stencil, no colour target (research 14.3–14.5). D16 is enough: with near 8 and far 1000 units
  its step at the far end is about 2 units, under the one-texel bias there (about 4 units at 512² faces)
  [estimate].
- **Layout:** one row per shadowed light, six faces of `F × F` texels side by side: Medium 2 rows × 256² faces
  (1536 × 512), High 4 × 512² (3072 × 2048), Ultra 6 × 512² (3072 × 3072, 18 MB at D16) [computed]. Recreated when
  the preset changes.
- **Why the backend owns it, not a Gamebryo render target:** the engine's rendered textures always have a colour
  target and a D24S8-class depth buffer (D32S8 on the Mac). The backend can pick the format and leave out the colour.
  The engine still culls and submits the casters (decision 3); a new RHI call makes the backend draw them into the
  atlas.
- **Face rendering through the RHI:** `BeginPointShadowFace(row, face, clear)` / `EndPointShadowFace()`. While a face is
  active the worker draws into the atlas with no colour attachment, sets viewport and scissor to the face, clears its
  depth on the engine's clear, and ignores the engine's render target, depth buffer and viewport. The pipeline key
  sees no colour format and the atlas's depth format.
- **Borders:** each face is rendered with a field of view slightly over 90° (tan = F / (F − 2·6),
  `rhi::kPointShadowBorder` = 6), so its outer six texels overlap the neighbouring faces and the receiver's filter
  (PCF radius 1–4, PCSS radius up to 5) stays inside one face.

### 2. Light selection, budget and fading (engine, once per frame before the world draw)

- **Candidates:** the point lights of the scene's light list (not the actor-shadow lights, not culled to nothing),
  with a radius. **Influence** = luminance(diffuse × dimmer) × radius / max(distance to the camera, 1). Lights whose
  range is not in view (the light's own frustum test, `usFrustumCull == 0xFF`) keep half their influence
  (`kPshOutOfView`), so lights in view come first but turning around does not swap the set. (First 0.001: the user saw
  shadows pop in and out as the set swapped while turning, 2026-12-14.)
- **The player's torch** (a light whose node hangs under the player's first or third person body) always takes the
  first place while it is lit.
- **Budget:** 4 / 8 / 12 by preset (first 2 / 4 / 6; raised at the user's request, 2026-12-14: with 6 slots shadows
  still popped in busy halls). Ultra's atlas is 3072 x 6144 at D16, about 36 MB; it needs a 2D image limit of 6144,
  which every desktop GPU has (16384), and stays off with a log line where it does not. A light in the set keeps its
  place unless a candidate has 1.5 times its score
  (hysteresis).
- **Fading:** each place has a weight that moves toward 1 (in the set) or 0 (leaving) at 1 / 0.6 s; a newcomer takes
  the place once the leaving light's weight reaches 0. The receivers multiply the shadow's strength by the weight,
  so there is never a pop.
- **Outdoors:** the sun's outshine = daylight × luminance(sun colour) / luminance(light). The strength is multiplied
  by `1 − smoothstep(0.2, 0.8, outshine)`, and a light whose factor is 0 is not a candidate. So by day no light takes a
  place and nothing is drawn [assumption: a torch at noon has outshine well over 0.8; checked at City Isle noon].
- **Mapping to draws (the front end):** the engine keeps the set as up to six `NiLight*` with their atlas row. In
  `SetLight1x2x` (and when the slots are reset) it looks the slot's light up and calls
  `SetPointShadowSlot(slot, row or -1)`. The RHI front end only emits a change. The worker keeps an `ivec4` of rows
  for slots 0–3 and pushes it as a 16-byte push constant (fragment stage) when it changes; the pipeline layout gains
  that range. Push constants are cheaper per draw than a descriptor push, and the lights block stays the same all
  frame.

### 3. Rendering the faces (engine)

- Same state as the sun cascades (`RenderSunShadows`): render mode 5, the depth-map pass lists, the accumulator, no
  sky, weather, water, grass, LOD or first person body, fading off. The pass's light (`pShadowMapLight`) is a
  `ShadowSceneLight` at the light's position with its radius, as the depth shaders expect.
- Per face, an `NiCamera` at the light, looking along ±X/±Y/±Z with fixed up vectors, a perspective frustum
  (tan above), near 8, far = radius. The engine's culler culls `spWorldRoot` by that frustum; actors cast through
  their own depth passes. The D3D view and projection the renderer computes are kept per face for the receivers, as
  the cascades keep theirs.
- For the player's torch, the player's third person body casts too, so the player's shadow follows the torch (the
  user's in-game check: with the body hidden, the only player shadow came from other lights and slid under the
  player). The torch item itself (the node under the torch bone, around the flame) is hidden
  in those faces so it does not black them out; the near plane stays 8. A first try with a 32-unit near plane
  instead clipped the head and shoulders out of the player's shadow (the light sits on the flame, about 38 units
  above the torch bone and 135 above the body root, so the head is within 32 units). Lights the engine keeps culled (the player's other torch
  light, first or third person) are not candidates.
- **Caching:** a light is redrawn every frame when it moves (the player's torch, carried or animated lights) or when
  an actor is within its radius. Otherwise its six faces stay valid and are redrawn every 8 frames, staggered between
  lights, for doors and other movers. A new place is always drawn.
- **Projected actor shadows off:** while the feature is on (quality > 0, the device supports it, and the SLS and land
  replacements are on), the actor shadow count is forced to 0 in `DrawWorld_UpdateOffscreenBuffers`, indoors and
  outdoors. This is the same switch the sun shadows use outdoors. Quality 0 gives back the original behaviour.
- **Flickering lights stay put (user, 2026-12-14):** the engine's flicker (TESLight, LF_FLICKER / LF_FLICKER_SLOW)
  moves the light every frame by up to `fFlickerMovement` (8) units as well as dimming it. With shadows that made
  every shadow dance and redrew the light's six faces each frame. While the feature is on the movement is zero; the
  brightness flicker stays. Off, the original movement.
- **All original shadows off (user, 2026-12-14):** while the feature is on, the trees' canopy mask (pass 0x20) is off
  too, indoors and outdoors, day and night, so no original shadow mixes with the atlas (also for testing). The canopy
  switch now runs outside the engine's shadow block, because the canopy mask has its own setting and stays on with
  the actor shadows off.

### 4. Receivers

- **Binding:** the atlas in s13 with the existing comparison sampler (linear, `LESS_OR_EQUAL`). On Ultra the same image
  goes in s14 with the plain sampler for the PCSS blocker search; the receivers are never water draws, so s14 is free.
  There is a new uniform block `PointShadow` (binding 53): the world camera's projection and viewport (as in the
  SunShadow block), the view → world rotation, and per light the position in view space, radius, the faces' depth
  constants (P22, P32), tan of the half field of view, its atlas row, its strength (fade × outshine), and six
  view → face clip matrices. It is written once per frame, and again when the viewport changes. Push descriptors in
  use: 24 + 1 = 25 of 32.
- **Shader:** `psh_prepare()` at the top, in uniform control flow: view position and geometric normal. Then
  `psh_visibility_for(term, slot)` gives the shadow of the light in that slot:
  - 1 when the slot has no row, or the light's term is zero (outside its radius, N·L ≤ 0). This is research 14.5's
    skip rule.
  - Otherwise: the face from the major axis of the world direction from the light; the point is offset along the
    normal by 1.5 face texels at that distance, and one texel of depth bias is applied; the atlas coordinate is
    clamped inside the face.
  - Filtered as the sun's: PCF 3×3 bilinear compares with the gather early out on every preset, and on Ultra PCSS
    with the 16-tap disc (the light is a sphere of radius 8 units × softness; the blocker search uses s14).
  - The result is mixed toward 1 by the light's strength.
- **Where it applies** (the light's term only, as the spec says):
  - SLS `POINT_LIGHT`: the point term (SLS2012 and the new entry SLS2009).
  - A new SLS source for SLS2021: sun and point light with specular each; the point's diffuse and specular are
    shadowed.
  - A new AD source for SLS2031: sun and two points without the texture.
  - landlighting: each of the three lights.
  - Each new source reproduces its original exactly (comparison mode 0.000000) before the shadow hook goes in, as
    the land class did.
- **Debug view:** quality on, debug 1 tints each shadowed light's lit area by its row. The engine's debug texture
  path shows only engine textures and the atlas belongs to the backend, so there is no atlas view (debug 0–1 only).

### 5. Settings

`iPointShadowQuality` (0 off, 1 Medium, 2 High, 3 Ultra; default 0 until the user approves the look),
`iPointShadowSoftness` (percent, default 100), `iPointShadowDebug` (0–1), in `[Display]`. They show in the overlay
section "Lighting/Point-light shadows" with a status line (lights, rows, draws, ms), and Quality is also a Video menu
row next to the sun shadows. The settings are live: the atlas is created or resized on the next frame, and freed
at 0.

## Risks / Trade-offs

- [Engine CPU: up to 36 culled face draws per frame on Ultra] → caching (decision 3); the status line logs casters and
  ms per light, as the cascades do.
- [D16 depth acne far from the light] → normal offset and texel bias scale with the distance; D32F fallback exists in
  code. If acne shows, prefer D32F.
- [Face seams with wide PCSS kernels] → the six-texel overlap plus clamping; PCSS clamps its radius to the overlap.
- [The engine's per-pass light slots differ from the assumed layout (e.g. AD3 order)] → each new source maps slots by
  its constants (`c3` = slot 1, `c4` = slot 2), checked in the debug tint: a shadow that shows on the wrong light shows
  as a wrong tint.
- [Additive specular (SLS2041) stays unshadowed] → small highlights may show in shadow; a later task.
- [Outshine threshold guesses] → tuned at City Isle 18:00–22:00 in the smoke run.
- [Push constant range on the shared pipeline layout] → a layout change for every world pipeline; pipelines are keyed
  by the layout already, and the prewarm manifest just rebuilds them once.

## Migration Plan

Settings default to off, so nothing changes for a player who does not turn it on. Rollback is quality 0, or a revert;
there is no data migration.

## Interior receivers (tasks 1.1–1.3, 2026-12-14)

- **SLS2009** is the SLS class with `POINT_LIGHT` alone (the translation is SLS2012's without the canopy shadow map).
  **SLS2021** gets its own source, `kSlsPointSpecPS` (sun and point light, each with diffuse and the specular edge
  term), and **SLS2031** gets `kSlsAmbDiffPS` (sun and two point lights, no texture, no max). Both keep the
  translation's expression shape and its `c0_def` / `c4_def`. Both carry the SLS class's hooks (sun shadows, sky
  ambient, record and mark) and the point-shadow hook.
- **Exact** (run `plcmp1`, Vilverin, comparison mode, sky ambient 0, sun shadows 0) [measured]: 19 logged lines for
  the three entries (SLS2009 119–384 px, SLS2021 about 18 200 px, SLS2031 about 388 000 px), all max diff 0.000000.
- **Side effect:** these interior passes are now drawn by the replacement shaders, so with sky ambient on in interiors
  (`iSkyAmbientInterior`) they take the sky ambient like the SLS2000 surfaces already did. Before, their ambient was
  flat while SLS2000 next to them had the sky ambient. This is more consistent; it is not part of the point-shadow off
  state.

## Implementation notes and smoke runs (tasks 2–5, 2026-12-14)

- **Where the code is:** RHI interface in `RHI.h` (`PointShadowParams`, `SetPointShadowAtlas`, `BeginPointShadowFace`,
  `EndPointShadowFace`, `SetPointShadows`, `SetPointShadowSlot`). The backend is `VkPointShadows.cpp`, plus the face
  overrides in `VkDevice.cpp` (`BeginRenderingIfNeeded`, `W_Clear`) and `VkDraw.cpp` (pipeline key, viewport and
  scissor, s13/s14, block and rows). The receiver GLSL is `kPointShadowPS` in `VkReplacement.cpp`. The engine side is
  in `Main.cpp` (`RenderPointShadows`, `SetPointShadowReceivers`, the actor shadow switch). The slot hook is in
  `BSShaderLightingProperty.cpp` (`SetLight1x2x`, `ResetLightSlots`).
- **Deviations from the decisions above:**
  - The depth passes use a light like the sun cascades' (directional, specular red = radius) and `bSunShadowPass`,
    so the trees cast as they do into the cascades.
  - The places hold raw light pointers that are read only while the light is in the frame's light list. The first
    run held `NiPointer`s, which kept removed lights alive. That run crashed at exit (exit -11): a global skin-shader
    pass was released after `NiD3DPass::ShutdownPools`. With raw pointers the exit is clean.
  - The player's body forces a redraw only when it casts (third person or vanity view).
- **Run `psh1`** (B1 City Isle, Save 9, known-good, grain off, 60 fps cap, sound off; High from the start)
  [measured]:
  - Log: atlas D16_UNORM, 3072 × 2048, 12.0 MB; "the atlas replaces the projected actor shadows"; at quality 0
    "original projected actor shadows", and the atlas is freed.
  - 22:00: one light (radius 384, 143 casters, 0.2 ms CPU for six faces). The debug tint (row 0, red) lies on the
    lantern's lit area.
  - Noon: the image looks as before. The status line was not logged at noon, so it is not shown that the outshine
    took the light out.
  - Vilverin: four lights (radius 160–800, 54–226 casters, 0.1–0.4 ms CPU each). The debug tint shows on the lit
    walls.
  - This run exited -11 (above; fixed).
- **Run `psh2`** (B6 Vilverin, comparison mode, sky ambient 0, sun shadows 0; point shadows 0, then High at 30 s)
  [measured]:
  - Quality 0: SLS2000, 2009, 2021 and 2031 are all max diff 0.000000, in every logged window (5 windows).
  - High: SLS2009, 2021 and 2031 differ where the shadows fall (SLS2031: about 8% of its pixels darker, by up to
    0.70). SLS2000, which has no point term, stays 0.000000.
  - The run exited cleanly.
  - Cost, frames before and after the switch; the view turned in between, so this is an indication only:
    - GPU 2.79 → 4.84 ms. Most of it is the faces, in the "other" bucket: 0.19 → 1.46 ms.
    - The scene bucket: 0.71 → 0.90 ms.
    - Draws: 169 → 850. All 24 faces were redrawn every frame, because the first-person player counted as an actor
      in range. That is fixed after the run and not measured again.
  - Machine: M5 Pro, MoltenVK, 60 fps cap.
- **Run `psh3`** (B6 Vilverin, High; `ToggleFirstPerson 0` at 6 s; quality 0 at 21 s; High with the debug tint at
  27 s) [measured]:
  - In third person the nearest light (radius 160) had 101–104 casters, against 54 in first person. So the
    player's body casts into the atlas.
  - The log switches between "the atlas replaces the projected actor shadows" and "original projected actor
    shadows" with the setting.
  - The shots (860 × 345, the narrow entrance corridor, the camera behind the player) show no recognisable player
    shadow, with or without the atlas, and no double shadow. The single player shadow is still to be seen in game
    (task 5.4).
- **Not verified:**
  - The outshine at City Isle noon (no status line was logged).
  - The player's single shadow in third person, by eye (run `psh3` shows only the caster count).
  - The land receivers with point lights (no lit terrain in view).
  - PCSS (Ultra).
  - The cost after the redraw fix.
  - The Windows build.

## Extra point lights and the light log (2026-12-14)

- **Symptom** (Anvil castle, the candle alcove): with point shadows on, the floor and curtains behind an arch went
  dark and lit again as the player walked or turned, with the candles out of view.
- **Light log** (`iLightDebugLog`, README): the engine's view culling agreed with an own sphere-against-frustum test
  in every frame (no MISMATCH lines), so the culling was not the cause. The crosshair probe showed the floor lit by the
  hall light (radius 1024) with the ray from the light blocked by the arch, and its passes changing with the view:
  `[0x60: sun, L2, L9] [0xF6: L6, L4, L8]` while a light in the next room (L9) was in view, `[0x60: sun, L2, L6]
  [0xE8: L4, L8]` when it was not [measured].
- **Cause:** a mesh with more lights than its first pass takes gets `DIFFUSEPT2/3` passes (DiffusePt.p LIGHTS=2/3,
  SLS2035/2036), which the replacement shaders did not cover. The hall light, moved there whenever another light
  entered the view, lit through the arch unshadowed.
- **Fix:** `kDiffusePtPS` (points in slots 0–2, `c2`–`c4`, attenuation `t4`–`t6` in `s3`) with `POINT_SHADOWS`, the
  translation's shape without it. The SLS class's sun shadows and sky ambient are not added to it (no sun or ambient
  term). The user confirmed in game that the alcove no longer switches.
- **Also:** the sun cascade renders and the point faces set `bDisableLightUpdate` on the shadow scene, so their
  cameras do not re-cull and reorder the scene's lights for the main pass. A light's own fixture (its reference's
  `BSFadeNode` when small against the radius) is hidden in that light's faces.
- **Receiver audit** (Market District, noon, one session) [measured]: of the shaders drawn with the sun cascades on,
  SLS2000/2001 and the land shaders took them; PAR2000 (140 330 draws), SLS2037 (79 650), SKIN2000 (63 082), SLS2015
  (14 232, the cobblestone street next to shadowed sidewalks), PAR2023, PAR2008, STLEAF2000/2001, SLS2002, SLS2016
  and SLS2045 did not. That is a gap of the sun cascades' coverage, out of this change's scope (workflow follow-up).


## Agent check (2026-12-15)

point-light-shadows.chk, one profiled run from Save 9 (3024x1834 window, 60 fps cap, sound off), quality High.
Per spot the world is held and `ab` compares quality 0 with High; GPU ms are the median of two 60-frame windows per
side, alternated.

| Spot | `world` changed | Pixels with a point value | GPU total, High over 0 |
|---|---:|---:|---:|
| City Isle 22:00, lanterns and pier | 2.4% | 15.7k | +0.44 / +0.47 / +0.49 ms |
| City Isle 12:00 | 0% | 0 (outshone) | +0.00 ms |
| Campfire light placed at the player, 22:00 | 46-67% (small values, the fire lights the scene) | 22k | +0.94 ms (one run) |
| Vilverin, first hall | 26% | 4.77M | +1.00 / +0.35 / -0.80 ms |
| Fallen Rock Cave, torch in hand | 95-97% | 1.36M | +1.68 / +1.93 ms |

- The interior GPU differences swing by more than the effect (Vilverin -0.8 to +1.0 ms between runs): at the 60 fps
  cap the GPU clock follows the load (see the memory note on GPU cost pitfalls). measure-render-costs measures them
  under fixed conditions.
- The cave turns about 8% darker overall with the torch (0.173 -> 0.160 mean `world`), and 11% without it
  (0.068 -> 0.060). So it is the cave's own lights no longer reaching through rock, not the torch shadowing the view.
  Lit pixels read about 0.93 in `point` there (the light's fade strength s0.45 in the light table at that moment).
- Most of the cave's centre is drawn last by an original blended layer (moss, `pick`: original, no row), so `point`
  has no value there; the replaced rock under it carries the shadow.
- Actor shadows (3.4): the log reads "the atlas replaces the projected actor shadows" at High and "original projected
  actor shadows" at 0.
- Shots of each spot in build/macos/review/add-point-light-shadows/.
