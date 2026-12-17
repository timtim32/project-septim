# Design

## Context

See proposal.md (Why) for the problems found in the 2026-12-17 menu run.

How the page works today (src/Oblivion/Interface/SettingsPage.cpp):
- **The canvas.** The interface canvas is 960 units tall in a landscape window. Its width follows the aspect ratio
  (InterfaceManager BaseCanvas), and UI Scale divides both. A 16:9 window at 100% is about 1707x960 units, at 150%
  about 1138x640, and 4:3 at 150% about 853x640. The window's pixel resolution does not matter, only its aspect and
  the UI Scale.
- **The XML.** The page builds its menu XML from a template string (the game's art: parchment, horizontal_scroll
  arrows and sliders, button_long, font 1). SettingsPage::Layout then writes the sizes into the frame's user traits.
- **The current layout.** The frame is `clamp(canvas - 160, 1480, 1500)` wide and `clamp(canvas - 140, 480, 820)`
  tall, the list is 60% of the frame, and rows are 46 apart. Whatever does not fit is shrunk as a whole by
  InterfaceManager::QMenuFit, which only does this for menus with an `sp_frame` tile at 100% and below.
- **The panel.** The description panel shows the hovered row (iHover), or nothing.
- **Focus and highlight.** These come from the tile system's focus and the page's own hover state. Mouse and pad can
  disagree, as seen in the run.
- **Tools that rely on the page.** vibctl `ui list/click/hover` finds tiles by name and text, and GamepadUI lists
  video_menu.xml among the PC layout files.

## Goals / Non-Goals

**Goals:**
- The layout is a pure function of the canvas size, so it can be checked with numbers for many canvases without
  showing each one.
- One place for every size and gap.
- The page keeps the same tile names and ids, so vibctl, the check files and GamepadUI keep working.

**Non-Goals:**
- New art, a new font or a new colour scheme.
- Changing the retail menus (pause, options, gameplay, audio, controls). Only SettingsPage pages change.
- Adding rows or tabs. That is add-player-options.
- Supporting portrait windows beyond what works today.

## Decisions

### 1. The layout is computed by one function from the canvas size
`SettingsPage::Layout` becomes a call to a pure function, `ComputeLayout(canvasW, canvasH, config)`. It returns every
rectangle: frame, tab bar, preset row, list, scroll bar, panel, footer slots, the value column's x and a fit factor.
Layout only writes those numbers into the tiles.

Why: the same function can be run for a matrix of canvases, with nothing drawn (decision 7), so the requirements in
`settings-page` are checked as numbers and not by eye.

Alternative considered: keep tuning the XML traits and clamps. That is how the current problems came about. The sizes
live in two places (XML and C++) and cannot be checked without drawing.

### 2. Three layout forms, then a bounded fit
The function tries the forms in this order and takes the first that fits the canvas at full size:
- **Wide:** list and panel side by side. The panel gets what is left after the list, between a minimum and a
  maximum width. The frame has a largest width (about 1600 units) and is centred, so an ultrawide window does not
  stretch it.
- **Compact:** list and panel side by side with the panel at its minimum width and the label column narrowed to the
  longest label actually present on the page. Today it is fixed for "Screen-Space Reflections".
- **Stacked:** the list takes the full frame width and the panel becomes a strip of up to three lines between the list
  and the footer.

If even the stacked form is too wide (4:3 at 150% needs about 920 units for label plus controls, against 853), the
whole frame is scaled by `fit = max(0.8, available / needed)`. The page sets this factor itself, in a hidden `sp_fit`
tile. As built, QMenuFit stays the one place that applies a menu's scale (model, picking, scissors), but for a menu with
`sp_fit` it returns the page's factor instead of measuring the menu.

The frame's height is the canvas height minus the margins. There is no 820 cap at 100% and no 480 floor that flattens
the frame. The list shows `floor(listHeight / rowPitch)` rows. At 16:9 and 150% that is
(640 - margins - tabs - preset - footer) / 46, which gives 9 or more rows with the margins below.

Alternative considered: always stacked, like a console menu. Rejected, because on 16:9 at 100% there is plenty of room
and the side panel reads better.

### 3. One metrics table
Every size and gap is a named constant in a single `kMetrics` struct at the top of SettingsPage.cpp:
- the frame margin (about 40) and the inner padding (about 24);
- the row pitch (46) and the indent of child rows (34);
- the gap between list and scroll bar (about 16) and between scroll bar and panel (about 32);
- the size of the arrows and the width of the value box;
- the footer height and the size of a footer slot;
- the minimum and maximum width of the panel, and the largest width of the frame;
- the fit floor (0.8).

The XML template keeps only trait references to these numbers, filled in through `Replace`. It holds no literal sizes.

### 4. Value column: slider values sit where choice values sit
Every row's control area has the same shape: left arrow, value box, right arrow, at fixed x positions from the
metrics. A choice row shows its value text in the value box, as today. A slider row also shows its value text in the
value box. Its track becomes a thin bar under the value text, inside the row's height, running between the two
arrows. As built there is no knob: a darker fill along the bar shows the value's share of the range (the retail slider
prefab carries its own arrows and marker, which do not fit under the value). A click or a drag between the arrows sets
the value from the pointer, measured from the bar's drawn place, and the arrows step it.

Alternative considered: keep the track between the arrows and move the value to a separate column on the right for
every row. That breaks the retail look of a choice row (arrows around the value) for most rows, just to fit the few
slider rows.

### 5. Footer slots
The footer has four fixed slots: Defaults and Revert at the left, Apply/Keep and Return at the right. Keep uses Apply's
slot. A hidden button keeps its slot empty. The slots come from the metrics, and the buttons keep their tile names
(sp_defaults, sp_revert, sp_apply, sp_keep, sp_return).

### 6. Focus is the single source of the highlight and the panel
The page keeps one `iFocus` row:
- A mouse move that enters a row sets it.
- Pad and keyboard steps move it.
- Opening a tab sets it to the first row for the pad, and to "none" for the mouse.

The highlight is drawn only on `iFocus`, and the separate hover highlight goes away. The panel describes `iFocus`, or
the tab's first row when `iFocus` is none, so it is never empty. Today this is split between iHover and the tile
focus.

### 7. Checking: a layout matrix in the self-check, then one run
- **Self-check (numbers, no drawing).** At the first open, SelfCheck runs ComputeLayout for the aspects 4:3, 16:10,
  16:9, 21:9 and 32:9, times the UI Scales 75, 100, 125 and 150. It asserts the `settings-page` numbers:
  - everything inside the canvas, with no overlaps;
  - fit ≥ 0.8, and fit = 1 at 16:9 at 100%;
  - at least 9 rows at 16:9 at 150%;
  - the same gaps on every tab;
  - one value column x.

  It logs one line, `settings layout: 20 canvases ok` or the first failure, and harness/vibctl can read it.
- **One vibctl run.** The check opens the real menu at the canvases this Mac can make: the native window and a
  1280x960 canvas through the Resolution row with Apply and Keep (the macOS window keeps its size), each at UI Scale
  100% and 150%. It checks the rectangles that `ui list` gives (value centres, the scroll bar gap, the row count, the
  footer positions) and the panel text from `state`. Shots are taken only for the look, next to the 2026-12-17 shots.

### 8. Readable values
- Sun Shadow Range gets `Names` (Short, Medium, Long, Very Long, Extreme for 4000-16000). Its help text lists the
  distances.
- ValueText shows "Custom" for a stored value that is not on the row's steps.
- StepValue already moves to the nearest step in the arrow's direction. The check confirms it from 13474.
- Other rows that show plain numbers keep them where the number is the unit the player knows: frame limit, field of
  view, shadow map resolution, the actor shadow counts.

## Risks / Trade-offs

- [A scale under 1 can make font 1 look soft] → The fit floor of 0.8 limits it, and fit = 1 on the common 16:9 and
  16:10 windows at 100%. The shots at 4:3/150% are judged in review-with-user.
- [A mod's video_menu.xml relies on the old tile layout] → Unchanged: a modded file still replaces the generated menu
  (the "Modded menu file" requirement), and the page leaves it alone.
- [GamepadUI button prompts are placed against tiles of video_menu.xml] → The tile names stay the same. The run also
  checks the prompts with the pad (`vibctl pad`), in the stacked form as well.
- [The Switch and Steam Deck canvases are not tested on this Mac] → Their aspect and UI Scale are in the self-check
  matrix (16:9 and 16:10 at the handheld scale). The real-device look goes to review-with-user.
- [The thin slider bar is a smaller mouse target] → The drag area covers the whole control area of the row, not only
  the bar.

## Migration Plan

No ini or save data changes. Rollback is reverting the change's commits. QMenuFit's special case for `sp_frame` is
replaced, not kept beside the new fit, so there is only one shrinking path.
