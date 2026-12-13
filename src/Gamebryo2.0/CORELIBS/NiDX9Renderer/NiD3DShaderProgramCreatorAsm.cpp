// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderProgramCreatorAsm.cpp).
#include <assert.h>
#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreator.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreatorAsm.h"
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

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00781FE0 XB1.2.1 0x825E63D0 PC1.2 0x008C3090 PC1.1 0x006E7080 PC1.0 0x006E71E0 XB1.0 ?.
bool NiD3DShaderProgramCreatorAsm::RecreateVertexShader(NiD3DVertexShader* pkVertexShader)
{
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
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00782040 XB1.2.1 0x825E6488 PC1.2 0x008C30F0 PC1.1 0x006E70E0 PC1.0 0x006E7240 XB1.0 ?.
bool NiD3DShaderProgramCreatorAsm::RecreatePixelShader(NiD3DPixelShader* pkPixelShader)
{
    void* pvCode = pkPixelShader->GetCode();

    if (pvCode == NULL)
        return false;

    NiD3DPixelShaderHandle hShader = CreatePixelShader(pvCode);

    if (hShader == 0)
        return false;

    // Set the shader handle
    pkPixelShader->SetShaderHandle(hShader);
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00781B10 XB1.2.1 0x825E6510 PC1.2 0x008C2BC0 PC1.1 0x006E6C00 PC1.0 0x006E6D60 XB1.0 ?.
NiD3DVertexShader*
NiD3DShaderProgramCreatorAsm::CreateVertexShaderFromFile(const char* pcFileName, const char* pcShaderName, const char*, const char*, NiD3DVertexDeclaration hDecl, UInt32 uiUsage, bool bSoftwareVP)
{
    NiD3DVertexShader* pkVertexShader = 
        new NiD3DVertexShader(ms_pkD3DRenderer);

    if (!pkVertexShader)
        return NULL;

    // Load the code from the file
    unsigned int uiCodeSize = 0;
    void* pvCode = NULL;
    unsigned int uiConstantSize = 0;
    void* pvConstantData = NULL;

    if (!LoadShaderCodeFromFile(pcFileName, pvCode, uiCodeSize, 
        pvConstantData, uiConstantSize))
    {
        delete pkVertexShader;
        return 0;
    }

    // Now, create the shader
    NiD3DVertexShaderHandle hShader = CreateVertexShader(pvCode, hDecl, 
        uiUsage, pvConstantData, uiConstantSize, bSoftwareVP);

    if (hShader == 0)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed CreateVertexShader call on %s\n", pcShaderName);
        delete pkVertexShader;
        return NULL;
    }

    // Populate the NiD3DVertexShader
    pkVertexShader->SetName(pcShaderName);
    pkVertexShader->SetShaderProgramName(pcFileName);
    pkVertexShader->SetCode(uiCodeSize, pvCode);
    pkVertexShader->SetCreator(this);
    pkVertexShader->SetShaderHandle(hShader);
    pkVertexShader->SetUsage(uiUsage);
    pkVertexShader->SetVertexDeclaration(hDecl);
    pkVertexShader->SetSoftwareVertexProcessing(bSoftwareVP);

    return pkVertexShader;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00781C60 XB1.2.1 0x825E66F0 PC1.2 0x008C2D10 PC1.1 0x006E6D40 PC1.0 0x006E6EA0 XB1.0 ?.
NiD3DVertexShader*
NiD3DShaderProgramCreatorAsm::CreateVertexShaderFromBuffer(const void* pvBuffer, UInt32 uiBufferSize, const char* pcShaderName, const char*, const char*, NiD3DVertexDeclaration hDecl, UInt32 uiUsage, bool bSoftwareVP)
{
    NiD3DVertexShader* pkVertexShader = 
        new NiD3DVertexShader(ms_pkD3DRenderer);

    if (!pkVertexShader)
        return NULL;

    // Load the code from the file
    unsigned int uiCodeSize = 0;
    void* pvCode = NULL;
    unsigned int uiConstantSize = 0;
    void* pvConstantData = NULL;

    if (!LoadShaderCodeFromBuffer(pvBuffer, uiBufferSize, pvCode, uiCodeSize, 
        pvConstantData, uiConstantSize))
    {
        delete pkVertexShader;
        return 0;
    }

    // Now, create the shader
    NiD3DVertexShaderHandle hShader = CreateVertexShader(pvCode, hDecl, 
        uiUsage, pvConstantData, uiConstantSize, bSoftwareVP);

    if (hShader == 0)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed CreateVertexShader call on %s\n", pcShaderName);
        delete pkVertexShader;
        return NULL;
    }

    // Populate the NiD3DVertexShader
    pkVertexShader->SetName(pcShaderName);
    pkVertexShader->SetShaderProgramName(NULL);
    pkVertexShader->SetCode(uiCodeSize, pvCode);
    pkVertexShader->SetCreator(this);
    pkVertexShader->SetShaderHandle(hShader);
    pkVertexShader->SetUsage(uiUsage);
    pkVertexShader->SetVertexDeclaration(hDecl);
    pkVertexShader->SetSoftwareVertexProcessing(bSoftwareVP);

    return pkVertexShader;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00781DC0 XB1.2.1 0x825E68D8 PC1.2 0x008C2E70 PC1.1 0x006E6E80 PC1.0 0x006E6FE0 XB1.0 ?.
NiD3DPixelShader* NiD3DShaderProgramCreatorAsm::CreatePixelShaderFromFile(const char* pcFileName, const char* pcShaderName, const char*, const char*)
{
    NiD3DPixelShader* pkPixelShader = 
        new NiD3DPixelShader(ms_pkD3DRenderer);

    if (!pkPixelShader)
        return NULL;

    // Load the code from the file
    unsigned int uiCodeSize = 0;
    void* pvCode = 0;
    unsigned int uiConstantSize = 0;
    void* pvConstantData = NULL;

    if (!LoadShaderCodeFromFile(pcFileName, pvCode, uiCodeSize, 
        pvConstantData, uiConstantSize))
    {
        delete pkPixelShader;
        return 0;
    }

    // Now, create the shader
    NiD3DPixelShaderHandle hShader = CreatePixelShader(pvCode);

    if (hShader == 0)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed CreatePixelShader call on %s\n", pcShaderName);
        delete pkPixelShader;
        return NULL;
    }

    // Populate the NiD3DPixelShader
    pkPixelShader->SetName(pcShaderName);
    pkPixelShader->SetShaderProgramName(pcFileName);
    pkPixelShader->SetCode(uiCodeSize, pvCode);
    pkPixelShader->SetCreator(this);
    pkPixelShader->SetShaderHandle(hShader);

    return pkPixelShader;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00781ED0 XB1.2.1 0x825E6A48 PC1.2 0x008C2F80 PC1.1 0x006E6F80 PC1.0 0x006E70E0 XB1.0 ?.
NiD3DPixelShader* NiD3DShaderProgramCreatorAsm::CreatePixelShaderFromBuffer(const void* pvBuffer, UInt32 uiBufferSize, const char* pcShaderName, const char*, const char*)
{
    NiD3DPixelShader* pkPixelShader = 
        new NiD3DPixelShader(ms_pkD3DRenderer);

    if (!pkPixelShader)
        return NULL;

    // Load the code from the file
    unsigned int uiCodeSize = 0;
    void* pvCode = 0;
    unsigned int uiConstantSize = 0;
    void* pvConstantData = NULL;

    if (!LoadShaderCodeFromBuffer(pvBuffer, uiBufferSize, pvCode, uiCodeSize, 
        pvConstantData, uiConstantSize))
    {
        delete pkPixelShader;
        return 0;
    }

    // Now, create the shader
    NiD3DPixelShaderHandle hShader = CreatePixelShader(pvCode);

    if (hShader == 0)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed CreatePixelShader call on %s\n", pcShaderName);
        delete pkPixelShader;
        return NULL;
    }

    // Populate the NiD3DPixelShader
    pkPixelShader->SetName(pcShaderName);
    pkPixelShader->SetShaderProgramName(NULL);
    pkPixelShader->SetCode(uiCodeSize, pvCode);
    pkPixelShader->SetCreator(this);
    pkPixelShader->SetShaderHandle(hShader);

    return pkPixelShader;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00782080 XB1.2.1 0x825E6BC0 PC1.2 0x008C3130 PC1.1 0x006E68D0 PC1.0 0x006E6A30 XB1.0 ?.
bool NiD3DShaderProgramCreatorAsm::LoadShaderCodeFromFile(const char* pcFileName, void*& pvCode, unsigned int& uiCodeSize, void*& pvConstantData, unsigned int& uiConstantSize)
{
#ifdef VIBLIVION
    pvCode = pvConstantData = 0;
    uiCodeSize = uiConstantSize = 0;
    return false;  // no run-time assembler: shaders come precompiled
#else
    pvCode = NULL;
    uiCodeSize = 0;
    pvConstantData = NULL;
    uiConstantSize = 0;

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

    unsigned int uiFlags =
        m_uiShaderCreationFlags | GetUniversalShaderCreationFlags();

    // D3DXAssembleShader fails if any flags but these are set
    uiFlags &= (D3DXSHADER_DEBUG | D3DXSHADER_SKIPVALIDATION);

    // Assemble the shader from the file
    HRESULT eResult = D3DXAssembleShaderFromFile(acShaderPath, NULL, NULL, 
        uiFlags, &pkCode, &pkErrors);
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
                    "Failed to assemble shader %s\nError: %s\n",
                    pcFileName, pcErr);
            }
            pkErrors->Release();
        }
        else
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                "Failed to assemble shader %s\nError: NONE REPORTED\n",
                pcFileName);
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
    LPVOID pvCompiledCode = pkCode->GetBufferPointer();
    memcpy(pvCode, pvCompiledCode, uiCompiledCodeSize);
    pkCode->Release();

    if (pkErrors)
        pkErrors->Release();

    return true;
#endif
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00782250 XB1.2.1 0x825E6DF0 PC1.2 0x008C3300 PC1.1 0x006E6AA0 PC1.0 0x006E6C00 XB1.0 ?.
bool NiD3DShaderProgramCreatorAsm::LoadShaderCodeFromBuffer(const void* pvBuffer, unsigned int uiBufferSize, void*& pvCode, unsigned int& uiCodeSize, void*& pvConstantData, unsigned int& uiConstantSize)
{
#ifdef VIBLIVION
    pvCode = pvConstantData = 0;
    uiCodeSize = uiConstantSize = 0;
    return false;  // no run-time assembler: shaders come precompiled
#else
    pvCode = NULL;
    uiCodeSize = 0;
    pvConstantData = NULL;
    uiConstantSize = 0;

    // Verify the buffer
    if (pvBuffer == NULL || uiBufferSize == 0)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Invalid shader buffer\n");
        return false;
    }

    LPD3DXBUFFER pkCode;
    LPD3DXBUFFER pkErrors;

    // Assemble the shader from the file
    unsigned int uiFlags =
        m_uiShaderCreationFlags | GetUniversalShaderCreationFlags();

    // D3DXAssembleShader fails if any flags but these are set
    uiFlags &= (D3DXSHADER_DEBUG | D3DXSHADER_SKIPVALIDATION);

    HRESULT eResult = D3DXAssembleShader((char*)pvBuffer, uiBufferSize, NULL, 
        NULL, uiFlags, &pkCode, &pkErrors);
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
                    "Failed to assemble shader from memory\nError: %s\n",
                    pcErr);
            }
            pkErrors->Release();
        }
        else
        {
            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
                "Failed to assemble shader from memory\n"
                "Error: NONE REPORTED\n");
        }
        delete[] pcErr;

        if (pkCode)
            pkCode->Release();
        return false;
    }

    assert (pkCode);
    uiCodeSize = pkCode->GetBufferSize();
    pvCode = new BYTE[uiCodeSize];
    assert(pvCode);
    NiMemcpy(pvCode, pkCode->GetBufferPointer(), uiCodeSize);
    pkCode->Release();

    if (pkErrors)
        pkErrors->Release();

    return true;
#endif
}

// FUNCTION PC1.2.1 0x0077BD50 XB1.2.1 0x825D9960 PC1.2 0x008BB520 PC1.1 0x006E0A90 PC1.0 0x006E0AE0 XB1.0 ?.
