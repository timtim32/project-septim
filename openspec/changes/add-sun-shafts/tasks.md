# Tasks

## 1. Sun data

- [x] 1.1 Derive the sun screen position, visibility and colour from FrameParams; verify by drawing a debug dot at the position in the overlay
- [x] 1.2 Add Device::ApplySunShafts with params (front Emit, W_ method); verify it builds and skips when visibility is 0

## 2. Shaft passes

- [x] 2.1 Implement mask, two-step radial blur and additive composite at half resolution; verify beams in the Great Forest
- [x] 2.2 Add iSunShafts, length and samples to the overlay and an on/off Video menu row; verify intensity 0 records no pass and record a basic cost (one benchmark run, machine state noted; the ms limits are verified in measure-render-costs)

## 3. Finish

- [x] 3.1 Document the settings in README.md and the settings comment block; verify every setting name matches the code
- [x] 3.2 Agent check on the ultrawide window, written as `toolchain/tools/checks/sun-shafts.chk`: the Great Forest at
  7 h facing the sun (`cam` heading toward the sun from FrameParams) and turned 180° away, 23 h, and an interior.
  Facing the sun, `ab` intensity 0 against the default gives brighter streaks along `line`s from the sun position;
  turned away, at night and inside, `events`/the status show no pass recorded and `ab` gives no difference. Shots in
  `build/macos/review/add-sun-shafts/`. The look by the user moved to review-with-user.

  Verified (2026-12-15, sun-shafts.chk, the volume off): facing the 7:00 sun in the Great Forest the shafts change
  39% of `world`; turned away, at 23:00 and in Vilverin 0% (no pass drawn). Shots in build/macos/review/add-sun-shafts/.
