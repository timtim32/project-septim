// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicFogProjectile.cpp).
#include "Oblivion/Misc/GameFeel.h"
#include "DevTools/DevTools.h"
#include "TESShared/TES.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysSpawnModifier.h"
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <intrin.h>
#include <math.h>
#include "Oblivion/AI/BaseProcess.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/bhkCharacterListenerSpell.h"
#include "Oblivion/Magic/MagicBallProjectile.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicFogProjectile.h"
#include "Oblivion/Magic/MagicLight.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicProjectile.inl"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESSound.h"
#include "TESShared/GlobalFunc.h"

// FUNCTION PC1.2.1 0x0069C0D0 XB1.2.1 ? PC1.2 0x0069BA30 PC1.1 0x00684680 PC1.0 0x00684990 XB1.0 ?.
MagicFogProjectile::MagicFogProjectile()
{
    pSound = 0;
    pLight = 0;
    pTargetList = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069C600 XB1.2.1 0x82458488 PC1.2 0x0069BF60 PC1.1 0x00684A40 PC1.0 0x00684D50 XB1.0 ?.
bool MagicFogProjectile::IsActive()
{
    return eState != 1 && !GetDelete();
}

// FUNCTION PC1.2.1 0x0069C980 XB1.2.1 0x82457128 PC1.2 0x0069C2E0 PC1.1 0x006855D0 PC1.0 0x006858E0 XB1.0 ?.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069C6C0 XB1.2.1 0x824588C0 PC1.2 0x0069C020 PC1.1 0x00684B00 PC1.0 0x00684E10 XB1.0 ?.
UInt16 MagicFogProjectile::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = MagicProjectile::GetSaveSize(aiFlags) + 0x14;
    if (eState == 1)
        isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
    {
        isize += 6;
        for (SpellTarget* plist = pTargetList; plist; plist = plist->pNext)
            isize += 5;
    }
    return isize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069CC80 XB1.2.1 0x824582A8 PC1.2 0x0069C5E0 PC1.1 0x00685170 PC1.0 0x00685480 XB1.0 ?.
void MagicFogProjectile::Collide(NiPoint3 aContactPoint, bhkRigidBody* apTargetBody, TESObjectREFR* apCollidee, bool abFizzle)
{
    devtools::Event(devtools::EV_COMBAT, "proj-hit kind=fog target=%08X at=%.0f,%.0f,%.0f fizzle=%d", apCollidee ? apCollidee->GetFormID() : 0,
                    aContactPoint.x, aContactPoint.y, aContactPoint.z, (int)abFizzle);
    {
        CFilter info = GetCharController()->GetCollisionFilter();
        CFilter filterInfo(info.iFilter | 0x4000);
        bhkCharacterController* controller = GetCharController();
        bhkWorldObject* worldObject = (bhkWorldObject*)(bhkShapePhantom*)controller->GetShapePhantom();
        if (controller->GetShapePhantom())
        {
            worldObject->SetCollisionFilter(filterInfo);
            worldObject->UpdateCFilter();
        }
    }
    float fpower = (fProjectileDuration - fAge) / fProjectileDuration;
    eState = MagicFogProjectile::FOG_STATE_PERSISTANT;
    if (!abFizzle && fpower > 0.0f)
    {
        MagicItem* item = GetSpell();
        MagicCaster* caster = GetCaster();
        caster->FindTargets(item, GetParentCell(), GetLocationOnReference(), this, apCollidee, 0, fpower, 1.0f);
        // Game feel: a hostile fog projectile hitting an actor reacts at the contact point, along its flight.
        if (apCollidee && apCollidee->IsActor() && GetDominantEffect() && GetDominantEffect()->IsHostile() && Get3D())
            GameFeel::OnSpellHit(caster ? caster->GetCasterStatsObject() : 0, (Actor*)apCollidee, aContactPoint,
                                 Get3D()->GetWorldRotate() * NiPoint3::UNIT_Y, (float)GetDominantEffect()->GetMagnitude());
    }
    AudioManager* paudioManager = appMain->GetAudioManager();
    if (paudioManager && GetAVEffect()->GetAreaSound() && !abFizzle)
    {
        UInt32 soundID = GetAVEffect()->GetAreaSound()->GetFormID();
        TESGameSoundHandle* psoundHand = paudioManager->GetSoundHandle(soundID, 0x102, 1);
        if (psoundHand)
        {
            NiPoint3 loc = GetLocationOnReference();
            psoundHand->SetPosition(loc.x, loc.y, loc.z);
            psoundHand->Play(0);
            delete psoundHand;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069C620 XB1.2.1 0x824584B8 PC1.2 0x0069BF80 PC1.1 0x00684A60 PC1.0 0x00684D70 XB1.0 ?.
bool MagicFogProjectile::CheckAddTarget(MagicTarget* apSpellTarget, ActiveEffect* apEffect)
{
    if (!apSpellTarget || !apEffect)
        return false;
    if (apEffect->GetSpell() != GetSpell())
        return true;
    TESObjectREFR* ptarget = apSpellTarget->GetTargetStatsObject();
    EffectItem* peffect = apEffect->GetEffectItem();
    for (SpellTarget* plist = pTargetList; plist; plist = plist->pNext)
    {
        if (plist->pTarget == ptarget && plist->pEffect == peffect)
            return false;
    }
    SpellTarget* pnewEntry = new SpellTarget(ptarget, peffect, pTargetList);
    pTargetList = pnewEntry;
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069C710 XB1.2.1 0x82458958 PC1.2 0x0069C070 PC1.1 0x00684B50 PC1.0 0x00684E60 XB1.0 ?.
void MagicFogProjectile::SaveGame(UInt32 aiFlags)
{
    MagicProjectile::SaveGame(aiFlags);
    SaveGameData(&fAge, 4);
    SaveGameData(&fSpeed, 4);
    SaveGameData(&fProjectileDuration, 4);
    pSaveLoadGame->SaveGameData(&eState, 4);
    SaveGameData(&fScale, 4);
    if (eState == 1)
    {
        float ffadeTimer = 0.0f;
        if (pLight)
            ffadeTimer = pLight->GetFadeTimer();
        SaveGameData(&ffadeTimer, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
    {
        SaveGameData(&fProjectileArea, 4);
        UInt16 icount = 0;
        UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
        SaveGameData(&icount, 2);
        UInt32 itargetID;
        for (SpellTarget* plist = pTargetList; plist; plist = plist->pNext)
        {
            itargetID = 0;
            if (plist->pTarget)
                itargetID = plist->pTarget->GetFormID();
            SaveNumericID(&itargetID, 4);
            UInt8 ceffectItemIndex = 0;
            if (GetSpell() && plist->pEffect)
                ceffectItemIndex = GetSpell()->GetEffectItemIndex(plist->pEffect);
            SaveGameData(&ceffectItemIndex, 1);
            icount++;
        }
        *pcount = icount;
#ifdef XENON  // saves are little-endian
        NiEndian::Swap16((char*)pcount, 1);
#endif
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069C100 XB1.2.1 0x82457540 PC1.2 0x0069BA60 PC1.1 0x006846B0 PC1.0 0x006849C0 XB1.0 ?.
void MagicFogProjectile::ClearTargetList()
{
    while (pTargetList)
    {
        SpellTarget* target = pTargetList;
        pTargetList = target->pNext;
        delete target;
    }
    pTargetList = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069C850 XB1.2.1 0x82458B38 PC1.2 0x0069C1B0 PC1.1 0x00684C90 PC1.0 0x00684FA0 XB1.0 ?.
void MagicFogProjectile::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    ClearTargetList();
    InitHavok();
    MagicProjectile::LoadGame(aiFlags, aiCurrentFlags);
    LoadGameData(&fAge, 4);
    LoadGameData(&fSpeed, 4);
    LoadGameData(&fProjectileDuration, 4);
    pSaveLoadGame->LoadGameData(&eState, 4);
    LoadGameData(&fScale, 4);
    if (eState == 1)
    {
        UInt32 uiLightID;
        LoadGameData(&uiLightID, 4);
        pLight = (MagicLight*)(uintptr_t)uiLightID;
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
    {
        LoadGameData(&fProjectileArea, 4);
        UInt16 icount;
        LoadGameData(&icount, 2);
        for (UInt32 i = 0; i < icount; i++)
        {
            UInt32 itargetID;
            LoadNumericID(&itargetID, 4);
            UInt8 ceffectItemIndex;
            LoadGameData(&ceffectItemIndex, 1);
            SpellTarget* pnewEntry = new SpellTarget((TESObjectREFR*)(uintptr_t)itargetID, (EffectItem*)ceffectItemIndex, pTargetList);
            pTargetList = pnewEntry;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069CDF0 XB1.2.1 0x82458CF0 PC1.2 0x0069C9E0 PC1.1 0x006852B0 PC1.0 0x006855C0 XB1.0 ?.
void MagicFogProjectile::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    MagicProjectile::InitLoadGame(aiFlags, aiOldFlags);
    Init3D();
    GetParentCell()->AddReference(this);
    if (eState != 1 && GetAVEffect()->GetBoltSound())
    {
        EffectSetting* effect = GetAVEffect();
        UInt32 isoundFileID = effect->GetBoltSound()->GetFormID();
        if (pSound)
        {
            delete pSound;
            pSound = 0;
        }
        pSound = PlaySoundA(isoundFileID, 1, 0x102, 1);
    }
    // The save stores the fade timer's float bits in the light pointer slot.
    float ffadeTimer;
    memcpy(&ffadeTimer, &pLight, sizeof(ffadeTimer));
    pLight = 0;
    if (Get3D() && GetAVEffect()->GetLight())
    {
        pLight = new MagicLight(GetAVEffect()->GetLight()->GetFormID(), Get3D());
        if (pLight)
        {
            pLight->Fade(false, fProjectileDuration);
            pLight->SetFadeTimer(ffadeTimer);
        }
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
    {
        for (SpellTarget* plist = pTargetList; plist; plist = plist->pNext)
        {
            UInt32 itargetID = (UInt32)(uintptr_t)plist->pTarget;
            UInt8 ceffectItemIndex = (UInt8)(UInt32)(uintptr_t)plist->pEffect;
            if (itargetID)
                plist->pTarget = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(itargetID));
            if (GetSpell())
                plist->pEffect = GetSpell()->GetEffectItemByIndex(ceffectItemIndex);
        }
    }
}

// Next free collision group.
// GLOBAL PC1.2.1 0x00B38118 XB1.2.1 ? PC1.2 0x00B38118 PC1.1 0x00AF7460 PC1.0 0x00ADE310 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTrackingMultFog;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069CFB0 XB1.2.1 0x82458F28 PC1.2 0x0069CBA0 PC1.1 0x00685460 PC1.0 0x00685770 XB1.0 ?.
void MagicFogProjectile::FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    MobileObject::FinishInitLoadGame(aiFlags, aiOldFlags);
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
    {
        UInt32 igroup;
        MagicCaster* caster = GetCaster();
        TESObjectREFR* pcaster = caster ? (TESObjectREFR*)caster->GetCasterStatsObject() : 0;
        if (pcaster)
        {
            TESObjectREFR* pref = (TESObjectREFR*)GetCaster()->GetCasterStatsObject();
            Actor* pactor = dynamic_cast<Actor*>(pref);
            if (pactor)
                igroup = pactor->GetCollisionFilter().GetGroup();
            else
            {
                bhkCollisionObject* pcol = FindFirstCollisionObject(pref->Get3D());
                if (pcol && pcol->spWorldObject)
                    igroup = pcol->GetWorldObject()->GetCollisionFilter().GetGroup();
                else
                    igroup = GetNewCollisionSystemGroup();
            }
        }
        else
        {
            bhkCollisionObject* pcol = FindFirstCollisionObject(Get3D());
            if (pcol && pcol->spWorldObject)
            {
                hkCollidable* collidable = pcol->spWorldObject->GetCollidable();
                igroup = (collidable ? collidable->getCollisionFilterInfo() : 0) >> 16;
            }
            else
            {
                igroup = bhkCollisionFilter::GetNewSystemGroup();
            }
        }
        {
            CFilter kOld = pcon->GetCollisionFilter();
            UInt32 filter = kOld.iFilter & 0xFFC0 | 7;
            pcon->SetCollisionFilter(CFilter(igroup << 16 | filter));
        }
    }
    AddTrackedProjectile(fMagicTrackingMultFog.uValue.f);
}

// GLOBAL PC1.2.1 0x00B37E88 XB1.2.1 ? PC1.2 0x00B37E88 PC1.1 0x00AF7458 PC1.0 0x00ADE478 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicProjectileMaxDistance;
// GLOBAL PC1.2.1 0x00B37F10 XB1.2.1 ? PC1.2 0x00B37F10 PC1.1 0x00AF7518 PC1.0 0x00ADE5F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicCloudSlowdownRate;
// GLOBAL PC1.2.1 0x00B37F18 XB1.2.1 ? PC1.2 0x00B37F18 PC1.1 0x00AF71C0 PC1.0 0x00ADE328 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicCloudFindTargetTime;

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0069C250 XB1.2.1 0x82457EA0 PC1.2 0x0069BBB0 PC1.1 0x006846F0 PC1.0 0x00684A00 XB1.0 ?.
void MagicFogProjectile::Update(float afDelta)
{
    if (afDelta >= 60.0f)
        SetDelete(true);
    if (afDelta >= 0.0f)
    {
        if (!eState)
        {
            if (GetDelete())
                return;
            float height = HK2NI(GetCharController()->QWaterHeight());
            if (height >= GetLocationOnReference().z)
                Collide(GetLocationOnReference(), 0, 0, 1);
            GameFeelKeepProjectileLine(GetCharController(), this, GetAge());   // game feel: straight flight
            NiPoint3 move( 0.0f, fSpeed * GameFeel::ProjectileSpeedMult(GetAge()) * afDelta, 0.0f );   // game feel
            float damping = 1.0f - afDelta * fMagicCloudSlowdownRate.uValue.f;
            GetCharController()->fFallTime = damping;
            NiPoint3 old = GetLocationOnReference();
            Move(afDelta, move, 0xF);
            if (IsActive())
            {
                NiPoint3 now = GetLocationOnReference();
                Get3D()->SetTranslate(now);
                NiPoint3 delta( now.x - old.x, now.y - old.y, now.z - old.z );
                float distance = delta.Length();
                fDistanceMoved = fDistanceMoved + distance;
                if (this->fDistanceMoved > fMagicProjectileMaxDistance.uValue.f)
                    SetDelete(true);
                if (distance / afDelta < 5.0f)
                    Collide(NiPoint3::ZERO, 0, 0, 0);
            }
        }
        float oldAge = fAge;
        this->fAge = this->fAge + afDelta;
        if (this->fAge > fProjectileDuration)
        {
            SetDelete(true);
            return;
        }
        if (pLight)
            pLight->Update(afDelta);
        if (pSound)
        {
            float fhalfDuration = (float)(fProjectileDuration * 0.5f);
            if (this->fAge > fhalfDuration)
                pSound->SetVolume(1.0f - (this->fAge - fhalfDuration) / fhalfDuration);
        }
        if ((SInt32)floor(oldAge / fMagicCloudFindTargetTime.uValue.f) != (SInt32)floor(this->fAge / fMagicCloudFindTargetTime.uValue.f))
        {
            float fpower = (fProjectileDuration - this->fAge) / fProjectileDuration;
            if (fpower > 0.0f)
            {
                MagicItem* item = GetSpell();
                MagicCaster* caster = GetCaster();
                caster->FindTargets(item, GetParentCell(), GetLocationOnReference(), this, 0, 0, fpower, 1.0f);
            }
        }
    }
}

// FUNCTION PC1.2.1 0x0069C140 XB1.2.1 0x82457448 PC1.2 0x0069BAA0 PC1.1 0x00684DC0 PC1.0 0x006850D0 XB1.0 ?.
MagicFogProjectile::~MagicFogProjectile()
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    if ((GetCaster() ? (TESObjectREFR*)GetCaster()->GetCasterStatsObject() : 0) != pPlayer)
    {
        MagicProjectile::RemoveTrackedProjectile(fMagicTrackingMultFog.uValue.f);
    }
    ClearTargetList();
    if (pSound)
    {
        pSound->Stop();
        if (pSound)
        {
            delete pSound;
            pSound = 0;
        }
    }
    delete pLight;
    pLight = 0;
}

// GLOBAL PC1.2.1 0x00B37EF8 XB1.2.1 ? PC1.2 0x00B37EF8 PC1.1 0x00AF7288 PC1.0 0x00ADE2C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicCloudLifeScale;
// GLOBAL PC1.2.1 0x00B37F00 XB1.2.1 ? PC1.2 0x00B37F00 PC1.1 0x00AF7350 PC1.0 0x00ADE458 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicCloudSpeedScale;
// GLOBAL PC1.2.1 0x00B37F08 XB1.2.1 ? PC1.2 0x00B37F08 PC1.1 0x00AF7624 PC1.0 0x00ADE6F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicCloudSizeScale;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069C9A0 XB1.2.1 0x824575B8 PC1.2 0x0069C300 PC1.1 0x00684EC0 PC1.0 0x006851D0 XB1.0 ?.
void MagicFogProjectile::AdjustParticles(NiAVObject* apav)
{
    float fareaSize;
    float fareaSpeed;
    float fareaLife;
    fareaLife = fProjectileDuration * fMagicCloudLifeScale.uValue.f;
    fareaSize = fProjectileArea * fMagicCloudSizeScale.uValue.f;
    fareaSpeed = fProjectileArea * fMagicCloudSpeedScale.uValue.f;
    if (apav)
    {
        if (apav->IsKindOf(&NiParticleSystem::ms_RTTI))
        {
            NiParticleSystem* pSystem = (NiParticleSystem*)apav;
            UInt32 i = 0;
            while (i < pSystem->GetModifierCount())
            {
                NiPSysModifier* pMod = pSystem->GetModifierAt(i);
                if (pMod)
                {
                    NiPSysSpawnModifier* pSpawn = pMod->IsKindOf(&NiPSysSpawnModifier::ms_RTTI)
                        ? (NiPSysSpawnModifier*)pMod : 0;
                    if (pSpawn)
                        pSpawn->SetLifeSpan(pSpawn->GetLifeSpan() * fareaLife);
                    NiPSysEmitter* pemit = pMod->IsKindOf(&NiPSysEmitter::ms_RTTI)
                        ? (NiPSysEmitter*)pMod : 0;
                    if (pemit)
                    {
                        pemit->SetLifeSpan(pemit->GetLifeSpan() * fareaLife);
                        pemit->SetSpeed(pemit->GetSpeed() * fareaSpeed);
                        pemit->SetInitialRadius(pemit->GetInitialRadius() * fareaSize);
                    }
                }
                i++;
            }
        }
        else
        {
            if (apav->IsNode())
            {
                NiNode* pNode = (NiNode*)apav;
                for (UInt32 I = 0; I < pNode->GetArrayCount(); I++)
                {
                    NiAVObject* pchild = pNode->GetAt(I);
                    AdjustParticles(pchild);
                }
            }
        }
    }
}

// Creates the character controller of the fog: a unit sphere phantom at the fog's position in the Havok world of its cell, with the
// spell listener attached; its collision group is the caster's, else that of the projectile's own 3D.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069D140 XB1.2.1 0x82457958 PC1.2 0x0069CD30 PC1.1 0x006855F0 PC1.0 0x00685900 XB1.0 ?.
void MagicFogProjectile::InitHavok()
{
    if (!pCurrentProcess || pCurrentProcess->GetProcessLevel())
        return;
    bhkCharacterController* pcon = GetCharController();
    TESObjectCELL* pcell = GetParentCell();
    bhkWorld* pw;
    if (pcell)
    {
        if (pcell->GetInterior())
            pw = (bhkWorld*)pcell->GetExtra()->GetBHKWorld();
        else
            pw = TESObjectCELL::ExteriorWorld();
    }
    else
        pw = 0;
    if (!pcon)
    {
        bhkCharacterControllerCinfo info(true);
        info.SetAcrobatics(GetAcrobatics());
        info.SetObject(Get3D());
        info.SetPosition(GetLocationOnReference());
        info.pWorld = (bhkWorld*)pw;
        info.SetGravity(0.0f);
        info.SetShape(new bhkSphereShape(1.0f, true));
        info.SetAvoidBox(false);
        TESObjectREFR* pcasterObject = 0;
        MagicCaster* pMagicCaster = GetCaster();
        if (pMagicCaster)
            pcasterObject = (TESObjectREFR*)pMagicCaster->GetCasterStatsObject();
        if (!pSaveLoadGame->GetLoading())
        {
            if (pcasterObject)
            {
                if (pcasterObject->IsActor())
                    info.SetColFilter(L_SPELL, ((Actor*)pcasterObject)->GetCollisionFilter().GetGroup());
                else
                {
                    bhkCollisionObject* pcol = FindFirstCollisionObject(pcasterObject->Get3D());
                    if (pcol && pcol->spWorldObject)
                        info.SetColFilter(L_SPELL, pcol->GetWorldObject()->GetCollisionFilter().GetGroup());
                    else
                        info.SetColFilter(L_SPELL, GetNewCollisionSystemGroup());
                }
            }
            else
            {
                bhkCollisionObject* pcol = FindFirstCollisionObject(Get3D());
                UInt32 igroup;
                if (pcol && pcol->spWorldObject)
                    igroup = pcol->GetWorldObject()->GetCollisionFilter().GetGroup();
                else
                    igroup = GetNewCollisionSystemGroup();
                info.SetColFilter(L_SPELL, igroup);
            }
        }
        else
            info.SetColFilter(L_SPELL, 0);
        info.SetStartState(HK_CHARACTER_USER_STATE_1);
        pcon = new bhkCharacterListenerSpell(&info, this);
        pcon->fFallTime = 1.0f;
        pcon->SetQuickSimulate(Main::GetSceneIsComplex());
        pcon->SetProjectile(true);
        this->pCurrentProcess->SetCharController(pcon);
        pcon->SetMOBObject(this);
    }
    if (pcell && pw)
        pcon->SetWaterHeight(pcell->GetWaterHeight() * 0.1428767293691635f);
    else
        pcon->SetWaterHeight(-4.8618427e+37f);
    bhkWorld* poldW = pcon->GetWorld();
    pcon->SetWorld(pw);
    NiNode* pNode = (NiNode*)Get3D();
    if (pcon->GetNiObject() != pNode)
    {
        pcon->SetNiObject(pNode);
        if (pw && pw->bDebugDisplay)
        {
            pcon->BuildDisplayGeometry(0);
            BuildAreaEffectGeometry();
        }
        bhkBlendCollisionObject::MoveBipToNonAccum(pNode);
        bhkWorld::SetMotion(pNode, hkMotion::MOTION_KEYFRAMED, true, false);
    }
    NiPoint3 pos = GetLocationOnReference();
    if (poldW != pw)
    {
        if (poldW)
            bhkWorld::RemoveObjects(pNode, true, false);
        pos.z += 8.0f;
    }
    if (pw)
    {
        pcon->SetPosition(pos);
        CFilter filter = pcon->GetCollisionFilter();
        pw->AddObjects(pNode, 1, 0, filter.GetGroup(), 0);
    }
}

namespace BSUtilities { void ProcessSelectiveUpdate(NiAVObject* object); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0069CB30 XB1.2.1 0x82457798 PC1.2 0x0069C490 PC1.1 0x00685050 PC1.0 0x00685360 XB1.0 ?.
void MagicFogProjectile::Init3D()
{
    NiNode* pn = (NiNode*)Get3D();
    if (!pn)
        return;
    pn->SetScale(fScale);
    pn->SetTranslate(GetLocationOnReference());
    NiPoint3 angle = data.Angle;
    NiMatrix3 rot;
    rot.FromEulerAnglesZXY(angle.z, angle.x, angle.y);
    pn->SetRotate(rot);
    BSUtilities::ProcessSelectiveUpdate(pn);
    NiAVObject* pareaParticles = pn->GetObjectByName("AreaEffect");
    if (pareaParticles)
        AdjustParticles(pareaParticles);
    NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI,
    pn->GetControllers());
    if (!pmanager)
        return;
    NiControllerSequence* pSequence;
    if (!pmanager->m_kStringMap.GetAt("SpecialIdle_Projectile", pSequence) || !pSequence)
        return;
    pmanager->DeactivateAll(0.0f);
    pSequence->Activate(0, 0, 1.0f, 0.0f, 0, 0);
    pmanager->SetActive(true);
    pSequence->SetOffset(-NI_INFINITY);
    pn->Update((float)(fCellAppTime - 0.1f), true);
}

// GLOBAL PC1.2.1 0x00B37F20 XB1.2.1 ? PC1.2 0x00B37F20 PC1.1 0x00AF74F8 PC1.0 0x00ADE480 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicCloudDurationMin;
// GLOBAL PC1.2.1 0x00B37F28 XB1.2.1 ? PC1.2 0x00B37F28 PC1.1 0x00AF7180 PC1.0 0x00ADE300 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicCloudAreaMin;
// GLOBAL PC1.2.1 0x00B37EE8 XB1.2.1 ? PC1.2 0x00B37EE8 PC1.1 0x00AF75E4 PC1.0 0x00ADE6C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicProjectileBaseSpeed;

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0069D5E0 XB1.2.1 0x82457188 PC1.2 0x0069D1D0 PC1.1 0x00685C90 PC1.0 0x00685FA0 XB1.0 ?.
MagicFogProjectile::MagicFogProjectile(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apDominantEffect,
    EffectSetting* apAVEffect, NiPoint3 aOrigin, NiPoint3 aRotation, NiAVObject* apData3D, MagicLight* apLight)
    : MagicProjectile(apCaster, apSpell, apDominantEffect, apAVEffect, aOrigin, aRotation)
{
    MagicLight* pNewLight = apLight;
    fProjectileDuration = NiMax((float)GetDominantEffect()->GetDuration(), fMagicCloudDurationMin.uValue.f);
    fProjectileArea = NiMax((float)GetDominantEffect()->GetArea(), fMagicCloudAreaMin.uValue.f);
    fSpeed = GetAVEffect()->GetProjectileSpeed() * fMagicProjectileBaseSpeed.uValue.f;
    eState = MagicFogProjectile::FOG_STATE_SHOOTING;
    fAge = 0.0f;
    fScale = 1.0f;
    pSound = 0;
    pLight = 0;
    pTargetList = 0;
    if (apData3D)
        Set3DSimple(apData3D);
    else
        MagicProjectile::Load3D();
    Init3D();
    MagicFogProjectile::InitHavok();
    hkVector4 initVelocity;
    initVelocity.set(-NI_INFINITY, 0.0f, 0.0f, 0.0f);
    bhkCharacterController* pController = GetCharController();
    hkCharacterProxy* pProxy;
    if (pController && (pProxy = static_cast<hkCharacterProxy*>(pController->GethkObject())) != 0)
        pProxy->setLinearVelocity(initVelocity);
    GetParentCell()->AddReference(this);
    if (GetAVEffect()->GetBoltSound())
    {
        UInt32 isoundFileID = GetAVEffect()->GetBoltSound()->GetFormID();
        if (pSound)
        {
            delete pSound;
            pSound = 0;
        }
        pSound = PlaySoundA(isoundFileID, 1, 0x102, 1);
        if (pSound)
            pSound->SetVolume(1.0f);
    }
    if (pNewLight)
    {
        pNewLight->Transfer(this);
        pLight = pNewLight;
        pNewLight->Fade(0, fProjectileDuration);
    }
    CheckShotBehindWall();
    AddTrackedProjectile(fMagicTrackingMultFog.uValue.f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006957C0 XB1.2.1 ? PC1.2 0x0069C750 PC1.1 F0x0067EE40 PC1.0 F0x0067F160 XB1.0 ?.
void MagicFogProjectile::BuildAreaEffectGeometry()
{
    reinterpret_cast<MagicBallProjectile*>(this)->MagicBallProjectile::BuildAreaEffectGeometry();
}
