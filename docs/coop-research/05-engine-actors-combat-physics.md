# 5. Engine assessment: actors, AI, combat, magic and physics

Research date: 2026-12-18. Research question Q4 of the [research plan](00-research-plan.md). Nothing in the game was
changed and nothing was built or run.

The question behind every section: **in a listen-server co-op session, what state must the host replicate to the
clients, and what can a client compute for itself?** File references are relative to `src/`. Evidence labels as in
the plan: **[verified]** (read in this repository's source, with `path:line`), **[estimate]** and **[assumption]**.
Combat timing and the feel pack are already documented in [combat-feel-research.md](../combat-feel-research.md) and
are cited, not repeated.

## 5.1 Summary

- **NPC simulation is host-only, and that is cheap to decide.** AI (packages, combat, detection, pathfinding,
  greetings) is a large, player-centric, random-driven state machine. Nothing about it can be recomputed on a client
  and kept in step. Clients should run NPCs as **puppets**: transform, animation state, a handful of actor values and
  equipment, all received from the host.
- **The compact replication unit already exists.** Animation state is five sections, each a 16-bit group code, an
  action, a sequence variant and a time; `Animation::ForceSection` takes exactly those. Movement is root motion fed into
  a Havok character controller. So "send group + time, let the client animate" is a natural fit **[verified]**.
- **The hard part is not the data, it is the player assumption.** About 2,000 lines in AI, magic, pathfinding and
  `TESShared` read the single `pPlayer` global (detection, greetings, combat music, crime, level scaling). Every one
  that decides behaviour must learn about "the nearest / any / the right" player **[verified]** (count in 5.4).
- **Physics is not deterministic across machines** and cannot be made so cheaply: variable step counts, a dropped
  remainder, an optional multithreaded simulation and a global CRT `rand()` seeded from the clock **[verified]**.
  Ragdolls and clutter should be host-simulated for anything that matters and local-only for the rest.
- **Level scaling reads `pPlayer->GetLevel()` in at least seven places** and one of them (NPC "matches PC level") is
  evaluated live on every call **[verified]**. Co-op needs one "party level" function the host owns.

## 5.2 The authority model used in this document

| Term | Meaning here |
|---|---|
| **Host-authoritative** | Computed only on the host; clients receive the result. |
| **Owner-predicted** | Computed first on the machine of the player who caused it (feels instant), confirmed or corrected by the host. |
| **Client-computable** | Each machine may compute it locally from replicated inputs; divergence is harmless (cosmetic). |

The working assumption **[assumption]**: the host owns every NPC, creature, projectile, quest and the world; each
client owns the movement, animation and input of its own player character, the way TiltedEvolution and most listen
servers do. Remote players appear on every other machine as puppet actors.

## 5.3 Actor state

### 5.3.1 Class layout

| Class | Adds | Where |
|---|---|---|
| `MobileObject` (a `TESObjectREFR`) | `pCurrentProcess`, the AI process pointer | `Oblivion/AI/MobileObject.h:220` |
| `Actor` | multiple inheritance with `MagicCaster` and `MagicTarget`; script modifiers, life state, cast powers, disposition modifiers, done packages, horse, editor location (data 0x70-0x104) | `Oblivion/AI/Actor.h:180`, `:1531-1579` |
| `Character` (NPCs) | `pBiped` (equipped models), `fArmorRating` | `Oblivion/AI/Character.h:195-196` |
| `PlayerCharacter` | the one player; its own actor-value modifier arrays and combat list | `Oblivion/AI/PlayerCharacter.cpp:1308`, `PlayerCharacter.h:1548` |

`pPlayer` is a single global (`Oblivion/Misc/Main.cpp:3110`) **[verified]**. A remote player can therefore not be a
second `PlayerCharacter` without large changes; it should be a `Character` driven by the network (5.5) **[assumption]**.

### 5.3.2 The process ladder

AI state lives in the process object, not in the actor: `BaseProcess` → `LowProcess` → `MiddleLowProcess` →
`MiddleHighProcess` → `HighProcess`. Each level adds data:

| Level | Key data | Where |
|---|---|---|
| Base | current package, procedure index, package start time | `BaseProcess.h:1393-1396` |
| Low | package target, path system, **game modifiers** (damage to health/magicka/fatigue), death time | `LowProcess.h:416-437` |
| Middle low | **magic modifiers** | `MiddleLowProcess.h:81` |
| Middle high | run-once package, weapon/torch/ammo/shield items, weapon drawn, **character controller**, knock state, sit/sleep state, current spell, active effect list, desired magic target, `Animation*` | `MiddleHighProcess.h:611-697` |
| High | detection list, greeting and dialogue timers, `sAnimAction` + `pAnimSeq`, `sMoveMode`, `WeaponLastPos`, head tracking targets, health bar, fade state | `HighProcess.h:759-896` |

Only actors near the player run in high **[verified for the ladder; the selection rule is in the Q3 track]**. On a
client, puppets only need the middle-high and high **presentation** fields, not the decision fields.

### 5.3.3 Actor values

There are 72 actor values: 8 attributes, 4 derived (health, magicka, fatigue, encumbrance), 21 skills, 4 AI traits,
3 virtues, then effect values (attack bonus, chameleon, invisibility, paralysis, resistances, ...)
(`TESShared/ActorValue.h:32-105`) **[verified]**. The current value is a sum:

```
current = base (on the base form TESActorBase) + script modifier + game modifier + magic modifier
```

(`Oblivion/AI/Actor.cpp:1633-1651`, `LowProcess.cpp:370-390`, `MiddleLowProcess.cpp:52-60`) **[verified]**. The three
modifier lists sit in `Actor` (`Actor.h:1539`), `LowProcess` (`LowProcess.h:431`) and `MiddleLowProcess`
(`MiddleLowProcess.h:81`), and the save system already tracks them with separate change flags
(`CHANGE_ACTOR_SCRIPT/GAME/MAGIC_MODIFIERS`, `TESShared/Defines.h:33-35`) **[verified]**. This split helps co-op:
"damage" lives in one list, "buffs" in another, so each can be replicated on change.

The base value is stored on the **base form**, which several references of a non-unique NPC share **[verified]**
(`LowProcess.cpp:389`). Base changes are rare (scripts, levelling) and already a change form.

### 5.3.4 How much state matters per actor

Memory per high actor is roughly 0.27 KB `Actor`, 0.75 KB `HighProcess`, 0.45 KB `CombatController`, 1 KB character
controller, plus lists **[estimate, from the member offsets above]**. Almost all of it is derived or decision state.
What a client needs for a puppet:

| Group | Fields | Size on the wire | Rate |
|---|---|---|---|
| Transform | position, heading, velocity, move mode (`sMoveMode`) | 12-16 B quantised | 10-30 Hz while moving |
| Animation | 5 sections × (group 2 B, action 1 B, variant 1 B), time of the changed section | ~6 B per change | on change |
| Vitals | health, magicka, fatigue (as %, or current values) | 6 B | on change |
| Flags | life state, knock state, sit/sleep, weapon drawn, blocking, sneaking, in combat | 2-4 B | on change |
| Equipment | weapon, shield, ammo, torch, worn armour/clothing form IDs | 20-60 B | on change (rare) |
| Active effects | per effect: effect ID, magnitude, duration, elapsed (for shaders, lights, visible buffs) | ~12 B each | on add/remove |
| Targets | combat target, head-tracking target, dialogue target | 4 B each | on change |

Steady-state cost is about 20-40 B per moving actor per snapshot, so ~0.5-1 KB/s per actor at 20-30 Hz and
~15-30 KB/s per client for a busy fight of 30 actors before compression **[estimate]**.

## 5.4 AI

| Subsystem | How it works | Player special-casing | Verdict |
|---|---|---|---|
| **Packages and schedules** | The current package and procedure index live in the process; `Actor::Process` calls `pCurrentProcess->Update` when schedules run (`Actor.cpp:4877-4884`) | many | Host-only |
| **Combat AI** | `CombatController` **is a package** (`CombatController.h:162`); `GetCombatController` returns the current package when it is of type combat (`Actor.cpp:1355-1361`). It holds a sorted target list, strategy, maneuver, timers, chosen spells (`CombatController.h:841-955`) | `bHasEngagedPlayer`, `bHasHandledPlayerYield` (`:847-848`); a static `iPCTargetCount` drives combat music and the player's "been attacked" flag (`CombatController.cpp:759-790`, `.h:652`) | Host-only |
| **Target choice** | Generic over actors: priority from distance, line of sight, damage done and taken; current target gets a bonus (`CombatController.cpp:3787-3851`, `:5059`, `AddTarget :7597`) | none in the scoring itself | Host-only; already works for several targets |
| **Detection / stealth** | `HighProcess::RunDetection` runs per actor on a timer, but its target is fixed: `Actor* pTarget = pPlayer` and the player's combat list (`HighProcess.cpp:10756-10764`). `DetectActor` special-cases the player's combat flag (`:10549-10552`) | central | Host-only, needs a per-player loop |
| **Greetings and dialogue triggers** | In `Actor::Update`, an NPC greets when it detects **the** player within `fAIMinGreetingDistance` and the player is not sneaking, trespassing or in combat (`Actor.cpp:16176-16212`) | central | Host-only, needs "which player" |
| **Pathfinding** | `PathLow`/`PathMiddleHigh`/`PathHigh` per process level; paths are built on a background thread (`PathBuilder : BackgroundLoader`, `Pathfinding/PathBuilder.h:21`) | distance checks against the player (`PathHigh.cpp:2214-2265`) | Host-only; clients never path |
| **Avoidance** | The character controller's avoid box checks less often the further the actor is from the player (`Actor.cpp:10695-10711`) | LOD by player distance | Host-only; use nearest player |

**Scale of the player assumption.** Lines that read `pPlayer` or call `IsPc()` in `Oblivion/AI`, `Oblivion/Magic`,
`Oblivion/Pathfinding` and `TESShared`: about **2,019** **[verified, grep count]**; the largest are `Actor.cpp` (405),
`HighProcess.cpp` (171), `MiddleHighProcess.cpp` (81), `ProcessLists.cpp` (56) and `CombatController.cpp` (49). Many
are UI messages ("you have no effect") that stay correct for the local player; the behavioural ones (detection,
greeting, crime, music, LOD, level) need a "player set" abstraction **[estimate: a few hundred sites]**.

**Good news.** Combat targeting is actor-generic: `GetFacingTarget` scans the whole high process list
(`CombatController.cpp:534-575`), and NPC-versus-NPC fights already work. A remote player that is a real `Character`
in the high list is a valid target, ally or attacker without new combat code **[verified for the scan; behaviour
assumed]**.

**Turning AI off for a puppet.** `bProcessMe` (`Actor.h:1533`, script `SetActorsAI`, `TESScriptFunctions.cpp:1189`)
already makes `Actor::Process` skip packages and the rest of the update, keeping only `MagicTarget::UpdateTarget`
(`Actor.cpp:4819-4837`) **[verified]**. That is a starting point for client-side puppets, but it also skips
`Actor::Update` (movement, animation choice) which a puppet still needs in a reduced form (5.5) **[verified]**.

## 5.5 Movement and the character controller

How an NPC moves, per frame **[verified]**:

1. The lower-body animation's root motion gives a delta: `Animation::GetDelta` in `HighProcess::Move`
   (`HighProcess.cpp:4900-4907`). The player uses its first-person animation when that is the active one (`:4876-4885`).
2. Strafing rotates the delta (`:4915-4932`); Septim's feel pack smooths the **player's** velocity (`:4950-4955`).
3. `Actor::Move` → `MobileObject::Move` → `bhkCharacterController::Move` (`Actor.cpp:10668-10715`,
   `BSHavok/bhkCharacterController.cpp:2682`): Havok's character proxy resolves collisions, steps, slopes, falling and
   swimming, and pushes between characters (`PushDelta`, `bhkCharacterController.h:613`).
4. Fall damage is computed from the controller's fall time right after the move (`Actor.cpp:10717-10758`).
5. Knockback is an extra velocity for a time (`SetVelocityModifier`, `bhkCharacterController.cpp:2657`).
6. A form-flag path (bit 4) skips the controller and sets the position directly, snapped to the land height
   (`HighProcess.cpp:4934-4943`).

**Driving a remote character.** Three options, from least to most invasive:

| Option | How | Pros | Cons |
|---|---|---|---|
| A. Velocity drive | Puppet keeps its controller; each frame the velocity that reaches the interpolated network position is fed to `Actor::Move` instead of root motion | Collisions, stairs, water and pushing look right; no new physics code | Small drift needs a soft correction; local collisions can block a puppet the host sees moving |
| B. Kinematic | Use the direct `SetPosition` path (step 6) or detach the controller; the puppet is placed at the interpolated position | Exact, cannot fight physics | Others walk through it; feet float on slopes |
| C. Hybrid | A: velocity drive while the error is small, snap or B when it exceeds a threshold (e.g. teleport, knockdown, ragdoll) | Robust | Two code paths |

Option C is what most engines do **[assumption, see Q6]**. Fall damage and knockback must then run only on the
owner of the actor (host for NPCs, the client for its own player), so they must be guarded in `Actor::Move` and
`AttackHandling` **[verified that both run wherever the code runs]**.

## 5.6 Animation

**State model [verified].** `Animation` holds five sections (`AGS_LOWER_BODY`, left arm, left hand, right arm,
special idle; `TESShared/AnimationDef.h:29-40`). Per section: `group[5]`, `action[5]`, loop counts, the next group
and `pCurrentSequence[5]`, plus a shared `time`, move and attack speed, and the special-idle objects
(`TESShared/Animation.h:514-551`). A group code is 16 bits: type in bits 0-7 (43 types), weapon in 8-11, movement in
12-15 (`TESAnimGroup.cpp:415-438`, `TESAnimGroupDef.h:132`).

**How the state is chosen [verified].** `Actor::PickAnimations` (`Actor.cpp:14902`) picks groups from movement, the
current anim action (attack, block, cast, bow) and weapon type. It is skipped for the player in first person
(`:14906`). One random choice hides in the engine: a group with several sequences picks one at random
(`Animation.cpp:432`). `ForceSection(section, group, action, time, sequenceIndex)` (`Animation.h:393`,
`Animation.cpp:1897`) sets all of that explicitly, so a puppet can be driven from a message **[verified]**.

**Text keys [verified].** Groups carry action keys (`Hit`, `Attack`, `a:`, `Release`, `Attach`, `End`;
`TESAnimGroup.cpp:592-594`) and `Sound:`/`Enum:` keys (`:911-913`). The `Hit` key is what calls `AttackHandling` and
`ReleaseCast` (`Actor.cpp:14970-15024`). So **gameplay is triggered by whichever machine plays the attacker's
animation**. On a puppet these keys must fire sounds only, never `AttackHandling` or `ReleaseCast`.

**Idles [verified].** `TESIdleManager::GetIdleToPlay` walks a tree of `IDLE` forms and returns the deepest child whose
conditions hold (`TESIdleManager.cpp:303-334`, `TESIdleForm.cpp:616-645`). Conditions can read quest stages, globals
and `GetRandomPercent` (`TESConditionFunctions.cpp:771-778`). Idle choice is host-only; replicate the chosen
`TESIdleForm` form ID.

**Verdict.** Replicate **events, not bones**: "section S starts group G, action A, variant V, at time T", plus the
idle form ID and the move/attack speed multipliers. The client animates locally; ragdolls are the exception (5.9).

| Animation item | Replicate | Client computes |
|---|---|---|
| Locomotion groups (walk, run, strafe, turn) | move mode + velocity, or the group | Group, blend, time |
| Attacks, blocks, casts, bow draw | group + action + variant + start time | Playback, blends, sounds from text keys |
| Special idles | `TESIdleForm` ID | Playback |
| Head tracking, look angle | target ID, pitch | IK |
| Hit-stop, flinch, procedural reactions (Septim feel pack) | the hit event (5.7) | All of it, cosmetically |

## 5.7 Combat pipeline

| Step | Where | Authority |
|---|---|---|
| Decision to attack | NPC: `CombatController::AttackDecision`/`SelectAttack` (`CombatController.cpp:1910`, `:4357`). Player: input (`PlayerCharacter.cpp`, see the feel note) | Host (NPC) / owner (player) |
| Attack start | `Actor::StartAttack` (`Actor.cpp:12598`) sets the anim action | Same as above; replicate as animation event |
| Hit key → target | `AttackHandling` finds the target by a reach/±angle cone (`Actor.cpp:6881`) or Septim's blade sweep (`WeaponSweep.h:3-7`) | See below |
| Damage | Enchantment, resist, sneak multiplier, reflect, armour, block, `DoDamage` (`Actor.cpp:6906-7189`) | Host |
| Kill force, stagger, knockdown | `DoWeaponKillForce` (`:7198`), `CheckKnockdown` + `Random()` rolls (`:7206-7235`), `Stagger` (`:7263`) | Host decides; replicate the outcome |
| Block reaction, recoil, disarm | `BlockHit`, `Recoil`, `CheckBlockDisarm` (`:7267-7294`) | Host |
| Flinch and knockback | `HitMe` (`:7298`), `SetVelocityModifier` (`:7310`) | Owner of the target's physics; cosmetic part local |
| Death | `bDeadFlag` → life state dying, controller detached, ragdoll `DoKnockDown` (`Actor.cpp:4910-4945`) | Host; ragdoll see 5.9 |
| Arrows | `ArrowProjectile` (a `MobileObject`) flies and calls `AttackHandling(arrow)` | Host owns the projectile |

**The latency problem.** For an NPC attacking anyone, the host plays the NPC's animation, so its `Hit` key fires on
the host: host-authoritative and correct. For a **client player** attacking an NPC, the client sees the swing first.
Two choices **[assumption]**:

1. **Owner-predicted hit, host-validated** (recommended). The client runs the Hit key and the sweep or cone locally,
   plays all cosmetic feedback at once (hit-stop, flinch, sounds; the feel pack is already local-only by design), and
   sends "hit: target, weapon, power, contact point". The host checks plausibility (distance, timing, target alive)
   and runs `AttackHandling` from "damage" onward with the host's random rolls. This mirrors what TiltedEvolution does
   for damage **[assumption, to be confirmed by the Q1/Q2 track]**.
2. **Host-resolved hit.** The host replays the client's attack animation and resolves at its own Hit key. Simple, but
   the swing visibly lands 1 RTT late, and a moving target may be missed on the host while hit on the client.

`AttackHandling` mixes rule code with presentation (`ImpactMixer` sounds, `Interface::ShowText`, `GameFeel` calls,
`TriggerGethitEffect`). Splitting it into **resolve** (host) and **present** (everyone, from the result) is the main
refactor in this area **[verified that they are interleaved; effort estimate in 5.12]**.

## 5.8 Magic

Pipeline **[verified]**:

1. `MagicCaster::CastSpell` (`Oblivion/Magic/MagicCaster.cpp:293`) starts the cast animation.
2. At the cast group's `Hit` key, `PickAnimations` calls `ReleaseCast` (`Actor.cpp:15013-15022`,
   `MagicCaster.cpp:819`): magicka is paid; self and touch targets are found (`FindTargets`, `:1096`); target spells
   call `FireProjectile` (`:865`), which creates a `MagicProjectile` reference (`MagicProjectile.h:24`, speed, age,
   caster, spell at `:150-158`).
3. On impact or touch, `MagicTarget::AddTarget` → `CheckAddEffect` (`MagicTarget.cpp:281`, `:563`) applies
   resistance, then `Actor::CheckAbsorb`/`CheckReflect` roll `Random() % 100` (`Actor.cpp:3003-3024`).
4. An `ActiveEffect` (spell, effect item, magnitude, duration, elapsed, caster, target; `ActiveEffect.h:196-216`)
   joins the **target's** list (`MiddleHighProcess.h:689`) and `UpdateEffect` (`ActiveEffect.cpp:899`) ticks it every
   frame: value modifiers, damage over time, shaders, lights, sounds.
5. Area spells: `DoExplosion` finds targets and pushes rigid bodies and ragdolls (`MagicCaster.cpp:634-810`).

| Item | Authority | Notes |
|---|---|---|
| Cast start and release | Owner (player) / host (NPC) | Replicate as animation events |
| Projectile flight | Host | Client may spawn a cosmetic copy from launch position, direction and speed; host decides impact |
| Effect application (resist, absorb, reflect) | Host | Random rolls |
| Active effect ticking (values) | Host | `MagicTarget::UpdateTarget` runs even with AI off (`Actor.cpp:4834`); on a client it must not change actor values of host-owned actors |
| Active effect visuals (shader, light, sound) | Client-computable | From "effect added/removed" messages |
| Summons | Host | `SummonCreatureEffect` picks a creature at the **caster's** level and creates a reference (`SummonCreatureEffect.cpp:434-444`); random placement angle (`:269-277`) |
| Script effects | Host | Run scripts (Q5) |
| Telekinesis, open/lock, light, night-eye, detect life | Mixed | Night-eye and detect life are presentation of the local player; telekinesis moves rigid bodies (5.9) |

**Ownership rule.** Active effects belong to the **target** and live on the machine that owns the target. A client's
own player is the exception: buffs on the local player could be owner-predicted for responsiveness, but damage to the
local player must come from the host **[assumption]**.

## 5.9 Havok physics

**World and step [verified].**

- Each interior cell creates its own `bhkWorld` (`TESShared/TESObjectCELL.cpp:6625-6640`); exteriors share a
  worldspace world. Gravity is fixed, one Havok thread by default (`iNumHavokThreads`, `TESObjectCELL.cpp:6838`).
- The step is `fMaxStepTime` = 1/60 s (`BSHavok/bhkWorld.cpp:146`). Vanilla splits a frame into at most 2-3 steps of
  varying size (`SetDeltaTime`, `bhkWorld.cpp:2434-2510`). Septim's `bPhysicsInterpolation` (default on) takes whole
  1/60 steps, up to 4 per frame, **drops** the rest above that and interpolates rendering (`bhkWorld.cpp:2448-2466`,
  `FpsUnlock.cpp:67`, `:146`).
- The simulation type comes from `iSimType` (default 1, continuous; `TESShared/Havok/HavokStream.cpp:228`, `:688`;
  `bhkWorld.cpp:212-233`); multithreaded stepping is supported (`bhkWorld.cpp:1324-1329`).

**Determinism [verified causes, conclusion assumed].** The number of steps depends on each machine's frame time, the
remainder above 4 steps is dropped, contact order depends on what each machine has loaded (cells, clutter, the local
player's controller), and the RNG is not shared (5.10). Two machines will not produce the same physics. Lockstep or
"simulate on both and hope" is ruled out.

**Bodies in play [estimate].** Character proxies for every high actor (typically 5-30), one ragdoll of ~12-20 bodies
per dead actor (capped by `iRemoveExcessDeadCount`, `ProcessLists.cpp:1103`), clutter in a dungeon cell (50-200
dynamic bodies, most asleep), projectiles and arrows, and doors (`BSDoorHavokController`).

| Physics item | Recommended | Why |
|---|---|---|
| Character controllers of NPCs | Host simulates; clients velocity-drive puppets (5.5 C) | Gameplay position |
| Death ragdoll | Host simulates; replicate the **final** pose (root position + bone rotations) when it settles, optionally 5-10 Hz bone snapshots while falling; clients may run a local ragdoll seeded by the death impulse and blend to the final pose | Loot position matters; the fall is cosmetic |
| Knockdown / paralysis ragdoll (actor gets up) | Host; replicate start, impulse and get-up | Affects combat state |
| Flinch (`HitMe` → `bhkBlendController`), Septim hit reactions | Client-computable | Purely visual, from the hit event |
| Loose clutter, pushed by a player or a spell | Host-owned; replicate transforms of **moving** bodies only (sleeping bodies cost nothing) and the rest position (`CHANGE_REFR_HAVOK_MOVE`, `Defines.h:21`) | Items can be quest objects or loot |
| Debris and particles | Local only | No gameplay effect |
| Doors | Host state (open/closed/locked); animation local | Already a reference state |

An alternative for clutter is **owner transfer** (the player who touches it simulates it and sends transforms), as in
many co-op games; it feels better for the player doing the pushing **[assumption, see Q6]**.

## 5.10 Randomness

**Implementation [verified].** On PC, `Random()` is the C runtime's `rand()`, seeded once with `time(0)`; `RandomInt`,
`RandomFloat` and `RandomRange` do the same (`TESShared/GlobalFunc.cpp:156-170`, `:1120-1128`, `:1246-1254`,
`:2434-2442`). The Xbox build had its own Mersenne Twister with `SeedRandom` (`:94-152`), unused on PC. The state is
one process-wide global shared by AI, combat, dialogue, animation, particles and sounds.

**Use [verified, grep counts across `Oblivion`, `TESShared`, `BSShared`, `BSHavok`].** About 300 call sites
(`Random(` ~176, `RandomFloat(` 64, plain `rand()` 46, others ~24). Gameplay examples: knockdown and perk rolls
(`Actor.cpp:7213`, `:8195`), block recoil (`:7293`), weapon drop on death (`:14566`), absorb and reflect
(`:3003-3024`), combat dodge, taunt, spell choice and maneuvers (`CombatController.cpp:1411-6363`, 40 sites),
`CombatFormulas` knockdown and hit rolls (`CombatFormulas.cpp:1308-1658`), dialogue info choice
(`TESTopic.cpp:1213-1593`), leveled lists (`TESLeveledList.cpp:159`, `:196`), animation variants
(`Animation.cpp:432`), `GetRandomPercent` conditions.

**Consequence.** Because the number of draws differs per machine (different actors loaded, different particles), a
shared seed would not keep machines in step. **All gameplay randomness must be rolled on the host and its results
replicated.** A cheap improvement: give gameplay its own RNG stream (separate from cosmetic draws) so the host's
results are reproducible in tests and replays **[assumption]**.

## 5.11 Leveled lists and level scaling

`TESLeveledList::CalculateCurrentForm` picks among entries at or below a level, with a chance-none roll and a random
pick (`TESShared/TESLeveledList.cpp:152-196`) **[verified]**. The level it gets:

| Use | Level used | Where |
|---|---|---|
| Leveled creature placed in a cell | `pPlayer->GetLevel()` + the reference's modifier, resolved once when the 3D is cloned, then kept | `TESLevCreature.cpp:391-405` |
| NPC with "matches PC level" | base level + **current** player level, clamped; evaluated live on every `GetLevel()` | `TESActorBaseData.cpp:419-435` |
| Container leveled items | player level, capped by the container owner's level, at first init | `InventoryChanges.cpp:2741-2760` |
| Summoned creature | caster's level | `SummonCreatureEffect.cpp:434` |
| Spell effects with leveled creatures, preloading | `pPlayer->GetLevel()` | `TESShared/Magic/MagicItem.cpp:500`, `ModelLoader.cpp:2643` |
| Script `AddItem`/`PlaceAtMe` of leveled lists | `pPlayer->GetLevel()` | `TESScriptFunctions.cpp:881`, `:9916` |
| NPC leveled items at load | base level | `Actor.cpp:9445` |

**Consequence.** With players of different levels, every one of these must read one host-owned **party level**
(host's level, highest, average or a weighted mix; a design choice for Q7). Because "matches PC level" is evaluated
live, NPC health, skills and damage would change for everyone when the party level changes; the host must own this
and replicate derived values, never let a client compute an NPC's level from its own player **[verified mechanism,
assumption about the design]**.

## 5.12 Implications for co-op

Difficulty: **S** days, **M** 1-3 weeks, **L** 1-2 months, **XL** more, for one engineer who knows the codebase
**[estimate]**.

| # | Item | State to replicate | Host-only | Client-computable | Difficulty |
|---|---|---|---|---|---|
| 1 | Remote player as a `Character` puppet | transform, animation events, equipment, vitals | - | animation playback, controller drive | **M** |
| 2 | NPC puppets on clients (AI off, no rule code) | as 5.3.4 | packages, combat AI, pathfinding | presentation | **M** |
| 3 | "Player set" instead of `pPlayer` in behaviour code (detection, greetings, combat music, crime, avoid-box LOD) | - | all | - | **L** (hundreds of sites; can be phased: detection and combat first) |
| 4 | Movement: velocity-driven puppets with snap correction | position, heading, velocity, move mode | NPC controller decisions | collision response | **M** |
| 5 | Animation as events (`ForceSection` + idle ID + variant) | group/action/variant/time per section | idle selection, variant roll | playback, blends, text-key sounds | **M** |
| 6 | Split `AttackHandling` into resolve and present; owner-predicted player hits with host validation | hit request, hit result (damage, stagger, block, kill) | damage, rolls, stagger, disarm | hit-stop, flinch, sounds, camera | **L** |
| 7 | Arrows and spell projectiles | spawn (origin, direction, speed), impact result | flight that counts, impact | cosmetic flight | **M** |
| 8 | Magic effects | effect added/removed (ID, magnitude, duration) | application, resist/absorb/reflect, ticking values, summons, script effects | shaders, lights, sounds | **M-L** |
| 9 | Death and ragdolls | death event + impulse, settled pose | ragdoll that decides body position | the fall itself | **M** |
| 10 | Clutter and loose physics | moving bodies' transforms, rest positions | ownership | debris | **M** (host-owned) to **L** (owner transfer) |
| 11 | Randomness | results only | all gameplay rolls | cosmetic draws | **S** (separate gameplay RNG) once 6-8 are done |
| 12 | Party level for leveled lists and PC-level NPCs | NPC derived values | party level, list resolution | - | **S-M** code, design decision in Q7 |
| 13 | Physics determinism / lockstep | - | - | - | **Not viable** (rejected) |

**Recommended direction.** Host-authoritative NPC simulation with client puppets, owner-predicted local player
movement and attacks, and an event-based animation channel. The engine's structure supports this well: AI state is
already separated into process objects, actor values into modifier lists, animation into five compact sections, and
combat targeting is actor-generic. The real cost is not bandwidth or physics but **untangling two assumptions that run
through the code: that there is one player, and that the machine that plays an animation also decides its gameplay
consequences.**
