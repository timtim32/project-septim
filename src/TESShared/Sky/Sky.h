// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/Sky.h).
#ifndef GAME_SKY_H
#define GAME_SKY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESWeather.h"
#include "Types.h"

class TESWeather;
class TESClimate;

class NiDirectionalLight;
class BSFogProperty;
class NiAVObject;
class NiTexturingProperty;

#include "TESShared/Sky/SkyTextureManager.h"
// A sound of the sky: its handle, the weather it belongs to, its kind (1 rain, 3 random thunder), the next time
// a random sound may play and the kill flag.
// Type location src: FNV PDB.
// CLASS SkySound. Name src: OR PDB
class SkySound
{
public:
    class TESGameSoundHandle* pHandle;  // 00. Name src: OR PDB
    const class TESWeather* pWeather;   // 04. Name src: OR PDB
    TESWeather::SoundType eSoundType;   // 08. Name src: OR PDB
private:
    union
    {
        UInt32 uiData;                  // 0C. Name src: OR PDB
        struct
        {
            UInt32 uiNextCheck : 31;    // GetNextCheck. Name src: inferred
            UInt32 bFlaggedToBeKilled : 1; // IsFlaggedToBeKilled. Name src: inferred
        };
    };
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SkySound(TESGameSoundHandle* apHandle, const TESWeather* apWeather, TESWeather::SoundType aeType) : pHandle(apHandle), pWeather(apWeather), eSoundType(aeType), uiData(0) {}
    // Whether the check time passed; if so the next check is due after aiAdd ms. Name src: OR PDB
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0053FD20 XB1.2.1 0x82293C68 PC1.2 0x0053FD90 PC1.1 0x005343E0 PC1.0 0x00534AB0 XB1.0 ?.
    bool HandleCheckTime(SInt32 aiInterval);
    // Keeps the sound playing at a volume. Name src: OR PDB
    // Name src: OR PDB. Args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00540600 XB1.2.1 0x822972B8 PC1.2 0x00540670 PC1.1 0x00534560 PC1.0 0x00534C30 XB1.0 ?.
    void Play(float afVol);
    // Thunder sounds currently playing.
    // GLOBAL PC1.2.1 0x00B365C0 XB1.2.1 ? PC1.2 0x00B365C0 PC1.1 0x00AF5680 PC1.0 0x00ADC8B8 XB1.0 ?. Name src: OR PDB
    static UInt8 ucThunderCount;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNextCheck() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNextCheck(UInt32 auiTime);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFlaggedToBeKilled() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void FlagToKill();
};

// Type location src: OR PDB.
// CLASS Sky. Name src: EXE
class Sky
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class Main;
    friend void LoadSkyLayerTexture(NiAVObject* apLayer, const TESTexture* apTexture, void* apCallback, bool abHide);
    friend class TESWaterSystem;
    friend class Actor;
    friend class Atmosphere;
    friend class AudioManager;
    friend class Clouds;
    friend class Moon;
    friend class Precipitation;
    friend class Script;
    friend class Stars;
    friend class Sun;
    friend class SunDamageEffect;
    friend class TESObjectDOOR;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00541790 XB1.2.1 0x82294E88 PC1.2 0x00541800 PC1.1 0x005351C0 PC1.0 0x00535850 XB1.0 ?.
    static void ChangeObjectColor(NiNode* apNode, NiColor* apColors, bool abAdd);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float* GetFogDistances() const { return fFogDistances; }
    // Up to four weather colors and their blend weights.
    // Type location src: inferred.
    // CLASS Sky::COLOR_BLEND. Name src: OR PDB
    struct COLOR_BLEND
    {
        UInt32 uiRGBVal[4];             // 00. Name src: OR PDB
        float fBlend[4];                // 10. Name src: OR PDB
    };

private:
    // GLOBAL PC1.2.1 0x00B36668 XB1.2.1 ? PC1.2 0x00B36668 PC1.1 0x00AF5690 PC1.0 0x00ADC8C8 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fDaytimeColorExtension;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum SKY_MODE
    {
        SM_NONE = 0,
        SM_INTERIOR = 1,
        SM_FAKEEXTERIOR = 2,
        SM_FULL = 3,
        SM_COUNT = 4,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum FogDistance
    {
        FOG_NEAR = 0,
        FOG_FAR = 1,
        FOG_NUM_DISTANCES = 2,
    };
private:
    // FUNCTION PC1.2.1 0x00540FD0 XB1.2.1 0x82293D38 PC1.2 0x00541040 PC1.1 0x00535E90 PC1.0 0x00536520 XB1.0 ?.
    Sky();
    // FUNCTION PC1.2.1 0x0053FD70 XB1.2.1 0x82293F40 PC1.2 0x0053FDE0 PC1.1 0x00534E50 PC1.0 0x005354E0 XB1.0 ?.
    virtual ~Sky();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0053FB50 XB1.2.1 ? PC1.2 0x0053FBC0 PC1.1 0x00534450 PC1.0 0x00534B20 XB1.0 ?.
    class NiFogProperty* GetFog() const;
    // Inlined; no PC body.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetIsUnderwater() const;
    // Returns the sky, creating it if needed.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00542EA0 XB1.2.1 0x82293CD8 PC1.2 0x00542F10 PC1.1 0x00537420 PC1.0 0x00537AB0 XB1.0 ?.
    static Sky* GetInstance();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00542260 XB1.2.1 0x82296498 PC1.2 0x005422D0 PC1.1 0x00535570 PC1.0 0x00535C00 XB1.0 ?.
    void ForceWeather(TESWeather* apWeather, bool abOverride);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00543BB0 XB1.2.1 0x8215EE10 PC1.2 0x00543C20 PC1.1 0x00538170 PC1.0 0x00538800 XB1.0 ?.
    void SetMode(Sky::SKY_MODE aeNewMode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00543510 XB1.2.1 0x82297750 PC1.2 0x00543580 PC1.1 0x00537ED0 PC1.0 0x00538560 XB1.0 ?.
    void ReloadAllTextures();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00542B50 XB1.2.1 0x822974D0 PC1.2 0x00542BC0 PC1.1 0x00535AE0 PC1.0 0x00536170 XB1.0 ?.
    void UnloadAllTextures();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00543200 XB1.2.1 0x82296058 PC1.2 0x00543270 PC1.1 0x00537C00 PC1.0 0x00538290 XB1.0 ?.
    void SetCurrentClimate(TESClimate* apClimate, bool abForce);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00499140 XB1.2.1 0x821CD4F0 PC1.2 0x00499010 PC1.1 0x00491850 PC1.0 0x00491B60 XB1.0 ?.
    float GetSunriseBegin();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00499200 XB1.2.1 0x821CD550 PC1.2 0x004990D0 PC1.1 0x00491940 PC1.0 0x00491C50 XB1.0 ?.
    float GetSunsetEnd();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0053FC90 XB1.2.1 0x82298A28 PC1.2 0x0053FD00 PC1.1 0x00534350 PC1.0 0x00534A20 XB1.0 ?.
    float GetEndSunsetColors();
    // End of the sunrise colours in game hours.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00499180 XB1.2.1 0x821CD490 PC1.2 0x00499050 PC1.1 0x004918A0 PC1.0 0x00491BB0 XB1.0 ?.
    float GetSunriseEnd();
    // Start of the sunset colours in game hours.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004991C0 XB1.2.1 0x821CD5B0 PC1.2 0x00499090 PC1.1 0x004918F0 PC1.0 0x00491C00 XB1.0 ?.
    float GetSunsetBegin();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0053FC10 XB1.2.1 0x82298AC0 PC1.2 0x0053FC80 PC1.1 0x005342C0 PC1.0 0x00534990 XB1.0 ?.
    float GetBeginSunriseColors();
    // Recomputes the fog distances for the time of the day.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00541DD0 XB1.2.1 0x82295740 PC1.2 0x00541E40 PC1.1 0x00536A60 PC1.0 0x005370F0 XB1.0 ?.
    void UpdateFog();
    // Advances the weather transition timer and refreshes the sky objects.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00543A00 XB1.2.1 0x82298030 PC1.2 0x00543A70 PC1.1 0x005379B0 PC1.0 0x00538040 XB1.0 ?.
    void UpdateInterior(float afSecondsPassed);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00542F20 XB1.2.1 0x822947A0 PC1.2 0x00542F90 PC1.1 0x00537490 PC1.0 0x00537B20 XB1.0 ?.
    void Update(float afSecondsPassed);
    // Recomputes the sky colours for the time of the day.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005418F0 XB1.2.1 0x82295050 PC1.2 0x00541960 PC1.1 0x00536550 PC1.0 0x00536BE0 XB1.0 ?.
    void UpdateColors();
    // Blends four colors of the current weather into a float color.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005400E0 XB1.2.1 0x82295D90 PC1.2 0x00540150 PC1.1 0x00535320 PC1.0 0x005359B0 XB1.0 ?.
    void SetColor(NiColor& aColor, COLOR_BLEND* apColorBlend, float afAddFlash) const;
    // Shows or hides the sun glare node.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00542E40 XB1.2.1 ? PC1.2 0x00542EB0 PC1.1 0x00535E30 PC1.0 0x005364C0 XB1.0 ?.
    static void SetDisplaySunDisc(NiTexturingProperty* apTexturingProperty);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00542E00 XB1.2.1 ? PC1.2 0x00542E70 PC1.1 0x00535CB0 PC1.0 0x00536340 XB1.0 ?.
    static void SetLowerTransTex(NiTexturingProperty* apTexturingProperty);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00542E20 XB1.2.1 ? PC1.2 0x00542E90 PC1.1 0x00535D10 PC1.0 0x005363A0 XB1.0 ?.
    static void SetUpperTransTex(NiTexturingProperty* apTexturingProperty);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESClimate* GetCurrentClimate() const { return pCurrentClimate; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetCurrentGameHour() const { return fCurrentGameHour; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00542E70 XB1.2.1 ? PC1.2 0x00542EE0 PC1.1 0x00535E60 PC1.0 0x005364F0 XB1.0 ?.
    static void SetDisplaySunGlare(NiTexturingProperty* apTexturingProperty);
    // Queues a sky texture load through the texture manager.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0053FBE0 XB1.2.1 0x82298688 PC1.2 0x0053FC50 PC1.1 0x00534D70 PC1.0 0x00535440 XB1.0 ?.
    static void BuildTexProperty(NiAVObject* apNode, const char* apFileName, SkyTaskCallback apCallback, bool abHide);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateMoonPhase(bool abUpdate);
    // Show or hide the moon and moon-shadow shapes.
    // Stops all weather sounds.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00540590 XB1.2.1 ? PC1.2 0x00540600 PC1.1 0x00535A70 PC1.0 0x00536100 XB1.0 ?.
    void StopPlayingAllWeatherSounds();
    // Whether a weather sound with the given id and type is playing.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005405C0 XB1.2.1 ? PC1.2 0x00540630 PC1.1 0x00535AA0 PC1.0 0x00536130 XB1.0 ?.
    bool FindSkySound(UInt32 auiFormID, const TESWeather* apWeather) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005403D0 XB1.2.1 0x82297000 PC1.2 0x00540440 PC1.1 0x005358C0 PC1.0 0x00535F50 XB1.0 ?.
    void ActivateWeatherSounds(const TESWeather* apWeather);
#ifdef XENON
    // FUNCTION PC1.2.1 - XB1.2.1 0x822971C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void RetryWeatherSounds();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00540E90 XB1.2.1 ? PC1.2 0x00540F00 PC1.1 0x00535D70 PC1.0 0x00536400 XB1.0 ?.
    static void SetDisplayMasser(NiTexturingProperty* abShow);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00540EC0 XB1.2.1 ? PC1.2 0x00540F30 PC1.1 0x00535DA0 PC1.0 0x00536430 XB1.0 ?.
    static void SetDisplaySecunda(NiTexturingProperty* abShow);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00540EF0 XB1.2.1 ? PC1.2 0x00540F60 PC1.1 0x00535DD0 PC1.0 0x00536460 XB1.0 ?.
    static void SetDisplayMasserShadow(NiTexturingProperty* apTexturingProperty);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00540F20 XB1.2.1 ? PC1.2 0x00540F90 PC1.1 0x00535E00 PC1.0 0x00536490 XB1.0 ?.
    static void SetDisplaySecundaShadow(NiTexturingProperty* apTexturingProperty);
private:
    // GLOBAL PC1.2.1 0x00B365C4 XB1.2.1 0x82AF1514 PC1.2 0x00B365C4 PC1.1 0x00AF5684 PC1.0 0x00ADC8BC XB1.0 ?. Name src: OR PDB
    static Sky* pInstance;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0053FB30 XB1.2.1 ? PC1.2 0x0053FBA0 PC1.1 0x00534430 PC1.0 0x00534B00 XB1.0 ?.
    void DeleteInstance();
    // Whether the current or incoming weather has rain falling.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5F70 XB1.2.1 ? PC1.2 0x004F6000 PC1.1 0x004E9E60 PC1.0 0x004EA320 XB1.0 ?.
    SInt32 IsSnowing() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F5ED0 XB1.2.1 ? PC1.2 0x004F5F60 PC1.1 0x004E9DF0 PC1.0 0x004EA2B0 XB1.0 ?.
    SInt32 IsRaining() const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0053FBB0 XB1.2.1 ? PC1.2 0x0053FC20 PC1.1 0x00534680 PC1.0 0x00534D50 XB1.0 ?.
    void SetFastTravel(bool abOn);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0053FB60 XB1.2.1 ? PC1.2 0x0053FBD0 PC1.1 0x00534630 PC1.0 0x00534D00 XB1.0 ?.
    void SetAcceleration(bool abOn);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00540380 XB1.2.1 0x82296428 PC1.2 0x005403F0 PC1.1 0x00535520 PC1.0 0x00535BB0 XB1.0 ?.
    void ResetWeather();
    // Recomputes the sky colours.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00540850 XB1.2.1 0x82298238 PC1.2 0x005408C0 PC1.1 0x00534810 PC1.0 0x00534EE0 XB1.0 ?.
    void UpdateHDRValues();
    // Chooses the active weather and starts or finishes the transition.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005422F0 XB1.2.1 0x82296550 PC1.2 0x00542360 PC1.1 0x00535610 PC1.0 0x00535CA0 XB1.0 ?.
    void UpdateWeather();
    // Blends the wind speed of the current and transition weathers and updates the wind shader constants.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0053FF90 XB1.2.1 0x82295C30 PC1.2 0x00540000 PC1.1 0x00534460 PC1.0 0x00534B30 XB1.0 ?.
    void UpdateWind();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00542590 XB1.2.1 0x82296920 PC1.2 0x00542600 PC1.1 0x00536EC0 PC1.0 0x00537550 XB1.0 ?.
    void UpdateSound();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00540720 XB1.2.1 0x82297B68 PC1.2 0x00540790 PC1.1 0x005346E0 PC1.0 0x00534DB0 XB1.0 ?.
    void SaveGame();
    // Reads what SaveGame writes.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005437C0 XB1.2.1 0x82297CB8 PC1.2 0x00543830 PC1.1 0x00537760 PC1.0 0x00537DF0 XB1.0 ?.
    void LoadGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005406F0 XB1.2.1 ? PC1.2 0x00540760 PC1.1 0x005346B0 PC1.0 0x00534D80 XB1.0 ?.
    UInt16 GetSaveSize();

protected:
    NiPointer<NiNode> spRoot;       // 04 Name src: inferred. Name src: OR PDB
    NiPointer<NiNode> spMoonsRoot;  // 08 Name src: inferred. Name src: OR PDB
    TESClimate* pCurrentClimate;     // 0C. Name src: OR PDB
    TESWeather* pCurrentWeather;     // 10. Name src: OR PDB
    TESWeather* pLastWeather;  // 14. Name src: OR PDB
    TESWeather* pDefaultWeather;     // 18. Name src: OR PDB
    TESWeather* pOverrideWeather;    // 1C. Name src: OR PDB
    class Atmosphere* pAtmosphere;  // 20. Name src: OR PDB
    class Stars* pStars;            // 24 Name src: inferred. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005411C0 XB1.2.1 ? PC1.2 0x00541230 PC1.1 0x00535050 PC1.0 0x005356E0 XB1.0 ?.
    NiDirectionalLight* GetLight() const;
    // Builds the sky scene graph under the sky root and attaches the sun to the sun root.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005411D0 XB1.2.1 0x822941C8 PC1.2 0x00541240 PC1.1 0x00536070 PC1.0 0x00536700 XB1.0 ?.
    void Initialize(NiNode* apRoot, BSFogProperty* apFog);
protected:
    class Sun* pSun;                // 28. Name src: OR PDB
    class Clouds* pClouds;          // 2C. Name src: OR PDB
    class Moon* pMasser;            // 30. Name src: OR PDB
    class Moon* pSecunda;           // 34. Name src: OR PDB
    class Precipitation* pPrecip;   // 38. Name src: OR PDB
    // Name src: OR PDB
    NiColor SkyColor[10];           // 3C. Name src: OR PDB
    // Name src: OR PDB
    NiColor SunSpecularColor;       // B4. Name src: OR PDB
    float fWindSpeed;               // C0. Name src: OR PDB
    float fWindAngle;               // C4. Name src: OR PDB
    float fFogDistances[2];         // C8. Name src: OR PDB
    float fCurrentGameHour;         // D0 Name src: OR PDB. Name src: OR PDB
    float fLastWeatherUpdate;                    // D4. Name src: OR PDB
    float fCurrentWeatherPct;           // D8. Name src: OR PDB
    Sky::SKY_MODE eMode;                   // DC colour mode (0 default, 1 moon, 2/3 weather). Name src: OR PDB
    BSSimpleList<class SkySound*>* pSkySoundList; // E0. Name src: OR PDB
    // Name src: OR PDB
    float fFlash;                   // E4. Name src: OR PDB
    UInt32 uiFlashTime;                   // E8 time the flash started. Name src: OR PDB
    UInt32 uiLastMoonPhaseUpdate;                   // EC days passed at the last moon phase update. Name src: OR PDB
    float fWindowReflectionTimer;             // F0 seconds since the last full refresh. Name src: OR PDB
    float fAccelBeginPct;           // F4. Name src: OR PDB
    SkyTextureManager textureManager; // F8. Name src: OR PDB
    UInt32 uiFlags;             // FC. Name src: OR PDB
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    bool bQueuedFullWindowUpdate;                   // 100 cleared by the constructor. Name src: OR PDB
    UInt8 pad101[3];                // 101. Name src: inferred
#endif
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Sun* GetSun() const { return pSun; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Clouds* GetClouds() const { return pClouds; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Sky::SKY_MODE GetMode() const { return eMode; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESWeather* GetCurrentWeather() const { return this->pCurrentWeather; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESWeather* GetLastWeather() const { return this->pLastWeather; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SkyTextureManager* QTextureManager() { return &textureManager; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Stars* GetStars() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Precipitation* GetPrecip() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetWindSpeed() const { return fWindSpeed; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Atmosphere* GetAtmosphere() const { return pAtmosphere; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCurrentGameHour(float aCurrentGameHour) { fCurrentGameHour = aCurrentGameHour; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetCurrentWeatherPct() const { return fCurrentWeatherPct; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class Moon* GetSecunda() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class Moon* GetMasser() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetWindAngle() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetRoot() const { return spRoot; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiColor& GetSunLightSpecularColor() const { return SunSpecularColor; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiColor& GetUpperSkyColor() const { return SkyColor[0]; }
    // The blended colour of one TESWeather::ColorType (in interiors, Sky mode 1, the cell's lighting colours).
    const NiColor& GetSkyColor(UInt32 auiType) const { return SkyColor[auiType]; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00541630 XB1.2.1 0x82294CA8 PC1.2 0x005416A0 PC1.1 0x00535060 PC1.0 0x005356F0 XB1.0 ?.
    static void ChangeObjectColor(NiNode* apNode, NiColor akColor, bool abAdd);
};

// Sunrise begin cache of Sky::GetSunriseBegin.
extern float fcache;
// Sunset end cache of Sky::GetSunsetEnd.
// GLOBAL PC1.2.1 0x00B35244 XB1.2.1 ? PC1.2 0x00B35244 PC1.1 0x00AF0A68 PC1.0 0x00AD98B0 XB1.0 ?. Name src: inferred
extern float g_fSunsetEnd;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00499140 XB1.2.1 0x821CD4F0 PC1.2 0x00499010 PC1.1 0x00491850 PC1.0 0x00491B60 XB1.0 ?.
inline float Sky::GetSunriseBegin()
{
    if ((uiFlags & 0x100) && pCurrentClimate)
    {
        fcache = this->pCurrentClimate->ucData[0] / 6.0f;
        uiFlags &= ~0x100;
    }
    return fcache;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00499200 XB1.2.1 0x821CD550 PC1.2 0x004990D0 PC1.1 0x00491940 PC1.0 0x00491C50 XB1.0 ?.
inline float Sky::GetSunsetEnd()
{
    if ((uiFlags & 0x800) && pCurrentClimate)
    {
        g_fSunsetEnd = this->pCurrentClimate->ucData[3] / 6.0f;
        uiFlags &= ~0x800;
    }
    return g_fSunsetEnd;
}

extern float g_fSunriseColorsBegin;
extern float g_fSunsetColorsEnd;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0053FC90 XB1.2.1 0x82298A28 PC1.2 0x0053FD00 PC1.1 0x00534350 PC1.0 0x00534A20 XB1.0 ?.
inline float Sky::GetEndSunsetColors()
{
    if (uiFlags & 0x2000)
    {
        float& fExt = Sky::fDaytimeColorExtension.uValue.f;
        g_fSunsetColorsEnd = (23.99f < GetSunsetEnd() + fExt) ? 23.99f : GetSunsetEnd() + fExt;
        uiFlags &= ~0x2000;
    }
    return g_fSunsetColorsEnd;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0053FC10 XB1.2.1 0x82298AC0 PC1.2 0x0053FC80 PC1.1 0x005342C0 PC1.0 0x00534990 XB1.0 ?.
inline float Sky::GetBeginSunriseColors()
{
    if (uiFlags & 0x1000)
    {
        g_fSunriseColorsBegin = (0.0f > GetSunriseBegin() - Sky::fDaytimeColorExtension.uValue.f) ? 0.0f : GetSunriseBegin() - Sky::fDaytimeColorExtension.uValue.f;
        uiFlags &= ~0x1000;
    }
    return g_fSunriseColorsBegin;
}

#endif
