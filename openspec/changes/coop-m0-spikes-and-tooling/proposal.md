# Proposal

## Why

The co-op research (`docs/coop-research/`, decisions taken on 2026-12-18) recommends a host-authoritative listen
server built into the engine, and plans milestone M0 before any co-op feature: the test tooling first, then five
spikes that check the riskiest assumptions, ending in a go / no-go. Without M0, every later milestone would be built on
untested assumptions. Every co-op test would also need two games and a person watching both screens. Section 12 of
the research plans the tooling that replaces that person.

## What Changes

- **Co-op core library** (`src/Coop/`), kept free of engine headers where possible:
  - a thin transport interface, with GameNetworkingSockets as its first backend and a loopback backend;
  - a session handshake: build version, load-order hash, player limit;
  - a simulated link: latency, jitter, loss, reordering, duplication;
  - a netlog: every message with frame and time.
- **Unit tests in CI:** a single-header test framework with `ctest`, run on Windows, Linux and macOS. They cover
  encode/decode round trips, golden binary fixtures for the wire format, the transport under simulated loss, and the
  join-snapshot strip and chunk round trip.
- **Several instances on one Mac:**
  - `vibctl session start/quit` with a **session lock** in place of the per-run lock for a session's instances;
  - instance targets (`@host`, `@c1` … `@c3`) and smaller, slower client windows;
  - check files that address instances, so one check runs a whole session.
- **Debug commands for co-op:** `coop net` (peers, RTT, loss, bandwidth per channel), `coop diff` (replicated state
  compared field by field between host and clients, the desync detector's first form), `coop lag`, `coop drop`,
  `coop kill`, and a Co-op section in the F10 overlay.
- **Five spikes**, each reached through a development command and answered by a check file:
  1. a `Character` **puppet** driven by recorded movement (AI off);
  2. **animation replay** of the five animation sections with `Animation::ForceSection`;
  3. **live change-form application**: `LoadGame(flags)` on a live, 3D-attached reference (door, container, NPC
     inventory);
  4. the host's **world keeps running while its own player is in a menu**;
  5. a **headless client** that skips rendering.
- **A go / no-go report** (`docs/coop-research/13-m0-results.md`) with each spike's measured result and the decision
  it leads to (per section 11.1 of the research).
- No co-op feature is visible to players: there is no host or join menu yet, and everything is in development builds
  only (the same rule as live control). Single-player is unchanged.

How to verify in game, without the user: `toolchain/tools/checks/coop-m0.chk` starts a session at City Isle (Save 9,
60 fps host, 30 fps small client window, sound off), with a simulated link of 100 ms latency and 2 % loss. The client
must see the host's player as a puppet within 30 units of the host's position, and `coop diff` must report no
mismatches for time, weather and the host player. The check then runs each spike's commands and expects their numbers:
- puppet: snap corrections and mean position error;
- animation: section mismatch against the recording;
- change forms: the door, container and inventory read back the same;
- menu: game time and an NPC's position advance with the inventory open;
- headless client: joins and answers `coop diff`.

## Capabilities

### New Capabilities

- `coop-transport`: the transport interface and its backends, the session handshake, the simulated link and the
  netlog, all development-only in M0.
- `coop-debug`: development commands for co-op: `coop net`, `coop diff`, `coop lag/drop/kill`, the F10 Co-op section,
  and the spike commands (puppet, animation replay, live change forms, world-in-menu, headless client).
- `unit-tests`: the C++ unit-test target, golden wire-format fixtures and the CI step on all three platforms.

### Modified Capabilities

- `live-control`: "One game at a time" becomes one run **or one session** at a time; a session starts several
  instances under one lock, with instance targets for every command.
- `game-checks`: a check file may start a session and address an instance per line; "One run per check file" becomes
  one run or one session per check file.

## Impact

- New: `src/Coop/` (transport, handshake, link simulation, netlog, digests), `src/DevTools/` co-op commands, a test
  target under `tests/` and `CMakeLists.txt` (`enable_testing`, the test framework header in `src/ThirdParty/`).
- Engine call sites behind "a session is active" or a development command only: `Main::OnIdle` (receive after IO
  post-processing, send after projectiles), `Actor`/`Character` (puppet drive with `bProcessMe` off),
  `Animation::ForceSection`, `TESForm::LoadGame` on live forms (spike 3), the menu-mode skip in `Main::OnIdle` (spike
  4), and the render call in `Main::OnIdle` (spike 5).
- Dependencies: GameNetworkingSockets (BSD-3) and what it needs for encryption, built for Windows, Linux and macOS
  through `toolchain/tools/get_deps.py`; a single-header test framework.
- Tooling: `toolchain/tools/vibctl/vibctl.py`, `toolchain/tools/runlock.py`, `toolchain/tools/checks/coop-m0.chk`,
  CI workflows (`.github/workflows/`).
- Docs: `docs/live-control.md` (sessions and co-op commands), `docs/building.md` (the dependency and tests), the M0
  results in `docs/coop-research/13-m0-results.md`.
