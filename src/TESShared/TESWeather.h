// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESWeather.h).
#ifndef TESSHARED_TESWEATHER_H
#define TESSHARED_TESWEATHER_H

#include "OblivionVersion.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESTexture.h"

// Weather (WTHR).
// Type location src: OR PDB.
// CLASS TESWeather. Name src: EXE
class TESWeather : public TESForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class Clouds;
    friend class Precipitation;
public:
    // An SNAM entry of a weather.
    // CLASS WeatherSound. Name src: OR PDB
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum SoundType
    {
        WST_DEFAULT = 0,
        WST_PRECIP = 1,
        WST_WIND = 2,
        WST_THUNDER = 3,
        WST_COUNT = 4,
    };
    // Type location src: FNV PDB.
    struct WeatherSound
    {
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        WeatherSound()
        {
            memset(this, 0, sizeof(*this));
        }

        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        WeatherSound(UInt32 auiSoundFormID, SoundType aeType)
        {
            uiSoundFormID = auiSoundFormID;
            eType = aeType;
        }

        UInt32 uiSoundFormID; // 00. Name src: OR PDB
        SoundType eType;      // 04. Name src: OR PDB
    };

    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum WeatherDataFlag
    {
        WDF_PLEASANT = 1,
        WDF_CLOUDY = 2,
        WDF_RAINY = 4,
        WDF_SNOW = 8,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum WeatherData
    {
        WD_WIND_SPEED = 0,
        WD_CLOUD_SPEED_LL = 1,
        WD_CLOUD_SPEED_UL = 2,
        WD_TRANS_DELTA = 3,
        WD_SUN_GLARE = 4,
        WD_SUN_DAMAGE = 5,
        WD_DIVIDER1 = 6,
        WD_BEGIN_PRECIP = 6,
        WD_END_PRECIP = 7,
        WD_BEGIN_THUNDER = 8,
        WD_END_THUNDER = 9,
        WD_THUNDER_FREQ = 10,
        WD_DIVIDER2 = 11,
        WD_FLAGS = 11,
        WD_LIGHTNING_R = 12,
        WD_LIGHTNING_G = 13,
        WD_LIGHTNING_B = 14,
        WD_DIVIDER3 = 15,
        WD_COUNT = 15,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum HDRDataType
    {
        HDR_EYE_ADAPT_SPEED = 0,
        HDR_BLUR_RADIUS = 1,
        HDR_BLUR_PASSES = 2,
        HDR_EMISSIVE_MULT = 3,
        HDR_TARGET_LUM = 4,
        HDR_UPPER_LUM_CLAMP = 5,
        HDR_BRIGHT_SCALE = 6,
        HDR_BRIGHT_CLAMP = 7,
        HDR_LUM_RAMP_NO_TEX = 8,
        HDR_LUM_RAMP_MIN = 9,
        HDR_LUM_RAMP_MAX = 10,
        HDR_SUNLIGHT_DIMMER = 11,
        HDR_GRASS_DIMMER = 12,
        HDR_TREE_DIMMER = 13,
        HDR_COUNT = 14,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum FogData
    {
        NEAR_DIST_DAY = 0,
        FAR_DIST_DAY = 1,
        NEAR_DIST_NIGHT = 2,
        FAR_DIST_NIGHT = 3,
        FD_COUNT = 4,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ColorType
    {
        SKY_UPPER = 0,
        FOG = 1,
        CLOUDS_LOWER = 2,
        AMBIENT = 3,
        SUNLIGHT = 4,
        SUN = 5,
        STARS = 6,
        SKY_LOWER = 7,
        HORIZON = 8,
        CLOUDS_UPPER = 9,
        NUM_TYPES = 10,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ColorTime
    {
        SUNRISE = 0,
        DAY = 1,
        SUNSET = 2,
        NIGHT = 3,
        NUM_TIMES = 4,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum CloudLayer
    {
        UPPER = 0,
        LOWER = 1,
        NUM_LAYERS = 2,
    };
    // SNAM list; the items are WeatherSound entries (TESWeather.cpp).
    // Type location src: FNV PDB.
    // CLASS WeatherSoundList. Name src: OR PDB
    class WeatherSoundList : public BSSimpleList<void*>
    {
    public:
        void FlushList();
    };


    // FUNCTION PC1.2.1 0x004EE7C0 XB1.2.1 0x8222FA70 PC1.2 0x004EE790 PC1.1 0x004E43E0 PC1.0 0x004E4610 XB1.0 ?.
    TESWeather();
    // Fills in the default weather.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EE8C0 XB1.2.1 0x82230568 PC1.2 0x004EE890 PC1.1 0x004E44E0 PC1.0 0x004E4710 XB1.0 ?.
    void MakeDefault();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EDED0 XB1.2.1 0x82230490 PC1.2 0x004EDEA0 PC1.1 0x004E3DD0 PC1.0 0x004E4000 XB1.0 ?.
    virtual void InitializeData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EE8A0 XB1.2.1 0x82230508 PC1.2 0x004EE870 PC1.1 0x004E44A0 PC1.0 0x004E46D0 XB1.0 ?.
    virtual void ClearData();
    // FUNCTION PC1.2.1 0x004EEA60 XB1.2.1 ? PC1.2 0x004EEA30 PC1.1 0x004E4680 PC1.0 0x004E48B0 XB1.0 ?.
    virtual ~TESWeather();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004EE140 XB1.2.1 0x8222FEF8 PC1.2 0x004EE110 PC1.1 0x004E4030 PC1.0 0x004E4260 XB1.0 ?.
    virtual void Save();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004EE370 XB1.2.1 0x822301F8 PC1.2 0x004EE340 PC1.1 0x004E4270 PC1.0 0x004E44A0 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004EDF20 XB1.2.1 0x8222FB90 PC1.2 0x004EDEF0 PC1.1 0x004E3E20 PC1.0 0x004E4050 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EE200 XB1.2.1 0x82230050 PC1.2 0x004EE1D0 PC1.1 0x004E40F0 PC1.0 0x004E4320 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const TESTexture* GetCloudTexture(CloudLayer aeLayer) const { return &cloudTexture[aeLayer]; }

protected:
    TESTexture cloudTexture[2];           // 18 lower (DNAM), upper (CNAM). Name src: OR PDB
    TESModel precipNIF;                 // 30. Name src: OR PDB
    UInt8 ucWeatherData[0xF];                // 48 DATA. Name src: OR PDB
public:
    UInt8 pad57;                    // 57. Name src: inferred
protected:
    float fFogData[4];          // 58 FNAM. Name src: OR PDB
    UInt32 uiColorData[NUM_TYPES][NUM_TIMES];   // 68 NAM0. Name src: OR PDB
    WeatherSoundList soundList;        // 108 SNAM, 8-byte entries. Name src: OR PDB
    float fHDRData[14];                  // 110 HNAM. Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetWeatherDataRaw(WeatherData aeData) const { return this->ucWeatherData[aeData]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00499100 XB1.2.1 ? PC1.2 0x00498FD0 PC1.1 0x00491800 PC1.0 0x00491B20 XB1.0 ?.
    float GetWeatherData(WeatherData aeData, float afMax, float afMin) const { return afMin + (float)GetWeatherDataRaw(aeData) * (1.0f / 255.0f) * (afMax - afMin); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static WeatherData GetWeatherDataFlagFromCloudLayer(CloudLayer aeLayer)
    {
        switch (aeLayer)
        {
        case UPPER: return WD_CLOUD_SPEED_UL;
        case LOWER: return WD_CLOUD_SPEED_LL;
        default: return WD_COUNT;
        }
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetHDRData(HDRDataType aeType) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetFogData(FogData aeData) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetColor(ColorType aeType, ColorTime aeTime) const { return this->uiColorData[aeType][aeTime]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsPleasant() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsCloudy() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsRain() const { return (ucWeatherData[0xB] & 4) != 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsSnow() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const TESModel* GetPrecipNIF() const { return &precipNIF; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const WeatherSoundList* GetSoundList() const { return &soundList; }
};

// Steps to the next cloud layer, wrapping past NUM_LAYERS back to UPPER.
// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESWeather::CloudLayer& operator++(TESWeather::CloudLayer& aeLayer)
{
    aeLayer = (TESWeather::CloudLayer)((UInt32)(aeLayer + 1) % (TESWeather::NUM_LAYERS + 1));
    return aeLayer;
}

#endif
