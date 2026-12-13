// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Audio/AudioManager.h).
#ifndef OBLIVION_AUDIO_AUDIOMANAGER_H
#define OBLIVION_AUDIO_AUDIOMANAGER_H

#include "OblivionVersion.h"
#ifdef VIBLIVION
#include "Port/AudioTypes.h"
#endif
#ifdef XENON
#include <x3daudio.h>
#endif

#if OBLIVION_VERSION < OBLIVION_1_1_425
// 1.0 keeps raw pointers in the moving-sound map (no NiPointer refcount, no garbage hand-off).
typedef NiAVObject* AudioMovingObjPtr;
#else
typedef NiPointer<NiAVObject> AudioMovingObjPtr;
#endif

// Whether sound is enabled.

// Enum src: OR PDB
// Type location src: inferred.
enum SND_MSG
{
    PLAY = 0,
    PAUSE = 1,
    STOP = 2,
    PLAY_AFTER = 3,
    STOP_AFTER = 4,
    MUTE = 5,
    UNMUTE = 6,
    FADE_OUT = 7,
    FADE_IN = 8,
    VOLUME_LEVELS_CHANGED = 9,
    FREE_IF_STOPPED = 10,
    SET_VOLUME = 11,
    SET_VOLUME_AS_FLOAT = 12,
    INCREASE_VOLUME_TO = 13,
    DECREASE_VOLUME_TO = 14,
    SET_FREQUENCY = 15,
    INCREASE_FREQUENCY_TO = 16,
    DECREASE_FREQUENCY_TO = 17,
    KILL_ALL_SOUNDS = 18,
    MUTE_ALL_SOUNDS = 19,
    SET_POS = 20,
    SET_STATIC_ATTENUATION = 21,
    SET_MIN_DISTANCE = 22,
    SET_MAX_DISTANCE = 23,
    SET_MIN_DISTANCE_EXACT = 24,
    SET_MAX_DISTANCE_EXACT = 25,
    ADD_SOUND_TO_LIST = 26,
    DELETE_SOUND = 27,
    REGISTER_MOVING_SOUND = 28,
    PURGE_MOVING_SOUNDS = 29,
    STOP_MOVING_SOUNDS = 30,
    KILL_ALL_VOICES = 31,
    KILL_ALL_REGIONSNDS = 32,
    KILL_ALL_OFTYPE = 33,
    MUTE_ALL_LOOPS = 34,
    UNMUTE_ALL_LOOPS = 35,
    FORCE_LOOP = 36,
    SET_SOUND_TYPE = 37,
    SET_WEATHER_TYPES = 38,
    PRECACHE_COMBAT_SOUNDS = 39,
    ENABLE_SOUND_CACHE = 40,
    CACHE_SIZE_CHANGED = 41,
    TERMINATE_THREAD = 42,
    ERROR_TOO_MANY_SOUNDS = 43,
    SET_UNDERWATER = 44,
};

#ifdef XENON
// Per-sound status the Xbox audio thread publishes for the game thread. Name src: inferred
// Type location src: inferred.
struct AudioSoundStatus
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    AudioSoundStatus(UInt32 auiID, float afVolume, UInt32 auiSoundType, UInt32 auiDuration)
    {
        fFrequency = 1.0f;
        fVolume = afVolume;
        bPlaying = false;
        uiDuration = auiDuration;
        uiSoundType = auiSoundType;
        uiID = auiID;
    }

    UInt32 uiID;          // 00. Name src: inferred
    float fFrequency;     // 04. Name src: inferred
    float fVolume;        // 08. Name src: inferred
    UInt32 uiSoundType;   // 0C. Name src: inferred
    UInt32 uiDuration;    // 10. Name src: inferred
    bool bPlaying;        // 14. Name src: inferred
};
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF3744 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern NiTPointerMap<UInt32, AudioSoundStatus*> kSoundStatusMap;
#endif

// Type location src: OR PDB.
// CLASS AudioManager. Name src: OR PDB
class AudioManager
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
#ifdef VIBLIVION
    typedef port::DSCaps DSCAPS;
#endif
    friend class ImpactMixer;
    friend int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd);
    friend void InitBinkSound();
    friend class Actor;
    friend class TESObjectREFR;
    // GLOBAL PC1.2.1 0x00B3C0EC XB1.2.1 0x82AF1686 PC1.2 0x00B3C0EC PC1.1 0x00AFFE78 PC1.0 0x00AE63E8 XB1.0 ?. Name src: OR PDB
    static bool bMainMenuMusic;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetMainMenuMusic(bool abMainMenuMusic) { bMainMenuMusic = abMainMenuMusic; }
private:
    // GLOBAL PC1.2.1 0x00B161B8 XB1.2.1 ? PC1.2 0x00B161B8 PC1.1 0x00AFFEBC PC1.0 0x00AE6438 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fUnderwaterFrequencyDelta;
    // GLOBAL PC1.2.1 0x00B16188 XB1.2.1 ? PC1.2 0x00B16188 PC1.1 0x00AFFEF0 PC1.0 0x00AE6460 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fMainMenuMusicVolume;
    // GLOBAL PC1.2.1 0x00B161C8 XB1.2.1 ? PC1.2 0x00B161C8 PC1.1 0x00AFFEB0 PC1.0 0x00AE648C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fDialogAttenuationMin;
    // GLOBAL PC1.2.1 0x00B161D0 XB1.2.1 ? PC1.2 0x00B161D0 PC1.1 0x00AFFF1C PC1.0 0x00AE6410 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fDialogAttenuationMax;
public:
    // GLOBAL PC1.2.1 0x00B161B0 XB1.2.1 ? PC1.2 0x00B161B0 PC1.1 0x00AFFEFC PC1.0 0x00AE646C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fDefaultVoiceVolume;
    // GLOBAL PC1.2.1 0x00B161A0 XB1.2.1 ? PC1.2 0x00B161A0 PC1.1 0x00AFFF0C PC1.0 0x00AE647C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fDefaultMusicVolume;
    // GLOBAL PC1.2.1 0x00B16190 XB1.2.1 ? PC1.2 0x00B16190 PC1.1 0x00AFFE84 PC1.0 0x00AE63FC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fDefaultMasterVolume;
    // GLOBAL PC1.2.1 0x00B16198 XB1.2.1 ? PC1.2 0x00B16198 PC1.1 0x00AFFE7C PC1.0 0x00AE63EC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fDefaultFootVolume;
    // GLOBAL PC1.2.1 0x00B161A8 XB1.2.1 ? PC1.2 0x00B161A8 PC1.1 0x00AFFED0 PC1.0 0x00AE6440 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fDefaultEffectsVolume;
private:
    // GLOBAL PC1.2.1 0x00B161D8 XB1.2.1 ? PC1.2 0x00B161D8 PC1.1 0x00AFFE98 PC1.0 0x00AE644C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fDSoundRolloffFactor;
    // GLOBAL PC1.2.1 0x00B161C0 XB1.2.1 ? PC1.2 0x00B161C0 PC1.1 0x00AFFEC8 PC1.0 0x00AE6418 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseSoundDebugInfo;
    // GLOBAL PC1.2.1 0x00B16178 XB1.2.1 0x82A75198 PC1.2 0x00B16178 PC1.1 0x00AFFF14 PC1.0 0x00AE6484 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bSoundEnabled;
    // GLOBAL PC1.2.1 0x00B16180 XB1.2.1 ? PC1.2 0x00B16180 PC1.1 0x00AFFEE4 PC1.0 0x00AE6454 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bMusicEnabled;
#if OBLIVION_VERSION < OBLIVION_1_1_425
    // GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 0x00AE6494 XB1.0 ?. Name src: EXE
    static SettingT<INISettingCollection> bUseSoftwareAudio3D;
#endif
public:
    // A queued sound message.
    // Type location src: OR PDB.
    // CLASS SoundMessage. Name src: OR PDB
    class SoundMessage
    {
        friend class AudioManager;
    public:
#if OBLIVION_VERSION < OBLIVION_1_1_425
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 INLINEE XB1.0 ?.
        SoundMessage(SND_MSG aeType, SInt32 aiID, SInt32 aiStart, SInt32 aiEnd, NiAVObject*)
            : msg(aeType), iID(aiID), iData(aiStart) { ipData2.iData = aiEnd; }
#else
        // FUNCTION PC1.2.1 0x006AA590 XB1.2.1 0x8246D980 PC1.2 0x006A9F50 PC1.1 0x00690B90 PC1.0 - XB1.0 -.
        SoundMessage(SND_MSG aeType, SInt32 aiID, SInt32 aiStart, SInt32 aiEnd, NiPointer<NiAVObject> aspObject);
#endif
#if OBLIVION_VERSION >= OBLIVION_1_1_425 // 1.1 change: the NiPointer member added a destructor.
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00690C50 PC1.0 - XB1.0 ? AudioManager::SoundMessage::~SoundMessage.
        ~SoundMessage() {}

#endif
    private:
        SND_MSG msg;                  // 00. Name src: OR PDB
        SInt32 iID;  // 04. Name src: OR PDB
        SInt32 iData;  // 08. Name src: OR PDB
        union
        {
            SInt32 iData;  // Name src: OR PDB
            void* pData;  // Name src: OR PDB
        } ipData2;                      // 0C. Name src: OR PDB
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    private:
        NiPointer<NiAVObject> spData; // 10. Name src: OR PDB
#endif
    };

    // FUNCTION PC1.2.1 0x006AC020 XB1.2.1 0x82468080 PC1.2 0x006ABA00 PC1.1 0x006927E0 PC1.0 0x006925E0 XB1.0 -.
    ~AudioManager();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8E80 XB1.2.1 0x8246D140 PC1.2 0x006A89F0 PC1.1 0x00690700 PC1.0 0x00690900 XB1.0 ?.
    bool GetMediaFileName(char* apOut, UInt16 ausType);

public:
    // Main menu music helpers.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8D50 XB1.2.1 ? PC1.2 0x006A88C0 PC1.1 0x00690520 PC1.0 0x00690720 XB1.0 ?.
    void MediaUnPause();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A9B40 XB1.2.1 ? PC1.2 0x006A9670 PC1.1 0x006916A0 PC1.0 0x006914D0 XB1.0 ?.
    void Mute();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8D00 XB1.2.1 ? PC1.2 0x006A8870 PC1.1 0x006904E0 PC1.0 0x006906D0 XB1.0 ?.
    void MediaPause();
#ifdef XENON
    // Adds a downloaded music file to a music type's list. Name unknown.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8246CEF0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Unk_8246CEF0(UInt32 auiType, const char* apPath);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8246CC98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void BuildMediaFileList();
    // Lifts the loading screen embargo and has the audio thread load the combat sounds. Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x824683E8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void EndAudioEmbargo();
#endif
#ifdef XENON
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    __forceinline bool IsPlaying(UInt32 aiID)
    {
        AudioSoundStatus* pStatus = 0;
        if (!kSoundStatusMap.GetAt(aiID, pStatus))
            return false;
        return pStatus && pStatus->bPlaying;
    }
#else
    bool IsPlaying(UInt32 aiID);
#endif
    // Whether a sound with this ID exists.
    bool IsValid(UInt32 aiID);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006ABA20 XB1.2.1 0x8246BB80 PC1.2 0x006AB3E0 PC1.1 0x00694940 PC1.0 0x00694670 XB1.0 ?.
    HRESULT SetVolumeF(UInt32 aiID, float NewVolume);
#ifdef XENON
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    HRESULT SetStaticAttenuation(UInt32 aiID, UInt16 aiNewAtt)
    {
        if (!(AudioManager::bSoundEnabled.uValue.b))
            return 0;
        UInt16 usAttenuation = aiNewAtt > 10000 ? 10000 : aiNewAtt;
        ComposeMessage(SET_STATIC_ATTENUATION, aiID, usAttenuation, 0, 0);
        return 0;
    }
#else
    HRESULT SetStaticAttenuation(UInt32 aiID, UInt16 aiNewAtt);
#endif
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESGameSound* GetTESGameSoundByID(UInt32 auiID);
public:
#ifdef XENON
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    __forceinline UInt16 GetDuration(UInt32 aiID)
    {
        AudioSoundStatus* pStatus = 0;
        kSoundStatusMap.GetAt(aiID, pStatus);
        return pStatus ? pStatus->uiDuration : 0;
    }
#else
    UInt16 GetDuration(UInt32 aiID);
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006ACBF0 XB1.2.1 ? PC1.2 0x006AC5D0 PC1.1 0x006953C0 PC1.0 0x00695000 XB1.0 ?.
    HRESULT SetSoundPosition(UInt32 aiID, float x, float y, float z);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006AB540 XB1.2.1 0x8246BA88 PC1.2 0x006AAF00 PC1.1 0x00694480 PC1.0 0x00694210 XB1.0 ?.
    HRESULT Play(UInt32 soundID, bool abLoop);
    // The play-flags overload; SInt32 keeps the loop overload above the exact match for UInt32 callers.
#ifdef XENON
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    HRESULT Play(UInt32 aiID, SInt32 aiPlayFlags)
    {
        if (AudioManager::bSoundEnabled.uValue.b)
            ComposeMessage(PLAY, aiID, 0, 0, 0);
        return 0;
    }
#else
    HRESULT Play(UInt32 aiID, SInt32 aiPlayFlags);
#endif
    // Plays a sound by editor ID.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006ADE50 XB1.2.1 0x82468A08 PC1.2 0x006AD830 PC1.1 0x006954E0 PC1.0 0x00695190 XB1.0 ?.
    TESGameSoundHandle* GetSoundHandleByEditorName(const char* editorID, UInt32 flags, bool abNewInstance);
    // Plays a sound by form ID.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006AE0A0 XB1.2.1 0x82468560 PC1.2 0x006ADA80 PC1.1 0x00695710 PC1.0 0x006953C0 XB1.0 ?.
    TESGameSoundHandle* GetSoundHandle(UInt32 aiID, UInt32 aiSoundType, bool abAllowCopy);
    // Plays a sound file.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006AE370 XB1.2.1 0x82468870 PC1.2 0x006ADD50 PC1.1 0x006959E0 PC1.0 0x00695690 XB1.0 ?.
    TESGameSoundHandle* GetSoundHandle(char* apFileName, UInt32 aiSoundType, UInt32 aiID, float afDuration);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006ACC50 XB1.2.1 0x82468D48 PC1.2 0x006AC630 PC1.1 0x00695420 PC1.0 0x006950D0 XB1.0 ?.
    void SetMinMaxDistanceExact(UInt32 soundID, float minDistance, float maxDistance);
    // Creates the sound object of a sound file; returns 0 on success.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006AC610 XB1.2.1 0x82469B40 PC1.2 0x006ABFF0 PC1.1 0x00692C20 PC1.0 0x00692A10 XB1.0 ?.
    HRESULT CreateTESGameSound(TESGameSound** apSnd, char* apFileName, UInt32 aiSoundType, UInt32 aiID);
    // Replaces a directory path by a random file of that directory.
#ifdef XENON // the Xbox body takes apPath in r3: no this
    static
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A9CD0 XB1.2.1 0x822673E8 PC1.2 0x006A9800 PC1.1 0x00691A70 PC1.0 0x00691830 XB1.0 ?.
    bool PickRandomFilename(char* apPath);
#ifdef XENON
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82267568 PC1.2 - PC1.1 - PC1.0 - XB1.0 -.
    bool PickSmallestFilename(char* apPath);
#endif
    // Decodes an MP3 voice file into a new DirectSound buffer.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A9E00 XB1.2.1 - PC1.2 0x006A9930 PC1.1 0x006921F0 PC1.0 0x00691FD0 XB1.0 -.
    UInt16 FillBufferFromMp3File(void* apBuffer, char* apPath, UInt32 auiFlags);
    // Loads a PCM wav file into a new DirectSound buffer; returns its duration.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006AABD0 XB1.2.1 - PC1.2 0x006AA590 PC1.1 0x00691CC0 PC1.0 0x00691A80 XB1.0 -.
    UInt16 FillBufferFromWavFile(void** appBuffer, char* apFileName, UInt32 aiSoundType, void* apDescOut);
    // Volume of a sound; 0 without one.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006ABAC0 XB1.2.1 ? PC1.2 0x006AB480 PC1.1 0x006949E0 PC1.0 0x00694710 XB1.0 ?.
    float GetVolume(UInt32 aiID);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006AC3E0 XB1.2.1 0x82468DF0 PC1.2 0x006ABDC0 PC1.1 0x00692C00 PC1.0 0x006929E0 XB1.0 ?.
    void RegisterMovingSound(SInt32 aiSoundID, TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006AA980 XB1.2.1 0x82468E60 PC1.2 0x006AA340 PC1.1 0x00691A30 PC1.0 0x00691810 XB1.0 ?.
    void RegisterMovingSound(SInt32 aiID, NiAVObject* apObj);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006AC3D0 XB1.2.1 0x82469D88 PC1.2 0x006ABDB0 PC1.1 0x00692BF0 PC1.0 0x006929D0 XB1.0 ?.
    void KillAllVoices();
#ifdef XENON
    // Queues a message for the audio thread under the message lock. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82468458 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void ComposeMessage(SND_MSG aeType, SInt32 aiID, SInt32 aiStart, SInt32 aiEnd, NiPointer<NiAVObject> aspObject);
    // Audio thread: replaces the status record the game thread takes for a sound. Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8246CAD0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void PostSoundStatus(UInt32 auiID, AudioSoundStatus akStatus, AudioManager* apManager);
    // The audio thread: owns the sound list, runs the posted sound messages and updates every sound.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82469DD8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static DWORD WINAPI AudioUpdateThreadProc(void* apAudioManager);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void SetAudioEmbargo(bool abEmbargo) { bAudioEmbargo = abEmbargo; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool GetAudioReading() const { return bAudioReading; }
#endif
#ifdef XENON
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    HRESULT Stop(UInt32 aiID)
    {
        if (AudioManager::bSoundEnabled.uValue.b)
            ComposeMessage(STOP, aiID, 0, 0, 0);
        return 0;
    }
    // Pauses the sound with an ID.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    HRESULT Pause(UInt32 aiID)
    {
        if (AudioManager::bSoundEnabled.uValue.b)
            ComposeMessage(PAUSE, aiID, 0, 0, 0);
        return 0;
    }
#else
    HRESULT Stop(UInt32 aiID);
    // Pauses the sound with an ID.
    HRESULT Pause(UInt32 aiID);
#endif
    // Queues a fade message for a sound.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006AB8D0 XB1.2.1 0x8246BB08 PC1.2 0x006AB290 PC1.1 0x006947F0 PC1.0 0x00694560 XB1.0 ?.
    void FadeOver(UInt32 aiID, bool abFadeIn, UInt32 auiDuration);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006AC330 XB1.2.1 0x82469C38 PC1.2 0x006ABD10 PC1.1 0x00692B10 PC1.0 0x006928F0 XB1.0 ?.
    void KillAllOfType(UInt32 flags);
    // Kills every sound of type 0x1000.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006AC3C0 XB1.2.1 ? PC1.2 0x006ABDA0 PC1.1 0x00692BE0 PC1.0 0x006929C0 XB1.0 ?.
    void KillAllRegionSounds();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A9AA0 XB1.2.1 ? PC1.2 0x006A95D0 PC1.1 0x006915F0 PC1.0 0x00691420 XB1.0 ?.
    void UnMuteAllLoops();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A9A10 XB1.2.1 ? PC1.2 0x006A9540 PC1.1 0x00691540 PC1.0 0x00691370 XB1.0 ?.
    void MuteAllLoops();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006AE720 XB1.2.1 0x8246CBC0 PC1.2 0x006AE100 PC1.1 0x00695DA0 PC1.0 0x00695A50 XB1.0 ?.
    void SetUnderwaterSounds(bool abUnderwater);
    // Sets the listener facing; the top vector is always up.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8E40 XB1.2.1 ? PC1.2 0x006A89B0 PC1.1 0x006906C0 PC1.0 0x006908C0 XB1.0 ?.
    HRESULT SetListenerOrientation(float afX, float afY, float afZ);
private:
    // Playing sound with an ID.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006AB130 XB1.2.1 ? PC1.2 0x006AAAF0 PC1.1 0x00692FF0 PC1.0 0x00692DD0 XB1.0 ?.
    TESGameSound* GetTESGameSound(UInt32 aiID);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A9C00 XB1.2.1 ? PC1.2 0x006A9730 PC1.1 0x00691760 PC1.0 0x00691590 XB1.0 ?.
    void UnMute();
    // Removes a sound from the map.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006AA9C0 XB1.2.1 ? PC1.2 0x006AA380 PC1.1 - PC1.0 - XB1.0 ?.
    HRESULT DeleteTESGameSound(TESGameSound** apSound);
private:
    // Moves the sounds attached to nodes to their nodes.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006AA730 XB1.2.1 0x8246BBE8 PC1.2 0x006AA0F0 PC1.1 0x00691830 PC1.0 0x00691660 XB1.0 ?.
    void UpdateSoundPositions();
public:
    HRESULT UpdateAudio(bool abIsInMenuMode, bool abDialogMenu);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006AC420 XB1.2.1 0x82468ED0 PC1.2 0x006ABE00 PC1.1 0x00694FC0 PC1.0 0x00694D00 XB1.0 ?.
    void StopMovingSounds(TESObjectREFR* apRef, float afFadeSeconds);
    // Opens the main menu music.
    bool MediaOpen(UInt16 aiMusicType, char* apFileName, bool bForce);
    void MediaPlay();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006AC9F0 XB1.2.1 ? PC1.2 0x006AC3D0 PC1.1 0x006951B0 PC1.0 0x00694E50 XB1.0 ?.
    HRESULT DeleteTESGameSound(UInt32 aiID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006AC210 XB1.2.1 ? PC1.2 0x006ABBF0 PC1.1 0x006929B0 PC1.0 0x006927B0 XB1.0 ?.
    void PurgeMovingSounds();
#ifdef XENON
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    __forceinline HRESULT SetFrequency(UInt32 aiID, float NewFrequency)
    {
        if (AudioManager::bSoundEnabled.uValue.b)
            ComposeMessage(SET_FREQUENCY, aiID, (SInt32)(NewFrequency * 1000.0f), 0, 0);
        return 0;
    }
#else
    HRESULT SetFrequency(UInt32 aiID, float NewFrequency);
#endif
#ifdef XENON
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    HRESULT PlayAfter(UInt32 aiID, UInt32 aiDelay, SInt32 aiPlayFlags)
    {
        if (AudioManager::bSoundEnabled.uValue.b)
            ComposeMessage(PLAY_AFTER, aiID, GetTickCount() + aiDelay, 0, 0);
        return 0;
    }
#else
    HRESULT PlayAfter(UInt32 aiID, UInt32 aiDelay, SInt32 aiPlayFlags);
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8E10 XB1.2.1 ? PC1.2 0x006A8980 PC1.1 0x00690690 PC1.0 0x006908A0 XB1.0 ?.
    HRESULT SetListenerPosition(float afX, float afY, float afZ);
    // Fades out the music.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006ACD10 XB1.2.1 0x8246C1F0 PC1.2 0x006AC6F0 PC1.1 0x006932E0 PC1.0 0x006930B0 XB1.0 ?.
    void MediaQueue(UInt16 aiMusicType, UInt16 aiTransitionType, float afvolume);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8E00 XB1.2.1 ? PC1.2 0x006A8970 PC1.1 0x006905C0 PC1.0 0x006907D0 XB1.0 ?.
    float MediaGetVolume();
    void MediaSetVolume(float volumeIn, bool abUpdate);
    // Applies the volume settings.
#ifdef XENON
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    __forceinline void VolumeChanged()
    {
        if (AudioManager::bSoundEnabled.uValue.b)
            ComposeMessage(VOLUME_LEVELS_CHANGED, 0, 0, 0, 0);
    }
#else
    void VolumeChanged();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A8DB0 XB1.2.1 - PC1.2 0x006A8920 PC1.1 0x00690570 PC1.0 0x00690780 XB1.0 -.
    void MediaStop();
    // Stops and releases the music filter graph.
    void MediaClose();
    // Creates and starts the sound of a sound form.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006AE4B0 XB1.2.1 0x82469798 PC1.2 0x006ADE90 PC1.1 0x00695B10 PC1.0 0x006957C0 XB1.0 ?.
    TESGameSoundHandle* SpawnSoundReference(NiPoint3 aLoc, TESSound* apBaseSound, UInt32 aiID, bool aballowCopy,
        bool abAmbient);
private:
    // Registers a sound under an id, stopping a different sound already there.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006ACCA0 XB1.2.1 ? PC1.2 0x006AC680 PC1.1 0x00695470 PC1.0 0x00695120 XB1.0 ?.
    TESGameSound* AddTESGameSound(TESGameSound* apSnd, UInt32 aiID);
public:
    // Draws the audio debug text page.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A9110 XB1.2.1 - PC1.2 0x006A8C40 PC1.1 0x00690CE0 PC1.0 0x00690B00 XB1.0 -.
    static void DisplayDebugText(AudioManager* apManager, SInt32 aiLineHeight, SInt32* apLeftY, SInt32* apRightY);
    // Updates the music each frame.
    void MediaUpdate();

#if OBLIVION_VERSION < OBLIVION_1_1_425
    // 1.0.228 layout. No media-file list, streaming thread, message lock or region sound lists yet;
    // the DirectShow pointers sit after the music volumes.
    IDirectSound8* pDirectSound;    // 000. Name src: inferred
    IDirectSoundBuffer* pPrimaryBuffer; // 004. Name src: inferred
    DSCAPS kCaps;                   // 008. Name src: inferred
private:
    bool bMute;                     // 068. Name src: OR PDB
    bool bAudioEmbargo;             // 069 Location src: inferred (unconfirmed in 1.0). Name src: OR PDB
    bool bAudioReading;             // 06A Location src: inferred (unconfirmed in 1.0). Name src: OR PDB
    SInt32 iAudioFlags;             // 06C. Name src: OR PDB
    UInt16 iMediaType;              // 070. Name src: OR PDB
    NiPoint3 vListenerPosition;     // 074. Name src: OR PDB
    NiPoint3 vListenerOrientationFront; // 080. Name src: OR PDB
    NiPoint3 vListenerOrientationTop;   // 08C. Name src: OR PDB
    TESGameSoundHandle* pMediaHandle; // 098 Location src: inferred (unconfirmed in 1.0). Name src: OR PDB
    SInt32 iNextID;                 // 09C. Name src: OR PDB
    UInt32 uiLastUpdateTime;        // 0A0. Name src: OR PDB
    UInt32 uiLastPositionUpdate;    // 0A4. Name src: OR PDB
    bool bMenuMode;                 // 0A8. Name src: OR PDB
    float fMasterVolume;            // 0AC. Name src: OR PDB
    float fFootVolume;              // 0B0. Name src: OR PDB
    float fVoiceVolume;             // 0B4. Name src: OR PDB
    float fEffectsVolume;           // 0B8. Name src: OR PDB
    bool bIsUnderwater;             // 0BC. Name src: OR PDB
    UInt32 iLastRegionUpdate; // 0C0. Name src: OR PDB
    UInt32 iMediaFlags;             // 0C4. Name src: OR PDB
    char mediaQueuedFilename[260];  // 0C8. Name src: OR PDB
    char mediaFilename[260];        // 1CC. Name src: OR PDB
    UInt32 startQueueTime;          // 2D0. Name src: OR PDB
    UInt32 stopQueueTime;           // 2D4. Name src: OR PDB
    float fCurrentMusicVolume;      // 2D8. Name src: OR PDB
    float queuedVolume;             // 2DC. Name src: OR PDB
    float fMusicVolume;             // 2E0. Name src: OR PDB
public:
    IGraphBuilder* pGraphBuilder;   // 2E4. Name src: inferred
    IBasicAudio* pBasicAudio;       // 2E8. Name src: inferred
private:
    UInt16 iQueuedMusicType;        // 2EC Location src: inferred (unconfirmed in 1.0). Name src: OR PDB
    NiTPointerMap<int, TESGameSound*>* pSoundList; // 2F0. Name src: OR PDB
    NiTPointerMap<int, AudioMovingObjPtr>* pMovingRefrList; // 2F4. Name src: OR PDB
    NiTPointerList<SoundMessage*>* pMessages; // 2F8. Name src: OR PDB
    NiTList<unsigned int>* pKillList; // 2FC. Name src: OR PDB
public:
    IDirectSound3DListener* pListener; // 300. Name src: inferred
private:
    TESGameSoundHandle* pUnderwaterSound; // 304. Name src: OR PDB
#elif defined(XENON)
    // Xbox 360 layout, from the Xbox ctor.
    // 008-0F7 is XAudio engine state not yet recovered.
    // CLASS AudioManager::MediaFileEntry. Name src: OR PDB
    struct MediaFileEntry;
    BSSimpleList<MediaFileEntry*> pMediaFileList;     // 000 Name src: OR PDB
    UInt8 aXAudioState[0x30];       // 008 XAudio voices; layout not recovered. Name src: inferred
    X3DAUDIO_LISTENER kListener;    // 038. Passed by value to the per-sound 3D update. Name src: inferred
    UInt8 aXAudioState2[0x7C];  // 068. Name src: inferred
    X3DAUDIO_HANDLE kX3DInstance;   // 0E4. X3DAudioCalculate instance. Name src: inferred
private:
    TESGameSoundHandle* pMediaHandle; // 0F8. Name src: OR PDB
    NiPoint3 vListenerPosition;     // 0FC. Name src: OR PDB
    NiPoint3 vListenerOrientationFront; // 108. Name src: OR PDB
    NiPoint3 vListenerOrientationTop;   // 114. Name src: OR PDB
    bool bMute;                     // 120. Name src: OR PDB
    bool bIsUnderwater;             // 121. Name src: OR PDB
    bool bMenuMode;                 // 122. Name src: OR PDB
    bool bAudioEmbargo;             // 123. Name src: OR PDB
    bool bAudioReading;             // 124. Name src: OR PDB
    SInt32 iAudioFlags;             // 128. Name src: OR PDB
    UInt16 iMediaType;              // 12C. Name src: OR PDB
    SInt32 iNextID;                 // 130. Name src: OR PDB
    float fMasterVolume;            // 134. Name src: OR PDB
    float fFootVolume;              // 138. Name src: OR PDB
    float fVoiceVolume;             // 13C. Name src: OR PDB
    float fEffectsVolume;           // 140. Name src: OR PDB
    UInt32 iLastRegionUpdate; // 144. Name src: OR PDB
    UInt32 uiLastUpdateTime;        // 148. Name src: OR PDB
    UInt32 uiLastPositionUpdate;    // 14C. Name src: OR PDB
    void* m_hAudioStreamThread;     // 150. Name src: OR PDB
    BSCriticalSection* pMessageCritSection; // 154. Name src: OR PDB
    UInt32 iMediaFlags;             // 158. Name src: OR PDB
    char mediaQueuedFilename[260];  // 15C. Name src: OR PDB
    char mediaFilename[260];        // 260. Name src: OR PDB
    UInt32 startQueueTime;          // 364. Name src: OR PDB
    UInt32 stopQueueTime;           // 368. Name src: OR PDB
    float fCurrentMusicVolume;      // 36C. Name src: OR PDB
    float queuedVolume;             // 370. Name src: OR PDB
    float fMusicVolume;             // 374. Name src: OR PDB
    UInt16 iQueuedMusicType;        // 378. Name src: OR PDB
    NiTPointerMap<int, TESGameSound*>* pSoundList; // 37C. Name src: OR PDB
    NiTPointerMap<int, AudioMovingObjPtr>* pMovingRefrList; // 380. Name src: OR PDB
    NiTPointerList<SoundMessage*>* pMessages[2];  // 384. posted / being processed. Name src: OR PDB
    NiTList<unsigned int>* pActiveRegionSoundList[2]; // 38C. Name src: OR PDB
    SInt32 iActiveRegionListIndex;  // 394. Name src: OR PDB
    bool bRegionListUpdate;         // 398. Name src: OR PDB
    SInt32 iMessageListIndex;       // 39C. Name src: OR PDB
    NiTList<unsigned int>* pKillList; // 3A0. Name src: OR PDB
    TESGameSoundHandle* pUnderwaterSound; // 3A4. Name src: OR PDB
#else
    // CLASS AudioManager::MediaFileEntry. Name src: OR PDB
    struct MediaFileEntry;
    BSSimpleList<MediaFileEntry*> pMediaFileList;     // 000 Name src: OR PDB
    IDirectSound8* pDirectSound;  // 008. Name src: inferred
    IDirectSoundBuffer* pPrimaryBuffer;  // 00C. Name src: inferred
    DSCAPS kCaps;  // 010. Name src: inferred
    IGraphBuilder* pGraphBuilder;  // 070. Name src: inferred
    IBasicAudio* pBasicAudio;  // 074. Name src: inferred
    IDirectSound3DListener* pListener;  // 078. Name src: inferred
private:
    TESGameSoundHandle* pMediaHandle; // 07C. Name src: OR PDB
    NiPoint3 vListenerPosition;     // 080 _D3DVECTOR. Name src: OR PDB
    NiPoint3 vListenerOrientationFront; // 08C. Name src: OR PDB
    NiPoint3 vListenerOrientationTop;   // 098. Name src: OR PDB
    bool bMute;                     // 0A4. Name src: OR PDB
    bool bIsUnderwater;             // 0A5. Name src: OR PDB
    bool bMenuMode;                 // 0A6. Name src: OR PDB
    bool bAudioEmbargo;             // 0A7. Name src: OR PDB
    bool bAudioReading;             // 0A8. Name src: OR PDB
    SInt32 iAudioFlags;             // 0AC. Name src: OR PDB
    UInt16 iMediaType;              // 0B0. Name src: OR PDB
    SInt32 iNextID;                 // 0B4. Name src: OR PDB
    float fMasterVolume;            // 0B8. Name src: OR PDB
    float fFootVolume;              // 0BC. Name src: OR PDB
    float fVoiceVolume;             // 0C0. Name src: OR PDB
    float fEffectsVolume;           // 0C4. Name src: OR PDB
    UInt32 iLastRegionUpdate; // 0C8. Name src: OR PDB
    UInt32 uiLastUpdateTime;        // 0CC. Name src: OR PDB
    UInt32 uiLastPositionUpdate;    // 0D0. Name src: OR PDB
    void* m_hAudioStreamThread;     // 0D4. Name src: OR PDB
    BSCriticalSection* pMessageCritSection; // 0D8. Name src: OR PDB
    UInt32 iMediaFlags;             // 0DC. Name src: OR PDB
    char mediaQueuedFilename[260];  // 0E0. Name src: OR PDB
    char mediaFilename[260];        // 1E4. Name src: OR PDB
    UInt32 startQueueTime;          // 2E8. Name src: OR PDB
    UInt32 stopQueueTime;           // 2EC. Name src: OR PDB
    float fCurrentMusicVolume;      // 2F0. Name src: OR PDB
    float queuedVolume;             // 2F4. Name src: OR PDB
    float fMusicVolume;             // 2F8. Name src: OR PDB
    UInt16 iQueuedMusicType;        // 2FC. Name src: OR PDB
    NiTPointerMap<int, TESGameSound*>* pSoundList; // 300. Name src: OR PDB
    NiTPointerMap<int, AudioMovingObjPtr>* pMovingRefrList; // 304. Name src: OR PDB
    NiTPointerList<SoundMessage*>* pMessages; // 308. Name src: OR PDB
    NiTList<unsigned int>* pActiveRegionSoundList[2]; // 30C. Name src: OR PDB
    SInt32 iActiveRegionListIndex;  // 314. Name src: OR PDB
    bool bRegionListUpdate;         // 318. Name src: OR PDB
    SInt32 iMessageListIndex;       // 31C. Name src: OR PDB
    NiTList<unsigned int>* pKillList; // 320. Name src: OR PDB
    TESGameSoundHandle* pUnderwaterSound;  // 324. AMBUnderwaterLP. Name src: OR PDB
#endif

public:
    // FUNCTION PC1.2.1 0x006ABC80 XB1.2.1 0x82467C98 PC1.2 0x006AB660 PC1.1 0x00694BE0 PC1.0 0x00694910 XB1.0 -.
    AudioManager(void* hWnd);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetEffectsVolume() { return fEffectsVolume; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEffectsVolume(float aEffectsVolume);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetFootVolume() { return fFootVolume; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFootVolume(float aFootVolume);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetMasterVolume() { return fMasterVolume; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMasterVolume(float aMasterVolume);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetVoiceVolume() { return fVoiceVolume; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetVoiceVolume(float aVoiceVolume);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsUnderwater() { return bIsUnderwater; }
};

#if OBLIVION_VERSION >= OBLIVION_1_1_425
// FUNCTION PC1.2.1 0x006AA590 XB1.2.1 0x8246D980 PC1.2 0x006A9F50 PC1.1 0x00690B90 PC1.0 - XB1.0 -.
inline AudioManager::SoundMessage::SoundMessage(SND_MSG aeType, SInt32 aiID, SInt32 aiStart, SInt32 aiEnd, NiPointer<NiAVObject> aspObject)
{
    msg = aeType;
    iID = aiID;
    iData = aiStart;
    ipData2.iData = aiEnd;
    spData = aspObject;
}
#endif

#ifdef XENON
#include "Oblivion/Audio/TESGameSoundHandle.h"
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline HRESULT TESGameSoundHandle::Play(bool abLoopPlayback)
{
    if (TESGameSoundHandle::m_pAudioManager)
        return TESGameSoundHandle::m_pAudioManager->Play(m_iSoundID, abLoopPlayback);
    return 0x80004005;
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline HRESULT TESGameSoundHandle::SetVolume(float aiNewVolume)
{
    if (TESGameSoundHandle::m_pAudioManager)
        return TESGameSoundHandle::m_pAudioManager->SetVolumeF(m_iSoundID, aiNewVolume);
    return 0x80004005;
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline bool TESGameSoundHandle::IsValid()
{
    return TESGameSoundHandle::m_pAudioManager ? TESGameSoundHandle::m_pAudioManager->IsValid(m_iSoundID) : false;
}
#include "TESShared/TESDataHandler.h"
#include "Oblivion/Interface/Interface.h"
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline TESGameSoundHandle::~TESGameSoundHandle()
{
    if (pDataHandler && !pDataHandler->GetClearingData() && Interface::IsSoundHandle(this))
    {
        Interface::HideText();
        Interface::SetSoundHandle(0);
    }
}
#endif

#endif
