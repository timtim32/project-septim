# Spec Delta

## Purpose

Tests of engine-independent code that run without the game or its data, on every platform the fork ships, so wire
formats and network logic are checked on each push instead of in play sessions.

## ADDED Requirements

### Requirement: Test target
The build SHALL provide a unit-test target that runs without game data and without a GPU, through the standard
CMake test runner, and exits non-zero when any test fails.

#### Scenario: Local run
- **WHEN** the test runner is started in a configured build folder
- **THEN** every test runs and the runner reports the number passed and failed

### Requirement: Tests in CI on all platforms
CI SHALL build and run the unit tests on Windows, Linux and macOS for every push and pull request, and fail the run
when a test fails.

#### Scenario: Broken decode
- **WHEN** a change breaks the decoding of one message type
- **THEN** the unit-test step fails on all three platforms and names the test

### Requirement: Golden wire-format fixtures
The repository SHALL keep encoded messages as binary fixture files, and a test SHALL decode each fixture and compare
it with its expected values on every platform. A change to the wire format SHALL require updating the fixtures in the
same change.

#### Scenario: Cross-platform agreement
- **WHEN** the fixtures written on macOS are decoded in the Windows and Linux CI runs
- **THEN** every decoded value equals the expected value

### Requirement: Round-trip coverage
For every co-op message type a test SHALL encode random valid values and decode them again, and SHALL check that each
field comes back equal or, for quantised fields, within its stated error bound.

#### Scenario: Quantised position
- **WHEN** 10,000 random positions inside the world bounds are encoded and decoded
- **THEN** every decoded position lies within the position quantisation bound of the original
