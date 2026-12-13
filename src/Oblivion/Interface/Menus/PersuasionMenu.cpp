// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/PersuasionMenu.cpp).
#include <math.h>
#include <stdlib.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/PersuasionMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "TESShared/BSString.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESTopic.h"
#include "Types.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SkillsMenu.h"
#include "Oblivion/Interface/Menus/SpellPurchaseMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
extern SettingT<GameSettingCollection> fBribeScale;
extern SettingT<GameSettingCollection> fBribeCostCurve;
extern SettingT<GameSettingCollection> fBribeNPCLevelMult;
extern SettingT<GameSettingCollection> iBribeAmountMax;
extern SettingT<GameSettingCollection> fBribeSpeechcraftMult;

// FUNCTION PC1.2.1 0x005BE240 XB1.2.1 0x82336918 PC1.2 0x005BE110 PC1.1 0x005AFE50 PC1.0 0x005B0170 XB1.0 ?.
// FUNCTION PC1.2.1 0x005BDFF0 XB1.2.1 ? PC1.2 0x005BDEC0 PC1.1 0x005AF430 PC1.0 0x005AF750 XB1.0 ?.
PersuasionMenu::PersuasionMenu()
{
    pMaxAwardText = 0;
    pGradient25 = 0;
    pGradient50 = 0;
    pGradient75 = 0;
    pGradient100 = 0;
    pGradientPiece = 0;
    pDemandText = 0;
    pBribeText = 0;
    pNPCName = 0;
    pDoneText = 0;
    pBribeButton = 0;
    pDoneButton = 0;
    pRotateButton = 0;
    pStartButton = 0;
    pRotateText = 0;
    pSpeaker = 0;
    iRadiusMiddleCircle = 0;
    pDispositionNumber = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BE070 XB1.2.1 0x82336DD8 PC1.2 0x005BDF40 PC1.1 0x005AF4D0 PC1.0 0x005AF7F0 XB1.0 ?.
void PersuasionMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 1)
        pGradientPiece = apTile;
    else if (aiID == 5)
        pBribeText = apTile;
    else if (aiID == 28)
        pNPCName = apTile;
    else if (aiID == 4)
        pDemandText = apTile;
    else if (aiID == 6)
        pDoneText = apTile;
    else if (aiID == 9)
        pDoneButton = apTile;
    else if (aiID == 24)
        pRotateButton = apTile;
    else if (aiID == 26)
        pStartButton = apTile;
    else if (aiID == 25)
        pRotateText = apTile;
    else if (aiID == 8)
        pBribeButton = apTile;
    else if (aiID == 10)
        pDispositionNumber = apTile;
    else if (aiID == 11)
        pReactionText = apTile;
    else if (aiID == 15)
        pMaxAwardText = apTile;
    else if (aiID == 27)
        pCantPersuadeText = apTile;
    else if (aiID == 16)
        pGradient25 = apTile;
    else if (aiID == 17)
        pGradient50 = apTile;
    else if (aiID == 18)
        pGradient75 = apTile;
    else if (aiID == 19)
        pGradient100 = apTile;
    else if (aiID == 20)
        Persuasion.Wedges[0].pDimmer = apTile;
    else if (aiID == 21)
        Persuasion.Wedges[1].pDimmer = apTile;
    else if (aiID == 22)
        Persuasion.Wedges[2].pDimmer = apTile;
    else if (aiID == 23)
        Persuasion.Wedges[3].pDimmer = apTile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C0440 XB1.2.1 0x82336F38 PC1.2 0x005C0380 PC1.1 0x005B1640 PC1.0 0x005B1960 XB1.0 ?.
void PersuasionMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if ((ePersuasionState == PersuasionMenu::PERSUASION_PLAYING && pCantPersuadeText->GetFloat(Tile::eAlpha) != 255.0f) || aiID == 0x1A || aiID == 9 || aiID == 8)
    {
        switch (aiID)
        {
        case 9:
            TryClose();
            break;
        case 0x18:
            TryRotate();
            break;
        case 8:
            Bribe();
            break;
        case 0:
        case 1:
        case 0x1A:
            TrySelect();
            break;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005BE200 XB1.2.1 0x82337098 PC1.2 0x005BE0D0 PC1.1 0x005AF660 PC1.0 0x005AF980 XB1.0 ?.
void PersuasionMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager* pin = InterfaceManager::Instance(0, 1);
    pin->SetCursorTexture("Menus\\Misc\\cursor.dds", 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BE270 XB1.2.1 0x82337568 PC1.2 0x005BE1B0 PC1.1 0x005AF690 PC1.0 0x005AF9B0 XB1.0 ?.
void PersuasionMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::ePersuasionMenu);
    if (!tile)
        return;
    PersuasionMenu* menu = (PersuasionMenu*)tile->GetMenu();
    if (menu)
    {
        menu->pSpeaker->ePersuasionEmotion = DIALOGUE_EMOTION_COUNT;
        tile->Set(0x1772, 2.0f);
        menu->StartFadeOut();
        Tile* dialogTile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
        DialogMenu* dialog = dynamic_cast<DialogMenu*>(dialogTile->GetMenu());
        if (dialogTile && dialog)
        {
            if (menu->Persuasion.bGamePlayed)
                dialog->SayPersuasionGoodBye();
            dialog->bServiceMenu = 1;
            dialog->UpdateTopics(0, 0);
            dialogTile->UpdateChildren(0);
            dialogTile->Set(Tile::eVisible, 2.0f);
        }
        BSFaceGenAnimationData* data = menu->pSpeaker->GetFaceAnimationData();
        if (data)
            data->SetDisregardDisposition(0);
    }
    InterfaceManager* manager = InterfaceManager::Instance(0, 1);
    manager->SetCursorTexture("Menus\\Misc\\cursor.dds", 1);
}

#include "TESShared/BSTimer.h"
#include "TESShared/GlobalFunc.h"
// GLOBAL PC1.2.1 0x00B38E28 XB1.2.1 ? PC1.2 0x00B38E28 PC1.1 0x00AF7880 PC1.0 0x00ADF950 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fDispositionReduction;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BEC70 XB1.2.1 0x823370D0 PC1.2 0x005BEBB0 PC1.1 0x005B0020 PC1.0 0x005B0340 XB1.0 ?.
void PersuasionMenu::DoIdle()
{
    Tile* ptile = Tile::GetMenuByClass(Interface::ePersuasionMenu);
    if (!ptile)
        return;
    Menu* pmenu = ptile->GetMenu();
    if (!Interface::IsTopMenuID(Interface::ePersuasionMenu))
    {
        InterfaceManager* pin = InterfaceManager::Instance(false, true);
        pin->SetCursorTexture("Menus\\Misc\\cursor.dds", true);
    }
    TESGameSoundHandle* phandle = (TESGameSoundHandle*)pSpeaker->GetCurrentAIProcess()->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
    bool bSpeaking = false;
    if (phandle && phandle->IsPlaying())
        bSpeaking = true;
    if (ePersuasionState != PersuasionMenu::PERSUASION_PLAYING || !CanPersuade())
    {
        pSpeaker->ePersuasionEmotion = DIALOGUE_EMOTION_COUNT;
        pSpeaker->fEmotionValue = 0.0f;
        pSpeaker->UpdateActorInDialogue(0.0f, 0);
        DisplayGradients(false);
        return;
    }
    SInt32 iCount = 0;
    for (SInt32 i = 0; 4 > i; i++)
    {
        if (Persuasion.Wedges[i].bPicked)
            iCount++;
    }
    DisplayGradients(true);
    if ((pPlayer->GetSkillLevel((ActorValue::Index)ActorValue::SPEECHCRAFT) != 4 && pPlayer->GetSkillLevel(ActorValue::SPEECHCRAFT) != SkillLevel::EXPERT)
        || ((pPlayer->GetSkillLevel((ActorValue::Index)ActorValue::SPEECHCRAFT) == 4 || pPlayer->GetSkillLevel(ActorValue::SPEECHCRAFT) == SkillLevel::EXPERT) && iCount))
    {
        SInt32 delay;
        if (pPlayer->GetSkillLevel((ActorValue::Index)ActorValue::SPEECHCRAFT) && pPlayer->GetSkillLevel(ActorValue::SPEECHCRAFT) != SkillLevel::APPRENTICE)
            delay = (SInt32)fDispositionReduction.uValue.f * 2;
        else
            delay = (SInt32)fDispositionReduction.uValue.f;
        if (appTimer.GetTime() - Persuasion.iTimer > (UInt32)delay && !bSpeaking)
        {
            pSpeaker->ModifyDispositionTowardActor(pPlayer, -1.0f);
            BSStringT<char> temp_text;
            temp_text.SPrintF("%i", pSpeaker->GetDisposition(pPlayer));
            pDispositionNumber->Set(Tile::eString, temp_text.m_data);
            Persuasion.iTimer = appTimer.GetTime();
        }
    }
    for (SInt32 i = 0; i < 4; i++)
        Persuasion.Wedges[i].pDimmer->Set(Tile::eAlpha, (float)(Persuasion.Wedges[i].bPicked ? 0xFF : 0));
    bool hover = false;
    if (pmenu && pmenu->xFadeState == Menu::FADE_SHOWN)
    {
#if defined(XENON) || defined(VIBLIVION_SDL)
        if (PAD_UI())
        {
            hover = true;
            OnQuadrantHovered();
        }
        else
#endif
        {
            InterfaceManager* pin = InterfaceManager::Instance(false, true);
            NiPoint3 cursor;
            cursor.x = (float)pin->GetCursorX();
            cursor.y = (float)pin->GetCursorY();
            cursor.z = 0.0f;
            NiPoint3 center;
            center.x = (float)iCircleCenterX;
            center.y = (float)iCircleCenterY;
            center.z = 0.0f;
            NiPoint3 delta;
            delta.x = center.x - cursor.x;
            delta.y = center.y - cursor.y;
            delta.z = center.z - cursor.z;
            float distance = delta.Length();
            if (distance <= iRadiusCircle && distance >= iRadiusMiddleCircle)
            {
                hover = true;
                pin->SetCursorTexture("Menus\\Persuasion\\Ball_cursor.dds", true);
                Persuasion.iCurrentQuadrant = GetQuadrant(cursor);
                OnQuadrantHovered();
            }
            else
            {
                hover = false;
                pin->SetCursorTexture("Menus\\Misc\\cursor.dds", true);
            }
        }
        if (!bSpeaking && hover)
        {
            switch (Persuasion.Wedges[Persuasion.iCurrentQuadrant].eReaction)
            {
            case REACTION_LOVE:
                pSpeaker->ePersuasionEmotion = DE_HAPPY;
                pSpeaker->fEmotionValue = 1.0f;
                break;
            case REACTION_LIKE:
                pSpeaker->ePersuasionEmotion = DE_HAPPY;
                pSpeaker->fEmotionValue = 0.2f;
                break;
            case REACTION_DISLIKE:
                pSpeaker->ePersuasionEmotion = DE_ANGER;
                pSpeaker->fEmotionValue = 0.2f;
                break;
            case REACTION_HATE:
                pSpeaker->ePersuasionEmotion = DE_ANGER;
                pSpeaker->fEmotionValue = 1.0f;
                break;
            }
            BSFaceGenAnimationData* panimdata = pSpeaker->GetFaceAnimationData();
            panimdata->SetDisregardDisposition(1);
        }
        else
        {
            pSpeaker->ePersuasionEmotion = DIALOGUE_EMOTION_COUNT;
            pSpeaker->fEmotionValue = 0.0f;
            BSFaceGenAnimationData* panimdata = pSpeaker->GetFaceAnimationData();
            panimdata->SetDisregardDisposition(0);
        }
        hover = false;
    }
    pSpeaker->UpdateActorInDialogue(0.0f, (DialogueResponse*)hover);
}

// GLOBAL PC1.2.1 0x00B13200 XB1.2.1 0x82A74C04 PC1.2 0x00B13200 PC1.1 0x00AFA9F8 PC1.0 0x00AE14A8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDialogueSubtitles;

// Names of the following helpers are unknown.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005BE400 XB1.2.1 0x823376F0 PC1.2 0x005BE340 PC1.1 0x005AFE70 PC1.0 0x005B0190 XB1.0 ?.
void PersuasionMenu::VerbalResponse(PERSUADE etype, SInt32 bflag)
{
    TESTopic*pTopic = 0;
    {
        switch (etype)
        {
        case PERSUADE_ADMIRE:
            if (bflag == 1)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x14);
            else if (bflag == 2)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x15);
            else if (bflag == 3)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x17);
            else if (bflag == 4)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x16);
            break;
        case PERSUADE_JOKE:
            if (bflag == 1)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x20);
            else if (bflag == 2)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x21);
            else if (bflag == 3)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x23);
            else if (bflag == 4)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x22);
            break;
        case PERSUADE_BULLY:
            if (bflag == 1)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x18);
            else if (bflag == 2)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x19);
            else if (bflag == 3)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x1B);
            else if (bflag == 4)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x1A);
            break;
        case PERSUADE_BOAST:
            if (bflag == 1)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x1C);
            else if (bflag == 2)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x1D);
            else if (bflag == 3)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x1F);
            else if (bflag == 4)
                pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x1E);
            break;
        case PERSUADE_BRIBE:
            pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x24);
            break;
        case PERSUADE_ENTER:
            pTopic = TESTopic::GetTopic(DT_PERSUASION, 0x25);
            break;
        }
    }
    DialogueItem* pVoice = ((TESTopic*)pTopic)->CreateDialogueItem((TESObjectREFR*)pSpeaker, pPlayer, 0, 0);
    if (pVoice)
    {
        pVoice->FirstResponse();
        DialogueResponse* pResponse = pVoice->GetCurrentResponse();
        if (pResponse)
        {
            BSFaceGenAnimationData* panimdata = pSpeaker->GetFaceAnimationData();
            panimdata->SetDisregardDisposition(false);
            pSpeaker->ePersuasionEmotion = DIALOGUE_EMOTION_COUNT;
            pSpeaker->UpdateActorInDialogue(appTimer.GetSeconds(), pResponse);
            if (bDialogueSubtitles.uValue.b)
            {
                Interface::ShowText(pResponse->GetText(), pSpeaker->GetCurrentAIProcess()->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE), 0, -1.0f);
            }
        }
        delete pVoice;
    }
}

// GLOBAL PC1.2.1 0x00B38E20 XB1.2.1 ? PC1.2 0x00B38E20 PC1.1 0x00AF7728 PC1.0 0x00ADF058 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPersuasionCurve;
// GLOBAL PC1.2.1 0x00B38E18 XB1.2.1 ? PC1.2 0x00B38E18 PC1.1 0x00AF8158 PC1.0 0x00ADF1D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPersuasionMod;

// Bribe settings.
extern SettingT<GameSettingCollection> fBribeCurve;

// Whether the player can afford a bribe that still moves the target's disposition.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BE870 XB1.2.1 0x82338090 PC1.2 0x005BE7B0 PC1.1 0x005AFAA0 PC1.0 0x005AFDC0 XB1.0 ?.
bool PersuasionMenu::CanBribe()
{
    Tile* pMenuTile = (Tile*)Tile::GetMenuByClass(Interface::ePersuasionMenu);
    if (!pMenuTile)
        return false;
    PersuasionMenu* pMenu = (PersuasionMenu*)pMenuTile->GetMenu();
    if (!pMenu)
        return false;
    if (pMenu->pSpeaker->GetDisposition((Actor*)pPlayer) >= 100)
        return false;
    float fCostCurve = fBribeCostCurve.uValue.f;
    float fLevelMult = fBribeNPCLevelMult.uValue.f;
    SInt32 iMax = iBribeAmountMax.uValue.i;
    float fScale = fBribeScale.uValue.f;
    SInt32 iCost = GamePlayFormulas::CalculateBribeAmount(fScale, pPlayer->GetLevel(), pMenu->pSpeaker->GetLevel(),
        fLevelMult, iMax, fCostCurve, pPlayer->GetActorValue(ActorValue::SPEECHCRAFT),
        pMenu->pSpeaker->GetActorValue(ActorValue::SPEECHCRAFT), fBribeSpeechcraftMult.uValue.f);
    if (pPlayer->GetSkillLevel(ActorValue::SPEECHCRAFT) == SkillLevel::MASTER)
        iCost = (SInt32)(iCost * 0.5f);
    if (pPlayer->GetGoldAmount() < iCost)
        return false;
    float fCurve = fBribeCurve.uValue.f;
    SInt32 iChange = GamePlayFormulas::CalculateBribeDisposition(pMenu->pSpeaker->GetDisposition((Actor*)pPlayer), fCurve,
        pMenu->pSpeaker->GetActorValue((ActorValue::Index)ActorValue::RESPONSIBILITY), pPlayer->GetActorValue(ActorValue::SPEECHCRAFT), pMenu->pSpeaker->GetActorValue(ActorValue::SPEECHCRAFT));
    return iChange ? true : false;
}

// Draws a number from the seed in g_fFrameTime, then restores the previous random sequence.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 PersuasionMenu::GetRandom()
{
    SInt32 iRandom = Random();
    SInt32 iResult = Random((SInt32)appTimer.GetSeconds());
    Random(iRandom);
    return iResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BF7D0 XB1.2.1 0x82338838 PC1.2 0x005BF710 PC1.1 0x005B0AB0 PC1.0 0x005B0DD0 XB1.0 ?.
void PersuasionMenu::InitWheel()
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::ePersuasionMenu);
    if (!ptile)
        return;
    PersuasionMenu* pme = (PersuasionMenu*)ptile->GetMenu();
    if (!pme)
        return;
    for (SInt32 i = 0; i < 4; i++)
    {
        Tile* pDimmer = pme->Persuasion.Wedges[i].pDimmer;
        pme->Persuasion.Wedges[i].iPointPercentage = -1;
        pme->Persuasion.Wedges[i].eReaction = REACTION_NONE;
        pme->Persuasion.Wedges[i].bPicked = false;
        pDimmer->Set(Tile::eAlpha, 0.0f);
        switch (i)
        {
        case 0:
            pme->Persuasion.Wedges[i].ePersuade = PERSUADE_ADMIRE;
            break;
        case 1:
            pme->Persuasion.Wedges[i].ePersuade = PERSUADE_JOKE;
            break;
        case 2:
            pme->Persuasion.Wedges[i].ePersuade = PERSUADE_BULLY;
            break;
        case 3:
            pme->Persuasion.Wedges[i].ePersuade = PERSUADE_BOAST;
            break;
        }
    }
    SInt32 iScore = 100;
    for (SInt32 iCount = 4; iCount; iCount--)
    {
        SInt32 iChoice = GetRandom() & 3;
        SInt32 iNextWedge = 0;
        while (iChoice >= 0)
        {
            iNextWedge++;
            if (iNextWedge > 3)
                iNextWedge = 0;
            if (pme->Persuasion.Wedges[iNextWedge].iPointPercentage == -1)
                iChoice--;
        }
        pme->Persuasion.Wedges[iNextWedge].iPointPercentage = iScore;
        iScore -= 25;
    }
    pme->CalculatePersuasionReactions();
    for (SInt32 i = 0; i < 4; i++)
    {
        SInt32 iValue;
        Tile* pGradient;
        switch (pme->Persuasion.Wedges[i].iPointPercentage)
        {
        case 25:
            iValue = pme->Persuasion.Wedges[i].ePersuade + 1;
            pGradient = pme->pGradient25;
            break;
        case 50:
            iValue = pme->Persuasion.Wedges[i].ePersuade + 1;
            pGradient = pme->pGradient50;
            break;
        case 75:
            iValue = pme->Persuasion.Wedges[i].ePersuade + 1;
            pGradient = pme->pGradient75;
            break;
        case 100:
            iValue = pme->Persuasion.Wedges[i].ePersuade + 1;
            pGradient = pme->pGradient100;
            break;
        default:
            continue;
        }
        pGradient->Set(Tile::eUser0, (float)iValue);
    }
    DisplayGradients(false);
    pme->Persuasion.iSelectedQuadrant = 0;
    pme->pDoneButton->Set(Tile::eUser1, 2.0f);
    if (!PersuasionMenu::CanBribe())
    {
        Tile* pBribe = pme->pBribeButton;
        pBribe->Set(Tile::eUser1, 1.0f);
    }
    else
    {
        Tile* pBribe = pme->pBribeButton;
        pBribe->Set(Tile::eUser1, 2.0f);
    }
    SInt32 iValue = pPlayer->GetSkillLevel(ActorValue::SPEECHCRAFT);
    if (iValue >= 1)
    {
        Tile* pRotate = pme->pRotateButton;
        pRotate->Set(Tile::eUser3, 2.0f);
        Tile* pRotate2 = pme->pRotateButton;
        pRotate2->Set(Tile::eUser1, 1.0f);
    }
    else
    {
        Tile* pRotate = pme->pRotateButton;
        pRotate->Set(Tile::eUser3, 1.0f);
    }
    SInt32 iMaxAward = GamePlayFormulas::CalculateMaxAward(pme->pSpeaker->GetDisposition((Actor*)pPlayer), pPlayer->GetActorValue(ActorValue::SPEECHCRAFT),
                                    pme->pSpeaker->GetActorValue(ActorValue::SPEECHCRAFT), fPersuasionMod.uValue.f, fPersuasionCurve.uValue.f);
    float fMaxAward = (float)iMaxAward;
    pme->Persuasion.fMaxAward = fMaxAward;
    BSStringT<char> temptext;
    temptext.SPrintF("%i", (SInt32)fMaxAward);
    pme->pMaxAwardText->Set(Tile::eString, temptext.m_data);
    pme->iNPCDisposition = pme->pSpeaker->GetDisposition((Actor*)pPlayer);
    pme->iNPCDispositionChange = 0;
    pme->UpdateGameText(0);
}

// GLOBAL PC1.2.1 0x00B38E58 XB1.2.1 ? PC1.2 0x00B38E58 PC1.1 0x00AF8644 PC1.0 0x00ADF6E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPersuasionReactionLove;
// GLOBAL PC1.2.1 0x00B38E60 XB1.2.1 ? PC1.2 0x00B38E60 PC1.1 0x00AF8688 PC1.0 0x00ADF728 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPersuasionReactionLike;
// GLOBAL PC1.2.1 0x00B38E68 XB1.2.1 ? PC1.2 0x00B38E68 PC1.1 0x00AF7FD0 PC1.0 0x00ADF3B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPersuasionReactionDislike;
// GLOBAL PC1.2.1 0x00B38E70 XB1.2.1 ? PC1.2 0x00B38E70 PC1.1 0x00AF7678 PC1.0 0x00ADEF30 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPersuasionReactionHate;
// GLOBAL PC1.2.1 0x00B38E78 XB1.2.1 ? PC1.2 0x00B38E78 PC1.1 0x00AF7EA8 PC1.0 0x00ADEA40 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPersuasionReactionHatePerk;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BE5C0 XB1.2.1 0x82337C20 PC1.2 0x005BE500 PC1.1 0x005AF810 PC1.0 0x005AFB30 XB1.0 ?.
void PersuasionMenu::RotateEffects(bool bClockwise)
{
    if (!bClockwise)
    {
        SInt32 iTemp = Persuasion.Wedges[0].iPointPercentage;
        for (SInt32 j = 0; j < 3; ++j)
            Persuasion.Wedges[j].iPointPercentage = Persuasion.Wedges[j + 1].iPointPercentage;
        Persuasion.Wedges[3].iPointPercentage = iTemp;
    }
    else
    {
        SInt32 iLast = Persuasion.Wedges[3].iPointPercentage;
        for (SInt32 j = 3; j > 0; --j)
            Persuasion.Wedges[j].iPointPercentage = Persuasion.Wedges[j - 1].iPointPercentage;
        Persuasion.Wedges[0].iPointPercentage = iLast;
    }
    for (UInt32 i = 0; i < 4; ++i)
    {
        switch (Persuasion.Wedges[i].iPointPercentage)
        {
        case 0x19:
            pGradient25->Set(Tile::eUser0, (float)(Persuasion.Wedges[i].ePersuade + 1));
            break;
        case 0x32:
            pGradient50->Set(Tile::eUser0, (float)(Persuasion.Wedges[i].ePersuade + 1));
            break;
        case 0x4B:
            pGradient75->Set(Tile::eUser0, (float)(Persuasion.Wedges[i].ePersuade + 1));
            break;
        case 0x64:
            pGradient100->Set(Tile::eUser0, (float)(Persuasion.Wedges[i].ePersuade + 1));
            break;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BEA10 XB1.2.1 ? PC1.2 0x005BE950 PC1.1 0x005AFC10 PC1.0 0x005AFF30 XB1.0 ?.
void PersuasionMenu::TryClose()
{
    if (pDoneButton->GetFloat(Tile::eUser1) == 2.0f)
        Close();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BEA40 XB1.2.1 0x82339610 PC1.2 0x005BE980 PC1.1 0x005AFC40 PC1.0 0x005AFF60 XB1.0 ?.
void PersuasionMenu::TryRotate()
{
    if (pRotateButton->GetFloat(Tile::eUser1) == 2.0f)
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_SPEECH_ROTATE);
        RotateEffects(1);
        pRotateButton->Set(Tile::eUser1, 1.0f);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BE800 XB1.2.1 0x82337FA0 PC1.2 0x005BE740 PC1.1 0x005AFA40 PC1.0 0x005AFD60 XB1.0 ?.
void PersuasionMenu::OnQuadrantHovered()
{
    Tile* pTile = pGradientPiece;
    if (!pTile)
        return;
    switch (Persuasion.iCurrentQuadrant)
    {
    case 0:
        pTile->Set(Tile::eUser0, 1.0f);
        break;
    case 1:
        pTile->Set(Tile::eUser0, 2.0f);
        break;
    case 2:
        pTile->Set(Tile::eUser0, 3.0f);
        break;
    case 3:
        pTile->Set(Tile::eUser0, 4.0f);
        break;
    }
    pTile->UpdateChildren(false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BE780 XB1.2.1 0x82337E88 PC1.2 0x005BE6C0 PC1.1 0x005AF9C0 PC1.0 0x005AFCE0 XB1.0 ?.
float PersuasionMenu::GetReactionEffect(REACTION eReaction)
{
    switch (eReaction)
    {
    case REACTION_LOVE:
        return fPersuasionReactionLove.uValue.f;
    case REACTION_LIKE:
        return fPersuasionReactionLike.uValue.f;
    case REACTION_DISLIKE:
        return fPersuasionReactionDislike.uValue.f;
    case REACTION_HATE:
        if (pPlayer->GetSkillLevel((ActorValue::Index)ActorValue::SPEECHCRAFT) == 3 || pPlayer->GetSkillLevel(ActorValue::SPEECHCRAFT) == SkillLevel::MASTER)
            return fPersuasionReactionHatePerk.uValue.f;
        return *fPersuasionReactionHate.GetFloatPtr();
    }
    return 0.0f;
}

// Shuffles the four persuasion wheel slots for a seed (GamePlayFormulas.cpp).

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BE380 XB1.2.1 0x8229CE98 PC1.2 0x005BE2C0 PC1.1 0x005AF790 PC1.0 0x005AFAB0 XB1.0 ?.
void PersuasionMenu::CalculatePersuasionReactions()
{
    if (!pSpeaker)
        return;
    SInt32 iSlot0;
    SInt32 iSlot1;
    SInt32 iSlot2;
    SInt32 iSlot3;
    GamePlayFormulas::CalculateReactions(pSpeaker->GetFormID(), iSlot0, iSlot1, iSlot2, iSlot3);
    Persuasion.Wedges[iSlot0 - 1].eReaction = REACTION_LOVE;
    Persuasion.Wedges[iSlot1 - 1].eReaction = REACTION_LIKE;
    Persuasion.Wedges[iSlot2 - 1].eReaction = REACTION_DISLIKE;
    Persuasion.Wedges[iSlot3 - 1].eReaction = REACTION_HATE;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BEA90 XB1.2.1 0x82339AE0 PC1.2 0x005BE9D0 PC1.1 0x005AFC90 PC1.0 0x005AFFB0 XB1.0 ?.
void PersuasionMenu::DisplayGradients(bool abDisplay)
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::ePersuasionMenu);
    if (!ptile)
        return;
    PersuasionMenu* pme = (PersuasionMenu*)ptile->GetMenu();
    if (!pme)
        return;
    UInt32 uiCur = pme->pGradient25->GetFloat(Tile::eVisible) == 2.0f ? 1 : 0;
    if (abDisplay != uiCur)
    {
        float fValue = (float)(SInt32)(abDisplay == 1 ? 2 : 1);
        pme->pGradient25->Set(Tile::eVisible, fValue);
        pme->pGradient50->Set(Tile::eVisible, fValue);
        pme->pGradient75->Set(Tile::eVisible, fValue);
        pme->pGradient100->Set(Tile::eVisible, fValue);
    }
}

extern SettingT<GameSettingCollection> iPersuasionMaxDisp;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BF470 XB1.2.1 0x823382E0 PC1.2 0x005BF3B0 PC1.1 0x005B0780 PC1.0 0x005B0AA0 XB1.0 ?.
void PersuasionMenu::Bribe()
{
    if (PersuasionMenu::CanBribe())
    {
        ExtraDataList* pList = pSpeaker->GetExtra();
        pList->SetPersuasionPercentageExtra(0.0f, appCalendar.GetHour(), appCalendar.GetDay(), appCalendar.GetMonth());
        float fCostCurve = fBribeCostCurve.uValue.f;
        float fLevelMult = fBribeNPCLevelMult.uValue.f;
        float fScale = fBribeScale.uValue.f;
        SInt32 iMax = iBribeAmountMax.uValue.i;
        SInt32 iBribeGold = GamePlayFormulas::CalculateBribeAmount(fScale, pPlayer->GetLevel(), pSpeaker->GetLevel(),
            fLevelMult, iMax, fCostCurve, pPlayer->GetActorValue(ActorValue::SPEECHCRAFT),
            pSpeaker->GetActorValue(ActorValue::SPEECHCRAFT), fBribeSpeechcraftMult.uValue.f);
        if (pPlayer->GetSkillLevel(ActorValue::SPEECHCRAFT) == SkillLevel::MASTER)
            iBribeGold = (SInt32)(iBribeGold * 0.5f);
        float fCurve = fBribeCurve.uValue.f;
        SInt32 iBribeDisposition = GamePlayFormulas::CalculateBribeDisposition(pSpeaker->GetDisposition((Actor*)pPlayer), fCurve,
            pSpeaker->GetActorValue((ActorValue::Index)ActorValue::RESPONSIBILITY), pPlayer->GetActorValue(ActorValue::SPEECHCRAFT), pSpeaker->GetActorValue(ActorValue::SPEECHCRAFT));
        pSpeaker->ModifyDispositionTowardActor((Actor*)pPlayer, (float)iBribeDisposition);
        idipchange = iBribeDisposition;
        itotaldipchange += iBribeDisposition;
        InventoryChanges* pinventory = pPlayer->GetExtra()->GetContainerChanges();
        pinventory->RemoveGold(pPlayer, iBribeGold, 0);
        TESBoundObject* pgold = (TESBoundObject*)pDataHandler->LookupForm(0xF);
        pSpeaker->AddObjecttoContainer(pgold, 0, iBribeGold);
        VerbalResponse(PERSUADE_BRIBE, 0);
        UpdateGameText(1);
        InterfaceManager::PlayMenuSound(MENU_SOUND_GOLD);
    }
    BSStringT<char> temp_text;
    temp_text.SPrintF("%i", pSpeaker->GetDisposition((Actor*)pPlayer));
    Tile* pNumber = pDispositionNumber;
    pNumber->Set(Tile::eString, temp_text.m_data);
    if (!PersuasionMenu::CanBribe())
    {
        Tile* pButton = pBribeButton;
        pButton->Set(Tile::eUser1, 1.0f);
    }
}

// Refreshes the disposition, bribe cost and wheel state of the open persuasion menu.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005BF170 XB1.2.1 0x82338F98 PC1.2 0x005BF0B0 PC1.1 0x005B04C0 PC1.0 0x005B07E0 XB1.0 ?.
void PersuasionMenu::UpdateGameText(bool abJustBribeText)
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::ePersuasionMenu);
    if (!ptile)
        return;
    PersuasionMenu* pme = (PersuasionMenu*)ptile->GetMenu();
    if (!pme)
        return;
    BSStringT<char> temp_text;
    temp_text.SPrintF("%i", pme->pSpeaker->GetDisposition((Actor*)pPlayer));
    pme->pDispositionNumber->Set(Tile::eString, temp_text.m_data);
    float fCostCurve = fBribeCostCurve.uValue.f;
    float fLevelMult = fBribeNPCLevelMult.uValue.f;
    float fScale = fBribeScale.uValue.f;
    SInt32 iMax = iBribeAmountMax.uValue.i;
    SInt32 iBribeGold = GamePlayFormulas::CalculateBribeAmount(fScale, pPlayer->GetLevel(), pme->pSpeaker->GetLevel(),
        fLevelMult, iMax, fCostCurve, pPlayer->GetActorValue(ActorValue::SPEECHCRAFT),
        pme->pSpeaker->GetActorValue(ActorValue::SPEECHCRAFT), fBribeSpeechcraftMult.uValue.f);
    if (pPlayer->GetSkillLevel(ActorValue::SPEECHCRAFT) == SkillLevel::MASTER)
        iBribeGold = (SInt32)(iBribeGold * 0.5f);
    float fCurve = fBribeCurve.uValue.f;
    SInt32 iBribeDisposition = GamePlayFormulas::CalculateBribeDisposition(pme->pSpeaker->GetDisposition((Actor*)pPlayer), fCurve,
        pme->pSpeaker->GetActorValue((ActorValue::Index)ActorValue::RESPONSIBILITY), pPlayer->GetActorValue(ActorValue::SPEECHCRAFT), pme->pSpeaker->GetActorValue(ActorValue::SPEECHCRAFT));
    pme->pBribeText->Set(Tile::eUser0, (float)iBribeGold);
    Tile* pBribe = pme->pBribeText;
    pBribe->Set(Tile::eUser1, (float)iBribeDisposition);
    pme->pNPCName->Set(Tile::eString, pme->pSpeaker->GetFullName());
    Tile* pBribe2 = pme->pBribeText;
    if (iBribeDisposition > 0)
        pBribe2->Set(Tile::eAlpha, 255.0f);
    else
        pBribe2->Set(Tile::eAlpha, 0.0f);
    if (!abJustBribeText)
    {
        pme->ePersuasionState = PersuasionMenu::PERSUASION_CANT_PLAY;
        if (!pme->CanPersuade())
        {
            Tile* pMax = pme->pMaxAwardText;
            pMax->Set(Tile::eAlpha, 0.0f);
            Tile* pCant = pme->pCantPersuadeText;
            pCant->Set(Tile::eAlpha, 255.0f);
            Tile* pStart = pme->pStartButton;
            pStart->Set(Tile::eVisible, 1.0f);
            DisplayGradients(false);
            pme->pDoneButton->Set(Tile::eUser1, 2.0f);
            pme->ePersuasionState = PersuasionMenu::PERSUASION_CANT_PLAY;
        }
        else
        {
            Tile* pMax = pme->pMaxAwardText;
            pMax->Set(Tile::eAlpha, 0.0f);
            Tile* pCant = pme->pCantPersuadeText;
            pCant->Set(Tile::eAlpha, 0.0f);
            pme->ePersuasionState = PersuasionMenu::PERSUASION_CAN_PLAY;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BFB90 XB1.2.1 0x823396C8 PC1.2 0x005BFAD0 PC1.1 0x005B0E20 PC1.0 0x005B1140 XB1.0 ?.
void PersuasionMenu::TrySelect(SInt32 quadrant)
{
    if (ePersuasionState == PersuasionMenu::PERSUASION_PLAYING)
    {
        if (quadrant >= 0)
            Persuasion.iCurrentQuadrant = quadrant;
        else
        {
            InterfaceManager* pin = InterfaceManager::Instance(false, true);
            SInt32 icursorx = pin->GetCursorX();
            SInt32 icursory = pin->GetCursorY();
            NiPoint3 pointCursor;
            pointCursor.x = (float)icursorx;
            pointCursor.y = (float)icursory;
            pointCursor.z = 0.0f;
            NiPoint3 pointCenter;
            pointCenter.x = (float)iCircleCenterX;
            pointCenter.y = (float)iCircleCenterY;
            pointCenter.z = 0.0f;
            Persuasion.iCurrentQuadrant = GetQuadrant(pointCursor);
            float distance = (pointCenter - pointCursor).Length();
            if (distance > iRadiusCircle || distance < iRadiusMiddleCircle)
                return;
        }
        if (Persuasion.Wedges[Persuasion.iCurrentQuadrant].bPicked == 1)
            return;
        InterfaceManager::PlayMenuSound(MENU_SOUND_SPEECH_ROTATE);
        if (!Persuasion.Wedges[Persuasion.iCurrentQuadrant].bPicked)
        {
            Persuasion.Wedges[Persuasion.iCurrentQuadrant].bPicked = 1;
            SInt32 idispochange = (SInt32)(GetReactionEffect(Persuasion.Wedges[Persuasion.iCurrentQuadrant].eReaction) / 100.0f
                * (Persuasion.Wedges[Persuasion.iCurrentQuadrant].iPointPercentage / 100.0f * Persuasion.fMaxAward));
            pSpeaker->ModifyDispositionTowardActor((Actor*)pPlayer, (float)idispochange);
            itotaldipchange += idispochange;
            BSStringT<char> temp_text;
            temp_text.SPrintF("%i", pSpeaker->GetDisposition((Actor*)pPlayer));
            pDispositionNumber->Set(Tile::eString, temp_text.m_data);
            RotateEffects(true);
        }
        if (Persuasion.Wedges[Persuasion.iCurrentQuadrant].eReaction == REACTION_HATE)
            VerbalResponse(Persuasion.Wedges[Persuasion.iCurrentQuadrant].ePersuade, 1);
        else if (Persuasion.Wedges[Persuasion.iCurrentQuadrant].eReaction == REACTION_LOVE)
            VerbalResponse(Persuasion.Wedges[Persuasion.iCurrentQuadrant].ePersuade, 2);
        else if (Persuasion.Wedges[Persuasion.iCurrentQuadrant].eReaction == REACTION_DISLIKE)
            VerbalResponse(Persuasion.Wedges[Persuasion.iCurrentQuadrant].ePersuade, 3);
        else
            VerbalResponse(Persuasion.Wedges[Persuasion.iCurrentQuadrant].ePersuade, 4);
        if (Persuasion.Wedges[Persuasion.iCurrentQuadrant].ePersuade == PERSUADE_JOKE)
            pPlayer->IncMiscStat(PlayerCharacter::MSL_JOKES_TOLD, 1);
        bool bAll = true;
        for (SInt32 i = 0; i < 4; i++)
        {
            if (!Persuasion.Wedges[i].bPicked)
                bAll = false;
        }
        if (bAll == true)
        {
            if (iNPCDispositionChange || iNPCDisposition != (UInt32)pSpeaker->GetDisposition((Actor*)pPlayer))
                pPlayer->UseSkill(ActorValue::SPEECHCRAFT, SA_PERSUASION, 0.0f);
            pDoneButton->Set(Tile::eUser1, 2.0f);
            pStartButton->Set(Tile::eVisible, 2.0f);
            pRotateButton->Set(Tile::eUser1, 1.0f);
            InitWheel();
        }
    }
    else if (this->ePersuasionState == PersuasionMenu::PERSUASION_CAN_PLAY)
    {
        Persuasion.bGamePlayed = 1;
        pStartButton->Set(Tile::eVisible, 1.0f);
        DisplayGradients(true);
        pDoneButton->Set(Tile::eUser1, 1.0f);
        Persuasion.iTimer = appTimer.GetTime();
        this->itotaldipchange = 0;
        if (pPlayer->GetSkillLevel(ActorValue::SPEECHCRAFT) == SkillLevel::NOVICE)
            pRotateButton->Set(Tile::eUser1, 1.0f);
        else
            pRotateButton->Set(Tile::eUser1, 2.0f);
        this->ePersuasionState = PersuasionMenu::PERSUASION_PLAYING;
    }
    UpdateGameText(1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BEB70 XB1.2.1 0x82339C90 PC1.2 0x005BEAB0 PC1.1 0x005AFD50 PC1.0 0x005B0070 XB1.0 ?.
bool PersuasionMenu::CanPersuade()
{
    if (Persuasion.fMaxAward < 4.0f && ePersuasionState != PersuasionMenu::PERSUASION_PLAYING)
        return false;
    if (pSpeaker->GetActorBase(true)->GetNoPersuasion())
        return false;
    if (!Interface::IsTopMenuID(Interface::ePersuasionMenu))
        return false;
    if (pSpeaker->GetDisposition(pPlayer) >= 100 && this->ePersuasionState != PersuasionMenu::PERSUASION_PLAYING)
        return false;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float dMax = (pPlayer->GetActorValue((ActorValue::Index)ActorValue::SPEECHCRAFT) - (float)pSpeaker->GetActorValue(ActorValue::SPEECHCRAFT)) * 0.5f + iPersuasionMaxDisp.uValue.i;
#else
    double dMax = (pPlayer->GetActorValue((ActorValue::Index)ActorValue::SPEECHCRAFT) - (double)pSpeaker->GetActorValue(ActorValue::SPEECHCRAFT)) * 0.5 + iPersuasionMaxDisp.uValue.i;
#endif
    if (pSpeaker->GetDisposition(pPlayer) > dMax && this->ePersuasionState != PersuasionMenu::PERSUASION_PLAYING)
        return false;
    return true;
}

// Wedge under a screen position: 0 bottom, 1 right, 2 top, 3 left.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BE6F0 XB1.2.1 ? PC1.2 0x005BE630 PC1.1 0x005AF940 PC1.0 0x005AFC60 XB1.0 ?.
SInt32 PersuasionMenu::GetQuadrant(NiPoint3 apos)
{
    apos.x -= iCircleCenterX;
    apos.y -= iCircleCenterY;
    apos.x = atan2(apos.y, apos.x);
    SInt32 iAngle = (SInt32)(apos.x * 57.2957763671875f);
    if (iAngle < 1)
        iAngle = (SInt32)(iAngle + 360.0f);
    if (iAngle >= 315 || iAngle < 45)
        return 1;
    if (iAngle < 135)
        return 2;
    return iAngle >= 225 ? 0 : 3;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0059DA30 XB1.2.1 ? PC1.2 0x005BE140 PC1.1 F0x00590420 PC1.0 F0x00590620 XB1.0 ?.
void PersuasionMenu::DoDownClick(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    int x = (int)(InterfaceManager::GetScreenWidth() * 0.5 + pim->sRealCursorPos.x);
    pim->SetCursorOffsetX((int)(apTarget->GetRealX() - x));
    int y = (int)pim->sRealCursorPos.z;
    pim->SetCursorOffsetY((int)(apTarget->GetRealY() - y));
    pim->SetTarget(apTarget);
    pim->SetTargetID(aiID);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C01D0 XB1.2.1 0x82336980 PC1.2 0x005C0110 PC1.1 0x005B13E0 PC1.0 0x005B1700 XB1.0 ?.
Tile* PersuasionMenu::Create(Actor* apSpeaker)
{
    if (!apSpeaker)
        return 0;
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::ePersuasionMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile("Data\\Menus\\dialog\\persuasion_menu.xml");
    PersuasionMenu* pme = (PersuasionMenu*)ptile->GetMenu();
    if (!pme)
        return 0;
    if (pme->GetClass() == 0x40A)
    {
        pme->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        pme->pSpeaker = apSpeaker;
        pme->iRadiusCircle = (SInt32)pme->pGradientPiece->GetFloat(Tile::eUser7);
        pme->iCircleCenterX = (SInt32)pme->pGradientPiece->GetFloat(Tile::eUser8);
        pme->iCircleCenterY = (SInt32)pme->pGradientPiece->GetFloat(Tile::eUser9);
        pme->iRadiusMiddleCircle = (SInt32)pme->pGradientPiece->GetFloat(Tile::eUser6);
        pme->pDoneButton->Set(Tile::eUser1, 1.0f);
        pme->Persuasion.iCurrentQuadrant = 0;
        TESTopic* topic = TESTopic::GetTopic(DT_PERSUASION, 0x25);
        DialogueItem* item = topic->CreateDialogueItem(pme->pSpeaker, pPlayer, 0, 0);
        if (item)
        {
            item->FirstResponse();
            DialogueResponse* response = item->GetCurrentResponse();
            if (response)
            {
                pme->pSpeaker->GetFaceAnimationData()->SetDisregardDisposition(0);
                pme->pSpeaker->ePersuasionEmotion = DIALOGUE_EMOTION_COUNT;
                pme->pSpeaker->UpdateActorInDialogue(appTimer.GetSeconds(), response);
                if (bDialogueSubtitles.uValue.b)
                    Interface::ShowText(response->GetText().String(), pme->pSpeaker->GetCurrentAIProcess()->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE), 0, -1.0f);
            }
            delete item;
        }
        pme->Persuasion.bGamePlayed = 0;
        PersuasionMenu::InitWheel();
        pme->PrepForVisibility(0);
        return ptile;
    }
    if (pme->GetMenuTile())
        delete pme;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void BSFaceGenAnimationData::SetDisregardDisposition(bool aDisregardDisposition)
{
    bDisregardDisposition = aDisregardDisposition;
}

#if defined(XENON) || defined(VIBLIVION_SDL)
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x823393C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool PersuasionMenu::DoGamepad(Interface::enumGamepadButtons aeButton, float afValue)
{
    if (!Interface::IsTopMenuID(Interface::ePersuasionMenu))
        return false;
    Controls* pcontrols = appMain->GetControls();
    switch (aeButton)
    {
    case Interface::eButtonA:
        TrySelect(Persuasion.iCurrentQuadrant);
        return true;
    case Interface::eButtonB:
        TryClose();
        return true;
    case Interface::eButtonX:
        TryRotate();
        return true;
    case Interface::eButtonY:
        Bribe();
        return true;
    case Interface::eButtonDPadUp:
        Persuasion.iCurrentQuadrant = 0;
        OnQuadrantHovered();
        return true;
    case Interface::eButtonDPadRight:
        Persuasion.iCurrentQuadrant = 1;
        OnQuadrantHovered();
        return true;
    case Interface::eButtonDPadDown:
        Persuasion.iCurrentQuadrant = 2;
        OnQuadrantHovered();
        return true;
    case Interface::eButtonDPadLeft:
        Persuasion.iCurrentQuadrant = 3;
        OnQuadrantHovered();
        return true;
    }
    SInt32 iX = 0;
    SInt32 iY = 0;
    pcontrols->GetStickAxes(1, &iX, &iY);
    iY = -iY;
    if (abs(iX) && abs(iX) > abs(iY))
    {
        Persuasion.iCurrentQuadrant = iX > 0 ? 1 : 3;
        OnQuadrantHovered();
    }
    else if (abs(iY) && abs(iY) > abs(iX))
    {
        Persuasion.iCurrentQuadrant = iY > 0 ? 2 : 0;
        OnQuadrantHovered();
    }
    return false;
}
#endif
