// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiDX9RendererSDM.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreatorHLSL.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreatorObj.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramFactory.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9RendererSDM.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX92DBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiStaticDataManager.h"

// Name src: Gamebryo 1.2.2.6. GLOBAL PC1.2.1 0x00B42890 XB1.2.1 0x82A847F8 PC1.2 0x00BA3CA4 PC1.1 0x00B00EB0 PC1.0 0x00AE7230 XB1.0 ? `NiDX9RendererSDM::NiDX9RendererSDM'::`2'::siCounter
// FUNCTION PC1.2.1 0x0077BF40 XB1.2.1 0x825D9C30 PC1.2 0x008BB710 PC1.1 0x006E0CA0 PC1.0 0x006E0CF0 XB1.0 ?.
NiDX9RendererSDM::NiDX9RendererSDM()
{
    static int siCounter = 0;
    if (siCounter++ == 0)
    {
        NiStaticDataManager::AddLibrary(NiDX9RendererSDM::Init,
            NiDX9RendererSDM::Shutdown);
    }
}

// GLOBAL PC1.2.1 0x00B428C8 XB1.2.1 ? PC1.2 0x00BA3ED4 PC1.1 0x00B00EE8 PC1.0 0x00AE7268 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiD3DShaderProgramCreatorHLSL* NiD3DShaderProgramCreatorHLSL::ms_pkCreator = 0;
// GLOBAL PC1.2.1 0x00B428CC XB1.2.1 ? PC1.2 0x00BA3ED8 PC1.1 0x00B00EEC PC1.0 0x00AE726C XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiD3DShaderProgramCreatorAsm* NiD3DShaderProgramCreatorAsm::ms_pkCreator = 0;
// GLOBAL PC1.2.1 0x00B428D0 XB1.2.1 ? PC1.2 0x00BA3EDC PC1.1 0x00B00EF0 PC1.0 0x00AE7270 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiD3DShaderProgramCreatorObj* NiD3DShaderProgramCreatorObj::ms_pkCreator = 0;

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077BC40 XB1.2.1 0x825D9670 PC1.2 0x008BB410 PC1.1 0x006E0960 PC1.0 0x006E09B0 XB1.0 ?.
void NiD3DShaderProgramCreatorHLSL::_SDMInit()
{
    ms_pkCreator = new NiD3DShaderProgramCreatorHLSL();

    NiD3DShaderProgramFactory::RegisterShaderCreator("hlsl", ms_pkCreator);
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077BC90 XB1.2.1 0x825D96D8 PC1.2 0x008BB460 PC1.1 0x006E09D0 PC1.0 0x006E0A20 XB1.0 ?.
void NiD3DShaderProgramCreatorAsm::_SDMInit()
{
    ms_pkCreator = new NiD3DShaderProgramCreatorAsm();

    NiD3DShaderProgramFactory::RegisterShaderCreator("vsh", ms_pkCreator);
    NiD3DShaderProgramFactory::RegisterShaderCreator("psh", ms_pkCreator);
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077BCE0 XB1.2.1 0x825D9760 PC1.2 0x008BB4B0 PC1.1 0x006E0A20 PC1.0 0x006E0A70 XB1.0 ?.
void NiD3DShaderProgramCreatorObj::_SDMInit()
{
    ms_pkCreator = new NiD3DShaderProgramCreatorObj();

    NiD3DShaderProgramFactory::RegisterShaderCreator("vso", ms_pkCreator);
    NiD3DShaderProgramFactory::RegisterShaderCreator("pso", ms_pkCreator);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DShaderProgramCreatorHLSL::_SDMShutdown()
{
    if (ms_pkCreator)
    {
        NiD3DShaderProgramFactory::UnregisterShaderCreator(ms_pkCreator);
        delete ms_pkCreator;
    }
    ms_pkCreator = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DShaderProgramCreatorAsm::_SDMShutdown()
{
    if (ms_pkCreator)
    {
        NiD3DShaderProgramFactory::UnregisterShaderCreator(ms_pkCreator);
        delete ms_pkCreator;
    }
    ms_pkCreator = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DShaderProgramCreatorObj::_SDMShutdown()
{
    if (ms_pkCreator)
    {
        NiD3DShaderProgramFactory::UnregisterShaderCreator(ms_pkCreator);
        delete ms_pkCreator;
    }
    ms_pkCreator = 0;
}

// GLOBAL PC1.2.1 0x00B28E00 XB1.2.1 ? PC1.2 0x00B2938C PC1.1 0x00AE439C PC1.0 0x00ACED8C XB1.0 ?. Name src: inferred
extern NiTPointerList<UInt32> g_kDX9DisplayFormats;

// Adds a D3DFORMAT to the list of supported display formats once.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077BE60 XB1.2.1 ? PC1.2 0x008BB630 PC1.1 0x006E0BC0 PC1.0 0x006E0C10 XB1.0 ?.
void AddDisplayFormat(UInt32 eFormat)
{
    if (!g_kDX9DisplayFormats.FindPos(eFormat))
        g_kDX9DisplayFormats.AddTail(eFormat);
}

// GLOBAL PC1.2.1 0x00B4288C XB1.2.1 0x82A847F4 PC1.2 0x00BA3CA0 PC1.1 0x00B00EAC PC1.0 0x00AE722C XB1.0 ?. Name src: inferred
static bool sbInitialized = false;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077BEE0 XB1.2.1 0x825D9A30 PC1.2 0x008BB6B0 PC1.1 0x006E0C40 PC1.0 0x006E0C90 XB1.0 ?.
void NiDX9RendererSDM::Init()
{
    if (sbInitialized)
        return;
    sbInitialized = true;

    AddDisplayFormat(D3DFMT_X8R8G8B8);
    AddDisplayFormat(D3DFMT_R5G6B5);
    AddDisplayFormat(D3DFMT_X1R5G5B5);

    NiD3DRenderStateGroup::InitializePools();
    NiD3DTextureStageGroup::InitializePools();
    NiD3DShader::InitializePools();

    NiD3DShaderDeclaration::_SDMInit();
    NiD3DShaderFactory::_SDMInit();
    NiD3DShaderProgramFactory::_SDMInit();

    NiD3DShaderProgramCreator::_SDMInit();
    NiD3DShaderProgramCreatorAsm::_SDMInit();
    NiD3DShaderProgramCreatorObj::_SDMInit();
    NiD3DShaderProgramCreatorHLSL::_SDMInit();

    NiD3DShader::_SDMInit();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077BD90 XB1.2.1 0x825D9BC8 PC1.2 0x008BB560 PC1.1 0x006E0B00 PC1.0 0x006E0B50 XB1.0 ?.
void NiDX9RendererSDM::Shutdown()
{
    if (!sbInitialized)
        return;
    sbInitialized = false;

#ifdef VIBLIVION
    // The list's nodes come from NiMain's pointer pool, which NiMainSDM frees after this; emptied only at process exit
    // (its static destructor), the list would walk freed nodes and the game crashed on every quit.
    NiDX9AdditionalDepthStencilBufferData::ms_kAddDSListCriticalSection.Lock();
    NiDX9AdditionalDepthStencilBufferData::ms_kAddDepthStencil.RemoveAll();
    NiDX9AdditionalDepthStencilBufferData::ms_kAddDSListCriticalSection.Unlock();
#endif

    NiD3DShaderProgramCreatorHLSL::_SDMShutdown();
    NiD3DShaderProgramCreatorObj::_SDMShutdown();
    NiD3DShaderProgramCreatorAsm::_SDMShutdown();
    NiD3DShaderProgramCreator::SetD3DRenderer(0);
    NiD3DShaderProgramFactory::_SDMShutdown();
    NiD3DShaderFactory::_SDMShutdown();
    NiD3DShaderDeclaration::_SDMShutdown();

    NiD3DShader::ShutdownPools();
    NiD3DRenderStateGroup::ShutdownPools();
    NiD3DTextureStageGroup::ShutdownPools();

    NiDX9Renderer::_SDMShutdown();
}
