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
Render settings SHALL be able to register integer sliders, checkboxes and status text under a named section; changes
SHALL apply from the next frame and persist like the setting's other edits.

#### Scenario: Strength slider
- **WHEN** the ambient occlusion strength slider is moved
- **THEN** the effect changes in the next frame and the value is in Oblivion.ini after exit

### Requirement: Readable at any resolution
The overlay SHALL scale its font and spacing with the back buffer height and SHALL show the frame rate.

#### Scenario: Ultrawide window
- **WHEN** the back buffer is 3440x1378
- **THEN** the overlay text is legible and the panel fits on screen
