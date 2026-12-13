// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/HUDInfoMenu.h).
#ifndef OBLIVION_HUDINFOMENU_H
#define OBLIVION_HUDINFOMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Types.h"

class TESObjectREFR;

// Type location src: OR PDB.
// CLASS HUDInfoMenu. Name src: EXE
class HUDInfoMenu : public Menu
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eName = 1,
        eValue = 2,
        eWeight = 3,
        eDamage = 4,
        eArmor = 5,
        eQuality = 6,
        eHealth = 7,
        eUses = 8,
        eDest = 9,
        eLock = 10,
        eActionHint = 11,
    };
    // FUNCTION PC1.2.1 0x005A4810 XB1.2.1 0x82311018 PC1.2 0x005A4680 PC1.1 0x00596D20 PC1.0 0x00596F20 XB1.0 ?.
    HUDInfoMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A4700 XB1.2.1 0x8230FC20 PC1.2 0x005A4560 PC1.1 0x00596DB0 PC1.0 0x00596F60 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Tile* GetTileByID(SInt32 aiID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A4800 XB1.2.1 0x82311088 PC1.2 0x005A4670 PC1.1 0x00596D10 PC1.0 0x00596F10 XB1.0 ?.
    virtual SInt32 GetClass();
    // Name & args src: EXE.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00596D40 PC1.0 0x00596F40 XB1.0 ? HUDInfoMenu::~HUDInfoMenu.
    virtual ~HUDInfoMenu() { pInstance = 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A5540 XB1.2.1 0x8230FCD0 PC1.2 0x005A53B0 PC1.1 0x00597B50 PC1.0 0x00597D10 XB1.0 ?.
    virtual void DoIdle();

    // Shows the crosshair info of a reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A4980 XB1.2.1 0x8230FD58 PC1.2 0x005A47F0 PC1.1 0x00596FF0 PC1.0 0x005971B0 XB1.0 ?.
    static bool SetInfoForRef(TESObjectREFR* ref, bool abTelekinesis, bool abSameOkay);
    // Drops a trailing space from a name.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void ParseBSString(BSStringT<char>& arString);

    // Creates the menu from hud_info_menu.xml.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A4840 XB1.2.1 0x8230F9E0 PC1.2 0x005A46B0 PC1.1 0x00596EB0 PC1.0 0x00597070 XB1.0 ?.
    static Tile* Create();
    // Checks that all tiles are attached.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A46B0 XB1.2.1 ? PC1.2 F0x005B3B40 PC1.1 0x00596D60 PC1.0 F0x005B2060 XB1.0 ?.
    bool IsWellFormedMenu();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A47E0 XB1.2.1 ? PC1.2 0x005A4650 PC1.1 0x00596E90 PC1.0 0x00597050 XB1.0 ?.
    static bool ClearLastObjectIfItIs(TESObjectREFR* apObject);
    // Y of the info tile, the screen height without one.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A47B0 XB1.2.1 ? PC1.2 0x005A4620 PC1.1 0x00596E60 PC1.0 0x00597020 XB1.0 ?.
    static SInt32 GetTopOfInfo();
#if defined(XENON) || defined(VIBLIVION_SDL)
    // Shows the pad button bound to activate (the instance's tile without a tile).
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82310F98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void UpdateActivateButton(Tile* apTile);
#endif

    // GLOBAL PC1.2.1 0x00B3B33C XB1.2.1 0x82AF0F8C PC1.2 0x00B3B33C PC1.1 0x00AFC094 PC1.0 0x00AE2A94 XB1.0 ?. Name src: OR PDB
    static HUDInfoMenu* pInstance;

private:
    Tile* pName; // 28. Name src: OR PDB
    Tile* pValue; // 2C. Name src: OR PDB
    Tile* pWeight; // 30. Name src: OR PDB
    Tile* pDamage; // 34. Name src: OR PDB
    Tile* pArmor; // 38. Name src: OR PDB
    Tile* pQuality; // 3C. Name src: OR PDB
    Tile* pHealth; // 40. Name src: OR PDB
    Tile* pUses; // 44. Name src: OR PDB
    Tile* pDest; // 48. Name src: OR PDB
    Tile* pLock; // 4C. Name src: OR PDB
    Tile* pActionHint; // 50. Name src: OR PDB
    TESObjectREFR* pLastObject;     // 54. Name src: OR PDB
    SInt32 iUpdateCounter;            // 58. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline Tile* HUDInfoMenu::GetTileByID(SInt32 aiID)
{
    if (aiID == 1)
        return pName;
    else if (aiID == 2)
        return pValue;
    else if (aiID == 3)
        return pWeight;
    else if (aiID == 4)
        return pDamage;
    else if (aiID == 5)
        return pArmor;
    else if (aiID == 6)
        return pQuality;
    else if (aiID == 7)
        return pHealth;
    else if (aiID == 8)
        return pUses;
    else if (aiID == 9)
        return pDest;
    else if (aiID == 10)
        return pLock;
    else if (aiID == 11)
        return pActionHint;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A4800 XB1.2.1 0x82311088 PC1.2 0x005A4670 PC1.1 0x00596D10 PC1.0 0x00596F10 XB1.0 ?.
inline SInt32 HUDInfoMenu::GetClass()
{
    return 0x3ED;
}

#endif
