// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTexture.h).
#ifndef GAMEBRYO_NITEXTURE_H
#define GAMEBRYO_NITEXTURE_H

#include "Gamebryo2.0/CORELIBS/NiMain/Ni2DBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiCriticalSection;

class NiPixelData;
class NiPixelFormat;
class NiColorA;

// Type location src: OR PDB.
// CLASS NiTexture. Name src: EXE
class NiTexture : public NiObjectNET
{
    friend class BSShaderPPLightingProperty;
    friend class Main;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiTexture* GetListHead() { return ms_pkHead; }
    // Type location src: FNV PDB.
    // CLASS FormatPrefs. Name src: Gamebryo 1.2.2.6
    class FormatPrefs
    {
    public:
        // Type location src: OR PDB.
        enum PixelLayout
        {
            PALETTIZED_8, HIGH_COLOR_16, TRUE_COLOR_32, COMPRESSED,
            BUMPMAP, PALETTIZED_4, PIX_DEFAULT, SINGLE_COLOR_8,
            SINGLE_COLOR_16, SINGLE_COLOR_32, DOUBLE_COLOR_32,
            DOUBLE_COLOR_64, FLOAT_COLOR_32, FLOAT_COLOR_64,
            FLOAT_COLOR_128
        };
        // Type location src: OR PDB.
        enum AlphaFormat { NONE, BINARY, SMOOTH, ALPHA_DEFAULT };
        // Type location src: OR PDB.
        enum MipFlag { NO = false, YES = true, MIP_DEFAULT };

        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        FormatPrefs() : m_ePixelLayout(PIX_DEFAULT),
            m_eAlphaFmt(ALPHA_DEFAULT), m_eMipMapped(MIP_DEFAULT) {}

        PixelLayout m_ePixelLayout;  // Name src: Gamebryo 1.2.2.6
        AlphaFormat m_eAlphaFmt;  // Name src: Gamebryo 1.2.2.6
        MipFlag m_eMipMapped;  // Name src: Gamebryo 1.2.2.6
    };

    // Type location src: OR PDB.
    // CLASS RendererData. Name src: Gamebryo 1.2.2.6
    class RendererData
    {
    public:
        // Type location src: OR PDB.
        enum CreationFailure
        {
            NONE = 0x00000000,
            GENERIC = 0x80000000,
            NO2DMATCH = 0x80000001,
            NOCUBEMAPMATCH = 0x80000002,
            NOCONVERTER = 0x80000003,
            FAILEDCONVERT = 0x80000004,
            FILENOTFOUND = 0x80000005,
            BADDIMENSIONS = 0x80000006,
            CUBEMAPFAILEDCONVERT = 0x80000007,
            CUBEMAPFILENOTFOUND = 0x80000008,
            CUBEMAPBADDIMENSIONS = 0x80000009,
            CREATEFAIL_COUNT = 0x0000000A
        };

        typedef NiPixelData* (*TEXTUREFAILUREFUNC)(NiTexture* texture, CreationFailure failure);

        // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x007013A0 XB1.2.1 ? PC1.2 0x008CCBF0 PC1.1 0x006F2C50 PC1.0 0x006F2E30 XB1.0 ?.
        static void SetTextureReplacementFormat(const NiPixelFormat& kFormat);
#ifdef VIBLIVION
    public:   // the cube map loader calls it from outside the class hierarchy clang sees
#else
    protected:
#endif
        // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
        // FUNCTION PC1.2.1 0x00701400 XB1.2.1 ? PC1.2 0x008CCC50 PC1.1 0x006F2CB0 PC1.0 0x006F2E90 XB1.0 ?.
        static NiPixelData* GetReplacementData(NiTexture* pkTexture, CreationFailure eFailure, bool bReport);
    public:
        // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
        // FUNCTION PC1.2.1 0x00701020 XB1.2.1 0x825F01F8 PC1.2 0x008CC870 PC1.1 0x006F2880 PC1.0 0x006F2A60 XB1.0 ?.
        static NiPixelData* DefaultTextureFailureCallback(NiTexture* pkTexture, CreationFailure eFailure);
    protected:
        // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NiNew -> new; NIASSERT -> assert).
        // FUNCTION PC1.2.1 0x00700C70 XB1.2.1 0x825EFEE8 PC1.2 0x008CC4D0 PC1.1 0x006F2570 PC1.0 0x006F2750 XB1.0 ?.
        static NiPixelData* MakeDataFromColors(const NiColorA& kTopLeftColor,
            const NiColorA& kBottomLeftColor, const NiPixelFormat& kDesc, unsigned int uiNumFaces);
    public:
        // Name src: Gamebryo 2.3.0.1.
        // FUNCTION PC1.2.1 0x00700FD0 XB1.2.1 0x825EFDC0 PC1.2 0x008CC820 PC1.1 0x006F2830 PC1.0 0x006F2A10 XB1.0 ?.
        static void ShutdownReplacementData();
        // Name src: OR PDB. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x00700C50 XB1.2.1 ? PC1.2 0x008CC4B0 PC1.1 0x006F2550 PC1.0 0x006F2730 XB1.0 ?.
        static void _SDMInit();

    protected:
        static TEXTUREFAILUREFUNC ms_pfnTextureFailureCallback;
        static NiPointer<NiPixelData> ms_aspReplacementData[10];
        static NiPixelFormat ms_kReplacementFormat;

    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        inline RendererData(NiTexture* texture) throw() : m_pkTexture(texture) {}
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual inline ~RendererData() throw() {}
        virtual UInt32 GetWidth() const = 0;
        virtual UInt32 GetHeight() const = 0;
        virtual const NiPixelFormat* GetPixelFormat() const = 0;

    protected:
        NiTexture* m_pkTexture; // 04. Name src: Gamebryo 1.2.2.6
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const FormatPrefs& GetFormatPreferences() const;
protected:
    FormatPrefs m_kFormatPrefs;      // 18. Name src: Gamebryo 1.2.2.6
    RendererData* m_pkRendererData;  // 24. Name src: Gamebryo 1.2.2.6
    NiTexture* m_pkPrev;             // 28. Name src: Gamebryo 1.2.2.6
    NiTexture* m_pkNext;             // 2C. Name src: Gamebryo 1.2.2.6

    // GLOBAL PC1.2.1 0x00B3F708 XB1.2.1 ? PC1.2 0x00BA4608 PC1.1 0x00B01A08 PC1.0 0x00AE7D88 XB1.0 ?. Name src: OR PDB
    static bool ms_bMipmapByDefault;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00701C50 XB1.2.1 0x825D62E8 PC1.2 0x008BA320 PC1.1 0x006DE490 PC1.0 0x006DE4D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00701430 XB1.2.1 0x825F0790 PC1.2 0x008CCC80 PC1.1 0x006F2CE0 PC1.0 0x006F2EC0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D7DF0 XB1.2.1 ? PC1.2 F0x008CC360 PC1.1 F0x00777E50 PC1.0 F0x007780E0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00700A70 XB1.2.1 ? PC1.2 F0x00974480 PC1.1 F0x00777E60 PC1.0 F0x007780F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    virtual ~NiTexture();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRendererData(RendererData* data);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    RendererData* GetRendererData() const;
    // Name src: Gamebryo 1.2.2.6
    // FUNCTION PC1.2.1 0x0054F7D0 XB1.2.1 ? PC1.2 0x0054FA60 PC1.1 0x00542B70 PC1.0 0x00543240 XB1.0 ?.
    const NiPixelFormat* GetPixelFormat() const;

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00700FC0 XB1.2.1 ? PC1.2 F0x00974470 PC1.1 F0x00777E40 PC1.0 F0x007780D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00700A80 XB1.2.1 ? PC1.2 F0x008CC370 PC1.1 F0x00777E70 PC1.0 F0x00778100 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D7E00 XB1.2.1 ? PC1.2 F0x008CC380 PC1.1 F0x00777E80 PC1.0 F0x00778110 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);

    virtual UInt32 GetWidth() const = 0;
    virtual UInt32 GetHeight() const = 0;

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexture();

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00701B00 XB1.2.1 0x825D6158 PC1.2 0x008BA220 PC1.1 0x006DE360 PC1.0 0x006DE3A0 XB1.0 ?.
    __declspec(nothrow) void AddTextureToList();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00701B80 XB1.2.1 ? PC1.2 0x008BA2A0 PC1.1 0x006DE3F0 PC1.0 0x006DE430 XB1.0 ?.
    __declspec(nothrow) void RemoveTextureFromList();

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetMipmapByDefault();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetMipmapByDefault(bool bMipmap);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexture* GetListNext();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexture* GetListPrev();
protected:
    // GLOBAL PC1.2.1 0x00B3F700 XB1.2.1 0x82A84E00 PC1.2 0x00BA4600 PC1.1 0x00B01A00 PC1.0 0x00AE7D80 XB1.0 ?. Name src: OR PDB
    static NiTexture* ms_pkHead;
    // GLOBAL PC1.2.1 0x00B3F704 XB1.2.1 ? PC1.2 0x00BA4604 PC1.1 0x00B01A04 PC1.0 0x00AE7D84 XB1.0 ?. Name src: OR PDB
    static NiTexture* ms_pkTail;
    // GLOBAL PC1.2.1 0x00B3F780 XB1.2.1 ? PC1.2 0x00BA4680 PC1.1 0x00B01B00 PC1.0 0x00AE7E80 XB1.0 ?. Name src: OR PDB
    static NiCriticalSection ms_kTextureListCriticalSection;
public:
    // GLOBAL PC1.2.1 0x00B3F709 XB1.2.1 ? PC1.2 0x00BA4609 PC1.1 0x00B01A09 PC1.0 0x00AE7D89 XB1.0 ?. Name src: OR PDB
    static bool bLoadDirectToRenderer;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiTexture* GetListTail();
};

// Type location src: inferred.
// CLASS NiDynamicTexture. Name src: Gamebryo 2.3.0.1
class NiDynamicTexture : public NiTexture
{
public:
    typedef NiTexture::FormatPrefs FormatPrefs;

    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetWidth() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetHeight() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetTiled() const;

protected:
    UInt32 m_uiWidth;   // 30. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiHeight;  // 34. Name src: Gamebryo 2.3.0.1
public:
    UInt8 m_bTiled;     // 38. Name src: Gamebryo 2.3.0.1

protected:
};

class NiRenderer;

// Type location src: inferred.
// CLASS NiRenderedTexture. Name src: EXE
class NiRenderedTexture : public NiTexture
{
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072A8B0 XB1.2.1 0x82620F50 PC1.2 0x008F6270 PC1.1 0x0074BC80 PC1.0 0x0074BD20 XB1.0 ?.
    NiRenderedTexture();
public:
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0072A9B0 XB1.2.1 0x826210D8 PC1.2 0x008F6370 PC1.1 0x0074BD30 PC1.0 0x0074BDD0 XB1.0 ?.
    static NiRenderedTexture* Create(UInt32 uiWidth, UInt32 uiHeight, NiRenderer* pkRenderer, FormatPrefs& kPrefs);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0072A900 XB1.2.1 ? PC1.2 0x008F62C0 PC1.1 0x0074BCE0 PC1.0 0x0074BD80 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0072A990 XB1.2.1 ? PC1.2 0x008F6350 PC1.1 0x0074BCF0 PC1.0 0x0074BD90 XB1.0 ?.
    virtual UInt32 GetWidth() const;
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0072A9A0 XB1.2.1 ? PC1.2 F0x008CC390 PC1.1 0x0074BD10 PC1.0 0x0074BDB0 XB1.0 ?.
    virtual UInt32 GetHeight() const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00780DE0 XB1.2.1 ? PC1.2 F0x008F64A0 PC1.1 F0x0061B940 PC1.0 F0x0061BBC0 XB1.0 ?.
    virtual Ni2DBuffer* GetBuffer() const;

protected:
    NiPointer<Ni2DBuffer> m_spBuffer; // 30. Name src: Gamebryo 2.3.0.1
public:
    UInt8 m_ucUnrecovered34;          // 34. Name src: inferred
    UInt32 m_uiUnrecovered38;         // 38. Name src: inferred
    UInt8 m_ucUnrecovered3C;          // 3C. Name src: inferred
    // GLOBAL PC1.2.1 0x00B3FF00 XB1.2.1 ? PC1.2 0x00BA4E00 PC1.1 0x00B6340C PC1.0 0x00B4978C XB1.0 ?. Name src: FNV PDB
    static bool bStaticRenderedTexture;
};

// Type location src: inferred.
// CLASS NiRenderedCubeMap. Name src: EXE
class NiRenderedCubeMap : public NiRenderedTexture
{
    friend class BSCubeMapCamera;
    friend class BSRenderedTexture;
    friend class NiDX9RenderedCubeMapData;
    friend class NiDX9Renderer;
public:
    // Type location src: OR PDB.
    enum FaceID
    {
        FACE_POS_X, FACE_NEG_X, FACE_POS_Y, FACE_NEG_Y,
        FACE_POS_Z, FACE_NEG_Z, FACE_NUM
    };

protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A1BB0 XB1.2.1 ? PC1.2 0x008FED20 PC1.1 0x00771A30 PC1.0 0x00771CD0 XB1.0 ?.
    NiRenderedCubeMap();
public:
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A1CE0 XB1.2.1 0x829D9CF0 PC1.2 0x008FEE50 PC1.1 0x00771B30 PC1.0 0x00771DD0 XB1.0 ?.
    static NiRenderedCubeMap* Create(UInt32 uiSize, NiRenderer* apkRenderer, FormatPrefs& kPrefs);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A1C40 XB1.2.1 ? PC1.2 0x008FEDB0 PC1.1 0x00771AA0 PC1.0 0x00771D40 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00700FC0 XB1.2.1 0x825EFD30 PC1.2 0x00974470 PC1.1 0x00777E40 PC1.0 0x007780D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x009A1B90 XB1.2.1 ? PC1.2 0x008FED00 PC1.1 0x00771A10 PC1.0 0x00771CB0 XB1.0 ?.
    virtual UInt32 GetWidth() const;
    // Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x009A1BA0 XB1.2.1 ? PC1.2 F0x008CC390 PC1.1 0x00771A20 PC1.0 0x00771CC0 XB1.0 ?.
    virtual UInt32 GetHeight() const;

protected:
    FaceID m_eFace;                      // 40. Name src: Gamebryo 1.2.2.6
    NiPointer<Ni2DBuffer> m_aspFaceBuffers[FACE_NUM]; // 44. Name src: Gamebryo 2.3.0.1

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Ni2DBuffer* GetFaceBuffer(FaceID eFace);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCurrentCubeFace(FaceID eFace);
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FaceID GetCurrentCubeFace() const { return m_eFace; }
};

#if DECOMP_LTCG
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
template <> void NiTArray<NiPointer<NiTexture> >::SetSize(unsigned int size);
template <> void NiTArray<NiPointer<NiTexture> >::SetAt(unsigned int index, const NiPointer<NiTexture>& element);
#endif

#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.inl"

#endif