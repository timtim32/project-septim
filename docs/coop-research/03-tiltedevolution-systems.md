# 3. TiltedEvolution: what is synchronised and where it breaks

Research date: 2026-12-18. Source: TiltedEvolution (Skyrim Together Reborn) at commit `13ff0b5` (2026-11-13), read as
reference material only; nothing was built or run. This section answers research question Q2: per game system, what is
sent, when, who decides, how the receiving game applies it, and what goes wrong. The transport, entity model and
ownership protocol are covered by the Q1 track; this section only repeats the ownership facts it needs.

Evidence labels as in `00-research-plan.md`: **[verified]** (read in the TiltedEvolution source, cited as `TE:path:line`
relative to the repository root), **[published]** (its CHANGELOG or READMEs), **[estimate]**, **[assumption]**. Paths
into our own engine are relative to `src/`.

Two caveats. The CHANGELOG only covers v1.1.0 (2021-11-22) to v1.38.3 (2022-07-01) **[published]** (`TE:CHANGELOG.md:1`,
`:783`); four years of later fixes are only visible in code comments. And "synced" below means "there is code for it";
whether it works in every case is a separate question that only playtesting answers.

## 3.1 The model in one paragraph

Every actor has exactly one **owner**: the client that runs its AI, physics and game logic. Every other client shows a
**remote** copy whose own simulation is switched off: `HookActorProcess` returns early for remote actors
(`TE:Code/client/Games/Skyrim/Actor.cpp:1241-1255`) and `HookPerformAction` refuses animation actions the local AI tries
to start on them (`TE:Code/client/Games/Animation.cpp:28`, `:64`) **[verified]**. The server is a relay with a thin
book-keeping copy of each entity; it checks ownership epochs and range, then forwards (e.g.
`TE:Code/server/Services/InventoryService.cpp:44-82`) **[verified]**. In a party, the **leader** claims ownership of
every non-temporary, non-mount actor it loads (`TE:Code/client/Services/Generic/CharacterService.cpp:1327-1338`,
`:1383-1397`; server check `TE:Code/server/Services/CharacterService.cpp:837-838`) **[verified]**. Containers and doors
have no owner: the first client to report a cell's objects sets the server's copy (§3.7). Quests are relayed between
party members and re-applied with `SetStage` on each client (§3.8).

Detection of local changes is a mix of **hooks** on game functions (damage, activation, inventory, equip, spell targets,
dialogue) and **polling** with fixed intervals (movement 30 ms, health remainder 250 ms, death 250 ms, weapon draw
500 ms, all actor values 1 s, level 1 s, factions 2 s) **[verified]**, sources in the sections below. Polling exists
because some changes have no single function to hook; the comment on weather says so directly: "there's no singular
SetWeather being used in-game" (`TE:Code/client/Services/Generic/WeatherService.cpp:160`) **[verified]**.

## 3.2 Summary

Each row summarises the section below it; the evidence labels and citations are there.

| System | Synced? | Method | Authority | Main known problems |
|---|---|---|---|---|
| Movement | yes | 30 ms snapshots, unreliable, interpolated | actor owner | extrapolation snaps; 8 actors/packet |
| Animation | partly | action replay + graph variable snapshots | actor owner | modded graphs; state on late join |
| Mounts | yes | mount event; ownership moves to rider | rider's client | relies on mount package replay |
| Melee/ranged damage | yes | health deltas from the hitter's client | hitter's client | no absolute health; invulnerability |
| Health/magicka/stamina | partly | deltas (health), 1 s value poll (others) | owner | player health display disabled |
| Death | yes | 250 ms poll, `Kill()`/`Respawn()` | owner | players never die; custom respawn |
| Ragdoll, physics | no | — | each client | bodies lie differently |
| Combat targets/AI | no | code exists but is `#if 0` | owner's AI | remote players invisible to detection |
| Projectiles | yes | launch parameters replayed | shooter | origin must be forced |
| Spells | yes | projectiles; concentration via cast msg | caster | summons, slow time, detect life |
| Magic effects | yes | `AddTarget` replayed with magnitude | caster's client | target not spawned yet: queued |
| Inventory | yes | per-item deltas + snapshots | owner; looter allowed | extra data, quest items, dupes |
| Equipment | yes | equip/unequip replay | owner | armour order, "finnicky" weapon draw |
| Doors, activators | partly | activation replayed in same cell | whoever activates | open/closed drift is ignored |
| Containers, locks | yes | first reporter seeds server copy | first in cell | state lost when the cell empties |
| Dropped items | off by default | experimental setting | dropper | duplication risk |
| Object respawn | no | — | each client | — |
| Quests | partly | stage relay + `SetStage` per client | any member; leader stages held | no catch-up on join |
| Dialogue, scenes | partly | voice file + subtitle relay | speaker owner | every client runs scenes itself |
| Papyrus state | no | — | each client | scripts run everywhere |
| Time, calendar | yes | server clock overrides game clock | server | sleep/wait/fast travel time |
| Weather | yes | leader polls, others forced | party leader | map weather excluded |
| Appearance | yes | save-game change-form buffer + tints | own player | — |
| Skills, XP, perks | partly | combat XP shared; perks not | own player | only nine skills |
| Crime, bounty | no | bounty paid on death | each client | per-client crime |
| Factions | yes | 2 s poll per owned actor | owner | — |
| Menus, pause | changed | most menus no longer pause | each client | map and journal still pause |

## 3.3 Movement and animation

### Movement

- **What and when.** The owner sends a `Movement` per actor every 30 ms: cell, worldspace, position, two rotation
  angles, the synced graph variables, direction and a look-at offset
  (`TE:Code/client/Systems/AnimationSystem.cpp:113-142`;
  `TE:Code/client/Services/Generic/CharacterService.cpp:1878-1938`) **[verified]**. Players, mounts and actors in combat
  go out every tick, other actors every third (`:1880-1883`, `:1920`) **[verified]**. Messages are unreliable and capped
  at eight actors (~120 bytes each) so a lost packet drops only a few actors (`:1884-1886`) **[verified]**.
- **Relay.** The server stores the latest snapshot and forwards it to players in range immediately, with the owner's
  capture tick, without Nagle delay (`TE:Code/server/Services/CharacterService.cpp:392-441`) **[verified]**.
- **Apply.** The receiver buffers up to 64 snapshots and plays them back slightly in the past on a per-actor
  `PlaybackClock` (delay = snapshot interval + 95th percentile jitter + 8 ms margin, 16–250 ms)
  (`TE:Code/client/Systems/PlaybackClock.h:7-28`, `:45-59`) **[verified]**. `InterpolationSystem::Update` lerps
  position and rotation, extrapolates at most 150 ms when a snapshot is late, treats jumps over 1024 units as
  teleports and fades corrections out over ~150 ms unless they exceed 256 units
  (`TE:Code/client/Systems/InterpolationSystem.cpp:14-22`, `:25-141`) **[verified]**. Position is forced with
  `ForcePosition`; a hook on `SetPosition` blocks every other write to a remote actor's position
  (`TE:Code/client/Games/Skyrim/Actor.cpp:900-918`) **[verified]**.

### Animation: action replay

Skyrim drives characters with Havok Behavior graphs. The graph's state (active state machine nodes, blend weights, clip
times) is large and was never reverse-engineered, so the mod does not send it. The server code says so: "the _best_
solution ... is to implement animation graphs serialization ... But since that is a pretty hard reverse engineering
task, let's do simple action replays until better days" (`TE:Code/server/Game/Animation/ActionReplayCache.h:8-10`)
**[verified]**. The technique has three parts:

1. **Capture the cause, not the pose.** Every animation change in Skyrim goes through `ActorMediator::PerformAction`
   with a `BGSAction` form (attack, jump, draw, sheathe, idle). The hook records an `ActionEvent`: tick, action form,
   target, idle form, the two actor-state bit fields, the event names the graph produced, and the synced graph variables
   (`TE:Code/client/Games/Animation.cpp:23-65`; struct `TE:Code/encoding/Structs/ActionEvent.h:9-22`) **[verified]**.
   Events are diff-encoded against the previous one (`ActionEvent.h:36-37`) **[verified]**.
2. **Replay it into the remote graph.** The remote copy queues the actions and, when its playback clock reaches the
   action's tick, writes the state bits and variables and calls the game's `PerformComplexAction` plus
   `ApplyAnimationVariables` directly, bypassing the hook (`TE:Code/client/Systems/AnimationSystem.cpp:24-71`;
   `TE:Code/client/Games/Animation.cpp:81-101`) **[verified]**. Movement and actions share one timeline, so a swing
   lands where the body is (`CharacterService.cpp:1916-1918`, `:1976-1979`) **[verified]**.
3. **Keep continuous inputs in sync with variables.** Speed, direction, pitch, blocking, casting and similar values are
   not actions; they are read from the graph's variable array by index and written into the remote graph every snapshot
   (`TE:Code/client/Games/Skyrim/TESObjectREFR.cpp:184-258`, `:260-320`) **[verified]**. Which indices are synced comes
   from a hand-made descriptor per behaviour graph, keyed by a hash of the graph: 32 descriptor files for humanoids and
   creatures (`TE:Code/encoding/Structs/Skyrim/`) **[verified]**. For the humanoid master behaviour that is 60 booleans,
   13 floats and 14 integers out of about 300 variables (`AnimationGraphDescriptor_Master_Behavior.cpp:8-308`,
   `:311-325`) **[verified]**. The descriptor format caps it at 64 booleans and 63 floats plus integers
   (`TE:Code/encoding/Structs/AnimationGraphDescriptor.h:9-10`) **[verified]**.

**Late join.** A client that sees an actor for the first time has missed its actions. The server keeps the last 32
actions per actor, drops a list of noisy events, cuts the list at the last "exit" action (an idle ending, meaning the
actor is back at its root state) and swaps idles for their instant variants; the client resets the graph and replays the
chain at once (`TE:Code/server/Game/Animation/ActionReplayCache.cpp:5-77`; client
`TE:Code/client/Systems/AnimationSystem.cpp:84-96`) **[verified]**. This is a heuristic: a state reached by more than
32 actions or not ended by an exit idle is rebuilt wrongly **[assumption]**.

**Known problems.**

- **Modded graphs change the hash.** Every behaviour mod (Nemesis, Pandora) changes the graph hash and the variable
  indices, so descriptors stop matching; a fallback (`BehaviorVarPatch`) builds one at runtime
  (`TESObjectREFR.cpp:217-219`) **[verified]**. The animation README still says "Sometimes animations still don't
  sync, restarting game+server or rerunning Nemesis and syncing the output with your friends can fix it"
  (`TE:README-ANIMATION-MODS.md:29`) **[published]**.
- **A wrong index can crash Havok.** Writes are refused for variables that hold an index, because a wrong descriptor
  would put an out-of-range value where Havok later reads it (`TESObjectREFR.cpp:300-301`) **[verified]**.
- **Weapon drawing** needed its own path: draw state is polled every 500 ms and re-applied twice, after 0.5 s and 2 s,
  "because Skyrim's weapon drawing is the most finnicky thing in existence"
  (`TE:Code/client/Services/Generic/InventoryService.cpp:330-364`; `CharacterService.cpp:2157-2189`) **[verified]**.
  The CHANGELOG has "awful fix for weapon draw sync not working" (`TE:CHANGELOG.md:380`) **[published]**.
- **Object animations** (levers, gates) played by Papyrus `PlayAnimation` are not synced: the capture is compiled out
  with `#define OBJECT_ANIM_SYNC 0` (`TE:Code/client/Games/Skyrim/TESObjectREFR.cpp:975-987`, `:1008-1018`)
  **[verified]**.

### Mounts and AI packages

- **Mounts.** `InitiateMountPackage` on a local rider sends a mount request; the server moves the **mount's ownership to
  the rider's client** and tells others, who call `InitiateMountPackage` on their copies
  (`TE:Code/client/Games/Skyrim/Actor.cpp:1188-1194`; `TE:Code/client/Services/Generic/CharacterService.cpp:1021-1103`;
  `TE:Code/server/Services/CharacterService.cpp:496-544`) **[verified]**. Moving ownership with the rider avoids two
  clients fighting over one horse.
- **Packages.** When an owned actor starts an AI package, its ID is relayed and remote copies get `SetPackage`
  (`CharacterService.cpp:1105-1161`) **[verified]**, so package-based conditions and scene checks agree
  **[assumption]**.

## 3.4 Combat

- **Damage is computed by the attacker's client.** `HookDamageActor` decides per hit: the local player's own damage
  and damage dealt *by* the local player are applied and broadcast as a negative health delta; damage to or from a
  remote player is not applied locally and only returns whether it would kill
  (`TE:Code/client/Games/Skyrim/Actor.cpp:956-1007`) **[verified]**. The TODO on the hook: "this is flawed, since it
  does not account for invulnerable actors" (`:956`) **[verified]**. Healing effects and health regeneration of local
  actors are broadcast the same way; remote actors do not regenerate locally (`:1012-1054`) **[verified]**.
- **Health is sent as deltas only.** Deltas of at least 1 HP go out at once, smaller ones are summed and sent every 250
  ms (`TE:Code/client/Services/Generic/ActorValueService.cpp:166-234`) **[verified]**. The receiver adds the delta and
  calls `Kill()` at 0, except for players (`:289-308`) **[verified]**. The 1 s poll of all actor values explicitly skips
  health on receive (`:329-333`), so **there is no absolute health correction**: a lost or double delta stays forever
  **[verified]** for the code path, **[assumption]** for how often it happens. The server's own copy subtracts a delta
  the client already sends as negative, so it moves the wrong way
  (`TE:Code/server/Services/ActorValueService.cpp:81-91`) **[verified]**; the TODO there ("should server side health not
  be updated?") suggests nobody relies on it. The CHANGELOG fixes "health on remote actors going back up", "enemies not
  dying after hitting 0 hp" and "health and death sync bug" (`TE:CHANGELOG.md:452`, `:39`, `:496`) **[published]**.
  Showing a remote player's health is disabled: "find fix for player health sync so this can be used again"
  (`ActorValueService.cpp:310-314`) **[verified]**.
- **Death.** The owner polls `IsDead()` every 250 ms and sends changes; receivers call `Kill()` or `Respawn()`
  (`ActorValueService.cpp:236-273`, `:369-397`) **[verified]**. Death items are only generated on the owner
  (`Actor.cpp:1272-1283`) **[verified]**. Kill moves are switched off while connected via a global
  (`TE:Code/client/Services/Generic/PlayerService.cpp:62-70`) **[verified]**.
- **Player death is replaced.** Players never die: bleed-out starts a 5 s fade, bounties are paid to all crime
  factions, the player is respawned in place, ragdolled again ("If a player dies in ragdoll, it gets stuck") and made
  invulnerable for 10 s (`PlayerService.cpp:196-284`) **[verified]**. The server can take a share of gold
  (`TE:Code/server/Services/PlayerService.cpp:153-206`, default factor 0) **[verified]**.
- **Ragdoll and physics are not synced.** No service sends Havok rigid-body or ragdoll state **[verified]** (no such
  message in `TE:Code/encoding/Opcodes.h:3-119`). Bodies and knocked-over objects therefore rest in different places on
  each client **[assumption]**.
- **Blocking and staggering** exist only as animation actions and graph variables (`IsBlocking`, `iWantBlock`,
  `IsStaggering` in the descriptor, `AnimationGraphDescriptor_Master_Behavior.cpp:316`, `:323`) **[verified]**. Block
  *outcome* is decided by the attacker's client inside its own damage calculation **[assumption]**.
- **Combat targets and AI are not synced.** The target-sync code in `CombatService` is wrapped in `#if 0`
  (`TE:Code/client/Services/Generic/CombatService.cpp:163-200`, `:202-250`) **[verified]**. Each owner's AI picks its
  own targets. The local copy of a remote player does not run detection against the local player
  (`Actor.cpp:1150-1170`) **[verified]**. A "really hacky" `StartCombatEx` remains (`Actor.cpp:362-371`) **[verified]**.
- **Projectiles.** The shooter's client sends the full launch record (origin, angles, weapon, ammo, spell, power,
  flags); others call the game's `Projectile::Launch` with `bUseOrigin` forced, "or it'll recalculate it and it desyncs"
  (`CombatService.cpp:40-88`, `:90-161`) **[verified]**. Every client flies the projectile, but only the shooter's hit
  applies damage (§ damage above) **[verified]**. "double damage on projectiles" was an early bug
  (`TE:CHANGELOG.md:192`) **[published]**.

## 3.5 Magic

- **Two paths.** Most spells are synced through their projectile (above). Only concentration spells, healing spells,
  wards and invisibility are sent as `SpellCastRequest` and re-cast remotely
  (`TE:Code/client/Services/Generic/MagicService.cpp:82-90`, `:134`ff.) **[verified]**.
- **Effects are replayed, not recomputed.** `HookAddTarget` intercepts every magic effect applied to an actor and
  decides, from caster and target ownership, whether to apply, drop or broadcast it; receivers re-add the effect with
  the sender's magnitude (`TE:Code/client/Games/Skyrim/Magic/MagicTarget.cpp:95-207`; `MagicService.cpp:300-451`)
  **[verified]**. An effect cast by a remote player on a local NPC is dropped and turned into a `HitEvent`
  (`MagicTarget.cpp:188-193`) **[verified]**. Effects arriving before their caster or target exists are queued with a
  timeout (`MagicService.cpp:330-339`, `:522-597`) **[verified]**.
- **Perks of the caster are faked.** The healing perk bonus is sent as flags and re-applied by multiplying magnitude
  by 1.5 or by answering `HasPerk` for a remote player (`MagicTarget.cpp:144-148`, `:222-248`) **[verified]**.
- **Special cases pile up.** Summons are never replayed, because a replayed summon "spawns a duplicate, unowned creature
  that fights the real one" (issue #791) (`MagicService.cpp:73-80`, `:191-192`) **[verified]**. Detect Life is shown
  only to the caster (`MagicTarget.cpp:109-119`); constant-effect Slow Time is excluded because "each client's scripts
  add and remove [it] on their own player" (`:63-68`); a slow-time effect cast by an NPC is redirected to the local
  player because "slow time seems to be twice as slow when cast by an npc" (`MagicService.cpp:445-447`) **[verified]**.
  Werewolf and vampire lord effects switch the remote actor's graph descriptor (`MagicService.cpp:439-443`)
  **[verified]**. The CHANGELOG lists invisibility, ward not disappearing, slow time shout and "dragonsoul collected"
  fixes (`TE:CHANGELOG.md:193-194`, `:499`, `:768`) **[published]**.
- **Enchantments** travel as inventory extra data (enchantment ID and charge); the inventory code notes that "the
  enchant id can be temp", which makes server-side comparison "very flawed"
  (`TE:Code/encoding/Structs/Inventory.h:62-69`) **[verified]**.

## 3.6 Inventory and equipment

- **Capture.** Hooks on `AddInventoryItem`, `PickUpObject`, `DropObject` and the reference-level add/remove record one
  entry per change: base form, count delta and extra data (enchantment, poison, charge, health, soul, worn flags, quest
  item) (`TE:Code/client/Games/Skyrim/Actor.cpp:1056-1119`; `TE:Code/client/Games/Skyrim/TESObjectREFR.cpp:1040-1087`)
  **[verified]**. A scoped override stops replayed changes from being re-sent (`Actor.cpp:1058`) **[verified]**.
- **Authority.** Changes to an actor must come from its owner at the current ownership epoch, except that a non-owner
  in range may change an NPC's inventory, which is how looting and pickpocketing work; the server forwards those to the
  owner (`TE:Code/server/Services/InventoryService.cpp:31-100`) **[verified]**. Full snapshots replace an actor's
  inventory when needed (`:102-132`; client `InventoryService.cpp:298-328`) **[verified]**.
- **Equipment** is replayed through the game's `EquipManager`. Armour needs a workaround: everything worn is unequipped
  and re-equipped around the change, "since the game won't auto unequip armor" (`InventoryService.cpp:221-296`)
  **[verified]**. Changes that arrive before the remote actor's 3D exists are parked on `WaitingFor3D`
  (`:156-162`, `:207-212`) **[verified]**; the CHANGELOG fixes that component four times ("temp fix", "permanent fix",
  "definitively fix") (`TE:CHANGELOG.md:267`, `:388`, `:455`, `:458`) **[published]**.
- **Quest items** given to a remote player are also copied to the local player, because scripts check the local
  player's inventory: "this is still flawed. Adding the refr to the quest leader is hard. It is still recommended that
  the quest leader loots all quest items" (`TESObjectREFR.cpp:912-924`) **[verified]**.
- **Dropped items** are off by default: `bEnableItemDrops`, "(Experimental) Syncs dropped items by players"
  (`TE:Code/server/Services/InventoryService.cpp:19`, `:95`) **[verified]**. Duplication bugs in this area: "gold
  duplication bug", "duplicating quest items", "activation duplication bug" (`TE:CHANGELOG.md:180`, `:162`, `:406`)
  **[published]**.

## 3.7 World objects

- **Only doors and containers are tracked.** On a cell change the client reports every container and door in the cell
  with lock state and container contents (`TE:Code/client/Services/Generic/ObjectService.cpp:116-186`) **[verified]**.
  The server keeps the **first** report as the truth and answers later clients with that state, which they apply
  (`TE:Code/server/Services/ObjectService.cpp:58-118`; client `ObjectService.cpp:188-231`) **[verified]**. The server's
  own comment: "this whole system kinda relies on all objects in a cell being static ... if this system is expanded,
  think of temporaries" (`:58-59`) **[verified]**.
- **State is forgotten when the cell empties.** When the last player leaves a cell its object entities are destroyed
  (`ObjectService.cpp:28-56`) **[verified]**; the next visitor's local state becomes the truth again **[verified]** by
  the same first-report rule.
- **Exclusions are hard-coded.** Player homes (detected by the `NoResetZone` encounter zone, with one named exception)
  are skipped so storage chests are never wiped; faction evidence and stolen-goods chests and two quest chests are
  skipped by form ID (`ObjectService.cpp:46-109`) **[verified]**.
- **Activation** of anything but books is relayed to players **in the same cell**, who call `Activate` on their copy
  (`TE:Code/client/Games/Skyrim/TESObjectREFR.cpp:1020-1038`; server `ObjectService.cpp:120-134`) **[verified]**. A door
  whose open state already differs is not activated, because that "will just continue to be unsynced"
  (`ObjectService.cpp:324-335`) **[verified]**; nothing re-aligns it. The CHANGELOG: "the door problem (again)", "actor
  stuck on traveling through door" (`TE:CHANGELOG.md:129`, `:114`) **[published]**.
- **Locks** are relayed after `LockChange` (`TESObjectREFR.cpp:1128-1136`; `ObjectService.cpp:342-413`) **[verified]**.
- **Not synced:** activators' resulting state (they work only because each client runs the same activation script)
  **[assumption]**, object animations (§3.3), physics objects, cell resets and object respawn (no message for them in
  `TE:Code/encoding/Opcodes.h`) **[verified]**.

## 3.8 Quests, dialogue and scenes

- **Quest stages.** The client listens to the game's quest start/stop and stage events and sends the quest, stage and
  status; the server records it in the sender's quest log, drops a stage the party already relayed, and forwards it to
  the party (`TE:Code/client/Services/Generic/QuestService.cpp:111-224`;
  `TE:Code/server/Services/QuestService.cpp:23-113`) **[verified]**. Receivers call `ScriptSetStage`, which runs the
  stage's script fragments again on their machine (`QuestService.cpp:550-578`) **[verified]**.
- **Any member can advance a quest**, not only the leader **[verified]** (server accepts from any party member,
  `:93-113`). The leader has one special rule: a member's stage that one of the leader's *playing scenes* still checks
  is **held** until the scene reaches that phase, because applying it early would end the phase "before its lines and
  scripts ran" (`QuestService.cpp:403-507`, `:526-534`) **[verified]**. This is a large amount of code to reconcile two
  copies of the same scene.
- **What is excluded.** Miscellaneous and untyped quests are off by default (`bEnableMiscQuestSync`,
  `TE:Code/server/Services/QuestService.cpp:13`, `:40-46`); quests without stages and four named quests (werewolf and
  vampire transformation, a lever scene, skill experience) are never synced (`QuestService.cpp:614-629`) **[verified]**.
- **No catch-up on join.** The joining client sends its own quest log and the server stores it
  (`CharacterService.cpp:1486-1513` client; `TE:Code/server/Services/CharacterService.cpp:716`), but no message sends
  the leader's quest state to a new member (`TE:Code/server/Services/PartyService.cpp:198-236`, `:432-443`)
  **[verified]**. A TODO says the active quest "should be followed with whatever the quest leader selected"
  (`QuestService.cpp:67`) **[verified]**. Players are expected to start a quest together.
- **Dialogue.** Each client runs its own dialogue menu. Spoken lines are relayed as a voice file name (plus scene and
  phase) and subtitles as text, and played on the remote copy with `SpeakSound`
  (`TE:Code/client/Games/Skyrim/Actor.cpp:1208-1232`; `CharacterService.cpp:1217-1308`) **[verified]**. Because every
  client also runs the scene, a received line is skipped if the local scene already voices it
  (`CharacterService.cpp:1201-1215`, `:1251-1258`) **[verified]**. Lines spoken by remote players to NPCs are blocked
  (`Actor.cpp:1178-1186`) **[verified]**. Greetings are off by default "since they can be spammy with dialogue sync"
  (`TE:Code/server/GameServer.cpp:37`) **[verified]**.
- **Scenes are not synced**; "Every client plays scenes itself" (`CharacterService.cpp:1251`) **[verified]**. A scene
  phase waiting on an AI package of an NPC owned elsewhere never completes on the non-owner ("Packages only complete on
  the client running the NPC's AI") (`:1178-1199`) **[verified]**.

## 3.9 Scripts (Papyrus)

- **No script state is synchronised.** There is no message for script variables, script events or VM state among the
  53 client and 56 server opcodes (`TE:Code/encoding/Opcodes.h:3-119`) **[verified]**. Every client runs every script
  for the objects and quests it has loaded **[verified]** (no hook stops them).
- **Consequence: correctness by exclusion and patching.** The mod ships replacement scripts for specific vanilla quests
  and objects (trainer, temple blessing, Hall of Stories) and a `SkyrimTogetherQuestPatches.esp`
  (`TE:GameFiles/Skyrim/scripts/`, `TE:GameFiles/Skyrim/`) **[verified]**. The client calls Papyrus natives directly
  when it needs game behaviour (`TE:Code/client/Services/PapyrusService.h:29-88`) **[verified]**.
- **`Game.GetPlayer()` is the local player everywhere.** A hook that made the VM treat remote players as equal to the
  player was tried and disabled: "it messes up other things like beastform. These kinds of issues should be solved with
  custom scripts" (`TE:Code/client/Games/Misc/BSScript.cpp:53-93`) **[verified]**.
- **Global switches.** Kill moves and world encounters are turned off by writing globals on connect
  (`PlayerService.cpp:62-70`, `:176-194`) **[verified]**; typed console commands can be blocked
  (`TE:Code/client/Games/Skyrim/Interface/ConsoleCommandGuard.cpp:6-13`) **[verified]**.
- The server's Lua `ScriptService` is for server mods (join, chat, set-time hooks), not for game scripts
  (`TE:Code/server/Services/ScriptService.cpp:144-245`) **[verified]**.

## 3.10 Time, calendar and weather

- **Server clock.** On connect, the game's own time simulation is switched off by a hook on `SimulateTime`
  (`TE:Code/client/Games/TimeManager.cpp:13-20`) and the client writes the server's hour, day, month, year and time
  scale into the game globals every frame, fading the hour over 5 s
  (`TE:Code/client/Services/Generic/CalendarService.cpp:29-119`) **[verified]**. The server takes the date of the player
  whose date is furthest ahead, and the hour from the first player (`TE:Code/server/Services/CalendarService.cpp:36-64`)
  **[verified]**. Time scale defaults to 20 and the setting warns that changing it "can make the game unstable"
  (`TE:Code/server/GameServer.cpp:41`) **[verified]**.
- **Weather** follows the party leader: the leader's client compares the current weather every frame and sends changes;
  members force the received weather (`TE:Code/client/Services/Generic/WeatherService.cpp:139-209`; server
  `WeatherService.cpp:18-46`) **[verified]**. The map menu's own weather is excluded (`:156-158`) **[verified]**.

## 3.11 Party, join and character spawn

- **Party.** Up to 8 players by default (`TE:Code/server/GameServer.cpp:26`); with one party on the server, joiners are
  added automatically (`TE:Code/server/Services/PartyService.cpp:215-235`, `bAutoPartyJoin` at `GameServer.cpp:43`)
  **[verified]**. A leaving leader is replaced by the first member (`PartyService.cpp:367-370`) **[verified]**.
  Waypoints are shared (`TE:Code/client/Services/Generic/MapService.cpp:29-79`) **[verified]**.
- **Player spawn.** Each client sends its player as a character: position, cell, inventory, factions, actor values,
  quest log, and the **appearance serialised by the game's own save-game change-form writer** (`BGSSaveFormBuffer` with
  the NPC's change flags) plus face tint layers (`CharacterService.cpp:1440-1530`;
  `TE:Code/client/Games/Forms.cpp:20-36`) **[verified]**. Receivers build a new temporary `TESNPC` from that buffer with
  the save-game loader (`Forms.cpp:38-52`, `:120-131`) **[verified]**. Once the 3D is loaded, inventory, factions,
  replayed actions, weapon state and death state are applied (`CharacterService.cpp:1997-2049`) **[verified]**.
- **Leveled NPCs** are made identical across clients by sending which leveled-list pick the owner made and rebuilding
  the base on others (`TE:Code/client/Systems/LeveledNpcSystem.h:6-21`; `CharacterService.cpp:1522-1529`)
  **[verified]**.

## 3.12 Character customisation, stats, levels, skills, perks

- **Appearance and race** come from the spawn buffer (§3.11). Beast forms trigger a re-send of the appearance as a
  respawn (`PlayerService.cpp:321-344`; `CharacterService.cpp:983-1019`) **[verified]**.
- **Actor values** (all of them: attributes, skills, resistances) of owned actors are compared every second and changes
  mirrored, skipping dragon souls because syncing them "triggers 'Dragon soul collected'"
  (`ActorValueService.cpp:104-164`, `:329-344`) **[verified]**. This is display state for the remote copy; it does not
  change the receiving player's own character **[verified]**.
- **Experience.** Skill XP gained in nine combat and magic skills is summed and shared with the party every second; each
  receiver adds it to **its own last-used combat skill** (`TE:Code/client/Games/Skyrim/PlayerCharacter.cpp:201-209`;
  `CharacterService.cpp:1163-1176`, `:2130-2155`; server `bEnableXpSync`,
  `TE:Code/server/Services/CharacterService.cpp:46`, `:599-609`) **[verified]**. A TODO asks "armor skills? sneak?"
  (`PlayerCharacter.cpp:203`) **[verified]**.
- **Level** is polled every second because "the LevelUp hook is kinda weird" and shown to others
  (`PlayerService.cpp:294-319`) **[verified]**. **Perks** are not synced; only the healing perks are faked for magic
  (§3.5) **[verified]**. **Difficulty** is forced to the server's value every frame (`PlayerService.cpp:286-292`)
  **[verified]**.

## 3.13 Crime, stealth and factions

- **Crime and bounty are per client.** There is no crime message (`Opcodes.h`) **[verified]**. On respawn the player's
  bounty is paid to ten hard-coded crime factions (`PlayerService.cpp:225`;
  `TE:Code/client/Games/Skyrim/PlayerCharacter.cpp:137-142`) **[verified]**. Guards owned by another client react to
  crimes on that client only **[assumption]**.
- **Stealth.** Detection runs on each actor's owner. Remote players cannot detect the local player
  (`Actor.cpp:1150-1170`) **[verified]**; whether an NPC sees a remote player depends on the NPC owner's copy of that
  player **[assumption]**.
- **Factions** of owned actors are compared every 2 s and changes sent (`CharacterService.cpp:2052-2091`, `:774-796`)
  **[verified]**.

## 3.14 Sleeping, waiting, fast travel and menus

- **Menus no longer pause the game while connected**: an allow-list (Tween, Magic, Stats, Inventory, MessageBox,
  Container, Favorites, Tutorial, Console) has its pause and freeze flags cleared. The map and journal still pause:
  "MapMenu is disabled till we find a proper fix for first person", "Journal menu ... disabled until we find a fix for
  manual save crashing while unpaused" (`TE:Code/client/Games/Skyrim/Interface/UI.cpp:64-133`, `:76-81`) **[verified]**.
- **Sleep and wait** have no synchronisation code **[verified]** (no hook or message for `SleepWaitMenu`). With the
  game clock locked to the server (§3.10) a local wait cannot move time for anyone **[assumption]**.
- **Fast travel** is local; players can teleport to each other through a command (`TeleportCommandRequest`,
  `TE:Code/server/Services/CommandService.cpp:68-77`) **[verified]**.

## 3.15 Known problems: comments and the CHANGELOG

**Code comments.** 82 `TODO` comments in `client`, `server` and `encoding`, no `FIXME` or `HACK` tags **[verified]**.
The ones that bear on synchronisation are cited above; the recurring theme is "this is flawed / hacky": damage and
invulnerability (`Actor.cpp:956`), combat targeting (`:362`), server inventory state (`Inventory.h:64`), quest items
(`TESObjectREFR.cpp:912`), player health (`ActorValueService.cpp:310`), object cells
(`TE:Code/server/Services/ObjectService.cpp:28`) **[verified]**.

**CHANGELOG.** 212 bug-fix and 158 feature entries in 2021-11 to 2022-07 **[published]**. Grouped by keyword and by
hand **[estimate]**:

| Category | Share | Examples (`TE:CHANGELOG.md` line) |
|---|---|---|
| Build, CI, platform | ~25 % | Linux, Docker, Raspberry Pi builds (`:208-213`, `:557-560`) |
| State desync | ~25 % | "invisible players" (`:93`, `:266`), "health on remote actors going back up" (`:452`), "lockpick not syncing" (`:164`), "remote player sliding after death" (`:277`) |
| Crashes, memory | ~17 % | "entt corruption" (`:234`, `:259`, `:282`), "deadlock issue with AddItem" (`:449`), "projectile related crashes" (`:709`) |
| UI, party overlay | ~12 % | "healthbar not always showing" (`:19`), "invite buttons" (`:20`) |
| Duplication | ~3 % | "gold duplication bug" (`:180`), "duplicating quest items" (`:162`), "double damage on projectiles" (`:192`) |
| Ownership, spawn timing | ~8 % | "wrongful ownership transfer" (`:131`), `WaitingFor3D` four times (`:267`, `:388`, `:455`, `:458`) |
| Other | rest | "removed 'skeever butt' dialogue from players" (`:761`) |

The pattern **[estimate]**: once the build was stable, most fixes are about two copies of the game disagreeing
(desync, duplication, spawn timing), not about networking itself. Crashes cluster around state that the mod keeps next
to the game's own (the ECS registry, queued events, 3D not loaded yet).

## 3.16 Cross-cutting observations

1. **Every client runs the full game; sync is subtraction.** Remote actors have AI, movement, regeneration, death items
   and dialogue switched off one hook at a time (§3.1, §3.4, §3.8). Anything not switched off still runs everywhere:
   scripts, scenes, activators, crime, physics. Most special cases in §3.5 and §3.7 are fixes for things that ran twice.
2. **Causes are replayed, results are not checked.** Actions, activations, effects, stages and health deltas are sent;
   absolute state is rarely sent back to correct drift (doors §3.7, health §3.4). A replay that fails leaves the copies
   apart for good.
3. **Polling fills hook gaps.** Seven pollers with intervals from 30 ms to 2 s exist because a hook point was missing or
   unreliable (§3.1).
4. **Hard-coded form IDs** decide policy: quests, chests, crime factions, globals, perks, weather, races
   (§3.5–§3.13). Each new content case needs a code change or a patched script.
5. **No persistent world state** on the server: object state dies with the cell, quest state is only relayed, and each
   player's save stays authoritative for their own world. That is the opposite of "the host's world is the world".

## 3.17 Skyrim versus Oblivion: what transfers

| Topic | Skyrim (TiltedEvolution) | Oblivion / viblivion | Effect on the lessons |
|---|---|---|---|
| Scripts | Papyrus VM with latent (waiting) calls **[verified]** (`TE:Code/client/Services/PapyrusService.h:66-84`) | compiled bytecode, `Script` in `TESShared/TESScript.h` **[verified]**, run in per-frame blocks **[assumption]** | Host-only scripts look simpler **[assumption]** |
| Animation | Havok Behavior graphs, ~300 variables **[verified]** (§3.3) | KF sequences per animation group, `TESAnimGroup` in `TESShared/Animation.h` **[verified]** | Group + sequence + time is small state **[assumption]** |
| Physics | Havok with Behavior **[verified]** (`TE:Code/client/Games/Skyrim/Havok/`) | older Havok in `Havok/`, `BSHavok/` **[verified]**; no behaviour graph found **[verified]** | Ragdoll sync is equally hard **[assumption]** |
| Levelling | level-locked encounter zones **[assumption]** | most content scales with player level **[assumption]** | "Whose level" is a co-op design question |
| Quests | stages, aliases, scenes **[verified]** (§3.8) | stages, quest variables, dialogue results; no scene system **[assumption]** | §3.8's held stages are not needed **[assumption]** |

## 3.18 Lessons for an engine-level design

With the source, the engine can be changed where the decision is made, instead of guessing from the outside. The host
process can be the single simulator for world state. The points below are design reasoning from the findings above,
**[assumption]** unless they point to a section; sections 5 and 6 turn them into a design. Per system:

- **Movement.** *Better:* send the controller's input and result from inside the movement update; no `SetPosition` hook
  needed. Keep TiltedEvolution's playback-clock design, it is well reasoned (§3.3). *Still hard:* collisions between a
  locally predicted player and host-simulated NPCs; latency on melee.
- **Animation.** *Better:* Oblivion's KF model lets us send the real state (group, sequence, time, blend) and the
  action that caused it, instead of replaying causes and guessing on late join. *Still hard:* matching animation to
  hit timing at 100+ ms latency.
- **Combat.** *Better:* the host resolves every hit, block and death; clients send intents and get absolute health
  back. That removes the delta drift of §3.4. *Still hard:* how responsive a client's own swing feels when the host
  decides (prediction with correction), and physics/ragdoll, which stays non-deterministic **[assumption]**.
- **Combat AI.** *Better:* the host runs all AI, so targets, detection and crime witnesses see every player as a real
  actor, which needs the engine to support more than one player character. *Still hard:* every system that assumes
  "the player" (§3.9 lesson) has to be found.
- **Magic.** *Better:* effects are applied once on the host and replicated as active-effect state; no case list for
  summons, slow time or detect life. *Still hard:* effects that change the local view (night-eye, detect life, slow
  time) need a per-player rule.
- **Inventory.** *Better:* the host owns containers and every actor's inventory as authoritative state with absolute
  snapshots; transfers are transactions, which removes duplication classes. *Still hard:* per-player stolen flags and
  quest items owned by "the player".
- **World objects.** *Better:* the host's change records (the save system's model) are the world; doors, locks,
  activators, dropped items and respawn all follow the host. *Still hard:* bandwidth for a full cell's object state on
  join **[estimate]**.
- **Quests and dialogue.** *Better:* quests, stages and dialogue results run only on the host; clients show what the
  host decided, so §3.8's held stages and duplicate dialogue logic disappear. *Still hard:* two players talking to two
  NPCs at once, and who answers a dialogue choice.
- **Scripts.** *Better:* run scripts only on the host and replicate their effects; Oblivion's simpler script engine
  makes this more practical than Papyrus **[assumption]**. *Still hard:* `GetPlayer`/`player.` references in thousands
  of vanilla scripts need a rule (quest owner, activator, nearest player).
- **Time and weather.** *Better:* host time is the time; the same as TiltedEvolution but without fighting the game.
  *Still hard:* sleep, wait and fast travel need a group rule (vote, all in bed, leader only).
- **Spawn and appearance.** *Better:* reuse the save-game change-form writer for player characters and actor deltas; the
  mod already proves the idea works for appearance (§3.11). *Still hard:* versioning across builds.
- **Stats.** *Better:* each player's character stays their own; the host only needs what other systems read.
  *Still hard:* level scaling with several players of different levels.
- **Menus.** *Better:* the engine can keep simulating with menus open instead of clearing flags; the map and the save
  menu are the hard ones for the mod (§3.14). *Still hard:* saving on the host while others play; a non-host's save.

The hard core that no amount of source access removes: physics and ragdoll determinism, "the player" as a singleton in
data and scripts, latency on melee, and gameplay rules that were designed for one person (pause, sleep, level scaling,
dialogue). These are the subjects of sections 6 and 7.
