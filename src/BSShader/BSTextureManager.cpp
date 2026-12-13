// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/bstexturemanager.cpp).
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <windows.h>
#include "BSShader/DebugShader.h"
#include "BSShader/HDRShader.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "TESShared/Renderer.h"
#include "BSShader/BSShader.h"

// GLOBAL PC1.2.1 0x00B42E98 XB1.2.1 ? PC1.2 0x00B9E9D8 PC1.1 0x00B68E34 PC1.0 0x00B4F17C XB1.0 ?. Name src: inferred
bool g_abPassTypeEnabled[13];

// GLOBAL PC1.2.1 0x00B43071 XB1.2.1 0x82A50765 PC1.2 0x00B9EBB1 PC1.1 0x00B6901E PC1.0 0x00B4F366 XB1.0 ?. Name src: FNV PDB
bool BSShaderManager::bFPFiltering;

// GLOBAL PC1.2.1 0x00B43072 XB1.2.1 ? PC1.2 0x00B9EBB2 PC1.1 0x00B6901F PC1.0 0x00B4F367 XB1.0 ?. Name src: FNV PDB
bool BSShaderManager::bAnisoMinFiltering;

// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);

// GLOBAL PC1.2.1 0x00B3FF00 XB1.2.1 ? PC1.2 0x00BA4E00 PC1.1 0x00B6340C PC1.0 0x00B4978C XB1.0 ?. Name src: FNV PDB
bool NiRenderedTexture::bStaticRenderedTexture;

// GLOBAL PC1.2.1 0x00B2C994 XB1.2.1 ? PC1.2 0x00B27824 PC1.1 0x00AE777C PC1.0 0x00AD216C XB1.0 ?. Name src: inferred
UInt32 g_uiShadowMapD3DFormat = 114;

// GLOBAL PC1.2.1 0x00B2752C XB1.2.1 ? PC1.2 0x00B2E1F4 PC1.1 0x00AE659C PC1.0 0x00AD0F8C XB1.0 ?. Name src: inferred
UInt32 g_uiRenderedTextureD3DFormat = 20;

// GLOBAL PC1.2.1 0x00B27530 XB1.2.1 ? PC1.2 0x00B2E1F8 PC1.1 0x00AE65A0 PC1.0 0x00AD0F90 XB1.0 ?. Name src: inferred
UInt8 g_ucRenderedTextureDefaultFormat = 1;

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x007C1960 XB1.2.1 0x826E07E8 PC1.2 0x007D0360 PC1.1 0x0086C8F0 PC1.0 0x0086C6E0 XB1.0 ?.
BSRenderedTexture* BSTextureManager::BorrowFrustumShadowTexture()
{
    NiPointer<BSRenderedTexture> spfoundTexture;
    if (unusedFrustumShadowRTPool.GetSize() > 0)
    {
        spfoundTexture = unusedFrustumShadowRTPool.RemoveHead();
        usedFrustumShadowRTPool.AddTail(spfoundTexture);
    }
    return spfoundTexture;
}

// FUNCTION PC1.2.1 0x007C1FF0 XB1.2.1 ? PC1.2 0x007D09F0 PC1.1 0x0086CF30 PC1.0 0x0086CD20 XB1.0 ?.
BSTextureManager::BSTextureManager()
{
    NiRenderTargetGroup* pgroup = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup();
    if (Renderer::eMode >= 2)
    {
        NiDX9AdditionalDepthStencilBufferData::ms_bDiscard = 0;
        spSharedDepthBuffer = NiDepthStencilBuffer::CreateCompatible(pgroup->GetBuffer(0), NiRenderer::GetRenderer());
        NiDX9AdditionalDepthStencilBufferData::ms_bDiscard = 1;
    }
    else
        spSharedDepthBuffer = pgroup->GetDepthStencilBuffer();
    spShadowDepthBuffer = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007C1740 XB1.2.1 ? PC1.2 F0x004A0300 PC1.1 F0x008671C0 PC1.0 F0x00867040 XB1.0 ?.
// FUNCTION PC1.2.1 F0x007D1FD0 XB1.2.1 ? PC1.2 F0x007CFF10 PC1.1 F0x0086C2C0 PC1.0 F0x0086C0F0 XB1.0 ?.
// FUNCTION PC1.2.1 F0x007C17D0 XB1.2.1 ? PC1.2 F0x007D5590 PC1.1 0x0086C750 PC1.0 0x0086C580 XB1.0 ?.
// FUNCTION PC1.2.1 0x007C2100 XB1.2.1 0x826E0458 PC1.2 0x007D0B00 PC1.1 0x0086D090 PC1.0 0x0086CE80 XB1.0 ?.
BSTextureManager::~BSTextureManager()
{
    while (usedFrustumShadowRTPool.GetSize())
        usedFrustumShadowRTPool.RemoveHead();
    while (unusedFrustumShadowRTPool.GetSize())
        unusedFrustumShadowRTPool.RemoveHead();
    while (usedRTPool.GetSize())
    {
        BSTextureManager::RenderedTextureData* pEntry = usedRTPool.GetHead();
        pEntry->spRenderedTexture = 0;
        usedRTPool.RemoveHead();
        delete pEntry;
    }
    while (unusedRTPool.GetSize())
    {
        BSTextureManager::RenderedTextureData* pEntry = unusedRTPool.GetHead();
        pEntry->spRenderedTexture = 0;
        unusedRTPool.RemoveHead();
        delete pEntry;
    }
    spSharedDepthBuffer = 0;
    spShadowDepthBuffer = 0;
}

// Creates a square render target.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C2420 XB1.2.1 ? PC1.2 0x007D0E20 PC1.1 0x0086D3C0 PC1.0 0x0086D1B0 XB1.0 ?.
BSRenderedTexture* BSTextureManager::BorrowRenderedTexture(NiRenderer* apRenderer, UInt32 aeType, UInt32 alAdditionalFlags, UInt32 apAliasTex, UInt32 uiAliasOffset)
{
    return BorrowRenderedTexture(apRenderer, aeType, aeType, alAdditionalFlags, apAliasTex, uiAliasOffset);
}

// Creates the shared render targets and releases them to the pool.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C2450 XB1.2.1 0x826E0CF0 PC1.2 0x007D0E50 PC1.1 0x0086D3F0 PC1.0 0x0086D1E0 XB1.0 ?.
void BSTextureManager::PrecreateTextures(NiRenderer* apRenderer)
{
    BSRenderedTexture* apTargets[13];
    if (BSShaderManager::bHDR)
    {
        apTargets[0] = BorrowRenderedTexture(((NiD3DRenderer*)BSShaderManager::pRenderer), 1, 1, 0x24, 0x71, 0);
        apTargets[1] = BorrowRenderedTexture(((NiD3DRenderer*)BSShaderManager::pRenderer), 1, 1, 0x24, 0x71, 0);
        apTargets[2] = BorrowRenderedTexture(((NiD3DRenderer*)BSShaderManager::pRenderer), 1, 1, 0x24, 0x71, 0);
        apTargets[3] = BorrowRenderedTexture(((NiD3DRenderer*)BSShaderManager::pRenderer), 4, 4, 0x26, 0x71, 0);
        apTargets[4] = BorrowRenderedTexture(((NiD3DRenderer*)BSShaderManager::pRenderer), 0x10, 0x10, 0x26, 0x71, 0);
        apTargets[5] = BorrowRenderedTexture(((NiD3DRenderer*)BSShaderManager::pRenderer), 0x40, 0x40, 0x26, 0x71, 0);
        apTargets[6] = BorrowRenderedTexture(((NiD3DRenderer*)BSShaderManager::pRenderer), TEX_HDR_BLURSWAP);
        apTargets[7] = BorrowRenderedTexture(((NiD3DRenderer*)BSShaderManager::pRenderer), TEX_HDR_DOWNSAMPLE);
        apTargets[8] = BorrowRenderedTexture(((NiD3DRenderer*)BSShaderManager::pRenderer), TEX_MAIN_IMAGESPACE);
#ifndef VIBLIVION
        if (BSShaderManager::bFPFiltering && BSShaderManager::bAnisoMinFiltering)
            apTargets[9] = BorrowRenderedTexture(((NiD3DRenderer*)BSShaderManager::pRenderer), TEX_HDR_DOWNSAMPLE_ANISOINTERMEDIATE);
        else
#endif
            apTargets[9] = 0;
    }
    else
    {
        for (int i = 0; i < 10; i++)
            apTargets[i] = 0;
    }
    if (BSShaderManager::bImageSpaceEffects)
    {
        NiRenderer* pOwner = ((NiD3DRenderer*)BSShaderManager::pRenderer);
        UInt32 uiWidth = BSShaderManager::pRenderer->GetDefaultRenderTargetGroup()->GetWidth(0);
        UInt32 uiHeight = pOwner->GetDefaultRenderTargetGroup()->GetHeight(0);
        apTargets[10] = BorrowRenderedTexture(pOwner, uiWidth, uiHeight, 0x26, 0, 0);
    }
    else
        apTargets[10] = 0;
    {
        NiRenderer* pOwner = ((NiD3DRenderer*)BSShaderManager::pRenderer);
        SInt32 iWidth = (SInt32)(float)BSShaderManager::pRenderer->GetDefaultRenderTargetGroup()->GetWidth(0);
        SInt32 iHeight = (SInt32)(float)pOwner->GetDefaultRenderTargetGroup()->GetHeight(0);
        apTargets[11] = BorrowRenderedTexture(pOwner, iWidth, iHeight, BSShaderManager::bImageSpaceEffects ? 0x26 : 0x22, 0, 0);
    }
    {
        NiRenderer* pOwner = ((NiD3DRenderer*)BSShaderManager::pRenderer);
        SInt32 iWidth = (SInt32)(float)BSShaderManager::pRenderer->GetDefaultRenderTargetGroup()->GetWidth(0);
        SInt32 iHeight = (SInt32)(float)pOwner->GetDefaultRenderTargetGroup()->GetHeight(0);
        apTargets[12] = BorrowRenderedTexture(pOwner, iWidth, iHeight, BSShaderManager::bImageSpaceEffects ? 0x26 : 0x22, 0, 0);
    }
    for (int i = 0; i < 13; i++)
    {
        if (apTargets[i])
            ReturnRenderedTexture(apTargets[i]);
    }
}

// Creates a rendered texture for the width and height, optionally wrapping it.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C1430 XB1.2.1 0x826DFF48 PC1.2 0x007D0080 PC1.1 0x0086C430 PC1.0 0x0086C260 XB1.0 ?.
BSRenderedTexture* BSTextureManager::CreateRenderedTexture(NiRenderer* apRenderer, UInt32 auiWidth, UInt32 auiHeight, UInt32 auiA, UInt32 auiB, UInt32 auiFlags)
{
    BSRenderedTexture* pResult = 0;
    NiRefObject* pDepth = 0;
    NiTexture::FormatPrefs kPrefs;
    UInt32 uiSize;
    if (g_bBlurP20Flag)
        uiSize = auiHeight;
    else
    {
        SInt32 iMax = (SInt32)auiWidth > (SInt32)auiHeight ? (SInt32)auiWidth : (SInt32)auiHeight;
        UInt32 uiPow = 1;
        if (iMax > 1)
        {
            do
                uiPow += uiPow;
            while ((SInt32)uiPow < iMax);
        }
        uiSize = uiPow;
        auiWidth = uiPow;
    }
    kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;
    kPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::SMOOTH;
    if (auiA)
    {
        NiRenderedTexture::bStaticRenderedTexture = true;
        g_uiRenderedTextureD3DFormat = auiA;
    }
    UInt32 uiFlag8 = auiFlags & 8;
    if (uiFlag8)
        g_ucRenderedTextureDefaultFormat = 0;
    UInt32 uiFlag80 = auiFlags & 0x80;
    if (uiFlag80)
        NiDX9AdditionalDepthStencilBufferData::ms_bDiscard = 0;
    if (!(auiFlags & 0x100))
        pDepth = spSharedDepthBuffer;
    bool bNot4 = ((~(auiFlags >> 2)) & 1) != 0;
    if (auiFlags & 0x10)
    {
        NiRenderedCubeMap* pTexture = NiRenderedCubeMap::Create(auiWidth, ((NiD3DRenderer*)BSShaderManager::pRenderer), kPrefs);
        if (pTexture)
            pResult = new BSRenderedTexture(pTexture, true, (NiDepthStencilBuffer*)pDepth);
    }
    else
        pResult = BSRenderedTexture::Create(auiWidth, uiSize, kPrefs, bNot4, (NiDepthStencilBuffer*)pDepth);
    if (auiA)
        NiRenderedTexture::bStaticRenderedTexture = false;
    if (uiFlag8)
        g_ucRenderedTextureDefaultFormat = 1;
    if (uiFlag80)
        NiDX9AdditionalDepthStencilBufferData::ms_bDiscard = 1;
    if (!pResult && g_pfnShaderLog)
        g_pfnShaderLog("Unable to create rendered texture", pResult);
    return pResult;
}

// Clears the second held reference.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007C13F0 XB1.2.1 ? PC1.2 0x007D0040 PC1.1 0x0086C400 PC1.0 0x0086C230 XB1.0 ?.
void BSTextureManager::ClearShadowDepthBuffer()
{
    spShadowDepthBuffer = 0;
}

// Moves a target from the in-use list to the free list.
// Name & args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x007C1A30 XB1.2.1 0x826E08F8 PC1.2 0x007D0430 PC1.1 0x0086C9B0 PC1.0 0x0086C7A0 XB1.0 ?.
void BSTextureManager::ReturnFrustumShadowTexture(BSRenderedTexture* apTexToReturn)
{
    if (apTexToReturn)
    {
        NiPointer<BSRenderedTexture> spfoundTexture;
        NiTListItem<NiPointer<BSRenderedTexture> >* it = usedFrustumShadowRTPool.GetHeadPos();
        while (it)
        {
            spfoundTexture = it->m_element;
            if (spfoundTexture == apTexToReturn)
                break;
            it = it->m_pkNext;
        }
        if (it)
        {
            unusedFrustumShadowRTPool.AddTail(spfoundTexture);
            usedFrustumShadowRTPool.RemovePos(it);
        }
    }
}

// Grows or shrinks the pool of spare render targets to the requested count.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C2710 XB1.2.1 ? PC1.2 0x007D1110 PC1.1 0x0086D690 PC1.0 0x0086D480 XB1.0 ?.
void BSTextureManager::SetFrustumShadowTextureCount(NiRenderer* apRenderer, UInt32 auiMaxShadows)
{
    UInt32 uiBusy = usedFrustumShadowRTPool.m_uiCount;
    if (uiBusy == 0)
    {
        UInt32 uiCurrent = unusedFrustumShadowRTPool.m_uiCount;
        if (uiCurrent > auiMaxShadows)
        {
            NiTPointerList<NiPointer<BSRenderedTexture> >* pList = &unusedFrustumShadowRTPool;
            UInt32 uiRemaining = uiCurrent - auiMaxShadows;
            do
            {
                NiPointer<BSRenderedTexture> spfoundTexture = pList->RemoveHead();
                BSRenderedTexture* pTexture = spfoundTexture;
                pTexture->GetRenderTargetGroup()->AttachDepthStencilBuffer(0);
                ReturnRenderedTexture(spfoundTexture);
            }
            while (--uiRemaining);
        }
        else if (uiCurrent < auiMaxShadows)
        {
            UInt32 uiRemaining = auiMaxShadows - uiCurrent;
            do
            {
                NiPointer<BSRenderedTexture> spfoundTexture = (BSRenderedTexture*)BorrowRenderedTexture(apRenderer, TEX_SHADOWS_SHADOWMAPFRUSTUM);
                BSRenderedTexture* pTexture = spfoundTexture;
                pTexture->GetRenderTargetGroup()->AttachDepthStencilBuffer((NiDepthStencilBuffer*)GetShadowDepthBuffer());
                unusedFrustumShadowRTPool.AddTail(spfoundTexture);
            }
            while (--uiRemaining);
        }
    }
}

#ifdef VIBLIVION
void BSTextureManager::FreeUnusedSized(UInt32 auiWidth, UInt32 auiHeight, UInt32 auiFormat)
{
    NiTListItem<BSTextureManager::RenderedTextureData*>* pPos = unusedRTPool.GetHeadPos();
    while (pPos)
    {
        NiTListItem<BSTextureManager::RenderedTextureData*>* pNext = pPos->m_pkNext;
        BSTextureManager::RenderedTextureData* pEntry = pPos->m_element;
        if (pEntry->spRenderedTexture && pEntry->spRenderedTexture->GetWidth() == auiWidth
            && pEntry->spRenderedTexture->GetHeight() == auiHeight
            && (auiFormat == 0 || pEntry->iD3DFormat == auiFormat))
        {
            unusedRTPool.RemovePos(pPos);
            pEntry->spRenderedTexture = 0;
            delete pEntry;
        }
        pPos = pNext;
    }
}
#endif

// Returns the shared depth buffer when it is large enough, else the factory's own square one.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007C1360 XB1.2.1 ? PC1.2 0x007CFFB0 PC1.1 0x0086C380 PC1.0 0x0086C1B0 XB1.0 ?.
void* BSTextureManager::GetShadowDepthBuffer()
{
    Ni2DBuffer* pShared = spSharedDepthBuffer;
    UInt32 uiFormat = g_uiShadowMapD3DFormat;
    NiRenderer* pRenderer = NiRenderer::GetRenderer();
    UInt32 uiSize = BSShaderManager::usShadowMapResolution;
    if (pShared && uiSize <= pShared->GetWidth() && uiSize <= pShared->GetHeight())
        return pShared;
    NiPointer<NiRefObject>& rspOwn = spShadowDepthBuffer;
    if (!rspOwn)
    {
        NiPixelFormat* pFormat = NiDX9PixelFormat::CreateFromD3DFormat(uiFormat);
        const NiPixelFormat* pDepthFormat = pRenderer->FindClosestDepthStencilFormat(pFormat);
        rspOwn = (NiRefObject*)NiDepthStencilBuffer::Create(uiSize, uiSize, pRenderer, *pDepthFormat);
        operator delete((void*)pDepthFormat);
        delete pFormat;
    }
    return (NiRefObject*)rspOwn;
}

#ifdef VIBLIVION
#include "FpsUnlock.h"
#include "TESShared/Settings/XINISetting.h"
// Percent of the screen the world renders at (BSTextureManager::LookupTextureParameters, TEX_MAIN_IMAGESPACE).
SettingT<INISettingCollection> iSceneScale("iSceneScale:Display", 100);
// The dynamic scale's current value (FpsUnlock.cpp), 0 when off; never written to the ini.
int g_iSceneScaleDynamic;

// Size HDR blur targets so bloom sharpness scales with resolution and Hor+ aspect ratios:
// - Keep vanilla 256 height up to 768p (480p, 720p, 768p)
// - Promote to 512 above 768p (1080p, 1440p, 3440x1440, 4K / 2160p+) to avoid 4x FP16 RT cost at 4K+
// Above 16:9 (when non-power-of-two targets are active), widen width proportionally so Hor+ FOVs keep circular bloom.
static void GetHDRBlurTargetDimensions(NiRenderer* apOwner, UInt32& auiBlurW, UInt32& auiBlurH, UInt32& auiScreenH)
{
    NiRenderTargetGroup* pGroup = apOwner ? apOwner->GetDefaultRenderTargetGroup() : 0;
    UInt32 uiScreenW = pGroup ? pGroup->GetWidth(0) : 0;
    auiScreenH = pGroup ? pGroup->GetHeight(0) : 0;
    if (auiScreenH > 768u)
        auiBlurH = 0x200u;
    else
        auiBlurH = 0x100u;
    auiBlurW = auiBlurH;
    if (g_bBlurP20Flag && auiScreenH > 0
        && (unsigned long long)uiScreenW * 9ull > (unsigned long long)auiScreenH * 16ull + (auiScreenH / 2u))
    {
        UInt32 uiScaledW = (UInt32)(((unsigned long long)auiBlurH * (unsigned long long)uiScreenW * 9ull
                                        + (unsigned long long)auiScreenH * 8ull)
            / ((unsigned long long)auiScreenH * 16ull));
        uiScaledW = (uiScaledW + 15u) & ~15u;
        if (uiScaledW < auiBlurH)
            uiScaledW = auiBlurH;
        if (uiScaledW > 0x1000u)
            uiScaledW = 0x1000u;
        auiBlurW = uiScaledW;
    }
}
#endif

// Fills the size, format and type of a render target by its id.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007C0D10 XB1.2.1 0x826DF568 PC1.2 0x007CF8C0 PC1.1 0x0086BCA0 PC1.0 0x0086BAD0 XB1.0 ?.
void BSTextureManager::LookupTextureParameters(NiRenderer* apOwner, UInt32 auiId, UInt32* apuiWidth, UInt32* apuiHeight, UInt32* apuiFormat, UInt32* apuiArg, UInt32* apuiType)
{
    *apuiArg = 0;
    switch (auiId)
    {
#ifdef VIBLIVION
    case 0:
    case 2:
    {
        UInt32 uiBlurW = 0, uiBlurH = 0, uiScreenH = 0;
        GetHDRBlurTargetDimensions(apOwner, uiBlurW, uiBlurH, uiScreenH);
        *apuiType = 0x26;
        *apuiHeight = uiBlurH;
        *apuiWidth = uiBlurW;
        *apuiFormat = 0x71;
        return;
    }
    case 1:
    {
        UInt32 uiBlurW = 0, uiBlurH = 0, uiScreenH = 0;
        GetHDRBlurTargetDimensions(apOwner, uiBlurW, uiBlurH, uiScreenH);
        *apuiType = 0x26;
        *apuiWidth = uiBlurW;
        *apuiHeight = max((SInt32)uiBlurH, (SInt32)((float)uiScreenH * 0.5f));
        *apuiFormat = 0x71;
        return;
    }
#else
    case 0:
        *apuiType = 0x26;
        *apuiHeight = 0x100;
        *apuiWidth = 0x100;
        *apuiFormat = 0x71;
        return;
    case 1:
        *apuiType = 0x26;
        *apuiWidth = 0x100;
        *apuiHeight = max(0x100, (SInt32)((float)apOwner->GetDefaultRenderTargetGroup()->GetHeight(0) * 0.5f));
        *apuiFormat = 0x71;
        return;
    case 2:
        *apuiType = 0x26;
        *apuiHeight = 0x100;
        *apuiWidth = 0x100;
        *apuiFormat = 0x71;
        return;
#endif
    case 3:
        *apuiWidth = apOwner->GetDefaultRenderTargetGroup()->GetWidth(0);
        *apuiHeight = apOwner->GetDefaultRenderTargetGroup()->GetHeight(0);
        *apuiType = 0x26;
        *apuiFormat = 0;
        return;
    case 4:
        *apuiWidth = apOwner->GetDefaultRenderTargetGroup()->GetWidth(0);
        *apuiHeight = apOwner->GetDefaultRenderTargetGroup()->GetHeight(0);
#ifdef VIBLIVION
        // World target for image space effects: iSceneScale (50-100%) sizes it while menus and HUD stay native.
        FpsUnlock::SceneTargetSize(*apuiWidth, *apuiHeight);
#endif
        *apuiType = (Renderer::eMode >= 2) ? 0xA2 : 0x22;
        *apuiFormat = BSShaderManager::bHDR ? 0x71 : 0;
        return;
    case 5:
        *(SInt32*)apuiWidth = (SInt32)(float)apOwner->GetDefaultRenderTargetGroup()->GetWidth(0);
        *(SInt32*)apuiHeight = (SInt32)(float)apOwner->GetDefaultRenderTargetGroup()->GetHeight(0);
        *apuiType = BSShaderManager::bImageSpaceEffects ? 0x26 : 0x22;
        *apuiFormat = 0;
        return;
    case 6:
        *apuiHeight = WaterShaderHeightMap::iGridResolution;
        *apuiWidth = WaterShaderHeightMap::iGridResolution;
        *apuiType = 6;
        *apuiFormat = 0x74;
        return;
    case 9:
        *apuiWidth = WaterShaderHeightMap::iGridResolution;
        *apuiHeight = 1;
        *apuiType = 0xC;
        *apuiFormat = 0x51;
        return;
    case 10:
        *apuiWidth = WaterShaderHeightMap::iGridResolution;
        *apuiHeight = 0x10;
        *apuiType = 0xC;
        *apuiFormat = 0x74;
        return;
    case 11:
        *apuiHeight = WaterShaderHeightMap::iGridResolution;
        *apuiWidth = WaterShaderHeightMap::iGridResolution;
        *apuiType = 0xC;
        *apuiFormat = 0x72;
        return;
    case 13:
        *apuiHeight = 0x100;
        *apuiWidth = 0x100;
        *apuiType = 2;
        *apuiFormat = 0x15;
        return;
    case 12:
        *apuiHeight = WaterShaderHeightMap::iGridResolution;
        *apuiWidth = WaterShaderHeightMap::iGridResolution;
        *apuiType = 0xC;
        *apuiFormat = 0x74;
        return;
    case 7:
        *apuiHeight = 0x100;
        *apuiWidth = 0x100;
        *apuiType = 6;
        *apuiFormat = 0x24;
        return;
    case 8:
        *apuiHeight = 0x80;
        *apuiWidth = 0x80;
        *apuiType = 6;
        *apuiFormat = 0x24;
        return;
    case 14:
        *apuiHeight = 0x100;
        *apuiWidth = 0x100;
        *apuiType = 6;
        *apuiFormat = 0;
        return;
    case 15:
    case 16:
        *apuiHeight = g_uiBlurTexSize;
        *apuiWidth = g_uiBlurTexSize;
        *apuiType = 6;
        *apuiFormat = 0;
        return;
    case 17:
    case 18:
        *apuiHeight = 0x80;
        *apuiWidth = 0x80;
        *apuiType = 6;
        *apuiFormat = 0;
        return;
    case 19:
        *apuiHeight = g_uiBlurTexSize;
        *apuiWidth = g_uiBlurTexSize;
        *apuiType = 6;
        *apuiFormat = 0;
        return;
    case 20:
        *apuiWidth = apOwner->GetDefaultRenderTargetGroup()->GetWidth(0);
        *apuiHeight = apOwner->GetDefaultRenderTargetGroup()->GetHeight(0);
#ifdef VIBLIVION
        // Match TEX_MAIN_IMAGESPACE scaled dimensions (Ws x Hs) so refraction UV sampling and depth occlusion align.
        FpsUnlock::SceneTargetSize(*apuiWidth, *apuiHeight);
#endif
        *apuiType = 0x46;
        *apuiFormat = 0;
        return;
    case 21:
        *apuiHeight = 0x100;
        *apuiWidth = 0x100;
        *apuiType = 2;
        *apuiFormat = 0;
        return;
    case 22:
        *apuiHeight = 0x200;
        *apuiWidth = 0x200;
        *apuiType = 6;
        *apuiFormat = 0x72;
        return;
    case 23:
        *apuiWidth = *apuiHeight = BSShaderManager::usShadowMapResolution;
        *apuiType = 6;
        *apuiFormat = g_uiShadowMapD3DFormat;
        return;
    case 24:
        *apuiHeight = 0x100;
        *apuiWidth = 0x100;
        *apuiType = 0x10;
        *apuiFormat = 0;
        return;
    }
}

// Returns a free rendered texture with the size (zero = the default render target's), format, argument and flags,
// moving its entry to the used list, or creates a new one when none is free.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C1B50 XB1.2.1 0x826E09E8 PC1.2 0x007D0550 PC1.1 0x0086CAD0 PC1.0 0x0086C8C0 XB1.0 ?.
BSRenderedTexture* BSTextureManager::BorrowRenderedTexture(NiRenderer* apOwner, UInt32 auiWidth, UInt32 auiHeight, UInt32 auiType, UInt32 auiFormat, UInt32 auiArg)
{
    BSTextureManager::RenderedTextureData* pFound = 0;
    NiRenderer* pRenderer = (NiRenderer*)apOwner;
    UInt32 uiDefaultWidth = pRenderer->GetDefaultRenderTargetGroup()->GetWidth(0);
    UInt32 uiDefaultHeight = pRenderer->GetDefaultRenderTargetGroup()->GetHeight(0);
    if (auiFormat && !(auiType & 8))
    {
        bool bEnabled = false;
        switch (auiFormat)
        {
        case 0x17: if (g_abPassTypeEnabled[0]) bEnabled = true; break;
        case 0x18: if (g_abPassTypeEnabled[1]) bEnabled = true; break;
        case 0x19: if (g_abPassTypeEnabled[2]) bEnabled = true; break;
        case 0x1A: if (g_abPassTypeEnabled[3]) bEnabled = true; break;
        case 0x51: if (g_abPassTypeEnabled[4]) bEnabled = true; break;
        case 0x14: if (g_abPassTypeEnabled[5]) bEnabled = true; break;
        case 0x15: if (g_abPassTypeEnabled[6]) bEnabled = true; break;
        case 0x16: if (g_abPassTypeEnabled[7]) bEnabled = true; break;
        case 0x72: if (g_abPassTypeEnabled[8]) bEnabled = true; break;
        case 0x71: if (g_abPassTypeEnabled[9]) bEnabled = true; break;
        case 0x24: if (g_abPassTypeEnabled[10]) bEnabled = true; break;
        case 0x74: if (g_abPassTypeEnabled[11]) bEnabled = true; break;
        case 0x32: if (g_abPassTypeEnabled[12]) bEnabled = true; break;
        }
        if (!bEnabled && auiFormat == 0x24)
            auiFormat = 0x71;
    }
    NiTListItem<BSTextureManager::RenderedTextureData*>* pPos = unusedRTPool.GetHeadPos();
    while (pPos && !pFound)
    {
        BSTextureManager::RenderedTextureData* pEntry = pPos->m_element;
        if ((pEntry->spRenderedTexture->GetWidth() == auiWidth || (!auiWidth && pEntry->spRenderedTexture->GetWidth() == uiDefaultWidth))
            && (pEntry->spRenderedTexture->GetHeight() == auiHeight
                || (!auiHeight && pEntry->spRenderedTexture->GetHeight() == uiDefaultHeight))
            && pEntry->iD3DFormat == auiFormat && pEntry->iEDRAMFormat == auiArg
            && (pEntry->uFlags | 0x22) == (auiType | 0x22))
            pFound = pEntry;
        else
            pPos = pPos->m_pkNext;
    }
    if (!pFound)
    {
        pFound = new BSTextureManager::RenderedTextureData;
        pFound->uFlags = auiType;
        pFound->iD3DFormat = auiFormat;
        pFound->iEDRAMFormat = auiArg;
        pFound->bUsedThisFrame = 1;
        if ((SInt32)auiWidth > 0 && (SInt32)auiHeight > 0)
            pFound->spRenderedTexture = (BSRenderedTexture*)CreateRenderedTexture((NiRenderer*)apOwner, auiWidth, auiHeight, auiFormat, auiArg, auiType);
        else
            pFound->spRenderedTexture = (BSRenderedTexture*)CreateRenderedTexture((NiRenderer*)apOwner, uiDefaultWidth, uiDefaultHeight, auiFormat, auiArg, auiType);
    }
    else
    {
        unusedRTPool.RemovePos(pPos);
        pFound->bUsedThisFrame = 1;
    }
    usedRTPool.AddTail(pFound);
    return pFound->spRenderedTexture;
}
