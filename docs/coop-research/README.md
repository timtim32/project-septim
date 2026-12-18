# Co-op research: host-based multiplayer in the engine

Research date: 2026-12-18. Question: how hard is it to build co-op into Project Septim's engine, with one player
hosting (the host's quests and save are the truth), no dedicated server, and full use of our source access?

This is a **research phase** deliverable. No code was written or changed. The findings are meant to be reviewed before
any OpenSpec change is written.

References studied: [TiltedEvolution](https://github.com/tiltedphoques/tiltedevolution) (Skyrim Together Reborn,
commit `13ff0b5`), [SkyMP](https://github.com/skyrim-multiplayer/skymp) (commit `9fb3913`), TES3MP and other projects
from published sources. Both repositories were read from local clones outside this repository; nothing from them was
built or run.

## Evidence labels

| Label | Meaning |
|---|---|
| **[verified]** | Checked in source: ours (`path:line` relative to `src/`), TiltedEvolution (`TE:`), TiltedConnect (`TC:`) or SkyMP (`SKYMP:`). Save sizes were measured from the user's own saves. |
| **[published]** | Taken from a cited third-party source. |
| **[estimate]** | Our engineering estimate. Must be measured before anyone budgets with it. |
| **[assumption]** | Something we believe but could not check. |

## Contents

| # | Document | What it answers |
|---|---|---|
| 0 | [Research plan](00-research-plan.md) | Scope, questions, method |
| 1 | [Executive summary](01-executive-summary.md) | The short answer, for readers with five minutes |
| 2 | [TiltedEvolution: architecture](02-tiltedevolution-architecture.md) | Process model, transport, protocol, ownership, cells, sessions |
| 3 | [TiltedEvolution: what is synchronised and where it breaks](03-tiltedevolution-systems.md) | Per game system, plus the CHANGELOG's bug categories |
| 3b | [SkyMP: a server-authoritative reference](03b-skymp.md) | What it costs to run game logic without the engine |
| 4 | [Engine: world, main loop and the player](04-engine-world-loop-player.md) | One loaded area, the player singleton, menus, time, process lists |
| 5 | [Engine: actors, AI, combat, magic and physics](05-engine-actors-combat-physics.md) | What state to replicate, what runs where |
| 6 | [Engine: scripts, quests, dialogue and saves](06-engine-scripts-quests-saves.md) | Script dispatch, quest state, dialogue, reusing the save system |
| 7 | [Prior art and networking](07-prior-art-and-networking.md) | TES3MP and other projects, listen servers, NAT traversal, transport |
| 8 | [Proposed architecture](08-proposed-architecture.md) | Host model, authority, the area model, channels, identity, sessions |
| 9 | [System-by-system sync design](09-sync-design.md) | Per system: owner, channel, engine change, difficulty |
| 10 | [Gameplay rules in co-op](10-gameplay-rules.md) | Menus, sleep, death, levels, quests, dialogue, crime, saves |
| 11 | [Roadmap, effort and risks](11-roadmap-effort-risks.md) | Milestones M0–M5, effort, risks, decisions |
| 12 | [Test tooling](12-test-tooling.md) | How almost all co-op testing is automated, and what stays manual |
