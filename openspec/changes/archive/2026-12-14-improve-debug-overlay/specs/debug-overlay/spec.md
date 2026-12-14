# Spec Delta

## ADDED Requirements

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
