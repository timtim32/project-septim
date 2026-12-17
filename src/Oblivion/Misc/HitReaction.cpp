// Procedural hit reactions: see HitReaction.h.
#include "Oblivion/Misc/HitReaction.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSShared/BSUtilities.h"
#include "DevTools/DevTools.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/GameFeel.h"
#include "RHI/DebugOverlay.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XINISetting.h"
#include <math.h>

extern PlayerCharacter* pPlayer;

namespace
{
// Defaults: a starting point after the weapon sweep (2026-12-17); the pelvis never turns, legs react within the leg.
SettingT<INISettingCollection> iGFHREnabled("iGFHREnabled:GameFeel", 1);          // 0 = vanilla hit blend
SettingT<INISettingCollection> iGFHRReach("iGFHRReach:GameFeel", 2);              // bodies away from the struck one
SettingT<INISettingCollection> iGFHRFalloff("iGFHRFalloff:GameFeel", 55);         // % per body further away
SettingT<INISettingCollection> iGFHRMinGain("iGFHRMinGain:GameFeel", 30);         // % follow at full strength
SettingT<INISettingCollection> iGFHRVelGain("iGFHRVelGain:GameFeel", 80);         // % velocity follow at full strength
SettingT<INISettingCollection> iGFHRDipMs("iGFHRDipMs:GameFeel", 50);             // to the dip
SettingT<INISettingCollection> iGFHRHoldMs("iGFHRHoldMs:GameFeel", 120);          // at the dip, at full strength
SettingT<INISettingCollection> iGFHRRecoverMs("iGFHRRecoverMs:GameFeel", 450);    // back to the animation
SettingT<INISettingCollection> iGFHRImpulse("iGFHRImpulse:GameFeel", 200);        // push at full strength
SettingT<INISettingCollection> iGFHRFullDamage("iGFHRFullDamage:GameFeel", 25);   // melee damage for strength 1
SettingT<INISettingCollection> iGFHRPelvis("iGFHRPelvis:GameFeel", 0);           // % pelvis share on heavy blows
SettingT<INISettingCollection> iGFHRTurn("iGFHRTurn:GameFeel", 32);               // degrees a full blow turns the struck bone
SettingT<INISettingCollection> iGFHRChain("iGFHRChain:GameFeel", 3);              // bones up the chain that follow
SettingT<INISettingCollection> iGFHRChainShare("iGFHRChainShare:GameFeel", 55);   // % of the turn passed to each parent
SettingT<INISettingCollection> iGFHRRiseMs("iGFHRRiseMs:GameFeel", 50);           // time to the full turn
SettingT<INISettingCollection> iGFHRSettleMs("iGFHRSettleMs:GameFeel", 220);      // decay time constant after it
SettingT<INISettingCollection> iGFHRWobble("iGFHRWobble:GameFeel", 10);           // tenths of Hz of the spring-back wobble
SettingT<INISettingCollection> iGFHRPhysics("iGFHRPhysics:GameFeel", 1);          // also the Havok gain dip and push
SettingT<INISettingCollection> iGFHRLegScale("iGFHRLegScale:GameFeel", 60);       // % of the turn on a leg (feet stay down)
SettingT<INISettingCollection> iGFHRMaxTurn("iGFHRMaxTurn:GameFeel", 60);         // most degrees a blow turns the struck bone, chain included
SettingT<INISettingCollection> iGFHRLegMax("iGFHRLegMax:GameFeel", 18);           // the same on a leg

inline float Clamp(float f, float lo, float hi) { return f < lo ? lo : f > hi ? hi : f; }

bool NameIs(NiAVObject* p, const char* apName) { return p && p->m_pcName && strcmp(p->m_pcName, apName) == 0; }
// The pelvis carries both legs: turning or loosening it lifts the feet off the ground.
bool IsPelvis(NiAVObject* p) { return NameIs(p, "Bip01 Pelvis") || NameIs(p, "Bip01"); }
bool IsLeg(NiAVObject* p)
{
    return p && p->m_pcName && (strstr(p->m_pcName, "Thigh") || strstr(p->m_pcName, "Calf") || strstr(p->m_pcName, "Foot") || strstr(p->m_pcName, "Toe"));
}

bool HasBlendBody(NiAVObject* apObject)
{
    return apObject && bhkBlendCollisionObject::GetbhkBlendCollisionObject(apObject) && apObject->GetController(&bhkBlendController::ms_RTTI);
}

struct Reacting
{
    NiAVObject* pObject;
    float fWeight;
};

// Bodies around apHit in the bone tree, as hops over bones that carry a body: up the parents and down the children,
// within aiReach hops. Bones without a body (clavicles, twist bones) are passed through without a hop.
void Collect(NiAVObject* apHit, int aiReach, float afFalloff, Reacting* apOut, int& arCount, int aiMax)
{
    auto add = [&](NiAVObject* p, float w) {
        for (int i = 0; i < arCount; ++i)
            if (apOut[i].pObject == p)
            {
                if (w > apOut[i].fWeight)
                    apOut[i].fWeight = w;
                return;
            }
        if (arCount < aiMax)
            apOut[arCount++] = {p, w};
    };
    add(apHit, 1.0f);
    // Up.
    int ihops = 0;
    float fw = 1.0f;
    for (NiAVObject* p = apHit->GetParent(); p && ihops < aiReach && !IsPelvis(p); p = p->GetParent())
        if (HasBlendBody(p))
        {
            ++ihops, fw *= afFalloff;
            add(p, fw);
        }
    // Down.
    struct Walk
    {
        static void Down(NiAVObject* apNode, int aiHops, float afW, int aiReach, float afFalloff, decltype(add)& arAdd)
        {
            NiNode* pnode = apNode->IsNode();
            if (!pnode)
                return;
            for (UInt32 i = 0; i < pnode->GetArrayCount(); ++i)
            {
                NiAVObject* pchild = pnode->GetAt(i);
                if (!pchild || (IsLeg(pchild) && !IsLeg(apNode) && !IsPelvis(apNode)))
                    continue;   // a blow on the body leaves the legs standing
                if (HasBlendBody(pchild))
                {
                    if (aiHops + 1 > aiReach)
                        continue;
                    arAdd(pchild, afW * afFalloff);
                    Down(pchild, aiHops + 1, afW * afFalloff, aiReach, afFalloff, arAdd);
                }
                else
                    Down(pchild, aiHops, afW, aiReach, afFalloff, arAdd);
            }
        }
    };
    Walk::Down(apHit, 0, 1.0f, aiReach, afFalloff, add);
}

// Trace of the last reaction: the struck body's distance from its bone (physics against animation).
struct Trace
{
    NiPointer<NiAVObject> spBody;
    NiPointer<NiAVObject> spRoot;
    NiMatrix3 kRot0;           // the bone's rotation relative to the actor's root at the hit
    UInt32 uTarget = 0;
    float fPeakAngle = 0.0f;
    float fAge = -1.0f;
    float fPeak = 0.0f;
    float afFoot0[2] = {};     // feet heights above the actor's root at the hit
    float fFootLift = 0.0f;    // the most a foot rose since
};
// Allocated once and never freed: holding NiPointers in a static would release scene objects at exit, after the renderer is gone (crash).
Trace& s_kTrace = *new Trace;

float BodyOffset(NiAVObject* apObject)
{
    bhkCollisionObject* pcol = apObject ? bhkCollisionObject::GetbhkCollisionObject(apObject) : 0;
    bhkRigidBody* prb = pcol ? (bhkRigidBody*)(bhkWorldObject*)pcol->GetWorldObject() : 0;
    if (!prb)
        return 0.0f;
    hkVector4 kpos;
    prb->GetPosition(kpos);
    NiPoint3 kbody(kpos(0) / 0.1428767293691635f, kpos(1) / 0.1428767293691635f, kpos(2) / 0.1428767293691635f);
    return (kbody - apObject->GetWorldTransform().m_Translate).Length();
}
}

namespace
{
// Additive turns on bones, applied after every animation update and before the frame is drawn.
struct Spring
{
    NiPointer<NiAVObject> spBone;
    NiPoint3 kAxis;           // world axis of the turn, at the hit
    float fAmp = 0.0f;        // radians
    float fAge = 0.0f;
    UInt32 uDepth = 0;        // bones from the actor's root, for parent-first order
    bool bApplied = false;
    NiMatrix3 kBase;          // the bone's local rotation before our turn
    NiMatrix3 kWritten;       // what we wrote, to spot a frame the animation did not overwrite
};
// Allocated once and never freed: holding NiPointers in a static would release scene objects at exit, after the renderer is gone (crash).
Spring (&s_akSprings)[48] = *new Spring[1][48];

UInt32 Depth(NiAVObject* p)
{
    UInt32 d = 0;
    for (; p; p = p->GetParent())
        ++d;
    return d;
}

float Envelope(float t)
{
    float frise = iGFHRRiseMs.uValue.i / 1000.0f, ftau = (iGFHRSettleMs.uValue.i > 0 ? iGFHRSettleMs.uValue.i : 1) / 1000.0f;
    if (t < frise)
    {
        float u = t / frise;
        return 1.0f - (1.0f - u) * (1.0f - u);   // ease out
    }
    float td = t - frise;
    return expf(-td / ftau) * cosf(6.2831853f * iGFHRWobble.uValue.i * 0.1f * td);
}

void AddSpring(NiAVObject* apBone, const NiPoint3& arAxis, float afAmp)
{
    Spring* pfree = 0;
    for (Spring& r : s_akSprings)
        if (r.spBone == apBone)
        {
            // A new blow on a turning bone: restart from the larger of what is left and the new turn.
            float fleft = r.fAmp * Envelope(r.fAge);
            r.kAxis = arAxis, r.fAmp = afAmp > fabsf(fleft) ? afAmp : fabsf(fleft), r.fAge = 0.0f;
            return;
        }
        else if (!pfree && !r.spBone)
            pfree = &r;
    if (!pfree)
        return;
    pfree->spBone = apBone, pfree->kAxis = arAxis, pfree->fAmp = afAmp, pfree->fAge = 0.0f;
    pfree->uDepth = Depth(apBone), pfree->bApplied = false;
}

bool Turn(Actor* apTarget, NiAVObject* apHit, const NiPoint3& arContact, const NiPoint3& arDir, float afStrength)
{
    if (iGFHRTurn.uValue.i <= 0 || !apHit)
        return false;
    NiPoint3 klever = arContact - apHit->GetWorldTransform().m_Translate;
    NiPoint3 kaxis = klever.UnitCross(arDir);
    if (kaxis.Length() < 0.5f)
        kaxis = NiPoint3::UNIT_Z.UnitCross(arDir);
    if (kaxis.Length() < 0.5f)
        return false;
    NiAVObject* proot = apTarget->Get3D();
    // A blow on the pelvis turns the lowest spine bone instead.
    if (IsPelvis(apHit))
        apHit = proot ? BSUtilities::GetObjectByName(proot, "Bip01 Spine") : 0;
    if (!apHit)
        return false;
    bool bleg = IsLeg(apHit);
    float famp = iGFHRTurn.uValue.i * 0.017453293f * afStrength * (bleg ? iGFHRLegScale.uValue.i / 100.0f : 1.0f);
    float fshare = iGFHRChainShare.uValue.i / 100.0f;
    int ichain = bleg && iGFHRChain.uValue.i > 1 ? 1 : iGFHRChain.uValue.i;   // a leg: the struck bone and the one above
    // Heavy blows: a ceiling on the whole chain's turn (the struck bone's own plus every parent's).
    float fchain = 0.0f, fpart = 1.0f;
    for (int i = 0; i <= ichain; ++i, fpart *= fshare)
        fchain += fpart;
    float fmax = (bleg ? iGFHRLegMax.uValue.i : iGFHRMaxTurn.uValue.i) * 0.017453293f;
    if (famp * fchain > fmax)
        famp = fmax / fchain;
    NiAVObject* pbone = apHit;
    for (int i = 0; pbone && pbone != proot && !IsPelvis(pbone) && i <= ichain; ++i, famp *= fshare)
    {
        AddSpring(pbone, kaxis, famp);
        // Up to the next named biped bone (skips helper nodes).
        do
            pbone = pbone->GetParent();
        while (pbone && pbone != proot && !(pbone->m_pcName && strncmp(pbone->m_pcName, "Bip01", 5) == 0));
        if (pbone && pbone->m_pcName && strcmp(pbone->m_pcName, "Bip01") == 0)
            break;   // never turn the whole skeleton
    }
    return true;
}
}

namespace HitReaction
{
namespace
{
Actor* s_pContactTarget = 0;
NiPoint3 s_kContactPoint, s_kContactDir;
const char* s_pContactBone = 0;
bool s_bContactPower = false;
}
void SetContactPower(bool abPower) { s_bContactPower = abPower; }
bool ContactPower(Actor* apTarget) { return apTarget && apTarget == s_pContactTarget && s_bContactPower; }
void SetContact(Actor* apTarget, const NiPoint3& arPoint, const NiPoint3& arDir, const char* apBone)
{
    s_pContactTarget = apTarget, s_kContactPoint = arPoint, s_kContactDir = arDir, s_pContactBone = apBone;
}
void ClearContact() { s_pContactTarget = 0, s_bContactPower = false; }
bool GetContact(Actor* apTarget, NiPoint3& arPoint, NiPoint3& arDir)
{
    if (!apTarget || apTarget != s_pContactTarget)
        return false;
    arPoint = s_kContactPoint, arDir = s_kContactDir;
    return true;
}
void StartTrace(Actor* apTarget, NiAVObject* apBone);
bool Enabled() { return iGFHREnabled.uValue.i != 0 && GameFeel::HitReactionStrength() > 0.0f; }

void RegisterOverlay()
{
    static const char kSec[] = "Feel/Hit reactions";
    static const char* const kapOnOff[] = {"Vanilla", "Procedural"};
    overlay::AddChoice(kSec, "Hit reactions", &iGFHREnabled.uValue.i, kapOnOff, 2);
    overlay::AddInt(kSec, "Turn at a full blow (deg)", &iGFHRTurn.uValue.i, 0, 90);
    overlay::AddInt(kSec, "Bones up the chain", &iGFHRChain.uValue.i, 0, 5);
    overlay::AddInt(kSec, "Leg share", &iGFHRLegScale.uValue.i, 0, 100, "%d%%");
    overlay::AddInt(kSec, "Most total turn (deg)", &iGFHRMaxTurn.uValue.i, 5, 120);
    overlay::AddInt(kSec, "Most total turn on a leg (deg)", &iGFHRLegMax.uValue.i, 0, 60);
    overlay::AddInt(kSec, "Share per parent", &iGFHRChainShare.uValue.i, 0, 100, "%d%%");
    overlay::AddInt(kSec, "Rise (ms)", &iGFHRRiseMs.uValue.i, 10, 300);
    overlay::AddInt(kSec, "Settle (ms)", &iGFHRSettleMs.uValue.i, 20, 1000);
    overlay::AddInt(kSec, "Wobble (0.1 Hz)", &iGFHRWobble.uValue.i, 0, 60);
    overlay::AddInt(kSec, "Havok push too (0/1)", &iGFHRPhysics.uValue.i, 0, 1);
    overlay::AddInt(kSec, "Reach (bodies, Havok)", &iGFHRReach.uValue.i, 0, 4);
    overlay::AddInt(kSec, "Falloff per body", &iGFHRFalloff.uValue.i, 0, 100, "%d%%");
    overlay::AddInt(kSec, "Follow at full blow", &iGFHRMinGain.uValue.i, 0, 100, "%d%%");
    overlay::AddInt(kSec, "Velocity follow", &iGFHRVelGain.uValue.i, 0, 100, "%d%%");
    overlay::AddInt(kSec, "Dip (ms)", &iGFHRDipMs.uValue.i, 10, 300);
    overlay::AddInt(kSec, "Hold (ms)", &iGFHRHoldMs.uValue.i, 0, 600);
    overlay::AddInt(kSec, "Recover (ms)", &iGFHRRecoverMs.uValue.i, 50, 1500);
    overlay::AddInt(kSec, "Impulse", &iGFHRImpulse.uValue.i, 0, 400);
    overlay::AddInt(kSec, "Damage for a full blow", &iGFHRFullDamage.uValue.i, 1, 100);
    overlay::AddInt(kSec, "Pelvis on heavy blows", &iGFHRPelvis.uValue.i, 0, 100, "%d%%");
}

float MeleeStrength(float afDamage, bool abPower, float afBlocked)
{
    float fs = afDamage / (float)(iGFHRFullDamage.uValue.i > 0 ? iGFHRFullDamage.uValue.i : 1);
    fs = 0.6f + 0.6f * Clamp(fs, 0.0f, 1.5f);   // even a scratch shows clearly
    if (abPower)
        fs *= 1.4f;
    if (afBlocked > 0.0f)
        fs *= 1.0f - Clamp(afBlocked / 100.0f, 0.0f, 1.0f) * 0.7f;
    return Clamp(fs, 0.0f, 2.0f);
}

bool Apply(Actor* apTarget, const NiPoint3& arContact, const NiPoint3& arDir, float afStrength, bool abHeavy)
{
    if (!apTarget || apTarget->IsKnockedOut() || apTarget->IsDead(false))
        return false;
    if (apTarget == (Actor*)pPlayer && !pPlayer->Is3rdPerson())
        return false;
    NiNode* proot = (NiNode*)apTarget->Get3D();
    bhkCharacterController* pcon = apTarget->GetCharController();
    bool bquad = pcon && pcon->QQuadruped();
    NiAVObject* pstart = proot ? BSUtilities::GetObjectByName(proot, (bquad ? BlendHitQuad::sHitStart : BlendHit::sHitStart).uValue.str) : 0;
    if (!pstart)
        return false;
    // The group's Strength scales the blow (100% the tuned reaction; heavy stays as the caller classed it).
    float fs = Clamp(afStrength, 0.0f, 2.0f) * GameFeel::HitReactionStrength();
    // The struck body: nearest to the contact point, within the hit blend's part of the skeleton.
    NiPoint3 khk = arContact * 0.1428767293691635f;
    hkSphere kspot;
    kspot.getPositionAndRadius()(0) = khk.x;
    kspot.getPositionAndRadius()(1) = khk.y;
    kspot.getPositionAndRadius()(2) = khk.z;
    kspot.getPositionAndRadius()(3) = 30.0f;
    NiAVObject* phit = 0;
    bhkRigidBody* pbody = bhkUtilFunctions::GetClosestBody((NiNode*)pstart, kspot, 0);
    bhkCollisionObject* pcol;
    if (pbody && (pcol = bhkCollisionObject::Getbhk((hkRigidBody*)**pbody)) != 0)
        phit = pcol->GetSceneGraphObject();
    // The weapon sweep knows the bone it touched.
    if (s_pContactTarget == apTarget && s_pContactBone)
    {
        NiAVObject* pnamed = BSUtilities::GetObjectByName(proot, s_pContactBone);
        if (HasBlendBody(pnamed))
            phit = pnamed;
    }
    if (!HasBlendBody(phit))
        phit = HasBlendBody(pstart) ? pstart : 0;
    if (!phit)
        return false;

    Reacting akBodies[24];
    int icount = 0;
    int ireach = iGFHRReach.uValue.i + (fs > 1.2f ? 1 : 0);
    Collect(phit, ireach, iGFHRFalloff.uValue.i / 100.0f, akBodies, icount, 24);
    if (abHeavy && iGFHRPelvis.uValue.i > 0)
    {
        NiAVObject* ppelvis = BSUtilities::GetObjectByName(proot, "Bip01 Pelvis");
        if (HasBlendBody(ppelvis) && icount < 24)
            akBodies[icount++] = {ppelvis, iGFHRPelvis.uValue.i / 100.0f};
    }

    NiPoint3 kdir = arDir;
    if (kdir.Length() < 0.001f)
        kdir = NiPoint3::UNIT_Y;
    kdir.Unitize();
    kdir.z *= 0.5f;   // keep the push mostly level: a downward blow should not fold the actor into the floor
    float fminGain = iGFHRMinGain.uValue.i / 100.0f, fminVel = iGFHRVelGain.uValue.i / 100.0f;
    float fdip = iGFHRDipMs.uValue.i / 1000.0f;
    float fhold = iGFHRHoldMs.uValue.i / 1000.0f * Clamp(fs, 0.2f, 2.0f);
    float frecover = iGFHRRecoverMs.uValue.i / 1000.0f * (0.6f + 0.4f * Clamp(fs, 0.0f, 2.0f));
    bool bturned = Turn(apTarget, phit, arContact, kdir, fs);
    for (int i = 0; i < icount && iGFHRPhysics.uValue.i; ++i)
    {
        // No Havok push on legs or the pelvis: loosened leg bodies follow the push and lift the feet off the ground.
        if (IsLeg(akBodies[i].pObject) || IsPelvis(akBodies[i].pObject))
            continue;
        float fdepth = Clamp(akBodies[i].fWeight * fs, 0.0f, 1.0f);
        if (fdepth < 0.02f)
            continue;
        float fgain = 1.0f - (1.0f - fminGain) * fdepth;
        float fvel = 1.0f - (1.0f - fminVel) * fdepth;
        bhkBlendController::DoLocalHit(akBodies[i].pObject, fgain, fvel, fdip, fhold * akBodies[i].fWeight, frecover);
        // The push grows with the blow up to 1.3x: beyond it the bodies swing far past the animation.
        NiPoint3 kforce = kdir * (iGFHRImpulse.uValue.i * Clamp(fs, 0.0f, 1.3f) * akBodies[i].fWeight);
        bhkForceController::TestForce(pstart, *(hkVector4*)&kforce, akBodies[i].pObject);
    }
    StartTrace(apTarget, phit);
    (void)bturned;
    devtools::Event(devtools::EV_COMBAT, "hr apply target=%08X body=%s bodies=%d strength=%.2f heavy=%d hold=%.0fms recover=%.0fms",
                    apTarget->GetFormID(), phit->m_pcName ? (const char*)phit->m_pcName : "?", icount, fs, (int)abHeavy,
                    fhold * 1000.0f, frecover * 1000.0f);
    return true;
}

void StartTrace(Actor* apTarget, NiAVObject* apBone)
{
    NiAVObject* proot = apTarget ? apTarget->Get3D() : 0;
    if (!proot || !apBone)
        return;
    s_kTrace.spBody = apBone;
    s_kTrace.spRoot = proot;
    s_kTrace.kRot0 = proot->GetWorldTransform().m_Rotate.Transpose() * apBone->GetWorldTransform().m_Rotate;
    s_kTrace.uTarget = apTarget->GetFormID();
    s_kTrace.fAge = 0.0f;
    s_kTrace.fPeak = 0.0f;
    s_kTrace.fPeakAngle = 0.0f;
    s_kTrace.fFootLift = 0.0f;
    for (int i = 0; i < 2; ++i)
    {
        NiAVObject* pfoot = BSUtilities::GetObjectByName(proot, i ? "Bip01 R Foot" : "Bip01 L Foot");
        s_kTrace.afFoot0[i] = pfoot ? pfoot->GetWorldTransform().m_Translate.z - proot->GetWorldTransform().m_Translate.z : 0.0f;
    }
}

void ApplySprings(float afDelta)
{
    // Parent bones first, so a child's world transform sees its parent's turn.
    Spring* apOrder[48];
    int icount = 0;
    for (Spring& r : s_akSprings)
        if (r.spBone)
            apOrder[icount++] = &r;
    for (int i = 1; i < icount; ++i)
        for (int j = i; j > 0 && apOrder[j - 1]->uDepth > apOrder[j]->uDepth; --j)
        {
            Spring* t = apOrder[j];
            apOrder[j] = apOrder[j - 1];
            apOrder[j - 1] = t;
        }
    for (int i = 0; i < icount; ++i)
    {
        Spring& r = *apOrder[i];
        NiAVObject* pbone = r.spBone;
        // The animation writes the local rotation each frame; if it did not, take back last frame's turn first.
        NiMatrix3 klocal = pbone->GetRotate();
        if (r.bApplied && klocal == r.kWritten)
            klocal = r.kBase;
        r.fAge += afDelta;
        float fsettle = iGFHRRiseMs.uValue.i / 1000.0f + 5.0f * iGFHRSettleMs.uValue.i / 1000.0f;
        if (r.fAge > fsettle || !pbone->GetParent())
        {
            pbone->SetRotate(klocal);
            pbone->Update(0.0f, false);
            r.spBone = 0;
            continue;
        }
        float fangle = r.fAmp * Envelope(r.fAge);
        NiPoint3 kaxisParent = pbone->GetParent()->GetWorldTransform().m_Rotate.Transpose() * r.kAxis;
        NiMatrix3 kturn;
        kturn.MakeRotation(fangle, kaxisParent);
        r.kBase = klocal;
        r.kWritten = kturn * klocal;
        r.bApplied = true;
        pbone->SetRotate(r.kWritten);
        pbone->Update(0.0f, false);
    }
}

void Tick()
{
    if (s_kTrace.fAge < 0.0f || !s_kTrace.spBody)
        return;
    // Fixed 1/60 s steps: the trace is a measurement aid, read with the event times.
    s_kTrace.fAge += 1.0f / 60.0f;
    float foff = BodyOffset(s_kTrace.spBody);
    if (foff > s_kTrace.fPeak)
        s_kTrace.fPeak = foff;
    bhkBlendCollisionObject* pc = bhkBlendCollisionObject::GetbhkBlendCollisionObject(s_kTrace.spBody);
    // The visible bone's turn since the hit, relative to the actor's root (what the player sees).
    NiMatrix3 krel = s_kTrace.spRoot->GetWorldTransform().m_Rotate.Transpose() * s_kTrace.spBody->GetWorldTransform().m_Rotate;
    NiMatrix3 kdelta = s_kTrace.kRot0.Transpose() * krel;
    float ftrace = (kdelta.GetEntry(0, 0) + kdelta.GetEntry(1, 1) + kdelta.GetEntry(2, 2) - 1.0f) * 0.5f;
    float fangle = acosf(Clamp(ftrace, -1.0f, 1.0f)) * 57.29578f;
    if (fangle > s_kTrace.fPeakAngle)
        s_kTrace.fPeakAngle = fangle;
    for (int i = 0; i < 2; ++i)
    {
        NiAVObject* pfoot = BSUtilities::GetObjectByName(s_kTrace.spRoot, i ? "Bip01 R Foot" : "Bip01 L Foot");
        float flift = pfoot ? pfoot->GetWorldTransform().m_Translate.z - s_kTrace.spRoot->GetWorldTransform().m_Translate.z - s_kTrace.afFoot0[i] : 0.0f;
        if (flift > s_kTrace.fFootLift)
            s_kTrace.fFootLift = flift;
    }
    devtools::Event(devtools::EV_COMBAT, "hr trace target=%08X offset=%.1f gain=%.2f angle=%.1f", s_kTrace.uTarget, foff,
                    pc ? pc->QHeirGain() : -1.0f, fangle);
    if (s_kTrace.fAge > 1.2f)
    {
        devtools::Event(devtools::EV_COMBAT, "hr done target=%08X peak=%.1f peakangle=%.1f footlift=%.1f", s_kTrace.uTarget, s_kTrace.fPeak,
                        s_kTrace.fPeakAngle, s_kTrace.fFootLift);
        s_kTrace.fAge = -1.0f;
        s_kTrace.spBody = 0;
    }
}
}
