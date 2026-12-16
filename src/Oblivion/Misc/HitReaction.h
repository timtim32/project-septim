// Procedural hit reactions (game feel).
//
// Oblivion's living actors carry one Havok body per bone, blended between the animation and physics by two gains
// per body (bhkBlendCollisionObject: 1 = follows the animation, below 1 = physical). Vanilla drops every upper-body
// gain at once along a fixed table on a hit (bhkBlendController::DoHit) and pushes the nearest body. This module
// instead makes only the struck body and its neighbours go physical, as deep and as long as the blow is strong, and
// pushes them along the blow from the contact point.
#ifndef OBLIVION_HITREACTION_H
#define OBLIVION_HITREACTION_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

class Actor;

namespace HitReaction
{
// Registers the "Feel/Hit reactions" overlay section.
void RegisterOverlay();
// True when the procedural reactions replace the vanilla hit blend.
bool Enabled();
// A blow on apTarget at arContact (world), travelling along arDir (world, any length), with afStrength 0..2
// (1 = a solid hit). abHeavy adds the pelvis (a stagger). Returns false when nothing could react (no 3D, no
// bodies, first-person player, knocked out).
bool Apply(Actor* apTarget, const NiPoint3& arContact, const NiPoint3& arDir, float afStrength, bool abHeavy);
// Strength of a melee blow from its damage, power attack and block (0..2).
float MeleeStrength(float afDamage, bool abPower, float afBlocked);
// Starts tracing apBone of apTarget (also for the vanilla reaction, to compare).
void StartTrace(Actor* apTarget, class NiAVObject* apBone);
// The weapon sweep's contact for the hit it is about to deal; HitMe uses it instead of the weapon position.
void SetContact(Actor* apTarget, const NiPoint3& arPoint, const NiPoint3& arDir, const char* apBone = 0);
void ClearContact();
// Whether the sweep's current contact on apTarget comes from a power attack.
void SetContactPower(bool abPower);
bool ContactPower(Actor* apTarget);
bool GetContact(Actor* apTarget, NiPoint3& arPoint, NiPoint3& arDir);
// Once per frame after all animation updates and before drawing: the additive bone turns.
void ApplySprings(float afDelta);
// Once per frame: traces the last reaction's bodies (devtools events) while they settle.
void Tick();
}

#endif
