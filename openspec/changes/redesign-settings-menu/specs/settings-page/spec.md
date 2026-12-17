# Spec Delta

## Purpose

The look, layout and focus behaviour that every port settings page shares (the Video menu now, the Gameplay page
later), so that each page fits the canvas at every aspect ratio and UI Scale and reads as part of Oblivion's interface.

## ADDED Requirements

### Requirement: Game art
A settings page SHALL use the game's own menu art, font and colours: parchment, the shared arrows, the selection bars
and the long buttons. It SHALL NOT add art of its own.

#### Scenario: Opening a page
- **WHEN** the player opens Options, Video
- **THEN** the frame, tabs, rows, arrows, scroll bar and buttons are drawn with the game's menu art and font

### Requirement: Layout from the canvas
A settings page SHALL size its frame, list, description panel and footer from the canvas (window aspect and UI Scale)
for every aspect from 4:3 to 32:9 and every UI Scale from 75% to 150%. No part SHALL reach outside the canvas or
overlap another part.

#### Scenario: 16:9 window
- **WHEN** the Video menu is open in a 16:9 window at UI Scale 100%
- **THEN** the frame, tabs, list, panel and footer lie inside the canvas and no two of them overlap

#### Scenario: Ultrawide window
- **WHEN** the Video menu is open in a 21:9 window
- **THEN** the frame keeps at most its largest width, is centred, and no element is cut off or stretched

#### Scenario: Window resized while open
- **WHEN** the window size or UI Scale changes while the Video menu is open
- **THEN** the page lays itself out again for the new canvas in the next frame, keeping the selected tab and row

### Requirement: Readable size
A settings page SHALL draw its text and controls at no less than 80% of the size the UI Scale asks for. It SHALL fit
a smaller canvas by changing its layout (fewer columns, more rows, a narrower panel) before it shrinks.

#### Scenario: Largest UI Scale on 4:3
- **WHEN** UI Scale is 150% in a 4:3 window
- **THEN** the page is drawn at 80% of the UI Scale's size or more, and every row label, value and the description
  text is readable and inside the frame

#### Scenario: 16:9 at 100%
- **WHEN** UI Scale is 100% in a 16:9 window
- **THEN** the page is drawn at the full size of the UI Scale, not shrunk

### Requirement: Rows use the height
The list SHALL show as many rows as fit in the canvas's height after the tabs, the preset row and the footer. At UI
Scale 150% in a 16:9 window it SHALL show at least nine rows.

#### Scenario: Largest UI Scale on 16:9
- **WHEN** UI Scale is 150% in a 16:9 window and the Lighting tab is selected
- **THEN** at least nine rows are visible, and the frame is no flatter than the rows it shows

#### Scenario: Tall window
- **WHEN** the window is taller (for example 16:10 against 16:9) at the same UI Scale
- **THEN** the list shows at least as many rows as in the shorter window

### Requirement: Spacing
Between the list and the scroll bar, between the scroll bar and the description panel, and between the frame's edge
and its contents there SHALL be a gap. The gaps SHALL be the same on every tab and every page.

#### Scenario: Scroll bar
- **WHEN** a tab has more rows than fit and the scroll bar is shown
- **THEN** the scroll bar does not touch the right arrows of the rows or the description panel

#### Scenario: Same gaps on every tab
- **WHEN** the player switches from the Display tab to the Lighting tab
- **THEN** the list, scroll bar and panel keep the same positions and gaps

### Requirement: Value column
Every row SHALL show its value at the same horizontal place: the value of a slider row SHALL line up with the value of
a choice row.

#### Scenario: Slider below choice rows
- **WHEN** the Lighting tab shows Shadow Map Resolution (a choice row) above Interior Shadows (a slider row)
- **THEN** both values are centred on the same vertical line

### Requirement: Footer bar
The footer SHALL hold Defaults and Revert on the left and Apply (or Keep) and Return on the right, each at a fixed
place. A hidden button SHALL leave its place empty, and the other buttons SHALL NOT move.

#### Scenario: Apply appears
- **WHEN** the player changes a row that waits for Apply
- **THEN** Apply appears at its own place on the right, and Defaults, Revert and Return stay where they were

#### Scenario: Confirmation
- **WHEN** a display change is waiting for confirmation
- **THEN** Keep takes the place of Apply, and Return stays where it was

### Requirement: Description panel
A panel beside the list SHALL describe a row: what the setting does, and the reason when the row is disabled. It
SHALL describe the row with the focus, or the first row of the tab when no row has the focus. It is never empty.

#### Scenario: Opening the menu
- **WHEN** the player opens Options, Video with the mouse and does not move it over a row
- **THEN** the panel describes the first row of the Display tab

#### Scenario: Selecting a row
- **WHEN** focus moves to the Sun Shadows row
- **THEN** the panel describes sun shadows

#### Scenario: Disabled row
- **WHEN** focus moves to a disabled row
- **THEN** the panel describes the row and gives the reason it is disabled

### Requirement: One highlighted row
Only one row SHALL be highlighted. When the mouse moves over a row, that row SHALL get the highlight and the focus.
Pad and keyboard input SHALL move the focus and the highlight together.

#### Scenario: Mouse after pad
- **WHEN** the pad has put the focus on Contact Shadows and the player then moves the mouse over Sun Shadows
- **THEN** Sun Shadows is highlighted, has the focus and is described in the panel, and Contact Shadows is not
  highlighted

#### Scenario: Pad after mouse
- **WHEN** the mouse is over Sun Shadows and the player presses down on the pad
- **THEN** the row below Sun Shadows is highlighted and has the focus
