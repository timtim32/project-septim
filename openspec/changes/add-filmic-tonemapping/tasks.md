# Tasks

## 1. Hook

- [ ] 1.1 Identify the final combine pass in HDRShader::Render and its inputs (scene, adapted luminance, bloom); verify by replacing it with a pass-through that the image only loses tonemapping
- [ ] 1.2 Add the Device tonemap call and route mode 1/2 to it; verify mode 0 is pixel-identical to before

## 2. Curves

- [ ] 2.1 Implement ACES and AgX with exposure bias and white point; verify the sunset sky keeps gradation
- [ ] 2.2 Add iTonemap:Display, overlay controls and a Video menu row; verify the values persist and Bloom mode ignores them

## 3. Finish

- [ ] 3.1 Document the settings in README.md and the settings comment block; verify every setting name matches the code
- [ ] 3.2 Final check on the ultrawide window: sunset bridge and noon market in modes 0/1/2, interiors (Vilverin) included
