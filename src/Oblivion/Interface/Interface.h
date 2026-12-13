// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Interface.h).
#ifndef OBLIVION_INTERFACE_INTERFACE_H
#define OBLIVION_INTERFACE_INTERFACE_H

#include "Oblivion/Interface/Tile.h"
#include "TESShared/ActorValue.h"
#include "Types.h"

class Actor;
class EffectItem;
class InterfaceManager;
class InventoryMenu;
class ItemChange;
class MagicItem;
class MagicMenu;
class NiPoint3;
class PersuasionMenu;
class StatsMenu;
class TESClass;
class TESGameSoundHandle;
class TESObjectBOOK;
class TESForm;
class BSRenderedTexture;
class TESObjectREFR;
class TESTopic;
class Tile;

// Type location src: OR PDB.
// CLASS Interface. Name src: OR PDB
class Interface
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0050AA10 XB1.2.1 ? PC1.2 0x0050AB60 PC1.1 0x004FB2A0 PC1.0 0x004FB790 XB1.0 ?.
    static void Print(const char* apText, SInt32 aiLevel);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B8E0 XB1.2.1 ? PC1.2 0x0057B7E0 PC1.1 0x0056EC20 PC1.0 0x0056EE20 XB1.0 ?.
    static SInt32 Print(const char* apText, float afX, float afY, SInt32 aiJustify, SInt32 aiLine);
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumMenus
    {
        eNoMenu = 0,
        eMainFour = 1,
        eOtherRoot = 2,
        eConsoleMenu = 3,
        eMessageMenu = 1001,
        eInventoryMenu = 1002,
        eStatsMenu = 1003,
        eHUDMainMenu = 1004,
        eHUDInfoMenu = 1005,
        eHUDReticle = 1006,
        eLoadingMenu = 1007,
        eContainerMenu = 1008,
        eDialogMenu = 1009,
        eHUDSubtitleMenu = 1010,
        eGenericMenu = 1011,
        eSleepWaitMenu = 1012,
        ePauseMenu = 1013,
        eLockPickMenu = 1014,
        eOptionsMenu = 1015,
        eQuantityMenu = 1016,
        eAudioMenu = 1017,
        eVideoMenu = 1018,
        eVideoDisplayMenu = 1019,
        eGameplayMenu = 1020,
        eControlsMenu = 1021,
        eMagicMenu = 1022,
        eMapMenu = 1023,
        eMagicPopupMenu = 1024,
        eNegotiateMenu = 1025,
        eBookMenu = 1026,
        eLevelUpMenu = 1027,
        eTrainingMenu = 1028,
        eBirthSignMenu = 1029,
        eClassMenu = 1030,
        eSkillsMenu = 1032,
        ePersuasionMenu = 1034,
        eRepairMenu = 1035,
        eRaceSexMenu = 1036,
        eSpellPurchaseMenu = 1037,
        eLoadMenu = 1038,
        eSaveMenu = 1039,
        eAlchemyMenu = 1040,
        eSpellMakingMenu = 1041,
        eEnchantmentMenu = 1042,
        eEffectSettingMenu = 1043,
        eMainMenu = 1044,
        eBreathMenu = 1045,
        eQuickKeysMenu = 1046,
        eCreditsMenu = 1047,
        eSigilStoneMenu = 1048,
        eRechargeMenu = 1049,
        eDownloadsMenu = 1050,
        eTextEditMenu = 1051,
    };
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005790E0 XB1.2.1 0x822D2AA0 PC1.2 0x00578FE0 PC1.1 0x0056C260 PC1.0 0x0056C460 XB1.0 ?.
    static bool IsMenuIDVisible(Interface::enumMenus aeMenuID, UInt32 abFadeStatesThatCountAsVisible);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057C140 XB1.2.1 0x822D2658 PC1.2 0x0057C040 PC1.1 0x0056F500 PC1.0 0x0056F700 XB1.0 ?.
    static bool IsTopMenuID(Interface::enumMenus aeMenuID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00579540 XB1.2.1 0x822D3198 PC1.2 0x00579440 PC1.1 0x0056C6E0 PC1.0 0x0056C8E0 XB1.0 ?.
    static TESObjectREFR* GetActivateREFR();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057C200 XB1.2.1 ? PC1.2 0x0057C100 PC1.1 0x0056F5C0 PC1.0 0x0056F7C0 XB1.0 ?.
    static void ToggleDebugTextVisible();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057AA90 XB1.2.1 0x822D6070 PC1.2 0x0057A990 PC1.1 0x0056DD60 PC1.0 0x0056DF60 XB1.0 ?.
    static void CloseContainer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B600 XB1.2.1 0x822D7468 PC1.2 0x0057B500 PC1.1 0x0056E920 PC1.0 0x0056EB20 XB1.0 ?.
    static void ClosePauseMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A060 XB1.2.1 0x822D4848 PC1.2 0x00579F60 PC1.1 0x0056D300 PC1.0 0x0056D500 XB1.0 ?.
    static void UpdateMap();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A260 XB1.2.1 0x822D4EA8 PC1.2 0x0057A160 PC1.1 0x0056D500 PC1.0 0x0056D700 XB1.0 ?.
    static void UpdateMagic();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A3B0 XB1.2.1 0x822D53C8 PC1.2 0x0057A2B0 PC1.1 0x0056D650 PC1.0 0x0056D850 XB1.0 ?.
    static void UpdateInventory(bool abForceUpdate);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsInMenuMode();
    // GLOBAL PC1.2.1 0x00B3A6D0 XB1.2.1 ? PC1.2 0x00B3A6D0 PC1.1 0x00AFA998 PC1.0 0x00AE1448 XB1.0 ?. Name src: OR PDB
    static bool bIsDroppingInInventory;
    // GLOBAL PC1.2.1 0x00B3A6D3 XB1.2.1 ? PC1.2 0x00B3A6D3 PC1.1 0x00AFA99B PC1.0 0x00AE144B XB1.0 ?. Name src: OR PDB
    static bool bIsLoadingNewGame;
    // GLOBAL PC1.2.1 0x00B3A6D2 XB1.2.1 ? PC1.2 0x00B3A6D2 PC1.1 0x00AFA99A PC1.0 0x00AE144A XB1.0 ?. Name src: OR PDB
    static bool bIsFastTraveling;
    // GLOBAL PC1.2.1 0x00B3A6D1 XB1.2.1 ? PC1.2 0x00B3A6D1 PC1.1 0x00AFA999 PC1.0 0x00AE1449 XB1.0 ?. Name src: OR PDB
    static bool bNeedLevelUpMenu;
    // GLOBAL PC1.2.1 0x00B131F8 XB1.2.1 0x82A66C30 PC1.2 0x00B131F8 PC1.1 0x00AD3DF4 PC1.0 0x00ABE804 XB1.0 ?. Name src: OR PDB
    static SInt32 iServiceFlag;
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumTargetType
    {
        eNone = 0,
        eTake = 1,
        eOpen = 2,
        eSit = 3,
        eActivate = 4,
        eSleep = 5,
        eRead = 6,
        eTalk = 7,
        eOpenDoor = 8,
        eHorse = 9,
        eCrown = 10,
        eVampire = 11,
        eEquip = 12,
        eUnequip = 13,
        eDrink = 14,
        eEat = 15,
        eRecharge = 16,
        eBrew = 17,
        eApply = 18,
        eRepair = 19,
        eNumTargetTypes = 20,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumParamType
    {
        eINT = 0,
        eFLOAT = 1,
        eSTRING = 2,
        eDONE = 3,
        eVALUE = 4,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumLoadingSection
    {
        eLoadingTESDataHandler = 0,
        eLoadingCellGrid = 1,
        eLoadingCellModels = 2,
        eLoadingInterface = 3,
        eLoadingNumSections = 4,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumGamepadButtons
    {
        eButtonNone = 0,
        eButtonDPadUp = 1,
        eButtonDPadDown = 2,
        eButtonDPadRight = 3,
        eButtonDPadLeft = 4,
        eButtonStart = 5,
        eButtonBack = 6,
        eButtonLThumb = 7,
        eButtonRThumb = 8,
        eButtonA = 9,
        eButtonB = 10,
        eButtonX = 11,
        eButtonY = 12,
        eButtonLT = 13,
        eButtonRT = 14,
        eButtonLB = 15,
        eButtonRB = 16,
        eButtonDownEvent = 2,
        eButtonUpEvent = 1,
        eButtonStillDownEvent = 0,
        eButtonIdleEvent = -1,
        eButtonClick = -2,
    };
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00578CF0 XB1.2.1 0x822D3CF0 PC1.2 0x00578BF0 PC1.1 0x0056CAA0 PC1.0 0x0056CCA0 XB1.0 ?.
    static void ToggleReticle(SInt32 abForceSetTo);
    // Shows a crosshair state when the player has 3D.
    static void SetCrosshairTargetType(enumTargetType aiValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057AA20 XB1.2.1 0x822D5F90 PC1.2 0x0057A920 PC1.1 0x0056DCF0 PC1.0 0x0056DEF0 XB1.0 ?.
    static Tile* CreateClassMenu(TESClass* apClass);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B4C0 XB1.2.1 0x822D7228 PC1.2 0x0057B3C0 PC1.1 0x0056E7E0 PC1.0 0x0056E9E0 XB1.0 ?.
    static void CloseSleepMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057CAC0 XB1.2.1 0x822D3520 PC1.2 0x0057C9C0 PC1.1 0x0056FB60 PC1.0 0x0056FD60 XB1.0 ?.
    static void ShowMenus();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00579930 XB1.2.1 ? PC1.2 0x00579830 PC1.1 0x0056CB50 PC1.0 0x0056CD50 XB1.0 ?.
    static void WarningPrepCursor();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00579970 XB1.2.1 ? PC1.2 0x00579870 PC1.1 0x0056CB90 PC1.0 0x0056CD90 XB1.0 ?.
    static void WarningUpdateCursor();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005791A0 XB1.2.1 0x822D2C30 PC1.2 0x005790A0 PC1.1 0x0056C330 PC1.0 0x0056C530 XB1.0 ?.
    static void PreIdleStuff();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00579220 XB1.2.1 0x822D2CE0 PC1.2 0x00579120 PC1.1 0x0056C3B0 PC1.0 0x0056C5B0 XB1.0 ?.
    static void PostIdleStuff();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00579260 XB1.2.1 0x822D2D38 PC1.2 0x00579160 PC1.1 0x0056C3F0 PC1.0 0x0056C5F0 XB1.0 ?.
    static void Click(BSRenderedTexture* ap3DTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005792B0 XB1.2.1 ? PC1.2 0x005791B0 PC1.1 0x0056C440 PC1.0 0x0056C640 XB1.0 ?.
    static void SwapBuffers();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00578DA0 XB1.2.1 ? PC1.2 0x00578CA0 PC1.1 0x0056CF30 PC1.0 0x0056D130 XB1.0 ?.
    static void CloseMessageMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00578E10 XB1.2.1 ? PC1.2 0x00578D10 PC1.1 0x0056EDF0 PC1.0 0x0056EFF0 XB1.0 ?.
    static void CreateLoadingMenu(TESForm* apLocation);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00578E30 XB1.2.1 ? PC1.2 0x00578D30 PC1.1 0x0056EE10 PC1.0 0x0056F010 XB1.0 ?.
    static void CloseLoadingMenu();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00578E90 XB1.2.1 0x822D7D30 PC1.2 0x00578D90 PC1.1 0x0056EE70 PC1.0 0x0056F070 XB1.0 ?.
    static void SetSectionPercentages(float* afSectionPercentage);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00579770 XB1.2.1 0x822D3A18 PC1.2 0x00579670 PC1.1 0x0056C910 PC1.0 0x0056CB10 XB1.0 ?.
    static void EmergencyCloseAllMenusAndBreakStuff();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00579870 XB1.2.1 0x822D3C08 PC1.2 0x00579770 PC1.1 0x0056CA20 PC1.0 0x0056CC20 XB1.0 ?.
    static void AboutToChangeCells();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static char GetStatsPageNumber();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static char GetInventoryPageNumber();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static char GetMagicPageNumber();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static char GetMapPageNumber();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SInt32 GetCurrentMainMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A7D0 XB1.2.1 0x822D5AD0 PC1.2 0x0057A6D0 PC1.1 0x0056DA80 PC1.0 0x0056DC80 XB1.0 ?.
    static void UpdateLevelProgression();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057CC00 XB1.2.1 0x822D3748 PC1.2 0x0057CB00 PC1.1 0x0056FCB0 PC1.0 0x0056FEB0 XB1.0 ?.
    static void HideMenus();
    // Names unknown.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00578CC0 XB1.2.1 ? PC1.2 0x00578BC0 PC1.1 0x0056C040 PC1.0 0x0056C240 XB1.0 ?.
    static void Init(bool abInitialLoad);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00578CD0 XB1.2.1 0x822D2E00 PC1.2 0x00578BD0 PC1.1 0x0056C050 PC1.0 0x0056C250 XB1.0 ?.
    static void InitSecond();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00578DF0 XB1.2.1 ? PC1.2 0x00578CF0 PC1.1 0x0056E700 PC1.0 0x0056E900 XB1.0 ?.
    static bool CheckGenericQueue();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00578E00 XB1.2.1 ? PC1.2 0x00578D00 PC1.1 0x0056ECB0 PC1.0 0x0056EEB0 XB1.0 ?.
    static void ChaseBarUpdate();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00578EF0 XB1.2.1 ? PC1.2 0x00578DF0 PC1.1 0x0056C070 PC1.0 0x0056C270 XB1.0 ?.
    static void Free();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00578FA0 XB1.2.1 0x822D2500 PC1.2 0x00578EA0 PC1.1 0x0056C120 PC1.0 0x0056C320 XB1.0 ?.
    static bool GetEnteringMenuMode();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00579370 XB1.2.1 ? PC1.2 0x00579270 PC1.1 0x0056C500 PC1.0 0x0056C700 XB1.0 ?.
    static void UpdateScreenShape(SInt32 isizex, SInt32 isizey);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005794C0 XB1.2.1 0x822D30C0 PC1.2 0x005793C0 PC1.1 0x0056C660 PC1.0 0x0056C860 XB1.0 ?.
    static void SetPickREFR(TESObjectREFR* apRef);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005796F0 XB1.2.1 0x822D3448 PC1.2 0x005795F0 PC1.1 0x0056C890 PC1.0 0x0056CA90 XB1.0 ?.
    static bool IsActivatePickFuzzy();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00579640 XB1.2.1 0x822D3348 PC1.2 0x00579540 PC1.1 0x0056C7E0 PC1.0 0x0056C9E0 XB1.0 ?.
    static class NiPoint3 GetActivatePickLocation();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057C980 XB1.2.1 0x822D2FB8 PC1.2 0x0057C880 PC1.1 0x0056FD70 PC1.0 0x0056FF70 XB1.0 ?.
    static void SetTargetREFR(class TESObjectREFR* apRef);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057CCC0 XB1.2.1 0x822D8358 PC1.2 0x0057CBC0 PC1.1 0x00570060 PC1.0 0x00570260 XB1.0 ?.
    static void CloseAllSupportMenus(bool abExceptSubtitleMenu);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00579F80 XB1.2.1 0x822D43D0 PC1.2 0x00579E80 PC1.1 0x0056D220 PC1.0 0x0056D420 XB1.0 ?.
    static class Tile* CreateMapMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057AC20 XB1.2.1 0x822D6350 PC1.2 0x0057AB20 PC1.1 0x0056DEF0 PC1.0 0x0056E0F0 XB1.0 ?.
    static class Actor* InDialogWith();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A0D0 XB1.2.1 0x822D4910 PC1.2 0x00579FD0 PC1.1 0x0056D370 PC1.0 0x0056D570 XB1.0 ?.
    static bool PreloadWorldMap();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057BB20 XB1.2.1 0x822D7ED8 PC1.2 0x0057BA20 PC1.1 0x0056EF10 PC1.0 0x0056F110 XB1.0 ?.
    static bool ShowMagicPopupMenu(class MagicItem* apTarget, float afX, float afY, float afBotBuffer, class ItemChange* apObject, float afDepth);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057BCC0 XB1.2.1 0x822D8150 PC1.2 0x0057BBC0 PC1.1 0x0056F090 PC1.0 0x0056F290 XB1.0 ?.
    static bool ShowMagicPopupMenu(class ItemChange* apItem, float afX, float afY, float afBotBuffer, float afDepth);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057BBF0 XB1.2.1 0x822D8018 PC1.2 0x0057BAF0 PC1.1 0x0056EFD0 PC1.0 0x0056F1D0 XB1.0 ?.
    static bool ShowMagicPopupMenu(class EffectItem* apTarget, float afX, float afY, float afBotBuffer, float afDepth);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B370 XB1.2.1 0x822D7000 PC1.2 0x0057B270 PC1.1 0x0056E660 PC1.0 0x0056E860 XB1.0 ?.
    static bool CreateGenericMenu(const char* axXMLFilename, void (*afpResult)(), bool abQueue, void* apPointer, Interface::enumParamType aeType, ...);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057C420 XB1.2.1 0x822D4448 PC1.2 0x0057C320 PC1.1 0x0056F600 PC1.0 0x0056F800 XB1.0 ?.
    static void SetMapMenuVisible(bool abVisibility, bool abAnyVisibleState);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057C5F0 XB1.2.1 0x822D4AB8 PC1.2 0x0057C4F0 PC1.1 0x0056F7D0 PC1.0 0x0056F9D0 XB1.0 ?.
    static void SetMagicMenuVisible(bool abVisibility, bool abAnyVisibleState);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A480 XB1.2.1 0x822D5558 PC1.2 0x0057A380 PC1.1 0x0056D720 PC1.0 0x0056D920 XB1.0 ?.
    static void SetStatsMenuVisible(bool abVisibility, bool abAnyVisibleState);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057C7C0 XB1.2.1 0x822D4FE8 PC1.2 0x0057C6C0 PC1.1 0x0056F9A0 PC1.0 0x0056FBA0 XB1.0 ?.
    static void SetInventoryMenuVisible(bool abVisibility, bool abAnyVisibleState);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00579FC0 XB1.2.1 0x822D46E0 PC1.2 0x00579EC0 PC1.1 0x0056D260 PC1.0 0x0056D460 XB1.0 ?.
    static bool GetMapMenuVisible();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A1C0 XB1.2.1 0x822D4D40 PC1.2 0x0057A0C0 PC1.1 0x0056D460 PC1.0 0x0056D660 XB1.0 ?.
    static bool GetMagicMenuVisible();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A650 XB1.2.1 0x822D5808 PC1.2 0x0057A550 PC1.1 0x0056D8F0 PC1.0 0x0056DAF0 XB1.0 ?.
    static bool GetStatsMenuVisible();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A180 XB1.2.1 0x822D4A40 PC1.2 0x0057A080 PC1.1 0x0056D420 PC1.0 0x0056D620 XB1.0 ?.
    static Tile* CreateMagicMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057BDB0 XB1.2.1 ? PC1.2 0x0057BCB0 PC1.1 0x0056F170 PC1.0 0x0056F370 XB1.0 ?.
    static void CloseMagicPopupMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A2D0 XB1.2.1 0x822D4F70 PC1.2 0x0057A1D0 PC1.1 0x0056D570 PC1.0 0x0056D770 XB1.0 ?.
    static Tile* CreateInventoryMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A440 XB1.2.1 0x822D54E0 PC1.2 0x0057A340 PC1.1 0x0056D6E0 PC1.0 0x0056D8E0 XB1.0 ?.
    static Tile* CreateStatsMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B560 XB1.2.1 0x822D7348 PC1.2 0x0057B460 PC1.1 0x0056E880 PC1.0 0x0056EA80 XB1.0 ?.
    static void CreatePauseMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005791E0 XB1.2.1 0x822D2C88 PC1.2 0x005790E0 PC1.1 0x0056C370 PC1.0 0x0056C570 XB1.0 ?.
    static void Idle();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00578F20 XB1.2.1 ? PC1.2 0x00578E20 PC1.1 0x0056C0A0 PC1.0 0x0056C2A0 XB1.0 ?.
    static void PreLoadMainMenus();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00579320 XB1.2.1 0x822DE9F0 PC1.2 0x00579220 PC1.1 0x0056C4B0 PC1.0 0x0056C6B0 XB1.0 ?.
    static void SetCursorPos(float afX, float afY);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00579B20 XB1.2.1 0x822D3E18 PC1.2 0x00579A20 PC1.1 0x0056CD30 PC1.0 0x0056CF30 XB1.0 ?.
    static void ForceTextureRelease();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057AFB0 XB1.2.1 0x822D68E8 PC1.2 0x0057AEB0 PC1.1 0x0056E290 PC1.0 0x0056E490 XB1.0 ?.
    static void ClearAllTextAndNotices();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00579AE0 XB1.2.1 ? PC1.2 0x005799E0 PC1.1 0x0056CCF0 PC1.0 0x0056CEF0 XB1.0 ?.
    static void SetFirstChanceTextureRelease();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005798F0 XB1.2.1 0x822D3DB0 PC1.2 0x005797F0 PC1.1 0x0056CB10 PC1.0 0x0056CD10 XB1.0 ?.
    static void ToggleSafeZone(SInt32 abForceSetTo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057BDE0 XB1.2.1 0x822D82D0 PC1.2 0x0057BCE0 PC1.1 0x0056F1A0 PC1.0 0x0056F3A0 XB1.0 ?.
    static class PersuasionMenu* GetPersuasionMenu();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057C000 XB1.2.1 0x822D8778 PC1.2 0x0057BF00 PC1.1 0x0056F3C0 PC1.0 0x0056F5C0 XB1.0 ?.
    static void LoadGame();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057BE30 XB1.2.1 0x822D84E0 PC1.2 0x0057BD30 PC1.1 0x0056F1F0 PC1.0 0x0056F3F0 XB1.0 ?.
    static void SaveGame();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057C240 XB1.2.1 ? PC1.2 0x0057C140 PC1.1 0x0056FEA0 PC1.0 0x005700A0 XB1.0 ?.
    static void GetControlPushTextFor(SInt32 aiIndex, char* axReturn);
    // Restores the saved menu page numbers.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0057B990 XB1.2.1 0x822D79F0 PC1.2 0x0057B890 PC1.1 0x0056ECC0 PC1.0 0x0056EEC0 XB1.0 ?.
    static void SetMenuPageNumbers(SInt8 acStatsPage, SInt8 acInventoryPage, SInt8 acMagicPage, SInt8 acMapPage, UInt32 auiMenu);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B420 XB1.2.1 0x822D7100 PC1.2 0x0057B320 PC1.1 0x0056E730 PC1.0 0x0056E930 XB1.0 ?.
    static void CreateSleepMenu(bool abSleep);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057BD80 XB1.2.1 0x822D8280 PC1.2 0x0057BC80 PC1.1 0x0056F140 PC1.0 0x0056F340 XB1.0 ?.
    static void HideMagicPopupMenu();
#if defined(XENON) || defined(VIBLIVION_SDL)
    // Closes the popups of the open menu pages while the menus are up.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822D3880 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void HideMenuPopups();
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B950 XB1.2.1 0x822D7980 PC1.2 0x0057B850 PC1.1 0x0056EC80 PC1.0 0x0056EE80 XB1.0 ?.
    static void LoadingPercent(Interface::enumLoadingSection aeSection, float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A8D0 XB1.2.1 0x822D5CF8 PC1.2 0x0057A7D0 PC1.1 0x0056DBA0 PC1.0 0x0056DDA0 XB1.0 ?.
    static Tile* CreateContainerMenu(TESObjectREFR* apContainer, bool abBarter, bool abDialogue, bool abPickpocket);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057AB00 XB1.2.1 0x822D6138 PC1.2 0x0057AA00 PC1.1 0x0056DDD0 PC1.0 0x0056DFD0 XB1.0 ?.
    static Tile* CreateDialogMenu(TESObjectREFR* apSpeaker, TESTopic* apGreetTopic);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B050 XB1.2.1 0x822D6A08 PC1.2 0x0057AF50 PC1.1 0x0056E330 PC1.0 0x0056E530 XB1.0 ?.
    static bool IsSoundHandle(TESGameSoundHandle* aphandle);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B740 XB1.2.1 0x822D76B0 PC1.2 0x0057B640 PC1.1 0x0056EA70 PC1.0 0x0056EC70 XB1.0 ?.
    static void CreateBookMenu(TESObjectBOOK* apBook, TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A940 XB1.2.1 0x822D5DD8 PC1.2 0x0057A840 PC1.1 0x0056DC10 PC1.0 0x0056DE10 XB1.0 ?.
    static Tile* CreateTrainingMenu(Actor* apSpeaker);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A310 XB1.2.1 0x822D5260 PC1.2 0x0057A210 PC1.1 0x0056D5B0 PC1.0 0x0056D7B0 XB1.0 ?.
    static bool GetInventoryMenuVisible();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B7E0 XB1.2.1 0x822D77E0 PC1.2 0x0057B6E0 PC1.1 0x0056EB20 PC1.0 0x0056ED20 XB1.0 ?.
    static void CreateRaceSexMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057AF10 XB1.2.1 0x822D67C8 PC1.2 0x0057AE10 PC1.1 0x0056E1F0 PC1.0 0x0056E3F0 XB1.0 ?.
    static void HideText();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B6A0 XB1.2.1 0x822D7588 PC1.2 0x0057B5A0 PC1.1 0x0056E9C0 PC1.0 0x0056EBC0 XB1.0 ?.
    static void CreateLockPickMenu(TESObjectREFR* apDoor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A6F0 XB1.2.1 0x822D5970 PC1.2 0x0057A5F0 PC1.1 0x0056D990 PC1.0 0x0056DB90 XB1.0 ?.
    static void UpdateActorValue(ActorValue::Index aeWhich);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057BAC0 XB1.2.1 0x822D7DD8 PC1.2 0x0057B9C0 PC1.1 0x0056EEB0 PC1.0 0x0056F0B0 XB1.0 ?.
    static bool GetLoadingMenuVisible();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00579060 XB1.2.1 0x822D29C8 PC1.2 0x00578F60 PC1.1 0x0056C1E0 PC1.0 0x0056C3E0 XB1.0 ?.
    static Interface::enumMenus GetMenuModeType();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B2D0 XB1.2.1 0x822D6ED8 PC1.2 0x0057B1D0 PC1.1 0x0056E5C0 PC1.0 0x0056E7C0 XB1.0 ?.
    static void SetHUDMagicIcon(const char* apPathname);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B230 XB1.2.1 0x822D6DB0 PC1.2 0x0057B130 PC1.1 0x0056E520 PC1.0 0x0056E720 XB1.0 ?.
    static void UpdateWeaponStatus();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057ACC0 XB1.2.1 0x822D6478 PC1.2 0x0057ABC0 PC1.1 0x0056DF90 PC1.0 0x0056E190 XB1.0 ?.
    static bool ShowText(const char* message, TESGameSoundHandle* icon, SInt32 sound, float duration);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057ADD0 XB1.2.1 0x822D65F8 PC1.2 0x0057ACD0 PC1.1 0x0056E0A0 PC1.0 0x0056E2A0 XB1.0 ?.
    static bool ShowNotify(const char* apString, float afShowSeconds, const char* apIconFilename, const char* apSoundName);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057C0A0 XB1.2.1 ? PC1.2 0x0057BFA0 PC1.1 0x0056F460 PC1.0 0x0056F660 XB1.0 ?.
    static void SetMainMenuDefaults();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00579C10 XB1.2.1 0x822D3F48 PC1.2 0x00579B10 PC1.1 0x0056CE20 PC1.0 0x0056D020 XB1.0 ?.
    static bool CreateMessageMenu(const char* aText, void (*afpResult)(), int aiFirstButtonResult, const char* axFirst, ...);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00578FE0 XB1.2.1 0x822D2580 PC1.2 0x00578EE0 PC1.1 0x0056C160 PC1.0 0x0056C360 XB1.0 ?.
    static Interface::enumMenus GetTopMenuID();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057A9B0 XB1.2.1 0x822D5EB8 PC1.2 0x0057A8B0 PC1.1 0x0056DC80 PC1.0 0x0056DE80 XB1.0 ?.
    static Tile* CreateBirthSignMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00578D50 XB1.2.1 0x822D3D58 PC1.2 0x00578C50 PC1.1 0x0056CAF0 PC1.0 0x0056CCF0 XB1.0 ?.
    static void SetCrosshairTargetType(TESObjectREFR* ref);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00579B60 XB1.2.1 0x822E32F0 PC1.2 0x00579A60 PC1.1 0x0056CD70 PC1.0 0x0056CF70 XB1.0 ?.
    static void PrintLine(const char* format, ...);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00579BC0 XB1.2.1 0x822D3EB8 PC1.2 0x00579AC0 PC1.1 0x0056CDD0 PC1.0 0x0056CFD0 XB1.0 ?.
    static bool IsConsoleVisible();
#ifdef XENON
    // Whether the open menus leave the file cache free to read ahead (OnIdle pauses it otherwise).
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822D2798 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static bool AllowFileCaching();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005792E0 XB1.2.1 ? PC1.2 0x005791E0 PC1.1 0x0056C470 PC1.0 0x0056C670 XB1.0 ?.
    static bool IsDebugTextVisible();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B0F0 XB1.2.1 0x822D6B40 PC1.2 0x0057AFF0 PC1.1 0x0056E3E0 PC1.0 0x0056E5E0 XB1.0 ?.
    static void SetSoundHandle(TESGameSoundHandle* aphandle);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005793B0 XB1.2.1 ? PC1.2 0x005792B0 PC1.1 0x0056C550 PC1.0 0x0056C750 XB1.0 ?.
    static void ToggleFullHelp();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057BE10 XB1.2.1 ? PC1.2 0x0057BD10 PC1.1 0x0056F1D0 PC1.0 0x0056F3D0 XB1.0 ?.
    static UInt16 GetSaveSize();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B400 XB1.2.1 ? PC1.2 0x0057B300 PC1.1 0x0056E710 PC1.0 0x0056E910 XB1.0 ?.
    static SInt32 GetGenericButtonClicked();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B410 XB1.2.1 ? PC1.2 0x0057B310 PC1.1 0x0056E720 PC1.0 0x0056E920 XB1.0 ?.
    static void* GetGenericPointerResult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00578D70 XB1.2.1 0x822D4090 PC1.2 0x00578C70 PC1.1 0x0056CF00 PC1.0 0x0056D100 XB1.0 ?.
    static char GetMessageMenuResult();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00579CF0 XB1.2.1 0x822D4110 PC1.2 0x00579BF0 PC1.1 0x0056CF80 PC1.0 0x0056D180 XB1.0 ?.
    static char CreateModalMessageMenu(const char* apMessage, SInt32 aiArg, const char* apButton, ...);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057B190 XB1.2.1 0x822D6C68 PC1.2 0x0057B090 PC1.1 0x0056E480 PC1.0 0x0056E680 XB1.0 ?.
    static void SetHUDWeaponIcon(const char* apPathname);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00579440 XB1.2.1 0x822D2EE0 PC1.2 0x00579340 PC1.1 0x0056C5E0 PC1.0 0x0056C7E0 XB1.0 ?.
    static TESObjectREFR* GetTargetREFR();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057AB70 XB1.2.1 0x822D6218 PC1.2 0x0057AA70 PC1.1 0x0056DE40 PC1.0 0x0056E040 XB1.0 ?.
    static bool InDialog();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00579400 XB1.2.1 0x822D2E70 PC1.2 0x00579300 PC1.1 0x0056C5A0 PC1.0 0x0056C7A0 XB1.0 ?.
    static bool GetFullHelp();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005795C0 XB1.2.1 0x822D3270 PC1.2 0x005794C0 PC1.1 0x0056C760 PC1.0 0x0056C960 XB1.0 ?.
    static TESObjectREFR* GetTelekinesisREFR();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005797E0 XB1.2.1 0x822D3AF0 PC1.2 0x005796E0 PC1.1 - PC1.0 - XB1.0 ?.
    static void SetMenuSystemVisible(bool abVisible);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00578F60 XB1.2.1 0x822D2470 PC1.2 0x00578E60 PC1.1 0x0056C0E0 PC1.0 0x0056C2E0 XB1.0 ?.
    static bool GetMenuMode();
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0057C370 XB1.2.1 0x822D3E70 PC1.2 0x0057C270 PC1.1 0x0056FFC0 PC1.0 0x005701C0 XB1.0 ?.
    static void PrintLine(BSStringT<char> aFormat, ...);
};

extern bool bClosingAllSupportMenus;

class Tile;
class MessageMenu;
extern Tile* gpTarget_old;
extern MessageMenu* gpMenu_old;

// Name src: inferred.
// FUNCTION PC1.2.1 0x0057A850 XB1.2.1 0x822D5BC8 PC1.2 0x0057A750 PC1.1 0x0056DB10 PC1.0 0x0056DD10 XB1.0 ?.
void UpdateStatsMenu();

#endif
