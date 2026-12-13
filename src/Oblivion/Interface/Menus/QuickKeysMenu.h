// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/QuickKeysMenu.h).
#ifndef OBLIVION_QUICKKEYSMENU_H
#define OBLIVION_QUICKKEYSMENU_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Oblivion/Interface/Menu.h"
#include "Types.h"

class TESForm;
class ItemChange;

// The forms bound to each quick key.
// GLOBAL PC1.2.1 0x00B3B440 XB1.2.1 ? PC1.2 0x00B3B440 PC1.1 0x00AFC8E0 PC1.0 0x00AE32E0 XB1.0 ?. Name src: OR PDB
extern NiTPointerList<TESForm*> QuickKeyList[8];
// GLOBAL PC1.2.1 0x00B3B43C XB1.2.1 ? PC1.2 0x00B3B43C PC1.1 0x00AFC8A4 PC1.0 0x00AE32A4 XB1.0 ?. Name src: OR PDB
extern bool bListNeedsUpdating;

// Type location src: OR PDB.
// CLASS QuickKeysMenu. Name src: EXE
class QuickKeysMenu : public Menu
{
    friend class PlayerCharacter;
    friend class InventoryMenu;
    friend class LockPickMenu;
    friend class MagicMenu;
    friend class MapMenu;
    friend class PauseMenu;
    friend class StatsMenu;
public:
#if defined(XENON) || defined(VIBLIVION_SDL)
    // A d-pad release in the inventory or magic menu binds the item under the cursor to the selected key.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8233CDC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aeButton, float afValue);
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C0D20 XB1.2.1 ? PC1.2 0x005C0BA0 PC1.1 0x005B1D00 PC1.0 0x005B2020 XB1.0 ?.
    static void Close();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C1160 XB1.2.1 0x8233D230 PC1.2 0x005C0FE0 PC1.1 0x005B1F00 PC1.0 0x005B2270 XB1.0 ?.
    static bool HeldLongEnough();
private:
    // GLOBAL PC1.2.1 0x00B3B424 XB1.2.1 ? PC1.2 0x00B3B424 PC1.1 0x00AFC898 PC1.0 0x00AE3298 XB1.0 ?. Name src: OR PDB
    static UInt32 uiTime[3];
    // GLOBAL PC1.2.1 0x00B3B420 XB1.2.1 ? PC1.2 0x00B3B420 PC1.1 0x00AFC88C PC1.0 0x00AE328C XB1.0 ?. Name src: OR PDB
    static bool bApplied;
    // GLOBAL PC1.2.1 0x00B3B430 XB1.2.1 ? PC1.2 0x00B3B430 PC1.1 0x00AFC880 PC1.0 0x00AE3280 XB1.0 ?. Name src: OR PDB
    static SInt32 iKey[3];
protected:
    // Set while the quick keys menu is open.
    // GLOBAL PC1.2.1 0x00B3B43D XB1.2.1 0x82AF15A9 PC1.2 0x00B3B43D PC1.1 0x00AFC8A5 PC1.0 0x00AE32A5 XB1.0 ?. Name src: OR PDB
    static bool bMenuVisible;
public:
    // Set while CheckQuickKeys is equipping a quick-key item.
    // GLOBAL PC1.2.1 0x00B3B4C0 XB1.2.1 ? PC1.2 0x00B3B4C0 PC1.1 0x00AFC980 PC1.0 0x00AE3380 XB1.0 ?. Name src: OR PDB
    static bool bIsEquippingItem;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C1100 XB1.2.1 0x8233D1B0 PC1.2 0x005C0F80 PC1.1 0x005B1EA0 PC1.0 0x005B2210 XB1.0 ?.
    static SInt32 GetCurrentKey();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C1290 XB1.2.1 0x8233A980 PC1.2 0x005C1110 PC1.1 0x005B2020 PC1.0 0x005B23B0 XB1.0 ?.
    static bool Create();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005C0C50 XB1.2.1 0x8233AE30 PC1.2 0x005C0AD0 PC1.1 0x005B1DE0 PC1.0 0x005B2150 XB1.0 ?.
    static const char* GetIconOne(TESForm* apForm);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C1060 XB1.2.1 ? PC1.2 0x005C0EE0 PC1.1 - PC1.0 - XB1.0 ?.
    static void SetQuickKey(SInt32 aiKey);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool QuickKeyReleased();
#if defined(XENON) || defined(VIBLIVION_SDL)
    // Selects the quick key of the d-pad direction held (diagonals included); releasing the d-pad releases it.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8233B4A0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void CheckDPad();
#endif
    // Reads the quick key lists from the save game.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005C1420 XB1.2.1 0x8233C540 PC1.2 0x005C12A0 PC1.1 0x005B2680 PC1.0 0x005B29F0 XB1.0 ?.
    static void LoadGame();
    // Writes the quick key lists to the save game.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C0E30 XB1.2.1 0x8233C3A8 PC1.2 0x005C0CB0 PC1.1 0x005B2270 PC1.0 0x005B2600 XB1.0 ?.
    static void SaveGame();
    // Size of the quick key lists in the save game.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C0D60 XB1.2.1 0x8233C2B0 PC1.2 0x005C0BE0 PC1.1 0x005B21A0 PC1.0 0x005B2530 XB1.0 ?.
    static UInt16 GetSaveSize();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eText = 6,
        eSelectorBackground = 7,
        eQuickKey1 = 8,
        eQuickKey2 = 9,
        eQuickKey3 = 10,
        eQuickKey4 = 11,
        eQuickKey5 = 12,
        eQuickKey6 = 13,
        eQuickKey7 = 14,
        eQuickKey8 = 15,
        eFirstItem = 51,
    };
    // FUNCTION PC1.2.1 0x005C0B50 XB1.2.1 ? PC1.2 0x005C09D0 PC1.1 0x005B1C80 PC1.0 0x005B1FA0 XB1.0 ?.
    QuickKeysMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C0CE0 XB1.2.1 0x8233D3D0 PC1.2 0x005C0B60 PC1.1 0x005B1CE0 PC1.0 0x005B2000 XB1.0 ?.
    virtual SInt32 GetClass();
    // Assigns a spell or scroll to the selected quick key.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005C25C0 XB1.2.1 0x8233AFC8 PC1.2 0x005C2440 PC1.1 0x005B3A00 PC1.0 0x005B3DC0 XB1.0 ?.
    void AddItemToList(TESForm* apForm);
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void PlayQuickKeySound(TESForm* apForm, SInt32 aiKey);
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005B1CF0 PC1.0 0x005B2010 XB1.0 ?.
    virtual ~QuickKeysMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C0BB0 XB1.2.1 0x8233AC80 PC1.2 0x005C0A30 PC1.1 0x005B1D40 PC1.0 0x005B20B0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 aiID, Tile* apTile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005C19C0 XB1.2.1 0x8233AEC0 PC1.2 0x005C1840 PC1.1 0x005B2A00 PC1.0 0x005B2DC0 XB1.0 ?.
    virtual void DoDownClick(SInt32 aiID, Tile* apTarget);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x005A46B0 XB1.2.1 ? PC1.2 F0x005B3B40 PC1.1 F0x00596D60 PC1.0 0x005B2060 XB1.0 ?.
    bool IsWellFormedMenu();

private:
    Tile* pText; // 28. Name src: OR PDB
    Tile* pSelectorBackground; // 2C. Name src: OR PDB
    Tile* pQuickKey[8]; // 30 one per hotkey. Name src: OR PDB
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005C1900 XB1.2.1 0x8233AD20 PC1.2 0x005C1780 PC1.1 0x005B2940 PC1.0 0x005B2D00 XB1.0 ?.
    static void CheckForItemsGone();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C0FC0 XB1.2.1 ? PC1.2 0x005C0E40 PC1.1 0x005B2400 PC1.0 0x005B2790 XB1.0 ?.
    static void FreeQuickKeys();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C16D0 XB1.2.1 ? PC1.2 0x005C1550 PC1.1 0x005B2930 PC1.0 0x005B2CA0 XB1.0 ?.
    static void Revert();
private:
    // Shows the message for an item put on or taken off a quick key.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C16E0 XB1.2.1 0x8233CB78 PC1.2 0x005C1560 PC1.1 0x005B2440 PC1.0 0x005B27D0 XB1.0 ?.
    static void UpdateQuickKeyText(TESForm* apForm, bool abEquip, bool aucMode);
    // Removes the forms of a type from the current quick key, keeping or dropping the enchanted scrolls.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C1A70 XB1.2.1 0x8233B348 PC1.2 0x005C18F0 PC1.1 0x005B2A70 PC1.0 0x005B2E30 XB1.0 ?.
    void RemoveFormType(ENUM_FORM_ID aeFormType, bool abScroll);
public:
    // Refreshes the quick key icons and highlights a key.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005C1B80 XB1.2.1 0x8233C738 PC1.2 0x005C1A00 PC1.1 0x005B2B80 PC1.0 0x005B2F40 XB1.0 ?.
    static void DisplaySelectionMenu(SInt32 iQuickKey);
private:
    // Removes the forms that conflict with a form being added to the current quick key.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C1DD0 XB1.2.1 0x8233B118 PC1.2 0x005C1C50 PC1.1 0x005B2E90 PC1.0 0x005B3250 XB1.0 ?.
    void RemoveConflicts(TESForm* apForm);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C1F70 XB1.2.1 0x8233BB80 PC1.2 0x005C1DF0 PC1.1 0x005B3030 PC1.0 0x005B33F0 XB1.0 ?.
    static void CheckQuickKeys();
#ifdef VIBLIVION_SDL
    // The XENON CheckQuickKeys: the d-pad picks the key, Y holds the selection open in the item menus.
    static void CheckPadQuickKeys();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C1000 XB1.2.1 0x8233CA60 PC1.2 0x005C0E80 PC1.1 0x005B1E40 PC1.0 0x005B21B0 XB1.0 ?.
    static void HideSelectionMenu();
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C0CE0 XB1.2.1 0x8233D3D0 PC1.2 0x005C0B60 PC1.1 0x005B1CE0 PC1.0 0x005B2000 XB1.0 ?.
inline SInt32 QuickKeysMenu::GetClass()
{
    return 0x416;
}

#endif
