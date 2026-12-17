// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/MainMenu.h).
#ifndef OBLIVION_MAINMENU_H
#define OBLIVION_MAINMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS MainMenu. Name src: EXE
class MainMenu : public Menu
{
public:
    // GLOBAL PC1.2.1 0x00B3B40C XB1.2.1 0x82AF15A0 PC1.2 0x00B3B40C PC1.1 0x00AFC590 PC1.0 0x00AE2F90 XB1.0 ?. Name src: OR PDB
    static MainMenu* pIntance;
    // Whether every required tile was found. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eContinueButton = 2,
        eNewButton = 3,
        eLoadButton = 4,
        eOptionsButton = 5,
        eCreditsButton = 6,
        eQuitButton = 7,
        eBackdrop = 8,
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B5960 XB1.2.1 0x82329E30 PC1.2 0x005B5770 PC1.1 0x005A71E0 PC1.0 0x005A7500 XB1.0 ?.
    static void Close();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005B5AC0 XB1.2.1 0x8232A230 PC1.2 0x005B58D0 PC1.1 0x005A73B0 PC1.0 0x005A76B0 XB1.0 ?.
    static void PlayMainMenuMusic();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B5950 XB1.2.1 0x8232B0A0 PC1.2 0x005B5760 PC1.1 0x005A71D0 PC1.0 0x005A74F0 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005B5870 XB1.2.1 INLINEE PC1.2 0x005B5680 PC1.1 0x005A70F0 PC1.0 0x005A7410 XB1.0 ?.
    virtual ~MainMenu();
    // FUNCTION PC1.2.1 0x005B5F20 XB1.2.1 0x82329778 PC1.2 0x005B5D30 PC1.1 0x005A7750 PC1.0 0x005A7A50 XB1.0 ?.
    MainMenu();
    // Returns from the credits.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B5A30 XB1.2.1 0x8232A1A0 PC1.2 0x005B5840 PC1.1 0x005A7330 PC1.0 0x005A7630 XB1.0 ?.
    void ShowButtons();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B5800 XB1.2.1 0x82329EC0 PC1.2 0x005B5610 PC1.1 0x005A7220 PC1.0 0x005A7540 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x005BD9E0 XB1.2.1 ? PC1.2 F0x005BD8B0 PC1.1 0x005A7310 PC1.0 F0x005AF330 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B64C0 XB1.2.1 0x8232A008 PC1.2 0x005B62D0 PC1.1 0x005A7D50 PC1.0 0x005A8050 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);
#ifdef XENON // the Xbox main menu waits for a start press, then picks the profile and storage device
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8232A520 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void DoIdle();
    // Storage-device request callback. Name unknown.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8232A2E8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void Unk_8232A2E8();
    // Restart-for-profile-content question callback. Name unknown.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82329718 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void Unk_82329718();
    // Name unknown.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8232AF08 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void RefreshContinueButton();
#endif

    // Message box callbacks.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005B5DF0 XB1.2.1 0x8232AD38 PC1.2 0x005B5C00 PC1.1 0x005A7640 PC1.0 0x005A7940 XB1.0 ?.
    static void ConfirmNewGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B59B0 XB1.2.1 0x82329F30 PC1.2 0x005B57C0 PC1.1 0x005A7290 PC1.0 0x005A75B0 XB1.0 ?.
    static void ClickButtonCancel();
#ifdef VIBLIVION
    static void ConfirmLauncher();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B5C90 XB1.2.1 0x8232AAF0 PC1.2 0x005B5AA0 PC1.1 0x005A7580 PC1.0 0x005A7880 XB1.0 ?.
    static void StartTitleFade();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B5B70 XB1.2.1 0x8232A900 PC1.2 0x005B5980 PC1.1 0x005A7450 PC1.0 0x005A7750 XB1.0 ?.
    static void SetContinueVisible(bool abVisible);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B5A80 XB1.2.1 ? PC1.2 0x005B5890 PC1.1 0x005A7370 PC1.0 0x005A7670 XB1.0 ?.
    void HideButtons();

private:
    Tile* pContinueButton;          // 28. Name src: OR PDB
    Tile* pNameText;                // 2C. Name src: OR PDB
    Tile* pNewButton; // 30. Name src: OR PDB
    Tile* pLoadButton; // 34. Name src: OR PDB
    Tile* pOptionsButton; // 38. Name src: OR PDB
    Tile* pCreditsButton; // 3C. Name src: OR PDB
    Tile* pQuitButton; // 40. Name src: OR PDB
    Tile* pBackdrop;                // 44. Name src: OR PDB
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // 1.0/1.1 MainMenu ends its tiles at the backdrop
    Tile* pVersion;                 // 48. Name src: OR PDB
#endif
    bool bWarnedAboutSaving;        // 4C. Name src: OR PDB
    bool bBusy;                       // 4D. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B6040 XB1.2.1 0x82329948 PC1.2 0x005B5E50 PC1.1 0x005A7860 PC1.0 0x005A7B60 XB1.0 ?.
    static Tile* Create();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B5D60 XB1.2.1 0x8232AC48 PC1.2 0x005B5B70 PC1.1 0x005A7CC0 PC1.0 0x005A7FC0 XB1.0 ?.
    static void ConfirmLoadGame();
};

// Whether every required tile was found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool MainMenu::IsWellFormedMenu()
{
    if (!pNewButton || !pLoadButton || !pOptionsButton || !pCreditsButton || !pQuitButton || !pBackdrop)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B5950 XB1.2.1 0x8232B0A0 PC1.2 0x005B5760 PC1.1 0x005A71D0 PC1.0 0x005A74F0 XB1.0 ?.
inline SInt32 MainMenu::GetClass()
{
    return 0x414;
}

#endif
