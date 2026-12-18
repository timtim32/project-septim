# 2. TiltedEvolution: architecture

Research date: 2026-12-18. This section answers **Q1** of the research plan: how TiltedEvolution (Skyrim Together
Reborn, "ST") is built. Per-system synchronisation (Q2) is a separate track and is only touched where the architecture
needs it.

Sources:

- TiltedEvolution at commit `13ff0b5` (2026-11-13), cited as `TE:<path>:<line>` relative to the repository root.
- Its networking submodule TiltedConnect, cloned separately at exactly the pinned commit `e6f5759` (2026-10-10),
  cited as `TC:<path>:<line>`. The other submodules (TiltedReverse, TiltedHooks, TiltedUI) were not read.

Evidence labels as in the research plan: **[verified]** (read in the source), **[published]** (README, CHANGELOG,
cited), **[estimate]**, **[assumption]**. Nothing was built or run.

## 2.1 The short version

| Topic | Answer |
|---|---|
| Server | Always a separate **dedicated** process. No listen-server or host mode. |
| Server knowledge | No game engine: a thin entt registry of actors, objects, players, parties. |
| NPC simulation | The **owning client**: first client to load the actor, later the party leader. |
| Transport | Valve **GameNetworkingSockets** 1.4.1 (open source), direct IP, UDP 10578. |
| Reliability | All reliable, except movement snapshots and clock sync. |
| Compression | Snappy per packet, plus hand-written quantisation and bit packing. |
| Server tick | 60 Hz ("premium", default) or 30 Hz; messages are relayed on arrival. |
| Owner snapshots | 30 ms for players, mounts, combatants; 90 ms for other NPCs. |
| Messages | 53 client-to-server and 56 server-to-client opcodes. |
| Ids | Server entity id for actors; `GameId {ModId, BaseId}` for forms. |
| Persistence | None on the server. Each player keeps their own save. |

All rows are **[verified]**; details and references follow.

## 2.2 Process model

The executables and modules **[verified]**:

- **`SkyrimTogether.exe`** (`Code/immersive_launcher`): maps `SkyrimSE.exe` **into its own process** with a
  CitizenFX-derived PE loader, installs hooks, then jumps to the game's entry point
  (`TE:Code/immersive_launcher/Launcher.cpp:71-142`, `TE:Code/immersive_launcher/loader/ExeLoader.h:1-50`).
- **Client** (`Code/client`): a static library linked whole into the launcher, not an injected DLL
  (`TE:Code/client/xmake.lua`, `set_kind("static")`; `TE:Code/immersive_launcher/xmake.lua`,
  `/WHOLEARCHIVE:SkyrimTogetherClient`).
- **`EarlyLoad.dll`** (`Code/immersive_elf`): must load first, e.g. to detect Mod Organizer 2 (`TE:README.md`
  **[published]**; `TE:Code/immersive_launcher/Launcher.cpp:86-87`).
- **`tp_process`**: the Chromium Embedded Framework sub-process for the Angular overlay UI (`TE:README.md`
  **[published]**; 59 lines).
- **`STServer.dll`** (`Code/server`): the game server as a shared library with a small C ABI (`CreateGameServer`,
  `CheckBuildTag`) (`TE:Code/server/xmake.lua:38-41`, `TE:Code/server/main.cpp:64-84`).
- **`SkyrimTogetherServer.exe`** (`Code/server_runner`): console host for the DLL with settings, EULA, a stdin console
  and the update loop (`TE:Code/server_runner/xmake.lua:28-34`, `TE:Code/server_runner/DediRunner.cpp:30-150`).

**Is a dedicated server required?** Yes **[verified]**:

- The only caller of `CreateGameServer` is `DediRunner` (`TE:Code/server_runner/DediRunner.cpp:21,42`). A sweep for
  `CreateGameServer`, `STServer` and `IGameServerInstance` finds no use in the client.
- The client UI only connects to `ip:port`, default port 10578
  (`TE:Code/client/Services/Generic/OverlayClient.cpp:100-105`). There is no "host game" path in `Code/client` or
  `Code/skyrim_ui`.
- The server was once embedded and later split out: release 1.29.0 lists "Port the game server to run dedicated"
  (`TE:CHANGELOG.md:295`) **[published]**. The older code was not read.

**How players start a server** **[verified]**:

- Run `SkyrimTogetherServer.exe` (Windows or Linux) or the Docker image (`TE:docker-compose.yml:1-17`, `10578/udp`).
- Settings come from `config/STServer.ini` or the command line (`TE:Code/server_runner/DediRunner.cpp:56-88`).
- If the port is taken, the server tries the next one (`TE:Code/server/GameServer.cpp:167-172`).
- Optionally it announces itself every minute to a public master list over HTTPS
  (`TE:Code/server/Services/ServerListService.cpp:15-17,45,79-97`).
- Port forwarding is the player's job; no NAT traversal is used (2.3).

The server **does not run Skyrim**. It reads plugin headers only to check mod lists (`ESLoader`,
`TE:Code/server/World.cpp:41-47`) and never simulates actors, physics, AI, scripts or navmesh **[verified]**.

## 2.3 Transport

- **Library:** TiltedConnect wraps Valve's open-source **GameNetworkingSockets** (`gamenetworkingsockets v1.4.1`,
  `TC:xmake.lua:6`), initialised standalone with `GameNetworkingSockets_Init`
  (`TC:Code/connect/src/SteamInterface.cpp:15`). No Steam client is needed **[verified]**.
- **Addressing:** the server opens `CreateListenSocketIP`, dual-stack by default
  (`TC:Code/connect/src/Server.cpp:37-73`); the client uses `ConnectByIPAddress`
  (`TC:Code/connect/src/Client.cpp:133-147`). The Steam relay network (SDR) and the ICE/P2P features of GNS are not
  used **[verified]**. Whether the pinned GNS build could do ICE is a Q6 question.
- **Channels:** three send modes map to GNS flags: `kReliable`, `kUnreliable`, `kUnreliableNoNagle`
  (`TC:Code/connect/include/SteamInterface.hpp:7-22`). There is one GNS connection per client and no lanes or
  priorities in TiltedConnect **[verified]**.
- **Unreliable traffic:** only actor movement (client `TE:Code/client/Services/Generic/CharacterService.cpp:1925,1937`,
  server relay `TE:Code/server/Services/CharacterService.cpp:440`) and clock sync. Everything else (spawns, inventory,
  actor values, ownership, quests) is reliable by default (`TE:Code/server/GameServer.h:56`).
- **Framing:** byte 0 of each packet is `kPayload`, `kServerTime` or `kCompressedPayload`
  (`TC:Code/connect/include/SteamInterface.hpp:25-29`). Payloads are **Snappy**-compressed; the compressed form is kept
  only if smaller (`TC:Code/connect/src/Server.cpp:138-155`, `TC:Code/connect/src/Client.cpp:210-226`).
- **Clock:** the server sends its millisecond tick reliably on connect and unreliably every 10 s
  (`TC:Code/connect/src/Server.cpp:114-119,256-281`). The client's `SynchronizedClock` corrects for half the ping plus
  message age (`TC:Code/connect/src/SynchronizedClock.cpp:26-33`). Movement snapshots carry this tick.

Loops and rates **[verified]**:

| Loop | Rate |
|---|---|
| Server network poll | every loop iteration, then sleep 2 ms |
| Server logic (`UpdateEvent`) | 60 Hz if `bPremiumMode` (default), else 30 Hz |
| Message handling and relay | on receive, not on the tick |
| Client network | once per game frame |
| Owner movement snapshots | 30 ms: players, mounts, combat; 90 ms: rest; ≤ 8 actors per message |
| Faction diffs | 2 s |
| Party XP sync | 1 s |

References, in table order:

- `TC:Code/connect/src/Server.cpp:88-128`.
- `TE:Code/server/GameServer.cpp:27,134-137`; `TC:Code/connect/src/Server.cpp:71,121-125`.
- `TE:Code/server/GameServer.cpp:565-579`; `TE:Code/server/Services/CharacterService.cpp:398-440`.
- Driven from a hook on the Papyrus VM update (`TE:Code/client/SkyrimVM64.cpp:17-23`), polled in
  `TE:Code/client/Services/Generic/TransportService.cpp:187-193`.
- `TE:Code/client/Services/Generic/CharacterService.cpp:1880-1937`.
- Client `CharacterService.cpp:2052-2058`; server `TE:Code/server/Services/CharacterService.cpp:957-966`.
- Client `CharacterService.cpp:2130-2136`.

A comment next to the snapshot code puts one humanoid at about 120 bytes per snapshot
(`TE:Code/client/Services/Generic/CharacterService.cpp:1884-1886`). That is roughly 3.6 KB/s upstream per actor in
combat and 1.3 KB/s per idle NPC, before Snappy and packet overhead **[estimate]**.

## 2.4 Protocol and message encoding

- **Opcodes:** one byte. `ClientOpcode` has 53 values, `ServerOpcode` 56 (`TE:Code/encoding/Opcodes.h:3-120`). The 224
  files in `Code/encoding/Messages` are one `.h`/`.cpp` pair per message plus factories **[verified]**.
- **Dispatch:** a compile-time visitor list registers one deserialiser per opcode
  (`TE:Code/encoding/Messages/ClientMessageFactory.h:63-78`, `ClientMessageFactory.cpp:5-42`). Each message becomes
  an entt dispatcher event: `PacketEvent<T>` on the server, the message itself on the client
  (`TE:Code/server/GameServer.cpp:262-295`, `TE:Code/client/Services/Generic/TransportService.cpp:46-67`). Services
  subscribe to the events they handle.
- **Serialisation:** TiltedCore's bit-level `Buffer::Writer`. `Serialize` writes the opcode, then `SerializeRaw`, then
  `SerializeDifferential` (`TE:Code/encoding/Messages/Message.h:9-52`). The "differential" hook exists, but the factory
  only calls `DeserializeRaw` (`ClientMessageFactory.cpp:17-22`). There is **no delta against an acknowledged
  baseline** **[verified]**.
- **Where deltas exist** **[verified]**:
  - `ActionEvent` (animation graph events) is a diff against the previous event in the same message: an 8-bit change
    mask plus a varint tick delta (`TE:Code/encoding/Structs/ActionEvent.cpp:8-108`).
  - `AnimationVariables` (behaviour graph bools, ints, floats) are a changed-bit table plus changed values. In movement
    snapshots the baseline is an empty default, so each snapshot carries all variables
    (`TE:Code/encoding/Structs/Movement.cpp:22`, `AnimationVariables.cpp:67-96`).
- **Quantisation** **[verified]**:
  - Positions: whole game units, 20 bits plus sign per axis, 64 bits in total
    (`TE:Code/encoding/Structs/Vector3_NetQuantize.cpp:35-64`).
  - Rotation: two axes at 16 bits each (`TE:Code/encoding/Structs/Rotator2_NetQuantize.cpp:7,42-63`).
  - `GameId` and grid coordinates: varints (`TE:Code/encoding/Structs/GameId.cpp:29-30`, `GridCellCoords.cpp:27-31`).
- **String cache:** animation event names are interned by the server and sent at join
  (`TE:Code/encoding/StringCache.h:5-30`, `TE:Code/server/GameServer.cpp:943-948`).
- **Per-creature animation descriptors:** 4,173 lines of tables listing which behaviour graph variables to sync per
  creature skeleton (`TE:Code/encoding/Structs/Skyrim/`) **[verified]**.

Main message families (`TE:Code/encoding/Opcodes.h`) **[verified]**:

| Family | Examples |
|---|---|
| Session | authentication, `StringCacheUpdate`, player joined/left, settings change |
| Actor lifecycle | `AssignCharacterRequest/Response`, `CharacterSpawnRequest`, remove, respawn |
| Ownership | `RequestOwnershipTransfer`, `RequestOwnershipClaim`, `NotifyOwnershipTransfer` |
| Movement, animation | `ClientReferencesMoveRequest`, `ServerReferencesMoveRequest`, action events |
| Cells | enter exterior, enter interior, `ShiftGridCellRequest`, player cell changed |
| Actor state | actor values, health, death, factions, equipment, inventory, XP, level |
| Combat, magic | spell cast and interrupt, add target, projectile launch, draw weapon |
| Objects | `AssignObjectsRequest/Response`, activate, lock change, object inventory |
| World | quest update, weather, time settings, waypoints, set time |
| Social | party (6 requests), chat, dialogue, subtitles |

## 2.5 Entity model and ids

**ECS on both sides** **[verified]**: entt `v3.10.0` (`TE:xmake.lua`). Server and client each have a
`struct World : entt::registry` (`TE:Code/server/World.h:17`, `TE:Code/client/World.h:16`). Services live in the
registry context and talk through an `entt::dispatcher` (`TE:Code/server/World.cpp:21-51`,
`TE:Code/client/World.cpp:30-59`).

Server components (`TE:Code/server/Components/`) **[verified]**:

| Component | Holds |
|---|---|
| `FormIdComponent` | `GameId` of the reference (absent for players and temporary actors) |
| `OwnerComponent` | owning `Player*`, `OwnershipEpoch`, clients that declined ownership |
| `CellIdComponent` | cell, worldspace (empty in interiors), centre grid coordinates |
| `CharacterComponent` | flags, base NPC, leveled pick, appearance buffer, face tints, factions |
| `MovementComponent` | last snapshot: tick, position, rotation, animation variables |
| `AnimationComponent` | action replay cache for late joiners |
| `InventoryComponent` | last known inventory |
| `ActorValuesComponent` | last known actor values |
| `ObjectComponent` | containers and doors: first sender, lock data |
| `QuestLogComponent` | per player: quest entries |
| `PartyComponent` | per player: party id, invitations |

`CharacterComponent` flags are dead, player, weapon drawn, dragon, mount and player summon.

Client components (`TE:Code/client/Components/`) mark the role of each game actor **[verified]**:

- `LocalComponent`: we own it (server id, epoch, last action).
- `RemoteComponent`: someone else owns it (server id, cached ref id, epoch).
- `WaitingForAssignmentComponent`, `WaitingFor3D`, `InterpolationComponent`, local and remote animation components.
- The game object itself carries one bit, `ActorExtension::IsRemote()`, which the engine hooks test
  (`TE:Code/client/Games/ActorExtension.h:5-34`).

**Ids** **[verified]**:

- **Server id:** the server's entt entity as an integer (`World::ToInteger`, `TE:Code/server/World.h:45`). All actor
  messages after assignment use it.
- **`GameId {ModId, BaseId}`:** a form id independent of load order (`TE:Code/encoding/Structs/GameId.h`).
- **Translation:** at join every client sends its loaded plugins and the server assigns its own mod ids
  (`TE:Code/server/GameServer.cpp:895-913`). The client builds tables between its load-order index and the server's
  mod id, for full and light (ESL) plugins (`TE:Code/client/Systems/ModSystem.cpp:19-108`).
- **Temporary forms** (high byte `0xFF`, created at runtime) map to `ModId = 0xFFFFFFFF` and are never matched across
  clients (`ModSystem.cpp:13-14`, `TE:Code/server/Services/CharacterService.cpp:649-663`).
- **Lookups are linear:** the server finds an actor by `GameId` with `find_if` over all entities
  (`TE:Code/server/Services/CharacterService.cpp:200-209`); the client finds remote actors by server id the same way
  for every update (`TE:Code/client/Services/Generic/CharacterService.cpp:522-523,708`). Fine for 8 players
  **[estimate]**, but O(n) per message.

## 2.6 Authority and ownership

ST uses **distributed authority**: there is no single simulation. Each actor is simulated by exactly one client, its
**owner**; the server only decides who that is **[verified]**.

**Assignment** **[verified]**:

1. A client sees a new actor in its high process list (2.8). It sends `AssignCharacterRequest` with ref id, base id,
   cell, position, appearance, inventory, actor values and factions
   (`TE:Code/client/Services/Generic/CharacterService.cpp:1407-1460`).
2. If the server already has an entity for that `GameId`, the client becomes a remote viewer. Otherwise the server
   creates the entity with this client as owner at epoch 1
   (`TE:Code/server/Services/CharacterService.cpp:188-247,641-732`). **The first client to load an actor owns it.**
3. Other players in range get a `CharacterSpawnRequest` (`TE:Code/server/Services/CharacterService.cpp:380-390`).

**Transfer** **[verified]** (server `CharacterService.cpp` unless noted):

- **Owner unloads the actor** (cell change, distance): the owner sends `Relinquish` with the actor's last cell and
  position. The server picks the next player in range who has not declined. With nobody in range the entity is
  **deleted** (client `TE:Code/client/Services/Generic/CharacterService.cpp:1595-1634`; server `249-317`, `895-928`).
- **Owner disconnects:** all owned actors go through the same search; the player character is removed
  (`TE:Code/server/GameServer.cpp:613-632`).
- **New owner does not have the actor loaded:** it declines. The server keeps it on `InvalidOwners` so ownership
  cannot bounce between unloaded clients (client `CharacterService.cpp:819-857`; server `309-316`).
- **Party leader loads a party member's actor:** the leader claims it if it is in range and the current owner is in
  the same party. Players and mounts cannot be claimed (server `348-378`, `798-845`; client
  `CharacterService.cpp:1327-1338,1383-1392`).
- **A player mounts a horse:** mount ownership moves to the rider (`496-544`).

**Ownership epochs** guard against races. Every transfer increments the epoch. The server ignores requests with a
stale epoch; clients ignore stale notifications and adopt a newer epoch when they missed a transfer
(`TE:Code/server/Components/OwnerComponent.h`, `TE:Code/client/Systems/OwnershipSystem.h:7-40`,
`TE:Code/server/Services/CharacterService.cpp:847-893`) **[verified]**. The long explanatory comments around this
code suggest it was hard-won **[assumption]**.

Net effect: with the default auto-join party, NPCs near the party leader move to the leader's game (mechanism
**[verified]**; that this is the common case **[assumption]**). That is close to the host model we want, but only for
actors the leader has loaded.

**What the server validates** **[verified]**:

- Movement and animation only from the entity's owner (`OwnerView`, `TE:Code/server/Game/OwnerView.h:17-23,66-77`;
  used at `TE:Code/server/Services/CharacterService.cpp:394,445`).
- Ownership claims: epoch, range, party leadership, no players or mounts (`CharacterService.cpp:798-845`).
- Join: build version, player count, SKSE/MO2 policy, password, optional mod list
  (`TE:Code/server/GameServer.cpp:780-976`).
- **Not validated:** positions, actor values, inventories and base ids are trusted; the code says "Client-authoritative
  like BaseId" (`CharacterService.cpp:680`). Some relays (`NewPackageRequest`, dialogue, subtitles) do not check
  ownership at all (`CharacterService.cpp:546-557,611-639`).

## 2.7 Remote actors in the client's game

**Two kinds of remote actor** **[verified]**:

- **Persistent references** (named NPCs, placed creatures): the client already has its own copy from the plugins. It
  marks that copy remote, re-enables it if disabled, moves it with `Actor::MoveTo` into the player's cell, and applies
  actor values, death state and the owner's leveled-list pick
  (`TE:Code/client/Services/Generic/CharacterService.cpp:596-680`).
- **Players and temporary actors** (empty `FormId`): the client builds a new `TESNPC` from the owner's appearance
  buffer and a new actor with `Actor::Create`, which calls `Actor::New` and `ModManager::Spawn` and sets the
  **skip-save** flag so it never enters the save (`CharacterService.cpp:563-595`,
  `TE:Code/client/Games/Skyrim/Actor.cpp:208-235`).
- **Appearance uses the save system:** `TESNPC::Serialize` runs the form's `Save()` into a `BGSSaveFormBuffer` with its
  change flags (`TE:Code/client/Games/Forms.cpp:20-34`). ST reuses the save game's change-form encoding as a network
  format for NPC appearance (relevant for Q5).

**Muting the local simulation** **[verified]**:

- A hook on `Actor::Process` returns early for remote actors and only keeps the character controller's step timing
  (`TE:Code/client/Games/Skyrim/Actor.cpp:1241-1255`).
- Other hooks block health regeneration, dialogue responses, head tracking and death items for remote actors
  (`Actor.cpp:1040-1053`, `1175-1186`, `1257-1283`).
- AI package sync was tried and switched off: `#define AI_SYNC 0`, "experiment didn't work"
  (`TE:Code/client/Games/References.cpp:84-110`). The remote copy's AI therefore still evaluates packages locally;
  only movement and animation come from the network (code **[verified]**, side effects **[assumption]**).

**Interpolation** **[verified]**:

- Snapshots carry the owner's capture tick. The server relays them as they arrive and receivers sort them
  (`TE:Code/server/Services/CharacterService.cpp:398-440`, `TE:Code/client/Systems/InterpolationSystem.cpp:143-160`).
- `PlaybackClock` renders at *now − minimum transit − target delay*. Target delay is the snapshot interval plus the
  95th-percentile jitter plus 8 ms, clamped to 16–250 ms. Playback speeds up or slows down by at most 10 % instead of
  jumping (`TE:Code/client/Systems/PlaybackClock.h:7-65`). The header estimates ~65 ms total delay for a player at
  20 ms ping (code comment).
- Between snapshots: linear position, shortest-angle rotation. Late snapshot: up to 150 ms extrapolation, then a 50 ms
  exponential error fade. Snap above 1024 units (teleport) or 256 units (correction)
  (`TE:Code/client/Systems/InterpolationSystem.cpp:14-141`).
- Output: `ForcePosition`, behaviour graph variables via `LoadAnimationVariables`, and replayed `ActionEvent`s for
  discrete animation events (`InterpolationSystem.cpp:99-121`,
  `TE:Code/client/Services/Generic/CharacterService.cpp:728-747`).

## 2.8 World and cell handling

**Discovery is polling** **[verified]**. Every frame (`PreUpdateEvent`) the client walks the engine's
`ProcessLists::highActorHandleArray` and diffs it against the previous frame to raise `ActorAddedEvent` and
`ActorRemovedEvent` (`TE:Code/client/Services/Generic/DiscoveryService.cpp:209-270`). It reads the engine's grid
centre (`TES::centerGridX/Y`) to detect cell and grid changes (`DiscoveryService.cpp:80-207`).

**Cell messages** **[verified]**:

- **Exterior grid recentres or worldspace changes:** `ShiftGridCellRequest` with the 5×5 cells, player cell and
  centre. The server stores the player's cell and sends spawns for all actors now in range
  (`TE:Code/server/Services/PlayerService.cpp:49-86`).
- **Player crosses an exterior cell:** `EnterExteriorCellRequest`. The server spawns or removes the player's character
  for others (`PlayerService.cpp:88-108`, `TE:Code/server/Services/CharacterService.cpp:144-166`).
- **Player enters an interior:** `EnterInteriorCellRequest`. Same, by cell id, plus spawns for actors in that cell
  (`PlayerService.cpp:110-151`, `CharacterService.cpp:168-186`).

**Range rule** **[verified]** (`TE:Code/server/Components/CellIdComponent.h:31-41`,
`TE:Code/encoding/Structs/GridCellCoords.cpp:44-65`):

- Interiors: same cell id only.
- Exteriors: same worldspace and within ±2 cells (5×5) of the player's grid centre; a cell is 4096 units. Dragons use
  ±10 cells so they stay visible in flight (`GridCellCoords.h:10-11`).
- Clients must run `uGridsToLoad=5` or get an error, so the server's range model matches the engine
  (`TE:Code/client/Services/Generic/DiscoveryService.cpp:282-292`).

**Players far apart** **[verified]**:

- There is no shared world beyond these bubbles. Each player's game simulates its own area; messages are relayed only
  in range (`TE:Code/server/GameServer.cpp:674-705`).
- Containers and doors: the first client to report an object defines its state ("IsSenderFirst"); the server forgets
  the object when the last player leaves its cell (`TE:Code/server/Services/ObjectService.cpp:31-112`).
- Actors with no player in range are deleted from the server (2.6).
- Time of day is the one global. The server runs a calendar seeded from the player furthest ahead in time
  (`TE:Code/server/Services/CalendarService.cpp:20-64`).

## 2.9 Session flow

All steps **[verified]**:

1. **Load:** the player loads **their own Skyrim save** before connecting; on load the client rescans the cell
   (`TE:Code/client/Services/Generic/DiscoveryService.cpp:58,297-299`).
2. **Connect:** GNS connection to `ip:port`; the server accepts and sends its clock
   (`TC:Code/connect/src/Server.cpp:317-338`).
3. **Authenticate:** the client sends its build commit, SKSE/MO2 flags, password, Discord id, name (taken from the
   player NPC), plugin list, worldspace and cell, level and game time
   (`TE:Code/client/Services/Generic/TransportService.cpp:113-167`).
4. **Checks:** exact build-commit match, max players (default 8), SKSE/MO2 policy, password or admin password,
   optional mod check against `Data/loadorder.txt`; a Lua `join` handler can reject
   (`TE:Code/server/GameServer.cpp:26,46-48,798-931`).
5. **Accept:** response with player id, the server's mod-id table and settings; then the string cache and one
   `NotifyPlayerJoined` per existing player (`GameServer.cpp:933-970`).
6. **Enter world:** the client builds its mod tables, checks `uGridsToLoad`, sends its cell, then assigns its player
   character (ref `0x14`) together with its quest log; the server raises `PlayerEnterWorldEvent`
   (`TE:Code/client/Systems/ModSystem.cpp:79-108`, `DiscoveryService.cpp:282-295`,
   `TE:Code/server/Services/CharacterService.cpp:710-721`).
7. **Play:** ownership, snapshots and events as in 2.6–2.7.
8. **Disconnect:** the player leaves cells and parties, owned actors are handed over, the player character is deleted
   (`TE:Code/server/GameServer.cpp:587-638`); the client deletes its temporary remote actors
   (`TE:Code/client/Services/Generic/CharacterService.cpp:337-349`).

**Persistence** **[verified]**: the server writes no world or player state (no file writes in `Code/server`; the runner
writes only settings, EULA and logs). **Reconnecting is a fresh join.** Progress lives in each player's own save,
which is why quest and world state can drift between players.

## 2.10 Scripting, parties and settings

**Lua gamemode layer** **[verified]**:

- Lua via sol2 `v3.3.0` (`TE:Code/server/xmake.lua:1`). Resources are folders under `resources/` with a manifest
  (name, version, entry point, dependencies) (`TE:Code/components/resources/Manifest.h`,
  `ResourceCollection.cpp:15,241`).
- Each script gets its own environment, but `io` and `package` are opened, so it is no security sandbox
  (`TE:Code/server/Services/ScriptService.cpp:82-113`).
- Events: player join (cancelable), quit, character spawn and destroy, "character move" (called per animation action,
  `TE:Code/server/Services/CharacterService.cpp:465`), chat, set time (`ScriptService.h:26-36`).
- Bindings for the server, players, components and GLM: 550 lines (`TE:Code/server/Scripting/`). Small, and probably
  little used **[assumption]**.

**Parties** **[verified]**:

- `PartyService` keeps parties with a leader, members, the party's weather and the quest stages already relayed
  (`TE:Code/server/Services/PartyService.h:20-29`).
- With `bAutoPartyJoin` (default on, private servers only) everyone joins the single party
  (`TE:Code/server/GameServer.cpp:43,220-223`).
- The party scopes shared progress: quest stage relays (deduplicated per party), XP sync, weather from the leader, NPC
  ownership claims (`TE:Code/server/Services/QuestService.cpp:93-113`, `WeatherService.cpp:18-35`,
  `CharacterService.cpp:599-609,836-842`).

**Settings** **[verified]**:

- Console variables in `STServer.ini`: port, max players, tick rate, password, admin password, difficulty, PvP,
  greetings, player-home sync, death system, time scale, calendar sync, auto party, console commands, mod policy
  (`TE:Code/server/GameServer.cpp:25-48`). Also XP sync, misc-quest sync (experimental, off) and gold loss on death
  (`CharacterService.cpp:46`, `QuestService.cpp:13`, `PlayerService.cpp:24`).
- Gameplay settings go to clients at join and on change (`GameServer.cpp:144-156,938,979-985`).
- Admins get a server console with commands such as `SetTime`, `AddAdmin`, `players` (`GameServer.cpp:297-512`).

## 2.11 Code size

Line counts with `wc -l` over `.cpp/.h/.hpp/.inl`, comments and blank lines included **[verified]**:

| Area | Files | Lines |
|---|---:|---:|
| Client total | 447 | 44,639 |
| — `Games/` (reverse-engineered types, hooks) | 286 | 27,597 |
| — `Services/` (sync logic) | 65 | 12,455 |
| — `Systems/`, `Components/`, `Events/`, `ModCompat/` | 76 | 3,074 |
| Server total (`Services/` 4,043, `Scripting/` 550) | 95 | 7,474 |
| Encoding (4,173 of it animation descriptors) | 346 | 12,225 |
| Server runner | 3 | 488 |
| Launcher and EarlyLoad | 39 | 2,296 |
| Shared components and base libraries | 83 | 12,305 |
| UI (Angular `.ts/.html/.scss`) | — | 9,740 |
| TiltedConnect (separate repository) | 10 | 1,148 |

Notes:

- `Games/` holds about 93 `TP_HOOK` installs in 30 files and about 270 address-library lookups; `RTTI.cpp` alone has
  5,629 lines. The client `CharacterService.cpp` has 2,189 lines.
- The multiplayer logic proper (client services and systems, server, encoding) is about 35,000 lines; the reverse
  engineering and hooking layer about 28,000 **[estimate]** from the table.
- The changelog goes back to 2022 releases **[published]** (`TE:CHANGELOG.md`).

## 2.12 Lessons for an engine-level design

### What to copy

- **Per-actor ownership with epochs.** One simulator per actor, an explicit owner, a monotonic epoch on every
  transfer, stale messages dropped. Even with one host, epochs are useful for controlled hand-offs (for example the
  host delegating a player's mount or summon to that player).
- **Relay on arrival, stamp with the sender's tick, adaptive playback delay.** The `PlaybackClock` design (jitter
  percentile, bounded speed change, short extrapolation with error decay) is good and well documented.
- **Snapshot priority classes:** players, mounts and combatants every 30 ms, everything else a third as often.
- **Movement unreliable, the rest reliable,** on one GNS connection, in small messages (≤ 8 actors).
- **Load-order-independent form ids** negotiated at join. Even when the same load order is required, a translation
  table is cheap insurance.
- **Grid-based interest management** that matches the engine's own loaded grid.
- **Replay caches** so a late joiner sees the current animation state.
- **The save system's change-form serialisation as a wire format** for NPC state.

### What exists only because it is a mod

With source access each of these can be done directly:

- **Executable mapping, ~93 hooks, ~270 address lookups, a version-locked build.** Needed to patch a closed binary.
  We call the network layer from the main loop.
- **`ActorExtension` appended by enlarging `Actor` allocations in the heap allocator**
  (`TE:Code/client/Games/Memory.cpp:28-57`). Needed because engine classes cannot get fields. We add a replication
  component or fields to `Actor`.
- **Polling the high process list every frame** to find actors. We raise events where actors enter and leave high
  process and where cells attach and detach.
- **Client tick driven from the Papyrus VM update hook.** We add a network phase to the frame.
- **Remote actors muted by early returns** in `Actor::Process` and a dozen other hooks. We add a real proxy mode: no
  AI, no package evaluation, no regeneration, driven by replicated state.
- **AI sync abandoned** (`AI_SYNC 0`). The host runs the AI; clients receive its results (position, animation, combat
  target, package).
- **Leveled picks rolled per client, then "conformed"** to the owner's
  (`TE:Code/client/Services/Generic/CharacterService.cpp:1724-1876`). Only the host resolves leveled lists and spawns;
  clients receive the result.
- **A dedicated server holding a shadow ECS of game state.** It has no engine, so no single authority is possible. In
  our design the host's engine is the authority and its real actors, quests and cells are the state.
- **`uGridsToLoad` forced to 5** because the server's range model is hard-coded. We read the range from the engine.

### Hard problems they ran into

These will reach us as well, in some form:

- **No single source of truth.** Every client runs its own world, quests and scripts from its own save. Quest stages
  are relayed per party and deduplicated (`TE:Code/server/Services/QuestService.cpp:98-106`); misc quests are off by
  default because they desync. Our host model removes this class of bugs by design, but then **clients must not run
  quest scripts that change state** (Q5, Q7).
- **Hand-off when the owner moves away.** Actors with nobody in range are deleted on the server and fall back to each
  client's local version; actors bounced between unloaded clients until `InvalidOwners` was added. With a host,
  actors outside the host's loaded area are a design decision: either the host also loads and simulates the areas
  around remote players, or those clients simulate their area on the host's behalf (ST's model). This is the central
  question for players who are far apart.
- **Actor identity.** Temporary and runtime-spawned actors have no shared id; leveled actors roll differently per
  client; disabled or still-loading references crash when moved (`CharacterService.cpp:619-624,643-648`).
- **Races between assignment, spawn, death and transfer.** Cookies, `WaitingForAssignment`, `WaitingFor3D`, epochs and
  "reconciliation stages": much of the client `CharacterService.cpp` handles messages for actors that are not yet, or
  no longer, in the expected state.
- **Animation sync** needed per-skeleton descriptor tables and an action replay chain. A remote actor is a puppet of
  behaviour graph variables and events, not of high-level state.
- **Time and calendar.** A global server clock with per-player dates; calendar sync is off by default because it can
  break quest timing (`TE:Code/server/GameServer.cpp:129-132`).
- **Trust.** The server validates ownership, not content. For co-op among friends that is acceptable (anti-cheat is
  out of scope).

### What this means for our listen-server design

- ST has **no host mode to copy**. Its dedicated server is a relay plus bookkeeping, about 7,500 lines, without game
  logic. In our design the server role can live inside the host's game process, and most of the bookkeeping (cells,
  owners, inventories) can read the engine's real state instead of a shadow copy **[assumption]**, to be checked
  against the engine in Q3–Q5.
- The transport (GNS over direct IP) carries over, but a listen server between friends needs NAT traversal or a relay,
  which ST never had to solve (Q6).
- The expensive and fragile part of ST (the ~28,000-line hooking layer, discovery polling, leveled-pick conforming,
  AI suppression) is exactly the part that source access lets us replace.
