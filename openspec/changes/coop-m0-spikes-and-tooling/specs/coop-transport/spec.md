# Spec Delta

## Purpose

Connects game instances for co-op: one instance hosts inside its own game process, others join it, and messages
travel reliably or unreliably between them, with tools to simulate bad networks and record traffic.

## ADDED Requirements

### Requirement: Host inside the game process
A game instance SHALL be able to host a session in its own process and accept joining instances, with no separate
server program. In this change hosting and joining SHALL exist only in development builds and only on request
(a command or a start option); a game that is not asked to host or join SHALL open no network socket for co-op.

#### Scenario: Host and join on one machine
- **WHEN** one instance is asked to host and a second instance is asked to join it at 127.0.0.1
- **THEN** both report the session as connected, and no other process is running

#### Scenario: Single-player untouched
- **WHEN** a development build runs without a host or join request
- **THEN** it opens no co-op socket and its frame time is the same as without the co-op code, within measurement noise

### Requirement: Session handshake
A joining instance SHALL send its build version and a load-order hash of its plugin names, sizes and checksums. The
host SHALL refuse the join, with a reason both sides log, when either differs or the session already has six
players.

#### Scenario: Different plugin
- **WHEN** a client whose load order holds one plugin of a different size joins
- **THEN** the host refuses with reason "load order differs" and names the plugin

#### Scenario: Seventh player
- **WHEN** a seventh instance joins a session with six players
- **THEN** the host refuses with reason "session full"

### Requirement: Reliable and unreliable lanes
The transport SHALL offer reliable ordered delivery and unreliable newest-wins delivery on separate lanes, so a lost
unreliable message never delays a reliable one.

#### Scenario: Reliable order under loss
- **WHEN** 1,000 numbered reliable messages are sent over a link with 10 % simulated loss
- **THEN** all 1,000 arrive exactly once and in order

### Requirement: Simulated link
A development build SHALL simulate latency, jitter, loss, reordering and duplication per peer, settable at start and
while the session runs.

#### Scenario: Latency shows in RTT
- **WHEN** a session runs with 100 ms simulated latency each way
- **THEN** the reported round-trip time is between 190 and 260 ms

### Requirement: Netlog
Each instance in a session SHALL be able to record every message it sends and receives, with frame number, time,
lane, type and size, into its run folder. A tool SHALL summarise a netlog as bandwidth per lane and message type.

#### Scenario: Bandwidth summary
- **WHEN** a recorded two-minute session's netlog is summarised
- **THEN** the summary lists bytes per second per lane and per message type for each direction
