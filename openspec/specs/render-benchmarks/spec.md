# render-benchmarks Specification

## Purpose
Makes the cost and look of rendering changes measurable in the same scenes on every run.

## Requirements
### Requirement: Fixed benchmark scenes
The repository SHALL contain benchmark scene definitions that load a save, set the game hour and weather, optionally move to a cell, and quit after a fixed time, using the existing harness settings.

#### Scenario: Running a scene
- **WHEN** the runner starts the City Isle scene
- **THEN** the game loads Save 9 at 13:00, records frames, and quits on its own

### Requirement: GPU time per effect
With the profiler on, each backend effect SHALL report its GPU time in its own column of VkProfile.csv.

#### Scenario: SSAO on
- **WHEN** a scene runs with SSAO strength above 0
- **THEN** VkProfile.csv has an ambient-occlusion column with non-zero values and the scene column no longer includes it

### Requirement: Settings untouched
The runner SHALL restore the user's ini exactly after every run, including runs that fail.

#### Scenario: Aborted run
- **WHEN** the game is killed during a benchmark
- **THEN** the ini equals the one from before the run

### Requirement: Summary and image comparison
The runner SHALL write per scene the GPU and CPU mean, p50, p95 and p99, per category and per effect, with warm-up frames reported separately, and SHALL compare screenshots between two configurations.

#### Scenario: Comparing two builds
- **WHEN** two runs of the same scene are compared
- **THEN** the summary shows the GPU difference per effect and the image difference per channel
