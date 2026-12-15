## ADDED Requirements

### Requirement: Menus by tile
`vibctl ui` SHALL open a menu by the route a player takes, list the clickable tiles of the top menu with id, name, text
and centre in back buffer pixels, find and activate a tile by id, name or text the way the pad's activate button does
(or with the mouse at its centre), and close every menu back to the game. A click SHALL wait until the menu has faded
in.

#### Scenario: Open the Video menu and switch a tab
- **WHEN** the agent runs `ui open video` and then `ui click Lighting`
- **THEN** the reply names VideoMenu as the top menu and `ui find "Canopy Shadows"` finds that tab's row

#### Scenario: A mouse click on a menu that just opened
- **WHEN** the agent runs `ui open pause` and at once `ui click Options --mouse`
- **THEN** the options menu opens, not the tile that had the focus

#### Scenario: Nothing matches
- **WHEN** `ui click NoSuchButton` is run
- **THEN** it fails with exit code 1 and points at `ui list`
