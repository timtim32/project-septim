# Tasks

## 1. Analytic height fog on the sky

- [x] 1.1 Check the design's assumption that the game does not apply its own distance fog to the sky dome. Read the sky pass's fog render state (`SkyShader.cpp`, `NiD3DRenderState` fog handling), or compare the dome with fog far changed in the overlay. Record the answer in design.md; if the dome is fogged, use `f` at the sky reach for sky pixels.
- [x] 1.2 Add `iHeightFogSky:Display` (0-100, default 100) to Main.cpp, the "Sky" overlay row in "Water & sky/Height fog", and a sky-share field in `HeightFogParams` (0 in interiors). Verify the row is live in F10 and the value persists in Oblivion.ini after a restart.
- [x] 1.3 In `VkHeightFog.cpp`, fog sky pixels along their ray: reach = fog far, no engine-fog subtraction, `F = 1 - exp(-share * tau)`, share in `afPrm[3]`, early `discard` kept when the share is 0. Update the file comment. Verify in one smoke run (City Isle, Save 9, 7:00, `fw 38eee`, 60 fps cap, sound off; volumetric quality 0, height fog density 100, Falloff 5076): Sky 0 shows today's edge along the ridge's tree line, Sky 100 shows none, and Falloff 600 leaves the sky above the ridge as today.

## 2. Volumetric lighting on the sky

- [x] 2.1 In `VkVolumetric.cpp` (`kVolApply`), give sky pixels the integrated volume at its far end with `f = 0`, `T' = T^share` and `L' = L * (1 - T') / (1 - T)` (`L * share` as T approaches 1). Pass the share in `vol.misc.x` and keep the `discard` at share 0. Update the file comment, which now says sky pixels are left alone. Verify in the same kind of smoke run with volumetric quality 3 and Falloff 5076: Sky 0 shows today's edge, Sky 100 shows none, and facing the low sun at dawn the glow stays (no purple or dark sky). If it turns purple, apply the design's fallback and note it in design.md.

- [x] 2.2 Give volumetric sky pixels the height layer beyond the volume as well: the layer's closed form from the volume's far end to fog far (the volume's layer extinction, falloff and base, no haze), in the weather's fog colour, behind the volume's light and scaled by the share. Verify in one smoke run (City Isle, rain `fw 38ef2` at 10:00, and clear at 7:00, volumetric quality 3, Falloff 5076, Sky 0 and 100): in rain the ridge shows no hard edge against the sky at Sky 100, and at dawn the sky still meets the hazed ridge with the sun glow kept. Record the result in design.md.

## 3. Tuning, docs and final check

- [x] 3.1 Settle the default sky share in one smoke run. Use City Isle at 7:00 with both passes and Falloff 600 and 5076, switching the share and passes with `SetNumericINISetting` within the run, with screenshots. Judge the zenith, the sun glow, the dawn horizon colour and the SSR water reflection of the sky. Record the chosen default and a basic cost (`gpu_fx_fog`, `gpu_fx_vol`, labelled measured, machine state noted) in design.md.
- [x] 3.2 Document `iHeightFogSky` in README.md next to the other height-fog settings: what it does, its range, and that 0 is the old sky. Verify the README entry matches the overlay row's name and range.
- [x] 3.3 Build (`ninja -C build/macos`) and do the final in-game check on the ultrawide window: City Isle at dawn, noon, night and in rain, Vilverin (interior: nothing changes), and Sky 0 (sky equals the image before this change). Verify no hard fog edge appears at any of them with Falloff 5076.

## Workflow follow-up

- Archive add-volumetric-lighting before this change, so the volumetric-lighting delta merges into an existing main spec.
