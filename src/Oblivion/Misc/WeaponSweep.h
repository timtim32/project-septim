// Weapon sweep hit detection (game feel).
//
// Vanilla melee picks its target once, at the attack's Hit key, from a cone in front of the attacker
// (CombatController::GetFacingTarget). With the sweep on, the blade is traced every frame around the Hit key, from
// last frame's pose to this one in small steps, against capsules around the bones of nearby actors. A contact calls
// the attack's damage (Actor::AttackHandling) on that actor at once, and hands the contact point and the blade's
// direction to the hit reaction. A swing that touches no one misses.
#ifndef OBLIVION_WEAPONSWEEP_H
#define OBLIVION_WEAPONSWEEP_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

class Actor;
class Animation;
class TESObjectREFR;

namespace WeaponSweep
{
// True when the sweep decides melee hits (pack on and the sweep switch on).
bool Enabled();
// Called by the animation update of an actor's own (third-person) animation while a melee attack group plays on the
// right arm: afFromHit is the sequence time minus the group's Hit key time (negative before the hit).
void NoteSwing(TESObjectREFR* apOwner, Animation* apAnim, float afFromHit, bool abPower);
// Called where the Hit key would run the vanilla hit. Returns true when the sweep owns this swing (skip vanilla).
bool TakeHitKey(Actor* apAttacker, bool abPower);
// True while AttackHandling runs for the sweep's miss: no cone fallback.
bool NoFacingTarget();
// True when a blocked melee blow always recoils the attacker (vanilla: only when the block is not held).
bool BounceOffBlocks();
// A projectile or touch spell that struck apTarget at arPoint flying along arDir: moves arPoint onto the body part its line
// passes through (or nearest to) and returns that bone's name, or 0 when the actor has no body parts to test.
const char* RefineContact(Actor* apTarget, NiPoint3& arPoint, const NiPoint3& arDir);
// Once per frame, after all animation updates and before drawing.
void Tick(float afDelta);
// Registers the "Feel/Weapon sweep" overlay section.
void RegisterOverlay();
}

#endif
