// Player options: the feature registry and Original Oblivion (see PlayerOptions.h).
//
// Inventory (task 1.2): every SettingT the fork adds against upstream (`git diff upstream/main...HEAD`), and where it
// went. Members are forced to vanilla by Original Oblivion; "gated" settings are fine values that only take effect
// through their feature's switch, so the switch alone makes them vanilla.
//   Graphics features and their members:
//     enhancedLighting  bReplaceSLS, bReplaceLand, bReplaceParallax, bReplaceSkin, bReplaceVegetation
//     enhancedWater     bReplaceWater, iWaterStyle; gated: iWaterOctave2/3, iWaterOctaveAngle, iWaterVariation*,
//                       iWaterRoughness*, iWaterGlint, iWaterFoam*, iWaterHexCell
//     sunShadows        iSunShadowQuality; gated: iSunShadowDistance, iSunShadowSoftness
//     pointShadows      iPointShadowQuality; gated: iPointShadowSoftness
//     twoSidedShadows   bShadowTwoSided
//     contactShadows    iContactShadowStrength; gated: iContactShadowLength, iContactShadowThickness
//     ao                iSSAOStrength; gated: iSSAORadius, iSSAOQuality, iSSAOFadeDistance
//     skyAmbient        iSkyAmbientStrength; gated: iSkyAmbientBounce, iSkyAmbientContrast, iSkyAmbientInterior
//     volumetric        iVolumetricQuality, iVolumetricDensity (strength); gated: iVolumetricScattering,
//                       iVolumetricLocalLights, iVolumetricAnisotropy, bVolumetricTemporal
//     sunShafts         iSunShafts; gated: iSunShaftLength, iSunShaftSamples
//     heightFog         iHeightFogDensity; gated: iHeightFogBase, iHeightFogFalloff, iHeightFogSky
//     ssr               iSSR; gated: iSSRQuality
//     postAA            iPostAA
//     sharpening        iSharpen
//     colorGrading      bColorGrading; gated: sColorLUT, iColorLUTAmount, iGrade*
//     vignette          iVignette; gated: iVignetteRadius
//     filmGrain         iFilmGrain
//     chromatic         iChromaticAberration
//     dof               iDOF; gated: iDOFStrength, iDOFAperture, iDOFDialogueRange
//     tonemapping       iTonemap, iTonemapExposure; gated: iTonemapWhite
//     bloomStyle        iBloom; gated: iBloomThreshold, iBloomIntensity, iBloomRadius
//   Gameplay features (GameFeel.cpp, HitReaction.cpp, WeaponSweep.cpp), each with iGFEnabled as a member:
//     melee             iGFMelee, iGFMeleeStrength; tuned: iGFAttackOnPress, iGFAttackBlendMs, iGFWindupSpeed,
//                       iGFRecoverySpeed, iGFHitStop*, iGFFlinch*, iGFKnockbackMs
//     hitReactions      iGFHREnabled, iGFHRStrength; tuned: the other iGFHR* values
//     weaponSweep       iGFSweep; tuned: iGFSweepShields, iGFSweepWalls, iGFSweepBody, iGFSweepLength,
//                       iGFSweepTrailMs, iGFSweepLeadMs, iGFSweepTargets, iGFSweepRadius, iGFKillDelayMs,
//                       iGFKillImpulse
//     magic             iGFMagic, iGFMagicStrength; tuned: iGFCast* (but iGFCastKick, iGFCastFov), iGFProj*,
//                       iGFSpell*
//     movement          iGFMovement, iGFMovementStrength; tuned: iGFHeadBob, iGFStepLength, iGFStrafeRoll,
//                       iGFLandingDip, iGFAccelMs, iGFDecelMs
//     camera            iGFCamera, iGFCameraStrength; tuned: iGFShake, iGFFovPunch, iGFCastKick, iGFCastFov
//   Not registered: debug views and logs (iDOFDebug, iDepthPyramidDebug, iDepthPyramidLevel, iLightDebugLog,
//   iPointShadowDebug, iProbeView, iReplaceCompare, iSSRDebug, iSkyAmbientDebug, iSunShadowDebug, iSunShaftDebug,
//   iVolumetricDebug, iVolumetricDebugSlice, bContactShadowDebug, bFrameDataDebug, bSSAODebug, bShaderUsageLog), the
//   harness keys (General:fHarnessMaxRunTime, General:bAlwaysActive), and this file's own keys
//   (General:bOriginalOblivion, Display:iPresetTier, Display:iPresetVersion).
#include "Oblivion/Misc/PlayerOptions.h"

#include "RHI/DebugOverlay.h"
#include "TESShared/Settings/XINISetting.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

SettingT<INISettingCollection> bOriginalOblivion("bOriginalOblivion:General", false);
// The first-start quality preset (VideoMenu::FirstStartPreset): 0 not chosen yet, 1-4 Low to Ultra, 5 Custom (an ini
// from before this change, kept); the version of the preset table that last wrote the values.
SettingT<INISettingCollection> iPresetTier("iPresetTier:Display", 0);
SettingT<INISettingCollection> iPresetVersion("iPresetVersion:Display", 0);

namespace PlayerOptions
{
const char* const kpForcedReason = "Original Oblivion is on.";

namespace
{
#define MEMBERS(name) static const Member name[]
#define FEATURE(id, group, label, sw, strength, members) \
    { id, group, label, sw, strength, members, sizeof(members) / sizeof(members[0]), false }
#define FEATURE_OFF(id, group, label, sw, members) \
    { id, group, label, sw, 0, members, sizeof(members) / sizeof(members[0]), true }

// ---- graphics ----
MEMBERS(kaEnhancedLighting) = { { "bReplaceSLS:Display", 0 }, { "bReplaceLand:Display", 0 },
    { "bReplaceParallax:Display", 0 }, { "bReplaceSkin:Display", 0 }, { "bReplaceVegetation:Display", 0 } };
MEMBERS(kaEnhancedWater) = { { "bReplaceWater:Display", 0 }, { "iWaterStyle:Display", 0 } };
MEMBERS(kaSunShadows) = { { "iSunShadowQuality:Display", 0 } };
MEMBERS(kaPointShadows) = { { "iPointShadowQuality:Display", 0 } };
MEMBERS(kaTwoSided) = { { "bShadowTwoSided:Display", 0 } };
MEMBERS(kaContact) = { { "iContactShadowStrength:Display", 0 } };
MEMBERS(kaAO) = { { "iSSAOStrength:Display", 0 } };
MEMBERS(kaSkyAmbient) = { { "iSkyAmbientStrength:Display", 0 } };
MEMBERS(kaVolumetric) = { { "iVolumetricQuality:Display", 0 }, { "iVolumetricDensity:Display", 0 } };
MEMBERS(kaSunShafts) = { { "iSunShafts:Display", 0 } };
MEMBERS(kaHeightFog) = { { "iHeightFogDensity:Display", 0 } };
MEMBERS(kaSSR) = { { "iSSR:Display", 0 } };
MEMBERS(kaPostAA) = { { "iPostAA:Display", 0 } };
MEMBERS(kaSharpen) = { { "iSharpen:Display", 0 } };
MEMBERS(kaGrading) = { { "bColorGrading:Display", 0 } };
MEMBERS(kaVignette) = { { "iVignette:Display", 0 } };
MEMBERS(kaGrain) = { { "iFilmGrain:Display", 0 } };
MEMBERS(kaChromatic) = { { "iChromaticAberration:Display", 0 } };
MEMBERS(kaDOF) = { { "iDOF:Display", 0 } };
MEMBERS(kaTonemap) = { { "iTonemap:Display", 0 }, { "iTonemapExposure:Display", 0 } };
MEMBERS(kaBloom) = { { "iBloom:Display", 0 } };
// ---- gameplay ----
MEMBERS(kaMelee) = { { "iGFMelee:GameFeel", 0 }, { "iGFMeleeStrength:GameFeel", 0 }, { "iGFEnabled:GameFeel", 0 } };
MEMBERS(kaHitReactions) = { { "iGFHREnabled:GameFeel", 0 }, { "iGFHRStrength:GameFeel", 0 },
    { "iGFEnabled:GameFeel", 0 } };
MEMBERS(kaSweep) = { { "iGFSweep:GameFeel", 0 }, { "iGFEnabled:GameFeel", 0 } };
MEMBERS(kaMagic) = { { "iGFMagic:GameFeel", 0 }, { "iGFMagicStrength:GameFeel", 0 }, { "iGFEnabled:GameFeel", 0 } };
MEMBERS(kaMovement) = { { "iGFMovement:GameFeel", 0 }, { "iGFMovementStrength:GameFeel", 0 },
    { "iGFEnabled:GameFeel", 0 } };
MEMBERS(kaCamera) = { { "iGFCamera:GameFeel", 0 }, { "iGFCameraStrength:GameFeel", 0 }, { "iGFEnabled:GameFeel", 0 } };

const Feature kaFeatures[] = {
    FEATURE("enhancedLighting", GROUP_GRAPHICS, "Enhanced Lighting", "bReplaceSLS:Display", 0, kaEnhancedLighting),
    FEATURE("enhancedWater", GROUP_GRAPHICS, "Enhanced Water", "bReplaceWater:Display", 0, kaEnhancedWater),
    FEATURE("sunShadows", GROUP_GRAPHICS, "Sun Shadows", "iSunShadowQuality:Display", 0, kaSunShadows),
    FEATURE("pointShadows", GROUP_GRAPHICS, "Point-Light Shadows", "iPointShadowQuality:Display", 0, kaPointShadows),
    FEATURE("twoSidedShadows", GROUP_GRAPHICS, "Two-Sided Shadows", "bShadowTwoSided:Display", 0, kaTwoSided),
    FEATURE("contactShadows", GROUP_GRAPHICS, "Contact Shadows", "iContactShadowStrength:Display", 0, kaContact),
    FEATURE("ao", GROUP_GRAPHICS, "Ambient Occlusion", "iSSAOStrength:Display", 0, kaAO),
    FEATURE("skyAmbient", GROUP_GRAPHICS, "Sky Ambient", "iSkyAmbientStrength:Display", 0, kaSkyAmbient),
    FEATURE("volumetric", GROUP_GRAPHICS, "Volumetric Lighting", "iVolumetricQuality:Display",
        "iVolumetricDensity:Display", kaVolumetric),
    FEATURE_OFF("sunShafts", GROUP_GRAPHICS, "Sun Shafts", "iSunShafts:Display", kaSunShafts),
    FEATURE("heightFog", GROUP_GRAPHICS, "Height Fog", "iHeightFogDensity:Display", 0, kaHeightFog),
    FEATURE("ssr", GROUP_GRAPHICS, "Screen-Space Reflections", "iSSR:Display", 0, kaSSR),
    FEATURE("postAA", GROUP_GRAPHICS, "Anti-Aliasing", "iPostAA:Display", 0, kaPostAA),
    FEATURE("sharpening", GROUP_GRAPHICS, "Sharpening", "iSharpen:Display", 0, kaSharpen),
    FEATURE("colorGrading", GROUP_GRAPHICS, "Color Grading", "bColorGrading:Display", 0, kaGrading),
    FEATURE("vignette", GROUP_GRAPHICS, "Vignette", "iVignette:Display", 0, kaVignette),
    FEATURE("filmGrain", GROUP_GRAPHICS, "Film Grain", "iFilmGrain:Display", 0, kaGrain),
    FEATURE_OFF("chromatic", GROUP_GRAPHICS, "Chromatic Aberration", "iChromaticAberration:Display", kaChromatic),
    FEATURE("dof", GROUP_GRAPHICS, "Depth of Field", "iDOF:Display", 0, kaDOF),
    FEATURE_OFF("tonemapping", GROUP_GRAPHICS, "Tonemapping", "iTonemap:Display", kaTonemap),
    FEATURE("bloomStyle", GROUP_GRAPHICS, "Bloom Style", "iBloom:Display", 0, kaBloom),
    FEATURE("melee", GROUP_GAMEPLAY, "Melee Feel", "iGFMelee:GameFeel", "iGFMeleeStrength:GameFeel", kaMelee),
    FEATURE("hitReactions", GROUP_GAMEPLAY, "Hit Reactions", "iGFHREnabled:GameFeel", "iGFHRStrength:GameFeel",
        kaHitReactions),
    FEATURE("weaponSweep", GROUP_GAMEPLAY, "Weapon Sweep", "iGFSweep:GameFeel", 0, kaSweep),
    FEATURE("magic", GROUP_GAMEPLAY, "Magic Feel", "iGFMagic:GameFeel", "iGFMagicStrength:GameFeel", kaMagic),
    FEATURE("movement", GROUP_GAMEPLAY, "Movement Feel", "iGFMovement:GameFeel", "iGFMovementStrength:GameFeel",
        kaMovement),
    FEATURE("camera", GROUP_GAMEPLAY, "Camera Punch", "iGFCamera:GameFeel", "iGFCameraStrength:GameFeel", kaCamera),
};
const UInt32 kuiFeatures = sizeof(kaFeatures) / sizeof(kaFeatures[0]);

// The distinct member settings (iGFEnabled belongs to every gameplay feature but is swapped once).
const UInt32 kuiMaxSlots = 64;
struct Slot
{
    const char* pKey;
    Setting* pSetting;
    SInt32 iVanilla;
    SInt32 iStored;    // the player's value while the switch is on
    SInt32 iDefault;   // the code default, noted before the ini is read
};
Slot s_aSlots[kuiMaxSlots];
UInt32 s_uiSlots;
bool s_bResolved;
bool s_bDefaultsNoted;
bool s_bOn;            // the swap is in place (follows bOriginalOblivion)
bool s_bWriting;       // between BeforeIniWrite and AfterIniWrite
bool s_bIniFromBefore; // the ini had the port's keys but no preset tier: written by a build from before this change

void ResolveAll()
{
    if (s_bResolved)
        return;
    s_bResolved = true;
    for (UInt32 i = 0; i < kuiFeatures; i++)
        for (UInt32 j = 0; j < kaFeatures[i].uiMembers; j++)
        {
            const Member& m = kaFeatures[i].paMembers[j];
            bool bHave = false;
            for (UInt32 k = 0; k < s_uiSlots; k++)
                bHave |= !_stricmp(s_aSlots[k].pKey, m.pKey);
            if (bHave || s_uiSlots == kuiMaxSlots)
                continue;
            Slot& s = s_aSlots[s_uiSlots++];
            s.pKey = m.pKey;
            s.pSetting = Resolve(m.pKey);
            s.iVanilla = m.iVanilla;
            s.iStored = s.iDefault = s.pSetting ? ValueOf(s.pSetting) : 0;
        }
}

Slot* SlotOf(const void* apValue)
{
    ResolveAll();
    for (UInt32 i = 0; i < s_uiSlots; i++)
    {
        Setting* p = s_aSlots[i].pSetting;
        if (p && (apValue == p || apValue == &p->uValue))
            return &s_aSlots[i];
    }
    return 0;
}

void SwapOn()
{
    for (UInt32 i = 0; i < s_uiSlots; i++)
    {
        Slot& s = s_aSlots[i];
        if (s.pSetting)
        {
            s.iStored = ValueOf(s.pSetting);
            SetValueOf(s.pSetting, s.iVanilla);
        }
    }
}

void SwapOff()
{
    for (UInt32 i = 0; i < s_uiSlots; i++)
        if (s_aSlots[i].pSetting)
            SetValueOf(s_aSlots[i].pSetting, s_aSlots[i].iStored);
}
}

UInt32 Count() { return kuiFeatures; }
const Feature& Get(UInt32 auiIndex) { return kaFeatures[auiIndex < kuiFeatures ? auiIndex : 0]; }

const Feature* Find(const char* apId)
{
    for (UInt32 i = 0; i < kuiFeatures; i++)
        if (!_stricmp(kaFeatures[i].pId, apId))
            return &kaFeatures[i];
    return 0;
}

Setting* Resolve(const char* apKey) { return SettingT<INISettingCollection>::stCollection.GetPtr(apKey); }

SInt32 ValueOf(const Setting* apSetting)
{
    switch (apSetting->pKey[0])
    {
    case 'b':
        return apSetting->uValue.b ? 1 : 0;
    case 'f':
        return (SInt32)apSetting->uValue.f;
    default:
        return apSetting->uValue.i;
    }
}

void SetValueOf(Setting* apSetting, SInt32 aiValue)
{
    switch (apSetting->pKey[0])
    {
    case 'b':
        apSetting->uValue.b = aiValue != 0;
        break;
    case 'f':
        apSetting->uValue.f = (float)aiValue;
        break;
    default:
        apSetting->uValue.i = aiValue;
        break;
    }
}

void BeforeIniLoad()
{
    s_bDefaultsNoted = true;
    ResolveAll();   // notes each member's code default
}

void AfterIniLoad()
{
    ResolveAll();
    const char* pIni = SettingT<INISettingCollection>::stCollection.pSettingFile;
    char acRaw[16];
    bool bTier = GetPrivateProfileStringA("Display", "iPresetTier", "", acRaw, sizeof(acRaw), pIni) > 0;
    bool bPort = GetPrivateProfileStringA("Display", "iSSAOStrength", "", acRaw, sizeof(acRaw), pIni) > 0;
    s_bIniFromBefore = !bTier && bPort;
    if (bOriginalOblivion.uValue.b && !s_bOn)
    {
        SwapOn();
        s_bOn = true;
    }
    overlay::SetForced(IsForced, "Original Oblivion");
    fprintf(stderr, "player options: %u features, Original Oblivion %s\n", kuiFeatures, s_bOn ? "on" : "off");
}

bool OriginalOn() { return bOriginalOblivion.uValue.b; }

bool IniFromBefore() { return s_bIniFromBefore; }

void SetOriginal(bool abOn)
{
    bOriginalOblivion.uValue.b = abOn;
    Tick();
}

void Tick()
{
    ResolveAll();
    bool bWant = bOriginalOblivion.uValue.b;
    if (bWant != s_bOn)
    {
        if (bWant)
            SwapOn();
        else
            SwapOff();
        s_bOn = bWant;
        return;
    }
    if (!s_bOn || s_bWriting)
        return;
    for (UInt32 i = 0; i < s_uiSlots; i++)
    {
        Slot& s = s_aSlots[i];
        if (s.pSetting)
        {
            SInt32 v = ValueOf(s.pSetting);
            if (v != s.iVanilla)   // written since (F10, vibctl, the console): it is the player's new choice
            {
                s.iStored = v;
                SetValueOf(s.pSetting, s.iVanilla);
            }
        }
    }
}

void BeforeIniWrite()
{
    Tick();
    if (!s_bOn)
        return;
    s_bWriting = true;
    for (UInt32 i = 0; i < s_uiSlots; i++)
        if (s_aSlots[i].pSetting)
            SetValueOf(s_aSlots[i].pSetting, s_aSlots[i].iStored);
}

void AfterIniWrite()
{
    if (!s_bWriting)
        return;
    s_bWriting = false;
    for (UInt32 i = 0; i < s_uiSlots; i++)
        if (s_aSlots[i].pSetting)
            SetValueOf(s_aSlots[i].pSetting, s_aSlots[i].iVanilla);
}

bool IsMember(const void* apValue) { return SlotOf(apValue) != 0; }

bool IsForced(const void* apValue) { return s_bOn && SlotOf(apValue) != 0; }

bool StoredValue(const Setting* apSetting, SInt32& arValue)
{
    Slot* s = SlotOf(apSetting);
    if (!s)
        return false;
    arValue = s_bOn ? s->iStored : ValueOf(apSetting);
    return true;
}

bool CodeDefault(const char* apKey, SInt32& arValue)
{
    ResolveAll();
    for (UInt32 i = 0; i < s_uiSlots; i++)
        if (!_stricmp(s_aSlots[i].pKey, apKey))
        {
            arValue = s_aSlots[i].iDefault;
            return s_bDefaultsNoted;
        }
    return false;
}

const char* SelfCheckRegistry()
{
    static char s_acFail[160];
    ResolveAll();
    if (s_uiSlots == kuiMaxSlots)
        return "more members than slots";
    for (UInt32 i = 0; i < s_uiSlots; i++)
        if (!s_aSlots[i].pSetting)
        {
            snprintf(s_acFail, sizeof(s_acFail), "member %s has no setting", s_aSlots[i].pKey);
            return s_acFail;
        }
    for (UInt32 i = 0; i < kuiFeatures; i++)
    {
        const Feature& f = kaFeatures[i];
        bool bSwitch = false, bStrength = !f.pStrength;
        for (UInt32 j = 0; j < f.uiMembers; j++)
        {
            bSwitch |= !_stricmp(f.paMembers[j].pKey, f.pSwitch);
            bStrength |= f.pStrength && !_stricmp(f.paMembers[j].pKey, f.pStrength);
        }
        if (!bSwitch || !bStrength)
        {
            snprintf(s_acFail, sizeof(s_acFail), "%s: its %s has no vanilla value", f.pId,
                bSwitch ? "strength" : "switch");
            return s_acFail;
        }
        for (UInt32 k = 0; k < i; k++)
            if (!_stricmp(kaFeatures[k].pId, f.pId) || !_stricmp(kaFeatures[k].pLabel, f.pLabel))
            {
                snprintf(s_acFail, sizeof(s_acFail), "%s registered twice", f.pId);
                return s_acFail;
            }
    }
    return 0;
}
}
