# Tasks

## 1. Unit tests and the co-op core skeleton

- [x] 1.1 Add a minimal test harness (design D10; replaces doctest), `enable_testing()` and a `septim_tests` target with one
  placeholder test; verify `ctest` in `build/macos` reports 1 passed and the release packaging leaves the target out.
- [x] 1.2 Create `src/Coop/core/` (no engine headers) and `src/Coop/engine/` and link the core into the game and the
  test target. Verify the build with `ninja -C build/macos`, and that `src/Coop/core/` includes no `src/Oblivion`,
  `src/TESShared` or `src/Gamebryo2.0` header (a lint rule in `toolchain/tools/lint.py`).
- [ ] 1.3 Add a unit-test job for Windows, Linux and macOS in `.github/workflows/`, without game data. Verify by a push
  to the branch that the three jobs run and pass, and that a deliberately failing test fails them (then revert).
- [x] 1.4 Document the test target and how to run it in `docs/building.md`; verify that the documented command runs as
  written.

## 2. Transport, framing and handshake

- [x] 2.1 Wire format per design D4: framing, little-endian writers and readers, quantisation helpers. Verify with
  round-trip tests (10,000 random values per field type, position within its bound).
- [x] 2.2 `ITransport`, the loopback datagram hub, the link simulation on datagrams (latency, jitter, loss, reordering,
  duplication) and the connection layer (design D2: reliable ordered and unreliable lanes, acks and resend, splitting
  of large messages, RTT and loss estimate, time-out). Verify with unit tests: 1,000 reliable messages arrive exactly
  once and in order at 10 % loss with reordering and duplication; the unreliable lane never blocks the reliable one; a
  4 MB message arrives intact at 2 % loss; a 100,000-message soak test passes.
- [ ] 2.3 UDP datagram backend for Windows and POSIX (non-blocking, IPv4 and IPv6). Verify with the 2.2 tests over
  real sockets on 127.0.0.1 in CI on all three platforms.
- [ ] 2.4 Session handshake: protocol version, build version, load-order hash (design D5, computed on a thread and
  cached), player limit of six, refusal reasons. Verify with unit tests (different plugin size named, seventh player
  refused), and in game that the hash of the user's load order is computed during the main menu without a frame over
  50 ms (events).
- [ ] 2.5 Golden fixtures for every message type so far under `tests/fixtures/`, decoded in CI on all three platforms;
  verify the CI jobs pass with the fixtures written on macOS.
- [x] 2.6 Netlog (every message with frame, time, lane, type, size, in the run folder) and
  `toolchain/tools/netlog.py` (bandwidth per lane and type per direction). Verify on a netlog recorded by a unit
  test that the summary's totals equal the bytes sent.
- [x] 2.7 Network thread and main-thread queues (design D3): receive at the safe point after IO post-processing, send
  after projectiles, all behind "a session is active". Verify that a development build without `--coop-host` or
  `--coop-join` opens no co-op socket (`lsof` on the process). Verify that its frame time at City Isle (Save 9,
  60 fps cap) matches the build before this change within noise, from one short run's `state` fps and events.

## 3. Sessions in vibctl

- [x] 3.1 `--coop-host PORT` and `--coop-join ADDR:PORT` start options in development builds. Verify with two
  instances started by hand from a terminal: both log the session as connected.
- [ ] 3.2 Session lock in `runlock.py` and `vibctl session start/quit` (design D6). The lock holder is "session" with
  its instances. Each instance gets its own run folder, clients get an APFS-cloned shader cache through
  `VK_RHI_SHADER_CACHE`, and clients run at 960×540 and 30 fps with sound off, in the background. Verify:
  `session start --save "Save 9" --clients 1` returns with both in the world; `bench.py` started meanwhile waits and
  names the session; a client that cannot join makes `session start` end every instance, free the lock and name the
  instance.
- [ ] 3.3 Instance targets `@host`, `@c1` … `@c5` for every `vibctl` command. Verify that `@c1 state` returns the
  client's own player position and window size during a session.
- [ ] 3.4 Check files: `session start` lines and per-line instance targets in `vibctl check`. Verify with a small check
  that compares the host's and the client's game hour and prints PASS with both values, and that quits both
  instances after a deliberate failure.
- [ ] 3.5 Document sessions, instance targets and session check lines in `docs/live-control.md`; verify the documented
  commands run as written.

## 4. Replication for M0 and the co-op debug commands

- [ ] 4.1 Host sends time globals and weather once a second, and its player state at 30 Hz. The client applies time
  and weather and shows the host's player as a puppet `Character`, created at join with the host's race and appearance
  (design D9). Verify in a session that `@c1 refs` lists the puppet within 30 units of the host's position.
- [ ] 4.2 Replicated state records for time, weather and players, and `vibctl coop diff` with kind and reference
  filters (design D7). Verify: no mismatches 10 s after a join, and a mismatch for `GameHour` with both values after
  setting the hour on the client alone.
- [ ] 4.3 `vibctl coop net`, and the Co-op section in the F10 overlay (peers, RTT, loss, bandwidth per lane). Verify
  that `coop net` on the host lists one peer, with an RTT between 190 and 260 ms at 100 ms simulated latency each way.
- [ ] 4.4 `coop lag`, `coop drop`, `coop kill`, and a host event when a peer is lost. Verify that `coop kill c1` ends
  the client's process and that the host records the peer-lost event within its time-out.
- [ ] 4.5 Document the co-op commands in `docs/live-control.md`; verify that the documented commands run as written.

## 5. Spikes

- [ ] 5.1 Spike 1, puppet (design D8.1): the puppet flag next to `bProcessMe`, plus `coop rec-move` and
  `coop play-move`. Verify on a recorded 20 s walk, run and jump at City Isle: the command reports mean and maximum
  position error and the snap count, and the puppet's AI package did not change during playback.
- [ ] 5.2 Spike 2, animation replay (design D8.2): `coop rec-anim` and `coop play-anim` with `ForceSection`. Verify on
  a recorded melee exchange (attacks, blocks, idles) that the command reports mismatching frames per section.
- [ ] 5.3 Spike 3, live change forms (design D8.3): `coop save-form` and `coop load-form`. Verify on a door, a
  container and an NPC's inventory while they are visible: whether each reads back equal, whether the 3D follows, and
  that no crash or assertion occurred (events, log).
- [ ] 5.4 Spike 4, world in menu (design D8.4): the `Coop:bWorldInMenu` development setting. Verify with the
  inventory open for 10 s near a walking NPC that the game hour advanced, the NPC moved and no error event came.
- [ ] 5.5 Spike 5, headless client (design D8.5): `--coop-headless`, plus `session start --headless N`. Verify that a
  headless client joins, appears in `coop net`, answers `coop diff` without mismatches for time and players, and
  report its CPU ms per frame.

## 6. Build, agent check and go / no-go

- [ ] 6.1 Build, lint clean, `ctest` passes locally and in CI on all three platforms.
- [ ] 6.2 Agent check `toolchain/tools/checks/coop-m0.chk`, without the user, in one short session at City Isle
  (Save 9, host at 60 fps, one 960×540 client at 30 fps, sound off, 100 ms latency, 2 % loss), numbers first:
  - the puppet near the host's position;
  - `coop diff` clean for time, weather and players;
  - `coop net` figures;
  - each spike's figures (5.1–5.5).
  Evidence goes in `build/macos/review/coop-m0-spikes-and-tooling/`, with one pair of shots (host and client) only
  for how the puppet looks.
- [ ] 6.3 Write `docs/coop-research/13-m0-results.md`: per spike the measured result and its label, the go / no-go
  per section 11.1 of the research, the transport's measured behaviour (our own UDP layer, design D2), and what changes in the
  M1 plan. Link it from `docs/coop-research/README.md`.
- [ ] 6.4 Add to the review-with-user change: watching a host and a client side by side for how the puppet moves (feel
  of the 100 ms delay), and one session between this Mac and a Windows or Linux machine on the local network when one
  is at hand.

## Workflow follow-up

- The go / no-go in 6.3 decides whether the M1 change ("walk together") is proposed next or the plan is revised first.
- Archive this change after the user has read the M0 results.
