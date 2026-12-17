# Spec Delta

## ADDED Requirements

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

## MODIFIED Requirements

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
