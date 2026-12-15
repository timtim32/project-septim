# Tasks

## 1. World depth

- [x] 1.1 Request the depth pyramid's linear depth when DoF is on and read it in the post stage; verify with an overlay debug view
- [x] 1.2 Detect first-person pixels from the depth right after the first-person pass (a mask snapshot the post stage reads; by the post stage the depth is gone, see design.md); verify the weapon mask in a debug view

## 2. Blur

- [x] 2.1 Implement CoC, half-resolution gather blur and composite for distant blur; verify the Lake Rumare view
- [x] 2.2 Add dialogue focus from the open menu's target with easing; verify with a merchant
- [x] 2.3 Add iDOF and its sliders to the overlay and a mode row in the Video menu; verify mode 0 records nothing

## 3. Auto focus

- [x] 3.1 Add mode 3: centre focus on the GPU from the depth pyramid with easing, sky fallback and dialogue override; verify the focus follows near and far targets
- [x] 3.2 Add near-field blur for mode 3 (signed CoC, half-size near gather, composite); verify a near wall blurs while the hills are in focus and the weapon stays sharp
- [x] 3.3 Add mode 3 to the overlay, Video menu row and README; one smoke run with its cost

## 4. Default

- [x] 4.1 Add mode 4 (dialogue only, fading in and out) as the default, second in the Video menu, set by every preset; verify normal play records nothing and a dialogue still blurs

## 5. Finish

- [x] 5.1 Document the settings in README.md and the settings comment block; verify every setting name matches the code
- [x] 5.2 Final check on the ultrawide window: lake view, merchant dialogue, weapon drawn, 21:9 edges
