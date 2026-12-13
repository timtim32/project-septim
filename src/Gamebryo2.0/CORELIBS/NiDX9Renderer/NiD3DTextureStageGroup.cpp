// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DTextureStageGroup.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPool.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// Donor: Gamebryo 2.3 NiD3DTextureStageGroup.cpp.

// GLOBAL PC1.2.1 0x00B42834 XB1.2.1 0x82A8479C PC1.2 0x00BA3C6C PC1.1 0x00B00E54 PC1.0 0x00AE71D4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiD3DRenderState* NiD3DTextureStageGroup::ms_pkD3DRenderState;
// GLOBAL PC1.2.1 0x00B42838 XB1.2.1 ? PC1.2 0x00BA3C70 PC1.1 0x00B00E58 PC1.0 0x00AE71D8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiTObjectPool<NiD3DTextureStageGroup>* NiD3DTextureStageGroup::ms_pkTextureStageGroupPool;
#ifdef VIBLIVION
// Per stage: the group last applied, its stamp then, and the stage's stamp after.
static const NiD3DTextureStageGroup* s_apkLastStageGroup[16];
static UInt32 s_auiLastGroupStamp[16];
static UInt32 s_auiLastStageStamp[16];
void NiD3DTextureStageGroup::Touch()
{
    m_uiTes4Stamp = ++NiD3DRenderState::ms_uiStateStamp;
}
#endif

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00772F30 XB1.2.1 ? PC1.2 0x008B37C0 PC1.1 0x006D7D10 PC1.0 0x006D7D60 XB1.0 ?.
NiD3DTextureStageGroup::NiD3DTextureStageGroup()
    : m_bRendererOwned(false), m_uiNumSavedStages(0), m_uiSavedStageArrayIter(0),
      m_uiNumStages(0), m_uiStageArrayIter(0), m_uiNumSavedSamplers(0),
      m_uiSavedSamplerArrayIter(0), m_uiNumSamplers(0), m_uiSamplerArrayIter(0),
      m_uiNumUseMapValue(0)
{
    memset(m_auiSavedStageArray, 0, sizeof(m_auiSavedStageArray));
    memset(m_abSavedStageValid, 0, sizeof(m_abSavedStageValid));
    memset(m_auiStageArray, 0, sizeof(m_auiStageArray));
    memset(m_abStageValid, 0, sizeof(m_abStageValid));
    memset(m_auiSavedSamplerArray, 0, sizeof(m_auiSavedSamplerArray));
    memset(m_abSavedSamplerValid, 0, sizeof(m_abSavedSamplerValid));
    memset(m_auiSamplerArray, 0, sizeof(m_auiSamplerArray));
    memset(m_abSamplerValid, 0, sizeof(m_abSamplerValid));
    memset(m_abSamplerUseMapValue, 0, sizeof(m_abSamplerUseMapValue));
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiTPool -> NiTObjectPool).
// FUNCTION PC1.2.1 0x007734A0 XB1.2.1 ? PC1.2 0x008B3D30 PC1.1 0x006D8230 PC1.0 0x006D8280 XB1.0 ?.
void NiD3DTextureStageGroup::InitializePools()
{
    ms_pkTextureStageGroupPool = new 
        NiTObjectPool<NiD3DTextureStageGroup>;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00773580 XB1.2.1 ? PC1.2 0x008B3E10 PC1.1 0x006D8310 PC1.0 0x006D8360 XB1.0 ?.
void NiD3DTextureStageGroup::ShutdownPools()
{
    delete ms_pkTextureStageGroupPool;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00772FF0 XB1.2.1 ? PC1.2 0x008B3880 PC1.1 0x006D7DD0 PC1.0 0x006D7E20 XB1.0 ?.
void NiD3DTextureStageGroup::SetStageState(UInt32 state, UInt32 value, bool bSave)
{
#ifdef VIBLIVION
    Touch();
#endif
    UInt16 index = g_auiTextureStageStateMap[state];
    if (index >= STAGEARRAYSIZE)
        return;

    // Determine the mapping used
    if (bSave)
    {
        if (m_abSavedStageValid[index])
        {
            m_auiSavedStageArray[index] = value;
            return;
        }
        if (m_abStageValid[index])
        {
            m_abStageValid[index] = false;
            m_abSavedStageValid[index] = true;
            m_auiSavedStageArray[index] = value;
            m_uiNumStages--;
            m_uiNumSavedStages++;
        }
        m_abSavedStageValid[index] = true;
        m_auiSavedStageArray[index] = value;
        m_uiNumSavedStages++;
    }
    else
    {
        if (m_abStageValid[index])
        {
            m_auiStageArray[index] = value;
            return;
        }
        if (m_abSavedStageValid[index])
        {
            m_abSavedStageValid[index] = false;
            m_abStageValid[index] = true;
            m_auiStageArray[index] = value;
            m_uiNumStages++;
            m_uiNumSavedStages--;
        }
        m_abStageValid[index] = true;
        m_auiStageArray[index] = value;
        m_uiNumStages++;
    }
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007730A0 XB1.2.1 ? PC1.2 0x008B3930 PC1.1 0x006D7E80 PC1.0 0x006D7ED0 XB1.0 ?.
bool NiD3DTextureStageGroup::GetStageState(UInt32 state, UInt32& value, bool& bSave)
{
    UInt16 index = g_auiTextureStageStateMap[state];
    if (index < STAGEARRAYSIZE)
    {
        if (m_abStageValid[index])
        {
            value = m_auiStageArray[index];
            bSave = false;
            return true;
        }
        else if (m_abSavedStageValid[index])
        {
            value = m_auiSavedStageArray[index];
            bSave = true;
            return true;
        }
    }

    // Wasn't found - return failure.
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00773100 XB1.2.1 0x825CC368 PC1.2 0x008B3990 PC1.1 0x006D7EE0 PC1.0 0x006D7F30 XB1.0 ?.
void NiD3DTextureStageGroup::SetSamplerState(UInt32 state, UInt32 value, bool bSave,
    bool bUseMapValue)
{
#ifdef VIBLIVION
    Touch();
#endif
    UInt16 index = NiD3DTextureStageGroup::ms_ausSamplerStateToArrayIndex[state];
    if (index >= SAMPLERARRAYSIZE)
        return;

    // Determine the mapping used
    if (bSave)
    {
        if (m_abSavedSamplerValid[index])
        {
            m_auiSavedSamplerArray[index] = value;
            if (bUseMapValue && !m_abSamplerUseMapValue[index])
                m_uiNumUseMapValue++;
            else if (!bUseMapValue && m_abSamplerUseMapValue[index])
                m_uiNumUseMapValue--;
            m_abSamplerUseMapValue[index] = bUseMapValue;
            return;
        }
        if (m_abSamplerValid[index])
        {
            m_abSamplerValid[index] = false;
            m_uiNumSamplers--;
            if (m_abSamplerUseMapValue[index])
                m_uiNumUseMapValue--;
            m_abSamplerUseMapValue[index] = false;
        }
        m_abSavedSamplerValid[index] = true;
        m_auiSavedSamplerArray[index] = value;
        m_uiNumSavedSamplers++;
        if (bUseMapValue)
            m_uiNumUseMapValue++;
        m_abSamplerUseMapValue[index] = bUseMapValue;
    }
    else
    {
        if (m_abSamplerValid[index])
        {
            m_auiSamplerArray[index] = value;
            if (bUseMapValue && !m_abSamplerUseMapValue[index])
                m_uiNumUseMapValue++;
            else if (!bUseMapValue && m_abSamplerUseMapValue[index])
                m_uiNumUseMapValue--;
            m_abSamplerUseMapValue[index] = bUseMapValue;
            return;
        }
        if (m_abSavedSamplerValid[index])
        {
            m_abSavedSamplerValid[index] = false;
            m_uiNumSavedSamplers--;
            if (m_abSamplerUseMapValue[index])
                m_uiNumUseMapValue--;
            m_abSamplerUseMapValue[index] = false;
        }
        m_abSamplerValid[index] = true;
        m_auiSamplerArray[index] = value;
        m_uiNumSamplers++;
        if (bUseMapValue)
            m_uiNumUseMapValue++;
        m_abSamplerUseMapValue[index] = bUseMapValue;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00773240 XB1.2.1 ? PC1.2 0x008B3AD0 PC1.1 0x006D8040 PC1.0 0x006D8090 XB1.0 ?.
void NiD3DTextureStageGroup::RemoveAllStageStates()
{
#ifdef VIBLIVION
    Touch();
#endif
    for (unsigned int i = 0; i < STAGEARRAYSIZE; i++)
    {
        m_abSavedStageValid[i] = false;
        m_abStageValid[i] = false;
    }
    m_uiNumStages = 0;
    m_uiNumSavedStages = 0;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00773270 XB1.2.1 ? PC1.2 0x008B3B00 PC1.1 0x006D8070 PC1.0 0x006D80C0 XB1.0 ?.
void NiD3DTextureStageGroup::RemoveAllSamplerStates()
{
#ifdef VIBLIVION
    Touch();
#endif
    for (unsigned int i = 0; i < SAMPLERARRAYSIZE; i++)
    {
        m_abSavedSamplerValid[i] = false;
        m_abSamplerValid[i] = false;
        m_abSamplerUseMapValue[i] = false;
    }
    m_uiNumSamplers = 0;
    m_uiNumSavedSamplers = 0;
    m_uiNumUseMapValue = 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00773440 XB1.2.1 ? PC1.2 0x008B3CD0 PC1.1 0x006D81D0 PC1.0 0x006D8220 XB1.0 ?.
UInt32 NiD3DTextureStageGroup::SetTextureStage(UInt32 uiStage)
{
#ifdef VIBLIVION
    // Skip the replay when this unchanged group was the last applied here and the stage hasn't changed since.
    if (uiStage < 16 && s_apkLastStageGroup[uiStage] == this && s_auiLastGroupStamp[uiStage] == m_uiTes4Stamp &&
        s_auiLastStageStamp[uiStage] == NiD3DRenderState::ms_auiStageStamp[uiStage])
        return NISHADERERR_OK;
#endif
    NiD3DError eStage = NISHADERERR_OK;
    if (uiStage < NiD3DPass::ms_uiMaxTextureBlendStages)
        eStage = SetAllStageStates(uiStage);
    NiD3DError eSampler = SetAllStageSamplers(uiStage);
#ifdef VIBLIVION
    if (uiStage < 16)
    {
        s_apkLastStageGroup[uiStage] = this;
        s_auiLastGroupStamp[uiStage] = m_uiTes4Stamp;
        s_auiLastStageStamp[uiStage] = NiD3DRenderState::ms_auiStageStamp[uiStage];
    }
#endif

    if (eStage != NISHADERERR_OK)
        return eStage;
    if (eSampler != NISHADERERR_OK)
        return eSampler;

    return NISHADERERR_OK;
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007732B0 XB1.2.1 ? PC1.2 0x008B3B40 PC1.1 0x006D80A0 PC1.0 0x006D80F0 XB1.0 ?.
UInt32 NiD3DTextureStageGroup::SetAllStageStates(UInt32 stage)
{
#ifdef VIBLIVION
    // Nearly every field already holds its value (98.6% at Bravil): compare against the render state here and make the
    // virtual setter call only for a change. The setter would do the same compare and nothing else.
    for (unsigned int i = 0; i < STAGEARRAYSIZE; i++)
    {
        UInt32 uiValue;
        if (m_abStageValid[i])
            uiValue = m_auiStageArray[i];
        else if (m_abSavedStageValid[i])
            uiValue = m_auiSavedStageArray[i];
        else
            continue;
        const UInt32 uiState = g_auiMappedTextureStageStates[i];
        if (!ms_pkD3DRenderState->QTextureStageStateIs(stage, g_auiTextureStageStateMap[uiState], uiValue))
            ms_pkD3DRenderState->SetTextureStageState(stage, uiState, uiValue, false);
    }
    return NISHADERERR_OK;
#else
    for (unsigned int i = 0; i < STAGEARRAYSIZE; i++)
    {
        if (m_abStageValid[i])
        {
            ms_pkD3DRenderState->SetTextureStageState(stage,
                g_auiMappedTextureStageStates[i], m_auiStageArray[i], false);
        }
        else if (m_abSavedStageValid[i])
        {
            ms_pkD3DRenderState->SetTextureStageState(stage,
                g_auiMappedTextureStageStates[i], m_auiSavedStageArray[i], false);
        }
    }

    return NISHADERERR_OK;
#endif
}

// Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00773330 XB1.2.1 ? PC1.2 0x008B3BC0 PC1.1 0x006D8100 PC1.0 0x006D8150 XB1.0 ?.
UInt32 NiD3DTextureStageGroup::SetAllStageSamplers(UInt32 stage)
{
#ifdef VIBLIVION
    // As SetAllStageStates.
    for (unsigned int i = 0; i < SAMPLERARRAYSIZE; i++)
    {
        UInt32 uiValue;
        if (m_abSamplerValid[i])
            uiValue = m_auiSamplerArray[i];
        else if (m_abSavedSamplerValid[i])
            uiValue = m_auiSavedSamplerArray[i];
        else
            continue;
        const UInt32 uiState = g_auiMappedSamplerStates[i];
        if (!ms_pkD3DRenderState->QSamplerStateIs(stage, ms_ausSamplerStateToArrayIndex[uiState], uiValue))
            ms_pkD3DRenderState->SetSamplerState(stage, uiState, uiValue, false);
    }
    return NISHADERERR_OK;
#else
    for (unsigned int i = 0; i < SAMPLERARRAYSIZE; i++)
    {
        if (m_abSamplerValid[i])
        {
            ms_pkD3DRenderState->SetSamplerState(stage,
                g_auiMappedSamplerStates[i], m_auiSamplerArray[i], false);
        }
        else if (m_abSavedSamplerValid[i])
        {
            ms_pkD3DRenderState->SetSamplerState(stage,
                g_auiMappedSamplerStates[i], m_auiSavedSamplerArray[i], false);
        }
    }

    return NISHADERERR_OK;
#endif
}

// FUNCTION PC1.2.1 0x007733D0 XB1.2.1 ? PC1.2 0x008B3C60 PC1.1 0x006D8180 PC1.0 0x006D81D0 XB1.0 ?.
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007734E0 XB1.2.1 ? PC1.2 0x008B3D70 PC1.1 0x006D8270 PC1.0 0x006D82C0 XB1.0 ?.
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007735E0 XB1.2.1 ? PC1.2 0x008B3E70 PC1.1 0x006D8370 PC1.0 0x006D83C0 XB1.0 ?.
NiD3DTextureStageGroup* NiD3DTextureStageGroup::GetFreeTextureStageGroup()
{
    NiD3DTextureStageGroup* pkGroup = 
        ms_pkTextureStageGroupPool->GetFreeObject();

    if (!pkGroup->m_bRendererOwned)
    {
        // If the renderer owns this pass, it is part of the NiD3DPass pool
        pkGroup->m_bRendererOwned = true;
    }

    return pkGroup;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00773620 XB1.2.1 0x825CCAE0 PC1.2 0x008B3EB0 PC1.1 0x006D83C0 PC1.0 0x006D8410 XB1.0 ?.
void NiD3DTextureStageGroup::ReleaseTextureStageGroup(NiD3DTextureStageGroup* pkGroup)
{
    if (!pkGroup->m_bRendererOwned)
        return;

    // Release any entries
    memset(pkGroup->m_auiSavedStageArray, 0, 
        sizeof(pkGroup->m_auiSavedStageArray));
    memset(pkGroup->m_abSavedStageValid, 0, 
        sizeof(pkGroup->m_abSavedStageValid));
    memset(pkGroup->m_auiStageArray, 0, 
        sizeof(pkGroup->m_auiStageArray));
    memset(pkGroup->m_abStageValid, 0, 
        sizeof(pkGroup->m_abStageValid));
    memset(pkGroup->m_auiSavedSamplerArray, 0, 
        sizeof(pkGroup->m_auiSavedSamplerArray));
    memset(pkGroup->m_abSavedSamplerValid, 0, 
        sizeof(pkGroup->m_abSavedSamplerValid));
    memset(pkGroup->m_auiSamplerArray, 0, 
        sizeof(pkGroup->m_auiSamplerArray));
    memset(pkGroup->m_abSamplerValid, 0, 
        sizeof(pkGroup->m_abSamplerValid));
    memset(pkGroup->m_abSamplerUseMapValue, 0,
        sizeof(pkGroup->m_abSamplerValid));

    pkGroup->m_uiNumStages = 0;
    pkGroup->m_uiNumSavedStages = 0;
    pkGroup->m_uiNumSamplers = 0;
    pkGroup->m_uiNumSavedSamplers = 0;
    pkGroup->m_uiNumUseMapValue = 0;

    ms_pkTextureStageGroupPool->ReleaseObject(pkGroup);
}

// FUNCTION PC1.2.1 0x007733B0 XB1.2.1 ? PC1.2 0x008B3C40 PC1.1 0x006D8160 PC1.0 0x006D81B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00773470 XB1.2.1 ? PC1.2 0x008B3D00 PC1.1 0x006D8200 PC1.0 0x006D8250 XB1.0 ?.
