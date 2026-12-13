// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/SoulTrapEffect.cpp).
#include "Oblivion/AI/Actor.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/SoulTrapEffect.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
#include "TESShared/TESObjectCELL.h"
#include "Oblivion/Interface/InterfaceManager.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A4BF0 XB1.2.1 0x82462520 PC1.2 0x006A4790 PC1.1 0x0068CC20 PC1.0 0x0068CE70 XB1.0 ?.
ActiveEffect* SoulTrapEffect::Copy()
{
    SoulTrapEffect* presult = new SoulTrapEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A4D80 XB1.2.1 0x824625B0 PC1.2 0x006A4930 PC1.1 0x0068CCA0 PC1.0 0x0068CEF0 XB1.0 ?.
void SoulTrapEffect::Update(float afSecondsElapsed)
{
    Actor* pactor;
    if (GetTarget())
        pactor = this->pTarget->GetTargetAsActor();
    else
        pactor = 0;
    Actor* pcaster;
    if (GetCaster())
        pcaster = this->pCaster->GetCasterAsActor();
    else
        pcaster = 0;
    if (!pactor || pactor->IsDead(false) || !pcaster || pcaster->IsDead(false))
        Dispel(false);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A5050 XB1.2.1 0x82462660 PC1.2 0x006A4C00 PC1.1 0x0068D010 PC1.0 0x0068D270 XB1.0 ?.
void SoulTrapEffect::Finish()
{
    Actor* pactor;
    if (GetTarget())
        pactor = this->pTarget->GetTargetAsActor();
    else
        pactor = 0;
    Actor* pcaster;
    if (GetCaster())
        pcaster = this->pCaster->GetCasterAsActor();
    else
        pcaster = 0;
    if (pactor && pactor->IsDead(false) && pcaster && !pcaster->IsDead(false)
        && !pactor->GetEssential())
        TrapSoul();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A4C80 XB1.2.1 0x82462A48 PC1.2 0x006A4830 PC1.1 0x0068CD00 PC1.0 0x0068CF50 XB1.0 ?.
bool SoulTrapEffect::CheckTarget(MagicTarget* apTarget)
{
    Actor* pactor = apTarget ? apTarget->GetTargetAsActor() : 0;
    Creature* pcreature = (pactor && pactor->IsCreature()) ? static_cast<Creature*>(apTarget) : 0;
    if (pactor && !pactor->IsDead(false) && !pactor->IsDying() && !pactor->GetEssential()
        && (pactor->IsNPC() || (pcreature && pcreature->GetCreatureSoul() > 0)))
        return true;
    return false;
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A4D10 XB1.2.1 0x82462B80 PC1.2 0x006A48C0 PC1.1 F0x0068CD80 PC1.0 0x0068CFD0 XB1.0 ?.
ActiveEffect* SoulTrapEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new SoulTrapEffect(apCaster, apSpell, apEffect);
}

// Static initializer registering the SoulTrap effect factory.
// INIT PC1.2.1 0x009FED60 XB1.2.1 0x82A0AB38 PC1.2 0x009FEA80 PC1.1 0x009D6C50 PC1.0 0x009C5F80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0E0 XB1.2.1 ? PC1.2 0x00B3C0E0 PC1.1 0x00AFFBA0 PC1.0 0x00AE6168 XB1.0 ?. Name src: inferred
bool g_bSoulTrapEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::SOUL_TRAP, SoulTrapEffect::Instantiate);

extern SettingT<GameSettingCollection> sSoulCaptured;

// Traps the soul of the dying target in the caster's best soul gem, then plays the soul trap visual on the
// target.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A4DF0 XB1.2.1 0x82462730 PC1.2 0x006A49A0 PC1.1 0x0068CD80 PC1.0 0x0068D040 XB1.0 ?.
void SoulTrapEffect::TrapSoul()
{
    Actor* pcaster = GetCaster() ? GetCaster()->GetCasterAsActor() : 0;
    Actor* ptargetActor;
    Creature* pcreature;
    if (GetTarget())
    {
        ptargetActor = GetTarget()->GetTargetAsActor();
        if (ptargetActor && ptargetActor->IsCreature() && this->pTarget)
            pcreature = static_cast<Creature*>(this->pTarget);
        else
            pcreature = 0;
    }
    else
    {
        ptargetActor = 0;
        pcreature = 0;
    }
    bool bcasterPlayer = pcaster ? pcaster->IsPc() : false;
    SInt32 isoul = pcreature ? pcreature->GetCreatureSoul() : 0;
    if (!ptargetActor || !pcaster || (pcreature && isoul <= 0))
        return;
    InventoryChanges* pinventory = pcaster->GetExtra()->GetContainerChanges();
    bool bsuccess = pinventory->SetBestSoulGem(ptargetActor);
    if (bsuccess && bcasterPlayer)
    {
#ifdef VIBLIVION_OBSE
        OBSEHooks::SoulTrap(ptargetActor);
#endif
        Interface::ShowText(sSoulCaptured.uValue.str, 0, 1, -1.0f);
        InterfaceManager::PlayMenuSound(MENU_SOUND_SOUL_TRAP);
        pPlayer->IncMiscStat(PlayerCharacter::MSL_SOULS_TRAPPED, 1);
    }
    if (pcreature)
        pcreature->SetCreatureSoul(0);
    if (!pEffect->GetEffectSetting()->GetModel())
        return;
    float fCos = cos(-ptargetActor->GetHeading());
    NiPoint3 direction;
    direction.x = -(float)sin(-ptargetActor->GetHeading());
    direction.y = fCos;
    direction.z = 0.0f;
    TESObjectCELL* pCell = ptargetActor->GetParentCell();
    SInt32 quad = TESObjectCELL::GetQuadForRef(ptargetActor);
    NiNode* pparentnode = ptargetActor->GetParentCell()->QuadNodeChild(quad, TESObjectCELL::QNC_ACTIVE);
    BSTempEffectParticle* peffect = new BSTempEffectParticle(ptargetActor->GetParentCell(), 1.0f, pparentnode,
        this->pEffect->GetEffectSetting()->GetModel(), direction, ptargetActor->GetLocationOnReference(), 1.0f, 0);
    peffect->PlaySequence("SpecialIdle_Soultrap");
    g_processManager.AddTempEffect((BSTempEffect*)peffect);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
bool SoulTrapEffect::CheckDeletedCaster(MagicCaster* apCaster)
{
    bool bresult = ActiveEffect::CheckDeletedCaster(apCaster);
    if (bresult)
        Dispel(true);
    return bresult;
}
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A8A90 XB1.2.1 ? PC1.2 0x006A4820 PC1.1 F0x0068E620 PC1.0 F0x0068E880 XB1.0 ?.
void SoulTrapEffect::CopyData(ActiveEffect* apDestination)
{
    ActiveEffect::CopyData(apDestination);
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
SoulTrapEffect::~SoulTrapEffect()
{
}
