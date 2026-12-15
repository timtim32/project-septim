# Spec Delta

## MODIFIED Requirements

### Requirement: Auto focus
In mode 3, the focus SHALL follow what the player looks at, at any distance: an open dialogue or barter menu's speaker first, else the point the crosshair can activate, else a centre-weighted area of the screen; when that area shows only the sky the focus SHALL be the focus distance setting. Pixels both behind and in front of the focus SHALL blur by the eye blur model.

#### Scenario: Look near, then far
- **WHEN** mode 3 is on and the player looks at a wall about 1.5 m away, then at the distant hills
- **THEN** first the wall is sharp and the distance is blurred, then the hills are sharp and the wall in front is blurred

#### Scenario: Sky
- **WHEN** mode 3 is on and the centre area shows only the sky
- **THEN** the focus is the focus distance setting

#### Scenario: Activatable target
- **WHEN** mode 3 is on and the crosshair rests on a door or item the player can activate, with a different depth just beside the crosshair
- **THEN** the focus goes to the activation point on that door or item

### Requirement: Settings
Mode (0 off), strength, focus distance, transition and eye aperture SHALL be live and persist; mode 0 SHALL cost no GPU work, including no depth pyramid request when no other effect needs it.

#### Scenario: Off
- **WHEN** iDOF is 0
- **THEN** no depth of field pass and no depth pyramid request for it are recorded

#### Scenario: Aperture live
- **WHEN** mode 3 is on and the eye aperture is changed in the overlay
- **THEN** the blur around the focus grows or shrinks in the next frame and the value is kept after a restart

## ADDED Requirements

### Requirement: Eye blur model
In mode 3, outside a dialogue focus, a pixel's blur SHALL grow with the eye aperture times the difference between the inverse of its view depth and the inverse of the focus distance, where an aperture of 1 matches a 4 mm pupil, up to the largest blur the strength allows.

#### Scenario: Looking far keeps the middle ground sharp
- **WHEN** mode 3 is on at the default aperture and the player looks at the distant hills from the City Isle bridge
- **THEN** the bridge's far end and the ruins are as sharp as with depth of field off, and only the ground within a few metres is blurred

#### Scenario: Larger aperture, more blur
- **WHEN** the eye aperture is raised while looking at a near wall
- **THEN** the distance behind blurs more and the wall stays sharp

### Requirement: Dialogue look unchanged
In mode 3, while a dialogue or barter speaker holds the focus, the blur SHALL be the dialogue focus of mode 2 (only what is behind the speaker blurs, the transition scaled with the focus; the speaker and what is in front stay sharp), and moving between that and the eye blur model SHALL be gradual.

#### Scenario: Merchant
- **WHEN** the player talks to a merchant standing about a metre away with mode 3, at any strength, and then closes the menu
- **THEN** during the dialogue the merchant's face and clothes are as sharp as with depth of field off and the shop behind blurs as in mode 2, and after closing the blur changes smoothly to the eye model without a one-frame jump

### Requirement: Steady focus
In mode 3, the focus SHALL stay where it is while the new target's depth differs from it by less than a deadband in diopters that narrows as the aperture grows; it SHALL move only after a different depth has held for a short dwell, and then ease toward it, faster from near to far than from far to near.

#### Scenario: Sweeping across grass
- **WHEN** mode 3 is on and the crosshair is moved slowly across grass blades and an edge with the distance behind
- **THEN** the focus does not move toward each blade or edge it passes

#### Scenario: Settling on a new target
- **WHEN** the crosshair moves from the distant hills to a wall about 1.5 m away and stays there
- **THEN** after a short moment the wall comes into focus within about half a second

### Requirement: Motion hold and fade
In mode 3, while the camera turns fast the focus SHALL be held, and while the camera turns fast or moves at running speed or faster the blur SHALL fade toward none; it SHALL return gradually once the camera has settled.

#### Scenario: Quick turn
- **WHEN** mode 3 is on and the player turns the camera quickly through half a circle
- **THEN** the blur fades during the turn, the focus does not follow the depths swept past, and after the turn the blur returns at the new focus

#### Scenario: Running
- **WHEN** the player runs forward in mode 3
- **THEN** the image is (nearly) unblurred while running and blur returns after stopping
