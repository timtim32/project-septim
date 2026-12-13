// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/RaceSexMenu.h).
#ifndef OBLIVION_RACESEXMENU_H
#define OBLIVION_RACESEXMENU_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Misc/XKeyboardRequest.h"
#include "TESShared/BSString.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "Types.h"

class TESBoundObject;

class EditableTextField;

// Type location src: OR PDB.
// CLASS RaceSexMenu. Name src: EXE
class RaceSexMenu : public Menu
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SInt32 GenerateID();
public:
    // GLOBAL PC1.2.1 0x00B14500 XB1.2.1 0x82A66AF6 PC1.2 0x00B14500 PC1.1 0x00AD4F30 PC1.0 0x00ABF940 XB1.0 ?. Name src: OR PDB
    static bool bFirstDisplay;
    // Whether every required tile was found. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eWindow = 1,
        ePlayerGrab = 2,
        eName = 10,
        eScrollBar = 20,
        eScrollMarker = 21,
        eDone = 90,
        eRandom = 97,
        eUndo = 98,
        eReset = 99,
    };
    // FUNCTION PC1.2.1 0x005C4E40 XB1.2.1 0x8233D3D8 PC1.2 0x005C4CC0 PC1.1 0x005B6000 PC1.0 0x005B63C0 XB1.0 ?.
    RaceSexMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C4E10 XB1.2.1 0x8234D198 PC1.2 0x005C4C90 PC1.1 0x005B5FD0 PC1.0 0x005B6390 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005C4BF0 XB1.2.1 0x8233D8E8 PC1.2 0x005C4A70 PC1.1 0x005B5DD0 PC1.0 0x005B6190 XB1.0 ?.
    virtual ~RaceSexMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C26D0 XB1.2.1 0x823402F8 PC1.2 0x005C2550 PC1.1 0x005B3B10 PC1.0 0x005B3ED0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C3DD0 XB1.2.1 0x82342B70 PC1.2 0x005C3C50 PC1.1 0x005B45D0 PC1.0 0x005B4990 XB1.0 ?.
    virtual bool DoKey(SInt32 inputChar);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C2870 XB1.2.1 0x82342A90 PC1.2 0x005C26F0 PC1.1 0x005B3B70 PC1.0 0x005B3F30 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C2790 XB1.2.1 0x82340358 PC1.2 0x005C2610 PC1.1 0x005B3CA0 PC1.0 0x005B4060 XB1.0 ?.
    virtual void DoDownClick(SInt32 id, Tile* tile);
#if defined(XENON) || defined(VIBLIVION_SDL)
    // The right stick turns the face preview.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82340808 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aeButton, float afValue);
#endif
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C30C0 XB1.2.1 0x82347620 PC1.2 0x005C2F40 PC1.1 0x005B4580 PC1.0 0x005B4940 XB1.0 ?.
    void RaceSexMenu::UpdateName();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C28F0 XB1.2.1 0x82342DA0 PC1.2 0x005C2770 PC1.1 0x005B3D80 PC1.0 0x005B4140 XB1.0 ?.
    static void Close();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C2BA0 XB1.2.1 0x8234C9C8 PC1.2 0x005C2A20 PC1.1 0x005B4370 PC1.0 0x005B4730 XB1.0 ?.
    static void CheckClose();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C9CD0 XB1.2.1 0x8234CD20 PC1.2 0x005C9B50 PC1.1 0x005B8CB0 PC1.0 0x005B9070 XB1.0 ?.
    static void Randomize();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C9FC0 XB1.2.1 0x8234D0F0 PC1.2 0x005C9E40 PC1.1 0x005B8F00 PC1.0 0x005B92C0 XB1.0 ?.
    static void RandomizeFace();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C9F70 XB1.2.1 ? PC1.2 0x005C9DF0 PC1.1 0x005BB1D0 PC1.0 0x005BB590 XB1.0 ?.
    static void ResetFace();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C3110 XB1.2.1 0x8234A248 PC1.2 0x005C2F90 PC1.1 0x005B4BC0 PC1.0 0x005B4F80 XB1.0 ?.
    Tile* GetMenuPane(BSStringT<char> axPaneLabel);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C3440 XB1.2.1 0x8234A6C8 PC1.2 0x005C32C0 PC1.1 0x005B4EF0 PC1.0 0x005B52B0 XB1.0 ?.
    Tile* GetMenuPaneItem(BSStringT<char> axPaneLabel, BSStringT<char> axItemLabel);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C50A0 XB1.2.1 0x823446B8 PC1.2 0x005C4F20 PC1.1 0x005B6C80 PC1.0 0x005B7040 XB1.0 ?.
    bool UpdatePlayerHair(bool abSwapHairType);
    // Swaps the hair type and syncs the hair style toggle. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C5B00 XB1.2.1 0x82348E58 PC1.2 0x005C5980 PC1.1 0x005B7830 PC1.0 0x005B7BF0 XB1.0 ?.
    void ChangeHairStyle();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C3E10 XB1.2.1 0x82345690 PC1.2 0x005C3C90 PC1.1 0x005B5600 PC1.0 0x005B59C0 XB1.0 ?.
    bool UpdatePlayerEyes();
    // Syncs the eye toggle with the current eye index.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C9980 XB1.2.1 0x823497B0 PC1.2 0x005C9800 PC1.1 0x005B8000 PC1.0 0x005B83C0 XB1.0 ?.
    void ChangeEyes(bool abRecreateHead);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005C62D0 XB1.2.1 0x823496B8 PC1.2 0x005C6150 PC1.1 0x005B7F50 PC1.0 0x005B8310 XB1.0 ?.
    void ChangeHairLength();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C9650 XB1.2.1 0x823481A0 PC1.2 0x005C94D0 PC1.1 0x005BA800 PC1.0 0x005BABC0 XB1.0 ?.
    void ChangeMenuPanes(BSStringT<char> axButtonPane, BSStringT<char> axPaneLabel, bool abResetSliders);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C6AF0 XB1.2.1 0x8234B748 PC1.2 0x005C6970 PC1.1 0x005B87C0 PC1.0 0x005B8B80 XB1.0 ?.
    void ResetSliders(Tile* apTile, Tile* apIgnoreTile);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005CE570 XB1.2.1 0x82342BD0 PC1.2 0x005CE3F0 PC1.1 0x005BF110 PC1.0 0x005BF4D0 XB1.0 ?.
    virtual void DoIdle();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005C3BE0 XB1.2.1 0x823404C8 PC1.2 0x005C3A60 PC1.1 0x005B43C0 PC1.0 0x005B4780 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // Names unknown.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x005CDEF0 XB1.2.1 0x823499F0 PC1.2 0x005CDD70 PC1.1 0x005BEB00 PC1.0 0x005BEEC0 XB1.0 ?.
    void SliderRelease();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C2BF0 XB1.2.1 0x823430C0 PC1.2 0x005C2A70 PC1.1 0x005B3FB0 PC1.0 0x005B4370 XB1.0 ?.
    void UpdateCamera(float afPercentage, float afAngleMod);
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C2B50 XB1.2.1 0x8234C1B8 PC1.2 0x005C29D0 PC1.1 0x005B3C50 PC1.0 0x005B4010 XB1.0 ?.
    void SetToggleValue(Tile* apTile, float afValue);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8234C128 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSliderValue(Tile* apMenuPaneItem, float afValue);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005CC200 XB1.2.1 0x823408F8 PC1.2 0x005CC080 PC1.1 0x005BD3A0 PC1.0 0x005BD760 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
private:
    // Helpers of DoClick.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C2730 XB1.2.1 ? PC1.2 0x005C25B0 PC1.1 0x005B3BF0 PC1.0 0x005B3FB0 XB1.0 ?.
    void ReadyTextField();
    // Adds a text item under a parent tile.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C4800 XB1.2.1 0x82348030 PC1.2 0x005C4680 PC1.1 0x005B4AA0 PC1.0 0x005B4E60 XB1.0 ?.
    Tile* AddText(Tile* apParent, BSStringT<char> asText);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005C4340 XB1.2.1 0x823476A8 PC1.2 0x005C41C0 PC1.1 0x005B4610 PC1.0 0x005B49D0 XB1.0 ?.
    Tile* AddPane(Tile* apWindow, BSStringT<char> axLabel, SInt32 aiID, SInt32 aiPageNum);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C4630 XB1.2.1 0x82347AE0 PC1.2 0x005C44B0 PC1.1 0x005B48F0 PC1.0 0x005B4CB0 XB1.0 ?.
    Tile* AddToggle(Tile* apPane, BSStringT<char> axLabel, bool abDefault);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C4480 XB1.2.1 0x82347860 PC1.2 0x005C4300 PC1.1 0x005B4750 PC1.0 0x005B4B10 XB1.0 ?.
    Tile* AddButton(Tile* apPane, BSStringT<char> axLabel, BSStringT<char> axString, bool abShowLabel, bool abDefault);
    // Refreshes one slider tile.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C9AB0 XB1.2.1 0x8234B450 PC1.2 0x005C9930 PC1.1 0x005BAFA0 PC1.0 0x005BB360 XB1.0 ?.
    bool CheckSliderDiff(Tile* apTile);
public:
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x005C6390 XB1.2.1 0x8234A748 PC1.2 0x005C6210 PC1.1 0x005B8130 PC1.0 0x005B84F0 XB1.0 ?.
    void OnFaceSliderChange(SInt32 apChangedSlider);
private:
    // Refreshes all slider tiles.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C9BA0 XB1.2.1 0x8234B660 PC1.2 0x005C9A20 PC1.1 0x005BB0A0 PC1.0 0x005BB460 XB1.0 ?.
    void SliderChecker();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005C91E0 XB1.2.1 0x823473A8 PC1.2 0x005C9060 PC1.1 0x005B7630 PC1.0 0x005B79F0 XB1.0 ?.
    void ReCreatePlayerHead();
    // Renders a slider template under a parent tile and registers its two drag ids.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C93F0 XB1.2.1 0x82347D30 PC1.2 0x005C9270 PC1.1 0x005BA5C0 PC1.0 0x005BA980 XB1.0 ?.
    Tile* AddSlider(Tile* apPane, BSStringT<char> axLabel, SInt32 aiEditorID, SInt32 aiTexGeoFlag, bool abDefault);
    // Slider position of a drag id.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C6860 XB1.2.1 0x8234AFB8 PC1.2 0x005C66E0 PC1.1 0x005B8590 PC1.0 0x005B8950 XB1.0 ?.
    float GetSliderValue(SInt32 aiSubID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C9C70 XB1.2.1 0x8234D048 PC1.2 0x005C9AF0 PC1.1 0x005BB170 PC1.0 0x005BB530 XB1.0 ?.
    static void Reset();
    // Rebuilds the player head.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C7BA0 XB1.2.1 0x82345D20 PC1.2 0x005C7A20 PC1.1 0x005B8F50 PC1.0 0x005B9310 XB1.0 ?.
    bool UpdateLimits(bool abOnCreate);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005CDA30 XB1.2.1 0x82348640 PC1.2 0x005CD8B0 PC1.1 0x005BAB00 PC1.0 0x005BAEC0 XB1.0 ?.
    void ChangeRace();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C2F20 XB1.2.1 0x823433B8 PC1.2 0x005C2DA0 PC1.1 0x005B42A0 PC1.0 0x005B4660 XB1.0 ?.
    static void UpdatePlayerBody();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82349920 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ChangeAge();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005C9770 XB1.2.1 0x82348358 PC1.2 0x005C95F0 PC1.1 0x005BA900 PC1.0 0x005BACC0 XB1.0 ?.
    void ToggleGender();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C4920 XB1.2.1 0x8234BDD0 PC1.2 0x005C47A0 PC1.1 0x005B5B10 PC1.0 0x005B5ED0 XB1.0 ?.
    void TestHair();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005C5C30 XB1.2.1 0x82348FB0 PC1.2 0x005C5AB0 PC1.1 0x005B7950 PC1.0 0x005B7D10 XB1.0 ?.
    void ChangeHairColor(bool abChangeName);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C5F00 XB1.2.1 0x823492D8 PC1.2 0x005C5D80 PC1.1 0x005B7BC0 PC1.0 0x005B7F80 XB1.0 ?.
    void ChangePrefabHairColor();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C34D0 XB1.2.1 0x8234C298 PC1.2 0x005C3350 PC1.1 0x005B4F70 PC1.0 0x005B5330 XB1.0 ?.
    void CheckHairColorChange();
    // Resets the hair to the race default.
    // Defined in RaceSexMenu.cpp.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005C6EA0 XB1.2.1 0x8234CA60 PC1.2 0x005C6D20 PC1.1 0x005B8B00 PC1.0 0x005B8EC0 XB1.0 ?.
    void SetDefaultHair();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C7070 XB1.2.1 0x82343668 PC1.2 0x005C6EF0 PC1.1 0x005B6240 PC1.0 0x005B6600 XB1.0 ?.
    static void UpdatePlayerHead(bool abChangeRace);

    Tile* pWindow; // 28. Name src: OR PDB
    Tile* pPlayerGrab; // 2C. Name src: OR PDB
    Tile* pName; // 30. Name src: OR PDB
    Tile* pScrollBar; // 34. Name src: OR PDB
    Tile* pScrollMarker; // 38. Name src: OR PDB
    Tile* pDone; // 3C. Name src: OR PDB
    Tile* pMain;                  // 40. Name src: OR PDB
    Tile* pSubRace;                  // 44. Name src: OR PDB
    Tile* pSubHair;                  // 48. Name src: OR PDB
    Tile* pSubFace;                  // 4C. Name src: OR PDB
    Tile* pSubShape;                  // 50. Name src: OR PDB
    Tile* pSubTone;                  // 54. Name src: OR PDB
    Tile* pSubFaceGeneral;         // 58. Name src: OR PDB
    Tile* pBrow;                   // 5C. Name src: OR PDB
    Tile* pCheeks;                 // 60. Name src: OR PDB
    Tile* pChin;                   // 64. Name src: OR PDB
    Tile* pEyes;                   // 68. Name src: OR PDB
    Tile* pForehead;               // 6C. Name src: OR PDB
    Tile* pJaw;                    // 70. Name src: OR PDB
    Tile* pMouth;                  // 74. Name src: OR PDB
    Tile* pNose;                   // 78. Name src: OR PDB
    Tile* pSkinGeneral;            // 7C. Name src: OR PDB
    Tile* pBeard;                  // 80. Name src: OR PDB
    Tile* pEyesTexture;            // 84. Name src: OR PDB
    Tile* pEyebrows;               // 88. Name src: OR PDB
    Tile* pMouthLips;              // 8C. Name src: OR PDB
    Tile* pNoseTexture;            // 90. Name src: OR PDB
    Tile* pMenuItems[0x1F4];        // 94 indexed by tile id. Name src: OR PDB

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Tile* GetTileBySubID(Tile* apTile);
    TESBoundObject* pHelmet;                  // 864. Name src: OR PDB
    bool bGender;                     // 868. Name src: OR PDB
    SInt32 iRace;                  // 86C. Name src: OR PDB
    SInt32 iHair;                  // 870. Name src: OR PDB
    float fHairLength;             // 874. Name src: OR PDB
    union
    {
        UInt32 iHairColor;  // Name src: OR PDB
        UInt8 aucHairColor[4];  // Name src: inferred
    };  // 878. hair color RGBA.
    SInt32 iEyes;                  // 87C. Name src: OR PDB
    float fAge;                   // 880. Name src: OR PDB
    float fComp;                   // 884. Name src: OR PDB
    SInt32 iTotalGeoTex;                  // 888. Name src: OR PDB
    SInt32 iColorLast;                  // 88C prefab hair color index. Name src: OR PDB
    SInt32 iTimer;                  // 890. Name src: OR PDB
    bool bIsIn3rdPerson;              // 894. Name src: OR PDB
    float fMouseDownX;                // 898. Name src: OR PDB
    float fScrollOffset;              // 89C. Name src: OR PDB
    float fHeadRotStart;                   // 8A0. Name src: OR PDB
    NiPoint3 xCameraPos;                // 8A4. Name src: OR PDB
    SInt32 iDragVert;                  // 8B0. Name src: OR PDB
    NiPoint3 xFaceIntersect;                // 8B4. Name src: OR PDB
    NiPoint3 xPlaneNormal;                // 8C0. Name src: OR PDB
    float fPlaneValue;                   // 8CC. Name src: OR PDB
    bool bDragingFace;                // 8D0. Name src: OR PDB
    FR2MatrixVTC<float> (*pLastProjCoord)[2][2]; // 8D4. Name src: OR PDB
    FR2MatrixVTC<float> (*pLastFaceCoord)[2][2]; // 8D8. Name src: OR PDB
    float fMouseLastPosX;                   // 8DC. Name src: OR PDB
    float fMouseLastPosY;                   // 8E0. Name src: OR PDB
    NiTriBasedGeom* pFaceTri;       // 8E4. Name src: OR PDB
    SInt32 iSubMenu;                // 8E8. Name src: OR PDB
    EditableTextField* pNameTextField; // 8EC. Name src: OR PDB
    UInt32 uiHairColor[0x10];  // 8F0. Name src: OR PDB
    BSStringT<char> sHairColor[0x10];       // 930. Name src: OR PDB
#ifdef XENON
    XKeyboardRequest kKeyboard;     // 9B0 Xbox only: name entry through the on-screen keyboard. Name src: inferred
    bool bNameEntered;              // 9E4 Xbox only: set once a keyboard name was accepted. Name src: inferred
#endif
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005CA010 XB1.2.1 0x8233DAB8 PC1.2 0x005C9E90 PC1.1 0x005BB220 PC1.0 0x005BB5E0 XB1.0 ?.
    static Tile* Create(bool aeContext);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline Tile* RaceSexMenu::GetTileBySubID(Tile* apTile)
{
    return pMenuItems[(SInt32)apTile->GetFloat(Tile::eUser6)];
}

// Whether every required tile was found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool RaceSexMenu::IsWellFormedMenu()
{
    if (!pWindow || !pPlayerGrab || !pName || !pDone)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C4E10 XB1.2.1 0x8234D198 PC1.2 0x005C4C90 PC1.1 0x005B5FD0 PC1.0 0x005B6390 XB1.0 ?.
inline SInt32 RaceSexMenu::GetClass()
{
    return 0x40C;
}

#endif
