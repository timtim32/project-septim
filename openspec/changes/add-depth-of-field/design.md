# Design

## Context

See proposal.md. The post stage runs after the first-person pass cleared and rewrote depth, so world depth must be
saved earlier. Pixels the first-person pass drew have depth below 1 right after that pass, which gives the
first-person mask. By the post stage that depth is gone (measured 2026-12-15: the depth buffer the pyramid was built
from reads exactly 1.0 everywhere there, weapon pixels included): the refraction normals and image-space passes move
depth between render target groups (AttachDepthStencilBuffer, StretchRect) in between, so the mask is taken right
after the first-person pass instead (user's choice, 2026-12-15).

## Goals / Non-Goals

**Goals:** gather-based DoF on the shared depth pyramid. **Non-Goals:** bokeh shapes, near-field (foreground) blur
beyond the first-person mask.

## Decisions

- **World depth from the depth pyramid** (linear view z, requested when DoF is on), which already exists for other
  effects; no separate copy.
- **Circle of confusion from linear depth, half-resolution separable gather blur, full-resolution composite** with
  the CoC as blend weight. CoC = clamp((z - focus) / transition, 0, 1): none up to the focus, full at focus +
  transition. The largest radius is strength x (half height / 90) half-size texels (8 at 1440 lines and 100%); each
  gather direction takes 16 taps spread over the centre's own radius.
- **First-person mask snapshot**: `rhi::Device::CaptureFirstPersonMask`, called by Main::DrawWorld right after the
  first-person draw (FinishAccumulating) while DoF is on, turns the bound depth's pixels below 1 over the viewport
  into an R8 image of the viewport's size; the post stage reads it (frame-stamped) and gives those pixels CoC 0. The
  post stage no longer reads the depth buffer itself.
- **Dialogue focus distance from the menu's target reference** (view depth from camera to its head bone; the dialogue
  menu's speaker, else an open barter menu's merchant when it is an actor), eased in log space with a 0.15 s time
  constant (about 95% in half a second). The transition scales with the focus (transition x focus / iDOFFocus), so a
  speaker 95 units away gets a 285-unit transition and the shop behind blurs; with a fixed 24000-unit transition
  nothing within a room would blur.
- **Cost bucket**: the mask and the passes are timed as `fx_dof` (VkProfile.csv `gpu_fx_dof`, bench.py and vibctl
  `ab`), added after `fx_ssr`.

## Risks / Trade-offs

- [Haloing of sharp foreground over blurred background] -> gather weights reject samples nearer than the centre.
- [Two depth effects at different points] -> one depth pyramid, documented order.

## Verification (2026-12-15)

Two vibctl runs from Save 9 (City Isle, the smoke save; the newest save, Save 10, is inside Anvil Castle and has no
distant view), 60 fps cap, sound off, profiler on, on mains power (battery full). Numbers: measured.

- Depth read by the post stage (iDOFDebug 1) against the depth pyramid's own view (iDepthPyramidDebug 1), with the
  passes after DoF off: identical at 3024x1834 and at 3024x1296 (21:9), max difference 0 across the full width.
- First-person mask (iDOFDebug 2): exactly the sword, hand and sleeve (5.4% of the frame); on those pixels 98.9% are
  unchanged between DoF off and on (the rest are edge pixels of the sword's idle sway between the two captures).
- Distant blur, City Isle at 21:9 (`vibctl ab Display:iDOF 0 1`): 35% of the frame changes, all in rows 0-602 of 1296
  (distance and sky); the near bridge and ground do not change. The screen edges change less only where the view is
  nearer (left band's depth view mean 147/255 against 175 in the centre).
- Dialogue focus (mode 2, Rochelle Bantien, Market District): RHI.log "dialogue focus on 00022BB3 at view depth 95",
  "ended, back to 8000" when the menu closed. Detail (mean luma gradient, half-size shot): face 4.04 and shirt 5.05
  in off, mode 1 and mode 2 alike; background 40.4 -> 7.3 and 22.6 -> 6.6 in mode 2. The barter branch was not
  opened in game (no barter menu could be driven from vibctl); it shares the code path after the target lookup.
- Mode 0 records nothing: gpu_fx_dof 0.000 and, with SSAO off, gpu_fx_depth 0.000.

Basic cost (measured, one run each, median of 120 frames per side, 60 fps cap so the GPU clocks down; verification
against a limit moves to measure-render-costs; a total below the sum of the buckets is the GPU clocking down at the
cap):

| window | gpu_fx_dof | depth pyramid it requests | total |
|---|---|---|---|
| 3024x1834, SSAO on (pyramid already built) | 0.392 ms | 0 | +0.383 ms |
| 3024x1296 (21:9), SSAO off | 0.277 ms | 0.078 ms | +0.228 ms |
