# Spec Delta

## Purpose

Development commands that make co-op state measurable without anyone watching two screens: network figures, a
field-by-field comparison of replicated state, fault injection, and the experiments of milestone M0.

## ADDED Requirements

### Requirement: Network figures
`vibctl coop net` SHALL return, per peer, the round-trip time, loss, bytes per second per lane in each direction, the
queued messages and the session state. The F10 overlay SHALL show the same figures in a Co-op section while a session
runs.

#### Scenario: Two-instance session
- **WHEN** `coop net` is sent to the host of a session with one client
- **THEN** the reply has one peer with RTT, loss and per-lane bandwidth

### Requirement: Replicated state comparison
`vibctl coop diff` SHALL compare the replicated state of the host with each client, field by field, and return every
mismatch with the object, the field, both values and the tolerance used. It SHALL cover at least game time, weather
and every player, and accept a filter by kind or reference.

#### Scenario: In sync
- **WHEN** a client has joined and both instances have run for 10 s
- **THEN** `coop diff` returns no mismatches for time, weather and players

#### Scenario: Forced mismatch
- **WHEN** the game hour is set on the client alone with a development command
- **THEN** `coop diff` returns a mismatch for `GameHour` naming both values

### Requirement: Fault injection
`vibctl coop lag PEER MS LOSS`, `coop drop PEER` and `coop kill PEER` SHALL change a peer's simulated link, disconnect
it, or end its process without a clean quit. The host SHALL log each loss of a peer as an event.

#### Scenario: Client crash
- **WHEN** `coop kill c1` is sent during a session
- **THEN** the client's process is gone and the host records a peer-lost event within its time-out

### Requirement: Puppet spike
A development command SHALL record a character's movement on one instance and play it back on a puppet `Character`
with AI off, on the same or another instance. The command SHALL report the mean and maximum position error against the
recording and the number of snap corrections.

#### Scenario: Recorded walk
- **WHEN** a recorded 20-second walk, run and jump is played back on a puppet
- **THEN** the report gives the position error and snap count, and the puppet's AI did not act during playback

### Requirement: Animation replay spike
A development command SHALL record the animation sections of an actor (group, action, variant and time per section)
and replay them on another actor. It SHALL report, per section, how many frames the replayed group or action differed
from the recording.

#### Scenario: Recorded fight
- **WHEN** a recorded melee exchange with attacks, blocks and idles is replayed
- **THEN** the report gives the mismatching frames per section

### Requirement: Live change-form spike
A development command SHALL write a reference's change data on one instance and apply it to the same reference on
another instance while that reference is loaded and visible, without a reload. It SHALL report whether the applied
state reads back equal.

#### Scenario: Door, container, inventory
- **WHEN** a door is opened, a container emptied and an NPC's inventory changed on the host and their change data
  applied on the client
- **THEN** the client reads back the same open state, contents and inventory, and the game keeps running

### Requirement: World-in-menu spike
A development setting SHALL keep the world simulating while the local player has a pausing menu open. With it on, game
time, AI and physics SHALL advance; the local player SHALL take no input from the world.

#### Scenario: Inventory open
- **WHEN** the setting is on and the inventory is open for 10 s near a walking NPC
- **THEN** the game hour has advanced and the NPC has moved

### Requirement: Headless client spike
A development start option SHALL run a client that simulates and takes part in a session without rendering frames.

#### Scenario: Headless join
- **WHEN** a headless client joins a session
- **THEN** it appears in `coop net` on the host and answers `coop diff` with no mismatches for time and players
