# game-checks Specification

## Purpose
Turns what the agent checks by hand with `vibctl` into repeatable checks: a file of commands and expectations on
their returned values, run in one game run, that says PASS or FAIL with the actual values.

## Requirements

### Requirement: Check file format
A check file SHALL hold, one per line: `vibctl` commands without the `vibctl` prefix, `expect` lines, and comments
starting with `#`. An optional first `start` line SHALL give the run's start options. A command line SHALL read the
same as at the command line.

#### Scenario: Copied from a session
- **WHEN** a `mark Hair-shadow` line and a `get Display:bSunShadows` line are copied from commands run by hand
- **THEN** the check file runs them unchanged

### Requirement: Expectations on reply values
An `expect` line SHALL test a field of the last command's structured reply, named by its path, with `==`, `!=`, `<`,
`<=`, `>`, `>=`, `~=` (equal within a tolerance) or `contains`. A field that does not exist SHALL fail the expectation.

#### Scenario: Numeric expectation
- **WHEN** the line `expect state.interior == 0` follows a `state` command at City Isle
- **THEN** the expectation passes

#### Scenario: Missing field
- **WHEN** an expectation names a field the reply does not have
- **THEN** it fails, naming the missing field

### Requirement: One run per check file
`vibctl check FILE` SHALL run the whole file in one game run: started from the file's `start` line, or attached to a
running game with `--attach`. It SHALL quit a game it started at the end, also when the check fails.

#### Scenario: Started run
- **WHEN** `vibctl check smoke.chk` is run with no game running
- **THEN** one game starts, the lines run in order and the game quits after the last line

### Requirement: PASS or FAIL with actual values
`vibctl check` SHALL print every expectation with PASS or FAIL and the actual value, and SHALL exit non-zero when any
expectation fails or a command fails. A failed command SHALL stop the file, and the lines after it SHALL be reported
as not run.

#### Scenario: Failing expectation
- **WHEN** an expectation `expect get.value == 1` meets the value 0
- **THEN** the line is printed as FAIL with the actual value 0, and the exit status is non-zero

### Requirement: Checks kept in the repository
The repository SHALL keep check files in one folder, with a smoke check that starts a run, tests the state, a setting
round trip and a console command, and quits.

#### Scenario: Smoke check
- **WHEN** the smoke check is run on a working build
- **THEN** every expectation passes in one run
