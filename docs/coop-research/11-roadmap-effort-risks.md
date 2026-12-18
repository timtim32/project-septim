# 11. Roadmap, effort and risks

Effort figures are in **engineer-weeks for one engineer who knows the codebase** and are **[estimate]** throughout.
They come from the difficulty ratings of sections 4.9, 5.12, 6.9 and 9.1 (S days, M 1–3 weeks, L 1–2 months, XL
more).
They exclude the long tail of quest-by-quest testing, which is listed separately.

## 11.1 Milestones

Every milestone ends in something two people can play, and every milestone keeps single-player unchanged.

### M0. Spikes and test tooling (go / no-go) — 6–9 weeks

Prove the four assumptions of section 9.20 before building on them, and build the tooling first (lesson from earlier
work in this fork: tooling before retries).

| Item | Done when |
|---|---|
| Two game instances on one Mac, each with its own `My Games` folder and save directory, started in background mode | Both run side by side from one command; a script can start a host and a client |
| Transport skeleton: GameNetworkingSockets behind a thin interface, a session handshake with build version and load-order hash, latency and loss simulation | Two instances connect over loopback with 100 ms simulated latency and 2 % loss |
| Unit tests in CI (section 12.3): test framework, encode/decode round trips, golden files, transport under loss | `ctest` passes on Windows, Linux and macOS in CI |
| Session check files and the desync detector skeleton (sections 12.5, 12.6) | `coop diff` and `coop net` answer in a two-instance session |
| Spike 5: a headless client (section 12.4) | A client without rendering joins, follows the host and answers `coop diff` |
| Spike 1: a `Character` puppet driven by recorded movement | A recorded walk, run, jump and swim replays smoothly on a puppet |
| Spike 2: animation replay with `ForceSection` | A recorded melee fight replays with the right attacks, blocks and idles |
| Spike 3: `LoadGame(flags)` applied to a live, 3D-attached reference | A door, a container and an NPC's inventory change on a live client without a reload |
| Spike 4: the host's world keeps running while its own player is in a menu | NPCs keep moving and time keeps passing with the inventory open |
| Network debugging tools | Packet log, per-channel bandwidth counters and a replication overlay in the dev tools |

The full tooling plan, including what is built in later milestones, is [section 12](12-test-tooling.md).

**Go / no-go:** if spike 3 fails, delta replication needs its own serialisers (adds 4–8 weeks). If spike 1 or 4 fails,
re-plan before going on.

### M1. Walk together — 6–10 weeks

Join by save snapshot (player records stripped), remote players as puppets with movement and animation, time and
weather from the host, the tethered area model with a leash, party transitions through load doors and fast travel,
text chat, host and join screens. **Playable result:** two players explore Cyrodiil together; NPCs on the client may
still be wrong.

### M2. Fight together — 8–12 weeks

NPC puppets on clients (AI off), actor snapshots with a priority accumulator, the `AttackHandling` resolve/present
split with predicted local hits, projectiles, magic effects, actor values and death, host-owned ragdolls, a separate
gameplay RNG, and the "player set" for detection, combat targeting, greetings and combat music (the first part of
section 9.3). **Playable result:** two players clear a dungeon together.

### M3. Quest together — 8–12 weeks

Host-only scripts (gating at the four dispatch callers), presentation commands routed to clients, client events as
requests, change-form delta replication, inventory, containers, doors and locks, the journal mirror, remote dialogue
UI, host-allocated created forms, and player model P1. **Playable result:** two players play the main quest's first
chapters and a guild questline.

### M4. Play together — 8–12 weeks

The co-op rules of section 10: votes for sleep, wait and fast travel; downed and revive; per-player crime and jail;
factions and fame per player; `PartyLevel()`; client characters in the host's save plus export; followers and horses;
connectivity tier 0 (UPnP/PCP, LAN discovery); up to six players; options to turn each rule to its most vanilla form.
**Playable result:** a full co-op release candidate for the tethered model.

### M5 and later (optional)

| Item | Effort |
|---|---|
| Player model P2 (any-player semantics, rewards to the talking player) | 6–12 weeks, driven by quest testing |
| Join codes, STUN and a TURN relay (one small VPS) | 2–4 weeks plus running the service |
| Delegated areas: free roaming, NPC ownership hand-over, non-blocking host loads | 12–20 weeks |
| Headless host (dedicated server from the same engine, no rendering) | 3–6 weeks |

## 11.2 Total effort

| Scope | Engine work | Testing and bug tail | Total |
|---|---|---|---|
| M0 | 6–9 (including the core test tooling) | – | 6–9 weeks |
| M0–M2 (explore and fight together) | 23–36 | 3–5 | 26–41 weeks |
| M0–M4 (full tethered co-op) | 42–65 | 8–16 | **50–81 weeks** |
| Plus free roaming (M5 delegated areas) and P2 | +18–32 | +5–11 | **73–124 weeks** |

Engine work includes the test tooling of [section 12](12-test-tooling.md) (about 10–16 weeks in all). The testing
and bug-tail column assumes that tooling removes roughly a third of the testing work it would otherwise take
**[estimate]**.

**[estimate]** For comparison: TiltedEvolution's multiplayer logic proper is about 35k lines on top of a 27.6k-line
hooking layer, built by a team over several years (section 2.11); SkyMP is about 106k lines (section 3b.8). Our
estimate is lower because the hooking layer, the server-side game logic and most special cases disappear when the host
runs the real engine; it is not lower because the problem is small.

**The bug tail is the real uncertainty.** Every questline that scripts around "the player" needs a play-through in
co-op. Oblivion has well over a hundred quests [assumption]; testing the main quest, the four guilds, the Arena,
the Dark Brotherhood, Shivering Isles and Knights of the Nine is weeks of play by itself.

## 11.3 Risks

| # | Risk | Likelihood | Impact | Mitigation |
|---|---|---|---|---|
| R1 | The "one player" assumption has a longer tail than the 654 identity checks suggest (plugin data compares against form `0x14` in scripts and conditions that cannot be counted from source, section 6.2.5) | high | high | P1 first (the host is the player); classify sites by group (section 9.3); quest-driven P2 later |
| R2 | `LoadGame(flags)` is unsafe on live references | medium | medium | Spike 3 in M0; fall back to hand-written serialisers per form type |
| R3 | Merges from viblivion main conflict with co-op changes in core files (`Actor.cpp`, `HighProcess.cpp`, `Main.cpp`, `TESScriptFunctions.cpp`) | high | medium | Keep co-op code in its own folder; small, guarded call sites; merge often |
| R4 | The `AttackHandling` split breaks the fork's Game Feel features | medium | medium | Do the split as a refactor with single-player tests before any networking |
| R5 | Blocking loads on the host freeze every client | certain in the tethered model | low | Party transitions behind a shared loading screen (section 10.5) |
| R6 | Mods with scripts that assume one player | high | low–medium | Same load order enforced; a "co-op safe" list; no engine work |
| R7 | OBSE script mods: OBSE commands also run only on the host; string and array variables must be in the join transfer | medium | medium | Include the OBSE co-save in the join snapshot (section 9.19) |
| R8 | Host CPU: more actors in high process when players spread across the leash | low | medium | Leash distance tuned by measurement; priority accumulator caps bandwidth, not CPU |
| R9 | Connectivity: about 1 in 10 sessions fails without a relay (section 7.5) | medium | medium | Tier 0 with UPnP/PCP and a documented VPN fallback; relay in M5 |
| R10 | Latency makes melee against NPCs feel wrong for clients | medium | medium | Predicted local hits (section 9.6); measure at 100 ms in the M0 harness |
| R11 | Test cost: every check needs two running games | certain | medium | The tooling plan of [section 12](12-test-tooling.md): unit tests in CI, sessions of several instances, desync and authority detectors, session bundles |

## 11.4 Decisions

The user answered the open questions on 2026-12-18. Every answer was the recommended option.

| # | Question | Decision |
|---|---|---|
| Q-A | Where may players be? | **Tethered first, free roaming later** (section 8.4): M1–M4 tethered, delegated areas in M5 |
| Q-B | Who is "the player" in quests and dialogue? | **P1 first, then P2** (section 9.13) |
| Q-C | Player death | **Downed and revive; a party wipe reloads the host's last save**; "Original Oblivion" uses the vanilla rule (section 10.10) |
| Q-D | Level scaling | **The host's level** (section 10.6) |
| Q-E | Where client characters live | **In the host's save and exported to the client**; quest progress is never imported (section 10.11) |
| Q-F | Player count | **2–6** (changed from 2–4 later on 2026-12-18) |
| Q-G | Connectivity in the first release | **Direct address with UPnP/PCP, LAN discovery and a VPN fallback**; join codes and a relay later (M5) |

The next step is milestone M0 (section 11.1); an OpenSpec change follows only after its go / no-go.
