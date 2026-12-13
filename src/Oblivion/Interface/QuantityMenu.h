// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/QuantityMenu.h).
#ifndef OBLIVION_QUANTITYMENU_H
#define OBLIVION_QUANTITYMENU_H

#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menu.h"
#include "Types.h"

class TESObjectREFR;

// Type location src: OR PDB.
// CLASS QuantityMenu. Name src: EXE
class QuantityMenu : public Menu
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // Whether every required tile was found. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eBackground = 1,
        eNameText = 2,
        eScrollBar = 3,
        eScrollMarker = 4,
        eOkButton = 6,
        eCancelButton = 7,
    };
    // FUNCTION PC1.2.1 0x005C05A0 XB1.2.1 0x82339E40 PC1.2 0x005C04E0 PC1.1 0x005B1A70 PC1.0 0x005B1D90 XB1.0 ?.
    QuantityMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C0590 XB1.2.1 0x8233A8A0 PC1.2 0x005C04D0 PC1.1 0x005B1730 PC1.0 0x005B1A50 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005B1740 PC1.0 0x005B1A60 XB1.0 ?.
    virtual ~QuantityMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C0530 XB1.2.1 0x8233A2A8 PC1.2 0x005C0470 PC1.1 0x005B17A0 PC1.0 0x005B1AC0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C0A00 XB1.2.1 0x8233A620 PC1.2 0x005BD390 PC1.1 0x005AE520 PC1.0 0x005AE830 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C0AC0 XB1.2.1 0x8233A778 PC1.2 0x005C0940 PC1.1 0x005B19C0 PC1.0 0x005B1CE0 XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C09A0 XB1.2.1 0x8233A590 PC1.2 0x005C08E0 PC1.1 0x005B1970 PC1.0 0x005B1C90 XB1.0 ?.
    virtual void DoDownClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C0820 XB1.2.1 0x8233A308 PC1.2 0x005C0760 PC1.1 0x005B1800 PC1.0 0x005B1B20 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);

private:
    Tile* pBackground;      // 28. Name src: OR PDB
    Tile* pNameText;      // 2C. Name src: OR PDB
    Tile* pScrollBar;      // 30. Name src: OR PDB
    Tile* pScrollMarker;      // 34. Name src: OR PDB
    Tile* pOkButton;      // 38. Name src: OR PDB
    Tile* pCancelButton;      // 3C. Name src: OR PDB
    SInt32 inumber;       // 40. Name src: OR PDB
    SInt32 iId;  // 44. Name src: OR PDB
    SInt32 iMaxNumber;       // 48. Name src: OR PDB
    Tile* pTarget;  // 4C. Name src: OR PDB
    TESObjectREFR* pObjREFR; // 50. Name src: OR PDB
    float fMouseDownX;  // 54. Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C07D0 XB1.2.1 0x8233A200 PC1.2 0x005C0710 PC1.1 0x005B1750 PC1.0 0x005B1A70 XB1.0 ?.
    static void Close();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C05D0 XB1.2.1 0x82339EA8 PC1.2 0x005C0510 PC1.1 0x005B1A90 PC1.0 0x005B1DB0 XB1.0 ?.
    static bool Create(SInt32& aiAmount, SInt32 aiId, Tile* apTarget, SInt32 aiMaxNumber, TESObjectREFR* apObjectREFR);
};

// Whether every required tile was found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool QuantityMenu::IsWellFormedMenu()
{
    if (!pNameText || !pBackground || !pScrollBar || !pScrollMarker || !pOkButton || !pCancelButton)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C0590 XB1.2.1 0x8233A8A0 PC1.2 0x005C04D0 PC1.1 0x005B1730 PC1.0 0x005B1A50 XB1.0 ?.
inline SInt32 QuantityMenu::GetClass()
{
    return 0x3F8;
}

#endif
