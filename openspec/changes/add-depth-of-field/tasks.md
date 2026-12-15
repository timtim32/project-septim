# Tasks

## 1. World depth

- [x] 1.1 Request the depth pyramid's linear depth when DoF is on and read it in the post stage; verify with an overlay debug view
- [x] 1.2 Detect first-person pixels from the depth right after the first-person pass (a mask snapshot the post stage reads; by the post stage the depth is gone, see design.md); verify the weapon mask in a debug view

## 2. Blur

- [x] 2.1 Implement CoC, half-resolution gather blur and composite for distant blur; verify the Lake Rumare view
- [x] 2.2 Add dialogue focus from the open menu's target with easing; verify with a merchant
- [x] 2.3 Add iDOF and its sliders to the overlay and a mode row in the Video menu; verify mode 0 records nothing

## 3. Finish

- [x] 3.1 Document the settings in README.md and the settings comment block; verify every setting name matches the code
- [x] 3.2 Final check on the ultrawide window: lake view, merchant dialogue, weapon drawn, 21:9 edges
