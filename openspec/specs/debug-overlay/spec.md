# debug-overlay Specification

## Purpose
An in-game panel to inspect and change render settings live, so effects can be tuned while looking at the game.

## Requirements

### Requirement: Toggle with a key
F10 or Cmd/Ctrl+D SHALL open and close the overlay in any game state; Escape SHALL close it when no text field is
being edited.

#### Scenario: Open in game
- **WHEN** the player presses F10 while walking around
- **THEN** the overlay panel appears over the game with a visible mouse cursor

### Requirement: Overlay owns input while open
While the overlay is open, keyboard and mouse input SHALL go to the overlay and SHALL NOT move the player, the camera
or the game's menus; on close the game's mouse mode is restored.

#### Scenario: Dragging a slider
- **WHEN** the player drags a slider in the overlay
- **THEN** the camera does not turn and the player does not move

### Requirement: Settings register as live controls
Render settings SHALL be able to register integer sliders, checkboxes, choice lists and status text under a named
section. A change SHALL apply from the next frame and SHALL persist like the setting's other edits. This SHALL also
hold for rows whose value sizes resources or selects pipelines or shader variants: these SHALL be recreated while the
game runs. A render setting that needs a restart to apply SHALL NOT be registered as an overlay row; settings that go
through the Video menu's Apply keep that path.

#### Scenario: Strength slider
- **WHEN** the ambient occlusion strength slider is moved
- **THEN** the effect changes in the next frame and the value is in Oblivion.ini after exit

#### Scenario: Row that resizes resources
- **WHEN** the sun shadow quality is set from high to off and back to high in one run
- **THEN** the shadows disappear in the next drawn frame and return in the frame after the second change, without a
  restart and without validation errors

### Requirement: Readable at any resolution
The overlay SHALL scale its font and spacing with the back buffer height and SHALL show the frame rate.

#### Scenario: Ultrawide window
- **WHEN** the back buffer is 3440x1378
- **THEN** the overlay text is legible and the panel fits on screen

### Requirement: Panel stays on screen
The overlay panel SHALL always lie wholly inside the game window: its size SHALL be capped to the window, its position
SHALL be moved back inside when it would leave the window, and content taller than the remaining space SHALL scroll
while the frame-rate line and the tab bar stay visible.

#### Scenario: Small window
- **WHEN** the back buffer is 1280x720 and the overlay is opened on the tab with the most sections
- **THEN** the whole panel is inside the window and the last section can be reached by scrolling the tab's content

#### Scenario: Dragged off screen
- **WHEN** the panel is dragged so that half of it is outside the window
- **THEN** in the next frame it is moved back so that it is wholly inside

#### Scenario: Window gets smaller
- **WHEN** the window size changes from 3440x1378 to 1280x720 while the overlay is open
- **THEN** the panel is still wholly inside the window

### Requirement: Sections grouped in tabs
The overlay SHALL show its sections under tabs, one tab visible at a time, with the tabs in a fixed order. A section
SHALL name its tab when it registers; a section that names none SHALL appear in a last tab, *Other*, and empty tabs
SHALL not be shown.

#### Scenario: Default tabs
- **WHEN** the overlay is opened in the world with all render features registered
- **THEN** the tab bar shows *Image*, *Lighting*, *Water & sky*, *Debug* and *Cheats*, in that order

#### Scenario: Section without a tab
- **WHEN** a section registers without naming a tab
- **THEN** it appears under a tab *Other* after the other tabs, and its controls work as before

#### Scenario: Settings unchanged
- **WHEN** a slider is moved in any tab
- **THEN** the effect changes in the next frame and the value is in Oblivion.ini after exit, as before the tabs

### Requirement: Button rows
Overlay sections SHALL be able to show buttons. A click SHALL run the button's action once, on the game's main thread
at the start of the next game frame, and not while the overlay is being drawn.

#### Scenario: One click, one action
- **WHEN** the player clicks a button in the overlay
- **THEN** its action runs exactly once, in the next frame

#### Scenario: Several clicks in one frame
- **WHEN** two buttons are clicked before the next game frame starts
- **THEN** both actions run in the order they were clicked

### Requirement: Toggle rows show their state
Overlay sections SHALL be able to show toggles: a checkbox that shows a state read every frame, and whose click runs an
action at the same safe point as a button. The checkbox SHALL show the state as it is, also when it was changed
elsewhere (the console, another button).

#### Scenario: State changed from the console
- **WHEN** a toggle's state is changed by typing its console command while the overlay is closed
- **THEN** the checkbox shows the new state when the overlay is opened again

### Requirement: Dependent rows shown as inactive
A row whose effect depends on another setting SHALL name that dependency. While the dependency is off, the overlay
SHALL draw the row greyed out with the reason (for example "needs HDR"), and the row SHALL still accept edits, which
take effect once the dependency is on. At least the Tonemapping and Bloom rows (HDR) and the Point-light shadows rows
(SLS exterior lighting and Terrain replacement) SHALL declare their dependency.

#### Scenario: Tonemapping without HDR
- **WHEN** HDR is off and the overlay's Tonemapping section is shown
- **THEN** its rows are greyed out with "(needs HDR)", and a value changed there is kept

#### Scenario: Dependency turned on
- **WHEN** the dependency of an inactive row is turned on
- **THEN** the row is drawn normally from the next frame and its current value applies

### Requirement: Settings sweep
A sweep SHALL set every overlay setting row in turn to its extremes and back in one run: a checkbox to its other value
and back, a slider to its minimum, its maximum and its original value, a choice list through every choice and back to
the original. It SHALL wait until each value has been drawn. It SHALL fail on any validation event, warning event or
failed shader compile during a step, and on any value that does not read back as set, naming the row, the value and
the event. Rows that are not settings (buttons, cheat toggles, status text) SHALL be skipped. The rows SHALL come from
the running game, so a new row is swept without changing the sweep, and a check file in the repository SHALL run it.

#### Scenario: Clean sweep
- **WHEN** `vibctl check toolchain/tools/checks/settings-live.chk` runs at City Isle
- **THEN** every setting row is swept, the report gives the number of rows, steps and seconds, and the check passes

#### Scenario: A row that breaks
- **WHEN** setting a row to its maximum produces a validation error
- **THEN** the sweep fails and names that row, the value and the validation message, and the row is set back to its
  original value before the next row

### Requirement: Bounded pipeline variants per row
A row whose values each select a separately built pipeline SHALL NOT keep a pipeline alive for every value ever used:
at most 4 such variants per row SHALL be kept, and the least recently used one SHALL be freed once no frame uses it.

#### Scenario: Contact shadow length sweep
- **WHEN** the contact shadow length is set to 20 different values in one run
- **THEN** no more than 4 contact shadow march pipelines exist afterwards, and the image is correct for the current value
