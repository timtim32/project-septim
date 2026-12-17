# Combat feel: research and options

Status: research, awaiting the user's choices. Nothing here is implemented.

This note is about **how melee feels**: animation speed, responsiveness, camera and impact. It is deliberately
**not** a physics-combat design. The physics-first overhaul was abandoned on 2026-12-16; its research (code traces of
combat, animation and Havok, plus a survey of games) is kept in the local tag `archive/physics-combat-overhaul-m0`
under `docs/physics-combat-research/`. The code facts below come from those traces (re-checked where noted) and are
not repeated in full.

Every option below keeps Oblivion's rules: the "Hit" text key, `AttackHandling`, stat damage, armor and block.
What changes is timing, presentation and feedback, the layer that games like Sifu, For Honor, God of War and the
Skyrim mod Precision rely on for their feel.

---

## 1. Why it feels slow and weak today

### 1.1 Animation and input

| Cause | Where | Effect |
|---|---|---|
| Attack speed is one linear rate for the whole clip, from `TESObjectWEAP::fSpeed` | `Actor.cpp:15411`, `Animation.cpp:3087` | A long wind-up (Start→Hit) cannot be shortened without also rushing the follow-through. |
| The next swing can only chain at the `a:` key, late in the clip | `Animation.cpp:3100-3127`, `PlayerCharacter.cpp:8541` | Recovery is locked; no early cancel into block, dodge or the next swing. |
| While the button is held, the swing is frozen at its start (`SkipUpdate`) until the 0.3 s power-attack decision | `PlayerCharacter.cpp:8572-8668`, `fPowerAttackDelay` | Any press longer than a tap adds dead time before the swing moves. |
| Plain 0.1 s crossfades between groups | `fAnimationDefaultBlend`, `Animation.cpp:2216` | Transitions read as floaty rather than snappy. |
| First person uses the third-person skeleton for hit timing | `PlayerCharacter.cpp:5580-5582` | The visible first-person swing and the moment of impact can disagree. |

### 1.2 Impact

| Cause | Where | Effect |
|---|---|---|
| The hit is one proximity check (reach + ±20° yaw cone) on the Hit frame | `CombatController::GetFacingTarget`, `CombatController.cpp:534` | Hits can land where the blade visibly misses, and the reverse. |
| No hit-stop of any kind | none in the code | The swing passes through the target at full speed; nothing "connects". |
| The living-actor flinch (`HitMe` → `bhkBlendController::DoHit`) exists but its forces default to 0 | `XBlendSettings.cpp:33-36` | NPCs that are hit, and not staggered, show no reaction at all. |
| There is no GetHit/flinch anim group | `animGroupInfo`, `TESAnimGroup.cpp:338` | Reactions are only Stagger (random roll), Recoil (on block) and death. |
| Stagger is a random roll; knockback is a 1 s character-controller slide | `Actor.cpp:7171-7273` | Damage size barely changes what you see. |
| Camera feedback exists only for the player being hit (get-hit blur) | `TriggerGethitEffect`, `Actor.cpp:6779` | Landing a hit gives the attacker no camera feedback. |

### 1.3 Camera

The third-person camera is a rigid, centred chase camera (`PlayerCharacter::UpdateCamera`, `PlayerCharacter.cpp:10850`):
no shoulder offset, no spring lag, no combat framing, no shake, no FOV change. In combat it frames the player rather
than the fight.

---

## 2. What modern games do (the feel layer)

| Technique | Who uses it | What it does |
|---|---|---|
| **Hit-stop** (hit-pause) | Precision (0.07 s, time ×0.1), Monster Hunter, Smash, God of War | Freeze or slow attacker and victim for 3-6 frames on contact. The single biggest "weight" cue. |
| **Phase-based attack timing** | For Honor, Souls games, Sifu | Short anticipation, fast active frames, recovery with cancel windows. Readability comes from pose, not from slowness. |
| **Input buffering** | almost every action game | A press within ~150-250 ms before a chain or cancel window is kept and executed on time. |
| **Cancel windows** | Souls (roll/block cancel), DMC | Recovery can be interrupted by defence after a set point, so you never feel locked in. |
| **Trauma camera shake** | Squirrel Eiserloh, "Juicing Your Cameras With Math", GDC 2016 | Shake = trauma² × noise; trauma decays. Smooth, scalable, never jarring. |
| **FOV punch / camera kick** | God of War (2018), Doom, Chivalry 2 | A few degrees of FOV or a small directional kick on a heavy hit. |
| **Over-the-shoulder combat camera with soft framing** | God of War, Remnant, Oblivion Remastered (crosshair) | Offset camera, spring lag, and a framing bias toward the current target. |
| **Target magnetism / motion warping** | Sifu, Batman Arkham, UE Motion Warping | Rotate and slide the attack's root motion slightly toward the target so swings connect. |
| **Additive / procedural hit reactions** | RDR2 (Euphoria), TLOU2, Oblivion Remastered | Directional flinch on every hit, scaled by damage, on top of the current animation. |
| **Poise / structure** | Elden Ring, Sifu | Stagger is earned by accumulated hits, not rolled. Hits become meaningful. |
| **Layered impact audio and VFX** | everywhere | Whoosh on the swing, a meaty hit layer plus a material layer, sparks on block, a brief weapon trail. |

---

## 3. Options for this engine, in three tiers

### Tier A: quick wins, no new animation assets

| # | Option | How, in this engine | Cost |
|---|---|---|---|
| A1 | **Local hit-stop** | On a confirmed hit in `AttackHandling`, scale the attacker's and victim's animation time (not the world) to ~0.1 for 50-100 ms, longer for power and two-handed attacks. `SkipUpdate`/per-actor time already exists. | S |
| A2 | **Per-phase attack speed** | Separate multipliers for wind-up (Start→Hit), active and recovery (Hit→End). E.g. wind-up ×1.4, recovery ×1.2. Compresses anticipation without making the swing look rushed. | S |
| A3 | **Input buffer and earlier cancel** | Buffer attack/block presses for ~200 ms; allow block or the next swing from a point after Hit instead of only at `a:`. | S-M |
| A4 | **Start the swing on press** | Let the wind-up play while the button is held and decide "power" at the Hit point, instead of freezing at the start. | S |
| A5 | **Camera shake + FOV punch** | A trauma-based shake and a 2-4° FOV punch on hits given and taken; weaker on block, stronger on power attacks and kills. | S |
| A6 | **Enable the existing flinch** | Give `HitMe`'s flinch forces non-zero values (they default to 0), so every hit visibly rocks the target. This is an existing vanilla system, not the abandoned physics work; it should be judged on its own. | S |
| A7 | **Impact audio and VFX** | An extra impact layer on hit, sparks on block, and a short weapon trail over the active window. | M |

### Tier B: medium, mostly code

| # | Option | How | Cost |
|---|---|---|---|
| B1 | **Combat camera** | Optional shoulder offset, spring lag, and a framing bias toward the combat target. | M |
| B2 | **Soft target magnetism** | During the wind-up, turn the attacker a few degrees toward the target in the cone and warp a lunge's root motion to close a small gap. | M |
| B3 | **Procedural directional flinch** | An additive spine/head bend away from the hit direction, scaled by damage, using the existing spine-rotation hook (`ApplyRotationToWholeSpine`). No new assets. | M |
| B4 | **Honest hit detection (non-physics)** | Sample the blade segment (`WeaponLastPos` → tip, already tracked every frame) over a short active window and test it against actor bounds. No Havok bodies. Hits then match what you see. | M |
| B5 | **Poise instead of random stagger** | Accumulate "structure" per hit; stagger when it breaks. Uses the existing Stagger/Recoil groups. | M |
| B6 | **Timed block (parry)** | A short window after raising the block gives a full block plus recoil on the attacker. | M |

### Tier C: large

| # | Option | Note |
|---|---|---|
| C1 | **New or retimed attack animations** | The biggest visual gain but needs animation work. Community animation packs have their own licences. Remastered assets cannot be used. |
| C2 | **Lock-on camera** | A full target-lock mode (Souls style). |
| C3 | **First-person overhaul** | Own hit timing from the first-person skeleton, weapon sway and lag, swing-linked camera motion (Dark Messiah, Chivalry). |

---

## 4. Advice

1. **Start with a "feel pack": A1 hit-stop, A2 per-phase speed, A3/A4 responsiveness and A5 camera shake.** These
   four attack exactly the two complaints (slow, not satisfying), need no assets, keep all of Oblivion's rules, and
   are each a few hundred lines.
2. **Put every parameter behind live control** (the existing live-control tooling), so you can tune by feel in a
   running game rather than through rebuild cycles. The previous attempt showed that feel is judged in play.
3. **Measure first, data-first:** log per attack the time from button press to the Hit key, the wind-up and
   recovery lengths per weapon type, and the moment of hit-stop. That gives a baseline ("a longsword takes N ms from
   press to impact") and shows whether a change actually helped.
4. **Then pick from Tier B** based on what still feels wrong. B3 (procedural flinch) and B2 (magnetism) usually give
   the most after the feel pack. B4 only if misses that look like hits keep bothering you.
5. **Leave Tier C** until the cheaper layers are tuned; retimed animations are often less needed once A2 is in.

## 5. Decisions (user, 2026-12-16)

- **Start with the feel pack** (A1-A5).
- **Perspective:** first and third person matter equally; feedback must work in both (so C3's first-person hit
  timing becomes relevant sooner).
- **Scope of rule changes:** beyond feel, honest hit detection along the blade (B4, without physics) is allowed.
  Poise and parry are not chosen for now.
- **Approach:** measure a baseline first (press-to-impact time, wind-up and recovery per weapon type), then build a
  prototype behind live-control sliders for the user to play. No OpenSpec change before that.

The user added on 2026-12-16 that the problem is less the overall animation speed and more the **pacing** (start-up
time and the impact on the enemy), and that **movement feel** (little head bob, strafing that feels poor) is part of
it. Sections 6 and 7 cover both.

---

## 6. Baseline measurement (2026-12-16)

**How it was measured.** Dev-only `combat` events (`vibctl events --type combat`) record the attack button going down
and up, each attack's start (group, weapon, speed, authored key times), every phase change of the right-arm attack
(Hit, `a:`, End) for the third- and first-person animation, the hit resolution, the damage, and what the target got
(stagger, flinch force, knockback). Two short runs from "Save 9" (City Isle), 60 fps cap, sound off, input driven with
`vibctl click`: run 1 with iron dagger, longsword, mace, claymore, warhammer and hand-to-hand (taps, a double tap,
a held power attack); run 2 with an iron longsword against a placed bandit (`TESTBandit`, combat AI off), with
different click lengths. Times are wall clock at 60 fps, so ±17 ms.

### 6.1 Start-up and recovery per weapon (normal tap, third person)

| Weapon (speed) | Press → impact | of which authored wind-up (Hit key / speed) | Dead time before the wind-up | Impact → end of swing | Whole swing |
|---|---|---|---|---|---|
| Dagger (1.4) | 380 ms | 238 ms | ~140 ms | 300 ms | 680 ms |
| Longsword (1.0) | 450-490 ms | 333 ms | ~130 ms | 430 ms | 910 ms |
| Mace (0.9) | 500 ms | 370 ms | ~130 ms | 480 ms | 980 ms |
| Claymore (0.8) | 530 ms | 416 ms | ~115 ms | 720 ms | 1250 ms |
| Warhammer (0.7) | 600 ms | 476 ms | ~125 ms | 820 ms | 1420 ms |
| Hand-to-hand (1.0) | 310 ms | 200 ms | ~110 ms | 330-470 ms | 640-780 ms |

Power attacks (button held 0.9 s): press → impact 600 ms (dagger) to 1180 ms (warhammer), recovery after the impact
800 ms (dagger) to 2150 ms (warhammer). The held press first starts a normal swing that stays frozen until the 0.3 s
power decision, then the power swing starts.

The second swing of a double tap (AttackLeft) has a shorter wind-up (Hit key at 0.2 s): 270-330 ms start → impact.

### 6.2 What the numbers say about pacing

1. **Every swing starts with 110-150 ms in which the arm does not move yet.** The sequence spends that time in its
   blend-in (time ≤ 0), and the player code freezes the swing there while the button is held (`SkipUpdate`,
   `PlayerCharacter.cpp:8664`). Click length test with the longsword: holding 30-120 ms gives 450-480 ms to impact,
   holding 210-220 ms gives 550-570 ms. So a click longer than the blend-in delays the swing one-to-one: in practice
   **a swing starts on release**, not on press.
2. **The wind-up itself is 30-35% of the authored clip** (Hit key at 0.333 s of a 0.87-0.93 s clip) and is scaled by the
   weapon speed only. Heavy weapons do not get a longer wind-up with a fast strike; they get everything slower.
3. **Recovery is longer than the wind-up for two-handers** (claymore 720 ms, warhammer 820 ms after the impact), and
   power attacks lock you for up to 2.2 s after the impact.
4. **First person runs on its own clip and ends 80-130 ms later** than third person for the same swing; the hit
   timing follows third person (impact 10-20 ms apart, end apart).

### 6.3 What the enemy gets (longsword, level 1 player)

| Hit | Damage | Flinch force | Stagger | Knockback |
|---|---|---|---|---|
| each of 5 hits | 1.2 | 0.0 | no | 36 units over 1.0 s |

- **No visible reaction at all**, except a slow 36-unit slide over a whole second. The flinch force is 0 (vanilla
  defaults), and the stagger roll never fired.
- **The knockback pushes the enemy out of reach.** After 5 hits the bandit had slid ~90 units away and the next 13
  swings missed (`resolve target=0`). At low skill the player hits for 1.2, so nothing about the hit says "impact".
- Damage, stagger chance and knockback all scale with skill and strength, so a high-level character gets more, but
  the shape stays the same: no hit-stop, no flinch, a slide instead of a reaction.

### 6.4 Consequences for the feel pack

- Making the swing start on **press** (A4) and cutting the blend-in for attacks removes 110-150 ms, more for long
  clicks, without touching animation speed.
- A **per-phase speed** (A2) can shorten the wind-up and recovery while keeping the strike itself.
- **Impact** needs a visible reaction within a frame or two of the Hit: hit-stop (A1), a flinch (A6/B3) and camera
  feedback (A5), and a knockback that is short and sharp rather than a 1 s slide, so the enemy stays in reach.

---

## 7. Movement feel

### 7.1 How Oblivion moves the player today (code)

| Aspect | How it works | Where | Effect |
|---|---|---|---|
| Velocity | Root motion of the lower-body clip becomes the velocity; the actor value only sets the playback rate. While the lower-body clip eases in, the player gets the full clip speed at once (a "fake delta"). | `Animation.cpp` Update, `HighProcess::Move` (appendix B §5 of the archived research) | Starting and stopping are instant: no acceleration, no deceleration, no weight. |
| Directions | Four clips per gait (Forward, Backward, Left, Right; Fast* for running). A diagonal plays one of them and rotates the movement delta. | `Actor::PickAnimations`, `HighProcess::Move` | Diagonals and strafes slide: feet and body do not match the direction. No blend space. |
| Walk vs run | Run = walk × `fMoveRunMult` (3.0). | `GamePlayFormulas.cpp:383` | Two speeds, no sprint, no gradual speed. |
| Transitions | Plain crossfades of `fAnimationDefaultBlend` (0.1 s). | `Animation.cpp:2216` | Direction changes pop. |
| First-person camera | The camera follows the `Camera1st`-type node of the first-person skeleton; its motion comes only from the first-person clips, which barely move it. Eye height is smoothed when stepping. | `PlayerCharacter::UpdateCamera`, `PlayerCharacter.cpp:10850-10900` | Almost no head bob, no lean, no landing dip. |
| Third-person camera | Rigid chase camera, centred, no spring arm. | same | The camera does not express speed or direction. |
| Turning | Mouse turn is applied directly; turn clips only for turning in place. | `PlayerCharacter.cpp:5150-5170` | No body lean into turns. |

### 7.2 What modern games do

| Technique | Examples | What it does |
|---|---|---|
| **Acceleration / deceleration curves** | almost every modern action game; "Game Feel" (Swink) | Reach full speed in ~0.1-0.25 s and stop in ~0.1 s. Short enough to stay responsive, long enough to give weight. |
| **8-way or continuous blend spaces** | UE BlendSpaces, Unity blend trees | Blend the four directional clips by angle, so diagonals have matching feet and body. |
| **Procedural lean** | GTA, RDR2, many third-person games | Lean the body into turns and acceleration, a few degrees on the spine. |
| **Procedural head bob** | Doom, Half-Life 2, Skyrim mods (Immersive First Person View, SmoothCam) | A small vertical and lateral camera motion synced to the footstep cycle, scaled by speed, with a user setting. |
| **Strafe camera roll** | Quake-style shooters, Mirror's Edge | 1-2° roll toward the strafe direction. |
| **Landing dip and jump kick** | Mirror's Edge, Dying Light | A short camera dip on landing, scaled by fall speed. |
| **Sprint with FOV change** | Oblivion Remastered (added sprint), Skyrim | A third speed, with a few degrees of FOV. |
| **Spring-arm camera with lag** | God of War, most third-person games | The camera trails the character slightly and catches up; expresses speed. |
| **Inertialization** | Gears of War (GDC 2018) | Smooth transitions between clips without long crossfades. |
| **Foot IK** | most modern engines | Feet on slopes and stairs; less "floating". |

### 7.3 Options for this engine

| # | Option | How | Cost |
|---|---|---|---|
| M1 | **Procedural head bob** (first person) | Camera offset from the lower-body clip phase (the footstep text keys already exist), scaled by speed; setting for strength, 0 = off. | S |
| M2 | **Acceleration and deceleration** | Ramp the velocity from root motion over a short time instead of the full speed at once. | S-M |
| M3 | **Strafe roll, lean and landing dip** | Small camera roll on strafe, spine lean in third person, camera dip on landing. | S |
| M4 | **Diagonal blending** | Blend two directional clips by angle (Forward + Left for a diagonal) instead of playing one and rotating. | M |
| M5 | **Third-person spring arm** | Camera lag and catch-up, shared with the combat camera (B1). | M |
| M6 | **Sprint** | A third gait with FOV change and fatigue cost. Changes gameplay. | M |
| M7 | **Foot IK** | Two-bone IK for feet on slopes. | M-L |

### 7.4 Advice

Combat and movement feel share most of their tools (camera layer, procedural offsets, per-phase timing). A practical
order: **M1 head bob + M3 roll/dip + M2 acceleration** together with the combat feel pack (they all live in the camera
and velocity code and can share one set of live sliders), then **M4 diagonal blending** and **M5 spring arm**. Measure
movement the same way first: velocity ramp at start and stop, strafe speed against the clip, and camera motion per
step.

---

## 8. Prototype: feel pack + movement (2026-12-16)

Built in `src/Oblivion/Misc/GameFeel.cpp`, hooked into the animation update, attack input, `AttackHandling`/`HitMe`,
`HighProcess::Move` and `PlayerCharacter::UpdateCamera`. Every value is an INI setting in `[GameFeel]` and a slider in
the F10 overlay's **Feel** tab. **Mode (A/B)** switches the whole pack between vanilla and the feel pack live.

| Slider | Default | Vanilla | What it does |
|---|---|---|---|
| Swing starts on press | on | off | The swing runs while the button is held; a hold decided before the Hit key turns it into the power attack at once. |
| Attack blend-in | 30 ms | 100 ms | Blend-in of melee attack groups. |
| Wind-up / recovery speed | 130% / 115% | 100% | Extra speed before and after the Hit key, on top of the weapon speed (all actors). |
| Hit-stop | 70 ms at 8% speed, ×1.6 heavy | none | Attacker and victim animations slow down on a melee hit; heavy = power, two-handed or killing hit; ×0.6 when blocked. |
| Flinch | 20 → 60 by damage | 0 | The existing `HitMe` flinch (partial ragdoll dip plus force) on every unblocked hit. Needs tuning by eye. |
| Knockback time | 200 ms | 1000 ms | Same push, a fifth of the slide, so the enemy stays in reach. |
| Camera shake | 100% | none | Trauma-based shake (trauma² × noise, decays in ~0.6 s) when the player hits or is hit. |
| FOV punch | 2.5° | none | Heavy hits by the player. |
| Head bob | 100% (≈1.3 units) | ≈0 | First person, synced to distance travelled (step length 75). |
| Strafe roll | 1.5° at run speed | none | Camera roll toward the strafe direction. |
| Landing dip | 100% | none | Spring dip on landing, scaled by fall time. |
| Acceleration / deceleration | 120 / 80 ms time constant | instant | The player's ground velocity eases toward the root-motion velocity. |

### 8.1 Measured A/B (one run each, Save 9, 60 fps, iron longsword vs. a bandit, level 1)

| | Vanilla | Feel pack |
|---|---|---|
| Press → impact, clicks of 40-240 ms | 470-590 ms (grows with the hold) | 330-470 ms, mean ~370 ms (hold no longer matters) |
| Press → end of swing | 900-1020 ms | 710-840 ms |
| Reaction on hit | knockback 38 units over 1.0 s | 70 ms hit-stop (112 ms on the killing hit), flinch force 20.5, knockback 38 units over 0.2 s, camera trauma 0.28 |
| Start walking → 90% speed | 0 ms (instant) | 255-330 ms |
| Stop → below 10% | 0 ms | 140-230 ms |
| First-person bob (walk / run) | 0 | ~0.9 / ~1.9 units peak |
| Strafe roll at walk speed | 0 | 0.2-0.4° |

Not measured: how it looks and feels (flinch strength, shake, bob). That is the user's playtest. The acceleration
defaults may be on the slow side: 90% speed takes about a quarter second.

### 8.2 The user's tuning (Arena playtest, 2026-12-16)

After several fights in the Arena against an opponent with the player's own stats (level 1, iron longsword, no
shield), the user judged these values "redelijk" and they became the defaults:

| Slider | First default | Tuned | Note |
|---|---|---|---|
| Swing starts on press | on | **off** | The user turned it off: the vanilla hold-to-power behaviour stays. |
| Attack blend-in | 30 ms | 23 ms | Now clamped to at least 12 ms (see below). |
| Wind-up / recovery speed | 130% / 115% | 137% / **158%** | Recovery much faster. |
| Hit-stop | 70 ms at 8% | **46 ms at 50%** | A softer, shorter pause. |
| Hit-stop heavy / flinch / knockback | 160% / 20-60 / 200 ms | unchanged | |
| Camera shake / FOV punch | 100% / 2.5° | 150% / 10° | |
| Head bob / step length | 100% / 75 | 100% / 106 | Slower bob cycle. |
| Strafe roll / landing dip | 1.5° / 100% | 3.8° / 146% | |
| Acceleration / deceleration | 120 / 80 ms | **20** / 80 ms | Starting is almost instant again; stopping keeps a short slide. |

**Bug found in the playtest.** A blend-in under 10 ms (the slider at 0) made `Animation::StartGroup` take its
"switch at once" path, which activates the new sequence without clearing the previous one (only the game's own
skip-blend path clears it first). The old and new attacks then mixed at half weight, and the stray sequences stayed
active after the slider went back up. The pack now clamps the attack blend to at least 12 ms.

---

## 9. Magic feel

The user asked on 2026-12-16 for the same treatment for magic, and noted that the fireball flies at a "very linear"
speed and needs more punch, perhaps with a raycast.

### 9.1 How casting works today (code)

| Step | How | Where |
|---|---|---|
| Input | The cast key (press or held) calls `CheckCast` + `MagicCaster::CastSpell`, but only when no attack and no cast is playing (`CanAttack` is false while any Cast* group plays, and follow-through blocks too). No queue, no cancel. | `PlayerCharacter.cpp:5463`, `HighProcess.cpp:1228` |
| Animation | Cast groups (CastSelf/Touch/Target and Alt) are left-arm groups with Start, Hit, End keys. They are **not speed-scaled** (only attack groups 0x11-0x1A are), and they keep the vanilla blend. | `TESAnimGroup.cpp:373`, `Animation.cpp:3100` |
| Release | At the "Hit" key `PickAnimations` calls `ReleaseCast`: magicka is paid, touch targets are found, target spells call `FireProjectile`. | `Actor.cpp:14955`, `MagicCaster.cpp:817` |
| Projectile | Speed = effect `fSpeed` × `fMagicProjectileBaseSpeed` (1000), constant, no gravity, a 1-unit collision sphere. | `MagicBallProjectile.cpp:665-782` |
| Impact | The effect starts with its hit sound, hit shader and model. Damage with duration 0 lands at once; with a duration it trickles per frame. **No flinch, stagger, knockback, hit-stop or camera reaction**, except a ragdoll explosion when the spell kills (`HAVOK_EXPLOSION` and `CheckWillKill`). | `ActiveEffect.cpp:898`, `MagicCaster.cpp:748-810` |

### 9.2 Baseline measurement (Arena, Save 9, 60 fps, passive Arena combatant)

Dev-only events added: `cast-press`, `cast-start` (group and keys), the Cast* phases, `cast-release`, `proj-launch`
(speed), `proj-hit` (kind, target, point) and `effect-start` (effect, magnitude, duration).

| Spell | Press → release | Projectile speed | Flight at ~300 / ~1200 units | Press → damage at ~1200 units | Cast blocks recast for |
|---|---|---|---|---|---|
| Flare (fire ball) | 630 ms | 1000 u/s (~14 m/s) | 120 ms / missed | (missed) | 1130 ms |
| Snowball (frost ball) | 640 ms | 1000 u/s | 250 ms / 1290 ms | **1920 ms** | 1130-1190 ms |
| Spark (shock bolt) | 630 ms | 2000 u/s | 110 ms / 560 ms | 1200 ms | 1120-1140 ms |
| Burning Touch | 490-500 ms | - | - | 500-510 ms | 1100 ms |

- The authored release point is 0.40 s into CastTarget, so **~230 ms of every target cast is dead time** before the
  hand even moves through its wind-up (as with melee, 110-150 ms there).
- A novice ball flies at ~14 m/s: at 17 m it takes 1.3 s to arrive, and the whole cast-to-damage takes ~1.9 s.
- On a hit the target gets its damage and hit shader **in the same frame, but no body reaction at all**. Both far
  Flares missed (the ball left the hand below the line of sight).

### 9.3 What modern games do

| Technique | Examples | What it does |
|---|---|---|
| **Fast or shaped projectile speed** | Skyrim mods (e.g. projectile speed overhauls), Elden Ring sorceries, Doom Eternal | Launch faster than the cruise speed and ease to it, or snap after a short charge; base speeds of 30-60 m/s are common for "fast" spells. |
| **Hitscan or hybrid** | most shooters; Dishonored, BioShock for some powers | The hit is decided by a ray at release (instant), the visual projectile follows quickly. A hybrid casts a ray up to a distance and uses a fast projectile beyond. |
| **Crosshair-true aim** | most third-person shooters | The projectile flies from the hand toward the point the crosshair ray hits, so it lands where you aim. |
| **Release punch** | Skyrim (camera kick on dual cast), Diablo IV | Hand recoil, a light flash, a small camera kick or FOV pulse at release. |
| **Impact reaction** | Elden Ring, Diablo, God of War | Flinch or stagger scaled by spell power, knockback along the projectile direction, hit-stop on the target, a camera shake if the player is close. |
| **Element identity** | Divinity, Skyrim | Fire knocks back and burns, shock jolts (short stagger jitter), frost slows. |
| **Burst instead of trickle** | most games | Front-load damage-over-time (an impact chunk plus a tail), so the hit reads. |

### 9.4 Options for this engine

| # | Option | How | Cost |
|---|---|---|---|
| G1 | **Cast timing** | Speed-scale Cast* groups with a wind-up/recovery multiplier and the short blend (as melee). | S |
| G2 | **Cast buffer** | Accept a cast press during the follow-through and fire it when the cast ends. | S |
| G3 | **Projectile speed profile** | Launch at e.g. 2.5× the spell's speed and ease down to 1.5× over ~0.15 s (sliders: launch mult, cruise mult, ease time). | S |
| G4 | **Hybrid raycast** | At release, a ray from the camera along the crosshair: if it hits an actor within N units, the projectile aims at that point (crosshair-true), and with "hitscan" mode on, the hit lands at once (or after a fixed short time) while the visual projectile flies fast to it. Player only, so NPC fireballs stay dodgeable. | M |
| G5 | **Release punch** | Camera kick + short FOV pulse + hand light flash at release. | S |
| G6 | **Impact reaction** | On a hostile hit: target hit-stop, flinch (`HitMe`) scaled by magnitude, knockback along the projectile direction (fire stronger), camera shake when the player is hit or near. | S-M |
| G7 | **Front-loaded damage** | A share of damage-over-time lands at impact. Changes balance. | S |

### 9.5 Advice

Start with **G1 + G3 + G5 + G6**: they address both complaints (slow cast, no punch) without changing rules.
**G4** is the answer to "raycast": first only crosshair-true aim (fixes the misses), with an optional hitscan mode
behind a slider, so you can judge whether instant hits feel better than a very fast projectile.

### 9.6 Decisions (user, 2026-12-16)

- **No raycast.** The projectile stays a real projectile, but its flight gets a **speed curve** instead of a constant
  speed.
- First version contains: **faster cast timing, release punch, impact on the enemy, cast buffer**.
- **A stronger (higher-level) fireball knocks the enemy over**, backwards or in whatever direction it was hit, and
  the impact acts **at the point where the spell hits**.
- Speed and impact apply to **everyone's** spells; **falling over only for NPCs** (the player never falls).

### 9.7 Prototype: magic feel pack (2026-12-16)

Built in `GameFeel.cpp` (section "Feel/Magic" in the F10 overlay; the A/B mode switch covers it too), hooked into the
cast input, the animation update, `ReleaseCast`, the touch branch of `FindTargets`, and the ball, bolt and fog
projectiles' movement and `Collide`. The body reaction lives in `GameFeelSpellReaction` (`Actor.cpp`).

| Slider | Default | What it does |
|---|---|---|
| Cast wind-up / recovery speed | 100% / 150% | Cast* groups play faster before and after the release (all casters). |
| Cast blend-in | 55 ms (min 12) | Same floor as melee, for the same reason. |
| Cast buffer | 207 ms | A cast key press while casting is blocked fires as soon as casting is free (player). |
| Release camera kick / FOV pulse | 222% / off | At release, for the player. |
| Projectile launch / cruise / ease | 430% / 180% / 352 ms | Speed = cruise + (launch - cruise) · e^(-age/ease), for all ball, bolt and fog projectiles. |
| Spell hit-stop | 60 ms (×1.5 from magnitude 20) | The target only. |
| Spell flinch | 60 at magnitude 25 | Vanilla hit blend plus a force on the body nearest the contact point, along the flight. |
| Knockdown from magnitude / force | 20 / 58 (up to ×2) | NPCs only: ragdoll knockdown pushed from just before the contact point along the flight. The player never falls. |
| (camera) | | Player hit by a spell: trauma 0.3-0.6 by magnitude; player's spell hits: 0.12. |

Defaults are the user's tuned values from the Arena playtest (2026-12-16). The measurements below used the first
defaults (wind-up 140%, launch 300%, ease 120 ms).

**Measured A/B** (one run, Arena, passive combatant):

| | Vanilla | Magic pack |
|---|---|---|
| Press → release, target / touch | 630 / 500 ms | 330-340 / 230-240 ms |
| Cast ends (recast possible) | 1130 ms | 660-670 ms |
| Ball flight over ~300 units | 230 ms | 80-100 ms |
| Fog (Snowball) over ~710 units | ~710 ms | 260 ms |
| Press → damage, Flare at ~300 units | 860 ms | 430 ms |
| Reaction on hit | none | hit-stop 60 ms, flinch 33-38 (magnitude 6-10) |
| Flash Bolt (magnitude 20) on an NPC | none | hit-stop 90 ms, flinch 53, knockdown 40 |
| Second press 0.75 s after the first | ignored | buffered, fired at the end of the first cast |

Side effect to note: fog projectiles (frost balls) lose power with flight time (`fpower = (duration - age) / duration`),
so a faster fog projectile arrives with a bit more of its damage. Not verified in game: the fog impact reaction (all
three test shots hit the wall), and how the knockdown looks.

**Straight flight fix.** The playtest showed spells curving up when aimed up and down when aimed down. The character
controller's projectile state keeps the previous frame's velocity: the vertical part always, and for fog projectiles
the horizontal part too (only the ball and bolt renew the horizontal part from the move). The speed curve changed only
the renewed part, so the aim line bent. `GameFeelKeepProjectileLine` now scales the kept velocity by the curve's change
since the previous frame. Measured line from launch to impact against the aim (pitch -25° up and 12° down, tuned
defaults): ball -25.0/12.2, bolt -24.8/12.8, fog -25.0/12.2, the same as vanilla. Flight over ~1420 units went from
1440 / 720 / 1690 ms (ball/bolt/fog) to 450 / 200 / 480 ms. Fog projectiles now follow the curve too; before the fix
they kept their launch speed for the whole flight.

## 10. Polish research: what else other games do (2026-12-16)

Before the prototype becomes a proper implementation: an online sweep for techniques that make combat, magic and
movement feel more finished, held against what the feel pack already does. Most sources are developer interviews and
press; GDC sessions were found by title only (no slides), so frame counts and percentages are not taken from them.

### 10.1 What the sources say

**Hit feel comes from several layers that land together, not one big effect.** Vermintide's lead designer puts the
impact in "effect, sound and enemy stagger animations" together; Fatshark worked deeply on hit effects during the
stagger work ([PC Gamer](https://www.pcgamer.com/with-new-enemies-new-loot-and-mod-support-warhammer-vermintide-2-is-your-next-big-co-op-game),
[PC Gamer](https://www.pcgamer.com/games/action/vermintides-developers-only-realized-they-were-wading-into-a-cursed-subgenre-after-they-started-making-a-first-person-melee-game-i-was-so-scared)).
For big enemies the camera is knocked when they hit you ([PCGamesN](https://www.pcgamesn.com/warhammer-vermintide-2/vermintide-2-enemy-guide)).

**Avowed (Obsidian) is the closest example: a first-person fantasy RPG that fixed "floaty" melee after launch
feedback.** What they changed
([PC Gamer](https://www.pcgamer.com/games/rpg/if-youve-been-worried-about-avowed-not-looking-punchy-enough-obsidians-combat-designer-has-a-hitstop-animation-superpower-that-might-reassure-you),
[PC Gamer](https://pcgamer.com/games/rpg/obsidian-went-back-and-made-avoweds-combat-more-juicy-because-we-all-collectively-winced-at-its-underwhelming-first-showcase),
[Game Developer](https://gamedeveloper.com/art/what-obsidian-entertainment-learned-making-avowed-a-first-person-fantasy-game),
[GamesRadar](https://gamesradar.com/games/rpg/it-cant-start-in-a-way-that-just-feels-crappy-avowed-devs-are-turning-to-animation-to-solve-an-rpg-challenge-of-offering-a-sense-of-progression-without-sacrificing-a-strong-start)):
- Frame-by-frame cuts of the delay between swing and hit (what our wind-up speed does).
- Hit-stop tuned per weapon, and it is not only a pause: on a hit that does not go through, a different animation shows
  the weapon **bouncing off** instead of swinging through.
- Against a foe that is too strong, a hit should feel like "striking an immobile post"; the power difference also
  shows in how the HUD reacts.
- Camera shake in first person was too disorienting, so **the HUD shakes instead**; the world camera shake and camera
  sway are player options.
- The hit pauses gave the VFX team room for impact visuals; blood impacts, VFX and audio were reworked.

**God of War (2018).** On a hit the target pops to its hit pose and Kratos and the target hold that first frame for a
short time; hit-stop on every attack conveys weight (DMC5 keeps it for heavy attacks only). Screen shake and rumble
build up before big moments ([PlayStation Blog](https://blog.playstation.com/?p=370399),
[PlayStation Blog](https://blog.playstation.com/2018/08/16/fighting-a-god-behind-the-scenes-of-god-of-wars-first-boss-battle/)).
The combat designer's rumble post argues good rumble matches the timing and strength of the hit's visuals and audio
([GCORES translation](https://www.gcores.com/articles/160053)). GDC 2019: "Evolving Combat in God of War for a New
Perspective" ([GDC Vault](https://gdcvault.com/play/1026423/Evolving-Combat-in-God-of)).

**Precision (Skyrim mod)** is the nearest engine-modding example: hits from the weapon's real collision instead of a
check on one animation frame, procedural hit reactions that wait until the hit-stop ends, **weapon trails**
interpolated between frames, **recoil when the weapon hits certain materials**, and a smooth sine-wave camera shake
instead of an abrupt one, all with MCM sliders ([Nexus](https://www.nexusmods.com/skyrimspecialedition/mods/72347/)).

**Hit reactions.** Pick the reaction from the attack's direction; when a slow enemy animation cannot be cancelled,
add an additive body shake so the hit still shows; a partial ragdoll follows the animation but answers external
forces; light hits flinch over the current animation, heavier hits escalate
([Game Developer](https://gamedeveloper.com/programming/the-role-of-animations-in-hit-effects),
[Unreal forum](https://forums.unrealengine.com/t/kettunen-easy-procedural-hit-reactions/2741781)).
Dying Light 2 makes consecutive hits enhance the reaction, and The Beast lets the angle and path of the strike decide
the reaction ([DSOGaming](https://www.dsogaming.com/patches/dying-light-2-gut-feeling-update-released-and-fully-detailed/),
[Dying Light](https://dyinglightgame.com/news/behind-the-beast-parkour-and-combat)).
Deathloop's kick: physics-driven animation plus linear velocity for strength and **angular velocity so the body
spins** ([PlayStation Blog](https://blog.playstation.com/?p=355211)); Dark Messiah's kick into ragdolls is the
classic reference ([PC Gamer](https://pcgamer.com/kicking-guards-in-dark-messiah-of-might-and-magic)).

**Audio.** A whoosh before contact sells speed; a fist on flesh alone sounds weak, so designers stack two to four
impact layers (sharp contact, body, low end); metal reads bright and ringing, so the material changes the sound; avoid
one sound at one volume; impacts can land a frame or two before the visual peak
([Pixflow](https://pixflow.net/blog/punch-impact-sound-effects-for-fight-scenes/),
[Wayline](https://www.wayline.io/blog/making-combat-feel-impactful),
[eXputer](https://exputer.com/features/what-makes-combat-hits-feel-heavy-action-games/)).

**Magic.** Ghostwire: Tokyo frames its hand casting as "karate meets magic": casting with martial-arts force so the
caster does not look frail, with strong hand animation ([PlayStation Blog](https://blog.playstation.com/2022/04/07/hand-to-hand-combat-crafting-ghostwire-tokyos-signature-ethereal-weaving/)).
BioShock's hands react to the power in use ([PC Gamer](https://www.pcgamer.com/the-best-hand-animations-in-first-person-games)).
League of Legends' VFX guide: clarity first, and intensity (size, saturation) scales with how important the spell is
([Riot VFX style guide](https://nexus.leagueoflegends.com/wp-content/uploads/2017/10/VFX_Styleguide_final_public_hidpjqwx7lqyx0pjj3ss.pdf)).
Impact effects belong at the actual contact point and should match the surface
([Juice guides](https://gdquest.com/library/juicy_attack)).

**First-person movement and viewmodel.** Layered procedural modifiers (aim, sway, recoil) on top of the animation
([Kinemation](https://kinemation.gitbook.io/fps-animation-framework/fundamentals/animation-layers/sway-layer));
**look inertia**: the viewmodel lags and settles when you turn, plus sway from strafing
([Fallout 4 mod](https://www.nexusmods.com/fallout4/mods/105089)); a landing bump scaled by landing speed
([CryEngine](https://cryengine.com/docs/static/engines/cryengine-3/categories/1114113/pages/1605638)); spring models
as in Overwatch ([guide](https://sreitich.github.io/fpp-animation)). Mirror's Edge: a slight left-right camera move
with each step; Titanfall tilts the view before a wall run so the player can anticipate it
([Game Developer](https://gamedeveloper.com/design/designing-for-immersion-recreating-physical-experiences-in-games),
[Game Developer](https://www.gamedeveloper.com/design/designer-interview-getting-i-titanfall-i-s-controls-just-right)).

**Oblivion's own mods.** Deadly Reflex added breathing motion, head bob and bow sway, but players found its camera too
flashy; it is a warning against overdoing it
([Nexus forum](https://forums.nexusmods.com/topic/390128-deadly-reflex-without-the-flashiness)).

General references: "Juice it or lose it" (Jonasson and Purho) and "Game feel" on
[Wikipedia](https://www.wikipedia.org/wiki/Game_feel); a survey of juice research on
[arXiv](https://arxiv.org/pdf/2011.09201).

### 10.2 What we already have

Hit-stop on attacker and target, wind-up and recovery speed, flinch (partial ragdoll), short knockback, trauma
shake, FOV punch, head bob, strafe roll, landing dip, acceleration smoothing; for magic faster casts, a cast buffer,
a release kick, a launch speed curve, hit-stop and flinch at the contact point, and knockdown for strong spells.

### 10.3 Candidates still missing

| # | Idea | Seen in | Effort here | Risk |
|---|---|---|---|---|
| P1 | **Weapon bounce / recoil**: a blocked hit or a hit on armour/a much stronger foe plays the swing back for a moment instead of a clean pause | Avowed, Precision | Middle (animation time reversal in the swing group) | Low |
| P2 | **Directional hit reaction**: flinch push and knockback along the swing direction (left/right/overhead), stronger hits escalate | God of War, Dying Light, hit-reaction articles | Low to middle (direction from attack group, DoHit force) | Low |
| P3 | **Kill impulse**: a killing blow or spell sends the ragdoll along the hit with a spin (linear + angular velocity) | Deathloop, Dark Messiah | Low (impulse on the death ragdoll) | Low |
| P4 | **Impact effects at the contact point**: blood/sparks by material (flesh, metal armour, shield), scaled by damage | Avowed, Precision, juice guides | Middle (Oblivion has impact data sets; check where they spawn) | Low |
| P5 | **Audio layers**: swing whoosh at wind-up, layered and pitch-varied impact per material, spell hits louder with magnitude | Vermintide, audio articles | Middle (sound selection; existing sound files) | Low |
| P6 | **Weapon trails** for swings | Precision | High (new mesh, interpolation) | Middle |
| P7 | **HUD shake instead of camera shake in first person** (option), and a sine-smooth shake | Avowed, Precision | Low | Low |
| P8 | **Viewmodel sway and look inertia**: hands/weapon lag on turns and strafes, spring back; land bump on the hands | Fallout 4 mod, Overwatch, CryEngine | Middle (first-person arm node offset) | Middle (can feel floaty) |
| P9 | **Cast hand charge**: hand glow and light grow during wind-up, a hand recoil spring at release | Ghostwire, BioShock | Middle | Low |
| P10 | **Element-specific reactions**: frost slows the target's animation briefly, shock jitters, fire recoils; player screen tint at the edge when hit | Elemental games, Oblivion Reloaded's blood lens | Middle | Middle (balance: frost slow is a gameplay change) |
| P11 | **Spell impact flash**: a short light at the contact point and impact particles scaled by magnitude | LoL VFX guide | Low to middle | Low |
| P12 | **Power-difference feel**: hits on a much stronger foe feel like an immobile post (shorter flinch, bounce); hits on weak foes go through | Avowed | Low (scale by level/armour difference) | Low |
| P13 | **Player options**: camera shake strength, head bob, sway in the normal settings (not only F10) | Avowed | Low | None |
| P14 | **Footstep-synced bob**: bob phase tied to the actual footstep sounds | Mirror's Edge | Middle | Low |

Already ruled out by earlier decisions: poise/stagger meters and parry (section 5), raycast spells (section 9.6).
Rumble is left out: no controller focus on macOS.

### 10.4 Advice

Biggest gain per effort, in order: **P1 + P12** (the bounce makes blocked and armoured hits read, the biggest gap left
in melee), **P2 + P3** (direction and kills), **P5 + P4** (audio and contact effects; Vermintide credits most of its
impact to these), then **P11/P9** for magic. **P7 and P13** are cheap and needed anyway for the proper implementation.
P8 is worth a prototype behind a slider because it can easily feel floaty (the Deadly Reflex warning). P6 and P10 are
the largest and can wait.

## 11. Player groups and strength (add-player-options, 2026-12-17)

The pack is split into six groups the player switches on the Game Feel page (Options > Game Feel). Every group but
Weapon Sweep has a Strength from 0% to 150% in steps of 10%. The F10 values stay the tuned values; the strength
scales how far the game moves from vanilla toward them.

| Group | Switch | Strength | What it covers |
|---|---|---|---|
| Melee Feel | `GameFeel:iGFMelee` | `GameFeel:iGFMeleeStrength` | wind-up and recovery speed, attack blend-in, swing on press, hit-stop (and its heavy share and speed), flinch, knockback time |
| Hit Reactions | `GameFeel:iGFHREnabled` | `GameFeel:iGFHRStrength` | the procedural turns of a struck body (HitReaction.cpp); the strength scales the blow |
| Weapon Sweep | `GameFeel:iGFSweep` | none | blade-path hit detection; off is the vanilla cone at the Hit key |
| Magic Feel | `GameFeel:iGFMagic` | `GameFeel:iGFMagicStrength` | cast speeds and blend-in, cast buffer, projectile launch and cruise, spell hit-stop, flinch and knockdown |
| Movement Feel | `GameFeel:iGFMovement` | `GameFeel:iGFMovementStrength` | head bob, strafe roll, landing dip, acceleration and deceleration |
| Camera Punch | `GameFeel:iGFCamera` | `GameFeel:iGFCameraStrength` | camera shake, FOV punch, the cast kick and FOV pulse |

`GameFeel:iGFEnabled` stays the whole pack's switch (the F10 A/B); Original Oblivion turns it and every group off.

**Scaling.** For a group with strength s (0 when the pack or the group is off, else Strength / 100) and a tuned value
v whose vanilla value is b, the game uses `b + (v - b) * s` (GameFeel.cpp `Toward`; at s = 1 exactly v):
- a speed factor or percentage: b = 1 (100%), so a wind-up of 137% at 50% gives 118.5%;
- a duration or amount the original does not have (hit-stop, cast buffer, bob, roll, dip, shake, acceleration): b = 0,
  so `v * s`; 46 ms hit-stop at 50% gives 23 ms;
- a value whose vanilla is a game setting: that setting as b (the attack blend `fAnimationDefaultBlend`, the
  knockback time `fKnockbackTime`, the game's flinch force).

A group that is off takes its vanilla path where it has one (the sweep's cone, the vanilla hit blend). Hits still
shake the camera with Melee Feel off when Camera Punch is on: the trauma belongs to Camera Punch.

**Measured** (Arena, restrained Blue Team Combatant, the Save 9 player's own sword at speed 1.2, 60 fps, clicks;
toolchain/tools/checks/arena_swing.py): press to Hit 283-300 ms at 100% (main before the change: 300 ms), 400-417 ms
with the pack off, 399-417 ms with Melee Feel off and Camera Punch on (hit-stop 0, the camera still shook on 4 of 4
hits), 333 ms at Melee Feel 50% with hit-stop 23 ms and wind-up 1.185.
