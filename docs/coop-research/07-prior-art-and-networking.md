# 7. Prior art and networking

Research date: 2026-12-18. Track Q6 of the [research plan](00-research-plan.md). Research only: no code was written
and nothing in the game was changed.

Evidence labels: **[published]** a cited third-party source (link in the claim or in [Sources](#sources));
**[verified]** checked by us in a third party's source code at a stated tag; **[estimate]** our own number, not
measured; **[assumption]** our reasoning or a premise that still needs checking. Nothing here is legal advice; licence
remarks are flagged where they need a proper review.

## 7.1 Summary

- **TES3MP is the closest prior art and it is engine-level**, but it is built around a **dedicated server** that is
  deliberately "dumb": the server relays and stores, Lua scripts on the server hold the rules, and the simulation of
  NPCs is **delegated to one client per cell** (the *cell authority*). It never solved scripted quests in general;
  journal entries, topics and kill counts are shared, scripts are not. **[published]** / **[verified]**
- **Nobody upstream is building native multiplayer into OpenMW.** OpenMW 0.50 (Oct 2025) and 0.51 (June 2026) shipped
  gamepad, Lua and editor work; the FAQ only says the project *may* look at multiplayer after 1.0. TES3MP itself is
  stuck on OpenMW 0.47 (last release 0.8.1, May 2022; last commit Feb 2024). **[published]** / **[verified]**
- **Every successful co-op RPG in the comparison makes the host's save the single truth** (BG3, DOS2, Elden Ring
  Seamless Co-op, Skyrim Together's party leader, KenshiCoop). Joiners do not bring quest state into the host's world.
  That matches our requirement. **[published]**
- **Distributed simulation with central arbitration is the norm**, not pure host simulation: TES3MP (cell authority),
  Valheim (ZDO owner = first player in the zone), Fiedler's VR physics (authority + ownership with sequence numbers).
  Pure host authority is simpler but forces the host to simulate every area a player is in. **[published]**
- **Transport: Valve's GameNetworkingSockets (BSD-3)** fits best: reliable + unreliable lanes, encryption, IPv6,
  Windows/Linux/macOS, and P2P via ICE with configurable STUN and TURN servers. Off Steam we must provide a small
  signalling service and, for the minority that cannot punch through NAT, a TURN relay. **[published]** / **[verified]**
- **NAT traversal works most of the time, not always.** Published success rates: about 82 % of NATs allowed UDP hole
  punching in 2005; about 70 % ± 7 % for the hole-punch stage in a 2025/26 study of 4.4 million attempts; Tailscale
  reports direct paths "over 90 %" with its full toolbox. A relay fallback is needed for a good experience.
  **[published]**
- **Epic Online Services P2P is free and includes relays on Windows, macOS and Linux**, but the SDK is proprietary,
  its agreement reportedly forbids combining it with copyleft code, and it requires IP warranties: a poor fit for a
  decompilation-based open project. **[published]** / **[assumption]**
- **Bandwidth is not the hard part.** Halo: Reach ran 16 players on 250 kbit/s host upload; we estimate 50–200 kbit/s
  per joined player for Oblivion-scale co-op, so a 4-player session needs roughly 0.15–0.6 Mbit/s host upload.
  **[published]** / **[estimate]**

## 7.2 TES3MP (OpenMW multiplayer)

### 7.2.1 Process model and transport

- TES3MP is a fork of OpenMW that adds a separate server executable (`tes3mp-server`) and modifies the client. Version
  0.8.1 is based on OpenMW 0.47.0 and is GPLv3. [README](https://github.com/TES3MP/TES3MP) **[published]**
- Transport is RakNet: the top-level `CMakeLists.txt` at tag `tes3mp-0.8.1` has `find_package(RakNet REQUIRED)`.
  **[verified]** RakNet was bought and open-sourced (BSD) by Oculus in 2014 and is now archived; SLikeNet is the
  community fork. [InfoQ](https://www.infoq.com/news/2014/07/raknet),
  [SLikeNet](https://www.github.com/SLikeSoft/SLikeNet)
  **[published]**
- There is no integrated listen server: the server is always a separate process (a player may run it on their own
  PC) and someone opens a port or uses a tunnel; the 2017 launch post describes exactly that. [openmw.org 2017](https://openmw.org/2017/openmw-multiplayer-here/) **[published]**
- The server knows no game mechanics. An unofficial but detailed guide calls it a relay that stores JSON for players,
  cells and the world, and runs the event handlers in Lua ("CoreScripts").
  [Atkana guide](https://github.com/Atkana/tes3mp-scripts/blob/master/Unofficial%20Guide%20to%20tes3mp.md)
  **[published]**

### 7.2.2 Packet families

At tag `tes3mp-0.8.1`, `components/openmw-mp/Packets` holds **95 packet types** in five families **[verified]**:

| Family | Count | Examples |
|---|---|---|
| Player | 43 | Position, Animation flags, Attack, Cast, Inventory, Equipment, Journal, Topic, Faction, Bounty, Rest, Jail |
| Object | 25 | Place, Delete, Spawn, Lock, Trap, DoorState, Container, Activate, DialogueChoice, ClientScriptLocal |
| Actor | 15 | ActorList, ActorAuthority, Position, AI, Attack, Cast, Death, StatsDynamic, Speech, CellChange |
| Worldstate | 11 | Time, Weather, RegionAuthority, KillCount, Map, ClientScriptGlobal, ClientScriptSettings, CellReset |
| System | 1 | Handshake |

The split is a useful checklist for Septim: almost every player-visible state change in a Gamebryo-era RPG ends up as
its own message. The server also stores per-cell "packets" (place, delete, spawn, container, death, ...) and replays
them to players who load the cell later, which is a crude form of the save game's change records.
[Atkana guide](https://github.com/Atkana/tes3mp-scripts/blob/master/Unofficial%20Guide%20to%20tes3mp.md) **[published]**

### 7.2.3 Cell authority

- When a player enters a cell with no authority, that player becomes its authority. A later arrival takes over only if
  its ping is better by `pingDifferenceRequiredForAuthority` (default 40 ms); the config warns that a low value causes
  constant authority changes and lag.
  [config.lua](https://raw.githubusercontent.com/TES3MP/CoreScripts/0.8.1/scripts/config.lua)
  **[published]**
- The authority's client runs the AI of the NPCs and creatures in that cell and sends their positions, stats and
  actions; the server relays them to the other players in the cell. The server records the authority per cell and
  announces it with `ActorAuthority`. [TES3MP API docs](https://docs.tes3mp.com/en/latest/api/ActorFunctions.html)
  **[published]** Weather uses the same idea per region (`WorldRegionAuthority`). **[verified]**
- Known pain points in the changelog: late `ActorAuthority` packets caused desyncs (fixed in 0.8.0 by broadcasting
  them to everyone), followers had to be taught to follow non-authority players (0.7.0), and too many players in one
  interior froze the game (0.8.0).
  [changelog](https://raw.githubusercontent.com/TES3MP/TES3MP/0.8.1/tes3mp-changelog.md)
  **[published]**

### 7.2.4 Scripts: side effects become requests

TES3MP's core trick is in the script opcodes. In `apps/openmw/mwscript/*extensions.cpp` at tag `tes3mp-0.8.1`
**[verified]**:

- `Enable`, `SetScale`, `AddItem`/`RemoveItem` and similar no longer change the world directly. They send a packet
  (`ID_OBJECT_STATE`, `ID_OBJECT_SCALE`, `ID_CONTAINER`) and the comment says the client should expect the server's
  reply to do it instead. Item removal from client scripts and dialogue is still allowed locally, to avoid infinite
  loops in some mods.
- `Journal`, `SetJournalIndex` and `AddTopic` apply locally **and** send `ID_PLAYER_JOURNAL` / `ID_PLAYER_TOPIC`.
- `MenuMode` always returns false, because menus do not pause the world in multiplayer.

So scripts still *run* on every client; only their side effects are routed. Local and global script variables are
synchronised only for scripts on a server whitelist (`synchronizedClientScriptIds`), with a config warning to avoid
infinite packet spam. [config.lua](https://raw.githubusercontent.com/TES3MP/CoreScripts/0.8.1/scripts/config.lua),
[README](https://raw.githubusercontent.com/TES3MP/TES3MP/0.8.1/README.md) **[published]**

### 7.2.5 Quests and their known problems

- Shared by default: journal entries, faction ranks, dialogue topics, reputation and kills; not shared by default:
  bounty and map exploration.
  [config.lua](https://raw.githubusercontent.com/TES3MP/CoreScripts/0.8.1/scripts/config.lua)
  **[published]**
- With `shareJournal = false` "the vast majority of questlines will break very quickly", says the official FAQ.
  [Steam group FAQ](https://steamcommunity.com/groups/mwmulti/discussions/1/353916184342480541) **[published]**
- The lead developer: complicated scripted quests are not synchronised by default, there are thousands of them in
  Morrowind content, and he preferred a deep general fix over patching individual quests.
  [Steam discussion](https://steamcommunity.com/groups/mwmulti/discussions/1/1732087824997513837) **[published]**
- At launch a quest could be completed once and the reward went to one player; time never pauses.
  [openmw.org 2017](https://openmw.org/2017/openmw-multiplayer-here/) **[published]**

**Why this matters for Septim [assumption]:** TES3MP's quest model is "every client runs the scripts, the server
broadcasts results". That is why scripted quests break: two clients run the same `GameMode` block, the same quest
stage fires twice, or the stage fires on a client that does not simulate the actors involved. With engine access and
a host that *is* the game, we can run quest and global scripts **once, on the host**, and make the clients' copies
inert. That removes the class of bug TES3MP never fixed.

### 7.2.6 Status of OpenMW multiplayer

- OpenMW's FAQ: contributors focus on parity with Morrowind; after 1.0 the project "may shift focus toward multiplayer
  support"; merging the fork back is called conceivable. [OpenMW FAQ](https://openmw.org/faq/) **[published]**
- In 2019 OpenMW announced it intended to merge TES3MP after 1.0; in 2020 a developer said that was still post-1.0.
  [GamingOnLinux 2019](https://gamingonlinux.com/2019/02/the-open-source-morrowind-game-engine-openmw-is-going-to-officially-bring-in-multiplayer),
  [OpenMW forum](https://forum.openmw.org/viewtopic.php?p=68584) **[published]**
- OpenMW 0.50.0 (Oct 2025) focused on gamepads and Lua; 0.51.0 (19 June 2026) added Lua magic effects and editor
  features. No multiplayer in either.
  [GamingOnLinux 0.50](https://www.gamingonlinux.com/2025/11/openmw-0-50-0-for-morrowind-is-out-with-more-enhancements-and-better-gamepad-support),
  [0.51 release](https://planet.freegamedev.net/2026/06/19/openmw-0-51-0-released/) **[published]**
- TES3MP: last release 0.8.1 on 2022-05-01, last commit 2024-02-13 (GitHub API). **[verified]** An unofficial fork,
  OpenMW-Multiplayer, rebases TES3MP onto OpenMW 0.51 with a dedicated server, cell-scoped NPC authority and opt-in
  shared Lua variables; it has no stable release yet.
  [roxas458/OpenMW-Multiplayer](https://github.com/roxas458/OpenMW-Multiplayer)
  **[published]**

## 7.3 Other projects

### 7.3.1 Bethesda and Gamebryo games

- **Skyrim Together Reborn** (TiltedEvolution, analysed in depth in our TiltedEvolution document): a separate server
  program that players can self-host; quest progress follows the **party leader**, only the leader should talk to
  quest NPCs or loot quest items, changing leader can break quests, and saves live on the leader's PC.
  [Wabbanode guide](https://wabbanode.com/help/skyrim-together/understanding-parties-in-skyrim-together-reborn),
  [Windows Central](https://www.windowscentral.com/gaming/skyrim-together-reborn-mod-how-to-play-download-install-and-make-a-server)
  **[published]** The Fallout 4 sibling (Fallout Together) stalled and was never finished.
  [Attack of the Fanboy](https://attackofthefanboy.com/guides/best-multiplayer-mod-for-fallout-4/) **[published]**
- **OblivionOnline** (original Oblivion, OBSE-based, GPL/AGPL): server on the player's PC or elsewhere, up to 12
  players; NPC sync was only planned. Revived in 2025 as V2.0 with a roadmap to move to UDP (2.1) and then to an
  authoritative server (2.2). [ModDB](https://www.moddb.com/mods/obliviononline),
  [Nexus](https://www.nexusmods.com/oblivion/mods/47303) **[published]**
- **OblivionMP** (ReadyM, for Oblivion Remastered): server-based with a C# modding SDK; SDK 0.2.0 has "initial quest
  journal synchronization" (shared or per player); NPC sync and persistence still in progress; not released.
  [Nodecraft](https://nodecraft.com/blog/game-news-tips/oblivionmp-is-bringing-multiplayer-to-cyrodiil-and-we-re-excited-)
  **[published]**
- **NV:MP** (Fallout: New Vegas, X:MP framework, since 2015): server-based; in beta the developers said quests stay
  client-side, each player keeping their own quest log. [nv-mp.com](https://nv-mp.com/),
  [TweakTown](https://www.tweaktown.com/news/50015/new-mod-brings-co-op-fallout-vegas/index.html) **[published]**

### 7.3.2 Other open-world RPGs

- **Baldur's Gate 3 / Divinity: Original Sin 2** (Larian, engine-level): host-based, up to 4 players; only the host
  keeps the campaign save. Players may split up. One player talks to an NPC at a time; the others can listen in and
  vote; since Patch 3 an option pulls everyone into dialogue. A deeper co-op dialogue system was cut because the
  dialogue trees grew unmanageable. [PC Gamer guide](https://pcgamer.com/baldurs-gate-3-multiplayer-co-op-guide),
  [MeinMMO](https://mein-mmo.de/en/baldurs-gate-3-new-option-makes-multiplayer-much-better-heres-how-to-activate-it,1039212),
  [PC Gamer on cut system](https://www.pcgamer.com/games/rpg/baldurs-gate-3-once-featured-an-even-deeper-co-op-conversation-system-but-swen-vincke-said-their-dialogue-trees-blew-up-so-hard-we-just-couldnt-manage-it)
  **[published]**
- **Elden Ring Seamless Co-op** (mod, Steam P2P): the host's world is played; progress is saved by the host's
  progression; joiners do not bring quest state; quest progression is "unpredictable" and the FAQ advises doing quest
  steps solo with a fixed host; event flags can leak between sessions. Separate save file.
  [ERSC FAQ](https://ersc-docs.github.io/faq)
  **[published]**
- **Valheim** (engine-level): every entity is a ZDO; each is simulated by exactly one owner, the first player to reach
  the area, who keeps it while nearby; a laggy owner makes the area lag for everyone. Full objects are re-sent on any
  change; the Steam backend sends at a fixed 150 KB/s per connection in 1.0.17. Player-hosted or dedicated.
  [Edgegap](https://edgegap.com/blog/valheim-multiplayer-game-backend-deep-dive),
  [Thunderstore SpreadTheLoad](https://thunderstore.io/c/valheim/p/DeathMonger/SpreadTheLoad/),
  [Supercraft wiki](https://wiki.supercraft.host/wiki/valheim/better_networking/) **[published]**
- **KenshiCoop** (mod, ENet): host is authoritative for the world, each client for its own squad; the host streams its
  save to the joiner on connect; any save made in a session becomes one shared save. Steam P2P tunnel or direct UDP.
  **Kenshi-Online** is a separate ENet mod with a dedicated server for up to 16 players.
  [KenshiCoop](https://github.com/nhoral/KenshiCoop),
  [Citadel](https://citadelservers.com/en-us/game-servers/kenshi-online-multiplayer-hosting)
  **[published]**
- **Minecraft (Java)**: single-player has run an integrated server since 1.3.1; "Open to LAN" exposes it and
  advertises it by UDP broadcast. The single-player game *is* a listen server.
  [Mojang MC-112285](https://bugs-legacy.mojang.com/browse/MC-112285),
  [docs mirror](https://docs-7mf.pages.dev/servers/lan-world)
  **[published]**

### 7.3.3 Comparison

Rows summarise the sources cited in 7.2–7.3 **[published]**; the Lessons column is our reading **[assumption]**.

| Project | Engine-level? | Host model | Authority model | Quest sync approach | Lessons |
|---|---|---|---|---|---|
| TES3MP | Yes (OpenMW fork) | Dedicated server (Lua rules) | Cell authority client simulates NPCs; server relays | Every client runs scripts; journal/topics/kills broadcast; script vars by whitelist | Scripted quests never solved generally; side-effect-as-request pattern works |
| Skyrim Together Reborn | No (hooks) | Self-hostable server | Client-owned actors, server relays (see TiltedEvolution doc) | Party leader's progress pushed to members | Leader-only quest actions; leader change breaks quests |
| OblivionOnline | No (OBSE) | Server, player PC or remote | Client-driven, server authority planned | None | Hook-based Oblivion MP stalled for 15 years |
| OblivionMP | No (UE5 remaster mod) | Community servers | Server-based | Journal sync, shared or per player | Even a funded team leaves NPC sync for later |
| NV:MP | No (X:MP) | Servers | Server-based | Each player keeps own quests | Avoiding quest sync is a valid MVP |
| BG3 / DOS2 | Yes | Player host, save on host | Host authoritative | One campaign, host's save; one talker, others listen/vote | Shared-dialogue design must stay simple |
| Elden Ring Seamless | No (mod) | Player host, Steam P2P | Host world, joiners as guests | Host progression only; flags may leak | Quest steps unreliable for joiners; separate save |
| Valheim | Yes | Player host or dedicated | Zone owner (first nearby player) per ZDO | n/a (sandbox) | Delegated simulation spreads lag of a bad owner |
| KenshiCoop | No (plugin) | Player host, ENet | Host world, client owns own squad | Host's save streamed to joiner | Streaming the host save on join is simple and robust |
| Minecraft | Yes | Integrated server = listen server | Server authoritative | n/a | Single-player built as client+server makes MP cheap |

### 7.3.4 Lessons for Septim

1. **One save, owned by the host.** Every working design does this; joiners keep only their character. **[published]**
2. **Quest logic must run in one place.** TES3MP shows that running scripts everywhere and broadcasting results breaks
   scripted quests. Our engine access lets us run quest/global scripts only on the host. **[assumption]**
3. **Route side effects, not inputs, from clients.** TES3MP's opcode-level "send request, wait for echo" pattern is the
   reusable idea; with engine access it becomes a generic layer on change records rather than per-opcode patches.
   **[assumption]**
4. **Delegated simulation needs arbitration and hysteresis.** Cell authority and ZDO ownership work, but authority
   flapping, late authority messages and bad owners are the recurring bugs. **[published]**
5. **Dialogue: one speaker per NPC**, others may listen. Larian cut anything richer. **[published]**
6. **Menus cannot pause the world.** TES3MP forced `MenuMode` to false; time never pauses. **[verified]**

## 7.4 Listen-server architecture

### 7.4.1 Models

- **Deterministic lockstep** sends only inputs; it needs bit-exact determinism, waits for the slowest peer and makes
  late joining impractical.
  [Gaffer: game networking](https://gafferongames.com/post/what_every_programmer_needs_to_know_about_game_networking/)
  **[published]** Oblivion uses Havok and frame-time-dependent AI, so lockstep is out. **[assumption]**
- **Client/server with snapshots** (Quake lineage): the server owns state, clients predict their own movement and
  replay unacknowledged input when a correction arrives.
  [Gaffer](https://gafferongames.com/post/what_every_programmer_needs_to_know_about_game_networking/)
  **[published]**
- **State synchronisation**: send state for a prioritised subset of objects each packet and extrapolate between; a
  priority accumulator guarantees low-priority objects are eventually sent; Fiedler's demo fits a 256 kbit/s budget.
  [Gaffer: state sync](https://gafferongames.com/post/state_synchronization/) **[published]**
- The Tribes model (1998) separates guaranteed events, most-recent-state and unreliable data, and was the base for
  Halo: Reach. [Edgegap on Reach](https://edgegap.com/blog/game-backend-deep-dive-halo-reach-netcode-host-migration)
  **[published]**

For Septim, **state synchronisation with priorities** for actors plus **reliable ordered events** for world changes
(the save game's change records) is the natural fit. **[assumption]**

### 7.4.2 Prediction, interpolation, compensation

- Source engine: 20 snapshots/s by default, 100 ms interpolation delay so one lost snapshot still leaves two to
  interpolate between; server ticks at 66 Hz in TF2/CS:S, 30 Hz in L4D.
  [Valve wiki](https://developer.valvesoftware.com/wiki/Source_Multiplayer_Networking?ref=blog.hathora.dev)
  **[published]**
- Overwatch: 60 Hz command frames; the client runs ahead by half the RTT plus one frame; every packet repeats all
  unacknowledged input; hit prediction is turned off above ~220 ms RTT.
  [GDC 2017](https://gdcvault.com/play/1024001),
  [Edgegap summary](https://edgegap.com/blog/game-backend-deep-dive-overwatch-2016-netcode-architecture-rollback)
  **[published]**
- Halo: Reach (peer-hosted Xbox): host adjudication; clients predict and wait one RTT for confirmation (grenades);
  10 Hz is the minimum packet rate for solid play.
  [Edgegap on Reach](https://edgegap.com/blog/game-backend-deep-dive-halo-reach-netcode-host-migration)
  **[published]**

For co-op among friends, Septim needs prediction only for the **local player's own movement, camera and attack
start**; remote players and NPCs can be interpolated ~100 ms behind. Melee/spell hits can be decided by the attacker
("favour the shooter") because there is no anti-cheat requirement. **[assumption]**

### 7.4.3 Relevance and priority

- Unreal: actors replicate only to connections for which they are relevant; when bandwidth is saturated, a priority
  ratio decides who goes first; `NetUpdateFrequency` caps the rate; the Replication Graph avoids per-connection checks
  for large worlds. A listen server is a server with a local player that also renders.
  [Relevancy](https://dev.epicgames.com/documentation/en-us/unreal-engine/actor-relevancy-in-unreal-engine),
  [Priority](https://dev.epicgames.com/documentation/en-us/unreal-engine/actor-priority-in-unreal-engine),
  [Overview](https://dev.epicgames.com/documentation/en-us/unreal-engine/networking-overview-for-unreal-engine)
  **[published]**
- TES3MP forwards the most frequent player packets only to players with the same cells loaded (0.5.0).
  [changelog](https://raw.githubusercontent.com/TES3MP/TES3MP/0.8.1/tes3mp-changelog.md) **[published]**

Oblivion already has a natural relevance unit: the loaded cell grid around each player plus the current interior.
Interest = "actors and references in any cell the client has loaded". **[assumption]**

### 7.4.4 Pure host authority vs distributed authority

| Aspect | Pure host authority | Distributed authority, host arbitrates |
|---|---|---|
| Who simulates NPCs far from the host | Host must load and run every player's area | The nearest client (cell authority / zone owner) |
| Host CPU and memory | Grows with spread of players | Flat |
| Consistency | Single truth, simplest reasoning | Hand-off bugs, late authority messages, flapping |
| Cheating | Hard | Easy (irrelevant among friends) |
| Prior art | Minecraft, BG3, Unreal listen servers | TES3MP, Valheim, Fiedler VR physics, Skyrim Together |

Fiedler's VR design shows how to make hand-off safe: separate *authority* (last to interact) from *ownership*
(holding), give each object sequence numbers for both, and let the host reject stale updates.
[Gaffer: VR physics](https://gafferongames.com/post/networked_physics_in_virtual_reality/) **[published]**

**Tension for Septim [assumption]:** Oblivion's engine runs one loaded exterior grid around one player. If players
split up, pure host authority means the host must keep several grids (and their AI, Havok and scripts) alive at once.
Delegating actor simulation of a cell to the client standing in it avoids that, but then actor-attached scripts run
on that client. The engine-assessment track must decide which is cheaper; this document recommends a hybrid below.

## 7.5 NAT traversal and transport

### 7.5.1 The problem in numbers

- 2005 measurement: about 82 % of tested NATs allowed UDP hole punching, 64 % TCP.
  [Ford, Srisuresh, Kegel](https://www.usenix.org/legacy/event/usenix05/tech/general/full_papers/ford/ford_html/index.html)
  **[published]**
- 2025/26 libp2p measurement, 4.4 million attempts from 85,000+ networks: about 70 % ± 7.1 % success for the hole-
  punch stage (given relay reservation and address discovery succeeded), equal for TCP and QUIC.
  [arXiv 2510.27500](https://arxiv.org/abs/2510.27500), [IMC '26](https://arxiv.org/abs/2604.12484) **[published]**
- Tailscale: STUN plus simultaneous sends gives a direct path "over 90%" of the time in their experience; one
  endpoint-dependent ("hard") NAT can still be beaten by probing many ports; two hard NATs effectively cannot, so a
  relay (DERP) is always kept; UPnP-IGD/NAT-PMP/PCP port mapping helps but is often off, and breaks under double NAT
  or CGNAT. [Tailscale](https://tailscale.com/blog/how-nat-traversal-works) **[published]**
- IPv6 removes NAT but not stateful firewalls. Google measured native IPv6 above 50 % of its users for the first time
  on 28 March 2026; APNIC puts global capability near 42 %.
  [APNIC](https://blog.apnic.net/2026/04/28/google-hits-50-ipv6)
  **[published]**

**Consequence [estimate]:** with ICE (host, STUN and IPv6 candidates) plus UPnP/PCP, roughly 80–95 % of friend groups
connect directly; the rest need a relay or a VPN. Without any relay, about 1 in 10 sessions fails to connect.

### 7.5.2 Transport and NAT options

| Library / service | Licence | Platforms | NAT traversal | Relay | Infrastructure we must run | Fit |
|---|---|---|---|---|---|---|
| GameNetworkingSockets (Valve) | BSD-3 | Win, Linux, macOS (CI), consoles shipped | ICE, native or WebRTC impl.; STUN/TURN lists configurable | Own TURN (SDR is Steam-only) | Signalling service; STUN (public ok); TURN optional | **Best**: reliable+unreliable lanes, encryption, IPv6, sim tools |
| Steam Datagram Relay / Steamworks P2P | Steamworks agreement | Win, Linux, macOS | Yes, plus Valve relays | Yes (Valve backbone) | None | **Not available**: needs a game shipping on Steam |
| Epic Online Services P2P | Proprietary EOS SDK, free | Win, macOS (incl. Apple silicon), Linux x64/ARM64 | Yes | Yes, automatic, free | None (Epic hosts) | Technically good; licence and IP-warranty risk |
| ENet | MIT | Win, Unix | None | None | Port forward or our own punch/relay | Simple reliable UDP; no NAT help |
| RakNet / SLikeNet | BSD / MIT | Win, Linux, macOS | NatPunchthroughClient + our server | Optional plugin | Public punch-through server | Archived upstream; used by TES3MP |
| yojimbo / netcode | BSD-3 | C/C++, portable | None | None | Web backend issuing connect tokens | Dedicated-server design |
| libjuice / libdatachannel | MPL-2.0 | Win, Linux, macOS, mobile | Full ICE (RFC 8445), STUN, TURN | Built-in TURN server option | Signalling; TURN optional | Good ICE layer if we build our own reliability |
| libp2p | MIT / Apache-2.0 | Go, Rust, JS mature | DCUtR hole punching (~70 %) | Circuit relay | Relay/bootstrap nodes | No mature C++; wrong shape |
| Discord Social SDK | Proprietary | Win, Linux, macOS | n/a | n/a | Discord app + account | Game SDK archived; not a transport |
| Tailscale / ZeroTier | Proprietary service | All desktop | Yes (VPN level) | DERP / ZeroTier roots | None | Zero-work fallback; players install a VPN |

All rows are **[published]**; their links are in the "NAT and transport" group of [Sources](#sources). The
STUN/TURN config keys `k_ESteamNetworkingConfig_P2P_STUN_ServerList`, `..._TURN_ServerList`, `..._TURN_UserList`
and `..._TURN_PassList` exist in GNS's `steamnetworkingtypes.h`. **[verified]**

Notes on the rows:

- **GNS off Steam**: Valve states Steam's authentication, signalling and SDR are Steam-only and SDR cannot be offered
  to all partners on other platforms. A non-Steam game provides a signalling service (best-effort rendezvous messages;
  the repo ships `trivial_signaling_server.py` as an example), STUN (the P2P test uses Google's public servers) and a
  TURN server if it does not want to fail un-punchable pairs. Identity and matchmaking are out of scope of the
  library. [README_P2P](https://raw.githubusercontent.com/ValveSoftware/GameNetworkingSockets/master/README_P2P.md)
  **[published]**
- **SDR** requires a version of the game shipping on Steam and a matchmaking service that issues credentials.
  [Steamworks SDR](https://partner.steamgames.com/doc/features/multiplayer/steamdatagramrelay) **[published]** Septim is
  not on Steam and cannot use Oblivion's Steam app ID. **[assumption]**
- **EOS**: free for commercial and non-commercial games, players need no Epic account (device ID login), relays are
  used automatically, max packet 1170 bytes. A developer's review of the agreement reports that the SDK may only ship
  as object code inside a game, must not be combined with code under a licence that would pull the SDK under other
  terms (GPL-style), the licensee warrants the IP it sends, and credentials must stay out of public repos.
  [Majik EOS spike](https://github.com/Majik-Gaming/majik.client/issues/104) **[published]** For a decompilation-derived
  project with no licence file, the IP warranty alone is a reason to stay away until a lawyer says otherwise.
  **[assumption]**
- **VPNs**: Tailscale's free Personal plan allows 6 users, non-commercial; ZeroTier's free plan is about 10 devices.
  [Tailscale](https://tailscale.com/kb/1251/pricing-faq), [ZeroTier](https://docs.zerotier.com/pricing) **[published]**

### 7.5.3 Minimum infrastructure

| Tier | What players do | What we run | Cost |
|---|---|---|---|
| 0. Direct | Host shares IP:port; game tries UPnP/PCP; else manual port forward, or Tailscale/ZeroTier | Nothing | €0 |
| 1. Join code | Host gets a short code; joiner types it | Signalling/rendezvous service (WebSocket), public STUN | ~€4–6/month VPS **[estimate]** |
| 2. Join code + relay | Same; failures fall back to relay | Tier 1 + TURN (e.g. coturn, BSD) on the same VPS | Same VPS; 20 TB/month traffic included in EU **[published]** |

- Hetzner's small cloud VPS costs about €6/month incl. IPv4 and includes 20 TB/month traffic in EU/US locations.
  [Better Stack review](https://betterstack.com/community/guides/web-servers/hetzner-cloud-review/) **[published]**
- Relay cost [estimate]: a relayed joiner at 200 kbit/s each way costs about 90 MB/h per direction, ~180 MB/h through
  the relay. Even 10,000 relayed player-hours a month is ~1.8 TB, within one small VPS's allowance.
- A community fork without our server can fall back to tier 0. Signalling and TURN URLs should be settings, not
  constants. **[assumption]**

## 7.6 Bandwidth reference numbers

| Game / demo | Numbers | Source |
|---|---|---|
| Halo: Reach (16 players, peer host) | 250 kbit/s host upload minimum; ≤45 kbit/s host→one client; ~1 kbit/s per biped per client at combat quality | [Edgegap](https://edgegap.com/blog/game-backend-deep-dive-halo-reach-netcode-host-migration) **[published]** |
| Source engine | 20 snapshots/s, 100 ms interpolation, 66 Hz tick (TF2) | [Valve wiki](https://developer.valvesoftware.com/wiki/Source_Multiplayer_Networking?ref=blog.hathora.dev) **[published]** |
| Fiedler cube demo (901 cubes, 60 Hz) | 17.4 Mbit/s naive → target 256 kbit/s via quantisation and delta vs acked baseline | [Gaffer: snapshot compression](https://gafferongames.com/post/snapshot_compression/) **[published]** |
| Valheim 1.0.17 | Fixed 150 KB/s per connection on Steam; perf drops around 5–6 players | [Supercraft](https://wiki.supercraft.host/wiki/valheim/better_networking/), [Edgegap](https://edgegap.com/blog/valheim-multiplayer-game-backend-deep-dive) **[published]** |
| Minecraft Java | ~50–150 kbit/s per player typical, 150–400 during chunk loading (vendor estimates) | [Space-Node](https://space-node.net/blog/minecraft-server-bandwidth-per-player-2026) **[published]** |
| EOS relay (one PC test) | ~50 ms RTT forced relay, 1–4 MB/s throughput | [Majik spike](https://github.com/Majik-Gaming/majik.client/issues/104) **[published]** |

**Septim estimate [estimate]:** per joined client, ~30 relevant actors × ~12–20 bytes (quantised position, heading,
animation/combat state) at 10–20 Hz with priority and delta ≈ 30–100 kbit/s, plus events, chat and occasional
inventory or cell bursts → **50–200 kbit/s steady per client**. Host upload for 3 joiners: **0.15–0.6 Mbit/s**. Join
needs a one-off transfer of the host's save (Oblivion saves are typically a few MB **[assumption]**): seconds on
any broadband link. A prototype must measure this.

## 7.7 Recommendations for Septim

**Transport [assumption]**

1. Use **GameNetworkingSockets** as the transport: connection-oriented, reliable ordered + unreliable messages, lanes
   to keep world events from blocking movement, AES-GCM encryption, IPv6, latency/loss simulation for testing, BSD-3
   and already shipped cross-platform.
2. Keep a **thin transport interface** in the engine so a LAN-only or ENet back end, or EOS later, can be swapped in.
3. Do not use Steamworks/SDR (not shipping on Steam) or EOS (SDK licence and IP warranty) unless a legal review
   clears them.

**NAT strategy [assumption]**

1. **Release 1 (tier 0):** host on a UDP port, try **UPnP-IGD/PCP** port mapping, show the address to share, detect
   LAN peers by broadcast, and document Tailscale/ZeroTier as the "it does not connect" answer. No server of ours.
2. **Release 2 (tier 1–2):** add **join codes** via a tiny signalling service and GNS ICE with public STUN, plus a
   **coturn** TURN fallback on the same €6/month VPS. Make URLs configurable so forks can run their own.
3. Prefer IPv6 candidates when both sides have them; they skip NAT entirely.

**Authority model [assumption]**

1. **Host owns all persistent and logical state**: quests and stages, global variables, the journal, faction and
   crime state, change records of references, containers, time and weather. Only the host's save exists.
2. **Clients own their own player**: movement, camera, attack start and local prediction; they send state, the host
   accepts it (trusted friends) and relays.
3. **Actors**: start with **host simulation of everything in loaded cells near the host and clients in the same
   area**. If the engine track shows multi-grid simulation on the host is too costly, add **delegated simulation**:
   the client standing in a cell the host has not loaded simulates its actors, with authority and ownership sequence
   numbers (Fiedler), hysteresis on hand-off (TES3MP's 40 ms ping rule is a warning, not a model), and the host as
   arbiter.
4. **State sync with a priority accumulator** for actors; **reliable ordered events** derived from the save game's
   change-record machinery for world changes; snapshot of the host save on join.

**Quests and scripts: lessons from prior art [assumption]**

1. **Run quest, global and dialogue-result scripts once, on the host.** Client copies of those scripts must not run;
   this is the fix for TES3MP's unsolved scripted-quest class of bugs, and only an engine-level design can do it.
2. **Script side effects on the client become requests to the host** (TES3MP's pattern), applied when the host echoes
   them; with engine access this belongs in one place (the change-record layer), not in each opcode.
3. **Actor-attached scripts** (local scripts on NPCs, `OnLoad`, AI packages) run wherever that actor is simulated;
   any quest-affecting result they produce is routed to the host as in point 2.
4. **Dialogue**: one player talks to an NPC at a time; others may watch; the host evaluates conditions and results.
   Do not design multi-speaker dialogue (Larian dropped it).
5. **Shared journal is mandatory**; TES3MP's own FAQ says quests break quickly without it. Per-player quest logs
   (NV:MP) avoid the problem only by not doing co-op quests.
6. **Menus do not pause**; `MenuMode`-dependent scripts need review, as TES3MP had to force it to false.
7. Treat Elden Ring Seamless Co-op's "event flags leak" problem as a warning: clients must not write quest flags into
   their own saves at all.

## Sources

- TES3MP: [GitHub](https://github.com/TES3MP/TES3MP),
  [README 0.8.1](https://raw.githubusercontent.com/TES3MP/TES3MP/0.8.1/README.md),
  [changelog](https://raw.githubusercontent.com/TES3MP/TES3MP/0.8.1/tes3mp-changelog.md),
  [CoreScripts config.lua](https://raw.githubusercontent.com/TES3MP/CoreScripts/0.8.1/scripts/config.lua),
  [Actor API docs](https://docs.tes3mp.com/en/latest/api/ActorFunctions.html),
  [Packets tree](https://github.com/TES3MP/TES3MP/tree/0.8.1/components/openmw-mp/Packets),
  [mwscript sources](https://github.com/TES3MP/TES3MP/tree/0.8.1/apps/openmw/mwscript),
  [Unofficial guide](https://github.com/Atkana/tes3mp-scripts/blob/master/Unofficial%20Guide%20to%20tes3mp.md),
  [Steam FAQ](https://steamcommunity.com/groups/mwmulti/discussions/1/353916184342480541),
  [Steam quest discussion](https://steamcommunity.com/groups/mwmulti/discussions/1/1732087824997513837)
- OpenMW: [FAQ](https://openmw.org/faq/), [2017 multiplayer post](https://openmw.org/2017/openmw-multiplayer-here/),
  [GamingOnLinux 2019](https://gamingonlinux.com/2019/02/the-open-source-morrowind-game-engine-openmw-is-going-to-officially-bring-in-multiplayer),
  [Forum 2020](https://forum.openmw.org/viewtopic.php?p=68584), [Wikipedia](https://en.wikipedia.org/wiki/OpenMW),
  [0.50 news](https://www.gamingonlinux.com/2025/11/openmw-0-50-0-for-morrowind-is-out-with-more-enhancements-and-better-gamepad-support),
  [0.51 release](https://planet.freegamedev.net/2026/06/19/openmw-0-51-0-released/),
  [OpenMW-Multiplayer fork](https://github.com/roxas458/OpenMW-Multiplayer)
- RakNet: [InfoQ 2014](https://www.infoq.com/news/2014/07/raknet),
  [SLikeNet](https://www.github.com/SLikeSoft/SLikeNet),
  [NAT punch-through docs](https://raw.githubusercontent.com/png85/RakNet/master/Help/natpunchthrough.html)
- Bethesda-game mods:
  [Wabbanode STR parties](https://wabbanode.com/help/skyrim-together/understanding-parties-in-skyrim-together-reborn),
  [Windows Central STR](https://www.windowscentral.com/gaming/skyrim-together-reborn-mod-how-to-play-download-install-and-make-a-server),
  [Fallout 4 MP status](https://attackofthefanboy.com/guides/best-multiplayer-mod-for-fallout-4/),
  [OblivionOnline ModDB](https://www.moddb.com/mods/obliviononline),
  [OblivionOnline Nexus](https://www.nexusmods.com/oblivion/mods/47303),
  [OblivionMP](https://nodecraft.com/blog/game-news-tips/oblivionmp-is-bringing-multiplayer-to-cyrodiil-and-we-re-excited-),
  [NV:MP](https://nv-mp.com/),
  [TweakTown NV:MP](https://www.tweaktown.com/news/50015/new-mod-brings-co-op-fallout-vegas/index.html)
- Other games: [PC Gamer BG3 guide](https://pcgamer.com/baldurs-gate-3-multiplayer-co-op-guide),
  [MeinMMO BG3](https://mein-mmo.de/en/baldurs-gate-3-new-option-makes-multiplayer-much-better-heres-how-to-activate-it,1039212),
  [PC Gamer BG3 dialogue](https://www.pcgamer.com/games/rpg/baldurs-gate-3-once-featured-an-even-deeper-co-op-conversation-system-but-swen-vincke-said-their-dialogue-trees-blew-up-so-hard-we-just-couldnt-manage-it),
  [ERSC FAQ](https://ersc-docs.github.io/faq),
  [Edgegap Valheim](https://edgegap.com/blog/valheim-multiplayer-game-backend-deep-dive),
  [SpreadTheLoad](https://thunderstore.io/c/valheim/p/DeathMonger/SpreadTheLoad/),
  [Supercraft Valheim](https://wiki.supercraft.host/wiki/valheim/better_networking/),
  [KenshiCoop](https://github.com/nhoral/KenshiCoop),
  [Kenshi-Online hosting](https://citadelservers.com/en-us/game-servers/kenshi-online-multiplayer-hosting),
  [Mojang MC-112285](https://bugs-legacy.mojang.com/browse/MC-112285),
  [LAN world docs](https://docs-7mf.pages.dev/servers/lan-world),
  [Minecraft bandwidth](https://space-node.net/blog/minecraft-server-bandwidth-per-player-2026)
- Networking literature:
  [Gaffer: what every programmer needs to know](https://gafferongames.com/post/what_every_programmer_needs_to_know_about_game_networking/),
  [Gaffer: state sync](https://gafferongames.com/post/state_synchronization/),
  [Gaffer: snapshot compression](https://gafferongames.com/post/snapshot_compression/),
  [Gaffer: networked physics](https://gafferongames.com/post/introduction_to_networked_physics/),
  [Gaffer: VR physics](https://gafferongames.com/post/networked_physics_in_virtual_reality/),
  [Valve Source networking](https://developer.valvesoftware.com/wiki/Source_Multiplayer_Networking?ref=blog.hathora.dev),
  [GDC 2017 Overwatch](https://gdcvault.com/play/1024001),
  [Edgegap Overwatch](https://edgegap.com/blog/game-backend-deep-dive-overwatch-2016-netcode-architecture-rollback),
  [Edgegap Halo: Reach](https://edgegap.com/blog/game-backend-deep-dive-halo-reach-netcode-host-migration),
  [Unreal overview](https://dev.epicgames.com/documentation/en-us/unreal-engine/networking-overview-for-unreal-engine),
  [Unreal relevancy](https://dev.epicgames.com/documentation/en-us/unreal-engine/actor-relevancy-in-unreal-engine),
  [Unreal priority](https://dev.epicgames.com/documentation/en-us/unreal-engine/actor-priority-in-unreal-engine)
- NAT and transport:
  [Ford et al. 2005](https://www.usenix.org/legacy/event/usenix05/tech/general/full_papers/ford/ford_html/index.html),
  [RFC 5128](https://www.rfc-editor.org/rfc/rfc5128.html), [libp2p study](https://arxiv.org/abs/2510.27500),
  [IMC '26 version](https://arxiv.org/abs/2604.12484),
  [Tailscale NAT traversal](https://tailscale.com/blog/how-nat-traversal-works),
  [APNIC IPv6](https://blog.apnic.net/2026/04/28/google-hits-50-ipv6),
  [GameNetworkingSockets](https://github.com/ValveSoftware/GameNetworkingSockets),
  [GNS P2P](https://raw.githubusercontent.com/ValveSoftware/GameNetworkingSockets/master/README_P2P.md),
  [GNS config header](https://raw.githubusercontent.com/ValveSoftware/GameNetworkingSockets/master/include/steam/steamnetworkingtypes.h),
  [Steam Datagram Relay](https://partner.steamgames.com/doc/features/multiplayer/steamdatagramrelay),
  [EOS spike](https://github.com/Majik-Gaming/majik.client/issues/104),
  [EOS get started](https://dev.epicgames.com/docs/epic-online-services/eos-get-started/eos-get-started-reference),
  [ENet](https://github.com/lsalzman/enet), [yojimbo](https://github.com/mas-bandwidth/yojimbo),
  [netcode](https://github.com/networkprotocol/netcode), [libjuice](https://github.com/paullouisageneau/libjuice),
  [Discord Game SDK migration](https://support-dev.discord.com/hc/en-us/articles/30125671534359-Migrating-from-the-Legacy-Game-SDK-to-the-Discord-Social-SDK),
  [Tailscale pricing FAQ](https://tailscale.com/kb/1251/pricing-faq),
  [ZeroTier pricing](https://docs.zerotier.com/pricing),
  [Hetzner review](https://betterstack.com/community/guides/web-servers/hetzner-cloud-review/)
