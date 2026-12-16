// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicBoltProjectile.cpp).
#include "Oblivion/Misc/GameFeel.h"
#include "DevTools/DevTools.h"
#include "BSShader/BSShaderManager.h"
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSShader/BoltShader.h"
#include "BSShader/BoltShaderProperty.h"
#include "BSShared/BSXFlags.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityModifier.h"
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <math.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/bhkCharacterListenerSpell.h"
#include "Oblivion/Magic/MagicBoltProjectile.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicProjectile.inl"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESSound.h"
extern SettingT<GameSettingCollection> iShockNumBolts;
extern SettingT<GameSettingCollection> fShockSegmentLength;

// FUNCTION PC1.2.1 0x00699030 XB1.2.1 0x82450438 PC1.2 0x00698990 PC1.1 0x00681B00 PC1.0 0x00681E20 XB1.0 ?.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00696760 XB1.2.1 0x82452710 PC1.2 0x006960C0 PC1.1 0x0067F2A0 PC1.0 0x0067F5C0 XB1.0 ?.
UInt16 MagicBoltProjectile::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = MagicProjectile::GetSaveSize(aiFlags) + 8;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x30)
        isize += 0x20;
    isize += 6;
    for (AreaBolt* pbolts = pAreaBolts; pbolts; pbolts = pbolts->pNext)
        isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
        isize += 4;
    return isize;
}

// Aims the bolt from the caster's magic node towards the caster's controller.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006965C0 XB1.2.1 0x824510E8 PC1.2 0x00695F20 PC1.1 0x0067FB30 PC1.0 0x0067FE50 XB1.0 ?.
bool MagicBoltProjectile::PostProcess()
{
    Actor* pcasterActor;
    NiNode* pmagicNode;
    MagicCaster* pcaster = GetCaster();
    TESObjectREFR* pcasterRef;
    if (pcaster && (pcasterRef = (TESObjectREFR*)pcaster->GetCasterStatsObject()) != 0 && pcasterRef->IsActor())
        pcasterActor = (Actor*)pcasterRef;
    else
        pcasterActor = 0;
    pmagicNode = pcasterActor ? static_cast<MagicCaster*>(pcasterActor)->GetMagicNode() : 0;
    bhkCharacterController* pchar = GetCharController();
    if (!pmagicNode || !pchar || !spBoltNode)
        return true;
    if (GetAge() < 0.5f && pcasterActor == pPlayer && !pPlayer->Is3rdPerson())
    {
        NiPoint3 kPos = pmagicNode->GetWorldTransform().m_Translate;
        spBoltNode->SetTranslate(kPos);
    }
    if (GetAge() > 0.0f)
    {
        NiPoint3 startLocation = spBoltNode->GetWorldTransform().m_Translate;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON) // 1.0/1.1: Havok position converted in place
        NiPoint3 endLocation;
        hkVector4 kCntr;
        pchar->GetPosition(kCntr);
        HK2NI(&endLocation, &kCntr);
#else
        NiPoint3 endLocation;
        pchar->GetPosition(endLocation);
#endif
        NiPoint3 toTarget(endLocation.x - startLocation.x, endLocation.y - startLocation.y, 0.0f);
        float dz = endLocation.z - startLocation.z;
        float pitch = NiATan2(dz, toTarget.Length());
        float yaw = NiATan2(toTarget.x, toTarget.y);
        NiMatrix3 rot;
        rot.FromEulerAnglesZYX(yaw, 0.0f, -pitch);
        spBoltNode->SetRotate(rot);
    }
    spBoltNode->Update(0.0f, false);
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006967B0 XB1.2.1 0x824527B0 PC1.2 0x00696110 PC1.1 0x00680080 PC1.0 0x006803A0 XB1.0 ?.
void MagicBoltProjectile::SaveGame(UInt32 aiFlags)
{
    MagicProjectile::SaveGame(aiFlags);
    pSaveLoadGame->SaveGameData(&eState, 4);
    SaveGameData(&fSpeed, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x30)
    {
        NiNode* node = (NiNode*)Get3D();
        NiPoint3 startingLocation = node->GetLocalTransform().m_Translate;
        SaveGameData(&startingLocation, 0xC);
        NiQuaternion rotation;
        rotation.FromRotation(Get3D()->GetLocalTransform().m_Rotate);
        pSaveLoadGame->SaveGameData(&rotation, 0x10);
        float fboltTimer = 0.0f;
        if (spBoltProperty)
            fboltTimer = spBoltProperty->fTimer;
        SaveGameData(&fboltTimer, 4);
    }
    UInt32 itargetID = 0;
    if (pTarget)
        itargetID = pTarget->GetFormID();
    SaveNumericID(&itargetID, 4);
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    SaveGameData(&icount, 2);
    {
        UInt32 imagicTargetID;
        for (AreaBolt* pbolts = pAreaBolts; pbolts; pbolts = pbolts->pNext)
        {
            imagicTargetID = 0;
            if (pbolts->spTarget)
            {
                TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(pbolts->spTarget);
                if (pref)
                    imagicTargetID = pref->GetFormID();
            }
            SaveNumericID(&imagicTargetID, 4);
            icount++;
        }
    }
    *pcount = (UInt16)icount;
#ifdef XENON  // saves are little-endian
    NiEndian::Swap16((char*)pcount, 1);
#endif
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
        SaveGameData(&fCollideTime, 4);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00696920 XB1.2.1 0x82452990 PC1.2 0x00696280 PC1.1 0x0067F2F0 PC1.0 0x0067F610 XB1.0 ?.
void MagicBoltProjectile::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    InitHavok();
    MagicProjectile::LoadGame(aiFlags, aiCurrentFlags);
    pSaveLoadGame->LoadGameData(&eState, 4);
    LoadGameData(&fSpeed, 4);
    BoltSavedData* ptempData = new BoltSavedData;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x30)
    {
        LoadGameData(&ptempData->StartingLocation, 0xC);
        pSaveLoadGame->LoadGameData(&ptempData->Rotation, 0x10);
        LoadGameData(&ptempData->fBoltTimer, 4);
    }
    if (pSaveLoadGame->GetCurrentVersion() < 0x30)
    {
        ptempData->StartingLocation = pPlayer->GetLocationOnReference();
        ptempData->Rotation = NiQuaternion::IDENTITY;
    }
    UInt32 itargetID;
    LoadNumericID(&itargetID, 4);
    pTarget = (TESObjectREFR*)(uintptr_t)itargetID;
    UInt16 icount;
    LoadGameData(&icount, 2);
    if (icount)
    {
        ptempData->pAreaBoltData = new UInt32[icount + 1];
        ptempData->pAreaBoltData[0] = icount;
        LoadNumericID(&ptempData->pAreaBoltData[1], icount * 4);
    }
    pAreaBolts = (AreaBolt*)ptempData;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x71)
        LoadGameData(&fCollideTime, 4);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006974F0 XB1.2.1 0x82452BE0 PC1.2 0x00696E50 PC1.1 0x00680200 PC1.0 0x00680520 XB1.0 ?.
void MagicBoltProjectile::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    MagicProjectile::InitLoadGame(aiFlags, aiOldFlags);
    UInt32 itargetID = (UInt32)(uintptr_t)pTarget;
    if (itargetID)
    {
        pTarget = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(itargetID));
        if (pTarget)
        {
            NiNode* pav = (NiNode*)pTarget->Get3D();
            if (pav)
                spTarget = pav->GetObjectByName("Bip01 Spine2");
        }
    }
    Init3D();
    Set3DSimple(spBoltNode);
    GetParentCell()->AddReference(this);
    if ((GetAVEffect()->GetBoltSound()))
    {
        UInt32 isoundFileID = (GetAVEffect()->GetBoltSound())->GetFormID();
        if (pSound)
        {
            delete pSound;
            pSound = 0;
        }
        AudioManager* pAudioManager = appMain->GetAudioManager();
        if (pAudioManager && Get3D())
        {
            pSound = pAudioManager->GetSoundHandle(isoundFileID, 0x102, 1);
            if (pSound)
            {
                NiPoint3 loc = GetLocationOnReference();
                pSound->SetPosition(loc.x, loc.y, loc.z);
                pAudioManager->RegisterMovingSound(pSound->GetID(), spSoundNode);
                pSound->Play(true);
            }
        }
    }
}

// Template node of the lightning effect.

// GLOBAL PC1.2.1 0x00B38138 XB1.2.1 ? PC1.2 0x00B38138 PC1.1 0x00AF71E8 PC1.0 0x00ADE408 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockBoltSmallWidth;
// GLOBAL PC1.2.1 0x00B38140 XB1.2.1 ? PC1.2 0x00B38140 PC1.1 0x00AF758C PC1.0 0x00ADE630 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockBoltGrowWidth;
// GLOBAL PC1.2.1 0x00B38158 XB1.2.1 ? PC1.2 0x00B38158 PC1.1 0x00AF7540 PC1.0 0x00ADE510 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockCoreColorR;
// GLOBAL PC1.2.1 0x00B38160 XB1.2.1 ? PC1.2 0x00B38160 PC1.1 0x00AF7380 PC1.0 0x00ADE4D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockCoreColorG;
// GLOBAL PC1.2.1 0x00B38168 XB1.2.1 ? PC1.2 0x00B38168 PC1.1 0x00AF73AC PC1.0 0x00ADE508 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockCoreColorB;
// GLOBAL PC1.2.1 0x00B38170 XB1.2.1 ? PC1.2 0x00B38170 PC1.1 0x00AF7368 PC1.0 0x00ADE4B8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockGlowColorR;
// GLOBAL PC1.2.1 0x00B38178 XB1.2.1 ? PC1.2 0x00B38178 PC1.1 0x00AF72C8 PC1.0 0x00ADE688 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockGlowColorG;
// GLOBAL PC1.2.1 0x00B38180 XB1.2.1 ? PC1.2 0x00B38180 PC1.1 0x00AF766C PC1.0 0x00ADE718 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockGlowColorB;
// GLOBAL PC1.2.1 0x00B381B0 XB1.2.1 ? PC1.2 0x00B381B0 PC1.1 0x00AF7230 PC1.0 0x00ADE380 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iShockBranchNumBolts;
// GLOBAL PC1.2.1 0x00B381B8 XB1.2.1 ? PC1.2 0x00B381B8 PC1.1 0x00AF7468 PC1.0 0x00ADE730 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockBranchBoltsRadius;
// GLOBAL PC1.2.1 0x00B381C0 XB1.2.1 ? PC1.2 0x00B381C0 PC1.1 0x00AF7160 PC1.0 0x00ADE270 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockBranchBoltsRadiusStrength;
// GLOBAL PC1.2.1 0x00B381C8 XB1.2.1 ? PC1.2 0x00B381C8 PC1.1 0x00AF72DC PC1.0 0x00ADE3E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iShockBranchSegmentsPerBolt;
// GLOBAL PC1.2.1 0x00B381D0 XB1.2.1 ? PC1.2 0x00B381D0 PC1.1 0x00AF7408 PC1.0 0x00ADE618 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockBranchSegmentLength;
// GLOBAL PC1.2.1 0x00B381D8 XB1.2.1 ? PC1.2 0x00B381D8 PC1.1 0x00AF7360 PC1.0 0x00ADE4B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockBranchSegmentVariance;
// GLOBAL PC1.2.1 0x00B381E0 XB1.2.1 ? PC1.2 0x00B381E0 PC1.1 0x00AF73BC PC1.0 0x00ADE680 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockBranchSubSegmentVariance;

extern SettingT<GameSettingCollection> fShockBranchLifetime;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00696460 XB1.2.1 0x82450FA0 PC1.2 0x00695DC0 PC1.1 0x0067FA10 PC1.0 0x0067FD30 XB1.0 ?.
void MagicBoltProjectile::UpdateBranch(float afDelta, AreaBolt* apBranch)
{
    NiNode* pnode = apBranch->spBoltNode;
    if (apBranch->spSource)
        apBranch->SourceLoc = apBranch->spSource->GetWorldTransform().m_Translate;
    pnode->SetTranslate(apBranch->SourceLoc);
    bool bActive = true;
    const NiPoint3& kTarget = apBranch->spTarget->GetWorldTransform().m_Translate;
    NiPoint3 toTarget = kTarget - apBranch->SourceLoc;
    if (!(GetLastUpdate() - fCollideTime > fShockBranchLifetime.uValue.f))
        bActive = false;
    apBranch->spBoltProperty->UpdateAndMoveBolt(afDelta, toTarget.Length(), fSpeed, bActive);
    float dz = toTarget.z;
    toTarget.z = 0.0f;
    float pitch = NiATan2(dz, toTarget.Length());
    float yaw = NiATan2(toTarget.x, toTarget.y);
    NiMatrix3 rot;
    rot.FromEulerAnglesZYX(yaw, 0.0f, -pitch);
    pnode->SetRotate(rot);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006980B0 XB1.2.1 0x82451E70 PC1.2 0x00697A10 PC1.1 0x00680CA0 PC1.0 0x00680FC0 XB1.0 ?.
void MagicBoltProjectile::AddAreaTarget(MagicTarget* apTarget, ActiveEffect* apActiveEffect)
{
    if (apActiveEffect && (apActiveEffect->GetEffectItem() != GetDominantEffect() || pTarget == apTarget->GetTargetStatsObject()))
        return;
    NiNode* pnode = new NiNode(0);
    UInt32 quad = GetParentCell()->GetQuadForRef(this);
    NiNode* pparentNode;
    NiNode* group = GetParentCell()->QuadNode(quad);
    if (group && group->GetArrayCount() > TESObjectCELL::QNC_ACTIVE)
        pparentNode = (NiNode*)group->GetAt(TESObjectCELL::QNC_ACTIVE);
    else
        pparentNode = 0;
    pparentNode->AttachChild(pnode, true);
    BoltShaderProperty* pprop = BoltShader::Start(pnode, false);
    if (pprop)
    {
        pprop->iNumBolts = iShockBranchNumBolts.uValue.u;
        pprop->fBoltsRadius = fShockBranchBoltsRadius.uValue.f;
        pprop->fBoltsRadiusStrength = fShockBranchBoltsRadiusStrength.uValue.f;
        pprop->fBoltSmallWidth = fShockBoltSmallWidth.uValue.f;
        pprop->fBoltGrowWidth = fShockBoltGrowWidth.uValue.f;
        pprop->CoreColor = NiColorA(fShockCoreColorR.uValue.f, fShockCoreColorG.uValue.f, fShockCoreColorB.uValue.f, 1.0f);
        pprop->GlowColor = NiColorA(fShockGlowColorR.uValue.f, fShockGlowColorG.uValue.f, fShockGlowColorB.uValue.f, 1.0f);
        pprop->fSegmentLength = fShockBranchSegmentLength.uValue.f;
        pprop->iSegmentsPerBolt = iShockBranchSegmentsPerBolt.uValue.u;
        pprop->fSegmentVariance = fShockBranchSegmentVariance.uValue.f;
        pprop->fSubSegmentVariance = fShockBranchSubSegmentVariance.uValue.f;
        pprop->bStartFromPoint = 0;
        ((BoltShaderProperty*)pprop)->InitSegmentData();
    }
    bhkCharacterController* pController = GetCharController();
    hkVector4 havokPos;
    pController->GetPosition(havokPos);
    NiPoint3 location;
    HK2NI(&location, &havokPos);
    NiAVObject* psource = 0;
    NiNode* sourceRoot;
    if (pTarget && (sourceRoot = (NiNode*)pTarget->Get3D()) != 0)
        psource = sourceRoot->GetObjectByName("Bip01 Spine2");
    NiNode* targetRoot = (NiNode*)apTarget->GetTargetStatsObject()->Get3D();
    if (!targetRoot)
        return;
    NiAVObject* ptarget = targetRoot->GetObjectByName("Bip01 Spine2");
    if (!ptarget)
        ptarget = targetRoot;
    AreaBolt* pnewBolt = new AreaBolt;
    pnewBolt->spBoltProperty = pprop;
    pnewBolt->spBoltNode = pnode;
    pnewBolt->spSource = psource;
    pnewBolt->spTarget = ptarget;
    pnewBolt->SourceLoc = location;
    pnewBolt->pNext = pAreaBolts;
    UpdateBranch(0.0f, pnewBolt);
    pAreaBolts = pnewBolt;
}

// GLOBAL PC1.2.1 0x00B37E88 XB1.2.1 ? PC1.2 0x00B37E88 PC1.1 0x00AF7458 PC1.0 0x00ADE478 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicProjectileMaxDistance;
// Debug switches that freeze bolt lightning.
// GLOBAL PC1.2.1 0x00B381F0 XB1.2.1 ? PC1.2 0x00B381F0 PC1.1 0x00AF7158 PC1.0 0x00ADE6B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iShockDebug;
// GLOBAL PC1.2.1 0x00B3C0BA XB1.2.1 ? PC1.2 0x00B3C0BA PC1.1 0x00AFF538 PC1.0 0x00AE5C08 XB1.0 ?. Name src: inferred
bool g_bShockBoltDebug;

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00697A80 XB1.2.1 0x824512E0 PC1.2 0x006973E0 PC1.1 0x006806D0 PC1.0 0x006809F0 XB1.0 ?.
void MagicBoltProjectile::Update(float afDelta)
{
    if (afDelta == 0.0f || GetDelete())
        return;
    NiAVObject* object3D = Get3D();
    NiPoint3 startingLocation = object3D->m_kLocal.m_Translate;
    if (spBoltProperty && !eState)
    {
        float height = HK2NI(GetCharController()->fWaterHeight);
        if (height >= GetLocationOnReference().z)
            Collide(GetLocationOnReference(), 0, 0, 1);
        NiPoint3 move;
        move.x = 0.0f;
        GameFeelKeepProjectileLine(GetCharController(), this, GetAge());   // game feel: straight flight
        move.y = fSpeed * GameFeel::ProjectileSpeedMult(GetAge()) * afDelta;   // game feel: launch curve
        move.z = 0.0f;
        NiPoint3 old = NiPoint3::ZERO;
        if (GetCharController())
            GetCharController()->GetPosition(old);
        Move(afDelta, move, 0xF);
        NiPoint3 now = NiPoint3::ZERO;
        if (GetCharController())
            GetCharController()->GetPosition(now);
        NiPoint3 rdeltaMove = now - old;
        fDistanceMoved = rdeltaMove.Length() + fDistanceMoved;
        if (this->fDistanceMoved > fMagicProjectileMaxDistance.uValue.f)
            SetDelete(true);
        if (!IsActive())
            return;
    }
    else if (eState == 1)
    {
        AreaBolt* prev = 0;
        for (AreaBolt* bolt = pAreaBolts; bolt; )
        {
            UpdateBranch(afDelta, bolt);
            BoltShaderProperty* effect = bolt->spBoltProperty;
            AreaBolt* pnext = bolt->pNext;
            if (!effect->bWrapped && effect->iBoltStartSegment >= effect->iBoltEndSegment)
            {
                NiNode* node = bolt->spBoltNode;
                if (node->GetParent())
                    node->GetParent()->DetachChild(node);
                if (!prev)
                    pAreaBolts = bolt->pNext;
                else
                    prev->pNext = bolt->pNext;
                bolt->spBoltNode = 0;
                bolt->spBoltProperty = 0;
                bolt->spSource = 0;
                bolt->spTarget = 0;
                delete bolt;
            }
            else
                prev = bolt;
            bolt = pnext;
        }
    }
    if (iShockDebug.uValue.i <= 0 && !g_bShockBoltDebug)
    {
        bool bstop = eState != 0;
        if (spTarget)
        {
            NiPoint3 dir = spTarget->GetWorldTranslate() - startingLocation;
            if (!bstop || GetAge() * this->fSpeed > (SInt32)spBoltProperty->iSegmentsPerBolt * spBoltProperty->fSegmentLength)
                spBoltProperty->UpdateBolt(afDelta, dir.Length(), this->fSpeed, bstop);
            float dz = dir.z;
            dir.z = 0.0f;
            float pitch = NiATan2(dz, dir.Length());
            float yaw = NiATan2(dir.x, dir.y);
            NiMatrix3 rot;
            rot.FromEulerAnglesZYX(yaw, 0.0f, -pitch);
            spBoltNode->SetRotate(rot);
        }
        else if (GetCharController())
        {
            NiPoint3 pos;
            GetCharController()->GetPosition(pos);
            NiPoint3 dir = startingLocation - pos;
            float length = dir.Length();
            if (!bstop || GetAge() * this->fSpeed > (SInt32)spBoltProperty->iSegmentsPerBolt * spBoltProperty->fSegmentLength)
                spBoltProperty->UpdateBolt(afDelta, length, this->fSpeed, bstop);
            if (spBoltProperty->IsAtMaxLength())
            {
                eState = MagicBoltProjectile::PERSIST;
                CFilter filter = GetCharController()->GetCollisionFilter();
                CFilter newFilter(filter.iFilter);
                newFilter.SetNoCollision(true);
                GetCharController()->SetCollisionFilter(newFilter);
            }
        }
    }
    if (spSoundNode)
        spSoundNode->SetWorldTranslate(GetLocationOnReference());
    if (spBoltProperty->bWrapped || spBoltProperty->iBoltStartSegment < spBoltProperty->iBoltEndSegment)
    {
        if (eState != 1)
            return;
        if (!(fLastUpdate - fCollideTime > 3.0f))
            return;
    }
    if (pSound)
    {
        pSound->Stop();
        if (pSound)
        {
            delete pSound;
            pSound = 0;
        }
    }
    if (!pAreaBolts)
        SetDelete(true);
}

// GLOBAL PC1.2.1 0x00B38110 XB1.2.1 ? PC1.2 0x00B38110 PC1.1 0x00AF74C0 PC1.0 0x00ADE430 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTrackingMultBolt;

// FUNCTION PC1.2.1 0x00698C00 XB1.2.1 0x824507F0 PC1.2 0x00698560 PC1.1 0x006816F0 PC1.0 0x00681A10 XB1.0 ?.
MagicBoltProjectile::~MagicBoltProjectile()
{
    if (pCaster != pPlayer)
    {
        MagicProjectile::RemoveTrackedProjectile(fMagicTrackingMultBolt.uValue.f);
    }
    g_processManager.ProjectilePostProcessList.Remove(this);
    BoltShader::Stop(spBoltNode, spBoltProperty);
    spBoltProperty = 0;
    if (spBoltNode)
    {
        NiNode* pparent = spBoltNode->GetParent();
        if (pparent)
            pparent->DetachChild(spBoltNode);
    }
    spSoundNode = 0;
    spBoltNode = 0;
    spSource = 0;
    spTarget = 0;
    while (pAreaBolts)
    {
        AreaBolt* pnextBolt = pAreaBolts->pNext;
        BoltShader::Stop(pAreaBolts->spBoltNode, pAreaBolts->spBoltProperty);
        pAreaBolts->spBoltProperty = 0;
        if (pAreaBolts->spBoltNode)
        {
            NiNode* pparent = pAreaBolts->spBoltNode->GetParent();
            if (pparent)
                pparent->DetachChild(pAreaBolts->spBoltNode);
        }
        pAreaBolts->spBoltNode = 0;
        pAreaBolts->spSource = 0;
        pAreaBolts->spTarget = 0;
        delete pAreaBolts;
        pAreaBolts = pnextBolt;
    }
    if (pSound)
    {
        pSound->Stop();
        if (pSound)
        {
            delete pSound;
            pSound = 0;
        }
    }
}

// FUNCTION PC1.2.1 0x00696AA0 XB1.2.1 0x82450358 PC1.2 0x00696400 PC1.1 0x0067F470 PC1.0 0x0067F790 XB1.0 ?.
MagicBoltProjectile::MagicBoltProjectile()
{
    eState = MagicBoltProjectile::TRUNK;
    fSpeed = 4096.0f;
    pAreaBolts = 0;
    pTarget = 0;
    pSound = 0;
    spBoltProperty = 0;
    spBoltNode = 0;
    spSource = 0;
    spTarget = 0;
    fCollideTime = 0.0f;
}

class bhkCollisionObject;
bhkCollisionObject* FindFirstCollisionObject(NiAVObject* object);
UInt32 GetNewCollisionSystemGroup();

// Hits a target, starting the lightning towards it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006970A0 XB1.2.1 0x82451990 PC1.2 0x00696A00 PC1.1 0x0067FCB0 PC1.0 0x0067FFD0 XB1.0 ?.
void MagicBoltProjectile::Collide(NiPoint3 aContactPoint, bhkRigidBody* apTargetBody, TESObjectREFR* apCollidee, bool abFizzle)
{
    devtools::Event(devtools::EV_COMBAT, "proj-hit kind=bolt target=%08X at=%.0f,%.0f,%.0f fizzle=%d", apCollidee ? apCollidee->GetFormID() : 0,
                    aContactPoint.x, aContactPoint.y, aContactPoint.z, (int)abFizzle);
    TESObjectREFR* target = (TESObjectREFR*)apCollidee;
    if (target && target->IsActor())
    {
        Actor* pact = (Actor*)target;
        if (pact->GetGhost())
            return;
    }
    fCollideTime = GetLastUpdate();
    if (GetCharController())
    {
        if (GetCharController()->GetFlags() & bhkCharacterController::DEBUGDISP)
            BuildAreaEffectGeometry();
        CFilter filter = GetCharController()->GetCollisionFilter();
        GetCharController()->SetCollisionFilter(CFilter(filter.iFilter | 0x4000));
    }
    eState = MagicBoltProjectile::BRANCH;
    NiNode* root = (NiNode*)Get3D();
    if (root)
        ApplyCollisionForce(aContactPoint, root->GetWorldRotate() * NiPoint3::UNIT_Y, apTargetBody);
    if (target && (target != pPlayer || pPlayer->Is3rdPerson()))
    {
        pTarget = target;
        NiNode* pparentnode = (NiNode*)target->Get3D();
        if (pparentnode)
            spTarget = pparentnode->GetObjectByName("Bip01 Spine2");
    }
    NiPoint3 loc = Get3D()->GetTranslate();
    float length = (loc - aContactPoint).Length();
    spBoltProperty->UpdateBolt(0.01f, length, fSpeed, false);
    UInt8 noEffect = abFizzle;
    if (!noEffect)
    {
        GetCaster()->FindTargets(GetSpell(), GetParentCell(), GetLocationOnReference(), this, apCollidee, 0, 1.0f, 1.0f);
        // Game feel: a hostile bolt hitting an actor reacts at the contact point, along the bolt.
        if (apCollidee && apCollidee->IsActor() && GetDominantEffect() && GetDominantEffect()->IsHostile() && Get3D())
            GameFeel::OnSpellHit(GetCaster()->GetCasterStatsObject(), (Actor*)apCollidee, aContactPoint,
                                 Get3D()->GetWorldRotate() * NiPoint3::UNIT_Y, (float)GetDominantEffect()->GetMagnitude());
    }
    pTarget = 0;
    if (GetAVEffect()->GetModel())
    {
        GetDominantEffect()->GetArea();
        const char* pfilename = GetAVEffect()->GetModel();
        SInt32 quad = GetParentCell()->GetQuadForRef(this);
        NiNode* arg = GetParentCell()->QuadNodeChild(quad, TESObjectCELL::QNC_ACTIVE);
        NiPoint3 orient = Get3D() ? Get3D()->GetRotate() * NiPoint3::UNIT_Y : NiPoint3::UNIT_Y;
        BSTempEffectParticle* pareaEffect = new BSTempEffectParticle(GetParentCell(), 5.0f, arg, pfilename, orient, aContactPoint, 1.0f, 0);
        g_processManager.AddTempEffect((BSTempEffect*)pareaEffect);
        pareaEffect->PlaySequence("SpecialIdle_AreaEffect");
    }
    AudioManager* paudioManager = appMain->GetAudioManager();
    if (paudioManager && GetAVEffect()->GetAreaSound() && !noEffect)
    {
        TESGameSoundHandle* psoundHand = paudioManager->GetSoundHandle(GetAVEffect()->GetAreaSound()->GetFormID(), 0x102, 1);
        if (psoundHand)
        {
            NiPoint3 soundPos = GetLocationOnReference();
            psoundHand->SetPosition(soundPos.x, soundPos.y, soundPos.z);
            psoundHand->Play(0);
            delete psoundHand;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00697680 XB1.2.1 0x82452D90 PC1.2 0x00696FE0 PC1.1 0x00680350 PC1.0 0x00680670 XB1.0 ?.
void MagicBoltProjectile::FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    MobileObject::FinishInitLoadGame(aiFlags, aiOldFlags);
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
    {
        UInt32 igroup;
        TESObjectREFR* pcaster = GetCaster() ? (TESObjectREFR*)GetCaster()->GetCasterStatsObject() : 0;
        if (pcaster)
        {
            TESObjectREFR* pref = (TESObjectREFR*)GetCaster()->GetCasterStatsObject();
            Actor* pactor = pref->IsActor() ? (Actor*)pref : 0;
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
            CFilter filter = pcon->GetCollisionFilter();
            pcon->SetCollisionFilter(CFilter(filter.iFilter & 0xFFC0 | 7 | (igroup << 16)));
        }
    }
    AddTrackedProjectile(fMagicTrackingMultBolt.uValue.f);
    BoltSavedData* ptempData = (BoltSavedData*)pAreaBolts;
    if (!ptempData)
        return;
    if (spBoltNode)
    {
        spBoltNode->SetTranslate(ptempData->StartingLocation);
        ptempData->Rotation.ToRotation(spBoltNode->m_kLocal.m_Rotate);
        bool area = eState != 0;
        if (spTarget)
        {
            NiPoint3 dir(spTarget->GetWorldTranslate().x - ptempData->StartingLocation.x, spTarget->GetWorldTransform().m_Translate.y - ptempData->StartingLocation.y, spTarget->GetWorldTransform().m_Translate.z - ptempData->StartingLocation.z);
            spBoltProperty->UpdateBolt(ptempData->fBoltTimer, dir.Length(), fSpeed, area);
            float dz = dir.z;
            dir.z = 0.0f;
            float pitch = NiATan2(dz, dir.Length());
            float yaw = NiATan2(dir.x, dir.y);
            NiMatrix3 rot;
            rot.FromEulerAnglesZYX(yaw, 0.0f, -pitch);
            spBoltNode->SetRotate(rot);
        }
        else
        {
            NiPoint3 pos = GetLocationOnReference();
            NiPoint3 dir(ptempData->StartingLocation.x - pos.x, ptempData->StartingLocation.y - pos.y, ptempData->StartingLocation.z - pos.z);
            spBoltProperty->UpdateBolt(ptempData->fBoltTimer, dir.Length(), this->fSpeed, area);
            if (spBoltProperty->IsAtMaxLength() || eState == 2)
            {
                eState = MagicBoltProjectile::PERSIST;
                CFilter filter = GetCharController()->GetCollisionFilter();
                GetCharController()->SetCollisionFilter(CFilter(filter.iFilter | 0x4000));
            }
        }
    }
    pAreaBolts = 0;
    if (ptempData->pAreaBoltData)
    {
        UInt16 count = *(UInt16*)ptempData->pAreaBoltData;
        for (UInt32 i = 0; i < count; i++)
        {
            MagicTarget* pmagicTarget = MagicTarget::GetMagicTargetByNumericID(ptempData->pAreaBoltData[i + 1]);
            if (pmagicTarget)
                AddAreaTarget(pmagicTarget, 0);
        }
    }
    delete ptempData;
}

// Creates the character controller of the bolt: a unit sphere phantom at the bolt's position in the Havok world of its cell, with the
// spell listener attached; its collision group is the caster's, else that of the projectile's own 3D.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00698410 XB1.2.1 0x824521F8 PC1.2 0x00697D70 PC1.1 0x00680FC0 PC1.0 0x006812E0 XB1.0 ?.
void MagicBoltProjectile::InitHavok()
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
            pw = TESObjectCELL::spExteriorWorld;
    }
    else
        pw = 0;
    if (!pcon)
    {
        bhkCharacterControllerCinfo info(true);
        info.SetAcrobatics(1.0f);
        info.SetObject(Get3D());
        info.SetPosition(GetLocationOnReference());
        info.pWorld = (bhkWorld*)pw;
        info.SetGravity(0.0f);
        info.SetShape(new bhkSphereShape(1.0f, true));
        info.SetAvoidBox(false);
        if (!pSaveLoadGame->GetLoading())
        {
            UInt32 igroup;
            MagicCaster* pMagicCaster = GetCaster();
            TESObjectREFR* pcasterObject;
            if (pMagicCaster && (pcasterObject = (TESObjectREFR*)pMagicCaster->GetCasterStatsObject()) != 0)
            {
                if (pcasterObject->IsActor())
                    igroup = ((Actor*)pcasterObject)->GetCollisionFilter().GetGroup();
                else
                {
                    bhkCollisionObject* pcol = FindFirstCollisionObject(pcasterObject->Get3D());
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
                    igroup = pcol->GetWorldObject()->GetCollisionFilter().GetGroup();
                else
                    igroup = GetNewCollisionSystemGroup();
            }
            info.SetColFilter(L_SPELL, igroup);
        }
        else
            info.SetColFilter(L_SPELL, 0);
        info.SetStartState(HK_CHARACTER_USER_STATE_1);
        pcon = new bhkCharacterListenerSpell(&info, this);
        pcon->fFallTime = 1.0f;
        pcon->SetProjectile(true);
        pcon->SetQuickSimulate(Main::GetSceneIsComplex());
        this->pCurrentProcess->SetCharController(pcon);
        pcon->SetMOBObject(this);
    }
    if (pcell && pw)
        pcon->fWaterHeight = pcell->GetWaterHeight() * 0.1428767293691635f;
    else
        pcon->fWaterHeight = -4.8618427e+37f;
    hkCharacterProxy* pHkObject = (hkCharacterProxy*)pcon->phkObject;
    ahkWorld* pWorldObject = (ahkWorld*)(pHkObject ? pHkObject->getShapePhantom() : 0)->getWorld();
    bhkWorld* poldW;
    if (pWorldObject)
        poldW = (bhkWorld*)pWorldObject->getUserData();
    else
        poldW = 0;
    pcon->SetWorld(pw);
    NiNode* pNode = (NiNode*)Get3D();
    if (pcon->GetNiObject() != pNode)
    {
        pcon->SetNiObject(pNode);
        if (pw && pw->bDebugDisplay)
            pcon->BuildDisplayGeometry(0);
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
        CFilter kLayer = pcon->GetCollisionFilter();
        pw->AddObjects(pNode, 1, 0, kLayer.iFilter >> 16, 0);
    }
}

// FUNCTION PC1.2.1 0x00696C00 XB1.2.1 0x82450BE0 PC1.2 0x00696560 PC1.1 0x0067F5B0 PC1.0 0x0067F8D0 XB1.0 ?.
MagicBoltProjectile::AreaBolt::~AreaBolt()
{
}

// GLOBAL PC1.2.1 0x00B37EE8 XB1.2.1 ? PC1.2 0x00B37EE8 PC1.1 0x00AF75E4 PC1.0 0x00ADE6C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicProjectileBaseSpeed;
// GLOBAL PC1.2.1 0x00B381A0 XB1.2.1 ? PC1.2 0x00B381A0 PC1.1 0x00AF7140 PC1.0 0x00ADE470 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iShockSubSegments;
// GLOBAL PC1.2.1 0x00B38150 XB1.2.1 ? PC1.2 0x00B38150 PC1.1 0x00AF74A8 PC1.0 0x00ADE600 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockCastVOffset;

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006988A0 XB1.2.1 0x82450498 PC1.2 0x00698200 PC1.1 0x006813D0 PC1.0 0x006816F0 XB1.0 ?.
MagicBoltProjectile::MagicBoltProjectile(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apDominantEffect,
    EffectSetting* apAVEffect, NiPoint3 aOrigin, NiPoint3 aRotation)
    : MagicProjectile(apCaster, apSpell, apDominantEffect, apAVEffect, aOrigin, aRotation),
      spBoltProperty(0), spBoltNode(0), spSource(0), spTarget(0), spSoundNode(0)
{
    BoltShader::iSubSegments = iShockSubSegments.uValue.u;
    eState = MagicBoltProjectile::TRUNK;
    fSpeed = GetAVEffect()->GetProjectileSpeed() * fMagicProjectileBaseSpeed.uValue.f;
    pAreaBolts = 0;
    pTarget = 0;
    pSound = 0;
    fCollideTime = 0.0f;
    if ((TESObjectREFR*)apCaster->GetCasterStatsObject() == pPlayer && pPlayer->Get3D(1)
        && !pPlayer->Get3D(1)->GetAppCulled())
    {
        NiPoint3 location = data.Location;
        location.z = fShockCastVOffset.uValue.f + location.z;
        SetLocationOnReference(location);
    }
    NiPointer<NiAVObject> spObject = MagicProjectile::Clone3D(GetAVEffect());
    spObject = 0;
    Init3D();
    Set3DSimple(spBoltNode);
    MagicBoltProjectile::InitHavok();
    hkVector4 initVelocity;
    initVelocity.set(-NI_INFINITY, 0.0f, 0.0f, 0.0f);
    bhkCharacterController* pController = GetCharController();
    hkCharacterProxy* pProxy;
    if (pController && (pProxy = static_cast<hkCharacterProxy*>(pController->phkObject)) != 0)
        pProxy->setLinearVelocity(initVelocity);
    GetParentCell()->AddReference(this);
    eState = MagicBoltProjectile::TRUNK;
    if (GetAVEffect()->GetBoltSound())
    {
        UInt32 isoundFileID = GetAVEffect()->GetBoltSound()->GetFormID();
        if (pSound)
        {
            delete pSound;
            pSound = 0;
        }
        AudioManager* pAudioManager = appMain->GetAudioManager();
        if (pAudioManager && spSoundNode)
        {
            pSound = pAudioManager->GetSoundHandle(isoundFileID, 0x102, 1);
            if (pSound)
            {
                NiPoint3 loc = data.Location;
                pSound->SetPosition(loc.x, loc.y, loc.z);
                pAudioManager->RegisterMovingSound(pSound->GetID(), spSoundNode);
                pSound->Play(true);
            }
        }
    }
    CheckShotBehindWall();
    if ((GetCaster() ? (TESObjectREFR*)GetCaster()->GetCasterStatsObject() : 0) != pPlayer)
        MagicProjectile::fProjectileTracker += fMagicTrackingMultBolt.uValue.f;
    else
        g_processManager.ProjectilePostProcessList.AddHead(this);
}

extern SettingT<GameSettingCollection> fShockBoltsRadius;
// GLOBAL PC1.2.1 0x00B38130 XB1.2.1 ? PC1.2 0x00B38130 PC1.1 0x00AF72A8 PC1.0 0x00ADE568 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockBoltsRadiusStrength;
// GLOBAL PC1.2.1 0x00B38188 XB1.2.1 ? PC1.2 0x00B38188 PC1.1 0x00AF7548 PC1.0 0x00ADE648 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iShockSegmentsPerBolt;
// GLOBAL PC1.2.1 0x00B38198 XB1.2.1 ? PC1.2 0x00B38198 PC1.1 0x00AF73B4 PC1.0 0x00ADE368 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockSegmentVariance;
// GLOBAL PC1.2.1 0x00B381A8 XB1.2.1 ? PC1.2 0x00B381A8 PC1.1 0x00AF7478 PC1.0 0x00ADE520 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fShockSubSegmentVariance;

// Builds the bolt's 3D: a target node at the bolt position, the bolt node with the BSX flag set and the
// projectile's rotation, and the lightning shader under it set up from the shock settings.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00696CE0 XB1.2.1 0x82450C60 PC1.2 0x00696640 PC1.1 0x0067F680 PC1.0 0x0067F9A0 XB1.0 ?.
void MagicBoltProjectile::Init3D()
{
    spSoundNode = new NiNode(0);
    spSoundNode->SetWorldTranslate(GetLocationOnReference());
    spBoltNode = new NiNode(0);
    spBoltNode->SetTranslate(GetLocationOnReference());
    BSXFlags* pextra = (BSXFlags*)spBoltNode->GetExtraData(BSXFlags::pTag);
    if (!pextra)
    {
        pextra = new BSXFlags();
        spBoltNode->AddExtraData(BSXFlags::pTag, pextra);
    }
    pextra->SetFlags(1, true);
    spBoltProperty = 0;
    NiMatrix3 rot;
    NiPoint3 angle = GetAngleOnReference();
    rot.FromEulerAnglesZXY(angle.z, angle.x, angle.y);
    spBoltNode->SetRotate(rot);
    spBoltProperty = BoltShader::Start(spBoltNode, true);
    BoltShaderProperty* pLightning = spBoltProperty;
    if (!spBoltProperty)
        return;
    pLightning->iNumBolts = iShockNumBolts.uValue.u;
    spBoltProperty->fBoltsRadius = fShockBoltsRadius.uValue.f;
    spBoltProperty->fBoltsRadiusStrength = fShockBoltsRadiusStrength.uValue.f;
    spBoltProperty->fBoltSmallWidth = fShockBoltSmallWidth.uValue.f;
    spBoltProperty->fBoltGrowWidth = fShockBoltGrowWidth.uValue.f;
    spBoltProperty->CoreColor = NiColorA(fShockCoreColorR.uValue.f, fShockCoreColorG.uValue.f, fShockCoreColorB.uValue.f, 1.0f);
    spBoltProperty->GlowColor = NiColorA(fShockGlowColorR.uValue.f, fShockGlowColorG.uValue.f, fShockGlowColorB.uValue.f, 1.0f);
    spBoltProperty->fSegmentLength = fShockSegmentLength.uValue.f;
    spBoltProperty->iSegmentsPerBolt = iShockSegmentsPerBolt.uValue.u;
    spBoltProperty->fSegmentVariance = fShockSegmentVariance.uValue.f;
    spBoltProperty->fSubSegmentVariance = fShockSubSegmentVariance.uValue.f;
    spBoltProperty->bStartFromPoint = 1;
    spBoltProperty->InitSegmentData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float MagicProjectile::GetLastUpdate()
{
    return fLastUpdate;
}
