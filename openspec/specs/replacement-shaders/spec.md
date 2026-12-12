# replacement-shaders Specification

## Purpose

Lets the renderer light surfaces with its own shaders for known shader classes while keeping the original shaders for everything else.

## Requirements
### Requirement: Exact reproduction
With a replacement class on and no new lighting features enabled, the rendered image SHALL match the image with the class off within the recorded tolerance.

#### Scenario: Noon exterior
- **WHEN** Save 9 is rendered at 13:00 with the SLS replacement on and then off
- **THEN** the image-diff script reports differences within the tolerance in design.md

### Requirement: Fallback
Shaders without a registered replacement, and replacements whose interface does not match the original, SHALL be rendered with the translated original shader, and the reason SHALL be logged once.

#### Scenario: Unknown shader
- **WHEN** a mod's mesh uses a shader permutation not in the registry
- **THEN** it renders as before the change

### Requirement: Per-class switch
Each replacement class SHALL have a setting that is live in the overlay and persists; off SHALL use the original shaders for that class.

#### Scenario: Switching off
- **WHEN** the SLS class is switched off in the overlay
- **THEN** the next frame uses the original SLS shaders

### Requirement: No stutter
Replacement pipelines SHALL be prewarmed like the original ones, so the benchmark suite reports no pipeline creation after warm-up.

#### Scenario: Travel benchmark
- **WHEN** the travel benchmark runs a second time with replacements on
- **THEN** no frame creates a pipeline
