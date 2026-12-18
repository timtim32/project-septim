// Render hardware interface between the engine and a backend (Vulkan; GLES later). It keeps D3D9's vocabulary
// (names, HRESULTs, plain-data types from D3D9Defs.h) without the D3D9 runtime or COM; only what the engine uses.
#pragma once

#include <windows.h>
#include "RHI/D3D9Defs.h"

#include <stdint.h>
#include <string>
#include <vector>

// HRESULT codes.
#ifndef _FACD3D
#define _FACD3D  0x876
#endif
#ifndef MAKE_D3DHRESULT
#define MAKE_D3DHRESULT( code )  MAKE_HRESULT( 1, _FACD3D, code )
#define MAKE_D3DSTATUS( code )  MAKE_HRESULT( 0, _FACD3D, code )
#endif
#ifndef D3D_OK
#define D3D_OK                              S_OK
#define D3DERR_NOTFOUND                         MAKE_D3DHRESULT(2150)
#define D3DERR_DEVICELOST                       MAKE_D3DHRESULT(2152)
#define D3DERR_DEVICENOTRESET                   MAKE_D3DHRESULT(2153)
#define D3DERR_NOTAVAILABLE                     MAKE_D3DHRESULT(2154)
#define D3DERR_OUTOFVIDEOMEMORY                 MAKE_D3DHRESULT(380)
#define D3DERR_INVALIDCALL                      MAKE_D3DHRESULT(2156)
#define D3DERR_WASSTILLDRAWING                  MAKE_D3DHRESULT(540)
#endif

namespace rhi
{

enum Backend
{
    BACKEND_VULKAN = 1,
};

class Device;
struct ProbeRequest;
struct ProfileRow;
struct ProbeCapture;
struct ProbeDrawSource;
struct AmbientOcclusionParams;
struct ContactShadowParams;
struct HeightFogParams;
struct VolumetricParams;
struct SunShaftParams;
struct ReflectionParams;
struct PostProcessParams;
struct TonemapParams;
struct BloomParams;
struct FrameParams;
struct DebugViewParams;
struct SunShadowParams;
struct PointShadowParams;
struct SkyAmbientParams;
struct WaterParams;

class Unknown
{
public:
    virtual ULONG AddRef() = 0;
    virtual ULONG Release() = 0;

protected:
    virtual ~Unknown() {}
};

class Resource : public Unknown
{
public:
    virtual HRESULT GetDevice(Device** ppDevice) = 0;
    virtual DWORD SetPriority(DWORD PriorityNew) = 0;
    virtual DWORD GetPriority() = 0;
    virtual void PreLoad() = 0;
    virtual D3DRESOURCETYPE GetType() = 0;
};

class Surface;

class BaseTexture : public Resource
{
public:
    virtual DWORD SetLOD(DWORD LODNew) = 0;
    virtual DWORD GetLOD() = 0;
    virtual DWORD GetLevelCount() = 0;
    virtual HRESULT SetAutoGenFilterType(D3DTEXTUREFILTERTYPE FilterType) = 0;
    virtual D3DTEXTUREFILTERTYPE GetAutoGenFilterType() = 0;
    virtual void GenerateMipSubLevels() = 0;
    // Backend escape hatch for D3DX-based tools paths (D3D9 backend only; 0 elsewhere).
};

class Texture : public BaseTexture
{
public:
    virtual HRESULT GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc) = 0;
    virtual HRESULT GetSurfaceLevel(UINT Level, Surface** ppSurfaceLevel) = 0;
    virtual HRESULT LockRect(UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags) = 0;
    virtual HRESULT UnlockRect(UINT Level) = 0;
    virtual HRESULT AddDirtyRect(const RECT* pDirtyRect) = 0;
};

class CubeTexture : public BaseTexture
{
public:
    virtual HRESULT GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc) = 0;
    virtual HRESULT GetCubeMapSurface(D3DCUBEMAP_FACES FaceType, UINT Level, Surface** ppCubeMapSurface) = 0;
    virtual HRESULT LockRect(D3DCUBEMAP_FACES FaceType, UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect,
                             DWORD Flags) = 0;
    virtual HRESULT UnlockRect(D3DCUBEMAP_FACES FaceType, UINT Level) = 0;
};

class VolumeTexture : public BaseTexture
{
public:
    virtual HRESULT GetLevelDesc(UINT Level, D3DVOLUME_DESC* pDesc) = 0;
    virtual HRESULT LockBox(UINT Level, D3DLOCKED_BOX* pLockedVolume, const D3DBOX* pBox, DWORD Flags) = 0;
    virtual HRESULT UnlockBox(UINT Level) = 0;
};

class Surface : public Resource
{
public:
    // Returns the owning texture (AddRef'd) for texture levels, D3DERR_INVALIDCALL for standalone surfaces.
    virtual HRESULT GetContainerTexture(BaseTexture** ppContainer) = 0;
    virtual HRESULT GetDesc(D3DSURFACE_DESC* pDesc) = 0;
    virtual HRESULT LockRect(D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags) = 0;
    virtual HRESULT UnlockRect() = 0;
};

class VertexBuffer : public Resource
{
public:
    virtual HRESULT Lock(UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags) = 0;
    virtual HRESULT Unlock() = 0;
    virtual HRESULT GetDesc(D3DVERTEXBUFFER_DESC* pDesc) = 0;
};

class IndexBuffer : public Resource
{
public:
    virtual HRESULT Lock(UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags) = 0;
    virtual HRESULT Unlock() = 0;
    virtual HRESULT GetDesc(D3DINDEXBUFFER_DESC* pDesc) = 0;
};

class VertexDeclaration : public Unknown
{
public:
    virtual HRESULT GetDeclaration(D3DVERTEXELEMENT9* pElement, UINT* pNumElements) = 0;
};

class VertexShader : public Unknown
{
public:
    virtual HRESULT GetFunction(void* pData, UINT* pSizeOfData) = 0;
};

class PixelShader : public Unknown
{
public:
    virtual HRESULT GetFunction(void* pData, UINT* pSizeOfData) = 0;
};

class Query : public Unknown
{
public:
    virtual D3DQUERYTYPE GetType() = 0;
    virtual DWORD GetDataSize() = 0;
    virtual HRESULT Issue(DWORD dwIssueFlags) = 0;
    virtual HRESULT GetData(void* pData, DWORD dwSize, DWORD dwGetDataFlags) = 0;
};

// What D3DXGetImageInfoFromFileInMemory reports (same layout as D3DXIMAGE_INFO).
struct ImageInfo
{
    UINT Width;
    UINT Height;
    UINT Depth;
    UINT MipLevels;
    D3DFORMAT Format;
    D3DRESOURCETYPE ResourceType;
    DWORD ImageFileFormat;  // D3DXIMAGE_FILEFORMAT: 0 BMP, 1 JPG, 2 TGA, 3 PNG, 4 DDS
};

class Device : public Unknown
{
public:
    virtual Backend GetBackend() = 0;
    virtual HRESULT TestCooperativeLevel() = 0;
    virtual UINT GetAvailableTextureMem() = 0;
    virtual HRESULT EvictManagedResources() = 0;
    virtual HRESULT GetDeviceCaps(D3DCAPS9* pCaps) = 0;
    virtual HRESULT GetDisplayMode(UINT iSwapChain, D3DDISPLAYMODE* pMode) = 0;
    virtual HRESULT Reset(D3DPRESENT_PARAMETERS* pPresentationParameters) = 0;
    virtual HRESULT Present(const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride,
                            const RGNDATA* pDirtyRegion) = 0;
    virtual HRESULT GetBackBuffer(UINT iSwapChain, UINT iBackBuffer, D3DBACKBUFFER_TYPE Type,
                                  Surface** ppBackBuffer) = 0;
    virtual void SetGammaRamp(UINT iSwapChain, DWORD Flags, const D3DGAMMARAMP* pRamp) = 0;

    virtual HRESULT CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                                  Texture** ppTexture, HANDLE* pSharedHandle) = 0;
    virtual HRESULT CreateVolumeTexture(UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage,
                                        D3DFORMAT Format, D3DPOOL Pool, VolumeTexture** ppVolumeTexture,
                                        HANDLE* pSharedHandle) = 0;
    virtual HRESULT CreateCubeTexture(UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                                      CubeTexture** ppCubeTexture, HANDLE* pSharedHandle) = 0;
    virtual HRESULT CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool,
                                       VertexBuffer** ppVertexBuffer, HANDLE* pSharedHandle) = 0;
    virtual HRESULT CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                                      IndexBuffer** ppIndexBuffer, HANDLE* pSharedHandle) = 0;
    virtual HRESULT CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample,
                                       DWORD MultisampleQuality, BOOL Lockable, Surface** ppSurface,
                                       HANDLE* pSharedHandle) = 0;
    virtual HRESULT CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format,
                                              D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality,
                                              BOOL Discard, Surface** ppSurface, HANDLE* pSharedHandle) = 0;
    virtual HRESULT CreateOffscreenPlainSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DPOOL Pool,
                                                Surface** ppSurface, HANDLE* pSharedHandle) = 0;
    virtual HRESULT UpdateSurface(Surface* pSourceSurface, const RECT* pSourceRect, Surface* pDestinationSurface,
                                  const POINT* pDestPoint) = 0;
    virtual HRESULT UpdateTexture(BaseTexture* pSourceTexture, BaseTexture* pDestinationTexture) = 0;
    virtual HRESULT GetRenderTargetData(Surface* pRenderTarget, Surface* pDestSurface) = 0;
    virtual HRESULT StretchRect(Surface* pSourceSurface, const RECT* pSourceRect, Surface* pDestSurface,
                                const RECT* pDestRect, D3DTEXTUREFILTERTYPE Filter) = 0;
    virtual HRESULT ColorFill(Surface* pSurface, const RECT* pRect, D3DCOLOR color) = 0;

    virtual HRESULT SetRenderTarget(DWORD RenderTargetIndex, Surface* pRenderTarget) = 0;
    virtual HRESULT GetRenderTarget(DWORD RenderTargetIndex, Surface** ppRenderTarget) = 0;
    virtual HRESULT SetDepthStencilSurface(Surface* pNewZStencil) = 0;
    virtual HRESULT GetDepthStencilSurface(Surface** ppZStencilSurface) = 0;
    virtual HRESULT BeginScene() = 0;
    virtual HRESULT EndScene() = 0;
    virtual HRESULT Clear(DWORD Count, const D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z,
                          DWORD Stencil) = 0;
    virtual HRESULT SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) = 0;
    virtual HRESULT GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix) = 0;
    virtual HRESULT SetViewport(const D3DVIEWPORT9* pViewport) = 0;
    virtual HRESULT GetViewport(D3DVIEWPORT9* pViewport) = 0;
    virtual HRESULT SetMaterial(const D3DMATERIAL9* pMaterial) = 0;
    virtual HRESULT GetMaterial(D3DMATERIAL9* pMaterial) = 0;
    virtual HRESULT SetLight(DWORD Index, const D3DLIGHT9* pLight) = 0;
    virtual HRESULT GetLight(DWORD Index, D3DLIGHT9* pLight) = 0;
    virtual HRESULT LightEnable(DWORD Index, BOOL Enable) = 0;
    virtual HRESULT SetClipPlane(DWORD Index, const float* pPlane) = 0;
    virtual HRESULT SetRenderState(D3DRENDERSTATETYPE State, DWORD Value) = 0;
    virtual HRESULT GetRenderState(D3DRENDERSTATETYPE State, DWORD* pValue) = 0;
    virtual HRESULT SetTexture(DWORD Stage, BaseTexture* pTexture) = 0;
    virtual HRESULT GetTexture(DWORD Stage, BaseTexture** ppTexture) = 0;
    virtual HRESULT SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value) = 0;
    virtual HRESULT GetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD* pValue) = 0;
    virtual HRESULT SetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value) = 0;
    virtual HRESULT GetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD* pValue) = 0;
    virtual HRESULT SetScissorRect(const RECT* pRect) = 0;
    virtual HRESULT SetSoftwareVertexProcessing(BOOL bSoftware) = 0;
    virtual BOOL GetSoftwareVertexProcessing() = 0;
    virtual HRESULT SetNPatchMode(float nSegments) = 0;

    virtual HRESULT DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount) = 0;
    virtual HRESULT DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType, INT BaseVertexIndex, UINT MinVertexIndex,
                                         UINT NumVertices, UINT startIndex, UINT primCount) = 0;
    virtual HRESULT DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount,
                                    const void* pVertexStreamZeroData, UINT VertexStreamZeroStride) = 0;
    virtual HRESULT DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertices,
                                           UINT PrimitiveCount, const void* pIndexData, D3DFORMAT IndexDataFormat,
                                           const void* pVertexStreamZeroData, UINT VertexStreamZeroStride) = 0;

    virtual HRESULT CreateVertexDeclaration(const D3DVERTEXELEMENT9* pVertexElements,
                                            VertexDeclaration** ppDecl) = 0;
    virtual HRESULT SetVertexDeclaration(VertexDeclaration* pDecl) = 0;
    virtual HRESULT GetVertexDeclaration(VertexDeclaration** ppDecl) = 0;
    virtual HRESULT SetFVF(DWORD FVF) = 0;
    virtual HRESULT GetFVF(DWORD* pFVF) = 0;
    virtual HRESULT CreateVertexShader(const DWORD* pFunction, VertexShader** ppShader) = 0;
    virtual HRESULT SetVertexShader(VertexShader* pShader) = 0;
    virtual HRESULT GetVertexShader(VertexShader** ppShader) = 0;
    virtual HRESULT SetVertexShaderConstantF(UINT StartRegister, const float* pConstantData, UINT Vector4fCount) = 0;
    virtual HRESULT SetVertexShaderConstantI(UINT StartRegister, const int* pConstantData, UINT Vector4iCount) = 0;
    virtual HRESULT SetVertexShaderConstantB(UINT StartRegister, const BOOL* pConstantData, UINT BoolCount) = 0;
    virtual HRESULT SetStreamSource(UINT StreamNumber, VertexBuffer* pStreamData, UINT OffsetInBytes,
                                    UINT Stride) = 0;
    virtual HRESULT SetIndices(IndexBuffer* pIndexData) = 0;
    virtual HRESULT CreatePixelShader(const DWORD* pFunction, PixelShader** ppShader) = 0;
    virtual HRESULT SetPixelShader(PixelShader* pShader) = 0;
    virtual HRESULT GetPixelShader(PixelShader** ppShader) = 0;
    virtual HRESULT SetPixelShaderConstantF(UINT StartRegister, const float* pConstantData, UINT Vector4fCount) = 0;
    virtual HRESULT SetPixelShaderConstantI(UINT StartRegister, const int* pConstantData, UINT Vector4iCount) = 0;
    virtual HRESULT SetPixelShaderConstantB(UINT StartRegister, const BOOL* pConstantData, UINT BoolCount) = 0;
    virtual HRESULT CreateQuery(D3DQUERYTYPE Type, Query** ppQuery) = 0;

    // Replacements for the D3DX texture loaders (D3DXGetImageInfoFromFileInMemory and
    // D3DXCreate{,Cube,Volume}TextureFromFileInMemory with their default arguments).
    virtual HRESULT GetImageInfoFromFileInMemory(const void* pSrcData, UINT SrcDataSize, ImageInfo* pSrcInfo) = 0;
    virtual HRESULT CreateTextureFromFileInMemory(const void* pSrcData, UINT SrcDataSize, Texture** ppTexture) = 0;
    virtual HRESULT CreateCubeTextureFromFileInMemory(const void* pSrcData, UINT SrcDataSize,
                                                      CubeTexture** ppCubeTexture) = 0;
    virtual HRESULT CreateVolumeTextureFromFileInMemory(const void* pSrcData, UINT SrcDataSize,
                                                        VolumeTexture** ppVolumeTexture) = 0;
    // Writes a surface (any format the backend can read back) to an image file; used for screenshots.
    virtual HRESULT SaveSurfaceToFile(const char* pDestFile, Surface* pSrcSurface) = 0;

    // The D3D9 device for D3DX-only development paths (shader compilation from source); 0 on other backends.

    // Named GPU work ranges (D3DPERF events / Vulkan debug labels and profiler passes). Nestable.
    virtual void BeginEvent(const char* pName) { (void)pName; }
    virtual void EndEvent() {}

    // Screen-space ambient occlusion over the bound render target, from the bound depth buffer, inside the current
    // viewport. A no-op on backends without it.
    virtual void ApplyAmbientOcclusion(const AmbientOcclusionParams& kParams) { (void)kParams; }
    // Screen-space contact shadows toward the last FrameParams' sun over the bound render target, from the bound depth
    // buffer, inside the current viewport (called where the ambient occlusion runs). A no-op on backends without it.
    virtual void ApplyContactShadows(const ContactShadowParams& kParams) { (void)kParams; }
    // Height fog over the world depth, on top of the engine's distance fog (FrameParams fog colour and distances).
    virtual void ApplyHeightFog(const HeightFogParams& kParams) { (void)kParams; }
    virtual void ApplyVolumetric(const VolumetricParams& kParams) { (void)kParams; }
    virtual void ApplySunShafts(const SunShaftParams& kParams) { (void)kParams; }
    // Screen-space reflections (ReflectionParams): written into the water's reflection texture, or marched for a
    // composite over interior water after the world draw, from the bound colour and depth targets before the water
    // draws. A no-op on backends without it.
    virtual void ApplyReflections(const ReflectionParams& kParams) { (void)kParams; }
    // Replacement shaders: bit (ReplacementClass - 1) of uiMask draws that class with its hand-written shaders instead
    // of the translated originals, from the next draw on. iCompare 1 draws every replaced shader through a module that
    // runs both and counts where they differ (g_pReplacementStatus), while showing the original.
    virtual void SetReplacementShaders(uint32_t uiMask, int iCompare) { (void)uiMask; (void)iCompare; }
    // Development builds: reads the shader files again and rebuilds what used a changed one (ShaderReloadsDone
    // reports it). Backends without hand-written shaders do nothing.
    virtual void ReloadShaders() {}
    // Counts draws per original pixel shader over the whole run and writes the totals to the log at exit.
    virtual void SetShaderUsageLog(bool bOn) { (void)bOn; }
    // Sun shadow receivers from the next draw on (see SunShadowParams); iCascades 0 turns them off. The depth buffers
    // must stay alive while they are in use.
    virtual void SetSunShadows(const SunShadowParams& kParams) { (void)kParams; }
    // Point-light shadows (see PointShadowParams). PointShadowAtlasFormat() is 0 when the backend cannot keep the atlas
    // (no filterable depth format or no free binding), else the Vulkan format it picked. SetPointShadowAtlas sizes
    // the depth-only atlas (iRows rows of six iFaceSize faces; 0 frees it). Between BeginPointShadowFace and
    // EndPointShadowFace every draw goes into that face of the atlas, depth only, whatever render target, depth buffer
    // and viewport the engine sets (bClear clears the face first). SetPointShadows hands the receivers the atlas and
    // its lights from the next draw on (iLights 0: off); SetPointShadowSlot tells the next draws which atlas row lights
    // light slot iSlot (0..3) of the pass, -1 for none.
    virtual int PointShadowAtlasFormat() const { return 0; }
    virtual void SetPointShadowAtlas(int iFaceSize, int iRows) { (void)iFaceSize; (void)iRows; }
    virtual void BeginPointShadowFace(int iRow, int iFace, bool bClear) { (void)iRow; (void)iFace; (void)bClear; }
    virtual void EndPointShadowFace() {}
    virtual void SetPointShadows(const PointShadowParams& kParams) { (void)kParams; }
    virtual void SetPointShadowSlot(int iSlot, int iRow) { (void)iSlot; (void)iRow; }
    // Receiver audit (light log): per pixel shader, the draws while the sun cascades or the point-light shadows are
    // on and whether the shader looks them up, logged every 1200 frames and at shutdown (cumulative).
    virtual void SetReceiverAudit(bool bOn) { (void)bOn; }
    // Sky ambient for the replacement lighting shaders from the next draw on (see SkyAmbientParams).
    virtual void SetSkyAmbient(const SkyAmbientParams& kParams) { (void)kParams; }
    // The water style for the replacement water shaders from the next draw on (see WaterParams).
    virtual void SetWaterParams(const WaterParams& kParams) { (void)kParams; }
    // The final post stage over the back buffer: after the image-space effects, before the interface.
    virtual void ApplyPostProcess(const PostProcessParams& kParams) { (void)kParams; }
    // The HDR final combine's unclipped result (pHdr, a float target the size of the current render target) mapped
    // through a filmic curve into the current render target and viewport (HDRShader, tonemap modes 1 and 2).
    virtual void ApplyTonemap(Texture* pHdr, const TonemapParams& kParams) { (void)pHdr; (void)kParams; }
    // Replaces the HDR blur stages: pBright (the game's bright pass, also the current render target) becomes a wide
    // mip-chain glow of itself (HDRShader, bloom mode 1).
    virtual void ApplyBloom(Texture* pBright, const BloomParams& kParams) { (void)pBright; (void)kParams; }

    // The frame's camera, sun and weather data (see FrameParams), sent once per world frame before the world
    // effects run; backend effects read the last one sent. A no-op on backends without frame data.
    virtual void SetFrameParams(const FrameParams& kParams) { (void)kParams; }
    // Builds the depth pyramid (linear depth and min/max levels, see "Depth pyramid" below) from the bound depth buffer
    // with the last FrameParams' projection. Called only when an effect uses it, after the world and before the first
    // person pass clears the depth. A no-op on backends without it.
    virtual void BuildDepthPyramid() {}
    // Depth of field's first person mask: called right after the first person pass (which clears the depth and draws
    // the weapon and hands into it), before anything else draws; the bound depth buffer's pixels below 1 over the
    // viewport become the mask the post stage reads this frame. Called only while depth of field is on. A no-op on
    // backends without it.
    virtual void CaptureFirstPersonMask() {}
    // Depth of field's third person mask: with SetPlayerMark(1) around the world pass every draw that passes the depth
    // test clears stencil bit 0x80, and the third person player's own draws (2, PlayerMarkScope) set it; draws that use
    // the stencil themselves keep their own state. CaptureThirdPersonMask, right after the world pass while its depth
    // buffer is bound, turns the bit into the mask CaptureFirstPersonMask makes. Called only while depth of field is on
    // in third person. No-ops on backends without them.
    virtual void SetPlayerMark(int iMode) { (void)iMode; }
    virtual void CaptureThirdPersonMask() {}
    // Debug views over the back buffer, after the post stage (see DebugViewParams). No-op elsewhere.
    virtual void DrawDebugView(const DebugViewParams& kParams) { (void)kParams; }

    // Render probes (add-render-probes, development builds; see "Render probes" below). SetProbeMode turns probe mode
    // on or off from the next world draw. ProbeWorldBegin marks the start of the world draw (returns the probe frame
    // number the draws until the next call belong to); ProbeTap is where a capture's images are copied. SetDrawSource
    // names the geometry the next draws belong to (null: none). RequestProbe asks for a capture at the next taps;
    // TakeProbeCapture hands the oldest finished one of request uiId to the game thread. All no-ops on backends without
    // probes.
    virtual void SetProbeMode(bool bOn) { (void)bOn; }
    // The development tools' world hold (vibctl freeze world, add-frozen-ab-compare): while frozen the renderer's own
    // per-frame inputs (the film-grain seed, the volumetric fog's jitter index) keep the value of the first frame drawn
    // frozen, so a held world draws the same frame every frame. A no-op on backends without them.
    virtual void SetWorldFrozen(bool bOn) { (void)bOn; }
    // The last frames' GPU times (at most 512, oldest first), kept while the run profiles (bVkProfile=1); false, with
    // nothing copied, when it does not. pppNames gets the bucket names (piBuckets of them, in afGpu's order).
    virtual bool GetProfileRows(std::vector<ProfileRow>& kOut, const char* const** pppNames, int* piBuckets)
    {
        (void)kOut;
        (void)pppNames;
        (void)piBuckets;
        return false;
    }
    virtual uint32_t ProbeWorldBegin() { return 0; }
    virtual void ProbeTap(int iTap) { (void)iTap; }
    virtual void SetDrawSource(const void* pGeometry) { (void)pGeometry; }
    // The shadow-map passes (sun cascades, point-light faces) with casters drawing both faces: the draws until the next
    // call ignore D3DRS_CULLMODE. In the command stream, so it reaches the draws it was set around. Single-sided meshes
    // (the Imperial City's outer wall has no outside) otherwise let the sun through: from the light only their culled
    // back is seen.
    virtual void SetTwoSidedCasters(bool bOn) { (void)bOn; }
    // In stream order: whether draws may be left out while their pipeline builds in the background (the world on
    // screen, no menu), and a render the game makes once (the local map) during which every draw waits.
    virtual void SetDeferPipelines(bool bAllowed) { (void)bAllowed; }
    virtual void CompleteRender(bool bBegin) { (void)bBegin; }
    virtual void RequestProbe(const ProbeRequest& kRequest) { (void)kRequest; }
    virtual bool TakeProbeCapture(uint32_t uiId, ProbeCapture& kOut)
    {
        (void)uiId;
        (void)kOut;
        return false;
    }
    // The draw sources the front end recorded for a probe frame (kept for the last 4); false when it is gone.
    virtual bool GetProbeSources(uint32_t uiProbeFrame, std::vector<ProbeDrawSource>& kOut)
    {
        (void)uiProbeFrame;
        (void)kOut;
        return false;
    }

    // Debug overlay (RHI/DebugOverlay.cpp, Dear ImGui): triangles to draw over the back buffer at the next Present,
    // as one OverlayFrame blob (see below), textured with pFont (a D3DFMT_A8 texture). No-op elsewhere.
    virtual void DrawOverlay(Texture* pFont, const void* pFrame, UINT uiBytes) { (void)pFont, (void)pFrame, (void)uiBytes; }
};

// DrawOverlay's blob: the header, commandCount commands, vertexCount vertices, indexCount 16-bit indices, in pixels of
// the back buffer. A vertex is Dear ImGui's ImDrawVert.
struct OverlayVertex
{
    float x, y, u, v;
    DWORD color;   // RGBA, R in the low byte
};
struct OverlayCommand
{
    float clip[4];   // x0, y0, x1, y1
    UINT indexOffset, indexCount, vertexOffset;
};
struct OverlayFrame
{
    UINT commandCount, vertexCount, indexCount;
};

// The final post stage's settings; every effect off means no work.
struct PostProcessParams
{
    int iAAMode;      // 0 off, 1 FXAA, 2 SMAA
    float fSharpen;   // contrast-adaptive sharpening 0..1, 0 off; runs after AA
    // Color grading between AA and sharpening; off when bGrade is false. afGrade: contrast, saturation (1 neutral),
    // vibrance, temperature, tint (-1..1, 0 neutral), lift (0 neutral), gamma, gain (1 neutral).
    bool bGrade;
    float afGrade[8];
    // Optional LUT strip in RGBA8 rows, iLutSize^2 wide and iLutSize high (ReShade layout); re-uploaded when
    // uiLutVersion changes; null for none.
    const unsigned char* pLutRGBA;
    int iLutSize;
    unsigned uiLutVersion;
    float fLutAmount;   // 0..1
    // Lens effects, last in the stage; all 0 skips the pass. Each 0..1; the vignette radius 0..1 moves its start.
    float fVignette, fVignetteRadius, fGrain, fChromatic;
    // Depth of field (add-depth-of-field, refine-dof-auto-focus), right after AA; off when bDof is false. It reads the
    // depth pyramid's linear depth (BuildDepthPyramid this frame) and, when CaptureFirstPersonMask ran this frame, the
    // first person mask: those pixels stay sharp. The backend keeps the focus (a 2x1 state image): fDofTarget (view
    // depth) when above 0, else a centre-weighted area of the depth, else (the sky) far away; eased over fDofDeltaTime
    // seconds. fDofTarget is the dialogue speaker when bDofTargetDialogue (followed directly), else the crosshair's
    // activation point (deadband and dwell, as the centre area; used only where the centre area shows that depth).
    // The blur is the eye model: fDofAperture (1 = a 4 mm pupil) times |1/z - 1/focus| in diopters, scaled to pixels
    // by fDofProjY (the world projection's vertical scale); fDofDialogueWeight 0..1 mixes it toward the dialogue look
    // (only what is behind the focus blurs, full at the focus x (1 + fDofDialogueRange)). fDofStrength 0..1 scales the
    // largest blur radius, fDofMotionFade 0..1 fades it (turning or running); bDofHold freezes the focus (fast turn).
    // iDofDebug: 0 off, 1 the linear depth as the stage reads it, 2 the first person mask, 3 the blur amount (far
    // blue, near orange), 4 the focus state read back into g_afDofTrace (a few frames late).
    // fDofIgnoreNear..fDofIgnoreFar (view depth; both 0 for none): the third person player's depth along the view,
    // left out of the centre area so the focus lies past the player (all of it inside: the focus stays where it is).
    bool bDof;
    float fDofStrength;
    int iDofDebug;
    float fDofTarget, fDofDialogueRange, fDofDeltaTime;
    float fDofAperture, fDofProjY, fDofDialogueWeight, fDofMotionFade;
    float fDofIgnoreNear, fDofIgnoreFar;
    bool bDofTargetDialogue, bDofHold;
};

// What the last post stage did, for the debug overlay (set by the render thread).
extern const char* volatile g_pPostProcessStatus;
// What the last depth of field pass did ("off", "running" or why it was skipped), set by the render thread.
extern const char* volatile g_pDofStatus;
// Auto focus trace (iDofDebug 4), set by the render thread: the focus state (focus and candidate as view depth in
// world units, candidate time in seconds, 1 while settling on a new focus), then the centre area's target, the
// 9-sample median of add-depth-of-field, the frame's target (view depth) and the area's weight share on the world;
// and a count that grows with each update.
extern volatile float g_afDofTrace[8];
extern volatile unsigned g_uiDofTraceCount;

struct TonemapParams
{
    int iMode;          // 1 ACES (Narkowicz fit), 2 AgX (default look)
    float fExposure;    // linear multiplier (2^stops)
    float fWhite;       // the game's HDR value (1 = its old clip point) that maps to white, 2-6
};
extern const char* volatile g_pTonemapStatus;

struct BloomParams
{
    float fIntensity;   // multiplier on the glow, 1 = the energy of the bright pass
    float fThreshold;   // extra soft-knee threshold on top of the game's bright pass, 0 = none
    float fScatter;     // 0..1, how much each level takes from the wider one below it (larger = wider glow)
};
extern const char* volatile g_pBloomStatus;

// The kind of GPU the device runs on, for the first-start quality preset (PlayerOptions); set when the device is
// chosen.
enum GpuClass
{
    GPU_UNKNOWN,
    GPU_INTEGRATED,  // VkPhysicalDeviceType INTEGRATED (not Apple), or a virtual or CPU device
    GPU_DISCRETE,
    GPU_APPLE,  // Apple silicon (MoltenVK)
    GPU_STEAMDECK  // the Deck's APU (AMD Custom GPU 0405/0932), or SteamDeck=1 in the environment
};
extern int g_iGpuClass;

// What the last ambient occlusion pass did, for the debug overlay (set by the render thread).
extern const char* volatile g_pAmbientOcclusionStatus;

// The camera's D3D projection (row vectors: clip = view * P) and the effect's settings, in world units.
struct AmbientOcclusionParams
{
    float fP00, fP11, fP20, fP21, fP22, fP32;
    float fRadius;       // sample radius
    float fIntensity;    // 1 = default strength
    float fFadeStart;    // view depth where the effect starts to fade out
    float fFadeEnd;      // view depth past which it is gone
    int iQuality;        // 0 low, 1 medium, 2 high (slices per pixel and steps per slice)
    bool bDebug;         // write the occlusion itself instead of darkening the scene
};

// What the last contact shadow pass did, for the debug overlay (set by the render thread).
extern const char* volatile g_pContactShadowStatus;

// Contact shadows: short screen-space shadows toward the sun (FrameParams::afSunDir), Bend Studio's algorithm.
struct ContactShadowParams
{
    float fStrength;     // 0..1, how much of the lit colour a full shadow removes (already scaled by the sun's share)
    float fSetting;      // 0..1, the same without the sun's share: pixels with a sun shadow record carry their own
    int iLength;         // shadow length in pixels (samples per pixel)
    float fThickness;    // assumed thickness of each depth sample, a fraction of the depth left to the far plane
    bool bDebug;         // write the shadow term itself instead of darkening the scene
};

// What the last height fog pass did, for the debug overlay (set by the render thread).
extern const char* volatile g_pHeightFogStatus;

// Height fog: density a * exp(-b * (z - base)) along each view ray, coloured by the weather's fog colour.
struct HeightFogParams
{
    float fDensity;      // a: extinction at the base height, per world unit (already scaled by hour and setting)
    float fFalloff;      // b: per world unit of height
    float fBaseHeight;   // world z where the density is a
    float fSkyShare;  // 0..1: scales the optical depth of sky pixels (0: the sky is left alone)
};

// What the sun shadow receivers last did, for the debug overlay (set by the render thread).
extern const char* volatile g_pSunShadowStatus;

// Sun shadow receivers: the cascades the engine rendered from the sun (orthographic depth maps) and how the
// replacement lighting shaders sample them. Only the sun's term is shadowed.
enum : int { kMaxSunCascades = 4 };
struct SunShadowParams
{
    int iCascades;                      // 0: receivers unshadowed (outside the world draw, interiors, quality 0)
    Surface* apDepth[kMaxSunCascades];  // the cascades' depth buffers: depth 0 (toward the sun) .. 1, linear (ortho)
    // Camera view space (the world camera, D3D row vectors, see FrameParams) to each cascade's clip space: x and y
    // -1..1 across the map (NDC +y is the map's top row), z the depth buffer's value.
    float aafViewToShadow[kMaxSunCascades][16];
    float afSplitFar[kMaxSunCascades];  // view depth where each cascade ends (the last one: the shadow distance)
    float afTexelWorld[kMaxSunCascades];// world units per texel of each cascade
    float afDepthRange[kMaxSunCascades];// world units the depth 0..1 of each cascade spans
    float fP00, fP11, fP20, fP21, fP22, fP32; // the world camera's D3D projection
    float fSoftness;     // filter radius in texels of cascade 0 (further cascades keep its world size where they can)
    float fFade;         // 0..1 share of the last cascade over which shadows fade out at the shadow distance
    float fStrength;     // 0..1: the shadow's strength (daylight: rises through sunrise, falls through sunset)
    int iPcss;           // 1: contact-hardening (PCSS) filter in cascade 0
    int iDebug;          // 1: tint the receivers by cascade
};

// Point-light shadows (VkPointShadows.cpp): a depth-only atlas with one row of six cube faces per shadowed light,
// rendered by the engine (render mode 5) between BeginPointShadowFace and EndPointShadowFace. The replacement lighting
// shaders shadow each point light's own term by the row its light slot names (SetPointShadowSlot).
enum : int { kMaxPointShadowLights = 12, kPointShadowBorder = 6 };
struct PointShadowLight
{
    float afPosView[3];     // the light's position in the world camera's view space
    float fRadius;          // its radius (world units): no lookup beyond it
    float fP22, fP32;       // its faces' D3D projection depth terms: depth = P22 + P32 / distance along the face
    float fTanHalf;         // tan of the faces' half field of view (over 1: the border texels overlap)
    float fStrength;        // 0..1: the shadow's strength (budget fade times the sun's outshine); 0: unshadowed
    // World camera view space to each face's clip space (D3D row vectors), faces +X, -X, +Y, -Y, +Z, -Z (world axes).
    float aafViewToFace[6][16];
};
struct PointShadowParams
{
    int iLights;            // rows in use (0: receivers unshadowed)
    int iFaceSize, iRows;   // the atlas layout as last set
    PointShadowLight akLight[kMaxPointShadowLights];  // by atlas row
    float afViewToWorld[3][4];   // rows of the world camera's view-to-world rotation
    float fP00, fP11, fP20, fP21, fP22, fP32;   // the world camera's D3D projection
    float fSoftness;        // PCF radius in texels (1 = one texel), PCSS light size scale on Ultra
    int iPcss;              // 1: contact-hardening filter (Ultra)
    int iDebug;             // 1: tint the shadowed lights' light by row
};

// What the last volumetric lighting pass did, for the debug overlay (set by the render thread).
extern const char* volatile g_pVolumetricStatus;

// Volumetric lighting (VkVolumetric.cpp): a froxel volume of the air in front of the camera, lit by the sun through
// this frame's cascades, applied at the height fog point.
struct VolumetricParams
{
    int iQuality;           // 1..3: the grid (Medium 96 wide x 32 slices, High 128 x 48, Ultra 160 x 64)
    SunShadowParams kSun;   // the cascades of this frame's world draw (iCascades 0: the sun is unshadowed)
    float fExtinction;      // the medium's extinction at the base height (per world unit), height fog model
    float fFalloff;         // per world unit of height
    float fBaseHeight;      // world z where the layer's extinction is fExtinction
    float fHaze;            // extinction everywhere (per world unit)
    float fScattering;      // multiplies the sun's colour
    float fAnisotropy;      // Henyey-Greenstein g (0 isotropic, toward 1 forward)
    float fFar;             // the volume's far end (view depth, world units)
    float fFogNear, fFogFar;   // the game's linear fog (the hand-over); huge when there is none
    float fSkyShare;  // 0..1: scales the optical depth of sky pixels (0: the sky is left alone; 0 indoors)
    // Light of the air (palette lock): lit air converges to afAmbientAir + fSunShare x (the fog colour shaped by the
    // phase, sun-coloured toward the sun); shadowed air to afAmbientAir. Exteriors split the fog colour by the ratio
    // of the flat ambient to the sunlight, the ambient share in the sky ambient's colour (its SH's mean); interiors
    // take the cell's ambient and no sun (fSunShare 0).
    float afAmbientAir[3];
    float fSunShare;
    // Point lights in the air (Ultra; unshadowed): camera-relative position and radius, colour (diffuse x dimmer).
    enum { kMaxLights = 8 };
    int iLights;
    float afLights[kMaxLights][8];   // x, y, z, radius, r, g, b, unused
    float fLocalLights;              // strength of the point lights' term
    int iTemporal;          // 1: jittered inject blended with the reprojected history; 0: each frame alone
    int iDebug;             // 1: the in-scattered light alone; 2: one slice of the inject volume (with history:
                            // the blended one)
    int iDebugSlice;
};

// What the last sun shaft pass did, for the debug overlay (set by the render thread).
extern const char* volatile g_pSunShaftStatus;

// Screen-space sun shafts (VkSunShafts.cpp): a radial blur from the sun's screen position over the sky pixels of the
// world depth, added to the scene at the ambient occlusion point (before HDR). The backend projects FrameParams'
// afSunDiscDir and fades the shafts as the sun leaves the screen or nears the horizon; it records nothing when the
// sun is not visible.
struct SunShaftParams
{
    float fIntensity;   // > 0; multiplies the sun's colour
    float fLength;      // 0..1: how far toward the sun each pixel gathers (share of the distance to it)
    int iSamples;       // per blur pass (two passes: iSamples^2 effective)
    int iDebug;         // 1: the shafts alone over black, with a dot at the sun's position
};

// What the last screen-space reflection pass did, for the debug overlay (set by the render thread).
extern const char* volatile g_pReflectionStatus;

// Screen-space reflections on water (VkSSR.cpp), written into the water's own reflection texture. Sent by the first
// reflective water draw of the world draw (WaterShader), when the opaque scene is in the colour and depth targets and
// the water is not: the backend intersects every pixel's view ray with the water plane (the plane the game's planar
// reflection was rendered for), marches the reflected ray through a depth min chain at half resolution with the
// water's normal straight up (world z), and writes what it hits into the reflection texture, faded toward the screen's
// edges and for rays that turn back toward the camera. The water shader then samples it as the game's reflection, with
// its waves, Fresnel term, tint and fog; where a ray leaves the screen or hits nothing, the game's reflection stays.
// Interior water samples a fixed cube map instead, which is not written: there the march runs at the same point
// (kReflectMarch) and a second call after the world draw (kReflectComposite) blends its hits over the water pixels
// (where the depth lies on the water plane) by the game's Fresnel term.
enum ReflectionMode
{
    kReflectWrite = 0,      // march and write the hits into pTarget
    kReflectMarch = 1,      // march only, for a kReflectComposite later in the frame
    kReflectComposite = 2,  // blend this frame's kReflectMarch over the water pixels of the bound target
};
struct ReflectionParams
{
    int iMode;            // ReflectionMode; kReflectComposite reads only fIntensity and iDebug
    float fIntensity;     // 0..3: multiplies the hit confidence (the share of the game's reflection replaced, capped at 1)
    int iQuality;         // 1..3: march iterations (Low 32, Medium 64, High 128)
    int iDebug;           // 1: tint where the water plane is in view; 2: the hits alone (black where a ray missed);
                          // 3: the march (red: iterations used, green: share of the ray marched, blue: a hit)
    Texture* pTarget;     // the reflection texture (D3D layout: the water samples it at 0.5 * NDC + 0.5, v up)
    float afView[16];     // the world camera's view and projection (FrameParams conventions)
    float afProj[16];
    float fPlaneHeight;   // the water plane's world z minus the camera's (negative: the camera is above it)
    float fFresnel;       // the water's Fresnel F0 (WaterShader::fFresnelAmount), for kReflectComposite
};

// Replacement shader classes (bit c - 1 of SetReplacementShaders' mask).
enum ReplacementClass
{
    kReplaceSLS = 1,  // ShadowLightShader exterior first pass (SLS2xxx: ambient, sun, texture)
    kReplaceLand = 2,  // terrain: land.p first pass and texture layers, landlighting.p additive passes
    kReplaceWater = 3,  // water surface: water.p with the wave normal map (WATER000, WATER001, WATER007)
    kReplaceParallax = 4,  // ParallaxShader (PAR2xxx: the ADTS, AD, DiffusePt and Specular families with PARALLAX)
    kReplaceSkin = 5,  // SkinShader (SKIN2xxx, FaceGen heads), HairShader (HAIR2xxx) and the eyes (EnvMap EYE)
    kReplaceVegetation = 6,  // tall grass (GRASS2xxx), distant LOD (DISTLOD2001) and SpeedTree leaves and fronds
    kReplaceClassCount = 6,
};
// Replacement shaders for the debug overlay: how many are registered and built, and the comparison counters
// (set by the render thread; the counters are those of the last frame the comparison mode drew).
struct ReplacementStatus
{
    uint32_t uiRegistered, uiBuilt, uiFailed;
    uint64_t uiPixels;        // comparison: replaced pixels drawn
    uint64_t auiOver[4];      // pixels whose largest channel difference exceeds 1/4096, 1/1024, 1/256, 1/64
    float fMaxDiff;           // largest channel difference (linear, before fog)
    // Comparison: pixels each class shaded in the last frame per pixel of the swap chain (overdraw and layer passes
    // can take it over 1), index class - 1.
    float afShaded[kReplaceClassCount];
};
extern ReplacementStatus g_kReplacementStatus;

// One frame's camera, sun and weather data, filled by Main::DrawWorld from the world camera, the renderer and the
// sky once the world is drawn (SetFrameParams).
//
// Conventions (as the engine has them; the backend's Vulkan viewport flip is applied where it already is, so these
// stay D3D9-shaped):
// - Matrices are row-major with row vectors, as D3D9: clip = float4(p, 1) * M. View space is left-handed: +x right,
//   +y up, +z forward (view depth). Clip depth is D3D's 0 (near) .. 1 (far), not reversed.
// - The engine renders camera-relative (NiRenderer::PosAdjust): the view matrix holds only the camera's rotation, and
//   a "world" position given to these matrices is relative to the camera, p - afCameraPos. Absolute world positions
//   are afCameraPos + p.
// - afPrevViewProj is the previous world frame's view-projection, re-based on this frame's camera: it takes the same
//   camera-relative p as afViewProj, so reprojection is p * afPrevViewProj.
// - Screen y: NDC +1 is the top row of the image (row 0), as in D3D9.
// - World axes: z up (Gamebryo). Directions are unit vectors in world space.
// - Colours are the engine's linear 0..1 floats (weather colours are bytes / 255).
struct FrameParams
{
    float afView[16], afProj[16], afViewProj[16];
    float afInvView[16], afInvProj[16], afInvViewProj[16];
    float afPrevViewProj[16];
    float afCameraPos[3];   // world units
    float fNear, fFar;      // the projection's near and far planes (view depth)
    // Toward the sun light the shaders use (the sky's directional light; in interiors the cell's directional light).
    float afSunDir[3];
    // Toward the visible sun disc (exteriors). It follows the same arc as afSunDir in azimuth but not in height:
    // with the default fSunZExtreme the light stays ~14 degrees up [estimate, from the Sun::Update formula] while the
    // disc sets. Equal to afSunDir without a disc.
    float afSunDiscDir[3];
    float afSunColor[3];    // the light's diffuse colour (weather SUNLIGHT; in interiors the cell's directional colour)
    float fSunIntensity;    // the light's dimmer (multiplies afSunColor in the engine's lighting)
    // Weather colours as Sky::UpdateColors blended them for this hour and transition (in interiors: the cell's
    // lighting colours, Sky mode 1).
    float afSkyUpper[3], afSkyLower[3], afHorizon[3], afAmbient[3], afFog[3];
    float fFogNear, fFogFar;   // Sky::UpdateFog distances (world units)
    float fGameHour;           // 0..24
    float fWaterHeight;        // world z of the water the camera's cell has; -FLT_MAX when it has none
    bool bInterior;            // the player is in an interior cell
    uint32_t uiFrame;          // counts SetFrameParams calls
};

// Debug views drawn over the back buffer by DrawDebugView; everything off means no work.
struct DebugViewParams
{
    // Depth pyramid: 0 off, 1 linear depth, 2 minimum, 3 maximum; iPyramidLevel the level of the min/max chain
    // (0 = half resolution). Needs BuildDepthPyramid this frame.
    int iPyramid;
    int iPyramidLevel;
    // Frame data: a row of the weather colour swatches (sky upper, sky lower, horizon, ambient, fog, sun) and markers
    // where afSunDir (yellow ring) and afSunDiscDir (cyan ring) project on screen.
    bool bFrameData;
    // Sky ambient: two spheres under the swatches, lit by the flat ambient (left) and by the sky ambient (right), seen
    // from the south (z up), exposed so the flat ambient is mid grey. 1: the sky ambient as the shaders light with
    // it; 2: exaggerated (strength 1, no floor, the difference to the flat ambient times 4). Needs SetSkyAmbient.
    int iSkyAmbient;
    // Render probes: a probe buffer full screen (DevTools/Probes.cpp kViewNames; 0 off). Needs probe mode.
    int iProbeView;
};

// Sky ambient: ambient light that depends on which way a surface faces, from the weather colours of FrameParams.
// The engine fills it with BuildSkyAmbient each frame. F(n) = sum over i of afSH[i] * Y_i(n), for a unit world
// direction n (z up) and the real spherical harmonics Y_0..Y_8, is the irradiance of a sky of the weather's colours
// (the cosine convolution applied) divided by its mean luminance over all directions, so its mean luminance is 1.
// A shader with the flat ambient colour `flat` lights with max(flat, mix(flat, luma(flat) * F(n), fStrength)) per
// channel: the sky sets the colour and the direction, the flat ambient the level and the floor.
//
// The water surface style (improve-water-shading): the replacement water shaders (kReplaceWater) shade the surface in
// style 0 exactly as the originals; 1 multi-scale and 2 hex tiling break up the repeating wave pattern, add a sun
// glint and a shore foam line. Sent once per world frame; the wind comes from the current water type.
struct WaterParams
{
    int iStyle;  // 0 the original, 1 multi-scale, 2 hex tiling
    float fWindVelocity;  // the water type's wind velocity (WATR, as the FFT spectrum takes it)
    float fWindDirection;  // the water type's wind direction, degrees
    // The depth map's value at the waterline: the terrain writes (water height + 50 - terrain height) / uDepthRange
    // (TESWater.cpp, fWaterDepth), so 50 / uDepthRange.
    float fDepthWaterline;
    float afTune[12];  // style tuning (VkWater.cpp, WaterBlock)
    int iFoamStyle;  // 0 off, 1 soft line, 2 edge, 3 lace, 4 lapping (styles 1 and 2 only)
    float fTime;  // seconds, wrapping, for the foam's motion
    float afFoamTune[12];  // foam tuning (VkWater.cpp, WaterBlock)
    float fObjectFoam;  // foam width around objects (world units along the view ray); 0 none
};

// Receivers (the replacement SLS and terrain first-pass shaders) take the world normal from the depth: the view-space
// position from gl_FragCoord, the draw's viewport and the projection below, its screen derivatives crossed (flat per
// triangle), turned into the world by afViewToWorld. bOn is set around the world draw only, where that camera holds;
// elsewhere (and at strength 0) they light with the flat ambient, exactly as the originals.
struct SkyAmbientParams
{
    float afSH[9][4];         // rgb per coefficient (a unused)
    float afViewToWorld[3][4];// rows: world_i = dot(row i, view-space direction) (the view's rotation, transposed)
    float fP00, fP11, fP20, fP21, fP22, fP32;  // the world camera's D3D projection
    float fStrength;          // 0..1; 0 the original flat ambient
    float fGroundBounce;      // 0..1 as built
    // 0..1: lowers the floor from the flat ambient to (1 - c/2) of it and multiplies the variation by direction by
    // (1 + 2c); 0 the flat ambient as the floor
    float fContrast;
    int bOn;                  // receivers use it (the world draw)
    // Occlusion on the ambient term (strength > 0): the receivers multiply their ambient by the previous frame's
    // ambient occlusion, reprojected with afReproj (this camera's view space to the previous frame's clip space, D3D
    // row vectors), and mark their pixels so the occlusion pass leaves them alone. bReproj 0: no previous frame.
    // Only while the sun shadows are drawn (bSunShadows): they darken the sun's light next to objects, so without
    // them the occlusion pass keeps darkening all of the light as before.
    float afReproj[16];
    int bReproj;
    int bSunShadows;
};
// Fills afSH and fGroundBounce from FrameParams. Exteriors: the sky upper colour at the zenith, the horizon colour at
// the horizon, below it the sky lower colour mixed toward the sunlit ground by fGroundBounce, plus a lobe toward the
// sun from the sun colour. Interiors: a neutral, mild up/down gradient (the cell's ambient keeps its colour).
void BuildSkyAmbient(const FrameParams& kFrame, float fGroundBounce, SkyAmbientParams& kOut);
// F(n) (see SkyAmbientParams) for a unit world direction.
void EvalSkyAmbient(const SkyAmbientParams& k, const float* pN, float* pRGB);

// Depth pyramid (backend images, for backend effects; built by BuildDepthPyramid):
// - linear depth: R16F at half the depth buffer's size (rounded up), the view depth of the texel at (2x, 2y) of the
//   depth buffer divided by fFar (0 = camera, 1 = far plane and sky);
// - min/max chain: RG16F at the same size with a full mip chain, r the minimum and g the maximum of the same
//   normalised view depth over the 2x2 depth texels (level 0) or the 2x2 texels of the level above. Level i is
//   max(1, size >> i), a normal mip chain; where a level above has an odd size, the last row and column also take
//   its odd texel, so every texel is covered.
// It covers the whole depth buffer; the world viewport is a rectangle of it, as for the depth buffer itself.

// What the last depth pyramid and debug view did, for the debug overlay (set by the render thread).
extern const char* volatile g_pDepthPyramidStatus;

// ---- Render probes (add-render-probes; development builds) --------------------------------------------------------
// Probe mode widens the receiver tag to four channels on every world-target pass: r the sky mark and g the sun record
// as without it, b the draw ID (the index of the last draw that wrote colour there, ~0 none), a the light terms the
// receivers recorded (kProbeTerm* below). A capture copies a rectangle of the world target, its depth, the tag and the
// AO and contact-shadow terms at the world tap (before the first-person pass), and of the back buffer at the final tap
// (before the UI), plus the frame's draw table.
enum
{
    kProbeTapWorld = 0,
    kProbeTapFinal = 1
};
// The tag's a (0 for a draw without light terms): the sun visibility of its sun term in bits 0-5 (x/63), the sky
// ambient over the flat ambient in bits 6-11 (x/31.5: 0..2), point-light visibility for slots 0..2 in bits 12-15,
// 16-19, 20-23 (x/15), the cascade in bits 24-26 (7 none), and the flags below.
enum : uint32_t
{
    kProbeTermSun = 1u << 29,  // the draw has a sun term (its visibility is in the tag's g)
    kProbeTermPoint = 1u << 30,  // the draw has a shadowed point-light term
    kProbeTermSky = 1u << 31,  // the draw has a sky-ambient term
};
// One presented frame's GPU time per pass category, as VkProfile.csv writes it (bVkProfile=1 runs only).
struct ProfileRow
{
    uint64_t uiFrame = 0;  // the backend's present count
    float fGpuTotal = 0.0f;
    float afGpu[16] = {};  // ms per bucket, named by GetProfileRows' names
};
struct ProbeRequest
{
    uint32_t uiId;  // returned in the capture
    int x0, y0, x1, y1;  // back-buffer pixels, x1 and y1 exclusive
    bool bDraws;  // copy the frame's draw table too
    uint32_t uiFrames;  // captures of consecutive frames (each its own ProbeCapture), at least 1
};
// One draw of a probe frame as the backend saw it.
struct ProbeDrawInfo
{
    uint32_t uiId;
    char acPass[40];  // the innermost event label ("" without labels)
    uint32_t uiTargetW, uiTargetH, uiTargetFormat;  // render target 0 (Vulkan format)
    bool bTagPass;  // drawn on the world target with the probe tag
    uint64_t uiVSHash, uiPSHash;  // D3D9 bytecode hashes (0: fixed function)
    uint8_t ucReplClass;  // 1-based replacement class of the module drawn, 0 none
    bool bReplaced;  // drawn with the replacement module
    bool bTerms;  // the module writes light terms
    bool bBlend;
    uint8_t ucSrcBlend, ucDstBlend, ucWriteMask;
};
// One draw as the front end saw it: the geometry it belongs to (DescribeDrawSource below).
struct ProbeDrawSource
{
    char acGeometry[64];
    char acModel[96];
    char acBase[48];  // base object's editor ID
    char acName[64];  // base object's name in game (an NPC's, a creature's, an item's), empty if it has none
    uint32_t uiRef, uiBaseId;  // form IDs, 0 none
    uint32_t uiPrimitives;
    const void* pGeometry;  // only to tell draws of one geometry apart; never dereferenced after the frame
};
struct ProbeCapture
{
    uint32_t uiId = 0, uiProbeFrame = 0;
    uint32_t uiVariantsBuilt = 0;  // probe shader variants built during the frame (>0: not every draw had one yet)
    uint32_t uiVariants = 0;  // probe shader variants in total
    bool bProbeMode = false;
    int iBackW = 0, iBackH = 0;
    // World tap: the rectangle in world-target pixels.
    bool bWorld = false;
    int iWorldW = 0, iWorldH = 0, wx0 = 0, wy0 = 0, ww = 0, wh = 0;
    std::vector<float> kWorld;  // rgba per pixel
    std::vector<float> kDepth;  // device depth (D3D: 0 near, 1 far)
    bool bTag = false;
    std::vector<uint32_t> kTag;  // rgba per pixel
    bool bAO = false, bContact = false;
    std::vector<float> kAO, kContact;  // 1 = unoccluded
    // Final tap.
    bool bFinal = false;
    int fx0 = 0, fy0 = 0, fw = 0, fh = 0;
    std::vector<float> kFinal;  // rgba per pixel
    std::vector<ProbeDrawInfo> kDraws;
    uint32_t uiDrawCount = 0;
};
// What a pixel shader's bytecode (FNV-1a 64, ProbeDrawInfo::uiPSHash) is: its package entry, HLSL family and macros,
// and whether the replacement registry has a row for it (its class, and its hand-written source or "patched
// translation"). False when the shader is not in the lit-shader table or the registry.
struct PixelShaderDescription
{
    const char* pName = nullptr;
    const char* pFamily = nullptr;
    const char* pMacros = nullptr;
    bool bRow = false;
    int iClass = 0;
    const char* pSource = nullptr;
};
bool DescribePixelShader(uint64_t uiCode, PixelShaderDescription& k);
// The game's describer of a draw source (geometry pointer); set by the game, called on the game thread in probe mode.
typedef void (*ProbeDescribeFn)(const void* pGeometry, ProbeDrawSource& kOut);
void SetProbeDescriber(ProbeDescribeFn pfn);
ProbeDescribeFn GetProbeDescriber();
// Read by engine code that names draw sources: true while probe mode is on.
extern volatile bool g_bProbeMode;

// The device the renderer created (for engine code that marks passes without access to the renderer).
extern Device* g_pActiveDevice;

// Depth of field's third person mask: the player's body root while the world pass marks its draws (SetPlayerMark),
// else null. Game thread.
extern const void* g_pPlayerMarkRoot;

// Render probes: names the geometry the draws in this scope belong to (no-op outside probe mode).
struct ProbeSourceScope
{
    bool bOn;
    explicit ProbeSourceScope(const void* pGeometry) : bOn(g_bProbeMode && g_pActiveDevice)
    {
        if (bOn)
            g_pActiveDevice->SetDrawSource(pGeometry);
    }
    ~ProbeSourceScope()
    {
        if (bOn && g_pActiveDevice)
            g_pActiveDevice->SetDrawSource(nullptr);
    }
};

// A render the game makes once (the local map picture): no draw in it is left out for a pipeline still building.
struct CompleteRenderScope
{
    CompleteRenderScope()
    {
        if (g_pActiveDevice)
            g_pActiveDevice->CompleteRender(true);
    }
    ~CompleteRenderScope()
    {
        if (g_pActiveDevice)
            g_pActiveDevice->CompleteRender(false);
    }
    CompleteRenderScope(const CompleteRenderScope&) = delete;
    CompleteRenderScope& operator=(const CompleteRenderScope&) = delete;
};

struct ScopedEvent
{
    explicit ScopedEvent(const char* pName)
    {
        if (g_pActiveDevice)
            g_pActiveDevice->BeginEvent(pName);
    }
    ~ScopedEvent()
    {
        if (g_pActiveDevice)
            g_pActiveDevice->EndEvent();
    }
};

// IDirect3D9 equivalent: adapter and mode enumeration, format support queries, device creation.
class Instance : public Unknown
{
public:
    virtual Backend GetBackend() = 0;
    virtual UINT GetAdapterCount() = 0;
    virtual HRESULT GetAdapterIdentifier(UINT Adapter, DWORD Flags, D3DADAPTER_IDENTIFIER9* pIdentifier) = 0;
    virtual UINT GetAdapterModeCount(UINT Adapter, D3DFORMAT Format) = 0;
    virtual HRESULT EnumAdapterModes(UINT Adapter, D3DFORMAT Format, UINT Mode, D3DDISPLAYMODE* pMode) = 0;
    virtual HRESULT GetAdapterDisplayMode(UINT Adapter, D3DDISPLAYMODE* pMode) = 0;
    virtual HRESULT CheckDeviceType(UINT Adapter, D3DDEVTYPE DevType, D3DFORMAT AdapterFormat,
                                    D3DFORMAT BackBufferFormat, BOOL bWindowed) = 0;
    virtual HRESULT CheckDeviceFormat(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat, DWORD Usage,
                                      D3DRESOURCETYPE RType, D3DFORMAT CheckFormat) = 0;
    virtual HRESULT CheckDeviceMultiSampleType(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT SurfaceFormat,
                                               BOOL Windowed, D3DMULTISAMPLE_TYPE MultiSampleType,
                                               DWORD* pQualityLevels) = 0;
    virtual HRESULT CheckDepthStencilMatch(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat,
                                           D3DFORMAT RenderTargetFormat, D3DFORMAT DepthStencilFormat) = 0;
    virtual HRESULT GetDeviceCaps(UINT Adapter, D3DDEVTYPE DeviceType, D3DCAPS9* pCaps) = 0;
    virtual HMONITOR GetAdapterMonitor(UINT Adapter) = 0;
    virtual HRESULT CreateDevice(UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD BehaviorFlags,
                                 D3DPRESENT_PARAMETERS* pPresentationParameters,
                                 Device** ppReturnedDeviceInterface) = 0;
};

// Creates the instance for a backend; 0 if the backend is unavailable (D3D9 runtime or Vulkan loader missing,
// no suitable GPU). Logs the reason.
Instance* CreateInstance(Backend eBackend);
Instance* CreateVulkanInstance();

// The backend selected by [Display] iRenderBackend (read once at renderer creation).
Backend GetConfiguredBackend();
// [Display] bVkProfile: per-frame GPU pass timings and CPU counters to VkProfile.csv (Vulkan backend).
bool IsProfilingConfigured();

// Memory caps for backend caches and transient memory ([Display] keys, see RHIConfig.cpp). 0 = backend default.
struct Limits
{
    uint32_t uploadRingMB;     // iRHIUploadRingMB: per-frame host-visible ring (constants, UP vertices)
    uint32_t uploadRingMaxMB;  // iRHIUploadRingMaxMB: a ring that overflowed grows up to this
    uint32_t stagingMB;        // iRHIStagingMB: staging kept for texture and buffer uploads
    uint32_t stagingMaxMB;     // iRHIStagingMaxMB: staging grows up to this while streaming
    uint32_t heapBlockMB;      // iRHIHeapBlockMB: GPU memory block size (allocations are sub-allocated from blocks)
    uint32_t heapKeepMB;       // iRHIHeapKeepMB: empty blocks kept for reuse per memory type
    uint32_t shaderCacheMB;    // iRHIShaderCacheMB: on-disk compiled-shader cache; new entries stop at the cap
    uint32_t pipelineCacheMB;  // iRHIPipelineCacheMB: persisted pipeline cache; not saved above the cap
    uint32_t maxPipelines;     // iRHIMaxPipelines: in-memory pipelines; the cache is flushed when it grows past it
    uint32_t workerThreads;    // iRHIWorkerThreads: command-stream worker threads (0 = record on the engine thread)
    uint32_t queueDepth;       // iRHIQueueDepth: frames the engine thread may run ahead of the worker
    uint32_t uploadQueue;      // iRHIUploadQueue: 0 auto, 1 graphics queue only (one queue family), 2 no upload stream
};
Limits GetConfiguredLimits();
// [Display] iShaderNoticeMs (default 250): a world frame waiting longer for render-thread compiles shows the
// "Preparing shaders..." notice; 0 off.
int ShaderNoticeMs();
// The engine, once a frame: whether the world is on screen without a menu over it (the notice shows only then).
void SetShaderNoticeAllowed(bool bAllowed);
// [Display] bAsyncPipelines (default 1): in the world a draw whose pipeline needs a full build is left out while the
// pipeline builds in the background, instead of holding the frame (openspec: shader-preparation).
bool AsyncPipelines();

// A screenshot's crop (back-buffer pixels, x1/y1 exclusive; x1 == 0: the whole image) and scale (a box filter down,
// 1 = as is), applied before the PNG is written.
struct ShotRegion
{
    int x0, y0, x1, y1;
    float fScale;
};
// Asks the device to write the next presented frame (the back buffer just before Present, so without the debug
// overlay) to a PNG/BMP file.
void RequestScreenshot(const char* pPath, const ShotRegion* pRegion = 0);
// Backends: returns the pending screenshot path and clears the request, or 0; *pRegion gets its crop and scale.
const char* TakeScreenshotRequest(ShotRegion* pRegion = 0);
// Backends: a requested screenshot was written (abOk) or failed, at this size.
void ScreenshotWritten(bool abOk, int aiWidth, int aiHeight);
// A shader reload's outcome (Device::ReloadShaders): the changed files, the passes let go, the replacements rebuilt,
// the time, and the changed files that need a restart. Compile errors come later, as the passes build again
// (devtools events of type shader).
struct ShaderReloadReport
{
    uint32_t uiFiles, uiPasses, uiReplacements;
    float fMs;
    char acFiles[512];
    char acRestart[256];
};
void ShaderReloadDone(const ShaderReloadReport& akReport);
uint32_t ShaderReloadsDone(ShaderReloadReport* apReport);
// Counts the screenshots written or failed; the last one's result and size. For vibctl's shot.
uint32_t ScreenshotsDone(bool* apOk, int* apWidth, int* apHeight);

// Vsync in every window mode (D3D9 presented windowed immediately): 1 on, 0 off, -1 the device parameters.
void SetVSync(int aiVSync);
// The setting above and a counter that changes with it.
int GetVSync(uint32_t* apuiSerial);
// Anisotropy for mipmapped linear samplers: 0 or 1 off, else the sample count.
void SetAnisotropy(int aiSamples);
int GetAnisotropy();
// Back buffer format override (0: the device parameters'), read at device creation and Reset.
void SetBackBufferFormat(DWORD auiFormat);
DWORD GetBackBufferFormat();

// Starts the sampling profiler on the calling thread when RHI_PROFILE=1 (writes RHIProfile.txt at exit).
void StartProfilerForCurrentThread();

// Appends a line to RHI.log in the working folder (and the debugger output).
void Log(const char* pFormat, ...);

// Renderer totals since the previous call, for the stats overlay.
struct FrameStats
{
    double fFenceMs = 0, fPresentMs = 0;   // waiting on the GPU, in vkQueuePresentKHR
    uint32_t uiFrames = 0, uiDraws = 0, uiPipelines = 0;
    uint64_t uiDeviceBytes = 0;   // VkDeviceMemory held
    uint32_t uiPasses = 0, uiTransitions = 0;   // render passes begun, image layout transitions
    double fGpuMs = 0;   // GPU timestamps, frames measured (frame profiler on, VK_RHI_PROFILE=1)
    uint32_t uiGpuFrames = 0;
};
FrameStats TakeFrameStats();
// Running totals for controllers that must not reset the overlay's figures: presents, and GPU fence waits in ms.
void GetFrameTotals(uint64_t& auiPresents, double& afGpuWaitMs);
// The boot screen (openspec: loading-screen) the renderer shows from device creation until the game's first frame.
// BootStep names the current start-up step (a string that stays valid), with a count when it has one (total 0: none);
// any thread may call it. SetBootFont hands the renderer the launcher's fonts (TTF data that stays valid), before the
// device is created; without them it uses Dear ImGui's built-in font.
enum BootFontKind
{
    BOOT_FONT_TITLE,
    BOOT_FONT_BODY,
    BOOT_FONT_ITALIC,
    BOOT_FONT_COUNT
};
void SetBootFont(BootFontKind eKind, const void* pData, int iSize);
void BootStep(const char* pStep, uint32_t uiDone = 0, uint32_t uiTotal = 0);
// The game is ready to show its own frames (its idle loop starts): the boot screen ends at the next Present. Until
// then the game's presents are submitted but not shown.
void BootDone();
// The next Present is a frame the player should see during start-up (an intro movie frame, a static screen): it is
// shown, and the boot screen fills in only where no such frame came for 250 ms.
void BootShowNextFrame();
// Before the device is created: a release's version, which names its pipeline cache file (pipelines-<tag>.bin) so it
// never reads another build's cache; empty (development builds) keeps pipelines.bin.
void SetCacheTag(const char* pTag);
// After WinMain: saves the pipeline cache and destroys the device and instance the game never releases.
void ShutdownForExit();

}  // namespace rhi
