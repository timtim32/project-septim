// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/NiDX9TextureData.h).
#ifndef GAMEBRYO_NIDX9TEXTUREDATA_H
#define GAMEBRYO_NIDX9TEXTUREDATA_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"

class NiDX9Renderer;

extern UInt32 g_renderedTextureMemory;
extern UInt32 g_renderedTexturePageWaste;
extern UInt32 g_renderedCubeMapMemory;
extern UInt32 g_renderedCubeMapPageWaste;

// CLASS NiDX9TextureData. Name src: EXE
class NiDX9RenderedTextureData;
class NiDX9SourceTextureData;
class NiDX9DynamicTextureData;

// Type location src: Gamebryo 2.3.0.1.
class NiDX9TextureData : public NiTexture::RendererData
{
    friend NiSourceTexture* __cdecl CopyRenderedTexture(NiTexture* apTexture, NiDX9Renderer* apRenderer, bool abAlpha);
    friend class NiDX9RenderedCubeMapData;
    friend class NiDX9TextureManager;
public:
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x00773960 XB1.2.1 ? PC1.2 0x008B4B80 PC1.1 0x006D8720 PC1.0 0x006D8770 XB1.0 ?.
    static const NiPixelFormat* FindClosestPixelFormat(
        const NiTexture::FormatPrefs& kPrefs,
        NiPixelFormat* const* ppkDestFmts);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00773BA0 XB1.2.1 0x825CF878 PC1.2 0x008B4DC0 PC1.1 0x006D8990 PC1.0 0x006D89E0 XB1.0 ?.
    const NiPixelFormat* FindMatchingPixelFormat(
        const NiPixelFormat& kSrcFmt, const NiTexture::FormatPrefs& kPrefs,
        NiPixelFormat** ppkDestFmts);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00774250 XB1.2.1 0x825D04D0 PC1.2 0x008B5470 PC1.1 0x006D9040 PC1.0 0x006D9090 XB1.0 ?.
    static void ClearTextureData(NiDX9Renderer* pkRenderer);
    // Args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007738E0 XB1.2.1 0x825D5838 PC1.2 0x008B4B00 PC1.1 0x006D86A0 PC1.0 0x006D86F0 XB1.0 ?.
    NiDX9TextureData(NiTexture* pkTexture, NiDX9Renderer* pkRenderer);
    // FUNCTION PC1.2.1 0x00773920 XB1.2.1 ? PC1.2 0x008B4B40 PC1.1 0x006D86E0 PC1.0 0x006D8730 XB1.0 ?.
    virtual ~NiDX9TextureData() throw();
private:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x004CA790 XB1.2.1 0x824E7B70 PC1.2 0x00899AF0 PC1.1 F0x004E51D0 PC1.0 F0x004E5490 XB1.0 ?.
    virtual UInt32 GetWidth() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00760C30 XB1.2.1 0x824E9C40 PC1.2 0x00899B00 PC1.1 0x006C56B0 PC1.0 0x006C5590 XB1.0 ?.
    virtual UInt32 GetHeight() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00760C40 XB1.2.1 0x82836428 PC1.2 0x00899B10 PC1.1 F0x00803F10 PC1.0 0x00803DD0 XB1.0 ?.
    virtual const NiPixelFormat* GetPixelFormat() const;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00625D30 XB1.2.1 0x824C6550 PC1.2 0x00625AB0 PC1.1 0x00614840 PC1.0 0x006149E0 XB1.0 ?.
    virtual UInt32 GetLevels();
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x006B67E0 XB1.2.1 0x824E78F8 PC1.2 F0x006B61C0 PC1.1 F0x0069D640 PC1.0 F0x0069D5C0 XB1.0 ?.
    virtual D3DBaseTexturePtr GetD3DTexture();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiDX9RenderedTextureData* GetAsRenderedTexture() { return 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiDX9SourceTextureData* GetAsSourceTexture() { return 0; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiDX9DynamicTextureData* GetAsDynamicTexture() { return 0; }
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00774280 XB1.2.1 0x8251AA58 PC1.2 0x008B54A0 PC1.1 0x006D9080 PC1.0 0x006D90D0 XB1.0 ?.
    virtual bool InitializeFromD3DTexture(D3DBaseTexturePtr pkD3DTexture);

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexture* GetTextureOwner() const { return m_pkTexture; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDX9Renderer* GetRenderer() const { return m_pkRenderer; }

    NiDX9Renderer* m_pkRenderer;     // 08. Name src: Gamebryo 1.2.2.6
    NiPixelFormat m_kPixelFormat;    // 0C. Name src: Gamebryo 1.2.2.6
#ifdef VIBLIVION  // the integer view must be pointer-sized
    union { uintptr_t m_uiTexture; D3DBaseTexturePtr m_pkD3DTexture; }; // 50. Name src: inferred
#else
    union { UInt32 m_uiTexture; D3DBaseTexturePtr m_pkD3DTexture; }; // 50. Name src: inferred
#endif
    UInt32 m_uiWidth;            // 54. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiHeight;               // 58. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLevels;               // 5C. Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsPowerOf2(unsigned int uiI);

    // Donor API declarations (NiDX9TextureData; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Type location src: Gamebryo 2.3.0.1.
    enum TextureTypeFlags { TEXTURETYPE_SOURCE = 1 << 0, TEXTURETYPE_RENDERED = 1 << 1, TEXTURETYPE_DYNAMIC = 1 << 2 };
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiDX9TextureData::IsPowerOf2(unsigned int uiI)
{
    if (!uiI)
        return false;

    return (uiI & (uiI - 1)) == 0;
}

// Type location src: inferred.
// CLASS NiDX9DynamicTextureData. Name src: EXE
class NiDX9DynamicTextureData : public NiDX9TextureData
{
public:
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00779630 XB1.2.1 0x825D60A8 PC1.2 0x008BA160 PC1.1 0x006DE2A0 PC1.0 0x006DE2E0 XB1.0 ?.
    static NiDX9DynamicTextureData* Create(NiDynamicTexture* pkTexture);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDX9DynamicTextureData(NiDynamicTexture* texture,
        NiDX9Renderer* renderer) throw();
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007794B0 XB1.2.1 ? PC1.2 0x008B9FE0 PC1.1 0x006DE130 PC1.0 0x006DE170 XB1.0 ?.
    const NiPixelFormat* CreateSurf(const NiDynamicTexture* pkTexture,
        bool bDynTexturesCap);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline virtual ~NiDX9DynamicTextureData();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00779480 XB1.2.1 ? PC1.2 0x00625AC0 PC1.1 0x00614850 PC1.0 0x006149F0 XB1.0 ?.
    virtual D3DBaseTexturePtr GetSysMemTexture();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00779490 XB1.2.1 ? PC1.2 0x008B9FC0 PC1.1 F0x006DE110 PC1.0 F0x006DE150 XB1.0 ?.
    virtual UInt8 IsLocked();
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007794A0 XB1.2.1 ? PC1.2 0x008B9FD0 PC1.1 F0x006DE120 PC1.0 F0x006DE160 XB1.0 ?.
    virtual void SetLocked(UInt8 value);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x007616D0 XB1.2.1 ? PC1.2 F0x008FB380 PC1.1 F0x00499B30 PC1.0 F0x004CD130 XB1.0 ?.
    virtual NiDX9DynamicTextureData* GetAsDynamicTexture() { return this; }

#ifdef VIBLIVION
    union { uintptr_t m_uiSysMemTexture; D3DTexturePtr m_pkD3DLockableSysMemTexture; }; // 60. Name src: inferred
#else
    union { UInt32 m_uiSysMemTexture; D3DTexturePtr m_pkD3DLockableSysMemTexture; }; // 60. Name src: inferred
#endif
    UInt8 m_bLocked;          // 64. Name src: inferred
};

// Type location src: inferred.
// CLASS NiDX9RenderedTextureData. Name src: EXE
class NiDX9RenderedTextureData : public NiDX9TextureData
{
public:
    // Name src: EXE. Args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00761920 XB1.2.1 0x825D8738 PC1.2 0x0089A7E0 PC1.1 0x006C63E0 PC1.0 0x006C62C0 XB1.0 ?.
    static NiDX9RenderedTextureData* Create(NiRenderedTexture* pkTexture,
        NiDX9Renderer* pkRenderer);
    // Args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007616A0 XB1.2.1 ? PC1.2 0x0089A570 PC1.1 0x006C6150 PC1.0 0x006C6030 XB1.0 ?.
    __declspec(nothrow) NiDX9RenderedTextureData(NiRenderedTexture* texture,
        NiDX9Renderer* renderer);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00761730 XB1.2.1 ? PC1.2 0x0089A5F0 PC1.1 0x006C61D0 PC1.0 0x006C60B0 XB1.0 ?.
    const NiPixelFormat* CreateSurf(NiRenderedTexture* texture);
    // FUNCTION PC1.2.1 0x007616E0 XB1.2.1 ? PC1.2 0x0089A5A0 PC1.1 0x006C6180 PC1.0 0x006C6060 XB1.0 ?.
    __declspec(nothrow) virtual ~NiDX9RenderedTextureData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007616D0 XB1.2.1 ? PC1.2 F0x008FB380 PC1.1 F0x00499B30 PC1.0 F0x004CD130 XB1.0 ?.
    virtual NiDX9RenderedTextureData* GetAsRenderedTexture() { return this; }

    UInt32 m_uiMemorySize; // 60. Name src: inferred
};

// Type location src: inferred.
// CLASS NiDX9RenderedCubeMapData. Name src: EXE
class NiDX9RenderedCubeMapData : public NiDX9RenderedTextureData
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) NiDX9RenderedCubeMapData(NiRenderedCubeMap* texture,
        NiDX9Renderer* renderer)
        : NiDX9RenderedTextureData(texture, renderer)
    {
        m_uiMemorySize = 0;
    }
    // Name src: EXE. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00779210 XB1.2.1 ? PC1.2 0x008B9D50 PC1.1 0x006DDE90 PC1.0 0x006DDED0 XB1.0 ?.
    const NiPixelFormat* CreateSurf(NiRenderedCubeMap* texture);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x007792E0 XB1.2.1 ? PC1.2 0x008B9E20 PC1.1 0x006DDF70 PC1.0 0x006DDFB0 XB1.0 ?.
    static NiDX9RenderedCubeMapData* Create(NiRenderedCubeMap* pkTexture,
        NiDX9Renderer* pkRenderer);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) virtual ~NiDX9RenderedCubeMapData();
};

#endif
