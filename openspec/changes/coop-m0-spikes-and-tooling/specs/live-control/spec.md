# Spec Delta

## MODIFIED Requirements

### Requirement: One game at a time
Only one run or one session started by `vibctl` or the benchmark runner SHALL run at a time. A session's instances
SHALL run together under the session's single lock. A start while another run or session runs SHALL wait for it,
saying which run or session it is waiting for, or fail with `--no-wait`.

#### Scenario: Parallel sessions
- **WHEN** two sessions run `vibctl start` at the same time
- **THEN** one game starts and the other start waits until that game has quit

#### Scenario: Co-op session and a benchmark
- **WHEN** a co-op session with a host and two clients runs and `bench.py` is started
- **THEN** the benchmark waits until the whole session has quit

## ADDED Requirements

### Requirement: Co-op sessions
`vibctl session start [--save NAME] --clients N [--headless N] [--latency MS --loss PCT]` SHALL start a host instance
and N client instances (1 to 3), each in its own run folder, join the clients to the host, and return once every
instance is in the world. `vibctl session quit` SHALL end every instance and free the lock.

#### Scenario: One client
- **WHEN** `vibctl session start --save "Save 9" --clients 1` is run
- **THEN** two games run, each with its own run folder, the client has joined, and the command returns once both are
  in the world

#### Scenario: Failure cleans up
- **WHEN** a client fails to join within its time-out
- **THEN** `session start` ends every instance it started, frees the lock and reports which instance failed and why

### Requirement: Instance targets
Every `vibctl` command SHALL accept an instance target (`@host`, `@c1`, `@c2`, `@c3`) while a session runs, and SHALL
go to the host when no target is given.

#### Scenario: Ask the client
- **WHEN** `vibctl @c1 state` is run during a session
- **THEN** the reply is the client's state, with its own player position

### Requirement: Light client instances
Client instances started by a session SHALL run in a smaller window and at a lower frame cap than the host by default
(960×540 at 30 fps), with sound off, in the background, and these defaults SHALL be overridable per session.

#### Scenario: Defaults
- **WHEN** a session starts with one client and no overrides
- **THEN** `@c1 state` reports a 960×540 window and a 30 fps cap, and `@host state` the run's usual settings
