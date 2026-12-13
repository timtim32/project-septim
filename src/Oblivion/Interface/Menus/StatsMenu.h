// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/StatsMenu.h).
#ifndef OBLIVION_STATSMENU_H
#define OBLIVION_STATSMENU_H

#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS StatsMenu. Name src: EXE
class StatsMenu : public Menu
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DCB70 XB1.2.1 0x8235EB20 PC1.2 0x005DC960 PC1.1 0x005CD070 PC1.0 0x005CD1F0 XB1.0 ?.
    static Tile* Create();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        ePage1Tab = 1,
        ePage2Tab = 2,
        ePage3Tab = 3,
        ePage4Tab = 4,
        ePage5Tab = 5,
        eTabPrev = 8,
        eTabNext = 9,
        ePage1 = 10,
        ePage2 = 20,
        ePage3 = 30,
        ePage4 = 40,
        ePage5 = 50,
        ePage1Item = 14,
        ePage2Item = 24,
        ePage3Pane = 31,
        ePage3ScrollBar = 32,
        ePage3ScrollMarker = 33,
        ePage3Item = 34,
        ePage4Pane = 41,
        ePage4ScrollBar = 42,
        ePage4ScrollMarker = 43,
        ePage4Item = 44,
        ePage5Pane = 51,
        ePage5ScrollBar = 52,
        ePage5ScrollMarker = 53,
        ePage5Item = 54,
        eFocusBox = 60,
        ePopup = 61,
    };
    // FUNCTION PC1.2.1 0x005D9AD0 XB1.2.1 ? PC1.2 0x005D98C0 PC1.1 0x005CA2D0 PC1.0 0x005CA440 XB1.0 ?.
    StatsMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D9BE0 XB1.2.1 0x8235EF18 PC1.2 0x005D99D0 PC1.1 0x005CA430 PC1.0 0x005CA5A0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DA180 XB1.2.1 0x82360A50 PC1.2 0x005D9F70 PC1.1 0x005CA8C0 PC1.0 0x005CAA30 XB1.0 ?.
    virtual void DoIdle();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D9D70 XB1.2.1 0x82362F30 PC1.2 0x005D9B60 PC1.1 0x005CA390 PC1.0 0x005CA500 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005CA3B0 PC1.0 0x005CA520 XB1.0 ? StatsMenu::~StatsMenu.
    virtual ~StatsMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005DA050 XB1.2.1 0x823607C0 PC1.2 0x005D9E40 PC1.1 0x005CA790 PC1.0 0x005CA900 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005D9FE0 XB1.2.1 0x823606D0 PC1.2 0x005D9DD0 PC1.1 0x005CA730 PC1.0 0x005CA8A0 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005D9DA0 XB1.2.1 0x8235EFE8 PC1.2 0x005D9B90 PC1.1 0x005CA500 PC1.0 0x005CA670 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005DC520 XB1.2.1 0x82360A98 PC1.2 0x005DC310 PC1.1 0x005CCA40 PC1.0 0x005CCBC0 XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005DCD70 XB1.2.1 0x8235F3A0 PC1.2 0x005DCB60 PC1.1 0x005CD7F0 PC1.0 0x005CD970 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005DBBD0 XB1.2.1 0x8235F610 PC1.2 0x005DB9C0 PC1.1 0x005CC220 PC1.0 0x005CC390 XB1.0 ?.
    virtual void DoEnter(SInt32 aiID, Tile* apTarget);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005DA1A0 XB1.2.1 0x82360E10 PC1.2 0x005D9F90 PC1.1 0x005CA980 PC1.0 0x005CAAF0 XB1.0 ?.
    void UpdateActorValue(ActorValue::Index aeWhich);
private:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005DA8C0 XB1.2.1 0x823624F0 PC1.2 0x005DA6B0 PC1.1 0x005CB070 PC1.0 0x005CB1E0 XB1.0 ?.
    void AddMiscItem(const char* apName, UInt32 aiValue, UInt32 aiIndex);
public:
    // Fills the name, race, birthsign, class and level fields.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x005DBB00 XB1.2.1 0x82360BB8 PC1.2 0x005DB8F0 PC1.1 0x005CB0E0 PC1.0 0x005CB250 XB1.0 ?.
    void UpdatePlayerName();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DC630 XB1.2.1 0x82361CA0 PC1.2 0x005DC420 PC1.1 0x005CCB50 PC1.0 0x005CCCD0 XB1.0 ?.
    void AddSkills();
    // Whether all tiles were found.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005D9B80 XB1.2.1 ? PC1.2 0x005D9970 PC1.1 0x005CA3C0 PC1.0 0x005CA530 XB1.0 ?.
    bool IsWellFormedMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DC950 XB1.2.1 0x823621A8 PC1.2 0x005DC740 PC1.1 0x005CCE60 PC1.0 0x005CCFE0 XB1.0 ?.
    void UpdateFactions();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DA930 XB1.2.1 0x82362598 PC1.2 0x005DA720 PC1.1 0x005CB1A0 PC1.0 0x005CB310 XB1.0 ?.
    void UpdateMisc();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005D9CB0 XB1.2.1 0x82360D28 PC1.2 0x005D9AA0 PC1.1 0x005CA8E0 PC1.0 0x005CAA50 XB1.0 ?.
    void UpdateLevelProgression();
    // Refreshes every part of the menu.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DCEF0 XB1.2.1 0x822D5BC8 PC1.2 0x005DCCE0 PC1.1 0x005CE4C0 PC1.0 0x005CE640 XB1.0 ?.
    void UpdateAll();
#if defined(XENON) || defined(VIBLIVION_SDL)
    // Fades out the popup of the open stats menu.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82362E50 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void HidePopup();
#endif

private:
    Tile* pPage1; // 28. Name src: OR PDB
    Tile* pPage2; // 2C. Name src: OR PDB
    Tile* pPage3;                  // 30 tab. Name src: OR PDB
    Tile* pPage4;                  // 34 tab. Name src: OR PDB
    Tile* pPage5;                  // 38 tab. Name src: OR PDB
    Tile* pPage3Pane; // 3C. Name src: OR PDB
    Tile* pPage3ScrollBar;                  // 40. Name src: OR PDB
    Tile* pPage4Pane; // 44. Name src: OR PDB
    Tile* pPage4ScrollBar;                  // 48. Name src: OR PDB
    Tile* pPage5Pane; // 4C. Name src: OR PDB
    Tile* pPage5ScrollBar;                  // 50. Name src: OR PDB
    Tile* pFocusBox;                  // 54. Name src: OR PDB
    Tile* pPopup;                  // 58. Name src: OR PDB
    float fScrollOffset;                    // 5C. Name src: OR PDB
    Tile* pAllSkills[21];             // 60. Name src: OR PDB
};

class Setting;
template <class T> class SettingT;
class GameSettingCollection;
// Game settings naming the three specializations. Name src: OR PDB
namespace GSSpecializationNames
{
    // GLOBAL PC1.2.1 0x00B10D90 XB1.2.1 ? PC1.2 0x00B10D90 PC1.1 0x00AD1D2C PC1.0 0x00ABC72C XB1.0 ?. Name src: OR PDB
    extern SettingT<GameSettingCollection>* SpecNameGameSettings[3];
    const char* GetSpecializationName(SPECIALIZATION aeSpecialization);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D9D70 XB1.2.1 0x82362F30 PC1.2 0x005D9B60 PC1.1 0x005CA390 PC1.0 0x005CA500 XB1.0 ?.
// FUNCTION PC1.2.1 0x005D9D60 XB1.2.1 0x82362F98 PC1.2 0x005D9B50 PC1.1 0x005CA380 PC1.0 0x005CA4F0 XB1.0 ?.
inline SInt32 StatsMenu::GetClass()
{
    return 0x3EB;
}

#endif
