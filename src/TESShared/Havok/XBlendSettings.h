// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/XBlendSettings.h).
// Hit and default animation blend settings. Name src: OR PDB
#ifndef OBLIVION_XBLENDSETTINGS_H
#define OBLIVION_XBLENDSETTINGS_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"

#include "TESShared/Settings/XINISetting.h"
#include "Types.h"

// Type location src: inferred.
// CLASS BlendSettingCollection. Name src: EXE
class BlendSettingCollection : public INISettingCollection
{
public:
    // Name & args src: EXE.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0052F720 PC1.0 0x0052FCC0 XB1.0 ?.
    BlendSettingCollection() {}
};

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <>
inline SettingT<BlendSettingCollection>::SettingT(const char* apName, float afValue)
    : Setting(apName, afValue)
{
    (&SettingT<BlendSettingCollection>::stCollection)->SettingCollectionList<Setting>::Add(this);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <>
inline SettingT<BlendSettingCollection>::SettingT(const char* apName, SInt32 aiValue)
    : Setting(apName, (UInt32)aiValue)
{
    (&SettingT<BlendSettingCollection>::stCollection)->SettingCollectionList<Setting>::Add(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0052F690 PC1.0 0x0052FC30 XB1.0 ?.
template <>
inline SettingT<BlendSettingCollection>::SettingT(const char* apName, const char* apValue)
#ifdef VIBLIVION
    : Setting(apName, apValue)
#else
    : Setting(apName, (UInt32)(uintptr_t)apValue)
#endif
{
    (&SettingT<BlendSettingCollection>::stCollection)->SettingCollectionList<Setting>::Add(this);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8228F238 PC1.2 INLINEE PC1.1 0x0052F6F0 PC1.0 0x0052FC90 XB1.0 ?.
template <>
inline SettingT<BlendSettingCollection>::~SettingT() throw()
{
    (&SettingT<BlendSettingCollection>::stCollection)->SettingCollectionList<Setting>::Remove(this);
}

class BlendSettingCollection;

// Hit blend values, read from the HIT settings.
namespace BlendHit
{
    // GLOBAL PC1.2.1 0x00B11ABC XB1.2.1 ? PC1.2 0x00B11ABC PC1.1 0x00AF54B8 PC1.0 0x00ADC704 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> Head;
    // GLOBAL PC1.2.1 0x00B11AB4 XB1.2.1 ? PC1.2 0x00B11AB4 PC1.1 0x00AF5394 PC1.0 0x00ADC694 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> Body;
    // GLOBAL PC1.2.1 0x00B11AAC XB1.2.1 ? PC1.2 0x00B11AAC PC1.1 0x00AF548C PC1.0 0x00ADC5BC XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> Spine1;
    // GLOBAL PC1.2.1 0x00B11AA4 XB1.2.1 ? PC1.2 0x00B11AA4 PC1.1 0x00AF53A8 PC1.0 0x00ADC654 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> Spine2;
    // GLOBAL PC1.2.1 0x00B11A9C XB1.2.1 ? PC1.2 0x00B11A9C PC1.1 0x00AF5384 PC1.0 0x00ADC5EC XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> LUpperArm;
    // GLOBAL PC1.2.1 0x00B11A94 XB1.2.1 ? PC1.2 0x00B11A94 PC1.1 0x00AF544C PC1.0 0x00ADC6E4 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> LForeArm;
    // GLOBAL PC1.2.1 0x00B11A8C XB1.2.1 ? PC1.2 0x00B11A8C PC1.1 0x00AF5358 PC1.0 0x00ADC684 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> LHand;
    // GLOBAL PC1.2.1 0x00B11A84 XB1.2.1 ? PC1.2 0x00B11A84 PC1.1 0x00AF549C PC1.0 0x00ADC6EC XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> RUpperArm;
    // GLOBAL PC1.2.1 0x00B11A7C XB1.2.1 ? PC1.2 0x00B11A7C PC1.1 0x00AF5444 PC1.0 0x00ADC6B4 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> RForeArm;
    // GLOBAL PC1.2.1 0x00B11A74 XB1.2.1 ? PC1.2 0x00B11A74 PC1.1 0x00AF540C PC1.0 0x00ADC6BC XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> RHand;
    // GLOBAL PC1.2.1 0x00B11A6C XB1.2.1 ? PC1.2 0x00B11A6C PC1.1 0x00AF52D4 PC1.0 0x00ADC57C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> sHitStart;
    // GLOBAL PC1.2.1 0x00B11A64 XB1.2.1 ? PC1.2 0x00B11A64 PC1.1 0x00AF5348 PC1.0 0x00ADC55C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> sHitSpot;
    // GLOBAL PC1.2.1 0x00B11A5C XB1.2.1 ? PC1.2 0x00B11A5C PC1.1 0x00AF52CC PC1.0 0x00ADC66C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> fBlockForceMax;
    // GLOBAL PC1.2.1 0x00B11A54 XB1.2.1 ? PC1.2 0x00B11A54 PC1.1 0x00AF53B4 PC1.0 0x00ADC574 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> fBlockForceMin;
    // GLOBAL PC1.2.1 0x00B11A4C XB1.2.1 ? PC1.2 0x00B11A4C PC1.1 0x00AF5364 PC1.0 0x00ADC67C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> fHitForceMax;
    // GLOBAL PC1.2.1 0x00B11A44 XB1.2.1 ? PC1.2 0x00B11A44 PC1.1 0x00AF536C PC1.0 0x00ADC594 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> fHitForceMin;
    // GLOBAL PC1.2.1 0x00B11A3C XB1.2.1 ? PC1.2 0x00B11A3C PC1.1 0x00AF54E0 PC1.0 0x00ADC72C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> fMinHeirGain;
    // GLOBAL PC1.2.1 0x00B11A34 XB1.2.1 ? PC1.2 0x00B11A34 PC1.1 0x00AF52DC PC1.0 0x00ADC584 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> fMinVelGain;
    // GLOBAL PC1.2.1 0x00B11A2C XB1.2.1 ? PC1.2 0x00B11A2C PC1.1 0x00AF537C PC1.0 0x00ADC60C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> fKnockDownTime;
    // GLOBAL PC1.2.1 0x00B11A24 XB1.2.1 ? PC1.2 0x00B11A24 PC1.1 0x00AF53E4 PC1.0 0x00ADC62C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> fGetUpTime;
    // Reads one "x, y" blend setting. Name src: OR PDB
    void SetBlends(const Setting& arSetting, NiPoint2& arBlend);
    void Init();
}

// Hit quad blend values, read from the QUADHIT settings.
namespace BlendHitQuad
{
    // GLOBAL PC1.2.1 0x00B11B2C XB1.2.1 ? PC1.2 0x00B11B2C PC1.1 0x00AF539C PC1.0 0x00ADC5FC XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> Head;
    // GLOBAL PC1.2.1 0x00B11B24 XB1.2.1 ? PC1.2 0x00B11B24 PC1.1 0x00AF54C8 PC1.0 0x00ADC70C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> Body;
    // GLOBAL PC1.2.1 0x00B11B1C XB1.2.1 ? PC1.2 0x00B11B1C PC1.1 0x00AF5340 PC1.0 0x00ADC5CC XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> Spine1;
    // GLOBAL PC1.2.1 0x00B11B14 XB1.2.1 ? PC1.2 0x00B11B14 PC1.1 0x00AF5480 PC1.0 0x00ADC6DC XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> Spine2;
    // GLOBAL PC1.2.1 0x00B11B0C XB1.2.1 ? PC1.2 0x00B11B0C PC1.1 0x00AF52F4 PC1.0 0x00ADC604 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> LUpperArm;
    // GLOBAL PC1.2.1 0x00B11B04 XB1.2.1 ? PC1.2 0x00B11B04 PC1.1 0x00AF5414 PC1.0 0x00ADC674 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> LForeArm;
    // GLOBAL PC1.2.1 0x00B11AFC XB1.2.1 ? PC1.2 0x00B11AFC PC1.1 0x00AF54D8 PC1.0 0x00ADC724 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> LThigh;
    // GLOBAL PC1.2.1 0x00B11AF4 XB1.2.1 ? PC1.2 0x00B11AF4 PC1.1 0x00AF5324 PC1.0 0x00ADC5AC XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> LCalf;
    // GLOBAL PC1.2.1 0x00B11AEC XB1.2.1 ? PC1.2 0x00B11AEC PC1.1 0x00AF53DC PC1.0 0x00ADC5D4 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> RUpperArm;
    // GLOBAL PC1.2.1 0x00B11AE4 XB1.2.1 ? PC1.2 0x00B11AE4 PC1.1 0x00AF5300 PC1.0 0x00ADC624 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> RForeArm;
    // GLOBAL PC1.2.1 0x00B11ADC XB1.2.1 ? PC1.2 0x00B11ADC PC1.1 0x00AF5338 PC1.0 0x00ADC5C4 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> RThigh;
    // GLOBAL PC1.2.1 0x00B11AD4 XB1.2.1 ? PC1.2 0x00B11AD4 PC1.1 0x00AF5424 PC1.0 0x00ADC68C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> RCalf;
    // GLOBAL PC1.2.1 0x00B11ACC XB1.2.1 ? PC1.2 0x00B11ACC PC1.1 0x00AF543C PC1.0 0x00ADC6AC XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> sHitStart;
    // GLOBAL PC1.2.1 0x00B11AC4 XB1.2.1 ? PC1.2 0x00B11AC4 PC1.1 0x00AF54F8 PC1.0 0x00ADC73C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> sHitSpot;
    // Reads one "x, y" blend setting. Name src: OR PDB
    void SetBlends(const Setting& arSetting, NiPoint2& arBlend);
    void Init();
}

// Default blend values, read from the DEFAULT settings.
namespace BlendDefault
{
    // GLOBAL PC1.2.1 0x00B11BDC XB1.2.1 ? PC1.2 0x00B11BDC PC1.1 0x00AF52E4 PC1.0 0x00ADC58C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> PonyTail;
    // GLOBAL PC1.2.1 0x00B11BD4 XB1.2.1 ? PC1.2 0x00B11BD4 PC1.1 0x00AF545C PC1.0 0x00ADC634 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> BackWeapon;
    // GLOBAL PC1.2.1 0x00B11BCC XB1.2.1 ? PC1.2 0x00B11BCC PC1.1 0x00AF5350 PC1.0 0x00ADC5B4 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> Quiver;
    // GLOBAL PC1.2.1 0x00B11BC4 XB1.2.1 ? PC1.2 0x00B11BC4 PC1.1 0x00AF54E8 PC1.0 0x00ADC5E4 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> Shield;
    // GLOBAL PC1.2.1 0x00B11BBC XB1.2.1 ? PC1.2 0x00B11BBC PC1.1 0x00AF5468 PC1.0 0x00ADC6CC XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> SideWeapon;
    // GLOBAL PC1.2.1 0x00B11BB4 XB1.2.1 ? PC1.2 0x00B11BB4 PC1.1 0x00AF53CC PC1.0 0x00ADC614 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> Tail;
    // GLOBAL PC1.2.1 0x00B11BAC XB1.2.1 ? PC1.2 0x00B11BAC PC1.1 0x00AF53EC PC1.0 0x00ADC56C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> RFoot;
    // GLOBAL PC1.2.1 0x00B11BA4 XB1.2.1 ? PC1.2 0x00B11BA4 PC1.1 0x00AF53FC PC1.0 0x00ADC64C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> RCalf;
    // GLOBAL PC1.2.1 0x00B11B9C XB1.2.1 ? PC1.2 0x00B11B9C PC1.1 0x00AF542C PC1.0 0x00ADC664 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> RThigh;
    // GLOBAL PC1.2.1 0x00B11B94 XB1.2.1 ? PC1.2 0x00B11B94 PC1.1 0x00AF5318 PC1.0 0x00ADC6C4 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> RHand;
    // GLOBAL PC1.2.1 0x00B11B8C XB1.2.1 ? PC1.2 0x00B11B8C PC1.1 0x00AF54D0 PC1.0 0x00ADC71C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> RForeArm;
    // GLOBAL PC1.2.1 0x00B11B84 XB1.2.1 ? PC1.2 0x00B11B84 PC1.1 0x00AF541C PC1.0 0x00ADC5DC XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> RUpperArm;
    // GLOBAL PC1.2.1 0x00B11B7C XB1.2.1 ? PC1.2 0x00B11B7C PC1.1 0x00AF53D4 PC1.0 0x00ADC61C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> LFoot;
    // GLOBAL PC1.2.1 0x00B11B74 XB1.2.1 ? PC1.2 0x00B11B74 PC1.1 0x00AF53BC PC1.0 0x00ADC63C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> LCalf;
    // GLOBAL PC1.2.1 0x00B11B6C XB1.2.1 ? PC1.2 0x00B11B6C PC1.1 0x00AF54F0 PC1.0 0x00ADC734 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> LThigh;
    // GLOBAL PC1.2.1 0x00B11B64 XB1.2.1 ? PC1.2 0x00B11B64 PC1.1 0x00AF5374 PC1.0 0x00ADC5A4 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> LHand;
    // GLOBAL PC1.2.1 0x00B11B5C XB1.2.1 ? PC1.2 0x00B11B5C PC1.1 0x00AF5478 PC1.0 0x00ADC6D4 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> LForeArm;
    // GLOBAL PC1.2.1 0x00B11B54 XB1.2.1 ? PC1.2 0x00B11B54 PC1.1 0x00AF5470 PC1.0 0x00ADC644 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> LUpperArm;
    // GLOBAL PC1.2.1 0x00B11B4C XB1.2.1 ? PC1.2 0x00B11B4C PC1.1 0x00AF54C0 PC1.0 0x00ADC714 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> Spine2;
    // GLOBAL PC1.2.1 0x00B11B44 XB1.2.1 ? PC1.2 0x00B11B44 PC1.1 0x00AF5404 PC1.0 0x00ADC65C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> Spine1;
    // GLOBAL PC1.2.1 0x00B11B3C XB1.2.1 ? PC1.2 0x00B11B3C PC1.1 0x00AF53F4 PC1.0 0x00ADC564 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> Body;
    // GLOBAL PC1.2.1 0x00B11B34 XB1.2.1 ? PC1.2 0x00B11B34 PC1.1 0x00AF538C PC1.0 0x00ADC5F4 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> Head;
    // GLOBAL PC1.2.1 0x00B11C0C XB1.2.1 ? PC1.2 0x00B11C0C PC1.1 0x00AF5508 PC1.0 0x00ADC744 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> fPassOutForce;
    // GLOBAL PC1.2.1 0x00B11C04 XB1.2.1 ? PC1.2 0x00B11C04 PC1.1 0x00AF54A4 PC1.0 0x00ADC6F4 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> fPassOutTime;
    // GLOBAL PC1.2.1 0x00B11BFC XB1.2.1 ? PC1.2 0x00B11BFC PC1.1 0x00AF532C PC1.0 0x00ADC6A4 XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> fLowRot;
    // GLOBAL PC1.2.1 0x00B11BF4 XB1.2.1 ? PC1.2 0x00B11BF4 PC1.1 0x00AF5494 PC1.0 0x00ADC59C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> fLowTrans;
    // GLOBAL PC1.2.1 0x00B11BEC XB1.2.1 ? PC1.2 0x00B11BEC PC1.1 0x00AF5434 PC1.0 0x00ADC69C XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> fHighRot;
    // GLOBAL PC1.2.1 0x00B11BE4 XB1.2.1 ? PC1.2 0x00B11BE4 PC1.1 0x00AF54AC PC1.0 0x00ADC6FC XB1.0 ?. Name src: OR PDB
    extern SettingT<BlendSettingCollection> fHighTrans;
    // Reads one "x, y" blend setting. Name src: OR PDB
    void SetBlends(const Setting& arSetting, NiPoint2& arBlend);
    void Init();
}

void ReadBlendSettings();
void WriteBlendSettings();

#endif
