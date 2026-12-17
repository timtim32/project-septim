# gameplay-settings-menu Specification

## Purpose
The Game Feel page in the Options menu, where the player switches each gameplay feature group (melee, hit
reactions, weapon sweep, magic, movement, camera) on or off and sets its strength.

## Requirements

### Requirement: Game Feel page
The Options menu SHALL have a Game Feel button next to Gameplay, Video, Audio and Controls. It SHALL open a settings
page with the `settings-page` look, the same input as the Video menu (mouse, pad, keyboard) and the Defaults, Revert
and Return buttons.

#### Scenario: Opening the page
- **WHEN** the player opens Options and selects Game Feel
- **THEN** the Game Feel page opens with the Original Oblivion row at the top and the feature groups below it

#### Scenario: Returning
- **WHEN** the player presses Return on the Game Feel page
- **THEN** the Options menu is shown again

### Requirement: Original Oblivion row
The first row of the page SHALL be Original Oblivion (on/off). It SHALL be the same setting as the Original Oblivion
row of the Video menu.

#### Scenario: Same switch on both pages
- **WHEN** the player turns Original Oblivion on in the Game Feel page and then opens the Video menu
- **THEN** the Video menu's Original Oblivion row is on

### Requirement: Feature groups
The page SHALL list these groups, each as an on/off row:
- Melee Feel: swing timing, hit-stop, flinch and knockback;
- Hit Reactions;
- Weapon Sweep;
- Magic Feel: cast timing, cast buffer, projectile flight and spell impact;
- Movement Feel: head bob, strafe roll, landing dip, acceleration;
- Camera Punch: camera shake, FOV punch, cast kick.

Every group except Weapon Sweep SHALL have a Strength row as its child.

#### Scenario: Group rows
- **WHEN** the Game Feel page is open
- **THEN** it lists Melee Feel, Hit Reactions, Weapon Sweep, Magic Feel, Movement Feel and Camera Punch, each with an
  on/off value, and a Strength row indented under every group except Weapon Sweep

#### Scenario: Strength of an off group
- **WHEN** Movement Feel is off
- **THEN** its Strength row is greyed, and the panel says it requires Movement Feel

### Requirement: Group off is vanilla
A group that is off SHALL play as the original game for that group only. The other groups SHALL keep their values.

#### Scenario: Melee off, camera on
- **WHEN** Melee Feel is off and Camera Punch is on
- **THEN** swings have the original timing and no hit-stop, and the camera still shakes on a hit

### Requirement: Strength
A group's Strength SHALL run from 0% to 150% in steps of 10%. It SHALL scale how far each of the group's values lies
from its vanilla value: 100% gives the tuned values, 0% gives vanilla, 50% gives half the change. F10 values SHALL
stay as set and SHALL be scaled by the Strength.

#### Scenario: Half strength
- **WHEN** Melee Feel's Strength is 50% with hit-stop 46 ms (vanilla 0) and wind-up speed 137% (vanilla 100%)
- **THEN** the game uses a hit-stop of 23 ms and a wind-up speed of 118.5%

#### Scenario: Full strength
- **WHEN** Strength is 100%
- **THEN** the game uses the values shown in F10 unchanged

### Requirement: Live changes and persistence
A change on the Game Feel page SHALL take effect at once in the game. It SHALL be saved in the ini file when the page
is left with Return, and Revert SHALL bring back the values from when the page was opened.

#### Scenario: Live
- **WHEN** the player turns Camera Punch off in the page opened from the pause menu, and goes back to the game
- **THEN** the next hit does not shake the camera

#### Scenario: Revert
- **WHEN** the player changes Movement Feel's Strength to 30% and presses Revert
- **THEN** the Strength is back at its value from when the page was opened

### Requirement: Defaults
The Defaults button SHALL set every group to on and every Strength to 100%. It SHALL leave Original Oblivion unchanged.

#### Scenario: Defaults
- **WHEN** Hit Reactions is off, Magic Feel is at 40% and the player presses Defaults
- **THEN** Hit Reactions is on and Magic Feel is at 100%
