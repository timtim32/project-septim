// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/InventoryMenu.h).
#ifndef OBLIVION_INVENTORYMENU_H
#define OBLIVION_INVENTORYMENU_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menu.h"
#include "Types.h"

class ItemChange;

// Type location src: OR PDB.
// CLASS InventoryMenu. Name src: EXE
class InventoryMenu : public Menu
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
#if defined(XENON) || defined(VIBLIVION_SDL)
    friend class Interface;
#endif
    // GLOBAL PC1.2.1 0x00B3B3D8 XB1.2.1 ? PC1.2 0x00B3B3D8 PC1.1 0x00AFC298 PC1.0 0x00AE2C98 XB1.0 ?. Name src: OR PDB
    static bool bDrop;
#if defined(XENON) || defined(VIBLIVION_SDL)  // the Xbox drops a dragged item when LB is released
    friend class InterfaceManager;
#endif
private:
    // GLOBAL PC1.2.1 0x00B3B3DA XB1.2.1 0x82AF1598 PC1.2 0x00B3B3DA PC1.1 0x00AFC29A PC1.0 0x00AE2C9A XB1.0 ?. Name src: OR PDB
    static bool bDragging;
    // GLOBAL PC1.2.1 0x00B3B3DB XB1.2.1 0x82AF31D0 PC1.2 0x00B3B3DB PC1.1 0x00AFC29B PC1.0 0x00AE2C9B XB1.0 ?. Name src: OR PDB
    static MenuSort menuSorter;
public:
    // GLOBAL PC1.2.1 0x00B140E4 XB1.2.1 ? PC1.2 0x00B140E4 PC1.1 0x00AD4B94 PC1.0 0x00ABF5A4 XB1.0 ?. Name src: OR PDB
    static SInt32 iNumberItemschoose;
    // Whether every required tile was found. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AB5A0 XB1.2.1 0x823172B8 PC1.2 0x005AB460 PC1.1 0x0059D620 PC1.0 0x0059D670 XB1.0 ?.
    static Tile* Create();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumTypes
    {
        eTypeAll = 15,
        eTypeWeapon = 1,
        eTypeArmor = 2,
        eTypeAlchemy = 4,
        eTypeMisc = 8,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumSubTypes
    {
        eSubTypeAppa = 4,
        eSubTypePotion = 5,
        eSubTypeIngr = 6,
        eSubTypeBook = 8,
        eSubTypeKey = 9,
        eSubTypeStone = 10,
        eSubTypeMisc = 11,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eAllTab = 1,
        eWeaponTab = 2,
        eApparelTab = 3,
        eAlchemyTab = 4,
        eMiscTab = 5,
        eTabPrev = 7,
        eTabNext = 8,
        eFocus = 9,
        eItemList = 10,
        eScrollBar = 11,
        eScrollMarker = 12,
        eHeader = 13,
        eSortName = 14,
        eSortCol1 = 15,
        eSortCol2 = 16,
        eSortCol3 = 17,
        eSortCol4 = 18,
        eFirstItem = 1001,
    };
    // FUNCTION PC1.2.1 0x005A9BB0 XB1.2.1 0x82317250 PC1.2 0x005A9A70 PC1.1 0x0059C370 PC1.0 0x0059C3C0 XB1.0 ?.
    InventoryMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A9BA0 XB1.2.1 0x8231BE90 PC1.2 0x005A9A60 PC1.1 0x0059BC90 PC1.0 0x0059BE30 XB1.0 ?.
    virtual SInt32 GetClass();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005AC390 XB1.2.1 0x823196B8 PC1.2 0x005AC250 PC1.1 0x0059E3C0 PC1.0 0x0059E410 XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AC440 XB1.2.1 0x823177A0 PC1.2 0x005AC300 PC1.1 0x0059E470 PC1.0 0x0059E4C0 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AB980 XB1.2.1 0x82317B88 PC1.2 0x005AB840 PC1.1 0x0059D9D0 PC1.0 0x0059DA20 XB1.0 ?.
    static void DraggingDrop(Tile* apTarget);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0059BCA0 PC1.0 0x0059BE40 XB1.0 ?.
    virtual ~InventoryMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A9B40 XB1.2.1 0x823176A8 PC1.2 0x005A9A00 PC1.1 0x0059BCB0 PC1.0 0x0059BE50 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AA0E0 XB1.2.1 0x82319478 PC1.2 0x005A9FA0 PC1.1 0x0059C1C0 PC1.0 F0x005A3550 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AA1B0 XB1.2.1 0x82319610 PC1.2 0x005AA070 PC1.1 0x0059C280 PC1.0 0x0059C360 XB1.0 ?.
    virtual void DoIdle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AA0A0 XB1.2.1 0x823193D8 PC1.2 0x005A9F60 PC1.1 0x0059C180 PC1.0 0x0059C320 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A9C40 XB1.2.1 0x82318AF8 PC1.2 0x005A9B00 PC1.1 0x0059BD70 PC1.0 0x0059BF10 XB1.0 ?.
    virtual void DoEnter(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A9BE0 XB1.2.1 0x82317708 PC1.2 0x005A9AA0 PC1.1 0x0059BD10 PC1.0 0x0059BEB0 XB1.0 ?.
    virtual void DoDownClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005ABBC0 XB1.2.1 0x82317E98 PC1.2 0x005ABA80 PC1.1 0x0059DBD0 PC1.0 0x0059DC20 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
private:
    // Switches the inventory tab.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005AACF0 XB1.2.1 0x8231A9C8 PC1.2 0x005AABB0 PC1.1 0x0059CC20 PC1.0 0x0059CC70 XB1.0 ?.
    void SwitchTabs(SInt32 aiID, Tile* apTarget);
public:
    // Rebuilds the item list for a filter.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AA3A0 XB1.2.1 0x8231AB58 PC1.2 0x005AA260 PC1.1 0x0059C490 PC1.0 0x0059C4E0 XB1.0 ?.
    void FilterFor(SInt32 aiID);
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AAB60 XB1.2.1 0x8231A810 PC1.2 0x005AAA20 PC1.1 0x0059CCE0 PC1.0 0x0059CD30 XB1.0 ?.
    Tile* InsertItem(const char* apIcon, const char* apName, SInt32 aiType, SInt32 aiY, SInt32 aiID);
public:
    // Rebuilds the item list.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AADC0 XB1.2.1 0x82319908 PC1.2 0x005AAC80 PC1.1 0x0059CE60 PC1.0 0x0059CEB0 XB1.0 ?.
    static void UpdateList();
    // Adjusts an item list category for the form type of an item.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AA210 XB1.2.1 0x8231BAB8 PC1.2 0x005AA0D0 PC1.1 0x0059C2E0 PC1.0 0x0058B480 XB1.0 ?.
    static void SubType(SInt32& arCategory, class TESBoundObject* apForm);
private:
    // Sort comparator of two item stacks.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005AA2A0 XB1.2.1 0x823197A8 PC1.2 0x005AA160 PC1.1 0x0059C390 PC1.0 0x0059C3E0 XB1.0 ?.
    static SInt32 ItemCompareFunc(class InventoryItemAndIndex* apCompare1, class InventoryItemAndIndex* apCompare2);
public:
    // Drops the selected item.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AB800 XB1.2.1 0x82317900 PC1.2 0x005AB6C0 PC1.1 0x0059D850 PC1.0 0x0059D8A0 XB1.0 ?.
    static void DropObject(NiPoint3 ppoint, bool abPlayerControlled);

private:
    Tile* pFocus;                  // 28. Name src: OR PDB
    Tile* pItemList;                  // 2C. Name src: OR PDB
    Tile* pScrollBar;                  // 30. Name src: OR PDB
    Tile* pScrollMarker;                  // 34. Name src: OR PDB
    Tile* pHeader;                  // 38. Name src: OR PDB
    Tile* pLastFocus;                   // 3C. Name src: OR PDB
    SInt32 iFilterFor;                   // 40 filter. Name src: OR PDB
    char cDelayFocusHide;               // 44. Name src: OR PDB
    float fScrollOffset;              // 48. Name src: OR PDB
    float fDownTimer;                    // 4C. Name src: OR PDB
    ItemChange* pDropItem;          // 50. Name src: OR PDB
    SInt32 iPlayerListPos;                   // 54. Name src: OR PDB
};

// Whether every required tile was found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool InventoryMenu::IsWellFormedMenu()
{
    if (!pItemList || !pFocus || !pScrollBar || !pScrollMarker || !pHeader)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A9BA0 XB1.2.1 0x8231BE90 PC1.2 0x005A9A60 PC1.1 0x0059BC90 PC1.0 0x0059BE30 XB1.0 ?.
inline SInt32 InventoryMenu::GetClass()
{
    return 0x3EA;
}

#endif
