// Menu calls the game makes into OBSE (xOBSE Hooks_Gameplay buy/sell and sigil stone hooks). Types.h only.
#pragma once
#ifdef VIBLIVION_OBSE

#include "Types.h"

class ContainerMenu;
class TESForm;
class TESObjectREFR;

namespace OBSEHooks
{
    // ContainerMenu::DoClick, a paid sale by the player, before its Script::SetActionFlag(pPlayer, ...).
    void PlayerSold(ContainerMenu* apMenu, TESForm* apItem, UInt32 auiPrice);
    // ContainerMenu::DoClick, a paid purchase by the player, before its Script::SetActionFlag(pact, ...).
    void PlayerBought(ContainerMenu* apMenu, TESForm* apItem, TESObjectREFR* apMerchant, UInt32 auiPrice);
    // SigilStoneMenu::CreateEnchantedItem, right after the new form is created.
    void SigilStoneEnchant(TESForm* apStone, TESForm* apOldItem, TESForm* apNewItem);
}

#endif
