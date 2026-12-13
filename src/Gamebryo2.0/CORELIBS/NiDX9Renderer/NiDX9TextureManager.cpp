// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9TextureManager.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SourceTextureData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"

namespace
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsPowerOfTwo(UInt32 value)
    {
        if (value == 0)
            return false;
        return (value & (value - 1)) == 0;
    }

    // Finds or creates the renderer data of a texture under the renderer's
    // source data lock. Source textures get their data created on demand.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiDX9TextureData* AcquireTextureData(NiDX9Renderer* renderer,
        NiTexture* texture, bool* pbCreated)
    {
        NiDX9Renderer* globalRenderer = static_cast<NiDX9Renderer*>(
            NiRenderer::GetRenderer());
        globalRenderer->LockSourceDataCriticalSection();
        NiDX9TextureData* data = reinterpret_cast<NiDX9TextureData*>(
            texture->GetRendererData());
        if (!data)
        {
            void* source = NiObject::DynamicCast(&NiSourceTexture::ms_RTTI,
                texture);
            if (!source)
            {
                globalRenderer->UnlockSourceDataCriticalSection();
                return 0;
            }
            data = NiDX9SourceTextureData::Create((NiSourceTexture*)static_cast<NiTexture*>(source), renderer);
            if (pbCreated)
                *pbCreated = true;
        }
        globalRenderer->UnlockSourceDataCriticalSection();
        return data;
    }
}

// Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077ABF0 XB1.2.1 0x825D8C40 PC1.2 0x008BA3A0 PC1.1 0x006DFA10 PC1.0 0x006DFA50 XB1.0 ?.
NiDX9TextureManager::NiDX9TextureManager(NiDX9Renderer* pkRenderer)
{
    assert(pkRenderer);
    m_pkRenderer = pkRenderer;
    m_pkD3DDevice9 = m_pkRenderer->GetD3DDevice();
    D3D_POINTER_REFERENCE(m_pkD3DDevice9);
}

// Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077AC30 XB1.2.1 ? PC1.2 0x008BA3E0 PC1.1 0x006DFA50 PC1.0 0x006DFA90 XB1.0 ?.
UInt32 NiDX9TextureManager::GetTexture(UInt32 width, UInt32 height, UInt32 levels, UInt32 usage, UInt32 format, UInt32 pool)
{
    return NULL;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077AC90 XB1.2.1 0x825D8D88 PC1.2 0x008BA440 PC1.1 0x006DFAA0 PC1.0 0x006DFAE0 XB1.0 ?.
D3DBaseTexturePtr NiDX9TextureManager::PrepareTextureForRendering(NiTexture* pkNewTexIm,
    bool* pbChanged, bool* bMipmap, bool* pbNonPow2)
{
    *pbChanged = false;
    *bMipmap = false;
    *pbNonPow2 = false;
    if (!pkNewTexIm)
        return NULL;

    NiDX9Renderer* renderer = static_cast<NiDX9Renderer*>(
        NiRenderer::GetRenderer());
#ifdef VIBLIVION
    // Lock-free fast path: loaders hold this lock while building textures, stalling the render thread. The
    // renderer data is published last (NiDX9SourceTextureData::Create), so non-null means finished.
    NiDX9TextureData* data = reinterpret_cast<NiDX9TextureData*>(
        pkNewTexIm->GetRendererData());
    if (data)
        goto have_data;
    renderer->m_kSourceDataCriticalSection.Lock();
    data = reinterpret_cast<NiDX9TextureData*>(pkNewTexIm->GetRendererData());
#else
    renderer->m_kSourceDataCriticalSection.Lock();
    NiDX9TextureData* data = reinterpret_cast<NiDX9TextureData*>(
        pkNewTexIm->GetRendererData());
#endif
    if (!data)
    {
        NiSourceTexture* source = static_cast<NiSourceTexture*>(
            NiObject::DynamicCast(&NiSourceTexture::ms_RTTI, pkNewTexIm));
        if (source)
        {
            data = NiDX9SourceTextureData::Create((NiSourceTexture*)source, m_pkRenderer);
            *pbChanged = true;
            renderer->m_kSourceDataCriticalSection.Unlock();
        }
        else
        {
            renderer->m_kSourceDataCriticalSection.Unlock();
            return 0;
        }
    }
    else
    {
        renderer->m_kSourceDataCriticalSection.Unlock();
    }
#ifdef VIBLIVION
have_data:
#endif
    *pbNonPow2 = (IsPowerOfTwo(data->GetWidth()) &&
        IsPowerOfTwo(data->GetHeight())) ? false : true;

    NiDX9TextureData* target = data->GetAsRenderedTexture();
    if (target)
        return target->GetD3DTexture();
    target = data->GetAsDynamicTexture();
    if (target)
        return target->GetD3DTexture();

    NiDX9SourceTextureData* source = static_cast<NiDX9SourceTextureData*>(
        data->GetAsSourceTexture());
    if (source)
    {
        if (!data->GetD3DTexture())
        {
            source->Update();
            *pbChanged = true;
        }
        else if (!static_cast<NiSourceTexture*>(pkNewTexIm)->GetStatic())
        {
            source->Update();
        }
    }
    *bMipmap = data->GetLevels() > 1;
    return data->GetD3DTexture();
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x0077AE10 XB1.2.1 0x825D8FA0 PC1.2 0x008BA5C0 PC1.1 0x006DFC10 PC1.0 0x006DFC50 XB1.0 ?.
bool NiDX9TextureManager::PrecacheTexture(NiTexture* pkIm, bool bForceLoad, bool bLocked)
{
    if (!pkIm)
        return false;
    
    // We now know that pkNewTexIm is valid - so, we get the texture data
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    pkRenderer->LockSourceDataCriticalSection();
    NiDX9TextureData* pkTexData = 
        (NiDX9TextureData*)pkIm->GetRendererData();

    if (!pkTexData)
    {
        NiSourceTexture* pkSourceTex = (NiSourceTexture*)NiSourceTexture::DynamicCast(&NiSourceTexture::ms_RTTI, pkIm);

        if (pkSourceTex)
        {
            pkTexData = NiDX9SourceTextureData::Create(pkSourceTex, 
                m_pkRenderer);
        }
        else
        {
            // By definition, a rendered texture must have been created for
            // a given renderer.  If we don't already have a texture data
            // object, we never will.
            pkRenderer->UnlockSourceDataCriticalSection();
            return false;
        }
    }    
    pkRenderer->UnlockSourceDataCriticalSection();

    NiDX9RenderedTextureData* pkRendered = pkTexData->GetAsRenderedTexture();
    if (pkRendered) // renderer texture
    {
        if (pkRendered->GetD3DTexture())
            return true;
        else
            return false;
    }

    NiDX9DynamicTextureData* pkDynamicTexData
        = pkTexData->GetAsDynamicTexture();
    if (pkDynamicTexData) // renderer texture
    {
        if (pkDynamicTexData->GetD3DTexture())
            return true;
        else
            return false;
    }

    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077AEE0 XB1.2.1 ? PC1.2 0x008BA690 PC1.1 0x006DFCE0 PC1.0 0x006DFD20 XB1.0 ?.
UInt32 NiDX9TextureManager::GetFormatFromTexture(NiTexture* texture)
{
    if (texture->GetRendererData())
    {
        NiDX9TextureData* data = reinterpret_cast<NiDX9TextureData*>(
            texture->GetRendererData());
        return reinterpret_cast<const NiPixelFormat*>(
            data->GetPixelFormat())->GetExtraData();
    }
    else
    {
        NiSourceTexture* pkSource = static_cast<NiSourceTexture*>(
            NiObject::DynamicCast(&NiSourceTexture::ms_RTTI, texture));
        if (pkSource && m_pkRenderer->CreateSourceTextureRendererData(pkSource))
        {
            NiDX9TextureData* data = reinterpret_cast<NiDX9TextureData*>(
                texture->GetRendererData());
            if (data)
                return reinterpret_cast<const NiPixelFormat*>(
                    data->GetPixelFormat())->GetExtraData();
        }
        return 0x16;
    }
}

// FUNCTION PC1.2.1 0x0077AC40 XB1.2.1 ? PC1.2 0x008BA3F0 PC1.1 0x006DFA60 PC1.0 0x006DFAA0 XB1.0 ?.
