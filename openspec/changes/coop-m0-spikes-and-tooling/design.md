# Design

## Context

See proposal.md (Why) and the research in `docs/coop-research/`, sections 8 (architecture), 9.20 (what a prototype
must prove), 11.1 (M0) and 12 (test tooling). Facts this design relies on, all checked in the source:

- `Main::OnIdle` runs the whole frame on one thread: input poll and IO post-processing (`Main.cpp:2778-2784`), the
  `vibctl` safe point (`Main.cpp:2762`), calendar, scripts, process lists, the player, Havok, projectiles
  (`Main.cpp:3011`), UI, then `Swap`/render (`Main.cpp:3043`). Menu mode skips calendar, AI, the player, the grid,
  physics and projectiles (research section 4.5).
- Live control already has a socket thread that hands work to the main thread's safe point (`src/DevTools/Server.cpp`,
  `Channel.h`): the same pattern fits the transport.
- `vibctl start` makes a run folder per run, links the game folder's entries into it (including the shader cache),
  and takes `viblivion-run.lock` through `toolchain/tools/runlock.py`, shared with `bench.py`.
- The pipeline cache path comes from `VK_RHI_SHADER_CACHE` (`src/RHI/Vulkan/VkDraw.cpp:189-191`) and is written
  through a `.tmp` file and a rename.
- `bProcessMe`/`SetActorsAI` turns an actor's AI off but also skips `Actor::Update` (research section 5.1).
- `Animation::ForceSection(section, group, action, time, seqIndex)` sets one animation section (`Animation.cpp:1897`).
- Every form with save state has `SaveGame(flags)`/`LoadGame(flags)`; `SetUseNumericIDArray` gives buffers with raw
  form IDs (research section 6.5).
- There is no C++ test framework and no `enable_testing()` in the build.
- Third-party packages come from `toolchain/tools/get_deps.py` (pinned, SHA-256 checked) or the platform's package
  manager (`find_package`), per platform.

## Goals / Non-Goals

**Goals:**
- A co-op core that later milestones extend rather than replace: the transport interface, the message framing, the
  netlog and the digest format stay.
- Tooling that later milestones only add checks to.
- A measured answer per spike, written down, that decides the go / no-go.

**Non-Goals:**
- No replication of NPCs, combat, quests, inventory or scripts (M1 and later). The spikes use development commands, not
  a replication layer.
- No host or join menu, no release build support, no NAT traversal (UPnP comes in M4).
- Spike code is not production code: it may stay behind development commands or be removed after the decision. Only the
  transport, the tooling and the tests are meant to last.

## Decisions

### D1. `src/Coop/` as a library with an engine adapter
`src/Coop/core/` holds the transport interface, framing, handshake, link simulation, netlog and digests, with no engine
headers, so the unit tests link it alone. `src/Coop/engine/` holds the few engine adapters (time, weather and player
state for `coop diff`, the frame hooks). *Alternative:* code in the engine folders. That was rejected: it cannot be unit
tested and it conflicts with viblivion merges (research risk R3).

### D2. Our own reliable UDP behind `ITransport` (decided by the user, 2026-12-18)
Three layers, bottom up:
- **Datagram sockets:** a loopback hub (in-process, for unit tests and later the host's own player) and a UDP socket
  (IPv4/IPv6, non-blocking, Windows and POSIX).
- **Link simulation** between the datagram socket and the connection: latency, jitter, loss, reordering and
  duplication act on datagrams, so the reliable lane above still delivers everything. This fixes the flaw of placing
  the simulation above a library that is already reliable.
- **Connection:** handshake datagrams, a reliable ordered lane (sequence numbers, ack bitfields, resend after a
  measured RTO) and an unreliable lane, both in one datagram where they fit. It also splits and reassembles large
  messages (the join snapshot), keeps an RTT and loss estimate, times out after 10 s of silence, and paces sending
  with a simple budget.

`ITransport` (listen, connect, send on a lane, poll events, disconnect, per-peer statistics) hides all of it, so a
GameNetworkingSockets backend can replace the layers later for encryption and NAT traversal (M5) without touching
callers.
*Alternatives:* GameNetworkingSockets now (protobuf and OpenSSL on three platforms; not in Homebrew), and ENet (needs
a patched socket layer for the simulation). The user chose our own layer.

### D3. One network thread, queues to the main thread
The backend runs on its own thread. The main thread drains incoming messages at the existing safe point after IO
post-processing and queues outgoing ones after projectiles, before render. Nothing in the main loop waits on the
network.

### D4. Wire format: small framing, explicit quantisation, golden fixtures
Each message has a type (u16), a size and a little-endian body written by hand-written encode/decode functions with
explicit quantisation (no reflection, no protobuf for game messages). Every message type has a round-trip test and at
least one golden fixture under `tests/fixtures/`. The handshake carries a protocol version. A fixture change means the
wire format changed, and the version must go up.

### D5. Load-order hash
The hash is SHA-256 over the active plugins in load order, each as name, size and CRC32. A mismatch reply names the
first differing plugin. It is computed once at start; the CRC pass over `Oblivion.esm` (265 MB) runs on a thread
during the main menu. A cache keyed by modification time and size avoids repeating it.

### D6. Sessions in vibctl
- `vibctl session start` takes a **session lock** (the same `viblivion-run.lock`, holder "session" with its instance
  list), creates one run folder per instance, and starts the host with `--coop-host PORT`. It then starts each client
  with `--coop-join 127.0.0.1:PORT`.
- `.vibctl-session.json` in the runs folder records the instances (port file, pid, role), so `@c1` finds its game.
- `session quit` and the watchdog end every instance.
- **Shader cache:** the host uses the linked shared cache. Each client gets an APFS clone (`cp -c`) of the cache
  folder in its run folder and `VK_RHI_SHADER_CACHE` pointing at it. Clients never write the shared cache, and the
  clone costs almost nothing on macOS. Other platforms use a plain copy.
- `bench.py` takes the same lock and waits for a session.

### D7. `coop diff` through digests, not full dumps
Each instance can build a **replicated state record**: per object kind (time, weather, player) a list of fields with
values and tolerances. `coop diff` asks the host and each client for their records through `vibctl` (not over the game
network), so it works even when replication is broken, and compares them in `vibctl`. The same record, hashed per
object, becomes the in-game desync detector in M1; M0 builds only the record and the comparison.

### D8. Spike designs
1. **Puppet:** `coop rec-move REF SECONDS` records position, heading, velocity and movement flags at 30 Hz.
   `coop play-move REF FILE` plays them back on a second `Character` with AI off, through the character controller
   with velocity toward the interpolated target and a snap above 64 units. To keep the reduced `Actor::Update` that
   puppets need, a puppet flag is added next to `bProcessMe`. It skips AI and package code but keeps animation, the
   controller and 3D updates. The answer is the position error statistics and the snap count.
2. **Animation:** `coop rec-anim REF` records the five sections' group, action, sequence variant and time on change.
   `coop play-anim REF FILE` calls `ForceSection` per event on a puppet. The answer is the mismatching frames per
   section. A recorded melee exchange at the duel spot is the test case.
3. **Live change forms:** `coop save-form REF FLAGS` writes a reference's change buffer with raw IDs, and
   `coop load-form REF FILE` applies it with `LoadGame(flags)` on a loaded reference. It is tested on a door (open
   state), a container (contents) and an NPC (inventory, equipment) while visible. The answer is the read-back equality,
   any crash or assertion, and whether the 3D follows (door rotation, equipped models).
4. **World in menu:** a development setting `Coop:bWorldInMenu` splits the menu-mode skip in `OnIdle`. With it on, the
   world parts run and the local player's input and movement do not. The answer is the time and NPC movement with the
   inventory open, plus any error events.
5. **Headless client:** a start option `--coop-headless` skips `Swap`/render and the UI draw, and keeps the
   simulation. The answer is joining, `coop diff` and the CPU time per frame.

### D9. The session in M0 replicates only time, weather and the host player
This is enough to test the transport, the diff and the puppet in a real session. The host sends its time globals and
weather once a second, and its player state at 30 Hz. The client shows the host's player as a puppet through spike 1's
code. Nothing else is replicated in M0.

### D10. Unit tests
A minimal test harness of our own (`tests/Check.h`, `tests/TestMain.cpp`: `TEST_CASE`, `CHECK`, `REQUIRE`, a name
filter and `--write-fixtures`) in place of doctest, so no third-party file has to be fetched. A `septim_tests` target
links `CoopCore`, with `enable_testing()` and `add_test`. CI adds a test job per platform to the existing workflows,
built without game data. Release packages list their files explicitly, so the test binary is never shipped.

## Risks / Trade-offs

- [Our reliability layer has subtle bugs (resend storms, reordering, large-message reassembly)] → property tests
  over the link simulation with loss, reordering and duplication; a soak test of 100,000 messages in CI.
- [`LoadGame(flags)` crashes or leaves the 3D stale on live references] → that is the spike's answer, not a failure of
  M0; the fallback (hand-written appliers per form type, +4–8 weeks) is recorded in the go / no-go report.
- [The puppet flag touches `Actor::Update`, which viblivion merges also touch] → a single guarded branch at the top,
  off unless a puppet is flagged.
- [Two instances heat the Mac] → client at 960×540, 30 fps, sound off; checks are short (memory rule: one short smoke
  run per check).
- [Headless clients do not animate (Gamebryo culls invisible animation)] → acceptable for state checks; recorded in the
  report. Animation checks use a rendered client.
- [The Esm CRC pass slows the start] → computed on a thread during the main menu and cached by size and modification
  time.

## Migration Plan

Development builds only; nothing changes for players or release packages. Rollback is reverting the change. The session
lock is backward compatible: a plain `vibctl start` and `bench.py` behave as before when no session runs.

## Open Questions

- The exact snap threshold and interpolation delay for puppets are tuned in spike 1 and reported. They do not change
  the specs.
