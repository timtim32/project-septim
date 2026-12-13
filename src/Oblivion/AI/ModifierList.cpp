// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/ModifierList.cpp).
#include "BSShared/BSAssert.h"
#include "BSHavok/bhkBlendCollisionObjectAddRotation.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkConvert.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSFurnitureMarker.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DefaultCombatStyle.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicHitEffect.h"
#include "Oblivion/Magic/MagicLight.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/ReanimateEffect.h"
#include "Oblivion/Magic/SummonCreatureEffect.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/WeaponObject.h"
#include "TESShared/LipSynchAnim.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "Oblivion/AI/ModifierList.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESWorldSpace.h"
#include <time.h>
#include <xmmintrin.h>
#include "BSHavok/bhkRigidBody.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <mbstring.h>
#include "Oblivion/Magic/MagicProjectile.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <string>
#include "TESShared/BSTexturePalette.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESObjectAPPA.h"
#include "Types.h"
#include <vector>
#include <windows.h>

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0067EC70 XB1.2.1 ? PC1.2 F0x0067E650 PC1.1 F0x006E0950 PC1.0 F0x00668B20 XB1.0 ?.
void Modifier::SetValue(float afValue)
{
    fValue = afValue;
}

// FUNCTION PC1.2.1 0x0065BE10 XB1.2.1 0x82408548 PC1.2 0x0065B940 PC1.1 0x006474F0 PC1.0 0x00647700 XB1.0 ?.
ModifierList::ModifierList()
{
    pFatigueModifier = new Modifier(10, 0.0f);
    pMagickaModifier = new Modifier(9, 0.0f);
    pFastModifiers = 0;
}

// FUNCTION PC1.2.1 0x0065CCC0 XB1.2.1 ? PC1.2 0x0065C770 PC1.1 0x006482C0 PC1.0 0x00648550 XB1.0 ?.
ModifierList::~ModifierList()
{
    DeleteAllModifiers();
    DeleteModifier(&pMagickaModifier);
    DeleteModifier(&pFatigueModifier);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065C6A0 XB1.2.1 0x82408668 PC1.2 0x0065C150 PC1.1 0x00647CD0 PC1.0 0x00647EF0 XB1.0 ?.
void ModifierList::DeleteAllModifiers()
{
    while (Modifier* pitem = entries.GetItem())
    {
        delete pitem;
        entries.RemoveHead();
    }
    if (pFastModifiers)
    {
        delete pFastModifiers;
        pFastModifiers = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065CD10 XB1.2.1 0x82408700 PC1.2 0x0065C7C0 PC1.1 0x00648310 PC1.0 0x006485A0 XB1.0 ?.
void ModifierList::SetAllModifiers(ModifierList* apSource)
{
    DeleteAllModifiers();
    if (!apSource)
        return;
    SetModifier(10, apSource->pFatigueModifier ? apSource->pFatigueModifier->GetValue() : 0.0f);
    SetModifier(9, apSource->pMagickaModifier ? apSource->pMagickaModifier->GetValue() : 0.0f);
    if (apSource->pFastModifiers)
    {
        if (apSource->pFastModifiers->pHealthModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pHealthModifier));
        if (apSource->pFastModifiers->pEncumbranceModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pEncumbranceModifier));
        if (apSource->pFastModifiers->pMagickaMultiplierModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pMagickaMultiplierModifier));
        if (apSource->pFastModifiers->pParalysisModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pParalysisModifier));
        if (apSource->pFastModifiers->pResponsibilityModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pResponsibilityModifier));
        if (apSource->pFastModifiers->pSilenceModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pSilenceModifier));
        if (apSource->pFastModifiers->pPersonalityModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pPersonalityModifier));
        if (apSource->pFastModifiers->pWaterWalkingModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pWaterWalkingModifier));
        if (apSource->pFastModifiers->pChameleonModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pChameleonModifier));
        if (apSource->pFastModifiers->pInvisibilityModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pInvisibilityModifier));
        if (apSource->pFastModifiers->pNightEyeBonusModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pNightEyeBonusModifier));
        if (apSource->pFastModifiers->pAggressionModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pAggressionModifier));
        if (apSource->pFastModifiers->pAcrobaticsModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pAcrobaticsModifier));
        if (apSource->pFastModifiers->pEnduranceModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pEnduranceModifier));
        if (apSource->pFastModifiers->pLuckModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pLuckModifier));
        if (apSource->pFastModifiers->pStrengthModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pStrengthModifier));
        if (apSource->pFastModifiers->pSpeedModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pSpeedModifier));
        if (apSource->pFastModifiers->pAthleticsModifier)
            AddModifier(new Modifier(apSource->pFastModifiers->pAthleticsModifier));
    }
    for (BSSimpleList<Modifier*>* node = &apSource->entries; node; node = node->m_pkNext)
    {
        if (!node->GetItem())
            break;
        Modifier* pitem = node->m_item;
        AddModifier(new Modifier(pitem));
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065C8F0 XB1.2.1 0x824090D0 PC1.2 0x0065C3A0 PC1.1 0x00647F10 PC1.0 0x00648130 XB1.0 ?.
void ModifierList::AddModifier(Modifier* apModifier)
{
    if (!apModifier)
        return;
    char ckey = apModifier->GetKey();
    switch (ckey)
    {
    case 9:
        pMagickaModifier->SetValue(apModifier->GetValue());
        delete apModifier;
        return;
    case 10:
        pFatigueModifier->SetValue(apModifier->GetValue());
        delete apModifier;
        return;
    case 0:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 11:
    case 13:
    case 26:
    case 33:
    case 36:
    case 40:
    case 41:
    case 46:
    case 47:
    case 48:
    case 49:
    case 56:
        AddFastModifier(ckey, apModifier);
        return;
    default:
        entries.AddHead(apModifier);
        return;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065BE70 XB1.2.1 0x82409228 PC1.2 0x0065B9A0 PC1.1 0x00647550 PC1.0 0x00647760 XB1.0 ?.
void ModifierList::DeleteFastModifier(char acKey)
{
    if (!pFastModifiers)
        return;
    switch (acKey)
    {
    case 8:
        DeleteModifier(&pFastModifiers->pHealthModifier);
        break;
    case 11:
        DeleteModifier(&pFastModifiers->pEncumbranceModifier);
        break;
    case 40:
        DeleteModifier(&pFastModifiers->pMagickaMultiplierModifier);
        break;
    case 48:
        DeleteModifier(&pFastModifiers->pParalysisModifier);
        break;
    case 36:
        DeleteModifier(&pFastModifiers->pResponsibilityModifier);
        break;
    case 49:
        DeleteModifier(&pFastModifiers->pSilenceModifier);
        break;
    case 6:
        DeleteModifier(&pFastModifiers->pPersonalityModifier);
        break;
    case 56:
        DeleteModifier(&pFastModifiers->pWaterWalkingModifier);
        break;
    case 46:
        DeleteModifier(&pFastModifiers->pChameleonModifier);
        break;
    case 47:
        DeleteModifier(&pFastModifiers->pInvisibilityModifier);
        break;
    case 41:
        DeleteModifier(&pFastModifiers->pNightEyeBonusModifier);
        break;
    case 33:
        DeleteModifier(&pFastModifiers->pAggressionModifier);
        break;
    case 26:
        DeleteModifier(&pFastModifiers->pAcrobaticsModifier);
        break;
    case 5:
        DeleteModifier(&pFastModifiers->pEnduranceModifier);
        break;
    case 7:
        DeleteModifier(&pFastModifiers->pLuckModifier);
        break;
    case 0:
        DeleteModifier(&pFastModifiers->pStrengthModifier);
        break;
    case 4:
        DeleteModifier(&pFastModifiers->pSpeedModifier);
        break;
    case 13:
        DeleteModifier(&pFastModifiers->pAthleticsModifier);
        break;
    default:
        return;
    }
    FastModifierCollection* pArray = pFastModifiers;
    if (pArray->pHealthModifier || pArray->pEncumbranceModifier || pArray->pMagickaMultiplierModifier || pArray->pParalysisModifier || pArray->pResponsibilityModifier || pArray->pSilenceModifier || pArray->pPersonalityModifier || pArray->pWaterWalkingModifier || pArray->pChameleonModifier || pArray->pInvisibilityModifier || pArray->pNightEyeBonusModifier || pArray->pAggressionModifier || pArray->pAcrobaticsModifier || pArray->pEnduranceModifier || pArray->pLuckModifier || pArray->pStrengthModifier || pArray->pSpeedModifier || pArray->pAthleticsModifier)
        return;
    delete pFastModifiers;
    pFastModifiers = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065BC40 XB1.2.1 ? PC1.2 0x0065B770 PC1.1 0x006472D0 PC1.0 0x006474E0 XB1.0 ?.
void ModifierList::DeleteModifier(Modifier** apModifier)
{
    if (apModifier && *apModifier)
    {
        delete *apModifier;
        *apModifier = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065C9B0 XB1.2.1 0x82409500 PC1.2 0x0065C460 PC1.1 0x00647FD0 PC1.0 0x006481F0 XB1.0 ?.
void ModifierList::DeleteModifier(Modifier* apModifier)
{
    if (!apModifier)
        return;
    switch ((SInt8)apModifier->GetKey())
    {
    case 9:
        pMagickaModifier->SetValue(0.0f);
        return;
    case 10:
        pFatigueModifier->SetValue(0.0f);
        return;
    case 0:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 11:
    case 13:
    case 26:
    case 33:
    case 36:
    case 40:
    case 41:
    case 46:
    case 47:
    case 48:
    case 49:
    case 56:
        DeleteFastModifier(apModifier->GetKey());
        return;
    default:
        entries.Remove(apModifier);
        delete apModifier;
        return;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065CB00 XB1.2.1 0x82409800 PC1.2 0x0065C5B0 PC1.1 0x00648120 PC1.0 0x006483B0 XB1.0 ?.
void ModifierList::SetModifier(char acKey, float afValue)
{
    Modifier* pModifier = GetModifierItem(acKey);
    if (!pModifier)
    {
        if (afValue != 0.0f)
            AddModifier(new Modifier(acKey, afValue));
    }
    else if (afValue == 0.0f)
        DeleteModifier(pModifier);
    else
        pModifier->SetValue(afValue);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065CB80 XB1.2.1 0x824098C0 PC1.2 0x0065C630 PC1.1 0x006481A0 PC1.0 0x00648430 XB1.0 ?.
float ModifierList::GetModifier(char acKey)
{
    Modifier* pModifier = GetModifierItem(acKey);
    float result;
    if (pModifier)
        result = pModifier->GetValue();
    else
        result = 0.0f;
    return result;
}

// FUNCTION PC1.2.1 0x0065BCA0 XB1.2.1 ? PC1.2 0x0065B7D0 PC1.1 0x00647380 PC1.0 0x00647590 XB1.0 ?.
FastModifierCollection::FastModifierCollection()
{
    pHealthModifier = 0;
    pEncumbranceModifier = 0;
    pMagickaMultiplierModifier = 0;
    pParalysisModifier = 0;
    pResponsibilityModifier = 0;
    pSilenceModifier = 0;
    pPersonalityModifier = 0;
    pWaterWalkingModifier = 0;
    pChameleonModifier = 0;
    pInvisibilityModifier = 0;
    pNightEyeBonusModifier = 0;
    pAggressionModifier = 0;
    pAcrobaticsModifier = 0;
    pEnduranceModifier = 0;
    pLuckModifier = 0;
    pStrengthModifier = 0;
    pSpeedModifier = 0;
    pAthleticsModifier = 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0065C710 XB1.2.1 0x82408DD0 PC1.2 0x0065C1C0 PC1.1 0x00647D30 PC1.0 0x00647F50 XB1.0 ?.
void ModifierList::AddFastModifier(char acKey, Modifier* apNew)
{
    if (!apNew && !pFastModifiers)
        return;
    DeleteFastModifier(acKey);
    if (apNew && apNew->GetValue() != 0.0f)
    {
        if (!pFastModifiers)
            pFastModifiers = new FastModifierCollection();
        switch (acKey)
        {
        case 8:
            pFastModifiers->pHealthModifier = apNew;
            break;
        case 11:
            pFastModifiers->pEncumbranceModifier = apNew;
            break;
        case 40:
            pFastModifiers->pMagickaMultiplierModifier = apNew;
            break;
        case 48:
            pFastModifiers->pParalysisModifier = apNew;
            break;
        case 36:
            pFastModifiers->pResponsibilityModifier = apNew;
            break;
        case 49:
            pFastModifiers->pSilenceModifier = apNew;
            break;
        case 6:
            pFastModifiers->pPersonalityModifier = apNew;
            break;
        case 56:
            pFastModifiers->pWaterWalkingModifier = apNew;
            break;
        case 46:
            pFastModifiers->pChameleonModifier = apNew;
            break;
        case 47:
            pFastModifiers->pInvisibilityModifier = apNew;
            break;
        case 41:
            pFastModifiers->pNightEyeBonusModifier = apNew;
            break;
        case 33:
            pFastModifiers->pAggressionModifier = apNew;
            break;
        case 26:
            pFastModifiers->pAcrobaticsModifier = apNew;
            break;
        case 5:
            pFastModifiers->pEnduranceModifier = apNew;
            break;
        case 7:
            pFastModifiers->pLuckModifier = apNew;
            break;
        case 0:
            pFastModifiers->pStrengthModifier = apNew;
            break;
        case 4:
            pFastModifiers->pSpeedModifier = apNew;
            break;
        case 13:
            pFastModifiers->pAthleticsModifier = apNew;
            break;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065C010 XB1.2.1 ? PC1.2 0x0065BB40 PC1.1 0x00647710 PC1.0 0x00647920 XB1.0 ?.
Modifier* ModifierList::GetModifierItem(char acKey)
{
    Modifier* pResult = 0;
    switch ((char)acKey)
    {
    case 9:
        return pMagickaModifier;
    case 10:
        return pFatigueModifier;
    case 8:
        if (pFastModifiers)
            return pFastModifiers->pHealthModifier;
        return 0;
    case 11:
        if (pFastModifiers)
            return pFastModifiers->pEncumbranceModifier;
        return 0;
    case 40:
        if (pFastModifiers)
            return pFastModifiers->pMagickaMultiplierModifier;
        return 0;
    case 48:
        if (pFastModifiers)
            return pFastModifiers->pParalysisModifier;
        return 0;
    case 36:
        if (pFastModifiers)
            return pFastModifiers->pResponsibilityModifier;
        return 0;
    case 49:
        if (pFastModifiers)
            return pFastModifiers->pSilenceModifier;
        return 0;
    case 6:
        if (pFastModifiers)
            return pFastModifiers->pPersonalityModifier;
        return 0;
    case 56:
        if (pFastModifiers)
            return pFastModifiers->pWaterWalkingModifier;
        return 0;
    case 46:
        if (pFastModifiers)
            return pFastModifiers->pChameleonModifier;
        return 0;
    case 47:
        if (pFastModifiers)
            return pFastModifiers->pInvisibilityModifier;
        return 0;
    case 41:
        if (pFastModifiers)
            return pFastModifiers->pNightEyeBonusModifier;
        return 0;
    case 33:
        if (pFastModifiers)
            return pFastModifiers->pAggressionModifier;
        return 0;
    case 26:
        if (pFastModifiers)
            return pFastModifiers->pAcrobaticsModifier;
        return 0;
    case 5:
        if (pFastModifiers)
            return pFastModifiers->pEnduranceModifier;
        return 0;
    case 7:
        if (pFastModifiers)
            return pFastModifiers->pLuckModifier;
        return 0;
    case 0:
        if (pFastModifiers)
            return pFastModifiers->pStrengthModifier;
        return 0;
    case 4:
        if (pFastModifiers)
            return pFastModifiers->pSpeedModifier;
        return 0;
    case 13:
        if (pFastModifiers)
            return pFastModifiers->pAthleticsModifier;
        return 0;
    }
    for (BSSimpleList<Modifier*>* pNode = &entries; pNode && pNode->m_item && !pResult; pNode = pNode->m_pkNext)
    {
        if (pNode->m_item->GetKey() == (char)acKey)
            pResult = pNode->m_item;
    }
    return pResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065C220 XB1.2.1 0x82409B98 PC1.2 0x0065BD50 PC1.1 0x00647330 PC1.0 0x00647540 XB1.0 ?.
bool ModifierList::WriteModifier(Modifier* apModifier)
{
    if (!apModifier)
        return false;
    UInt8 code = apModifier->GetKey();
    float fValue = apModifier->GetValue();
    pSaveLoadGame->SaveGameData(&code, 1);
    pSaveLoadGame->SaveGameData(&fValue, 4);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065BC70 XB1.2.1 ? PC1.2 0x0065B7A0 PC1.1 0x00647300 PC1.0 0x00647510 XB1.0 ?.
float ModifierList::ModifyAndClamp(float afValue, float afModifier, ModifierList::ClampStyle aeClampStyle)
{
    float fresult = afValue + afModifier;
    if (!aeClampStyle && fresult > 0.0f)
        fresult = 0.0f;
    return fresult;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065C270 XB1.2.1 0x82409BF8 PC1.2 0x0065BDA0 PC1.1 0x00647910 PC1.0 0x00647B20 XB1.0 ?.
void ModifierList::SaveGame()
{
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    BSSimpleList<Modifier*>* pmodlist = &entries;
    while (pmodlist && pmodlist->GetItem())
    {
        if (WriteModifier(pmodlist->m_item))
            icount++;
        pmodlist = pmodlist->m_pkNext;
    }
    if (WriteModifier(pMagickaModifier))
        icount++;
    if (WriteModifier(pFatigueModifier))
        icount++;
    if (pFastModifiers)
    {
        if (WriteModifier(pFastModifiers->pHealthModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pEncumbranceModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pMagickaMultiplierModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pParalysisModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pResponsibilityModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pSilenceModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pPersonalityModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pWaterWalkingModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pChameleonModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pInvisibilityModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pNightEyeBonusModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pAggressionModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pAcrobaticsModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pEnduranceModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pLuckModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pStrengthModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pSpeedModifier))
            icount++;
        if (WriteModifier(pFastModifiers->pAthleticsModifier))
            icount++;
    }
    *pcount = (UInt16)icount;
#ifdef XENON  // saves are little-endian
    NiEndian::Swap16((char*)pcount, 1);
#endif
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065CBB0 XB1.2.1 0x8240A020 PC1.2 0x0065C660 PC1.1 0x006481C0 PC1.0 0x00648450 XB1.0 ?.
void ModifierList::LoadGame()
{
    UInt16 icount;
    pSaveLoadGame->LoadGameData(&icount, 2);
    for (UInt32 i = 0; i < icount; i++)
    {
        Modifier* pmod = 0;
        if (pSaveLoadGame->GetCurrentVersion() >= 0x34)
        {
            char ckey;
            float fvalue;
            pSaveLoadGame->LoadGameData(&ckey, 1);
            pSaveLoadGame->LoadGameData(&fvalue, 4);
            pmod = new Modifier(ckey, fvalue);
        }
        if (pSaveLoadGame->GetCurrentVersion() < 0x34)
        {
            pmod = new Modifier(0, 0.0f);
            pSaveLoadGame->LoadGameData(pmod, 8);
        }
        AddModifier(pmod);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065C520 XB1.2.1 ? PC1.2 0x0065C050 PC1.1 0x00647BC0 PC1.0 0x00647DD0 XB1.0 ?.
UInt16 ModifierList::GetSaveSize()
{
    UInt16 entrySize = 0;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x34)
        entrySize = 5;
    if (pSaveLoadGame->GetCurrentVersion() < 0x34)
        entrySize = 8;
    if (!entrySize)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\Oblivion\\AI\\ModifierList.cpp", 747);
        return 0;
    }
    UInt32 count = entries.ItemsInList();
    UInt16 isize = count * entrySize + 2;
    if (pFatigueModifier)
        isize += entrySize;
    if (pMagickaModifier)
        isize += entrySize;
    if (pFastModifiers)
    {
        if (pFastModifiers->pHealthModifier)
            isize += entrySize;
        if (pFastModifiers->pEncumbranceModifier)
            isize += entrySize;
        if (pFastModifiers->pMagickaMultiplierModifier)
            isize += entrySize;
        if (pFastModifiers->pParalysisModifier)
            isize += entrySize;
        if (pFastModifiers->pResponsibilityModifier)
            isize += entrySize;
        if (pFastModifiers->pSilenceModifier)
            isize += entrySize;
        if (pFastModifiers->pPersonalityModifier)
            isize += entrySize;
        if (pFastModifiers->pWaterWalkingModifier)
            isize += entrySize;
        if (pFastModifiers->pChameleonModifier)
            isize += entrySize;
        if (pFastModifiers->pInvisibilityModifier)
            isize += entrySize;
        if (pFastModifiers->pNightEyeBonusModifier)
            isize += entrySize;
        if (pFastModifiers->pAggressionModifier)
            isize += entrySize;
        if (pFastModifiers->pAcrobaticsModifier)
            isize += entrySize;
        if (pFastModifiers->pEnduranceModifier)
            isize += entrySize;
        if (pFastModifiers->pLuckModifier)
            isize += entrySize;
        if (pFastModifiers->pStrengthModifier)
            isize += entrySize;
        if (pFastModifiers->pSpeedModifier)
            isize += entrySize;
        if (pFastModifiers->pAthleticsModifier)
            isize += entrySize;
    }
    return isize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065CC90 XB1.2.1 0x8240A420 PC1.2 0x0065C740 PC1.1 0x006482A0 PC1.0 0x00648530 XB1.0 ?.
void ModifierList::Revert()
{
    DeleteAllModifiers();
    if (pMagickaModifier)
        this->pMagickaModifier->SetValue(0.0f);
    if (pFatigueModifier)
        pFatigueModifier->SetValue(0.0f);
}

template void BSSimpleList<void*>::Remove(void* item);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065C620 XB1.2.1 0x82177C80 PC1.2 0x005E12C0 PC1.1 0x00452900 PC1.0 0x00467C30 XB1.0 ?.
template <class T>
void BSSimpleList<T>::Remove(T item)
{
    if (!item)
        return;
    if (!m_pkNext && !m_item)
        return;
    BSSimpleList<T>* node = this;
    BSSimpleList<T>* prev = this;
    for (; node; node = node->m_pkNext)
    {
        if (node->m_item == item)
        {
            if (node == this)
                RemoveHead();
            else
            {
                prev->m_pkNext = node->m_pkNext;
                delete node;
            }
            return;
        }
        prev = node;
    }
}
template void BSSimpleList<void*>::Remove(void* item);
template void BSSimpleList<ArrowProjectile*>::Remove(ArrowProjectile* item);
template void BSSimpleList<class EffectItem*>::Remove(class EffectItem* item);
// The other element types the game removes from; the Xbox.
class AStarWorldNode;
class ActiveEffect;
class Actor;
class BirthSign;
class ContainerObject;
class Crime;
class EffectSetting;
class EnchantmentItem;
class ExtraDataList;
class FriendHit;
class ItemChange;
class MagicHitEffect;
class MobileObject;
class SaveGameFile;
class Script;
class SpectatorEvent;
class SpellItem;
class TESBoundObject;
class TESClass;
class TESClimate;
class TESCombatStyle;
class TESEffectShader;
class TESEyes;
class TESFaction;
class TESFile;
class TESForm;
class TESGlobal;
class TESGrass;
class TESHair;
class TESLandTexture;
class TESLoadScreen;
class TESObjectANIO;
class TESObjectREFR;
class TESPackage;
class TESPathGridPoint;
class TESQuest;
class TESRace;
class TESRegionPointList;
class TESSound;
class TESTopic;
class TESWaterForm;
class TESWeather;
class TESWorldSpace;
struct ArrowTargetGroup;
struct CastPowerItem;
struct CombatMagicItem;
struct CombatTarget;
struct DetectionState;
struct DispositionModifier;
struct ExteriorCellReferenceData;
struct GROUP_REACTION;
struct INTERGRID_CONNECTION;
struct ObjectstoAquire;
struct RunOncePackage;
struct SCRIPT_REFERENCED_OBJECT;
struct STAND_POINT;
struct STRAIGHT_PATH;
struct SpectatorEventActor;
template void BSSimpleList<AStarWorldNode*>::Remove(AStarWorldNode* item);
template void BSSimpleList<ActiveEffect*>::Remove(ActiveEffect* item);
template void BSSimpleList<Actor*>::Remove(Actor* item);
template void BSSimpleList<BirthSign*>::Remove(BirthSign* item);
template void BSSimpleList<ContainerObject*>::Remove(ContainerObject* item);
template void BSSimpleList<Crime*>::Remove(Crime* item);
class Archive;
// FUNCTION PC1.2.1 - XB1.2.1 0x82146100 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template void BSSimpleList<Archive*>::Remove(Archive* item);
template void BSSimpleList<EffectSetting*>::Remove(EffectSetting* item);
template void BSSimpleList<EnchantmentItem*>::Remove(EnchantmentItem* item);
template void BSSimpleList<ExtraDataList*>::Remove(ExtraDataList* item);
template void BSSimpleList<FriendHit*>::Remove(FriendHit* item);
template void BSSimpleList<ItemChange*>::Remove(ItemChange* item);
#ifdef VIBLIVION_OBSE
template void BSSimpleList<const char*>::Remove(const char* item);    // OBSE's ToggleSpecialAnim
#endif
template void BSSimpleList<MagicHitEffect*>::Remove(MagicHitEffect* item);
template void BSSimpleList<MobileObject*>::Remove(MobileObject* item);
template void BSSimpleList<SaveGameFile*>::Remove(SaveGameFile* item);
template void BSSimpleList<Script*>::Remove(Script* item);
template void BSSimpleList<SpectatorEvent*>::Remove(SpectatorEvent* item);
template void BSSimpleList<SpellItem*>::Remove(SpellItem* item);
template void BSSimpleList<TESBoundObject*>::Remove(TESBoundObject* item);
template void BSSimpleList<TESClass*>::Remove(TESClass* item);
template void BSSimpleList<TESClimate*>::Remove(TESClimate* item);
template void BSSimpleList<TESCombatStyle*>::Remove(TESCombatStyle* item);
template void BSSimpleList<TESEffectShader*>::Remove(TESEffectShader* item);
template void BSSimpleList<TESEyes*>::Remove(TESEyes* item);
template void BSSimpleList<TESFaction*>::Remove(TESFaction* item);
template void BSSimpleList<TESFile*>::Remove(TESFile* item);
template void BSSimpleList<TESForm*>::Remove(TESForm* item);
template void BSSimpleList<TESGlobal*>::Remove(TESGlobal* item);
template void BSSimpleList<TESGrass*>::Remove(TESGrass* item);
template void BSSimpleList<TESHair*>::Remove(TESHair* item);
template void BSSimpleList<TESLandTexture*>::Remove(TESLandTexture* item);
template void BSSimpleList<TESLoadScreen*>::Remove(TESLoadScreen* item);
template void BSSimpleList<TESObjectANIO*>::Remove(TESObjectANIO* item);
template void BSSimpleList<TESObjectREFR*>::Remove(TESObjectREFR* item);
template void BSSimpleList<TESPackage*>::Remove(TESPackage* item);
template void BSSimpleList<TESPathGridPoint*>::Remove(TESPathGridPoint* item);
template void BSSimpleList<TESQuest*>::Remove(TESQuest* item);
template void BSSimpleList<TESRace*>::Remove(TESRace* item);
template void BSSimpleList<TESRegionPointList*>::Remove(TESRegionPointList* item);
template void BSSimpleList<TESSound*>::Remove(TESSound* item);
template void BSSimpleList<TESTopic*>::Remove(TESTopic* item);
template void BSSimpleList<TESWaterForm*>::Remove(TESWaterForm* item);
template void BSSimpleList<TESWeather*>::Remove(TESWeather* item);
template void BSSimpleList<TESWorldSpace*>::Remove(TESWorldSpace* item);
template void BSSimpleList<ArrowTargetGroup*>::Remove(ArrowTargetGroup* item);
template void BSSimpleList<CastPowerItem*>::Remove(CastPowerItem* item);
template void BSSimpleList<CombatMagicItem*>::Remove(CombatMagicItem* item);
template void BSSimpleList<CombatTarget*>::Remove(CombatTarget* item);
template void BSSimpleList<DetectionState*>::Remove(DetectionState* item);
template void BSSimpleList<DispositionModifier*>::Remove(DispositionModifier* item);
template void BSSimpleList<ExteriorCellReferenceData*>::Remove(ExteriorCellReferenceData* item);
template void BSSimpleList<GROUP_REACTION*>::Remove(GROUP_REACTION* item);
template void BSSimpleList<INTERGRID_CONNECTION*>::Remove(INTERGRID_CONNECTION* item);
template void BSSimpleList<ObjectstoAquire*>::Remove(ObjectstoAquire* item);
template void BSSimpleList<RunOncePackage*>::Remove(RunOncePackage* item);
template void BSSimpleList<SCRIPT_REFERENCED_OBJECT*>::Remove(SCRIPT_REFERENCED_OBJECT* item);
template void BSSimpleList<STAND_POINT*>::Remove(STAND_POINT* item);
template void BSSimpleList<STRAIGHT_PATH*>::Remove(STRAIGHT_PATH* item);
template void BSSimpleList<SpectatorEventActor*>::Remove(SpectatorEventActor* item);
template void BSSimpleList<unsigned int>::Remove(unsigned int item);
#if defined(XENON) || defined(__clang__)
// Xbox keeps one copy per element type; so does clang (MSVC x64 folds them in LinkFixes.cpp).
class AttributeSkillCounts;
template void BSSimpleList<AttributeSkillCounts*>::Remove(AttributeSkillCounts* item);
#include "Oblivion/Interface/Menus/HUDSubtitleMenu.h"
template void BSSimpleList<HUDSubtitleMenu::NoticeData*>::Remove(HUDSubtitleMenu::NoticeData* item);
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065CA60 XB1.2.1 0x82409728 PC1.2 0x0065C510 PC1.1 0x00648080 PC1.0 0x006482A0 XB1.0 ?.
void ModifierList::AdjustModifier(char acKey, float afValue, ModifierList::ClampStyle aeClampStyle)
{
    ModifierList* mods = (ModifierList*)this;
    Modifier* pModifier = mods->GetModifierItem(acKey);
    if (!pModifier)
    {
        if (afValue != 0.0f)
        {
            BS_ASSERT_LINE((SInt16)(afValue * 100.0f) <= 0xFFFF, "C:\\Projects\\tes4\\Oblivion\\AI\\ModifierList.cpp", 425);
            mods->AddModifier(new Modifier(acKey, afValue));
        }
        return;
    }
    afValue = pModifier->GetValue() + afValue;
    if (!aeClampStyle && afValue > 0.0f)
        afValue = 0.0f;
    BS_ASSERT_LINE((SInt16)(afValue * 100.0f) <= 0xFFFF, "C:\\Projects\\tes4\\Oblivion\\AI\\ModifierList.cpp", 441);
    pModifier->SetValue(afValue);
    if (afValue == 0.0f)
        mods->DeleteModifier(pModifier);
}

// FUNCTION PC1.2.1 0x0065BCE0 XB1.2.1 0x8240A478 PC1.2 0x0065B810 PC1.1 0x006473C0 PC1.0 0x006475D0 XB1.0 ?.
FastModifierCollection::~FastModifierCollection()
{
    if (pHealthModifier)
        operator delete(pHealthModifier);
    if (pEncumbranceModifier)
        operator delete(pEncumbranceModifier);
    if (pMagickaMultiplierModifier)
        operator delete(pMagickaMultiplierModifier);
    if (pParalysisModifier)
        operator delete(pParalysisModifier);
    if (pResponsibilityModifier)
        operator delete(pResponsibilityModifier);
    if (pSilenceModifier)
        operator delete(pSilenceModifier);
    if (pPersonalityModifier)
        operator delete(pPersonalityModifier);
    if (pWaterWalkingModifier)
        operator delete(pWaterWalkingModifier);
    if (pChameleonModifier)
        operator delete(pChameleonModifier);
    if (pInvisibilityModifier)
        operator delete(pInvisibilityModifier);
    if (pNightEyeBonusModifier)
        operator delete(pNightEyeBonusModifier);
    if (pAggressionModifier)
        operator delete(pAggressionModifier);
    if (pAcrobaticsModifier)
        operator delete(pAcrobaticsModifier);
    if (pEnduranceModifier)
        operator delete(pEnduranceModifier);
    if (pLuckModifier)
        operator delete(pLuckModifier);
    if (pStrengthModifier)
        operator delete(pStrengthModifier);
    if (pSpeedModifier)
        operator delete(pSpeedModifier);
    if (pAthleticsModifier)
        operator delete(pAthleticsModifier);
}
