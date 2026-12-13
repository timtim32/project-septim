// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderProgramCreatorHLSL.cpp).
#include <assert.h>
#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreator.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreatorHLSL.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
unsigned int NiD3DShaderProgramCreatorHLSL::GetShaderCreationFlags() const
{
    return m_uiShaderCreationFlags;
}

// FUNCTION PC1.2.1 F0x0077BD30 XB1.2.1 ? PC1.2 F0x008BB500 PC1.1 F0x006E0A70 PC1.0 F0x006E0AC0 XB1.0 ?.
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060D020 XB1.2.1 ? PC1.2 F0x006125C0 PC1.1 F0x006E0950 PC1.0 F0x00668B20 XB1.0 ?.
void NiD3DShaderProgramCreatorHLSL::SetShaderCreationFlags(unsigned int uiFlags)
{
    m_uiShaderCreationFlags = uiFlags;
}

// FUNCTION PC1.2.1 0x00780D40 XB1.2.1 0x825DCA90 PC1.2 0x008103C0 PC1.1 0x006E5BD0 PC1.0 0x006E5D50 XB1.0 ?.

// FUNCTION PC1.2.1 0x00780E30 XB1.2.1 0x825DCBB8 PC1.2 0x008C1F00 PC1.1 0x006E5CB0 PC1.0 0x006E5E10 XB1.0 ?.

// FUNCTION PC1.2.1 0x00780DB0 XB1.2.1 0x825DCB40 PC1.2 0x00810430 PC1.1 0x006E5C40 PC1.0 0x006E5DB0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00780F50 XB1.2.1 0x825DCDB0 PC1.2 0x008C2010 PC1.1 0x006E5DC0 PC1.0 F0x006E5F20 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00781070 XB1.2.1 0x825E54E8 PC1.2 0x008C2120 PC1.1 0x006E5ED0 PC1.0 0x006E6030 XB1.0 ?.
bool NiD3DShaderProgramCreatorHLSL::RecreateVertexShader(NiD3DVertexShader* pkVertexShader)
{
#ifdef VIBLIVION
    (void)pkVertexShader;
    return false;  // no run-time HLSL compiler
#else
    void* pvCode = pkVertexShader->GetCode();

    if (pvCode == NULL)
        return false;

    NiD3DVertexDeclaration hDecl = pkVertexShader->GetVertexDeclaration();
    NiD3DVertexShaderHandle hShader = CreateVertexShader(pvCode, hDecl, 
        pkVertexShader->GetUsage());

    if (hShader == 0)
        return false;
    
    // Set the shader handle
    pkVertexShader->SetShaderHandle(hShader);

    LPD3DXCONSTANTTABLE pkConstantTable;
    NiD3DHLSLVertexShader* pkHLSLVS = (NiD3DHLSLVertexShader*)pkVertexShader;
    HRESULT hr = D3DXGetShaderConstantTable((const DWORD*)pvCode,
        &pkConstantTable);
    if (SUCCEEDED(hr))
        pkHLSLVS->SetConstantTable(pkConstantTable);

    if (pkConstantTable)
        pkConstantTable->Release();

    return true;
#endif
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00781100 XB1.2.1 0x825E55E8 PC1.2 0x008C21B0 PC1.1 0x006E5F60 PC1.0 0x006E60C0 XB1.0 ?.
bool NiD3DShaderProgramCreatorHLSL::RecreatePixelShader(NiD3DPixelShader* pkPixelShader)
{
#ifdef VIBLIVION
    (void)pkPixelShader;
    return false;  // no run-time HLSL compiler
#else
    void* pvCode = pkPixelShader->GetCode();

    if (pvCode == NULL)
        return false;

    NiD3DPixelShaderHandle hShader = CreatePixelShader(pvCode);

    if (hShader == 0)
        return false;

    // Set the shader handle
    pkPixelShader->SetShaderHandle(hShader);

    LPD3DXCONSTANTTABLE pkConstantTable;
    NiD3DHLSLPixelShader* pkHLSLPS = (NiD3DHLSLPixelShader*)pkPixelShader;
    HRESULT hr = D3DXGetShaderConstantTable((const DWORD*)pvCode,
        &pkConstantTable);
    if (SUCCEEDED(hr))
        pkHLSLPS->SetConstantTable(pkConstantTable);

    if (pkConstantTable)
        pkConstantTable->Release();

    return true;
#endif
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00781170 XB1.2.1 0x825E56A8 PC1.2 0x008C2220 PC1.1 0x006E5FD0 PC1.0 0x006E6130 XB1.0 ?.
bool NiD3DShaderProgramCreatorHLSL::LoadShaderCodeFromFile(const char* pcFileName, const char* pcEntryPoint, const char* pcShaderTarget, void*& pvCode, unsigned int& uiCodeSize, LPD3DXCONSTANTTABLE& pkConstantTable)
{
#ifdef VIBLIVION
    pvCode = 0;
    uiCodeSize = 0;
    pkConstantTable = 0;
    return false;  // no run-time HLSL compiler: shaders come precompiled
#else
    pvCode = NULL;
    uiCodeSize = 0;

    // Verify the name
    if (pcFileName == NULL || pcFileName[0] == '\0')
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Invalid shader file name\n");
        return false;
    }

    // Resolve shader program file
    char acShaderPath[_MAX_PATH];
    if (!NiD3DShaderProgramFactory::ResolveShaderFileName(pcFileName, acShaderPath, _MAX_PATH))
    {
        // Can't resolve the shader!
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed to find shader program file %s\n", pcFileName);
        return false;
    }

    LPD3DXBUFFER pkCode;
    LPD3DXBUFFER pkErrors;

    // Compile the shader from the file
    HRESULT eResult = D3DXCompileShaderFromFile(acShaderPath, NULL, NULL,
        pcEntryPoint, pcShaderTarget,
        m_uiShaderCreationFlags | GetUniversalShaderCreationFlags(), &pkCode,
        &pkErrors, &pkConstantTable);
    if (FAILED(eResult))
    {
        char* pcErr = NULL;
        if (pkErrors)
        {
            LPVOID pvBuff = pkErrors->GetBufferPointer();
            if (pvBuff)
            {
                unsigned int uiLen = pkErrors->GetBufferSize();
                pcErr = new char[uiLen];
                NiStrcpy(pcErr, uiLen, (const char*)pvBuff);

                NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                    "Failed to compile shader %s in file %s\nError: %s\n",
                    pcEntryPoint, pcFileName, pcErr);
            }
            pkErrors->Release();
        }
        else
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                "Failed to compile shader %s in file %s\nError: "
                "NONE REPORTED\n", pcEntryPoint, pcFileName);
        }
        delete[] pcErr;

        if (pkCode)
            pkCode->Release();
        return false;
    }

    assert (pkCode);
    uiCodeSize = pkCode->GetBufferSize();
    pvCode = new BYTE[uiCodeSize];
    unsigned int uiCompiledCodeSize = uiCodeSize;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    NiMemcpy(pvCode, uiCompiledCodeSize, pkCode->GetBufferPointer(), uiCompiledCodeSize);
#else
    LPVOID pvCompiledCode = pkCode->GetBufferPointer();
    memcpy(pvCode, pvCompiledCode, uiCompiledCodeSize);
#endif
    pkCode->Release();

    if (pkErrors)
        pkErrors->Release();

    return true;
#endif
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00781350 XB1.2.1 0x825E58F0 PC1.2 0x008C2400 PC1.1 0x006E61A0 PC1.0 0x006E6300 XB1.0 ?.
bool NiD3DShaderProgramCreatorHLSL::LoadShaderCodeFromBuffer(const void* pvBuffer, unsigned int uiBufferSize, const char* pcEntryPoint, const char* pcShaderTarget, void*& pvCode, unsigned int& uiCodeSize, LPD3DXCONSTANTTABLE& pkConstantTable)
{
#ifdef VIBLIVION
    pvCode = 0;
    uiCodeSize = 0;
    pkConstantTable = 0;
    return false;  // no run-time HLSL compiler: shaders come precompiled
#else
    pvCode = NULL;
    uiCodeSize = 0;

    // Verify the buffer
    if (pvBuffer == NULL || uiBufferSize == 0)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Invalid shader buffer\n");
        return false;
    }

    LPD3DXBUFFER pkCode;
    LPD3DXBUFFER pkErrors;

    HRESULT eResult = D3DXCompileShader((char*)pvBuffer, uiBufferSize,
        NULL, NULL, pcEntryPoint, pcShaderTarget,
        m_uiShaderCreationFlags | GetUniversalShaderCreationFlags(), &pkCode,
        &pkErrors, &pkConstantTable);
    if (FAILED(eResult))
    {
        char* pcErr = NULL;
        if (pkErrors)
        {
            LPVOID pvBuff = pkErrors->GetBufferPointer();
            if (pvBuff)
            {
                unsigned int uiLen = pkErrors->GetBufferSize();
                pcErr = new char[uiLen];
                NiStrcpy(pcErr, uiLen, (const char*)pvBuff);

                NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                    "Failed to assemble shader %s from memory\nError: %s\n",
                    pcEntryPoint, pcErr);
            }
            pkErrors->Release();
        }
        else
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                "Failed to assemble shader %s from memory\n"
                "Error: NONE REPORTED\n", pcEntryPoint);
        }
        delete[] pcErr;

        if (pkCode)
            pkCode->Release();
        return false;
    }

    assert (pkCode);
    uiCodeSize = pkCode->GetBufferSize();
    pvCode = new BYTE[uiCodeSize];
    NiMemcpy(pvCode, pkCode->GetBufferPointer(), uiCodeSize);
    pkCode->Release();

    if (pkErrors)
        pkErrors->Release();

    return true;
#endif
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007814C0 XB1.2.1 0x825E5AF0 PC1.2 0x008C2570 PC1.1 0x006E6300 PC1.0 0x006E6460 XB1.0 ?.
NiD3DVertexShader*
NiD3DShaderProgramCreatorHLSL::CreateVertexShaderFromFile(
    const char* fileName, const char* pcShaderName, const char* entryPoint,
    const char* target, NiD3DVertexDeclaration hDecl, UInt32 usage,
    bool softwareVertexProcessing)
{
#ifdef VIBLIVION
    return NULL;  // no run-time HLSL compiler: shaders come precompiled
#else
    NiD3DHLSLVertexShader* pkVertexShader =
        new NiD3DHLSLVertexShader(ms_pkD3DRenderer);

    if (!pkVertexShader)
        return 0;
    UInt32 uiCodeSize = 0;
    void* code = 0;
    LPD3DXCONSTANTTABLE constantTable = 0;

    if (!entryPoint)
        entryPoint = "main";
    if (!target)
        target = D3DXGetVertexShaderProfile(((rhi::Device*)(ms_pkD3DDevice))->GetNativeD3D9());
    if (!LoadShaderCodeFromFile(fileName, entryPoint, target, code, uiCodeSize,
        constantTable))
    {
        delete pkVertexShader;
        return 0;
    }
    NiD3DVertexShaderHandle handle = CreateVertexShader(code, hDecl, usage, 0, 0,
        softwareVertexProcessing);
    if (!handle)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed CreateVertexShader call on %s\n", pcShaderName);
        delete pkVertexShader;
        return NULL;
    }

    // Populate the NiD3DVertexShader
    pkVertexShader->SetName(pcShaderName);
    pkVertexShader->SetShaderProgramName(fileName);
    pkVertexShader->SetCode(uiCodeSize, code);
    pkVertexShader->SetCreator(this);
    pkVertexShader->SetShaderHandle((NiD3DVertexShaderHandle)(handle));
    pkVertexShader->SetUsage(usage);
    pkVertexShader->SetSoftwareVertexProcessing(softwareVertexProcessing);
    pkVertexShader->SetEntryPoint(entryPoint);
    pkVertexShader->SetShaderTarget(target);
    pkVertexShader->SetConstantTable(constantTable);
    if (constantTable)
        constantTable->Release();
    return pkVertexShader;
#endif
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00781670 XB1.2.1 0x825E5D50 PC1.2 0x008C2720 PC1.1 0x006E6490 PC1.0 0x006E65F0 XB1.0 ?.
NiD3DVertexShader*
NiD3DShaderProgramCreatorHLSL::CreateVertexShaderFromBuffer(
    const void* buffer, UInt32 bufferSize, const char* pcShaderName,
    const char* entryPoint, const char* target, NiD3DVertexDeclaration hDecl,
    UInt32 usage, bool softwareVertexProcessing)
{
#ifdef VIBLIVION
    return NULL;  // no run-time HLSL compiler: shaders come precompiled
#else
    NiD3DHLSLVertexShader* pkVertexShader =
        new NiD3DHLSLVertexShader(ms_pkD3DRenderer);

    if (!pkVertexShader)
        return 0;
    UInt32 uiCodeSize = 0;
    void* code = 0;
    LPD3DXCONSTANTTABLE constantTable = 0;

    if (!entryPoint)
        entryPoint = "main";
    if (!target)
        target = D3DXGetVertexShaderProfile(((rhi::Device*)(ms_pkD3DDevice))->GetNativeD3D9());
    if (!LoadShaderCodeFromBuffer(buffer, bufferSize, entryPoint, target,
        code, uiCodeSize, constantTable))
    {
        delete pkVertexShader;
        return 0;
    }
    NiD3DVertexShaderHandle handle = CreateVertexShader(code, hDecl, usage, 0, 0,
        softwareVertexProcessing);
    if (!handle)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed CreateVertexShader call on %s\n", pcShaderName);
        delete pkVertexShader;
        return NULL;
    }

    // Populate the NiD3DVertexShader
    pkVertexShader->SetName(pcShaderName);
    pkVertexShader->SetShaderProgramName(NULL);
    pkVertexShader->SetCode(uiCodeSize, code);
    pkVertexShader->SetCreator(this);
    pkVertexShader->SetShaderHandle((NiD3DVertexShaderHandle)(handle));
    pkVertexShader->SetUsage(usage);
    pkVertexShader->SetSoftwareVertexProcessing(softwareVertexProcessing);
    pkVertexShader->SetEntryPoint(entryPoint);
    pkVertexShader->SetShaderTarget(target);
    pkVertexShader->SetConstantTable(constantTable);
    if (constantTable)
        constantTable->Release();
    return pkVertexShader;
#endif
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00781820 XB1.2.1 0x825E5FB8 PC1.2 0x008C28D0 PC1.1 0x006E6620 PC1.0 0x006E6780 XB1.0 ?.
NiD3DPixelShader*
NiD3DShaderProgramCreatorHLSL::CreatePixelShaderFromFile(
    const char* fileName, const char* pcShaderName, const char* entryPoint,
    const char* target)
{
#ifdef VIBLIVION
    return NULL;  // no run-time HLSL compiler: shaders come precompiled
#else
    NiD3DHLSLPixelShader* pkPixelShader =
        new NiD3DHLSLPixelShader(ms_pkD3DRenderer);

    if (!pkPixelShader)
        return 0;
    UInt32 uiCodeSize = 0;
    void* code = 0;
    LPD3DXCONSTANTTABLE constantTable = 0;

    if (!entryPoint)
        entryPoint = "main";
    if (!target)
        target = D3DXGetPixelShaderProfile(((rhi::Device*)(ms_pkD3DDevice))->GetNativeD3D9());
    if (!LoadShaderCodeFromFile(fileName, entryPoint, target, code, uiCodeSize,
        constantTable))
    {
        delete pkPixelShader;
        return 0;
    }
    NiD3DPixelShaderHandle handle = CreatePixelShader(code);
    if (!handle)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed CreatePixelShader call on %s\n", pcShaderName);
        delete pkPixelShader;
        return NULL;
    }

    // Populate the NiD3DPixelShader
    pkPixelShader->SetName(pcShaderName);
    pkPixelShader->SetShaderProgramName(fileName);
    pkPixelShader->SetCode(uiCodeSize, code);
    pkPixelShader->SetCreator(this);
    pkPixelShader->SetShaderHandle((NiD3DPixelShaderHandle)(handle));
    pkPixelShader->SetEntryPoint(entryPoint);
    pkPixelShader->SetShaderTarget(target);
    pkPixelShader->SetConstantTable(constantTable);
    if (constantTable)
        constantTable->Release();
    return pkPixelShader;
#endif
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007819A0 XB1.2.1 0x825E61C0 PC1.2 0x008C2A50 PC1.1 0x006E6770 PC1.0 0x006E68D0 XB1.0 ?.
NiD3DPixelShader*
NiD3DShaderProgramCreatorHLSL::CreatePixelShaderFromBuffer(
    const void* buffer, UInt32 bufferSize, const char* pcShaderName,
    const char* entryPoint, const char* target)
{
#ifdef VIBLIVION
    return NULL;  // no run-time HLSL compiler: shaders come precompiled
#else
    NiD3DHLSLPixelShader* pkPixelShader =
        new NiD3DHLSLPixelShader(ms_pkD3DRenderer);

    if (!pkPixelShader)
        return 0;
    UInt32 uiCodeSize = 0;
    void* code = 0;
    LPD3DXCONSTANTTABLE constantTable = 0;

    if (!entryPoint)
        entryPoint = "main";
    if (!target)
        target = D3DXGetPixelShaderProfile(((rhi::Device*)(ms_pkD3DDevice))->GetNativeD3D9());
    if (!LoadShaderCodeFromBuffer(buffer, bufferSize, entryPoint, target,
        code, uiCodeSize, constantTable))
    {
        delete pkPixelShader;
        return 0;
    }
    NiD3DPixelShaderHandle handle = CreatePixelShader(code);
    if (!handle)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed CreatePixelShader call on %s\n", pcShaderName);
        delete pkPixelShader;
        return NULL;
    }

    // Populate the NiD3DPixelShader
    pkPixelShader->SetName(pcShaderName);
    pkPixelShader->SetShaderProgramName(NULL);
    pkPixelShader->SetCode(uiCodeSize, code);
    pkPixelShader->SetCreator(this);
    pkPixelShader->SetShaderHandle((NiD3DPixelShaderHandle)(handle));
    pkPixelShader->SetEntryPoint(entryPoint);
    pkPixelShader->SetShaderTarget(target);
    pkPixelShader->SetConstantTable(constantTable);
    if (constantTable)
        constantTable->Release();
    return pkPixelShader;
#endif
}
