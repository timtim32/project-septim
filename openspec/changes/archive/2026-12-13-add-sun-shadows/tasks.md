# Tasks

## 1. Spike

- [x] 1.1 Render one cascade from the engine with an ortho light camera and the depth-only pass list; show it in a debug view on Save 9 and record the caster counts and CPU time in design.md

## 2. Cascades

- [x] 2.1 Add stable fitting, the cascade array and the quality presets; verify no shimmer when walking and turning at City Isle
- [x] 2.2 Add caching and quantised sun steps with cross-fade; verify with the benchmark suite that cached cascades cost nothing in frames they are not redrawn
- [x] 2.3 Sample the cascades with PCF (PCSS in cascade 0 on ultra) in the replacement SLS shaders, sun term only; verify shadowed areas keep the ambient colour
- [x] 2.4 Combine the contact shadow term (add-contact-shadows) with the cascades for the sun term only on the replacement SLS pixels (a per-pixel record the receivers write and the contact shadow composite reads, see design); verify a pebble in a wall's shadow is not darker than the shadow
- [x] 2.5 Cast trees with their crowns: SpeedTree branches, fronds and leaves in the cascades' depth pass (alpha-tested leaf cards), replacing today's branch exclusion; verify at City Isle that a tree's shadow shows the crown and no bare branch skeleton

## 3. Integration

- [ ] 3.1 After extend-replacement-shaders has landed and with 2.5 done, shadow the terrain's sun hook with the cascades, then turn off actor shadow passes and the canopy mask in exteriors with sun shadows on; verify one shadow per NPC and none doubled, and unchanged interiors
- [x] 3.2 Add quality, distance, softness and the cascade debug view to the ini, overlay and Video menu; verify quality 0 equals the original image

## 4. Finish

- [x] 4.1 Record a basic shadow cost per preset from one short City Isle smoke run (presets switched within the run, machine state noted; the ms limits are verified in measure-render-costs) and document the settings in README.md
- [ ] 4.2 Final check on the ultrawide window: City Isle 16:00, Market District noon, Great Forest morning, dusk, night, interior
