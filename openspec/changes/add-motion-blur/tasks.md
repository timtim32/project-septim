# Tasks

## 1. Velocity

- [ ] 1.1 Use the current and previous view-projection from FrameParams and add a cut flag; verify a velocity debug view while turning
- [ ] 1.2 Implement the reprojection velocity pass from the depth pyramid; verify still camera gives zero velocity

## 2. Blur

- [ ] 2.1 Implement the velocity gather blur in the post stage with the first-person mask; verify the weapon stays sharp
- [ ] 2.2 Add strength (default 0) and samples to the overlay; verify 0 records nothing and fast travel gives no blurred frame

## 3. Finish

- [ ] 3.1 Document the settings in README.md and the settings comment block; verify every setting name matches the code
- [ ] 3.2 Final check on the ultrawide window: fast turns at 30 and 120 fps caps, fast travel, weapon drawn
