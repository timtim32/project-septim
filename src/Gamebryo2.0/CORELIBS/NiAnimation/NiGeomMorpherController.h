// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherController.h).
#ifndef GAMEBRYO_NIGEOMMORPHERCONTROLLER_H
#define GAMEBRYO_NIGEOMMORPHERCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMorphData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

class NiBlendInterpolator;

class NiObject;

class NiInterpolator;

class NiStream;

class NiObjectNET;

class NiPoint3;

class NiCloningProcess;

// Type location src: OR PDB.
// CLASS NiGeomMorpherController. Name src: EXE
class NiGeomMorpherController : public NiInterpController
{
protected:
    // GLOBAL PC1.2.1 0x00B3CE19 XB1.2.1 ? PC1.2 0x00BA7A21 PC1.1 0x00B62A65 PC1.0 0x00B48DE5 XB1.0 ?. Name src: OR PDB
    static bool ms_bParallelUpdateEnabled;
    // GLOBAL PC1.2.1 0x00B3CE18 XB1.2.1 0x82A86450 PC1.2 0x00BA7A20 PC1.1 0x00B62A64 PC1.0 0x00B48DE4 XB1.0 ?. Name src: OR PDB
    static bool ms_bAlwaysUpdateClone;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiMorphData* GetMorphData() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAlwaysUpdate(bool v);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D1520 XB1.2.1 0x82666E10 PC1.2 0x0096C240 PC1.1 0x0072F290 PC1.0 0x0072F540 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit NiGeomMorpherController(NiMorphData* pkData = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D1270 XB1.2.1 0x82666A18 PC1.2 0x0096BF90 PC1.1 0x0072F030 PC1.0 0x0072F2E0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D1750 XB1.2.1 0x82667420 PC1.2 0x0096C470 PC1.1 0x0072F4A0 PC1.0 0x0072F750 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006D0D30 XB1.2.1 0x82666EB8 PC1.2 0x0096BA50 PC1.1 0x0072EB60 PC1.0 0x0072EE10 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006D15D0 XB1.2.1 0x82667048 PC1.2 0x0096C2F0 PC1.1 0x0072F330 PC1.0 0x0072F5E0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D0920 XB1.2.1 0x82665C68 PC1.2 0x0096B640 PC1.1 0x0072E7A0 PC1.0 0x0072EA50 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006D0E80 XB1.2.1 0x82667200 PC1.2 0x0096BBA0 PC1.1 0x0072ECB0 PC1.0 0x0072EF60 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D0990 XB1.2.1 0x82665D50 PC1.2 0x0096B6B0 PC1.1 0x0072E800 PC1.0 0x0072EAB0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D08D0 XB1.2.1 0x82665BD0 PC1.2 0x0096B5F0 PC1.1 0x0072E750 PC1.0 0x0072EA00 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D13C0 XB1.2.1 0x82666BA8 PC1.2 0x0096C0E0 PC1.1 0x0072E530 PC1.0 0x0072E7E0 XB1.0 ?.
    virtual void Update(float fTime);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x006D0760 XB1.2.1 0x82665A98 PC1.2 0x0096B480 PC1.1 0x0072E5E0 PC1.0 0x0072E890 XB1.0 ?.
    virtual void SetTarget(NiObjectNET* pkTarget);
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006D0CF0 XB1.2.1 0x826661C0 PC1.2 0x0096BA10 PC1.1 0x0072EB10 PC1.0 0x0072EDC0 XB1.0 ?.
    virtual void OnPreDisplay();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D0A40 XB1.2.1 0x82666550 PC1.2 0x0096B760 PC1.1 0x0072E890 PC1.0 0x0072EB40 XB1.0 ?.
    virtual UInt16 GetInterpolatorCount() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D0A50 XB1.2.1 0x82665E60 PC1.2 0x0096B770 PC1.1 0x0072E8A0 PC1.0 0x0072EB50 XB1.0 ?.
    virtual const char* GetInterpolatorID(UInt16 usIndex = 0);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D0A80 XB1.2.1 0x82666578 PC1.2 0x0096B7A0 PC1.1 0x0072E8D0 PC1.0 0x0072EB80 XB1.0 ?.
    virtual UInt16 GetInterpolatorIndex(const char* pcID) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_aspInterpolators -> m_pkInterpItems).
    // FUNCTION PC1.2.1 0x006D0B00 XB1.2.1 0x82665E98 PC1.2 0x0096B820 PC1.1 0x0072E950 PC1.0 0x0072EC00 XB1.0 ?.
    virtual NiInterpolator* GetInterpolator(UInt16 usIndex = 0) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D0B10 XB1.2.1 0x82665EA8 PC1.2 0x0096B830 PC1.1 0x0072E960 PC1.0 0x0072EC10 XB1.0 ?.
    virtual void SetInterpolator(NiInterpolator* pkInterpolator,
        UInt16 usIndex = 0);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D06A0 XB1.2.1 0x82665ED8 PC1.2 0x0096B3C0 PC1.1 0x0072E480 PC1.0 0x0072E730 XB1.0 ?.
    virtual void ResetTimeExtrema();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
    // FUNCTION PC1.2.1 0x006D0FE0 XB1.2.1 0x82666620 PC1.2 0x0096BD00 PC1.1 0x0072EDF0 PC1.0 0x0072F0A0 XB1.0 ?.
    virtual NiInterpolator* CreatePoseInterpolator(UInt16 usIndex = 0);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D1070 XB1.2.1 0x82666698 PC1.2 0x0096BD90 PC1.1 0x0072EE70 PC1.0 0x0072F120 XB1.0 ?.
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp,
        UInt16 usIndex = 0);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E2F90 XB1.2.1 ? PC1.2 F0x0097F140 PC1.1 0x0072E400 PC1.0 0x0072E6C0 XB1.0 ?.
    virtual NiBlendInterpolator* CreateBlendInterpolator(UInt16 usIndex = 0,
        bool bManagerControlled = false, bool bAccumulateAnimations = false,
        float fWeightThreshold = 0.0f, UInt8 ucArraySize = 2) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D0880 XB1.2.1 0x82665B28 PC1.2 0x0096B5A0 PC1.1 0x0072E700 PC1.0 0x0072E9B0 XB1.0 ?.
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006D5220 XB1.2.1 ? PC1.2 F0x00971980 PC1.1 F0x007754B0 PC1.0 F0x00775730 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006D0680 XB1.2.1 ? PC1.2 F0x0097F1C0 PC1.1 F0x0072E470 PC1.0 F0x00782C80 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator,
        UInt16 usIndex) const;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D1280 XB1.2.1 0x82666A28 PC1.2 0x0096BFA0 PC1.1 0x0072F060 PC1.0 0x0072F310 XB1.0 ?.
    virtual NiPoint3* GetVertexData();
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D07B0 XB1.2.1 0x82666440 PC1.2 0x0096B4D0 PC1.1 0x0072E630 PC1.0 0x0072E8E0 XB1.0 ?.
    virtual void CalculateMorphBound();
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D12F0 XB1.2.1 0x82666AE0 PC1.2 0x0096C010 PC1.1 0x0072F130 PC1.0 0x0072F3E0 XB1.0 ?.
    virtual ~NiGeomMorpherController();

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D11F0 XB1.2.1 0x826669A8 PC1.2 0x0096BF10 PC1.1 0x0072EFB0 PC1.0 0x0072F260 XB1.0 ?.
    void SetMorphData(NiMorphData* pkData, bool bCalculateMorphBound = true);
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D10F0 XB1.2.1 0x82666720 PC1.2 0x0096BE10 PC1.1 0x0072EEE0 PC1.0 0x0072F190 XB1.0 ?.
    void AllocateInterpArray(UInt16 usCount);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D0B60 XB1.2.1 0x82665FC0 PC1.2 0x0096B880 PC1.1 0x0072E9B0 PC1.0 0x0072EC60 XB1.0 ?.
    void GenMorphInterp(float fTime);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006D0C30 XB1.2.1 0x826660D8 PC1.2 0x0096B950 PC1.1 - PC1.0 - XB1.0 -.
    void GenMorphInterpD();
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D1480 XB1.2.1 0x82666D08 PC1.2 0x0096C1A0 PC1.1 0x0072F1F0 PC1.0 0x0072F4A0 XB1.0 ?.
    void CopyMembers(NiGeomMorpherController* dest,
        NiCloningProcess& cloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D0690 XB1.2.1 0x82665EB8 PC1.2 0x0096B3B0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumTargets() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiMorphData::MorphTarget* GetTarget(UInt32 index) const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetWeight(UInt32 index);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWeight(UInt32 uiIndex, float fWeight);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetUpdateNormals() const;

    NiDeclareFlags(UInt16);              // 3C
protected:
    NiTArray<float> m_fWeights;         // 40. Name src: OR PDB
    NiPointer<NiMorphData> m_spMorphData; // 50. Name src: Gamebryo 1.2.2.6
    NiPointer<NiInterpolator>* m_aspInterpolators; // 54. Name src: Gamebryo 1.2.2.6
    bool m_bNeedPreDisplay;             // 58. Name src: Gamebryo 1.2.2.6
    bool m_bIgnoreBaseTarget;           // 59. Name src: Gamebryo 1.2.2.6
    bool m_bAlwaysUpdate;               // 5A. Name src: Gamebryo 1.2.2.6
    bool m_bBoundCalculated;            // 5B. Name src: Gamebryo 1.2.2.6
#ifdef VIBLIVION
    bool m_bMorphCurrent;               // the target's vertices hold the morph of the current weights
#endif

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetNumVertsPerTarget() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIncrementalUpdate(bool bIncrement);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetIncrementalUpdate() const;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiMorphData::MorphTarget* GetTargets() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsVertexController() const;
public:
    enum
    {
        MAX_POS = 6,
    };
public:
    enum
    {
        UPDATENORMAL_MASK = 1,
    };

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetParallelUpdateEnabled();

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetParallelUpdateEnabled(bool bEnable);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetUpdateNormals(bool bUpdateNormals);
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherController.inl"

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiGeomMorpherController::GetParallelUpdateEnabled()
{
    return ms_bParallelUpdateEnabled;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeomMorpherController::SetParallelUpdateEnabled(bool bEnable)
{
    ms_bParallelUpdateEnabled = bEnable;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeomMorpherController::SetUpdateNormals(bool bUpdateNormals)
{
    SetBit(bUpdateNormals, UPDATENORMAL_MASK);
}

#endif
