# Spec Delta

## MODIFIED Requirements

### Requirement: Sections grouped in tabs
The overlay SHALL show its sections under tabs, one tab visible at a time, with the tabs in a fixed order. A section
SHALL name its tab when it registers; a section that names none SHALL appear in a last tab, *Other*, and empty tabs
SHALL not be shown.

#### Scenario: Default tabs
- **WHEN** the overlay is opened in the world with all render features registered
- **THEN** the tab bar shows *Image*, *Lighting*, *Water & sky*, *Feel*, *Debug* and *Cheats*, in that order

#### Scenario: Section without a tab
- **WHEN** a section registers without naming a tab
- **THEN** it appears under a tab *Other* after the other tabs, and its controls work as before

#### Scenario: Settings unchanged
- **WHEN** a slider is moved in any tab
- **THEN** the effect changes in the next frame and the value is in Oblivion.ini after exit, as before the tabs
