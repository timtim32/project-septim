// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherUpdateTask.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMorphData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParallelUpdateTaskManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>

// INIT PC1.2.1 0x00A03180 XB1.2.1 ? PC1.2 0x00A0FA80 PC1.1 0x009DD100 PC1.0 0x009CBAB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CE30 XB1.2.1 0x82A86454 PC1.2 0x00BA7A38 PC1.1 0x00B62A68 PC1.0 0x00B48DE8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiGeomMorpherController, NiInterpController);

UInt32 IsParallelUpdateActive();

// Name src: inferred.
// FUNCTION PC1.2.1 0x006D0660 XB1.2.1 ? PC1.2 0x0096B390 PC1.1 - PC1.0 - XB1.0 ?.
bool NiParallelUpdateTaskManager::AddTaskGrouped(
    NiTask* task, TaskPriority priority)
{
    return AddTask_Internal(false, task, priority, true);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiGeomMorpherController::NiGeomMorpherController(NiMorphData* data)
    : m_spMorphData(data), m_aspInterpolators(0)
{
    m_uFlags = 0;
    m_bNeedPreDisplay = false;
    m_bIgnoreBaseTarget = false;
    m_bAlwaysUpdate = false;
    m_bBoundCalculated = false;
#ifdef VIBLIVION
    m_bMorphCurrent = false;
#endif
    if (data)
        AllocateInterpArray(static_cast<UInt16>(data->GetNumTargets()));
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D12F0 XB1.2.1 0x82666AE0 PC1.2 0x0096C010 PC1.1 0x0072F130 PC1.0 0x0072F3E0 XB1.0 ?.
NiGeomMorpherController::~NiGeomMorpherController()
{
    m_spMorphData = 0;
    AllocateInterpArray(0);
}

// GLOBAL PC1.2.1 0x00B3CE19 XB1.2.1 ? PC1.2 0x00BA7A21 PC1.1 0x00B62A65 PC1.0 0x00B48DE5 XB1.0 ?. Name src: OR PDB
bool NiGeomMorpherController::ms_bParallelUpdateEnabled;

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D06A0 XB1.2.1 0x82665ED8 PC1.2 0x0096B3C0 PC1.1 0x0072E480 PC1.0 0x0072E730 XB1.0 ?.
void NiGeomMorpherController::ResetTimeExtrema()
{
    if (GetManagerControlled())
    {
        // Do nothing if this controller is being controlled by a manager.
        return;
    }

    unsigned int uiNumTargets = GetNumTargets();

    m_fLoKeyTime = NI_INFINITY;
    m_fHiKeyTime = -NI_INFINITY;

    for (unsigned int uiI = 0; uiI < uiNumTargets; uiI++)
    {
        NiInterpolator* pkInterp = GetInterpolator(uiI);
        if (pkInterp)
        {
            float fHi = -NI_INFINITY;
            float fLo = NI_INFINITY;
            pkInterp->GetActiveTimeRange(fLo, fHi);
            
            if (fLo < m_fLoKeyTime)
                m_fLoKeyTime = fLo;
            if (fHi > m_fHiKeyTime)
                m_fHiKeyTime = fHi;
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D0690 XB1.2.1 0x82665EB8 PC1.2 0x0096B3B0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiGeomMorpherController::GetNumTargets() const
{
    return m_spMorphData ? m_spMorphData->GetNumTargets() : 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D0A40 XB1.2.1 0x82666550 PC1.2 0x0096B760 PC1.1 0x0072E890 PC1.0 0x0072EB40 XB1.0 ?.
UInt16 NiGeomMorpherController::GetInterpolatorCount() const
{
    return (unsigned short) GetNumTargets();
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiGeomMorpherController::GetWeight(UInt32 index)
{
    float stored = 0.0f;
    if (index < m_fWeights.GetSize()) stored = m_fWeights.GetAt(index);
    return stored;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeomMorpherController::SetWeight(UInt32 index, float weight)
{
    if (index < m_fWeights.GetSize()) m_fWeights.SetAt(index, weight);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D0A50 XB1.2.1 0x82665E60 PC1.2 0x0096B770 PC1.1 0x0072E8A0 PC1.0 0x0072EB50 XB1.0 ?.
const char* NiGeomMorpherController::GetInterpolatorID(UInt16 usIndex)
{
    assert (usIndex < GetInterpolatorCount());
    NiMorphData::MorphTarget* pkTarget = m_spMorphData->GetTarget(usIndex);
    assert(pkTarget);
    return pkTarget->GetName();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D0A80 XB1.2.1 0x82666578 PC1.2 0x0096B7A0 PC1.1 0x0072E8D0 PC1.0 0x0072EB80 XB1.0 ?.
UInt16 NiGeomMorpherController::GetInterpolatorIndex(const char* pcID) const
{
    if (pcID == NULL)
        return INVALID_INDEX;

    for (unsigned short us = 0; us < GetNumTargets(); us++)
    {
        NiMorphData::MorphTarget* pkTarget = 
            m_spMorphData->GetTarget(us);
        assert(pkTarget);
        if (NiStricmp(pkTarget->GetName(), pcID) == 0)
            return us;
    }

    return INVALID_INDEX;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_aspInterpolators -> m_pkInterpItems).
// FUNCTION PC1.2.1 0x006D0B00 XB1.2.1 0x82665E98 PC1.2 0x0096B820 PC1.1 0x0072E950 PC1.0 0x0072EC00 XB1.0 ?.
NiInterpolator* NiGeomMorpherController::GetInterpolator(UInt16 usIndex) const
{
    assert(m_pkInterpItems != NULL);
    assert(usIndex < GetInterpolatorCount());
    return m_aspInterpolators[usIndex];
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D0B10 XB1.2.1 0x82665EA8 PC1.2 0x0096B830 PC1.1 0x0072E960 PC1.0 0x0072EC10 XB1.0 ?.
void NiGeomMorpherController::SetInterpolator(NiInterpolator* pkInterpolator, UInt16 usIndex)
{
    assert(m_pkInterpItems != NULL);
    assert(usIndex < GetInterpolatorCount());
    assert(!pkInterpolator || InterpolatorIsCorrectType(pkInterpolator,
        usIndex));
    m_aspInterpolators[usIndex] = pkInterpolator;
}
//---------------------------------------------------------------------------

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D13C0 XB1.2.1 0x82666BA8 PC1.2 0x0096C0E0 PC1.1 0x0072E530 PC1.0 0x0072E7E0 XB1.0 ?.
void NiGeomMorpherController::Update(float fTime)
{
    if (!m_spMorphData)
    {
        return;
    }

    if (GetManagerControlled())
    {
        m_bNeedPreDisplay = true;
        m_fScaledTime = INVALID_TIME;
    }
    else if(!DontDoUpdate(fTime) || m_bAlwaysUpdate)
    {
        m_bNeedPreDisplay = true;
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: no morph here (OnPreDisplay does it); target held in a local.
    NiGeometry* pkGeom = static_cast<NiGeometry*>(m_pTarget);
    if (pkGeom && m_bNeedPreDisplay)
    {
        if (NiGeomMorpherController::ms_bParallelUpdateEnabled &&
            static_cast<UInt8>(IsParallelUpdateActive()) &&
            pkGeom->GetModelData()->GetRefCount() == 1)
        {
            NiGeomMorpherUpdateTask* pkTask =
                NiGeomMorpherUpdateTask::GetFreeObject();

            if (pkTask)
            {
                pkTask->SetController(this, static_cast<NiGeometry*>(m_pTarget));
                if (!NiParallelUpdateTaskManager::ms_pkManager->AddTaskGrouped(pkTask,
                    NiTaskManager::HIGH))
                    pkTask->Clear();
            }
        }
    }
#else
    if (m_pTarget && m_bNeedPreDisplay)
    {
        GenMorphInterp(m_fScaledTime);
#ifdef VIBLIVION
        // A controller manager updates its morphs every frame, so a still morph (Bravil's Night Mother statue and its
        // three children) is rebuilt and, as VOLATILE data, repacked into the dynamic buffer every frame. When the
        // weights haven't changed, keep last frame's vertices; and before the renderer first places the data, make it
        // MUTABLE so it gets its own buffer and is repacked only when the morph marks it changed.
        NiGeometry* pkMorphGeom = static_cast<NiGeometry*>(m_pTarget);
        NiGeometryData* pkMorphData = pkMorphGeom->GetModelData();
        if (!m_bIgnoreBaseTarget && pkMorphData && pkMorphData->GetRefCount() == 1)
        {
            if (pkMorphData->GetConsistency() == NiGeometryData::VOLATILE && !pkMorphData->GetRendererData() &&
                !pkMorphGeom->GetSkinInstance())
                pkMorphData->SetConsistency(NiGeometryData::MUTABLE);
            if (m_bMorphCurrent)
                m_bNeedPreDisplay = false;
        }
        else
            m_bMorphCurrent = false;
        if (m_bNeedPreDisplay &&
            NiGeomMorpherController::ms_bParallelUpdateEnabled &&
#else
        if (NiGeomMorpherController::ms_bParallelUpdateEnabled &&
#endif
            static_cast<UInt8>(IsParallelUpdateActive()) &&
            static_cast<NiGeometry*>(m_pTarget)->GetModelData()->GetRefCount()
                == 1)
        {
            NiGeomMorpherUpdateTask* pkTask =
                NiGeomMorpherUpdateTask::GetFreeObject();

            if (pkTask)
            {
                pkTask->SetController(this, static_cast<NiGeometry*>(m_pTarget));
                if (!NiParallelUpdateTaskManager::ms_pkManager->AddTaskGrouped(pkTask,
                    NiTaskManager::HIGH))
                    pkTask->Clear();
            }
        }
    }
#endif

}

void NiAccumulateWeightedPoints(NiPoint3* dest, float weight,
    const NiPoint3* src, int count);

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D0B60 XB1.2.1 0x82665FC0 PC1.2 0x0096B880 PC1.1 0x0072E9B0 PC1.0 0x0072EC60 XB1.0 ?.
void NiGeomMorpherController::GenMorphInterp(float fTime)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: weight update and vertex accumulation in one pass (no GenMorphInterpD split).
    NiPoint3* vertices = GetVertexData();
    UInt32 targetCount = m_spMorphData->GetNumTargets();
    UInt32 vertexCount =
        static_cast<NiGeometry*>(m_pTarget)->GetModelData()->GetVertexCount();
    for (UInt32 i = 0; i < targetCount; ++i)
    {
        NiInterpolator* pkInterp = GetInterpolator(static_cast<UInt16>(i));
        float fFrac = GetWeight(i);
        if (i == 0 && m_spMorphData->GetRelativeTargets())
            fFrac = m_bIgnoreBaseTarget ? 0.0f : 1.0f;
        else if (!pkInterp ||
            !pkInterp->Update(m_fScaledTime, m_pTarget, fFrac))
            continue;
        SetWeight(i, fFrac);
    }
    if (!m_bIgnoreBaseTarget)
        memset(vertices, 0, vertexCount * sizeof(NiPoint3));
    for (UInt32 k = 0; k < targetCount; ++k)
    {
        float weight = 0.0f;
        if (k < m_fWeights.GetSize()) weight = m_fWeights.GetAt(k);
        if (weight >= 0.001f || weight <= -0.001f)
            NiAccumulateWeightedPoints(vertices, weight,
                m_spMorphData->GetTargets()[k].GetTargetVerts(), vertexCount);
    }
#else
    UInt32 targetCount = m_spMorphData->GetNumTargets();
    for (UInt32 i = 0; i < targetCount; ++i)
    {
        NiInterpolator* pkInterp = GetInterpolator(static_cast<UInt16>(i));
        float fFrac = GetWeight(i);
        if (i == 0 && m_spMorphData->GetRelativeTargets())
            fFrac = m_bIgnoreBaseTarget ? 0.0f : 1.0f;
        else if (!pkInterp ||
            !pkInterp->Update(m_fScaledTime, m_pTarget, fFrac))
            continue;
#ifdef VIBLIVION
        if (GetWeight(i) != fFrac)
            m_bMorphCurrent = false;
#endif
        SetWeight(i, fFrac);
    }
#endif
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // 1.2 addition
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006D0C30 XB1.2.1 0x826660D8 PC1.2 0x0096B950 PC1.1 - PC1.0 - XB1.0 -.
void NiGeomMorpherController::GenMorphInterpD()
{
    NiPoint3* vertices = GetVertexData();
    UInt32 targetCount = m_spMorphData->GetNumTargets();
    UInt32 vertexCount =
        static_cast<NiGeometry*>(m_pTarget)->GetModelData()->GetVertexCount();
    if (!m_bIgnoreBaseTarget)
        memset(vertices, 0, vertexCount * sizeof(NiPoint3));
    for (UInt32 i = 0; i < targetCount; ++i)
    {
        float weight = 0.0f;
        if (i < m_fWeights.GetSize()) weight = m_fWeights.GetAt(i);
        if (weight >= 0.001f || weight <= -0.001f)
            NiAccumulateWeightedPoints(vertices, weight,
                m_spMorphData->GetTargets()[i].GetTargetVerts(), vertexCount);
    }
}
#endif

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x006D0760 XB1.2.1 0x82665A98 PC1.2 0x0096B480 PC1.1 0x0072E5E0 PC1.0 0x0072E890 XB1.0 ?.
void NiGeomMorpherController::SetTarget(NiObjectNET* pkTarget)
{
    if (pkTarget->IsGeometry())
    {
        NiTimeController::SetTarget(pkTarget);
        if (m_spMorphData)
        {
            CalculateMorphBound();
            m_bBoundCalculated = true;
        }
    }
    else
    {
        NiTimeController::SetTarget(NULL);
    }
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006D0CF0 XB1.2.1 0x826661C0 PC1.2 0x0096BA10 PC1.1 0x0072EB10 PC1.0 0x0072EDC0 XB1.0 ?.
void NiGeomMorpherController::OnPreDisplay()
{
    if (!m_pTarget || !m_bNeedPreDisplay) return;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    GenMorphInterp(m_fScaledTime);
#else
    GenMorphInterpD();
#endif
    NiGeometryData* pkData =
        static_cast<NiGeometry*>(m_pTarget)->GetModelData();
    pkData->MarkAsChanged(NiGeometryData::VERTEX_MASK);
        
        // If the base has normals and the application wants them 
        // updated, do so.

        if (GetUpdateNormals() && pkData->GetNormals())
            pkData->CalculateNormals();
            
    m_bNeedPreDisplay = false;
#ifdef VIBLIVION
    m_bMorphCurrent = !m_bIgnoreBaseTarget;   // Update: until the weights change
#endif
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D07B0 XB1.2.1 0x82666440 PC1.2 0x0096B4D0 PC1.1 0x0072E630 PC1.0 0x0072E8E0 XB1.0 ?.
void NiGeomMorpherController::CalculateMorphBound()
{
    // Calculate morph bound by combining bounds of all targets
    // Assumes no target will have a weight of greater than 1.0f or less
    //   than 0.0f, and that the sum of weights will be 1.0f, or the bound 
    //   may be invalid.

    assert(m_pTarget);

    NiBound kBound;
    unsigned int uiNumTargets = m_spMorphData->GetNumTargets();
    if (uiNumTargets)
    {
        NiMorphData::MorphTarget* pkTarget = m_spMorphData->GetTarget(0);
        kBound.ComputeFromData(m_spMorphData->GetNumVertsPerTarget(),
            pkTarget->GetTargetVerts());

        for (unsigned int i = 1; i < uiNumTargets; i++)
        {
            pkTarget = m_spMorphData->GetTarget(i);
            NiBound kTargetBound;
            kTargetBound.ComputeFromData(
                m_spMorphData->GetNumVertsPerTarget(),
                pkTarget->GetTargetVerts());
            kBound.Merge(&kTargetBound);
        }
    }
    else
    {
        kBound.SetCenterAndRadius(NiPoint3::ZERO, 0.0f);
    }

    // Set the target's bound
    ((NiGeometry*)m_pTarget)->SetModelBound(kBound);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D0880 XB1.2.1 0x82665B28 PC1.2 0x0096B5A0 PC1.1 0x0072E700 PC1.0 0x0072E9B0 XB1.0 ?.
void NiGeomMorpherController::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    for (unsigned int uiTarget = 0; uiTarget < 
         m_spMorphData->GetNumTargets();  uiTarget++)
    {
        NiInterpolator* pkInterp = GetInterpolator(uiTarget);
        if (pkInterp)
            pkInterp->GuaranteeTimeRange(fStartTime, fEndTime);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D08D0 XB1.2.1 0x82665BD0 PC1.2 0x0096B5F0 PC1.1 0x0072E750 PC1.0 0x0072EA00 XB1.0 ?.
void NiGeomMorpherController::ProcessClone(NiCloningProcess& kCloning)
{
    NiInterpController::ProcessClone(kCloning);

    for (unsigned short us = 0; us < GetInterpolatorCount(); us++)
    {
        if (m_aspInterpolators[us])
        {
            m_aspInterpolators[us]->ProcessClone(kCloning);
        }
    }
}

bool NiGeomMorpherController::ms_bAlwaysUpdateClone;

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D1480 XB1.2.1 0x82666D08 PC1.2 0x0096C1A0 PC1.1 0x0072F1F0 PC1.0 0x0072F4A0 XB1.0 ?.
void NiGeomMorpherController::CopyMembers(NiGeomMorpherController* pkDest, NiCloningProcess& kCloning)
{
    NiInterpController::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;

    if (m_spMorphData)
        pkDest->SetMorphData(m_spMorphData, pkDest->m_pTarget != 0);
    if (NiGeomMorpherController::ms_bAlwaysUpdateClone)
    {
        m_bAlwaysUpdate = true;
        pkDest->SetAlwaysUpdate(true);
    }
    for (UInt16 i = 0; i < GetInterpolatorCount(); ++i)
    {
        if (m_aspInterpolators[i])
            pkDest->SetInterpolator(static_cast<NiInterpolator*>(
                m_aspInterpolators[i]->CreateSharedClone(kCloning)), i);
        else
            pkDest->SetInterpolator(0, i);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D1750 XB1.2.1 0x82667420 PC1.2 0x0096C470 PC1.1 0x0072F4A0 PC1.0 0x0072F750 XB1.0 ?.
NiObject* NiGeomMorpherController::CreateClone(NiCloningProcess& kCloning)
{
    NiGeomMorpherController* pkClone = new NiGeomMorpherController;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006D0D30 XB1.2.1 0x82666EB8 PC1.2 0x0096BA50 PC1.1 0x0072EB60 PC1.0 0x0072EE10 XB1.0 ?.
void NiGeomMorpherController::LoadBinary(NiStream& kStream)
{
    NiInterpController::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x0A000102)
        m_uFlags = static_cast<UInt16>(
            (kStream.GetLastNiTimeControllerFlags() >> 5) & 0x3F);
    else
        NiStreamLoadBinary(kStream, m_uFlags);
    kStream.ReadLinkID();
    if (kStream.GetFileVersion() >= 0x04000002)
    {
        UInt8 bAlwaysUpdate;
        NiStreamLoadBinary(kStream, bAlwaysUpdate);
        m_bAlwaysUpdate = bAlwaysUpdate != 0;
    }
    if (kStream.GetFileVersion() >= 0x0A010068)
        kStream.ReadMultipleLinkIDs();
    if (kStream.m_BSStreamHeader.uiVersion >= 10)
    {
        UInt32 iweights;
        NiStreamLoadBinary(kStream, iweights);
        m_fWeights.SetSize(iweights);
        for (UInt32 I = 0; I < iweights; ++I)
        {
            float fw;
            NiStreamLoadBinary(kStream, fw);
            SetWeight(I, fw);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006D15D0 XB1.2.1 0x82667048 PC1.2 0x0096C2F0 PC1.1 0x0072F330 PC1.0 0x0072F5E0 XB1.0 ?.
void NiGeomMorpherController::LinkObject(NiStream& kStream)
{
    NiInterpController::LinkObject(kStream);
    m_spMorphData = static_cast<NiMorphData*>(kStream.GetObjectFromLinkID());
    if (m_spMorphData && m_spMorphData->GetNumTargets() > 0)
        AllocateInterpArray(m_spMorphData->GetNumTargets());
    else
        AllocateInterpArray(0);
    if (kStream.GetFileVersion() < 0x0A010068 && m_spMorphData)
    {
        UInt32 uiNumTargets = m_spMorphData->GetNumTargets();
        for (UInt32 i = 0; i < uiNumTargets; ++i)
        {
            NiInterpolator* pkInterp = GetTarget(i)->GetLegacyInterpolator();
            SetInterpolator(pkInterp, static_cast<UInt16>(i));
        }
    }
    else
    {
        UInt32 uiSize = kStream.GetNumberOfLinkIDs();
        if (uiSize)
        {
            m_fWeights.SetSize(uiSize);
            for (UInt32 i = 0; i < uiSize; ++i)
                m_fWeights.SetAt(i, 0.0f);
            for (UInt32 i = 0; i < uiSize; ++i)
            {
                NiInterpolator* pkInterp = static_cast<NiInterpolator*>(
                    kStream.GetObjectFromLinkID());
                SetInterpolator(pkInterp, static_cast<UInt16>(i));
            }
        }
    }
    if (m_spMorphData && kStream.GetFileVersion() <= 0x0401000C)
        GuaranteeTimeRange(m_fLoKeyTime, m_fHiKeyTime);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D0920 XB1.2.1 0x82665C68 PC1.2 0x0096B640 PC1.1 0x0072E7A0 PC1.0 0x0072EA50 XB1.0 ?.
bool NiGeomMorpherController::RegisterStreamables(NiStream& kStream)
{
    if (!NiInterpController::RegisterStreamables(kStream))
        return false;

    if (m_spMorphData)
        m_spMorphData->RegisterStreamables(kStream);

    for (unsigned short us = 0; us < GetInterpolatorCount(); us++)
    {
        NiInterpolator* pkInterp = GetInterpolator(us);
        if(pkInterp)
        {
            pkInterp->RegisterStreamables(kStream);
        }
    }

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006D0E80 XB1.2.1 0x82667200 PC1.2 0x0096BBA0 PC1.1 0x0072ECB0 PC1.0 0x0072EF60 XB1.0 ?.
void NiGeomMorpherController::SaveBinary(NiStream& kStream)
{
    NiInterpController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uFlags);

    kStream.SaveLinkID(m_spMorphData);

    NiBool bAlwaysUpdate = m_bAlwaysUpdate;
    NiStreamSaveBinary(kStream, bAlwaysUpdate);
    UInt32 uiInterpCount = GetInterpolatorCount();
    NiStreamSaveBinary(kStream, uiInterpCount);
    for (UInt16 I = 0; I < uiInterpCount; ++I)
    {
        NiInterpolator* pkInterp = GetInterpolator(I);
        kStream.SaveLinkID(pkInterp);
    }
    NiStreamSaveBinary(kStream, uiInterpCount);
    for (UInt32 I = 0; I < uiInterpCount; ++I)
    {
        float fw = 0.0f;
        if (I < m_fWeights.GetSize())
            fw = m_fWeights.GetAt(I);
        NiStreamSaveBinary(kStream, +fw);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D0990 XB1.2.1 0x82665D50 PC1.2 0x0096B6B0 PC1.1 0x0072E800 PC1.0 0x0072EAB0 XB1.0 ?.
bool NiGeomMorpherController::IsEqual(NiObject* pkObject)
{
    if (!NiInterpController::IsEqual(pkObject))
        return false;

    NiGeomMorpherController* pkMorph = (NiGeomMorpherController*) pkObject;

    if (!m_spMorphData->IsEqual(pkMorph->m_spMorphData))
        return false;

    for (unsigned short us = 0; us < GetInterpolatorCount(); us++)
    {
        if (!pkMorph->GetInterpolator(us)->IsEqual(GetInterpolator(us)))
            return false;
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
// FUNCTION PC1.2.1 0x006D0FE0 XB1.2.1 0x82666620 PC1.2 0x0096BD00 PC1.1 0x0072EDF0 PC1.0 0x0072F0A0 XB1.0 ?.
NiInterpolator* NiGeomMorpherController::CreatePoseInterpolator(UInt16 usIndex)
{
    float fValue = GetWeight(usIndex);

    NiFloatInterpolator* pkPoseInterp = 
        new NiFloatInterpolator(fValue);
    return pkPoseInterp;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D1070 XB1.2.1 0x82666698 PC1.2 0x0096BD90 PC1.1 0x0072EE70 PC1.0 0x0072F120 XB1.0 ?.
void NiGeomMorpherController::SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex)
{
    UInt32 weightIndex = usIndex;
    float weight = 0.0f;
    if (weightIndex < m_fWeights.GetSize())
        weight = m_fWeights.GetAt(weightIndex);
    NiFloatInterpolator* pkPoseInterp;
    if (!pkInterp)
        pkPoseInterp = 0;
    else
    {
        bool isKind = pkInterp->IsKindOf(&NiFloatInterpolator::ms_RTTI);
        pkPoseInterp = isKind ?
            static_cast<NiFloatInterpolator*>(pkInterp) : 0;
    }
    pkPoseInterp->SetPoseValue(weight);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E2F90 XB1.2.1 ? PC1.2 F0x0097F140 PC1.1 0x0072E400 PC1.0 0x0072E6C0 XB1.0 ?.
NiBlendInterpolator* NiGeomMorpherController::CreateBlendInterpolator(
    UInt16, bool bManagerControlled, bool, float fWeightThreshold,
    UInt8 ucArraySize) const
{
    return new NiBlendFloatInterpolator(
        bManagerControlled, fWeightThreshold, ucArraySize);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006D0680 XB1.2.1 ? PC1.2 F0x0097F1C0 PC1.1 F0x0072E470 PC1.0 F0x00782C80 XB1.0 ?.
bool NiGeomMorpherController::InterpolatorIsCorrectType(
    NiInterpolator* pkInterpolator, UInt16 usIndex) const
{
    return pkInterpolator && pkInterpolator->IsFloatValueSupported();
}

// FUNCTION PC1.2.1 0x006D1730 XB1.2.1 0x826673D0 PC1.2 0x0096C450 PC1.1 0x0072F480 PC1.0 0x0072F730 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D1520 XB1.2.1 0x82666E10 PC1.2 0x0096C240 PC1.1 0x0072F290 PC1.0 0x0072F540 XB1.0 ?.
NiObject* NiGeomMorpherController::CreateObject()
{
    return new NiGeomMorpherController;
}

// FUNCTION PC1.2.1 0x004BCBC0 XB1.2.1 ? PC1.2 0x004BC8E0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiGeomMorpherController::IsVertexController() const
{
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006D5220 XB1.2.1 ? PC1.2 F0x00971980 PC1.1 F0x007754B0 PC1.0 F0x00775730 XB1.0 ?.
bool NiGeomMorpherController::TargetIsRequiredType() const
{
    return NiGeometry::IsKindOf(&NiGeometry::ms_RTTI, m_pTarget);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D10F0 XB1.2.1 0x82666720 PC1.2 0x0096BE10 PC1.1 0x0072EEE0 PC1.0 0x0072F190 XB1.0 ?.
inline void NiGeomMorpherController::AllocateInterpArray(UInt16 usCount)
{
    delete [] m_aspInterpolators;
    if (usCount)
        m_aspInterpolators = new NiPointer<NiInterpolator>[usCount];
    else
        m_aspInterpolators = 0;
    UInt32 size = usCount;
    m_fWeights.SetSize(size);
    UInt32 I = 0;
    if (I < size)
    {
        float zero = 0.0f;
        do
        {
            m_fWeights.SetAt(I, zero);
        }
        while (++I < size);
    }
}
