// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShader.cpp).
#include "BSShader/BSShader.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderInterface.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreator.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramFactory.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9LightManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSCMExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Oblivion/Interface/Tile.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/DirectX9/D3D9Device.h"
#include <string.h>
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESTexture.h"

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0076CCA0 XB1.2.1 0x825C3238 PC1.2 0x007F7BD0 PC1.1 0x006D1890 PC1.0 0x006D1890 XB1.0 ?.
template <>
void NiTArray<NiD3DPassPtr>::SetSize(unsigned int maxSize)
{
    if (maxSize == m_usMaxSize)
        return;

    unsigned short i;
    if (maxSize < m_usSize)
    {
        for (i = static_cast<unsigned short>(maxSize); i < m_usSize; ++i)
        {
            if (m_pBase[i] != NiD3DPassPtr(0))
            {
                m_pBase[i] = NiD3DPassPtr(0);
                --m_usESize;
            }
        }
        m_usSize = static_cast<unsigned short>(maxSize);
    }

    NiD3DPassPtr* pSaveBase = m_pBase;
    m_usMaxSize = static_cast<unsigned short>(maxSize);
    if (maxSize > 0)
    {
        m_pBase = new NiD3DPassPtr[m_usMaxSize];
        for (i = 0; i < m_usSize; ++i)
            m_pBase[i] = pSaveBase[i];
        for (i = m_usSize; i < m_usMaxSize; ++i)
            m_pBase[i] = NiD3DPassPtr(0);
    }
    else
        m_pBase = 0;
    delete[] pSaveBase;
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0076C8C0 XB1.2.1 0x825C1CD8 PC1.2 0x008A5850 PC1.1 0x006D1560 PC1.0 0x006D1560 XB1.0 ?.
template <>
void NiTArray<NiD3DPassPtr>::RemoveAll()
{
    for (unsigned short i = 0; i < m_usSize; ++i)
        m_pBase[i] = 0;
    m_usSize = 0;
    m_usESize = 0;
}

// INIT PC1.2.1 0x00A10BE0 XB1.2.1 ? PC1.2 0x00A057E0 PC1.1 0x009D9800 PC1.0 0x009C81B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42884 XB1.2.1 0x82A84810 PC1.2 0x00BA3B44 PC1.1 0x00B00EA4 PC1.0 0x00AE7224 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiRTTI NiD3DShader::ms_RTTI(
    "NiD3DShader", &NiD3DShaderInterface::ms_RTTI);

// GLOBAL PC1.2.1 0x00B29F84 XB1.2.1 0x82A4ECC0 PC1.2 0x00B29EF4 PC1.1 0x00AE4480 PC1.0 0x00ACEE70 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const char* NiD3DShader::m_pcNDLShaderMapName = "__NDL_SCMData";

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077AA60 XB1.2.1 0x825DBC18 PC1.2 0x008AD0E0 PC1.1 0x006DF860 PC1.0 0x006DF8A0 XB1.0 ?.
bool NiD3DShader::SetupGeometry(NiGeometry* pkGeometry)
{
    // Fill this in with the geometry getting assigned 'default' extra
    // data instances the shader expects to see. By default, NiD3DShader
    // simply sets up the NiSCMExtraData so that the engine does not have
    // to call strcmp too many times when rendering.
    SetupSCMExtraData(this, pkGeometry);

    return true;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x0077A3F0 XB1.2.1 ? PC1.2 F0x008ACA70 PC1.1 F0x006DF200 PC1.0 F0x006DF240 XB1.0 ?.
NiD3DShaderDeclaration* NiD3DShader::GetDeclaration() const
{
    return m_spShaderDecl;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077A0B0 XB1.2.1 0x825DACD0 PC1.2 0x008AC730 PC1.1 0x006DEEE0 PC1.0 0x006DEF20 XB1.0 ?.
UInt32 NiD3DShader::FirstPass()
{
    m_uiCurrentPass = 0;
    m_spCurrentPass = m_kPasses.GetAt(m_uiCurrentPass);
    return m_uiPassCount;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077A0F0 XB1.2.1 0x825DAD10 PC1.2 0x008AC770 PC1.1 0x006DEF20 PC1.0 0x006DEF60 XB1.0 ?.
UInt32 NiD3DShader::NextPass()
{
    // Close out the current pass
    if (m_spCurrentPass != NULL)
        m_spCurrentPass->PostProcessRenderingPass(m_uiCurrentPass);

    // Advance to the next pass
    m_uiCurrentPass++;
    if (m_uiCurrentPass == m_uiPassCount)
        return 0;

    m_spCurrentPass = m_kPasses.GetAt(m_uiCurrentPass);

    return (m_uiPassCount - m_uiCurrentPass);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077A4F0 XB1.2.1 0x825DB218 PC1.2 0x008ACB70 PC1.1 0x006DF300 PC1.0 0x006DF340 XB1.0 ?.
bool NiD3DShader::GetVSPresentAllPasses() const
{
    for (unsigned int i = 0; i < m_kPasses.GetSize(); i++)
    {
        NiD3DPass* pkPass = m_kPasses.GetAt(i);
        if (pkPass->GetVertexShader() == NULL)
            return false;
    }

    return true;
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077A520 XB1.2.1 0x825DB260 PC1.2 0x008ACBA0 PC1.1 0x006DF330 PC1.0 0x006DF370 XB1.0 ?.
bool NiD3DShader::GetVSPresentAnyPass() const
{
    for (unsigned int i = 0; i < m_kPasses.GetSize(); i++)
    {
        NiD3DPass* pkPass = m_kPasses.GetAt(i);
        if (pkPass->GetVertexShader())
            return true;
    }

    return false;
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077A550 XB1.2.1 0x825DB2A8 PC1.2 0x008ACBD0 PC1.1 0x006DF360 PC1.0 0x006DF3A0 XB1.0 ?.
bool NiD3DShader::GetPSPresentAllPasses() const
{
    for (unsigned int i = 0; i < m_kPasses.GetSize(); i++)
    {
        NiD3DPass* pkPass = m_kPasses.GetAt(i);
        if (pkPass->GetPixelShader() == NULL)
            return false;
    }

    return true;
}
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077A580 XB1.2.1 0x825DB2F0 PC1.2 0x008ACC00 PC1.1 0x006DF390 PC1.0 0x006DF3D0 XB1.0 ?.
bool NiD3DShader::GetPSPresentAnyPass() const
{
    for (unsigned int i = 0; i < m_kPasses.GetSize(); i++)
    {
        NiD3DPass* pkPass = m_kPasses.GetAt(i);
        if (pkPass->GetPixelShader())
            return true;
    }

    return false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0076C780 XB1.2.1 0x825C1E40 PC1.2 0x008AD3C0 PC1.1 0x0061B870 PC1.0 0x0061BAD0 XB1.0 ?.
bool NiD3DShaderInterface::GetIsBestImplementation() const
{
    return m_bIsBestImplementation;
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (pkRenderer -> renderer; pkRenderer -> renderer; m_bInitialized -> m_bIsRenderSet).
// FUNCTION PC1.2.1 0x007796F0 XB1.2.1 0x825D9FA8 PC1.2 0x008ABD70 PC1.1 0x006DE510 PC1.0 0x006DE550 XB1.0 ?.
bool NiD3DShader::Initialize(NiD3DRenderer* renderer)
{
    if (!renderer)
        return false;
    NiD3DShaderInterface::Initialize(renderer);
    m_bIsRenderSet = true;
    return true;
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0077A150 XB1.2.1 ? PC1.2 0x008AC7D0 PC1.1 0x006DEF80 PC1.0 0x006DEFC0 XB1.0 ?.
unsigned int NiD3DShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    if (!m_bIsRenderSet)
        return 0xFFFFFFFF;

    if (m_bUsesNiRenderState)
        m_pkD3DRenderState->UpdateRenderState(pkState);

// Xenon handles lights via shaders and does not have a light manager.
#if !defined(_XENON)
    if (m_bUsesNiLightState)
    {
        // Update the light state
        if (m_pkD3DRenderer->GetLightManager())
        {
            m_pkD3DRenderer->GetLightManager()->SetState(pkEffects, 
                pkState->GetTexturing(), pkState->GetVertexColor());
        }
    }
#endif

    // Set the 'global' rendering states
    if (m_pkRenderStateGroup != NULL)
    {
        NiD3DError kErr = m_pkRenderStateGroup->SetRenderStates();
    }

    return 0;
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0077A1B0 XB1.2.1 0x825DA100 PC1.2 0x008AC830 PC1.1 0x006DEFF0 PC1.0 0x006DF030 XB1.0 ?.
unsigned int NiD3DShader::SetupRenderingPass(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    NiGeometryBufferData* pkBuffData = (NiGeometryBufferData*)pkRendererData;

    unsigned int uiRet = 0;

    // Setup the current pass
    uiRet = m_spCurrentPass->SetupRenderingPass(pkGeometry, pkSkin,
        (NiGeometryBufferData*)pkRendererData, pkState, pkEffects,
        (void*)&kWorld, (void*)&kWorldBound);

    return uiRet;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00779710 XB1.2.1 0x825DA138 PC1.2 0x008ABD90 PC1.1 0x006DE540 PC1.0 0x006DE580 XB1.0 ?.
UInt32 NiD3DShader::SetupTransformations(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, const NiSkinPartition::Partition* pkPartition, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    if (pkPartition)
    {
        if (m_uiCurrentPass == 0)
            m_pkD3DRenderer->CalculateBoneMatrices(pkSkin, kWorld);

        m_pkD3DRenderState->SetBoneCount(pkPartition->m_usBonesPerVertex);
        m_pkD3DRenderer->SetSkinnedModelTransforms(pkSkin, pkPartition, 
            kWorld);
    }
    else if (m_uiCurrentPass == 0)
    {
        m_pkD3DRenderState->SetBoneCount(0);
        m_pkD3DRenderer->SetModelTransform(kWorld);
    }

    return 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0077A1F0 XB1.2.1 0x825DADB0 PC1.2 0x008AC870 PC1.1 0x006DF020 PC1.0 0x006DF060 XB1.0 ?.
UInt32 NiD3DShader::SetupShaderPrograms(NiGeometry* pkGeometry,
    const NiSkinInstance* pkSkin, const NiSkinPartition::Partition* pkPartition,
    NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState,
    const NiDynamicEffectState* pkEffects, const NiTransform& kWorld,
    const NiBound& kWorldBound)
{
    const void* partition = pkPartition;
    NiGeometryBufferData* bufferData = (NiGeometryBufferData*)pkRendererData;
    const void* world = &kWorld;
    const void* bound = &kWorldBound;

    if (pkGeometry)
    {
        NiExtraData* extra = static_cast<NiGeometry*>(pkGeometry)->GetExtraData(
            NiD3DShader::m_pcNDLShaderMapName);
        if (extra)
        {
            NiSCMExtraData* scm = static_cast<NiSCMExtraData*>(extra);
            scm->Reset();
        }
    }

    UInt32 result = m_spCurrentPass->SetupShaderPrograms(
        static_cast<NiGeometry*>(pkGeometry), pkSkin,
        static_cast<NiSkinPartition::Partition*>(const_cast<void*>(partition)),
        static_cast<NiGeometryBufferData*>(bufferData),
        pkState, pkEffects,
        const_cast<void*>(world), const_cast<void*>(bound), m_uiCurrentPass);

    if (m_spPixelConstantMap && m_spCurrentPass->m_spPixelShader)
        m_spPixelConstantMap->SetShaderConstants(
            m_spCurrentPass->m_spPixelShader, pkGeometry, pkSkin, partition,
            bufferData, pkState, pkEffects, world, bound, m_uiCurrentPass, true);

    if (m_spVertexConstantMap && m_spCurrentPass->m_spVertexShader)
        m_spVertexConstantMap->SetShaderConstants(
            m_spCurrentPass->m_spVertexShader, pkGeometry, pkSkin, partition,
            bufferData, pkState, pkEffects, world, bound, m_uiCurrentPass, true);

    // On the FIRST pass only:
    if (m_uiCurrentPass == 0)
    {
        if (m_spShaderDecl)
        {
            m_pkD3DRenderState->SetDeclaration(
                m_spShaderDecl->GetD3DDeclaration());
        }
    }
    return result;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0077A310 XB1.2.1 0x825DAFA8 PC1.2 0x008AC990 PC1.1 0x006DF130 PC1.0 0x006DF170 XB1.0 ?.
NiGeometryData::RendererData* NiD3DShader::PrepareGeometryForRendering(NiGeometry* pkGeometry,
    const NiSkinPartition::Partition* pkPartition,
    NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState)
{
    NiGeometryBufferData* buffer;

    // safety net to catch geometry that was not precached.
    // If the geometry has already been packed, this part of the function 
    // will quick-out.
    // 
    // Special case: volatile HW-skinned geometry must be repacked each pass
    //
    // Each pass, the stream sources and index buffers (if they apply) should
    // be set in this function.
    if (pkGeometry != NULL && (m_uiCurrentPass == 0 || 
        (pkGeometry->GetConsistency() == NiGeometryData::VOLATILE &&
        pkPartition != NULL)))
    {
        NiGeometryData* pkData = pkGeometry->GetModelData();
        NiSkinInstance* pkSkinInstance = pkGeometry->GetSkinInstance();
        if (pkPartition)
        {
            NiSkinPartition::Partition* mutablePartition =
                const_cast<NiSkinPartition::Partition*>(pkPartition);
            buffer = mutablePartition->m_pkBuffData;
            NiD3DShaderDeclaration* declaration = m_spShaderDecl;
            m_pkD3DRenderer->PackSkinnedGeometryBuffer(buffer, pkData, pkSkinInstance,
                mutablePartition, declaration);
        }
        else
        {
            buffer = static_cast<NiGeometryBufferData*>(
                pkData->GetRendererData());
            NiD3DShaderDeclaration* declaration = m_spShaderDecl;
            m_pkD3DRenderer->PackGeometryBuffer(buffer, pkData, pkSkinInstance,
                declaration);
        }
    }
    else
    {
        buffer = static_cast<NiGeometryBufferData*>(pkRendererData);
    }

    if (buffer)
    {
        for (UInt32 i = 0; i < buffer->GetStreamCount(); ++i)
        {
            m_pkD3DDevice->SetStreamSource(i, buffer->GetVBChip(i)->GetVB(),
                0, buffer->GetVertexStride(i));
        }
        m_pkD3DDevice->SetIndices(buffer->GetIB());
    }
    return buffer;
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00779790 XB1.2.1 ? PC1.2 0x008ABE10 PC1.1 0x006DE5C0 PC1.0 0x006DE600 XB1.0 ?.
UInt32 NiD3DShader::PostProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    // Restore the 'global' rendering states
    if (m_pkRenderStateGroup != NULL)
    {
        NiD3DError kErr = m_pkRenderStateGroup->RestoreRenderStates();
    }

    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077A3F0 XB1.2.1 0x825DA1C8 PC1.2 0x008ACA70 PC1.1 0x006DF200 PC1.0 0x006DF240 XB1.0 ?.
NiD3DShaderDeclaration* NiD3DShader::GetShaderDecl()
{
    return m_spShaderDecl;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077A400 XB1.2.1 ? PC1.2 0x008ACA80 PC1.1 0x006DF210 PC1.0 0x006DF250 XB1.0 ?.
void NiD3DShader::SetShaderDecl(NiD3DShaderDeclaration* pkShaderDecl)
{
    m_spShaderDecl = pkShaderDecl;
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_bInitialized -> m_bIsRenderSet).
// FUNCTION PC1.2.1 0x0077A450 XB1.2.1 0x825DB0E8 PC1.2 0x008ACAD0 PC1.1 0x006DF260 PC1.0 0x006DF2A0 XB1.0 ?.
void NiD3DShader::DestroyRendererData()
{
    for (unsigned int i = 0; i < m_uiPassCount; i++)
    {
        NiD3DPass* pkPass = m_kPasses.GetAt(i);
        if (pkPass)
        {
            NiD3DPixelShader* pkPS = pkPass->GetPixelShader();
            if (pkPS)
                pkPS->DestroyRendererData();

            NiD3DVertexShader* pkVS = pkPass->GetVertexShader();
            if (pkVS)
                pkVS->DestroyRendererData();
        }
    }
    m_bIsRenderSet = false;
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077A4A0 XB1.2.1 0x825DB178 PC1.2 0x008ACB20 PC1.1 0x006DF2B0 PC1.0 0x006DF2F0 XB1.0 ?.
void NiD3DShader::RecreateRendererData()
{
    if (!m_pkD3DRenderer)
        return;
    for (UInt32 i = 0; i < m_uiPassCount; ++i)
    {
        NiD3DPass* pkPass = m_kPasses.GetAt(i);
        if (pkPass)
        {
            NiD3DPixelShader* pkPS = pkPass->GetPixelShader();
            if (pkPS)
                pkPS->RecreateRendererData();

            NiD3DVertexShader* pkVS = pkPass->GetVertexShader();
            if (pkVS)
                pkVS->RecreateRendererData();
        }
    }
    m_bIsRenderSet = true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077AA10 XB1.2.1 0x825DBB98 PC1.2 0x008AD090 PC1.1 0x006DF800 PC1.0 0x006DF840 XB1.0 ?.
void NiD3DShader::ResetPasses()
{
    for (unsigned int i = 0; i < m_uiPassCount; i++)
        m_kPasses.SetAt(i, 0);

    m_spCurrentPass = NULL;
    m_uiCurrentPass = 0;
    m_uiPassCount = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0077A9B0 XB1.2.1 ? PC1.2 0x008AD030 PC1.1 0x006DF7A0 PC1.0 0x006DF7E0 XB1.0 ?.
void NiD3DShader::SetPassFVF(UInt32 auiFVF)
{
    for (unsigned int i = 0; i < m_uiPassCount; i++)
    {
        NiD3DPassPtr spPass = m_kPasses.GetAt(i);
        if (spPass)
        {
            NiD3DRenderState* pkRenderState = spPass->GetD3DRenderState();
            if (pkRenderState)
                pkRenderState->SetFVF(auiFVF, false);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007832A0 XB1.2.1 0x825ECF90 PC1.2 0x008C3D70 PC1.1 0x006E8050 PC1.0 0x006E81B0 XB1.0 ?.
void NiD3DHLSLPixelShader::RecreateRendererData()
{
    NiD3DPixelShader::RecreateRendererData();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007837E0 XB1.2.1 0x825ED6F0 PC1.2 0x008C4160 PC1.1 0x006E8570 PC1.0 0x006E86D0 XB1.0 ?.
void NiD3DHLSLVertexShader::RecreateRendererData()
{
    NiD3DVertexShader::RecreateRendererData();
}

// FUNCTION PC1.2.1 0x00771100 XB1.2.1 ? PC1.2 0x008A9EE0 PC1.1 0x006D5DD0 PC1.0 0x006D5E80 XB1.0 ?.

// FUNCTION PC1.2.1 0x0076D020 XB1.2.1 0x825C4418 PC1.2 0x008A5D10 PC1.1 0x006D1C60 PC1.0 0x007A7870 XB1.0 ?.

// FUNCTION PC1.2.1 0x008025D0 XB1.2.1 ? PC1.2 0x00811AC0 PC1.1 0x008B25B0 PC1.0 0x008B1A60 XB1.0 ?.

// FUNCTION PC1.2.1 0x0076F570 XB1.2.1 0x825C8420 PC1.2 0x008A8350 PC1.1 0x006D4170 PC1.0 0x006D4220 XB1.0 ?.
namespace
{
// NiD3DShaderDeclaration is abstract; a concrete derived type forces its vtable
// and scalar deleting destructor to be emitted.
// Type location src: inferred.
struct ShaderDeclarationEmit : public NiD3DShaderDeclaration
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool SetEntry(UInt32, UInt32, UInt32, UInt32, UInt32) { return false; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool SetEntry(UInt32, UInt32, UInt32, UInt32, UInt32, UInt32, UInt32,
        UInt32) { return false; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool RemoveEntry(UInt32, UInt32) { return false; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool ClearAllEntries(UInt32) { return false; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual UInt32 GetVertexStride(UInt32) { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual NiVBChip* PackUntransformedVB(NiGeometryData*, NiSkinInstance*,
        NiSkinPartition::Partition*, UInt16, NiVBChip*, UInt32, void*) { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool GenerateVertexParameters(NiD3DVertexDeclaration&, unsigned int&) { return false; }
};
}

// FUNCTION PC1.2.1 0x007F58B0 XB1.2.1 0x82710190 PC1.2 0x00804B10 PC1.1 0x008999E0 PC1.0 0x008997A0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00800FD0 XB1.2.1 0x826DDA18 PC1.2 0x008104C0 PC1.1 0x008B1050 PC1.0 0x008B0500 XB1.0 ?.
void BSImageSpaceShader::RecreateRendererData()
{
    NiD3DDefaultShader::RecreateRendererData();
}

// Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077AA80 XB1.2.1 0x825DB900 PC1.2 0x008AD100 PC1.1 0x006DF880 PC1.0 0x006DF8C0 XB1.0 ?.
NiD3DShader::~NiD3DShader()
{
    if (m_pszName && strcmp(m_pszName, ""))
    {
        NiD3DShaderFactory* pkShaderFactory =
            NiD3DShaderFactory::GetD3DShaderFactory();

        // Attempt to remove the shader wherever it has been added
        if (this ==
            pkShaderFactory->FindShader(m_pszName, GetImplementation()))
        {
            pkShaderFactory->RemoveShader(m_pszName, GetImplementation());
        }
        if (GetIsBestImplementation() && (this ==
            pkShaderFactory->FindShader(m_pszName,
            NiShader::DEFAULT_IMPLEMENTATION)))
        {
            pkShaderFactory->RemoveShader(m_pszName,
                NiShader::DEFAULT_IMPLEMENTATION);
        }
    }
    if (m_pkD3DRenderer)
        m_pkD3DRenderer->ReleaseD3DShader(this);

    m_bIsRenderSet = false;
    NiD3DRenderStateGroup::ReleaseRenderStateGroup(m_pkRenderStateGroup);
    m_uiCurrentPass = 0;
    m_uiPassCount = 0;
    for (unsigned int ui = 0; ui < m_kPasses.GetSize(); ui++)
        m_kPasses.SetAt(ui, 0);

    m_kPasses.RemoveAll();
}

// FUNCTION PC1.2.1 0x0076F4C0 XB1.2.1 ? PC1.2 0x008A82A0 PC1.1 0x006D40C0 PC1.0 0x006D4170 XB1.0 ?.
template class NiTArray<unsigned int (*)(NiD3DShaderDeclaration::PackingParameters &)>;

// FUNCTION PC1.2.1 0x0076F4F0 XB1.2.1 ? PC1.2 0x008A82D0 PC1.1 0x006D40F0 PC1.0 0x006D41A0 XB1.0 ?.
template class NiTArray<NiD3DShaderDeclaration::NiPackerEntry *>;

void NiTransformDataKeyCountWarning(const char*);


int NiD3DShaderSystemShutdown();

// FUNCTION PC1.2.1 0x0076CC00 XB1.2.1 0x825C1BF8 PC1.2 0x008A5B40 PC1.1 0x006D1BD0 PC1.0 0x006D1BD0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007797B0 XB1.2.1 0x825DA0B0 PC1.2 0x008ABE30 PC1.1 0x006DE5E0 PC1.0 0x006DE620 XB1.0 ?.
void NiD3DShader::InitializePools()
{
    NiD3DPass::InitializePools();
    NiD3DTextureStage::InitializePools();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007797C0 XB1.2.1 0x825DA0D8 PC1.2 0x008ABE40 PC1.1 0x006DE5F0 PC1.0 0x006DE630 XB1.0 ?.
void NiD3DShader::ShutdownPools()
{
    NiD3DPass::ShutdownPools();
    NiD3DTextureStage::ShutdownPools();
}

// Texture transform setup for world-parallel projection texture effects.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007797D0 XB1.2.1 0x825DA1D0 PC1.2 0x008ABE50 PC1.1 0x006DE600 PC1.0 0x006DE640 XB1.0 ?.
void CalcWorldParallelTransform(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans,
    NiD3DTextureStage* pkStage, bool bSave, NiD3DRenderer* pkRenderer)
{
    pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_TEXCOORDINDEX, 0x20000, bSave);
    pkStage->m_bTextureTransform = true;
    pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_TEXTURETRANSFORMFLAGS, 2, bSave);
    D3DMATRIX& kMat = pkStage->m_kTextureTransformation;
    const D3DMATRIX& kInvMat = *(const D3DMATRIX*)pkRenderer->m_afInvView;
    kMat._11 = kWorldMat.GetEntry(0, 0) * kInvMat._11 +
        kWorldMat.GetEntry(0, 1) * kInvMat._12 +
        kWorldMat.GetEntry(0, 2) * kInvMat._13;
    kMat._21 = kWorldMat.GetEntry(0, 0) * kInvMat._21 +
        kWorldMat.GetEntry(0, 1) * kInvMat._22 +
        kWorldMat.GetEntry(0, 2) * kInvMat._23;
    kMat._31 = kWorldMat.GetEntry(0, 0) * kInvMat._31 +
        kWorldMat.GetEntry(0, 1) * kInvMat._32 +
        kWorldMat.GetEntry(0, 2) * kInvMat._33;
    kMat._12 = kWorldMat.GetEntry(1, 0) * kInvMat._11 +
        kWorldMat.GetEntry(1, 1) * kInvMat._12 +
        kWorldMat.GetEntry(1, 2) * kInvMat._13;
    kMat._22 = kWorldMat.GetEntry(1, 0) * kInvMat._21 +
        kWorldMat.GetEntry(1, 1) * kInvMat._22 +
        kWorldMat.GetEntry(1, 2) * kInvMat._23;
    kMat._32 = kWorldMat.GetEntry(1, 0) * kInvMat._31 +
        kWorldMat.GetEntry(1, 1) * kInvMat._32 +
        kWorldMat.GetEntry(1, 2) * kInvMat._33;
    kMat._13 = kWorldMat.GetEntry(2, 0) * kInvMat._11 +
        kWorldMat.GetEntry(2, 1) * kInvMat._12 +
        kWorldMat.GetEntry(2, 2) * kInvMat._13;
    kMat._23 = kWorldMat.GetEntry(2, 0) * kInvMat._21 +
        kWorldMat.GetEntry(2, 1) * kInvMat._22 +
        kWorldMat.GetEntry(2, 2) * kInvMat._23;
    kMat._33 = kWorldMat.GetEntry(2, 0) * kInvMat._31 +
        kWorldMat.GetEntry(2, 1) * kInvMat._32 +
        kWorldMat.GetEntry(2, 2) * kInvMat._33;
    kMat._41 = kWorldMat.GetEntry(0, 0) * kInvMat._41 +
        kWorldMat.GetEntry(0, 1) * kInvMat._42 +
        kWorldMat.GetEntry(0, 2) * kInvMat._43 + kWorldTrans.x;
    kMat._42 = kWorldMat.GetEntry(1, 0) * kInvMat._41 +
        kWorldMat.GetEntry(1, 1) * kInvMat._42 +
        kWorldMat.GetEntry(1, 2) * kInvMat._43 + kWorldTrans.y;
    kMat._43 = kWorldMat.GetEntry(2, 0) * kInvMat._41 +
        kWorldMat.GetEntry(2, 1) * kInvMat._42 +
        kWorldMat.GetEntry(2, 2) * kInvMat._43 + kWorldTrans.z;
    kMat._14 = kMat._24 = kMat._34 = kMat._44 = 0.0f;
}

// Texture transform setup for world-perspective projection texture effects.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007799C0 XB1.2.1 0x825DA438 PC1.2 0x008AC040 PC1.1 0x006DE7F0 PC1.0 0x006DE830 XB1.0 ?.
void CalcWorldPerspectiveTransform(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans,
    NiD3DTextureStage* pkStage, bool bSave, NiD3DRenderer* pkRenderer)
{
    pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_TEXCOORDINDEX, 0x20000, bSave);
    UInt32 uiFlags = NiD3DRenderer::GetProjectedTextureFlags();
    if (uiFlags && uiFlags != D3DTTFF_PROJECTED)
        pkStage->m_bTextureTransform = true;
    else
        pkStage->m_bTextureTransform = false;
    pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_TEXTURETRANSFORMFLAGS, uiFlags, bSave);
    const D3DMATRIX& kInvMat = *(const D3DMATRIX*)pkRenderer->m_afInvView;
    D3DMATRIX& kMat = pkStage->m_kTextureTransformation;
    kMat._11 = kWorldMat.GetEntry(0, 0) * kInvMat._11 +
        kWorldMat.GetEntry(0, 1) * kInvMat._12 +
        kWorldMat.GetEntry(0, 2) * kInvMat._13;
    kMat._21 = kWorldMat.GetEntry(0, 0) * kInvMat._21 +
        kWorldMat.GetEntry(0, 1) * kInvMat._22 +
        kWorldMat.GetEntry(0, 2) * kInvMat._23;
    kMat._31 = kWorldMat.GetEntry(0, 0) * kInvMat._31 +
        kWorldMat.GetEntry(0, 1) * kInvMat._32 +
        kWorldMat.GetEntry(0, 2) * kInvMat._33;
    kMat._12 = kWorldMat.GetEntry(1, 0) * kInvMat._11 +
        kWorldMat.GetEntry(1, 1) * kInvMat._12 +
        kWorldMat.GetEntry(1, 2) * kInvMat._13;
    kMat._22 = kWorldMat.GetEntry(1, 0) * kInvMat._21 +
        kWorldMat.GetEntry(1, 1) * kInvMat._22 +
        kWorldMat.GetEntry(1, 2) * kInvMat._23;
    kMat._32 = kWorldMat.GetEntry(1, 0) * kInvMat._31 +
        kWorldMat.GetEntry(1, 1) * kInvMat._32 +
        kWorldMat.GetEntry(1, 2) * kInvMat._33;
    kMat._13 = kWorldMat.GetEntry(2, 0) * kInvMat._11 +
        kWorldMat.GetEntry(2, 1) * kInvMat._12 +
        kWorldMat.GetEntry(2, 2) * kInvMat._13;
    kMat._23 = kWorldMat.GetEntry(2, 0) * kInvMat._21 +
        kWorldMat.GetEntry(2, 1) * kInvMat._22 +
        kWorldMat.GetEntry(2, 2) * kInvMat._23;
    kMat._33 = kWorldMat.GetEntry(2, 0) * kInvMat._31 +
        kWorldMat.GetEntry(2, 1) * kInvMat._32 +
        kWorldMat.GetEntry(2, 2) * kInvMat._33;
    kMat._41 = kWorldMat.GetEntry(0, 0) * kInvMat._41 +
        kWorldMat.GetEntry(0, 1) * kInvMat._42 +
        kWorldMat.GetEntry(0, 2) * kInvMat._43 + kWorldTrans.x;
    kMat._42 = kWorldMat.GetEntry(1, 0) * kInvMat._41 +
        kWorldMat.GetEntry(1, 1) * kInvMat._42 +
        kWorldMat.GetEntry(1, 2) * kInvMat._43 + kWorldTrans.y;
    kMat._43 = kWorldMat.GetEntry(2, 0) * kInvMat._41 +
        kWorldMat.GetEntry(2, 1) * kInvMat._42 +
        kWorldMat.GetEntry(2, 2) * kInvMat._43 + kWorldTrans.z;
    kMat._14 = kMat._24 = kMat._34 = kMat._44 = 0.0f;
}

// Texture transform setup for sphere map texture effects.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00779BC0 XB1.2.1 0x825DA6B8 PC1.2 0x008AC240 PC1.1 0x006DE9F0 PC1.0 0x006DEA30 XB1.0 ?.
void CalcSphereMapTransform(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans,
    NiD3DTextureStage* pkStage, bool bSave, NiD3DRenderer* pkRenderer)
{
    pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_TEXCOORDINDEX, 0x30000, bSave);
    pkStage->m_bTextureTransform = true;
    pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_TEXTURETRANSFORMFLAGS, 2, bSave);
    D3DMATRIX& kMat = pkStage->m_kTextureTransformation;
    const D3DMATRIX& kInvMat = *(const D3DMATRIX*)pkRenderer->m_afInvView;
    kMat._11 = kWorldMat.GetEntry(0, 0) * kInvMat._11 +
        kWorldMat.GetEntry(0, 1) * kInvMat._12 +
        kWorldMat.GetEntry(0, 2) * kInvMat._13;
    kMat._21 = kWorldMat.GetEntry(0, 0) * kInvMat._21 +
        kWorldMat.GetEntry(0, 1) * kInvMat._22 +
        kWorldMat.GetEntry(0, 2) * kInvMat._23;
    kMat._31 = kWorldMat.GetEntry(0, 0) * kInvMat._31 +
        kWorldMat.GetEntry(0, 1) * kInvMat._32 +
        kWorldMat.GetEntry(0, 2) * kInvMat._33;
    kMat._12 = kWorldMat.GetEntry(1, 0) * kInvMat._11 +
        kWorldMat.GetEntry(1, 1) * kInvMat._12 +
        kWorldMat.GetEntry(1, 2) * kInvMat._13;
    kMat._22 = kWorldMat.GetEntry(1, 0) * kInvMat._21 +
        kWorldMat.GetEntry(1, 1) * kInvMat._22 +
        kWorldMat.GetEntry(1, 2) * kInvMat._23;
    kMat._32 = kWorldMat.GetEntry(1, 0) * kInvMat._31 +
        kWorldMat.GetEntry(1, 1) * kInvMat._32 +
        kWorldMat.GetEntry(1, 2) * kInvMat._33;
    kMat._13 = kWorldMat.GetEntry(2, 0) * kInvMat._11 +
        kWorldMat.GetEntry(2, 1) * kInvMat._12 +
        kWorldMat.GetEntry(2, 2) * kInvMat._13;
    kMat._23 = kWorldMat.GetEntry(2, 0) * kInvMat._21 +
        kWorldMat.GetEntry(2, 1) * kInvMat._22 +
        kWorldMat.GetEntry(2, 2) * kInvMat._23;
    kMat._33 = kWorldMat.GetEntry(2, 0) * kInvMat._31 +
        kWorldMat.GetEntry(2, 1) * kInvMat._32 +
        kWorldMat.GetEntry(2, 2) * kInvMat._33;
    kMat._41 = kWorldTrans.x;
    kMat._42 = kWorldTrans.y;
    kMat._43 = kWorldTrans.z;
    kMat._14 = kMat._24 = kMat._34 = kMat._44 = 0.0f;
}

// Texture transform setup for specular cube map texture effects.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00779D50 XB1.2.1 0x825DA8A8 PC1.2 0x008AC3D0 PC1.1 0x006DEB80 PC1.0 0x006DEBC0 XB1.0 ?.
void CalcSpecularCubeMapTransform(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans,
    NiD3DTextureStage* pkStage, bool bSave, NiD3DRenderer* pkRenderer)
{
    pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_TEXCOORDINDEX, 0x30000, bSave);
    pkStage->m_bTextureTransform = true;
    pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_TEXTURETRANSFORMFLAGS, 3, bSave);
    D3DMATRIX& kMat = pkStage->m_kTextureTransformation;
    const D3DMATRIX& kInvMat = *(const D3DMATRIX*)pkRenderer->m_afInvView;
    kMat._11 = kWorldMat.GetEntry(0, 0) * kInvMat._11 +
        kWorldMat.GetEntry(0, 1) * kInvMat._12 +
        kWorldMat.GetEntry(0, 2) * kInvMat._13;
    kMat._21 = kWorldMat.GetEntry(0, 0) * kInvMat._21 +
        kWorldMat.GetEntry(0, 1) * kInvMat._22 +
        kWorldMat.GetEntry(0, 2) * kInvMat._23;
    kMat._31 = kWorldMat.GetEntry(0, 0) * kInvMat._31 +
        kWorldMat.GetEntry(0, 1) * kInvMat._32 +
        kWorldMat.GetEntry(0, 2) * kInvMat._33;
    kMat._12 = kWorldMat.GetEntry(1, 0) * kInvMat._11 +
        kWorldMat.GetEntry(1, 1) * kInvMat._12 +
        kWorldMat.GetEntry(1, 2) * kInvMat._13;
    kMat._22 = kWorldMat.GetEntry(1, 0) * kInvMat._21 +
        kWorldMat.GetEntry(1, 1) * kInvMat._22 +
        kWorldMat.GetEntry(1, 2) * kInvMat._23;
    kMat._32 = kWorldMat.GetEntry(1, 0) * kInvMat._31 +
        kWorldMat.GetEntry(1, 1) * kInvMat._32 +
        kWorldMat.GetEntry(1, 2) * kInvMat._33;
    kMat._13 = kWorldMat.GetEntry(2, 0) * kInvMat._11 +
        kWorldMat.GetEntry(2, 1) * kInvMat._12 +
        kWorldMat.GetEntry(2, 2) * kInvMat._13;
    kMat._23 = kWorldMat.GetEntry(2, 0) * kInvMat._21 +
        kWorldMat.GetEntry(2, 1) * kInvMat._22 +
        kWorldMat.GetEntry(2, 2) * kInvMat._23;
    kMat._33 = kWorldMat.GetEntry(2, 0) * kInvMat._31 +
        kWorldMat.GetEntry(2, 1) * kInvMat._32 +
        kWorldMat.GetEntry(2, 2) * kInvMat._33;
    kMat._41 = kWorldTrans.x;
    kMat._42 = kWorldTrans.y;
    kMat._43 = kWorldTrans.z;
    kMat._14 = kMat._24 = kMat._34 = kMat._44 = 0.0f;
}

// Texture transform setup for diffuse cube map texture effects.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00779EE0 XB1.2.1 0x825DAA98 PC1.2 0x008AC560 PC1.1 0x006DED10 PC1.0 0x006DED50 XB1.0 ?.
void CalcDiffuseCubeMapTransform(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans,
    NiD3DTextureStage* pkStage, bool bSave, NiD3DRenderer* pkRenderer)
{
    pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_TEXCOORDINDEX, 0x10000, bSave);
    pkStage->m_bTextureTransform = true;
    pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_TEXTURETRANSFORMFLAGS, 3, bSave);
    D3DMATRIX& kMat = pkStage->m_kTextureTransformation;
    const D3DMATRIX& kInvMat = *(const D3DMATRIX*)pkRenderer->m_afInvView;
    kMat._11 = kWorldMat.GetEntry(0, 0) * kInvMat._11 +
        kWorldMat.GetEntry(0, 1) * kInvMat._12 +
        kWorldMat.GetEntry(0, 2) * kInvMat._13;
    kMat._21 = kWorldMat.GetEntry(0, 0) * kInvMat._21 +
        kWorldMat.GetEntry(0, 1) * kInvMat._22 +
        kWorldMat.GetEntry(0, 2) * kInvMat._23;
    kMat._31 = kWorldMat.GetEntry(0, 0) * kInvMat._31 +
        kWorldMat.GetEntry(0, 1) * kInvMat._32 +
        kWorldMat.GetEntry(0, 2) * kInvMat._33;
    kMat._12 = kWorldMat.GetEntry(1, 0) * kInvMat._11 +
        kWorldMat.GetEntry(1, 1) * kInvMat._12 +
        kWorldMat.GetEntry(1, 2) * kInvMat._13;
    kMat._22 = kWorldMat.GetEntry(1, 0) * kInvMat._21 +
        kWorldMat.GetEntry(1, 1) * kInvMat._22 +
        kWorldMat.GetEntry(1, 2) * kInvMat._23;
    kMat._32 = kWorldMat.GetEntry(1, 0) * kInvMat._31 +
        kWorldMat.GetEntry(1, 1) * kInvMat._32 +
        kWorldMat.GetEntry(1, 2) * kInvMat._33;
    kMat._13 = kWorldMat.GetEntry(2, 0) * kInvMat._11 +
        kWorldMat.GetEntry(2, 1) * kInvMat._12 +
        kWorldMat.GetEntry(2, 2) * kInvMat._13;
    kMat._23 = kWorldMat.GetEntry(2, 0) * kInvMat._21 +
        kWorldMat.GetEntry(2, 1) * kInvMat._22 +
        kWorldMat.GetEntry(2, 2) * kInvMat._23;
    kMat._33 = kWorldMat.GetEntry(2, 0) * kInvMat._31 +
        kWorldMat.GetEntry(2, 1) * kInvMat._32 +
        kWorldMat.GetEntry(2, 2) * kInvMat._33;
    kMat._41 = kWorldTrans.x;
    kMat._42 = kWorldTrans.y;
    kMat._43 = kWorldTrans.z;
    kMat._14 = kMat._24 = kMat._34 = kMat._44 = 0.0f;
}

// Texture coordinate generation callbacks, one per NiTextureEffect coordinate type.
// GLOBAL PC1.2.1 0x00B42870 XB1.2.1 ? PC1.2 0x00BA3B30 PC1.1 0x00B00E90 PC1.0 0x00AE7210 XB1.0 ?. Name src: inferred
void (*g_apfnTextureTransformFuncs[5])(const NiMatrix3&, const NiPoint3&, NiD3DTextureStage*, bool, NiD3DRenderer*);

// Name src: Gamebryo 2.2.
// FUNCTION PC1.2.1 0x0077A070 XB1.2.1 ? PC1.2 0x008AC6F0 PC1.1 0x006DEEA0 PC1.0 0x006DEEE0 XB1.0 ?.
void NiD3DShader::_SDMInit()
{
    g_apfnTextureTransformFuncs[0] = CalcWorldParallelTransform;
    g_apfnTextureTransformFuncs[1] = CalcWorldPerspectiveTransform;
    g_apfnTextureTransformFuncs[2] = CalcSphereMapTransform;
    g_apfnTextureTransformFuncs[3] = CalcSpecularCubeMapTransform;
    g_apfnTextureTransformFuncs[4] = CalcDiffuseCubeMapTransform;
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0077A5B0 XB1.2.1 0x825DB338 PC1.2 0x008ACC30 PC1.1 0x006DF3C0 PC1.0 0x006DF400 XB1.0 ?.
void NiD3DShader::SetupSCMExtraData(NiD3DShader* pkD3DShader, NiGeometry* pkGeometry)
{
    // Remove any previous instances of the extra data cache.
    pkGeometry->RemoveExtraData(m_pcNDLShaderMapName);

    // Determine the number of entries and allocate a new instance so that
    // we get a tightly packed array of entries.
    unsigned int uiNumVertexEntries = 0;
    unsigned int uiNumPixelEntries = 0;
    unsigned int uiCount = 0;

    // Establish the number of entries in the global constant map times the
    // number of passes.

    // Vertex Shader Constants
    if (pkD3DShader->m_spVertexConstantMap != 0)
    {
        unsigned int uiCount = 
            pkD3DShader->m_spVertexConstantMap->GetEntryCount();
        for (unsigned int ui = 0; ui < uiCount; ui++)
        {
            NiD3DShaderConstantMapEntry* pkEntry = 
                pkD3DShader->m_spVertexConstantMap->GetEntryAtIndex(ui);
            if (pkEntry && pkEntry->IsAttribute())
            {
                ++uiNumVertexEntries;
            }
        }
        // If the passes array is not tightly packed, this could cause some
        // waste in the arrays, but that is not likely.
        uiNumVertexEntries *= pkD3DShader->m_kPasses.GetSize();
    }

    // Pixel Shader Constants
    if (pkD3DShader->m_spPixelConstantMap != 0)
    {
        unsigned int uiCount = 
            pkD3DShader->m_spPixelConstantMap->GetEntryCount();
        for (unsigned int ui = 0; ui < uiCount; ui++)
        {
            NiD3DShaderConstantMapEntry* pkEntry = 
                pkD3DShader->m_spPixelConstantMap->GetEntryAtIndex(ui);
            if (pkEntry && pkEntry->IsAttribute())
            {
                ++uiNumPixelEntries;
            }
        }
        // If the passes array is not tightly packed, this could cause some
        // waste in the arrays, but that is not likely.
        uiNumPixelEntries *= pkD3DShader->m_kPasses.GetSize();
    }
    
    unsigned int uiPasses;
    unsigned int uiNumPasses = pkD3DShader->m_kPasses.GetSize();
    for (uiPasses = 0; uiPasses < uiNumPasses; uiPasses++)
    {
        NiD3DPass* pkPass = pkD3DShader->m_kPasses.GetAt(uiPasses);
        if (pkPass)
        {
            // Check each pass for constant maps and then increment the entry
            // count if that entry is an attribute type entry.
            NiD3DShaderConstantMap* pkMap = pkPass->GetPixelConstantMap();
            if (pkMap)
            {
                
                unsigned int uiCount = pkMap->GetEntryCount();
                for (unsigned int ui = 0; ui < uiCount; ui++)
                {
                    NiD3DShaderConstantMapEntry* pkEntry = 
                        pkMap->GetEntryAtIndex(ui);
                    if (pkEntry && pkEntry->IsAttribute())
                    {
                        ++uiNumPixelEntries;
                    }
                }
            }
            
            pkMap = pkPass->GetVertexConstantMap();
            if (pkMap)
            {
                unsigned int uiCount = pkMap->GetEntryCount();
                for (unsigned int ui = 0; ui < uiCount; ui++)
                {
                    NiD3DShaderConstantMapEntry* pkEntry = 
                        pkMap->GetEntryAtIndex(ui);
                    if (pkEntry && pkEntry->IsAttribute())
                    {
                        ++uiNumVertexEntries;
                    }
                }
            }
        }
    }

    // Create the extra data cache table if necessary. We don't want to waste
    // time if there are no attribute type constant map entries.
    NiSCMExtraData* pkShaderExtraData = 0;
    if (uiNumVertexEntries > 0 || uiNumPixelEntries > 0)
    {
        pkShaderExtraData = new NiSCMExtraData(m_pcNDLShaderMapName, 
            uiNumVertexEntries, uiNumPixelEntries);
    }
    else
    {
        return;
    }

    // Populate the extra data with pointers. Again, we only insert entries
    // into our cache when the entry in the constant map is of the attribute
    // type.
    for (uiPasses = 0; uiPasses < uiNumPasses; uiPasses++)
    {
        NiD3DPass* pkPass = pkD3DShader->m_kPasses.GetAt(uiPasses);
        if (pkPass)
        {
            // Add global constant maps per pass so that we hit them
            // multiple times when iterating through the lists.
            if (pkD3DShader->m_spPixelConstantMap != 0)
                uiCount = pkD3DShader->m_spPixelConstantMap->GetEntryCount();
            unsigned int uiEntry;
            for (uiEntry = 0; uiEntry < uiCount; uiEntry++)
            {
                NiD3DShaderConstantMapEntry* pkEntry = pkD3DShader->
                    m_spPixelConstantMap->GetEntryAtIndex(uiEntry);
                if (pkEntry && pkEntry->IsAttribute())
                {
                    NiExtraData* pkExtra = 
                        pkGeometry->GetExtraData(pkEntry->GetKey());
                    if (pkExtra)
                    {
                        pkShaderExtraData->AddEntry20(
                            pkEntry->GetShaderRegister(), 0, 
                            NiSCMExtraData::PIXEL, pkExtra, true);
                    }
                }
            }

            uiCount = 0;
            if (pkD3DShader->m_spVertexConstantMap != 0)
                uiCount = pkD3DShader->m_spVertexConstantMap->GetEntryCount();
            for (uiEntry = 0; uiEntry < uiCount; uiEntry++)
            {
                NiD3DShaderConstantMapEntry* pkEntry = pkD3DShader->
                    m_spVertexConstantMap->GetEntryAtIndex(uiEntry);
                if (pkEntry && pkEntry->IsAttribute())
                {
                    NiExtraData* pkExtra = 
                        pkGeometry->GetExtraData(pkEntry->GetKey());
                    if (pkExtra)
                    {
                        pkShaderExtraData->AddEntry20(
                            pkEntry->GetShaderRegister(),0, 
                            NiSCMExtraData::VERTEX, pkExtra, true);
                    }
                }
            }

            // Add per pass pixel shader constants.
            NiD3DShaderConstantMap* pkPixelMap = pkPass->GetPixelConstantMap();
            if (pkPixelMap)
            {
                uiCount = pkPixelMap->GetEntryCount();
                for (unsigned int ui = 0; ui < uiCount; ui++)
                {
                    NiD3DShaderConstantMapEntry* pkEntry = 
                        pkPixelMap->GetEntryAtIndex(ui);
                    if (pkEntry && pkEntry->IsAttribute())
                    {
                        NiExtraData* pkExtra = 
                            pkGeometry->GetExtraData(pkEntry->GetKey());
                        if (pkExtra)
                        {
                            pkShaderExtraData->AddEntry20(
                                pkEntry->GetShaderRegister(),
                                0, NiSCMExtraData::PIXEL,
                                pkExtra, false);
                        }
                    }
                }
            }

            // Add per pass vertex shader constants.
            NiD3DShaderConstantMap* pkVertexMap = 
                pkPass->GetVertexConstantMap();
            if (pkVertexMap)
            {
                unsigned int uiCount = pkVertexMap->GetEntryCount();
                for (unsigned int ui = 0; ui < uiCount; ui++)
                {
                    NiD3DShaderConstantMapEntry* pkEntry = 
                        pkVertexMap->GetEntryAtIndex(ui);
                    if (pkEntry && pkEntry->IsAttribute())
                    {
                        NiExtraData* pkExtra = 
                            pkGeometry->GetExtraData(pkEntry->GetKey());
                        if (pkExtra)
                        {
                            pkShaderExtraData->AddEntry20(
                                pkEntry->GetShaderRegister(),
                                0, NiSCMExtraData::VERTEX,
                                pkExtra, false);
                        }
                    }
                }
            }
        }
    }

    // Attach the NiSCMExtraData object which holds our cached values.
    pkGeometry->AddExtraData(pkShaderExtraData);
}

// FUNCTION PC1.2.1 0x0076CFA0 XB1.2.1 0x825C35A0 PC1.2 0x008A5C90 PC1.1 0x006D1B60 PC1.0 0x006D1B60 XB1.0 ?.
template <>
NiTArray<NiPointer<NiD3DPass> >::~NiTArray()
{
#ifdef VIBLIVION
    // Port fix: the #else body hand-codes the 4-byte new[] cookie; x64 uses 8, so freeing base - 4 corrupts the heap.
    delete[] m_pBase;
#else
    NiPointer<NiD3DPass>* base = m_pBase;
    if (base)
    {
        SInt32 i = reinterpret_cast<SInt32*>(base)[-1];
        NiPointer<NiD3DPass>* end = base + i;
        i -= 1;
        for (; i >= 0; --i)
        {
            --end;
            end->~NiPointer<NiD3DPass>();
        }
        operator delete[](reinterpret_cast<UInt32*>(base) - 1);
    }
#endif
}

// FUNCTION PC1.2.1 0x0076CFF0 XB1.2.1 0x825C3620 PC1.2 0x008A5CE0 PC1.1 0x006D1BB0 PC1.0 0x006D1BB0 XB1.0 ?.
template class NiTArray<NiPointer<NiD3DPass > >;



// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiD3DDefaultShader::InitializeDeviceCaps()
{
}
