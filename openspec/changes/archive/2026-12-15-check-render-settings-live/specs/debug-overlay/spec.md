## MODIFIED Requirements

### Requirement: Settings register as live controls
Render settings SHALL be able to register integer sliders, checkboxes, choice lists and status text under a named
section. A change SHALL apply from the next frame and SHALL persist like the setting's other edits. This SHALL also
hold for rows whose value sizes resources or selects pipelines or shader variants: these SHALL be recreated while the
game runs. A render setting that needs a restart to apply SHALL NOT be registered as an overlay row; settings that go
through the Video menu's Apply keep that path.

#### Scenario: Strength slider
- **WHEN** the ambient occlusion strength slider is moved
- **THEN** the effect changes in the next frame and the value is in Oblivion.ini after exit

#### Scenario: Row that resizes resources
- **WHEN** the sun shadow quality is set from high to off and back to high in one run
- **THEN** the shadows disappear in the next drawn frame and return in the frame after the second change, without a
  restart and without validation errors

## ADDED Requirements

### Requirement: Dependent rows shown as inactive
A row whose effect depends on another setting SHALL name that dependency. While the dependency is off, the overlay
SHALL draw the row greyed out with the reason (for example "needs HDR"), and the row SHALL still accept edits, which
take effect once the dependency is on. At least the Tonemapping and Bloom rows (HDR) and the Point-light shadows rows
(SLS exterior lighting and Terrain replacement) SHALL declare their dependency.

#### Scenario: Tonemapping without HDR
- **WHEN** HDR is off and the overlay's Tonemapping section is shown
- **THEN** its rows are greyed out with "(needs HDR)", and a value changed there is kept

#### Scenario: Dependency turned on
- **WHEN** the dependency of an inactive row is turned on
- **THEN** the row is drawn normally from the next frame and its current value applies

### Requirement: Settings sweep
A sweep SHALL set every overlay setting row in turn to its extremes and back in one run: a checkbox to its other value
and back, a slider to its minimum, its maximum and its original value, a choice list through every choice and back to
the original. It SHALL wait until each value has been drawn. It SHALL fail on any validation event, warning event or
failed shader compile during a step, and on any value that does not read back as set, naming the row, the value and
the event. Rows that are not settings (buttons, cheat toggles, status text) SHALL be skipped. The rows SHALL come from
the running game, so a new row is swept without changing the sweep, and a check file in the repository SHALL run it.

#### Scenario: Clean sweep
- **WHEN** `vibctl check toolchain/tools/checks/settings-live.chk` runs at City Isle
- **THEN** every setting row is swept, the report gives the number of rows, steps and seconds, and the check passes

#### Scenario: A row that breaks
- **WHEN** setting a row to its maximum produces a validation error
- **THEN** the sweep fails and names that row, the value and the validation message, and the row is set back to its
  original value before the next row

### Requirement: Bounded pipeline variants per row
A row whose values each select a separately built pipeline SHALL NOT keep a pipeline alive for every value ever used:
at most 4 such variants per row SHALL be kept, and the least recently used one SHALL be freed once no frame uses it.

#### Scenario: Contact shadow length sweep
- **WHEN** the contact shadow length is set to 20 different values in one run
- **THEN** no more than 4 contact shadow march pipelines exist afterwards, and the image is correct for the current value
