// Bink API on FFmpeg (binkw32.dll is 32-bit only); sound goes to the BinkSetSoundSystem DirectSound object.
#if defined(_WIN64) || defined(VIBLIVION)

#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include <stdlib.h>
#include <string.h>
#include "SDK/BinkSDK/bink.h"
#include "Port/MovieDecoder.h"
#include "Port/PortLog.h"

namespace
{
    // A looping DirectSound buffer fed from the decoder thread.
    class DirectSoundSink : public MovieAudioSink
    {
    public:
        IDirectSoundBuffer* pBuffer;
        uint32_t uiFrames;          // ring size
        uint32_t uiBlock;
        uint32_t uiCursor;          // last play cursor (frames)
        uint64_t uiRingPlayed;
        uint64_t uiRingWritten;
        uint64_t uiData;            // frames written by Write

        DirectSoundSink(IDirectSoundBuffer* apBuffer, uint32_t auiFrames, uint32_t auiBlock)
            : pBuffer(apBuffer), uiFrames(auiFrames), uiBlock(auiBlock), uiCursor(0), uiRingPlayed(0), uiRingWritten(0), uiData(0)
        {
            Fill(0, uiFrames, 0);
        }
        ~DirectSoundSink()
        {
            pBuffer->Stop();
            pBuffer->Release();
        }

        // Copies auiCount frames (zeros if apData is null) into the ring at frame auiAt.
        void Fill(uint32_t auiAt, uint32_t auiCount, const int16_t* apData)
        {
            void* p1;
            void* p2;
            DWORD n1, n2;
            if (!auiCount || FAILED(pBuffer->Lock(auiAt * uiBlock, auiCount * uiBlock, &p1, &n1, &p2, &n2, 0)))
                return;
            if (apData)
            {
                memcpy(p1, apData, n1);
                if (p2)
                    memcpy(p2, (const uint8_t*)apData + n1, n2);
            }
            else
            {
                memset(p1, 0, n1);
                if (p2)
                    memset(p2, 0, n2);
            }
            pBuffer->Unlock(p1, n1, p2, n2);
        }

        void UpdateCursor()
        {
            DWORD uiPlay = 0;
            if (FAILED(pBuffer->GetCurrentPosition(&uiPlay, 0)))
                return;
            uint32_t uiNow = (uiPlay / uiBlock) % uiFrames;
            uiRingPlayed += (uiNow + uiFrames - uiCursor) % uiFrames;
            uiCursor = uiNow;
        }

        virtual uint32_t Write(const int16_t* apData, uint32_t auiFrames)
        {
            UpdateCursor();
            if (uiRingPlayed > uiRingWritten)
                uiRingWritten = uiRingPlayed;   // ran dry: resume at the play cursor
            uint32_t uiQueued = (uint32_t)(uiRingWritten - uiRingPlayed);
            uint32_t uiGuard = uiFrames / 8;
            uint32_t uiFree = uiQueued + uiGuard < uiFrames ? uiFrames - uiQueued - uiGuard : 0;
            uint32_t n = auiFrames < uiFree ? auiFrames : uiFree;
            if (!n)
                return 0;
            Fill((uint32_t)(uiRingWritten % uiFrames), n, apData);
            uiRingWritten += n;
            uiData += n;
            // silence after the data, so running dry plays nothing stale
            uint32_t uiZero = uiFree - n < uiFrames / 10 ? uiFree - n : uiFrames / 10;
            Fill((uint32_t)(uiRingWritten % uiFrames), uiZero, 0);
            return n;
        }

        virtual uint64_t Played()
        {
            UpdateCursor();
            uint64_t uiQueued = uiRingWritten > uiRingPlayed ? uiRingWritten - uiRingPlayed : 0;
            return uiData - uiQueued;
        }

        virtual void Play(bool abPlay)
        {
            if (abPlay)
                pBuffer->Play(0, 0, DSBPLAY_LOOPING);
            else
                pBuffer->Stop();
        }
    };

    IDirectSound8* s_pDirectSound;

    MovieAudioSink* CreateSink(void*, uint32_t auiRate, uint32_t auiChannels)
    {
        if (!s_pDirectSound)
            return 0;
        WAVEFORMATEX kFormat;
        memset(&kFormat, 0, sizeof(kFormat));
        kFormat.wFormatTag = WAVE_FORMAT_PCM;
        kFormat.nChannels = (WORD)auiChannels;
        kFormat.nSamplesPerSec = auiRate;
        kFormat.wBitsPerSample = 16;
        kFormat.nBlockAlign = (WORD)(auiChannels * 2);
        kFormat.nAvgBytesPerSec = auiRate * kFormat.nBlockAlign;
        DSBUFFERDESC kDesc;
        memset(&kDesc, 0, sizeof(kDesc));
        kDesc.dwSize = sizeof(kDesc);
        kDesc.dwFlags = DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_GLOBALFOCUS;
        kDesc.dwBufferBytes = auiRate * kFormat.nBlockAlign;    // one second
        kDesc.lpwfxFormat = &kFormat;
        IDirectSoundBuffer* pBuffer = 0;
        if (FAILED(s_pDirectSound->CreateSoundBuffer(&kDesc, &pBuffer, 0)) || !pBuffer)
            return 0;
        return new DirectSoundSink(pBuffer, auiRate, kFormat.nBlockAlign);
    }

    struct BinkMovie
    {
        BINK kBink;                 // what the game reads; first, so HBINK points at it
        MovieDecoder* pDecoder;
        bool bStarted;
        char acName[64];
    };

    BinkMovie* Movie(HBINK ahBink)
    {
        return (BinkMovie*)ahBink;
    }
}

extern "C"
{
    static HBINK __cdecl FFBinkOpen(const char* apName, unsigned int)
    {
        MovieDecoder* pDecoder = MovieDecoder::Open(apName, CreateSink, 0);
        if (!pDecoder)
            return 0;
        BinkMovie* p = (BinkMovie*)calloc(1, sizeof(BinkMovie));
        if (!p)
        {
            delete pDecoder;
            return 0;
        }
        p->pDecoder = pDecoder;
        p->kBink.Width = pDecoder->Width();
        p->kBink.Height = pDecoder->Height();
        p->kBink.Frames = pDecoder->Frames();
        p->kBink.FrameNum = 1;
        p->kBink.FrameRate = pDecoder->RateNum();
        p->kBink.FrameRateDiv = pDecoder->RateDen();
        p->kBink.NumTracks = pDecoder->AudioRate() ? 1 : 0;
        p->kBink.soundon = pDecoder->AudioRate() ? 1 : 0;
        p->kBink.videoon = 1;
        const char* pBase = apName;
        for (const char* s = apName; *s; s++)
            if (*s == '\\' || *s == '/')
                pBase = s + 1;
        strncpy(p->acName, pBase, sizeof(p->acName) - 1);
        return &p->kBink;
    }

    static void __cdecl FFBinkClose(HBINK ahBink)
    {
        if (!ahBink)
            return;
        BinkMovie* p = Movie(ahBink);
        MovieStats kStats = p->pDecoder->Stats();
        uint32_t uiRate = p->pDecoder->AudioRate();
        PortLog("movie %s: %ux%u, %u frames; decoded %u, shown %u, dropped %u, max lag %.0f ms; clock %.2f s; audio %llu queued, "
            "%.2f s played at %u Hz x%u\n", p->acName, p->kBink.Width, p->kBink.Height, p->kBink.Frames, kStats.uiDecoded,
            kStats.uiShown, kStats.uiDropped, kStats.fMaxLag * 1000.0, kStats.fClock, (unsigned long long)kStats.uiAudioFrames,
            uiRate ? (double)kStats.uiAudioPlayed / uiRate : 0.0, uiRate, p->pDecoder->AudioChannels());
        delete p->pDecoder;
        free(p);
    }

    // 0 when the next frame is due (or there are no more), 1 to wait.
    static S32 __cdecl FFBinkWait(HBINK ahBink)
    {
        BinkMovie* p = Movie(ahBink);
        if (!p->bStarted)
        {
            p->pDecoder->Start();
            p->bStarted = true;
        }
        return p->pDecoder->FrameDue() ? 0 : 1;
    }

    static S32 __cdecl FFBinkDoFrame(HBINK ahBink)
    {
        BinkMovie* p = Movie(ahBink);
        p->pDecoder->Advance();
        p->kBink.LastFrameNum = p->kBink.FrameNum;
        return 0;
    }

    static void __cdecl FFBinkNextFrame(HBINK ahBink)
    {
        BinkMovie* p = Movie(ahBink);
        p->kBink.FrameNum = p->kBink.FrameNum >= p->kBink.Frames ? 1 : p->kBink.FrameNum + 1;
    }

    // 32-bit (BGRA) output only. Returns 1 when the frame was skipped.
    static S32 __cdecl FFBinkCopyToBufferRect(HBINK ahBink, void* apDest, S32 aiDestPitch, U32, U32 auiDestX, U32 auiDestY,
        U32 auiSrcX, U32 auiSrcY, U32 auiSrcW, U32 auiSrcH, U32)
    {
        BinkMovie* p = Movie(ahBink);
        uint32_t uiPitch;
        const uint8_t* pSrc = p->pDecoder->Pixels(&uiPitch);
        if (!pSrc || auiSrcX >= p->kBink.Width || auiSrcY >= p->kBink.Height)
            return 1;
        if (auiSrcW > p->kBink.Width - auiSrcX)
            auiSrcW = p->kBink.Width - auiSrcX;
        if (auiSrcH > p->kBink.Height - auiSrcY)
            auiSrcH = p->kBink.Height - auiSrcY;
        pSrc += (size_t)auiSrcY * uiPitch + (size_t)auiSrcX * 4;
        uint8_t* pDst = (uint8_t*)apDest + (ptrdiff_t)auiDestY * aiDestPitch + (size_t)auiDestX * 4;
        for (U32 y = 0; y < auiSrcH; y++)
            memcpy(pDst + (ptrdiff_t)y * aiDestPitch, pSrc + (size_t)y * uiPitch, (size_t)auiSrcW * 4);
        return 0;
    }

    static S32 __cdecl FFBinkPause(HBINK ahBink, S32 aiPause)
    {
        BinkMovie* p = Movie(ahBink);
        p->pDecoder->Pause(aiPause != 0);
        p->kBink.Paused = aiPause != 0;
        return p->kBink.Paused;
    }

    static S32 __cdecl FFBinkSetSoundSystem(BINKSNDSYSOPEN apOpen, UINTa auiParam)
    {
        s_pDirectSound = apOpen ? (IDirectSound8*)auiParam : 0;
        return s_pDirectSound != 0;
    }

    // Only passed to BinkSetSoundSystem, never called.
    static BINKSNDOPEN __cdecl FFBinkOpenDirectSound(UINTa)
    {
        return 0;
    }

#ifdef _WIN32
    // x64 C names carry no leading underscore.
    void* __imp_BinkOpen = (void*)&FFBinkOpen;
    void* __imp_BinkClose = (void*)&FFBinkClose;
    void* __imp_BinkCopyToBufferRect = (void*)&FFBinkCopyToBufferRect;
    void* __imp_BinkDoFrame = (void*)&FFBinkDoFrame;
    void* __imp_BinkNextFrame = (void*)&FFBinkNextFrame;
    void* __imp_BinkOpenDirectSound = (void*)&FFBinkOpenDirectSound;
    void* __imp_BinkPause = (void*)&FFBinkPause;
    void* __imp_BinkSetSoundSystem = (void*)&FFBinkSetSoundSystem;
    void* __imp_BinkWait = (void*)&FFBinkWait;
#else
    // Plain C symbols elsewhere.
    HBINK RADEXPLINK BinkOpen(const char* apName, U32 auiFlags) { return FFBinkOpen(apName, auiFlags); }
    void RADEXPLINK BinkClose(HBINK ahBink) { FFBinkClose(ahBink); }
    S32 RADEXPLINK BinkCopyToBufferRect(HBINK ahBink, void* apDest, S32 aiPitch, U32 auiHeight, U32 auiX, U32 auiY, U32 auiSrcX,
        U32 auiSrcY, U32 auiSrcW, U32 auiSrcH, U32 auiFlags)
    {
        return FFBinkCopyToBufferRect(ahBink, apDest, aiPitch, auiHeight, auiX, auiY, auiSrcX, auiSrcY, auiSrcW, auiSrcH, auiFlags);
    }
    S32 RADEXPLINK BinkDoFrame(HBINK ahBink) { return FFBinkDoFrame(ahBink); }
    void RADEXPLINK BinkNextFrame(HBINK ahBink) { FFBinkNextFrame(ahBink); }
    BINKSNDOPEN RADEXPLINK BinkOpenDirectSound(UINTa auiParam) { return FFBinkOpenDirectSound(auiParam); }
    S32 RADEXPLINK BinkPause(HBINK ahBink, S32 aiPause) { return FFBinkPause(ahBink, aiPause); }
    S32 RADEXPLINK BinkSetSoundSystem(BINKSNDSYSOPEN apOpen, UINTa auiParam) { return FFBinkSetSoundSystem(apOpen, auiParam); }
    S32 RADEXPLINK BinkWait(HBINK ahBink) { return FFBinkWait(ahBink); }
#endif
}

#endif
