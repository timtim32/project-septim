# Design

## Context

See proposal.md. Runs at the same point as ambient occlusion (world depth available, before the first-person
clear), so the weapon never occludes the sun shafts' mask and the result passes through HDR and bloom.

## Goals / Non-Goals

**Goals:** classic GPU Gems 3 style radial blur at half resolution. **Non-Goals:** volumetric (froxel) lighting.

## Decisions

- **Sun position from FrameParams**: the backend projects the sun direction with the frame's view and projection
  matrices to a screen position and derives a visibility factor (on screen, above horizon, exterior, day); the sun
  colour also comes from FrameParams.
- **Mask from the depth pyramid's half-resolution level (sky = far plane) times scene brightness**; radial blur in two passes of 16
  samples (effective 256); additive composite into the scene target.
- **Ordering with SSAO: AO first, then shafts**, so shafts are not darkened by occlusion.

## Risks / Trade-offs

- [Shafts through clouds that are part of the sky dome] -> mask uses brightness too, so dark clouds block.
- [Cost at 3440 wide] -> half-resolution passes; sample count slider.

## Implementation notes (tasks 1.1-3.1)

- **Sun data (1.1, 1.2)**: the backend projects FrameParams' afSunDiscDir (the visible disc) through afViewProj with
  w = 0. Visibility = on-screen fade (full inside the screen, zero at 0.6 of the screen beyond its edge) x horizon
  fade (the disc's last ~3 degrees, z < 0.05) x (sun intensity > 0). Behind the camera, below the horizon, at night
  and in interiors W_ApplySunShafts records nothing and the overlay reads "idle". The debug view (iSunShaftDebug 1)
  draws the shafts alone with a ring at the projected position; the ring sat where the glow leaves the tower top at
  Weye and on the rock hiding the sun in the Great Forest (checked by eye).
- **Passes (2.1)**: the mask reads the world depth and the scene colour directly rather than the depth pyramid (one
  half-resolution pixel takes the sky share of its 2x2 depths times the brightness of their average colour, clamped
  at 4, times a falloff of radius 0.5 viewport heights around the sun, cubed, so the source stays near the sun and
  occluders cut it into beams instead of a haze over the whole sky). Two radial blur passes of iSamples taps
  (decay 0.96 in the first), then an additive composite of 8 x blur x sun colour x sun intensity x visibility x
  iSunShafts. The pass runs after height fog or the volume, so occlusion does not darken it, and is off while
  volumetric lighting runs.
- **Settings (2.2)**: iSunShafts (percent, 0 = off), iSunShaftLength (percent of the way to the sun), iSunShaftSamples
  (taps per pass), iSunShaftDebug; the first three and the debug view in the F10 overlay ("Sun shafts"); a Video menu
  row "Sun Shafts" (Off, 50, 100, 150, 200%). The profile and the benchmark summary gain `gpu_fx_shafts`.

Checks (measured; one run each, 60 fps cap, the user's window at 3024x1834, sun shadows High, volumetric off, sound
off):

- Weye, 7:00, clear, facing the sun behind the Imperial bridge tower: beams fan out from behind the tower and over its
  top; mean luma +7.5 at 100% and +14.4 at 200% against off, mostly a warm glow over the sky around the sun.
- Great Forest, 7:00, the sun behind a rock with sky at the top right: faint streaks from the sky toward the sun.
  Turned away (angle 270): no frame recorded a pass, at 100% and at 200%.
- Cost at Weye (one run; Mac on the charger at 100% at the start, on battery by the end, so the GPU total drifts
  within the run): fx_shafts 0.63 ms at 100% and 0.59 ms at 200% (same work), 0 with intensity 0; of 4684 frames the
  955 with a pass all fell while the intensity was above 0. In the Great Forest it measured 0.40 ms. The ms limits
  are verified in measure-render-costs.

Not covered: the Video menu row is checked by eye in task 3.2 (the harness cannot open the menu); sunset colour and
clouds blocking the sun are left to that check too.

Combining with volumetric lighting was considered during this change and left as the research decided (decision of
2026-12-13): the shafts stay off while the volume runs. Worth revisiting later: the volume leaves the sky untouched
(add-volumetric-lighting task 2.2), so the beams across the sky from the sun disc, which only these shafts draw, are
not covered at High and above; the cost of both together would be about 0.7-0.9 ms [estimate, from the two basic
cost checks].

Stronger beams (2026-12-13, after the user's look at the demo): the first version spread the source over the whole
sky and read as a warm haze. The tighter falloff above with a gain of 8 (measured at Weye, one run): mean luma +5.8
at 100% and +10.7 at 200% against off, p99 +40 / +66, with distinct beams over the tower's top. Squaring the shafts
in the composite for contrast was tried and dropped: the blurred values sit far below 1, so it hid the effect.
