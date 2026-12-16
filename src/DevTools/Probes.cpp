// Render probes (add-render-probes): the renderer's intermediate values as numbers, per pixel, region, line and over
// frames, and the draw behind a pixel (README "Live control", "Render probes"). The backend side is
// RHI/Vulkan/VkProbes.cpp; RHI.h "Render probes" has the buffers and the tag's packing.
//
// Every query asks the backend for a capture of a rectangle (RequestProbe) and stays pending until one arrives from a
// frame drawn with probe mode complete: no probe shader variant built during it and the world tap taken. The first
// query turns probe mode on; it stays on until `probe off`.
#include "DevTools/DevTools.h"
#include "DevTools/Channel.h"
#include "DevTools/World.h"

#include "TESShared/ModelLoader.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectREFR.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "RHI/RHI.h"

#include <algorithm>
#include <map>
#include <math.h>
#include <memory>
#include <stdio.h>
#include <string.h>
#include <string>
#include <utility>
#include <vector>

// Main.cpp: the last frame's camera and fog, and the height fog it applied.
bool GetProbeFrameData(rhi::FrameParams& arFrame, rhi::HeightFogParams& arHeightFog, bool& arHeightFogOn);

namespace devtools
{
namespace
{
const char* const kClassNames[] = {"", "SLS", "Land", "Water", "Parallax", "Skin", "Vegetation"};
const double kTimeout = 30.0;

double Round(double v, double s = 10000.0) { return floor(v * s + 0.5) / s; }

std::string Hex64(uint64_t v)
{
    char ac[20];
    snprintf(ac, sizeof(ac), "%016llx", (unsigned long long)v);
    return ac;
}

std::string Hex32(uint32_t v)
{
    char ac[12];
    snprintf(ac, sizeof(ac), "%08X", v);
    return ac;
}

// ---- draw sources (game thread, called by the backend's front end in probe mode) ------------------------------------
void Describe(const void* apGeometry, rhi::ProbeDrawSource& k)
{
    NiAVObject* pObj = (NiAVObject*)apGeometry;
    const char* pName = pObj->GetName();
    snprintf(k.acGeometry, sizeof(k.acGeometry), "%s", pName ? pName : "");
    TESObjectREFR* pRef = TESObjectREFR::FindReferenceFor3D(pObj);
    if (!pRef)
        return;
    k.uiRef = pRef->GetFormID();
    TESBoundObject* pBase = pRef->GetObjectReference();
    if (!pBase)
        return;
    k.uiBaseId = pBase->GetFormID();
    const char* pEditor = pBase->GetFormEditorID();
    snprintf(k.acBase, sizeof(k.acBase), "%s", pEditor ? pEditor : "");
    const char* pFull = TESFullName::GetFullName(pBase);
    snprintf(k.acName, sizeof(k.acName), "%s", pFull ? pFull : "");
    TESModel* pModel = pModelLoader ? pModelLoader->GetModelForBoundObject(pBase, pRef) : nullptr;
    const char* pPath = pModel ? pModel->GetModel() : nullptr;
    snprintf(k.acModel, sizeof(k.acModel), "%s", pPath ? pPath : "");
}

bool MsaaOn()
{
    Setting* p = SettingT<INISettingCollection>::stCollection.GetPtr("iMultiSample:Display");
    return p && p->uValue.i > 0;
}

// ---- captures -------------------------------------------------------------------------------------------------------
struct Rect
{
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
};

struct Pending
{
    rhi::ProbeRequest kRequest = {};
    bool bTurnedOn = false;
    std::vector<rhi::ProbeCapture> kFrames;  // with kEach: the first frame only (for the header)
    uint32_t uiWanted = 1, uiGot = 0;
    int iRetries = 0;
    std::function<void(const rhi::ProbeCapture&)> kEach;  // streamed: called per frame, which is then dropped
};
uint32_t s_uiNextId = 1;

typedef std::function<CommandStatus(Command&, Pending&)> DoneFn;

void Send(Pending& p)
{
    p.kRequest.uiId = s_uiNextId++;
    p.kRequest.uiFrames = p.uiWanted;
    p.kFrames.clear();
    p.uiGot = 0;
    rhi::g_pActiveDevice->RequestProbe(p.kRequest);
}

// Turns probe mode on where needed, asks for the rectangle and calls kDone with the frames once they are complete.
// kEach (optional) streams the frames: each is handed to it as it arrives and only the first is kept, so many frames of
// a large rectangle need not be held at once.
CommandStatus Capture(Command& c, const Rect& r, bool bDraws, uint32_t uiFrames, const DoneFn& kDone,
                      std::function<void(const rhi::ProbeCapture&)> kEach = nullptr)
{
    if (!rhi::g_pActiveDevice)
        return c.Fail("no renderer", "state");
    if (MsaaOn())
        return c.Fail("probes need MSAA off (iMultiSample 0)", "state");
    std::shared_ptr<Pending> p(new Pending);
    if (!rhi::g_bProbeMode)
    {
        SetProbeMode(true);
        p->bTurnedOn = true;
    }
    p->kRequest.x0 = r.x0, p->kRequest.y0 = r.y0, p->kRequest.x1 = r.x1, p->kRequest.y1 = r.y1;
    p->kRequest.bDraws = bDraws;
    p->uiWanted = std::max(1u, uiFrames);
    p->kEach = std::move(kEach);
    Send(*p);
    c.kPoll = [p, kDone](Command& c) {
        rhi::ProbeCapture k;
        while (rhi::g_pActiveDevice->TakeProbeCapture(p->kRequest.uiId, k))
        {
            // A frame that built probe variants (some draws had none yet) or had no world tap: ask again.
            if (k.uiVariantsBuilt > 0 || !k.bWorld)
            {
                if (Now() - c.fStarted > kTimeout)
                    return c.Fail(k.bWorld ? "probe variants still building after 30 s"
                                           : "no world frame was drawn in 30 s (menu or loading?)",
                                  "timeout");
                p->iRetries++;
                Send(*p);
                return CMD_PENDING;
            }
            if (p->kEach)
                p->kEach(k);
            if (!p->kEach || p->kFrames.empty())
                p->kFrames.push_back(std::move(k));
            if (++p->uiGot >= p->uiWanted)
                return kDone(c, *p);
        }
        if (Now() - c.fStarted > kTimeout + p->uiWanted / 10.0)
            return c.Fail("no probe capture in 30 s", "timeout");
        return CMD_PENDING;
    };
    return CMD_PENDING;
}

// ---- a pixel's values -----------------------------------------------------------------------------------------------
struct FrameData
{
    bool bOk = false;
    rhi::FrameParams f;
    rhi::HeightFogParams h;
    bool bHeightFog = false;
};

FrameData GetFrameData()
{
    FrameData d;
    d.bOk = GetProbeFrameData(d.f, d.h, d.bHeightFog);
    return d;
}

// v (row vector, w = 1) times a D3D row-major 4x4.
void MulRow(const float* v, const float* m, float* o)
{
    for (int c = 0; c < 4; c++)
        o[c] = v[0] * m[c] + v[1] * m[4 + c] + v[2] * m[8 + c] + v[3] * m[12 + c];
}

struct Pixel
{
    bool bWorld = false, bFinal = false, bDepth = false, bSky = false, bAO = false, bContact = false, bTag = false;
    float afWorld[4] = {}, afFinal[4] = {};
    float fViewZ = 0.0f, fDistance = 0.0f, fWorldZ = 0.0f;
    float fAO = 1.0f, fContact = 1.0f;
    uint32_t auiTag[4] = {~0u, ~0u, ~0u, 0};
    float fFogEngine = 0.0f, fFogHeight = 0.0f;
    bool bFog = false, bHeightFog = false;
};

float Luma(const float* c) { return 0.2126f * c[0] + 0.7152f * c[1] + 0.0722f * c[2]; }

// The values at back-buffer pixel (x, y) of a capture (false: outside it).
bool PixelAt(const rhi::ProbeCapture& k, const FrameData& d, int x, int y, Pixel& p)
{
    p = Pixel();
    bool bAny = false;
    if (k.bWorld && k.iBackW > 0 && k.iBackH > 0)
    {
        int wx = (int)((x + 0.5) * k.iWorldW / k.iBackW), wy = (int)((y + 0.5) * k.iWorldH / k.iBackH);
        int lx = wx - k.wx0, ly = wy - k.wy0;
        if (lx >= 0 && ly >= 0 && lx < k.ww && ly < k.wh)
        {
            bAny = true;
            size_t i = (size_t)ly * k.ww + lx;
            p.bWorld = true;
            memcpy(p.afWorld, &k.kWorld[i * 4], 16);
            if (!k.kDepth.empty())
            {
                float z = k.kDepth[i];
                p.bSky = z >= 0.999999f;
                if (d.bOk && !p.bSky)
                {
                    float ndc[4] = {(wx + 0.5f) / k.iWorldW * 2.0f - 1.0f, 1.0f - (wy + 0.5f) / k.iWorldH * 2.0f, z,
                                    1.0f};
                    float v[4], w[4];
                    MulRow(ndc, d.f.afInvProj, v);
                    if (fabsf(v[3]) > 1e-12f)
                    {
                        for (int c = 0; c < 3; c++)
                            v[c] /= v[3];
                        v[3] = 1.0f;
                        p.bDepth = true;
                        p.fViewZ = v[2];
                        p.fDistance = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
                        MulRow(v, d.f.afInvView, w);
                        p.fWorldZ = w[2];
                        // Engine fog (linear in distance) and height fog (hf_fragment.glsl's closed form).
                        p.bFog = true;
                        float fRange = std::max(d.f.fFogFar - d.f.fFogNear, 1.0f);
                        p.fFogEngine = std::min(1.0f, std::max(0.0f, (p.fDistance - d.f.fFogNear) / fRange));
                        if (d.bHeightFog)
                        {
                            float b = d.h.fFalloff;
                            float h0 = std::min(80.0f, std::max(-20.0f, b * (d.f.afCameraPos[2] - d.h.fBaseHeight)));
                            float dz = w[2] - d.f.afCameraPos[2];
                            float xx = std::max(b * dz, -40.0f);
                            float g = fabsf(xx) < 1e-4f ? 1.0f - 0.5f * xx : (1.0f - expf(-xx)) / xx;
                            p.bHeightFog = true;
                            p.fFogHeight = 1.0f - expf(-d.h.fDensity * expf(-h0) * p.fDistance * g);
                        }
                    }
                }
                else if (p.bSky)
                    p.bDepth = false;
            }
            if (k.bAO)
            {
                p.bAO = true;
                p.fAO = k.kAO[i];
            }
            if (k.bContact)
            {
                p.bContact = true;
                p.fContact = k.kContact[i];
            }
            if (k.bTag)
            {
                p.bTag = true;
                memcpy(p.auiTag, &k.kTag[i * 4], 16);
            }
        }
    }
    if (k.bFinal)
    {
        int lx = x - k.fx0, ly = y - k.fy0;
        if (lx >= 0 && ly >= 0 && lx < k.fw && ly < k.fh)
        {
            bAny = true;
            p.bFinal = true;
            memcpy(p.afFinal, &k.kFinal[((size_t)ly * k.fw + lx) * 4], 16);
        }
    }
    return bAny;
}

const char* const kBuffers[] = {"world",    "final",   "depth", "distance", "ao",  "contact",   "sunVis", "sunRecord",
                                "sunShare", "cascade", "sky",   "point",    "fog", "heightFog", "draw"};

bool KnownBuffer(const std::string& k)
{
    for (const char* p : kBuffers)
        if (k == p)
            return true;
    return false;
}

// A buffer's scalar at a pixel (colour: luminance), or false with the reason it has none.
bool Scalar(const Pixel& p, const std::string& b, double& v, const char*& pWhy)
{
    uint32_t a = p.auiTag[3], g = p.auiTag[1];
    bool bDraw = p.bTag && p.auiTag[2] != ~0u;
    pWhy = nullptr;
    if (b == "world")
    {
        if (!p.bWorld)
            return pWhy = "no world tap", false;
        v = Luma(p.afWorld);
    }
    else if (b == "final")
    {
        if (!p.bFinal)
            return pWhy = "no final tap", false;
        v = Luma(p.afFinal);
    }
    else if (b == "depth" || b == "distance")
    {
        if (!p.bDepth)
            return pWhy = p.bSky ? "sky" : "no depth", false;
        v = b == "depth" ? p.fViewZ : p.fDistance;
    }
    else if (b == "ao")
    {
        if (!p.bAO)
            return pWhy = "ambient occlusion did not run this frame", false;
        v = p.fAO;
    }
    else if (b == "contact")
    {
        if (!p.bContact)
            return pWhy = "contact shadows did not run this frame", false;
        v = p.fContact;
    }
    else if (b == "fog" || b == "heightFog")
    {
        if (!p.bFog)
            return pWhy = p.bSky ? "sky" : "no depth", false;
        if (b == "heightFog" && !p.bHeightFog)
            return pWhy = "height fog did not run this frame", false;
        v = b == "fog" ? p.fFogEngine : p.fFogHeight;
    }
    else if (b == "draw")
    {
        if (!p.bTag)
            return pWhy = "no probe tag", false;
        if (!bDraw)
            return pWhy = "no draw wrote it", false;
        v = p.auiTag[2];
    }
    else
    {
        if (!p.bTag)
            return pWhy = "no probe tag", false;
        if (!bDraw)
            return pWhy = "no draw wrote it", false;
        if (b == "sunVis" || b == "cascade")
        {
            if (!(a & rhi::kProbeTermSun))
                return pWhy = "no sun term", false;
            if (b == "sunVis")
                v = (a & 63) / 63.0;
            else
            {
                uint32_t c = (a >> 24) & 7;
                if (c == 7)
                    return pWhy = "outside the cascades", false;
                v = c;
            }
        }
        else if (b == "sunRecord" || b == "sunShare")
        {
            if (g == ~0u)
                return pWhy = "no sun record", false;
            v = b == "sunRecord" ? ((g >> 8) & 255) / 255.0 : (g & 255) / 255.0;
        }
        else if (b == "sky")
        {
            if (!(a & rhi::kProbeTermSky))
                return pWhy = "no sky ambient term", false;
            v = ((a >> 6) & 63) / 31.5;
        }
        else if (b == "point")
        {
            if (!(a & rhi::kProbeTermPoint))
                return pWhy = "no shadowed point light", false;
            v = 1.0;
            for (int s = 0; s < 3; s++)
                v = std::min(v, ((a >> (12 + 4 * s)) & 15) / 15.0);
        }
        else
            return pWhy = "unknown buffer", false;
    }
    return true;
}

void WriteAbsent(JsonWriter& w, const char* pWhy) { w.BeginObject().Member("absent", pWhy ? pWhy : "").EndObject(); }

void WriteBuffer(JsonWriter& w, const Pixel& p, const char* pName)
{
    w.Key(pName);
    std::string b = pName;
    if ((b == "world" && p.bWorld) || (b == "final" && p.bFinal))
    {
        const float* c = b == "world" ? p.afWorld : p.afFinal;
        w.BeginObject().Key("value").BeginArray();
        for (int i = 0; i < 4; i++)
            w.Number(Round(c[i]));
        w.EndArray().Member("luminance", Round(Luma(c))).EndObject();
        return;
    }
    if (b == "point" && p.bTag && (p.auiTag[3] & rhi::kProbeTermPoint) && p.auiTag[2] != ~0u)
    {
        w.BeginObject().Key("slots").BeginArray();
        for (int s = 0; s < 3; s++)
            w.Number(Round(((p.auiTag[3] >> (12 + 4 * s)) & 15) / 15.0));
        double v;
        const char* pWhy;
        Scalar(p, "point", v, pWhy);
        w.EndArray().Member("value", Round(v)).EndObject();
        return;
    }
    double v;
    const char* pWhy;
    if (!Scalar(p, b, v, pWhy))
        return WriteAbsent(w, pWhy);
    w.BeginObject().Member("value", Round(v, b == "depth" || b == "distance" ? 10.0 : 10000.0)).EndObject();
}

// ---- arguments ------------------------------------------------------------------------------------------------------
// A region from the arguments: "name" (full, center, crosshair) or x0 y0 x1 y1; false with c failed.
bool RegionArg(Command& c, int w, int h, Rect& r)
{
    std::string kName = c.Arg("region");
    if (!kName.empty())
    {
        if (kName == "full")
            r = {0, 0, w, h};
        else if (kName == "center")
            r = {(int)(w * 0.45), (int)(h * 0.45), (int)ceil(w * 0.55), (int)ceil(h * 0.55)};
        else if (kName == "crosshair")
            r = {w / 2 - 4, h / 2 - 4, w / 2 + 5, h / 2 + 5};
        else
        {
            c.Fail("unknown region " + kName + " (full, center, crosshair, or X0 Y0 X1 Y1)", "args");
            return false;
        }
        return true;
    }
    if (!c.Has("x0") || !c.Has("y0") || !c.Has("x1") || !c.Has("y1"))
    {
        c.Fail("a region: NAME or X0 Y0 X1 Y1", "args");
        return false;
    }
    r = {(int)c.Num("x0", 0), (int)c.Num("y0", 0), (int)c.Num("x1", 0), (int)c.Num("y1", 0)};
    if (r.x0 >= r.x1 || r.y0 >= r.y1)
    {
        c.Fail("region needs x0 < x1 and y0 < y1", "args");
        return false;
    }
    if (r.x0 < 0 || r.y0 < 0 || r.x1 > w || r.y1 > h)
    {
        char ac[128];
        snprintf(ac, sizeof(ac), "region %d %d %d %d is not inside the screen (%dx%d)", r.x0, r.y0, r.x1, r.y1, w, h);
        c.Fail(ac, "args");
        return false;
    }
    return true;
}

void Header(JsonWriter& w, const Pending& p)
{
    const rhi::ProbeCapture& k = p.kFrames.front();
    w.Member("frame", (int)GetFrame()).Member("probe_frame", (int)k.uiProbeFrame).MemberBool("turned_on", p.bTurnedOn);
    w.Member("variants", (int)k.uiVariants).Member("screen_w", k.iBackW).Member("screen_h", k.iBackH);
}

// The back buffer's size: the pixels every query's coordinates are in.
bool ScreenSize(int& w, int& h)
{
    rhi::Surface* pBack = nullptr;
    if (!rhi::g_pActiveDevice || FAILED(rhi::g_pActiveDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &pBack)) ||
        !pBack)
        return false;
    D3DSURFACE_DESC k = {};
    pBack->GetDesc(&k);
    pBack->Release();
    w = (int)k.Width;
    h = (int)k.Height;
    return w > 0 && h > 0;
}

CommandStatus WithScreen(Command& c, CommandStatus (*pfnNext)(Command&, int, int))
{
    int w, h;
    if (!ScreenSize(w, h))
        return c.Fail("no back buffer", "state");
    return pfnNext(c, w, h);
}

// ---- probe ----------------------------------------------------------------------------------------------------------
CommandStatus ProbeAt(Command& c, int w, int h)
{
    int x = c.Has("x") ? (int)c.Num("x", 0) : w / 2, y = c.Has("y") ? (int)c.Num("y", 0) : h / 2;
    if (x < 0 || y < 0 || x >= w || y >= h)
        return c.Fail("pixel outside the screen", "args");
    Rect r = {x, y, x + 1, y + 1};
    return Capture(c, r, false, 1, [x, y](Command& c, Pending& p) {
        const rhi::ProbeCapture& k = p.kFrames.front();
        FrameData d = GetFrameData();
        Pixel px;
        PixelAt(k, d, x, y, px);
        JsonWriter& w = c.kResult;
        w.BeginObject();
        Header(w, p);
        w.Member("x", x).Member("y", y);
        for (const char* b : kBuffers)
            WriteBuffer(w, px, b);
        w.EndObject();
        double v;
        const char* pWhy;
        char ac[160];
        snprintf(ac, sizeof(ac), "probe %d,%d: sunVis %s, depth %s%s", x, y,
                 Scalar(px, "sunVis", v, pWhy) ? std::to_string(Round(v, 100)).substr(0, 4).c_str() : "-",
                 Scalar(px, "depth", v, pWhy) ? std::to_string((int)v).c_str() : "-",
                 p.bTurnedOn ? " (probe mode turned on)" : "");
        c.kStatus = ac;
        return CMD_DONE;
    });
}

CommandStatus CmdProbe(Command& c)
{
    if (c.Arg("state") == "off")
    {
        bool bWas = rhi::g_bProbeMode;
        SetProbeMode(false);
        c.kResult.BeginObject().MemberBool("probe_mode", false).MemberBool("was_on", bWas).EndObject();
        c.kStatus = "probe mode off";
        return CMD_DONE;
    }
    return WithScreen(c, ProbeAt);
}

// ---- region, line, temporal -----------------------------------------------------------------------------------------
void WriteStats(JsonWriter& w, std::vector<double>& v, size_t uiAbsent, const std::string& kWhy, bool bColor,
                size_t uiClipped)
{
    size_t n = v.size();
    w.Member("pixels", (int)(n + uiAbsent)).Member("with_value", (int)n).Member("absent", (int)uiAbsent);
    if (uiAbsent)
        w.Member("absent_reason", kWhy);
    if (!n)
        return;
    std::sort(v.begin(), v.end());
    double fSum = 0.0;
    for (double x : v)
        fSum += x;
    auto Q = [&](double q) { return v[std::min(n - 1, (size_t)(q * (n - 1) + 0.5))]; };
    w.Member("mean", Round(fSum / n)).Member("min", Round(v.front())).Member("max", Round(v.back()));
    w.Member("p5", Round(Q(0.05))).Member("p50", Round(Q(0.5))).Member("p95", Round(Q(0.95)));
    // 16 bins from min to max.
    const int kBins = 16;
    int aiBin[kBins] = {};
    double fLo = v.front(), fSpan = v.back() - v.front();
    for (double x : v)
        aiBin[fSpan > 0 ? std::min(kBins - 1, (int)((x - fLo) / fSpan * kBins)) : 0]++;
    w.Key("histogram").BeginObject().Member("lo", Round(fLo)).Member("hi", Round(v.back())).Key("counts").BeginArray();
    for (int i = 0; i < kBins; i++)
        w.Number(aiBin[i]);
    w.EndArray().EndObject();
    if (bColor)
        w.Member("clipped_pct", Round(100.0 * uiClipped / n, 100.0));
}

CommandStatus RegionIn(Command& c, int w, int h)
{
    std::string kBuf = c.Arg("buffer");
    if (!KnownBuffer(kBuf))
        return c.Fail("unknown buffer " + kBuf, "args");
    Rect r;
    if (!RegionArg(c, w, h, r))
        return CMD_FAILED;
    // --where BUF<V or BUF>V: only the pixels whose BUF value passes (for example the shaded ones, sunVis<0.3).
    std::string kWhere = c.Arg("where"), kWhereBuf;
    char cWhereOp = 0;
    double fWhere = 0.0;
    if (!kWhere.empty())
    {
        size_t i = kWhere.find_first_of("<>");
        if (i == std::string::npos || i == 0 || i + 1 >= kWhere.size())
            return c.Fail("--where BUFFER<VALUE or BUFFER>VALUE", "args");
        kWhereBuf = kWhere.substr(0, i), cWhereOp = kWhere[i], fWhere = strtod(kWhere.c_str() + i + 1, nullptr);
        if (!KnownBuffer(kWhereBuf))
            return c.Fail("unknown buffer " + kWhereBuf + " in --where", "args");
    }
    return Capture(c, r, false, 1, [r, kBuf, kWhere, kWhereBuf, cWhereOp, fWhere](Command& c, Pending& p) {
        const rhi::ProbeCapture& k = p.kFrames.front();
        FrameData d = GetFrameData();
        std::vector<double> v;
        v.reserve((size_t)(r.x1 - r.x0) * (r.y1 - r.y0));
        size_t uiAbsent = 0, uiClipped = 0, uiExcluded = 0;
        double afRgb[3] = {};
        std::map<std::string, size_t> kWhy;
        bool bColor = kBuf == "world" || kBuf == "final";
        for (int y = r.y0; y < r.y1; y++)
            for (int x = r.x0; x < r.x1; x++)
            {
                Pixel px;
                double f;
                const char* pWhy = "outside the capture";
                bool bPixel = PixelAt(k, d, x, y, px);
                if (bPixel && cWhereOp)
                {
                    double g;
                    const char* pNo;
                    if (!Scalar(px, kWhereBuf, g, pNo) || (cWhereOp == '<' ? !(g < fWhere) : !(g > fWhere)))
                    {
                        uiExcluded++;
                        continue;
                    }
                }
                if (bPixel && Scalar(px, kBuf, f, pWhy))
                {
                    v.push_back(f);
                    const float* col = kBuf == "world" ? px.afWorld : px.afFinal;
                    if (bColor && (col[0] >= 0.999f || col[1] >= 0.999f || col[2] >= 0.999f))
                        uiClipped++;
                    if (bColor)
                        afRgb[0] += col[0], afRgb[1] += col[1], afRgb[2] += col[2];
                }
                else
                {
                    uiAbsent++;
                    kWhy[pWhy ? pWhy : ""]++;
                }
            }
        std::string kTop;
        size_t uiTop = 0;
        for (auto& e : kWhy)
            if (e.second > uiTop)
                uiTop = e.second, kTop = e.first;
        JsonWriter& o = c.kResult;
        o.BeginObject();
        Header(o, p);
        o.Member("buffer", kBuf)
            .Key("region")
            .BeginArray()
            .Number(r.x0)
            .Number(r.y0)
            .Number(r.x1)
            .Number(r.y1)
            .EndArray();
        size_t n = v.size();
        double fMean = 0.0;
        for (double x : v)
            fMean += x;
        fMean = n ? fMean / n : 0.0;
        if (cWhereOp)
            o.Member("where", kWhere).Member("excluded", (int)uiExcluded);
        if (bColor && n)
        {
            // The mean colour, and its blue-to-red ratio (above 1 bluer, as a clear sky; below 1 warmer).
            double fR = afRgb[0] / n, fG = afRgb[1] / n, fB = afRgb[2] / n;
            o.Key("mean_rgb").BeginArray().Number(Round(fR)).Number(Round(fG)).Number(Round(fB)).EndArray();
            o.Member("blue_red", Round(fR > 1e-6 ? fB / fR : 0.0, 1000.0));
        }
        WriteStats(o, v, uiAbsent, kTop, bColor, uiClipped);
        o.EndObject();
        char ac[160];
        snprintf(ac, sizeof(ac), "region %s: mean %.3f over %zu pixels", kBuf.c_str(), fMean, n);
        c.kStatus = ac;
        return CMD_DONE;
    });
}

CommandStatus CmdRegion(Command& c) { return WithScreen(c, RegionIn); }

CommandStatus LineIn(Command& c, int w, int h)
{
    std::string kBuf = c.Arg("buffer");
    if (!KnownBuffer(kBuf))
        return c.Fail("unknown buffer " + kBuf, "args");
    int x0 = (int)c.Num("x0", -1), y0 = (int)c.Num("y0", -1), x1 = (int)c.Num("x1", -1), y1 = (int)c.Num("y1", -1);
    if (x0 < 0 || y0 < 0 || x1 < 0 || y1 < 0 || x0 >= w || x1 >= w || y0 >= h || y1 >= h)
        return c.Fail("line ends must be inside the screen", "args");
    // Bresenham.
    std::vector<std::pair<int, int>> kPts;
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1, dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1, e = dx + dy;
    for (int x = x0, y = y0;;)
    {
        kPts.push_back(std::make_pair(x, y));
        if ((x == x1 && y == y1) || kPts.size() > 8192)
            break;
        int e2 = 2 * e;
        if (e2 >= dy)
            e += dy, x += sx;
        if (e2 <= dx)
            e += dx, y += sy;
    }
    Rect r = {std::min(x0, x1), std::min(y0, y1), std::max(x0, x1) + 1, std::max(y0, y1) + 1};
    return Capture(c, r, false, 1, [kPts, kBuf](Command& c, Pending& p) {
        const rhi::ProbeCapture& k = p.kFrames.front();
        FrameData d = GetFrameData();
        JsonWriter& o = c.kResult;
        o.BeginObject();
        Header(o, p);
        o.Member("buffer", kBuf).Member("count", (int)kPts.size()).Key("points").BeginArray();
        for (const auto& q : kPts)
        {
            Pixel px;
            double f;
            const char* pWhy = "outside the capture";
            o.BeginObject().Member("x", q.first).Member("y", q.second);
            if (PixelAt(k, d, q.first, q.second, px) && Scalar(px, kBuf, f, pWhy))
                o.Member("value", Round(f));
            else
                o.Member("absent", pWhy ? pWhy : "");
            o.EndObject();
        }
        o.EndArray().EndObject();
        c.kStatus = "line " + kBuf + ": " + std::to_string(kPts.size()) + " pixels";
        return CMD_DONE;
    });
}

CommandStatus CmdLine(Command& c) { return WithScreen(c, LineIn); }

CommandStatus TemporalIn(Command& c, int w, int h)
{
    std::string kBuf = c.Arg("buffer");
    if (!KnownBuffer(kBuf))
        return c.Fail("unknown buffer " + kBuf, "args");
    int iFrames = (int)c.Num("frames", 30);
    if (iFrames < 2 || iFrames > 240)
        return c.Fail("frames must be 2..240", "args");
    Rect r;
    if (!RegionArg(c, w, h, r))
        return CMD_FAILED;
    // The frames are streamed into per-pixel sums, so any region up to the full screen works.
    struct Acc
    {
        std::vector<double> kSum, kSum2, kFirst;
        std::vector<int> kCount;
        std::vector<char> kChanged;
        std::vector<double> kSeries;  // a one-pixel region: its value per frame (NAN: none)
        FrameData d;
    };
    size_t n = (size_t)(r.x1 - r.x0) * (r.y1 - r.y0);
    std::shared_ptr<Acc> a(new Acc);
    a->kSum.resize(n), a->kSum2.resize(n), a->kFirst.resize(n), a->kCount.resize(n), a->kChanged.resize(n);
    auto kEach = [a, r, kBuf, n](const rhi::ProbeCapture& k) {
        a->d = GetFrameData();
        for (int y = r.y0; y < r.y1; y++)
            for (int x = r.x0; x < r.x1; x++)
            {
                size_t i = (size_t)(y - r.y0) * (r.x1 - r.x0) + (x - r.x0);
                Pixel px;
                double f;
                const char* pWhy;
                bool bValue = PixelAt(k, a->d, x, y, px) && Scalar(px, kBuf, f, pWhy);
                if (n == 1)
                    a->kSeries.push_back(bValue ? f : NAN);
                if (!bValue)
                    continue;
                if (!a->kCount[i])
                    a->kFirst[i] = f;
                else if (fabs(f - a->kFirst[i]) > 1e-6)
                    a->kChanged[i] = 1;
                a->kCount[i]++;
                a->kSum[i] += f;
                a->kSum2[i] += f * f;
            }
    };
    return Capture(
        c, r, false, (uint32_t)iFrames,
        [r, kBuf, a, n](Command& c, Pending& p) {
            std::vector<double> kVar;
            size_t uiChanged = 0, uiWith = 0;
            Rect kBox = {r.x1, r.y1, r.x0, r.y0};
            std::vector<size_t> kChangedAt;  // for a few sample pixels
            for (size_t i = 0; i < n; i++)
            {
                if (a->kCount[i] < 2)
                    continue;
                uiWith++;
                double m = a->kSum[i] / a->kCount[i];
                kVar.push_back(std::max(0.0, a->kSum2[i] / a->kCount[i] - m * m));
                if (!a->kChanged[i])
                    continue;
                uiChanged++;
                int x = r.x0 + (int)(i % (r.x1 - r.x0)), y = r.y0 + (int)(i / (r.x1 - r.x0));
                kBox = {std::min(kBox.x0, x), std::min(kBox.y0, y), std::max(kBox.x1, x + 1), std::max(kBox.y1, y + 1)};
                kChangedAt.push_back(i);
            }
            JsonWriter& o = c.kResult;
            o.BeginObject();
            Header(o, p);
            o.Member("buffer", kBuf).Member("frames", (int)p.uiGot);
            o.Key("region").BeginArray().Number(r.x0).Number(r.y0).Number(r.x1).Number(r.y1).EndArray();
            o.Member("pixels", (int)n).Member("with_value", (int)uiWith);
            if (n == 1)
            {
                o.Key("series").BeginArray();
                for (double v : a->kSeries)
                    if (std::isnan(v))
                        o.Null();
                    else
                        o.Number(Round(v, 1e6));
                o.EndArray();
            }
            double fMean = 0.0;
            if (!kVar.empty())
            {
                std::sort(kVar.begin(), kVar.end());
                for (double v : kVar)
                    fMean += v;
                fMean /= kVar.size();
                o.Key("variance").BeginObject().Member("mean", fMean);
                o.Member("p95", kVar[std::min(kVar.size() - 1, (size_t)lround(0.95 * (kVar.size() - 1)))]);
                o.Member("max", kVar.back()).EndObject();
                o.Member("changed_pct", Round(100.0 * uiChanged / uiWith, 100.0));
                o.Member("changed", (int)uiChanged);
                if (uiChanged)
                {
                    o.Key("changed_bbox").BeginArray().Number(kBox.x0).Number(kBox.y0).Number(kBox.x1).Number(kBox.y1);
                    o.EndArray().Key("changed_samples").BeginArray();
                    for (size_t s = 0; s < 8 && s < kChangedAt.size(); s++)
                    {
                        size_t i = kChangedAt[s * kChangedAt.size() / std::min<size_t>(8, kChangedAt.size())];
                        o.BeginArray().Number(r.x0 + (int)(i % (r.x1 - r.x0))).Number(r.y0 + (int)(i / (r.x1 - r.x0)));
                        o.EndArray();
                    }
                    o.EndArray();
                }
            }
            o.EndObject();
            char ac[160];
            snprintf(ac, sizeof(ac), "temporal %s over %u frames: mean variance %.2g", kBuf.c_str(), p.uiGot, fMean);
            c.kStatus = ac;
            return CMD_DONE;
        },
        kEach);
}

CommandStatus CmdTemporal(Command& c) { return WithScreen(c, TemporalIn); }

// ---- pick, draws, coverage ------------------------------------------------------------------------------------------
const rhi::ProbeDrawInfo* FindDraw(const rhi::ProbeCapture& k, uint32_t uiId)
{
    // The table is in draw order with gaps (draws that were skipped): binary search by ID.
    auto it = std::lower_bound(k.kDraws.begin(), k.kDraws.end(), uiId,
                               [](const rhi::ProbeDrawInfo& d, uint32_t id) { return d.uiId < id; });
    return it != k.kDraws.end() && it->uiId == uiId ? &*it : nullptr;
}

const char* BlendName(uint8_t v)
{
    switch (v)
    {
        case 0: return "zero";
        case 1: return "one";
        case 6: return "src_alpha";
        case 7: return "one_minus_src_alpha";
        case 8: return "dst_alpha";
        case 9: return "one_minus_dst_alpha";
        case 2: return "src_color";
        case 3: return "one_minus_src_color";
        case 4: return "dst_color";
        case 5: return "one_minus_dst_color";
        default: return "other";
    }
}

void WriteDraw(JsonWriter& w, const rhi::ProbeDrawInfo& d, const std::vector<rhi::ProbeDrawSource>& kSources)
{
    w.Member("id", (int)d.uiId).Member("pass", d.acPass);
    w.Key("target").BeginObject().Member("w", (int)d.uiTargetW).Member("h", (int)d.uiTargetH);
    w.Member("format", (int)d.uiTargetFormat).MemberBool("world", d.bTagPass).EndObject();
    w.Member("vs", d.uiVSHash ? Hex64(d.uiVSHash) : std::string("fixed-function"));
    w.Member("ps", d.uiPSHash ? Hex64(d.uiPSHash) : std::string("fixed-function"));
    rhi::PixelShaderDescription s;
    bool bKnown = d.uiPSHash && rhi::DescribePixelShader(d.uiPSHash, s);
    w.Key("shader").BeginObject();
    w.Member("name", bKnown && s.pName ? s.pName : "").Member("family", bKnown && s.pFamily ? s.pFamily : "");
    w.Member("macros", bKnown && s.pMacros ? s.pMacros : "").EndObject();
    w.Key("replacement").BeginObject().MemberBool("row", s.bRow);
    if (s.bRow)
        w.Member("class", kClassNames[std::min(6, std::max(0, s.iClass))]).Member("source", s.pSource ? s.pSource : "");
    w.MemberBool("drawn", d.bReplaced).EndObject();
    w.Member("drawn_with", d.bReplaced ? "replacement" : "original").MemberBool("terms", d.bTerms);
    w.Key("blend").BeginObject().MemberBool("on", d.bBlend);
    if (d.bBlend)
        w.Member("src", BlendName(d.ucSrcBlend)).Member("dst", BlendName(d.ucDstBlend));
    w.Member("write_mask", (int)d.ucWriteMask).EndObject();
    if (d.uiId < kSources.size())
    {
        const rhi::ProbeDrawSource& r = kSources[d.uiId];
        w.Member("primitives", (int)r.uiPrimitives).Member("geometry", r.acGeometry);
        if (r.uiRef)
        {
            w.Key("reference").BeginObject().Member("ref", Hex32(r.uiRef)).Member("base", Hex32(r.uiBaseId));
            w.Member("base_editor_id", r.acBase).Member("name", r.acName).Member("model", r.acModel).EndObject();
        }
    }
}

// The shares' key of a draw: "replacement" by family and class, "original" by shader name (or hash).
void DrawKey(const rhi::ProbeDrawInfo* d, std::string& kGroup, std::string& kName, std::string& kFamily,
             std::string& kClass, bool& bLit)
{
    bLit = false;
    if (!d)
    {
        kGroup = "unknown", kName = "?", kFamily = "", kClass = "";
        return;
    }
    rhi::PixelShaderDescription s;
    bool bKnown = d->uiPSHash && rhi::DescribePixelShader(d->uiPSHash, s);
    bLit = bKnown && s.pFamily;
    kFamily = bKnown && s.pFamily ? s.pFamily : "";
    kClass = s.bRow ? kClassNames[std::min(6, std::max(0, s.iClass))] : "";
    kName = bKnown && s.pName ? s.pName : d->uiPSHash ? "ps_" + Hex64(d->uiPSHash) : "fixed-function";
    kGroup = d->bReplaced ? "replacement" : "original";
}

CommandStatus PickAt(Command& c, int w, int h)
{
    int x = c.Has("x") ? (int)c.Num("x", 0) : w / 2, y = c.Has("y") ? (int)c.Num("y", 0) : h / 2;
    if (x < 0 || y < 0 || x >= w || y >= h)
        return c.Fail("pixel outside the screen", "args");
    Rect r = {x, y, x + 1, y + 1};
    return Capture(c, r, true, 1, [x, y](Command& c, Pending& p) {
        const rhi::ProbeCapture& k = p.kFrames.front();
        FrameData d = GetFrameData();
        Pixel px;
        PixelAt(k, d, x, y, px);
        std::vector<rhi::ProbeDrawSource> kSources;
        rhi::g_pActiveDevice->GetProbeSources(k.uiProbeFrame, kSources);
        JsonWriter& o = c.kResult;
        o.BeginObject();
        Header(o, p);
        o.Member("x", x).Member("y", y);
        std::string kStatus;
        if (!px.bTag)
            o.Member("draw", "none").Member("reason", "no probe tag at this pixel");
        else if (px.auiTag[2] == ~0u)
            o.Member("draw", "none").Member("reason", "no world draw wrote colour here");
        else if (const rhi::ProbeDrawInfo* pd = FindDraw(k, px.auiTag[2]))
        {
            o.Key("draw").BeginObject();
            WriteDraw(o, *pd, kSources);
            o.EndObject();
            std::string g, n, f, cl;
            bool bLit;
            DrawKey(pd, g, n, f, cl, bLit);
            kStatus = "pick " + n + " (" + g + ")";
        }
        else
            o.Member("draw", (int)px.auiTag[2]).Member("reason", "not in the draw table");
        o.Key("terms").BeginObject();
        for (const char* b :
             {"sunVis", "cascade", "sunRecord", "sunShare", "sky", "point", "ao", "contact", "depth", "world"})
            WriteBuffer(o, px, b);
        o.EndObject().EndObject();
        c.kStatus = kStatus.empty() ? std::string("pick: no draw") : kStatus;
        return CMD_DONE;
    });
}

CommandStatus CmdPick(Command& c) { return WithScreen(c, PickAt); }

CommandStatus CmdDraws(Command& c)
{
    Rect r = {0, 0, 1, 1};
    int iMax = (int)c.Num("max", 100000);
    return Capture(c, r, true, 1, [iMax](Command& c, Pending& p) {
        const rhi::ProbeCapture& k = p.kFrames.front();
        std::vector<rhi::ProbeDrawSource> kSources;
        rhi::g_pActiveDevice->GetProbeSources(k.uiProbeFrame, kSources);
        JsonWriter& o = c.kResult;
        o.BeginObject();
        Header(o, p);
        int iWorld = 0;
        for (const rhi::ProbeDrawInfo& d : k.kDraws)
            iWorld += d.bTagPass;
        o.Member("count", (int)k.kDraws.size()).Member("world_draws", iWorld);
        o.Key("draws").BeginArray();
        int n = 0;
        for (const rhi::ProbeDrawInfo& d : k.kDraws)
        {
            if (n++ >= iMax)
                break;
            o.BeginObject();
            WriteDraw(o, d, kSources);
            o.EndObject();
        }
        o.EndArray().EndObject();
        c.kStatus = "draws: " + std::to_string(k.kDraws.size());
        return CMD_DONE;
    });
}

CommandStatus CoverageIn(Command& c, int w, int h)
{
    Rect r = {0, 0, w, h};
    if ((c.Has("region") || c.Has("x0")) && !RegionArg(c, w, h, r))
        return CMD_FAILED;
    return Capture(c, r, true, 1, [r](Command& c, Pending& p) {
        const rhi::ProbeCapture& k = p.kFrames.front();
        FrameData d = GetFrameData();
        std::map<uint32_t, size_t> kById;
        size_t uiNone = 0, uiNoTag = 0, n = 0;
        for (int y = r.y0; y < r.y1; y++)
            for (int x = r.x0; x < r.x1; x++)
            {
                Pixel px;
                if (!PixelAt(k, d, x, y, px))
                    continue;
                n++;
                if (!px.bTag)
                    uiNoTag++;
                else if (px.auiTag[2] == ~0u)
                    uiNone++;
                else
                    kById[px.auiTag[2]]++;
            }
        struct Share
        {
            std::string kGroup, kName, kFamily, kClass;
            bool bLit = false;
            size_t n = 0;
        };
        std::map<std::string, Share> kFamilies, kOriginals;
        size_t uiOrigLit = 0, uiRepl = 0;
        for (auto& e : kById)
        {
            std::string g, nm, f, cl;
            bool bLit;
            DrawKey(FindDraw(k, e.first), g, nm, f, cl, bLit);
            if (g == "replacement")
            {
                Share& s = kFamilies[cl + "/" + f];
                s.kGroup = g, s.kFamily = f, s.kClass = cl, s.n += e.second;
                uiRepl += e.second;
            }
            else
            {
                Share& s = kOriginals[nm];
                s.kGroup = g, s.kName = nm, s.kFamily = f, s.kClass = cl, s.bLit = bLit, s.n += e.second;
                if (bLit)
                    uiOrigLit += e.second;
            }
        }
        auto Pct = [&](size_t v) { return n ? Round(100.0 * v / n, 100.0) : 0.0; };
        auto Sorted = [](std::map<std::string, Share>& m) {
            std::vector<Share> v;
            for (auto& e : m)
                v.push_back(e.second);
            std::sort(v.begin(), v.end(), [](const Share& a, const Share& b) { return a.n > b.n; });
            return v;
        };
        JsonWriter& o = c.kResult;
        o.BeginObject();
        Header(o, p);
        o.Key("region").BeginArray().Number(r.x0).Number(r.y0).Number(r.x1).Number(r.y1).EndArray();
        o.Member("pixels", (int)n).Member("replacement_pct", Pct(uiRepl)).Member("original_lit_pct", Pct(uiOrigLit));
        o.Member("no_draw_pct", Pct(uiNone)).Member("no_tag_pct", Pct(uiNoTag));
        o.Key("replacement").BeginArray();
        for (const Share& s : Sorted(kFamilies))
            o.BeginObject().Member("class", s.kClass).Member("family", s.kFamily).Member("pct", Pct(s.n)).EndObject();
        o.EndArray().Key("original").BeginArray();
        for (const Share& s : Sorted(kOriginals))
        {
            o.BeginObject().Member("shader", s.kName).Member("family", s.kFamily).MemberBool("lit", s.bLit);
            if (!s.kClass.empty())
                o.Member("row_class", s.kClass);
            o.Member("pct", Pct(s.n)).EndObject();
        }
        o.EndArray().EndObject();
        char ac[160];
        snprintf(ac, sizeof(ac), "coverage: %.1f%% replacement, %.1f%% original lit", Pct(uiRepl), Pct(uiOrigLit));
        c.kStatus = ac;
        return CMD_DONE;
    });
}

CommandStatus CmdCoverage(Command& c) { return WithScreen(c, CoverageIn); }

// ---- view -----------------------------------------------------------------------------------------------------------
Setting* ViewSetting() { return SettingT<INISettingCollection>::stCollection.GetPtr("iProbeView:Display"); }

CommandStatus CmdView(Command& c)
{
    Setting* p = ViewSetting();
    if (!p)
        return c.Fail("no iProbeView setting", "state");
    std::string kName = c.Arg("buffer");
    int iView = -1;
    for (int i = 0; i < kProbeViewCount; i++)
        if (kName == kProbeViewNames[i] || (i == 0 && kName == "off"))
            iView = i;
    if (iView < 0)
    {
        std::string kList;
        for (int i = 1; i < kProbeViewCount; i++)
            kList += std::string(i > 1 ? " " : "") + kProbeViewNames[i];
        return c.Fail("view BUFFER|off; buffers: " + kList, "args");
    }
    if (iView && MsaaOn())
        return c.Fail("probes need MSAA off (iMultiSample 0)", "state");
    p->uValue.i = iView;
    uint64_t uiFrom = GetFrame();
    c.kPoll = [iView, uiFrom](Command& c) {
        if (GetFrame() < uiFrom + 3)  // drawn: the view (and probe mode) apply from the next world frame
            return CMD_PENDING;
        c.kResult.BeginObject().Member("view", kProbeViewNames[iView]).MemberBool("probe_mode", rhi::g_bProbeMode);
        c.kResult.EndObject();
        c.kStatus = iView ? std::string("view ") + kProbeViewNames[iView] : std::string("view off");
        return CMD_DONE;
    };
    return CMD_PENDING;
}

// ---- ab -------------------------------------------------------------------------------------------------------------
// `ab Section:Key A B` (add-frozen-ab-compare, design D4-D9): the held frame with the setting at A and at B, each once
// it has settled, compared buffer by buffer over a region. Some pixels change on their own in a held frame (contact
// shadows flip a few hundred pixels at random); a pixel that goes back to a value it had before is "unstable" and is
// left out of the settle test and the statistics, and counted on its own.
struct AbBuffer
{
    std::string kName;
    int iComp = 1;  // 4 for the colour buffers
    bool bExact = false;  // draw and cascade: changed or not
    std::vector<uint32_t> kHash, kPrevHash, kOldHash;  // this capture, the last, and the one before the last change
    std::vector<uint8_t> kOld;  // kOldHash is set
    std::vector<uint8_t> kUnstable;
    std::vector<float> kVal;  // this capture's values (n * iComp)
    std::vector<uint8_t> kHave, kWhy;  // has a value; else the index of its reason
    std::vector<float> kValA;  // side A's final values
    std::vector<uint8_t> kHaveA, kWhyA;
};

struct AbState
{
    Setting* pSetting = nullptr;
    std::string kName, kOld, akValue[2];
    bool bWasHeld = false, bWasProbe = false, bChanged = false;
    Rect r;
    size_t n = 0;
    float fEps = 0.0f;
    std::vector<AbBuffer> kBuffers;
    std::vector<std::string> kReasons;
    enum Phase
    {
        P_SET,
        P_SET_WAIT,
        P_SETTLE,
        P_SHOT,
        P_TIME_SET,
        P_TIME_WAIT,
        P_TIME_ROWS,
        P_RESTORE,
        P_RESTORE_WAIT
    } ePhase = P_SET;
    int iSide = 0;
    uint64_t uiSetFrame = 0, uiDrawnFrame = 0;
    double fSetTime = 0.0;
    bool abStillBuilding[2] = {}, abSettled[2] = {};
    int aiSettleFrames[2] = {}, aiCaptures[2] = {};
    uint64_t auiFrame[2] = {};
    bool bRequest = false, bHavePrev = false;
    uint32_t uiRequest = 0;
    int iRetries = 0;
    std::string akShot[2];
    uint32_t uiShotsBefore = 0;
    // GPU windows (D6): A B A B, each 60 rows after the switch has settled.
    bool bProfiled = false;
    int iWindow = 0;
    uint64_t uiRowMark = 0;
    std::vector<rhi::ProfileRow> akRows[2];
    const char* const* ppBucketNames = nullptr;
    int iBuckets = 0;
};

uint32_t Fnv(const void* p, size_t n, uint32_t h = 2166136261u)
{
    const uint8_t* b = (const uint8_t*)p;
    for (size_t i = 0; i < n; i++)
        h = (h ^ b[i]) * 16777619u;
    return h;
}

uint8_t ReasonIndex(AbState& s, const char* pWhy)
{
    std::string k = pWhy ? pWhy : "";
    for (size_t i = 0; i < s.kReasons.size(); i++)
        if (s.kReasons[i] == k)
            return (uint8_t)i;
    s.kReasons.push_back(k);
    return (uint8_t)(s.kReasons.size() - 1);
}

// Reads a capture into every buffer's values and hashes; returns the pixels that differ from the last capture, not
// counting unstable ones, and marks the pixels that went back to an earlier value as unstable.
size_t AbTake(AbState& s, const rhi::ProbeCapture& k)
{
    FrameData d = GetFrameData();
    size_t uiDiff = 0;
    for (AbBuffer& b : s.kBuffers)
        b.kPrevHash.swap(b.kHash);
    for (int y = s.r.y0; y < s.r.y1; y++)
        for (int x = s.r.x0; x < s.r.x1; x++)
        {
            size_t i = (size_t)(y - s.r.y0) * (s.r.x1 - s.r.x0) + (x - s.r.x0);
            Pixel px;
            bool bAny = PixelAt(k, d, x, y, px);
            for (AbBuffer& b : s.kBuffers)
            {
                float* v = &b.kVal[i * b.iComp];
                bool bHave;
                const char* pWhy = "outside the capture";
                if (b.iComp == 4)
                {
                    bHave = bAny && (b.kName == "world" ? px.bWorld : px.bFinal);
                    if (bHave)
                        memcpy(v, b.kName == "world" ? px.afWorld : px.afFinal, 16);
                    else
                        pWhy = b.kName == "world" ? "no world tap" : "no final tap";
                }
                else
                {
                    double f = 0.0;
                    bHave = bAny && Scalar(px, b.kName, f, pWhy);
                    v[0] = (float)f;
                }
                if (!bHave)
                    memset(v, 0, sizeof(float) * b.iComp);
                b.kHave[i] = bHave;
                b.kWhy[i] = bHave ? 0 : ReasonIndex(s, pWhy);
                uint32_t h = Fnv(v, sizeof(float) * b.iComp, bHave ? 2166136261u : 0x9E3779B9u);
                b.kHash[i] = h;
                if (!s.bHavePrev || h == b.kPrevHash[i])
                    continue;
                if (b.kOld[i] && h == b.kOldHash[i])
                    b.kUnstable[i] = 1;  // back to a value it had before: it flickers
                b.kOldHash[i] = b.kPrevHash[i];
                b.kOld[i] = 1;
                if (!b.kUnstable[i])
                    uiDiff++;
            }
        }
    s.bHavePrev = true;
    return uiDiff;
}

void AbRestore(AbState& s)
{
    if (s.bChanged)
    {
        std::string kError;
        SetSetting(s.pSetting, s.kOld, true, kError);
        s.bChanged = false;
    }
    if (!s.bWasHeld)
        SetWorldHold(false, "ab finished");
    SetProbeMode(s.bWasProbe);
}

double Median(std::vector<float> v)
{
    if (v.empty())
        return 0.0;
    std::sort(v.begin(), v.end());
    size_t m = v.size() / 2;
    return v.size() % 2 ? v[m] : 0.5 * (v[m - 1] + v[m]);
}

void AbWriteResult(Command& c, AbState& s)
{
    JsonWriter& o = c.kResult;
    o.BeginObject().Member("setting", s.kName).Member("a", s.akValue[0]).Member("b", s.akValue[1]);
    o.Key("region").BeginArray().Number(s.r.x0).Number(s.r.y0).Number(s.r.x1).Number(s.r.y1).EndArray();
    o.Member("frame_a", (unsigned long long)s.auiFrame[0]).Member("frame_b", (unsigned long long)s.auiFrame[1]);
    o.Key("settle").BeginObject();
    for (int i = 0; i < 2; i++)
    {
        o.Key(i ? "b" : "a").BeginObject().Member("settle_frames", s.aiSettleFrames[i]);
        o.Member("captures", s.aiCaptures[i]).MemberBool("settled", s.abSettled[i]);
        if (s.abStillBuilding[i])
            o.MemberBool("still_building", true);
        o.EndObject();
    }
    o.EndObject();
    std::string kStatus;
    o.Key("buffers").BeginObject();
    for (AbBuffer& b : s.kBuffers)
    {
        size_t uiCompared = 0, uiChanged = 0, uiUnstable = 0, uiAbsentA = 0, uiAbsentB = 0;
        std::map<uint8_t, size_t> kWhyA, kWhyB;
        double fSum = 0.0, fMax = 0.0;
        Rect kBox = {s.r.x1, s.r.y1, s.r.x0, s.r.y0};
        for (size_t i = 0; i < s.n; i++)
        {
            if (b.kUnstable[i])
            {
                uiUnstable++;
                continue;
            }
            if (!b.kHaveA[i])
                uiAbsentA++, kWhyA[b.kWhyA[i]]++;
            if (!b.kHave[i])
                uiAbsentB++, kWhyB[b.kWhy[i]]++;
            if (!b.kHaveA[i] || !b.kHave[i])
                continue;
            uiCompared++;
            const float* a = &b.kValA[i * b.iComp];
            const float* v = &b.kVal[i * b.iComp];
            double fDiff = 0.0;
            for (int ch = 0; ch < b.iComp; ch++)
                fDiff = std::max(fDiff, (double)fabsf(a[ch] - v[ch]));
            if (b.bExact)
                fDiff = fDiff > 0.0 ? 1.0 : 0.0;
            fSum += fDiff;
            fMax = std::max(fMax, fDiff);
            if (fDiff > s.fEps)
            {
                uiChanged++;
                int x = s.r.x0 + (int)(i % (s.r.x1 - s.r.x0)), y = s.r.y0 + (int)(i / (s.r.x1 - s.r.x0));
                kBox = {std::min(kBox.x0, x), std::min(kBox.y0, y), std::max(kBox.x1, x + 1), std::max(kBox.y1, y + 1)};
            }
        }
        auto Top = [&](std::map<uint8_t, size_t>& m) {
            size_t uiBest = 0;
            std::string k;
            for (auto& e : m)
                if (e.second > uiBest)
                    uiBest = e.second, k = s.kReasons[e.first];
            return k;
        };
        double fPct = uiCompared ? 100.0 * uiChanged / uiCompared : 0.0;
        o.Key(b.kName.c_str()).BeginObject().Member("pixels", (int)s.n).Member("compared", (int)uiCompared);
        o.Member("mean_abs", uiCompared ? fSum / uiCompared : 0.0).Member("max_abs", fMax);
        o.Member("changed_pct", Round(fPct, 10000.0)).Member("changed", (int)uiChanged);
        o.Key("bbox");
        if (uiChanged)
            o.BeginArray().Number(kBox.x0).Number(kBox.y0).Number(kBox.x1).Number(kBox.y1).EndArray();
        else
            o.Null();
        o.Member("unstable", (int)uiUnstable).Member("unstable_pct", Round(100.0 * uiUnstable / s.n, 10000.0));
        o.Member("absent_a", (int)uiAbsentA);
        if (uiAbsentA)
            o.Member("absent_a_reason", Top(kWhyA));
        o.Member("absent_b", (int)uiAbsentB);
        if (uiAbsentB)
            o.Member("absent_b_reason", Top(kWhyB));
        o.EndObject();
        char ac[96];
        snprintf(ac, sizeof(ac), "%s%s %.2f%%", kStatus.empty() ? "" : ", ", b.kName.c_str(), fPct);
        kStatus += ac;
    }
    o.EndObject();
    o.Key("gpu");
    if (!s.bProfiled)
        o.String("not profiled");
    else
    {
        o.BeginObject().Member("rows_a", (int)s.akRows[0].size()).Member("rows_b", (int)s.akRows[1].size());
        o.Key("buckets").BeginObject();
        for (int j = -1; j < s.iBuckets; j++)
        {
            std::vector<float> v[2];
            for (int i = 0; i < 2; i++)
                for (const rhi::ProfileRow& k : s.akRows[i])
                    v[i].push_back(j < 0 ? k.fGpuTotal : k.afGpu[j]);
            double fA = Median(v[0]), fB = Median(v[1]);
            o.Key(j < 0 ? "gpu_total" : ("gpu_" + std::string(s.ppBucketNames[j])).c_str()).BeginObject();
            o.Member("a", Round(fA)).Member("b", Round(fB)).Member("diff", Round(fB - fA)).EndObject();
        }
        o.EndObject().EndObject();
    }
    o.Member("shot_a", s.akShot[0]).Member("shot_b", s.akShot[1]);
    o.Key("restored").BeginObject().Member("value", SettingValue(s.pSetting)).MemberBool("world_frozen", WorldHeld());
    o.MemberBool("probe_mode", rhi::g_bProbeMode).EndObject();
    o.EndObject();
    c.kStatus = "ab " + s.kName + " " + s.akValue[0] + " " + s.akValue[1] + ": " + kStatus;
}

CommandStatus AbIn(Command& c, int w, int h)
{
    std::shared_ptr<AbState> p(new AbState);
    AbState& s = *p;
    if (!InWorld())
        return c.Fail("not in the world", "state");
    if (MsaaOn())
        return c.Fail("probes need MSAA off (iMultiSample 0)", "state");
    s.pSetting = LookupSetting(c.Arg("name"));
    if (!s.pSetting)
        return c.Fail("unknown setting " + c.Arg("name"), "unknown");
    s.kName = SettingName(s.pSetting);
    if (strcmp(SettingApplies(s.pSetting), "live"))
        return c.Fail(s.kName + " is not live: it applies only after " +
                          (strcmp(SettingApplies(s.pSetting), "apply") ? "a restart" : "Apply"),
                      "args");
    if (!c.Has("a") || !c.Has("b"))
        return c.Fail("ab Section:Key A B", "args");
    s.akValue[0] = c.Arg("a"), s.akValue[1] = c.Arg("b");
    for (int i = 0; i < 2; i++)
    {
        std::string kError;
        if (!SetSetting(s.pSetting, s.akValue[i], false, kError))
            return c.Fail(kError, "args");
    }
    if (!c.Has("region") && !c.Has("x0"))
        s.r = {0, 0, w, h};
    else if (!RegionArg(c, w, h, s.r))
        return CMD_FAILED;
    s.fEps = (float)c.Num("eps", 0.0);
    std::string kList = c.Arg("buffers", "world,final,depth");
    for (size_t uiStart = 0; uiStart <= kList.size();)
    {
        size_t uiComma = kList.find(',', uiStart);
        std::string k = kList.substr(uiStart, uiComma == std::string::npos ? std::string::npos : uiComma - uiStart);
        uiStart = uiComma == std::string::npos ? kList.size() + 1 : uiComma + 1;
        if (k.empty())
            continue;
        if (!KnownBuffer(k))
            return c.Fail("unknown buffer " + k, "args");
        AbBuffer b;
        b.kName = k;
        b.iComp = k == "world" || k == "final" ? 4 : 1;
        b.bExact = k == "draw" || k == "cascade";
        s.kBuffers.push_back(b);
    }
    if (s.kBuffers.empty())
        return c.Fail("ab needs at least one buffer", "args");
    s.n = (size_t)(s.r.x1 - s.r.x0) * (s.r.y1 - s.r.y0);
    for (AbBuffer& b : s.kBuffers)
    {
        b.kHash.assign(s.n, 0), b.kPrevHash.assign(s.n, 0), b.kOldHash.assign(s.n, 0), b.kOld.assign(s.n, 0);
        b.kUnstable.assign(s.n, 0), b.kVal.assign(s.n * b.iComp, 0.0f), b.kHave.assign(s.n, 0);
        b.kWhy.assign(s.n, 0);
    }
    std::vector<rhi::ProfileRow> kRows;
    s.bProfiled = rhi::g_pActiveDevice->GetProfileRows(kRows, &s.ppBucketNames, &s.iBuckets);
    s.kOld = SettingValue(s.pSetting);
    s.bWasHeld = WorldHeld();
    s.bWasProbe = rhi::g_bProbeMode;
    SetWorldHold(true, "ab");
    SetProbeMode(true);
    CreateDirectoryA("Shots", nullptr);

    c.kPoll = [p](Command& c) {
        AbState& s = *p;
        auto Fail = [&](const std::string& k, const char* pCode) {
            AbRestore(s);
            return c.Fail(k, pCode);
        };
        if (!InWorld())
            return Fail("ab: left the world", "state");
        if (Now() - c.fStarted > 600.0)
            return Fail("ab: did not finish in 600 s", "timeout");
        switch (s.ePhase)
        {
            case AbState::P_SET:
            case AbState::P_TIME_SET:
            {
                std::string kError;
                int iSide = s.ePhase == AbState::P_SET ? s.iSide : s.iWindow % 2;
                if (!SetSetting(s.pSetting, s.akValue[iSide], true, kError))
                    return Fail(kError, "args");
                s.bChanged = true;
                s.uiSetFrame = GetFrame();
                s.fSetTime = Now();
                s.ePhase = s.ePhase == AbState::P_SET ? AbState::P_SET_WAIT : AbState::P_TIME_WAIT;
                return CMD_PENDING;
            }
            case AbState::P_SET_WAIT:
            case AbState::P_TIME_WAIT:
            case AbState::P_RESTORE_WAIT:
            {
                // As `set`: drawn, and no shader or pipeline built for 2 frames (at most 1 s).
                uint64_t uiApplied = std::max(LastSettingBuildFrame(), s.uiSetFrame);
                bool bIdle = GetFrame() >= uiApplied + 2;
                if (!bIdle && Now() - s.fSetTime < 1.0)
                    return CMD_PENDING;
                if (s.ePhase == AbState::P_RESTORE_WAIT)
                {
                    s.bChanged = false;
                    AbRestore(s);
                    AbWriteResult(c, s);
                    return CMD_DONE;
                }
                if (s.ePhase == AbState::P_SET_WAIT)
                {
                    s.abStillBuilding[s.iSide] = !bIdle;
                    s.uiDrawnFrame = GetFrame();
                    s.bHavePrev = false;
                    s.bRequest = false;
                    s.ePhase = AbState::P_SETTLE;
                    return CMD_PENDING;
                }
                // Timing: 16 frames to settle (the cascades redraw every frame while held), then the rows.
                if (GetFrame() < s.uiSetFrame + 16)
                    return CMD_PENDING;
                std::vector<rhi::ProfileRow> kRows;
                rhi::g_pActiveDevice->GetProfileRows(kRows, &s.ppBucketNames, &s.iBuckets);
                s.uiRowMark = kRows.empty() ? 0 : kRows.back().uiFrame;
                s.ePhase = AbState::P_TIME_ROWS;
                return CMD_PENDING;
            }
            case AbState::P_SETTLE:
            {
                if (!s.bRequest)
                {
                    rhi::ProbeRequest q = {};
                    q.uiId = s.uiRequest = s_uiNextId++;
                    q.x0 = s.r.x0, q.y0 = s.r.y0, q.x1 = s.r.x1, q.y1 = s.r.y1;
                    q.uiFrames = 1;
                    rhi::g_pActiveDevice->RequestProbe(q);
                    s.bRequest = true;
                }
                rhi::ProbeCapture k;
                if (!rhi::g_pActiveDevice->TakeProbeCapture(s.uiRequest, k))
                    return CMD_PENDING;
                s.bRequest = false;
                if (k.uiVariantsBuilt > 0 || !k.bWorld)
                {
                    s.iRetries++;
                    return CMD_PENDING;
                }
                bool bFirst = !s.bHavePrev;
                size_t uiDiff = AbTake(s, k);
                s.aiCaptures[s.iSide]++;
                int iFrames = (int)(GetFrame() - s.uiDrawnFrame);
                bool bSettled = !bFirst && uiDiff == 0 && iFrames >= 16;
                if (!bSettled && iFrames < 300)
                    return CMD_PENDING;
                s.abSettled[s.iSide] = bSettled;
                s.aiSettleFrames[s.iSide] = iFrames;
                s.auiFrame[s.iSide] = GetFrame();
                if (s.iSide == 0)
                    for (AbBuffer& b : s.kBuffers)
                        b.kValA = b.kVal, b.kHaveA = b.kHave, b.kWhyA = b.kWhy;
                char ac[96];
                snprintf(ac, sizeof(ac), "Shots/ab-%06llu-%c.png", (unsigned long long)GetFrame(), s.iSide ? 'b' : 'a');
                char acCwd[1024] = {};
                s.akShot[s.iSide] = GetCurrentDirectoryA(sizeof(acCwd), acCwd) ? std::string(acCwd) + "/" + ac : ac;
                rhi::ShotRegion kRegion = {s.r.x0, s.r.y0, s.r.x1, s.r.y1, 1.0f};
                s.uiShotsBefore = rhi::ScreenshotsDone(nullptr, nullptr, nullptr);
                rhi::RequestScreenshot(ac, &kRegion);
                s.fSetTime = Now();
                s.ePhase = AbState::P_SHOT;
                return CMD_PENDING;
            }
            case AbState::P_SHOT:
            {
                bool bOk = false;
                if (rhi::ScreenshotsDone(&bOk, nullptr, nullptr) == s.uiShotsBefore)
                    return Now() - s.fSetTime > 10.0 ? Fail("ab: no shot in 10 s", "timeout") : CMD_PENDING;
                if (!bOk)
                    return Fail("ab: writing " + s.akShot[s.iSide] + " failed", "");
                if (s.iSide == 0)
                {
                    s.iSide = 1;
                    s.ePhase = AbState::P_SET;
                    return CMD_PENDING;
                }
                if (s.bProfiled)
                {
                    SetProbeMode(false);  // probe mode changes timings (render-probes)
                    s.iWindow = 0;
                    s.ePhase = AbState::P_TIME_SET;
                    return CMD_PENDING;
                }
                s.ePhase = AbState::P_RESTORE;
                return CMD_PENDING;
            }
            case AbState::P_TIME_ROWS:
            {
                std::vector<rhi::ProfileRow> kRows;
                rhi::g_pActiveDevice->GetProfileRows(kRows, &s.ppBucketNames, &s.iBuckets);
                std::vector<rhi::ProfileRow> kNew;
                for (const rhi::ProfileRow& k : kRows)
                    if (k.uiFrame > s.uiRowMark)
                        kNew.push_back(k);
                if (kNew.size() < 60)
                    return CMD_PENDING;
                kNew.resize(60);
                std::vector<rhi::ProfileRow>& kSide = s.akRows[s.iWindow % 2];
                kSide.insert(kSide.end(), kNew.begin(), kNew.end());
                s.ePhase = ++s.iWindow < 4 ? AbState::P_TIME_SET : AbState::P_RESTORE;
                return CMD_PENDING;
            }
            case AbState::P_RESTORE:
            {
                std::string kError;
                SetSetting(s.pSetting, s.kOld, true, kError);
                s.uiSetFrame = GetFrame();
                s.fSetTime = Now();
                s.ePhase = AbState::P_RESTORE_WAIT;
                return CMD_PENDING;
            }
        }
        return Fail("ab: bad phase", "");
    };
    return CMD_PENDING;
}

CommandStatus CmdAb(Command& c) { return WithScreen(c, AbIn); }

// ---- the overlay's crosshair line -----------------------------------------------------------------------------------
std::string s_kCrosshair = "probe mode off";
double s_fCrosshairAsked = -10.0;
uint32_t s_uiCrosshairId = 0;
}  // namespace

const char* const kProbeViewNames[] = {"Off",     "draw", "family", "sunVis", "sunRecord", "sunShare",
                                       "cascade", "sky",  "point",  "ao",     "contact"};
const int kProbeViewCount = 11;

void SetProbeMode(bool abOn)
{
    if (!rhi::g_pActiveDevice || abOn == rhi::g_bProbeMode)
        return;
    if (abOn)
        rhi::SetProbeDescriber(Describe);
    rhi::g_pActiveDevice->SetProbeMode(abOn);
}

const char* ProbeCrosshairText()
{
    if (!rhi::g_bProbeMode || !rhi::g_pActiveDevice)
    {
        s_kCrosshair = "probe mode off";
        s_uiCrosshairId = 0;
        return s_kCrosshair.c_str();
    }
    int w, h;
    if (!ScreenSize(w, h))
        return s_kCrosshair.c_str();
    rhi::ProbeCapture k;
    if (s_uiCrosshairId && rhi::g_pActiveDevice->TakeProbeCapture(s_uiCrosshairId, k))
    {
        s_uiCrosshairId = 0;
        FrameData d = GetFrameData();
        Pixel px;
        PixelAt(k, d, w / 2, h / 2, px);
        std::string t;
        if (!px.bTag || px.auiTag[2] == ~0u)
            t = "crosshair: no draw";
        else
        {
            std::vector<rhi::ProbeDrawSource> kSources;
            rhi::g_pActiveDevice->GetProbeSources(k.uiProbeFrame, kSources);
            const rhi::ProbeDrawInfo* pd = FindDraw(k, px.auiTag[2]);
            std::string g, n, f, cl;
            bool bLit;
            DrawKey(pd, g, n, f, cl, bLit);
            t = "crosshair: " + n + " " + f + " (" + g + (cl.empty() ? "" : " " + cl) + ")";
            if (px.auiTag[2] < kSources.size() && kSources[px.auiTag[2]].uiRef)
            {
                const rhi::ProbeDrawSource& r = kSources[px.auiTag[2]];
                t += " ref " + Hex32(r.uiRef) + " " + (r.acName[0] ? r.acName : r.acBase);
            }
        }
        char ac[96];
        double v;
        const char* pWhy;
        snprintf(ac, sizeof(ac), " | sunVis %s sky %s",
                 Scalar(px, "sunVis", v, pWhy) ? std::to_string(Round(v, 100)).substr(0, 4).c_str() : "-",
                 Scalar(px, "sky", v, pWhy) ? std::to_string(Round(v, 100)).substr(0, 4).c_str() : "-");
        s_kCrosshair = t + ac;
    }
    if (!s_uiCrosshairId && Now() - s_fCrosshairAsked >= 0.5)
    {
        rhi::ProbeRequest r = {};
        r.uiId = s_uiCrosshairId = 0x80000000u | (s_uiNextId++ & 0x7FFFFFFFu);
        r.x0 = w / 2, r.y0 = h / 2, r.x1 = w / 2 + 1, r.y1 = h / 2 + 1;
        r.bDraws = true;
        r.uiFrames = 1;
        rhi::g_pActiveDevice->RequestProbe(r);
        s_fCrosshairAsked = Now();
    }
    else if (s_uiCrosshairId && Now() - s_fCrosshairAsked > 5.0)
        s_uiCrosshairId = 0;  // lost (probe mode went off in between): ask again
    return s_kCrosshair.c_str();
}

CommandStatus RunProbeCommand(Command& c, bool& arHandled)
{
    arHandled = true;
    if (c.kName == "probe")
        return CmdProbe(c);
    if (c.kName == "region")
        return CmdRegion(c);
    if (c.kName == "line")
        return CmdLine(c);
    if (c.kName == "temporal")
        return CmdTemporal(c);
    if (c.kName == "pick")
        return CmdPick(c);
    if (c.kName == "draws")
        return CmdDraws(c);
    if (c.kName == "coverage")
        return CmdCoverage(c);
    if (c.kName == "view")
        return CmdView(c);
    if (c.kName == "ab")
        return CmdAb(c);
    arHandled = false;
    return CMD_FAILED;
}

const char* const kProbeCommandNames = "probe region line temporal pick draws coverage view ab";
}  // namespace devtools
