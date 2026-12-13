// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/RepairMenu.h).
#ifndef OBLIVION_REPAIRMENU_H
#define OBLIVION_REPAIRMENU_H

#include "Oblivion/Interface/Menu.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

// Enum src: OR PDB
// Type location src: inferred.
enum CURRENT_MENU
{
    REPAIR = 1,
    REPAIR_BUY = 2,
    ALCHEMY_SELECT = 3,
    ENCHANTMENT_SELECT = 4,
    SOULGEM_SELECT = 5,
    SIGILSTONE_SELECT = 6,
};

class ItemChange;

class RepairItemAndIndex;
template <class T0, class T1> class NiTListBase;
template <class T0, class T1> class NiTPointerListBase;
template <class T0> class DFALL;
template <class T0> class NiTList;
template <class T> struct NiTListItem;

// Type location src: inferred.
// CLASS NiTListBase. Name src: EXE
template <>
class NiTListBase<DFALL<RepairItemAndIndex * >, RepairItemAndIndex * >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTListBase() { m_uiCount = 0; m_pkHead = 0; m_pkTail = 0; }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiTListBase() {}
    virtual void* NewItem() = 0;
    virtual void DeleteItem(void* apItem) = 0;
    // Shared node walk of every pointer list.
    void FreeAllNodes();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddNodeTail(NiTListItem<RepairItemAndIndex*>* pkNode);

    void* m_pkHead; // 04. Name src: Gamebryo 1.2.2.6
    void* m_pkTail; // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCount; // 0C. Name src: Gamebryo 1.2.2.6
};

// Type location src: inferred.
// CLASS NiTPointerListBase. Name src: EXE
template <>
class NiTPointerListBase<DFALL<RepairItemAndIndex * >, RepairItemAndIndex * > : public NiTListBase<DFALL<RepairItemAndIndex * >, RepairItemAndIndex * >
{
public:
    virtual ~NiTPointerListBase();
    RepairItemAndIndex*& GetNext(void*& pos) const;
    RepairItemAndIndex*& GetPrev(void*& pos) const;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddTail(RepairItemAndIndex* const& element);
    // Folded with the other pointer lists' node allocators.
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x0046C0D0 XB1.2.1 ? PC1.2 F0x0057E200 PC1.1 F0x00861720 PC1.0 F0x006E13F0 XB1.0 ?.
    virtual void* NewItem()
    {
        NiTListItem<RepairItemAndIndex*>* pNode = (NiTListItem<RepairItemAndIndex*>*)FormHeap_Allocate(sizeof(NiTListItem<RepairItemAndIndex*>));
        pNode->m_element = 0;
        return pNode;
    }
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x00573D00 XB1.2.1 ? PC1.2 F0x004CD230 PC1.1 F0x00567AB0 PC1.0 F0x00861610 XB1.0 ?.
    virtual void DeleteItem(void* apNode)
    {
        ((NiTListItem<RepairItemAndIndex*>*)apNode)->m_element = 0;
        operator delete(apNode);
    }
};

// Type location src: inferred.
// CLASS NiTList. Name src: EXE
template <>
class NiTList<RepairItemAndIndex * > : public NiTPointerListBase<DFALL<RepairItemAndIndex * >, RepairItemAndIndex * >
{
public:
};

class Actor;
// Type location src: OR PDB.
// CLASS RepairMenu. Name src: EXE
class RepairMenu : public Menu
{
    friend class AlchemyMenu;
    friend class EnchantmentMenu;
    friend class SigilStoneMenu;
    // GLOBAL PC1.2.1 0x00B3B718 XB1.2.1 ? PC1.2 0x00B3B718 PC1.1 0x00AFCDEC PC1.0 0x00AE37EC XB1.0 ?. Name src: OR PDB
    static SInt32 iLastLine;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eBackground = 1,
        eExitButton = 2,
        eHammerAmount = 3,
        eSoulGem = 4,
        eVerticalScroll = 5,
        eScrollMarker = 6,
        eFocus = 7,
        eContentList = 8,
        eEnchantmentIcon = 11,
        eDeleteButton = 15,
        eRepairAllButton = 16,
        eFilterButton = 17,
        eFirstItem = 51,
    };
    // Type location src: OR PDB.
    // CLASS RepairMenu::RepairMenuList. Name src: EXE
    class RepairMenuList : public NiTList<RepairItemAndIndex*>
    {
    public:
        // Removes and deletes every entry.
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 F0x005D0D30 XB1.2.1 ? PC1.2 F0x005D0B90 PC1.1 F0x005C1730 PC1.0 F0x005C1B80 XB1.0 ?.
        void Flush();
    };

    // FUNCTION PC1.2.1 0x005D1000 XB1.2.1 ? PC1.2 0x005D0E60 PC1.1 0x005C19E0 PC1.0 0x005C1DC0 XB1.0 ?.
    RepairMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D1060 XB1.2.1 0x8234F938 PC1.2 0x005D0EC0 PC1.1 0x005C1A40 PC1.0 0x005C1E20 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005D0DD0 XB1.2.1 ? PC1.2 0x005D0C30 PC1.1 0x005C17C0 PC1.0 0x005C1BA0 XB1.0 ?.
    virtual ~RepairMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D02A0 XB1.2.1 0x8234FF50 PC1.2 0x005D0100 PC1.1 0x005C0DD0 PC1.0 0x005C1190 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D0370 XB1.2.1 ? PC1.2 0x005D01D0 PC1.1 0x005C11E0 PC1.0 0x005C15C0 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D0490 XB1.2.1 0x82351A38 PC1.2 0x005D02F0 PC1.1 0x005C0EA0 PC1.0 0x005C1260 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D0560 XB1.2.1 0x82351BE0 PC1.2 0x005D03C0 PC1.1 0x005C0F70 PC1.0 0x005C1330 XB1.0 ?.
    virtual void DoEnter(SInt32 aiID, Tile* apTarget);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005D0810 XB1.2.1 0x82352088 PC1.2 0x005D0670 PC1.1 0x005C11F0 PC1.0 0x005C15D0 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D22C0 XB1.2.1 0x82352628 PC1.2 0x005D2120 PC1.1 0x005C2C80 PC1.0 0x005C3060 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
#if defined(XENON) || defined(VIBLIVION_SDL)
    // Y toggles the alchemy select filter and keeps the hovered item focused.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x823523F0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aeButton, float afValue);
#endif
    // Closes the repair menu.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D03B0 XB1.2.1 0x8234FDF8 PC1.2 0x005D0210 PC1.1 0x005C0D00 PC1.0 0x005C10C0 XB1.0 ?.
    static void Close();
    // Selects an item for the enchanting or sigil stone menu.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D0A20 XB1.2.1 0x823537C0 PC1.2 0x005D0880 PC1.1 0x005C1410 PC1.0 0x005C17F0 XB1.0 ?.
    void SelectIngredient(ItemChange* apItem, bool abFullUpdate);
    // Refreshes the item list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D1080 XB1.2.1 0x82350010 PC1.2 0x005D0EE0 PC1.1 0x005C1A60 PC1.0 0x005C1E40 XB1.0 ?.
    void UpdateList(bool abClearFocus);
    // Renders one item tile of the list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D0E50 XB1.2.1 0x82351860 PC1.2 0x005D0CB0 PC1.1 0x005C1850 PC1.0 0x005C1C30 XB1.0 ?.
    Tile* InsertItem(const char* apIcon, const char* apName, SInt32 aiType, SInt32 aiY, SInt32 aiID);
    // Gold cost of repairing everything.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D0BE0 XB1.2.1 0x82353A28 PC1.2 0x005D0A40 PC1.1 0x005C15F0 PC1.0 0x005C19D0 XB1.0 ?.
    SInt32 GetRepairAllGoldAmount();
    // Updates the hammer count.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D0B80 XB1.2.1 0x82353988 PC1.2 0x005D09E0 PC1.1 0x005C1590 PC1.0 0x005C1970 XB1.0 ?.
    void PlayRepairSound();
    // Message box callbacks that pay for repairs. Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D1FC0 XB1.2.1 0x823536A8 PC1.2 0x005D1E20 PC1.1 0x005C2990 PC1.0 0x005C2D70 XB1.0 ?.
    static void RepairAll();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D1E50 XB1.2.1 0x82353428 PC1.2 0x005D1CB0 PC1.1 0x005C2820 PC1.0 0x005C2C00 XB1.0 ?.
    static void DoAction();

private:
    Tile* pBackground; // 28. Name src: OR PDB
    Tile* pExitButton; // 2C. Name src: OR PDB
    Tile* pRepairAllButton; // 30. Name src: OR PDB
    Tile* pHammerAmount; // 34. Name src: OR PDB
    Tile* pVerticalScroll; // 38. Name src: OR PDB
    Tile* pFocus; // 3C. Name src: OR PDB
    Tile* pScrollMarker; // 40. Name src: OR PDB
    Tile* pContentList; // 44. Name src: OR PDB
    Tile* pEnchantmentIcon; // 48. Name src: OR PDB
    Tile* pDeleteButton; // 4C. Name src: OR PDB
    Tile* pFilterButton; // 50. Name src: OR PDB
    SInt32 iNumberHammers; // 54 hammer count. Name src: OR PDB
    CURRENT_MENU eCurrentMenu; // 58. Name src: OR PDB
    ItemChange* pSoulGem; // 5C. Name src: OR PDB
    Actor* pActor; // 60. Name src: OR PDB
    bool bBusy; // 64. Name src: OR PDB
    bool bFilter; // 65. Name src: OR PDB
public:
    UInt8 pad66[0x2]; // 66. Name src: inferred
private:
    RepairMenuList xList; // 68. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x005CEB50 XB1.2.1 ? PC1.2 F0x005D8AE0 PC1.1 F0x005C9250 PC1.0 0x005C15A0 XB1.0 ?.
    virtual void DoIdle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D2070 XB1.2.1 0x8234F9F0 PC1.2 0x005D1ED0 PC1.1 0x005C2A40 PC1.0 0x005C2E20 XB1.0 ?.
    static Tile* Create(CURRENT_MENU aeMenu, SInt32 aiNumberHammers, ItemChange* apSoulGem, Actor* apActor);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D1060 XB1.2.1 0x8234F938 PC1.2 0x005D0EC0 PC1.1 0x005C1A40 PC1.0 0x005C1E20 XB1.0 ?.
// FUNCTION PC1.2.1 0x005D0E40 XB1.2.1 0x82353CC8 PC1.2 0x005D0CA0 PC1.1 0x005C1840 PC1.0 0x005C1C20 XB1.0 ?.
inline SInt32 RepairMenu::GetClass()
{
    return 0x40B;
}

#endif
