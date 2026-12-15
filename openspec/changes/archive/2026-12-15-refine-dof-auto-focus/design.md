# Design

## Context

See proposal.md (Why). Mode 3 today (add-depth-of-field): a one-pixel GPU pass takes the median of nine linear depths
within +-0.012 of the screen centre and eases toward it in log space with a 0.15 s time constant, ping-ponging two 1x1
R32F images [verified]. The signed CoC is (z - f) / (f r) behind and the mirrored 1/z form in front, r =
iDOFTransition / iDOFFocus [verified], so the blur depends only on z / f. The post push constants are four vec4s
(frame, a, b, c) [verified]. The game picks the activation target every player update
(PlayerCharacter -> InterfaceManager::RefreshActivateREFR, pick length iActivatePickLength) and keeps pActivateRef and
the hit point pActivatePickLocation [verified].

Numbers used below and their labels: eye blur angle beta ~ pupil x |delta D| (published); eye depth of focus about
+-0.3 to 0.43 D at a 3 mm pupil (published, Campbell); accommodation latency 300-400 ms and near-to-far faster than
far-to-near (published); 70 units per metre (published, UESP); 4 mm pupil as the x1 reference (assumption); every
threshold and time constant chosen here is an estimate to be tuned in the smoke run.

## Goals / Non-Goals

**Goals:** mode 3 that rarely draws attention to itself: little blur unless something is really near or the player
looks at something near; no focus pumping; nothing blurred while the camera moves fast.

**Non-Goals:** eye tracking; bokeh shapes; a separate third-person focus (the crosshair target and centre area apply
as in first person); changing modes 1 and 2 or the dialogue look; tuning the near layer's gather (unchanged).

## Decisions

- **Eye CoC in diopters (mode 3, outside dialogue).** Blur diameter angle beta = k x 0.004 m x |70/z - 70/f| (z, f in
  view units, k = iDOFAperture / 100). As a radius in half-size texels: beta x P x H / 8, with P = afProj[5] (the
  vertical focal scale) and H the image height in pixels; divided by the largest radius R (from strength) it is the
  signed CoC, clamped to +-1 (far positive). The CPU folds the constants into one coefficient, so the shader does
  coc = clamp(K x (1/f - 1/z), -1, 1) on normalised depths. Alternative kept from add-depth-of-field (ratio model)
  is scale-invariant and is exactly what made mode 3 feel like a miniature; a capped ratio model was considered and
  rejected by the user. Strength keeps its meaning (cap on the largest blur), so a very near object cannot blow up.
- **Dialogue blend.** While a dialogue or barter speaker holds the focus, the CoC is mode 2's dialogue formula (far
  only: clamp((z - f) / (f r)), r = iDOFTransition / iDOFFocus); a weight w (CPU, eased with the existing 0.15 s
  constant) mixes it with the eye CoC, so opening and closing the menu fades between them. First implemented with
  add-depth-of-field's mode 3 formula, which also blurs in front of the focus: the focus is the head bone, so the
  face and shoulders lie just in front of it, and at the user's strength 72 the merchant's face blurred (measured
  below); mode 2 never had that near term. The dialogue target keeps its current path (no deadband, no dwell, 0.15 s log ease).
- **Focus target priority (CPU picks, GPU measures).** Dialogue speaker (unchanged) > activation pick point (view
  depth of pActivatePickLocation while pActivateRef is set, i.e. within pick length) > centre area. The pick point is
  sent as the target like the speaker; it is the exact hit on the object, so a door or item gets the focus rather than
  whatever lies just beside the crosshair. Alternative: the reference's bound centre (wrong for large objects).
  The game's pick is a sphere cast, so it can hit something beside the crosshair (measured in the smoke run: a tree
  trunk at the left edge 49 units away while the crosshair showed a tree at 2506) and the hit distance is laid on
  the centre ray. The focus pass therefore takes the pick only where one of the centre area's inner samples (within
  half its radius) lies within the deadband of it; otherwise the centre area decides.
- **Centre area.** 25 samples on a Vogel disc of radius 5% of the image height plus the centre, Gaussian weights
  (sigma half the radius); sky samples dropped; the target is the weighted median of the inverse depths (diopters).
  Under 25% of the weight on non-sky -> the sky fallback (iDOFFocus). The median ignores thin clutter (grass blades,
  edges) that the mean would follow; diopters because the blur is linear in them. Alternative: today's 9-sample
  median in a 1.2% area (too small, pumps on edges).
- **Steady focus (GPU state).** The focus state becomes one RGBA32F texel (focus, candidate, candidate time, spare),
  still ping-ponged. Deadband dead = 0.3 D / k (narrower at a larger aperture, so the blur a held focus leaves on the
  target stays about the same). Per frame: a target within dead of the focus drifts the focus slowly toward it
  (time constant 1 s, so it ends sharp without pumping); a target outside dead becomes the candidate, and the candidate
  time grows while new targets stay within dead of the candidate, else restarts; once it reaches the dwell (0.2 s) the
  focus eases toward the candidate with 0.18 s (near to far) or 0.25 s (far to near). The settle and the drift ease
  in 1/depth (diopters), as the eye accommodates and as the blur is linear: the first run eased in log depth (as the
  dialogue focus does) and took about 0.8 s from the hills to the ground at 261 units, most of it spent where the
  blur on the target hardly changed; in diopters the same switch is within 0.03 D about 0.5 s after the dwell
  [measured]. The dialogue speaker keeps add-depth-of-field's log-space 0.15 s ease. Alternative: real
  eye latency (0.35 s) before any move; rejected because the target visibly stays blurred each time.
- **Motion hold and fade (CPU).** Camera turn speed from the angle between this and the last frame's view forward
  over dt; move speed from the camera position change (jumps over 1000 units in a frame, such as doors and loads,
  count as a reset). Hold: turn speed above 60 deg/s sets a hold flag the focus pass obeys (focus and candidate
  frozen); it clears after 0.15 s below 30 deg/s. Fade: f = 1 - max(smoothstep(45, 150 deg/s, turn),
  smoothstep(150, 300 units/s, move)), eased down with 0.1 s and up with 0.4 s, multiplies the largest radius. Not
  applied while a dialogue focus is active. The passes keep running at fade 0 (the radius is 0, the composite blends
  nothing). The band follows the game's own speeds: walking is 90-130 units/s and running 3 + Athletics/100 times
  that (GamePlayFormulas::GetActorWalkSpeed / GetActorRunSpeed, fMoveCharWalkMin/Max 90/130, fMoveRunMult 3)
  [verified], so walking keeps the blur and a run fades it fully (first planned as 250-400, which left half the blur
  at a typical run of about 330).
- **Settings and overlay.** New iDOFAperture:Display, percent of a 4 mm pupil, default 300, range 25-1000, overlay
  row "Eye aperture" (mode 3 only uses it). iDOFTransition keeps its meaning for modes 1-2 and the dialogue formula.
  The overlay status names the focus source (dialogue, target, centre, sky) and shows held and fade.
- **Focus trace for verification.** iDOFDebug 4 copies the focus state to a host-visible buffer per frame slot (read
  when the slot comes round again, kFrames frames late) and the CPU logs focus, candidate, source, hold and fade to
  RHI.log at 10 Hz. The focus image is 2x1: its second texel holds the centre area's raw target, add-depth-of-field's
  9-sample median for comparison, the frame's target and the area's weight share on the world. Off in
  other debug values (no readback cost). This makes the "no pumping" and "settles in half a second" checks numeric.
- **Push constants.** The extra values fit the existing four vec4s: in auto focus the CoC pass and composite use
  pc.b.x = K and pc.b.y = the dialogue weight (the fixed focus and transition there are unused), and the focus pass
  uses the free pc.frame lanes for the deadband and the flags (1 hold, 2 dialogue speaker, 4 pick).

- **One mode (after the user's test).** iDOF: 0 off, any other value on (old 1-4 read as on), default 1. The
  non-auto CoC path, mode 4's fade and the CPU focus easing of mode 2 go; the shader always runs the auto path.
  Sky: the fallback is the far plane (1/f = 1/far, about 0 D), so looking at the sky only the near ground blurs.
  iDOFFocus goes. The dialogue blur keeps mode 2's shape with r = iDOFDialogueRange / 100 (default 300, the old
  default ratio 24000 / 8000; full blur at the speaker's distance x (1 + r)); iDOFTransition goes. Video menu: a
  function-backed row Off / Subtle / Strong; Subtle sets iDOF 1 and aperture 300, Strong 600; the row shows Strong
  for an aperture of 450 or more (the user's own tuning, 582, reads as Strong). Default on means about 0.64 ms at
  3024x1210 in normal play (measured above) instead of mode 4's nothing outside dialogue; the user chose that.

## Risks / Trade-offs

- [x3 still too subtle or too strong for the user] -> the aperture is live in the overlay; the smoke run reports the
  blur radius at the test views (measured) so the default can be moved with numbers.
- [Pick point on a grabbed or telekinesis object, or behind glass] -> use only pActivateRef (activatable, within pick
  length), never pTelekinesisRef.
- [Run-speed band] -> derived from the game's speed formula [verified]; the trace logs the camera speed so the band
  can be checked against a real run.
- [Held focus after a fast turn is stale] -> the blur is faded during the turn and returns over 0.4 s while the dwell
  and ease (about 0.45 s) catch up, so the stale focus is mostly hidden.
- [Dialogue blend could change the dialogue look] -> at w = 1 the CoC is bit-identical to add-depth-of-field's;
  checked at the merchant by comparing the dialogue frame's detail (background and face) with the values measured
  for add-depth-of-field.

## Migration Plan

Replaces mode 3's look in place; ini files keep working (iDOFAperture is new with a default). Rollback is a revert of
this change; add-depth-of-field must be archived first so the depth-of-field spec exists for this delta.

## Verification (2026-12-15)

Two vibctl runs from Save 9 (City Isle), branch rebased on main (130a6de), window 3024x1210 (2.5:1, the ultrawide
check), 60 fps cap, sound off, profiler on, user's ini (strength 28, focus distance 14247), aperture 300. Numbers:
measured (per region: share of pixels changed and mean absolute change of `final`, `vibctl ab Display:iDOF 0 3`,
world frozen).

- Looking into the distance (focus about 6000-11400 units): ruins 0% changed, hills and sky (rows 0-300) 0%, the
  bridge's far end 0.27% (mean 0.00001); the near ground (rows 1000-1210) 46% (mean 0.0082). Every changed pixel lies
  in rows 607-1210.
- Looking at the ground at 261 units (pitch 35): far shore (rows 0-300) 76% changed (mean 0.0085), the ground
  around the focus 20% (mean 0.0013).
- Focus timing, hills to the ground at 261: the 39-degree camera jump counts as a fast turn (hold for about 0.2 s),
  the 0.2 s dwell follows, then 649, 429, 348, 314, 292 units at 0.1 s steps (within 0.03 D after about 0.5 s).
- Slow sweep across the bridge posts (heading 60-90 degrees, 0.5-degree steps): add-depth-of-field's 9-sample median
  jumped by more than 0.1 D three times, the new centre area once, the focus never (per 0.1 s trace step).
- Quick turn (240 deg/s for 0.75 s, player camera): hold on throughout, fade 0.60 -> 0.19 -> 0.06 -> 0.00 within
  0.4 s; the focus stayed at 2791 while targets from 114 to 4368 passed; after the turn the hold released after
  about 0.2 s, the fade returned over about 1 s and the focus settled on the new target (558).
- Running (harness move 330 units/s): fade 0.26 after 0.1 s, then 0.00-0.03; walking (110): fade back to 0.84-0.93.
- Crosshair target: aimed at a reference within reach at the centre (71 units) the pick was the target; turned so
  the same reference was still picked but the centre showed 292 and 255 units, the centre area won (the pick gate).
- Dialogue (Rochelle Bantien, Market District, "dialogue focus on 00022BB3 at view depth 295", strength 28): mode 3
  against mode 2 changed 0.0025% of the frame (mean 1.4e-7). Closing the menu could not be driven from vibctl; the
  change back is the 0.15 s eased weight (not measured).
- Dialogue fix (user's test: NPCs blurry in mode 3 dialogue). Third run, user's ini (strength 72, aperture 582, focus
  24215, transition 23299), clear weather, Rochelle Bantien at view depth 83: with the old near term the face changed
  95% of its pixels against mode 2 (mean 0.0197, max 0.39) and the shirt 47% (mean 0.0047), while mode 2's face
  matched off exactly (0%) and the background behind was identical in both (0%). With mode 2's formula (shader
  hot-reloaded in the same run) mode 3 against mode 2: face 0%, shirt 0.0005%, whole frame 0.0001%.
- Weapon: the sword and hand region changed 1.0% (mean 0.00007) between off and auto focus.
- Cost: gpu_fx_dof 0.644 ms (off -> auto) and 0.212 -> 0.638 ms (mode 1 -> auto) at 3024x1210. add-depth-of-field
  measured 0.239 ms for auto at 1512x917; scaled by the pixel count (2.6x) that is about 0.63 ms [estimate], so the
  eye model, the wider area and the trace-free focus pass add no measurable cost.
- One mode (fourth run, user's ini with iDOF=3, strength 72, aperture 582; clear weather forced with fw 00038EEE;
  window 3024x1834): iDOF read back as 1. Sky view (pitch -35): the frame's target was the far plane (283409, no
  world in the centre area), rows 0-700 unchanged against off (0%), the whole frame 0.13% (bottom rows, near
  ground). Off records gpu_fx_dof 0.000 ms, on 0.811 ms. Merchant dialogue (Rochelle Bantien at view depth 294):
  face 0% changed against off, background 78% (mean 0.0070). The Video menu row could not be driven from vibctl;
  Off / Subtle / Strong was checked by the user in game ("werkt goed"), and the ini afterwards held iDOF=1 and
  iDOFAperture=582.
