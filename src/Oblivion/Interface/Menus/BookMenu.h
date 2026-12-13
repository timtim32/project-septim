// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/BookMenu.h).
#ifndef OBLIVION_BOOKMENU_H
#define OBLIVION_BOOKMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Types.h"

class TESObjectBOOK;
class TESObjectREFR;

// Type location src: OR PDB.
// CLASS BookMenu. Name src: EXE
class BookMenu : public Menu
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
        eScrollBar = 11,
        eScrollMarker = 12,
        eExit = 31,
        eTake = 32,
    };
    // FUNCTION PC1.2.1 0x00595C40 XB1.2.1 0x822F9E88 PC1.2 0x00595BA0 PC1.1 0x00588D50 PC1.0 0x00588F00 XB1.0 ?.
    BookMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00595C30 XB1.2.1 0x822FAB48 PC1.2 0x00595B90 PC1.1 0x005889E0 PC1.0 0x00588B90 XB1.0 ?.
    virtual SInt32 GetClass();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00595CD0 XB1.2.1 0x822FA200 PC1.2 0x00595C30 PC1.1 0x00588A80 PC1.0 0x00588C30 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005889F0 PC1.0 0x00588BA0 XB1.0 ?.
    virtual ~BookMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00595C00 XB1.2.1 0x822FA150 PC1.2 0x00595B60 PC1.1 0x00588A00 PC1.0 0x00588BB0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00595DA0 XB1.2.1 0x822FA3E8 PC1.2 0x00595D00 PC1.1 0x00588B40 PC1.0 0x00588CF0 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00595FA0 XB1.2.1 0x822FAB08 PC1.2 0x00595F00 PC1.1 0x00588D30 PC1.0 0x00588EE0 XB1.0 ?.
    virtual bool DoKey(SInt32 inputChar);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00595FC0 XB1.2.1 0x822FA360 PC1.2 0x00595F20 PC1.1 0x00588D70 PC1.0 0x00588F20 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00595C70 XB1.2.1 0x822FA170 PC1.2 0x00595BD0 PC1.1 0x00588A20 PC1.0 0x00588BD0 XB1.0 ?.
    virtual void DoDownClick(SInt32 id, Tile* tile);

    // Closes the book menu.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00595F30 XB1.2.1 0x822FA918 PC1.2 0x00595E90 PC1.1 0x00588CC0 PC1.0 0x00588E70 XB1.0 ?.
    void Close();
    // Shows a book or scroll.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00596020 XB1.2.1 0x822FA768 PC1.2 0x00595F80 PC1.1 0x00588DC0 PC1.0 0x00588F70 XB1.0 ?.
    void UpdateBook(TESObjectBOOK* apTarget, TESObjectREFR* apRef);
    // Shows the workbook text file.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00596150 XB1.2.1 0x822FA9C8 PC1.2 0x005960B0 PC1.1 0x00588ED0 PC1.0 0x00589080 XB1.0 ?.
    void UseWorkbook();

private:
    Tile* pScrollBar;          // 28. Name src: OR PDB
    Tile* pScrollMarker;          // 2C. Name src: OR PDB
    TESObjectREFR* pBook; // 30. Name src: OR PDB
    TESObjectBOOK* pScroll;   // 34. Name src: OR PDB
    float fScrollOffset;      // 38. Name src: OR PDB
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005962C0 XB1.2.1 0x822F9EF0 PC1.2 0x00596220 PC1.1 0x00589020 PC1.0 0x005891D0 XB1.0 ?.
    static Tile* Create(TESObjectBOOK* apBook, TESObjectREFR* apRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetBook() { return pBook; }
};

// Whether every required tile was found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool BookMenu::IsWellFormedMenu()
{
    if (!pScrollBar || !pScrollMarker)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00595C30 XB1.2.1 0x822FAB48 PC1.2 0x00595B90 PC1.1 0x005889E0 PC1.0 0x00588B90 XB1.0 ?.
inline SInt32 BookMenu::GetClass()
{
    return 0x402;
}

#endif
