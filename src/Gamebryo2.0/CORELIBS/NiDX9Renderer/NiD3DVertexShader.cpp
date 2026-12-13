// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DVertexShader.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMapEntry.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9RenderState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "SDK/DirectX9/D3D9Device.h"
#include "SDK/DirectX9/D3DX9ConstantTable.h"
class NiD3DShaderProgramFactory;

// The retail diagnostic sink is empty.
void NiD3DRendererWarning(const char* format, ...);

namespace {
// Type location src: inferred.
// CLASS VertexShaderQueryTarget. Name src: inferred; no OR counterpart: Remaster rewrite (OR renders through Unreal, no D3D shader queries)
struct VertexShaderQueryTarget {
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
    virtual void Unk38();
    virtual void Unk3C();
    virtual UInt32 HasShader(); // 0x40
};

}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077EB10 XB1.2.1 0x825E44D8 PC1.2 0x008BCA60 PC1.1 0x006E39B0 PC1.0 0x006E3B10 XB1.0 ?.
bool NiD3DShaderProgramFactory::RecreateVertexShader(NiD3DVertexShader* pkVertexShader)
{
    if (!ms_pkFactory || !pkVertexShader)
        return false;

    if (pkVertexShader->GetShaderHandle())
    {
        // This should catch cases where a shader is shared between
        // passes!
        return true;
    }

    NiD3DShaderProgramCreator* pkCreator = pkVertexShader->GetCreator();

    if (pkCreator == NULL)
    {
        // No knowledge of this shader format - can't load it
        // How was it loaded in the first place?
        return false;
    }

    return pkCreator->RecreateVertexShader(pkVertexShader);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_pkRenderState -> if(m_pkD3DRenderState)m_pkD3DRenderState; +,false; rhi::VertexShader* -> NiD3DVertexShaderHandle).
// FUNCTION PC1.2.1 0x00763090 XB1.2.1 0x825B5C48 PC1.2 0x0089BF90 PC1.1 0x006C7D40 PC1.0 0x006C7C20 XB1.0 ?.
void NiDX9Renderer::PurgeVertexShader(NiD3DVertexShader* pkShader)
{
    if (m_pkD3DRenderState)
        m_pkD3DRenderState->SetVertexShader(NULL, false);
    NiD3DVertexShaderHandle pkShaderHandle = pkShader->GetShaderHandle();
    if (pkShaderHandle)
        pkShaderHandle->Release();
    pkShader->SetShaderHandle(NULL);
}

// Name src: EXE. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007830C0 XB1.2.1 0x825ECCB0 PC1.2 0x008B47A0 PC1.1 0x006E7E80 PC1.0 0x006E7FE0 XB1.0 ?.
bool NiD3DVertexShader::SetVertexShaderConstant(NiD3DShaderConstantMapEntry* pkEntry, const void* pvDataSource, UInt32 uiRegisterCount)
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
        return m_pkD3DRenderState->SetVertexShaderConstantB(
            pkEntry->GetShaderRegister(), (const BOOL*)pvDataSource,
            uiRegisterCount);
    }
    else if (NiD3DShaderConstantMapEntry::ATTRIB_TYPE_UNSIGNEDINT == eAttributeType)
    {
        return m_pkD3DRenderState->SetVertexShaderConstantI(
            pkEntry->GetShaderRegister(), (const int*)pvDataSource,
            uiRegisterCount);
    }

    return m_pkD3DRenderState->SetVertexShaderConstantF(
        pkEntry->GetShaderRegister(), (const float*)pvDataSource,
        uiRegisterCount);
}

// Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00783180 XB1.2.1 0x825ECDA8 PC1.2 0x008B4860 PC1.1 0x006E7F40 PC1.0 0x006E80A0 XB1.0 ?.
bool NiD3DVertexShader::SetVertexShaderConstantArray(NiD3DShaderConstantMapEntry* pkEntry, const void* pvDataSource, UInt32 uiNumEntries, UInt32 uiRegistersPerEntry, UInt16* pusReorderArray)
{
    // Currently set array for matrices only!
    if (!pkEntry->IsMatrix3() && !pkEntry->IsMatrix4())
        return false;

    unsigned int uiRegister = pkEntry->GetShaderRegister();

    for (unsigned int i = 0; i < uiNumEntries; i++)
    {
        unsigned short usNewIndex = pusReorderArray[i];
        bool bSuccess = m_pkD3DRenderState->SetVertexShaderConstantF(
            uiRegister, ((const float*)pvDataSource) + 
            (usNewIndex * uiRegistersPerEntry * 4), uiRegistersPerEntry);
        if (bSuccess = false)
            return false;
        uiRegister += uiRegistersPerEntry;
    }

    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x007837F0 XB1.2.1 0x825ED6F8 PC1.2 0x008C4170 PC1.1 0x006E8580 PC1.0 0x006E86E0 XB1.0 ?.
bool NiD3DHLSLVertexShader::SetVertexShaderConstant(NiD3DShaderConstantMapEntry* entry,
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
        if (pkRS->m_pkD3DDevice->SetVertexShaderConstantF(desc.RegisterIndex,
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
            if (static_cast<NiDX9RenderState*>(m_pkD3DRenderState)->SetVertexShaderConstantF(desc.RegisterIndex,
                static_cast<const float*>(dataSource), desc.RegisterCount))
            {
                result = 0;
            }
        }
        else if (entry->IsUnsignedInt())
        {
            if (static_cast<NiDX9RenderState*>(m_pkD3DRenderState)->SetVertexShaderConstantI(desc.RegisterIndex,
                static_cast<const int*>(dataSource), desc.RegisterCount))
            {
                result = 0;
            }
        }
        else if (entry->IsBool())
        {
            if (static_cast<NiDX9RenderState*>(m_pkD3DRenderState)->SetVertexShaderConstantB(desc.RegisterIndex,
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
    NiD3DRendererWarning("NiD3DHLSLVertexShader::SetVertexShaderConstant - %s - variable %s not found\n", m_pszName,
        variableName);
    return false;
#endif
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x007839C0 XB1.2.1 0x825ED910 PC1.2 0x008C4340 PC1.1 0x006E8760 PC1.0 0x006E88C0 XB1.0 ?.
bool NiD3DHLSLVertexShader::SetVertexShaderConstantArray(NiD3DShaderConstantMapEntry* entry,
    const void* dataSource, UInt32 numEntries, UInt32 registersPerEntry,
    UInt16* reorderArray)
{
#ifdef VIBLIVION
    return false;  // no D3DX constant table: HLSL shaders are not compiled at run time
#else
    if (m_pkConstantTable == NULL || m_pkD3DDevice == NULL)
        return false;

#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (!entry->IsMatrix3() && !entry->IsMatrix4())
#else
    if (entry->GetAttributeType() !=
        NiD3DShaderConstantMapEntry::ATTRIB_TYPE_MATRIX3 &&
        entry->GetAttributeType() !=
        NiD3DShaderConstantMapEntry::ATTRIB_TYPE_MATRIX4)
#endif
    {
        return false;
    }

    if (!dataSource)
        dataSource = entry->GetDataSource();
    const char* variableName = entry->m_pszVariableName;
    if (!variableName)
        variableName = entry->m_pszKey;

    // Special-case bones, which are already transposed
    bool noTranspose = false;
    UInt32 internalType = entry->m_uiInternal;
    if (internalType == 0x21 || internalType == 0x23 ||
        internalType == 0x22 || internalType == 0x24)
    {
        noTranspose = true;
    }

    D3DXHANDLE variable = m_pkConstantTable->GetConstantByName(0, variableName);
    if (variable)
    {
        D3DXCONSTANT_DESC desc;
        UInt32 descCount = 1;
        long result = m_pkConstantTable->GetConstantDesc(variable, &desc, &descCount);

        if (reorderArray)
        {
            for (UInt32 i = 0; i < numEntries; ++i)
            {
                UInt16 newIndex = reorderArray[i];
                D3DXHANDLE element = m_pkConstantTable->GetConstantElement(variable, i);
                descCount = 1;
                result = m_pkConstantTable->GetConstantDesc(element, &desc, &descCount);
                const float* source;
                D3DXMATRIXA16 transposed;
                const char* pkSrc = static_cast<const char*>(dataSource) + newIndex * registersPerEntry * 16;
                if (noTranspose)
                {
                    source = reinterpret_cast<const float*>(pkSrc);
                }
                else
                {
                    D3DXMatrixTranspose(&transposed, reinterpret_cast<const D3DXMATRIX*>(pkSrc));
                    source = &transposed.m[0][0];
                }
                rhi::Device* device =
                    static_cast<rhi::Device*>(static_cast<NiDX9RenderState*>(m_pkD3DRenderState)->m_pkD3DDevice);
                if (device->SetVertexShaderConstantF(desc.RegisterIndex, source,
                    desc.RegisterCount) < 0)
                {
                    return false;
                }
            }
            return true;
        }
        else
        {
            HRESULT status = 0x80004005;
            if (noTranspose)
            {
                if (static_cast<NiDX9RenderState*>(m_pkD3DRenderState)->SetVertexShaderConstantF(desc.RegisterIndex,
                    static_cast<const float*>(dataSource), desc.RegisterCount))
                {
                    status = 0;
                }
            }
            else
            {
                status = m_pkConstantTable->SetMatrixArray(((rhi::Device*)(m_pkD3DDevice))->GetNativeD3D9(), variable,
                    static_cast<const D3DXMATRIX*>(dataSource), numEntries);
            }
            return status >= 0;
        }
    }

    NiD3DRendererWarning("NiD3DHLSLVertexShader::SetVertexShaderConstantArray - %s - variable %s not found\n", m_pszName,
        variableName);
    return false;
#endif
}
