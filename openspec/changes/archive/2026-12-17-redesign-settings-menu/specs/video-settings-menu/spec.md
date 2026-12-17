# Spec Delta

## ADDED Requirements

### Requirement: Readable values
A row SHALL show its value as a name or with a unit the player knows (On, High, 50%, 16x, 85 degrees), not as a raw
engine number. Sun Shadow Range SHALL show the names Short, Medium, Long, Very Long and Extreme for its five
distances.

#### Scenario: Sun shadow range
- **WHEN** the Lighting tab is shown and Sun Shadow Range is set to 8000
- **THEN** the row shows "Long"

#### Scenario: Description gives the number
- **WHEN** focus moves to Sun Shadow Range
- **THEN** the panel describes the range and names the distance of each step

### Requirement: Value between steps
A row whose stored value is not one of its steps (set by hand in the ini or in F10) SHALL show "Custom". Opening the
menu SHALL NOT change the stored value. The first arrow press SHALL move to the nearest step in that direction.

#### Scenario: Range set in F10
- **WHEN** Display:iSunShadowDistance is 13474 and the player opens the Lighting tab
- **THEN** Sun Shadow Range shows "Custom" and the stored value stays 13474

#### Scenario: Arrow from a custom value
- **WHEN** Sun Shadow Range shows "Custom" for 13474 and the player presses the right arrow
- **THEN** the range becomes 16000 and the row shows "Extreme"

## REMOVED Requirements

### Requirement: Look
**Reason**: The look and layout are now shared by every settings page and stated once in `settings-page`
(Game art, Layout from the canvas, Readable size, Rows use the height).
**Migration**: The Video menu meets the `settings-page` requirements. The ultrawide and largest-UI-Scale scenarios
are there, together with the new 4:3 and 16:9 ones.

### Requirement: Description panel
**Reason**: Moved to `settings-page` (Description panel), which also says the panel is never empty.
**Migration**: The Video menu meets the `settings-page` Description panel requirement, including its Sun Shadows
scenario.
