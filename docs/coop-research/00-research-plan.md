# 0. Research plan: co-op for Project Septim

Research date: 2026-12-18. Status: plan, written before the research itself. Nothing in the game was changed.

## Goal

Find out **how hard it is to build drop-in co-op into the engine itself**, and what architecture it should have, so
that a later OpenSpec change can start from facts instead of guesses.

Hard requirements given by the user:

1. **Engine-level.** We own the source (viblivion is a source-level reimplementation). The design must use that, and
   must not be limited to what a hook-based mod can do. TiltedEvolution (Skyrim Together Reborn) is a **reference for
   the problems**, not a template for the solution.
2. **One player hosts.** The host's game is the authority: quests, world state and the save belong to the host;
   everyone else's quest progress follows the host.
3. **No dedicated server if at all possible.** The host's own game process is the server (listen server).
4. **Research only.** No code in this phase.

## Research questions

| # | Question | Main sources |
|---|---|---|
| Q1 | How is TiltedEvolution built: process model, server, transport, message encoding, entity model, ownership/authority of NPCs, cell handling? | TiltedEvolution source (`Code/server`, `Code/client`, `Code/encoding`) |
| Q2 | What does TiltedEvolution synchronise per system (actors, animation, combat, magic, inventory, objects, quests, time, weather, party), how, and where does it break? | TiltedEvolution source, CHANGELOG, README, comments |
| Q3 | Which engine structures in viblivion decide how co-op can work: main loop, cell/grid loading, process lists, the player singleton, menu mode and pausing, time? | `src/Oblivion`, `src/TESShared` |
| Q4 | How do actors, AI, combat, magic, animation and Havok work, and which of them are deterministic or replicable? | `src/Oblivion/AI`, `Magic`, `src/BSHavok` |
| Q5 | How do scripts, quests, dialogue, the save system (change forms), form IDs and random numbers work, and can the save system's delta model be reused as a replication model? | `src/Oblivion`, `src/TESShared` |
| Q6 | What do other engine-level projects (TES3MP/OpenMW, others) and the networking literature say about listen servers, NAT traversal, relays and state replication? | Web, TES3MP source/docs, library docs |
| Q7 | Which gameplay rules of Oblivion conflict with co-op (pause on menus, sleep/wait, fast travel, level scaling, dialogue, crime, lockpicking, death), and what are the options per rule? | Q2–Q5 results, design reasoning |
| Q8 | What is the effort, the phasing and the risk? | Synthesis |

## Method

- **Code reading, not guessing.** Every engine claim carries an evidence label (same labels as
  `docs/rendering-research/`): **[verified]** (checked in source), **[published]** (cited third party),
  **[estimate]**, **[assumption]**. TiltedEvolution facts are **[verified]** against its source at commit
  `13ff0b5` (2026-11-13).
- **Parallel tracks.** Q1–Q2 (reference), Q3–Q5 (our engine) and Q6 (prior art and networking) are independent and
  are researched in parallel. Q7–Q8 are synthesised from them.
- **No measurements in this phase.** Bandwidth and CPU numbers are estimates; a later prototype measures them.
- The cloned TiltedEvolution repository is kept outside this repository (scratchpad) and is not committed.

## Deliverables (in `docs/coop-research/`)

| # | Document | Answers |
|---|---|---|
| 0 | Research plan (this file) | Scope, questions, method |
| 1 | Executive summary | The short answer: feasibility, architecture, effort |
| 2 | TiltedEvolution: architecture | Q1 |
| 3 | TiltedEvolution: what is synchronised and where it breaks | Q2 |
| 3b | SkyMP: a server-authoritative reference | Q1, Q2 for a second, server-authoritative design |
| 4 | Engine: world, main loop and the player | Q3 |
| 5 | Engine: actors, AI, combat, magic and physics | Q4 |
| 6 | Engine: scripts, quests, dialogue and saves | Q5 |
| 7 | Prior art and networking | Q6 |
| 8 | Proposed architecture | Host model, authority, replication, transport, sessions |
| 9 | System-by-system sync design | Per subsystem: what to sync, who owns it, how, difficulty |
| 10 | Gameplay rules in co-op | Q7, with options per rule |
| 11 | Roadmap, effort and risks | Q8, milestones, open questions for the user |
| 12 | Test tooling (added on request) | How to keep manual testing to a minimum |

## Out of scope

- PvP, more than a handful of players (the target is 2–6; decided 2026-12-18, first 2–4), MMO-style persistence.
- Anti-cheat. Co-op among friends trusts the clients.
- Console platforms (the fork ships Windows, Linux, macOS only).
- Mod compatibility beyond "all players run the same load order".
