// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DPixelShader.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMapEntry.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9RenderState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "SDK/DirectX9/D3D9Device.h"
#include "SDK/DirectX9/D3DX9ConstantTable.h"
class NiD3DShaderProgramFactory;

// The retail diagnostic sink is empty.
void NiD3DRendererWarning(const char* format, ...);

namespace {
// Type location src: inferred.
// CLASS PixelShaderQueryTarget. Name src: inferred; no OR counterpart: Remaster rewrite (OR renders through Unreal, no D3D shader queries)
struct PixelShaderQueryTarget {
    virtual void Unk00();
    virtual void Unk04();
    virtual void Unk08();
    virtual void Unk0C();
    virtual void Unk10();
    virtual void Unk14();
    virtual void Unk18();
    virtual void Unk1C();
    virtual void* GetProgram(); // 0x20
    virtual void Unk24();
    virtual void Unk28();
    virtual void Unk2C();
    virtual void Unk30();
    virtual void Unk34();
    virtual UInt32 HasShader(); // 0x38
};

}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077EB50 XB1.2.1 0x825E4590 PC1.2 0x008BCAA0 PC1.1 0x006E39F0 PC1.0 0x006E3B50 XB1.0 ?.
bool NiD3DShaderProgramFactory::RecreatePixelShader(NiD3DPixelShader* pkPixelShader)
{
    if (!ms_pkFactory || !pkPixelShader)
        return false;

    if (pkPixelShader->GetShaderHandle())
    {
        // This should catch cases where a shader is shared between
        // passes!
        return true;
    }

    NiD3DShaderProgramCreator* pkCreator = pkPixelShader->GetCreator();

    if (pkCreator == NULL)
    {
        // No knowledge of this shader format - can't load it
        // How was it loaded in the first place?
        return false;
    }

    return pkCreator->RecreatePixelShader(pkPixelShader);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_pkRenderState -> if(m_pkD3DRenderState)m_pkD3DRenderState; +,false; rhi::PixelShader* -> NiD3DPixelShaderHandle).
// FUNCTION PC1.2.1 0x007630E0 XB1.2.1 0x825B5CE0 PC1.2 0x0089BFE0 PC1.1 0x006C7D80 PC1.0 0x006C7C60 XB1.0 ?.
void NiDX9Renderer::PurgePixelShader(NiD3DPixelShader* pkShader)
{
    if (m_pkD3DRenderState)
        m_pkD3DRenderState->SetPixelShader(NULL, false);
    NiD3DPixelShaderHandle pkShaderHandle = pkShader->GetShaderHandle();
    if (pkShaderHandle)
        pkShaderHandle->Release();
    pkShader->SetShaderHandle(NULL);
}

// Name src: EXE. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00782E70 XB1.2.1 0x825ECA18 PC1.2 0x008B4550 PC1.1 0x006E7AD0 PC1.0 0x006E7C30 XB1.0 ?.
bool NiD3DPixelShader::SetPixelShaderConstant(NiD3DShaderConstantMapEntry* pkEntry, const void* pvDataSource, UInt32 uiRegisterCount)
{
    if (pvDataSource == NULL)
        pvDataSource = pkEntry->GetDataSource();

    if (uiRegisterCount == 0)
    {
        uiRegisterCount = pkEntry->GetRegisterCount();
        if (uiRegisterCount == 0)
            uiRegisterCount = 1;
    }

    NiShaderAttributeDesc::AttributeType eAttributeType = pkEntry->GetAttributeType();

    if (NiD3DShaderConstantMapEntry::ATTRIB_TYPE_BOOL == eAttributeType)
    {
        return m_pkD3DRenderState->SetPixelShaderConstantB(
            pkEntry->GetShaderRegister(), (const BOOL*)pvDataSource,
            uiRegisterCount);
    }
    else if (NiD3DShaderConstantMapEntry::ATTRIB_TYPE_UNSIGNEDINT == eAttributeType)
    {
        return m_pkD3DRenderState->SetPixelShaderConstantI(
            pkEntry->GetShaderRegister(), (const int*)pvDataSource,
            uiRegisterCount);
    }

    return m_pkD3DRenderState->SetPixelShaderConstantF(
        pkEntry->GetShaderRegister(), (const float*)pvDataSource,
        uiRegisterCount);
}

// Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00782F30 XB1.2.1 0x825ECB10 PC1.2 0x008B4610 PC1.1 0x006E7B90 PC1.0 0x006E7CF0 XB1.0 ?.
bool NiD3DPixelShader::SetPixelShaderConstantArray(NiD3DShaderConstantMapEntry* pkEntry, const void* pvDataSource, UInt32 uiNumEntries, UInt32 uiRegistersPerEntry, UInt16* pusReorderArray)
{
    // Currently set array for matrices only!
    if (!pkEntry->IsMatrix3() && !pkEntry->IsMatrix4())
        return false;

    unsigned int uiRegister = pkEntry->GetShaderRegister();

    for (unsigned int i = 0; i < uiNumEntries; i++)
    {
        unsigned short usNewIndex = pusReorderArray[i];
        bool bSuccess = m_pkD3DRenderState->SetPixelShaderConstantF(
            uiRegister, ((const float*)pvDataSource) + 
            (usNewIndex * uiRegistersPerEntry * 4), uiRegistersPerEntry);
        if (bSuccess = false)
            return false;
        uiRegister += uiRegistersPerEntry;
    }

    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00783400 XB1.2.1 0x825ED238 PC1.2 0x008C3D80 PC1.1 0x006E81B0 PC1.0 0x006E8310 XB1.0 ?.
bool NiD3DHLSLPixelShader::SetPixelShaderConstant(NiD3DShaderConstantMapEntry* entry,
    const void* dataSource, UInt32)
{
#ifdef VIBLIVION
    return false;  // no D3DX constant table: HLSL shaders are not compiled at run time
#else
    if (m_pkConstantTable == NULL || m_pkD3DDevice == NULL)
        return false;

    if (!dataSource)
        dataSource = entry->GetDataSource();

    const char* variableName = entry->m_pszVariableName;
    if (!variableName)
        variableName = entry->m_pszKey;
    D3DXHANDLE variable = static_cast<ID3DXConstantTable*>(m_pkConstantTable)
        ->GetConstantByName(0, variableName);
    if (variable)
    {

    D3DXCONSTANT_DESC desc;
    UInt32 descCount = 1;
    long result = static_cast<ID3DXConstantTable*>(m_pkConstantTable)

        ->GetConstantDesc(variable, &desc, &descCount);

#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (entry->IsMatrix3() || entry->IsMatrix4())
#else
    if (entry->GetAttributeType() ==
        NiD3DShaderConstantMapEntry::ATTRIB_TYPE_MATRIX3 ||
        entry->IsMatrix4())
#endif
    {
        __declspec(align(16)) D3DXMATRIX transposed;
        D3DXMatrixTranspose(&transposed,
            static_cast<const D3DXMATRIX*>(dataSource));
        NiDX9RenderState* pkRS = static_cast<NiDX9RenderState*>(m_pkD3DRenderState);
        if (pkRS->m_pkD3DDevice->SetPixelShaderConstantF(desc.RegisterIndex,
            &transposed.m[0][0], desc.RegisterCount) >= 0)
        {
            result = 0;
        }
    }
    else
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
        if (entry->IsPoint2() || entry->IsPoint3() || entry->IsPoint4() ||
            entry->IsColor() || entry->IsFloat())
#else
        bool bFloat = entry->IsPoint2() || entry->IsPoint3() || entry->IsPoint4() ||
        entry->IsColor() || entry->IsFloat();
        if (bFloat)
#endif
        {
            if (static_cast<NiDX9RenderState*>(m_pkD3DRenderState)->SetPixelShaderConstantF(desc.RegisterIndex,
                static_cast<const float*>(dataSource), desc.RegisterCount))
            {
                result = 0;
            }
        }
        else if (entry->IsUnsignedInt())
        {
            if (static_cast<NiDX9RenderState*>(m_pkD3DRenderState)->SetPixelShaderConstantI(desc.RegisterIndex,
                static_cast<const int*>(dataSource), desc.RegisterCount))
            {
                result = 0;
            }
        }
        else if (entry->IsBool())
        {
            if (static_cast<NiDX9RenderState*>(m_pkD3DRenderState)->SetPixelShaderConstantB(desc.RegisterIndex,
                static_cast<const int*>(dataSource), desc.RegisterCount))
            {
                result = 0;
            }
        }
        else
        {
            return false;
        }
    }

    return (result >= 0) ;
    }
    NiD3DRendererWarning("NiD3DHLSLPixelShader::SetPixelShaderConstant - %s - variable %s not found\n", m_pszName,
        variableName);
    return false;
#endif
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x007835D0 XB1.2.1 0x825ED450 PC1.2 0x008C3F50 PC1.1 0x006E8390 PC1.0 0x006E84F0 XB1.0 ?.
bool NiD3DHLSLPixelShader::SetPixelShaderConstantArray(NiD3DShaderConstantMapEntry* entry,
    const void* dataSource, UInt32 numEntries, UInt32 registersPerEntry,
    UInt16* reorderArray)
{
#ifdef VIBLIVION
    return false;  // no D3DX constant table: HLSL shaders are not compiled at run time
#else
    if (m_pkConstantTable == NULL || m_pkD3DDevice == NULL)
        return false;

    if (!entry->IsMatrix3() && !entry->IsMatrix4())
    {
        return false;
    }

    ID3DXConstantTable* table =
        static_cast<ID3DXConstantTable*>(m_pkConstantTable);
    if (!dataSource)
        dataSource = entry->GetDataSource();

    const char* variableName = entry->m_pszVariableName;
    if (!variableName)
        variableName = entry->m_pszKey;
    D3DXHANDLE variable = static_cast<ID3DXConstantTable*>(m_pkConstantTable)->GetConstantByName(0, variableName);
    if (variable)
    {

        D3DXCONSTANT_DESC desc;
        UInt32 descCount = 1;
        long result = static_cast<ID3DXConstantTable*>(m_pkConstantTable)->GetConstantDesc(variable, &desc, &descCount);

        if (reorderArray)
        {
            for (UInt32 i = 0; i < numEntries; ++i)
            {
                UInt16 newIndex = reorderArray[i];
                D3DXHANDLE element = static_cast<ID3DXConstantTable*>(m_pkConstantTable)->GetConstantElement(variable, i);
                D3DXMATRIXA16 transposed;
                D3DXMatrixTranspose(&transposed,
                    reinterpret_cast<const D3DXMATRIX*>(
                    static_cast<const char*>(dataSource) +
                    newIndex * registersPerEntry * 16));
                if (m_pkD3DRenderState->
                    SetPixelShaderConstantF(desc.RegisterIndex,
                    &transposed.m[0][0], desc.RegisterCount))
                {
                    result = 0;
                }
                else if (result < 0)
                {
                    return false;
                }
            }
            return true;
        }
        return static_cast<ID3DXConstantTable*>(m_pkConstantTable)->SetMatrixArray(((rhi::Device*)(m_pkD3DDevice))->GetNativeD3D9(), variable,
            static_cast<const D3DXMATRIX*>(dataSource), numEntries) >= 0;
    }
    NiD3DRendererWarning("NiD3DHLSLPixelShader::SetPixelShaderConstantArray - %s - variable %s not found\n", m_pszName,
        variableName);
    return false;
#endif
}

// FUNCTION PC1.2.1 0x0077EB90 XB1.2.1 ? PC1.2 0x008BCAE0 PC1.1 0x006E3A30 PC1.0 0x006E3C20 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, char * >;
