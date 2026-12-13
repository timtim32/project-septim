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
- [ ] 3.2 Final check on the ultrawide window: Great Forest morning, Lake Rumare dawn, noon, rain, night, an Oblivion plane, Vilverin, quality 0
