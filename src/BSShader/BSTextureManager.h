// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/BSTextureManager.h).
#ifndef BSSHADER_BSTEXTUREMANAGER_H
#define BSSHADER_BSTEXTUREMANAGER_H

#include "BSShader/BSRenderedTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include <new>
#include "Types.h"

class NiTexture;
class NiRenderer;
class NiCamera;

// Render target pool handing out shader textures by id.
// Type location src: FNV PDB.
// CLASS BSTextureManager. Name src: EXE
class BSTextureManager
{
public:
    // Enum src: OR PDB.
    // Type location src: FNV PDB.
    enum eTextureType
    {
        TEX_UNKNOWN = -1,
        TEX_HDR_FIRST = 0,
        TEX_HDR_DOWNSAMPLE = 0,
        TEX_HDR_DOWNSAMPLE_ANISOINTERMEDIATE = 1,
        TEX_HDR_BLURSWAP = 2,
        TEX_HDR_LAST = 2,
        TEX_IMAGESPACE_FIRST = 3,
        TEX_IMAGESPACE_SWAP = 3,
        TEX_IMAGESPACE_LAST = 3,
        TEX_MAIN_FIRST = 4,
        TEX_MAIN_IMAGESPACE = 4,
        TEX_MAIN_MENUBG = 5,
        TEX_MAIN_LAST = 5,
        TEX_TESWATER_FIRST = 6,
        TEX_TESWATER_FFT = 6,
        TEX_TESWATER_GREY = 7,
        TEX_TESWATER_RAIN = 8,
        TEX_TESWATER_SCRAMBLEMAP = 9,
        TEX_TESWATER_IFFT_BUTTERFLYMAP = 10,
        TEX_TESWATER_HIGH_W = 11,
        TEX_TESWATER_HIGH_AMPLITUDE = 12,
        TEX_TESWATER_DEPTH = 13,
        TEX_TESWATER_LAST = 13,
        TEX_TREES_FIRST = 14,
        TEX_TREES_CANOPYSHADOWMASK = 14,
        TEX_TREES_LAST = 14,
        TEX_BLUR_FIRST = 15,
        TEX_BLUR_BUFFER = 15,
        TEX_BLUR_LAST = 15,
        TEX_BLUR20_FIRST = 16,
        TEX_BLUR20_BUFFER = 16,
        TEX_BLUR20_CONTRASTSHRINK = 17,
        TEX_BLUR20_CONTRASTBLUR = 18,
        TEX_BLUR20_LAST = 18,
        TEX_GETHIT_FIRST = 19,
        TEX_GETHIT_BUFFER = 19,
        TEX_GETHIT_LAST = 19,
        TEX_REFRACTION_FIRST = 20,
        TEX_REFRACTION_NORMALS = 20,
        TEX_REFRACTION_LAST = 20,
        TEX_CUBEMAP_FIRST = 21,
        TEX_CUBEMAP_CAMERA = 21,
        TEX_CUBEMAP_LAST = 21,
        TEX_SHADOWS_FIRST = 22,
        TEX_SHADOWS_SHADOWMAP = 22,
        TEX_SHADOWS_SHADOWMAPFRUSTUM = 23,
        TEX_SHADOWS_LAST = 23,
        TEX_ENVMAP_FIRST = 24,
        TEX_ENVMAP_WINDOWS = 24,
        TEX_ENVMAP_LAST = 24,
    };
    // Enum src: OR PDB.
    // Type location src: FNV PDB.
    enum eRenderedTextureFlags
    {
        BT_FLAG_CLEAR = 0,
        BT_FLAG_NODEPTH = 1,
        BT_FLAG_NOTRENDERABLE = 2,
        BT_FLAG_CUBEMAP = 3,
        BT_FLAG_PRECREATE = 4,
        BT_FLAG_MULTISAMPLE = 5,
        BT_FLAG_NOTDISCARDABLEDEPTH = 6,
        BT_FLAG_UNIQUEDEPTHBUFFER = 7,
    };
    // Cache entry holding a resource and its usage flags.
    // Type location src: inferred.
    // CLASS BSTextureManager::RenderedTextureData. Name src: EXE
    struct RenderedTextureData
    {
        NiPointer<BSRenderedTexture> spRenderedTexture; // 00. Name src: FNV PDB
        UInt32 iD3DFormat;                   // 04. Name src: FNV PDB
        UInt32 iEDRAMFormat;                   // 08. Name src: FNV PDB
        UInt32 uFlags;                   // 0C. Name src: FNV PDB
        UInt8 bUsedThisFrame;                    // 10. Name src: FNV PDB
    };
    NiTPointerList<RenderedTextureData*> unusedRTPool;         // 00. Name src: FNV PDB
    NiTPointerList<RenderedTextureData*> usedRTPool;         // 10. Name src: FNV PDB
    NiTPointerList<NiPointer<BSRenderedTexture> > unusedFrustumShadowRTPool;  // 20 (free targets). Name src: FNV PDB
    NiTPointerList<NiPointer<BSRenderedTexture> > usedFrustumShadowRTPool;  // 30 (targets in use). Name src: FNV PDB
    NiPointer<Ni2DBuffer> spSharedDepthBuffer;   // 40. Name src: FNV PDB
    NiPointer<NiRefObject> spShadowDepthBuffer;   // 44. Name src: FNV PDB
    // FUNCTION PC1.2.1 0x007C1FF0 XB1.2.1 ? PC1.2 0x007D09F0 PC1.1 0x0086CF30 PC1.0 0x0086CD20 XB1.0 ?.
    BSTextureManager();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007C1740 XB1.2.1 ? PC1.2 F0x004A0300 PC1.1 F0x008671C0 PC1.0 F0x00867040 XB1.0 ?.
    ~BSTextureManager();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C0D10 XB1.2.1 0x826DF568 PC1.2 0x007CF8C0 PC1.1 0x0086BCA0 PC1.0 0x0086BAD0 XB1.0 ?.
    void LookupTextureParameters(NiRenderer* apOwner, UInt32 auiId, UInt32* apuiWidth, UInt32* apuiHeight, UInt32* apuiFormat, UInt32* apuiArg, UInt32* apuiType);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C23C0 XB1.2.1 0x826E0C68 PC1.2 0x007D0DC0 PC1.1 0x0086D360 PC1.0 0x0086D150 XB1.0 ?.
    BSRenderedTexture* BorrowRenderedTexture(NiRenderer* apRenderer, eTextureType aeType);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C2420 XB1.2.1 ? PC1.2 0x007D0E20 PC1.1 0x0086D3C0 PC1.0 0x0086D1B0 XB1.0 ?.
    BSRenderedTexture* BorrowRenderedTexture(NiRenderer* apRenderer, UInt32 auiSize, UInt32 auiB, UInt32 auiC, UInt32 auiD);
    // Name & args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C1A30 XB1.2.1 0x826E08F8 PC1.2 0x007D0430 PC1.1 0x0086C9B0 PC1.0 0x0086C7A0 XB1.0 ?.
    void ReturnFrustumShadowTexture(BSRenderedTexture* apTexToReturn);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C2710 XB1.2.1 ? PC1.2 0x007D1110 PC1.1 0x0086D690 PC1.0 0x0086D480 XB1.0 ?.
    void SetFrustumShadowTextureCount(NiRenderer* apRenderer, UInt32 auiMaxShadows);
#ifdef VIBLIVION
    // Frees the spare pooled targets of one size (optionally filtered by D3D format when auiFormat != 0).
    void FreeUnusedSized(UInt32 auiWidth, UInt32 auiHeight, UInt32 auiFormat = 0);
#endif
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C1F50 XB1.2.1 0x826E0228 PC1.2 0x007D0950 PC1.1 0x0086CEB0 PC1.0 0x0086CCA0 XB1.0 ?.
    void Update(NiCamera* apCamera, bool abKeep);
    // Moves the entry holding a resource from the used list back to the free list.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C1EE0 XB1.2.1 0x826E0170 PC1.2 0x007D08E0 PC1.1 0x0086CE40 PC1.0 0x0086CC30 XB1.0 ?.
    void ReturnRenderedTexture(BSRenderedTexture* apTexToReturn);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C13F0 XB1.2.1 ? PC1.2 0x007D0040 PC1.1 0x0086C400 PC1.0 0x0086C230 XB1.0 ?.
    void ClearShadowDepthBuffer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007C15C0 XB1.2.1 ? PC1.2 0x007D0210 PC1.1 0x0086C5C0 PC1.0 0x0086C3F0 XB1.0 ?.
    BSRenderedTexture* CreateRenderedTexture(NiRenderer* apRenderer, UInt32 auiSize, UInt32 auiB, UInt32 auiFlags, UInt32 auiC);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C1360 XB1.2.1 ? PC1.2 0x007CFFB0 PC1.1 0x0086C380 PC1.0 0x0086C1B0 XB1.0 ?.
    void* GetShadowDepthBuffer();
    // Takes a free resource and moves it to the used list.
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C1960 XB1.2.1 0x826E07E8 PC1.2 0x007D0360 PC1.1 0x0086C8F0 PC1.0 0x0086C6E0 XB1.0 ?.
    BSRenderedTexture* BorrowFrustumShadowTexture();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007C1B50 XB1.2.1 0x826E09E8 PC1.2 0x007D0550 PC1.1 0x0086CAD0 PC1.0 0x0086C8C0 XB1.0 ?.
    BSRenderedTexture* BorrowRenderedTexture(NiRenderer* apOwner, UInt32 auiWidth, UInt32 auiHeight, UInt32 auiType, UInt32 auiFormat, UInt32 auiArg);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C2450 XB1.2.1 0x826E0CF0 PC1.2 0x007D0E50 PC1.1 0x0086D3F0 PC1.0 0x0086D1E0 XB1.0 ?.
    void PrecreateTextures(NiRenderer* apRenderer);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007C1430 XB1.2.1 0x826DFF48 PC1.2 0x007D0080 PC1.1 0x0086C430 PC1.0 0x0086C260 XB1.0 ?.
    BSRenderedTexture* CreateRenderedTexture(NiRenderer* apRenderer, UInt32 auiWidth, UInt32 auiHeight, UInt32 auiA, UInt32 auiB, UInt32 auiFlags);
};

extern UInt32 g_uiRenderedTextureD3DFormat;

extern UInt8 g_ucRenderedTextureDefaultFormat;

#endif
