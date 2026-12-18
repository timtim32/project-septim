# 10. Gameplay rules in co-op

Oblivion was designed for one player. Many of its rules are not technical problems but **design questions**: there is
no "correct" sync for sleeping while a friend is in a fight. This section lists every rule that conflicts with co-op,
the options, what the engine facts say about each option, and a recommendation. Engine facts come from sections
[4](04-engine-world-loop-player.md), [5](05-engine-actors-combat-physics.md) and
[6](06-engine-scripts-quests-saves.md); prior-art facts from sections [2](02-tiltedevolution-architecture.md),
[3](03-tiltedevolution-systems.md), [3b](03b-skymp.md) and [7](07-prior-art-and-networking.md).

Every recommendation here is an **[estimate]** of what plays best and costs least. Rows marked **(decided)** were
chosen by the user on 2026-12-18 ([section 11.4](11-roadmap-effort-risks.md)); each time the recommended option.

## 10.1 Summary

| # | Rule | Recommendation | Difficulty |
|---|---|---|---|
| 1 | Menus pause the world | Menus never pause the world in a session; only the local player's input stops | medium (client), medium–high (host) |
| 2 | Sleep, wait, fast travel | Party vote: everyone must agree, then the host runs the time skip for everyone | medium |
| 3 | Where players may be | **(decided)** tethered to the host's area first; free roaming later | see [8.4](08-proposed-architecture.md) |
| 4 | Loading doors | **(decided)** party transition with a short "ready" gate, or per-player | high on the host |
| 5 | Level scaling | **(decided)** one level for the world: the host's level | small–medium |
| 6 | Quests | One shared quest state on the host; everyone sees the same journal | high |
| 7 | Dialogue | One speaker per NPC at a time; others can listen; host evaluates | medium |
| 8 | Persuasion, lockpicking, other minigames | Local to the player who started them; only the outcome goes to the host | low |
| 9 | Player death | **(decided)** downed state with revive by a friend; whole-party wipe reloads the host's last save | medium |
| 10 | Saving | Only the host saves; clients' characters are stored in the host's save and also exported locally | medium |
| 11 | Crime, bounty, jail | Per-player bounty; jail sends only the arrested player to jail | medium–high |
| 12 | Factions and guild ranks | Per player; quest progress is shared, rank rewards go to the player who finished the quest | medium |
| 13 | Loot and containers | Shared world containers (first come first served); host arbitrates | medium |
| 14 | Experience and skills | Per player, unchanged (Oblivion levels by skill use) | low |
| 15 | Followers, horses | Followers follow their recruiter; horses are per player | medium |
| 16 | Essential NPCs and quest-critical actors | Unchanged: the host's rules apply to any attacker | low |
| 17 | Time scale and weather | Host's clock and weather for everyone | low |
| 18 | Console | Host only; clients have no console in a session | low |
| 19 | Mods | Same load order for everyone, checked by hash at join | low–medium |

## 10.2 Menus and pausing

**Fact.** Menu mode is not a flag that the world reads; `Main::OnIdle` skips calendar, AI, the player, the grid,
physics and projectiles while any menu with a pausing stacking type is open (section 4.5). On the host that would
freeze every client's world.

**Options.**

| Option | Effect | Cost |
|---|---|---|
| A. Menus never pause in a session | Inventory, map, journal, containers, dialogue keep the world running; the player in the menu can be hit | medium–high: split "world update" from "local player update" in `OnIdle` |
| B. Pause only when every player is in a menu | Like Divinity: Original Sin 2 | as A, plus a party state |
| C. Pause for everyone when anyone opens a menu | Simple but unplayable with 3–4 players | low |

**Recommendation: A**, the same choice TiltedEvolution, TES3MP and every co-op RPG made (sections 3 and 7). A player
in a menu is shown with a small "in menu" marker to others. Scripts that test `MenuMode` must be reviewed, because
TES3MP had to force it to false (section 7). B is a cheap later option for two-player sessions.

## 10.3 Sleep, wait and fast travel

**Fact.** Sleep and wait loop hour by hour and step all four process lists with 3,600 s steps; fast travel does the
same while moving the player (section 4.6). These change the world for everyone.

**Options.**

| Option | Effect |
|---|---|
| A. Vote | One player asks; all must accept within N seconds; then the host runs the skip and moves the party |
| B. Host only | Only the host can sleep, wait or fast travel; clients cannot |
| C. Free, time is not shared | Each player has an own clock (TiltedEvolution's behaviour drifts into this, section 3) |

**Recommendation: A.** C breaks the host-owned world (quest timers, shops, schedules). With fast travel, the vote also
moves every player to the target marker, which works with the tethered area model (rule 3). Sleeping in an owned bed
or "waiting" for an NPC's schedule both route through the same vote.

## 10.4 Where players may be (the area model)

This is the single most expensive decision of the project. The technical options are explained in
[section 8.4](08-proposed-architecture.md): **tethered** (everyone in the host's loaded area), **delegated areas**
(clients simulate their own area, the host owns the data), or **multi-area host** (the host simulates every area).

**Recommendation:** tethered for the first playable version, with a leash: in exteriors a player may move up to about
the host's loaded grid (roughly two cells, about 8,000 units, from the host's cell centre with `uGridsToLoad=5`
**[estimate]**); beyond that a warning and then a pull back to the host. Free roaming via delegated areas is a later
milestone. **(decided)**

## 10.5 Loading doors and interior transitions

**Fact.** On the host, entering an interior blocks the whole frame behind a loading screen and switches the Havok
world (section 4.3). Every client freezes with it.

**Options (with the tethered model).**

| Option | Effect |
|---|---|
| A. Party transition | The first player to use a load door starts a short "ready" gate (e.g. 10 s, others can join or are pulled along); the host loads, then everyone loads |
| B. Host leads | Only the host's transitions move the party; clients using a load door get a "follow the host" prompt |
| C. Per player | Clients may enter interiors the host is not in; needs delegated areas (rule 3) |

**Recommendation: A** (as Baldur's Gate 3 and Divinity do for area transitions, section 7). It hides the blocking load
behind a shared loading screen, which makes the engine's blocking load acceptable. Non-blocking host loads (section 4,
blocker B4) are then only needed for free roaming.

## 10.6 Level scaling

**Fact.** Leveled lists, "PC level offset" NPCs and container loot read `pPlayer->GetLevel()` in at least 7 places;
leveled creatures resolve once at spawn, PC-level NPCs re-read the level on every call (section 5.11).

**Options.** Host's level (simplest, deterministic); highest level; average level; per-viewer scaling (impossible:
there is one world). **Recommendation:** one host-owned `PartyLevel()` function that replaces those reads, with the
**host's level** as the policy. **(decided)** Highest or average level could become a session option later.

## 10.7 Quests and the journal

**Fact.** Quest state (stage, flags, objectives, targets) lives in `TESQuest` forms; stages run result scripts (section
6). TES3MP's FAQ states most questlines break quickly without a shared journal; TiltedEvolution re-runs relayed stages
on every client and does not catch up a joining player (sections 3 and 7).

**Rule.** There is **one quest state, on the host**. Quest scripts and stage result scripts run only on the host. The
journal, quest markers and objectives that every client shows are a replicated copy. A joining player sees the host's
journal. A client's own single-player quest progress is not imported. This matches the user's requirement that the
host owns quest progress.

Consequences to accept:

- A quest reward given "to the player" (`player.additem`) goes to **the host** in the first version (option P1 of
  [section 9.13](09-sync-design.md)), who can share it by dropping or giving items. With P2, rewards handed out in
  dialogue go to the talking player. **(decided)**
- A client who leaves keeps their items and levels but not quest progress (that lives in the host's save).

## 10.8 Dialogue

**Rule.** One player talks to an NPC at a time (the NPC is "busy" for others); other players near the NPC can open a
listen-only view with subtitles and voice. Conditions and result scripts run on the host. Larian cut multi-speaker
dialogue; we should not try it (section 7). Dialogue does not pause the world (rule 1). The persuasion minigame and
bribes run locally on the speaker's machine; only the disposition result goes to the host.

## 10.9 Minigames: persuasion, lockpicking, spell and potion making, enchanting

These are UI loops on one player's machine. **Rule:** local, with the outcome sent to the host as a request (lock
opened, disposition changed, item created). Created spells, potions and enchanted items are runtime forms (`0xFF`)
that the **host allocates**, so their form IDs stay unique (section 9).

## 10.10 Player death

**Options.**

| Option | Effect |
|---|---|
| A. Downed and revive | A "dying" player is down for N seconds and can be revived by a friend; if nobody does, they respawn at the host |
| B. Spectate until reload | Dead players watch; when all are dead, the host reloads the last save |
| C. Original rule | Any death reloads the host's last save for everyone |

**Recommendation: A**, with a whole-party wipe reloading the host's last save (C as fallback). TiltedEvolution uses a
custom bleed-out and respawn with 10 s invulnerability (section 3). Under "Original Oblivion" rule C applies. **(decided)**

## 10.11 Saving and characters

**Rule.** Only the host saves the world. Each client character is stored **inside the host's save** (as an extra
player record, similar to Baldur's Gate 3) and **also exported** to the client as a character file, so a player can
bring the same character to another host's game. Whether a character file from another world may be imported
(items, levels, spells) is a design choice; importing only the character (race, appearance, stats, skills, spells,
inventory) and never quest state follows what every surveyed co-op RPG does (section 7). **(decided)**

Autosaves on the host happen at the same moments as today (rest, load doors). Clients have no save menu in a session.

## 10.12 Crime, bounty and jail

**Fact.** Bounty, infamy and detection are player-centric (section 4.4, section 5). **Rule:** each player has their
own bounty and infamy; witnesses report the player they saw. Guards arrest that player. Jail time is a time skip; with
rule 2 it becomes a vote, so **recommended**: the arrested player is moved to the prison cell and "serves time" as a
local fade without advancing the world clock, or pays the fine. Stealing from an owned container sets the bounty of
the player who stole. **Difficulty: medium–high** (crime code is spread over detection and AI).

## 10.13 Factions, guild ranks and fame

**Rule.** Faction membership and rank are per player. Guild quest progress is shared (rule 6), and the rank promotion
goes to the player who hands in the quest. Fame and infamy are per player. Hard cases (the Dark Brotherhood's
"Wakes" intro, vampirism, the Arena) need per-quest review **[assumption]**; they are content tests, not engine work.

## 10.14 Loot, containers and merchants

**Rule.** Containers, corpses and merchant inventories are host-owned world state. Taking an item is a request; the
host grants it to the first requester (as SkyMP does with one user per container, section 3b). Gold and items are per
player. Merchants' gold is shared world state.

## 10.15 Experience, skills and levelling

Oblivion levels by skill use, which is naturally per player: each player trains their own skills and levels up when
sleeping. **Rule:** unchanged. Level-up needs sleep, which is a vote (rule 2); a "level up when ready" option that
levels without sleeping is a cheap optional addition. TiltedEvolution's shared combat XP (section 3) is not needed.

## 10.16 Followers and horses

Followers (`Follow` packages) follow the actor they are told to follow. **Rule:** the follower follows whoever
recruited them; AI runs on the host. Horses are owned per player; mounted movement is the owner's movement
(section 9). Horse ownership changes are world state on the host.

## 10.17 Smaller rules

- **Essential NPCs:** unchanged; the host's damage rules apply regardless of who attacks.
- **Time scale and weather:** the host's clock and weather for everyone (TiltedEvolution follows the furthest-ahead
  player's date, section 3; with one host that problem disappears).
- **Console:** the host may use it (marked as a cheat in the session); clients cannot.
- **Mods:** everyone must run the same load order; the host sends a hash of the plugin list and the client refuses to
  join on a mismatch. Mods with heavy scripting that assumes one player may break; a "co-op safe" list is content
  work, not engine work.
- **Original Oblivion switch:** co-op is a new mode, so "Original Oblivion" does not turn it off; it only selects the
  most vanilla rule where a choice exists (rule 9 option C).
