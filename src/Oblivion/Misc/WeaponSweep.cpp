// Weapon sweep hit detection: see WeaponSweep.h.
#include "Oblivion/Misc/WeaponSweep.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "BSShared/BSUtilities.h"
#include "TESShared/TESObjectCELL.h"
#include "DevTools/DevTools.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/ProcessLists.h"
#include "Oblivion/Misc/GameFeel.h"
#include "Oblivion/Misc/HitReaction.h"
#include "Oblivion/Misc/Main.h"
#include "RHI/DebugOverlay.h"
#include "TESShared/Settings/XINISetting.h"
#include <math.h>
#include <string.h>

extern PlayerCharacter* pPlayer;

namespace
{
SettingT<INISettingCollection> iGFSweep("iGFSweep:GameFeel", 1);                    // 0 = vanilla cone at the Hit key
SettingT<INISettingCollection> iGFSweepLeadMs("iGFSweepLeadMs:GameFeel", 140);      // window opens this long before Hit
SettingT<INISettingCollection> iGFSweepTrailMs("iGFSweepTrailMs:GameFeel", 120);    // and closes this long after it
SettingT<INISettingCollection> iGFSweepRadius("iGFSweepRadius:GameFeel", 6);        // blade radius, units
SettingT<INISettingCollection> iGFSweepLength("iGFSweepLength:GameFeel", 100);      // % of the weapon's visual length
SettingT<INISettingCollection> iGFSweepTargets("iGFSweepTargets:GameFeel", 3);      // actors one swing can hit
SettingT<INISettingCollection> iGFSweepBody("iGFSweepBody:GameFeel", 100);          // % of the bone capsules' radii
SettingT<INISettingCollection> iGFSweepWalls("iGFSweepWalls:GameFeel", 1);          // bounce off walls and pillars
SettingT<INISettingCollection> iGFSweepShields("iGFSweepShields:GameFeel", 1);      // always bounce off a block
SettingT<INISettingCollection> iGFKillImpulse("iGFKillImpulse:GameFeel", 30);       // push of a killing blow on the ragdoll (0 = off)
SettingT<INISettingCollection> iGFKillDelayMs("iGFKillDelayMs:GameFeel", 30);       // wait for the death ragdoll

inline float Clamp(float f, float lo, float hi) { return f < lo ? lo : f > hi ? hi : f; }

// Closest points between segments p1-q1 and p2-q2; returns the squared distance, s and t along each.
float SegSeg(const NiPoint3& p1, const NiPoint3& q1, const NiPoint3& p2, const NiPoint3& q2, float& s, float& t)
{
    NiPoint3 d1 = q1 - p1, d2 = q2 - p2, r = p1 - p2;
    float a = d1.Dot(d1), e = d2.Dot(d2), f = d2.Dot(r);
    if (a <= 1e-6f && e <= 1e-6f)
    {
        s = t = 0.0f;
        return r.Dot(r);
    }
    if (a <= 1e-6f)
    {
        s = 0.0f;
        t = Clamp(f / e, 0.0f, 1.0f);
    }
    else
    {
        float c = d1.Dot(r);
        if (e <= 1e-6f)
        {
            t = 0.0f;
            s = Clamp(-c / a, 0.0f, 1.0f);
        }
        else
        {
            float b = d1.Dot(d2), denom = a * e - b * b;
            s = denom != 0.0f ? Clamp((b * f - c * e) / denom, 0.0f, 1.0f) : 0.0f;
            t = (b * s + f) / e;
            if (t < 0.0f)
                t = 0.0f, s = Clamp(-c / a, 0.0f, 1.0f);
            else if (t > 1.0f)
                t = 1.0f, s = Clamp((b - c) / a, 0.0f, 1.0f);
        }
    }
    NiPoint3 c1 = p1 + d1 * s, c2 = p2 + d2 * t;
    NiPoint3 dd = c1 - c2;
    return dd.Dot(dd);
}

struct Capsule
{
    NiPoint3 a, b;
    float r;
    const char* pName;
};

NiAVObject* Bone(NiAVObject* apRoot, const char* apName) { return BSUtilities::GetObjectByName(apRoot, apName); }

// Capsules around a biped's bones (world space). Falls back to one upright capsule for other skeletons.
int BodyCapsules(Actor* apActor, Capsule* apOut, int aiMax)
{
    NiAVObject* proot = apActor == (Actor*)pPlayer ? pPlayer->Get3D(false) : apActor->Get3D();
    if (!proot)
        return 0;
    float fs = apActor->GetScale() * iGFSweepBody.uValue.i / 100.0f;
    int n = 0;
    auto add = [&](const char* a, const char* b, float r) {
        NiAVObject* pa = Bone(proot, a);
        NiAVObject* pb = b ? Bone(proot, b) : 0;
        if (!pa || n >= aiMax)
            return;
        NiPoint3 ka = pa->GetWorldTransform().m_Translate;
        NiPoint3 kb = pb ? pb->GetWorldTransform().m_Translate : ka;
        apOut[n++] = {ka, kb, r * fs, a};
    };
    bool bfirstPersonPlayer = apActor == (Actor*)pPlayer && !pPlayer->Is3rdPerson();
    if (!bfirstPersonPlayer && Bone(proot, "Bip01 Spine1"))
    {
        add("Bip01 Pelvis", "Bip01 Spine1", 14.0f);
        add("Bip01 Spine1", "Bip01 Neck", 12.0f);
        if (n)
            apOut[n - 1].pName = "Bip01 Spine2";   // the chest
        add("Bip01 Neck", "Bip01 Head", 6.0f);
        // Head: a ball a little above the head bone, along neck -> head.
        NiAVObject* phead = Bone(proot, "Bip01 Head");
        NiAVObject* pneck = Bone(proot, "Bip01 Neck");
        if (phead && pneck && n < aiMax)
        {
            NiPoint3 kh = phead->GetWorldTransform().m_Translate, kn = pneck->GetWorldTransform().m_Translate;
            NiPoint3 kup = kh - kn;
            if (kup.Length() > 0.01f)
                kup.Unitize();
            NiPoint3 kc = kh + kup * 8.0f * apActor->GetScale();
            apOut[n++] = {kc, kc, 11.0f * fs, "Bip01 Head"};
        }
        add("Bip01 L Clavicle", "Bip01 L UpperArm", 7.0f);   // shoulders
        add("Bip01 R Clavicle", "Bip01 R UpperArm", 7.0f);
        add("Bip01 L UpperArm", "Bip01 L Forearm", 6.0f);
        add("Bip01 L Forearm", "Bip01 L Hand", 5.0f);
        add("Bip01 R UpperArm", "Bip01 R Forearm", 6.0f);
        add("Bip01 R Forearm", "Bip01 R Hand", 5.0f);
        add("Bip01 L Thigh", "Bip01 L Calf", 8.0f);
        add("Bip01 L Calf", "Bip01 L Foot", 6.0f);
        add("Bip01 R Thigh", "Bip01 R Calf", 8.0f);
        add("Bip01 R Calf", "Bip01 R Foot", 6.0f);
        return n;
    }
    // Creatures and anything else: one upright capsule over the actor's height.
    NiPoint3 kfeet = apActor->GetLocationOnReference();
    float fh = apActor->GetHeight();
    float fr = Clamp(fh * 0.22f, 15.0f, 60.0f) * fs;
    apOut[n++] = {kfeet + NiPoint3(0.0f, 0.0f, fr), kfeet + NiPoint3(0.0f, 0.0f, fh > 2.0f * fr ? fh - fr : fr), fr, "body"};
    return n;
}

struct Swing
{
    Actor* pAttacker = 0;
    UInt32 uFormID = 0;
    UInt32 uLastFrame = 0;
    float fFromHit = -1.0f;
    bool bHaveBlade = false;
    NiPoint3 kBase, kTip;            // last frame's blade
    bool bPower = false;
    bool bHitKeyTaken = false;
    int iHits = 0;
    bool bBounced = false;
    UInt32 auHit[8] = {};
    float fBladeLen = 0.0f;
};
Swing s_akSwings[16];
bool s_bNoFacing = false;

// Killing blows wait for the death ragdoll, then push it along the swing.
struct Kill
{
    NiPointer<NiAVObject> spRoot;
    Actor* pActor = 0;
    UInt32 uFormID = 0;
    NiPoint3 kPoint, kDir;
    float fMag = 0.0f, fAge = 0.0f;
};
// Allocated once and never freed: holding NiPointers in a static would release scene objects at exit, after the renderer is gone (crash).
Kill (&s_akKills)[8] = *new Kill[1][8];

void QueueKill(Actor* apTarget, const NiPoint3& arPoint, const NiPoint3& arDir, bool abPower)
{
    if (iGFKillImpulse.uValue.i <= 0)
        return;
    for (Kill& r : s_akKills)
        if (!r.pActor)
        {
            r.pActor = apTarget, r.uFormID = apTarget->GetFormID(), r.spRoot = apTarget->Get3D();
            r.kPoint = arPoint, r.kDir = arDir, r.fAge = 0.0f;
            r.kDir.z *= 0.5f;
            if (r.kDir.Length() > 0.01f)
                r.kDir.Unitize();
            r.fMag = iGFKillImpulse.uValue.i * (abPower ? 1.5f : 1.0f);
            return;
        }
}

void TickKills(float afDelta)
{
    for (Kill& r : s_akKills)
    {
        if (!r.pActor)
            continue;
        r.fAge += afDelta;
        if (r.fAge < iGFKillDelayMs.uValue.i / 1000.0f)
            continue;
        NiAVObject* proot = r.pActor->Get3D();
        if (proot && proot == r.spRoot && r.pActor->GetFormID() == r.uFormID && r.pActor->IsDead(false))
        {
            NiAVObject* pspine = BSUtilities::GetObjectByName(proot, "Bip01 Spine1");
            bhkCollisionObject* pcol = pspine ? (bhkCollisionObject*)pspine->GetCollisionObject() : 0;
            bhkRigidBody* pbody = pcol ? (bhkRigidBody*)pcol->GetWorldObject() : 0;
            int imotion = pbody ? (int)((hkRigidBody*)**pbody)->getMotionType() : -1;
            if (imotion == hkMotion::MOTION_KEYFRAMED && r.fAge < 0.6f)
                continue;   // the ragdoll is not loose yet
            NiPoint3 ksrc = r.kPoint - r.kDir * 40.0f;
            hkVector4 kloc;
            kloc(0) = ksrc.x * 0.1428767293691635f;
            kloc(1) = ksrc.y * 0.1428767293691635f;
            kloc(2) = ksrc.z * 0.1428767293691635f;
            TESHavokUtilities::AddExplosionImpulse(proot, kloc, r.fMag);
            devtools::Event(devtools::EV_COMBAT, "sweep kill target=%08X push=%.0f motion=%d after=%.0fms", r.uFormID, r.fMag, imotion,
                            r.fAge * 1000.0f);
        }
        r = Kill();
    }
}
UInt32 s_uFrame = 1;   // counts the sweep's own frames (Tick)

Swing* Find(Actor* apActor, bool abCreate)
{
    Swing* pfree = 0;
    for (Swing& r : s_akSwings)
        if (r.pAttacker == apActor && r.uFormID == apActor->GetFormID())
            return &r;
        else if (!r.pAttacker && !pfree)
            pfree = &r;
    if (!abCreate || !pfree)
        return 0;
    *pfree = Swing();
    pfree->pAttacker = apActor;
    pfree->uFormID = apActor->GetFormID();
    return pfree;
}

// The blade in world space: from the weapon node along its local Y, as Oblivion's own weapon capsule
// (WeaponObject) lies; length from the weapon's drawn geometry.
bool Blade(Actor* apActor, NiPoint3& arBase, NiPoint3& arTip, float& arLen)
{
    NiAVObject* proot = apActor == (Actor*)pPlayer ? pPlayer->Get3D(!pPlayer->Is3rdPerson()) : apActor->Get3D();
    NiAVObject* pweapon = proot ? Bone(proot, "Weapon") : 0;
    if (!pweapon)
        return false;
    const NiTransform& kt = pweapon->GetWorldTransform();
    float flen = 0.0f;
    NiNode* pnode = pweapon->IsNode();
    if (pnode && pnode->GetArrayCount())
    {
        const NiBound& kb = pweapon->GetWorldBound();
        // The bound is a sphere around the whole weapon; its far side from the grip is the tip.
        flen = (kb.GetCenter() - kt.m_Translate).Length() + kb.GetRadius();
    }
    if (flen < 20.0f)
        flen = 40.0f;   // fists, or a weapon not yet attached
    flen *= iGFSweepLength.uValue.i / 100.0f;
    arBase = kt.m_Translate;
    arTip = kt.m_Translate + kt.m_Rotate * NiPoint3(0.0f, flen, 0.0f);
    arLen = flen;
    return true;
}

// A ray from a to b against walls, pillars and other fixed geometry (not the ground, not actors).
bool WallHit(Actor* apActor, const NiPoint3& a, const NiPoint3& b, NiPoint3& arHit, int& arLayer)
{
    TESObjectCELL* pcell = apActor->GetParentCell();
    bhkWorld* pw = pcell ? pcell->GetBHKWorld() : 0;
    if (!pw)
        return false;
    bhkPickData kpick;
    kpick.SetFrom(a);
    hkVector4 kto;
    kto(0) = b.x * 0.1428767293691635f;
    kto(1) = b.y * 0.1428767293691635f;
    kto(2) = b.z * 0.1428767293691635f;
    kpick.m_to = kto;
    kpick.m_filterInfo = (apActor->GetCollisionFilter().iFilter & 0xFFFF0000) | L_LOS;
    if (!pw->PickObject(kpick))
        return false;
    hkRigidBody* pbody = kpick.GethkRigidBody();
    if (!pbody)
        return false;
    arLayer = CFilter(pbody->getCollidable()->getCollisionFilterInfo()).GetLayer();
    if (arLayer != L_STATIC && arLayer != L_ANIMSTATIC && arLayer != L_TREES && arLayer != L_PROPS && arLayer != L_STAIRS)
        return false;
    kpick.CalcHitPoint(arHit);
    return true;
}

void Bounce(Swing& arSwing, const NiPoint3& arAt, int aiLayer)
{
    devtools::Event(devtools::EV_COMBAT, "sweep wall ref=%08X at=%.0f,%.0f,%.0f layer=%d fromhit=%.0fms", arSwing.uFormID, arAt.x, arAt.y,
                    arAt.z, aiLayer, arSwing.fFromHit * 1000.0f);
    arSwing.bBounced = true;
    // The impact on what is in front (the player's ObjectHit: material sound and sparks), no cone fallback.
    s_bNoFacing = true;
    arSwing.pAttacker->AttackHandling(arSwing.bPower, 0, 0);
    s_bNoFacing = false;
    arSwing.pAttacker->GameFeelRecoil();
    GameFeel::OnWeaponBounce(arSwing.pAttacker);
}

void Contact(Swing& arSwing, Actor* apTarget, const NiPoint3& arPoint, const NiPoint3& arDir, const char* apBone, float afSpeed)
{
    if (arSwing.iHits < 8)
        arSwing.auHit[arSwing.iHits] = apTarget->GetFormID();
    ++arSwing.iHits;
    devtools::Event(devtools::EV_COMBAT, "sweep hit ref=%08X target=%08X bone=%s at=%.0f,%.0f,%.0f speed=%.0f fromhit=%.0fms blade=%.0f",
                    arSwing.uFormID, apTarget->GetFormID(), apBone, arPoint.x, arPoint.y, arPoint.z, afSpeed,
                    arSwing.fFromHit * 1000.0f, arSwing.fBladeLen);
    HitReaction::SetContact(apTarget, arPoint, arDir, apBone);
    HitReaction::SetContactPower(arSwing.bPower);
    arSwing.pAttacker->AttackHandling(arSwing.bPower, 0, apTarget);
    HitReaction::ClearContact();
    if (apTarget->IsDead(false))
        QueueKill(apTarget, arPoint, arDir, arSwing.bPower);
}

void Finish(Swing& arSwing)
{
    if (arSwing.pAttacker && arSwing.bHitKeyTaken && arSwing.iHits == 0 && !arSwing.bBounced)
    {
        // A clean miss: the vanilla miss path (swing sound, objects hit by the player), with no cone fallback.
        devtools::Event(devtools::EV_COMBAT, "sweep miss ref=%08X", arSwing.uFormID);
        s_bNoFacing = true;
        arSwing.pAttacker->AttackHandling(arSwing.bPower, 0, 0);
        s_bNoFacing = false;
    }
    arSwing = Swing();
}

void Sweep(Swing& arSwing)
{
    Actor* pattacker = arSwing.pAttacker;
    NiPoint3 kbase, ktip;
    float flen;
    if (!Blade(pattacker, kbase, ktip, flen))
        return;
    arSwing.fBladeLen = flen;
    float flead = iGFSweepLeadMs.uValue.i / 1000.0f, ftrail = iGFSweepTrailMs.uValue.i / 1000.0f;
    bool bactive = arSwing.fFromHit >= -flead && arSwing.fFromHit <= ftrail && arSwing.iHits < iGFSweepTargets.uValue.i && !arSwing.bBounced;
    if (bactive && arSwing.bHaveBlade)
    {
        float fmove = (ktip - arSwing.kTip).Length();
        int isteps = (int)ceilf(fmove / 6.0f);
        isteps = isteps < 1 ? 1 : isteps > 12 ? 12 : isteps;
        float fbladeR = (float)iGFSweepRadius.uValue.i;
        // Candidates: living actors in reach.
        float freach = flen + 120.0f;
        NiPoint3 kfrom = pattacker->GetLocationOnReference();
        Actor* apCand[24];
        int icand = 0;
        auto consider = [&](Actor* p) {
            if (!p || p == pattacker || p->IsDead(false) || p->GetGhost() || icand >= 24)
                return;
            for (int i = 0; i < arSwing.iHits && i < 8; ++i)
                if (arSwing.auHit[i] == p->GetFormID())
                    return;
            if ((p->GetLocationOnReference() - kfrom).Length() > freach + p->GetHeight())
                return;
            apCand[icand++] = p;
        };
        for (BSSimpleList<MobileObject*>* pl = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); pl && !pl->IsEmpty(); pl = pl->m_pkNext)
            consider(dynamic_cast<Actor*>(pl->m_item));
        if (pattacker != (Actor*)pPlayer)
            consider((Actor*)pPlayer);
        for (int c = 0; c < icand && arSwing.iHits < iGFSweepTargets.uValue.i; ++c)
        {
            Capsule akCaps[16];
            int ncaps = BodyCapsules(apCand[c], akCaps, 16);
            bool bhit = false;
            for (int step = 1; step <= isteps && !bhit; ++step)
            {
                float u = (float)step / isteps;
                NiPoint3 kb = arSwing.kBase + (kbase - arSwing.kBase) * u;
                NiPoint3 kt = arSwing.kTip + (ktip - arSwing.kTip) * u;
                for (int k = 0; k < ncaps; ++k)
                {
                    float s, t;
                    float fd2 = SegSeg(kb, kt, akCaps[k].a, akCaps[k].b, s, t);
                    float freq = fbladeR + akCaps[k].r;
                    if (fd2 <= freq * freq)
                    {
                        NiPoint3 kpoint = akCaps[k].a + (akCaps[k].b - akCaps[k].a) * t;
                        NiPoint3 kbladePoint = kb + (kt - kb) * s;
                        NiPoint3 kprev = arSwing.kBase + (arSwing.kTip - arSwing.kBase) * s;
                        NiPoint3 kvel = kbladePoint - kprev;
                        // Contact on the capsule's surface toward the blade.
                        NiPoint3 kout = kbladePoint - kpoint;
                        if (kout.Length() > 0.01f)
                            kout.Unitize();
                        NiPoint3 kcontact = kpoint + kout * akCaps[k].r;
                        float fspeed = kvel.Length() * 60.0f;
                        Contact(arSwing, apCand[c], kcontact, kvel, akCaps[k].pName, fspeed);
                        bhit = true;
                        break;
                    }
                }
            }
        }
        // Walls: the blade's edge now, and its tip's path since last frame. Only before the first body hit.
        NiPoint3 kwall;
        int ilayer = 0;
        if (iGFSweepWalls.uValue.i && arSwing.iHits == 0
            && (WallHit(pattacker, kbase, ktip, kwall, ilayer) || WallHit(pattacker, arSwing.kTip, ktip, kwall, ilayer)))
            Bounce(arSwing, kwall, ilayer);
    }
    arSwing.kBase = kbase, arSwing.kTip = ktip, arSwing.bHaveBlade = true;
}
}

namespace WeaponSweep
{
bool Enabled() { return GameFeel::IsOn() && iGFSweep.uValue.i != 0; }
bool NoFacingTarget() { return s_bNoFacing; }
const char* RefineContact(Actor* apTarget, NiPoint3& arPoint, const NiPoint3& arDir)
{
    if (!apTarget)
        return 0;
    Capsule akCaps[16];
    int ncaps = BodyCapsules(apTarget, akCaps, 16);
    if (ncaps <= 1)
        return 0;
    NiPoint3 kdir = arDir;
    if (kdir.Length() < 0.01f)
        return 0;
    kdir.Unitize();
    // The flight line through the body: from well before the collision point to well past it.
    NiPoint3 ka = arPoint - kdir * 80.0f, kb = arPoint + kdir * 80.0f;
    int ibest = -1;
    float fbestEntry = 1e9f, fbestGap = 1e9f, fbestS = 0.0f, fbestT = 0.0f;
    for (int k = 0; k < ncaps; ++k)
    {
        float s, t;
        float fgap = sqrtf(SegSeg(ka, kb, akCaps[k].a, akCaps[k].b, s, t)) - akCaps[k].r;
        if (fgap <= 0.0f)
        {
            // Passes through this part: the first one along the flight wins.
            // The first one along the flight wins; a smaller part the line goes well into (not just grazes), entered within ~4
            // units of a bigger one, wins over it.
            float fentry = s * 160.0f;   // units along the line
            bool bbetter = fbestGap > 0.0f || fentry < fbestEntry - 4.0f
                           || (fentry < fbestEntry + 4.0f && akCaps[k].r < akCaps[ibest].r && fgap < -2.0f);
            if (bbetter)
                ibest = k, fbestEntry = fentry, fbestGap = fgap, fbestS = s, fbestT = t;
        }
        else if (fbestGap > 0.0f && fgap < fbestGap)
            ibest = k, fbestGap = fgap, fbestS = s, fbestT = t;
    }
    if (ibest < 0 || fbestGap > 25.0f)
        return 0;
    const Capsule& c = akCaps[ibest];
    NiPoint3 kaxis = c.a + (c.b - c.a) * fbestT;
    NiPoint3 kline = ka + (kb - ka) * fbestS;
    // The entry point on the part's surface, on the side the spell came from.
    NiPoint3 kout = kline - kaxis - kdir * c.r;
    if (kout.Length() > 0.01f)
        kout.Unitize();
    else
        kout = -kdir;
    arPoint = kaxis + kout * c.r;
    devtools::Event(devtools::EV_COMBAT, "spell contact target=%08X bone=%s at=%.0f,%.0f,%.0f gap=%.1f", apTarget->GetFormID(), c.pName,
                    arPoint.x, arPoint.y, arPoint.z, fbestGap);
    return c.pName;
}

bool BounceOffBlocks() { return Enabled() && iGFSweepShields.uValue.i != 0; }

void RegisterOverlay()
{
    static const char kSec[] = "Feel/Weapon sweep";
    static const char* const kapMode[] = {"Vanilla cone", "Blade sweep"};
    overlay::AddChoice(kSec, "Melee hits", &iGFSweep.uValue.i, kapMode, 2);
    overlay::AddInt(kSec, "Window before Hit (ms)", &iGFSweepLeadMs.uValue.i, 0, 500);
    overlay::AddInt(kSec, "Window after Hit (ms)", &iGFSweepTrailMs.uValue.i, 0, 500);
    overlay::AddInt(kSec, "Blade radius", &iGFSweepRadius.uValue.i, 1, 30);
    overlay::AddInt(kSec, "Blade length", &iGFSweepLength.uValue.i, 50, 200, "%d%%");
    overlay::AddInt(kSec, "Body size", &iGFSweepBody.uValue.i, 50, 200, "%d%%");
    overlay::AddInt(kSec, "Targets per swing", &iGFSweepTargets.uValue.i, 1, 8);
    overlay::AddInt(kSec, "Bounce off walls (0/1)", &iGFSweepWalls.uValue.i, 0, 1);
    overlay::AddInt(kSec, "Always bounce off blocks (0/1)", &iGFSweepShields.uValue.i, 0, 1);
    overlay::AddInt(kSec, "Kill push", &iGFKillImpulse.uValue.i, 0, 400);
    overlay::AddInt(kSec, "Kill push delay (ms)", &iGFKillDelayMs.uValue.i, 0, 300);
}

void NoteSwing(TESObjectREFR* apOwner, Animation* apAnim, float afFromHit, bool abPower)
{
    if (!Enabled() || !apOwner || !apOwner->IsActor())
        return;
    // The animation of the view that is drawn: the player's first-person arms in first person.
    Animation* pview = apOwner == (TESObjectREFR*)pPlayer ? pPlayer->GetAnimation(!pPlayer->Is3rdPerson()) : apOwner->GetAnimation();
    if (pview != apAnim)
        return;
    Actor* pactor = (Actor*)apOwner;
    Swing* p = Find(pactor, true);
    if (!p)
        return;
    // A new swing (chained or restarted): the time to Hit jumped back.
    if (p->uLastFrame && afFromHit < p->fFromHit - 0.05f)
    {
        bool bpower = p->bPower;
        Finish(*p);
        p = Find(pactor, true);
        if (!p)
            return;
        (void)bpower;
    }
    p->fFromHit = afFromHit;
    p->bPower = abPower;
    p->uLastFrame = s_uFrame;
}

bool TakeHitKey(Actor* apAttacker, bool abPower)
{
    if (!Enabled() || !apAttacker)
        return false;
    Swing* p = Find(apAttacker, false);
    if (!p)
        return false;
    p->bHitKeyTaken = true;
    p->bPower = p->bPower || abPower;
    return true;
}

void Tick(float afDelta)
{
    if (afDelta <= 0.0f)
        return;   // menus: the swing waits
    TickKills(afDelta);
    for (Swing& r : s_akSwings)
    {
        if (!r.pAttacker)
            continue;
        // Ended: no animation note this frame or the last (the group stopped), or the window is long past.
        bool bstale = s_uFrame - r.uLastFrame > 1;
        if (bstale || r.fFromHit > iGFSweepTrailMs.uValue.i / 1000.0f + 0.05f)
        {
            if (r.bHitKeyTaken || bstale)
                Finish(r);
            continue;
        }
        if (r.pAttacker->IsDead(false))
        {
            r = Swing();
            continue;
        }
        Sweep(r);
    }
    ++s_uFrame;
}
}
