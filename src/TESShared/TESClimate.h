// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESClimate.h).
#ifndef TESSHARED_TESCLIMATE_H
#define TESSHARED_TESCLIMATE_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESTexture.h"

class TESFile;

// Climate (CLMT).
// CLASS TESClimate. Name src: EXE
class TESWeather;
// Type location src: OR PDB.
class TESClimate : public TESForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class Sky;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum TransTime
    {
        SUNRISE_BEGIN = 0,
        SUNRISE_END = 1,
        SUNSET_BEGIN = 2,
        SUNSET_END = 3,
        NUM_TRANS_TIMES = 4,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum TextureType
    {
        TX_SUN = 0,
        TX_GLARE = 1,
        NUM_TEXTURES = 2,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum MiscData
    {
        VOLATILITY = 4,
        MOON_DATA = 5,
        NUM_SLIDERS = 6,
    };
    // FUNCTION PC1.2.1 0x004BEC50 XB1.2.1 0x821F2BF8 PC1.2 0x004BEBC0 PC1.1 0x004B5950 PC1.0 0x004B5A90 XB1.0 ?.
    TESClimate();
    // Fills in the default climate.
    // Name src: EXE. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BEE70 XB1.2.1 0x821F31F0 PC1.2 0x004BEDE0 PC1.1 0x004B5B60 PC1.0 0x004B5CA0 XB1.0 ?.
    void MakeDefault();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BEC30 XB1.2.1 0x821F2D40 PC1.2 0x004BEBA0 PC1.1 0x004B5780 PC1.0 0x004B58C0 XB1.0 ?.
    virtual void InitializeData();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BE9D0 XB1.2.1 0x821F2F20 PC1.2 0x004BE940 PC1.1 0x004B57A0 PC1.0 0x004B58E0 XB1.0 ?.
    virtual void Save();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BEA40 XB1.2.1 0x821F3010 PC1.2 0x004BE9B0 PC1.1 0x004B5810 PC1.0 0x004B5950 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BEAD0 XB1.2.1 0x821F30D0 PC1.2 0x004BEA40 PC1.1 0x004B58A0 PC1.0 0x004B59E0 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // FUNCTION PC1.2.1 0x004BE940 XB1.2.1 ? PC1.2 0x004BE8B0 PC1.1 0x004B5700 PC1.0 0x004B5840 XB1.0 ?.
    virtual ~TESClimate();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BECF0 XB1.2.1 0x821F2D60 PC1.2 0x004BEC60 PC1.1 0x004B5A00 PC1.0 0x004B5B40 XB1.0 ?.
    virtual bool Load(TESFile* apFile);

protected:
    TESModel mNightSky;                 // 18. Name src: OR PDB
    TESWeatherList weatherList;    // 30 WLST. Name src: OR PDB
    TESTexture txSkyObjects[2];      // 38 sun, sun glare. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetNightSkyModel() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const TESTexture* GetTexture(TextureType aeIndex) const { return &this->txSkyObjects[aeIndex]; }
protected:
    // TNAM: sunrise begin/end, sunset begin/end (10-minute units), volatility, moon info
    // (phase length in the low 6 bits, masser/secunda flags above).
    UInt8 ucData[6];                // 50. Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESWeather* GetRandomWeather() { return (TESWeather*)this->weatherList.GetRandomWeather(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetMoonPhaseDays() const;
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMoonPhaseDays(UInt32 aucDays);
public:
    enum
    {
        HOURLY_INCREMENTS = 6,
    };
};

#endif
