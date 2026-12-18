# 12. Test tooling: as little manual testing as possible

Co-op multiplies the cost of every test: each check needs two to four games, a network, and someone to notice that
something on one screen differs from another. Section 11 already names that as a risk (R11) and the quest-by-quest bug
tail as the biggest uncertainty. This section plans the tooling that moves almost all of that work from the user to
automated checks. Everything here is a plan **[estimate]**; facts about today's tooling are **[verified]** in
`docs/live-control.md`, `src/Repro.h`, `src/DevTools/` and `toolchain/tools/`.

## 12.1 Goals

1. **The user plays for fun and for feel, not to find bugs.** Anything with a measurable answer is checked by a tool.
2. **Data first.** A desync, a duplicated item or a missed script gate shows up as a number or an event, not as
   something someone has to spot in a screenshot. Pictures only for what data cannot say (how movement looks).
3. **Every bug the user does see becomes a one-keypress bundle** that rebuilds the whole session (host and clients)
   and turns into a regression check.
4. **Cheap enough to run often:** one command, short runs, muted, 60 fps cap, in the background, as the existing runs
   do. No multi-scene suites unless asked.
5. **Most checks need no game at all** and run in CI on all three platforms.

## 12.2 What exists today

The fork already has most of the building blocks for one game instance **[verified]**:

| Tool | What it does | Co-op use |
|---|---|---|
| `vibctl` live control | JSON-per-line control of a development build over 127.0.0.1: state, console, input (`key`, `pad`, `click`, `ui`), refs, freeze, events ring, shots, probes | The control channel for every instance in a session |
| `vibctl start` runs | Each run gets its own folder (`build/<platform>/runs/<time>-<label>/`) as working and user folder, a copy of the ini and one save; muted, 60 fps, background (`VIBLIVION_BACKGROUND=1`), intro skipped, watchdog | Instances already do not share ini, saves or logs |
| Run lock | `viblivion-run.lock` (`toolchain/tools/runlock.py`): one run per game folder, shared with `bench.py` | Must allow a **session** of several instances (12.4) |
| Check files (`.chk`) | Commands plus `expect` lines, `keep`, `sh` steps; exit code 1 on failure; 30+ checks in `toolchain/tools/checks/` | Extend with per-instance targets and cross-instance expectations (12.5) |
| Repro scripts (`src/Repro.h`) | Console lines plus `@hold`, `@press`, `@tap`, `@wait`, `@expect`, `@fps` fixed step, automatic restore | Scripted player behaviour on a client without anyone at the keyboard (12.7) |
| Issue reports (Shift+F10) | Bundle with state, pick, shot, events, ini, save and a `repro.chk` | Extend to gather all instances of a session (12.10) |
| Events ring | 4096 events: loads, settings, shaders, cells, warnings, combat | Add net, desync and authority events (12.6) |
| CI | `lint.yml` (clang-format, clang-tidy on changed lines), `release.yml` builds Windows, Linux, macOS | Add unit tests of the network layer (12.3) |

What is missing: a unit-test framework (CMake has no `enable_testing` and there is no C++ test library
**[verified]**), more than one run per game folder, and anything that compares two games.

## 12.3 Layer 0: unit tests without the game (CI, every push)

Keep the co-op core (`src/Coop/`) free of engine headers wherever possible: transport, message encoding, quantisation,
the playback clock, the priority accumulator, ownership epochs, the load-order hash, join-snapshot chunking. That code
gets plain unit tests.

| Test | What it proves |
|---|---|
| Encode/decode round trip per message type, with random values (property tests) | Every field survives; quantisation error stays inside its bound |
| **Golden files**: encoded messages committed as binary fixtures, decoded on every platform | Windows, Linux and macOS agree on the wire format (byte order, packing) without a cross-platform play test |
| Playback clock with recorded and synthetic jitter traces | Delay adapts, extrapolation stops at its limit, no speed jumps beyond 10 % |
| Priority accumulator with 200 synthetic actors | Bandwidth stays under budget, no actor starves |
| Ownership state machine: grants, releases, late messages, epochs | A stale owner's update is always dropped |
| Transport over loopback with simulated latency, loss, reordering and duplication (GameNetworkingSockets has these knobs) | Reliable channels deliver in order exactly once; the session survives 10 % loss |
| Join snapshot: a real save through strip, compress, chunk and reassemble | The player records are gone; the rest is byte-identical |

**Tool:** a single-header test library (doctest or Catch2), `enable_testing()` and a `ctest` step in CI on all three
platforms. **Effort: S** for the framework, then tests grow with the code.

## 12.4 Layer 1: several instances on one Mac

| Need | Plan |
|---|---|
| Several runs at once | A **session lock** in `runlock.py`: one lock per session instead of per run, held by the session's runner. Other sessions and `bench.py` still queue behind it |
| Shared shader cache | Instances of one session share the game folder; the shader cache is written by the host only, or each instance gets its own cache folder in its run folder (decide in M0 by measurement) |
| Load on the Mac | Clients run in a small window (for example 960×540), at 30 fps and with `iSceneScale` 50 %; the host at 60 fps |
| Starting a session | `vibctl session start --save "Save 9" --clients 1 [--latency 100 --loss 2]`: starts the host, waits until it listens, starts the clients with `--join`, returns when all are in the world |
| Addressing instances | `vibctl @host state`, `vibctl @c1 console "player.GetPos x"`; without a target, the host |
| Ending | `vibctl session quit` stops all instances and frees the lock, also after a failure (the watchdog covers each one) |

### Headless clients (spike in M0)

A client that skips `Swap`/render (the engine already separates simulation from rendering in `Main::OnIdle`,
section 4.2) costs a fraction of a rendered one. Three headless "bot" clients plus a rendered host make four-player
tests possible on one laptop. **Risk [assumption]:** Gamebryo culls animation of invisible objects, so a headless
client may not animate puppets; that is fine for state checks, not for animation checks. **Effort: M.**

## 12.5 Layer 2: session check files

Extend the `.chk` language with instance targets and cross-instance comparison. Example of a check for M2:

```
session start --save "Save 9" --clients 1 --latency 100 --loss 2
@host console "player.placeatme 00023A3E 1 300 0"     # a bandit 300 units in front of the host
keep bandit                                           # the reply names the new reference
@c1 wait replicated ${bandit.ref}                     # the client has its puppet
@c1 repro checks/coop/attack-3-times.repro            # the client's player attacks it
@host expect ref ${bandit.ref} health < ${bandit.health}
coop diff --ref ${bandit.ref}                         # host and client agree on every replicated field
expect diff.mismatches == 0
coop invariants
expect invariants.violations == 0
session quit
```

New commands, each a small addition to `vibctl`:

| Command | Answer |
|---|---|
| `wait replicated REF` | Waits until the instance has the host's reference (or times out) |
| `coop diff [--ref REF] [--kind actors,containers,quests,globals,time]` | Field-by-field differences of replicated state between host and each client, with tolerances for positions (12.6) |
| `coop invariants` | Violations of the invariants of 12.6 since the session started |
| `coop net` | Per peer: RTT, loss, bandwidth per channel, queue sizes, epochs |
| `coop drop c1`, `coop kill c1`, `coop lag c1 250 5` | Fault injection: disconnect, crash (kill -9), change the simulated link |
| `coop vote yes` / `coop vote no` | Answers a party vote (sleep, fast travel) as that player |

## 12.6 Automatic detectors (always on in development builds)

These turn whole bug classes into events and counters that any check, and any manual play, collects for free.

| Detector | How | Catches |
|---|---|---|
| **Desync detector** | The host sends a digest (hash per replicated object, per field group) every second on a debug lane; each client hashes its own copy and logs a `desync` event naming the object and field group | Missed replication, wrong apply order, drift (TiltedEvolution's largest bug class, section 3.15) |
| **Authority guard** | On a client, any world-changing call outside "apply a host message" raises an `authority` event with the call site: `SetStage`, `AddChange` on a host-owned form, a created-form allocation, a gameplay `Random()`, a world-changing script command | Every script gate and `pPlayer` site that was missed (section 9.3, 9.13): the 654-site work becomes a list the game prints |
| **Conservation check** | The host keeps a count per item type and gold across containers, actors and the world; every change must come with a host event | Duplication bugs (gold, quest items, double activation: a known TiltedEvolution class, section 3.15) |
| **Ownership check** | Every replicated actor has exactly one simulation owner; epochs only grow | Ownership races (the D model, section 8.4) |
| **Puppet health** | Per remote actor: snap corrections per minute, mean and p95 playback delay, extrapolation time, animation section mismatch against the owner's last event | Jitter and animation desync as numbers instead of "it looks choppy" |
| **Script class counter** | Commands run per replication class on each instance (section 9.13) | A presentation command that never reaches a client, a world command that runs on one |

The F10 overlay gets a **Co-op panel** with peers, RTT, loss, bandwidth, the counters above and, for the crosshair
reference, its owner, epoch and digest. A debug view draws the **host's position as a ghost** next to each puppet on
a client, for the few problems that must be seen.

## 12.7 Scripted players and recorded sessions

- **Repro scripts as players.** The existing directives (`@hold forward 2s`, `@press attack`, `@tap jump`, `@view`,
  `@expect`) already drive a player without a keyboard. A client runs one with `vibctl @c1 console "repro FILE"`.
  Add three directives: `@face REF` (turn toward a reference), `@goto REF|x y z` (walk there, path-following is
  enough on simple ground) and `@activate REF`.
- **Bot peer (no game).** A small program that speaks the protocol and plays a scripted client: join, walk a path,
  send requests ("take item", "hit", "choose topic"), record everything the host sends. It tests the host's side of
  every request without a second game, so it runs in seconds. **Effort: M.**
- **Session recording.** Every instance can write a **netlog** (all messages with frame and time) and its input. A
  `netlog.py` viewer prints bandwidth per channel and message type, and decodes a time range. Physics is not
  deterministic, so a recording is not replayed for exact equality: it is replayed for **invariants** (no desync, no
  violation, the quest stage is reached).

## 12.8 Quests: finding the risky ones without playing them all

The bug tail is quest content (section 11.2). Three tools shrink it:

1. **Script risk scanner (no game).** Oblivion's plugins carry the source text of their scripts: `Oblivion.esm`
   holds thousands of `SCTX` (script source) subrecords, for script records as well as quest-stage and dialogue result
   scripts **[verified]** (for example `scn SE09RootGateMania02SCRIPT`). A script reads the
   load order's quest, dialogue and object scripts and scores each quest by its "one player" assumptions:
   `player.` commands, `GetIsID player`, `GetDistance player`, `IsActionRef player`, player-named functions such as
   `GetPCInFaction` and `ModPCFame` (58 vanilla names, section 6.2.5), `MenuMode` blocks, `MessageBox` buttons and
   time skips. The output is a ranked list per quest with the lines that matter. It tells the user which quests to
   play, and tells the P2 work (section 9.13) which functions matter most. **Effort: S–M.**
2. **Stage sweep (game, automated).** For each quest: on the host, `SetStage` through its stages in order (as a tester
   would with the console); after each stage `coop diff --kind quests,globals,refs` and `coop invariants`. It does
   not prove the quest is playable, but it proves that every stage's state and result-script effects reach every
   client. **Effort: S** once 12.5 exists; a full sweep is a long run, so it runs on request, not by default.
3. **Agent playtests (optional).** The agent can drive both instances through `vibctl` (`ui`, `key`, `pad`, Repro
   scripts) through a quest's first steps, with the detectors of 12.6 watching. This is slower than the stage sweep
   and cannot judge fun, but it finds blocked quests without the user.

## 12.9 Static checks in the source

- **`pPlayer` site annotations.** Every use of `pPlayer` in behaviour code gets a short tag (`// coop: local`,
  `// coop: any`, `// coop: acting`, section 9.3). An extension of `lint.py` lists untagged sites in changed code and
  prints the totals per folder. That makes the 654 identity checks a burn-down list, and it catches new single-player
  assumptions that merges from viblivion bring in (risk R3).
- **Command classes.** A lint check that every script command has a replication class (section 9.13), so a new OBSE
  or viblivion command cannot slip in unclassified.

## 12.10 When the user does play: one keypress, full repro

Shift+F10 in a session makes a **session bundle**: the host asks every client for its bundle over the network and
stores them together with the host save (with all client characters), each instance's state, the last netlog minutes,
the last digests and the detector events. `vibctl session start --report NAME` restarts the same session (host,
clients, positions, hour) from it, and its generated `repro.chk` becomes the regression check once fixed. The user
never has to describe how to reproduce a co-op bug.

## 12.11 What stays manual

| Manual test | When | Why no tool |
|---|---|---|
| Feel of melee and movement at real latency | End of M1 and M2, 15–30 minutes | Feel cannot be measured; the numbers of 12.6 only narrow it down |
| One session over the internet with a friend (UPnP, NAT) | Once per release candidate | Real routers and NATs cannot be simulated on one Mac |
| A few quests from the risk list (12.8) | M3 and M4 | The scanner points at them; the tools cannot judge whether a quest is still sensible |
| Fun and rules (votes, death, levelling) | M4 | Design judgement |

Everything else (joins, leaves, transfers, sync of every system, duplication, faults, latency profiles, regressions)
is automated.

## 12.12 Test tiers

| Tier | Command | Runs | Time |
|---|---|---|---|
| Unit | `ctest` | every push, CI, all platforms | under a minute |
| Smoke | `vibctl check checks/coop/smoke.chk` | after each co-op change, locally | about 2 minutes: host and one client, join, walk, one fight, one container, one stage, diff and invariants |
| Milestone | `vibctl check checks/coop/m<N>/*.chk` | before a merge to main | 10–20 minutes |
| Stage sweep, latency matrix (0 / 100 ms 2 % / 250 ms 5 %), four players | on request | when asked | long |

## 12.13 Effort and placement in the roadmap

| Tooling | Milestone | Effort |
|---|---|---|
| Unit-test framework, golden files, transport tests | M0 | S–M |
| Session lock, `session start`, instance targets, small clients | M0 | M |
| Netlog and `netlog.py`, simulated link, fault injection | M0 | S–M |
| Desync detector, `coop diff`, Co-op panel | M0 (skeleton), grows each milestone | M |
| Headless client | M0 spike, finished in M2 | M |
| Authority guard, script class counter, conservation check | M2–M3 | M |
| Bot peer | M2 | M |
| Repro directives `@face`, `@goto`, `@activate` | M1 | S |
| Script risk scanner, `pPlayer` annotation lint | M1 (before the P1 work) | S–M |
| Stage sweep | M3 | S |
| Session bundles and `--report` restart | M3 | M |

**Total [estimate]:** about 10–16 engineer-weeks of tooling. M0 grows from 4–6 to **6–9 weeks**; the rest spreads
over M1–M4. In return the testing and bug-tail share of section 11.2 is expected to shrink by roughly a third, and the
user's manual testing is reduced to the short list of 12.11.
