// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/OptionsMenu.h).
#ifndef OBLIVION_OPTIONSMENU_H
#define OBLIVION_OPTIONSMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS OptionsMenu. Name src: EXE
class OptionsMenu : public Menu
{
public:
    // Whether every required tile was found. Name src: OR PDB
    // Fades the options menu out. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BD610 XB1.2.1 0x82336000 PC1.2 0x005BD4E0 PC1.1 0x005AEAA0 PC1.0 0x005AEDB0 XB1.0 ?.
    static void Show();
#ifdef VIBLIVION
    // Whether the open menu has the Game Feel button (a menu of an unknown shape loads without it).
    static bool bGameFeelButton;
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void Hide()
    {
        Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eOptionsMenu);
        if (tile)
        {
            Menu* menu = tile->GetMenu();
            if (menu)
                menu->StartFadeOut();
        }
    }
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eReturnButton = 2,
        eGamePlayButton = 5,
        eVideoButton = 6,
        eAudioButton = 7,
        eControlsButton = 8,
        eDownloadsButton = 9,
    };
    // FUNCTION PC1.2.1 0x005BD650 XB1.2.1 0x82335AB8 PC1.2 0x005BD520 PC1.1 0x005AEAD0 PC1.0 0x005AEDE0 XB1.0 ?.
    OptionsMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BD830 XB1.2.1 0x82335FB0 PC1.2 0x005BD700 PC1.1 - PC1.0 - XB1.0 ?.
    static void Close();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BD880 XB1.2.1 0x82335EA8 PC1.2 0x005BD750 PC1.1 0x005AECA0 PC1.0 0x005AEFB0 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BD640 XB1.2.1 0x82336050 PC1.2 0x005BD510 PC1.1 0x005AEA20 PC1.0 0x005AED30 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005AEA30 PC1.0 0x005AED40 XB1.0 ?.
    virtual ~OptionsMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BD5B0 XB1.2.1 0x82335E48 PC1.2 0x005BD480 PC1.1 0x005AEA40 PC1.0 0x005AED50 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);

private:
    Tile* pReturnButton; // 28. Name src: OR PDB
    Tile* pGamePlayButton; // 2C. Name src: OR PDB
    Tile* pVideoButton; // 30. Name src: OR PDB
    Tile* pAudioButton; // 34. Name src: OR PDB
    Tile* pControlsButton; // 38. Name src: OR PDB
    Tile* pDownloadsButton; // 3C. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BD680 XB1.2.1 0x82335B20 PC1.2 0x005BD550 PC1.1 0x005AEAF0 PC1.0 0x005AEE00 XB1.0 ?.
    static bool Create();
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool OptionsMenu::IsWellFormedMenu()
{
    if (!pReturnButton || !pGamePlayButton || !pVideoButton || !pAudioButton || !pControlsButton || !pDownloadsButton)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BD640 XB1.2.1 0x82336050 PC1.2 0x005BD510 PC1.1 0x005AEA20 PC1.0 0x005AED30 XB1.0 ?.
inline SInt32 OptionsMenu::GetClass()
{
    return 0x3F7;
}

#endif
