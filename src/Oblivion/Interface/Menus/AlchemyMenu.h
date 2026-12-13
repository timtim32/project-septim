// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/AlchemyMenu.h).
#ifndef OBLIVION_ALCHEMYMENU_H
#define OBLIVION_ALCHEMYMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Misc/XKeyboardRequest.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"
class AlchemyItem;
class TESForm;

class EditableTextField;
class ItemChange;

// CLASS AlchemyMenu. Name src: EXE
class EffectItem;

// Type location src: OR PDB.
class AlchemyMenu : public Menu
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class RepairMenu;
public:
    // GLOBAL PC1.2.1 0x00B3B270 XB1.2.1 ? PC1.2 0x00B3B270 PC1.1 0x00AFBAE8 PC1.0 0x00AE2540 XB1.0 ?. Name src: OR PDB
    static SInt32 iSlot;
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eNameBackground = 2,
        eNameText = 3,
        eMorterIcon = 4,
        eAlembicIcon = 5,
        eCalcinatorIcon = 6,
        eRetortIcon = 7,
        eIngredientOne = 8,
        eIngredientTwo = 9,
        eIngredientThree = 10,
        eIngredientFour = 11,
        eEffectList = 12,
        eFocus = 13,
        eCreateButton = 14,
        eExitButton = 15,
        eScrollBar = 16,
        eScrollMarker = 17,
        eIngredientOneIcon = 18,
        eIngredientTwoIcon = 19,
        eIngredientThreeIcon = 20,
        eIngredientFourIcon = 21,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum APPARATUS_SETS
    {
        MORTOR_PESTLE_SET = 0,
        MORTOR_RETORT_SET = 1,
        MORTOR_ALEMBIC_SET = 2,
        MORTOR_CALCINATOR_SET = 3,
        RETORT_CALCINATOR_SET = 4,
        ALEMBIC_CALCINATOR_SET = 5,
    };
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005934D0 XB1.2.1 0x822F6A38 PC1.2 0x00593430 PC1.1 0x00586130 PC1.0 0x005862E0 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005934F0 XB1.2.1 0x822F82D8 PC1.2 0x00593450 PC1.1 0x00586150 PC1.0 0x00586300 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00593AF0 XB1.2.1 0x822F6980 PC1.2 0x00593A50 PC1.1 0x005869E0 PC1.0 0x00586B90 XB1.0 ?.
    virtual void DoIdle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00593C90 XB1.2.1 0x822F8C90 PC1.2 0x00593BF0 PC1.1 0x00586B70 PC1.0 0x00586D20 XB1.0 ?.
    virtual bool DoKey(SInt32 inputChar);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005935C0 XB1.2.1 0x822F85B0 PC1.2 0x00593520 PC1.1 0x00586210 PC1.0 0x005863C0 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005931B0 XB1.2.1 0x822F8EE0 PC1.2 0x00593110 PC1.1 0x00586500 PC1.0 0x005866B0 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005931C0 XB1.2.1 0x822F5E78 PC1.2 0x00593120 PC1.1 0x00586510 PC1.0 0x005866C0 XB1.0 ?.
    virtual ~AlchemyMenu();
    // FUNCTION PC1.2.1 0x00593050 XB1.2.1 0x822F5C58 PC1.2 0x00592FB0 PC1.1 0x005863B0 PC1.0 0x00586560 XB1.0 ?.
    AlchemyMenu();

private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00593710 XB1.2.1 0x822F8CF8 PC1.2 0x00593670 PC1.1 0x00586610 PC1.0 0x005867C0 XB1.0 ?.
    void UpdateName();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00592FB0 XB1.2.1 ? PC1.2 0x00592F10 PC1.1 0x005862E0 PC1.0 0x00586490 XB1.0 ?.
    void ReadyTextField();
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00594CA0 XB1.2.1 0x822F8758 PC1.2 0x00594C00 PC1.1 0x00587B90 PC1.0 0x00587D40 XB1.0 ?.
    void CreatePotion();
    // Refreshes the apparatus slots.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00594F00 XB1.2.1 0x822F8A88 PC1.2 0x00594E60 PC1.1 0x00587DD0 PC1.0 0x00587F80 XB1.0 ?.
    void UpdateIngredient(bool abFullUpdate);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00593CD0 XB1.2.1 0x822F6A78 PC1.2 0x00593C30 PC1.1 0x00586BB0 PC1.0 0x00586D60 XB1.0 ?.
    void UpdateListofEffects();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00593B20 XB1.2.1 0x822F8430 PC1.2 0x00593A80 PC1.1 0x00586A10 PC1.0 0x00586BC0 XB1.0 ?.
    void AddEffecttoList(EffectItem* apEffect, SInt32 aiIndex);
    // Closes the open alchemy menu.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005932B0 XB1.2.1 0x822F6348 PC1.2 0x00593210 PC1.1 0x00585E00 PC1.0 0x00585FB0 XB1.0 ?.
    static void Close();
    // Whether a form is one of the apparatus in use.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00593690 XB1.2.1 ? PC1.2 0x005935F0 PC1.1 0x00586350 PC1.0 0x00586500 XB1.0 ?.
    bool IsSelected(ItemChange* apItem);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00595080 XB1.2.1 0x822F6550 PC1.2 0x00594FE0 PC1.1 0x00587F50 PC1.0 0x00588100 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00592E80 XB1.2.1 0x822F6438 PC1.2 0x00592DE0 PC1.1 0x00585EC0 PC1.0 0x00586070 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00593370 XB1.2.1 0x822F66E8 PC1.2 0x005932D0 PC1.1 0x00585FF0 PC1.0 0x005861A0 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);

private:
    Tile* pNameBackground;                  // 28. Name src: OR PDB
    Tile* pNameText;                  // 2C. Name src: OR PDB
    Tile* pMorterIcon;                  // 30. Name src: OR PDB
    Tile* pAlembicIcon;                  // 34. Name src: OR PDB
    Tile* pCalcinatorIcon;                  // 38. Name src: OR PDB
    Tile* pRetortIcon;                  // 3C. Name src: OR PDB
    Tile* pIngredient[4];                   // 40. Name src: OR PDB
    Tile* pEffectList;                  // 50. Name src: OR PDB
    Tile* pFocus;                  // 54. Name src: OR PDB
    Tile* pCreateButton;                  // 58. Name src: OR PDB
    Tile* pExitButton;                  // 5C. Name src: OR PDB
    Tile* pScrollBar;                  // 60. Name src: OR PDB
    Tile* pScrollMarker;                  // 64. Name src: OR PDB
    Tile* pIngredientIcon[4];               // 68. Name src: OR PDB
    ItemChange* pMortor;            // 78. Name src: OR PDB
    ItemChange* pAlembic;           // 7C. Name src: OR PDB
    ItemChange* pCalcinator;        // 80. Name src: OR PDB
    ItemChange* pRetort;            // 84. Name src: OR PDB
    float fPotionChance;                    // 88. Name src: OR PDB
    float fScrollOffset;              // 8C. Name src: OR PDB
    Tile* pLastFocus;               // 90. Name src: OR PDB
    AlchemyItem* pNewPotion;                 // 94 created potion. Name src: OR PDB
    float fWeight;  // 98. Name src: OR PDB
    SInt32 iNumIngredients;  // 9C. Name src: OR PDB
    EditableTextField* pNameTextField; // A0. Name src: OR PDB
    char cNameEntry;                // A4. Name src: OR PDB
    bool bIsSucess;                 // A5. Name src: OR PDB
    char cDelayFocusHide;           // A6. Name src: OR PDB
public:
    UInt8 padA7;                    // A7. Name src: inferred
private:
    BSSimpleList<EffectItem*> selectedItemEffects;      // A8. Name src: OR PDB
public:
#ifdef XENON
    XKeyboardRequest kKeyboard;     // B0 Xbox only: name entry through the on-screen keyboard. Name src: inferred
#endif
    ItemChange* pIngredientItem[4];  // B0 chosen ingredients. Name src: OR PDB
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00593810 XB1.2.1 0x822F5F80 PC1.2 0x00593770 PC1.1 0x00586710 PC1.0 0x005868C0 XB1.0 ?.
    static Tile* Create(ItemChange* apMortor, ItemChange* apAlembic, ItemChange* apCalcinator, ItemChange* apRetort);
    // Name + value src: OR PDB
    static const int MaxEffects = 8;
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005931B0 XB1.2.1 0x822F8EE0 PC1.2 0x00593110 PC1.1 0x00586500 PC1.0 0x005866B0 XB1.0 ?.
inline SInt32 AlchemyMenu::GetClass()
{
    return 0x410;
}

#endif
