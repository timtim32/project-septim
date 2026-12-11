# Tasks

## 1. Post stage

- [ ] 1.1 Add PostProcessParams and Device::ApplyPostProcess (no-op default, front Emit, W_ method); verify it builds and does nothing when all effects are off
- [ ] 1.2 Call it from Main::DrawWorld after the image-space effects and before the interface; verify with the debug view of a trivial pass (invert colours) that only the world is affected
- [ ] 1.3 Add the scratch image and the ping-pong helper; verify a two-pass chain writes back into the target

## 2. FXAA

- [ ] 2.1 Port FXAA 3.11 to GLSL and add it as mode 1; verify edges smooth on the Weye fence
- [ ] 2.2 Add iPostAA:Display with an overlay combo and a Video menu row; verify the value persists after exit

## 3. SMAA

- [ ] 3.1 Vendor the SMAA area/search textures and licence; verify they load at start
- [ ] 3.2 Port the three SMAA passes and add them as mode 2; verify edges smooth with less blur than FXAA

## 4. Finish

- [ ] 4.1 Document the settings in README.md and the settings comment block; verify every setting name matches the code
- [ ] 4.2 Final check on the ultrawide window: Off/FXAA/SMAA comparison with MSAA off, AO still running, HUD text unchanged
