// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Audio/TESGameSound.h).
#ifndef OBLIVION_AUDIO_TESGAMESOUND_H
#define OBLIVION_AUDIO_TESGAMESOUND_H

class AudioManager;
class BSCriticalSection;
#ifdef VIBLIVION
#include "Port/AudioTypes.h"
#endif
#ifdef XENON
struct IXAudioSourceVoice;
#include <x3daudio.h>
#include <xaudio.h>

class BSFile;
struct SoundStreamState;

// One RIFF chunk of an Xbox sound file: its tag, its parent chunk and where its data lies in the file. Name src: inferred
// Type location src: inferred.
struct RiffChunk
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    RiffChunk() : uiChunkID(0), pParent(0), pFile(0), uiDataOffset(0), uiDataSize(0), uiFlags(0) {}
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Initialize(UInt32 auiChunkID, RiffChunk* apParent, BSFile* apFile, SoundStreamState* apOwner)
    {
        uiChunkID = auiChunkID;
        pParent = apParent;
        pFile = apFile;
        pOwner = apOwner;
    }
    // Finds the chunk inside its parent. Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82467648 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    HRESULT Open();
    // Reads chunk data, from the file header buffer when it lies in it. Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82467778 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    HRESULT ReadData(SInt32 aiOffset, void* apData, UInt32 auiSize);
    UInt32 uiChunkID;          // 00. Name src: inferred
    RiffChunk* pParent;        // 04. Name src: inferred
    BSFile* pFile;             // 08. Name src: inferred
    UInt32 uiDataOffset;       // 0C. Name src: inferred
    UInt32 uiDataSize;         // 10. Name src: inferred
    UInt32 uiFlags;            // 14. Name src: inferred
    SoundStreamState* pOwner;  // 18. Name src: inferred
};

// The Xbox sound file reader at TESGameSound+0x50: an XMA wave file split into RIFF chunks. Name src: inferred
// Type location src: inferred.
struct SoundStreamState
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82467828 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    SoundStreamState() : pFile(0), pHeader(0) {}
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    ~SoundStreamState() { Close(); }
    // Opens a sound file. Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x824678E8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    HRESULT Open(const char* apPath);
    // Reads the wave format. Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82467A90 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    HRESULT GetFormat(XMAWAVEFORMAT* apFormat);
    // Reads sample data. Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82467BB0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    HRESULT ReadSample(UInt32 auiPosition, void* apBuffer, UInt32 auiBufferSize, UInt32* apRead);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82467C20 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Close();
    BSFile* pFile;           // 00. Name src: inferred
    RiffChunk kRiffChunk;    // 04. Name src: inferred
    RiffChunk kFormatChunk;  // 20. Name src: inferred
    RiffChunk kDataChunk;    // 3C. Name src: inferred
    RiffChunk kWaveChunk;    // 58. Name src: inferred
    RiffChunk kSeekChunk;    // 74. Name src: inferred
    UInt8* pHeader;          // 90. The first 0x80 bytes of the file. Name src: inferred
};
#endif

class TESGameSoundHandle;

// Type location src: OR PDB.
// CLASS TESGameSound. Name src: OR PDB
class TESGameSound
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class AudioManager;
    friend class ImpactMixer;
    // GLOBAL PC1.2.1 0x00B3C20C XB1.2.1 ? PC1.2 0x00B3C20C PC1.1 0x00B0031C PC1.0 0x00AE676C XB1.0 ?. Name src: OR PDB
    static UInt32 iImpactSoundCount;
    // GLOBAL PC1.2.1 0x00B3C210 XB1.2.1 0x82AF16BC PC1.2 0x00B3C210 PC1.1 0x00B00320 PC1.0 0x00AE6770 XB1.0 ?. Name src: OR PDB
    static UInt32 iGlobalSoundCount;
#ifdef XENON
    // An Xbox cache of decoded sound files, freed when the cache is turned off. Name src: inferred
    // Type location src: inferred.
    struct SoundCacheEntry
    {
        UInt32 uiKey;                // 00. Name src: inferred
        UInt32 uiKey2;               // 04. Name src: inferred
        UInt32 uiSize;               // 08. Name src: inferred
        void* pData;                 // 0C. Name src: inferred
        XMAWAVEFORMAT kFormat;       // 10. Name src: inferred
    };
    // GLOBAL PC1.2.1 ? XB1.2.1 0x82AF16B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
    static UInt32 uiSoundCacheSize;
    // GLOBAL PC1.2.1 ? XB1.2.1 0x82AF16B4 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
    static UInt32 uiSoundCacheCount;
    // GLOBAL PC1.2.1 ? XB1.2.1 0x82A752C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
    static SettingT<INISettingCollection> iXAudioMaxCacheSize;
    // GLOBAL PC1.2.1 ? XB1.2.1 0x82A75290 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
    static SettingT<INISettingCollection> iXAudioBufferCount;
    // GLOBAL PC1.2.1 ? XB1.2.1 0x82AF37EC PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
    static BSSimpleList<SoundCacheEntry*> kSoundCache;
    // GLOBAL PC1.2.1 ? XB1.2.1 0x82AF3800 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
    static CRITICAL_SECTION kSoundCacheLock;
    // GLOBAL PC1.2.1 ? XB1.2.1 0x82A666A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
    static bool bSoundCacheEnabled;
    // GLOBAL PC1.2.1 ? XB1.2.1 0x82AF16AC PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
    static bool bAlwaysReuseVariants;
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82472728 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void SetSoundCacheEnabled(bool abEnable);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x824729C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void TrimSoundCache();
    // Finds a cached sound by key (or by key2 as a fallback) and moves it to the front.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82472820 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static SoundCacheEntry* FindCachedSound(UInt32 auiKey, UInt32 auiKey2, bool abMatchKey2);
    // Cache key of a sound path.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x824725E0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static UInt32 GetSoundCacheKey(const char* apPath);
    // Reads a sound into the cache, dropping up to four old entries while it is full.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82472AF8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static SoundCacheEntry* AddSoundToCache(UInt32 auiKey, XMAWAVEFORMAT* apFormat, UInt32 auiSize, SoundStreamState* apStream, UInt32 auiKey2);
    // Preloads a sound file into the cache.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82472CE8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void PreloadSound(char* apPath);
private:
#endif
public:



    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWeatherFlags(UInt32 a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSoundType(UInt32 a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEndTime(float a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBeginTime(float a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFading(bool a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt32 GetImpactSoundCount();
    HRESULT Pause();
    HRESULT Stop();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7130 XB1.2.1 ? PC1.2 0x006B6B10 PC1.1 0x0069DDF0 PC1.0 0x0069DDF0 XB1.0 ?.
    void SetSilent(bool abSilent);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B6BE0 XB1.2.1 - PC1.2 0x006B65C0 PC1.1 0x0069DBD0 PC1.0 0x0069DB50 XB1.0 -.
    HRESULT SetPosition(float afX, float afY, float afZ);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7120 XB1.2.1 ? PC1.2 0x006B6B00 PC1.1 0x0069DDE0 PC1.0 0x0069DDE0 XB1.0 ?.
    bool IsLoopingSound();
    // Current frequency as a multiple of the base frequency.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B6B90 XB1.2.1 - PC1.2 0x006B6570 PC1.1 0x0069DB80 PC1.0 0x0069DB00 XB1.0 -.
    float GetFrequency();
    // Whether the sound may play at the current hour and weather.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B7050 XB1.2.1 0x82472DE0 PC1.2 0x006B6A30 PC1.1 0x0069DD40 PC1.0 0x0069DD40 XB1.0 ?.
    bool CanPlayNow();
    // Starts the buffer with the given DirectSound play flags.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B6A50 XB1.2.1 - PC1.2 0x006B6430 PC1.1 0x0069D970 PC1.0 0x0069D8F0 XB1.0 -.
    HRESULT Play(SInt32 flags); // Name src: OR PDB
    // Starts the sound.
    HRESULT Play(bool abLoop); // Name src: OR PDB
    // Whether the buffer is playing.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006B6AF0 XB1.2.1 - PC1.2 0x006B64D0 PC1.1 0x0069DA10 PC1.0 0x0069D990 XB1.0 -.
    bool IsPlaying();
    // The DirectSound buffer.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x006B67E0 XB1.2.1 - PC1.2 0x006B61C0 PC1.1 0x0069D640 PC1.0 0x0069D5C0 XB1.0 -.
    IDirectSoundBuffer* GetBuffer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetID() { return iSoundID; }
    HRESULT SetVolumeF(float afNewVolume);
#if OBLIVION_VERSION < OBLIVION_1_1_425
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 0x0069DCF0 XB1.0 ?.
    void UpdateSoftware3DDistance(NiPoint3 akListener, TESGameSoundHandle* apUnused);
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HRESULT VolumeChanged() { return SetVolumeF(frealVolume); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HRESULT SetVolume(float afVolume) { return SetVolumeF(afVolume); }
#ifdef XENON
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x824721D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    HRESULT SetVolume(UInt8 aucVolume);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82472440 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Update3D(X3DAUDIO_LISTENER akListener);
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A90A0 XB1.2.1 ? PC1.2 0x006A8BD0 PC1.1 - PC1.0 - XB1.0 ?.
    void SetStaticAttenuation(UInt16 ausAttenuation) { iStaticAttenuation = ausAttenuation; VolumeChanged(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A90C0 XB1.2.1 ? PC1.2 0x006A8BF0 PC1.1 0x006904C0 PC1.0 0x006906B0 XB1.0 ?.
    void SetSystemAttenuation(UInt16 ausAttenuation);
    // Sets the playback rate as a multiple of the base frequency.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006B6B20 XB1.2.1 - PC1.2 0x006B6500 PC1.1 0x0069DB30 PC1.0 0x0069DAB0 XB1.0 -.
    HRESULT SetFrequency(float aiNewFrequency);
    // Sets the min and max distance in game units.
    void SetMinMax(float afMin, float afMax);
    // Sets the min and max distance.
    void SetMinMaxExact(float minDistance, float maxDistance, UInt32 aiMode);
    // Sets up a sound buffer description. Name src: OR PDB
    TESGameSound(char* apFileName, SInt32 aiID, UInt32 aiSoundType);
    // Queries the DirectSound buffers from a source buffer and prints the error of a failure.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x006B67F0 XB1.2.1 - PC1.2 0x006B61D0 PC1.1 0x0069D650 PC1.0 0x0069D5D0 XB1.0 -.
    long QueryBufferInterfaces(IDirectSoundBuffer* apSource);
    // Stores a copy of the sound file name.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006B6770 XB1.2.1 ? PC1.2 0x006B6150 PC1.1 0x0069D5E0 PC1.0 0x0069D560 XB1.0 ?.
    void SetName(char* apName);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x006B67D0 XB1.2.1 ? PC1.2 0x006B61B0 PC1.1 0x0069D630 PC1.0 0x0069D5B0 XB1.0 ?.
    char* GetFileName();
    // FUNCTION PC1.2.1 0x006B6700 XB1.2.1 - PC1.2 0x006B60E0 PC1.1 0x0069D580 PC1.0 0x0069D500 XB1.0 -.
    ~TESGameSound();
#ifdef XENON
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82470DC0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void FreeBuffers();
    // XAudio packet completion callback: frees the packet slot and ends the sound after its last packet. Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82471A30 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void CALLBACK OnPacketComplete(LPCXAUDIOVOICEPACKETCALLBACK apData);
    void SubmitPacket(UInt32 auiPacket);
    // Refills the free packets from the stream; false while the voice is down or the disk is busy.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82471AD8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool RefillPackets();
    // Opens the sound (from the cache when it can), creates its XAudio voice and queues the first packet.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82470EC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool LoadVoice();
#endif

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3 GetPosition() { return vCurrentPosition; }

private:
    UInt32 uiSoundType;             // 00. Name src: OR PDB
    UInt32 dwCreationFlags;         // 04. Name src: OR PDB
    UInt32 dwBufferSize;            // 08. Name src: OR PDB
    UInt32 iSoundID;                // 0C. Name src: OR PDB
    UInt8 iCurrentVolume;           // 10. Name src: OR PDB
    UInt8 iBytesPerSample;          // 11. Name src: OR PDB
public:
    UInt8 pad12[2];                 // 12. Name src: inferred
private:
    SInt32 iDistance;               // 14. Name src: OR PDB
    SInt32 iCurrentBalance;         // 18. Name src: OR PDB
    UInt16 iDurationInMS;           // 1C. Name src: OR PDB
    SInt16 iPlayTime;                   // 1E. Name src: OR PDB
    NiPoint3 vCurrentPosition;  // 20. Name src: OR PDB
    float fBeginTime;  // 2C. Name src: OR PDB
    float fEndTime;  // 30. Name src: OR PDB
    UInt32 uiWeatherFlags;  // 34. Name src: OR PDB
    UInt32 iMaxDist;  // 38. Name src: OR PDB
    float frealVolume;  // 3C. Name src: OR PDB
    UInt32 iSamplesPerSecond;  // 40. Name src: OR PDB
    UInt16 iStaticAttenuation;  // 44. Name src: OR PDB
    UInt16 iSystemAttenuation;     // 46. Name src: OR PDB
    UInt16 iHeadroomAttenuation;  // 48. Name src: OR PDB
    bool bSilenced;  // 4A. Name src: OR PDB
    bool bFading;                    // 4B. Name src: OR PDB
    char* pName;  // 4C. Name src: OR PDB
#ifdef XENON  // XAudio voice state replaces the DirectSound buffers
    SoundStreamState kStreamState;  // 50. Name src: inferred
    void** ppPackets;  // E4. ucPacketCount XMemFree'd buffers. Name src: inferred
    UInt8* pPacketStates;  // E8. Per-packet state bytes (2 = free, 4 = last packet). Name src: inferred
    UInt8 ucPacketCount;  // EC. Name src: inferred
    bool bUnkED;  // ED. Name src: inferred
    UInt8 aUnkEE[2];  // EE. Name src: inferred
    UInt32 uiPacketSize;  // F0. Bytes per packet buffer. Name src: inferred
    UInt32 uiUnkF4;  // F4. Name src: inferred
    UInt32 uiUnkF8;  // F8. Name src: inferred
    UInt32 uiStreamPosition;  // FC. Next byte of the data chunk to read. Name src: inferred
    UInt32 uiFreePackets;  // 100. Name src: inferred
    X3DAUDIO_DISTANCE_CURVE* pVolumeCurve; // 104. Shared into kEmitter.pVolumeCurve. Name src: inferred
    XMAWAVEFORMAT kFormat;  // 108. Name src: inferred
    XALLOC_ATTRIBUTES kPacketAllocAttributes; // 128. Physical 4K write-combined. Name src: inferred
    IXAudioSourceVoice* pVoice;     // 12C. Name src: inferred
    UInt32 uiLoadRetries;  // 130. Load attempts put off while the disk is busy. Name src: inferred
    bool bPlaying;                  // 134. Set by Play, cleared by Pause/Stop. Name src: inferred
    bool bFinished;                 // 135. Set when the voice stops or DELETE_SOUND arrives; the audio thread then frees the sound. Name src: inferred
    bool bRestart;                  // 136. Audio thread restarts the voice and re-queues its packets. Name src: inferred
    bool bFromCache;  // 137. The single packet came from the sound cache. Name src: inferred
    bool bVoiceReady;               // 138. Gates GetVoiceState and the dying-voice flush. Name src: inferred
    bool bLoaded;                   // 139. Audio thread loads the sound while clear; PLAY waits on it. Name src: inferred
    UInt8 aUnk13A[2];  // 13A. Name src: inferred
    X3DAUDIO_DSP_SETTINGS kDSPSettings; // 13C. XDK struct: matrix new float[Src*Dst], Src 2 software stereo else 1, Dst 6. Name src: inferred
    UInt8 aUnk16C[0x30];  // 16C. Name src: inferred
    X3DAUDIO_EMITTER kEmitter;      // 19C. XDK x3daudio.h struct (pCone = &kCone). Name src: inferred
    X3DAUDIO_CONE kCone;            // 1F8. Name src: inferred
    UInt32 uiUnk218;  // 218. Size 0x21C. Name src: inferred
public:
#else
public:
    IDirectSoundBuffer* pDSBuffer;  // 50. Name src: inferred
    IDirectSound3DBuffer* pDS3DBuffer; // 54. Name src: inferred
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetBytesPerSample();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSoundType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetMaxDist();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetEndTime() { return fEndTime; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetBeginTime() { return fBeginTime; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetSystemAttenuation();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSamplesPerSecond();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFading() { return bFading; }
};

#include "Oblivion/Audio/TESGameSoundHandle.h"

#endif
