# Spec Delta

## Purpose

Blurs parts of the world image by their distance from a focus distance, for distant blur and dialogue focus.

## ADDED Requirements

### Requirement: Distant blur
In mode 1 or 2, world pixels SHALL blur progressively beyond the focus distance plus the transition, and pixels nearer than the focus distance SHALL stay sharp.

#### Scenario: Lake view
- **WHEN** mode 1 is on and the camera looks over Lake Rumare
- **THEN** distant hills are soft and nearby walls are sharp

### Requirement: Dialogue focus
In mode 2, while a dialogue or barter menu is open, focus SHALL move to the speaker's distance so the speaker is sharp and the background blurs, and return when the menu closes.

#### Scenario: Merchant
- **WHEN** the player talks to a merchant with mode 2
- **THEN** the merchant is sharp and the shop behind blurs

### Requirement: Auto focus
In mode 3, the focus SHALL follow the view depth at the screen centre at any distance, eased over about half a second; pixels both behind and in front of the focus SHALL blur progressively with their distance from it; when the centre shows the sky the focus SHALL be the focus distance setting; an open dialogue or barter menu's speaker SHALL take the focus as in mode 2.

#### Scenario: Look near, then far
- **WHEN** mode 3 is on and the player looks at a nearby wall, then at the distant hills
- **THEN** first the wall is sharp and the distance is blurred, then the hills are sharp and the wall in front is blurred

#### Scenario: Sky
- **WHEN** mode 3 is on and the screen centre shows the sky
- **THEN** the focus is the focus distance setting

### Requirement: Dialogue only by default
Mode 4, the default, SHALL blur only while a dialogue or barter menu is open, as the dialogue focus of mode 2, fading in when it opens and out when it closes; in normal play it SHALL record no depth of field pass and no depth pyramid request for it.

#### Scenario: Normal play
- **WHEN** iDOF is 4 and no dialogue or barter menu is open
- **THEN** no depth of field pass is recorded and the image is unchanged

#### Scenario: Talking
- **WHEN** iDOF is 4 and the player talks to someone
- **THEN** the speaker is sharp and the background blurs, and the blur fades out when the dialogue closes

### Requirement: First person sharp
Pixels of the first-person view (weapon, hands) SHALL never be blurred.

#### Scenario: Weapon drawn
- **WHEN** depth of field is on and a weapon is drawn
- **THEN** the weapon is as sharp as with depth of field off

### Requirement: Settings
Mode (0 off), strength, focus distance and transition SHALL be live and persist; mode 0 SHALL cost no GPU work, including no depth pyramid request when no other effect needs it.

#### Scenario: Off
- **WHEN** iDOF is 0
- **THEN** no depth of field pass and no depth pyramid request for it are recorded
