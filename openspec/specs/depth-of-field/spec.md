# depth-of-field Specification

## Purpose
Blurs the world image around what the player looks at, like a human eye focuses, with a dialogue focus on the speaker.

## Requirements

### Requirement: Dialogue focus
With depth of field on, while a dialogue or barter menu is open, the focus SHALL move to the speaker's distance; only what is behind the speaker SHALL blur (full at the speaker's distance plus the dialogue blur range), the speaker and what is in front of them SHALL stay sharp at any strength, and moving between this and the eye blur model SHALL be gradual when the menu opens and closes.

#### Scenario: Merchant
- **WHEN** the player talks to a merchant standing about a metre away, at any strength, and then closes the menu
- **THEN** during the dialogue the merchant's face and clothes are as sharp as with depth of field off and the shop behind blurs, and after closing the blur changes smoothly to the eye model without a one-frame jump

### Requirement: Auto focus
With depth of field on, the focus SHALL follow what the player looks at, at any distance: an open dialogue or barter menu's speaker first, else the point the crosshair can activate when the centre of the screen shows it, else a centre-weighted area of the screen; when that area shows only the sky the focus SHALL be far away. Pixels both behind and in front of the focus SHALL blur by the eye blur model.

#### Scenario: Look near, then far
- **WHEN** depth of field is on and the player looks at a wall about 1.5 m away, then at the distant hills
- **THEN** first the wall is sharp and the distance is blurred, then the hills are sharp and the wall in front is blurred

#### Scenario: Sky
- **WHEN** depth of field is on and the centre area shows only the sky
- **THEN** the focus is far away and only what is near the camera blurs

#### Scenario: Activatable target
- **WHEN** depth of field is on and the crosshair rests on a door or item the player can activate, with a different depth just beside the crosshair
- **THEN** the focus goes to the activation point on that door or item

#### Scenario: Third person
- **WHEN** depth of field is on in third person (not the vanity view) and the player's body covers the centre of the screen
- **THEN** the centre area leaves the player's body out and the focus lies on what is behind or around it; with the whole area on the body the focus stays where it was

### Requirement: First person sharp
Pixels of the first-person view (weapon, hands) SHALL never be blurred; in third person and the vanity view the same holds for the player's body and what it carries.

#### Scenario: Weapon drawn
- **WHEN** depth of field is on and a weapon is drawn
- **THEN** the weapon is as sharp as with depth of field off

#### Scenario: Third person player
- **WHEN** depth of field is on in third person or the vanity view
- **THEN** the player's body and what it carries are as sharp as with depth of field off, while the world at the same distance still blurs

### Requirement: Settings
Depth of field on or off (iDOF; 0 off, any other value on, on by default), strength, eye aperture and dialogue blur range SHALL be live and persist; the Video menu SHALL offer Off, Subtle and Strong (on with an eye aperture of 300% or 600%); off SHALL cost no GPU work, including no depth pyramid request when no other effect needs it.

#### Scenario: Off
- **WHEN** iDOF is 0
- **THEN** no depth of field pass and no depth pyramid request for it are recorded

#### Scenario: Old modes
- **WHEN** an ini from before this change has iDOF 1, 2, 3 or 4
- **THEN** depth of field is on with auto focus

#### Scenario: Video menu
- **WHEN** the player picks Strong in the Video menu's Depth of Field row
- **THEN** depth of field is on, the eye aperture is 600%, and the row shows Strong again after a restart

#### Scenario: Aperture live
- **WHEN** depth of field is on and the eye aperture is changed in the overlay
- **THEN** the blur around the focus grows or shrinks in the next frame and the value is kept after a restart

### Requirement: Eye blur model
With depth of field on, outside a dialogue focus, a pixel's blur SHALL grow with the eye aperture times the difference between the inverse of its view depth and the inverse of the focus distance, where an aperture of 1 matches a 4 mm pupil, up to the largest blur the strength allows.

#### Scenario: Looking far keeps the middle ground sharp
- **WHEN** depth of field is on at the default aperture and the player looks at the distant hills from the City Isle bridge
- **THEN** the bridge's far end and the ruins are as sharp as with depth of field off, and only the ground within a few metres is blurred

#### Scenario: Larger aperture, more blur
- **WHEN** the eye aperture is raised while looking at a near wall
- **THEN** the distance behind blurs more and the wall stays sharp

### Requirement: Steady focus
With depth of field on, the focus SHALL stay where it is while the new target's depth differs from it by less than a deadband in diopters that narrows as the aperture grows; it SHALL move only after a different depth has held for a short dwell, and then ease toward it, faster from near to far than from far to near.

#### Scenario: Sweeping across grass
- **WHEN** depth of field is on and the crosshair is moved slowly across grass blades and an edge with the distance behind
- **THEN** the focus does not move toward each blade or edge it passes

#### Scenario: Settling on a new target
- **WHEN** the crosshair moves from the distant hills to a wall about 1.5 m away and stays there
- **THEN** after a short moment the wall comes into focus within about half a second

### Requirement: Motion hold and fade
With depth of field on, while the camera turns fast the focus SHALL be held, and while the camera turns fast or moves at running speed or faster the blur SHALL fade toward none; it SHALL return gradually once the camera has settled.

#### Scenario: Quick turn
- **WHEN** depth of field is on and the player turns the camera quickly through half a circle
- **THEN** the blur fades during the turn, the focus does not follow the depths swept past, and after the turn the blur returns at the new focus

#### Scenario: Running
- **WHEN** the player runs forward with depth of field on
- **THEN** the image is (nearly) unblurred while running and blur returns after stopping
