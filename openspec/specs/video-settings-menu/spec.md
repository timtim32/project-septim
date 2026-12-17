# video-settings-menu Specification

## Purpose
The in-game Video menu where the player sets the display, graphics quality and effects. Settings are grouped into tabs,
dependencies between settings are visible, and quality presets set many rows at once.

## Requirements

### Requirement: Tabs
The Video menu SHALL group its rows into the tabs Display, Graphics, Lighting, Effects, Detail and Interface, and SHALL
show the rows of one tab at a time. Within a tab, rows SHALL sit under section headings, for example Shadows and
Ambient on the Lighting tab.

#### Scenario: Opening the menu
- **WHEN** the player opens Options, Video
- **THEN** the tab bar is shown with the Display tab selected, and only Display rows are listed

#### Scenario: Lighting tab
- **WHEN** the player selects the Lighting tab
- **THEN** the shadow rows are listed under a Shadows heading and the ambient rows under an Ambient heading

### Requirement: Switching tabs
The player SHALL be able to switch tabs by clicking a tab, with LB and RB on the pad, and with Q and E on the keyboard.
Switching SHALL wrap around from the last tab to the first and from the first to the last.

#### Scenario: Pad
- **WHEN** the Display tab is selected and the player presses RB
- **THEN** the Graphics tab is selected and its first row has focus

#### Scenario: Wrap around
- **WHEN** the Interface tab is selected and the player presses E
- **THEN** the Display tab is selected

### Requirement: Child rows
A row that refines another row, such as Sun Shadow Range under Sun Shadows, SHALL be listed directly below its parent
and indented.

#### Scenario: Sun shadow rows
- **WHEN** the Lighting tab is shown
- **THEN** Range and Softness are listed indented directly below Sun Shadows

### Requirement: Disabled rows
A row whose setting has no effect in the current combination SHALL stay listed, be drawn greyed, and ignore changes.
The description panel SHALL give the reason.

#### Scenario: Child of an off row
- **WHEN** Sun Shadows is Off
- **THEN** Range and Softness are greyed, and the panel reads that they require Sun Shadows

#### Scenario: Changing a disabled row
- **WHEN** the player presses left or right on a greyed row
- **THEN** its value does not change

#### Scenario: Becoming enabled
- **WHEN** Sun Shadows is set from Off to High
- **THEN** Range and Softness are drawn normally and accept changes from then on

### Requirement: MSAA disables depth effects
With Anti-Aliasing on an MSAA level, the rows Ambient Occlusion, Contact Shadows, Height Fog, Volumetric Lighting and
Screen-Space Reflections SHALL be disabled, with the reason that they do not work with MSAA.

#### Scenario: MSAA
- **WHEN** Anti-Aliasing is set to MSAA 4x
- **THEN** Ambient Occlusion, Contact Shadows, Height Fog, Volumetric Lighting and Screen-Space Reflections are greyed

### Requirement: HDR-only rows
With Lighting Mode other than HDR, the Tonemapping and Bloom Style rows SHALL be disabled, with the reason that they
require HDR.

#### Scenario: Bloom mode
- **WHEN** Lighting Mode is Bloom
- **THEN** Tonemapping is greyed, and the panel reads that it requires HDR

### Requirement: Enhanced lighting prerequisites
With Enhanced Lighting off, the Sun Shadows and Sky Ambient rows SHALL be disabled, with the reason that they require
Enhanced Lighting.

#### Scenario: Enhanced lighting off
- **WHEN** Enhanced Lighting is off
- **THEN** Sun Shadows and Sky Ambient are greyed

### Requirement: Sun shadow and volumetric rules
The menu SHALL disable these rows:
- Volumetric Lighting while Sun Shadows is off, because it requires sun shadows.
- Sun Shafts while Volumetric Lighting is on, because Volumetric Lighting replaces them.
- Exterior Shadows and Canopy Shadows while Sun Shadows is on, because sun shadows replace them outdoors.
- Volumetric Local Lights unless Volumetric Lighting is Ultra.

#### Scenario: Volumetric replaces shafts
- **WHEN** Volumetric Lighting is Medium and Sun Shafts is 100%
- **THEN** Sun Shafts is greyed, and the panel reads that Volumetric Lighting replaces it

#### Scenario: No sun shadows
- **WHEN** Sun Shadows is Off
- **THEN** Volumetric Lighting is greyed, and Exterior Shadows and Canopy Shadows accept changes

### Requirement: Merged anti-aliasing row
One Anti-Aliasing row SHALL offer Off, FXAA, SMAA and every MSAA level the device supports. Choosing one SHALL turn
off the others: no post AA with MSAA, and no MSAA with FXAA or SMAA.

#### Scenario: From MSAA to SMAA
- **WHEN** Anti-Aliasing is MSAA 4x and the player selects SMAA
- **THEN** after Apply, multisampling is off and post AA is SMAA

### Requirement: Merged lighting mode row
One Lighting Mode row SHALL offer Off, Bloom and HDR, replacing the separate HDR and Bloom buttons. It SHALL never
show a message that HDR and Bloom conflict.

#### Scenario: Switching to HDR
- **WHEN** Lighting Mode is Bloom and the player selects HDR
- **THEN** HDR is on and the game's bloom is off

### Requirement: Rows kept out of the menu
Debug views and fine knobs SHALL NOT be menu rows. Volumetric Debug and Volumetric Anisotropy SHALL be reachable only
in the F10 overlay and the ini.

#### Scenario: Effects tab
- **WHEN** the Effects tab is shown
- **THEN** it has no Volumetric Debug row and no Volumetric Anisotropy row, and both are still in the F10 overlay

### Requirement: Quality presets
A preset row at the top SHALL offer Low, Medium, High and Ultra. Choosing one SHALL set every row of the Graphics,
Lighting, Effects and Detail tabs to that preset's value. It SHALL leave the Display and Interface tabs, including
Resolution Scale, unchanged.

#### Scenario: Choosing High
- **WHEN** the player selects High
- **THEN** Sun Shadows is High and Volumetric Lighting is High, and Resolution, Resolution Scale, Field of View and UI Scale are unchanged

#### Scenario: Choosing Low
- **WHEN** the player selects Low
- **THEN** Enhanced Lighting and Sun Shadows are off, and the image outdoors is the original lighting with ambient occlusion and height fog

### Requirement: Custom preset
The preset row SHALL read the name of the preset whose values match the current values of every enabled
preset-covered row (disabled rows are not compared).
When none matches, it SHALL read Custom. This SHALL be derived from the values, also after hand edits to the ini.

#### Scenario: Changing one row
- **WHEN** the preset reads High and the player changes Sharpening
- **THEN** the preset row reads Custom

#### Scenario: Ini edited by hand
- **WHEN** the ini holds exactly the Medium values and the menu opens
- **THEN** the preset row reads Medium

### Requirement: Live changes
Every change other than Resolution, Window Mode and MSAA SHALL take effect from the next frame, without closing the
menu.

#### Scenario: Turning off ambient occlusion
- **WHEN** the player sets Ambient Occlusion to Off with the menu open
- **THEN** the next frame has no occlusion

### Requirement: Revert
A Revert button SHALL restore every row to the value it had when the Video menu opened, and apply those values live.

#### Scenario: Revert after a preset
- **WHEN** the menu opened on Custom values, the player chose Low, then pressed Revert
- **THEN** every row has its value from when the menu opened, and the preset row reads Custom

### Requirement: Confirmed display changes
Changes to Resolution, Window Mode or MSAA SHALL wait for Apply. After Apply, the menu SHALL ask the player to keep the
new settings, with a 15-second countdown. They SHALL be kept only on confirmation, and restored otherwise.

#### Scenario: No confirmation
- **WHEN** the player applies a new resolution and does not answer within 15 seconds
- **THEN** the previous resolution is restored

#### Scenario: Confirmed
- **WHEN** the player applies a new resolution and confirms
- **THEN** the new resolution stays and is written to the ini on exit

#### Scenario: Pending change shown
- **WHEN** the player changes Resolution and has not pressed Apply
- **THEN** the row shows the new value marked as pending, and the window keeps its current size

### Requirement: Defaults
The Defaults button SHALL set every row of the current tab to its default value, applying the same live and confirmed
rules as any other change. The default of a graphics row SHALL be its value in the preset the first start chooses
for this hardware, so every feature is on after Defaults.

#### Scenario: Defaults on the Effects tab
- **WHEN** the player presses Defaults on the Effects tab
- **THEN** only Effects rows change

#### Scenario: Defaults turn features on
- **WHEN** Depth of Field and Film Grain are off on this Mac and the player presses Defaults on the Effects tab
- **THEN** Depth of Field and Film Grain are on at the High preset's values

### Requirement: Persistence
Every row SHALL be backed by an ini setting. Values kept on Return SHALL be written to the ini on exit, as today.

#### Scenario: Restart
- **WHEN** the player sets Sun Shadows to Ultra, returns and quits the game
- **THEN** after a restart, the menu shows Sun Shadows Ultra

### Requirement: Desktop-only rows
On builds whose output is fixed to the screen, rows that do not apply SHALL be absent: Resolution, Window Mode and
VSync on the Switch.

#### Scenario: Switch build
- **WHEN** the menu is opened on the Switch build
- **THEN** the Display tab has no Resolution, Window Mode or VSync row

### Requirement: Modded menu file
When the Video menu file in the data is not the retail one, the port SHALL load that file unchanged instead of the new
layout.

#### Scenario: A mod's menu
- **WHEN** a mod replaces the Video menu file with its own layout
- **THEN** the game shows the mod's layout, as with any other mod menu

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

### Requirement: Original Oblivion row
The Video menu SHALL show an Original Oblivion row (on/off) above the preset row, on every tab. It SHALL be the same
setting as the Game Feel page's Original Oblivion row. While it is on, the preset row and every row of a registered
graphics feature SHALL be greyed with the reason "Original Oblivion is on".

#### Scenario: Every tab
- **WHEN** the player switches from the Display tab to the Effects tab
- **THEN** the Original Oblivion row is shown above the preset row on both tabs

#### Scenario: Switch on
- **WHEN** the player turns Original Oblivion on
- **THEN** the preset row, Sun Shadows and Depth of Field are greyed, and Resolution and UI Scale still accept changes

### Requirement: A row for every graphics feature
Every registered graphics feature SHALL have an on/off or quality row in the Video menu. A row this change adds SHALL
have at most one strength row as its child; the child rows the menu already has (Range, Softness, Density,
Scattering, Local Lights, Ground Bounce, Contrast, Radius) stay. Fine-tuning values beyond those SHALL stay in F10
only.

#### Scenario: Two-sided shadows
- **WHEN** the Lighting tab is shown
- **THEN** it lists a Two-Sided Shadows row (on/off) under Shadows

#### Scenario: Volumetric fine values
- **WHEN** the Effects tab is shown
- **THEN** Volumetric Lighting has its quality row and its child rows, and its other values (anisotropy, temporal)
  appear only in F10
