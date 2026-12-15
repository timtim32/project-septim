# Tasks

## 1. Spike

- [x] 1.1 Build the inject and integrate passes with sun only and a slice debug view; verify shafts in the Great Forest with the sun behind the camera and record a basic cost in design.md (one run, machine state noted)

## 2. Volume

- [x] 2.1 Add temporal reprojection with jitter; verify no banding and no ghosting when turning quickly
- [x] 2.2 Add the palette lock and the hand-over to the analytic height fog at fog-far; verify the horizon and fog wall are unchanged
- [x] 2.3 Add SH ambient in-scattering and, at Ultra, point lights; verify Lake Rumare at dawn and a torch in Vilverin
- [x] 2.4 Switch height fog's pass and sun shafts off while the volume is on; verify no doubled fog or shafts

## 3. Finish

- [x] 3.1 Add quality, density, scattering, anisotropy, local light strength and the debug view to the ini, overlay and Video menu; record a basic cost per quality (one run each, machine state noted; the ms limits are verified in measure-render-costs, including the 1.5 ms Ultra limit) and document the settings in README.md
- [ ] 3.2 Agent check on the ultrawide window, written as `toolchain/tools/checks/volumetric-lighting.chk`: Great
  Forest at 7 h, Lake Rumare at 6 h, noon, rain, 23 h, an Oblivion plane, Vilverin, and quality 0. Per spot: `ab`
  quality 0 against the default; the horizon and fog wall `region`s unchanged (palette lock); temporal variance over
  30 held frames (`freeze world`) low, so no flicker; a fast `cam` turn gives no trails (variance after the turn as
  before it); quality 0 equals the original image. Shots in `build/macos/review/add-volumetric-lighting/`. The look
  by the user moved to review-with-user.
