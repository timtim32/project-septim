// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/bsshaderproperty.cpp).
#include "BSShader/ParticleShader.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/GethitShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <new>
#include "BSShared/BSTPersistentList.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/FileIO/BSFile.h"
#include "BSShader/TallGrassShaderProperty.h"
#include "TESShared/IOManager.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <windows.h>
class DistantLODGroup;
class TallGrassGroup;
struct DECAL_DATA;

// FUNCTION PC1.2.1 0x007C2A20 XB1.2.1 ? PC1.2 0x007D1410 PC1.1 0x00860FF0 PC1.0 0x00860EC0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007ECC00 XB1.2.1 ? PC1.2 0x007FBE00 PC1.1 0x0088E0A0 PC1.0 0x0087ED20 XB1.0 ?.

// FUNCTION PC1.2.1 0x007ECC10 XB1.2.1 ? PC1.2 0x007FBE10 PC1.1 0x0088E100 PC1.0 0x0087ED30 XB1.0 ?.

// FUNCTION PC1.2.1 0x007EE2D0 XB1.2.1 ? PC1.2 0x007FD4D0 PC1.1 F0x0088E110 PC1.0 0x0087EDD0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007EE270 XB1.2.1 ? PC1.2 0x007FD470 PC1.1 0x0088E0B0 PC1.0 0x0087ED80 XB1.0 ?.

// FUNCTION PC1.2.1 0x007EE2E0 XB1.2.1 ? PC1.2 0x007FD4E0 PC1.1 F0x0088E0B0 PC1.0 F0x0087ED80 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C2A30 XB1.2.1 ? PC1.2 0x007D1420 PC1.1 INLINEE PC1.0 0x00860ED0 XB1.0 ?.

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007B22E0 XB1.2.1 ? PC1.2 0x007C0E80 PC1.1 0x0084CDB0 PC1.0 0x008561B0 XB1.0 ?.
UInt16 BSShaderProperty::GetNumberofPasses(NiGeometry* apGeom)
{
    (void)apGeom;
    return 1;
}


// FUNCTION PC1.2.1 0x007E27F0 XB1.2.1 0x826FDA38 PC1.2 0x007F1810 PC1.1 0x008867F0 PC1.0 0x00888550 XB1.0 ?.
BSShaderProperty::BSShaderProperty()
{
    ulFlags = 0;
    fAlpha = 1.0f;
    iLastRenderPassState = 0;
    pRenderPassList.RemoveAll();
    pDepthMapRenderPassList.RemoveAll();
    pLocalMapRenderPassList.RemoveAll();
    pSIBlockRenderPassList.RemoveAll();
    uiObjectType = 0;
}

// FUNCTION PC1.2.1 0x007E2650 XB1.2.1 0x826FD8D0 PC1.2 0x007F1670 PC1.1 0x00886900 PC1.0 0x00888360 XB1.0 ?.
BSShaderProperty::~BSShaderProperty()
{
    ulFlags = 0;
    ClearRenderPasses();
}

// Retail RemoveHead unlinks the head in place; the shared NiTList.h version
// goes through RemovePos.
// Type location src: inferred.
template <class T>
class NiTPointerListPop : public NiTPointerList<T>
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline T PopHead()
    {
        NiTListItem<T>* pItem = this->m_pkHead;
        this->m_pkHead = pItem->m_pkNext;
        if (this->m_pkHead)
            this->m_pkHead->m_pkPrev = 0;
        else
            this->m_pkTail = 0;
        T element = pItem->m_element;
        this->DeleteItem(pItem);
        --this->m_uiCount;
        return element;
    }
};

// Deletes every pass in one list.
#define DELETE_RENDER_PASSES(LIST) \
    while (LIST.GetSize()) \
    { \
        RenderPass* pPass = static_cast<NiTPointerListPop<RenderPass*>&>(LIST).PopHead(); \
        if (pPass) \
            delete pPass; \
    }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007E24C0 XB1.2.1 0x826FD680 PC1.2 0x007F14E0 PC1.1 0x00886640 PC1.0 0x008881B0 XB1.0 ?.
void BSShaderProperty::ClearRenderPasses()
{
    iLastRenderPassState = 0;
    DELETE_RENDER_PASSES(pRenderPassList)
    DELETE_RENDER_PASSES(pDepthMapRenderPassList)
    DELETE_RENDER_PASSES(pLocalMapRenderPassList)
    DELETE_RENDER_PASSES(pSIBlockRenderPassList)
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E2700 XB1.2.1 0x826FD978 PC1.2 0x007F1720 PC1.1 0x008869F0 PC1.0 0x00888460 XB1.0 ?.
BSShaderProperty::RenderPassList* BSShaderProperty::GetRenderPasses(NiGeometry* apGeom,
    SInt32 aiEnabledPasses, UInt32* asCount, bool abUpdateList)
{
    UInt32 uiMode = BSShaderManager::usRenderMode;
#ifdef TES4_PTR64
    // Sun cascades: SpeedTree fronds cast with their own (alpha-tested) shader, from the list the accumulator draws in
    // the sun pass. The list is the main pass's, built here if it is not yet.
    if ((UInt16)uiMode == 5 && BSShaderManager::bSunShadowPass && GetShaderPropertyType() == 8)
    {
        if (!pRenderPassList.GetSize())
        {
            ClearRenderPasses();
            pRenderPassList.AddHead(new RenderPass(apGeom, BSSM_ZONLY, 1, 0, 0));
            iLastRenderPassState = aiEnabledPasses;
        }
        return &pRenderPassList;
    }
#endif
    if ((UInt16)uiMode == 5)
        return &pDepthMapRenderPassList;
    if ((UInt16)uiMode == 6)
        return &pLocalMapRenderPassList;
    if (iLastRenderPassState != aiEnabledPasses)
    {
        ClearRenderPasses();
        RenderPass* pPass = new RenderPass(apGeom, BSSM_ZONLY, 1, 0, 0);
        pRenderPassList.AddHead(pPass);
        iLastRenderPassState = ((UInt16)BSShaderManager::usRenderMode << 8) | aiEnabledPasses;
    }
    return &pRenderPassList;
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E28E0 XB1.2.1 0x826FDB50 PC1.2 0x007F1900 PC1.1 0x00886B90 PC1.0 0x00888660 XB1.0 ?.
void BSShaderProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    NiShadeProperty::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    if (GetFlag(BSSP_SPECULAR))
        apStrings->Add(NiGetViewerString("specular", true));
    if (GetFlag(BSSP_SKINNED))
        apStrings->Add(NiGetViewerString("skinned", true));
    if (GetFlag(BSSP_LOWDETAIL))
        apStrings->Add(NiGetViewerString("lowdetail", true));
    if (GetFlag(BSSP_MULTITEXTURE))
        apStrings->Add(NiGetViewerString("multitexture", true));
    if (GetFlag(BSSP_MULTISPECULAR))
        apStrings->Add(NiGetViewerString("multispecular", true));
    if (GetFlag(BSSP_ENVMAP))
        apStrings->Add(NiGetViewerString("envmap reflection", true));
    if (fAlpha < 1.0f)
        apStrings->Add(NiGetViewerString("fAlpha", fAlpha));
    if (GetFlag(BSSP_ALPHATEX))
        apStrings->Add(NiGetViewerString("alpha base texture", true));
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    apStrings->Add(NiGetViewerString("Scenegraph", (int)(ulFlags >> 28)));
#else
    UInt8 ucSceneGraph = (UInt8)(ulFlags >> 28);
    apStrings->Add(NiGetViewerString("Scenegraph", (int)ucSceneGraph));
#endif
    apStrings->Add(NiGetViewerString("iLastRenderPassState", iLastRenderPassState));
    int iNumPasses = pRenderPassList.GetSize();
    apStrings->Add(NiGetViewerString("number of passes", iNumPasses));
    if (iNumPasses > 0)
    {
        RenderPassList::NiTListIterator pos = pRenderPassList.GetHeadPos();
        RenderPass* pPass = pRenderPassList.GetNext(pos);
        while (pPass)
        {
            if (pPass->eAccumulationHint)
                apStrings->Add(NiGetViewerString(" Fpass", BSShaderManager::GetPassName(pPass->usPassEnum)));
            else
                apStrings->Add(NiGetViewerString("  pass", BSShaderManager::GetPassName(pPass->usPassEnum)));
            if (!pos)
                break;
            pPass = pRenderPassList.GetNext(pos);
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E2490 XB1.2.1 0x826FD630 PC1.2 0x007F1490 PC1.1 0x00886600 PC1.0 0x00888170 XB1.0 ?.
void BSShaderProperty::CopyMembers(BSShaderProperty* pDest, NiCloningProcess& arCloneData)
{
    NiShadeProperty::CopyMembers(pDest, arCloneData);
    pDest->ulFlags = ulFlags;
    pDest->fAlpha = fAlpha;
    pDest->iLastRenderPassState = 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E2CB0 XB1.2.1 0x826FE0E0 PC1.2 0x007F1CD0 PC1.1 0x00886AE0 PC1.0 0x00888A60 XB1.0 ?.
NiObject* BSShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    BSShaderProperty* pDest = new BSShaderProperty;
    CopyMembers(pDest, arCloneData);
    return pDest;
}

// FUNCTION PC1.2.1 0x007E28C0 XB1.2.1 0x826FDB00 PC1.2 0x007F18E0 PC1.1 0x00886B70 PC1.0 0x00888640 XB1.0 ?.

// FUNCTION PC1.2.1 0x007EE7C0 XB1.2.1 0x82707038 PC1.2 0x007FDA10 PC1.1 0x0088FB80 PC1.0 0x00880800 XB1.0 ?.

// FUNCTION PC1.2.1 0x007D97D0 XB1.2.1 0x826F4FA8 PC1.2 0x007E8810 PC1.1 0x0087D890 PC1.0 0x0087D6C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007B27D0 XB1.2.1 0x826EB400 PC1.2 0x007C1240 PC1.1 0x0084E550 PC1.0 0x00856630 XB1.0 ?.

// FUNCTION PC1.2.1 0x007F1D90 XB1.2.1 0x8270CC10 PC1.2 0x00801010 PC1.1 0x008960C0 PC1.0 0x00895E40 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C3200 XB1.2.1 0x826D5548 PC1.2 0x007D1C20 PC1.1 F0x00861BD0 PC1.0 0x00859A30 XB1.0 ?.

// INIT PC1.2.1 0x00A115F0 XB1.2.1 ? PC1.2 0x00A04BC0 PC1.1 0x009EE500 PC1.0 0x009DCF10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46000 XB1.2.1 0x82A8A7C4 PC1.2 0x00BA1B80 PC1.1 0x00B6BFF4 PC1.0 0x00B52914 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSShaderProperty, NiShadeProperty);

// INIT PC1.2.1 0x00A11610 XB1.2.1 ? PC1.2 0x00A04BE0 PC1.1 0x009EE520 PC1.0 0x009DCF30 XB1.0 ?.
// DEST PC1.2.1 0x00A27760 XB1.2.1 ? PC1.2 0x00A26E00 PC1.1 0x009FB1F0 PC1.0 0x009E9BB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46014 XB1.2.1 0x82A8A7D4 PC1.2 0x00BA1B94 PC1.1 0x00B6C004 PC1.0 0x00B52924 XB1.0 ?. Name src: inferred
NiPointer<NiRefObject> g_spParticleGeometry;

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x007C2900 XB1.2.1 ? PC1.2 F0x007C0C50 PC1.1 F0x00860EF0 PC1.0 F0x00855F00 XB1.0 ?.
void SpeedTreeShaderLightingProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSShaderLightingProperty::GetViewerStrings(apStrings);
}

// FUNCTION PC1.2.1 0x007A9B70 XB1.2.1 ? PC1.2 0x007B8550 PC1.1 0x008586F0 PC1.0 0x00858600 XB1.0 ?.
// FUNCTION PC1.2.1 0x007A9AF0 XB1.2.1 ? PC1.2 0x007B84B0 PC1.1 0x007B6C10 PC1.0 0x007B6B60 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int>,BSShaderProperty::RenderPass *>;

// FUNCTION PC1.2.1 0x007AA9B0 XB1.2.1 ? PC1.2 0x007B9350 PC1.1 0x008588C0 PC1.0 0x00859AD0 XB1.0 ?.
// FUNCTION PC1.2.1 0x007AA660 XB1.2.1 ? PC1.2 0x007B9050 PC1.1 0x00858810 PC1.0 0x008599C0 XB1.0 ?.
template class NiTPointerListBase<NiTPointerAllocator<unsigned int>,BSShaderProperty::RenderPass *>;

// FUNCTION PC1.2.1 0x007AA960 XB1.2.1 ? PC1.2 0x007B92D0 PC1.1 F0x00858780 PC1.0 F0x00858700 XB1.0 ?.
template class NiTPointerList<BSShaderProperty::RenderPass *>;

// FUNCTION PC1.2.1 0x007B3840 XB1.2.1 0x826EC738 PC1.2 0x007C22B0 PC1.1 0x0084E390 PC1.0 0x00857830 XB1.0 ?.

// FUNCTION PC1.2.1 0x007B2450 XB1.2.1 0x826EB5E0 PC1.2 0x007C0FE0 PC1.1 0x0084E3B0 PC1.0 0x00857850 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C4AF0 XB1.2.1 0x826D69A8 PC1.2 0x007D3510 PC1.1 0x00863010 PC1.0 0x00862EE0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C35D0 XB1.2.1 0x826D57E8 PC1.2 0x007D1FF0 PC1.1 0x00863030 PC1.0 0x00862F00 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C3130 XB1.2.1 ? PC1.2 0x007D1BA0 PC1.1 F0x00416390 PC1.0 F0x004165C0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >,unsigned long,TallGrassShaderProperty::CachedGrass *>;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00861740 PC1.0 F0x00861630 XB1.0 ? NiTMapBase<NiTPointerAllocator<unsigned int>,unsigned long,TallGrassShaderProperty::CachedGrass *>::~NiTMapBase.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00861760 PC1.0 F0x00861650 XB1.0 ? NiTPointerMap<unsigned long,TallGrassShaderProperty::CachedGrass *>::~NiTPointerMap.

// FUNCTION PC1.2.1 0x007C2FD0 XB1.2.1 ? PC1.2 0x007D1990 PC1.1 F0x00780C50 PC1.0 F0x00780E20 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C3160 XB1.2.1 ? PC1.2 F0x007C1210 PC1.1 F0x00692760 PC1.0 F0x00416A20 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >,char const *,NiPointer<TallGrassShaderProperty::CachedGeometry> >;

// FUNCTION PC1.2.1 0x007C3110 XB1.2.1 ? PC1.2 0x007D1AD0 PC1.1 F0x00780C50 PC1.0 F0x00780E20 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x007C2FF0 XB1.2.1 ? PC1.2 0x007D19B0 PC1.1 0x00780C70 PC1.0 0x00780E40 XB1.0 ?.
// FUNCTION PC1.2.1 0x007C3190 XB1.2.1 0x8246D420 PC1.2 0x006B90A0 PC1.1 0x0086C870 PC1.0 0x0086A430 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C3830 XB1.2.1 ? PC1.2 0x007D2250 PC1.1 0x00863180 PC1.0 0x00863050 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x008617D0 PC1.0 F0x008616C0 XB1.0 ? NiTMapBase<NiTPointerAllocator<unsigned int>,char const *,NiPointer<TallGrassShaderProperty::CachedGeometry> >::~NiTMapBase.
template class NiTPointerMap<char const *,NiPointer<TallGrassShaderProperty::CachedGeometry> >;

// FUNCTION PC1.2.1 0x007C37E0 XB1.2.1 ? PC1.2 0x007D2200 PC1.1 F0x00861960 PC1.0 0x008617F0 XB1.0 ?.
template <>
NiTStringTemplateMap<NiTPointerMap<char const *,NiPointer<TallGrassShaderProperty::CachedGeometry> >,NiPointer<TallGrassShaderProperty::CachedGeometry> >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < m_uiHashSize; i++)
        {
            NiTMapItem<const char*, NiPointer<TallGrassShaderProperty::CachedGeometry> >* pkItem = m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, NiPointer<TallGrassShaderProperty::CachedGeometry> >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

// FUNCTION PC1.2.1 0x007C4B30 XB1.2.1 ? PC1.2 0x007D3550 PC1.1 0x0086A720 PC1.0 0x008671C0 XB1.0 ?.
// Out of line in 1.0/1.1 (the g_kCachedGrassGeometryMap static initializer); inlined by 1.2.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x008631A0 PC1.0 0x00863070 XB1.0 ?.
template class NiTStringTemplateMap<NiTPointerMap<char const *,NiPointer<TallGrassShaderProperty::CachedGeometry> >,NiPointer<TallGrassShaderProperty::CachedGeometry> >;

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00863750 PC1.0 0x00863620 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00863730 PC1.0 0x00863600 XB1.0 ?.
template class NiTStringPointerMap<NiPointer<TallGrassShaderProperty::CachedGeometry> >;

// FUNCTION PC1.2.1 0x007B2560 XB1.2.1 ? PC1.2 0x007C10F0 PC1.1 0x0084CDF0 PC1.0 0x00855FE0 XB1.0 ?.
template NiTPointerListBase<NiTPointerAllocator<UInt32>, DistantLODGroup * >::~NiTPointerListBase();

// FUNCTION PC1.2.1 0x007B27F0 XB1.2.1 ? PC1.2 0x007C1260 PC1.1 F0x0084CDF0 PC1.0 F0x00855FE0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007B2170 XB1.2.1 ? PC1.2 0x007C0D10 PC1.1 0x0084CC10 PC1.0 0x00855FD0 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int>,DistantLODGroup *>;

// FUNCTION PC1.2.1 0x007B22A0 XB1.2.1 ? PC1.2 0x007C0E40 PC1.1 0x0084CD70 PC1.0 0x00856170 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, DistantLODGroup * >;

// TallGrassGroup list destructor: emitted from Bethesda shader code (built with C++ EH).
// FUNCTION PC1.2.1 0x007C2F10 XB1.2.1 ? PC1.2 0x007D18D0 PC1.1 0x00861060 PC1.0 0x00861380 XB1.0 ?.
template NiTPointerListBase<NiTPointerAllocator<UInt32>, TallGrassGroup * >::~NiTPointerListBase();

// FUNCTION PC1.2.1 0x007C2F70 XB1.2.1 ? PC1.2 0x007D1930 PC1.1 0x00861000 PC1.0 0x00861330 XB1.0 ?.
template NiTPointerListBase<DFALL<long>, long>::~NiTPointerListBase();

// FUNCTION PC1.2.1 0x007C3220 XB1.2.1 ? PC1.2 0x007D1C40 PC1.1 F0x00861060 PC1.0 F0x00861380 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C3230 XB1.2.1 ? PC1.2 0x007D1C50 PC1.1 F0x00861000 PC1.0 F0x00861330 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C3570 XB1.2.1 ? PC1.2 0x007D1F90 PC1.1 0x008616A0 PC1.0 0x00861EE0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007EE310 XB1.2.1 ? PC1.2 0x007FD510 PC1.1 0x0088F620 PC1.0 0x0087EE20 XB1.0 ?.

void SetLight3x(SInt32 aiSlot, ShadowSceneLight* apLight, float afScale);
// Applies one light to a slot, picking the writer by the current mode.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007EE390 XB1.2.1 0x82706DD8 PC1.2 0x007FD590 PC1.1 0x0088F700 PC1.0 0x00880380 XB1.0 ?.
void SetSceneLight(SInt32 aiSlot, ShadowSceneLight* apLight, float afScale)
{
    if (BSShaderManager::pCurrentRenderPass->pGeometry->GetShader()->GetShaderType() == 0x1B)
        SetLight3x(aiSlot, apLight, afScale);
    else
        BSShaderLightingProperty::SetLight1x2x(aiSlot, apLight, afScale);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007EE3E0 XB1.2.1 0x82706A88 PC1.2 0x007FD5E0 PC1.1 0x0088F730 PC1.0 0x008803B0 XB1.0 ?.
void BSShaderLightingProperty::AddDecal(DECAL_DATA* apDecal)
{
    kDecals.AddTail(apDecal);
    iLastRenderPassState = 0;
}

// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);

// FUNCTION PC1.2.1 0x007E2370 XB1.2.1 0x826FD508 PC1.2 0x007F1370 PC1.1 0x00886500 PC1.0 0x00888070 XB1.0 ?.
BSShaderProperty::RenderPass::RenderPass(NiGeometry* apGeometry, UInt16 ausPassEnum, UInt8 aucAccumulationHint,
    UInt8 aucMaxNumLights, ...)
{
    pGeometry = apGeometry;
    usPassEnum = ausPassEnum;
    ucMaxNumLights = aucMaxNumLights;
    eAccumulationHint = aucAccumulationHint;
    bFirstPass = false;
    ppSceneLights = 0;
    if (aucMaxNumLights > 0)
    {
        int iCount = aucMaxNumLights;
        ppSceneLights = new ShadowSceneLight*[iCount];
        va_list kArgs;
        va_start(kArgs, aucMaxNumLights);
        for (int i = 0; i < iCount; i++)
#ifdef TES4_PTR64   // va_list is not a pointer to the stack slots everywhere
            ppSceneLights[i] = va_arg(kArgs, ShadowSceneLight*);
#else
            ppSceneLights[i] = ((ShadowSceneLight**)kArgs)[i];
#endif
        va_end(kArgs);
    }
    ucNumLights = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x005889B0 XB1.2.1 0x825E4788 PC1.2 0x00573770 PC1.1 0x0057C230 PC1.0 0x0057C410 XB1.0 ?.

// FUNCTION PC1.2.1 0x007A9AC0 XB1.2.1 ? PC1.2 0x007B8480 PC1.1 0x00859BD0 PC1.0 0x00859A10 XB1.0 ?.

// FUNCTION PC1.2.1 0x007A9B50 XB1.2.1 ? PC1.2 0x007B8530 PC1.1 0x008586D0 PC1.0 0x008585E0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007A9AE0 XB1.2.1 ? PC1.2 0x007B86D0 PC1.1 F0x00858780 PC1.0 F0x00858700 XB1.0 ?.

// FUNCTION PC1.2.1 0x007C31E0 XB1.2.1 ? PC1.2 0x006B90F0 PC1.1 0x00861320 PC1.0 0x008611B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007E2400 XB1.2.1 0x826FD5A0 PC1.2 0x007F1400 PC1.1 0x00886570 PC1.0 0x008880E0 XB1.0 ?.
BSShaderProperty::RenderPass::~RenderPass()
{
    usPassEnum = 0;
    if (ppSceneLights)
        delete ppSceneLights;
    ppSceneLights = 0;
    ucNumLights = 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E2430 XB1.2.1 ? PC1.2 0x007F1430 PC1.1 0x008865A0 PC1.0 0x00888110 XB1.0 ?.
void BSShaderProperty::SetAlpha(float afAlpha)
{
    if ((fAlpha >= 1.0f && afAlpha < 1.0f)
        || (fAlpha < 1.0f && afAlpha >= 1.0f))
        iLastRenderPassState = 0;
    fAlpha = afAlpha;
}

struct ReferenceVolume;

struct IDLE_ANIM_ROOT;
template <class T0, class T1> class BSTPersistentList;
template <class T0, class T1> class NiTMap;
template <class T0> class DFALL;

// FUNCTION PC1.2.1 0x007A9B90 XB1.2.1 ? PC1.2 0x007B8570 PC1.1 0x00858710 PC1.0 0x00858620 XB1.0 ?.
template class BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * >;

// FUNCTION PC1.2.1 0x007A9B40 XB1.2.1 ? PC1.2 0x007B8500 PC1.1 F0x00858460 PC1.0 F0x00858390 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int>,ReferenceVolume *>;

// FUNCTION PC1.2.1 0x007A9B00 XB1.2.1 ? PC1.2 0x007B84C0 PC1.1 F0x008585F0 PC1.0 F0x00858560 XB1.0 ?.

class TallGrassGroup;

// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00861B00 PC1.0 - XB1.0 ?.
// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x007C2A40 XB1.2.1 0x8218C7A0 PC1.2 0x008C00F0 PC1.1 0x006E0F10 PC1.0 0x00860EE0 XB1.0 ?.
void NiTMapBase<NiTPointerAllocator<unsigned int>, const NiObject*, unsigned int>::RemoveAll()
{
    for (UInt32 i = 0; i < m_uiHashSize; ++i)
    {
        while (m_ppkHashTable[i])
        {
            NiTMapItem<const NiObject*, unsigned int>* pkSave = m_ppkHashTable[i];
            m_ppkHashTable[i] = pkSave->m_pkNext;
            ClearValue(pkSave);
            DeleteItem(pkSave);
        }
    }
    m_kAllocator.m_uiCount = 0;
}

// FUNCTION PC1.2.1 0x007C2AB0 XB1.2.1 ? PC1.2 0x007D1430 PC1.1 0x008611F0 PC1.0 0x00861080 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, TallGrassGroup * >;

struct DECAL_DATA;

// FUNCTION PC1.2.1 0x007ECC40 XB1.2.1 ? PC1.2 0x007FBE40 PC1.1 0x0088E180 PC1.0 0x0087ED60 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, DECAL_DATA * >;

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007ED600 XB1.2.1 0x82705038 PC1.2 0x007FC800 PC1.1 0x0088EB70 PC1.0 0x0087F830 XB1.0 ?.
UInt16 BSShaderLightingProperty::GetNumberofActiveNonShadowLights()
{
    UInt32 uiCount = 0;
    for (NiTListItem<ShadowSceneLight*>* pNode = kLights.m_pkHead; pNode; )
    {
        ShadowSceneLight** ppLight = &pNode->m_element;
        pNode = pNode->m_pkNext;
        ShadowSceneLight* pLight = *ppLight;
        if (pLight && pLight->usFrustumCull != 0xFF && pLight->bCastShadow == 0)
            ++uiCount;
    }
    return uiCount;
}

extern NiTPointerMap<unsigned int, NiPointer<DistantLODShaderProperty::CachedGeometry> > g_kCachedDistantLODGeometryMap;
// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x007C2900 XB1.2.1 ? PC1.2 F0x007C0C50 PC1.1 F0x00860EF0 PC1.0 F0x00855F00 XB1.0 ?.
void TallGrassShaderProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSShaderLightingProperty::GetViewerStrings(apStrings);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0073DAA0 XB1.2.1 ? PC1.2 F0x00909940 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
SInt32 TallGrassShaderProperty::GetShaderPropertyType()
{
    return 4;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x007EFA60 XB1.2.1 ? PC1.2 F0x00800CA0 PC1.1 F0x00893D40 PC1.0 F0x00893AB0 XB1.0 ?.
UInt32 SpeedTreeShaderLightingProperty::GetClampD3D()
{
    return TextureClampMode;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 ? PC1.0 0x00861A50 XB1.0 ?.
