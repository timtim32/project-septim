# render-comparison Specification

## Purpose
Measures what one live setting changes and only that (`vibctl ab`): the held frame drawn with the setting at two
values, compared buffer by buffer with the GPU cost when the run is profiled, so a fix can be proven with numbers in a
check file.

## Requirements

### Requirement: Compare a setting at two values
`vibctl ab Section:Key A B [--region R] [--buffers B,...] [--eps E]` SHALL hold the world, render the frame with the
setting at A and then at B, each once the frame has settled, and compare the requested probe buffers over the region
(default `full`, buffers `world,final,depth`). Afterwards the setting, the world hold and probe mode SHALL be as they
were before the command, also when it fails.

#### Scenario: Setting restored
- **WHEN** `Display:iContactShadowStrength` is 50 and `vibctl ab Display:iContactShadowStrength 0 100` is run
- **THEN** `vibctl get Display:iContactShadowStrength` reports 50, and the world is not held unless it was before

#### Scenario: Setting that is not live
- **WHEN** `ab` is run on a setting that applies only after Apply or a restart
- **THEN** the command fails with that reason and changes nothing

### Requirement: Settled frames
Each side SHALL be captured only after two consecutive captures of the region are identical in every requested
buffer, at least 16 frames after the value was drawn and at most 300. A pixel that returns to a value it had before
(it flickers on its own) SHALL be unstable: left out of the settle test and of the statistics, and counted per buffer.
The reply SHALL give the frames each side took and SHALL say when a side did not settle.

#### Scenario: Settle reported
- **WHEN** `ab` changes a setting that rebuilds pipelines
- **THEN** the reply gives `settle_frames` for A and B, each at least 16

### Requirement: Statistics per buffer
For each requested buffer the reply SHALL give the mean and largest absolute difference, the percentage of pixels
whose difference is above `--eps` (default 0), the bounding box of those pixels (or none), how many pixels have a
value on one side only, with the reason, and how many pixels are unstable. Colour buffers SHALL compare by their largest channel difference.

#### Scenario: Same value twice
- **WHEN** `vibctl ab Display:iContactShadowStrength 100 100 --buffers world,final,depth,sunVis,contact` is run on a
  held world
- **THEN** every buffer reports a largest difference of exactly 0 and 0% changed

#### Scenario: Contact shadows off and on
- **WHEN** at City Isle at 13:00 `vibctl ab Display:iContactShadowStrength 0 100 --buffers world,contact` is run
- **THEN** `world` changes in a small share of the screen (below 10%), and the same command with a region over the
  sky reports 0% changed

### Requirement: GPU cost when profiled
When the run was started with `Display:bVkProfile=1`, `ab` SHALL report each GPU bucket's median for A and for B,
taken with probe mode off over alternating windows of A and B. Otherwise the reply SHALL say the run is not profiled.

#### Scenario: Contact-shadow cost
- **WHEN** a profiled run runs `ab Display:iContactShadowStrength 0 100`
- **THEN** the reply gives `gpu_fx_cs` for A near 0 and for B above it

#### Scenario: Not profiled
- **WHEN** a run started without `bVkProfile` runs `ab`
- **THEN** the reply gives the buffer statistics and says GPU times are not profiled

### Requirement: Composite image
`ab` SHALL write one PNG of the final image cropped to the region: A, B and their difference amplified, side by
side, and give its path in the reply.

#### Scenario: Composite written
- **WHEN** `ab` finishes
- **THEN** the reply names a PNG that exists, three times the region's width and as tall as the region

### Requirement: A/B results in check files
A check file SHALL be able to test any field of an `ab` reply with `expect`.

#### Scenario: Pinned fix
- **WHEN** a check file runs `ab Display:iContactShadowStrength 0 100 --buffers contact` followed by
  `expect ab.buffers.contact.changed_pct < 10`
- **THEN** `vibctl check` passes or fails on that value
