// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/AlchemyMenu.cpp).
#include "Oblivion/AI/PlayerCharacter.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESTopic.h"
#include "Types.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/TESObjectREFR.h"

// FUNCTION PC1.2.1 0x00593050 XB1.2.1 0x822F5C58 PC1.2 0x00592FB0 PC1.1 0x005863B0 PC1.0 0x00586560 XB1.0 ?.
AlchemyMenu::AlchemyMenu()
{
    pNameBackground = 0;
    pNameText = 0;
    pMorterIcon = 0;
    pAlembicIcon = 0;
    pCalcinatorIcon = 0;
    pRetortIcon = 0;
    for (UInt32 i = 0; i < 4; i++)
    {
        pIngredient[i] = 0;
        pIngredientItem[i] = 0;
        pIngredientIcon[i] = 0;
    }
    pEffectList = 0;
    pFocus = 0;
    pCreateButton = 0;
    pExitButton = 0;
    pScrollBar = 0;
    pScrollMarker = 0;
    pMortor = 0;
    pAlembic = 0;
    pCalcinator = 0;
    pRetort = 0;
    pLastFocus = 0;
    cDelayFocusHide = (char)0xFF;
    fScrollOffset = 0.0f;
    pNewPotion = new AlchemyItem;
    fPotionChance = 0.0f;
    fWeight = 0.0f;
    iNumIngredients = 0;
    cNameEntry = 0;
    pNameTextField = new EditableTextField;
}

// FUNCTION PC1.2.1 0x005936F0 XB1.2.1 0x822F5E18 PC1.2 0x00593650 PC1.1 0x005865F0 PC1.0 0x005867A0 XB1.0 ?.

extern SettingT<GameSettingCollection> sNamePotion;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00593AF0 XB1.2.1 0x822F6980 PC1.2 0x00593A50 PC1.1 0x005869E0 PC1.0 0x00586B90 XB1.0 ?.
void AlchemyMenu::DoIdle()
{
#ifdef XENON
    if (!kKeyboard.IsActive())
    {
        const char* pText = kKeyboard.GetResultText();
        if (pText)
        {
            if (!kKeyboard.WasCancelled() && *pText)
            {
                pNameTextField->SetText(pText);
                UpdateName();
                cNameEntry = 2;
            }
            kKeyboard.Release();
        }
    }
#else
    if (pNameTextField->EditingText())
    {
        pNameTextField->BlinkCursor();
        UpdateName();
    }
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005934D0 XB1.2.1 0x822F6A38 PC1.2 0x00593430 PC1.1 0x00586130 PC1.0 0x005862E0 XB1.0 ?.
void AlchemyMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    pFocus->Set(Tile::eVisible, 1.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005934F0 XB1.2.1 0x822F82D8 PC1.2 0x00593450 PC1.1 0x00586150 PC1.0 0x00586300 XB1.0 ?.
void AlchemyMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0xC)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        int v = pim->GetCursorY();
        float imarker = ((fScrollOffset + v) - pScrollMarker->GetRealY()) / this->pScrollMarker->GetFloat(Tile::eUser8);
        pScrollMarker->Set(Tile::eUser9, -1000000000.0f);
        pScrollMarker->Set(Tile::eUser9, (float)(int)imarker);
        pScrollMarker->Set(Tile::eUser9, 0.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005935C0 XB1.2.1 0x822F85B0 PC1.2 0x00593520 PC1.1 0x00586210 PC1.0 0x005863C0 XB1.0 ?.
void AlchemyMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    Tile* ptargetscroll = pScrollBar;
    Tile* scrollBar = pScrollMarker;
    if (ptargetscroll)
    {
        SInt32 iold_y = (SInt32)ptargetscroll->GetFloat(Tile::eUser7);
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        SInt32 scroll = (SInt32)pim->GetMouseWheel() / 120;
        scrollBar->Set(Tile::eUser9, (float)-scroll);
        scrollBar->Set(Tile::eUser9, 0.0f);
        if (iold_y != ptargetscroll->GetFloat(Tile::eUser7))
        {
            Tile* ptargetmarker = (Tile*)apTarget;
            DoLeave(aiID, ptargetmarker);
            InterfaceManager::Instance(false, true)->ClearOverTileTarget(false);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00593C90 XB1.2.1 0x822F8C90 PC1.2 0x00593BF0 PC1.1 0x00586B70 PC1.0 0x00586D20 XB1.0 ?.
bool AlchemyMenu::DoKey(SInt32 aikey)
{
    if (pNameTextField->EditingText())
    {
        pNameTextField->HandleKey(aikey);
        UpdateName();
        cNameEntry = 2;
        return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00593710 XB1.2.1 0x822F8CF8 PC1.2 0x00593670 PC1.1 0x00586610 PC1.0 0x005867C0 XB1.0 ?.
void AlchemyMenu::UpdateName()
{
    pNameText->Set(Tile::eString, pNameTextField->GetDisplayText());
    if (pNameTextField->EditingText() || !cNameEntry)
        return;
    if (pNameTextField->GetEnteredText())
    {
        ((AlchemyItem*)pNewPotion)->SetFullName(pNameTextField->GetEnteredText());
        return;
    }
    if (((AlchemyItem*)this->pNewPotion)->GetFullNameLength())
    {
        pNameTextField->SetText(((AlchemyItem*)this->pNewPotion)->GetFullName());
        this->pNameText->Set(Tile::eString, ((AlchemyItem*)this->pNewPotion)->GetFullName());
        return;
    }
    pNameTextField->SetText(sNamePotion.uValue.str);
    this->pNameText->Set(Tile::eString, sNamePotion.uValue.str);
    cNameEntry = 0;
}

// GLOBAL PC1.2.1 0x00B3B270 XB1.2.1 ? PC1.2 0x00B3B270 PC1.1 0x00AFBAE8 PC1.0 0x00AE2540 XB1.0 ?. Name src: OR PDB
SInt32 AlchemyMenu::iSlot;

// Opens a menu.
#ifdef XENON
extern SettingT<GameSettingCollection> sEntryInstructions1;
extern SettingT<GameSettingCollection> sEntryInstructions2;
extern SettingT<GameSettingCollection> sPotion;
#endif
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00595080 XB1.2.1 0x822F6550 PC1.2 0x00594FE0 PC1.1 0x00587F50 PC1.0 0x00588100 XB1.0 ?.
void AlchemyMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (pNameTextField->EditingText())
    {
        pNameTextField->SetEditing(0);
        UpdateName();
    }
    else if (aiID == 2 || aiID == 3)
    {
#ifdef XENON
        // The Xbox takes the potion name from the on-screen keyboard; DoIdle collects the result.
        BSStringT<char> text;
        text.SPrintF("%s %s %s", sEntryInstructions1.uValue.str, sPotion.uValue.str, sEntryInstructions2.uValue.str);
        kKeyboard.Activate(31, !cNameEntry ? 0 : pNameText->GetString(Tile::eString), text.m_data);
#else
        ReadyTextField();
        UpdateName();
#endif
    }
    switch (aiID)
    {
    case 15:
        Close();
        break;
    case 14:
        CreatePotion();
        break;
    case 8:
        AlchemyMenu::iSlot = 0;
        RepairMenu::Create(ALCHEMY_SELECT, 0, 0, 0);
        break;
    case 9:
        AlchemyMenu::iSlot = 1;
        RepairMenu::Create(ALCHEMY_SELECT, 0, 0, 0);
        break;
    case 10:
        AlchemyMenu::iSlot = 2;
        RepairMenu::Create(ALCHEMY_SELECT, 0, 0, 0);
        break;
    case 11:
        AlchemyMenu::iSlot = 3;
        RepairMenu::Create(ALCHEMY_SELECT, 0, 0, 0);
        break;
    }
}

// GLOBAL PC1.2.1 0x00B388F8 XB1.2.1 ? PC1.2 0x00B388F8 PC1.1 0x00AF863C PC1.0 0x00ADF6D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sAddIngredient;

// FUNCTION PC1.2.1 0x005931C0 XB1.2.1 0x822F5E78 PC1.2 0x00593120 PC1.1 0x00586510 PC1.0 0x005866C0 XB1.0 ?.
AlchemyMenu::~AlchemyMenu()
{
    if (pNewPotion)
        delete this->pNewPotion;
    delete pNameTextField;
    for (UInt32 i = 0; i < 4; i++)
        delete (ItemChange*)pIngredientItem[i];
    selectedItemEffects.RemoveAll();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00592E80 XB1.2.1 0x822F6438 PC1.2 0x00592DE0 PC1.1 0x00585EC0 PC1.0 0x00586070 XB1.0 ?.
void AlchemyMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 2:
        pNameBackground = apTile;
        break;
    case 3:
        pNameText = apTile;
        break;
    case 4:
        pMorterIcon = apTile;
        break;
    case 5:
        pAlembicIcon = apTile;
        break;
    case 6:
        pCalcinatorIcon = apTile;
        break;
    case 7:
        pRetortIcon = apTile;
        break;
    case 8:
        pIngredient[0] = apTile;
        break;
    case 9:
        pIngredient[1] = apTile;
        break;
    case 10:
        pIngredient[2] = apTile;
        break;
    case 11:
        pIngredient[3] = apTile;
        break;
    case 12:
        pEffectList = apTile;
        break;
    case 13:
        pFocus = apTile;
        break;
    case 14:
        pCreateButton = apTile;
        break;
    case 15:
        pExitButton = apTile;
        break;
    case 16:
        pScrollBar = apTile;
        break;
    case 17:
        pScrollMarker = apTile;
        break;
    case 18:
        pIngredientIcon[0] = apTile;
        break;
    case 19:
        pIngredientIcon[1] = apTile;
        break;
    case 20:
        pIngredientIcon[2] = apTile;
        break;
    case 21:
        pIngredientIcon[3] = apTile;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00593370 XB1.2.1 0x822F66E8 PC1.2 0x005932D0 PC1.1 0x00585FF0 PC1.0 0x005861A0 XB1.0 ?.
void AlchemyMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (!apTarget)
        return;
    if (((SInt32)aiID >= 8 && (SInt32)aiID <= 0xB) || aiID == 2)
    {
        pLastFocus = 0;
        if (!pFocus)
            return;
        SInt32 iinset = (SInt32)apTarget->GetFloat(Tile::eFocusInset);
        this->pFocus->Set(Tile::eDepth, (float)(apTarget->GetRealDepth() - this->pFocus->GetFloat(Tile::eUser15)));
        pFocus->Set(Tile::eWidth, apTarget->GetFloat(Tile::eWidth));
        pFocus->Set(Tile::eHeight, apTarget->GetFloat(Tile::eHeight));
        float fOffset = (float)iinset;
        pFocus->Set(Tile::eX, apTarget->GetRealX() + fOffset);
        pFocus->Set(Tile::eY, apTarget->GetRealY() + fOffset);
        pFocus->Set(Tile::eVisible, 2.0f);
        this->pLastFocus = apTarget;
    }
    else if (pFocus)
        pFocus->Set(Tile::eVisible, 1.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00593B20 XB1.2.1 0x822F8430 PC1.2 0x00593A80 PC1.1 0x00586A10 PC1.0 0x00586BC0 XB1.0 ?.
void AlchemyMenu::AddEffecttoList(EffectItem* apEffect, SInt32 aiIndex)
{
    Tile* pparent = pEffectList;
    BSStringT<char> xtemplate_name("effect_template");
    Tile* pnew = RenderTemplate(pparent, xtemplate_name.m_data, 0);
    if (pnew)
    {
        pnew->Set(Tile::eUser0, (float)aiIndex);
        pnew->Set(Tile::eUser3, apEffect->GetEffectString(static_cast<AlchemyItem*>(pNewPotion), 1.0f).String());
        pnew->SetName(apEffect->GetEffectName());
        EffectSetting* pSetting = apEffect->GetEffectSetting();
        const char* icon = pSetting->TextureName.String() ? pSetting->TextureName.m_data : "";
        char picon[0x104];
        sprintf(picon, "%s\\%s", "Icons", icon);
        pnew->Set(Tile::eUser1, picon);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00594F00 XB1.2.1 0x822F8A88 PC1.2 0x00594E60 PC1.1 0x00587DD0 PC1.0 0x00587F80 XB1.0 ?.
void AlchemyMenu::UpdateIngredient(bool abFullUpdate)
{
    float fTotalWeight = 0.0f;
    fWeight = 0.0f;
    iNumIngredients = 0;
    for (SInt32 i = 0; i < 4; i++)
    {
        if (pIngredientItem[i])
        {
            this->iNumIngredients++;
            fTotalWeight += TESWeightForm::GetFormWeight(pIngredientItem[i]->GetContainerObject());
        }
        else
            pIngredientIcon[i]->Set(Tile::eVisible, 1.0f);
    }
    this->fWeight = fTotalWeight / iNumIngredients;
    ItemChange* pItemChange = pIngredientItem[AlchemyMenu::iSlot];
    Tile* pIconTile = pIngredient[AlchemyMenu::iSlot];
    Tile* ptile = pIngredientIcon[AlchemyMenu::iSlot];
    if (pItemChange)
    {
        char picon[260];
        sprintf(picon, "%s\\%s", "Icons", pItemChange->GetIconOne(pPlayer));
        ptile->Set(Tile::eFilename, picon);
        ptile->Set(Tile::eVisible, 2.0f);
        ptile->Set(Tile::eUser0, (float)pItemChange->GetCount());
        pIconTile->Set(Tile::eUser0, pItemChange->GetFullName());
    }
    else
        pIconTile->Set(Tile::eUser0, sAddIngredient.uValue.str);
    if (abFullUpdate)
    {
        if (cNameEntry == 3)
            cNameEntry = 1;
        pIconTile->UpdateTile();
        UpdateListofEffects();
        AlchemyMenu::iSlot = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00592FB0 XB1.2.1 ? PC1.2 0x00592F10 PC1.1 0x005862E0 PC1.0 0x00586490 XB1.0 ?.
void AlchemyMenu::ReadyTextField()
{
    if (!cNameEntry)
        pNameText->Set(Tile::eString, "");
    pNameTextField->SetFont((SInt32)this->pNameText->GetFloat(Tile::eFont));
    pNameTextField->SetMaxSize((SInt32)this->pNameText->GetFloat(Tile::eWrapWidth));
    pNameTextField->SetEditing(1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00593690 XB1.2.1 ? PC1.2 0x005935F0 PC1.1 0x00586350 PC1.0 0x00586500 XB1.0 ?.
bool AlchemyMenu::IsSelected(ItemChange* apItem)
{
    return apItem && ((this->pIngredientItem[0] && this->pIngredientItem[0]->GetContainerObject() == apItem->GetContainerObject())
        || (this->pIngredientItem[1] && this->pIngredientItem[1]->GetContainerObject() == apItem->GetContainerObject())
        || (this->pIngredientItem[2] && this->pIngredientItem[2]->GetContainerObject() == apItem->GetContainerObject())
        || (this->pIngredientItem[3] && this->pIngredientItem[3]->GetContainerObject() == apItem->GetContainerObject()));
}

void CalculatePotionDurationMagnitude(float* apMag, float* apDur, float afCost, float afSkill, int aiCase, bool abHostile,
    float afRetort, float afAlembic, float afCalcinator, bool abNoApparatus);
void CalculatePotionMagnitude(float* apOut, float afDivisor, float afCost, int aiMode, bool abHarmful, float afRetort,
    float afAlembic, float afCalcinator, bool abNoBonus);
extern SettingT<GameSettingCollection> fPotionGoldValueMult;
extern SettingT<GameSettingCollection> sNamePotion;
// GLOBAL PC1.2.1 0x00A2FAA0 XB1.2.1 0x82082D88 PC1.2 0x00A2FAA0 PC1.1 0x009FC6D4 PC1.0 0x009EB534 XB1.0 ?. Name src: inferred
extern const double g_dHalf = 0.5;

// Rebuilds the potion from the chosen ingredients: lists the known effects, collects the effects shared by two
// ingredients (or the first effect of a lone ingredient for a master), works out each effect's duration and
// magnitude from the skill and apparatus, and refreshes the name, value and effect list.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00593CD0 XB1.2.1 0x822F6A78 PC1.2 0x00593C30 PC1.1 0x00586BB0 PC1.0 0x00586D60 XB1.0 ?.
void AlchemyMenu::UpdateListofEffects()
{
    MagicItem* pList[4];
    pList[0] = 0;
    pList[1] = 0;
    pList[2] = 0;
    pList[3] = 0;
    ((AlchemyItem*)pNewPotion)->RemoveAllEffects();
    for (NiTListIterator xelem_vis = ((NiTList<Tile*>&)pEffectList->xChildren).GetHeadPos(); xelem_vis; )
    {
        Tile* pelem = ((NiTList<Tile*>&)pEffectList->xChildren).GetNext(xelem_vis);
        if (pelem)
            delete pelem;
    }
    selectedItemEffects.RemoveAll();
    ((NiTList<Tile*>&)this->pEffectList->xChildren).RemoveAll();
    pEffectList->UpdateTile();
    SInt32 iIngredientCount = 0;
    SInt32 icount = MagicSystem::GetWortcraftEffectCount(pPlayer->GetBaseActorValue(ActorValue::ALCHEMY));
    for (SInt32 i = 0; i < 4; i++)
    {
        if (!pIngredientItem[i])
            continue;
        pList[i] = dynamic_cast<MagicItem*>(pIngredientItem[i]->GetContainerObject());
        iIngredientCount++;
        IngredientItem* pingr = (IngredientItem*)pIngredientItem[i]->GetContainerObject();
        if (!pingr)
            continue;
        UInt32 inumfx = pingr->ItemsInList();
        for (SInt32 j = 0; (UInt32)j < inumfx; j++)
        {
            if (j >= icount)
                break;
            EffectItem* pEffect = pingr->GetEffectItem(j);
            if (!((BSSimpleList<EffectItem*>&)this->selectedItemEffects).IsInList(pEffect))
            {
                pEffect = pingr->GetEffectItem(j);
                if (pEffect)
                    ((BSSimpleList<EffectItem*>&)this->selectedItemEffects).AddHead(pEffect);
            }
        }
    }
    SInt32 iNumEffects = MagicSystem::GetWortcraftEffectCount(pPlayer->GetBaseActorValue(ActorValue::ALCHEMY));
    SInt32 iEffectCount = 0;
    SInt32 iskill = pPlayer->GetSkillLevel(ActorValue::ALCHEMY);
    if (iskill >= 4 && iIngredientCount == 1)
    {
        MagicItem* pMagicEffects = 0;
        for (SInt32 i = 0; i < 4; i++)
        {
            if (pList[i])
            {
                pMagicEffects = pList[i];
                break;
            }
        }
        EffectItem* pEffect = pMagicEffects->GetEffectItem(0);
        if (pEffect)
        {
            ((AlchemyItem*)this->pNewPotion)->AddItem(new EffectItem(pEffect));
            iEffectCount = 1;
        }
    }
    else
    {
        if (pList[0])
        {
            if (pList[1])
            {
                for (SInt32 i = 0; i < iNumEffects; i++)
                {
                    EffectItem* peffect = pList[0]->GetEffectItem(i);
                    for (SInt32 j = 0; j < iNumEffects; j++)
                    {
                        EffectItem* pEffect2 = pList[1]->GetEffectItem(j);
                        if (peffect && pEffect2 && peffect->MatchesEffect(pEffect2))
                        {
                            EffectItem* pNew = new EffectItem(peffect);
                            if (!((AlchemyItem*)this->pNewPotion)->HasEffect(pNew->data.iEffectID, pNew->data.iActorValue))
                            {
                                ((AlchemyItem*)this->pNewPotion)->AddItem(pNew);
                                iEffectCount++;
                            }
                        }
                    }
                }
                if (pList[2])
                    for (SInt32 i = 0; i < iNumEffects; i++)
                    {
                        EffectItem* peffect = pList[1]->GetEffectItem(i);
                        for (SInt32 j = 0; j < iNumEffects; j++)
                        {
                            EffectItem* pEffect2 = pList[2]->GetEffectItem(j);
                            if (peffect && pEffect2 && peffect->MatchesEffect(pEffect2))
                            {
                                EffectItem* pNew = new EffectItem(peffect);
                                if (!((AlchemyItem*)this->pNewPotion)->HasEffect(pNew->data.iEffectID, pNew->data.iActorValue))
                                {
                                    ((AlchemyItem*)this->pNewPotion)->AddItem(pNew);
                                    iEffectCount++;
                                }
                            }
                        }
                    }
                if (pList[3])
                    for (SInt32 i = 0; i < iNumEffects; i++)
                    {
                        EffectItem* peffect = pList[1]->GetEffectItem(i);
                        for (SInt32 j = 0; j < iNumEffects; j++)
                        {
                            EffectItem* pEffect2 = pList[3]->GetEffectItem(j);
                            if (peffect && pEffect2 && peffect->MatchesEffect(pEffect2))
                            {
                                EffectItem* pNew = new EffectItem(peffect);
                                if (!((AlchemyItem*)this->pNewPotion)->HasEffect(pNew->data.iEffectID, pNew->data.iActorValue))
                                {
                                    ((AlchemyItem*)this->pNewPotion)->AddItem(pNew);
                                    iEffectCount++;
                                }
                            }
                        }
                    }
            }
            if (pList[2])
            {
                for (SInt32 i = 0; i < iNumEffects; i++)
                {
                    EffectItem* peffect = pList[0]->GetEffectItem(i);
                    for (SInt32 j = 0; j < iNumEffects; j++)
                    {
                        EffectItem* pEffect2 = pList[2]->GetEffectItem(j);
                        if (peffect && pEffect2 && peffect->MatchesEffect(pEffect2))
                        {
                            EffectItem* pNew = new EffectItem(peffect);
                            if (!((AlchemyItem*)this->pNewPotion)->HasEffect(pNew->data.iEffectID, pNew->data.iActorValue))
                            {
                                ((AlchemyItem*)this->pNewPotion)->AddItem(pNew);
                                iEffectCount++;
                            }
                        }
                    }
                }
                if (pList[3])
                    for (SInt32 i = 0; i < iNumEffects; i++)
                    {
                        EffectItem* peffect = pList[2]->GetEffectItem(i);
                        for (SInt32 j = 0; j < iNumEffects; j++)
                        {
                            EffectItem* pEffect2 = pList[3]->GetEffectItem(j);
                            if (peffect && pEffect2 && peffect->MatchesEffect(pEffect2))
                            {
                                EffectItem* pNew = new EffectItem(peffect);
                                if (!((AlchemyItem*)this->pNewPotion)->HasEffect(pNew->data.iEffectID, pNew->data.iActorValue))
                                {
                                    ((AlchemyItem*)this->pNewPotion)->AddItem(pNew);
                                    iEffectCount++;
                                }
                            }
                        }
                    }
            }
            if (pList[3])
                for (SInt32 i = 0; i < iNumEffects; i++)
                {
                    EffectItem* peffect = pList[0]->GetEffectItem(i);
                    for (SInt32 j = 0; j < iNumEffects; j++)
                    {
                        EffectItem* pEffect2 = pList[3]->GetEffectItem(j);
                        if (peffect && pEffect2 && peffect->MatchesEffect(pEffect2))
                        {
                            EffectItem* pEffect = new EffectItem(peffect);
                            if (!((AlchemyItem*)this->pNewPotion)->HasEffect(pEffect->data.iEffectID, pEffect->data.iActorValue))
                            {
                                ((AlchemyItem*)this->pNewPotion)->AddItem(pEffect);
                                iEffectCount++;
                            }
                        }
                    }
                }
        }
        if (pList[1])
        {
            if (pList[2])
            {
                for (SInt32 i = 0; i < iNumEffects; i++)
                {
                    EffectItem* peffect = pList[1]->GetEffectItem(i);
                    for (SInt32 j = 0; j < iNumEffects; j++)
                    {
                        EffectItem* pEffect2 = pList[2]->GetEffectItem(j);
                        if (peffect && pEffect2 && peffect->MatchesEffect(pEffect2))
                        {
                            EffectItem* pEffect = new EffectItem(peffect);
                            if (!((AlchemyItem*)this->pNewPotion)->HasEffect(pEffect->data.iEffectID, pEffect->data.iActorValue))
                            {
                                ((AlchemyItem*)this->pNewPotion)->AddItem(pEffect);
                                iEffectCount++;
                            }
                        }
                    }
                }
                if (pList[3])
                    for (SInt32 i = 0; i < iNumEffects; i++)
                    {
                        EffectItem* peffect = pList[2]->GetEffectItem(i);
                        for (SInt32 j = 0; j < iNumEffects; j++)
                        {
                            EffectItem* pEffect2 = pList[3]->GetEffectItem(j);
                            if (peffect && pEffect2 && peffect->MatchesEffect(pEffect2))
                            {
                                EffectItem* pEffect = new EffectItem(peffect);
                                if (!((AlchemyItem*)this->pNewPotion)->HasEffect(pEffect->data.iEffectID, pEffect->data.iActorValue))
                                {
                                    ((AlchemyItem*)this->pNewPotion)->AddItem(pEffect);
                                    iEffectCount++;
                                }
                            }
                        }
                    }
            }
            if (pList[3])
                for (SInt32 i = 0; i < iNumEffects; i++)
                {
                    EffectItem* peffect = pList[1]->GetEffectItem(i);
                    for (SInt32 j = 0; j < iNumEffects; j++)
                    {
                        EffectItem* pEffect2 = pList[3]->GetEffectItem(j);
                        if (peffect && pEffect2 && peffect->MatchesEffect(pEffect2))
                        {
                            EffectItem* pEffect = new EffectItem(peffect);
                            if (!((AlchemyItem*)this->pNewPotion)->HasEffect(pEffect->data.iEffectID, pEffect->data.iActorValue))
                            {
                                ((AlchemyItem*)this->pNewPotion)->AddItem(pEffect);
                                iEffectCount++;
                            }
                        }
                    }
                }
        }
        if (pList[2] && pList[3])
            for (SInt32 i = 0; i < iNumEffects; i++)
            {
                EffectItem* peffect = pList[2]->GetEffectItem(i);
                for (SInt32 j = 0; j < iNumEffects; j++)
                {
                    EffectItem* pEffect2 = pList[3]->GetEffectItem(j);
                    if (peffect && pEffect2 && peffect->MatchesEffect(pEffect2))
                    {
                        EffectItem* pEffect = new EffectItem(peffect);
                        if (!((AlchemyItem*)this->pNewPotion)->HasEffect(pEffect->data.iEffectID, pEffect->data.iActorValue))
                        {
                            ((AlchemyItem*)this->pNewPotion)->AddItem(pEffect);
                            iEffectCount++;
                        }
                    }
                }
            }
    }
    float fMortorQuality = (float)TESQualityForm::GetFormQuality(pMortor->GetContainerObject());
    bool bpoison = false;
    float fAlembicQuality = 0.0f;
    float fRetortQuality = 0.0f;
    float fCalcinatorQuality = 0.0f;
    if (((AlchemyItem*)this->pNewPotion)->CanBePoison())
        bpoison = true;
    if (pAlembic)
        fAlembicQuality = (float)TESQualityForm::GetFormQuality(pAlembic->GetContainerObject());
    if (pRetort)
        fRetortQuality = (float)TESQualityForm::GetFormQuality(pRetort->GetContainerObject());
    if (pCalcinator)
        fCalcinatorQuality = (float)TESQualityForm::GetFormQuality(pCalcinator->GetContainerObject());
    SInt32 eSet = 0;
    float fSkill = pPlayer->GetLuckModifiedSkillValue(ActorValue::ALCHEMY);
    fPotionChance = fSkill;
    float fpotionstrength = GamePlayFormulas::CalculatePotionStrength(fMortorQuality, fSkill);
    SInt32 iEffectIndex = 0;
    do
    {
        float fDuration = 1.0f;
        float fMagnitude = 1.0f;
        EffectItem* pEffect = ((AlchemyItem*)this->pNewPotion)->GetEffectItem(iEffectIndex);
        if (pEffect)
        {
            bool bhostil = pEffect->IsHostile();
            EffectSetting* psetting = pEffect->GetEffectSetting();
            if (bhostil)
            {
                if (pAlembic)
                    eSet = (pCalcinator ? 3 : 0) + 2;
                else if (pCalcinator)
                    eSet = 3;
            }
            else if (pRetort)
                eSet = (pCalcinator ? 3 : 0) + 1;
            else if (pCalcinator)
                eSet = 3;
            float basecost = psetting->GetBaseCost();
            if (!psetting->IsFlagSet(EffectSetting::NO_DURATION))
            {
                if (!psetting->IsFlagSet(EffectSetting::NO_MAGNITUDE))
                    CalculatePotionDurationMagnitude(&fMagnitude, &fDuration, basecost, fpotionstrength, eSet, bhostil, fRetortQuality, fAlembicQuality,
                        fCalcinatorQuality, bpoison);
                else
                    GamePlayFormulas::CalculatePotionDuration(fDuration, basecost, fpotionstrength, eSet, bhostil, fRetortQuality, fAlembicQuality, fCalcinatorQuality, bpoison);
            }
            else if (!psetting->IsFlagSet(EffectSetting::NO_MAGNITUDE))
                CalculatePotionMagnitude(&fMagnitude, basecost, fpotionstrength, eSet, bhostil, fRetortQuality, fAlembicQuality, fCalcinatorQuality, bpoison);
            SInt32 iRounded = (SInt32)fDuration;
            iRounded += fDuration - iRounded < g_dHalf ? 0 : 1;
            fDuration = (float)iRounded;
            iRounded = (SInt32)fMagnitude;
            iRounded += fMagnitude - iRounded < g_dHalf ? 0 : 1;
            fMagnitude = (float)iRounded;
            SInt32 iDuration = (SInt32)fDuration;
            pEffect->SetDuration(iDuration < 1 ? 1 : iDuration);
            SInt32 iMagnitude = (SInt32)fMagnitude;
            pEffect->SetMagnitude(iMagnitude < 1 ? 1 : iMagnitude);
            pEffect->SetArea(0);
            AddEffecttoList(pEffect, iEffectIndex);
            if (cNameEntry == 2 || cNameEntry == 3)
                ((AlchemyItem*)this->pNewPotion)->SetFullName(pNameText->GetString(Tile::eString));
            else if (!iEffectIndex)
            {
                char strName[0x40];
                pEffect->GetEffectName(strName);
                pNameTextField->SetText(strName);
                cNameEntry = 1;
                UpdateName();
            }
            pCreateButton->Set(Tile::eUser1, 2.0f);
        }
        else if (!iEffectIndex)
        {
            if (cNameEntry != 2)
            {
                pNameTextField->SetText(sNamePotion.uValue.str);
                UpdateName();
                cNameEntry = 0;
            }
            this->pCreateButton->Set(Tile::eUser1, 1.0f);
            return;
        }
        ((AlchemyItem*)this->pNewPotion)->data.iCostOverride = (SInt32)(fpotionstrength * fPotionGoldValueMult.uValue.f);
        ((AlchemyItem*)this->pNewPotion)->data.iFlags |= 1;
        iEffectIndex++;
    } while (iEffectIndex < iEffectCount);
}

// GLOBAL PC1.2.1 0x00B38900 XB1.2.1 0x82A738CC PC1.2 0x00B38900 PC1.1 0x00AF7D9C PC1.0 0x00ADF030 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNamePotion;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00593810 XB1.2.1 0x822F5F80 PC1.2 0x00593770 PC1.1 0x00586710 PC1.0 0x005868C0 XB1.0 ?.
Tile* AlchemyMenu::Create(ItemChange* apMortor, ItemChange* apAlembic, ItemChange* apCalcinator, ItemChange* apRetort)
{
    char picon[260];
    if (Menu* pold_menu_tile = (Menu*)Tile::GetMenuByClass(Interface::eAlchemyMenu))
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\dialog\\Alchemy.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return 0;
    if (pmenu->GetClass() == 0x410)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        AlchemyMenu* pme = dynamic_cast<AlchemyMenu*>(pmenu);
        if (!pme)
            return 0;
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        pme->pMortor = apMortor;
        pme->pAlembic = apAlembic;
        pme->pCalcinator = apCalcinator;
        pme->pRetort = apRetort;
        RepairMenu::iLastLine = 0;
        if (apMortor)
        {
            sprintf(picon, "%s\\%s", "Icons", apMortor->GetIconOne(pPlayer));
            pme->pMorterIcon->Set(Tile::eFilename, picon);
        }
        if (apAlembic)
        {
            sprintf(picon, "%s\\%s", "Icons", apAlembic->GetIconOne(pPlayer));
            pme->pAlembicIcon->Set(Tile::eFilename, picon);
            pme->pAlembicIcon->Set(Tile::eVisible, 2.0f);
        }
        if (apCalcinator)
        {
            sprintf(picon, "%s\\%s", "Icons", apCalcinator->GetIconOne(pPlayer));
            pme->pCalcinatorIcon->Set(Tile::eFilename, picon);
            pme->pCalcinatorIcon->Set(Tile::eVisible, 2.0f);
        }
        if (apRetort)
        {
            sprintf(picon, "%s\\%s", "Icons", apRetort->GetIconOne(pPlayer));
            pme->pRetortIcon->Set(Tile::eFilename, picon);
            pme->pRetortIcon->Set(Tile::eVisible, 2.0f);
        }
        pme->pNameTextField->SetText(sNamePotion.uValue.str);
        pme->UpdateName();
        pmenu->PrepForVisibility(0);
        return ptile;
    }
    else if (pmenu->GetMenuTile())
        delete pmenu;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005932B0 XB1.2.1 0x822F6348 PC1.2 0x00593210 PC1.1 0x00585E00 PC1.0 0x00585FB0 XB1.0 ?.
void AlchemyMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eAlchemyMenu);
    if (!pTile)
        return;
    AlchemyMenu* pMenu = (AlchemyMenu*)pTile->GetMenu();
    if (!pMenu)
        return;
    pTile->Set(0x1772, 2.0f);
    if (pMenu->pMortor)
        delete pMenu->pMortor;
    if (pMenu->pCalcinator)
        delete pMenu->pCalcinator;
    if (pMenu->pAlembic)
        delete pMenu->pAlembic;
    if (pMenu->pRetort)
        delete pMenu->pRetort;
    pMenu->StartFadeOut();
    if (Interface::GetTopMenuID() == 1)
        Interface::ShowMenus();
}

extern SettingT<GameSettingCollection> sPotionSucceded;

// Finishes the potion being made and resets the apparatus slots.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00594CA0 XB1.2.1 0x822F8758 PC1.2 0x00594C00 PC1.1 0x00587B90 PC1.0 0x00587D40 XB1.0 ?.
void AlchemyMenu::CreatePotion()
{
    pPlayer->UseSkill(ActorValue::ALCHEMY, SA_POTION_CREATION, 0.0f);
    pPlayer->IncMiscStat(PlayerCharacter::MSL_POTIONS_MADE, 1);
    AlchemyItem* pExistingPotion = pDataHandler->DoesPotionMatch((AlchemyItem*)pNewPotion);
#ifdef VIBLIVION_OBSE
    OBSEHooks::ItemCreated(OBSEHooks::kCreated_Potion, pExistingPotion ? (TESForm*)pExistingPotion : (TESForm*)(AlchemyItem*)pNewPotion, !pExistingPotion);
#endif
    if (pExistingPotion)
    {
        pPlayer->AddBoundObjectItem(pExistingPotion, 0, 1);
    }
    else
    {
        pDataHandler->AddFormToDataHandler((AlchemyItem*)this->pNewPotion);
        pSaveLoadGame->AddCreatedBaseObject(this->pNewPotion);
        ((AlchemyItem*)this->pNewPotion)->SetFormWeight(fWeight);
        if (((AlchemyItem*)this->pNewPotion)->CanBePoison())
        {
            ((AlchemyItem*)this->pNewPotion)->SetModel("Clutter\\Potions\\PotionPoison.NIF");
            ((AlchemyItem*)this->pNewPotion)->SetTextureName("Clutter\\Potions\\IconPotionPoison01.dds");
        }
        else
        {
            ((AlchemyItem*)this->pNewPotion)->SetModel("Clutter\\Potions\\Potion01.NIF");
            ((AlchemyItem*)this->pNewPotion)->SetTextureName("Clutter\\Potions\\IconPotion01.dds");
        }
        pPlayer->AddBoundObjectItem(this->pNewPotion, 0, 1);
        this->pNewPotion = new AlchemyItem();
    }
    Interface::ShowText(sPotionSucceded.uValue.str, 0, 1, -1.0f);
    InterfaceManager::PlayMenuSound(MENU_SOUND_POTION_CREATE);
    cNameEntry = 3;
    for (SInt32 iPotionCount = 0; iPotionCount < 4; iPotionCount++)
    {
        if (!pIngredientItem[iPotionCount])
            continue;
        pPlayer->RemoveItem(pIngredientItem[iPotionCount]->GetContainerObject(), 0, 1, 0, 0, 0, 0, 0, 1, 1);
        if (pIngredientItem[iPotionCount]->GetCount() == 1)
        {
            delete pIngredientItem[iPotionCount];
            pIngredientItem[iPotionCount] = 0;
            pIngredient[iPotionCount]->Set(Tile::eUser0, sAddIngredient.uValue.str);
            pIngredientIcon[iPotionCount]->Set(Tile::eVisible, 1.0f);
        }
        else
        {
            pIngredientItem[iPotionCount]->SetCountDelta(pIngredientItem[iPotionCount]->GetCount() - 1);
            pIngredientIcon[iPotionCount]->Set(Tile::eUser0, (float)pIngredientItem[iPotionCount]->GetCount());
        }
    }
    UpdateListofEffects();
}

// GLOBAL PC1.2.1 0x00A2FAA0 XB1.2.1 0x82082D88 PC1.2 0x00A2FAA0 PC1.1 0x009FC6D4 PC1.0 0x009EB534 XB1.0 ?. Name src: inferred
extern const double g_dHalf;
