# Tasks

## 1. Spike

- [ ] 1.1 Render one cascade from the engine with an ortho light camera and the depth-only pass list; show it in a debug view on Save 9 and record the caster counts and CPU time in design.md

## 2. Cascades

- [ ] 2.1 Add stable fitting, the cascade array and the quality presets; verify no shimmer when walking and turning at City Isle
- [ ] 2.2 Add caching and quantised sun steps with cross-fade; verify with the benchmark suite that cached cascades cost nothing in frames they are not redrawn
- [ ] 2.3 Sample the cascades with PCF (PCSS in cascade 0 on ultra) in the replacement SLS shaders, sun term only; verify shadowed areas keep the ambient colour
- [ ] 2.4 Sample the contact shadow term (add-contact-shadows) in the replacement SLS shaders for the sun term only, combined with the cascades, and skip the contact shadow composite on those pixels; verify a pebble in a wall's shadow is not darker than the shadow

## 3. Integration

- [ ] 3.1 Turn off actor shadow passes and the canopy mask in exteriors with sun shadows on; verify one shadow per NPC and none doubled, and unchanged interiors
- [ ] 3.2 Add quality, distance, softness and the cascade debug view to the ini, overlay and Video menu; verify quality 0 equals the original image

## 4. Finish

- [ ] 4.1 Record a basic shadow cost per preset in the benchmark scenes (one run each, machine state noted; the ms limits are verified in measure-render-costs) and document the settings in README.md
- [ ] 4.2 Final check on the ultrawide window: City Isle 16:00, Market District noon, Great Forest morning, dusk, night, interior
