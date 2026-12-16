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

### Requirement: Measurement conditions
The runner SHALL record with every run the power source, whether low power mode is on, the thermal state and the load average before the run, and SHALL mark the run and its summary "not representative" when the Mac is on battery, in low power mode, under thermal pressure, or above the load threshold.

#### Scenario: Run on battery
- **WHEN** a benchmark runs while the Mac draws from its battery
- **THEN** the summary names the power source and marks the results not representative

#### Scenario: Run on mains power, idle
- **WHEN** a benchmark runs on mains power, low power mode off, no thermal pressure and the load below the threshold
- **THEN** the summary lists those conditions and carries no not-representative mark

### Requirement: Per-effect cost mode
The runner SHALL offer a cost mode that, per selected effect, alternates runs with that effect on and off with all other settings equal, discards a warm-up run, takes a configurable number of measured runs, and reports the effect's own GPU column and the total GPU difference with run-to-run spread.

#### Scenario: Measuring contact shadows
- **WHEN** the cost mode runs contact shadows in City Isle with three measured runs
- **THEN** the summary shows the contact shadow column's mean and spread over the on runs, the total GPU difference between on and off, and a screenshot of each that differs where the effect draws

### Requirement: Cost limits check
The benchmark tool SHALL keep a limits file with, per effect, the GPU column, scene, resolution, settings, limit in ms and the spec or proposal it comes from, and every cost-mode summary SHALL list each measured effect's mean, spread, limit and pass or fail.

#### Scenario: Effect over its limit
- **WHEN** an effect's measured mean exceeds its limit in a representative run
- **THEN** the limits table marks it failed with the measured mean and the limit

#### Scenario: Not representative
- **WHEN** the run is marked not representative
- **THEN** the limits table shows the measured values but no pass or fail verdict
