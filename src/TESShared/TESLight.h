// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLight.h).
#ifndef TESSHARED_TESOBJECTLIGH_H
#define TESSHARED_TESOBJECTLIGH_H

#include "TESShared/Settings/Setting.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"

class TESSound;
class NiAVObject;
class NiNode;
class NiPointLight;
class ExtraTimeLeft;
struct REFR_LIGHT;
template <class T> class NiPointer;

// Enum src: OR PDB
// Type location src: inferred.
enum TES_LIGHT_FLAGS
{
    LF_DYNAMIC = 0x1,
    LF_CAN_CARRY = 0x2,
    LF_NEGATIVE = 0x4,
    LF_FLICKER = 0x8,
    LF_DEEP_COPY = 0x10,
    LF_OFF_BY_DEFAULT = 0x20,
    LF_FLICKER_SLOW = 0x40,
    LF_PULSE = 0x80,
    LF_PULSE_SLOW = 0x100,
    LF_SPOT_LIGHT = 0x200,
    LF_SPOT_SHADOW = 0x400,
    LF_RADIUS = 0x80000000,
};

// DATA subrecord.
// Type location src: FNV PDB.
// CLASS OBJ_LIGH. Name src: OR PDB
struct OBJ_LIGH
{
    SInt32 time;                // 00. Name src: OR PDB
    UInt32 radius;              // 04. Name src: OR PDB
    UInt32 color;               // 08. Name src: OR PDB
    UInt32 flags;               // 0C. Name src: OR PDB
    float fFallOffExponent;     // 10. Name src: OR PDB
    float fFOV;                 // 14. Name src: OR PDB
};

// Light (LIGH). Names follow xOBSE.
class TESObjectLIGH : public TESBoundAnimObject,
      public TESFullName,
      public TESModel,
      public TESIcon,
      public TESScriptableForm,
      public TESWeightForm,
      public TESValueForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class TES;
    friend class TESObjectREFR;
    friend class Actor;
    friend class MagicLight;
    friend class LightEffect;
    friend class PlayerCharacter;
public:
    TESObjectLIGH();
    static void StopParticlesRecursive(NiNode* pNode);
    // Empty in this build; called on a light base when its reference is attached.
    void FixGravity(const NiPoint3& angle);

    // Builds the light for a node.
    bool Update(NiPointer<NiPointLight> spLight, float* wantDimmer, ExtraTimeLeft* pExtra);
    // Attaches the light node of a reference light data.
    bool Update(REFR_LIGHT* apLight, ExtraTimeLeft* apExtra);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetCanCarry() { return (data.flags >> 1) & 1; }
    bool GetOffByDefault();
    // Attaches the light to a cloned model.
    void GenDynamic(TESObjectREFR* pRequester, NiAVObject* pModel);

    virtual void Copy(TESForm* apCopy);
    virtual bool Compare(TESForm* form);
    virtual bool Load(TESFile* file);
    virtual void InitItem();
    virtual void Save();
    virtual bool Activate(TESObjectREFR* target, TESObjectREFR* activator,
                          bool abIdFlag, TESBoundObject* apObjectToGet, SInt32 aiCount);
    virtual void InitializeData();
    virtual void UnClone3D(TESObjectREFR* ref);
    virtual NiAVObject* LoadGraphics(TESObjectREFR* apRef);
    virtual NiAVObject* Clone3D(TESObjectREFR* pRequester);
    virtual UInt16 GetSaveSize(UInt32 mask);
    virtual void SaveGame(UInt32 mask);
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    virtual ~TESObjectLIGH();

private:
    OBJ_LIGH data;                 // 70 DATA. Name src: OR PDB
    float fFade;                     // 88. Name src: inferred
    TESSound* m_pSound;            // 8C. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetFade() { return fFade; }
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    OBJ_LIGH* GetData() { return &data; }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFade(float aFade) { fFade = aFade; }
};

// Light attenuation INI settings ([bLightAttenuation] section). Static only.
// Type location src: inferred.
// CLASS ATTENUATION_SETTINGS. Name src: OR PDB
struct ATTENUATION_SETTINGS
{
    // GLOBAL PC1.2.1 0x00B08160 XB1.2.1 ? PC1.2 0x00B08160 PC1.1 0x00AF252C PC1.0 0x00ADA7EC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> eQuadraticMethod;
    // GLOBAL PC1.2.1 0x00B08158 XB1.2.1 ? PC1.2 0x00B08158 PC1.1 0x00AF2518 PC1.0 0x00ADA7D8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> eLinearMethod;
    // GLOBAL PC1.2.1 0x00B08170 XB1.2.1 ? PC1.2 0x00B08170 PC1.1 0x00AF24E8 PC1.0 0x00ADA7A8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fQuadraticValue;
    // GLOBAL PC1.2.1 0x00B08190 XB1.2.1 ? PC1.2 0x00B08190 PC1.1 0x00AF24F8 PC1.0 0x00ADA7B8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fQuadraticRadiusMult;
    // GLOBAL PC1.2.1 0x00B08168 XB1.2.1 ? PC1.2 0x00B08168 PC1.1 0x00AF24A0 PC1.0 0x00ADA760 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fLinearValue;
    // GLOBAL PC1.2.1 0x00B08188 XB1.2.1 ? PC1.2 0x00B08188 PC1.1 0x00AF2484 PC1.0 0x00ADA744 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fLinearRadiusMult;
    // GLOBAL PC1.2.1 0x00B08178 XB1.2.1 ? PC1.2 0x00B08178 PC1.1 0x00AF248C PC1.0 0x00ADA74C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fConstantValue;
    // GLOBAL PC1.2.1 0x00B08180 XB1.2.1 ? PC1.2 0x00B08180 PC1.1 0x00AF24C8 PC1.0 0x00ADA788 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bOutQuadInLin;
};

#endif
