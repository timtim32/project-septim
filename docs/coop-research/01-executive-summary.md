# 1. Executive summary

## The short answer

1. **Engine-level co-op with one host and no dedicated server is feasible, and our source access is what makes it
   feasible.** Every reference project needs a separate server process: TiltedEvolution (Skyrim Together Reborn),
   SkyMP and TES3MP (sections 2, 3b, 7) **[verified / published]**. None of them can run quest logic in one place.
   TiltedEvolution hooks a closed game and re-runs quest stages on every client. SkyMP rebuilt a Papyrus VM on its
   server and still has no quests. TES3MP runs scripts on every client and its own FAQ says questlines break.
   Our host runs the real engine, so it can be the single place where the game's rules run.

2. **Recommended architecture: a host-authoritative listen server inside the game process** (section 8):
   - The host's game simulates the world: quests, scripts, NPC AI, combat outcomes, loot, time and weather.
   - Clients run the same engine in a "presentation mode": they render the host's world, simulate only their own
     player, and send requests ("I hit X", "I take Y", "I chose topic Z") that the host decides.
   - World state travels as the save system's own change forms; a joining player receives an in-memory save.
   - Transport: GameNetworkingSockets (BSD-3, all three platforms), direct connection with UPnP/PCP first.

3. **The hard part is not networking and not bandwidth; it is two assumptions that run through the engine**
   **[verified]**:
   - **One loaded area per process.** `TES` holds one exterior grid centred on the player, one interior and one
     worldspace; animation, object scripts and Havok run only there (section 4.3).
   - **One player.** `pPlayer` appears 3,539 times in 164 files, with about 654 identity checks; quest stages,
     dialogue conditions, detection, crime and level scaling all mean "the one local player" (sections 4.4, 6.2).

4. **So the first version keeps the party together ("tethered").** All players share the host's loaded area, with a
   leash outdoors and shared transitions through load doors and fast travel. That avoids a multi-area engine rewrite
   (rated very high). Free roaming can follow later by letting a client simulate an area the host has not loaded,
   while the host keeps owning all data (section 8.4).

5. **In quests, "the player" is the host at first (P1); the most visible checks then learn about other players (P2).**
   Full per-call player context is rated very high and is not recommended (section 9.13).

6. **Bandwidth is small.** About 20–40 bytes per actor snapshot, 50–200 kbit/s per client and 0.25–1.0 Mbit/s host
   upload for five clients (six players) **[estimate]** (sections 5.12, 7.6, 8.6). A full save, the join snapshot, is
   0.70–0.84 MB, or 0.23–0.25 MB compressed, for the user's saves **[verified]** (section 6.5.3).

7. **Effort: roughly 50–81 engineer-weeks for full tethered co-op, 73–124 with free roaming**, test tooling included
   **[estimate]** (section 11.2). The quest-by-quest bug tail is the biggest uncertainty. Section 12 plans the tooling
   that keeps the user's manual testing to feel, one internet test per release and a few risky quests.

## What our engine gives us that the mods did not have

| Problem in the references | Why it happens there | What we do instead |
|---|---|---|
| Health and inventory drift (TE sends deltas that never resync) | No single source of truth | The host sends absolute values from its own simulation |
| Quests re-run on every client, joiners get no catch-up | Each client runs the whole game | Quest scripts run only on the host; the journal is mirrored; joiners get the host's save |
| 27.6k lines of hooking and reverse engineering (TE) | Closed binary | Direct calls at clear seams (`Main::OnIdle`, `AddChange`, the four script dispatch callers) |
| Runtime-created items never match across clients | Every client allocates IDs | The host is the only allocator of `0xFF` form IDs |
| Server re-implements game rules (SkyMP: about 128 of well over a thousand Papyrus natives) | Server has no engine | The host *is* the engine |
| Remote actors muted hook by hook | Mod cannot change AI code | Existing `bProcessMe` AI switch, plus a puppet mode in the engine |
| Animation sync by replaying actions plus 4,173 lines of hand-picked behaviour-graph variables (TE) | Skyrim's behaviour graphs | Oblivion's five animation sections replay directly with `Animation::ForceSection` |

## What stays hard regardless

- **Single-player rules:** pause in menus, sleep and wait, fast travel, level scaling, dialogue and crime need
  co-op rules (section 10), not just code.
- **Physics is not deterministic**, so lockstep is ruled out; the host owns ragdolls and moving clutter (section 9.10).
- **Melee latency:** clients predict their own hits; the host confirms damage (section 9.6).
- **Merges from viblivion** touch the same core files as co-op does (risk R3, section 11.3).

## Recommended next steps

1. Done on 2026-12-18: the user chose the recommended answer to every open question (section 11.4): tethered
   first, P1 then P2, downed and revive, the host's level, characters in the host's save plus export, 2–6 players,
   direct connection with UPnP/PCP.
2. Milestone **M0** (6–9 weeks): the core test tooling of section 12 (unit tests, sessions of several instances on
   one Mac, a desync detector), a transport skeleton, and four spikes that
   prove the riskiest assumptions: puppet movement, animation replay, live change-form application, a running world
   while the host is in a menu (section 11.1). Go / no-go after M0.
3. Only then an OpenSpec change for M1 ("walk together").
