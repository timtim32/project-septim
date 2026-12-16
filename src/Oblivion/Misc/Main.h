// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/Main.h).
#ifndef OBLIVION_MISC_MAIN_H
#define OBLIVION_MISC_MAIN_H

#ifndef VIBLIVION
#include <control.h>
#include <dinput.h>
#include <dsound.h>
#endif
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include <intrin.h>
#include "BSShared/XInputManager.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Misc/controls.h"
#ifndef VIBLIVION
#include <strmif.h>
#endif
#include "TESShared/ActorValue.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Package.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESQuest.h"
#include "TESShared/Havok/CameraCaster.h"
#include "Oblivion/Audio/TESGameSound.h"
#include "Oblivion/Audio/AudioManager.h"
#include "TESShared/IOManager.h"

class BSFogProperty;
class Controls;
class NiScreenElements;

// Type location src: OR PDB.
// CLASS Main. Name src: OR PDB
class Main
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
    friend struct GameFeelAccess;   // Oblivion/Misc/GameFeel.cpp: the frame counter and the world camera
#endif
    friend int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd);
    friend LRESULT CALLBACK WinProc(HWND ahWnd, UINT auiMsg, WPARAM awParam, LPARAM alParam);
#ifdef VIBLIVION_SDL
    friend struct PortMainEvents;   // WinProc's work for SDL window events
#endif
    friend void ResetGameCallback();
    friend class TESObjectCELL;
#ifdef XENON
    friend class XNotifyListener;
#endif
    friend class TESWaterSystem;
    friend class Actor;
    friend class Animation;
    friend class Atmosphere;
    friend class BSFadeNode;
    friend class CombatController;
    friend class DialogMenu;
    friend class ImpactMixer;
    friend class InterfaceManager;
    friend class MainMenu;
    friend class MobileObject;
    friend class PathHigh;
    friend class PauseMenu;
    friend class PlayerCharacter;
    friend class Precipitation;
    friend class RaceSexMenu;
    friend class Renderer;
    friend class SceneGraph;
    friend class Script;
    friend class Sky;
protected:
    static UInt32 iFrameCounter;
    // GLOBAL PC1.2.1 0x00B33397 XB1.2.1 ? PC1.2 0x00B33397 PC1.1 0x00AEAAD9 PC1.0 0x00AD51C9 XB1.0 ?. Name src: OR PDB
    static bool bMenuBGReady;
#ifdef XENON
    // The menu background was captured with the menus drawn into it (Swap then skips the menus).
    // GLOBAL PC1.2.1 - XB1.2.1 0x82AF1122 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
    static bool bMenuBGHasMenus;
#endif
    // GLOBAL PC1.2.1 0x00B33396 XB1.2.1 ? PC1.2 0x00B33396 PC1.1 0x00AEAAD8 PC1.0 0x00AD51C8 XB1.0 ?. Name src: OR PDB
    static bool bStaticMenuBG;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetSceneIsComplex(bool a) { bSceneIsComplex = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiNode* WeatherRootNode();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiNode* MagicProjectileNode();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiNode* LandLODNode();
    // GLOBAL PC1.2.1 0x00B333C0 XB1.2.1 ? PC1.2 0x00B333C0 PC1.1 0x00AEAAE0 PC1.0 0x00AD51D0 XB1.0 ?. Name src: OR PDB
    static SInt32 iNumberActorsDetection;
    // GLOBAL PC1.2.1 0x00B333BC XB1.2.1 ? PC1.2 0x00B333BC PC1.1 0x00AEAADC PC1.0 0x00AD51CC XB1.0 ?. Name src: OR PDB
    static SInt32 iNumberLOSPicks;
protected:
    // GLOBAL PC1.2.1 0x00B333CC XB1.2.1 0x82AF18F0 PC1.2 0x00B333CC PC1.1 0x00AEABEC PC1.0 0x00AD52DC XB1.0 ?. Name src: OR PDB
    static NiPointer<SceneGraph> spWorldRoot;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static class NiCamera* WorldRootCamera();
    static bool LostDeviceCallback(void* apData);
    static void ResetFrameCounter();
    static UInt32 QFrameCount();
    static TESObjectREFR* GetDebugTextRef();
    static NiNode* SkyRootNode();
    static NiNode* ObjectLODNode();
    static NiNode* WorldRootNode();
    void QuitGame();
    static void ClearDebugTextRef();
    static void SetWireframe(bool abWireframe);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00405440 XB1.2.1 ? PC1.2 0x00405400 PC1.1 0x00406940 PC1.0 0x00406A70 XB1.0 ?.
    static bool ResetDeviceCallback(bool abBeforeReset, void* apData);
#ifdef VIBLIVION
    // With HDR and bloom both on: bloom's glow parameters over the HDR ones.
    static void ApplyBloomOverHDR();
    // Applies the video settings between frames; abFromIni also pushes what the video menu normally hands over.
    static void ApplyVideoSettings(bool abFromIni);
    // Records, once, the state the running game was set up with (the video menu calls it before changing anything).
    static void SnapshotVideoSettings();
#ifdef __SWITCH__
    // A dock change: saves the ini, swaps the handheld and docked profiles and applies the new one.
    static void SwapSwitchProfile(bool abDocked);
#endif
private:
    static void ApplyImageSpaceParams();
    static void ReloadFileTextures();
    static void ReloadDistantLOD(bool abResize);
    static void ApplyGrassDensity();
public:
#endif
protected:
    // GLOBAL PC1.2.1 0x00B333EC XB1.2.1 ? PC1.2 0x00B333EC PC1.1 0x00AEAB04 PC1.0 0x00AD51F4 XB1.0 ?. Name src: OR PDB
    static NiPointer<NiScreenElements> spMenuBGGeometry;
    // GLOBAL PC1.2.1 0x00B333E8 XB1.2.1 ? PC1.2 0x00B333E8 PC1.1 0x00AEABF4 PC1.0 0x00AD52E4 XB1.0 ?. Name src: OR PDB
    static NiPointer<BSRenderedTexture> spMenuBGTexture;
    // GLOBAL PC1.2.1 0x00B333E4 XB1.2.1 ? PC1.2 0x00B333E4 PC1.1 0x00AEAB2C PC1.0 0x00AD521C XB1.0 ?. Name src: OR PDB
    static NiPointer<BSFogProperty> spFog;
    // GLOBAL PC1.2.1 0x00B333E0 XB1.2.1 ? PC1.2 0x00B333E0 PC1.1 0x00AEABB4 PC1.0 0x00AD52A4 XB1.0 ?. Name src: OR PDB
    static NiPointer<NiWireframeProperty> spWireframe;
    // GLOBAL PC1.2.1 0x00B333DC XB1.2.1 ? PC1.2 0x00B333DC PC1.1 0x00AEAAF8 PC1.0 0x00AD51E8 XB1.0 ?. Name src: OR PDB
    static NiPointer<NiNode> spWeatherRoot;
    // GLOBAL PC1.2.1 0x00B333D8 XB1.2.1 ? PC1.2 0x00B333D8 PC1.1 0x00AEABC0 PC1.0 0x00AD52B0 XB1.0 ?. Name src: OR PDB
    static NiPointer<NiNode> spSkyRoot;
    // GLOBAL PC1.2.1 0x00B333D4 XB1.2.1 ? PC1.2 0x00B333D4 PC1.1 0x00AEABB0 PC1.0 0x00AD52A0 XB1.0 ?. Name src: OR PDB
    static NiPointer<SceneGraph> sp3DMenuRoot;
    // GLOBAL PC1.2.1 0x00B333D0 XB1.2.1 ? PC1.2 0x00B333D0 PC1.1 0x00AEACE8 PC1.0 0x00AD53D4 XB1.0 ?. Name src: OR PDB
    static NiPointer<SceneGraph> spMenuRoot;
public:
    // GLOBAL PC1.2.1 0x00B333B4 XB1.2.1 ? PC1.2 0x00B333B4 PC1.1 0x00AEAAD4 PC1.0 0x00AD51C4 XB1.0 ?. Name src: OR PDB
    static TESObjectREFR* pDebugTextReference;
protected:
    // GLOBAL PC1.2.1 0x00B333B0 XB1.2.1 ? PC1.2 0x00B333B0 PC1.1 0x00AEAAD0 PC1.0 0x00AD51C0 XB1.0 ?. Name src: OR PDB
    static Sky* pSky;
    // GLOBAL PC1.2.1 0x00B333AC XB1.2.1 ? PC1.2 0x00B333AC PC1.1 0x00AEAACC PC1.0 0x00AD51BC XB1.0 ?. Name src: OR PDB
    static NiNode* pObjectLOD;
    // GLOBAL PC1.2.1 0x00B333A8 XB1.2.1 ? PC1.2 0x00B333A8 PC1.1 0x00AEAAC8 PC1.0 0x00AD51B8 XB1.0 ?. Name src: OR PDB
    static NiNode* pLandLOD;
    // GLOBAL PC1.2.1 0x00B333A4 XB1.2.1 ? PC1.2 0x00B333A4 PC1.1 0x00AEAAC4 PC1.0 0x00AD51B4 XB1.0 ?. Name src: OR PDB
    static NiNode* pMagicProjectile;
    // GLOBAL PC1.2.1 0x00B333B8 XB1.2.1 0x82AF1121 PC1.2 0x00B333B8 PC1.1 0x00AEAADA PC1.0 0x00AD51CA XB1.0 ?. Name src: OR PDB
    static bool bSceneIsComplex;
    // Marks the plugins listed in a text file as checked; returns whether any was found.
#ifdef XENON
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8211A4C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static bool LoadPluginsFromFile(FILE* apFile); // no this on Xbox (file in r3)
#else
    bool LoadPluginsFromFile(const char* apFolder, const char* apFileName);
#endif
public:
    static void FreeMenuRootNode();
    static void FreeMenuRootNode3D();
    static void CreateMenuRootNode();
    static void CreateMenuRootNode3D();
protected:
    bool bQuitGame;                 // 00. Name src: OR PDB
    bool bResetGame;           // 01. Name src: OR PDB
    bool bGameActive;               // 02. Name src: OR PDB
    bool bOnIdle;                   // 03. Name src: OR PDB
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetActive(bool abValue);
protected:
    bool bReloadContent;                    // 04. Name src: OR PDB
    bool bHasDeluxeEdition;         // 05. Name src: OR PDB
public:
    UInt8 pad06[0x08 - 0x06];       // 06. Name src: inferred
protected:
#ifdef XENON
    // Xbox 360: no window; WinMain stores the title launch data here.
    union { HWND__* hWnd; void* pLaunchData; }; // 08. Name src: OR PDB
#else
    HWND__* hWnd;                     // 08 main window. Name src: OR PDB
#endif
    HINSTANCE__* hInstance;                // 0C. Name src: OR PDB
public:
#ifdef XENON
    // Xbox 360 only: 8 more bytes before the thread id (its iThreadID reads are at 18, pAudioManager at 2C).
    UInt32 uiUnkXenon10[2];      // 10 (Xbox). Name src: inferred
#endif
protected:
    UInt32 iThreadID;            // 10. Name src: OR PDB
    void* hThreadHandle;              // 14. Name src: OR PDB
    UInt32 iMemoryPassesRun;                   // 18. Name src: OR PDB
public:
#ifdef XENON
    void* pReserveMemory;           // 1C 5 MB physical block the last out-of-memory pass frees. Name src: inferred
#elif OBLIVION_VERSION >= OBLIVION_1_1_425  // 1.0 Main has no dword here: pControls is at 1C
    UInt8 pad1C[0x20 - 0x1C];       // 1C. Name src: inferred
#endif
protected:
    Controls* pControls;      // 20. Name src: OR PDB
    AudioManager* pAudioManager;      // 24. Name src: OR PDB

public:
    // FUNCTION PC1.2.1 0x00404A00 XB1.2.1 0x82115B40 PC1.2 0x00404A10 PC1.1 0x00404BA0 PC1.0 0x00404B80 XB1.0 ?.
    Main(HWND__* ahWnd, HINSTANCE__* ahInstance);

    // Renders the world scene graph for the current frame.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0040C830 XB1.2.1 0x821184B8 PC1.2 0x0040C800 PC1.1 0x004077A0 PC1.0 0x004078D0 XB1.0 ?.
    void DrawWorld(BSRenderedTexture* apCaptureTarget);
    // Ends a frame: fader and loading state handling, then the world pass, then input driven captures.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0040D4D0 XB1.2.1 0x82118058 PC1.2 0x0040D4A0 PC1.1 0x004085D0 PC1.0 0x00408700 XB1.0 ?.
    void Swap();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetGame()
    {
        this->bResetGame = 0;
        bReloadContent = 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GameOver() { return this->bQuitGame || bResetGame; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HWND__* GetWindow() { return hWnd; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HINSTANCE__* GetInstance() { return hInstance; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetThread() { return iThreadID; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetThreadHandle();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Controls* GetControls() { return pControls; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    AudioManager* GetAudioManager() { return pAudioManager; }
    // Inlined; no PC body. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void FreeAudioManager();
    // Moves the menu cursor to a window position while the game window is active.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00405370 XB1.2.1 - PC1.2 0x00405330 PC1.1 0x00404D00 PC1.0 0x00404CE0 XB1.0 -.
    bool WmMouseMove(SInt32 aiX, SInt32 aiY);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00404C60 XB1.2.1 0x8211A598 PC1.2 0x00404C70 PC1.1 0x00404F20 PC1.0 0x00404F00 XB1.0 ?.
    void CleanUpMemory(bool abClearHeads);
    // Shuts the game down: closes the archives, frees the input, the scene roots and the generated settings.
    // FUNCTION PC1.2.1 0x0040C350 XB1.2.1 0x82115C28 PC1.2 0x0040C320 PC1.1 0x0040D070 PC1.0 0x0040D1A0 XB1.0 ?.
    ~Main();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004052F0 XB1.2.1 - PC1.2 0x004052B0 PC1.1 0x00404C90 PC1.0 0x00404C70 XB1.0 -.
    void InitRenderer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0040D160 XB1.2.1 0x82119970 PC1.2 0x0040D130 PC1.1 0x00408090 PC1.0 0x004081C0 XB1.0 ?.
    void RenderMenuBackground();
    // Creates the sky, TES, the player and the scripts and sound system at startup.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00406360 XB1.2.1 0x82116108 PC1.2 0x00406330 PC1.1 0x00405C40 PC1.0 0x00405D70 XB1.0 ?.
    void InitTES(NiNode* pScene);
    // Creates the world, menu and first-person scene graphs and the renderer.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00406950 XB1.2.1 0x821167D0 PC1.2 0x00406920 PC1.1 0x00406D10 PC1.0 0x00406E40 XB1.0 ?.
    void InitSceneGraph();
    // Runs one frame of the main loop.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0040D800 XB1.2.1 0x82117278 PC1.2 0x0040D7D0 PC1.1 0x0040D390 PC1.0 0x0040D4C0 XB1.0 ?.
    void OnIdle();
#ifdef XENON
    // Per-frame free memory check against the budget.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8211A6C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void UpdateMemoryBudget();
    // Draws the open menus over the menu background texture (while system UI is up).
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82119F70 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void RenderMenusIntoBackground();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00407AE0 XB1.2.1 ? PC1.2 0x00407AB0 PC1.1 0x004088F0 PC1.0 0x00408A20 XB1.0 ?.
    void DisplayDebugText();
    // Empty.
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    void DoNothing();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetOnIdle() { return bOnIdle; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetSceneIsComplex() { return bSceneIsComplex; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SceneGraph* GetWorldSceneGraph();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GameReset() { return bResetGame; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GameReload() { return bReloadContent; }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearMemoryPassesRun();
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x004073D0 XB1.2.1 0x82118DB0 PC1.2 0x004073A0 PC1.1 0x00406220 PC1.0 0x00406350 XB1.0 ?.
    static void __fastcall DrawWorld_UpdateOffscreenBuffers(void* pass);
#ifdef VIBLIVION
    // Render the sun shadow cascades and the point-light shadow atlas before the world (Main.cpp).
    static void RenderSunShadows(NiD3DRenderer* apRenderer, NiCamera* apCamera);
    static void RenderPointShadows(NiD3DRenderer* apRenderer, NiCamera* apCamera);
#endif
};

extern NiPointer<NiNode> spcameraPath;

extern const char* pAppClassName;
extern const char* pAppININame;
extern const char* pAppPluginSourceName;

class NiAVObject;
// Name src: inferred.
// FUNCTION PC1.2.1 0x00405090 XB1.2.1 0x821131E0 PC1.2 0x00405050 PC1.1 0x004048D0 PC1.0 0x004048B0 XB1.0 ?.
void DetachLoadedCellTrees(bool abNearOnly, float afNear, float afFar);
// Name src: inferred.
// FUNCTION PC1.2.1 0x00404F70 XB1.2.1 ? PC1.2 0x00404FA0 PC1.1 0x004047C0 PC1.0 0x00404610 XB1.0 ?.
float FloorValue(float value);
// Name src: inferred.
// FUNCTION PC1.2.1 0x004979E0 XB1.2.1 ? PC1.2 0x004978A0 PC1.1 0x004901D0 PC1.0 0x00490530 XB1.0 ?.
UInt32 FrameBufferFormatToD3D(UInt32 aeFormat);
// Name src: inferred.
// FUNCTION PC1.2.1 0x0040FD70 XB1.2.1 ? PC1.2 0x0040FD40 PC1.1 0x0040F0D0 PC1.0 0x0040F200 XB1.0 ?.
void* FormHeapAllocate(UInt32 size);
// Name src: inferred.
// FUNCTION PC1.2.1 0x00404DD0 XB1.2.1 ? PC1.2 0x00404DE0 PC1.1 0x004045A0 PC1.0 0x00404510 XB1.0 ?.
UInt32 IsParallelUpdateActive();
// Name src: inferred.
// FUNCTION PC1.2.1 0x00405D60 XB1.2.1 0x82113430 PC1.2 0x00405D30 PC1.1 0x004056D0 PC1.0 0x004056F0 XB1.0 ?.
UInt32 HandleOutOfMemory(void* apType, void* apSize, UInt32 auiPass, void* apReserved);
// Name src: inferred.
// FUNCTION PC1.2.1 0x00405150 XB1.2.1 ? PC1.2 0x00405110 PC1.1 0x00404980 PC1.0 0x00404960 XB1.0 ?.
void ShaderErrorWarning(const char* apMessage, NiAVObject* apObject);

// Whether shadows are on (SM3 and the shadow pass enabled).
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004053E0 PC1.0 F0x004053F0 XB1.0 ?.
bool GetShadowPassEnabled();

// Turns the shadow pass on or off.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00404750 PC1.0 0x004045F0 XB1.0 ?.
void SetShadowPassEnabled(bool abEnable);

// Lost-device notification of the renderer and frame hook; nothing to do. Folded with every return-true
// function.
// Name src: inferred.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool BSShader_vfunc_26_True(bool abArg);

extern void* g_pkCaptureTarget;

extern float g_fCaptureFrameTime;

#endif // OBLIVION_MISC_MAIN_H
