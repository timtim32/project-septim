# shadow-caster-inspector Specification

## Purpose
Answers, per reference, whether it was drawn into each sun cascade and each point-light shadow slot this frame, and
if not, why.

## Requirements

### Requirement: Caster answer per reference
`vibctl casters REF|crosshair|pick X Y` SHALL report, for each sun cascade (0, 1, 2) and each assigned point-light
slot, whether the reference was drawn into that shadow map this frame. When it was not, it SHALL give the first
reason: excluded root (and which), culled by the shadow frustum, outside the bounds or `fBack`, alpha-tested and
dropped, cascade not redrawn this frame (with the frame it was last drawn), light out of range, or slot not assigned.

#### Scenario: Tree in sunlight
- **WHEN** `casters` is run at City Isle at 13:00 on a tree whose shadow is visible
- **THEN** the cascade covering the tree reports "drawn"

#### Scenario: Excluded roots
- **WHEN** `casters` is run on the sky and on the water at City Isle
- **THEN** each reports "excluded root" with the root's name for every cascade

#### Scenario: Out of a light's range
- **WHEN** `casters` is run in Vilverin on a wall beside a shadowed torch and on an object beyond its radius
- **THEN** the wall reports "drawn" in the torch's slot and the far object reports "light out of range"

### Requirement: Caster dump
`vibctl casters --dump FILE` SHALL write every caster of the current frame per cascade and per light slot, with form
ID, base object and model path.

#### Scenario: Dump agrees with the answer
- **WHEN** a reference is reported "drawn" in cascade 1 and a dump is taken on the same frame
- **THEN** the dump lists that reference under cascade 1

### Requirement: No cost while nobody asks
The caster record SHALL only be kept on frames for which an answer, a dump or the open F10 section asked.

#### Scenario: Unchanged frame
- **WHEN** `ab` compares a frame with and without an armed record
- **THEN** the images are identical
