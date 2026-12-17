// Game feel (docs/combat-feel-research.md): the presentation layer of melee and movement. Every value is an INI setting
// in [GameFeel] and a live slider in the overlay's "Feel" tab; iGFEnabled=0 turns the whole pack off for an A/B
// comparison with vanilla. Nothing here changes damage, armor or block rules.
//
// Combat: a swing starts on press (holding turns it into a power attack), a short attack blend-in, separate wind-up
// and recovery speeds, local hit-stop on attacker and victim, a hit flinch, a short knockback, camera shake and an
// FOV punch. Movement: first-person head bob, strafe roll, a landing dip, and acceleration/deceleration.
#ifndef GAMEFEEL_H
#define GAMEFEEL_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"

class Actor;
class TESObjectREFR;

namespace GameFeel
{
// The overlay rows; once, from the overlay's registration.
void RegisterOverlay();
// True while the pack is on (the A/B switch).
bool IsOn();
// The Hit Reactions group's strength as a factor (0 to 1.5); HitReaction scales its turns by it.
float HitReactionStrength();

// ---- combat ----
// The swing is not frozen at its start while the attack button is held.
bool AttackOnPress();
// The blend-in of a right-arm attack group (aiGroup: ANIM_GROUP_ENUM); otherwise afDefault.
float AttackBlend(int aiGroup, float afDefault);
// Extra speed factor for an attack group in phase aiAction (0 wind-up, 1+ after the Hit key).
float AttackPhaseMult(int aiGroup, int aiAction);
// An actor's animation time factor: below 1 during its hit-stop.
float AnimTimeScale(const TESObjectREFR* apRef);
// A melee hit landed (after damage): hit-stop for both, camera trauma and FOV punch when the player is involved.
void OnMeleeHit(Actor* apAttacker, Actor* apTarget, bool abPower, bool abBlocked, bool abKilled, bool abTwoHanded);
// The flinch force of a hit with afDamage (0-100) when the pack sets one; returns false to keep the game's value.
bool FlinchForce(float afDamage, float& arForce);
// The weapon bounced off a wall or a shield: a short stop on the attacker and a jolt for the player.
void OnWeaponBounce(Actor* apAttacker);
// The knockback time in seconds (the game's fKnockbackTime unless the pack shortens it).
float KnockbackTime(float afGameTime);

// ---- magic ----
// Extra speed factor for a cast group (CastSelf..CastTargetAlt) in phase aiAction (0 wind-up, 1+ after release).
float CastPhaseMult(int aiGroup, int aiAction);
// Cast buffer: a cast key press while casting is blocked is kept for a short time and fires once casting is free.
void NoteCastPress();
bool TakeCastBuffer();
void ClearCastBuffer();
// A spell was released (cost paid): camera kick and FOV pulse for the player.
void OnCastRelease(TESObjectREFR* apCaster);
// Speed factor of a spell projectile at afAge seconds: a hard launch that eases to a cruise speed.
float ProjectileSpeedMult(float afAge);
// The change of that factor since the projectile's previous frame (1 on its first frame). The character controller
// keeps a projectile's velocity from frame to frame (the vertical part always), so the kept velocity has to follow
// the same factor or the flight bends up or down.
float ProjectileSpeedRatio(const void* apProjectile, float afAge);
// A hostile spell hit an actor at arContact, travelling along arDir (unit), with afMagnitude: hit-stop, flinch at
// the contact point, a knockdown along arDir for strong spells on NPCs, camera shake for the player.
void OnSpellHit(TESObjectREFR* apCaster, Actor* apTarget, const NiPoint3& arContact, const NiPoint3& arDir, float afMagnitude);

// ---- movement ----
// The player's frame displacement (x right, y forward, z up, local) with acceleration and deceleration applied;
// afFallTime is the character controller's fall time (0 on the ground), which also detects landings.
void SmoothPlayerVelocity(NiPoint3& arDelta, float afFrameTime, float afFallTime, bool abSwimming);
// After the camera's position and rotation are known: shake, FOV punch, head bob, strafe roll and landing dip.
void ApplyCamera(bool ab3rdPerson, NiPoint3& arPos, NiMatrix3& arRot, float afBaseFov);
}

// Defined in MagicBallProjectile.cpp (it needs the Havok proxy): scales a projectile's kept velocity with
// ProjectileSpeedRatio, so it flies straight along its aim.
class bhkCharacterController;
void GameFeelKeepProjectileLine(bhkCharacterController* apController, const void* apProjectile, float afAge);
// Defined in Actor.cpp (it needs the actor's Havok internals): a flinch at the body nearest arContact with
// afFlinch, and when afKnock > 0 a ragdoll knockdown pushed along arDir from the contact point.
void GameFeelSpellReaction(Actor* apTarget, const NiPoint3& arContact, const NiPoint3& arDir, float afFlinch, float afKnock);

#endif
