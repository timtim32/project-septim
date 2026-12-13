// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicTarget.cpp).
#include <float.h>
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include <mbstring.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/NonActorMagicTarget.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESSaveLoadGame.h"
#include <time.h>

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A1DD0 XB1.2.1 ? PC1.2 0x006A19B0 PC1.1 0x0068A180 PC1.0 0x0068A4B0 XB1.0 ?.
float MagicTarget::CheckResistance(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect)
{
    return 1.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A1DE0 XB1.2.1 ? PC1.2 F0x008CCF80 PC1.1 F0x006F2FF0 PC1.0 F0x006F31D0 XB1.0 ?.
bool MagicTarget::CheckAbsorb(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect, bool abReducedChance)
{
    return false;
}

// FUNCTION PC1.2.1 0x006A1D50 XB1.2.1 ? PC1.2 0x006A1930 PC1.1 0x0068A170 PC1.0 0x0068A4A0 XB1.0 ?.
MagicTarget::MagicTarget() : bShowTargetStats(0)
{
}

// FUNCTION PC1.2.1 0x006A1D60 XB1.2.1 ? PC1.2 0x006A1940 PC1.1 0x0068A190 PC1.0 0x0068A4C0 XB1.0 ?.
MagicTarget::~MagicTarget()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A1D70 XB1.2.1 0x8245E338 PC1.2 0x006A1950 PC1.1 0x0068A1A0 PC1.0 0x0068A4D0 XB1.0 ?.
Actor* MagicTarget::GetTargetAsActor()
{
    if (MagicTargetIsActor())
        return static_cast<Actor*>(this);
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A1DF0 XB1.2.1 0x8245E388 PC1.2 0x006A19C0 PC1.1 0x0068A220 PC1.0 0x0068A550 XB1.0 ?.
bool MagicTarget::IsSpellTarget(MagicItem* apSpell)
{
    BSSimpleList<ActiveEffect*>* plist = GetActiveEffectList();
    bool bfound = false;
    for (; plist && !bfound; plist = plist->m_pkNext)
    {
        ActiveEffect* pitem = plist->m_item;
        if (pitem && pitem->GetSpell() == apSpell)
            bfound = true;
    }
    return bfound;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A1E20 XB1.2.1 0x8245E408 PC1.2 0x006A19F0 PC1.1 0x0068A250 PC1.0 0x0068A580 XB1.0 ?.
bool MagicTarget::IsEnchantmentTarget(TESBoundObject* apEnchantmentSource)
{
    if (!apEnchantmentSource)
        return false;
    TESEnchantableForm* penchantable = dynamic_cast<TESEnchantableForm*>(apEnchantmentSource);
    MagicItem* penchantment = penchantable ? penchantable->GetFormEnchanting() : 0;
    if (!penchantment)
        return false;
    BSSimpleList<ActiveEffect*>* plist = GetActiveEffectList();
    bool bfound = false;
    while (plist && !bfound)
    {
        ActiveEffect* pitem = plist->m_item;
        if (pitem && pitem->GetSpell() == penchantment && pitem->GetEnchantmentSource() == (TESForm*)apEnchantmentSource)
            bfound = true;
        plist = plist->m_pkNext;
    }
    return bfound;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A1EA0 XB1.2.1 ? PC1.2 0x006A1A70 PC1.1 0x0068A2D0 PC1.0 0x0068A600 XB1.0 ?.
bool MagicTarget::HasEffect(MagicSystem::EffectID aiEffectID)
{
    BSSimpleList<ActiveEffect*>* plist = GetActiveEffectList();
    bool bfound = false;
    for (; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        if (bfound)
            break;
        ActiveEffect* pitem = plist->m_item;
        if (pitem && pitem->GetEffectItem()->data.iEffectID == aiEffectID)
            bfound = true;
    }
    return bfound;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A1EE0 XB1.2.1 0x8245E4E0 PC1.2 0x006A1AB0 PC1.1 0x0068A310 PC1.0 0x0068A640 XB1.0 ?.
bool MagicTarget::HasHostileEffect(MagicCaster* apCaster)
{
    for (BSSimpleList<ActiveEffect*>* plist = GetActiveEffectList(); plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        ActiveEffect* pitem = plist->m_item;
        if (pitem && pitem->GetEffectItem()->IsHostile() && pitem->GetCaster() == apCaster)
            return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8245FAD8 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void MagicTarget::RemoveEffect(ActiveEffect* apEffect)
{
    GetActiveEffectList()->Remove(apEffect);
    EffectRemoved(apEffect);
    delete apEffect;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A2550 XB1.2.1 0x8245F6F0 PC1.2 0x006A2120 PC1.1 0x0068A8D0 PC1.0 0x0068AC00 XB1.0 ?.
void MagicTarget::Dispel(MagicSystem::EffectID aeEffectID, MagicItem* apSpellException)
{
    BSSimpleList<ActiveEffect*>* plast = GetActiveEffectList();
    BSSimpleList<ActiveEffect*>* pcurrent = plast;
    while (pcurrent)
    {
        BSSimpleList<ActiveEffect*>* pnext = pcurrent->m_pkNext;
        if (!pnext && !pcurrent->m_item)
            break;
        ActiveEffect* peffect = pcurrent->m_item;
        if (peffect && !peffect->IsFinished() && peffect->GetEffectItem()->data.iEffectID == aeEffectID && peffect->GetSpell() != apSpellException)
        {
            peffect->Dispel(true);
            RemoveEffect(peffect);
            if (pcurrent != plast)
                pcurrent = plast->m_pkNext;
        }
        else
        {
            plast = pcurrent;
            pcurrent = pnext;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A24B0 XB1.2.1 0x8245F5E0 PC1.2 0x006A2080 PC1.1 0x0068A830 PC1.0 0x0068AB60 XB1.0 ?.
void MagicTarget::Dispel(MagicSystem::EffectID aeEffectID, MagicCaster* apCaster)
{
    BSSimpleList<ActiveEffect*>* plast = GetActiveEffectList();
    BSSimpleList<ActiveEffect*>* pcurrent = plast;
    while (pcurrent)
    {
        if (pcurrent->IsEmpty())
            break;
        ActiveEffect* peffect = pcurrent->m_item;
        bool bcasterCheck = apCaster ? apCaster == peffect->GetCaster() : true;
        if (peffect && !peffect->IsFinished() && peffect->GetEffectItem()->data.iEffectID == aeEffectID && bcasterCheck)
        {
            peffect->Dispel(true);
            RemoveEffect(peffect);
            if (pcurrent != plast)
                pcurrent = plast->m_pkNext;
        }
        else
        {
            plast = pcurrent;
            pcurrent = pcurrent->m_pkNext;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A1F70 XB1.2.1 0x8245F2B8 PC1.2 0x006A1B40 PC1.1 0x0068A3A0 PC1.0 0x0068A6D0 XB1.0 ?.
void MagicTarget::Dispel(MagicItem* apSpell, MagicCaster* apCaster, ActiveEffect* apActiveEffect)
{
    BSSimpleList<ActiveEffect*>* pcurrent = GetActiveEffectList();
    if (!pcurrent)
        return;
    do
    {
        BSSimpleList<ActiveEffect*>* pnext = pcurrent->m_pkNext;
        if (!pnext && !pcurrent->m_item)
            return;
        ActiveEffect* peffect = pcurrent->m_item;
        if (peffect && !peffect->IsFinished() && peffect->GetSpell() == apSpell
            && (apCaster ? peffect->GetCaster() == apCaster : true)
            && (apActiveEffect ? apActiveEffect->GetEnchantmentSource() == peffect->GetEnchantmentSource() : true))
        {
            if (apActiveEffect)
            {
                EffectItem* pOther = apActiveEffect->GetEffectItem();
                if (!peffect->GetEffectItem()->Compare(pOther))
                {
                    peffect->Dispel(true);
                    return;
                }
            }
            else
                peffect->Dispel(true);
        }
        pcurrent = pnext;
    } while (pcurrent);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A2160 XB1.2.1 0x8245F8B0 PC1.2 0x006A1D30 PC1.1 0x0068A580 PC1.0 0x0068A8B0 XB1.0 ?.
void MagicTarget::Dispel()
{
    BSSimpleList<ActiveEffect*>* plist = GetActiveEffectList();
    while (plist && (!plist->IsEmpty()))
    {
        ActiveEffect* peffect = plist->m_item;
        plist = plist->m_pkNext;
        if (peffect)
            peffect->Dispel(true);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A1F30 XB1.2.1 0x8245E5C0 PC1.2 0x006A1B00 PC1.1 0x0068A360 PC1.0 0x0068A690 XB1.0 ?.
float MagicTarget::GetEffectMagnitude(MagicSystem::EffectID aiEffectID)
{
    for (BSSimpleList<ActiveEffect*>* plist = GetActiveEffectList(); plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        ActiveEffect* pitem = plist->m_item;
        if (pitem && pitem->GetEffectItem()->data.iEffectID == aiEffectID)
            return pitem->GetMagnitude();
    }
    return 0.0f;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A2110 XB1.2.1 0x8245F7E8 PC1.2 0x006A1CE0 PC1.1 0x0068A530 PC1.0 0x0068A860 XB1.0 ?.
void MagicTarget::Dispel(TESBoundObject* apEnchantmentSource, bool abNow)
{
    if (!apEnchantmentSource)
        return;
    BSSimpleList<ActiveEffect*>* pcurrent = GetActiveEffectList();
    if (!pcurrent)
        return;
    do
    {
        if (pcurrent->IsEmpty())
            return;
        ActiveEffect* peffect = pcurrent->m_item;
        pcurrent = pcurrent->m_pkNext;
        if (peffect && !peffect->IsFinished() && peffect->GetEnchantmentSource() == apEnchantmentSource)
            peffect->Dispel(abNow);
    } while (pcurrent);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A2CF0 XB1.2.1 0x8245E670 PC1.2 0x006A28C0 PC1.1 0x0068B000 PC1.0 0x0068B2E0 XB1.0 ?.
bool MagicTarget::AddTarget(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect, bool abAreaTarget)
{
    if (apActiveEffect->GetEffectItem()->data.iRange)
    {
        bool bignoreResistance = apActiveEffect->GetEffectItem()->IsScriptEffect() ? apSpell->IgnoreResistance() : false;
        if (!bignoreResistance && !apSpell->GetNoAbsorbOrReflect())
        {
            if (CheckReflect(apCaster, apSpell, apActiveEffect))
            {
                EffectReflected(apCaster, apActiveEffect);
                return false;
            }
            if (CheckAbsorb(apCaster, apSpell, apActiveEffect, false))
            {
                EffectAbsorbed(apCaster, apActiveEffect);
                return false;
            }
        }
    }
    return CheckAddEffect(apCaster, apSpell, apActiveEffect);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A2280 XB1.2.1 0x8245EF50 PC1.2 0x006A1E50 PC1.1 0x0068A660 PC1.0 0x0068A990 XB1.0 ?.
void MagicTarget::UpdateTarget(float afSecondsElapsed)
{
    bool bOnlyScriptEffect = false;
    BSSimpleList<ActiveEffect*>* plist = GetActiveEffectList();
    if (MagicTargetIsActor())
    {
        Actor* actor = static_cast<Actor*>(this);
        if (actor && !actor->GetCurrentAIProcess())
            return;
        if (!GetTargetStatsObject()->Get3D())
            return;
        if (!GetTargetStatsObject()->GetParentCell())
            return;
        if (!GetTargetStatsObject()->GetParentCell()->Get3D())
            return;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
        if (!actor->bProcessMe && !pSaveLoadGame->GetLoading())
            bOnlyScriptEffect = true;
#endif
    }
    if (!plist)
        return;
    do
    {
        if (plist->IsEmpty())
            break;
        BSSimpleList<ActiveEffect*>* pnext = plist->m_pkNext;
        ActiveEffect* peffect = plist->m_item;
        if (peffect && (!bOnlyScriptEffect || peffect->GetEffectItem()->GetEffectSetting()->GetEffectID() == 'FFES'))
        {
            peffect->UpdateEffect(afSecondsElapsed);
            if (peffect->IsFinished())
            {
                if (plist == GetActiveEffectList())
                    pnext = plist;
                RemoveEffect(peffect);
            }
        }
        plist = pnext;
    } while (plist);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A23B0 XB1.2.1 0x8245F120 PC1.2 0x006A1F80 PC1.1 0x0068A740 PC1.0 0x0068AA70 XB1.0 ?.
void MagicTarget::StartSpell(MagicItem* apSpell)
{
    BSSimpleList<ActiveEffect*>* plist = GetActiveEffectList();
    if (MagicTargetIsActor())
    {
        Actor* actor = static_cast<Actor*>(this);
        if (actor && !actor->GetCurrentAIProcess())
            return;
        if (!GetTargetStatsObject()->Get3D())
            return;
        if (!GetTargetStatsObject()->GetParentCell())
            return;
        if (!GetTargetStatsObject()->GetParentCell()->Get3D())
            return;
    }
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        ActiveEffect* peffect = plist->m_item;
        BSSimpleList<ActiveEffect*>* pnext = plist->m_pkNext;
        if (peffect && peffect->GetSpell() == apSpell)
        {
            if (!peffect->IsStarted())
                peffect->UpdateEffect(0.1f);
            if (peffect->IsFinished())
            {
                if (plist == GetActiveEffectList())
                    pnext = plist;
                RemoveEffect(peffect);
            }
        }
        plist = pnext;
    }
}

// Compares two active effects by school, name, magnitude and duration.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A25E0 XB1.2.1 0x8245FB60 PC1.2 0x006A21B0 PC1.1 0x0068A950 PC1.0 0x0068AC80 XB1.0 ?.
int MagicTarget::ActiveEffectListCompareFn(ActiveEffect* apCompare1, ActiveEffect* apCompare2)
{
    char ucompare1[256];
    char ucompare2[256];
    EffectItem* pItemA = apCompare1->GetEffectItem();
    float fDurationA;
    if (pItemA->GetEffectSetting()->IsFlagSet(EffectSetting::NO_DURATION))
        fDurationA = 1000.0f;
    else
        fDurationA = apCompare1->GetDuration();
    float fMagnitudeA;
    if (pItemA->GetEffectSetting()->IsFlagSet(EffectSetting::NO_MAGNITUDE))
        fMagnitudeA = 1000.0f;
    else
        fMagnitudeA = apCompare1->GetMagnitude();
    char cA;
    if (pItemA->GetMagicSchool() == MagicSystem::ALTERATION)
        cA = 'C';
    else if (pItemA->GetMagicSchool() == MagicSystem::CONJURATION)
        cA = 'E';
    else if (pItemA->GetMagicSchool() == MagicSystem::DESTRUCTION)
        cA = 'A';
    else if (pItemA->GetMagicSchool() == MagicSystem::ILLUSION)
        cA = 'D';
    else if (pItemA->GetMagicSchool() == MagicSystem::MYSTICISM)
        cA = 'F';
    else
        cA = pItemA->GetMagicSchool() == MagicSystem::RESTORATION ? 'B' : 'Z';
    sprintf(ucompare1, "%c%.30s%.1f%.1f", cA, pItemA->GetEffectName().m_data, fMagnitudeA, fDurationA);
    EffectItem* pItemB = apCompare2->GetEffectItem();
    float fDurationB;
    if (pItemB->GetEffectSetting()->IsFlagSet(EffectSetting::NO_DURATION))
        fDurationB = 1000.0f;
    else
        fDurationB = apCompare2->GetDuration();
    float fMagnitudeB;
    if (pItemB->GetEffectSetting()->IsFlagSet(EffectSetting::NO_MAGNITUDE))
        fMagnitudeB = 1000.0f;
    else
        fMagnitudeB = apCompare2->GetMagnitude();
    char cB;
    if (pItemB->GetMagicSchool() == MagicSystem::ALTERATION)
        cB = 'C';
    else if (pItemB->GetMagicSchool() == MagicSystem::CONJURATION)
        cB = 'E';
    else if (pItemB->GetMagicSchool() == MagicSystem::DESTRUCTION)
        cB = 'A';
    else if (pItemB->GetMagicSchool() == MagicSystem::ILLUSION)
        cB = 'D';
    else if (pItemB->GetMagicSchool() == MagicSystem::MYSTICISM)
        cB = 'F';
    else
        cB = pItemB->GetMagicSchool() == MagicSystem::RESTORATION ? 'B' : 'Z';
    sprintf(ucompare2, "%c%.30s%.1f%.1f", cB, pItemB->GetEffectName().m_data, fMagnitudeB, fDurationB);
    return _mbsicmp((unsigned char*)ucompare1, (unsigned char*)ucompare2);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A2250 XB1.2.1 0x8245FE68 PC1.2 0x006A1E20 PC1.1 0x0068A1C0 PC1.0 0x0068A4F0 XB1.0 ?.
UInt32 MagicTarget::GetMagicTargetFormID()
{
    if (MagicTargetIsActor())
        return static_cast<Actor*>(this)->GetFormID();
    return static_cast<NonActorMagicTarget*>(this)->GetTargetStatsObject()->GetFormID();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A1D90 XB1.2.1 0x8245FEE0 PC1.2 0x006A1970 PC1.1 0x0068A1E0 PC1.0 0x0068A510 XB1.0 ?.
MagicTarget* MagicTarget::GetMagicTargetByNumericID(UInt32 aiFormID)
{
    TESForm* pform = TESForm::GetFormByNumericID(aiFormID);
    if (pform)
    {
        TESObjectREFR* pref = dynamic_cast<TESObjectREFR*>(pform);
        if (pref)
            return pref->GetMagicTarget();
    }
    return 0;
}

#if OBLIVION_VERSION < OBLIVION_1_1_425
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 0x0068A8F0 XB1.0 ?.
void MagicTarget::DispelAllSpells()
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A2190 XB1.2.1 0x8245F960 PC1.2 0x006A1D60 PC1.1 0x0068A5C0 PC1.0 - XB1.0 -.
void MagicTarget::DispelAllSpells(bool abnow)
#endif
{
    BSSimpleList<ActiveEffect*>* plist = GetActiveEffectList();
    while (plist && !plist->IsEmpty())
    {
        ActiveEffect* peffect = plist->GetItem();
        plist = plist->GetNext();
        if (peffect)
        {
            MagicItem* pspell = peffect->GetSpell();
            if (!pspell->GetSpellType() || pspell->GetSpellType() == MagicSystem::POWER || pspell->GetSpellType() == MagicSystem::LESSER_POWER
                || pspell->GetSpellType() == MagicSystem::POTION || pspell->GetSpellType() == MagicSystem::WORTCRAFT)
#if OBLIVION_VERSION < OBLIVION_1_1_425
                peffect->Dispel(false);
#else
                peffect->Dispel(abnow);
#endif
            else
            {
                EnchantmentItem* pench = dynamic_cast<EnchantmentItem*>(pspell);
                if (pench && !pench->data.eCastingType)
#if OBLIVION_VERSION < OBLIVION_1_1_425
                    peffect->Dispel(false);
#else
                    peffect->Dispel(abnow);
#endif
            }
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A2000 XB1.2.1 0x8245F3E8 PC1.2 0x006A1BD0 PC1.1 0x0068A430 PC1.0 0x0068A760 XB1.0 ?.
void MagicTarget::Dispel(MagicSystem::SpellType aeSpellType)
{
    if (aeSpellType == MagicSystem::DISEASE)
    {
        Actor* ptargetActor = dynamic_cast<Actor*>(GetTargetStatsObject());
        if (ptargetActor)
        {
            bool bcasterCheck = false;
            do
            {
                BSSimpleList<SpellItem*>* pspells = ptargetActor->GetActorBase(false)->GetSpellList();
                bcasterCheck = false;
                while (pspells && !pspells->IsEmpty())
                {
                    BSSimpleList<SpellItem*>* pnext = pspells->GetNext();
                    SpellItem* pitem = pspells->GetItem();
                    if (pitem && ((MagicItem*)pitem)->GetSpellType() == MagicSystem::DISEASE)
                    {
                        ptargetActor->RemoveSpell(pitem);
                        bcasterCheck = true;
                        break;
                    }
                    pspells = pnext;
                }
            } while (bcasterCheck);
        }
    }
    else
    {
        BSSimpleList<ActiveEffect*>* pspells = GetActiveEffectList();
        while (pspells && !pspells->IsEmpty())
        {
            ActiveEffect* peffect = pspells->GetItem();
            BSSimpleList<ActiveEffect*>* pnext = pspells->GetNext();
            if (peffect && !peffect->IsFinished())
            {
                AlchemyItem* ppotion = dynamic_cast<AlchemyItem*>(peffect->GetSpell());
                bool bpoisonPotion = ppotion ? ppotion->CanBePoison() : false;
                if (peffect->GetSpell()->GetSpellType() == aeSpellType || (bpoisonPotion && aeSpellType == MagicSystem::POISON))
                    peffect->Dispel(false);
            }
            pspells = pnext;
        }
    }
}

extern SettingT<GameSettingCollection> sMagicEffectResisted;

// Adds a copy of an active effect to the target: rolls the target's resistance (abilities, diseases, powers and
// self-targeted effects are never resisted), reports a full resist, checks the effect can apply to this target,
// dispels the effects it replaces and inserts the copy into the sorted effect list. Logs to the console when
// magic logging is on.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A27F0 XB1.2.1 0x8245E7C8 PC1.2 0x006A23C0 PC1.1 0x0068AB50 PC1.0 0x0068AE80 XB1.0 ?.
bool MagicTarget::CheckAddEffect(MagicCaster* apCaster, MagicItem* apSpell, ActiveEffect* apActiveEffect)
{
    TESObjectREFR* ptargetRefr = GetTargetStatsObject();
    if (ptargetRefr)
        Script::SetActionFlag(apActiveEffect->GetEffectItem()->GetEffectSetting(), ptargetRefr->GetExtra(), 0x2000);
    bool bignoreResistance;
    if (apActiveEffect->GetEffectItem()->IsScriptEffect())
        bignoreResistance = apSpell->IgnoreResistance();
    else
        bignoreResistance = false;
    bignoreResistance |= (ptargetRefr == pPlayer && !apActiveEffect->GetEffectItem()->data.iRange
        && (!apSpell->GetSpellType() || apSpell->GetSpellType() == MagicSystem::POWER || apSpell->GetSpellType() == MagicSystem::LESSER_POWER));
    float fresistance = (apSpell->GetSpellType() == MagicSystem::ABILITY || apSpell->GetSpellType() == MagicSystem::DISEASE || bignoreResistance) ? 1.0f : CheckResistance(apCaster, apSpell, apActiveEffect);
    if (fresistance <= 0.0f)
    {
        if (apCaster == (pPlayer ? (MagicCaster*)pPlayer : 0) && this != (pPlayer ? (MagicTarget*)pPlayer : 0))
        {
            char acText[260];
            sprintf(acText, "%s %s", apActiveEffect->GetEffectItem()->GetEffectName().String(), sMagicEffectResisted.uValue.str);
            Interface::ShowText(acText, 0, 1, -1.0f);
        }
        if (MagicSystem::GetShowMagicStats())
        {
            const char* pszName = GetTargetStatsObject() ? GetTargetStatsObject()->GetFullName() : "{NULL}";
            Interface::PrintLine("Target: %s FULLY RESISTED Spell: %s Effect: %s", pszName, apSpell->GetFullName(), apActiveEffect->GetEffectItem()->GetEffectName().String(),
                (double)fresistance);
        }
        return false;
    }
    if (this == (pPlayer ? (MagicTarget*)pPlayer : 0) && PlayerCharacter::IsGodMode()
        && apActiveEffect->GetEffectItem()->IsHostile())
        return false;
    if (!apActiveEffect->CheckTarget(this))
    {
        if (MagicSystem::GetShowMagicStats())
        {
            const char* pszName = GetTargetStatsObject() ? GetTargetStatsObject()->GetFullName() : "{NULL}";
            Interface::PrintLine("Invalid Target: Target: %s Spell: %s Effect: %s", pszName, apSpell->GetFullName(), apActiveEffect->GetEffectItem()->GetEffectName().String());
        }
        return false;
    }
    if (apActiveEffect->FromWornEnchantment())
    {
        if (apActiveEffect->GetEffectSetting()->IsFlagSetAny(0x30000))
        {
            for (BSSimpleList<ActiveEffect*>* pactiveEffects = GetActiveEffectList(); pactiveEffects; pactiveEffects = pactiveEffects->m_pkNext)
            {
                if (!pactiveEffects->m_pkNext && !pactiveEffects->m_item)
                    break;
                ActiveEffect* peffect = pactiveEffects->m_item;
                if (peffect && MagicSystem::CheckBoundItemEffects(apActiveEffect->GetEffectItem(), peffect->GetEffectItem()))
                    Dispel(peffect->GetSpell(), 0, peffect);
            }
        }
    }
    else
    {
        bool bdoSpellDispel = true;
        switch (apSpell->GetSpellType())
        {
        case MagicSystem::POTION:
        case MagicSystem::WORTCRAFT:
            bdoSpellDispel = false;
            break;
        case MagicSystem::ENCHANTMENT:
            if (apActiveEffect->GetEnchantmentSource() && apActiveEffect->GetEnchantmentSource()->GetFormType() == BOOK_ID)
                bdoSpellDispel = false;
            break;
        }
        if (bdoSpellDispel)
            Dispel(apSpell, apCaster, apActiveEffect);
    }
    ActiveEffect* pactiveEffect = apActiveEffect->Copy();
    if (!pactiveEffect)
        return false;
    pactiveEffect->SetTarget(this);
    IngredientItem* pingredient = dynamic_cast<IngredientItem*>(apSpell);
    if (!pingredient)
        pactiveEffect->AdjustEffectiveness(fresistance);
    if (GetActiveEffectList())
    {
        GetActiveEffectList()->Insert(pactiveEffect, MagicTarget::ActiveEffectListCompareFn);
        EffectAdded(pactiveEffect);
        if (pactiveEffect->GetEffectItem()->GetEffectSetting()->GetEffectID() == 'PMAV')
            pactiveEffect->UpdateEffect(0.0f);
        if (MagicSystem::GetShowMagicStats())
        {
            Interface::PrintLine("Effect %s from spell %s added to %s. Mag: %.2f/%d Dur: %.2f/%d", pactiveEffect->GetEffectItem()->GetEffectName().String(), apSpell->GetFullName(),
                ptargetRefr ? ptargetRefr->GetFullName() : "{NULL}", (double)pactiveEffect->GetMagnitude(), pactiveEffect->GetEffectItem()->GetMagnitude(), (double)pactiveEffect->GetDuration(),
                pactiveEffect->GetEffectItem()->GetDuration());
        }
#ifdef VIBLIVION_OBSE
        OBSEHooks::MagicApply(this, apCaster, apSpell);
#endif
        return true;
    }
    delete pactiveEffect;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool ActiveEffect::IsStarted()
{
    return bStarted;
}
