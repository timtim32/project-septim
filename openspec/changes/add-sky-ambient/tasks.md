# Tasks

## 1. Spike

- [x] 1.1 Build the SH ambient from the weather colours and show it in a debug view (a lit sphere in the overlay) over a day on Save 9; record the colour mapping in design.md

## 2. Ambient

- [x] 2.1 Use the SH ambient in the replacement SLS shaders with the floor and strength; verify strength 0 equals the original image
- [x] 2.2 Apply reprojected AO to the ambient term only and skip marked pixels in the AO composite; verify no double darkening and no trails when turning
- [x] 2.3 Add the interior path with the cell ambient; verify Vilverin and a castle hall look nearly unchanged

## 3. Finish

- [x] 3.1 Add strength, ground bounce and the debug view to the ini, overlay and Video menu; document them in README.md
- [x] 3.3 Add a contrast setting that lowers the floor (down to half the flat ambient) and strengthens the variation by direction; ini, overlay, Video menu and README; verify strength 0 still equals the original image
- [ ] 3.2 Agent check on the ultrawide window together with sun shadows, written as
  `toolchain/tools/checks/sky-ambient.chk`: City Isle at 6, 12, 19 and 23 h, rain (`fw` a rain weather), an Oblivion
  plane (`coc` an Oblivion cell) and Vilverin. Per spot: `ab` strength 0 against the default gives the shaded sides
  lit in the sky's colour (mean hue of a shaded `region` moves toward the sky colour, not toward grey), no region
  brighter than the original by more than the floor allows at night, and Vilverin and the Oblivion plane nearly
  unchanged (mean difference under 2 %). Shots of each spot in `build/macos/review/add-sky-ambient/`. The look by the
  user moved to review-with-user.
