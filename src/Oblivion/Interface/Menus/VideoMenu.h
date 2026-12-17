// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/VideoMenu.h).
#ifndef OBLIVION_VIDEOMENU_H
#define OBLIVION_VIDEOMENU_H

#include "RHI/D3DXMath.h"
#include "Oblivion/Interface/Menu.h"
#include "Types.h"

class Setting;
template <class T> class SettingT;
class GameSettingCollection;

// Type location src: OR PDB.
// CLASS VideoMenu. Name src: EXE
#ifdef VIBLIVION
class SettingsPage;
#endif
class VideoMenu : public Menu
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DDCA0 XB1.2.1 ? PC1.2 0x005DDA90 PC1.1 0x005CFAB0 PC1.0 0x005CFC30 XB1.0 ?.
    static void Show();
#ifdef VIBLIVION
    // Harness: scrolls the open video menu by rows (positive down), as the mouse wheel does.
    static void HarnessScroll(SInt32 aiRows);
#endif
private:
    // GLOBAL PC1.2.1 0x00B3B744 XB1.2.1 ? PC1.2 0x00B3B744 PC1.1 0x00AFD1D8 PC1.0 0x00AE3BD8 XB1.0 ?. Name src: OR PDB
    static UInt16 ucMessageFlags;
    // GLOBAL PC1.2.1 0x00B147F8 XB1.2.1 ? PC1.2 0x00B147F8 PC1.1 0x00AD5228 PC1.0 0x00ABFC38 XB1.0 ?. Name src: OR PDB
    static SInt32 iMsgNum;
    // GLOBAL PC1.2.1 0x00B147F0 XB1.2.1 ? PC1.2 0x00B147F0 PC1.1 0x00AD5220 PC1.0 0x00ABFC30 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection>* pWaterLevels[2];
    // GLOBAL PC1.2.1 0x00B147E4 XB1.2.1 ? PC1.2 0x00B147E4 PC1.1 0x00AD5214 PC1.0 0x00ABFC24 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection>* pBloodLevels[3];
    // GLOBAL PC1.2.1 0x00B147D8 XB1.2.1 ? PC1.2 0x00B147D8 PC1.1 0x00AD5208 PC1.0 0x00ABFC18 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection>* pSizes[3];
    // GLOBAL PC1.2.1 0x00B3B740 XB1.2.1 ? PC1.2 0x00B3B740 PC1.1 0x00AFD1D4 PC1.0 0x00AE3BD4 XB1.0 ?. Name src: OR PDB
    static bool bLODChangedStatus;
#ifdef XENON
    // Gamma when the menu opened (Create); Done marks the profile settings changed if it moved.
    // GLOBAL PC1.2.1 ? XB1.2.1 0x82AF15CC PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
    static float fOpenGamma;
#endif
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum WaterDetailLevel
    {
        WD_LOW = 0,
        WD_HIGH = 1,
        WD_COUNT = 2,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum TileIndex
    {
        eReturnButton = 0,
        eVerticalScrollBar = 1,
        eVerticalScrollMarker = 2,
        eDefaultsButton = 3,
        eGammaSlider = 4,
        eGammaSlider_m = 5,
        eMainRect = 6,
        eResolutionLeft = 7,
        eDistantLOD = 8,
        eSelfShadows = 9,
        eCanopyShadows = 10,
        eTreeLOD = 11,
        eTreeLOD_m = 12,
        eActorLOD = 13,
        eActorLOD_m = 14,
        eItemLOD = 15,
        eItemLOD_m = 16,
        eObjectLOD = 17,
        eObjectLOD_m = 18,
        eTextureSize = 19,
        eGrassShadows = 20,
        eGrassFadeDist = 21,
        eGrassFadeDist_m = 22,
        eItemLODHighlight = 23,
        eObjectLODHighlight = 24,
        eResolutionRight = 25,
        eResolutionRect = 26,
        eViewDistance = 27,
        eViewDistance_m = 28,
        eDistantBuildings = 29,
        eDistantTrees = 30,
        eInteriorShadows = 31,
        eInteriorShadows_m = 32,
        eExteriorShadows = 33,
        eExteriorShadows_m = 34,
        eSpecularLighting = 35,
        eSpecularLighting_m = 36,
        eHDRLighting = 37,
        eWaterDetail = 38,
        eWaterReflections = 39,
        eWaterDisplacement = 40,
        eWindowReflections = 41,
        eBloodDecals = 42,
        eAntiAliasingRect = 43,
        eAntiAliasingLeft = 44,
        eAntiAliasingRight = 45,
        eBloom = 46,
        eShadowFiltering = 47,
        NUM_TILES = 48,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum TextureSize
    {
        TS_LARGE = 0,
        TS_MEDIUM = 1,
        TS_SMALL = 2,
        TS_NUM_SIZES = 3,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum MessageFlag
    {
        MF_HDR = 0,
        MF_DIST_BUILD = 1,
        MF_DIST_TREE = 2,
        MF_TEXTURE_SIZE = 3,
        MF_ANTIALIASING = 4,
        MF_ONOFF1 = 5,
        MF_ONOFF2 = 6,
        MF_ONOFF3 = 7,
        MF_ONOFF4 = 8,
        MF_BLUR = 9,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum BloodDecalLevel
    {
        BD_OFF = 0,
        BD_LOW = 1,
        BD_HIGH = 2,
        BD_COUNT = 3,
    };
    // FUNCTION PC1.2.1 0x00587BC0 XB1.2.1 ? PC1.2 0x00587B90 PC1.1 0x0057B050 PC1.0 0x0057B230 XB1.0 ?.
    VideoMenu();
    // Type location src: inferred.
    struct VideoRes
    {
        UInt32 uiWidth;  // Name src: OR PDB
        UInt32 uiHeight;  // Name src: OR PDB

        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool operator==(const VideoRes& arOther) const
        {
            return uiWidth == arOther.uiWidth && uiHeight == arOther.uiHeight;
        }
    };
    // Whether the renderer can use the HDR options.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x005DDD00 XB1.2.1 ? PC1.2 0x005DDAF0 PC1.1 0x005CF770 PC1.0 0x005CFA10 XB1.0 ?.
    static UInt32 CanUseHDR();
    // Shows the texture size option.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DDD20 XB1.2.1 ? PC1.2 0x005DDB10 PC1.1 0x005CF7B0 PC1.0 0x005CF910 XB1.0 ?.
    void SetTextureSize();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DDD60 XB1.2.1 ? PC1.2 0x005DDB50 PC1.1 0x005CF7F0 PC1.0 0x005CF950 XB1.0 ?.
    void SetBloodDecals();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DDDA0 XB1.2.1 ? PC1.2 0x005DDB90 PC1.1 0x005CF830 PC1.0 0x005CF990 XB1.0 ?.
    void SetWaterDetail();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DDDE0 XB1.2.1 ? PC1.2 0x005DDBD0 PC1.1 0x005CF870 PC1.0 0x005CF9D0 XB1.0 ?.
    void SetShadowFiltering();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DDE20 XB1.2.1 0x82364068 PC1.2 0x005DDC10 PC1.1 0x005D0220 PC1.0 0x005D03A0 XB1.0 ?.
    static void Close();
    // Shows the antialiasing option.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DE920 XB1.2.1 ? PC1.2 0x005DE710 PC1.1 0x005D0080 PC1.0 0x005D0200 XB1.0 ?.
    void SetAntiAliasingText();
    // Warns once that an option needs a restart.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x005DE960 XB1.2.1 ? PC1.2 0x005DE750 PC1.1 0x005D00E0 PC1.0 0x005D0260 XB1.0 ?.
    static void ShowRestartMessage();
    // Enables the HDR option tiles.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DE9C0 XB1.2.1 ? PC1.2 0x005DE7B0 PC1.1 0x005D0140 PC1.0 0x005D02C0 XB1.0 ?.
    void ValidateLOD(bool abEnable);
    // Shows the selected resolution.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DEAD0 XB1.2.1 ? PC1.2 0x005DE8C0 PC1.1 0x005D0530 PC1.0 0x005D06B0 XB1.0 ?.
    void SetResolutionText();
    // Index of the tile with an id.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00587C20 XB1.2.1 ? PC1.2 0x00587BF0 PC1.1 0x005CF790 PC1.0 0x005CF8F0 XB1.0 ?.
    TileIndex GetIndex(SInt32 id);
    // Refreshes the option tiles.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DE2E0 XB1.2.1 ? PC1.2 0x005DE0D0 PC1.1 0x005CFAE0 PC1.0 0x005CFC60 XB1.0 ?.
    void SetSliderValues();
#ifdef VIBLIVION
    // The port's menu (openspec video-settings-menu): a SettingsPage of the video settings in place of the retail
    // file's tiles. Whether Data\Menus\Options\video_menu.xml is the retail file (a mod's own menu loads as it is).
    static bool IsRetailFile();
    static SettingsPage* NewPage();
    // The preset level this hardware gets, and its once-only apply at the first frame (openspec: player-options).
    static SInt32 HardwareLevel();
    static void FirstStartPreset();
    bool CreateModern(SettingsPage* apPage, float afDepth);
    static void ReturnModern();
    // The Game Feel page (openspec: gameplay-settings-menu): a second SettingsPage in this host, from Options > Game Feel.
    static SettingsPage* NewGameFeelPage();
    static bool CreateGameFeel();
    static void ReturnGameFeel();
public:
    struct Access;
    // Q and E, LB and RB switch tabs; the pad's arrows walk and step the rows (SettingsPage).
    virtual bool DoKey(SInt32 aiKey);
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);
    // Harness: SettingsPage::Harness on the open menu ("Tab n", "Preset n", "Step <label> <n>", ...).
    static void HarnessCommand(const char* apCommand);
#endif
#ifdef XENON
    // Xbox has only the gamma slider: snaps it to the current gamma.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82364558 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void UpdateGammaSlider();
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005DF160 XB1.2.1 0x82364100 PC1.2 0x005DEF50 PC1.1 0x005D0BA0 PC1.0 0x005D0D20 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DEB80 XB1.2.1 0x82363A90 PC1.2 0x005DE970 PC1.1 0x005D05D0 PC1.0 0x005D0750 XB1.0 ?.
    static bool Create();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00587C40 XB1.2.1 0x822E5A98 PC1.2 0x00587C10 PC1.1 0x0057B0B0 PC1.0 0x0057B290 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DDC60 XB1.2.1 ? PC1.2 0x005DDA50 PC1.1 0x005CF8B0 PC1.0 0x005CFA30 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DE110 XB1.2.1 0x82364290 PC1.2 0x005DDF00 PC1.1 0x005CF8F0 PC1.0 0x005CFA70 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DE280 XB1.2.1 0x823644A0 PC1.2 0x005DE070 PC1.1 0x005CFA50 PC1.0 0x005CFBD0 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00587C10 XB1.2.1 0x822E5A90 PC1.2 0x00587BE0 PC1.1 0x0057B0A0 PC1.0 0x0057B280 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x00587C60 XB1.2.1 ? PC1.2 0x00587C30 PC1.1 0x0057B0F0 PC1.0 0x0057B2D0 XB1.0 ?.
    virtual ~VideoMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DDEA0 XB1.2.1 0x823641C0 PC1.2 0x005DDC90 PC1.1 0x005D02A0 PC1.0 0x005D0420 XB1.0 ?.
    virtual void DoIdle();

private:
#ifdef XENON
    Tile* pTiles[7];  // 28. by id - 1; the Xbox menu has only the gamma slider page. Name src: OR PDB
#else
    Tile* pTiles[0x30];            // 28 by id - 1. Name src: OR PDB
#endif
    Tile* pActive;                // E8. Name src: OR PDB
    TextureSize eCurrentTextureSize;                   // EC texture size option. Name src: OR PDB
    BloodDecalLevel eCurrentBloodDecalLevel;                   // F0. Name src: OR PDB
    BloodDecalLevel eCurrentShadowFilterLevel;                   // F4. Name src: OR PDB
    WaterDetailLevel eCurrentWaterDetailLevel;                   // F8. Name src: OR PDB
    _D3DMULTISAMPLE_TYPE eCurrentAntiAliasingLevel;                   // FC antialiasing samples. Name src: OR PDB
    NiTList<VideoRes> xResolutions; // 100. Name src: OR PDB
    NiTListIterator pCurrentRes; // 110 selected display mode. Name src: OR PDB
    bool bOriginalLODStatus;                   // 114. Name src: OR PDB
    bool bValidate;                   // 115 handling a click. Name src: OR PDB
public:
    UInt8 pad116[2];                // 116. Name src: inferred
#ifdef VIBLIVION
private:
    SettingsPage* pPage;            // the port's menu, owned; 0 for the retail file's tiles
public:
#endif
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DDCD0 XB1.2.1 ? PC1.2 0x005DDAC0 PC1.1 0x005D00D0 PC1.0 0x005D0250 XB1.0 ?.
    static UInt8 GetLODChangedStatus();
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00587C10 XB1.2.1 0x822E5A90 PC1.2 0x00587BE0 PC1.1 0x0057B0A0 PC1.0 0x0057B280 XB1.0 ?.
inline SInt32 VideoMenu::GetClass()
{
    return 0x3FA;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00587C40 XB1.2.1 0x822E5A98 PC1.2 0x00587C10 PC1.1 0x0057B0B0 PC1.0 0x0057B290 XB1.0 ?.
inline void VideoMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
#ifdef XENON
    if (aiID > 0 && aiID <= 7)
#else
    if (aiID > 0 && aiID <= 48)
#endif
        pTiles[aiID - 1] = apTile;
}

#endif
