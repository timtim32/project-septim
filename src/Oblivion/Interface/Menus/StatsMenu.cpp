// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/StatsMenu.cpp).
#include <intrin.h>
#include <mbstring.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESSkill.h"
#include "Types.h"
extern SettingT<GameSettingCollection> iPlayerCustomClass;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D9BE0 XB1.2.1 0x8235EF18 PC1.2 0x005D99D0 PC1.1 0x005CA430 PC1.0 0x005CA5A0 XB1.0 ?.
void StatsMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 10)
        pPage1 = apTile;
    else if (aiID == 20)
        pPage2 = apTile;
    else if (aiID == 30)
        pPage3 = apTile;
    else if (aiID == 40)
        pPage4 = apTile;
    else if (aiID == 50)
        pPage5 = apTile;
    else if (aiID == 31)
        pPage3Pane = apTile;
    else if (aiID == 32)
        pPage3ScrollBar = apTile;
    else if (aiID == 41)
        pPage4Pane = apTile;
    else if (aiID == 42)
        pPage4ScrollBar = apTile;
    else if (aiID == 51)
        pPage5Pane = apTile;
    else if (aiID == 52)
        pPage5ScrollBar = apTile;
    else if (aiID == 60)
        pFocusBox = apTile;
    else if (aiID == 61)
        pPopup = apTile;
}

// Drags the scroll bar thumb with the cursor.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005D9DA0 XB1.2.1 0x8235EFE8 PC1.2 0x005D9B90 PC1.1 0x005CA500 PC1.0 0x005CA670 XB1.0 ?.
void StatsMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID != 0x21 && aiID != 0x2B && aiID != 0x35)
        return;
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    Tile* psb = aiID == 0x21 ? pPage3ScrollBar : (aiID == 0x2B ? pPage4ScrollBar : pPage5ScrollBar);
    float imax = psb->GetFloat(Tile::eUser2);
    float imin = psb->GetFloat(Tile::eUser1);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    double fnew = SCROLL_MIN(SCROLL_MAX(SCROLL_POS(pim, psb), 0.0), 1.0);
    psb->Set(Tile::eUser5, -1000000000.0f);
    psb->Set(Tile::eUser5, (float)(SInt32)(float)((imax - imin) * fnew + imin + 0.5));
#else
    float fnew = SCROLL_MIN(SCROLL_MAX(SCROLL_POS(pim, psb), 0.0f), 1.0f);
    psb->Set(Tile::eUser5, -1000000000.0f);
    psb->Set(Tile::eUser5, (float)(SInt32)(float)((imax - imin) * fnew + imin + 0.5f));
#endif
    psb->Set(Tile::eUser5, 0.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005DCD70 XB1.2.1 0x8235F3A0 PC1.2 0x005DCB60 PC1.1 0x005CD7F0 PC1.0 0x005CD970 XB1.0 ?.
void StatsMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID >= 1 && aiID <= 5)
    {
        if (apTarget || (pSaveLoadGame->GetLoading() && (apTarget = pPage1) != 0))
        {
            Tile* menuTile = apTarget->GetMenuTile();
            menuTile->Set(Tile::eUser0, (float)aiID);
        }
        InterfaceManager::Instance(false, true)->cStatsPageNumber = (UInt8)aiID;
        pFocusBox->Set(Tile::eVisible, 1.0f);
        if (pSaveLoadGame->GetLoading())
            return;
        if (aiID == 1)
            UpdatePlayerName();
        else if (aiID == 2 || aiID == 3)
            UpdateActorValue(ActorValue::VALUE_NONE);
        else if (aiID == 4)
            UpdateFactions();
        else if (aiID == 5)
            UpdateMisc();
    }
    else if (aiID == 8 || aiID == 9)
    {
        SInt32 ipage = (SInt32)this->pMenu->GetFloat(Tile::eUser0);
        if (aiID == 8)
            ipage--;
        else
            ipage++;
        if (ipage < 1)
            ipage = 5;
        else if (ipage > 5)
            ipage = 1;
        this->pMenu->Set(Tile::eUser0, (float)ipage);
        if (ipage == 1)
            UpdatePlayerName();
        else if (ipage == 2 || aiID == 3)
            UpdateActorValue(ActorValue::VALUE_NONE);
        else if (ipage == 4)
            UpdateFactions();
        else if (ipage == 5)
            UpdateMisc();
    }
}

#if defined(XENON) || defined(VIBLIVION_SDL)
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82362E50 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void StatsMenu::HidePopup()
{
    Tile* ptile = Tile::GetMenuByClass(Interface::eStatsMenu);
    if (!ptile)
        return;
    StatsMenu* pmenu = (StatsMenu*)ptile->GetMenu();
    if (!pmenu)
        return;
    Tile* pPopup = pmenu->pPopup;
    pPopup->AddFadeControl(Tile::eUser0, pPopup->GetFloat(Tile::eUser0), 0.0f, pPopup->GetFloat(Tile::eUser1));
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D9FE0 XB1.2.1 0x823606D0 PC1.2 0x005D9DD0 PC1.1 0x005CA730 PC1.0 0x005CA8A0 XB1.0 ?.
void StatsMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0x22 || aiID == 0x18 || aiID == 0xE)
    {
        pFocusBox->Set(Tile::eVisible, 1.0f);
        pPopup->AddFadeControl(Tile::eUser0, pPopup->GetFloat(Tile::eUser0), 0.0f, pPopup->GetFloat(Tile::eUser1));
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005DA050 XB1.2.1 0x823607C0 PC1.2 0x005D9E40 PC1.1 0x005CA790 PC1.0 0x005CA900 XB1.0 ?.
void StatsMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    Tile* ptargetscroll;
    if (pPage3->GetFloat(Tile::eVisible) != 1.0f)
        ptargetscroll = pPage3ScrollBar;
    else if (pPage4->GetFloat(Tile::eVisible) != 1.0f)
        ptargetscroll = pPage4ScrollBar;
    else if (pPage5->GetFloat(Tile::eVisible) != 1.0f)
        ptargetscroll = pPage5ScrollBar;
    else
        return;
    if (ptargetscroll)
    {
        SInt32 iold_y = (SInt32)ptargetscroll->GetFloat(Tile::eUser7);
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        SInt32 scroll = (SInt32)pim->GetMouseWheel() / 120;
        ptargetscroll->Set(Tile::eUser5, (float)-scroll);
        ptargetscroll->Set(Tile::eUser5, 0.0f);
        if ((float)iold_y != ptargetscroll->GetFloat(Tile::eUser7))
        {
            DoLeave(aiID, (Tile*)apTarget);
            InterfaceManager::Instance(false, true)->ClearOverTileTarget(false);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DA180 XB1.2.1 0x82360A50 PC1.2 0x005D9F70 PC1.1 0x005CA8C0 PC1.0 0x005CAA30 XB1.0 ?.
void StatsMenu::DoIdle()
{
    if (Interface::IsTopMenuID(Interface::eStatsMenu) && QuickKeysMenu::bMenuVisible)
        QuickKeysMenu::HideSelectionMenu();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005DC520 XB1.2.1 0x82360A98 PC1.2 0x005DC310 PC1.1 0x005CCA40 PC1.0 0x005CCBC0 XB1.0 ?.
bool StatsMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    if (Interface::IsTopMenuID(Interface::eStatsMenu))
    {
        BSStringT<char> str;
        str.SPrintF("Button: %i   - %0.2f", aiButton, afValue);
        GetMenuTile()->Set(Tile::eUser15, str.m_data);
        if (aiButton == Interface::eButtonLT)
        {
            if (afValue >= 1.0)
            {
                HUDMainMenu::ClickCompass();
                return true;
            }
        }
        else if (aiButton == Interface::eButtonRT && afValue >= 1.0)
        {
            HUDMainMenu::ClickWeapon();
            return true;
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DCEF0 XB1.2.1 0x822D5BC8 PC1.2 0x005DCCE0 PC1.1 0x005CE4C0 PC1.0 0x005CE640 XB1.0 ?.
void StatsMenu::UpdateAll()
{
    UpdatePlayerName();
    UpdateActorValue(ActorValue::VALUE_NONE);
    UpdateFactions();
    UpdateMisc();
    UpdateLevelProgression();
}

// GLOBAL PC1.2.1 0x00B383D8 XB1.2.1 ? PC1.2 0x00B383D8 PC1.1 0x00AF7B50 PC1.0 0x00ADE930 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sClassSpecialization;
// GLOBAL PC1.2.1 0x00B383E0 XB1.2.1 ? PC1.2 0x00B383E0 PC1.1 0x00AF7F38 PC1.0 0x00ADEA98 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sLevelPopUpText;
// GLOBAL PC1.2.1 0x00B383C8 XB1.2.1 ? PC1.2 0x00B383C8 PC1.1 0x00AF879C PC1.0 0x00ADF850 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sGoverningAttribute;
// GLOBAL PC1.2.1 0x00B383D0 XB1.2.1 ? PC1.2 0x00B383D0 PC1.1 0x00AF860C PC1.0 0x00ADE7D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSkillLevel;
// Form ID of the custom class.

// FUNCTION PC1.2.1 0x005D9AD0 XB1.2.1 ? PC1.2 0x005D98C0 PC1.1 0x005CA2D0 PC1.0 0x005CA440 XB1.0 ?.
StatsMenu::StatsMenu()
{
    pPage1 = 0;
    pPage2 = 0;
    pPage3 = 0;
    pPage4 = 0;
    pPage5 = 0;
    pPage3Pane = 0;
    pPage3ScrollBar = 0;
    pPage4Pane = 0;
    pPage4ScrollBar = 0;
    pPage5Pane = 0;
    pPage5ScrollBar = 0;
    pFocusBox = 0;
    pPopup = 0;
    fScrollOffset = 0.0f;
    for (int i = 0; i < 21; i++)
        pAllSkills[i] = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005DBBD0 XB1.2.1 0x8235F610 PC1.2 0x005DB9C0 PC1.1 0x005CC220 PC1.0 0x005CC390 XB1.0 ?.
void StatsMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (aiID != 0x22 && aiID != 0x18 && aiID != 0xE)
        return;
#ifndef XENON
#ifdef VIBLIVION_SDL
    if (!PAD_UI())   // DoGamepadEvent played it
#endif
    InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pFocusBox->Set(Tile::eDepth, (float)(apTarget->GetRealDepth() - 0.5f));
    pFocusBox->Set(Tile::eWidth, (float)(apTarget->GetFloat(Tile::eWidth) - 8.0f));
    pFocusBox->Set(Tile::eHeight, (float)(apTarget->GetFloat(Tile::eHeight) - 8.0f));
#else
    pFocusBox->Set(Tile::eDepth, (float)(apTarget->GetRealDepth() - 0.5));
    pFocusBox->Set(Tile::eWidth, (float)(apTarget->GetFloat(Tile::eWidth) - 8.0));
    pFocusBox->Set(Tile::eHeight, (float)(apTarget->GetFloat(Tile::eHeight) - 8.0));
#endif
    pFocusBox->Set(Tile::eX, apTarget->GetRealX());
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pFocusBox->Set(Tile::eY, (float)(apTarget->GetRealY() + 2.0f));
#else
    pFocusBox->Set(Tile::eY, (float)(apTarget->GetRealY() + 2.0));
#endif
    Tile* pBox = pFocusBox;
    pBox->Set(Tile::eVisible, 2.0f);
    if (aiID == 0x18)
    {
        SInt32 attribute = (SInt32)apTarget->GetFloat(Tile::eUser0);
        pPopup->Set(Tile::eUser4, 2.0f);
        pPopup->Set(Tile::eUser2, ActorValue::GetActorValueIcon((ActorValue::Index)attribute));
        pPopup->Set(Tile::eUser3, ActorValue::GetActorValueDesc((ActorValue::Index)attribute));
    }
    else if (aiID == 0xE)
    {
        SInt32 ival = (SInt32)apTarget->GetFloat(Tile::eUser0);
        if (ival >= 4)
        {
            UInt32 actorValue = ival + 4;
            BSStringT<char> temp(ActorValue::GetActorValueDesc((ActorValue::Index)actorValue));
            if (temp.Length())
            {
                Tile* pPop = pPopup;
                pPop->Set(Tile::eUser4, 1.0f);
                pPopup->Set(Tile::eUser2, ActorValue::GetActorValueIcon((ActorValue::Index)actorValue));
                pPopup->Set(Tile::eUser3, temp.m_data);
                pPopup->AddFadeControl(Tile::eUser0, pPopup->GetFloat(Tile::eUser0), 1.0f, pPopup->GetFloat(Tile::eUser1));
            }
            return;
        }
        if (ival == 0)
        {
            BSStringT<char> temp(pPlayer->GetRace()->GetDescription(0, DESC_ID));
            if (temp.GetLength())
            {
                Tile* pPop = pPopup;
                pPop->Set(Tile::eUser4, 1.0f);
                pPopup->Set(Tile::eUser3, temp.m_data);
                pPopup->AddFadeControl(Tile::eUser0, pPopup->GetFloat(Tile::eUser0), 1.0f, pPopup->GetFloat(Tile::eUser1));
            }
        }
        else if (ival == 1)
        {
            if (!pPlayer->GetBirthSign())
                return;
            BSStringT<char> temp(((BirthSign*)pPlayer->GetBirthSign())->GetDescription(0, DESC_ID));
            if (temp.GetLength())
            {
                Tile* pPop = pPopup;
                pPop->Set(Tile::eUser4, 2.0f);
                const char* texture = ((BirthSign*)pPlayer->GetBirthSign())->GetTextureName();
                const char* prefix = "Menus\\BirthSign\\Birthsign_";
                UInt32 length = strlen(prefix);
                if (!memcmp(texture, prefix, length))
                {
                    char ptmp2[32];
                    strcpy(ptmp2, texture + length);
                    for (char* ptmp3 = ptmp2; *ptmp3; ptmp3++)
                    {
                        if (*ptmp3 == ' ')
                            *ptmp3 = '_';
                    }
                    BSStringT<char> xstr;
                    xstr.SPrintF("Menus\\Stats\\small_birthsign\\small_%s", ptmp2);
                    pPopup->Set(Tile::eUser2, xstr.m_data);
                }
                pPopup->Set(Tile::eUser3, temp.m_data);
                pPopup->AddFadeControl(Tile::eUser0, pPopup->GetFloat(Tile::eUser0), 1.0f, pPopup->GetFloat(Tile::eUser1));
            }
        }
        else if (ival == 2)
        {
            if (!pPlayer->GetClass())
                return;
            if (*pPlayer->GetFullName() == '-')
                return;
            BSStringT<char> temp(pPlayer->GetClass()->GetDescription(0, DESC_ID));
            if (temp.GetLength())
            {
                Tile* pPop = pPopup;
                pPop->Set(Tile::eUser4, 2.0f);
                BSStringT<char> xstr;
                TESClass* pClassToUse = pPlayer->GetClass();
                TESClass* pcustom = pDataHandler->GetClass(iPlayerCustomClass.uValue.u);
                if (pClassToUse == pcustom)
                    pClassToUse = (TESClass*)pPlayer->GetClassBasedOn();
                if (pClassToUse && pClassToUse->IsPlayable())
                {
                    const char* texture = pClassToUse->GetTextureName();
                    const char* prefix = "Menus\\Level_up\\class_creation\\class_creation_";
                    UInt32 length = strlen(prefix);
                    if (!memcmp(texture, prefix, length))
                    {
                        char ptmp2[32];
                        strcpy(ptmp2, texture + length);
                        xstr.SPrintF("Menus\\Stats\\small_class\\small_%s", ptmp2);
                        pPopup->Set(Tile::eUser2, xstr.m_data);
                    }
                }
                else
                    pPopup->Set(Tile::eUser2, "Menus\\Stats\\small_class\\small_thief.dds");
                xstr.SPrintF("%s\n\n%s%s", temp.m_data, sClassSpecialization.String(),
                             GSSpecializationNames::GetSpecializationName(pPlayer->GetClass()->GetSpecialization()));
                pPopup->Set(Tile::eUser3, xstr.m_data);
                pPopup->AddFadeControl(Tile::eUser0, pPopup->GetFloat(Tile::eUser0), 1.0f, pPopup->GetFloat(Tile::eUser1));
            }
        }
        else if (ival == 3)
        {
            BSStringT<char> temp(sLevelPopUpText.String());
            if (temp.GetLength())
            {
                Tile* pPop = pPopup;
                pPop->Set(Tile::eUser4, 1.0f);
                pPopup->Set(Tile::eUser3, temp.m_data);
                pPopup->AddFadeControl(Tile::eUser0, pPopup->GetFloat(Tile::eUser0), 1.0f, pPopup->GetFloat(Tile::eUser1));
            }
        }
        return;
    }
    else
    {
        if (aiID != 0x22)
            return;
        ActorValue::Index eactval = (ActorValue::Index)(SInt32)apTarget->GetFloat(Tile::eUser6);
        char iindex = ActorValue::ToArrayIndex(ActorValue::SKILL, eactval);
        TESSkill* pskill = pDataHandler->GetSkill(iindex);
        if (pskill)
        {
            Tile* pPop = pPopup;
            pPop->Set(Tile::eUser4, 2.0f);
            pPopup->Set(Tile::eUser2, pskill->GetTextureName());
            BSStringT<char> temp;
            temp.SPrintF("%s\n\n%s%s\n\n%s%s", pskill->GetDescription(0, DESC_ID), sGoverningAttribute.String(),
                         ActorValue::GetActorValueName((ActorValue::Index)pskill->GetAttribute()), sSkillLevel.String(),
                         SkillLevel::GetSkillLevelName(pPlayer->GetSkillLevel(eactval)));
            pPopup->Set(Tile::eUser3, temp.m_data);
            SInt32 damage = eactval == ActorValue::HANDTOHAND ? pPlayer->GetAttackDamage() : -1;
            Tile* pDamagePop = pPopup;
            pDamagePop->Set(Tile::eUser5, (float)damage);
        }
    }
    pPopup->AddFadeControl(Tile::eUser0, pPopup->GetFloat(Tile::eUser0), 1.0f, pPopup->GetFloat(Tile::eUser1));
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005D9CB0 XB1.2.1 0x82360D28 PC1.2 0x005D9AA0 PC1.1 0x005CA8E0 PC1.0 0x005CAA50 XB1.0 ?.
void StatsMenu::UpdateLevelProgression()
{
    float progress = max(0.0f, min(pPlayer->GetLevelProgression(), 1.0f));
    pPage3->Set(Tile::eUser1, 1.0f);
    pPage3->Set(Tile::eUser2, progress);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x005DBB00 XB1.2.1 0x82360BB8 PC1.2 0x005DB8F0 PC1.1 0x005CB0E0 PC1.0 0x005CB250 XB1.0 ?.
void StatsMenu::UpdatePlayerName()
{
    pPage1->Set(Tile::eUser1, pPlayer->GetFullName());
    pPage1->Set(Tile::eUser2, pPlayer->GetRaceFullName());
    if (pPlayer->GetBirthSign())
        pPage1->Set(Tile::eUser3, ((BirthSign*)pPlayer->GetBirthSign())->GetFullName());
    else
        pPage1->Set(Tile::eUser3, "-");
    pPage1->Set(Tile::eUser4, pPlayer->GetClassFullName());
    pPage1->Set(Tile::eUser5, (float)pPlayer->GetLevel());
}

// Fills the skill list, major skills first.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DC630 XB1.2.1 0x82361CA0 PC1.2 0x005DC420 PC1.1 0x005CCB50 PC1.0 0x005CCCD0 XB1.0 ?.
void StatsMenu::AddSkills()
{
    char picon[0x104];
    SInt32 imajors = 0;
    SInt32 iminors = 0;
    SInt32 a;
    for (a = 0; a < 21; a++)
    {
        UInt32 eactorvalue = ActorValue::ToActorValue(ActorValue::SKILL, a);
        if (pPlayer->GetClass() && pPlayer->GetClass()->IsMajorSkill((ActorValue::Index)eactorvalue))
            iminors++;
    }
    Tile* pPage = pPage3;
    pPage->Set(Tile::eUser3, (float)iminors);
    if (iminors > 0)
        iminors++;
    for (a = 0; a < 21; a++)
    {
        BSStringT<char> xtemplate_name("stat_skill_template");
        Tile* pnew = RenderTemplate(pPage3Pane, xtemplate_name.m_data, 0);
        if (!pnew)
        {
            Warning("Error creating skill item in Stats menu. Template not valid.");
            return;
        }
        if (pAllSkills[a])
            delete pAllSkills[a];
        pAllSkills[a] = pnew;
        UInt32 eactorvalue = ActorValue::ToActorValue(ActorValue::SKILL, a);
        const char* pTexture = pDataHandler->GetSkill(a)->GetTextureName();
        const char* pIconIn = pTexture;
        char* pIconOut = picon;
        char c;
        do
        {
            c = *pIconIn++;
            *pIconOut++ = c;
        }
        while (c);
        char* pmarker = strrchr(picon, '.');
        if (pmarker)
        {
            memcpy(pmarker + 6, pmarker, strlen(pmarker) + 1);
            strncpy(pmarker, "_small", 6);
        }
        SInt32 ipos;
        if (pPlayer->GetClass() && pPlayer->GetClass()->IsMajorSkill((ActorValue::Index)eactorvalue))
            ipos = imajors++;
        else
            ipos = iminors++;
        const char* pActorValueName = ActorValue::GetActorValueName((ActorValue::Index)eactorvalue);
        pnew->SetName(pActorValueName);
        pnew->Set(Tile::eListIndex, (float)ipos);
        pnew->Set(Tile::eUser3, (float)pPlayer->GetActorValue((ActorValue::Index)eactorvalue));
        pnew->Set(Tile::eUser4, ActorValue::GetActorValueName((ActorValue::Index)eactorvalue));
        pnew->Set(Tile::eUser5, picon);
        pnew->Set(Tile::eUser6, (float)(SInt32)eactorvalue);
        pnew->Set(Tile::eUser7, (float)pPlayer->GetBaseActorValue((ActorValue::Index)eactorvalue));
        UpdateActorValue((ActorValue::Index)eactorvalue);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DC950 XB1.2.1 0x823621A8 PC1.2 0x005DC740 PC1.1 0x005CCE60 PC1.0 0x005CCFE0 XB1.0 ?.
void StatsMenu::UpdateFactions()
{
    SInt32 ifact_count = 0;
    TESNPC* pplayerNPC = dynamic_cast<TESNPC*>(pPlayer->GetObjectReference());
    if (!pplayerNPC)
        return;
    pPage4Pane->DeleteChildren();
    BSSimpleList<FACTION_RANK*>* xelem = pplayerNPC->GetFactionList();
    if (xelem)
    {
        do
        {
            FACTION_RANK* pitem = xelem->GetItem();
            if (!pitem)
                break;
            xelem = xelem->m_pkNext;
            if (pitem->pFaction->GetPCExpelled())
                continue;
            if (pitem->pFaction->GetHidden())
                continue;
            const char* pTitle = pitem->pFaction->GetRankName(pitem->cRank, pPlayer->GetSex());
            if (!_mbscmp((const unsigned char*)pTitle, (const unsigned char*)"DUMMY"))
                continue;
            Tile* pnew = RenderTemplate(pPage4Pane, "stat_faction_template", 0);
            if (!pnew)
                continue;
            pnew->Set(Tile::eListIndex, (float)ifact_count);
            ifact_count++;
            const char* pname = pitem->pFaction->GetFullName();
            char ptext[0x100];
            for (SInt32 i = 0; i < 0x100; i++)
            {
                ptext[i] = pname[i];
                if (ptext[i] == ' ')
                    ptext[i] = '_';
                if (!ptext[i])
                    break;
            }
            ptext[0xFF] = 0;
            pnew->SetName(ptext);
            pnew->Set(Tile::eUser1, pname);
            pnew->Set(Tile::eUser2, pitem->pFaction->GetRankName(pitem->cRank, pPlayer->GetSex()));
            pnew->Set(Tile::eUser3, pitem->pFaction->GetRankName(pitem->cRank + 1, pPlayer->GetSex()));
            pnew->Set(Tile::eUser4, pitem->pFaction->GetRankInsignia(pitem->cRank));
            pnew->Set(Tile::eUser5, 2.0f);
        } while (xelem);
    }
    pPage4Pane->UpdateChildren(false);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005DA8C0 XB1.2.1 0x823624F0 PC1.2 0x005DA6B0 PC1.1 0x005CB070 PC1.0 0x005CB1E0 XB1.0 ?.
void StatsMenu::AddMiscItem(const char* apName, UInt32 aiValue, UInt32 aiIndex)
{
    Tile* pnew = RenderTemplate(pPage5Pane, "stat_misc_template", 0);
    pnew->Set(Tile::eListIndex, (float)aiIndex);
    pnew->Set(Tile::eUser1, apName);
    pnew->Set(Tile::eUser2, (float)aiValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D9B80 XB1.2.1 ? PC1.2 0x005D9970 PC1.1 0x005CA3C0 PC1.0 0x005CA530 XB1.0 ?.
bool StatsMenu::IsWellFormedMenu()
{
    if (!pPage1 || !pPage2 || !pPage3 || !pPage4 || !pPage5 || !pPage3Pane || !pPage3ScrollBar || !pPage4Pane || !pPage4ScrollBar || !pPage5Pane || !pPage5ScrollBar || !pFocusBox || !pPopup)
        return false;
    return true;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DCB70 XB1.2.1 0x8235EB20 PC1.2 0x005DC960 PC1.1 0x005CD070 PC1.0 0x005CD1F0 XB1.0 ?.
Tile* StatsMenu::Create()
{
    Tile* pOld = (Tile*)Tile::GetMenuByClass(Interface::eStatsMenu);
    if (pOld)
        delete pOld;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float fDepth = Tile::GetMaximumDepth();
    Tile* pTile = pin->GetMenusRoot()->ReadFile("Data\\Menus\\Main\\stats_menu.xml");
    Menu* pBase = pTile->GetMenu();
    Menu::RemoveFromXMLArchive("Data\\Menus\\Main\\stats_menu.xml", pBase);
    if (!pBase)
        return 0;
    if (pBase->GetClass() == 0x3EB)
    {
        pBase->SetMenuTile(dynamic_cast<TileMenu*>(pTile));
        StatsMenu* pMenu = (StatsMenu*)pBase;
        if (!pMenu->IsWellFormedMenu())
        {
            Warning("Stats Menu Creation Failed... Are your menu and art resources up to date?");
            return 0;
        }
        if (pTile->GetFloat(Tile::eStackingType) == 6006.0f || pTile->GetFloat(Tile::eStackingType) == 102.0f)
            pTile->Set(Tile::eDepth, fDepth);
        SInt8 cTab = (SInt8)InterfaceManager::Instance(false, true)->GetStatsPageNumber();
        if (cTab != -1)
            pTile->Set(Tile::eUser0, (float)cTab);
        pMenu->UpdateActorValue(ActorValue::VALUE_NONE);
        pMenu->AddSkills();
        pMenu->UpdateLevelProgression();
        pMenu->UpdateFactions();
        pMenu->UpdatePlayerName();
        pMenu->pPage3ScrollBar->Set(Tile::eUser5, -99999.0f);
        pMenu->pPage3ScrollBar->Set(Tile::eUser5, 0.0f);
        pMenu->pPage4ScrollBar->Set(Tile::eUser5, -99999.0f);
        pMenu->pPage4ScrollBar->Set(Tile::eUser5, 0.0f);
        pMenu->pPage5ScrollBar->Set(Tile::eUser5, -99999.0f);
        pMenu->pPage5ScrollBar->Set(Tile::eUser5, 0.0f);
        pBase->PrepForVisibility(1);
        pBase->DoIdle();
        return pTile;
    }
    if (pBase->GetMenuTile())
        delete pBase;
    return 0;
}

// GLOBAL PC1.2.1 0x00A2FC68 XB1.2.1 ? PC1.2 0x00A2FC68 PC1.1 0x009FC870 PC1.0 0x00A60F94 XB1.0 ?. Name src: inferred
extern double g_dBoltZero;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005DA1A0 XB1.2.1 0x82360E10 PC1.2 0x005D9F90 PC1.1 0x005CA980 PC1.0 0x005CAAF0 XB1.0 ?.
void StatsMenu::UpdateActorValue(ActorValue::Index aiWhich)
{
    SInt32 imajors = 0;
    SInt32 iminors = 0;
    if (aiWhich == ActorValue::VALUE_NONE)
    {
        for (SInt32 a = 0; a < 21; a++)
        {
            UInt32 eactorvalue = ActorValue::ToActorValue(ActorValue::SKILL, a);
            if (pPlayer->GetClass() && pPlayer->GetClass()->IsMajorSkill((ActorValue::Index)eactorvalue))
                iminors++;
        }
        pPage3->Set(Tile::eUser3, (float)iminors);
        if (iminors > 0)
            iminors++;
    }
    if (aiWhich == ActorValue::VALUE_NONE || aiWhich == ActorValue::HEALTH)
    {
        float fMod = pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::HEALTH);
        pPage1->Set(Tile::eUser6, (float)pPlayer->GetActorValue(ActorValue::HEALTH));
        float fShown = 0.0f > fMod ? 0.0f : fMod;
        pPage1->Set(Tile::eUser7, (float)pPlayer->GetBaseActorValue(ActorValue::HEALTH) + fShown);
        pPage1->Set(Tile::eUser12, fMod);
    }
    if (aiWhich == ActorValue::VALUE_NONE || aiWhich == ActorValue::MAGICKA)
    {
        float fMod = pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::MAGICKA);
        pPage1->Set(Tile::eUser8, (float)pPlayer->GetActorValue(ActorValue::MAGICKA));
        float fShown = 0.0f > fMod ? 0.0f : fMod;
        pPage1->Set(Tile::eUser9, (float)pPlayer->GetBaseActorValue(ActorValue::MAGICKA) + fShown);
        pPage1->Set(Tile::eUser13, fMod);
    }
    if (aiWhich == ActorValue::VALUE_NONE || aiWhich == ActorValue::FATIGUE)
    {
        float fMod = pPlayer->GetModifier(PlayerCharacter::MAGIC, ActorValue::FATIGUE);
        pPage1->Set(Tile::eUser10, (float)pPlayer->GetActorValue(ActorValue::FATIGUE));
        float fShown = 0.0f > fMod ? 0.0f : fMod;
        pPage1->Set(Tile::eUser11, (float)pPlayer->GetBaseActorValue(ActorValue::FATIGUE) + fShown);
        pPage1->Set(Tile::eUser14, fMod);
    }
    if (aiWhich == ActorValue::VALUE_NONE || aiWhich == ActorValue::STRENGTH)
    {
        pPage2->Set(Tile::eUser1, (float)pPlayer->GetActorValue(ActorValue::STRENGTH));
        pPage2->Set(Tile::eUser9, (float)pPlayer->GetBaseActorValue(ActorValue::STRENGTH));
    }
    if (aiWhich == ActorValue::VALUE_NONE || aiWhich == ActorValue::INTELLIGENCE)
    {
        pPage2->Set(Tile::eUser2, (float)pPlayer->GetActorValue(ActorValue::INTELLIGENCE));
        pPage2->Set(Tile::eUser10, (float)pPlayer->GetBaseActorValue(ActorValue::INTELLIGENCE));
    }
    if (aiWhich == ActorValue::VALUE_NONE || aiWhich == ActorValue::WILLPOWER)
    {
        pPage2->Set(Tile::eUser3, (float)pPlayer->GetActorValue(ActorValue::WILLPOWER));
        pPage2->Set(Tile::eUser11, (float)pPlayer->GetBaseActorValue(ActorValue::WILLPOWER));
    }
    if (aiWhich == ActorValue::VALUE_NONE || aiWhich == ActorValue::AGILITY)
    {
        pPage2->Set(Tile::eUser4, (float)pPlayer->GetActorValue(ActorValue::AGILITY));
        pPage2->Set(Tile::eUser12, (float)pPlayer->GetBaseActorValue(ActorValue::AGILITY));
    }
    if (aiWhich == ActorValue::VALUE_NONE || aiWhich == ActorValue::SPEED)
    {
        pPage2->Set(Tile::eUser5, (float)pPlayer->GetActorValue(ActorValue::SPEED));
        pPage2->Set(Tile::eUser13, (float)pPlayer->GetBaseActorValue(ActorValue::SPEED));
    }
    if (aiWhich == ActorValue::VALUE_NONE || aiWhich == ActorValue::ENDURANCE)
    {
        pPage2->Set(Tile::eUser6, (float)pPlayer->GetActorValue(ActorValue::ENDURANCE));
        pPage2->Set(Tile::eUser14, (float)pPlayer->GetBaseActorValue(ActorValue::ENDURANCE));
    }
    if (aiWhich == ActorValue::VALUE_NONE || aiWhich == ActorValue::PERSONALITY)
    {
        pPage2->Set(Tile::eUser7, (float)pPlayer->GetActorValue(ActorValue::PERSONALITY));
        pPage2->Set(Tile::eUser15, (float)pPlayer->GetBaseActorValue(ActorValue::PERSONALITY));
    }
    if (aiWhich == ActorValue::VALUE_NONE || aiWhich == ActorValue::LUCK)
    {
        pPage2->Set(Tile::eUser8, (float)pPlayer->GetActorValue(ActorValue::LUCK));
        pPage2->Set(Tile::eUser16, (float)pPlayer->GetBaseActorValue(ActorValue::LUCK));
    }
    SInt32 uiIndex;
    if (aiWhich >= ActorValue::ARMORER && aiWhich < ActorValue::AGGRESSION && (uiIndex = aiWhich - 12) < 21 && pAllSkills[uiIndex])
    {
        pAllSkills[uiIndex]->Set(Tile::eUser1, 1.0f);
        pAllSkills[uiIndex]->Set(Tile::eUser2, pPlayer->GetSkillProgression((ActorValue::Index)aiWhich));
        pAllSkills[uiIndex]->Set(Tile::eUser3, (float)pPlayer->GetActorValue((ActorValue::Index)aiWhich));
        pAllSkills[uiIndex]->Set(Tile::eUser7, (float)pPlayer->GetBaseActorValue((ActorValue::Index)aiWhich));
    }
    if (aiWhich == ActorValue::VALUE_NONE)
    {
        SInt32 eactorvalue = 12;
        for (Tile** ppTile = pAllSkills; eactorvalue <= 33; eactorvalue++, ppTile++)
        {
            if (eactorvalue - 12 >= 21 || !*ppTile)
                continue;
            (*ppTile)->Set(Tile::eUser1, 1.0f);
            (*ppTile)->Set(Tile::eUser2, pPlayer->GetSkillProgression((ActorValue::Index)eactorvalue));
            (*ppTile)->Set(Tile::eUser3, (float)pPlayer->GetActorValue((ActorValue::Index)eactorvalue));
            (*ppTile)->Set(Tile::eUser7, (float)pPlayer->GetBaseActorValue((ActorValue::Index)eactorvalue));
            SInt32 ipos;
            if (pPlayer->GetClass() && pPlayer->GetClass()->IsMajorSkill((ActorValue::Index)eactorvalue))
                ipos = imajors++;
            else
                ipos = iminors++;
            (*ppTile)->Set(Tile::eListIndex, (float)ipos);
        }
    }
}


// Names of the skill tiers shown in the misc list.
// GLOBAL PC1.2.1 0x00B11E3C XB1.2.1 ? PC1.2 0x00B11E3C PC1.1 0x00AD2A8C PC1.0 0x00ABD48C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection>* psMiscNumSkills[5];
// Names of the six stolen-goods and assault statistics listed after the jail days.
// GLOBAL PC1.2.1 0x00B11E50 XB1.2.1 ? PC1.2 0x00B11E50 PC1.1 0x00AD2AA0 PC1.0 0x00ABD4A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection>* psMiscNumCrimes[6];
// GLOBAL PC1.2.1 0x00B38468 XB1.2.1 ? PC1.2 0x00B38468 PC1.1 0x00AF77E0 PC1.0 0x00ADE8A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscLargestBounty;
// GLOBAL PC1.2.1 0x00B38418 XB1.2.1 ? PC1.2 0x00B38418 PC1.1 0x00AF7B58 PC1.0 0x00ADF670 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscNumKills;
// GLOBAL PC1.2.1 0x00B38420 XB1.2.1 ? PC1.2 0x00B38420 PC1.1 0x00AF84C8 PC1.0 0x00ADEBB8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscNumPersonKills;
// GLOBAL PC1.2.1 0x00B38478 XB1.2.1 ? PC1.2 0x00B38478 PC1.1 0x00AF8690 PC1.0 0x00ADF738 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscNumPlacesDiscovered;
// GLOBAL PC1.2.1 0x00B38428 XB1.2.1 ? PC1.2 0x00B38428 PC1.1 0x00AF76E8 PC1.0 0x00ADEC90 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscNumLocksPicked;
// GLOBAL PC1.2.1 0x00B38438 XB1.2.1 ? PC1.2 0x00B38438 PC1.1 0x00AF8094 PC1.0 0x00ADEDE0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscNumPicksBroken;
// GLOBAL PC1.2.1 0x00B38480 XB1.2.1 ? PC1.2 0x00B38480 PC1.1 0x00AF8178 PC1.0 0x00ADF5B8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscSoulsTrapped;
// GLOBAL PC1.2.1 0x00B38500 XB1.2.1 ? PC1.2 0x00B38500 PC1.1 0x00AF7D1C PC1.0 0x00ADED80 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscIngredientsEaten;
// GLOBAL PC1.2.1 0x00B38488 XB1.2.1 ? PC1.2 0x00B38488 PC1.1 0x00AF8200 PC1.0 0x00ADF060 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscPotionsMade;
// GLOBAL PC1.2.1 0x00B38508 XB1.2.1 ? PC1.2 0x00B38508 PC1.1 0x00AF7ED0 PC1.0 0x00ADEF38 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscOblivionGatesShut;
// GLOBAL PC1.2.1 0x00B38510 XB1.2.1 ? PC1.2 0x00B38510 PC1.1 0x00AF82D8 PC1.0 0x00ADF300 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscHorsesOwned;
// GLOBAL PC1.2.1 0x00B38518 XB1.2.1 ? PC1.2 0x00B38518 PC1.1 0x00AF7AA4 PC1.0 0x00ADEAC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscHousesOwned;
// GLOBAL PC1.2.1 0x00B38520 XB1.2.1 ? PC1.2 0x00B38520 PC1.1 0x00AF8864 PC1.0 0x00ADF620 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscStoresInvestedIn;
// GLOBAL PC1.2.1 0x00B384F0 XB1.2.1 ? PC1.2 0x00B384F0 PC1.1 0x00AF7A9C PC1.0 0x00ADF878 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscNumBooksRead;
// GLOBAL PC1.2.1 0x00B384F8 XB1.2.1 ? PC1.2 0x00B384F8 PC1.1 0x00AF81E0 PC1.0 0x00ADF0F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscNumSkillBooksRead;
// GLOBAL PC1.2.1 0x00B38550 XB1.2.1 ? PC1.2 0x00B38550 PC1.1 0x00AF7E88 PC1.0 0x00ADEF00 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscArtifactsFound;
// GLOBAL PC1.2.1 0x00B384C8 XB1.2.1 ? PC1.2 0x00B384C8 PC1.1 0x00AF7B34 PC1.0 0x00ADEBE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscHoursSlept;
// GLOBAL PC1.2.1 0x00B384D0 XB1.2.1 ? PC1.2 0x00B384D0 PC1.1 0x00AF8208 PC1.0 0x00ADF088 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscHoursWaited;
// GLOBAL PC1.2.1 0x00B38528 XB1.2.1 ? PC1.2 0x00B38528 PC1.1 0x00AF87E4 PC1.0 0x00ADF858 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscDaysAsAVampire;
// GLOBAL PC1.2.1 0x00B384E8 XB1.2.1 ? PC1.2 0x00B384E8 PC1.1 0x00AF77E8 PC1.0 0x00ADE888 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscPeopleFedOn;
// GLOBAL PC1.2.1 0x00B384D8 XB1.2.1 ? PC1.2 0x00B384D8 PC1.1 0x00AF7E34 PC1.0 0x00ADE950 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscJokesTold;
// GLOBAL PC1.2.1 0x00B384E0 XB1.2.1 ? PC1.2 0x00B384E0 PC1.1 0x00AF88EC PC1.0 0x00ADF970 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscDiseasesContracted;
// GLOBAL PC1.2.1 0x00B38538 XB1.2.1 ? PC1.2 0x00B38538 PC1.1 0x00AF7680 PC1.0 0x00ADF998 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscNirnrootsFound;
// GLOBAL PC1.2.1 0x00B383E8 XB1.2.1 ? PC1.2 0x00B383E8 PC1.1 0x00AF8874 PC1.0 0x00ADF8E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscGameDaysPlayed;
// GLOBAL PC1.2.1 0x00B38540 XB1.2.1 ? PC1.2 0x00B38540 PC1.1 0x00AF7F78 PC1.0 0x00ADF008 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscActiveQuests;
// GLOBAL PC1.2.1 0x00B38548 XB1.2.1 ? PC1.2 0x00B38548 PC1.1 0x00AF83E0 PC1.0 0x00ADF2E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscQuestsCompleted;
// GLOBAL PC1.2.1 0x00B384C0 XB1.2.1 ? PC1.2 0x00B384C0 PC1.1 0x00AF7BD0 PC1.0 0x00ADF2D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscSkillIncreases;
// GLOBAL PC1.2.1 0x00B384B8 XB1.2.1 ? PC1.2 0x00B384B8 PC1.1 0x00AF8138 PC1.0 0x00ADF1A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscTrainingSessions;
// GLOBAL PC1.2.1 0x00B38400 XB1.2.1 ? PC1.2 0x00B38400 PC1.1 0x00AF83D8 PC1.0 0x00ADEF68 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscBounty;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// GLOBAL PC1.2.1 0x00B38408 XB1.2.1 ? PC1.2 0x00B38408 PC1.1 0x00AF88FC PC1.0 0x00ADF990 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscSEBounty;
#endif
// GLOBAL PC1.2.1 0x00B383F8 XB1.2.1 ? PC1.2 0x00B383F8 PC1.1 0x00AF7C38 PC1.0 0x00ADECC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscFame;
// GLOBAL PC1.2.1 0x00B383F0 XB1.2.1 ? PC1.2 0x00B383F0 PC1.1 0x00AF80F0 PC1.0 0x00ADF310 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscInfamy;
// GLOBAL PC1.2.1 0x00B38440 XB1.2.1 ? PC1.2 0x00B38440 PC1.1 0x00AF81B8 PC1.0 0x00ADEE88 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMiscDaysJailed;

// Rebuilds the misc statistics list: days passed, quests, skill advances and tiers, bounties, fame, and the player's
// misc statistic counters, then jumps the list back to its previous scroll position.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DA930 XB1.2.1 0x82362598 PC1.2 0x005DA720 PC1.1 0x005CB1A0 PC1.0 0x005CB310 XB1.0 ?.
void StatsMenu::UpdateMisc()
{
    SInt32 iscroll_save = (SInt32)pPage5ScrollBar->GetFloat(Tile::eUser7);
    pPage5Pane->DeleteChildren();
    AddMiscItem(sMiscGameDaysPlayed.String(), appCalendar.GetDaysPassed(), 0);
    UInt32 iNumActiveQuests = 0;
    UInt32 iNumCompletedQuests = 0;
    BSSimpleList<TESQuestStageItem*> stages;
    TESQuest::GetQuestLog(&stages, 0, false, true);
    if (!stages.IsEmpty())
    {
        BSSimpleList<TESQuestStageItem*>* pStage = &stages;
        while (pStage)
        {
            iNumActiveQuests++;
            pStage = pStage->m_pkNext;
        }
    }
    TESQuest::GetQuestLog(&stages, 0, true, true);
    if (!stages.IsEmpty())
    {
        BSSimpleList<TESQuestStageItem*>* pStage = &stages;
        while (pStage)
        {
            iNumCompletedQuests++;
            pStage = pStage->m_pkNext;
        }
    }
    stages.RemoveAll();
    AddMiscItem(sMiscActiveQuests.String(), iNumActiveQuests, 1);
    AddMiscItem(sMiscQuestsCompleted.String(), iNumCompletedQuests, 2);
    AddMiscItem(sMiscSkillIncreases.String(), pPlayer->pMiscStats[2], 4);
    AddMiscItem(sMiscTrainingSessions.String(), pPlayer->pMiscStats[3], 5);
    UInt32 uiIndex = 6;
    SInt32 pSkillLevels[5] = { 0, 0, 0, 0, 0 };
    for (SInt32 i = 0; i < 0x15; i++)
    {
        SkillLevel::Value result = pPlayer->GetSkillLevel(ActorValue::ToActorValue(ActorValue::SKILL, i));
        pSkillLevels[result]++;
    }
    for (UInt32 uiTier = 0; uiTier < 5; uiTier++)
    {
        const char* pszName = psMiscNumSkills[uiTier] ? psMiscNumSkills[uiTier]->String() : 0;
        AddMiscItem(pszName, pSkillLevels[uiTier], uiIndex);
        uiIndex++;
    }
    uiIndex++;
    AddMiscItem(sMiscBounty.String(), (UInt32)pPlayer->GetExtra()->GetCrimeGold(), uiIndex);
    uiIndex++;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // Shivering Isles (1.2)
    if (TESForm::GetFormByEditorID("SEWorld"))
    {
        float fSE = pPlayer->fCrimeGoldSE;
        AddMiscItem(sMiscSEBounty.String(), fSE, uiIndex);
        uiIndex++;
    }
#endif
    AddMiscItem(sMiscFame.String(), pPlayer->GetFame(), uiIndex);
    uiIndex++;
    AddMiscItem(sMiscInfamy.String(), pPlayer->GetInfamy(), uiIndex);
    uiIndex++;
    uiIndex++;
    AddMiscItem(sMiscDaysJailed.String(), pPlayer->pMiscStats[0], uiIndex);
    uiIndex++;
    for (SInt32 i = 0; i < 6; i++)
    {
        UInt32 uiValue = pPlayer->pMiscStats[28 + i];
        const char* pszName = psMiscNumCrimes[i] ? psMiscNumCrimes[i]->String() : 0;
        AddMiscItem(pszName, uiValue, uiIndex);
        uiIndex++;
    }
    AddMiscItem(sMiscLargestBounty.String(), pPlayer->pMiscStats[4], uiIndex);
    uiIndex++;
    uiIndex++;
    AddMiscItem(sMiscNumKills.String(), pPlayer->pMiscStats[5], uiIndex);
    uiIndex++;
    AddMiscItem(sMiscNumPersonKills.String(), pPlayer->pMiscStats[6], uiIndex);
    uiIndex++;
    uiIndex++;
    AddMiscItem(sMiscNumPlacesDiscovered.String(), pPlayer->pMiscStats[7], uiIndex);
    uiIndex++;
    uiIndex++;
    AddMiscItem(sMiscNumLocksPicked.String(), pPlayer->pMiscStats[8], uiIndex);
    uiIndex++;
    AddMiscItem(sMiscNumPicksBroken.String(), pPlayer->pMiscStats[9], uiIndex);
    uiIndex++;
    uiIndex++;
    AddMiscItem(sMiscSoulsTrapped.String(), pPlayer->pMiscStats[10], uiIndex);
    uiIndex++;
    uiIndex++;
    AddMiscItem(sMiscIngredientsEaten.String(), pPlayer->pMiscStats[11], uiIndex);
    uiIndex++;
    AddMiscItem(sMiscPotionsMade.String(), pPlayer->pMiscStats[12], uiIndex);
    uiIndex++;
    uiIndex++;
    AddMiscItem(sMiscOblivionGatesShut.String(), pPlayer->pMiscStats[13], uiIndex);
    uiIndex++;
    uiIndex++;
    AddMiscItem(sMiscHorsesOwned.String(), pPlayer->pMiscStats[14], uiIndex);
    uiIndex++;
    AddMiscItem(sMiscHousesOwned.String(), pPlayer->pMiscStats[15], uiIndex);
    uiIndex++;
    AddMiscItem(sMiscStoresInvestedIn.String(), pPlayer->pMiscStats[16], uiIndex);
    uiIndex++;
    uiIndex++;
    AddMiscItem(sMiscNumBooksRead.String(), pPlayer->pMiscStats[17], uiIndex);
    uiIndex++;
    AddMiscItem(sMiscNumSkillBooksRead.String(), pPlayer->pMiscStats[18], uiIndex);
    uiIndex++;
    AddMiscItem(sMiscArtifactsFound.String(), pPlayer->pMiscStats[19], uiIndex);
    uiIndex++;
    uiIndex++;
    AddMiscItem(sMiscHoursSlept.String(), pPlayer->pMiscStats[20], uiIndex);
    uiIndex++;
    AddMiscItem(sMiscHoursWaited.String(), pPlayer->pMiscStats[21], uiIndex);
    uiIndex++;
    uiIndex++;
    AddMiscItem(sMiscDaysAsAVampire.String(), pPlayer->pMiscStats[22], uiIndex);
    uiIndex++;
    AddMiscItem(sMiscPeopleFedOn.String(), pPlayer->pMiscStats[24], uiIndex);
    uiIndex++;
    uiIndex++;
    AddMiscItem(sMiscJokesTold.String(), pPlayer->pMiscStats[25], uiIndex);
    uiIndex++;
    AddMiscItem(sMiscDiseasesContracted.String(), pPlayer->pMiscStats[26], uiIndex);
    uiIndex++;
    uiIndex++;
    AddMiscItem(sMiscNirnrootsFound.String(), pPlayer->pMiscStats[27], uiIndex);
    pPage5ScrollBar->Set(Tile::eUser5, -99999.0f);
    pPage5ScrollBar->Set(Tile::eUser5, (float)iscroll_save);
    pPage5ScrollBar->Set(Tile::eUser5, 0.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TESClass* PlayerCharacter::GetClassBasedOn()
{
    return pClassBasedOn;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESFaction::GetHidden()
{
    return (data.cFlags & 0x1) ? true : false;
}
