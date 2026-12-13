// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX92DBufferData.h).
#ifndef GAMEBRYO_NIDX92DBUFFERDATA_H
#define GAMEBRYO_NIDX92DBUFFERDATA_H

#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Ni2DBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"

class NiDepthStencilBuffer;

// Target-proven common DX9 surface wrapper. Concrete COM ownership and
// derived depth/onscreen policies remain in the renderer recovery boundary.
// Type location src: Gamebryo 2.3.0.1.
// CLASS NiDX92DBufferData. Name src: EXE
class NiDX92DBufferData : public Ni2DBuffer::RendererData
{
public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    rhi::Surface* GetSurface() const { return m_pkSurface; }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDX92DBufferData() : m_pkBuffer(0), m_pkSurface(0), m_pkPixelFormat(0) {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) inline virtual ~NiDX92DBufferData()
    {
        if (m_pkSurface)
        {
            D3D_POINTER_RELEASE(m_pkSurface);
            m_pkSurface = 0;
        }
        operator delete(m_pkPixelFormat);
        m_pkPixelFormat = 0;
    }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076D3B0 XB1.2.1 ? PC1.2 0x008A60A0 PC1.1 F0x006D1FE0 PC1.0 F0x006D1FE0 XB1.0 ?.
    virtual UInt32 GetWidth() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076D3C0 XB1.2.1 ? PC1.2 0x008A60B0 PC1.1 F0x006D1FF0 PC1.0 F0x006D1FF0 XB1.0 ?.
    virtual UInt32 GetHeight() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x00780D10 XB1.2.1 0x825C8C90 PC1.2 F0x00810390 PC1.1 F0x00669FC0 PC1.0 0x0049EA40 XB1.0 ?.
    virtual const NiPixelFormat* GetPixelFormat() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076D3A0 XB1.2.1 ? PC1.2 0x008A6090 PC1.1 0x006D1FD0 PC1.0 0x006D1FD0 XB1.0 ?.
    NiDeclareRootRTTI(NiDX92DBufferData);
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiNode* IsNode() { return 0; }
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiGeometry* IsGeometry() { return 0; }
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiTriBasedGeom* IsTriBasedGeom() { return 0; }
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiParticles* IsParticlesGeom() { return 0; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool CanDisplayFrame();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool DisplayFrame();
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076D430 XB1.2.1 ? PC1.2 0x008A6120 PC1.1 0x006D2070 PC1.0 0x006D2060 XB1.0 ?.
    static void ClearRenderTarget(rhi::Device* pkD3DDevice9,
        unsigned int uiTarget);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076D470 XB1.2.1 ? PC1.2 0x008A6160 PC1.1 F0x006D20B0 PC1.0 F0x006D20A0 XB1.0 ?.
    virtual bool Shutdown();
    virtual bool Recreate(rhi::Device* pkD3DDevice9);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076D3D0 XB1.2.1 ? PC1.2 0x008A60C0 PC1.1 0x006D2000 PC1.0 0x006D2000 XB1.0 ?.
    virtual bool SetRenderTarget(rhi::Device* pkD3DDevice9,
        unsigned int uiTarget = 0);
    virtual bool SetDepthTarget(rhi::Device* pkD3DDevice9);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsValid() { return m_pkSurface ? true : false; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReleaseRTReferences()
    {
        if (m_pkSurface)
        {
            m_pkSurface->Release();
            m_pkSurface = NULL;
        }
        delete m_pkPixelFormat;
        m_pkPixelFormat = NULL;
    }
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076D7F0 XB1.2.1 ? PC1.2 0x008A64E0 PC1.1 0x006D2400 PC1.0 0x006D23F0 XB1.0 ?.
    virtual void ReleaseReferences();

    Ni2DBuffer* m_pkBuffer;  // Name src: inferred
#ifdef VIBLIVION  // the integer view must be pointer-sized
    union { uintptr_t m_uiSurface; rhi::Surface* m_pkSurface; };  // Name src: inferred
#else
    union { UInt32 m_uiSurface; rhi::Surface* m_pkSurface; };  // Name src: inferred
#endif
    NiPixelFormat* m_pkPixelFormat;  // Name src: inferred

public:
    // Donor API declarations (NiDX92DBufferData; Gamebryo 2.3.0.1 / 1.2.2.6).
    // GLOBAL PC1.2.1 0x00B42600 XB1.2.1 ? PC1.2 0x00BA3980 PC1.1 0x00B00C00 PC1.0 0x00AE6F80 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static rhi::Surface* ms_apkCurrentBuffer[4];
    // GLOBAL PC1.2.1 0x00B42610 XB1.2.1 ? PC1.2 0x00BA3990 PC1.1 0x00B00C10 PC1.0 0x00AE6F90 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static rhi::Surface* ms_pkCurrentDepthStencil;
    // GLOBAL PC1.2.1 0x00B42614 XB1.2.1 ? PC1.2 0x00BA3994 PC1.1 0x00B00C14 PC1.0 0x00AE6F94 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static unsigned int ms_uiNumBuffers;
    // GLOBAL PC1.2.1 0x00B42618 XB1.2.1 ? PC1.2 0x00BA3998 PC1.1 0x00B00C18 PC1.0 0x00AE6F98 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static bool ms_bIndependentBitDepths;
};

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00497DD0 XB1.2.1 ? PC1.2 0x00497C90 PC1.1 0x004903A0 PC1.0 0x00490700 XB1.0 ?.
inline NiDX92DBufferData* NiDX92DBufferData::DynamicCast(const NiRTTI* pkRTTI,
    const NiDX92DBufferData* pkObject)
{
    if (!pkObject)
    {
        return false;
    }
    return pkObject->DynamicCast(pkRTTI);
}

#ifndef VIBLIVION
typedef char NiDX92DBufferDataSizeCheck[
    sizeof(NiDX92DBufferData) == 0x14 ? 1 : -1];
#endif

// Type location src: inferred.
// CLASS NiDX9DepthStencilBufferData. Name src: Gamebryo 2.3.0.1
class NiDX9DepthStencilBufferData : public NiDX92DBufferData
{
public:
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x006D26E0 PC1.0 0x006D26D0 XB1.0 ?.
    virtual ~NiDX9DepthStencilBufferData() {}
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076D480 XB1.2.1 ? PC1.2 0x008A6170 PC1.1 0x006D20C0 PC1.0 0x006D20B0 XB1.0 ?.
    bool SetDepthTarget(rhi::Device* pkD3DDevice9);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076D4F0 XB1.2.1 ? PC1.2 0x008A61E0 PC1.1 0x006D2130 PC1.0 0x006D2120 XB1.0 ?.
    bool HasValidDepthBuffer() const;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076D510 XB1.2.1 ? PC1.2 0x008A6200 PC1.1 0x006D2150 PC1.0 0x006D2140 XB1.0 ?.
    bool HasValidStencilBuffer() const;

public:
    // Donor API declarations (NiDX9DepthStencilBufferData; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076D4C0 XB1.2.1 ? PC1.2 0x008A61B0 PC1.1 0x006D2100 PC1.0 0x006D20F0 XB1.0 ?.
    static bool SetNULLDepthStencilTarget(rhi::Device* pkD3DDevice9);
};

// Type location src: inferred.
// CLASS NiDX9ImplicitDepthStencilBufferData. Name src: EXE
class NiDX9ImplicitDepthStencilBufferData
    : public NiDX9DepthStencilBufferData
{
public:
    // Creates the wrapper around the device's current depth-stencil surface.
    static NiDX9ImplicitDepthStencilBufferData* Create(
        rhi::Device* pkD3DDevice9, NiDepthStencilBuffer*& pkBuffer);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076DCA0 XB1.2.1 ? PC1.2 0x008A69F0 PC1.1 0x006D2920 PC1.0 0x006D29D0 XB1.0 ?.
    NiDeclareRTTI;
    virtual bool Recreate(rhi::Device* pkD3DDevice9);
};

// Type location src: inferred.
// CLASS NiDX9AdditionalDepthStencilBufferData. Name src: EXE
class NiDX9AdditionalDepthStencilBufferData
    : public NiDX9DepthStencilBufferData
{
public:
    NiDX9AdditionalDepthStencilBufferData();
    virtual ~NiDX9AdditionalDepthStencilBufferData();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076DDF0 XB1.2.1 ? PC1.2 0x008A6AE0 PC1.1 0x006D2A30 PC1.0 0x006D2AE0 XB1.0 ?.
    NiDeclareRTTI;
    virtual bool Recreate(rhi::Device* pkD3DDevice9);

    // Shuts down every live additional depth buffer ahead of a device reset.
    static void ShutdownAll();
    // Recreates every additional depth buffer after a device reset.
    static void RecreateAll(rhi::Device* pkD3DDevice9);

    D3DFORMAT m_eCreateFormat;      // 14. Name src: Gamebryo 2.3.0.1
    BOOL m_bDiscard;                // 18. Name src: inferred

    // Default discard flag copied into each new buffer by Create.
    // GLOBAL PC1.2.1 0x00B294EC XB1.2.1 ? PC1.2 0x00B29AD4 PC1.1 0x00AE43AC PC1.0 0x00ACED9C XB1.0 ?. Name src: inferred
    static BOOL ms_bDiscard;

public:
    // Donor API declarations (NiDX9AdditionalDepthStencilBufferData; Gamebryo 2.3.0.1 / 1.2.2.6).
    static NiDX9AdditionalDepthStencilBufferData* Create(rhi::Device* pkD3DDevice9, NiDepthStencilBuffer*& pkBuffer, const NiPixelFormat* pkFormat);
    // GLOBAL PC1.2.1 0x00B42680 XB1.2.1 ? PC1.2 0x00BA3A00 PC1.1 0x00B00C80 PC1.0 0x00AE7000 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static NiCriticalSection ms_kAddDSListCriticalSection;
    // GLOBAL PC1.2.1 0x00B294F0 XB1.2.1 ? PC1.2 0x00B29AD8 PC1.1 0x00AE43B0 PC1.0 0x00ACEDA0 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static NiTPointerList<NiDX9AdditionalDepthStencilBufferData*> ms_kAddDepthStencil;
};

// Type location src: inferred.
// CLASS NiDX9TextureBufferData. Name src: EXE
class NiDX9TextureBufferData : public NiDX92DBufferData
{
public:
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076D9B0 XB1.2.1 ? PC1.2 0x008A66A0 PC1.1 0x006D25B0 PC1.0 0x006D25A0 XB1.0 ?.
    static NiDX9TextureBufferData* CreateCubeFace(
        rhi::CubeTexture* pkD3DCubeTexture, D3DCUBEMAP_FACES eFace,
        NiDX9TextureBufferData* pkExistingFace, rhi::Device* pkD3DDevice9,
        Ni2DBuffer*& pkBuffer);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076D8C0 XB1.2.1 ? PC1.2 0x008A65B0 PC1.1 0x006D24C0 PC1.0 0x006D24B0 XB1.0 ?.
    static NiDX9TextureBufferData* Create(rhi::Texture* pkD3DTexture,
        Ni2DBuffer*& pkBuffer);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDX9TextureBufferData() : m_uiTexture(0) {}
    // FUNCTION PC1.2.1 0x0076D820 XB1.2.1 ? PC1.2 0x008A6510 PC1.1 0x006D2430 PC1.0 0x006D2420 XB1.0 ?.
    __declspec(nothrow) virtual ~NiDX9TextureBufferData();

    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076D890 XB1.2.1 ? PC1.2 0x008A6580 PC1.1 0x006D2490 PC1.0 0x006D2480 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076DAB0 XB1.2.1 ? PC1.2 0x008A67A0 PC1.1 0x006D26A0 PC1.0 0x006D2690 XB1.0 ?.
    virtual void ReleaseReferences();

#ifdef VIBLIVION
    union { uintptr_t m_uiTexture; D3DBaseTexturePtr m_pkRenderTexture; };  // Name src: inferred
#else
    union { UInt32 m_uiTexture; D3DBaseTexturePtr m_pkRenderTexture; };  // Name src: inferred
#endif

public:
    // Donor API declarations (NiDX9TextureBufferData; Gamebryo 2.3.0.1 / 1.2.2.6).
    void ReleaseTRTReferences();
};

// Type location src: inferred.
// CLASS NiDX9OnscreenBufferData. Name src: Gamebryo 2.3.0.1
class NiDX9OnscreenBufferData : public NiDX92DBufferData
{
public:
    NiDeclareRTTI;
    D3DPRESENT_PARAMETERS m_kD3DPresentParams;  // Name src: Gamebryo 2.3.0.1
};

// Type location src: inferred.
// CLASS NiDX9ImplicitBufferData. Name src: EXE
class NiDX9ImplicitBufferData : public NiDX9OnscreenBufferData
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDX9ImplicitBufferData();
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076DBD0 XB1.2.1 ? PC1.2 0x008A68C0 PC1.1 0x006D2810 PC1.0 0x006D2800 XB1.0 ?.
    __declspec(nothrow) virtual ~NiDX9ImplicitBufferData();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076DC40 XB1.2.1 ? PC1.2 0x008A6930 PC1.1 0x006D2870 PC1.0 0x006D2860 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076D6D0 XB1.2.1 ? PC1.2 0x008A63C0 PC1.1 0x006D22F0 PC1.0 0x006D22E0 XB1.0 ?.
    virtual bool DisplayFrame();
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076D6F0 XB1.2.1 0x825D85D8 PC1.2 0x008A63E0 PC1.1 0x006D2310 PC1.0 0x006D2300 XB1.0 ?.
    virtual bool Recreate(rhi::Device* pkD3DDevice9);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076DC50 XB1.2.1 ? PC1.2 0x008A6940 PC1.1 0x006D2880 PC1.0 0x006D2870 XB1.0 ?.
    virtual void ReleaseReferences();

    rhi::Device* m_pkD3DDevice9;  // Name src: Gamebryo 2.3.0.1

public:
    // Donor API declarations (NiDX9ImplicitBufferData; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076DF70 XB1.2.1 ? PC1.2 0x008A6C60 PC1.1 0x006D2BA0 PC1.0 0x006D2C50 XB1.0 ?.
    static NiDX9ImplicitBufferData* Create(rhi::Device* pkD3DDevice9, const D3DPRESENT_PARAMETERS& kD3DPresentParams, Ni2DBuffer*& pkBuffer);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReleaseIRTReferences()
    {
        if (m_pkD3DDevice9)
        {
            m_pkD3DDevice9->Release();
            m_pkD3DDevice9 = NULL;
        }
    }
public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool CanDisplayFrame();
};

#ifndef VIBLIVION
typedef char NiDX9DepthStencilBufferDataSizeCheck[
    sizeof(NiDX9DepthStencilBufferData) == 0x14 ? 1 : -1];
#endif
#ifndef VIBLIVION
typedef char NiDX9ImplicitDepthStencilBufferDataSizeCheck[
    sizeof(NiDX9ImplicitDepthStencilBufferData) == 0x14 ? 1 : -1];
#endif
#ifndef VIBLIVION
typedef char NiDX9AdditionalDepthStencilBufferDataSizeCheck[
    sizeof(NiDX9AdditionalDepthStencilBufferData) == 0x1C ? 1 : -1];
#endif
#ifndef VIBLIVION
typedef char NiDX9TextureBufferDataSizeCheck[
    sizeof(NiDX9TextureBufferData) == 0x18 ? 1 : -1];
#endif
#ifndef VIBLIVION
typedef char NiDX9OnscreenBufferDataSizeCheck[
    sizeof(NiDX9OnscreenBufferData) == 0x4C ? 1 : -1];
#endif
#ifndef VIBLIVION
typedef char NiDX9ImplicitBufferDataSizeCheck[
    sizeof(NiDX9ImplicitBufferData) == 0x50 ? 1 : -1];
#endif

// Swap-chain buffers. Only the RTTI is recovered so far.
// Type location src: inferred.
// CLASS NiDX9SwapChainBufferData. Name src: EXE
class NiDX9SwapChainBufferData : public NiDX9OnscreenBufferData
{
public:
    NiDeclareRTTI;
};

// Type location src: inferred.
// CLASS NiDX9SwapChainDepthStencilBufferData. Name src: EXE
class NiDX9SwapChainDepthStencilBufferData : public NiDX9DepthStencilBufferData
{
public:
    NiDeclareRTTI;
};

#endif
