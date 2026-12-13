// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/InterfaceManager.h).
#ifndef GAME_INTERFACEMANAGER_H
#define GAME_INTERFACEMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/TileImage.h"
#include "TESShared/Renderer.h"
#include "Types.h"


#include "TESShared/BSString.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS EditableTextField. Name src: OR PDB
class EditableTextField
{
public:
    // FUNCTION PC1.2.1 0x0057FE70 XB1.2.1 ? PC1.2 0x0057FDC0 PC1.1 0x00574E50 PC1.0 0x00575010 XB1.0 ?.
    EditableTextField();
    // FUNCTION PC1.2.1 0x0057FEB0 XB1.2.1 0x822F5F18 PC1.2 0x0057FE00 PC1.1 0x00574E90 PC1.0 0x00575050 XB1.0 ?.
    ~EditableTextField();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D2F0 XB1.2.1 ? PC1.2 0x0057D1E0 PC1.1 0x00570D80 PC1.0 0x00570F90 XB1.0 ?.
    bool EditingText();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057DDE0 XB1.2.1 ? PC1.2 0x0057DD10 PC1.1 0x00570D90 PC1.0 0x00570FA0 XB1.0 ?.
    void BlinkCursor();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057DD90 XB1.2.1 ? PC1.2 0x0057DCC0 PC1.1 0x00572430 PC1.0 0x00572600 XB1.0 ?.
    void SetEditing(bool bEditingText);
    // Names unknown.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D2D0 XB1.2.1 ? PC1.2 0x0057D1C0 PC1.1 0x00570D60 PC1.0 0x00570F70 XB1.0 ?.
    void SetFont(SInt32 iFont);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00583DD0 XB1.2.1 ? PC1.2 0x00583D20 PC1.1 0x00577040 PC1.0 0x00577200 XB1.0 ?.
    void SetMaxSize(SInt32 iSize);
private:
    // Whether the text fits in the field width.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057DE00 XB1.2.1 ? PC1.2 0x0057DD30 PC1.1 - PC1.0 - XB1.0 ?.
    bool StringIsOk(char* sString);
public:
    // Sets the original and the edited text.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057FF20 XB1.2.1 0x822E0400 PC1.2 0x0057FE70 PC1.1 0x00574EF0 PC1.0 0x005750B0 XB1.0 ?.
    void SetText(const char* sDefaultText);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057FF50 XB1.2.1 0x822E0450 PC1.2 0x0057FEA0 PC1.1 0x00574F20 PC1.0 0x005750E0 XB1.0 ?.
    void HandleKey(SInt32 iKey);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00580120 XB1.2.1 0x822E0710 PC1.2 0x00580070 PC1.1 0x00575110 PC1.0 0x005752D0 XB1.0 ?.
    const char* GetDisplayText();
    // Returns the entered text.
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x00438DB0 XB1.2.1 ? PC1.2 F0x004BCE80 PC1.1 F0x0061B8B0 PC1.0 F0x0061BB20 XB1.0 ?.
    const char* GetEnteredText();

private:
    bool bEditing;                  // 00. Name src: OR PDB
public:
    UInt8 pad01[3];                 // 01. Name src: inferred
private:
    SInt32 iCurPos;                   // 04. Name src: OR PDB
    bool bCursorOn;                     // 08. Name src: OR PDB
public:
    UInt8 pad09[3];                 // 09. Name src: inferred
private:
    SInt32 iMaxPixelSize;                   // 0C. Name src: OR PDB
    UInt32 uLastBlinkTime;                   // 10. Name src: OR PDB
    SInt32 iFontIdx;                   // 14. Name src: OR PDB
    BSStringT<char> sText;                // 18. Name src: OR PDB
    BSStringT<char> sDisplayText;                // 20. Name src: OR PDB
};

// Enum src: OR PDB
// Type location src: inferred.
enum KEY_EVENT_TYPE
{
    KEY_EVENT_NONE = 0,
    KEY_EVENT_DOWN = 1,
    KEY_EVENT_UP = 2,
};

class NiAlphaProperty;
class TileImage;
class ShadowSceneNode;

class Tile;
class NiObject;
class NiProperty;
class TESObjectREFR;

// Menu and HUD state. Only the members used so far are declared.
// Type location src: OR PDB.
// CLASS InterfaceManager. Name src: OR PDB
class InterfaceManager
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00578DC0 XB1.2.1 0x822D40E8 PC1.2 0x00578CC0 PC1.1 0x0056CF50 PC1.0 0x0056D150 XB1.0 ?.
    static void LocalMessgeResults();
private:
    friend class Actor;
    friend UInt32 NextLastXDefault(UInt32 arg);
    friend class MenuConsole;
    friend class ClassMenu;
    friend class ContainerMenu;
    friend class ControlsMenu;
    friend class DialogMenu;
    friend class Interface;
    friend class InventoryMenu;
    friend class MagicMenu;
    friend class MainMenu;
    friend class MapMenu;
    friend class PersuasionMenu;
    friend class QuickKeysMenu;
    friend class RechargeMenu;
    friend class RepairMenu;
    friend class SaveMenu;
    friend class SpellPurchaseMenu;
    friend class StatsMenu;
    friend class Tile;
    friend class Tile3D;
    friend class TileImage;
    friend class TileRect;
    friend class TileText;
    friend class TileWindow;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPayFineSpeaker(Actor* a) { pPayFineSpeaker = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetJailSpeaker(Actor* a) { pJailSpeaker = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDragDroppingState(SInt32 a) { iDragDroppingState = a; }
    // Name src: OR PDB
    class Timer;
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum eMenuModeType
    {
        eMenuModeDisabled = 0,
        eMenuModeOff = 1,
        eMenuModeOn = 2,
        eMenuModeEntering = 3,
        eMenuModeLeaving = 4,
        eMenuModeFirstPass = 5,
    };
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Tile* GetMouseOverTarget() const { return pMouseOverTarget; }
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum eDragDropState
    {
        eDragDroppingNot = 0,
        eDragDroppingStart = 1,
        eDragDroppingHeld = 2,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum eClickSounds
    {
        eNone = -1,
        eClick = 0,
        eWhir = 1,
        eWhirClick = 2,
    };
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00582160 XB1.2.1 0x822D89A0 PC1.2 0x005820B0 PC1.1 0x00575230 PC1.0 0x005753F0 XB1.0 ?.
    static InterfaceManager* Instance(bool abCreate, bool abInitialLoad);
    // Timer progress of a menu, -1 if its duration is zero.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00583D50 XB1.2.1 0x822E0188 PC1.2 0x00583CA0 PC1.1 0x00576FA0 PC1.0 0x00577160 XB1.0 ?.
    static float GetTimerPercent(void* apIndex);
    // Whether the screen is wider than 4:3.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float IsWidescreen();
    // Menu safe zone width / height for the current aspect ratio.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D330 XB1.2.1 0x822E1290 PC1.2 0x0057D260 PC1.1 0x00570160 PC1.0 0x00570360 XB1.0 ?.
    static float GetScreenSafeX();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D390 XB1.2.1 0x822E11C8 PC1.2 0x0057D2C0 PC1.1 0x005701C0 PC1.0 0x005703C0 XB1.0 ?.
    static float GetScreenSafeY();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057F490 XB1.2.1 0x822DE9F0 PC1.2 0x0057F3E0 PC1.1 0x00571BF0 PC1.0 0x00571DC0 XB1.0 ?.
    void SetCursorPos(float afX, float afY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057F170 XB1.2.1 0x822DE168 PC1.2 0x0057F0C0 PC1.1 0x005718F0 PC1.0 0x00571AC0 XB1.0 ?.
    void Click(BSRenderedTexture* ap3DTarget);
    // Picks the 3D menu tile under the cursor.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00581390 XB1.2.1 0x822DD6E8 PC1.2 0x005812E0 PC1.1 0x00572F80 PC1.0 0x00573150 XB1.0 ?.
    Tile* PickMenus(bool abExactTargetOnly);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D5B0 XB1.2.1 0x822DDBC0 PC1.2 0x0057D4E0 PC1.1 0x00570470 PC1.0 0x00570680 XB1.0 ?.
    void StealPlayerModel();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D840 XB1.2.1 0x822DF6E8 PC1.2 0x0057D770 PC1.1 0x00572100 PC1.0 0x005722D0 XB1.0 ?.
    void UpdateScreenShape(SInt32 aiWidth, SInt32 aiHeight);
#ifdef VIBLIVION
    // [Display] iUIScale (75-150%): the canvas shrinks by it, so the HUD and small menus grow.
    static float QUIScale();
    // The extra scale (at most 1) that keeps a tile's menu inside the canvas and safe zone at the UI scale.
    static float QMenuFit(Tile* apTile);
    // Places and scales the menu and cursor roots for the canvas and UI scale.
    void ApplyUIScale();
    // Cleared in Tile::Release() / Tile::~Tile() so Idle() detects if pover_target was freed across callbacks.
    static Tile* spPickedTile;
#endif
    // Fades a tile model tree between two alpha values. Argument names unknown.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057EA20 XB1.2.1 0x822DD398 PC1.2 0x0057E970 PC1.1 0x00571610 PC1.0 0x005717E0 XB1.0 ?.
    void RecursiveFade(class NiAVObject* apObject, float afAmount, float afLastAlpha);
    // Removes the fade timer of a menu.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00583CF0 XB1.2.1 0x822E00D0 PC1.2 0x00583C40 PC1.1 0x00576F30 PC1.0 0x005770F0 XB1.0 ?.
    static void ClearTimer(void* apIndex);
    // Starts a timer for a menu, replacing its old one.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00584300 XB1.2.1 0x822DFFE0 PC1.2 0x00584250 PC1.1 0x00577610 PC1.0 0x005777D0 XB1.0 ?.
    static void NewTimer(void* apIndex, float afSecs);
    // Refreshes the mouse-over state.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D730 XB1.2.1 0x822DEE58 PC1.2 0x0057D660 PC1.1 0x005708A0 PC1.0 0x00570AB0 XB1.0 ?.
    void ClearOverTileTarget(bool abDoLeave);
    // Shows the help text of a tile.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057F9F0 XB1.2.1 0x822DEF30 PC1.2 0x0057F940 PC1.1 0x00573840 PC1.0 0x00573A10 XB1.0 ?.
    void SetCurrentFocusTarget(Tile* apTarget, SInt32 aiType, SInt32 abPlaySounds);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057CFA0 XB1.2.1 ? PC1.2 0x0057CE90 PC1.1 0x00570690 PC1.0 0x005708A0 XB1.0 ?.
    SInt32 GetEnterStack(SInt32 aiIndex);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00583DF0 XB1.2.1 0x822E0D08 PC1.2 0x00583D40 PC1.1 0x005770B0 PC1.0 0x00577270 XB1.0 ?.
    static void SetCursorAlpha(SInt32 iAlpha);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D7F0 XB1.2.1 0x822DF688 PC1.2 0x0057D720 PC1.1 0x00570950 PC1.0 0x00570B60 XB1.0 ?.
    static float GetScreenHeight();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetScreenAspect() { return (float)((float)Renderer::GetScreenHeight() / GetScreenHeight()); }
#ifdef XENON
    static __declspec(noinline) float GetScreenWidth();
#else
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D7A0 XB1.2.1 0x822DF628 PC1.2 0x0057D6D0 PC1.1 0x00570910 PC1.0 0x00570B20 XB1.0 ?.
    static float InterfaceManager::GetScreenWidth();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetRealScreenWidth() { return (float)Renderer::GetScreenWidth(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetRealScreenHeight() { return (float)Renderer::GetScreenHeight(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057E2D0 XB1.2.1 ? PC1.2 0x0057E220 PC1.1 0x00570FD0 PC1.0 0x00571140 XB1.0 ?.
    static float GetScreenLeft();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057E330 XB1.2.1 ? PC1.2 0x0057E280 PC1.1 0x00571010 PC1.0 0x00571180 XB1.0 ?.
    static float GetScreenRight();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057E390 XB1.2.1 ? PC1.2 0x0057E2E0 PC1.1 0x00571050 PC1.0 0x005711C0 XB1.0 ?.
    static float GetScreenBottom();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057E3F0 XB1.2.1 ? PC1.2 0x0057E340 PC1.1 F0x00571050 PC1.0 F0x005711C0 XB1.0 ?.
    static float GetScreenTop();
    // Whether a menu of a type is open and visible.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057CF60 XB1.2.1 ? PC1.2 0x0057CE50 PC1.1 0x00570650 PC1.0 0x00570860 XB1.0 ?.
    SInt32 GetEnterStackTop();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057CFB0 XB1.2.1 ? PC1.2 0x0057CEA0 PC1.1 0x005706A0 PC1.0 0x005708B0 XB1.0 ?.
    bool IsMenuInStack(UInt32 aiMenu);
    // Drops UI references to a reference being destroyed.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D1A0 XB1.2.1 ? PC1.2 0x0057D090 PC1.1 0x00570A50 PC1.0 0x00570C60 XB1.0 ?.
    void ClearReferencePointers(TESObjectREFR* ref);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057CFE0 XB1.2.1 0x822DE770 PC1.2 0x0057CED0 PC1.1 0x005706D0 PC1.0 0x005708E0 XB1.0 ?.
    SInt32 PopFromEnterStack(SInt32 aiID, bool abForceRemoval);
    // Menu-closing helpers used before fast travel.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00583E60 XB1.2.1 0x822D9C30 PC1.2 0x00583DB0 PC1.1 0x00577100 PC1.0 0x005772C0 XB1.0 ?.
    void PreIdleStuff();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00583C30 XB1.2.1 0x822DFEE8 PC1.2 0x00583B80 PC1.1 0x00576E70 PC1.0 0x00577030 XB1.0 ?.
    void UpdateAllTimers();
    // Per-frame update of the interface.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005821F0 XB1.2.1 0x822DA388 PC1.2 0x00582140 PC1.1 0x005754F0 PC1.0 0x005756B0 XB1.0 ?.
    void Idle();
    // Moves the keyboard focus between the tiles of the top menu.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00580BA0 XB1.2.1 0x822DB4A0 PC1.2 0x00580AF0 PC1.1 0x00574680 PC1.0 0x00574840 XB1.0 ?.
    void DoGamepadEvent(Interface::enumGamepadButtons aiButton);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057E150 XB1.2.1 0x822E0B78 PC1.2 0x0057E080 PC1.1 0x00570DC0 PC1.0 0x00570FD0 XB1.0 ?.
    void PreLoadMenus();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00583F40 XB1.2.1 0x822DCF20 PC1.2 0x00583E90 PC1.1 0x005771E0 PC1.0 0x005773A0 XB1.0 ?.
    void PostIdleStuff();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D940 XB1.2.1 0x822DF7D0 PC1.2 0x0057D870 PC1.1 0x00570980 PC1.0 0x00570B90 XB1.0 ?.
    void ToggleReticle(SInt32 abForceSetTo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057DA20 XB1.2.1 0x822DFA58 PC1.2 0x0057D950 PC1.1 0x00570AB0 PC1.0 0x00570CC0 XB1.0 ?.
    void SetCursorTexture(char* apTexture, bool abNoUpdate);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057DA60 XB1.2.1 0x822DFAD8 PC1.2 0x0057D990 PC1.1 0x00570AF0 PC1.0 0x00570D00 XB1.0 ?.
    void ForceTextureRelease();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057FDC0 XB1.2.1 0x822DF938 PC1.2 0x0057FD10 PC1.1 0x005721E0 PC1.0 0x005723B0 XB1.0 ?.
    void ToggleSafeZone(SInt32 abForceSetTo);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057CE20 XB1.2.1 ? PC1.2 0x0057CD10 PC1.1 0x00570330 PC1.0 0x00570540 XB1.0 ?.
    void SetInventoryPageNumber(char acTab);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057CEE0 XB1.2.1 0x822DE520 PC1.2 0x0057CDD0 PC1.1 0x005704F0 PC1.0 0x00570700 XB1.0 ?.
    void EmergencyCloseAllMenusAndBreakStuff();
    // Restores the player controls after a menu.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005806D0 XB1.2.1 0x822D9DC8 PC1.2 0x00580620 PC1.1 0x00572B00 PC1.0 0x00572CD0 XB1.0 ?.
    void RefreshActivateREFR();
    // Detaches the inventory 3D clone.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057ECB0 XB1.2.1 0x822DDC80 PC1.2 0x0057EC00 PC1.1 0x00571880 PC1.0 0x00571A50 XB1.0 ?.
    void ReturnPlayerModel();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057CE60 XB1.2.1 ? PC1.2 0x0057CD50 PC1.1 0x00570370 PC1.0 0x00570580 XB1.0 ?.
    void SetMagicPageNumber(char acTab);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057CDE0 XB1.2.1 ? PC1.2 0x0057CCD0 PC1.1 0x005702F0 PC1.0 0x00570500 XB1.0 ?.
    void SetStatsPageNumber(char acTab);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D240 XB1.2.1 0x822E0310 PC1.2 0x0057D130 PC1.1 0x00570CD0 PC1.0 0x00570EE0 XB1.0 ?.
    bool TileIsAcceptingEvents(Tile* pTile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057DA90 XB1.2.1 0x822DFBD0 PC1.2 0x0057D9C0 PC1.1 0x00572280 PC1.0 0x00572450 XB1.0 ?.
    Tile* ScanForMaxFocus(SInt32& aiMaxFocus, Tile* apTarget);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057FD60 XB1.2.1 0x822DF5A8 PC1.2 0x0057FCB0 PC1.1 0x00573BC0 PC1.0 0x00573D90 XB1.0 ?.
    void GetDefaultFocus();
private:
    // Sets unk11C and restarts its timer.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057DC30 XB1.2.1 ? PC1.2 0x0057DB60 PC1.1 0x00570B60 PC1.0 0x00570D70 XB1.0 ?.
    void SetRepeatingKey(SInt32 aiKey);
public:
    // Moves the cursor by the mouse movement, clamped to the screen.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057E7C0 XB1.2.1 0x822DCB80 PC1.2 0x0057E710 PC1.1 0x00571090 PC1.0 0x00571260 XB1.0 ?.
    void UpdateCursor();
    // Translates a key event into a typed character or an edit code.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0057F7A0 XB1.2.1 ? PC1.2 0x0057F6F0 PC1.1 0x00571E80 PC1.0 0x00572050 XB1.0 ?.
    SInt32 GetChar(KEY_EVENT_TYPE aiEventType, SInt32 aikey);
private:
    // Returns unk11C when its key repeat is due, 0 otherwise.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0057DC60 XB1.2.1 ? PC1.2 0x0057DB90 PC1.1 0x00570B90 PC1.0 0x00570DA0 XB1.0 ?.
    SInt32 GetRepeatingKey(float afRate);
public:
    // Pushes a menu onto the enter stack, returning its index.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D640 XB1.2.1 0x822DE608 PC1.2 0x0057D570 PC1.1 0x00570560 PC1.0 0x00570770 XB1.0 ?.
    SInt32 AddToEnterStack(SInt32 aiID);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057CEA0 XB1.2.1 ? PC1.2 0x0057CD90 PC1.1 0x005703B0 PC1.0 0x005705C0 XB1.0 ?.
    void SetMapPageNumber(char acTab);
    // Sets unk0BC.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057CF50 XB1.2.1 ? PC1.2 0x0057CE40 PC1.1 0x00570550 PC1.0 0x00570760 XB1.0 ?.
    void SetTargetREFR(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D530 XB1.2.1 ? PC1.2 0x0057D460 PC1.1 0x005703F0 PC1.0 0x00570600 XB1.0 ?.
    void SetCurrentMainMenu(SInt32 aiMenu);
    // FUNCTION PC1.2.1 0x005802B0 XB1.2.1 0x822D8A28 PC1.2 0x00580200 PC1.1 0x00573E80 PC1.0 0x00574040 XB1.0 ?.
    InterfaceManager();
private:
    // Creates a menu root node under a scene graph.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0057ED20 XB1.2.1 0x822DDD00 PC1.2 0x0057EC70 PC1.1 0x005733B0 PC1.0 0x00573580 XB1.0 ?.
    class SceneGraph* CreateSceneGraph(class SceneGraph* apGraph, const char* apName, bool abIsBuffer);
public:
    // Sets up the interface after construction.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00581CC0 XB1.2.1 0x822D92F8 PC1.2 0x00581C10 PC1.1 0x00574250 PC1.0 0x00574410 XB1.0 ?.
    void Init(bool abInitialLoad);
    // FUNCTION PC1.2.1 0x00581A50 XB1.2.1 ? PC1.2 0x005819A0 PC1.1 0x005752B0 PC1.0 0x00575470 XB1.0 ?.
    ~InterfaceManager();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00583E30 XB1.2.1 ? PC1.2 0x00583D80 PC1.1 0x005776A0 PC1.0 0x00577860 XB1.0 ?.
    static void Free();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057E510 XB1.2.1 0x822D98C0 PC1.2 0x0057E460 PC1.1 0x00572860 PC1.0 0x00572A30 XB1.0 ?.
    void InitSecond();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D480 XB1.2.1 0x822D9B60 PC1.2 0x0057D3B0 PC1.1 0x00570250 PC1.0 0x00570460 XB1.0 ?.
    void FinalInit();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057D200 XB1.2.1 ? PC1.2 0x0057D0F0 PC1.1 0x00570B20 PC1.0 0x00570D30 XB1.0 ?.
    void FreeTimerList();

    NiPointer<SceneGraph> spSceneGraph; // 000. Name src: OR PDB
    NiPointer<SceneGraph> sp3DSceneGraph; // 004. Name src: OR PDB
    char cMenuMode;  // 008. Name src: OR PDB
    bool bLockMenuModeForFade;                   // 009. Name src: OR PDB
    // 0A-0D: SetXPageNumber store here and then fetch menu 0x3EB/0x3EA/0x3FE/0x3FF (Stats/Inventory/Magic/Map).
    char cStatsPageNumber;          // 00A. Name src: OR PDB
    char cInventoryPageNumber;      // 00B. Name src: OR PDB
    char cMagicPageNumber;          // 00C. Name src: OR PDB
    char cMapPageNumber;            // 00D. Name src: OR PDB
public:
    UInt16 pad00E;                  // 00E. Name src: inferred
private:
    SInt32 iPickDistance;                  // 010. Name src: OR PDB
    SInt32 iTelekinesisDistance;           // 014. Name src: OR PDB
    class NiDirectionalLight* pPlayerLight; // 018 player scene light. Name src: OR PDB
    TileImage* pCursor;                  // 01C TileImage. Name src: OR PDB
    NiPoint3 sCursorPos;              // 20. Name src: OR PDB
    NiPoint3 sRealCursorPos;          // 2C. Name src: OR PDB
    float fMouseWheel;              // 038. Name src: OR PDB
    float fMouseHeldTime;                   // 03C. Name src: OR PDB
    SInt32 iCursorOffsetX;                  // 040 drag offset x. Name src: OR PDB
    SInt32 iCursorOffsetY;                  // 044 drag offset y. Name src: OR PDB
    SInt32 iTargetID;                  // 048 id of the dragged tile. Name src: OR PDB
    Tile* pTarget;                   // 04C dragged tile. Name src: OR PDB
    bool bDebugTextVisible;                    // 050 debug text shown. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ToggleDebugTextVisible() { this->bDebugTextVisible = !this->bDebugTextVisible; }
    UInt8 pad051[3];                // 051. Name src: inferred
private:
    class NiNode* pInterfaceRoot;           // 054. Name src: OR PDB
    NiNode* pCursorRoot;                  // 058. Name src: OR PDB
    ShadowSceneNode* pPlayerRoot;                  // 05C. Name src: OR PDB
    class NiNode* pPlayer3D;           // 060 first person magic node. Name src: OR PDB
    class ShadowSceneNode* pShadowNode;  // 064. Name src: OR PDB
    Tile* pMenusRoot;               // 068. Name src: OR PDB
    Tile* pStringRoot;                   // 06C. Name src: OR PDB
    NiNode* pDebugTextRoot;                  // 070 debug text root node. Name src: OR PDB
    float fOneToOneDistance;                  // 074. Name src: OR PDB
    NiPointer<NiAlphaProperty> spAlphaProp;   // 078. Name src: OR PDB
    bool bNeedToUpdate;                   // 07C. Name src: OR PDB
public:
    UInt8 pad07D;                   // 07D. Name src: inferred
private:
    UInt16 iCharHit;         // 07E. Name src: OR PDB
    class Tile* pTargetReticle;             // 080. Name src: OR PDB
    Tile* pSafeZone;                // 084 Name src: inferred. Name src: OR PDB
    Tile* pMouseOverTarget;                   // 088. Name src: OR PDB
    UInt32 iLastXDefault;                   // 08C. Name src: OR PDB
    SInt32 iDragDroppingState;                  // 090. Name src: OR PDB
public:
    bool bFirstChanceLoad;                   // 094. Name src: OR PDB
    UInt8 pad095[0x3];              // 095. Name src: inferred
    Tile* pOverTileTarget;          // 098. Name src: OR PDB
    Menu* pOverTileMenu;            // 09C. Name src: OR PDB
    Tile* pDragOverTileTarget;      // 0A0. Name src: OR PDB
    Menu* pDragOverTileMenu;        // 0A4. Name src: OR PDB
    bool bFullHelp;                    // 0A8. Name src: OR PDB
    UInt8 pad0A9[0x3];              // 0A9. Name src: inferred
    Menu* pTopMenu;                 // 0AC. Name src: OR PDB
    char cLastMessageButtonClicked;           // 0B0. Name src: OR PDB
    UInt8 pad0B1[0x3];              // 0B1. Name src: inferred
    void (*fpResult)();              // 0B4. Name src: OR PDB
    bool bTextureRelease;           // 0B8. Name src: OR PDB
    bool bMouseInMotion;                    // 0B9. Name src: OR PDB
    UInt8 pad0BA[0x2];              // 0BA. Name src: inferred
private:
    class TESObjectREFR* pPickRef;    // 0BC. Name src: OR PDB
    TESObjectREFR* pReticleRef;                  // 0C0. Name src: OR PDB
    TESObjectREFR* pCrossHairRef;                  // 0C4. Name src: OR PDB
    TESObjectREFR* pActivateRef;                  // 0C8. Name src: OR PDB
    TESObjectREFR* pTelekinesisRef;                  // 0CC. Name src: OR PDB
    NiPoint3 pActivatePickLocation;               // 0D0. Name src: OR PDB
    bool bFuzzyActivatePick;                    // 0DC. Name src: OR PDB
public:
    UInt8 pad0DD[0x3];              // 0DD. Name src: inferred
private:
    SInt32 iEnterStack[10];         // 0E0. Name src: OR PDB
    class ViewCaster* pViewCaster; // 108. Name src: OR PDB
    Actor* pJailSpeaker;                  // 10C. Name src: OR PDB
    Actor* pPayFineSpeaker;                  // 110. Name src: OR PDB
public:
    bool bShiftDown;                // 114. Name src: OR PDB
    UInt8 pad115[0x3];              // 115. Name src: inferred
    SInt32 iModifierKeys;                  // 118 flags. Name src: OR PDB
    SInt32 iRepeatingKey;                  // 11C. Name src: OR PDB
    UInt32 uKeyDownTime;                  // 120 time unk11C was set. Name src: OR PDB
    UInt32 uKeyRepeatStartTime;                  // 124. Name src: OR PDB
    Interface::enumGamepadButtons iLastGamepadEvent;                  // 128. Name src: OR PDB
    UInt32 uGamepadRepeatStartTime;                  // 12C. Name src: OR PDB
private:
    Timer* pTimers;                  // 130. Name src: OR PDB

public:
    // Cursor y in UI units from the top of the screen.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00593020 XB1.2.1 ? PC1.2 0x00592F80 PC1.1 0x00585DD0 PC1.0 0x00585F80 XB1.0 ?.
    inline SInt32 GetCursorY();
    // Cursor x in UI units from the left of the screen.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005952D0 XB1.2.1 ? PC1.2 0x00595230 PC1.1 0x00588020 PC1.0 0x00588230 XB1.0 ?.
    inline SInt32 GetCursorX();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Tile* GetMenusRoot() { return pMenusRoot; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetCurrentMainMenu() { return (SInt32)pMenusRoot->GetFloat(0x1771); }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDebugTextVisible(bool abVisible);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetPlayer3D() { return this->pPlayer3D; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    bool IsInMenuMode() { return this->cMenuMode != 1; }
#else
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
#ifdef XENON  // a system notification on screen also counts as menu mode
    BOOL IsInMenuMode() { return this->cMenuMode != 1 || IsXUIUp(); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822D8928 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static bool IsXUIUp();
#else
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    BOOL IsInMenuMode() { return this->cMenuMode != 1; }
#endif
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void InternalSetMenuMode(eMenuModeType aeMode) { cMenuMode = aeMode; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetMouseWheel() { return fMouseWheel; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetRealCursorX() { return sRealCursorPos.x; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetRealCursorY() { return sRealCursorPos.z; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetLastXDefault(SInt32 aiIncrement) { UInt32& ruiLast = this->iLastXDefault; ruiLast += aiIncrement; return ruiLast; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3 GetActivatePickLocation() { return this->pActivatePickLocation; }
private:
    // GLOBAL PC1.2.1 0x00B3A6E0 XB1.2.1 ? PC1.2 0x00B3A6E0 PC1.1 0x00AFAA40 PC1.0 0x00AE14F0 XB1.0 ?. Name src: OR PDB
    static InterfaceManager* pInstance;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsDebugTextVisible() { return bDebugTextVisible; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetInterfaceRoot() { return pInterfaceRoot; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsShiftDown();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetCharHit() { return iCharHit; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetPickDistance() { return iPickDistance; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetCursorOffsetY() { return iCursorOffsetY; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetCursorOffsetX() { return iCursorOffsetX; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Tile* GetStringRoot() { return pStringRoot; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Tile* GetCursor() { return pCursor; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetDragDroppingState() { return iDragDroppingState; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char GetMapPageNumber() { return cMapPageNumber; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char GetMenuMode() { return cMenuMode; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char GetStatsPageNumber() { return cStatsPageNumber; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetMouseHeldTime() { return fMouseHeldTime; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCursorOffsetX(SInt32 aCursorOffsetX) { iCursorOffsetX = aCursorOffsetX; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCursorOffsetY(SInt32 aCursorOffsetY) { iCursorOffsetY = aCursorOffsetY; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPickDistance(SInt32 aPickDistance) { iPickDistance = aPickDistance; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetTargetID() { return iTargetID; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTargetID(SInt32 aTargetID) { iTargetID = aTargetID; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetDebugTextRoot() { return pDebugTextRoot; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Tile* GetTarget() { return pTarget; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTarget(Tile* aTarget) { pTarget = aTarget; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAlphaProperty* GetAlphaProp() { return spAlphaProp; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SceneGraph* GetSceneGraph() { return spSceneGraph; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char GetMagicPageNumber() { return cMagicPageNumber; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char GetInventoryPageNumber() { return cInventoryPageNumber; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetPickedREFR() { return pCrossHairRef; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetActivateREFR() { return pActivateRef; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetTelekinesisREFR() { return pTelekinesisRef; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsActivatePickFuzzy() { return bFuzzyActivatePick; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Tile* GetCurrentFocusTarget() { return pMouseOverTarget; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0057DE50 XB1.2.1 0x822E08B0 PC1.2 0x0057DD80 PC1.1 0x00572480 PC1.0 0x00572650 XB1.0 ?.
    static void PlayMenuSound(SInt32 arg);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00593020 XB1.2.1 ? PC1.2 0x00592F80 PC1.1 0x00585DD0 PC1.0 0x00585F80 XB1.0 ?.
inline SInt32 InterfaceManager::GetCursorY()
{
    return (SInt32)(InterfaceManager::GetScreenHeight() - (InterfaceManager::GetScreenHeight() * 0.5f + sCursorPos.z));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005952D0 XB1.2.1 ? PC1.2 0x00595230 PC1.1 0x00588020 PC1.0 0x00588230 XB1.0 ?.
inline SInt32 InterfaceManager::GetCursorX()
{
    return (SInt32)(InterfaceManager::GetScreenWidth() * 0.5f + sCursorPos.x);
}

// Scroll bar helpers: the cursor position along a bar, clamped to [0, 1]. Names unknown.
#define SCROLL_POS(manager, bar) (((float)(manager)->GetCursorY() - (bar)->GetRealY()) / (bar)->GetFloat(Tile::eHeight))
#define SCROLL_MAX(a, b) (((a) < (b)) ? (b) : (a))
#define SCROLL_MIN(a, b) (((a) < (b)) ? (a) : (b))

class Menu;

#include "Oblivion/Interface/MenuManager.h"

// Menu timer node; the head node is a sentinel holding the tail in pPrev.
// CLASS InterfaceManager::Timer. Name src: OR PDB
class InterfaceManager::Timer
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Timer()
    {
        pPrev = 0;
        pNext = 0;
        fElapsed = 0.0f;
        pIndex = 0;
        fEnd = 0.001f;
    }

    void* pIndex;                    // 00. Name src: OR PDB
    float fElapsed;                   // 04. Name src: OR PDB
    float fEnd;                   // 08. Name src: OR PDB
    Timer* pPrev;  // 0C head: tail node. Name src: OR PDB
    Timer* pNext;  // 10. Name src: OR PDB
};


extern UInt32 iPickStage;

extern bool g_bMenuBGActive;

#endif
