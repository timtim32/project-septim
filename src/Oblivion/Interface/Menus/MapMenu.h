// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/MapMenu.h).
#ifndef OBLIVION_MAPMENU_H
#define OBLIVION_MAPMENU_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menu.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "Types.h"

class TESObjectREFR;
class TESWorldSpace;

class TESQuest;
class TESQuestTarget;
class NiNode;

// Type location src: OR PDB.
// CLASS MapMenu. Name src: EXE
class MapMenu : public Menu
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // GLOBAL PC1.2.1 0x00B1437C XB1.2.1 ? PC1.2 0x00B1437C PC1.1 0x00AD4DC4 PC1.0 0x00ABF7D4 XB1.0 ?. Name src: OR PDB
    static bool bFogOfWarEnabled;
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B8DC0 XB1.2.1 0x82331658 PC1.2 0x005B8BD0 PC1.1 0x005A8B20 PC1.0 0x005A8E20 XB1.0 ?.
    static void HandleTravelResult();
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumUserTraits
    {
        eUserListIndex = 4014,
        eUserName = 4015,
        eUserCol1 = 4016,
        eUserCol2 = 4017,
        eUserCol3 = 4018,
        eUserCol4 = 4019,
        eUserIcon = 4020,
        eUserCol4S = 4021,
        eUserVisible = 4022,
        eUserType = 4023,
        eUserColEquiped = 4024,
        eUserMagicIndex = 4025,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eBackground = 9,
        eLocalTab = 1,
        eWorldTab = 2,
        eActiveTab = 3,
        eLogTab = 4,
        eCompleteTab = 5,
        eTabPrev = 7,
        eTabNext = 8,
        eScrollBar = 11,
        eScrollMarker = 12,
        eItemList = 13,
        eDefaultWorldFocus = 21,
        eDefaultLocalFocus = 22,
        eFocus = 23,
        eMapIt = 31,
        eBack = 32,
        eWorldMap = 41,
        eWorldFocus = 42,
        eWorldMapIcon = 43,
        eLocalGrab = 45,
        eLocalLayout = 46,
        eLocalMap = 47,
        eLocalIcons = 48,
        eLocalIcon = 49,
        eQuestItem = 51,
        eQuestComplete = 52,
        eQuestDetail = 53,
        eQuestActive = 54,
        eCurrentQuestHistory = 55,
        eWorldMapCursor = 61,
        eLocalMapCursor = 62,
        eWorldMapWindow = 63,
        eMainBars = 9001,
        eMainWeapon = 9002,
        eMainMagic = 9003,
        eMainCompass = 9004,
    };
    // FUNCTION PC1.2.1 0x005B7360 XB1.2.1 0x8232B0A8 PC1.2 0x005B7170 PC1.1 0x005A9E40 PC1.0 0x005AA140 XB1.0 ?.
    MapMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B7480 XB1.2.1 0x82333DA0 PC1.2 0x005B7290 PC1.1 0x005A9F50 PC1.0 0x005AA250 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005B7490 XB1.2.1 ? PC1.2 0x005B72A0 PC1.1 0x005A9F60 PC1.0 0x005AA260 XB1.0 ?.
    virtual ~MapMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B7150 XB1.2.1 ? PC1.2 0x005B6F60 PC1.1 0x005A8650 PC1.0 0x005A8950 XB1.0 ?.
    static void Destroy();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B70F0 XB1.2.1 0x8232D770 PC1.2 0x005B6F00 PC1.1 0x005A85F0 PC1.0 0x005A88F0 XB1.0 ?.
    virtual void DoIdle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B6670 XB1.2.1 0x8232B6F0 PC1.2 0x005B6480 PC1.1 0x005A7FA0 PC1.0 0x005A82A0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B6C90 XB1.2.1 0x8232CA08 PC1.2 0x005B6AA0 PC1.1 0x005A81E0 PC1.0 0x005A84E0 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B6FA0 XB1.2.1 0x8232CFF8 PC1.2 0x005B6DB0 PC1.1 0x005A84C0 PC1.0 0x005A87C0 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005B68F0 XB1.2.1 0x8232B8B0 PC1.2 0x005B6700 PC1.1 0x005A8120 PC1.0 0x005A8420 XB1.0 ?.
    virtual void DoDownClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BB880 XB1.2.1 0x8232BBB0 PC1.2 0x005BB690 PC1.1 0x005ACC10 PC1.0 0x005ACF20 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B7020 XB1.2.1 0x8232D0D0 PC1.2 0x005B6E30 PC1.1 0x005A8530 PC1.0 0x005A8830 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B69B0 XB1.2.1 0x8232BA08 PC1.2 0x005B67C0 PC1.1 0x005A8850 PC1.0 0x005A8B50 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BC180 XB1.2.1 0x8232D268 PC1.2 0x005BBF90 PC1.1 0x005AD550 PC1.0 0x005AD860 XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);
    // Creates the map menu. Name inferred from MagicMenu::Create.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BB6C0 XB1.2.1 0x8232B2E8 PC1.2 0x005BB4D0 PC1.1 0x005ACA60 PC1.0 0x005ACD70 XB1.0 ?.
    static Tile* Create();
    // Refreshes the open map menu.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x005BB1B0 XB1.2.1 0x82331118 PC1.2 0x005BAFC0 PC1.1 0x005AC580 PC1.0 0x005AC890 XB1.0 ?.
    static void UpdateCurrentPage();
    // Refreshes a journal page.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BA4D0 XB1.2.1 0x8232F838 PC1.2 0x005BA2E0 PC1.1 0x005AB960 PC1.0 0x005ABC70 XB1.0 ?.
    static void UpdateLocalMap(bool abRecenter);
private:
    // Answers the map marker question.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BB350 XB1.2.1 0x82331AF8 PC1.2 0x005BB160 PC1.1 0x005AC710 PC1.0 0x005ACA20 XB1.0 ?.
    static void MarkerSetFunc();
public:
    // Shows the map marker info of a quest.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BACB0 XB1.2.1 0x82330A30 PC1.2 0x005BAAC0 PC1.1 0x005AC0A0 PC1.0 0x005AC3B0 XB1.0 ?.
    static void UpdateLog(TESQuest* apQuest);
    // Refreshes the local map.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B91E0 XB1.2.1 0x8232DFA0 PC1.2 0x005B8FF0 PC1.1 0x005AA810 PC1.0 0x005AAB10 XB1.0 ?.
    static Tile* UpdateWorldMap();
    // Switches to a tab of the journal.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BB210 XB1.2.1 0x823313D8 PC1.2 0x005BB020 PC1.1 0x005AC5E0 PC1.0 0x005AC8F0 XB1.0 ?.
    void SwitchTabs(SInt32 aiID, Tile* apTarget);
private:
    // Scrolls the world map by an offset.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B7550 XB1.2.1 0x823321E8 PC1.2 0x005B7360 PC1.1 0x005A8D20 PC1.0 0x005A9020 XB1.0 ?.
    NiNode* CreateLocalMap();
public:
    // Converts local map coordinates to world coordinates in place.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B7180 XB1.2.1 0x82333B18 PC1.2 0x005B6F90 PC1.1 0x005A8680 PC1.0 0x005A8980 XB1.0 ?.
    void CreatePlayerMarker(float* apX, float* apY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B87D0 XB1.2.1 0x823302F0 PC1.2 0x005B85E0 PC1.1 0x005AA010 PC1.0 0x005AA310 XB1.0 ?.
    Tile* AddIconToLocalMap(float afX, float afY, const char* apLabel, SInt32 aiType, bool abFastTravel, SInt32 aiDepthAdj,
                       bool abTarget, SInt32 aiAlpha, bool abThroughLoadDoor, bool abIsQuestMarker, bool abIsPlayerMarker);

private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B67F0 XB1.2.1 ? PC1.2 0x005B6600 PC1.1 - PC1.0 - XB1.0 ?.
    void CenterMapAt(float afX, float afY, bool abWorldMap);
    // Moves the world or local map tile to the given scroll position.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82331A68 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMapPosition(float afX, float afY, bool abWorldMap);
#if defined(XENON) || defined(VIBLIVION_SDL)
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82331960 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void ScrollMap(float afX, float afY, bool abWorldMap);
public:
    // Whether the map menu is up on the world or local map page (the right stick drives its cursor).
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82331210 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static bool IsMapCursorActive();
private:
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B8D00 XB1.2.1 0x823312F8 PC1.2 0x005B8B10 PC1.1 0x005AA520 PC1.0 0x005AA820 XB1.0 ?.
    Tile* InsertItem(const char* apName, SInt32 aiID);
public:
    // Whether all of the menu tiles were found.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B65F0 XB1.2.1 0x8232B5F0 PC1.2 0x005B6400 PC1.1 0x005A7F00 PC1.0 0x005A8200 XB1.0 ?.
    bool IsWellFormedMenu();
private:
    // Refreshes the map markers.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B8FC0 XB1.2.1 0x82331F10 PC1.2 0x005B8DD0 PC1.1 0x005AA5D0 PC1.0 0x005AA8D0 XB1.0 ?.
    void UpdatePlaceAndTime(SInt32 aiPage);

    Tile* pBackground;                  // 28. Name src: OR PDB
    Tile* pLocalTab;                  // 2C. Name src: OR PDB
    Tile* pWorldTab;                  // 30. Name src: OR PDB
    Tile* pActiveTab;                  // 34. Name src: OR PDB
    Tile* pLogTab;                  // 38. Name src: OR PDB
    Tile* pCompleteTab;                  // 3C. Name src: OR PDB
    Tile* pScrollBar;                  // 40. Name src: OR PDB
    Tile* pScrollMarker;                  // 44. Name src: OR PDB
    Tile* pItemList;                  // 48. Name src: OR PDB
    Tile* pFocus;                  // 4C. Name src: OR PDB
    Tile* pMapIt;                  // 50. Name src: OR PDB
    Tile* pBack;                  // 54. Name src: OR PDB
    Tile* pWorldMap;                  // 58. Name src: OR PDB
    Tile* pWorldFocus;                  // 5C. Name src: OR PDB
    Tile* pLocalLayout;                  // 60. Name src: OR PDB
    Tile* pLocalMap;                  // 64. Name src: OR PDB
    Tile* pLocalIcons;                  // 68. Name src: OR PDB
    Tile* pWorldMapCursor;                  // 6C. Name src: OR PDB
    Tile* pLocalMapCursor;                  // 70. Name src: OR PDB
    Tile* pWorldMapWindow;                  // 74. Name src: OR PDB
    Tile* pLastFocus;                   // 78. Name src: OR PDB
    bool bCompleted;                // 7C. Name src: OR PDB
public:
    UInt8 pad7D[3];                 // 7D. Name src: inferred
private:
    TESQuest* pActiveQuest;         // 80. Name src: OR PDB
    char cDelayFocusHide;               // 84. Name src: OR PDB
public:
    UInt8 pad85[0x3];               // 85. Name src: inferred
private:
    float iMouseDownX;              // 88. Name src: OR PDB
    float iMouseDownY;              // 8C. Name src: OR PDB
    UInt32 iLocalMapWidth;          // 90. Name src: OR PDB
    UInt32 iLocalMapHeight;         // 94. Name src: OR PDB
    UInt32 iWorldMapWidth;              // 98. Name src: OR PDB
    UInt32 iWorldMapHeight;             // 9C. Name src: OR PDB
    SInt32 iWorldMapXMin;              // A0. Name src: OR PDB
    SInt32 iWorldMapXMax;              // A4. Name src: OR PDB
    SInt32 iWorldMapYMin;              // A8. Name src: OR PDB
    SInt32 iWorldMapYMax;              // AC. Name src: OR PDB
    BSStringT<char> xTravelTargetName;                // B0. Name src: OR PDB
    NiPoint3 xTravelTargetPos;        // B8. Name src: OR PDB
    BSSimpleList<TESObjectREFR*>* pMapMarkerList;     // C4. Name src: OR PDB
    BSSimpleList<TESObjectREFR*>* pTeleportDoorList;     // C8. Name src: OR PDB
    BSSimpleList<TESQuestTarget*>* pQuestList;  // CC. Name src: OR PDB
    TESWorldSpace* pWorldSpace;                   // D0. Name src: OR PDB
    float fMarkerX;                    // D4. Name src: OR PDB
    float fMarkerY;                    // D8. Name src: OR PDB
    bool bIsLocalMarker;                    // DC. Name src: OR PDB
public:
    UInt8 padDD[3];                 // DD. Name src: inferred
private:
    Tile* pWorldMapMarker;                   // E0. Name src: OR PDB
    float fWorlMapStartX;        // E4. Name src: OR PDB
    float fWorlMapStartY;        // E8. Name src: OR PDB
    float fLocalMapStartX;          // EC. Name src: OR PDB
    float fLocalMapStartY;          // F0. Name src: OR PDB
    Tile* pLastWorldFocus;                  // F4. Name src: OR PDB
    Tile* pWorldMapPlayerArrow;                   // F8. Name src: OR PDB
    Tile* pLocalMapPlayerArrow;                    // FC. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B7480 XB1.2.1 0x82333DA0 PC1.2 0x005B7290 PC1.1 0x005A9F50 PC1.0 0x005AA250 XB1.0 ?.
inline SInt32 MapMenu::GetClass()
{
    return 0x3FF;
}

#endif
