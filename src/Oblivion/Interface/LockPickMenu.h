// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/LockPickMenu.h).
#ifndef OBLIVION_LOCKPICKMENU_H
#define OBLIVION_LOCKPICKMENU_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/LipSyncBackgroundManager.h"
#include "Oblivion/Interface/Interface.h"
#include "TESShared/BSTCaseInsensitiveStringMap.h"
#include "BSShared/BSTPersistentList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/TESForm.h"
#include "Oblivion/Interface/Menu.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/IOManager.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS LockPickMenu. Name src: EXE
class LockPickMenu : public Menu
{
public:
#ifdef XENON
    friend class XNotifyListener;
#endif
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumPickState
    {
        ePickMoving = 0,
        ePickPicking = 1,
        ePickDone = 2,
        ePickResetting = 3,
        ePickBreaking = 4,
        ePickUnlocking = 5,
        ePickClosing = 6,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eBackground = 1,
        eQuitButton = 2,
        ePick = 3,
        eMeter = 4,
        eAutoAttempt = 5,
        eTumbler1 = 11,
        eTumbler2 = 12,
        eTumbler3 = 13,
        eTumbler4 = 14,
        eTumbler5 = 15,
        eBolt = 20,
    };
    // One lock tumbler. Fields unknown.
    // Type location src: inferred.
    // CLASS Tumbler. Name src: inferred
    struct Tumbler
    {
        float fAnimTime;                  // 00. Name src: OR PDB
        SInt32 iUpTimer;                  // 04. Name src: OR PDB
        UInt32 iPauseTime;                // 08. Name src: OR PDB
        float fInitialTumblerVelY;        // 0C. Name src: OR PDB
        float fTumblerGravity;            // 10. Name src: OR PDB
        float fCurrentVelY;               // 14. Name src: OR PDB
        bool bTumbling;                   // 18. Name src: OR PDB
        bool bSolved;                     // 19. Name src: OR PDB
        bool bFirstFrame;                 // 1A. Name src: OR PDB
        UInt8 pad1B;                    // 1B. Name src: inferred
        SInt32 iTumblerCenter;            // 1C. Name src: OR PDB
        Tile* pTumblerTile;               // 20. Name src: OR PDB
        TESGameSoundHandle* psoundHand;   // 24. Name src: OR PDB
    };

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AF0D0 XB1.2.1 0x82320B80 PC1.2 0x005AF020 PC1.1 0x005A1160 PC1.0 0x005A1340 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B0D20 XB1.2.1 0x82321030 PC1.2 0x005B0C70 PC1.1 0x005A2B40 PC1.0 0x005A2D20 XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B0A00 XB1.2.1 0x82320C30 PC1.2 0x005B0950 PC1.1 0x005A2820 PC1.0 0x005A2A00 XB1.0 ?.
    virtual void DoDownClick(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B11A0 XB1.2.1 0x82321200 PC1.2 0x005B10F0 PC1.1 0x005A2FC0 PC1.0 0x005A31A0 XB1.0 ?.
    virtual void DoIdle();
    // Closes the menu on cancel.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B07E0 XB1.2.1 0x82321C50 PC1.2 0x005B0730 PC1.1 0x005A2630 PC1.0 0x005A2810 XB1.0 ?.
    void QuitClicked();
private:
    // Plays a sound by editor ID.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AFD50 XB1.2.1 0x823227E8 PC1.2 0x005AFCA0 PC1.1 0x005A1500 PC1.0 0x005A16E0 XB1.0 ?.
    void LockSound(const char* editorID);
public:
private:
    // Rolls a tumbler's travel and speed from the lock level and the player's Security skill.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AFDA0 XB1.2.1 0x82322908 PC1.2 0x005AFCF0 PC1.1 0x005A15B0 PC1.0 0x005A1790 XB1.0 ?.
    void VaryTumbler(SInt32 aiTumbler);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x823215D8 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetRandom();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AF960 XB1.2.1 0x82320A78 PC1.2 0x005AF8B0 PC1.1 0x005A2110 PC1.0 0x005A22F0 XB1.0 ?.
    static void Close();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B0E70 XB1.2.1 0x823220D0 PC1.2 0x005B0DC0 PC1.1 0x005A2C90 PC1.0 0x005A2E70 XB1.0 ?.
    void UpdateTumblerPosition();
#ifdef VIBLIVION_SDL
    // The XENON UpdateTumblerPosition: the left stick or the d-pad steps the pick along the tumblers.
    void UpdatePadTumblerPosition();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B0830 XB1.2.1 0x823225C0 PC1.2 0x005B0780 PC1.1 0x005A2680 PC1.0 0x005A2860 XB1.0 ?.
    void TumblerOffset();
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005B0620 XB1.2.1 0x82321A00 PC1.2 0x005B0570 PC1.1 0x005A2470 PC1.0 0x005A2650 XB1.0 ?.
    void PickBreaking();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AFA40 XB1.2.1 ? PC1.2 0x005AF990 PC1.1 0x005A1220 PC1.0 0x005A1400 XB1.0 ?.
    void PickResetting();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AFA80 XB1.2.1 0x82321CC8 PC1.2 0x005AF9D0 PC1.1 0x005A1260 PC1.0 0x005A1440 XB1.0 ?.
    void SetPickPosition();
    // Tumbler under a pick position.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AF190 XB1.2.1 0x82322870 PC1.2 0x005AF0E0 PC1.1 0x005A1550 PC1.0 0x005A1730 XB1.0 ?.
    SInt32 GetClosestTumbler(SInt32 iCursorX);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B0260 XB1.2.1 0x82322F40 PC1.2 0x005B01B0 PC1.1 0x005A19C0 PC1.0 0x005A1BA0 XB1.0 ?.
    bool AutoAttempt();
    // Whether all tiles of the menu exist.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AF070 XB1.2.1 ? PC1.2 0x005AEFC0 PC1.1 0x005A10F0 PC1.0 0x005A12D0 XB1.0 ?.
    bool IsWellFormedMenu();
    // Opens the menu for a locked reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005AF440 XB1.2.1 0x82320188 PC1.2 0x005AF390 PC1.1 0x005A1BF0 PC1.0 0x005A1DD0 XB1.0 ?.
    static Tile* Create(TESObjectREFR* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AF200 XB1.2.1 0x82323088 PC1.2 0x005AF150 PC1.1 0x005A1AE0 PC1.0 0x005A1CC0 XB1.0 ?.
    void DropTumblers();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B03B0 XB1.2.1 0x82321668 PC1.2 0x005B0300 PC1.1 0x005A21F0 PC1.0 0x005A23D0 XB1.0 ?.
    void PickedTumbler();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005AF300 XB1.2.1 0x82323280 PC1.2 0x005AF250 PC1.1 0x005A10D0 PC1.0 0x005A12B0 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005AF310 XB1.2.1 ? PC1.2 0x005AF260 PC1.1 0x005A0FE0 PC1.0 0x005A11C0 XB1.0 ?.
    LockPickMenu();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005A10E0 PC1.0 0x005A12C0 XB1.0 ?.
    virtual ~LockPickMenu() {}

private:
    Tile* pBackground;                      // 28. Name src: OR PDB
    Tile* pQuitButton;                      // 2C. Name src: OR PDB
    Tile* pMeter;                      // 30. Name src: OR PDB
    Tile* pAutoAttempt;                      // 34. Name src: OR PDB
    TESObjectREFR* pTarget;            // 38 locked door or container. Name src: OR PDB
    SInt32 iNumberPicks;                  // 3C. Name src: OR PDB
    UInt32 iCurrentTime;                  // 40. Name src: OR PDB
    UInt32 iLastFrame;                  // 44. Name src: OR PDB
public:
    // Lock settings and tumbler state.
    // Type location src: inferred.
    // CLASS sLock. Name src: OR PDB
    struct sLock
    {
        SInt32 iLockLevel;        // 00. Name src: OR PDB
        SInt32 iLockNumSteps;           // 04. Name src: OR PDB
        SInt32 iMinPause;               // 08. Name src: OR PDB
        SInt32 iMaxPause;               // 0C. Name src: OR PDB
        float fSpeedVariation;          // 10. Name src: OR PDB
        float fPercentChange;           // 14. Name src: OR PDB
        float fTumblerVelMax;           // 18. Name src: OR PDB
        float fTumblerVelMin;           // 1C. Name src: OR PDB
        float fAdjustedVelMin;          // 20. Name src: OR PDB
        float fTumblerFallVel;          // 24. Name src: OR PDB
        float fGravity;                 // 28. Name src: OR PDB
        float fRand;                    // 2C. Name src: OR PDB
        float fAnimMax;                 // 30. Name src: OR PDB
        Tumbler Tumblers[5];            // 34. Name src: OR PDB
        Tile* pBolt;                    // FC. Name src: OR PDB
    };
private:
    sLock Lock;                       // 48. Name src: OR PDB
public:
    // Lock pick position and motion.
    // Type location src: inferred.
    // CLASS Pick. Name src: OR PDB
    struct Pick
    {
        float fPickXPos;                // 00. Name src: OR PDB
        float fPickYPos;                // 04. Name src: OR PDB
        SInt32 iPickState;              // 08. Name src: OR PDB
        float fInitialVelY;             // 0C. Name src: OR PDB
        float fCurrentVelY;             // 10. Name src: OR PDB
        float fPickGravity;             // 14. Name src: OR PDB
        SInt32 iMouseCurrentTumbler;    // 18. Name src: OR PDB
        SInt32 iMouseLastTumbler;       // 1C. Name src: OR PDB
        SInt32 iMouseClosestTumbler;    // 20. Name src: OR PDB
        SInt32 iPickCurrentRegion;      // 24. Name src: OR PDB
        bool bPickScrapeSound;          // 28. Name src: OR PDB
        Tile* pPickTumbler;             // 2C. Name src: OR PDB
        Tile* pPick;                    // 30. Name src: OR PDB
    };
private:
    Pick LockPick;                    // 148. Name src: OR PDB
    bool bAlarm;                      // 17C set once the trespass alarm is raised. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AF300 XB1.2.1 0x82323280 PC1.2 0x005AF250 PC1.1 0x005A10D0 PC1.0 0x005A12B0 XB1.0 ?.
inline SInt32 LockPickMenu::GetClass()
{
    return 0x3F6;
}

#endif
