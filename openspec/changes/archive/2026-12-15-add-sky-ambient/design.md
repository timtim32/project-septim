# Design

## Context

See proposal.md. Sky::UpdateColors blends ten weather colour types over the day; interiors use XCLL ambient. Today AO
multiplies the final colour after the world is drawn, including sun, specular and emissive light.

## Goals / Non-Goals

**Goals:** directional ambient from the weather colours; AO on ambient only for replaced shaders; the original look as
the floor and the off state. **Non-Goals:** sky visibility probes against leaking under large overhangs (a later
change); bounce light from surfaces (SSILVB, later); image-based specular reflections (later probes change).

## Decisions

- **SH9 built from an analytic sky model of the weather colours**: upper colour at the zenith, horizon colour at the
  horizon, lower colour below, plus a sun lobe from the sun colour scaled down (the sun itself is a direct light). It is
  cheap enough to build on the CPU in DrawWorld and pass in FrameParams; no cubemap capture.
- **Floor and blend**: ambient = max(flat weather ambient, mix(flat, SH(N), strength)) per channel, so nothing gets
  darker than the original ambient at strength 1 unless AO darkens it.
- **AO on ambient**: replacement shaders sample the previous frame's AO, reprojected with FrameParams' previous
  view-projection, and multiply only the ambient term; they mark their pixels in a stencil bit, and the AO composite
  skips marked pixels. Pixels drawn by original shaders keep today's AO multiply.
- **Interiors**: SH from the XCLL ambient with a fixed mild up/down gradient, strength reduced by default.
- **Oblivion planes and other special worldspaces** use the same weather colours, so their red skies give red ambient
  without special cases.

## Risks / Trade-offs

- [Sky light leaking into caves mouths and under overhangs] -> AO plus a conservative default strength; sky visibility probes as a follow-up change.
- [Reprojected AO trails on fast camera turns] -> disocclusion check against depth, falling back to no AO for those pixels.
- [Look drift from the authored ambient] -> floor at the flat ambient; visual review at dawn, noon, dusk, night and rain.

## Spike (1.1): colour mapping

Built in `src/RHI/SkyAmbient.cpp` (`BuildSkyAmbient`), once per frame on the CPU after the world draw, so the
replacement shaders light the next frame with it. Sent with `SetSkyAmbient`; the debug view
(`iSkyAmbientDebug`, overlay section "Sky ambient") draws two spheres under the weather swatches, seen from the
south: the flat ambient (left) and the sky ambient (right), 1 as lit, 2 exaggerated (strength 1, no floor, the
difference to the flat ambient times 4). With the view on, RHI.log gets a "Sky ambient:" line per second.

Radiance per direction d (z up), all from FrameParams:

| Direction | Colour |
|---|---|
| zenith to horizon (d.z >= 0) | mix(horizon, sky upper, sqrt(d.z)) |
| horizon to nadir (d.z < 0) | mix(horizon, ground, sqrt(-d.z)); ground = mix(sky lower, bounce, ground bounce) |
| bounce | 0.3 [assumption: albedo] x (sun colour x dimmer x max(sun.z, 0) + sky upper) |
| sun lobe | sun colour x dimmer over 0.3 sr [assumption] toward afSunDir |
| interiors | neutral 1 + 0.25 d.z [assumption], no sun |

Projected onto SH bands 0..2 (24 x 48 equal-area grid), convolved with the clamped cosine (band factors 1, 2/3,
1/4) and divided by the luminance of the mean, so F(n) has a mean luminance of 1. The shader light is
max(flat, mix(flat, luma(flat) x F(n), strength)) per channel, flat being the shader's own ambient constant (c1):
the sky gives colour and direction, the flat ambient the level and the floor. The fog colour is not used (the
horizon colour already carries the haze).

Smoke runs at City Isle (Save 9, clear weather, 60 fps), the hour set within one run; strength 0.5, bounce 0.5
[measured, RHI.log, sky ambient rgb at strength 0.5 against flat]:

| Hour | Flat | Up | Sunward horizon | Away horizon | Down |
|---|---|---|---|---|---|
| 06:00 | 0.160 0.221 0.384 | 0.187 0.223 0.384 | 0.214 0.232 0.384 | 0.194 0.221 0.384 | 0.184 0.221 0.384 |
| 09:00 | 0.301 0.369 0.518 | 0.314 0.375 0.518 | 0.345 0.386 0.518 | 0.320 0.369 0.518 | 0.307 0.369 0.518 |
| 13:00 | 0.369 0.443 0.592 | 0.369 0.456 0.595 | 0.369 0.450 0.592 | 0.369 0.443 0.592 | 0.369 0.443 0.592 |
| 17:00 | 0.318 0.363 0.525 | 0.329 0.364 0.525 | 0.371 0.380 0.525 | 0.343 0.363 0.525 | 0.331 0.363 0.525 |
| 19:30 | 0.199 0.224 0.402 | 0.234 0.224 0.402 | 0.283 0.229 0.402 | 0.257 0.224 0.402 | 0.246 0.224 0.402 |
| 23:00 | 0.133 0.196 0.369 | 0.133 0.196 0.369 | 0.143 0.247 0.455 | 0.133 0.196 0.369 | 0.133 0.215 0.397 |

Findings:
- At noon the sky ambient barely differs from the flat one: the weather's authored ambient already has the sky's
  colour, and the floor keeps every channel at least flat, so only small increases remain (at most +0.013).
- At dawn and dusk the sky colours are orange while the authored ambient is blue: the sky ambient adds red on the
  sun side (+0.08 at 19:30) and the floor keeps the blue. This is where the change is visible.
- At night the light direction is the moon's; its lobe adds blue on that side (+0.09 at 23:00).
- The up/down difference is small at every hour: Oblivion's sky upper, horizon and lower colours are close in
  luminance. "Undersides darker than before" cannot happen under the floor; only AO (2.2) can darken them.
- The replacement shaders have the normal only in tangent space (the original vertex shaders are kept), so 2.1
  needs a world normal: from the depth derivatives (flat per triangle) or a vertex shader replacement. To be
  decided before 2.1.

## Ambient in the replacement shaders (2.1)

- **Normal from the depth** (decided after the spike): receivers rebuild the view-space position from
  gl_FragCoord, the draw's viewport and the projection, cross its screen derivatives (flat per triangle) and turn it
  into the world with the view's rotation. The original vertex shaders stay; normal-map detail does not reach the
  ambient.
- **Receivers**: the replacement SLS shaders (their AmbientColor term, before the glow is added) and the terrain's
  first pass and texture layers (land.p, c1). landlighting.p has no ambient term.
- **Block**: `SkyAmbient` at set 0 binding 51 (`VkSkyAmbient.cpp`), with the SH, the view rotation, the projection
  and the viewport. The engine sends it with the world camera right before the world draw (`bOn`) and turns it off
  right after, so reflections, the first-person pass and the interface keep the flat ambient. The SH come from the
  previous frame's weather colours (one frame late).
- **Exactness**: `sky_ambient(flat)` returns `flat` unchanged when the strength is 0 or the block is off, so the
  shaders keep the originals' expressions.

Smoke run at City Isle (Save 9, clear, 60 fps), one run [measured]:
- 19:30, strength 0, comparison on: 24 comparison lines (12 SLS and terrain permutations, 2 logs each), all max diff
  0.000000.
- 19:30, strength 0 against 100 (screenshots): mean RGB 68.7 48.6 49.9 to 73.2 48.7 49.9; red rises, green and blue
  stay. The shaded sides of the pier posts, the ruins and the rocks take the dusk sky's pink-orange; the terrain shows
  no visible facets. Against 50: red 71.1.
- 13:00, strength 0 against 50: mean RGB 125.0 141.8 129.7 to 125.5 142.9 130.1; no visible difference (see the
  spike: at noon the authored ambient already has the sky's colour).
- Grass and trees are not replacement shaders and keep the flat ambient.

## Occlusion on the ambient term (2.2)

- **Read**: with the sky ambient on (strength > 0), the receivers multiply their ambient (sky ambient with its floor;
  not the sun, point lights, specular or glow) by the previous frame's denoised GTAO (`m_akGtaoImage[1]`, half size,
  occlusion and linear depth), bound in pixel slot s15 (the sun cascades leave s13..s15 unread; Metal allows 16
  samplers per stage). The engine sends `afReproj`, this frame's view space to the previous frame's clip space (the
  view rotation transposed, the camera's move, the previous view and projection).
- **Disocclusion**: four half-size texels around the reprojected point, weighted bilinearly and by depth similarity
  as the composite does (5% of the depth); none similar or outside the previous viewport: no occlusion.
- **Mark**: each receiver fragment that passes its alpha test (the draw's test rebuilt without the discard) and is
  not killed writes its view depth into a per-pixel buffer (binding 52, atomicMin). The GTAO composite of the same
  frame leaves pixels whose depth matches the mark (0.2%); everything else keeps today's multiply.
- **When**: only while the sun shadows are drawn (they darken the sun's light next to objects; without them the
  sky ambient's ambient-only occlusion made sunlit rocks look like they float, see below), and only if GTAO ran in the previous frame (not its debug view) and the mark buffer exists (fragment
  atomics); otherwise the receivers apply none, mark nothing, and the composite darkens everything as before.
  Strength 0 is today's path exactly. RHI.log notes when it turns on or off and why.
- **Known limits**: a blended receiver over another receiver leaves the mark at its own depth, so the receiver
  behind is darkened by the composite too (double occlusion on those pixels); grass, trees and actors are not
  receivers and keep the composite.

Smoke runs at City Isle (Save 9, clear, 13:00, 60 fps, `--configs user`: the user's own ini with GTAO at 145%; the
default `off` configuration has GTAO off, so the first run of this task showed no occlusion path at all)
[measured]:
- Strength 0 with comparison: 18 lines, all max diff 0.000000.
- RHI.log: "sky ambient occlusion on the ambient term from frame 2496 (... last GTAO frame 2495 ...)".
- Strength 0 against 50, static ruins and beach crop, signed luma difference map: bright halos around the rock
  bases and the pier on the sunlit sand (the occlusion no longer darkens the sun there), no darker static area (no
  double darkening); the remaining differences are the tree, the bush and the water moving.
- Turning at 60 degrees per second (one degree per frame): the frame captured mid-turn shows no trails or dark
  halos next to the posts and rocks. A pixel comparison with a still frame at the same heading was not possible
  (the still frame's camera had pitched up), so this check is visual only.

## Interiors (2.3)

- The SH in interiors is the neutral gradient of the spike (1 + 0.25 d.z, no sky colours, no sun), so the shaders
  keep the cell's ambient colour (their c1) and only upward faces get up to +17% of it at full strength, under the
  floor. `iSkyAmbientInterior` (default 50%) scales the strength in interiors.
- The occlusion on the ambient term (2.2) applies inside too.

Smoke runs, `--configs user`, 60 fps, strength 0 (comparison on), then 50 and 100 (interior share 50%) [measured]:

| Scene | Comparison | Replaced pixels | Strength 0 to 50 (luma) | Strength 0 to 100 (luma) |
|---|---|---|---|---|
| B6 Vilverin | 2 lines, max diff 0.000000 | SLS2000 only, about 7,500 px per frame (0.3% of the frame) | mean -0.00, 0.9% of pixels change by more than 4 either way | mean +0.01, 1.4% |
| B7 Anvil Castle great hall | no replaced shader drew | 0 | mean -1.23 | mean -0.18 |

- Both interiors look unchanged. In the castle hall no receiver draws at all: the differences are NPCs walking
  through the door and the torches' flicker (difference map). In Vilverin the few SLS2000 pixels are the only
  receivers.
- So interiors are nearly unchanged mostly because their lighting shaders are other ShadowLightShader permutations
  that are not replaced yet; the interior path matters once a later change replaces those classes.

## Settings (3.1)

- Ini and F10 overlay (section "Sky ambient"): `iSkyAmbientStrength` (50), `iSkyAmbientBounce` (50),
  `iSkyAmbientInterior` (50) and `iSkyAmbientDebug` (0 off, 1 spheres, 2 exaggerated); all live from the next frame.
- The Video menu gains two rows after Height Fog: Sky Ambient (Off, 25, 50, 75, 100%) and Sky Ground Bounce (0-100%
  in steps of 25). The interior share and the debug view stay in the overlay: they are not player options.
- README.md documents all four under [Display].
- Smoke run `sky31` (City Isle, 60 fps, `--configs user`, debug 1) [measured]: the game starts, the settings are
  read ("Sky ambient: ... strength 0.50 bounce 0.50"), the occlusion path turns on, and the spheres draw in the top
  right corner. The new menu rows build with the same code as the sun shadow rows; they were not opened in game
  in this run (the harness cannot open the Video menu), which is left to the final check (3.2).

## Occlusion only with the sun shadows (after 3.1)

The user saw ambient occlusion all but disappear with the sky ambient on. Their ini has the sun shadows off, so in
sunlight nothing darkened the ground next to rocks any more. Measured at City Isle 13:00 (rock base crop, AO off to
on, darkest 1% of pixels, run `skyao`) [measured]: sky ambient 0: -40.6; sky ambient 50: -17.3.

Decision (user): the ambient-only occlusion applies only while the sun shadows are drawn; otherwise the composite
darkens all of the light as before. Run `skyao2` (sky ambient 50, `--configs user`) [measured]: with the sun
shadows off RHI.log says "sky ambient occlusion off (sun shadows 0, ...)" and the rock base darkens by -39.4 (the
same as at strength 0, within the scene's motion); after switching to quality 2 it says "on the ambient term
(sun shadows 1, ...)".

## Contrast (3.3)

The user's check after the merge: the sky ambient does very little, it is hard to see. Two reasons [measured
earlier]: the floor at the flat ambient removes every face that would go darker (F has a mean luminance of 1, so
about half of all directions), and the irradiance of Oblivion's sky colours varies only a few percent by direction
(13:00: flat 0.478 0.561 0.729, up at strength 50 0.478 0.582 0.731).

Decision (user): make the floor optional with a contrast setting c (`iSkyAmbientContrast`, 0-100%):
- variation: F' = max(1 + (F - 1) (1 + 2c), 0) per channel, up to three times the variation at full contrast;
- floor: the flat ambient times (1 - c/2), down to half of it at full contrast;
- the ambient is max(floor, mix(flat, luma(flat) F', strength)), so strength 0 is still the flat ambient exactly and
  contrast 0 is the earlier behaviour.
Default 50% [assumption: visible without being harsh; the user tunes it].

Smoke runs at City Isle 13:00, `--configs user` (the user's ini now has sun shadows quality 2, ground bounce 100%)
[measured]:
- Run `skyc`, strength 50, full-frame crop of the pier and the ruins, luma against strength 0: contrast 0: mean
  +1.13, 22.9% of pixels brighter by more than 4; contrast 50: +1.88, 36.4%; contrast 100: +2.82, 47.1%. Darker by
  more than 4: 9.6%, 12.9%, 11.4% (mostly the scene's motion). The overlay text at contrast 100: flat 0.369 0.443
  0.592, up 0.343 0.551 0.835, down 0.254 0.353 0.503. Seen: upward faces (post tops, planks, the ruins) clearly
  bluer; the undersides darken little, because the noon sky's lower half is close to the flat ambient.
- The comparison in that run was not 0 (max diff up to 1.21) because the sun shadows were on, which change the
  sun's light by design. Run `skyc0` with the sun shadows off, strength 0 and contrast 100: 81 lines, all max diff
  0.000000.

## Measured cost (measure-render-costs, 2026-12-16)

Strength 50 over 0 in B1 City Isle 13:00: 0.65 ms total GPU difference (pairs 0.54 0.77 0.63), against 0.5 ms: **FAIL**, a follow-up (the reduce-lighting-cost check found 0.62 ms). Ultrawide window 0.32 ms. Native 3024x1834, mains power, representative runs, three off/on pairs; details in docs/rendering-research/appendix-c-effect-costs.md.
