# player-options Specification

## Purpose
Makes everything this project added optional for the player. Every feature is on by default and can be switched
off on its own. One master switch, Original Oblivion, plays the game as the original until it is turned off again,
and then the player's own choices come back.

## Requirements

### Requirement: Registered features
Every player-facing feature the project added SHALL be registered once, with:
- its group (graphics or gameplay);
- its on/off or quality setting;
- at most one strength setting;
- its vanilla value;
- its default value.

The game SHALL report, at the first open of a settings page, every registered feature that lacks a vanilla value.

#### Scenario: Complete registry
- **WHEN** the Video menu is opened for the first time in a run
- **THEN** the log reports that every registered feature has a vanilla value

#### Scenario: Feature without a vanilla value
- **WHEN** a feature is registered without a vanilla value
- **THEN** the log names that feature as a failure at the first open

### Requirement: Master switch
A setting, Original Oblivion, SHALL make every registered feature behave as its vanilla value while the setting is on.
It SHALL NOT change the values the player stored.

#### Scenario: Turning it on
- **WHEN** depth of field is on, camera shake is 50% and the player turns Original Oblivion on
- **THEN** depth of field is off and camera shake is at its vanilla value in the game, and the stored values are still
  on and 50%

### Requirement: Own choices come back
Turning Original Oblivion off SHALL bring back every registered feature's stored value, as it was before the switch
was turned on.

#### Scenario: Turning it off
- **WHEN** the player had depth of field off and camera shake at 50%, turned Original Oblivion on, and turns it off
  again
- **THEN** depth of field is off and camera shake is 50%, and every other feature has its stored value

### Requirement: Changes while the switch is on
While Original Oblivion is on, the menu rows of registered features SHALL be drawn greyed with the reason "Original
Oblivion is on". An F10 change to a registered feature SHALL be stored and SHALL take effect once the switch is off.

#### Scenario: Menu row
- **WHEN** Original Oblivion is on and the player moves the focus to Sun Shadows
- **THEN** the row is greyed and the panel says Original Oblivion is on

#### Scenario: F10 change
- **WHEN** Original Oblivion is on and the player sets volumetric density to 50% in F10
- **THEN** the image stays vanilla, and after the switch is turned off the volumetric density is 50%

### Requirement: Saved across starts
Original Oblivion and the stored feature values SHALL be kept in the ini file and restored at the next start. Saving
the ini while the switch is on SHALL write the player's stored values, not the vanilla values.

#### Scenario: Restart with the switch on
- **WHEN** the player quits with Original Oblivion on and starts the game again
- **THEN** Original Oblivion is still on, and turning it off brings back the values from before

### Requirement: Vanilla is the original game
With Original Oblivion on, the game SHALL draw the same image as with every registered feature at its vanilla value.
It SHALL play with the original melee, magic and movement timing.

#### Scenario: Image
- **WHEN** at City Isle at noon with the world held, Original Oblivion is compared on against off with every feature
  at its vanilla value
- **THEN** the two final images do not differ

#### Scenario: Swing timing
- **WHEN** Original Oblivion is on and the player swings a longsword in the Arena
- **THEN** the time from the press to the hit matches the vanilla baseline in docs/combat-feel-research.md

### Requirement: On by default
A game without stored values for the registered features (a new ini, or keys missing from it) SHALL have every
registered feature at its High-preset value, and every registered feature on. The exceptions are Tonemapping,
Chromatic Aberration and Sun Shafts: the High preset leaves them at the original look (Sun Shafts give way to
Volumetric Lighting). They are still registered and follow Original Oblivion.

#### Scenario: New ini
- **WHEN** the game starts with no Oblivion.ini
- **THEN** every registered graphics and gameplay feature is on except Tonemapping, Chromatic Aberration and Sun
  Shafts, and Original Oblivion is off

### Requirement: First-start quality
At the first start without a stored quality choice, the game SHALL choose one quality preset for the hardware: High
on a discrete GPU or Apple silicon, Medium on an integrated GPU or a Steam Deck, and the Switch's own preset on the
Switch. It SHALL apply this choice once. It SHALL NOT choose Ultra or turn a feature off.

#### Scenario: This Mac
- **WHEN** the game starts for the first time on Apple silicon
- **THEN** the Video menu shows the High preset and every feature is on

#### Scenario: Steam Deck
- **WHEN** the game starts for the first time on a Steam Deck
- **THEN** the Video menu shows the Medium preset and every feature is on

#### Scenario: Later starts
- **WHEN** the player has chosen Low and starts the game again
- **THEN** the preset stays Low

### Requirement: Bug fixes are always on
Fixes that only remove bugs from the original game or from the port, such as the loading-screen, menu-resize,
shadow-leak and crash fixes, SHALL NOT be registered features. Original Oblivion SHALL NOT turn them off.

#### Scenario: Window resize with the switch on
- **WHEN** Original Oblivion is on and the window is resized with a menu open
- **THEN** the menu's values stay right, as with the switch off

### Requirement: Visible fixes are graphics features
A fix that changes what the player sees compared with the original renderer, such as two-sided shadow casters, SHALL
be a registered graphics feature and SHALL follow Original Oblivion.

#### Scenario: Two-sided shadows
- **WHEN** Original Oblivion is on
- **THEN** shadow casters are drawn one-sided, as in the original renderer

### Requirement: Fine tuning stays in F10
The F10 overlay SHALL keep every fine-tuning value of every feature, as it does today. A feature's fine values SHALL
keep working when its menu strength is changed.

#### Scenario: Hit-stop in F10
- **WHEN** the player sets hit-stop to 80 ms in F10 and the combat feel strength to 50% in the menu
- **THEN** F10 still shows 80 ms, and the game uses the hit-stop scaled by the strength
