# Proposal

## Why

The Video menu (SettingsPage) looks untidy and breaks down on smaller canvases. A menu run on 2026-12-17 (Save 9,
Lighting and Effects tabs, measured with `vibctl shot`) found:
- The frame is a near-fixed width (`clamp(canvas - 160, 1480, 1500)`, SettingsPage::Layout). Whatever does not fit is
  shrunk or grown as one picture by InterfaceManager::QMenuFit, so text and controls change size with the canvas.
- At a 1280x960 canvas with UI Scale 150% the frame height drops to its 480 minimum: a wide strip showing five rows,
  with free screen space above and below it.
- The description panel is empty until the mouse hovers over a row, so half the frame is blank parchment.
- Slider rows put their value to the right of the track, while choice rows centre it between the arrows. The value
  column does not line up.
- The scroll bar touches the right arrows. The footer buttons are spread unevenly (Defaults and Revert in the
  middle, Return on the far right, Apply appearing between them).
- Some values are raw numbers a player cannot read, for example "Range 13474".
- The focus highlight and the mouse can mark two different rows.

The next change, add-player-options, adds a Gameplay page and a master switch on the same building block. The layout
should be fixed first, so the new rows arrive in their final form.

## What Changes

- **New layout from the canvas.** The frame, list, description panel and footer are sized as proportions of the
  canvas, within minimum and maximum sizes. The menu no longer relies on QMenuFit shrinking a fixed frame. Text keeps a
  minimum readable size, and the list uses the screen's height (more rows) before it shrinks the text.
- **Spacing in one place.** Padding, the gap between rows, the gap between list and scroll bar, and the gap
  between list and panel are named constants, not numbers spread through the code.
- **One value column.** Choice rows and slider rows show their value at the same place.
- **A footer bar.** Defaults and Revert on the left, Apply (when shown) and Return on the right, at fixed positions.
- **The description panel is never empty.** It describes the row with the focus, or the first row of the tab when
  nothing has the focus.
- **Readable values.** Rows that show raw engine numbers get names or units (for example the sun shadow range).
- **Focus follows the mouse.** The highlighted row is always the row the mouse is on, or the pad's focus when the pad
  is used.
- **Same art.** The menu keeps the game's own parchment, arrows, selection bars, buttons and font. No new art
  is added.

Visual goal and how to verify it in game: open Options > Video on the Lighting tab (the longest tab) and the Effects tab,
from Save 9 at City Isle. Compare shots against the 2026-12-17 shots at three settings:
- the native window (3024x1834 on this Mac);
- a 1280x960 canvas, set with the Resolution row and Apply, because the macOS window keeps its size;
- the 1280x960 canvas with UI Scale 150%.

At each, the list and panel sit side by side, the value column lines up, the panel shows a description, the footer
buttons are evenly placed and, at UI Scale 150%, at least nine rows are visible. On the ultrawide window
(3440x1378, the user's ini) the frame does not stretch, and nothing is cut off.

## Capabilities

### New Capabilities
- `settings-page`: the look and behaviour that every SettingsPage menu shares. This covers layout from the canvas,
  spacing, the value column, the footer bar, the description panel, and focus with mouse and pad. It is owned
  separately from the Video menu, so the Gameplay page from add-player-options gets the same look.

### Modified Capabilities
- `video-settings-menu`: its Look and Description panel requirements move to `settings-page`, and the menu now
  refers to them. The menu's row-value texts change to readable names or units where they showed raw numbers.

## Impact

- Code: src/Oblivion/Interface/SettingsPage.cpp and .h (Layout, the generated XML, focus handling), and
  src/Oblivion/Interface/Menus/VideoMenu.cpp (value texts). InterfaceManager::QMenuFit is no longer used by settings
  pages.
- A mod's own video_menu.xml still replaces the generated menu (the "Modded menu file" requirement is unchanged).
- vibctl `ui` commands find tiles by name and text, so the check files keep working. Tile positions change.
- Switch and Steam Deck: the layout also applies at the handheld canvas and must stay readable there.
