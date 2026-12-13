// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/HUDInfoMenu.cpp).
#include "BSShared/BSFurnitureMarker.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/BSString.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectREFR.h"
#include "Types.h"

extern void (Error)(const char* format, ...);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A46B0 XB1.2.1 ? PC1.2 F0x005B3B40 PC1.1 0x00596D60 PC1.0 F0x005B2060 XB1.0 ?.
bool HUDInfoMenu::IsWellFormedMenu()
{
    if (!pName || !pValue || !pWeight || !pDamage || !pArmor || !pQuality || !pHealth || !pUses || !pDest || !pLock)
        return false;
    return true;
}

// FUNCTION PC1.2.1 0x005A4810 XB1.2.1 0x82311018 PC1.2 0x005A4680 PC1.1 0x00596D20 PC1.0 0x00596F20 XB1.0 ?.
// FUNCTION PC1.2.1 0x005A4660 XB1.2.1 ? PC1.2 0x005A4510 PC1.1 0x00596CC0 PC1.0 0x00596EC0 XB1.0 ?.
HUDInfoMenu::HUDInfoMenu()
{
    pInstance = this;
    pName = 0;
    pValue = 0;
    pWeight = 0;
    pDamage = 0;
    pArmor = 0;
    pQuality = 0;
    pHealth = 0;
    pUses = 0;
    pDest = 0;
    pLock = 0;
    pActionHint = 0;
    pLastObject = 0;
    iUpdateCounter = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A4840 XB1.2.1 0x8230F9E0 PC1.2 0x005A46B0 PC1.1 0x00596EB0 PC1.0 0x00597070 XB1.0 ?.
Tile* HUDInfoMenu::Create()
{
    if (pInstance)
    {
        Tile* oldTile = pInstance->pMenu;
        if (oldTile)
            delete oldTile;
    }
    InterfaceManager* mgr = InterfaceManager::Instance(false, true);
    float depth = Tile::GetMaximumDepth();
    Tile* tile = mgr->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Main\\hud_info_menu.xml");
    Menu* base = tile->GetMenu();
    if (base)
    {
        if (base->GetClass() == 0x3ED)
        {
            base->SetMenuTile(dynamic_cast<TileMenu*>(tile));
            HUDInfoMenu* menu = dynamic_cast<HUDInfoMenu*>(base);
            if (!menu->IsWellFormedMenu())
                Error("HUD-Info Menu Creation Failed... Are your menu and art resources up to date?");
            if (tile->GetFloat(Tile::eStackingType) == 6006.0f || tile->GetFloat(Tile::eStackingType) == 102.0f)
                tile->Set(Tile::eDepth, depth);
            mgr->SetPickDistance((SInt32)tile->GetFloat(Tile::eUser1));
#if defined(XENON) || defined(VIBLIVION_SDL)
            UpdateActivateButton(tile);
#endif
            base->PrepForVisibility(0);
            return tile;
        }
        if (base->GetMenuTile())
            delete base;
    }
    return 0;
}

HUDInfoMenu* HUDInfoMenu::pInstance;

#if defined(XENON) || defined(VIBLIVION_SDL)
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82310F98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void HUDInfoMenu::UpdateActivateButton(Tile* apTile)
{
    if (!apTile)
    {
        if (!pInstance || !pInstance->GetMenuTile())
            return;
        apTile = pInstance->GetMenuTile();
    }
#ifdef XENON
    apTile->Set(0xFB3, Controls::cPadControlMap[5][0] - 6);
#else  // activate's joystick binding
    apTile->Set(0xFB3, appMain->GetControls()->GetActionPadButton(UACTN_ACTIVATE) - 6);
#endif
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A4700 XB1.2.1 0x8230FC20 PC1.2 0x005A4560 PC1.1 0x00596DB0 PC1.0 0x00596F60 XB1.0 ?.
void HUDInfoMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 1)
        pName = apTile;
    else if (aiID == 2)
        pValue = apTile;
    else if (aiID == 3)
        pWeight = apTile;
    else if (aiID == 4)
        pDamage = apTile;
    else if (aiID == 5)
        pArmor = apTile;
    else if (aiID == 6)
        pQuality = apTile;
    else if (aiID == 7)
        pHealth = apTile;
    else if (aiID == 8)
        pUses = apTile;
    else if (aiID == 9)
        pDest = apTile;
    else if (aiID == 10)
        pLock = apTile;
    else if (aiID == 11)
        pActionHint = apTile;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A5540 XB1.2.1 0x8230FCD0 PC1.2 0x005A53B0 PC1.1 0x00597B50 PC1.0 0x00597D10 XB1.0 ?.
void HUDInfoMenu::DoIdle()
{
    if (++iUpdateCounter > 60)
    {
        this->iUpdateCounter = 0;
        if (pLastObject)
            SetInfoForRef(pLastObject, this->pMenu->GetFloat(Tile::eUser4) == 2.0f, 1);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A47B0 XB1.2.1 ? PC1.2 0x005A4620 PC1.1 0x00596E60 PC1.0 0x00597020 XB1.0 ?.
SInt32 HUDInfoMenu::GetTopOfInfo()
{
    Tile* tile;
    if (pInstance && (tile = pInstance->pActionHint) != 0)
        return (SInt32)tile->GetRealY();
    return (SInt32)InterfaceManager::Instance(false, true)->GetScreenHeight();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A47E0 XB1.2.1 ? PC1.2 0x005A4650 PC1.1 0x00596E90 PC1.0 0x00597050 XB1.0 ?.
bool HUDInfoMenu::ClearLastObjectIfItIs(TESObjectREFR* apObject)
{
    if (pInstance && pInstance->pLastObject == apObject)
    {
        pInstance->pLastObject = 0;
        return true;
    }
    return false;
}

extern SettingT<GameSettingCollection> sTo;
// GLOBAL PC1.2.1 0x00B03E1C XB1.2.1 ? PC1.2 0x00B03E1C PC1.1 0x00AC5A2C PC1.0 0x00AB0434 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection>* pLockLevelNames[6];

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void HUDInfoMenu::ParseBSString(BSStringT<char>& str)
{
    char* pData = str.m_data;
    if (pData && str.Length())
    {
        char* pLast = pData + str.GetLength() - 1;
        if (*pLast == ' ')
            *pLast = 0;
    }
}

// Shows the crosshair info of a reference: its name (with the commanding actor or the count) or the door
// destination, the lock level, and the value, weight, damage, armor, quality, health and uses columns of its base
// item; fades out for references without info. Returns false when the info cannot be shown.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A4980 XB1.2.1 0x8230FD58 PC1.2 0x005A47F0 PC1.1 0x00596FF0 PC1.0 0x005971B0 XB1.0 ?.
bool HUDInfoMenu::SetInfoForRef(TESObjectREFR* apObject, bool abTelekinesis, bool abSameOkay)
{
    if (!pInstance)
        return false;
    BSStringT<char> pname;
    if (apObject)
    {
        const char* pFullName = apObject->GetFullName();
        pname.Set(pFullName, 0);
        if (pname.m_data && pname.Length())
        {
            char* pLast = pname.m_data + pname.Length() - 1;
            if (*pLast == ' ')
                *pLast = 0;
        }
    }
    if (pPlayer && !pPlayer->GetControlsDisabled())
    {
        if (apObject == pPlayer)
            apObject = 0;
        Tile* ptile = pInstance->pMenu;
        if (ptile)
        {
            HUDInfoMenu* pmenu = pInstance;
            if (!abSameOkay && apObject == pmenu->pLastObject && (pmenu->xFadeState == Menu::FADING_IN || pmenu->xFadeState == Menu::FADE_SHOWN))
                return true;
            if (!apObject)
                pmenu->pLastObject = 0;
            if (!abSameOkay && (pmenu->xFadeState != Menu::FADE_HIDDEN || !apObject))
            {
                if (pmenu->xFadeState == Menu::FADING_IN || pmenu->xFadeState == Menu::FADE_SHOWN)
                    pmenu->StartFadeOut();
                if (!apObject)
                    return true;
                return false;
            }
            Interface::enumTargetType etarget = (Interface::enumTargetType)apObject->GetTargetType();
            if ((apObject && etarget == 5) || etarget == 3)
            {
                UInt32 iunusedMarker = 0;
                FurnitureMark marker;
                if (!apObject->GetClosestFreeMarker(pPlayer->GetLocationOnReference(), 1, 1, marker, iunusedMarker))
                    return false;
            }
            if (!abSameOkay)
                pmenu->pLastObject = apObject;
            if (apObject->IsHorse())
            {
                Character*prider = ((Actor*)apObject)->GetRider();
                if (prider && prider != pPlayer && !prider->IsDead(false))
                {
                    BaseProcess* pProcess = prider->GetCurrentAIProcess();
                    if (pProcess && pProcess->GetSitSleepState() == SIT_SLEEP_IS_SITTING)
                        apObject = prider;
                }
            }
            if (apObject->GetDestroyed())
            {
                pmenu->StartFadeOut();
                return true;
            }
            SInt32 itype = apObject->GetObjectReference()->GetFormType();
            switch (itype)
            {
            case 0x12:
            case 0x17:
            case 0x18:
            case 0x23:
            case 0x24:
                if (abTelekinesis)
                {
                    pmenu->StartFadeOut();
                    return true;
                }
                break;
            case 0x1A:
            {
                if (!((TESObjectLIGH*)apObject->GetObjectReference())->GetCanCarry())
                {
                    pmenu->StartFadeOut();
                    return true;
                }
                break;
            }
            case 0x1C:
            case 0x1E:
                pmenu->StartFadeOut();
                return true;
            }
            {
                BSStringT<char> str;
                REFR_LOCK* pExtraLock = apObject->GetLock();
                if (pmenu && pname.Length())
                {
                    if (!(abTelekinesis))
                        pmenu->pMenu->Set(Tile::eUser4, 1.0f);
                    else
                        pmenu->pMenu->Set(Tile::eUser4, 2.0f);
                    DoorTeleportData* ptele = apObject->GetTeleport();
                    if (ptele)
                    {
                        str.SPrintF("%s %s", pname.m_data, sTo.uValue.str);
                        pmenu->GetTileByID(1)->Set(Tile::eString, str.m_data);
                        pmenu->GetTileByID(1)->Set(Tile::eVisible, 2.0f);
                        ptele->GetTeleportCellMapName(str);
                        pmenu->GetTileByID(9)->Set(Tile::eString, str.m_data);
                        pmenu->GetTileByID(9)->Set(Tile::eVisible, 2.0f);
                    }
                    else
                    {
                        if (apObject->GetExtra()->GetCount() == 1)
                        {
                            if (apObject->IsActor())
                            {
                                Actor* pactor = dynamic_cast<Actor*>(apObject);
                                BaseProcess* pProcess;
                                if (pactor && (pProcess = pactor->GetCurrentAIProcess()) != 0 && pProcess->GetCommandingActor())
                                {
                                    Actor* pcomand = pactor->GetCurrentAIProcess()->GetCommandingActor();
                                    BSStringT<char> kOwned;
                                    kOwned.SPrintF("%s's %s", pcomand->GetFullName(), pname.m_data);
                                    pmenu->GetTileByID(1)->Set(Tile::eString, kOwned.m_data);
                                }
                                else
                                    pmenu->GetTileByID(1)->Set(Tile::eString, pname.m_data);
                            }
                            else
                                pmenu->GetTileByID(1)->Set(Tile::eString, pname.m_data);
                        }
                        else
                        {
                            BSStringT<char> nameAndCount;
                            nameAndCount.SPrintF("%s (%d)", pname.String(), (SInt32)apObject->GetExtra()->GetCount());
                            pmenu->GetTileByID(1)->Set(Tile::eString, nameAndCount.m_data);
                        }
                        pmenu->GetTileByID(1)->Set(Tile::eVisible, 2.0f);
                        pmenu->GetTileByID(9)->Set(Tile::eString, " ");
                        pmenu->GetTileByID(9)->Set(Tile::eVisible, 1.0f);
                    }
                }
                else
                {
                    pmenu->GetTileByID(1)->Set(Tile::eString, " ");
                    pmenu->GetTileByID(1)->Set(Tile::eVisible, 1.0f);
                    pmenu->GetTileByID(9)->Set(Tile::eString, " ");
                    pmenu->GetTileByID(9)->Set(Tile::eVisible, 1.0f);
                }
                Tile* pLockTile = pmenu->GetTileByID(10);
                if (pLockTile)
                {
                    TESObjectDOOR* pdoor = dynamic_cast<TESObjectDOOR*>(apObject->GetObjectReference());
                    if (pExtraLock && pExtraLock->IsLocked() && !apObject->IsAnOwner(pPlayer, true)
                        && (!pdoor || !TESObjectDOOR::CanActorIgnoreLock(apObject, pPlayer, false, true)))
                    {
                        Setting* pLevel = pLockLevelNames[REFR_LOCK::NumericValueToEnum(apObject->GetLockLevel())];
                        str.SPrintF("%s", pLevel ? pLevel->uValue.str : 0);
                        pLockTile->Set(Tile::eString, str.m_data);
                        SInt32 iLevel = !apObject->GetLockLevel() ? -1 : apObject->GetLockLevel();
                        pLockTile->Set(Tile::eUser1, (float)iLevel);
                        pLockTile->Set(Tile::eVisible, 2.0f);
                    }
                    else
                        pLockTile->Set(Tile::eVisible, 1.0f);
                }
                ItemChange tempItem(apObject->GetObjectReference(), 0);
                if (!tempItem.pExtraObjectList)
                    tempItem.pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                tempItem.pExtraObjectList->AddHead(apObject->GetExtra());

                {
                    Tile* ppart = pmenu->GetTileByID(2);
                    str.Set(tempItem.GetValueforMenu(1, 1, 0, 0, 0), 0);
                    ppart->Set(Tile::eString, str.m_data);
                    ppart->Set(Tile::eUser1, tempItem.GetValueforMenuCol1(0, pPlayer, 0));
                }
                {
                    Tile* ppart = pmenu->GetTileByID(4);
                    float fValue = itype == 0x21 ? tempItem.GetValueforMenuCol3(0, pPlayer, 0) : -1.0f;
                    SInt32 val = (SInt32)fValue;
                    str.SPrintF("%i", val);
                    ppart->Set(Tile::eString, str.m_data);
                    ppart->Set(Tile::eUser1, (float)val);
                }
                {
                    Tile* ppart = pmenu->GetTileByID(5);
                    float fValue = itype == 0x14 ? tempItem.GetValueforMenuCol3(0, pPlayer, 0) : -1.0f;
                    SInt32 val = (SInt32)fValue;
                    if (val < 1000)
                        str.SPrintF("%i", val);
                    else if (val < 1000000)
                        str.SPrintF("%ik", val / 1000);
                    else if (val < 1000000000)
                        str.SPrintF("%iM", val / 1000000);
                    ppart->Set(Tile::eString, str.m_data);
                    ppart->Set(Tile::eUser1, (float)val);
                }
                {
                    Tile* ppart = pmenu->GetTileByID(3);
                    SInt32 weight = (SInt32)tempItem.GetValueforMenuCol2(0, 0, 0);
                    if (apObject->GetObjectReference()->GetFormType() == CONT_ID)
                        weight = -1;
                    if (apObject->GetObjectReference()->GetQuestObject())
                        weight = -1;
                    ppart->Set(Tile::eString, tempItem.GetValueforMenu(2, 1, 0, pPlayer, 0));
                    ppart->Set(Tile::eUser1, (float)weight);
                }
                {
                    double dHealth = apObject->GetHealth();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    float ihealth = (float)(SInt32)(dHealth / (UInt32)TESHealthForm::GetFormHealth(apObject->GetObjectReference()) * 100.0f);
#else
                    float ihealth = (float)(SInt32)(dHealth / (UInt32)TESHealthForm::GetFormHealth(apObject->GetObjectReference()) * 100.0);
#endif
                    if (apObject->GetHealth() < 0.0f || apObject->IsActor())
                        ihealth = -1.0f;
                    Tile* ppart = pmenu->GetTileByID(7);
                    if (ihealth >= 0.0f)
                    {
                        SInt32 iNumber = (SInt32)ihealth;
                        if (iNumber < 1000)
                            str.SPrintF("%i", iNumber);
                        else if (iNumber < 1000000)
                            str.SPrintF("%ik", iNumber / 1000);
                        else if (iNumber < 1000000000)
                            str.SPrintF("%iM", iNumber / 1000000);
                        ppart->Set(Tile::eString, str.m_data);
                    }
                    else
                        ppart->Set(Tile::eString, " ");
                    ppart->Set(Tile::eUser1, ihealth);
                }
                {
                    Tile* ppart = pmenu->GetTileByID(6);
                    float fValue = itype == 0x13 ? tempItem.GetValueforMenuCol3(0, pPlayer, 0) : -1.0f;
                    SInt32 iNumber = (SInt32)fValue;
                    if (iNumber < 1000)
                        str.SPrintF("%i", iNumber);
                    else if (iNumber < 1000000)
                        str.SPrintF("%ik", iNumber / 1000);
                    else if (iNumber < 1000000000)
                        str.SPrintF("%iM", iNumber / 1000000);
                    ppart->Set(Tile::eString, str.m_data);
                    ppart->Set(Tile::eUser1, (float)apObject->GetQuality());
                }
                {
                    Tile* ppart = pmenu->GetTileByID(8);
                    SInt32 iNumber = (SInt8)apObject->GetUses();
                    if (iNumber < 1000)
                        str.SPrintF("%i", iNumber);
                    else if (iNumber < 1000000)
                        str.SPrintF("%ik", iNumber / 1000);
                    else if (iNumber < 1000000000)
                        str.SPrintF("%iM", iNumber / 1000000);
                    ppart->Set(Tile::eString, str.m_data);
                    ppart->Set(Tile::eUser1, (float)(SInt8)apObject->GetUses());
                }
                ptile->Set(Tile::eVisible, 2.0f);
                ptile->UpdateChildren(false);
                if (!abSameOkay)
                    pmenu->StartFadeIn();
                return true;
            }
        }
    }
    return false;
}

