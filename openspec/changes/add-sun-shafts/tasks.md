# Tasks

## 1. Sun data

- [ ] 1.1 Derive the sun screen position, visibility and colour from FrameParams; verify by drawing a debug dot at the position in the overlay
- [ ] 1.2 Add Device::ApplySunShafts with params (front Emit, W_ method); verify it builds and skips when visibility is 0

## 2. Shaft passes

- [ ] 2.1 Implement mask, two-step radial blur and additive composite at half resolution; verify beams in the Great Forest
- [ ] 2.2 Add iSunShafts, length and samples to the overlay and an on/off Video menu row; verify intensity 0 records no pass and record a basic cost (one benchmark run, machine state noted; the ms limits are verified in measure-render-costs)

## 3. Finish

- [ ] 3.1 Document the settings in README.md and the settings comment block; verify every setting name matches the code
- [ ] 3.2 Final check on the ultrawide window: forest morning facing and turning away from the sun, night and interior
