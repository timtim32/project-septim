// Game feel: see GameFeel.h and docs/combat-feel-research.md.
#include "Oblivion/Misc/GameFeel.h"
#include "Oblivion/Misc/HitReaction.h"
#include "Oblivion/Misc/WeaponSweep.h"
#include "DevTools/DevTools.h"
#include "RHI/DebugOverlay.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/BSTimer.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/Main.h"
#include "Oblivion/Misc/SceneGraph.h"
#include <chrono>
#include <math.h>

extern PlayerCharacter* pPlayer;

struct GameFeelAccess
{
    static UInt32 Frame() { return Main::iFrameCounter; }
    static SceneGraph* World() { return Main::spWorldRoot; }
};

// The whole pack: 0 restores vanilla behaviour everywhere below (A/B). Defaults: the user's tuning of 2026-12-16
// in the Arena (see docs/combat-feel-research.md section 8.2).
SettingT<INISettingCollection> iGFEnabled("iGFEnabled:GameFeel", 1);
// The player's groups (the Game Feel page; openspec: gameplay-settings-menu): on/off, and a strength in percent that
// scales how far each tuned value lies from its vanilla value (0 vanilla, 100 the tuned values, up to 150).
SettingT<INISettingCollection> iGFMelee("iGFMelee:GameFeel", 1);
SettingT<INISettingCollection> iGFMagic("iGFMagic:GameFeel", 1);
SettingT<INISettingCollection> iGFMovement("iGFMovement:GameFeel", 1);
SettingT<INISettingCollection> iGFCamera("iGFCamera:GameFeel", 1);
SettingT<INISettingCollection> iGFMeleeStrength("iGFMeleeStrength:GameFeel", 100);
SettingT<INISettingCollection> iGFHRStrength("iGFHRStrength:GameFeel", 100);
SettingT<INISettingCollection> iGFMagicStrength("iGFMagicStrength:GameFeel", 100);
SettingT<INISettingCollection> iGFMovementStrength("iGFMovementStrength:GameFeel", 100);
SettingT<INISettingCollection> iGFCameraStrength("iGFCameraStrength:GameFeel", 100);
// Combat timing.
SettingT<INISettingCollection> iGFAttackOnPress("iGFAttackOnPress:GameFeel", 0);  // no freeze at the swing's start
SettingT<INISettingCollection> iGFAttackBlendMs("iGFAttackBlendMs:GameFeel", 23);  // vanilla 100 (fAnimationDefaultBlend)
SettingT<INISettingCollection> iGFWindupSpeed("iGFWindupSpeed:GameFeel", 137);     // % of the weapon speed before Hit
SettingT<INISettingCollection> iGFRecoverySpeed("iGFRecoverySpeed:GameFeel", 158); // % after Hit
// Impact.
SettingT<INISettingCollection> iGFHitStopMs("iGFHitStopMs:GameFeel", 46);          // normal hit; 0 = off
SettingT<INISettingCollection> iGFHitStopScale("iGFHitStopScale:GameFeel", 50);      // % animation speed during it
SettingT<INISettingCollection> iGFHitStopHeavy("iGFHitStopHeavy:GameFeel", 160);    // % for power and two-handed hits
SettingT<INISettingCollection> iGFFlinchMin("iGFFlinchMin:GameFeel", 20);           // hit flinch force at 0 damage
SettingT<INISettingCollection> iGFFlinchMax("iGFFlinchMax:GameFeel", 60);           // at 100 damage; both 0 = game's
SettingT<INISettingCollection> iGFKnockbackMs("iGFKnockbackMs:GameFeel", 200);     // vanilla 1000; 0 = game's
// Camera.
SettingT<INISettingCollection> iGFShake("iGFShake:GameFeel", 150);                  // % camera shake
SettingT<INISettingCollection> iGFFovPunch("iGFFovPunch:GameFeel", 100);             // tenths of a degree, heavy hit
// Magic.
SettingT<INISettingCollection> iGFCastWindupSpeed("iGFCastWindupSpeed:GameFeel", 100);   // % before release
SettingT<INISettingCollection> iGFCastRecoverySpeed("iGFCastRecoverySpeed:GameFeel", 150); // % after release
SettingT<INISettingCollection> iGFCastBlendMs("iGFCastBlendMs:GameFeel", 55);            // cast blend-in
SettingT<INISettingCollection> iGFCastBufferMs("iGFCastBufferMs:GameFeel", 207);         // 0 = no buffer
SettingT<INISettingCollection> iGFCastKick("iGFCastKick:GameFeel", 222);                 // % camera kick at release
SettingT<INISettingCollection> iGFCastFov("iGFCastFov:GameFeel", 0);                    // tenths of a degree at release
SettingT<INISettingCollection> iGFProjLaunch("iGFProjLaunch:GameFeel", 430);             // % speed at launch
SettingT<INISettingCollection> iGFProjCruise("iGFProjCruise:GameFeel", 180);             // % speed it eases to
SettingT<INISettingCollection> iGFProjEaseMs("iGFProjEaseMs:GameFeel", 352);             // launch -> cruise time
SettingT<INISettingCollection> iGFSpellHitStopMs("iGFSpellHitStopMs:GameFeel", 60);      // target only
SettingT<INISettingCollection> iGFSpellFlinch("iGFSpellFlinch:GameFeel", 60);            // flinch at magnitude 25
SettingT<INISettingCollection> iGFSpellKnockMag("iGFSpellKnockMag:GameFeel", 20);        // knockdown from this magnitude
SettingT<INISettingCollection> iGFSpellKnockForce("iGFSpellKnockForce:GameFeel", 58);    // ragdoll push there; 0 = off
// Movement.
SettingT<INISettingCollection> iGFHeadBob("iGFHeadBob:GameFeel", 100);              // % first-person head bob
SettingT<INISettingCollection> iGFStepLength("iGFStepLength:GameFeel", 106);         // units per step (bob cycle)
SettingT<INISettingCollection> iGFStrafeRoll("iGFStrafeRoll:GameFeel", 38);         // tenths of a degree at run speed
SettingT<INISettingCollection> iGFLandingDip("iGFLandingDip:GameFeel", 146);        // % landing dip
SettingT<INISettingCollection> iGFAccelMs("iGFAccelMs:GameFeel", 20);             // time constant speeding up; 0 off
SettingT<INISettingCollection> iGFDecelMs("iGFDecelMs:GameFeel", 80);              // slowing down; 0 off

namespace GameFeel
{

namespace
{
inline bool On() { return iGFEnabled.uValue.i != 0; }
inline float Clamp01(float f) { return f < 0.0f ? 0.0f : f > 1.0f ? 1.0f : f; }

// The player's groups (openspec: gameplay-settings-menu). A group's strength s is 0 while the pack or the group is
// off, else its Strength setting as a factor (0 to 1.5). Every tuned value v with vanilla value b is used as
// Toward(b, v, s) = b + (v - b) * s: s = 1 gives v exactly, s = 0 gives b (a duration whose vanilla is 0: v * s; a
// value whose vanilla is a game setting, such as the attack blend or the knockback time: that setting's value as b).
enum FeelGroup { FG_MELEE, FG_MAGIC, FG_MOVEMENT, FG_CAMERA };
float Strength(FeelGroup aeGroup)
{
    static SettingT<INISettingCollection>* const kapSwitch[] = {&iGFMelee, &iGFMagic, &iGFMovement, &iGFCamera};
    static SettingT<INISettingCollection>* const kapStrength[] = {&iGFMeleeStrength, &iGFMagicStrength,
                                                                  &iGFMovementStrength, &iGFCameraStrength};
    if (!On() || !kapSwitch[aeGroup]->uValue.i)
        return 0.0f;
    int i = kapStrength[aeGroup]->uValue.i;
    return (i < 0 ? 0 : i > 150 ? 150 : i) / 100.0f;
}
inline float Toward(float afVanilla, float afTuned, float afS)
{
    return afS == 1.0f ? afTuned : afVanilla + (afTuned - afVanilla) * afS;
}
double Seconds()
{
    static const auto s_kStart = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - s_kStart).count();
}

// Hit-stop: a few actors at most at a time.
struct HitStop
{
    const TESObjectREFR* pRef;
    double fUntil;
};
HitStop s_akStops[8];

void StartStop(const TESObjectREFR* apRef, double afUntil)
{
    HitStop* pfree = nullptr;
    for (HitStop& h : s_akStops)
    {
        if (h.pRef == apRef)
        {
            if (h.fUntil < afUntil)
                h.fUntil = afUntil;
            return;
        }
        if (!pfree && (!h.pRef || h.fUntil < Seconds()))
            pfree = &h;
    }
    if (pfree)
        *pfree = {apRef, afUntil};
}

// Camera state, stepped once per frame.
float s_fTrauma = 0.0f;       // 0-1; the shake is trauma squared
float s_fPunch = 0.0f;        // 0-1 FOV punch envelope
float s_fPunchTenths = 0.0f;  // its size in tenths of a degree
double s_fCastBuffered = -1.0;
bool s_bPunchApplied = false;
float s_fShakeTime = 0.0f;
// Movement state from the player's Move, read by the camera.
NiPoint3 s_kVelocity = NiPoint3::ZERO;   // smoothed, units per second, local (x right, y forward)
float s_fStepPhase = 0.0f;               // steps travelled
float s_fBobWeight = 0.0f;               // eases the bob in and out with speed
float s_fRoll = 0.0f;                    // degrees, smoothed
float s_fLastFall = 0.0f;
float s_fDip = 0.0f;                     // units below, springs back
float s_fDipVel = 0.0f;
UInt32 s_uiCameraFrame = 0;
bool s_b3rd = true;
float s_fMaxBob = 0.0f, s_fMaxRoll = 0.0f;   // dev tools: the largest bob and roll since the last ramp event
NiPoint3 s_kCamOffset = NiPoint3::ZERO;  // this frame's camera-space offset (x right, y forward, z up)
float s_afCamAngles[3] = {};             // this frame's pitch, yaw, roll in radians

// Smooth value noise in [-1, 1] for the shake (a few sines with unrelated frequencies per axis).
float Noise(float t, float seed)
{
    return (sinf(t * 2.1f + seed) * 0.5f + sinf(t * 3.7f + seed * 1.7f) * 0.3f + sinf(t * 7.3f + seed * 2.9f) * 0.2f);
}

const char* Status()
{
    static char ac[160];
    snprintf(ac, sizeof(ac), "trauma %.2f  speed %.0f  bob %.2f  roll %.1f  dip %.1f", s_fTrauma,
             sqrtf(s_kVelocity.x * s_kVelocity.x + s_kVelocity.y * s_kVelocity.y), s_fBobWeight, s_fRoll, s_fDip);
    return ac;
}
}  // namespace

bool IsOn() { return On(); }

float HitReactionStrength()
{
    int i = iGFHRStrength.uValue.i;
    return (i < 0 ? 0 : i > 150 ? 150 : i) / 100.0f;
}

void RegisterOverlay()
{
    static const char kPack[] = "Feel/Pack";
    static const char* const kapOnOff[] = {"Vanilla", "Feel pack"};
    overlay::AddChoice(kPack, "Mode (A/B)", &iGFEnabled.uValue.i, kapOnOff, 2);
    overlay::AddText(kPack, Status);
    static const char kTiming[] = "Feel/Attack timing";
    overlay::AddInt(kTiming, "Swing starts on press", &iGFAttackOnPress.uValue.i, 0, 1);
    overlay::AddInt(kTiming, "Attack blend-in (ms)", &iGFAttackBlendMs.uValue.i, 12, 150);
    overlay::AddInt(kTiming, "Wind-up speed", &iGFWindupSpeed.uValue.i, 50, 250, "%d%%");
    overlay::AddInt(kTiming, "Recovery speed", &iGFRecoverySpeed.uValue.i, 50, 250, "%d%%");
    static const char kImpact[] = "Feel/Impact";
    overlay::AddInt(kImpact, "Hit-stop (ms)", &iGFHitStopMs.uValue.i, 0, 200);
    overlay::AddInt(kImpact, "Hit-stop speed", &iGFHitStopScale.uValue.i, 0, 100, "%d%%");
    overlay::AddInt(kImpact, "Hit-stop heavy hits", &iGFHitStopHeavy.uValue.i, 100, 300, "%d%%");
    overlay::AddInt(kImpact, "Flinch at 0 damage", &iGFFlinchMin.uValue.i, 0, 300);
    overlay::AddInt(kImpact, "Flinch at 100 damage", &iGFFlinchMax.uValue.i, 0, 600);
    overlay::AddInt(kImpact, "Knockback time (ms)", &iGFKnockbackMs.uValue.i, 0, 1000);
    overlay::AddInt(kImpact, "Camera shake", &iGFShake.uValue.i, 0, 300, "%d%%");
    overlay::AddInt(kImpact, "FOV punch (0.1 deg)", &iGFFovPunch.uValue.i, 0, 100);
    static const char kMagic[] = "Feel/Magic";
    overlay::AddInt(kMagic, "Cast wind-up speed", &iGFCastWindupSpeed.uValue.i, 50, 300, "%d%%");
    overlay::AddInt(kMagic, "Cast recovery speed", &iGFCastRecoverySpeed.uValue.i, 50, 300, "%d%%");
    overlay::AddInt(kMagic, "Cast blend-in (ms)", &iGFCastBlendMs.uValue.i, 12, 150);
    overlay::AddInt(kMagic, "Cast buffer (ms)", &iGFCastBufferMs.uValue.i, 0, 1000);
    overlay::AddInt(kMagic, "Release camera kick", &iGFCastKick.uValue.i, 0, 300, "%d%%");
    overlay::AddInt(kMagic, "Release FOV pulse (0.1 deg)", &iGFCastFov.uValue.i, 0, 100);
    overlay::AddInt(kMagic, "Projectile launch speed", &iGFProjLaunch.uValue.i, 50, 600, "%d%%");
    overlay::AddInt(kMagic, "Projectile cruise speed", &iGFProjCruise.uValue.i, 50, 400, "%d%%");
    overlay::AddInt(kMagic, "Launch -> cruise (ms)", &iGFProjEaseMs.uValue.i, 10, 1000);
    overlay::AddInt(kMagic, "Spell hit-stop (ms)", &iGFSpellHitStopMs.uValue.i, 0, 200);
    overlay::AddInt(kMagic, "Spell flinch", &iGFSpellFlinch.uValue.i, 0, 300);
    overlay::AddInt(kMagic, "Knockdown from magnitude", &iGFSpellKnockMag.uValue.i, 1, 200);
    overlay::AddInt(kMagic, "Knockdown force (0 = off)", &iGFSpellKnockForce.uValue.i, 0, 200);
    HitReaction::RegisterOverlay();
    WeaponSweep::RegisterOverlay();
    static const char kMove[] = "Feel/Movement";
    overlay::AddInt(kMove, "Head bob", &iGFHeadBob.uValue.i, 0, 300, "%d%%");
    overlay::AddInt(kMove, "Step length", &iGFStepLength.uValue.i, 30, 200);
    overlay::AddInt(kMove, "Strafe roll (0.1 deg)", &iGFStrafeRoll.uValue.i, 0, 60);
    overlay::AddInt(kMove, "Landing dip", &iGFLandingDip.uValue.i, 0, 300, "%d%%");
    overlay::AddInt(kMove, "Acceleration (ms)", &iGFAccelMs.uValue.i, 0, 500);
    overlay::AddInt(kMove, "Deceleration (ms)", &iGFDecelMs.uValue.i, 0, 500);
}

// ---- combat ----

bool AttackOnPress() { return Strength(FG_MELEE) > 0.0f && iGFAttackOnPress.uValue.i != 0; }

static bool IsMeleeAttackGroup(int aiGroup) { return aiGroup >= 0x14 && aiGroup <= 0x1A; }

float AttackBlend(int aiGroup, float afDefault)
{
    // At least 12 ms: StartGroup treats a blend under 10 ms as "switch at once" and then leaves the previous
    // sequence playing next to the new one (only the game's skip-blend path clears it first), so the two would mix.
    bool bcast = aiGroup >= 0x22 && aiGroup <= 0x27;
    float fs = bcast ? Strength(FG_MAGIC) : IsMeleeAttackGroup(aiGroup) ? Strength(FG_MELEE) : 0.0f;
    if (fs <= 0.0f)
        return afDefault;
    int ims = bcast ? iGFCastBlendMs.uValue.i : iGFAttackBlendMs.uValue.i;
    float fblend = Toward(afDefault, (ims < 12 ? 12 : ims) / 1000.0f, fs);
    return fblend < 0.012f ? 0.012f : fblend;
}

float AttackPhaseMult(int aiGroup, int aiAction)
{
    float fs = IsMeleeAttackGroup(aiGroup) ? Strength(FG_MELEE) : 0.0f;
    if (fs <= 0.0f)
        return 1.0f;
    return Toward(1.0f, (aiAction == 0 ? iGFWindupSpeed.uValue.i : iGFRecoverySpeed.uValue.i) / 100.0f, fs);
}

float AnimTimeScale(const TESObjectREFR* apRef)
{
    if (!apRef)
        return 1.0f;
    double fNow = 0.0;
    for (const HitStop& h : s_akStops)
        if (h.pRef == apRef)
        {
            if (fNow == 0.0)
                fNow = Seconds();
            if (h.fUntil > fNow)
                return Toward(1.0f, iGFHitStopScale.uValue.i / 100.0f, Strength(FG_MELEE) > 0.0f ? Strength(FG_MELEE)
                                                                                                  : Strength(FG_MAGIC));
        }
    return 1.0f;
}

void OnMeleeHit(Actor* apAttacker, Actor* apTarget, bool abPower, bool abBlocked, bool abKilled, bool abTwoHanded)
{
    if (!On() || !apAttacker || !apTarget)
        return;
    bool bheavy = abPower || abTwoHanded || abKilled;
    float fs = Strength(FG_MELEE), fcam = Strength(FG_CAMERA);
    float fstop = iGFHitStopMs.uValue.i / 1000.0f * fs * (bheavy ? Toward(1.0f, iGFHitStopHeavy.uValue.i / 100.0f, fs) : 1.0f);
    if (abBlocked)
        fstop *= 0.6f;
    if (fstop > 0.0f)
    {
        double fUntil = Seconds() + fstop;
        StartStop(apAttacker, fUntil);
        StartStop(apTarget, fUntil);
    }
    bool bplayerHits = apAttacker == (Actor*)pPlayer, bplayerHit = apTarget == (Actor*)pPlayer;
    if ((bplayerHits || bplayerHit) && fcam > 0.0f)   // Camera Punch: its own group, also with Melee Feel off
    {
        float ftrauma = bplayerHit ? 0.45f : abBlocked ? 0.15f : bheavy ? 0.45f : 0.28f;
        s_fTrauma = Clamp01(s_fTrauma + ftrauma);
        if (bheavy && !abBlocked)
            s_fPunch = 1.0f, s_fPunchTenths = iGFFovPunch.uValue.i * fcam;
    }
    devtools::Event(devtools::EV_COMBAT, "feel hitstop=%.0fms heavy=%d blocked=%d trauma=%.2f melee=%.2f windup=%.3f camera=%.2f",
                    fstop * 1000.0f, (int)bheavy, (int)abBlocked, s_fTrauma, fs, AttackPhaseMult(0x14, 0), fcam);
}

void OnWeaponBounce(Actor* apAttacker)
{
    if (!On() || !apAttacker)
        return;
    float fstop = iGFHitStopMs.uValue.i / 1000.0f * 0.8f * Strength(FG_MELEE);
    if (fstop > 0.0f)
        StartStop(apAttacker, Seconds() + fstop);
    if (apAttacker == (Actor*)pPlayer && Strength(FG_CAMERA) > 0.0f)
        s_fTrauma = Clamp01(s_fTrauma + 0.3f);
    devtools::Event(devtools::EV_COMBAT, "feel bounce hitstop=%.0fms trauma=%.2f", fstop * 1000.0f, s_fTrauma);
}

bool FlinchForce(float afDamage, float& arForce)
{
    float fs = Strength(FG_MELEE);
    if (fs <= 0.0f || (iGFFlinchMin.uValue.i == 0 && iGFFlinchMax.uValue.i == 0))
        return false;
    float f = Clamp01(afDamage / 100.0f);
    arForce = Toward(arForce, iGFFlinchMin.uValue.i + (iGFFlinchMax.uValue.i - iGFFlinchMin.uValue.i) * f, fs);
    return true;
}

float KnockbackTime(float afGameTime)
{
    float fs = Strength(FG_MELEE);
    if (fs <= 0.0f || iGFKnockbackMs.uValue.i <= 0)
        return afGameTime;
    return Toward(afGameTime, iGFKnockbackMs.uValue.i / 1000.0f, fs);
}

// ---- magic ----

static bool IsCastGroup(int aiGroup) { return aiGroup >= 0x22 && aiGroup <= 0x27; }

float CastPhaseMult(int aiGroup, int aiAction)
{
    float fs = IsCastGroup(aiGroup) ? Strength(FG_MAGIC) : 0.0f;
    if (fs <= 0.0f)
        return 1.0f;
    return Toward(1.0f, (aiAction == 0 ? iGFCastWindupSpeed.uValue.i : iGFCastRecoverySpeed.uValue.i) / 100.0f, fs);
}

void NoteCastPress()
{
    if (Strength(FG_MAGIC) > 0.0f && iGFCastBufferMs.uValue.i > 0)
        s_fCastBuffered = Seconds();
}

bool TakeCastBuffer()
{
    float fs = Strength(FG_MAGIC);
    if (s_fCastBuffered < 0.0 || fs <= 0.0f)
        return false;
    bool bfresh = Seconds() - s_fCastBuffered <= iGFCastBufferMs.uValue.i * fs / 1000.0;
    s_fCastBuffered = -1.0;
    if (bfresh)
        devtools::Event(devtools::EV_COMBAT, "feel cast-buffer fired");
    return bfresh;
}

void ClearCastBuffer() { s_fCastBuffered = -1.0; }

void OnCastRelease(TESObjectREFR* apCaster)
{
    float fcam = Strength(FG_CAMERA);   // the cast kick and FOV pulse belong to Camera Punch
    if (fcam <= 0.0f || apCaster != (TESObjectREFR*)pPlayer)
        return;
    s_fTrauma = Clamp01(s_fTrauma + 0.22f * iGFCastKick.uValue.i / 100.0f * fcam);
    if (iGFCastFov.uValue.i > 0)
        s_fPunch = 1.0f, s_fPunchTenths = iGFCastFov.uValue.i * fcam;
}

float ProjectileSpeedMult(float afAge)
{
    float fs = Strength(FG_MAGIC);
    if (fs <= 0.0f)
        return 1.0f;
    float flaunch = Toward(1.0f, iGFProjLaunch.uValue.i / 100.0f, fs), fcruise = Toward(1.0f, iGFProjCruise.uValue.i / 100.0f, fs);
    float fease = (iGFProjEaseMs.uValue.i > 0 ? iGFProjEaseMs.uValue.i : 1) / 1000.0f;
    return fcruise + (flaunch - fcruise) * expf(-afAge / fease);
}

float ProjectileSpeedRatio(const void* apProjectile, float afAge)
{
    struct Entry
    {
        const void* p;
        float fAge, fMult;
    };
    static Entry s_akEntries[64];
    static int s_iNext;
    float fmult = ProjectileSpeedMult(afAge);
    // One entry per address. A younger age at a known address is a new projectile that reuses a deleted one's memory.
    for (Entry& e : s_akEntries)
        if (e.p == apProjectile)
        {
            float fratio = afAge >= e.fAge && e.fMult > 0.0f ? fmult / e.fMult : 1.0f;
            e.fAge = afAge, e.fMult = fmult;
            return fratio;
        }
    s_akEntries[s_iNext] = {apProjectile, afAge, fmult};
    s_iNext = (s_iNext + 1) % 64;
    return 1.0f;
}

void OnSpellHit(TESObjectREFR* apCaster, Actor* apTarget, const NiPoint3& arContact, const NiPoint3& arDir, float afMagnitude)
{
    if (!On() || !apTarget)
        return;
    float fmag = afMagnitude < 0.0f ? 0.0f : afMagnitude;
    float fs = Strength(FG_MAGIC), fcam = Strength(FG_CAMERA);
    float fstop = iGFSpellHitStopMs.uValue.i / 1000.0f * (fmag >= 20.0f ? 1.5f : 1.0f) * fs;
    if (fstop > 0.0f)
        StartStop(apTarget, Seconds() + fstop);
    float fflinch = iGFSpellFlinch.uValue.i * (0.4f + Clamp01(fmag / 25.0f) * 0.6f) * fs;
    bool bplayer = apTarget == (Actor*)pPlayer;
    float fknock = 0.0f;
    int iknockMag = iGFSpellKnockMag.uValue.i < 1 ? 1 : iGFSpellKnockMag.uValue.i;
    if (!bplayer && iGFSpellKnockForce.uValue.i > 0 && fmag >= iknockMag)
        fknock = iGFSpellKnockForce.uValue.i * (fmag / iknockMag > 2.0f ? 2.0f : fmag / iknockMag) * fs;
    if (fflinch > 0.0f || fknock > 0.0f)
        GameFeelSpellReaction(apTarget, arContact, arDir, fflinch, fknock);
    if (fcam > 0.0f && bplayer)
        s_fTrauma = Clamp01(s_fTrauma + 0.3f + Clamp01(fmag / 40.0f) * 0.3f);
    else if (fcam > 0.0f && apCaster == (TESObjectREFR*)pPlayer)
        s_fTrauma = Clamp01(s_fTrauma + 0.12f);
    devtools::Event(devtools::EV_COMBAT, "feel spell-hit target=%08X magnitude=%.0f hitstop=%.0fms flinch=%.0f knock=%.0f",
                    apTarget->GetFormID(), fmag, fstop * 1000.0f, fflinch, fknock);
}

// ---- movement ----

static void SmoothImpl(NiPoint3& arDelta, float afFrameTime, float afFallTime, bool abSwimming)
{
    // Landing: the fall ended this frame; the dip scales with how long the fall lasted.
    if (s_fLastFall > 0.15f && afFallTime <= 0.0f && !abSwimming && Strength(FG_MOVEMENT) > 0.0f)
        s_fDipVel -= Clamp01(s_fLastFall / 1.0f) * 60.0f + 25.0f;
    s_fLastFall = afFallTime;
    if (afFrameTime <= 0.0f)
        return;
    NiPoint3 ktarget(arDelta.x / afFrameTime, arDelta.y / afFrameTime, arDelta.z / afFrameTime);
    bool bgrounded = afFallTime <= 0.0f && !abSwimming;
    float fs = Strength(FG_MOVEMENT);
    if (fs <= 0.0f || !bgrounded || (iGFAccelMs.uValue.i <= 0 && iGFDecelMs.uValue.i <= 0))
    {
        s_kVelocity = ktarget;
        return;
    }
    float ftargetSpeed = sqrtf(ktarget.x * ktarget.x + ktarget.y * ktarget.y);
    float fcurSpeed = sqrtf(s_kVelocity.x * s_kVelocity.x + s_kVelocity.y * s_kVelocity.y);
    float ims = (ftargetSpeed >= fcurSpeed ? iGFAccelMs.uValue.i : iGFDecelMs.uValue.i) * fs;
    float fa = ims <= 0.0f ? 1.0f : 1.0f - expf(-afFrameTime * 1000.0f / ims);
    s_kVelocity.x += (ktarget.x - s_kVelocity.x) * fa;
    s_kVelocity.y += (ktarget.y - s_kVelocity.y) * fa;
    s_kVelocity.z = ktarget.z;
    arDelta.x = s_kVelocity.x * afFrameTime;
    arDelta.y = s_kVelocity.y * afFrameTime;
}

// Dev tools: how long a start reaches 90% of the target speed and a stop falls below 10% (events "feel ramp").
static void TraceRamp(float afTargetSpeed, float afSpeed)
{
#ifdef VIBLIVION_DEV_TOOLS
    static double s_fRampStart = -1.0;
    static float s_fLastTarget = 0.0f;
    static int s_iDir = 0;   // 1 speeding up, -1 slowing down
    if (s_fLastTarget < 10.0f && afTargetSpeed > 50.0f)
        s_fRampStart = Seconds(), s_iDir = 1;
    else if (s_fLastTarget > 50.0f && afTargetSpeed < 10.0f)
        s_fRampStart = Seconds(), s_iDir = -1;
    if (s_fRampStart >= 0.0 && ((s_iDir > 0 && afSpeed >= 0.9f * afTargetSpeed) || (s_iDir < 0 && afSpeed < 10.0f)))
    {
        devtools::Event(devtools::EV_COMBAT, "feel ramp %s ms=%.0f target=%.0f pack=%d view=%s maxbob=%.2f maxroll=%.2fdeg",
                        s_iDir > 0 ? "up" : "down", (Seconds() - s_fRampStart) * 1000.0,
                        s_iDir > 0 ? afTargetSpeed : s_fLastTarget, (int)On(), s_b3rd ? "3rd" : "1st", s_fMaxBob, s_fMaxRoll * 57.29578f);
        s_fMaxBob = s_fMaxRoll = 0.0f;
        s_fRampStart = -1.0;
    }
    if (afTargetSpeed > 50.0f || afTargetSpeed < 10.0f)
        s_fLastTarget = afTargetSpeed;
#endif
}

void SmoothPlayerVelocity(NiPoint3& arDelta, float afFrameTime, float afFallTime, bool abSwimming)
{
    float ftarget = afFrameTime > 0.0f ? sqrtf(arDelta.x * arDelta.x + arDelta.y * arDelta.y) / afFrameTime : 0.0f;
    SmoothImpl(arDelta, afFrameTime, afFallTime, abSwimming);
    if (afFrameTime > 0.0f && afFallTime <= 0.0f)
        TraceRamp(ftarget, sqrtf(arDelta.x * arDelta.x + arDelta.y * arDelta.y) / afFrameTime);
}

void ApplyCamera(bool ab3rdPerson, NiPoint3& arPos, NiMatrix3& arRot, float afBaseFov)
{
    // Step the state once per frame; UpdateCamera can run more than once in a frame.
    if (s_uiCameraFrame != GameFeelAccess::Frame())
    {
        s_uiCameraFrame = GameFeelAccess::Frame();
        s_b3rd = ab3rdPerson;
        float dt = appTimer.GetSeconds();
        if (dt < 0.0f || dt > 0.1f)
            dt = dt < 0.0f ? 0.0f : 0.1f;
        s_fShakeTime += dt;
        s_fTrauma = Clamp01(s_fTrauma - dt * 1.6f);
        s_fPunch = Clamp01(s_fPunch - dt / 0.18f);
        float fspeed = sqrtf(s_kVelocity.x * s_kVelocity.x + s_kVelocity.y * s_kVelocity.y);
        s_fStepPhase += fspeed * dt / (float)(iGFStepLength.uValue.i > 10 ? iGFStepLength.uValue.i : 10);
        if (s_fStepPhase > 1000.0f)
            s_fStepPhase -= 1000.0f;
        float fbobTarget = Clamp01(fspeed / 150.0f);
        s_fBobWeight += (fbobTarget - s_fBobWeight) * Clamp01(dt * 8.0f);
        float fmove = Strength(FG_MOVEMENT), fcam = Strength(FG_CAMERA);
        float frollTarget = -Clamp01(fabsf(s_kVelocity.x) / 300.0f) * (s_kVelocity.x < 0.0f ? -1.0f : 1.0f)
                            * iGFStrafeRoll.uValue.i * 0.1f * fmove;
        s_fRoll += (frollTarget - s_fRoll) * Clamp01(dt * 6.0f);
        // The landing dip: a damped spring back to 0.
        s_fDipVel += (-s_fDip * 220.0f - s_fDipVel * 22.0f) * dt;
        s_fDip += s_fDipVel * dt * iGFLandingDip.uValue.i / 100.0f * fmove;

        float fshake = s_fTrauma * s_fTrauma * iGFShake.uValue.i / 100.0f * fcam;
        const float kDeg = 0.017453292f;
        float t = s_fShakeTime * 9.0f;
        s_afCamAngles[0] = fshake * 1.6f * kDeg * Noise(t, 1.0f);
        s_afCamAngles[1] = fshake * 1.6f * kDeg * Noise(t, 5.0f);
        s_afCamAngles[2] = fshake * 2.5f * kDeg * Noise(t, 9.0f) + s_fRoll * kDeg;
        s_kCamOffset = NiPoint3::ZERO;
        if (!ab3rdPerson)
        {
            float fbob = s_fBobWeight * iGFHeadBob.uValue.i / 100.0f * fmove;
            float fp = s_fStepPhase * 3.1415927f;
            s_kCamOffset.z = -fbob * 1.3f * (1.0f - cosf(2.0f * fp)) * 0.5f;
            s_kCamOffset.x = fbob * 0.7f * sinf(fp);
            s_afCamAngles[0] += -fbob * 0.25f * kDeg * sinf(2.0f * fp);
        }
        s_kCamOffset.z += s_fDip;
        if (On())
        {
            s_fMaxBob = fabsf(s_kCamOffset.z) > s_fMaxBob ? fabsf(s_kCamOffset.z) : s_fMaxBob;
            s_fMaxRoll = fabsf(s_afCamAngles[2]) > s_fMaxRoll ? fabsf(s_afCamAngles[2]) : s_fMaxRoll;
        }
    }
    if (!On())
    {
        if (s_bPunchApplied && GameFeelAccess::World())
            GameFeelAccess::World()->SetCameraFOV(afBaseFov, false);
        s_bPunchApplied = false;
        return;
    }
    // Offsets in camera space: the world camera looks down its local y, x right, z up.
    NiMatrix3 kPitch, kYaw, kRoll;
    kPitch.MakeXRotation(s_afCamAngles[0]);
    kYaw.MakeZRotation(s_afCamAngles[1]);
    kRoll.MakeYRotation(s_afCamAngles[2]);
    arPos = arPos + arRot * s_kCamOffset;
    arRot = arRot * kYaw * kPitch * kRoll;
    // FOV punch: a quick widening that eases back (smoothstep of the envelope).
    if (GameFeelAccess::World())
    {
        float fp = s_fPunch * s_fPunch * (3.0f - 2.0f * s_fPunch);
        if (fp > 0.0f && s_fPunchTenths > 0.0f)
        {
            GameFeelAccess::World()->SetCameraFOV(afBaseFov + fp * s_fPunchTenths * 0.1f, false);
            s_bPunchApplied = true;
        }
        else if (s_bPunchApplied)
        {
            GameFeelAccess::World()->SetCameraFOV(afBaseFov, false);
            s_bPunchApplied = false;
        }
    }
}
}  // namespace GameFeel
