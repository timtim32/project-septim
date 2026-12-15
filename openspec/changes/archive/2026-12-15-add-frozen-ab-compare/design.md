# Design

## Context

See proposal.md, Why, for the inventory of the clocks and per-frame inputs. The constraints that shape the design:
- **One clock for the world.** Main.cpp's frame start calls `appTimer.UpdateHiRes()` (BSTimer.cpp, VIBLIVION) and hands
  `appTimer.fDelta` to the calendar, the player, Havok, the process manager, `TES::UpdateCellAnimations` (which also
  advances `fCellAppTime`, wind and the sky) and `BSTreeManager::Update`. The shader timer (`ShaderTimer`, Main.cpp)
  returns `GetSeconds()` (= `fDelta`), the game hour in seconds, or `GetTime()` (`iLastTime`, ms). FaceGen reads
  `iCurrentFaceGenTime - iLastFaceGenTime`, which `UpdateHiRes` sets from `GetTickCount` whatever the delta.
- **Renderer inputs per frame.** The lens pass's grain seed is `m_uiSerial % 4096` (VkPost.cpp); the volumetric
  jitter is Halton of `(f.uiFrame & 15) + 1`, blended into a history with weight 0.1 while
  `m_uiVolFrame + 1 == f.uiFrame` (VkVolumetric.cpp).
- **Things that settle.** Sun cascades 2 and 3 redraw every 4 and 8 frames (Main.cpp `kauiEvery`, `kauiPhase`); the
  sky occlusion reprojects last frame's term; the volumetric history converges geometrically. HDR eye adaptation moves
  with the frame delta (HDRShader.cpp, pass 11), so it stands still with the world.
- **Commands** run on the game thread at the frame's safe point and stay pending through `kPoll` (Commands.cpp).
  `set` already replies only after the value was drawn and lazily built pipelines are idle (`applied_frame`). Probe
  captures (Probes.cpp `Capture`) read a rectangle of every probe buffer from a frame drawn with probe mode complete.
  `shot` writes `Shots/shot-<frame>.png`.
- **GPU times** come from timestamp queries per pass category (VkProfile.cpp), written to VkProfile.csv only when
  profiling was configured at start (`Display:bVkProfile=1`). Probe mode changes timings (render-probes design).

## Goals / Non-Goals

**Goals:**
- A frozen frame is bit-identical frame after frame in every probe buffer, `final` included.
- `ab` measures only the setting: same world, same camera, same exposure, settled frames.
- No cost and no change in behaviour while nothing is frozen and no `ab` runs.

**Non-Goals:**
- Frames as images over time (the dropped `seq`; `temporal` gives the numbers).
- Comparing across runs or builds; GPU cost beyond the buckets VkProfile already has (measure-render-costs).
- Freezing during load screens, menus or with MSAA on (probes need a single-sample world target).
- An F10 control for the hold.

## Decisions

### D1. The hold is in BSTimer, not in fGlobalTimeMultiplier or Disable
`BSTimer::SetHold(bool)` (VIBLIVION). While held, `UpdateHiRes` sets `fDelta` to 0, leaves `iLastTime` as it was and
sets `iLastFaceGenTime = iCurrentFaceGenTime` without reading the tick count. On release it moves `iFirstTime` on by the
held milliseconds (as `Enable` does), so `GetTime()` and FaceGen continue where they stopped. Every consumer listed in
Context then stops with no change of its own: calendar and sun, weather transitions, AI, player, physics, animation,
particles, wind, SpeedTree, water and sky shader time, eye adaptation.

Alternatives:
- `fGlobalTimeMultiplier` 0. Rejected: `GetTime()` and FaceGen keep running (water ripples and faces move).
- `BSTimer::Disable`. Rejected: while disabled `iLastTime` holds a difference, so the water's `GetTime()` jumps.
- Menu mode. Rejected: menu mode changes what is drawn and updated (menu background, `ForceBowHold`).

Console commands still run and act directly (`set gamehour to 13` changes the calendar; `Sky::Update(0)` recomputes
from it). Task 1.1 verifies this; if the sky does not follow, `freeze world` runs one frame with the hold off after a
console command.

Found while implementing (task 1.3): two more clocks and a redraw cadence. The water replacement's time
(`WaterParams::fTime`, Main.cpp) counted real seconds; it now stands still while `appTimer` is held. The sun's cascades
2 and 3 (every 4 and 8 frames) and the point-light shadow faces (every `kPshEvery` frames) are redrawn on a cadence; a
frame with a redraw differs from one without (period-4 changes in `world`, 20 more draws), so while held every cascade
and face is redrawn every frame. Cost: about 0.3 ms GPU in the "other" bucket while held, nothing otherwise.

### D2. Renderer inputs held through the RHI
`rhi::Device::SetWorldFrozen(bool)` (no-op default, front-end Emit, `W_SetWorldFrozen`). While frozen the lens pass's
seed stays at the value of the freeze frame, and the volumetric jitter index stays at its value; the history check
(`m_uiVolFrame + 1 == f.uiFrame`) still uses the real frame counter, so the history keeps blending and converges to the
one jitter. User's choice: hold both, so every frame is identical rather than averaging over the 16-frame cycle.

### D3. Command shape: `freeze world` / `unfreeze world`
World-control's verbs take `world` as a reserved target, checked before reference lookup (as `all` is for `unfreeze`).
User's choice over a separate `pause` or `hold` verb. `unfreeze all` stays actors only. `freeze world` on a held world
succeeds and changes nothing; the reply gives `world_frozen` and the frame it took effect. `state` gets `world_frozen`,
the status line shows "world frozen". A load (`EV_LOAD` "load started", a save load or `coc`/`cow` through a load
screen) releases the hold with an event, so a load never runs with a zero delta.

### D4. `ab` is one game-side command on the probe captures
`ab Section:Key A B [--region R] [--buffers B,...] [--eps E]` is an entry in Probes.cpp's table, pending through its
phases:
1. Refuse a setting whose `applies` is not `live`, a value the setting cannot take, MSAA on, or no world. Remember the
   value, the hold and probe mode.
2. Hold the world (D1, D2) if not held.
3. For A, then B: set the value (the `set` path, waiting for the drawn frame and idle builds), then settle (D5),
   capture the region's buffers and take a shot.
4. If profiled, timing (D6).
5. Restore the value, then the hold and probe mode as they were.

Default region `full`, default buffers `world,final,depth`, any probe buffer by name. A failure in any phase restores
step 1's state and fails with the phase's reason.

### D5. Settle: two identical captures in a row, flickering pixels left out
After the set's reply the command captures the region one capture after another until two consecutive captures are
identical in every requested buffer, at least 16 frames after the value was drawn, at most 300 frames.

Measured while implementing: a held frame is not bit-identical everywhere. Contact shadows flip about 450 pixels of
`contact` at random from frame to frame (not the dispatch order: a barrier between the dispatches and a cleared image
changed nothing), which shows in about 1000 `world` and 900 `final` pixels by up to 5e-5; with them off, 3 pixels of an
alpha-blended fern remain. User's choice: measure the noise rather than fix contact shadows here. A pixel that goes
back to a value it had before (a flicker, not a convergence) is unstable: it is left out of the settle test and of the
statistics and counted per buffer (`unstable`). The reply gives
`settle_frames` per side and `settled: false` if the cap was hit (the numbers are still given). Alternative: a fixed
frame count. Rejected: the volumetric history and sky occlusion converge at rates that depend on the scene.

### D6. GPU ms only when profiled, with probe mode off
When the run was started with `Display:bVkProfile=1`, VkProfile keeps the last 512 frames' rows in memory as well as
writing the CSV (`rhi::Device::GetProfileRows`). `ab` turns probe mode off for timing and takes four windows of 60
frames, A B A B (the setting switched and settled between), so a GPU clock change during the command falls on both
sides; it reports each bucket's median for A and B and their difference. Without profiling it reports
`gpu: "not profiled"`. User's choice over profiling every run or leaving cost out.

### D7. Statistics per buffer
For each buffer and each pixel of the region present in both captures: scalars compare as numbers, colour buffers
(`world`, `final`) as the largest per-channel difference, `draw` and `cascade` as changed or not. Reported: `mean_abs`,
`max_abs`, `changed_pct` (difference above `--eps`, default 0, so the determinism check is exact), `bbox` of the changed
pixels or null, `absent_a`/`absent_b` counts (pixels with no value on one side, for example `contact` with the effect
off) with their reasons. The reply's top level has `setting`, `a`, `b`, `region`, `frame_a`, `frame_b`, `buffers`,
`gpu` and `composite` (path), so `expect ab.buffers.contact.changed_pct < 5` works as it is.

### D8. Composite of the final image, written by vibctl
The command's shots of A and B are cropped to the region by vibctl, which writes `ab-<frame>.png` next to them: A, B
and the per-pixel difference amplified (x8, clamped) side by side, through `imagediff.py --composite OUT` (sips to BMP
and back, as it reads today). User's choice: the final image only; the other buffers are numbers.

### D9. Exposure held
HDR eye adaptation follows the frame delta (Context), so with the hold A and B are drawn at the same exposure and
`final` differences come from the setting. User's choice over letting B adapt. `world` is before the tonemap and is
not affected either way.

## Risks / Trade-offs

- [A setting change rebuilds pipelines; the first frames after it differ.] → `set` already waits for idle builds; the
  settle (D5) needs two identical captures after that.
- [Some effect keeps changing although the world is held (a counter not found here).] → Task 1.3 runs `temporal` over
  the full screen for every buffer; any changing buffer is named and held the same way before `ab` is built.
- [Held exposure hides a brightness change that adaptation would undo.] → `world` (pre-tonemap) shows the change; the
  README says so.
- [A long hold with a zero delta upsets something on release (AI timers, physics).] → The release rebases the timer;
  task 1.1 releases after 60 s and checks NPCs move and no warning events.
- [Full-screen captures every settle frame are slow (about 44 MB each, render-probes D5).] → The settle reads only the
  requested buffers; a full-screen `ab` is still a few seconds, which is fine for a check.
- [GPU timings in a held world are not those of a moving one.] → They compare A with B in the same frame, which is the
  question `ab` answers; absolute cost stays with bench.py.

## Migration Plan

None: development builds only (`VIBLIVION_DEV_TOOLS`). The BSTimer hold and the RHI calls compile in every build but
are only called from the dev tools; with no hold the frame is unchanged.
