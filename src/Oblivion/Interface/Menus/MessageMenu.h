// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/MessageMenu.h).
#ifndef OBLIVION_MESSAGEMENU_H
#define OBLIVION_MESSAGEMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS MessageMenu. Name src: EXE
class MessageMenu : public Menu
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class InterfaceManager;
    friend class XNotifyListener;
    // GLOBAL PC1.2.1 0x00B143AE XB1.2.1 0x82A66AF7 PC1.2 0x00B143AE PC1.1 0x00AD4DDE PC1.0 0x00ABF7EE XB1.0 ?. Name src: OR PDB
    static bool bAllowPauseMenu;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool PauseMenuDisabled();
    // Whether every required tile was found. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eBackground = 1,
        eText = 2,
        eFocus = 3,
        eButton1 = 4,
        eButton2 = 5,
        eButton3 = 6,
        eButton4 = 7,
        eButton5 = 8,
        eButton6 = 9,
        eButton7 = 10,
        eButton8 = 11,
        eButton9 = 12,
        eButton10 = 13,
    };
    // FUNCTION PC1.2.1 0x005BC450 XB1.2.1 ? PC1.2 0x005BC260 PC1.1 0x005AD820 PC1.0 0x005ADB30 XB1.0 ?.
    MessageMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BC680 XB1.2.1 0x82334E88 PC1.2 0x005BC490 PC1.1 0x005AD870 PC1.0 0x005ADB80 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005BC4A0 XB1.2.1 ? PC1.2 0x005BC2B0 PC1.1 0x005AD880 PC1.0 0x005ADB90 XB1.0 ?.
    virtual ~MessageMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BC510 XB1.2.1 0x82334668 PC1.2 0x005BC320 PC1.1 0x005AD990 PC1.0 0x005ADCA0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BC890 XB1.2.1 0x82334AA8 PC1.2 0x005BC6A0 PC1.1 0x005ADC20 PC1.0 0x005ADF30 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005BCDD0 XB1.2.1 0x82334738 PC1.2 0x005BCBE0 PC1.1 0x005AE160 PC1.0 0x005AE470 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BC770 XB1.2.1 0x823347C8 PC1.2 0x005BC580 PC1.1 0x005ADB00 PC1.0 0x005ADE10 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BC690 XB1.2.1 0x82333E68 PC1.2 0x005BC4A0 PC1.1 0x005ADC40 PC1.0 0x005ADF50 XB1.0 ?.
    Tile* GetTileByID(SInt32 aiID);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BCCB0 XB1.2.1 0x82334AF0 PC1.2 0x005BCAC0 PC1.1 0x005AE050 PC1.0 0x005AE360 XB1.0 ?.
    void ClickText();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BC6B0 XB1.2.1 0x82334558 PC1.2 0x005BC4C0 PC1.1 0x005AD8E0 PC1.0 0x005ADBF0 XB1.0 ?.
    static void Close();
    // Opens the message box.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BC8B0 XB1.2.1 0x82333EE8 PC1.2 0x005BC6C0 PC1.1 0x005ADC60 PC1.0 0x005ADF70 XB1.0 ?.
    static bool Create(const char* axText, void (*afpResult)(), SInt32 aiFirstButtonResult, const char* axFirst, VaListPtr axList);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005BCC00 XB1.2.1 0x82334470 PC1.2 0x005BCA10 PC1.1 0x005ADFB0 PC1.0 0x005AE2C0 XB1.0 ?.
    static bool CreateVisible(const char* axText, void (*afpResult)(), SInt32 aiFirstButtonResult, const char* axFirst, VaListPtr axList);

private:
    Tile* pBackground; // 28. Name src: OR PDB
    Tile* pText; // 2C. Name src: OR PDB
    Tile* pFocus; // 30. Name src: OR PDB
    Tile* pButton1; // 34. Name src: OR PDB
    Tile* pButton2; // 38. Name src: OR PDB
    Tile* pButton3; // 3C. Name src: OR PDB
    Tile* pButton4; // 40. Name src: OR PDB
    Tile* pButton5; // 44. Name src: OR PDB
    Tile* pButton6; // 48. Name src: OR PDB
    Tile* pButton7; // 4C. Name src: OR PDB
    Tile* pButton8; // 50. Name src: OR PDB
    Tile* pButton9; // 54. Name src: OR PDB
    Tile* pButton10; // 58. Name src: inferred
    void (*fpResult)(); // 5C. Name src: OR PDB
    char cFirstButtonResult; // 60. Name src: OR PDB
};

// Whether every required tile was found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool MessageMenu::IsWellFormedMenu()
{
    if (!pText || !pFocus || !pBackground)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BC680 XB1.2.1 0x82334E88 PC1.2 0x005BC490 PC1.1 0x005AD870 PC1.0 0x005ADB80 XB1.0 ?.
inline SInt32 MessageMenu::GetClass()
{
    return 0x3E9;
}

#endif
