# Spec Delta

## MODIFIED Requirements

### Requirement: One run per check file
`vibctl check FILE` SHALL run the whole file in one game run or one co-op session: started from the file's `start` or
`session start` line, or attached to a running game with `--attach`. It SHALL quit a game or session it started at
the end, also when the check fails.

#### Scenario: Started run
- **WHEN** `vibctl check smoke.chk` is run with no game running
- **THEN** one game starts, the lines run in order and the game quits after the last line

#### Scenario: Started session
- **WHEN** `vibctl check coop-m0.chk` is run and its first line is `session start --clients 1`
- **THEN** a host and a client start, the lines run in order and both quit after the last line, also after a failure

## ADDED Requirements

### Requirement: Lines for an instance
In a check file that starts a session, a command line SHALL be able to begin with an instance target (`@host`,
`@c1` …), and the following `expect` lines SHALL test that command's reply. A line without a target SHALL go to the
host.

#### Scenario: Compare host and client
- **WHEN** a check runs `@host state`, keeps the reply, runs `@c1 state` and expects the client's game hour to equal
  the kept host hour within 0.01
- **THEN** the expectation prints PASS or FAIL with both values
