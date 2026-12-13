// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/MoviePlayer.h).
#ifndef OBLIVION_MISC_MOVIEPLAYER_H
#define OBLIVION_MISC_MOVIEPLAYER_H

#include "RHI/D3DXMath.h"
#include "SDK/BinkSDK/bink.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"
#include "Port/Win32.h"

// Plays Bink movies: the intro sequence thread and single full-screen movies. Static only; the movie being played is a
// Movie.
// CLASS MoviePlayer. Name src: OR PDB
class Movie;
// Type location src: FNV PDB.
class MoviePlayer
{
    friend int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd);
    friend class MainMenu;
    friend class Movie;
    // GLOBAL PC1.2.1 0x00B33430 XB1.2.1 0x82AF1147 PC1.2 0x00B33430 PC1.1 0x00AEAD4F PC1.0 0x00AD5447 XB1.0 ?. Name src: OR PDB
    static bool bSuspendRendererForMovieLoad;
    // GLOBAL PC1.2.1 0x00B33425 XB1.2.1 ? PC1.2 0x00B33425 PC1.1 0x00AEAD4C PC1.0 0x00AD5444 XB1.0 ?. Name src: OR PDB
    static bool bWaitingForSequenceToEnd;
    // GLOBAL PC1.2.1 0x00B33426 XB1.2.1 ? PC1.2 0x00B33426 PC1.1 0x00AEAD4D PC1.0 0x00AD5445 XB1.0 ?. Name src: OR PDB
    static bool bStopSequence;
    // GLOBAL PC1.2.1 0x00B33434 XB1.2.1 ? PC1.2 0x00B33434 PC1.1 0x00AEAD50 PC1.0 0x00AD5448 XB1.0 ?. Name src: OR PDB
    static void* hSequenceThreadHandle;
    // GLOBAL PC1.2.1 0x00B33427 XB1.2.1 ? PC1.2 0x00B33427 PC1.1 0x00AEAD4E PC1.0 0x00AD5446 XB1.0 ?. Name src: OR PDB
    static bool bLetterBoxedSequence;
    // GLOBAL PC1.2.1 0x00B33431 XB1.2.1 ? PC1.2 0x00B33431 PC1.1 0x00AEAD64 PC1.0 0x00AD545C XB1.0 ?. Name src: OR PDB
    static bool bUseThreadLoadedMovie;
    // GLOBAL PC1.2.1 0x00B33440 XB1.2.1 ? PC1.2 0x00B33440 PC1.1 0x00AEAD5C PC1.0 0x00AD5454 XB1.0 ?. Name src: OR PDB
    static Movie* pThreadLoadedMovie;
    // GLOBAL PC1.2.1 0x00B3342C XB1.2.1 ? PC1.2 0x00B3342C PC1.1 0x00AEAD48 PC1.0 0x00AD5440 XB1.0 ?. Name src: OR PDB
    static Movie* pPausedMovie;
    // GLOBAL PC1.2.1 0x00B33428 XB1.2.1 ? PC1.2 0x00B33428 PC1.1 0x00AEAD44 PC1.0 0x00AD543C XB1.0 ?. Name src: OR PDB
    static Movie* pCurrentMovie;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00410C40 XB1.2.1 0x8211D0A8 PC1.2 0x00410C10 PC1.1 0x004105D0 PC1.0 0x00410730 XB1.0 ?.
    static bool PlayBackground(const char* apPath, bool abLoop);
#ifdef XENON
    // Opens a movie ahead of Play(..., abAlreadyOpened).
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8211CED8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static bool Open(const char* apFileName, bool abSkipWarning, bool abPreloadBink, bool abForcePreload);
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00410810 XB1.2.1 INLINEE PC1.2 0x004107E0 PC1.1 0x004101D0 PC1.0 0x00410330 XB1.0 ?.
    static bool Update(bool abSkippable, bool abLoop);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetUseThreadLoadedMovie(bool a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetPlaying();
    // Whether the current movie plays in the background (state 2).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetPlayingBackground();
private:
    // GLOBAL PC1.2.1 0x00B33438 XB1.2.1 ? PC1.2 0x00B33438 PC1.1 0x00AEAD54 PC1.0 0x00AD544C XB1.0 ?. Name src: OR PDB
    static int iCurrentSequenceThreadPriority;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0040FE00 XB1.2.1 0x8211D890 PC1.2 0x0040FDD0 PC1.1 0x0040FDB0 PC1.0 0x0040FF10 XB1.0 ?.
    static void SetSequenceThreadPriority(int aiPriority);

    // GLOBAL PC1.2.1 0x00B030C4 XB1.2.1 ? PC1.2 0x00B030C4 PC1.1 0x00AEADD4 PC1.0 0x00AD54CC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iIntroSequencePriority;
    // GLOBAL PC1.2.1 0x00B030BC XB1.2.1 ? PC1.2 0x00B030BC PC1.1 0x00AEADBC PC1.0 0x00AD54B4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iPreloadSizeLimit;
    // GLOBAL PC1.2.1 0x00B030B4 XB1.2.1 ? PC1.2 0x00B030B4 PC1.1 0x00AEAD70 PC1.0 0x00AD5468 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bPreloadIntroSequence;
    // GLOBAL PC1.2.1 0x00B030AC XB1.2.1 ? PC1.2 0x00B030AC PC1.1 0x00AEADCC PC1.0 0x00AD54C4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fStaticScreenWaitTime;
    // GLOBAL PC1.2.1 0x00B030A4 XB1.2.1 ? PC1.2 0x00B030A4 PC1.1 0x00AEADA4 PC1.0 0x00AD549C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sOblivionIntro;
    // GLOBAL PC1.2.1 0x00B0309C XB1.2.1 ? PC1.2 0x00B0309C PC1.1 0x00AEADF0 PC1.0 0x00AD54E8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sCreditsMenuMovie;
    // GLOBAL PC1.2.1 0x00B03094 XB1.2.1 ? PC1.2 0x00B03094 PC1.1 0x00AEAD9C PC1.0 0x00AD5494 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sMainMenuMovie;
    // GLOBAL PC1.2.1 0x00B0308C XB1.2.1 ? PC1.2 0x00B0308C PC1.1 0x00AEADAC PC1.0 0x00AD54A4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sMainMenuMovieIntro;
    // GLOBAL PC1.2.1 0x00B03084 XB1.2.1 ? PC1.2 0x00B03084 PC1.1 0x00AEADDC PC1.0 0x00AD54D4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sIntroSequence;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00410BA0 XB1.2.1 0x8211CFA0 PC1.2 0x00410B70 PC1.1 0x00410530 PC1.0 0x00410690 XB1.0 ?.
    static bool Play(const char* apFileName, bool abAllowInterruption, bool abSkipWarning, bool abLoop, bool abPreloadBink,
        bool abLetterBoxed, bool abAlreadyOpened);
    // Starts the movie player thread for a comma-separated list of movies.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00410E40 XB1.2.1 INLINEE PC1.2 0x00410E10 PC1.1 0x004107D0 PC1.0 0x00410930 XB1.0 ?.
    static void StartSequence(const char* apString, bool abLetterBoxed, int aiSequencePriority);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00410B00 XB1.2.1 0x8211D1C8 PC1.2 0x00410AD0 PC1.1 0x00410490 PC1.0 0x004105F0 XB1.0 ?.
    static void Stop();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0040FD90 XB1.2.1 INLINEE PC1.2 0x0040FD60 PC1.1 0x0040FBE0 PC1.0 0x0040FD40 XB1.0 ?.
    static void StopSequence();
    // Name src: OR PDB. Locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x0040FDA0 XB1.2.1 0x8211D488 PC1.2 0x0040FD70 PC1.1 0x0040FBF0 PC1.0 0x0040FD50 XB1.0 ?.
    static bool GetPlayingSequence();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0040FDD0 XB1.2.1 0x8211D4E0 PC1.2 0x0040FDA0 PC1.1 0x0040FC20 PC1.0 0x0040FD80 XB1.0 ?.
    static void WaitForSequenceToEnd();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00410390 XB1.2.1 0x8211D6F8 PC1.2 0x00410360 PC1.1 0x0040FCA0 PC1.0 0x0040FE00 XB1.0 ?.
    static bool CheckContinuePlaying(bool abAllowInterruption);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00410840 XB1.2.1 0x8211D540 PC1.2 0x00410810 PC1.1 0x00410200 PC1.0 0x00410360 XB1.0 ?.
    static void ShowStaticScreen(char* apPath);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00410B80 XB1.2.1 INLINEE PC1.2 0x00410B50 PC1.1 0x00410510 PC1.0 0x00410670 XB1.0 ?.
    static void Shutdown();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00410D10 XB1.2.1 0x8211D250 PC1.2 0x00410CE0 PC1.1 0x004106A0 PC1.0 0x00410800 XB1.0 ?.
    static void PlaySequence(char* apList);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00410E20 XB1.2.1 0x8211D3E0 PC1.2 0x00410DF0 PC1.1 0x004107A0 PC1.0 0x00410900 XB1.0 ?.
    static UInt32 __stdcall PlaySequenceThread(void* apList);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00410340 XB1.2.1 0x8211D6A0 PC1.2 0x00410310 PC1.1 0x0040FC50 PC1.0 0x0040FDB0 XB1.0 ?.
    static void Pause();
};

namespace rhi { class Device; }
// Name src: inferred.
// FUNCTION PC1.2.1 0x00410310 XB1.2.1 INLINEE PC1.2 0x004102E0 PC1.1 0x0040FBB0 PC1.0 0x0040FD10 XB1.0 ?.
void InitBinkSound();
// Name src: RAD Bink SDK.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211BA48 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SInt32 Create_Bink_shaders(rhi::Device* apDevice);
// Name src: RAD Bink SDK.
// FUNCTION PC1.2.1 - XB1.2.1 0x8211B9D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Free_Bink_shaders();

// Enum src: OR PDB
// Type location src: inferred.
enum PLAYING_STATE
{
    MOVIE_NOT_PLAYING = 0,
    MOVIE_PLAYING = 1,
    MOVIE_PLAYING_BACKGROUND = 2,
};

// Textures a Bink movie is decoded into, split into square tiles.
// Type location src: inferred.
// CLASS BinkTextures. Name src: inferred
struct BinkTextures
{
    rhi::Device* pDevice;      // 00. Name src: inferred
    D3DFORMAT eFormat;              // 04. Name src: inferred
    UInt32 uiBytesPerPixel;         // 08. Name src: inferred
    UInt32 uiWidth;                 // 0C. Name src: inferred
    UInt32 uiHeight;                // 10. Name src: inferred
    UInt32 uiCursor;                // 14. Name src: inferred
    UInt32 uiReserved18;            // 18. Name src: inferred
    UInt32 uiPitch;                 // 1C. Name src: inferred
    UInt32 uiCount;                 // 20. Name src: inferred
    UInt32 uiTilesX;                // 24. Name src: inferred
    UInt32 uiTilesY;                // 28. Name src: inferred
    UInt32 uiLastTileWidth;         // 2C. Name src: inferred
    UInt32 uiLastTileHeight;        // 30. Name src: inferred
    UInt32 uiRemWidth;              // 34. Name src: inferred
    UInt32 uiRemHeight;             // 38. Name src: inferred
    UInt32 uiTileSize;              // 3C. Name src: inferred
    rhi::Texture** ppTextures; // 40. Name src: inferred
    UInt32 pad44;                   // 44. Name src: inferred
};

#ifdef XENON
// The textures one Bink frame buffer set decodes into (RAD's Xenon sample code). Field order inferred.
// Type location src: inferred.
// CLASS BINKFRAMETEXTURES. Name src: RAD Bink SDK
struct BINKFRAMETEXTURES
{
    rhi::Texture* Ytexture;  // 00. Name src: RAD Bink SDK
    rhi::Texture* cRtexture; // 04. Name src: RAD Bink SDK
    rhi::Texture* cBtexture; // 08. Name src: RAD Bink SDK
    rhi::Texture* Atexture;  // 0C. Name src: RAD Bink SDK
    U32 Ysize;                    // 10. Name src: RAD Bink SDK
    U32 cRsize;                   // 14. Name src: RAD Bink SDK
    U32 cBsize;                   // 18. Name src: RAD Bink SDK
    U32 Asize;                    // 1C. Name src: RAD Bink SDK
};

// The Xbox texture set: textures for each Bink frame buffer plus the buffers registered with Bink.
// Type location src: inferred.
// CLASS BINKTEXTURESET. Name src: RAD Bink SDK
struct BINKTEXTURESET
{
    BINKFRAMETEXTURES textures[BINKMAXFRAMEBUFFERS]; // 00. Name src: RAD Bink SDK
    BINKFRAMEBUFFERS bink_buffers;                   // 40. Name src: RAD Bink SDK
};
#endif

// A playing Bink movie.
// Type location src: FNV PDB.
// CLASS Movie. Name src: OR PDB
class Movie
{
friend class MainMenu;
    friend class MoviePlayer;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline Movie()
    {
        pBink = 0;
        dxDevice = 0;
        pTextureSet = 0;
        iFrameCount = 0;
        iNumFramesSkipped = 0;
        fScale = 1.0f;
        fXCoordOffset = 0.0f;
        fYCoordOffset = 0.0f;
        ePlayingState = MOVIE_NOT_PLAYING;
        bLoading = false;
    }
    // Defined in MoviePlayer.cpp. ClearData is per-platform)
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~Movie();

    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00410110 XB1.2.1 - PC1.2 0x004100E0 PC1.1 0x0040F570 PC1.0 0x0040F6A0 XB1.0 -.
    static void FreeTextures(BinkTextures* apTextures);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00410160 XB1.2.1 0x8211C460 PC1.2 0x00410130 PC1.1 0x0040FA50 PC1.0 0x0040FB80 XB1.0 ?.
    bool OpenBink(const char* apPath, bool abQuiet, bool abAsync, bool abForceAsync);
    // Closes the movie and frees the textures, resetting every field.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004102C0 XB1.2.1 0x8211CB40 PC1.2 0x00410290 PC1.1 0x00410050 PC1.0 0x004101B0 XB1.0 ?.
    void ClearData();
    // Opens the movie fitted to the screen.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004104C0 XB1.2.1 0x8211C750 PC1.2 0x00410490 PC1.1 0x0040FE70 PC1.0 0x0040FFD0 XB1.0 ?.
    bool LoadBink(const char* apPath, bool abQuiet, bool abAsync, bool abFitWidth);
    // Loads the movie as a looping background.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004105F0 XB1.2.1 INLINEE PC1.2 0x004105C0 PC1.1 0x0040FF90 PC1.0 0x004100F0 XB1.0 ?.
    bool PlayBackground(const char* apPath, bool abAsync);
#ifdef VIBLIVION
    // Fits the frame to the screen again: the back buffer can change size under a playing movie (Native resolution).
    void FitToScreen();
#endif
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004106C0 XB1.2.1 0x8211CC20 PC1.2 0x00410690 PC1.1 0x004100A0 PC1.0 0x00410200 XB1.0 ?.
    bool Pass(bool abSkippable, bool abLoop);
    // Plays the movie to the end.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00410A70 XB1.2.1 0x8211C8F8 PC1.2 0x00410A40 PC1.1 0x004103F0 PC1.0 0x00410550 XB1.0 ?.
    bool Play(const char* apPath, bool abSkippable, bool abQuiet, bool abLoop, bool abAsync, bool abFitWidth);

private:
    HBINK pBink;                    // 00. Name src: OR PDB
public:
    rhi::Device* dxDevice;      // 04. Name src: FNV PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPlaying() { return ePlayingState != MOVIE_NOT_PLAYING; }

#ifdef XENON
    BINKTEXTURESET* pTextureSet;      // 08. Name src: FNV PDB
#else
    BinkTextures* pTextureSet;        // 08. Name src: FNV PDB
#endif
private:
    UInt32 iFrameCount;                 // 0C. Name src: OR PDB
    UInt32 iNumFramesSkipped;               // 10. Name src: OR PDB
    float fScale;                   // 14. Name src: OR PDB
    float fXCoordOffset;                       // 18. Name src: OR PDB
    float fYCoordOffset;                       // 1C. Name src: OR PDB
    PLAYING_STATE ePlayingState;                  // 20 1 = playing, 2 = background. Name src: OR PDB
    bool bLoading;                  // 24. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetLoading() { return bLoading; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPlayingBackground() { return ePlayingState == MOVIE_PLAYING_BACKGROUND; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Pause() { BinkPause(pBink, 1); }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Resume() { BinkPause(pBink, 0); }
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool MoviePlayer::GetPlaying() { return pCurrentMovie ? pCurrentMovie->GetPlaying() : false; }
// Whether the current movie plays in the background.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool MoviePlayer::GetPlayingBackground() { return pCurrentMovie ? pCurrentMovie->ePlayingState == MOVIE_PLAYING_BACKGROUND : false; }

#endif
