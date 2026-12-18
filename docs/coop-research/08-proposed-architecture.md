# 8. Proposed architecture

This section turns the findings of sections 2–7 into one architecture. It is a design proposal **[estimate]**, not
an implementation plan; [section 11](11-roadmap-effort-risks.md) phases it. Section numbers in brackets point to the
evidence.

## 8.1 Design principles

1. **One game, one truth.** The host's game process is the only place where world logic runs to a result: quests,
   scripts that change the world, NPC AI, combat outcomes, loot, time and weather. Clients present that world and
   simulate only their own player. This removes the class of bugs that dominates TiltedEvolution's history: state
   computed on several machines and relayed as deltas that drift (section 3: about 25 % of its fixes are desyncs,
   plus duplication bugs).
2. **Use the engine's own seams.** We own the source, so every replication point is a direct call in the engine, not a
   hook on a function found by reverse engineering. TiltedEvolution's client is 44.6k lines, of which 27.6k is the
   hooking and reverse-engineering layer (section 2); that layer falls away entirely.
3. **Reuse the save system's model.** Oblivion already describes "what changed in the world" as change forms with
   per-type change flags (section 6). That is the replication format for world state, and the join snapshot is a save.
   TiltedEvolution already sends NPC appearance with the save system's buffer, and SkyMP persists per-reference change
   records (sections 2 and 3b): both point the same way.
4. **Listen server, not dedicated server.** The host runs the game normally and adds a server module in the same
   process. Nobody needs to run anything else. TES3MP, TiltedEvolution and SkyMP all require a separate server
   process (sections 2, 3b and 7.2); we do not.
5. **Single-player stays untouched.** All network code sits behind "is a session active". Single-player and the
   "Original Oblivion" switch behave exactly as before.

## 8.2 Process and roles

```
 Host machine (one process)                         Client machine (one process)
 +---------------------------------------+          +---------------------------------------+
 | Oblivion engine (full simulation)     |          | Oblivion engine (presentation mode)   |
 |  - quests, scripts, AI, combat rules  |          |  - renders host's world               |
 |  - host's own player (local)          |          |  - simulates only the local player    |
 |  - remote players as Character puppets|          |  - NPCs and remote players as puppets |
 |         |                ^            |          |         |                ^            |
 |  Replication layer: change capture,   |          |  Replication layer: apply state,      |
 |  snapshots, relevance, RPC handling   |          |  send own player + requests           |
 |         |                ^            |          |         |                ^            |
 |  Session module (listen server)       |  UDP     |  Session module (client)              |
 |  Transport (own reliable UDP)         |<-------->|  Transport (own reliable UDP)         |
 +---------------------------------------+          +---------------------------------------+
```

- **Host = server + client in one process.** The host's own player uses the same code path as remote players' input
  where that keeps the rules identical (hits, loot requests), through a loopback connection. SkyMP's network layer has
  exactly this shape: a real backend, a mock and a "combined" backend under one user-id space (section 3b).
- **Clients run the full engine in "presentation mode":** AI off for every NPC (`bProcessMe`/`SetActorsAI` already
  exists, section 5), quest and global scripts off, world-changing script commands turned into requests, gameplay RNG
  unused.
- **No dedicated server.** A headless host (the engine without rendering) is possible later because the engine already
  separates simulation from `Swap`/render in `Main::OnIdle` (section 4), but it is not needed.

## 8.3 Authority model

Two kinds of authority, kept apart on purpose:

| Authority | Meaning | Who |
|---|---|---|
| **Data authority** | Decides the persistent value: quest stages, globals, inventories, container contents, lock state, actor values, bounty, time, weather, created forms | Always the host |
| **Simulation authority** | Runs the per-frame behaviour that produces state: movement, animation, AI packages, physics bodies | The local player for their own character; the host for everything else (tethered model); optionally a client for an area only it has loaded (delegated model, 8.4) |

Rules:

- A client may **propose** but never **decide** data: "I hit actor X with weapon Y", "I take item Z from container C",
  "I activate door D", "I chose dialogue topic T". The host applies the engine's own rules and broadcasts the result.
- The local player's **movement and animation** are client-authoritative (trusted friends, no anti-cheat), so movement
  feels as responsive as single-player (section 7: only the local player needs prediction).
- The local player's **attacks** are predicted locally (swing, sound, hit-stop) and resolved on the host (damage,
  stagger, death). This needs `AttackHandling` split into "resolve" and "present" (section 5.12, item 6).
- Every simulation-authority grant carries an **epoch / sequence number** so late messages from a former owner are
  dropped (TiltedEvolution's ownership epochs, Fiedler's authority sequence numbers; sections 2 and 7).

## 8.4 The area model: the biggest decision

The engine has exactly one loaded area per process: one exterior grid centred on `pPlayer`, one interior, one
worldspace, and animation, object scripts and Havok run only there (section 4.3). Three ways to handle players in
different places:

| Model | How | Engine work | Play | Rating |
|---|---|---|---|---|
| **T. Tethered** | All players share the host's loaded area. Clients load the same cells. Leash in exteriors, party transitions through load doors and fast travel (section 10) | Small: the grid stays centred on the host's player; clients centre their render grid on themselves but stay inside the host's area | Players stay together, as in Baldur's Gate 3 transitions or a Souls-like co-op session | **medium** |
| **D. Delegated areas** | Players may split. A client in an area the host has not loaded becomes the **simulation owner** of that area's NPCs and objects; all data changes still go to the host, which stores them as change forms for cells it has not loaded | High: hand-over of actors between owners, AI running on a client, host applying changes to unloaded cells | Free roaming | **high** |
| **M. Multi-area host** | The host simulates every player's area itself | Very high: a `LoadedArea` object instead of the `TES` singleton, ~230 query sites, several Havok worlds, non-blocking loads; host CPU cost grows per area | Free roaming, cleanest authority | **very high** |

**Recommendation.** Build **T** first, and design every message and data structure so that **D** can follow without a
rewrite (simulation owner as a field on every replicated actor from day one, the host already stores changes for
unloaded cells through the change-form system). **M** is not recommended: it fights the engine's deepest structure
for a benefit (free roaming) that D also gives. TES3MP and TiltedEvolution both use D-like distributed simulation and
both suffer from owner switching bugs (sections 2 and 7), which is why D is a second step with hysteresis and the host
as arbiter, not the starting point.

## 8.5 Replication channels

| Channel | Direction | Delivery | Rate | Content | Source of truth |
|---|---|---|---|---|---|
| **Player state** | client → host → clients | unreliable, newest wins | 30 Hz | position, heading, velocity, move flags, animation sections (group, action, variant, time), equipped items | the owning client |
| **Actor snapshots** | host → clients | unreliable, priority accumulator | 10–30 Hz per actor by relevance | as player state, for NPCs and creatures | host |
| **Animation events** | owner → others | reliable ordered per actor | on change | `ForceSection` arguments, idle form ID, attack start, cast start, death | the simulation owner |
| **World events** | host → clients | reliable ordered | on change | change-form deltas: refs enabled/disabled/moved, inventories, locks, doors, quest stages, globals, actor values, created forms | host |
| **Requests (RPC)** | client → host | reliable ordered | on action | activate, hit, take/put item, dialogue choice, minigame result, vote | client proposes, host decides |
| **Session** | both | reliable | rare | join, load order hash, join snapshot (a save), votes, chat, leave | host |

Notes:

- **Animation as events.** Oblivion's animation state is five sections, each a 16-bit group code, an action, a
  sequence variant and a time; `Animation::ForceSection(section, group, action, time, seqIndex)` takes exactly that
  (section 5.6). This is far simpler than TiltedEvolution's action replay plus 4,173 lines of hand-picked behaviour
  graph variables (section 2), because Oblivion has no behaviour graphs.
- **Movement playback.** Remote characters play back on a per-actor jitter-adaptive clock (TiltedEvolution: 16–250 ms
  delay, up to 150 ms extrapolation, about 65 ms total at 20 ms ping, section 2). Copy that design.
- **Relevance.** In the tethered model everything loaded is relevant to everyone; a priority accumulator (closer,
  in combat, on screen → higher rate) keeps bandwidth bounded. The delegated model adds the cell-grid relevance that
  TiltedEvolution, TES3MP and SkyMP all use (sections 2, 3b, 7).

## 8.6 Bandwidth and CPU budget [estimate]

| Item | Estimate | Basis |
|---|---|---|
| Actor snapshot | 20–40 bytes | section 5.12 |
| One moving actor at 20–30 Hz | 0.5–1 KB/s | section 5 |
| 30-actor fight, per client | 15–30 KB/s (120–240 kbit/s) | section 5 |
| Typical per-client load (exploring, small fights) | 50–200 kbit/s | section 7 |
| Host upload for 3 clients | 0.15–0.6 Mbit/s | section 7 |
| Host upload for 5 clients (6 players) | 0.25–1.0 Mbit/s | section 7, scaled per client |
| Join snapshot | one host save, compressed | section 6 |
| Host CPU overhead | small next to the game itself (serialisation of a few dozen actors, 30 Hz) | assumption, to measure |

Halo: Reach ran 16 players on 250 kbit/s host upload (section 7); our target of 6 players is far below what home
connections offer. **Bandwidth is not the risk; engine assumptions are.**

## 8.7 Identity of objects

| Object | Network identity |
|---|---|
| Forms and references from plugins | Their form ID. Every player runs the same load order, checked by a hash of plugin names and sizes at join (section 10) |
| Runtime-created forms (`0xFF......`): spells, potions, enchanted items, dropped items, summons | **Allocated only by the host.** A client that creates one (spellmaking, alchemy) sends a request; the host creates it and broadcasts the new form. TiltedEvolution never matches these across clients (section 2); with one allocator the problem disappears |
| Remote players | A runtime-created NPC base form plus reference, made by the host, with the player's appearance from their character data (TiltedEvolution sends this with the save buffer, section 2) |
| Each machine's own player | Form `0x14` (`pPlayer`) locally. On the wire, every player has a session player ID; the host maps "player 0x14 of client N" to that client's remote-player reference |

## 8.8 Where the network code hooks into the frame

`Main::OnIdle` runs the whole frame on one thread (section 4.2):

1. **Receive and apply** right after input and IO post-processing (`Main.cpp:2784`), next to the existing `vibctl`
   safe point (`Main.cpp:2762`). That point already exists to run work from another thread at a safe moment.
2. **Simulate** as today (on clients: player and puppets only).
3. **Capture and send** after projectiles (`Main.cpp:3011`), before UI and render.

The transport runs on its own thread and only exchanges message queues with the main thread, the same pattern as the
dev-only `vibctl` socket thread (sections 4.8 and 4.9, E1).

## 8.9 Scripts and "the player"

- **Host only:** quest scripts, stage and dialogue result scripts, global scripts, magic script effects on
  host-simulated actors.
- **Simulation owner:** object scripts on references (`OnActivate`, `GameMode` blocks on actors and objects) run where
  the reference is simulated (the host, in the tethered model).
- **Clients:** run no world-changing script. Purely local commands (UI messages to their own player, sounds, camera)
  are sent by the host to the player concerned.
- **Clients send events, not effects:** activating, picking up or hitting something is a request; the host sets the
  action reference and runs the script block itself.
- **Effects reach clients as resulting state** (change forms), never as replayed commands, because commands roll
  against local state (a leveled `AddItem` would roll a different item, section 6.2.4). Presentation commands
  (`MessageBox`, sounds, fades, menus) are routed to the client of the player concerned.
- **Who is "the player"?** Scripts and conditions name one player (`player.additem`, `GetIsID player`,
  `GetDistance player`, stage conditions and result scripts run against `pPlayer`, section 6.3). The recommended path
  is **P1** (on the host, "the player" is the host's character and remote players act like companions) for the first
  version, then **P2** (a curated set of conditions and functions treats every player, or the talking or acting
  player, as "the player"). Full per-call player context (P3) is rated very high and not recommended. Section
  [9.13](09-sync-design.md) works this out.

## 8.10 Sessions

| Step | What happens |
|---|---|
| Host | Loads a save (or starts a game), chooses "Host co-op", gets an address or join code |
| Join | Client connects, sends build version and load-order hash; host checks both and the player limit (2–6) |
| Character | Client sends its character (from the host's save if it played here before, otherwise from its exported character file) |
| Snapshot | Host writes a save of the current world into memory and sends it; client loads it in presentation mode |
| Live | Channels of 8.5; host creates the client's remote-player reference |
| Leave | Host stores the client's character in its save and exports it to the client; the reference is disabled |
| Host leaves | Session ends for everyone (host migration is out of scope); clients keep their exported characters |

## 8.11 Transport and connectivity

Decided on 2026-12-18 while building M0: **our own reliable UDP layer** (lanes, acks, resend, splitting of large
messages, link simulation beneath it) behind a thin transport interface, with no new dependency. GameNetworkingSockets
(section 7.7) stays the candidate for encryption and NAT traversal later (M5), behind the same interface. Original
recommendation (section 7.7): GameNetworkingSockets (BSD-3, reliable and unreliable lanes, encryption, IPv6, all
three of our platforms). Release 1 connects by address with UPnP/PCP port mapping and LAN
discovery, and documents Tailscale/ZeroTier as the fallback. A later release adds join codes through a small
signalling service with public STUN and a TURN relay (one small VPS, about €6/month). Valve's relay network needs a
game shipped on Steam and Epic Online Services has licence risks for this project, so neither is planned.
