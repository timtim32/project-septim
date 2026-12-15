## 1. Menus by tile

- [x] 1.1 `ui list` / `find` / `click` over the top menu's visible tiles (tile booleans: 2 true, 1 false; a hidden
  tile's model is culled), positions from the tile's node plus x, y for tiles without locus
- [x] 1.2 `ui click` activates through `SetCurrentFocusTarget(tile, 0xFE1)` (the pad's A); `--mouse` clicks the centre
- [x] 1.3 Clicks wait for the menu's fade-in (`FADE_SHOWN`)
- [x] 1.4 `ui open` (pause, options, save, load, gameplay, video, audio, controls) and `ui close` (Return buttons)
- [x] 1.5 `click` re-points the cursor and flags it moving at the press
- [x] 1.6 README "Input", `ui-control.chk`

  Verified (2026-12-15, ui-control.chk, Save 9): pause, options and video by the route; Options by the mouse right
  after the pause menu opened; the Lighting tab by text and Detail by the mouse each show their own rows; Field of
  View's arrow 85 -> 90 and Revert back to 85; close from the video and audio menus back to the game. All pass.
