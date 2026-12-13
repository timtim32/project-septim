// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Renderer.h).
#ifndef RENDERER_H_GUARD
#define RENDERER_H_GUARD
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/Settings/Setting.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
struct HWND__;
struct HINSTANCE__;
struct HINSTANCE__;
class NiDX9SystemDesc;

// Renderer resume callback.

namespace ScreenShot { void TakeScreenShot(const char* apFilename); }

// Type location src: OR PDB.
// CLASS Renderer. Name src: OR PDB
class Renderer
{
    friend void SetAdapterMessage(const char* apText);
    friend int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd);
    friend LRESULT CALLBACK WinProc(HWND ahWnd, UINT auiMsg, WPARAM awParam, LPARAM alParam);
    friend NiPixelData* TakeSaveGameScreenShot(UInt32* apHeight, UInt32* apWidth);
    friend bool IsMultiSampleTypeSupported(SInt32 aiSamples);
    friend class MoviePlayer;
    friend void ScreenShot::TakeScreenShot(const char* apFilename);
    friend void SetRendererGamma(float afValue);
    friend void SetMultiSamples(SInt32 aiSamples);
    friend class BSShaderAccumulator;
    friend class BSTextureManager;
    friend class GridCellArray;
    friend class InterfaceManager;
    friend class Main;
    friend class MessageHandler;
    friend class Movie;
    friend class Script;
    friend class Sky;
    friend class SunDamageEffect;
    friend class TESObjectCELL;
    friend class VideoMenu;
public:
    // Stores the background color and hands it to the renderer when one exists.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00498060 XB1.2.1 0x821C69A0 PC1.2 0x00497F20 PC1.1 0x004906E0 PC1.0 0x00490A40 XB1.0 ?.
    static bool SetBackgroundColor(const NiColor& arColor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool QFullScreen() { return bFullScreen.uValue.b; }
    static UInt32 QPresentInterval() { return iPresentInterval.uValue.u; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool QUseShaders();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SInt32 GetNPatchSegments();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetGamma() { return fGamma.uValue.f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool QDoImageSpaceEffects() { return bImageSpaceEffects.Bool(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool QDoCanopyShadowPass() { return bDoCanopyShadowPass.uValue.b; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetHighDynamicRange() { return bHighDynamicRange.uValue.b; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetUseBlurShader() { return bUseBlurShader.uValue.b; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetSunlightDimmerHDR() { return fSunlightDimmerHDR.uValue.f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetTreeDimmer() { return fTreeDimmer.uValue.f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetGrassDimmer() { return fGrassDimmer.uValue.f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SInt32 GetShadowFilter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt32 GetPixelShaderVersion();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt32 GetVertexShaderVersion();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static const NiDX9SystemDesc* GetSystemDesc() { return pSystemDesc; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiColor& GetBackgroundColor() { return BackgroundColor; }
    // GLOBAL PC1.2.1 0x00B34FA7 XB1.2.1 ? PC1.2 0x00B34FA7 PC1.1 0x00AF0328 PC1.0 0x00AD9288 XB1.0 ?. Name src: OR PDB
    static bool bDoResize;
protected:
    // GLOBAL PC1.2.1 0x00B34FA6 XB1.2.1 ? PC1.2 0x00B34FA6 PC1.1 0x00AF021C PC1.0 0x00AD917C XB1.0 ?. Name src: OR PDB
    static bool bNPatch;
public:
    // GLOBAL PC1.2.1 0x00B350D6 XB1.2.1 ? PC1.2 0x00B350D6 PC1.1 0x00AF0336 PC1.0 0x00AD9296 XB1.0 ?. Name src: OR PDB
    static bool bFloatBlend;
protected:
public:
    // GLOBAL PC1.2.1 0x00B34FA5 XB1.2.1 ? PC1.2 0x00B34FA5 PC1.1 0x00AF01FD PC1.0 0x00AD915D XB1.0 ?. Name src: OR PDB
    static bool bGammaSupport;
    // GLOBAL PC1.2.1 0x00B34FA4 XB1.2.1 ? PC1.2 0x00B34FA4 PC1.1 0x00AF01FC PC1.0 0x00AD915C XB1.0 ?. Name src: OR PDB
    static bool bGammaDirty;
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00497C30 XB1.2.1 0x821C6A48 PC1.2 0x00497AF0 PC1.1 0x00490770 PC1.0 0x00490AD0 XB1.0 ?.
    static void UpdateGamma();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetGamma(float afGamma)
    {
        if (fCurGamma != afGamma && afGamma > 0.0f)
        {
            fCurGamma = afGamma;
            bGammaDirty = true;
        }
    }
protected:
    // GLOBAL PC1.2.1 0x00B34FC8 XB1.2.1 ? PC1.2 0x00B34FC8 PC1.1 0x00AF0220 PC1.0 0x00AD9180 XB1.0 ?. Name src: OR PDB
    static char pErrorStringA[260];
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static const char* QReason() { return pErrorStringA; }
protected:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x004980D0 XB1.2.1 0x821C6628 PC1.2 0x00497F90 PC1.1 0x004908E0 PC1.0 0x00490C40 XB1.0 ?.
    static bool ValidateSettings(bool abCheckDims);
    // Name src: EXE. PC inlines it into both callers.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821C6920 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static const NiDX9AdapterDesc* GetAdapterDesc(UInt32 auiAdapter);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821C68C0 PC1.2 - PC1.1 0x00490340 PC1.0 0x004906A0 XB1.0 ?.
    static bool IsModeUsable(const NiDX9AdapterDesc::ModeDesc* apMode, bool abCheckDims);
    // GLOBAL PC1.2.1 0x00B34FC4 XB1.2.1 ? PC1.2 0x00B34FC4 PC1.1 0x00AF0324 PC1.0 0x00AD9284 XB1.0 ?. Name src: OR PDB
    static const NiDX9SystemDesc* pSystemDesc;
    // GLOBAL PC1.2.1 0x00B34FC0 XB1.2.1 ? PC1.2 0x00B34FC0 PC1.1 0x00AF0218 PC1.0 0x00AD9178 XB1.0 ?. Name src: OR PDB
    static NiDX9Renderer::FramebufferMode eMode;
    // GLOBAL PC1.2.1 0x00B34FB4 XB1.2.1 ? PC1.2 0x00B34FB4 PC1.1 0x00AF020C PC1.0 0x00AD916C XB1.0 ?. Name src: OR PDB
    static UInt32 iRefreshRate;
    // GLOBAL PC1.2.1 0x00B34FBC XB1.2.1 ? PC1.2 0x00B34FBC PC1.1 0x00AF0214 PC1.0 0x00AD9174 XB1.0 ?. Name src: OR PDB
    static NiDX9Renderer::SwapEffect eSwapEffect;
    // GLOBAL PC1.2.1 0x00B34FA0 XB1.2.1 ? PC1.2 0x00B34FA0 PC1.1 0x00AF01F8 PC1.0 0x00AD9158 XB1.0 ?. Name src: OR PDB
    static NiDX9Renderer::PresentationInterval ePresentationInterval;
    // GLOBAL PC1.2.1 0x00B34FB8 XB1.2.1 ? PC1.2 0x00B34FB8 PC1.1 0x00AF0210 PC1.0 0x00AD9170 XB1.0 ?. Name src: OR PDB
    static NiDX9Renderer::DeviceDesc eType;
    // GLOBAL PC1.2.1 0x00B34FB0 XB1.2.1 ? PC1.2 0x00B34FB0 PC1.1 0x00AF0208 PC1.0 0x00AD9168 XB1.0 ?. Name src: OR PDB
    static HINSTANCE__* hInstance;
    // GLOBAL PC1.2.1 0x00B34FAC XB1.2.1 ? PC1.2 0x00B34FAC PC1.1 0x00AF04C0 PC1.0 0x00AD9414 XB1.0 ?. Name src: OR PDB
    static HWND__* hParentWnd;
    // GLOBAL PC1.2.1 0x00B34FA8 XB1.2.1 ? PC1.2 0x00B34FA8 PC1.1 0x00AF0200 PC1.0 0x00AD9160 XB1.0 ?. Name src: OR PDB
    static HWND__* hRendererWnd;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00497E70 XB1.2.1 - PC1.2 0x00497D30 PC1.1 0x004904D0 PC1.0 0x00490830 XB1.0 -.
    static void DoResize();
#ifdef VIBLIVION
    // Applies size, window mode, multisampling and vsync live; main thread, between frames.
    static bool ApplyDisplaySettings(bool abWindow = true);
    // Each frame: resets a window-following back buffer to the drawable once it holds still 200 ms.
    static void FollowDrawableSize();
    // Harness: the Window Mode row's Return, and the display state for Harness.log.
    static void HarnessWindowMode(bool abFullscreen);
    static void HarnessDescribeDisplay(char* apBuffer, UInt32 auiSize);
    static bool bApplyDisplay;   // ApplyDisplaySettings after this frame's Swap
    // The framebuffer mode the multisample setting asks for.
    static NiDX9Renderer::FramebufferMode QSettingsFramebufferMode();
    // Renderer::Init: replaces an iSize the device cannot take with the desktop size.
    static void ValidateStartupSize();
#endif
protected:
    // GLOBAL PC1.2.1 0x00B06C50 XB1.2.1 ? PC1.2 0x00B06C50 PC1.1 0x00AC8708 PC1.0 0x00AB3108 XB1.0 ?. Name src: OR PDB
    static SInt32 iScreenHeight;
    // GLOBAL PC1.2.1 0x00B350D7 XB1.2.1 ? PC1.2 0x00B350D7 PC1.1 0x00AF0337 PC1.0 0x00AD9297 XB1.0 ?. Name src: OR PDB
    static bool bWidescreen;
public:
    // GLOBAL PC1.2.1 0x00B350D5 XB1.2.1 ? PC1.2 0x00B350D5 PC1.1 0x00AF0335 PC1.0 0x00AD9295 XB1.0 ?. Name src: OR PDB
    static bool bSuspendedRestore;
    // Defined in Renderer.cpp. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    static bool QCurrentThreadOwnsRenderer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool QCanResume() { return !bSuspendedRestore || QCurrentThreadOwnsRenderer(); }
    // GLOBAL PC1.2.1 0x00B350CC XB1.2.1 ? PC1.2 0x00B350CC PC1.1 0x00AF032C PC1.0 0x00AD928C XB1.0 ?. Name src: OR PDB
    static SInt32 iTargetWidth;
    // GLOBAL PC1.2.1 0x00B350D0 XB1.2.1 ? PC1.2 0x00B350D0 PC1.1 0x00AF0330 PC1.0 0x00AD9290 XB1.0 ?. Name src: OR PDB
    static SInt32 iTargetHeight;
protected:
    // GLOBAL PC1.2.1 0x00B350D8 XB1.2.1 0x82AF1E00 PC1.2 0x00B350D8 PC1.1 0x00AF049C PC1.0 0x00AD951C XB1.0 ?. Name src: OR PDB
    static NiPointer<NiDX9Renderer> spRenderer;
    // GLOBAL PC1.2.1 0x00B06C4C XB1.2.1 ? PC1.2 0x00B06C4C PC1.1 0x00AC8704 PC1.0 0x00AB3104 XB1.0 ?. Name src: OR PDB
    static SInt32 iScreenWidth;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SInt32 GetScreenWidth() { return iScreenWidth; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SInt32 GetScreenHeight() { return iScreenHeight; }
protected:
    // GLOBAL PC1.2.1 0x00B06C48 XB1.2.1 ? PC1.2 0x00B06C48 PC1.1 0x00AC8700 PC1.0 0x00AB3100 XB1.0 ?. Name src: OR PDB
    static UInt32 iVertexShaderVersion;
    // GLOBAL PC1.2.1 0x00B06C44 XB1.2.1 ? PC1.2 0x00B06C44 PC1.1 0x0000001C PC1.0 0x0000001C XB1.0 ?. Name src: OR PDB
    static UInt32 iPixelShaderVersion;
    // GLOBAL PC1.2.1 0x00B06C40 XB1.2.1 ? PC1.2 0x00B06C40 PC1.1 0x00AC86F8 PC1.0 0x00AB30F8 XB1.0 ?. Name src: OR PDB
    static UInt32 iBackBufferCount;
    // GLOBAL PC1.2.1 0x00B06C38 XB1.2.1 ? PC1.2 0x00B06C38 PC1.1 0x00AC86F0 PC1.0 0x00AB30F0 XB1.0 ?. Name src: OR PDB
    static NiDX9Renderer::DepthStencilFormat eStencilFormat;
    // GLOBAL PC1.2.1 0x00B06C34 XB1.2.1 ? PC1.2 0x00B06C34 PC1.1 0x00AC86EC PC1.0 0x00AB30EC XB1.0 ?. Name src: OR PDB
    static NiDX9Renderer::FrameBufferFormat eFrameBufferFormat;
    // GLOBAL PC1.2.1 0x00B06C30 XB1.2.1 ? PC1.2 0x00B06C30 PC1.1 0x00AC86E8 PC1.0 0x00AB30E8 XB1.0 ?. Name src: OR PDB
    static UInt32 iFlags;
    // GLOBAL PC1.2.1 0x00B06C2C XB1.2.1 ? PC1.2 0x00B06C2C PC1.1 0x00AC86E4 PC1.0 0x00AB30E4 XB1.0 ?. Name src: OR PDB
    static float fCurGamma;
    // GLOBAL PC1.2.1 0x00B06EF4 XB1.2.1 ? PC1.2 0x00B06EF4 PC1.1 0x00AF03A4 PC1.0 0x00AD92FC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fEyeEnvMapLODEnd;
    // GLOBAL PC1.2.1 0x00B06EEC XB1.2.1 ? PC1.2 0x00B06EEC PC1.1 0x00AF0338 PC1.0 0x00AD9298 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fEyeEnvMapLODStartFade;
    // GLOBAL PC1.2.1 0x00B06EE4 XB1.2.1 ? PC1.2 0x00B06EE4 PC1.1 0x00AF0598 PC1.0 0x00AD94EC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fEnvMapLODEnd;
    // GLOBAL PC1.2.1 0x00B06EDC XB1.2.1 ? PC1.2 0x00B06EDC PC1.1 0x00AF0468 PC1.0 0x00AD93C0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fEnvMapLODStartFade;
    // GLOBAL PC1.2.1 0x00B06ED4 XB1.2.1 ? PC1.2 0x00B06ED4 PC1.1 0x00AF06CC PC1.0 0x00AD961C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fSpecularLODEnd;
    // GLOBAL PC1.2.1 0x00B06ECC XB1.2.1 ? PC1.2 0x00B06ECC PC1.1 0x00AF0380 PC1.0 0x00AD92D8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fSpecularLODStartFade;
    // GLOBAL PC1.2.1 0x00B06EC4 XB1.2.1 ? PC1.2 0x00B06EC4 PC1.1 0x00AF0390 PC1.0 0x00AD92E8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fShadowLODEnd;
    // GLOBAL PC1.2.1 0x00B06EBC XB1.2.1 ? PC1.2 0x00B06EBC PC1.1 0x00AF0480 PC1.0 0x00AD93D8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fShadowLODStartFade;
    // GLOBAL PC1.2.1 0x00B06EB4 XB1.2.1 ? PC1.2 0x00B06EB4 PC1.1 0x00AF0488 PC1.0 0x00AD93E0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fLightLODEnd;
    // GLOBAL PC1.2.1 0x00B06EAC XB1.2.1 ? PC1.2 0x00B06EAC PC1.1 0x00AF0558 PC1.0 0x00AD94AC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fLightLODStartFade;
    // GLOBAL PC1.2.1 0x00B06D9C XB1.2.1 ? PC1.2 0x00B06D9C PC1.1 0x00AF04C8 PC1.0 0x00AD941C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniGetHitShader_BlurAmount;
    // GLOBAL PC1.2.1 0x00B06D94 XB1.2.1 ? PC1.2 0x00B06D94 PC1.1 0x00AF03F4 PC1.0 0x00AD934C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniGetHitShader_BlockedTexOffset;
    // GLOBAL PC1.2.1 0x00B06D8C XB1.2.1 ? PC1.2 0x00B06D8C PC1.1 0x00AF06B4 PC1.0 0x00AD9604 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniGetHitShader_HitTexOffset;
    // GLOBAL PC1.2.1 0x00B06E74 XB1.2.1 ? PC1.2 0x00B06E74 PC1.1 0x00AF05A0 PC1.0 0x00AD94F4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniBlurRadiusHDRInterior;
    // GLOBAL PC1.2.1 0x00B06E6C XB1.2.1 ? PC1.2 0x00B06E6C PC1.1 0x00AF04E8 PC1.0 0x00AD943C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iIniBlurPassesHDRInterior;
    // GLOBAL PC1.2.1 0x00B06E2C XB1.2.1 ? PC1.2 0x00B06E2C PC1.1 0x00AF0678 PC1.0 0x00AD95C8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniSIEmmisiveMultHDR;
    // GLOBAL PC1.2.1 0x00B06E24 XB1.2.1 ? PC1.2 0x00B06E24 PC1.1 0x00AF03E8 PC1.0 0x00AD9340 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniSISpecularMultHDR;
    // GLOBAL PC1.2.1 0x00B06E1C XB1.2.1 ? PC1.2 0x00B06E1C PC1.1 0x00AF05E8 PC1.0 0x00AD9538 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniSkyBrightnessHDR;
    // GLOBAL PC1.2.1 0x00B06E14 XB1.2.1 ? PC1.2 0x00B06E14 PC1.1 0x00AF06C4 PC1.0 0x00AD9614 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniSunBrightnessHDR;
    // GLOBAL PC1.2.1 0x00B06DFC XB1.2.1 ? PC1.2 0x00B06DFC PC1.1 0x00AF06A4 PC1.0 0x00AD95F4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniBlurRadiusHDR;
    // GLOBAL PC1.2.1 0x00B06DF4 XB1.2.1 ? PC1.2 0x00B06DF4 PC1.1 0x00AF0548 PC1.0 0x00AD949C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iIniBlurPassesHDR;
    // GLOBAL PC1.2.1 0x00B06DEC XB1.2.1 ? PC1.2 0x00B06DEC PC1.1 0x00AF0504 PC1.0 0x00AD9458 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iIniBlendTypeHDR;
    // GLOBAL PC1.2.1 0x00B06DE4 XB1.2.1 ? PC1.2 0x00B06DE4 PC1.1 0x00AF0590 PC1.0 0x00AD94E4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bHighDynamicRange;
    // GLOBAL PC1.2.1 0x00B06D84 XB1.2.1 ? PC1.2 0x00B06D84 PC1.1 0x00AF0694 PC1.0 0x00AD95E4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniSIEmmisiveMult;
    // GLOBAL PC1.2.1 0x00B06D7C XB1.2.1 ? PC1.2 0x00B06D7C PC1.1 0x00AF0404 PC1.0 0x00AD935C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniSISpecularMult;
    // GLOBAL PC1.2.1 0x00B06D74 XB1.2.1 ? PC1.2 0x00B06D74 PC1.1 0x00AF05A8 PC1.0 0x00AD94FC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniSkyBrightness;
    // GLOBAL PC1.2.1 0x00B06D6C XB1.2.1 ? PC1.2 0x00B06D6C PC1.1 0x00AF0490 PC1.0 0x00AD93E8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniSunBrightness;
    // GLOBAL PC1.2.1 0x00B06D54 XB1.2.1 ? PC1.2 0x00B06D54 PC1.1 0x00AF04D8 PC1.0 0x00AD942C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iIniBlurTexSize;
    // GLOBAL PC1.2.1 0x00B06D64 XB1.2.1 ? PC1.2 0x00B06D64 PC1.1 0x00AF03D8 PC1.0 0x00AD9330 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniAlphaAddExterior;
    // GLOBAL PC1.2.1 0x00B06D5C XB1.2.1 ? PC1.2 0x00B06D5C PC1.1 0x00AF05D0 PC1.0 0x00AD9520 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniAlphaAddInterior;
    // GLOBAL PC1.2.1 0x00B06D4C XB1.2.1 ? PC1.2 0x00B06D4C PC1.1 0x00AF0610 PC1.0 0x00AD9560 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fIniBlurRadius;
    // GLOBAL PC1.2.1 0x00B06D44 XB1.2.1 ? PC1.2 0x00B06D44 PC1.1 0x00AF04A0 PC1.0 0x00AD93F4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iIniBlurPasses;
    // GLOBAL PC1.2.1 0x00B06D3C XB1.2.1 ? PC1.2 0x00B06D3C PC1.1 0x00AF0470 PC1.0 0x00AD93C8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iIniBlendType;
    // GLOBAL PC1.2.1 0x00B06D1C XB1.2.1 ? PC1.2 0x00B06D1C PC1.1 0x00AF040C PC1.0 0x00AD9364 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseLocalMapShader;
    // GLOBAL PC1.2.1 0x00B06DC4 XB1.2.1 ? PC1.2 0x00B06DC4 PC1.1 0x00AF0540 PC1.0 0x00AD9494 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bStaticMenuBG;
    // GLOBAL PC1.2.1 0x00B06DA4 XB1.2.1 ? PC1.2 0x00B06DA4 PC1.1 0x00AF06BC PC1.0 0x00AD960C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bIniAllow20HairShader;
    // GLOBAL PC1.2.1 0x00B06D0C XB1.2.1 ? PC1.2 0x00B06D0C PC1.1 0x00AF0570 PC1.0 0x00AD94C4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iMultiSamples;
    // GLOBAL PC1.2.1 0x00B06CC4 XB1.2.1 ? PC1.2 0x00B06CC4 PC1.1 0x00AF0368 PC1.0 0x00AD92C0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bImageSpaceEffects;
    // GLOBAL PC1.2.1 0x00B06CA4 XB1.2.1 ? PC1.2 0x00B06CA4 PC1.1 0x00AF03FC PC1.0 0x00AD9354 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseShaders;
    // GLOBAL PC1.2.1 0x00B06C9C XB1.2.1 ? PC1.2 0x00B06C9C PC1.1 0x00AF0450 PC1.0 0x00AD93A8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iNPatchNormalOrder;
    // GLOBAL PC1.2.1 0x00B06C94 XB1.2.1 ? PC1.2 0x00B06C94 PC1.1 0x00AF050C PC1.0 0x00AD9460 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iNPatchPositionOrder;
    // GLOBAL PC1.2.1 0x00B06C8C XB1.2.1 ? PC1.2 0x00B06C8C PC1.1 0x00AF0520 PC1.0 0x00AD9474 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iNPatchSegments;
    // GLOBAL PC1.2.1 0x00B06C84 XB1.2.1 ? PC1.2 0x00B06C84 PC1.1 0x00AF0640 PC1.0 0x00AD9590 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iLocationY;
    // GLOBAL PC1.2.1 0x00B06C7C XB1.2.1 ? PC1.2 0x00B06C7C PC1.1 0x00AF04C0 PC1.0 0x00AD9414 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iLocationX;
    // GLOBAL PC1.2.1 0x00B06C74 XB1.2.1 ? PC1.2 0x00B06C74 PC1.1 0x00AF04D0 PC1.0 0x00AD9424 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bFullScreen;
    // GLOBAL PC1.2.1 0x00B06C64 XB1.2.1 ? PC1.2 0x00B06C64 PC1.1 0x00AF04B0 PC1.0 0x00AD9404 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iINIScreenHeight;
    // GLOBAL PC1.2.1 0x00B06C5C XB1.2.1 ? PC1.2 0x00B06C5C PC1.1 0x00AF04B8 PC1.0 0x00AD940C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iINIScreenWidth;
    // GLOBAL PC1.2.1 0x00B06F54 XB1.2.1 ? PC1.2 0x00B06F54 PC1.1 0x00AF06DC PC1.0 0x00AD962C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iLastHDRSetting;
    // GLOBAL PC1.2.1 0x00B06EA4 XB1.2.1 ? PC1.2 0x00B06EA4 PC1.1 0x00AF0424 PC1.0 0x00AD937C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fTargetLUMInterior;
    // GLOBAL PC1.2.1 0x00B06E9C XB1.2.1 ? PC1.2 0x00B06E9C PC1.1 0x00AF0370 PC1.0 0x00AD92C8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fUpperLUMClampInterior;
    // GLOBAL PC1.2.1 0x00B06E94 XB1.2.1 ? PC1.2 0x00B06E94 PC1.1 0x00AF0654 PC1.0 0x00AD95A4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fEmissiveHDRMultInterior;
    // GLOBAL PC1.2.1 0x00B06E8C XB1.2.1 ? PC1.2 0x00B06E8C PC1.1 0x00AF0478 PC1.0 0x00AD93D0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fEyeAdaptSpeedInterior;
    // GLOBAL PC1.2.1 0x00B06E84 XB1.2.1 ? PC1.2 0x00B06E84 PC1.1 0x00AF0568 PC1.0 0x00AD94BC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fBrightScaleInterior;
    // GLOBAL PC1.2.1 0x00B06E7C XB1.2.1 ? PC1.2 0x00B06E7C PC1.1 0x00AF0668 PC1.0 0x00AD95B4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fBrightClampInterior;
    // GLOBAL PC1.2.1 0x00B06E34 XB1.2.1 ? PC1.2 0x00B06E34 PC1.1 0x00AF0538 PC1.0 0x00AD948C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fSunlightDimmerHDR;
    // GLOBAL PC1.2.1 0x00B06F4C XB1.2.1 ? PC1.2 0x00B06F4C PC1.1 0x00AF05F0 PC1.0 0x00AD9540 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> uVideoDeviceIdentifierPart4;
    // GLOBAL PC1.2.1 0x00B06F44 XB1.2.1 ? PC1.2 0x00B06F44 PC1.1 0x00AF0438 PC1.0 0x00AD9390 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> uVideoDeviceIdentifierPart3;
    // GLOBAL PC1.2.1 0x00B06F3C XB1.2.1 ? PC1.2 0x00B06F3C PC1.1 0x00AF0628 PC1.0 0x00AD9578 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> uVideoDeviceIdentifierPart2;
    // GLOBAL PC1.2.1 0x00B06F34 XB1.2.1 ? PC1.2 0x00B06F34 PC1.1 0x00AF041C PC1.0 0x00AD9374 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> uVideoDeviceIdentifierPart1;
public:
    // GLOBAL PC1.2.1 0x00B06D24 XB1.2.1 ? PC1.2 0x00B06D24 PC1.1 0x00AF05F8 PC1.0 0x00AD9548 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iTexMipMapSkip;
    // GLOBAL PC1.2.1 0x00B06D2C XB1.2.1 ? PC1.2 0x00B06D2C PC1.1 0x00AF05C0 PC1.0 0x00AD9514 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iTexMipMapMinimum;
    // GLOBAL PC1.2.1 0x00B06F1C XB1.2.1 ? PC1.2 0x00B06F1C PC1.1 0x00AF069C PC1.0 0x00AD95EC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iShadowMapResolution;
protected:
    // GLOBAL PC1.2.1 0x00B06F2C XB1.2.1 ? PC1.2 0x00B06F2C PC1.1 0x00AF0608 PC1.0 0x00AD9558 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iShadowFilter;
    // GLOBAL PC1.2.1 0x00B06F6C XB1.2.1 ? PC1.2 0x00B06F6C PC1.1 0x00AF0350 PC1.0 0x00AD92A8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iPresentInterval;
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    // GLOBAL PC1.2.1 0x00B06F8C XB1.2.1 ? PC1.2 0x00B06F8C PC1.1 0x00AF05C8 PC1.0 - XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iMaxLandscapeTextures;
#endif
    // GLOBAL PC1.2.1 0x00B06C54 XB1.2.1 ? PC1.2 0x00B06C54 PC1.1 0x00AF0550 PC1.0 0x00AD94A4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iAdapter;
public:
    // GLOBAL PC1.2.1 0x00B06F04 XB1.2.1 ? PC1.2 0x00B06F04 PC1.1 0x00AF0340 PC1.0 0x00AD92A0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iActorShadowCountInt;
    // GLOBAL PC1.2.1 0x00B06EFC XB1.2.1 ? PC1.2 0x00B06EFC PC1.1 0x00AF05E0 PC1.0 0x00AD9530 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iActorShadowCountExt;
protected:
    // GLOBAL PC1.2.1 0x00B06E5C XB1.2.1 ? PC1.2 0x00B06E5C PC1.1 0x00AF0618 PC1.0 0x00AD9568 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fUpperLUMClamp;
    // GLOBAL PC1.2.1 0x00B06E4C XB1.2.1 ? PC1.2 0x00B06E4C PC1.1 0x00AF05B0 PC1.0 0x00AD9504 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fTreeDimmer;
    // GLOBAL PC1.2.1 0x00B06E64 XB1.2.1 ? PC1.2 0x00B06E64 PC1.1 0x00AF03D0 PC1.0 0x00AD9328 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fTargetLUM;
    // GLOBAL PC1.2.1 0x00B06DDC XB1.2.1 ? PC1.2 0x00B06DDC PC1.1 0x00AF0358 PC1.0 0x00AD92B0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fSunlightDimmer;
    // GLOBAL PC1.2.1 0x00B06F7C XB1.2.1 ? PC1.2 0x00B06F7C PC1.1 0x00AF0460 PC1.0 0x00AD93B8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fShadowFadeTime;
    // GLOBAL PC1.2.1 0x00B06E54 XB1.2.1 ? PC1.2 0x00B06E54 PC1.1 0x00AF0578 PC1.0 0x00AD94CC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fGrassDimmer;
    // GLOBAL PC1.2.1 0x00B06F64 XB1.2.1 ? PC1.2 0x00B06F64 PC1.1 0x00AF03AC PC1.0 0x00AD9304 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fGamma;
    // GLOBAL PC1.2.1 0x00B06E3C XB1.2.1 ? PC1.2 0x00B06E3C PC1.1 0x00AF0560 PC1.0 0x00AD94B4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fEyeAdaptSpeed;
    // GLOBAL PC1.2.1 0x00B06E44 XB1.2.1 ? PC1.2 0x00B06E44 PC1.1 0x00AF06AC PC1.0 0x00AD95FC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fEmissiveHDRMult;
    // GLOBAL PC1.2.1 0x00B06E0C XB1.2.1 ? PC1.2 0x00B06E0C PC1.1 0x00AF0648 PC1.0 0x00AD9598 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fBrightScale;
    // GLOBAL PC1.2.1 0x00B06E04 XB1.2.1 ? PC1.2 0x00B06E04 PC1.1 0x00AF0458 PC1.0 0x00AD93B0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fBrightClamp;
    // GLOBAL PC1.2.1 0x00B06CAC XB1.2.1 ? PC1.2 0x00B06CAC PC1.1 0x00AF05B8 PC1.0 0x00AD950C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseRefractionShader;
    // GLOBAL PC1.2.1 0x00B06D34 XB1.2.1 ? PC1.2 0x00B06D34 PC1.1 0x00AF0684 PC1.0 0x00AD95D4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseBlurShader;
public:
    // GLOBAL PC1.2.1 0x00B06F14 XB1.2.1 ? PC1.2 0x00B06F14 PC1.1 0x00AF0360 PC1.0 0x00AD92B8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bShadowsOnGrass;
protected:
    // GLOBAL PC1.2.1 0x00B06DCC XB1.2.1 ? PC1.2 0x00B06DCC PC1.1 0x00AF065C PC1.0 0x00AD95AC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bReportBadTangentSpace;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // GLOBAL PC1.2.1 0x00B06F9C XB1.2.1 ? PC1.2 0x00B06F9C PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bLandscapeBlend;
#endif
    // GLOBAL PC1.2.1 0x00B06C6C XB1.2.1 ? PC1.2 0x00B06C6C PC1.1 0x00AF0440 PC1.0 0x00AD9398 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bIgnoreResolutionCheck;
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    // GLOBAL PC1.2.1 0x00B06F94 XB1.2.1 ? PC1.2 0x00B06F94 PC1.1 0x00AF0348 PC1.0 - XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bFullBrightLighting;
#endif
    // GLOBAL PC1.2.1 0x00B06DBC XB1.2.1 ? PC1.2 0x00B06DBC PC1.1 0x00AF05D8 PC1.0 0x00AD9528 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bForcePow2Textures;
    // GLOBAL PC1.2.1 0x00B06CFC XB1.2.1 ? PC1.2 0x00B06CFC PC1.1 0x00AF04F8 PC1.0 0x00AD944C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bForceMultiPass;
    // GLOBAL PC1.2.1 0x00B06DB4 XB1.2.1 ? PC1.2 0x00B06DB4 PC1.1 0x00AF0414 PC1.0 0x00AD936C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bForce1XShaders;
    // GLOBAL PC1.2.1 0x00B06DD4 XB1.2.1 ? PC1.2 0x00B06DD4 PC1.1 0x00AF0620 PC1.0 0x00AD9570 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bEquippedTorchesCastShadows;
public:
    // GLOBAL PC1.2.1 0x00B06F84 XB1.2.1 ? PC1.2 0x00B06F84 PC1.1 0x00AF0430 PC1.0 0x00AD9388 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bDynamicWindowReflections;
protected:
    // GLOBAL PC1.2.1 0x00B06CB4 XB1.2.1 ? PC1.2 0x00B06CB4 PC1.1 0x00AF068C PC1.0 0x00AD95DC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bDrawShadows;
    // GLOBAL PC1.2.1 0x00B06CE4 XB1.2.1 ? PC1.2 0x00B06CE4 PC1.1 0x00AF0670 PC1.0 0x00AD95C0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bDoTexturePass;
    // GLOBAL PC1.2.1 0x00B06D04 XB1.2.1 ? PC1.2 0x00B06D04 PC1.1 0x00AF03C0 PC1.0 0x00AD9318 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bDoTallGrassEffect;
    // GLOBAL PC1.2.1 0x00B06CF4 XB1.2.1 ? PC1.2 0x00B06CF4 PC1.1 0x00AF0448 PC1.0 0x00AD93A0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bDoStaticAndArchShadows;
    // GLOBAL PC1.2.1 0x00B06CDC XB1.2.1 ? PC1.2 0x00B06CDC PC1.1 0x00AF0514 PC1.0 0x00AD9468 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bDoSpecularPass;
    // GLOBAL PC1.2.1 0x00B06CD4 XB1.2.1 ? PC1.2 0x00B06CD4 PC1.1 0x00AF0388 PC1.0 0x00AD92E0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bDoDiffusePass;
    // GLOBAL PC1.2.1 0x00B06CBC XB1.2.1 ? PC1.2 0x00B06CBC PC1.1 0x00AF04A8 PC1.0 0x00AD93FC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bDoCanopyShadowPass;
    // GLOBAL PC1.2.1 0x00B06CCC XB1.2.1 ? PC1.2 0x00B06CCC PC1.1 0x00AF0630 PC1.0 0x00AD9580 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bDoAmbientPass;
    // GLOBAL PC1.2.1 0x00B06CEC XB1.2.1 ? PC1.2 0x00B06CEC PC1.1 0x00AF04F0 PC1.0 0x00AD9444 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bDoActorShadows;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool QDoActorShadows() { return bDoActorShadows.uValue.b; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool QDoStaticAndArchShadows() { return bDoStaticAndArchShadows.uValue.b; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetDoCanopyShadowPass(bool abDo) { bDoCanopyShadowPass.uValue.b = abDo; }
    // GLOBAL PC1.2.1 0x00B06F5C XB1.2.1 ? PC1.2 0x00B06F5C PC1.1 0x00AF0600 PC1.0 0x00AD9550 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bDecalsOnSkinnedGeometry;
protected:
    // GLOBAL PC1.2.1 0x00B06F74 XB1.2.1 ? PC1.2 0x00B06F74 PC1.1 0x00AF0588 PC1.0 0x00AD94DC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bCreateShaderPackage;
    // GLOBAL PC1.2.1 0x00B06D14 XB1.2.1 ? PC1.2 0x00B06D14 PC1.1 0x00AF04E0 PC1.0 0x00AD9434 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bAllowScreenShot;
public:
    // GLOBAL PC1.2.1 0x00B06F24 XB1.2.1 ? PC1.2 0x00B06F24 PC1.1 0x00AF0378 PC1.0 0x00AD92D0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bAllowPartialPrecision;
protected:
    // GLOBAL PC1.2.1 0x00B06DAC XB1.2.1 ? PC1.2 0x00B06DAC PC1.1 0x00AF0528 PC1.0 0x00AD947C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bAllow30Shaders;
public:
    // GLOBAL PC1.2.1 0x00B06F0C XB1.2.1 ? PC1.2 0x00B06F0C PC1.1 0x00AF0580 PC1.0 0x00AD94D4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bActorSelfShadowing;
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum SUSPEND_FLAG_ENUM
    {
        OWNER_SUSPEND = 0,
        OWNER_RESUME = 1,
        USER_SUSPEND = 2,
        USER_RESUME = 3,
    };
    // Creates the renderer window and device. Name src: OR PDB
    static NiDX9Renderer* Init(HWND__* ahWnd, HINSTANCE__* ahInstance);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00497BF0 XB1.2.1 ? PC1.2 0x00497AB0 PC1.1 0x004906C0 PC1.0 0x00490A20 XB1.0 ?.
    static void Reposition(SInt32 aiX, SInt32 aiY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00497C10 XB1.2.1 ? PC1.2 0x00497AD0 PC1.1 0x00490750 PC1.0 0x00490AB0 XB1.0 ?.
    static void SetNewResolution(SInt32 aiNewWidth, SInt32 aiNewHeight);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00497D20 XB1.2.1 ? PC1.2 0x00497BE0 PC1.1 0x00490830 PC1.0 0x00490B90 XB1.0 ?.
    static void SetSpecularStart(float afStart);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00497B50 XB1.2.1 ? PC1.2 0x00497A10 PC1.1 0x00490440 PC1.0 0x004907A0 XB1.0 ?.
    static void Kill(bool abFinalKill);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00497B20 XB1.2.1 ? PC1.2 0x004979E0 PC1.1 0x00490310 PC1.0 0x00490670 XB1.0 ?.
    static void SetErrorString(char* apReason);
    // GLOBAL PC1.2.1 0x00B350DC XB1.2.1 ? PC1.2 0x00B350DC PC1.1 0x00AF03B4 PC1.0 0x00AD930C XB1.0 ?. Name src: OR PDB
    static NiColor BackgroundColor;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiDX9Renderer* GetNIRenderer() { return spRenderer; }
};

// Friends above, declared for ordinary lookup (clang).
bool IsMultiSampleTypeSupported(SInt32 aiSamples);
void SetRendererGamma(float afValue);
void SetMultiSamples(SInt32 aiSamples);

// Clears the message buffer, then copies the text into it byte by byte.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void SetAdapterMessage(const char* apText)
{
    Renderer::pErrorStringA[0] = 0;
    UInt32 i = 0;
    char c;
    do
    {
        c = apText[i];
        Renderer::pErrorStringA[i] = c;
        i++;
    } while (c);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00497AB0 XB1.2.1 ? PC1.2 0x00497970 PC1.1 0x004902A0 PC1.0 0x00490600 XB1.0 ?.
void SetShadowFilter(SInt32 aiFilter);

// Device sharing for the loading screen thread: 0 hands the device off, 1 takes it back, 3 locks it for this thread,
// 2 unlocks it. Real body on Xbox only; PC has a stub.
bool SetDeviceThreadMode(UInt32 auiMode);

#endif
