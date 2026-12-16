// Shadow caster record (add-caster-inspector, README "Live control"): `vibctl casters REF` answers, per sun cascade and
// per shadowed point-light slot, whether the reference was drawn into that shadow map this frame, and if not the first
// reason why. `casters --dump FILE` writes every map's casters.
//
// The record is armed for one frame. The shadow passes (Main::RenderSunShadows, Main::RenderPointShadows) describe each
// map they consider (CasterMapBegin/End, also for a map kept from an earlier frame) and name the roots they hide;
// BSShaderAccumulator::RegisterObject hands over every geometry collected while a map is open. CasterFrameDone resolves
// the geometry to references once the passes are over. An unarmed frame pays one branch per call site.
#include "DevTools/DevTools.h"
#include "DevTools/Channel.h"
#include "DevTools/Json.h"
#include "DevTools/World.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESObjectREFR.h"

#include <math.h>
#include <stdio.h>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace devtools
{
bool g_bCasterArmed;

namespace
{
struct MapRecord
{
    CasterMap kMap;
    std::vector<const void*> kGeometry;  // while armed; resolved in CasterFrameDone
    std::set<UInt32> kRefs;  // references with geometry in this map
    std::map<UInt32, int> kParts;  // how many of each reference's geometries
    std::map<std::string, int> kRoots;  // geometry without a reference, by its top node's name
};

struct FrameRecord
{
    uint64_t uiFrame = 0;
    std::vector<MapRecord> kMaps;
    std::vector<std::pair<std::string, const void*>> kExcluded;
    std::string kSunStatus, kPointStatus;
};

FrameRecord s_kBuilding;  // filled while armed
FrameRecord s_kLast;  // the last complete record
uint64_t s_uiLastSeq;  // bumped when s_kLast is replaced
MapRecord* s_pOpen;  // the map collecting geometry
bool s_bRecording;  // this draw is recorded (CasterFrameBegin)

float Dot(const float* a, const float* b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }

// The path of node names from below the scene root down (three levels): "shadow scene node / Cell 11,20 / Land".
std::string TopName(NiAVObject* apObj)
{
    std::vector<NiAVObject*> kChain;
    for (NiAVObject* p = apObj; p && p->GetParent(); p = p->GetParent())
        kChain.push_back(p);
    std::string k;
    for (int i = (int)kChain.size() - 1, n = 0; i >= 0 && n < 3; i--, n++)
    {
        const char* pName = kChain[i]->GetName();
        k += std::string(k.empty() ? "" : " / ") + (pName && *pName ? pName : "(unnamed)");
    }
    return k.empty() ? "(unnamed)" : k;
}

void Resolve(FrameRecord& r)
{
    std::map<const void*, UInt32> kCache;
    for (MapRecord& m : r.kMaps)
    {
        for (const void* p : m.kGeometry)
        {
            auto it = kCache.find(p);
            UInt32 uiRef;
            if (it != kCache.end())
                uiRef = it->second;
            else
            {
                TESObjectREFR* pRef = TESObjectREFR::FindReferenceFor3D((NiAVObject*)p);
                uiRef = pRef ? pRef->GetFormID() : 0;
                kCache[p] = uiRef;
            }
            if (uiRef)
            {
                m.kRefs.insert(uiRef);
                m.kParts[uiRef]++;
            }
            else
                m.kRoots[TopName((NiAVObject*)p)]++;
        }
        m.kGeometry.clear();
    }
}

struct Answer
{
    bool bDrawn = false;
    std::string kReason, kDetail;
};

// The reference's shown geometries (shapes not app-culled under its 3D): a large model can be collected in part.
int CountParts(NiAVObject* apObj)
{
    if (!apObj || apObj->GetAppCulled())
        return 0;
    if (NiIsKindOf(NiGeometry, apObj))
        return 1;
    int n = 0;
    if (NiNode* pNode = NiDynamicCast(NiNode, apObj))
        for (UInt32 i = 0; i < pNode->GetArrayCount(); i++)
            n += CountParts(pNode->GetAt(i));
    return n;
}

// The first reason in the passes' order: an excluded root, the map kept from an earlier frame, outside the cascade's
// box or the light's range, hidden, else culled before collection (the engine's own cull, a fade or an alpha test).
Answer Explain(const FrameRecord& r, const MapRecord& m, TESObjectREFR* apRef)
{
    Answer a;
    if (m.kRefs.count(apRef->GetFormID()))
    {
        a.bDrawn = true;
        a.kReason = "drawn";
        return a;
    }
    NiAVObject* p3D = apRef->Get3D();
    if (!p3D)
    {
        a.kReason = "no 3D";
        a.kDetail = "the reference has no loaded model";
        return a;
    }
    for (NiAVObject* p = p3D; p; p = p->GetParent())
        for (const auto& k : r.kExcluded)
            if (k.second == p)
            {
                a.kReason = "excluded root";
                a.kDetail = k.first;
                return a;
            }
    char ac[160];
    if (!m.kMap.bDrawn)
    {
        a.kReason = "not redrawn this frame";
        snprintf(ac, sizeof(ac), "kept from frame %llu (now %llu)", (unsigned long long)m.kMap.uiDrawnFrame,
                 (unsigned long long)r.uiFrame);
        a.kDetail = ac;
        return a;
    }
    const NiBound& b = p3D->GetWorldBound();
    float afC[3] = {b.m_kCenter.x, b.m_kCenter.y, b.m_kCenter.z};
    float fR = b.m_fRadius;
    if (m.kMap.iKind == 0)
    {
        float d[3] = {afC[0] - m.kMap.afCenter[0], afC[1] - m.kMap.afCenter[1], afC[2] - m.kMap.afCenter[2]};
        float fX = fabsf(Dot(d, m.kMap.afRight)), fY = fabsf(Dot(d, m.kMap.afUp)), fZ = Dot(d, m.kMap.afDir);
        if (fX - fR > m.kMap.fRadius || fY - fR > m.kMap.fRadius)
        {
            a.kReason = "outside the cascade";
            snprintf(ac, sizeof(ac), "%.0f across the light from the cascade centre, half size %.0f, bound %.0f",
                     fmaxf(fX, fY), m.kMap.fRadius, fR);
            a.kDetail = ac;
            return a;
        }
        if (fZ + fR < -(m.kMap.fRadius + m.kMap.fBack) || fZ - fR > m.kMap.fRadius)
        {
            a.kReason = fZ < 0.0f ? "beyond fBack" : "past the cascade's far side";
            snprintf(ac, sizeof(ac), "%.0f along the light from the centre, box %.0f to %.0f, bound %.0f", fZ,
                     -(m.kMap.fRadius + m.kMap.fBack), m.kMap.fRadius, fR);
            a.kDetail = ac;
            return a;
        }
    }
    else
    {
        float d[3] = {afC[0] - m.kMap.afLight[0], afC[1] - m.kMap.afLight[1], afC[2] - m.kMap.afLight[2]};
        float fDist = sqrtf(Dot(d, d));
        if (fDist - fR > m.kMap.fRange)
        {
            a.kReason = "light out of range";
            snprintf(ac, sizeof(ac), "%.0f from the light, range %.0f, bound %.0f", fDist, m.kMap.fRange, fR);
            a.kDetail = ac;
            return a;
        }
    }
    for (NiAVObject* p = p3D; p; p = p->GetParent())
        if (p->GetAppCulled())
        {
            a.kReason = "hidden";
            const char* pName = p->GetName();
            a.kDetail = std::string("app-culled at ") + (pName && *pName ? pName : "(unnamed)");
            return a;
        }
    a.kReason = "culled before collection";
    a.kDetail = "inside the map but never collected: the engine's cull, a fade or an alpha test";
    return a;
}

std::string MapName(const CasterMap& k)
{
    char ac[24];
    snprintf(ac, sizeof(ac), k.iKind == 0 ? "cascade %d" : "slot %d", k.iIndex);
    return ac;
}

std::string LightLabel(const CasterMap& k)
{
    TESObjectREFR* pRef = k.pLight ? TESObjectREFR::FindReferenceFor3D((NiAVObject*)k.pLight) : nullptr;
    if (pRef)
    {
        TESBoundObject* pBase = pRef->GetObjectReference();
        const char* pFull = pBase ? TESFullName::GetFullName((TESForm*)pBase) : nullptr;
        return Hex(pRef->GetFormID()) + " " + (pFull && *pFull ? std::string(pFull) : pBase ? FormName(pBase) : "");
    }
    const char* pName = k.pLight ? ((NiAVObject*)k.pLight)->GetName() : nullptr;
    return pName && *pName ? pName : "(light)";
}

void WriteAnswer(JsonWriter& w, const FrameRecord& r, TESObjectREFR* apRef, std::string& arLine)
{
    int iShown = CountParts(apRef->Get3D());
    w.Key("maps").BeginArray();
    for (const MapRecord& m : r.kMaps)
    {
        Answer a = Explain(r, m, apRef);
        w.BeginObject().Member("map", MapName(m.kMap)).Member("kind", m.kMap.iKind == 0 ? "sun" : "point");
        w.Member("index", m.kMap.iIndex).MemberBool("drawn", a.bDrawn).Member("reason", a.kReason);
        w.Member("detail", a.kDetail).MemberBool("redrawn", m.kMap.bDrawn);
        w.Member("drawn_frame", (double)m.kMap.uiDrawnFrame).Member("casters", (int)m.kRefs.size());
        auto itParts = m.kParts.find(apRef->GetFormID());
        w.Member("parts", itParts == m.kParts.end() ? 0 : itParts->second).Member("parts_shown", iShown);
        if (m.kMap.iKind == 0)
            w.Member("half_size", m.kMap.fRadius);
        else
            w.Member("light", LightLabel(m.kMap)).Member("range", m.kMap.fRange);
        w.EndObject();
        arLine += " | " + MapName(m.kMap) + " " + a.kReason;
    }
    w.EndArray();
    // A small map name per kind, so a check can say `expect casters.cascade0 == drawn`.
    for (const MapRecord& m : r.kMaps)
    {
        char ac[24];
        snprintf(ac, sizeof(ac), m.kMap.iKind == 0 ? "cascade%d" : "slot%d", m.kMap.iIndex);
        w.Member(ac, Explain(r, m, apRef).kReason);
    }
}

bool Dump(const FrameRecord& r, const std::string& akPath, std::string& arError)
{
    FILE* f = fopen(akPath.c_str(), "w");
    if (!f)
    {
        arError = "cannot write " + akPath;
        return false;
    }
    fprintf(f, "# shadow casters, frame %llu\n# sun: %s\n# point lights: %s\n", (unsigned long long)r.uiFrame,
            r.kSunStatus.c_str(), r.kPointStatus.c_str());
    for (const MapRecord& m : r.kMaps)
    {
        fprintf(f, "\n[%s] %s, %d references", MapName(m.kMap).c_str(),
                m.kMap.bDrawn ? "drawn" : "kept from an earlier frame", (int)m.kRefs.size());
        if (m.kMap.iKind == 1)
            fprintf(f, ", light %s, range %.0f", LightLabel(m.kMap).c_str(), m.kMap.fRange);
        fprintf(f, "\n");
        for (UInt32 uiRef : m.kRefs)
        {
            TESForm* pForm = TESForm::GetFormByNumericID(uiRef);
            TESObjectREFR* pRef = pForm ? dynamic_cast<TESObjectREFR*>(pForm) : nullptr;
            TESBoundObject* pBase = pRef ? pRef->GetObjectReference() : nullptr;
            fprintf(f, "%s %s %s\n", Hex(uiRef).c_str(), pRef ? FormName(pRef).c_str() : "-",
                    pBase ? FormName(pBase).c_str() : "-");
        }
        for (const auto& k : m.kRoots)
            fprintf(f, "(no reference) %s x%d\n", k.first.c_str(), k.second);
    }
    fclose(f);
    return true;
}

// The overlay line: the crosshair reference's answer, from a record armed twice a second while the line is shown.
char s_acOverlay[512] = "";
double s_fOverlayAsked = -10.0;
uint64_t s_uiOverlaySeq;
}  // namespace

void CasterFrameBegin(bool abRecord)
{
    s_kBuilding = FrameRecord();
    s_pOpen = nullptr;
    s_bRecording = abRecord;
}

void CasterExcluded(const char* apName, const void* apRoot)
{
    if (!apRoot || !s_bRecording)
        return;
    for (const auto& k : s_kBuilding.kExcluded)
        if (k.second == apRoot)
            return;
    s_kBuilding.kExcluded.push_back(std::make_pair(std::string(apName), apRoot));
}

void CasterMapBegin(const CasterMap& akMap)
{
    if (!s_bRecording)
        return;
    s_kBuilding.kMaps.push_back(MapRecord());
    s_kBuilding.kMaps.back().kMap = akMap;
    s_pOpen = &s_kBuilding.kMaps.back();
}

void CasterMapEnd() { s_pOpen = nullptr; }

void CasterGeometry(const void* apGeometry)
{
    if (s_pOpen)
        s_pOpen->kGeometry.push_back(apGeometry);
}

void CasterFrameDone(const char* apSunStatus, const char* apPointStatus)
{
    if (!g_bCasterArmed || !s_bRecording)
        return;
    g_bCasterArmed = false;
    s_bRecording = false;
    s_pOpen = nullptr;
    s_kBuilding.uiFrame = GetFrame();
    s_kBuilding.kSunStatus = apSunStatus ? apSunStatus : "";
    s_kBuilding.kPointStatus = apPointStatus ? apPointStatus : "";
    Resolve(s_kBuilding);
    s_kLast = std::move(s_kBuilding);
    s_kBuilding = FrameRecord();
    s_uiLastSeq++;
}

const char* CasterCrosshairText()
{
    if (Now() - s_fOverlayAsked > 0.5)
    {
        s_fOverlayAsked = Now();
        g_bCasterArmed = true;  // the next frame's record answers
    }
    if (s_uiOverlaySeq != s_uiLastSeq)
    {
        s_uiOverlaySeq = s_uiLastSeq;
        std::string kError, kCode;
        TESObjectREFR* pRef = InWorld() ? ResolveRef("crosshair", kError, kCode) : nullptr;
        if (!pRef)
            snprintf(s_acOverlay, sizeof(s_acOverlay), "Casters: %s", kError.empty() ? "-" : kError.c_str());
        else
        {
            std::string kLine = "Casters " + Hex(pRef->GetFormID()) + " " + FormName(pRef) + ":";
            for (const MapRecord& m : s_kLast.kMaps)
                kLine += " " + MapName(m.kMap) + " " + Explain(s_kLast, m, pRef).kReason + ";";
            if (s_kLast.kMaps.empty())
                kLine += " no shadow maps (" + s_kLast.kSunStatus + ")";
            snprintf(s_acOverlay, sizeof(s_acOverlay), "%s", kLine.c_str());
        }
    }
    return s_acOverlay;
}

// ---- vibctl casters
// ---------------------------------------------------------------------------------------------------
CommandStatus CmdCasters(Command& c)
{
    if (!InWorld())
        return c.Fail("not in the world", "state");
    std::string kRefArg = c.Arg("ref"), kDump = c.Arg("dump"), kRoot = c.Arg("root");
    if (kRefArg.empty() && kDump.empty() && kRoot.empty())
        return c.Fail("casters REF|crosshair|--root sky|water|grass|... [--dump FILE], or casters --dump FILE", "args");
    if (!kRefArg.empty())
    {
        std::string kError, kCode;
        if (!ResolveRef(kRefArg, kError, kCode))
            return c.Fail(kError, kCode.c_str());
    }
    g_bCasterArmed = true;
    uint64_t uiSeq = s_uiLastSeq;
    double fStart = Now();
    c.kStatus = "casters " + (!kRefArg.empty() ? kRefArg : !kRoot.empty() ? "--root " + kRoot : std::string("--dump"));
    c.kPoll = [uiSeq, fStart, kRefArg, kDump, kRoot](Command& c) {
        if (s_uiLastSeq == uiSeq)
        {
            if (Now() - fStart > 5.0)
                return c.Fail("no frame drew its shadow passes in 5 s (menu or loading?)", "timeout");
            g_bCasterArmed = true;
            return CMD_PENDING;
        }
        const FrameRecord& r = s_kLast;
        JsonWriter& w = c.kResult;
        w.BeginObject().Member("frame", (double)r.uiFrame).Member("sun", r.kSunStatus);
        w.Member("point_lights", r.kPointStatus).Member("map_count", (int)r.kMaps.size());
        std::string kLine;
        if (!kRefArg.empty())
        {
            std::string kError, kCode;
            TESObjectREFR* pRef = ResolveRef(kRefArg, kError, kCode);
            if (!pRef)
                return c.Fail(kError, kCode.c_str());
            w.Member("ref", Hex(pRef->GetFormID())).Member("editor_id", FormName(pRef));
            kLine = "casters " + Hex(pRef->GetFormID()) + " " + FormName(pRef);
            WriteAnswer(w, r, pRef, kLine);
            if (r.kMaps.empty())
                kLine += " | no shadow maps this frame (sun " + r.kSunStatus + ")";
        }
        if (!kRoot.empty())
        {
            // A root without references (sky, water, grass ...): whether the passes hide it.
            const std::pair<std::string, const void*>* pFound = nullptr;
            for (const auto& k : r.kExcluded)
                if (k.first.compare(0, kRoot.size(), kRoot) == 0)
                    pFound = &k;
            w.Member("root", kRoot).Key("maps").BeginArray();
            for (const MapRecord& m : r.kMaps)
            {
                w.BeginObject().Member("map", MapName(m.kMap)).Member("kind", m.kMap.iKind == 0 ? "sun" : "point");
                w.Member("index", m.kMap.iIndex).MemberBool("drawn", false);
                w.Member("reason", pFound ? "excluded root" : "not an excluded root");
                w.Member("detail", pFound ? pFound->first : std::string()).MemberBool("redrawn", m.kMap.bDrawn);
                w.Member("drawn_frame", (double)m.kMap.uiDrawnFrame).Member("casters", (int)m.kRefs.size());
                w.EndObject();
            }
            w.EndArray();
            for (const MapRecord& m : r.kMaps)
            {
                char ac[24];
                snprintf(ac, sizeof(ac), m.kMap.iKind == 0 ? "cascade%d" : "slot%d", m.kMap.iIndex);
                w.Member(ac, pFound ? "excluded root" : "not an excluded root");
            }
            kLine = "casters root " + kRoot + ": " + (pFound ? "excluded (" + pFound->first + ")" : "not excluded");
        }
        if (!kDump.empty())
        {
            std::string kError;
            if (!Dump(r, kDump, kError))
                return c.Fail(kError, "io");
            w.Member("dump", kDump);
            kLine += (kLine.empty() ? "casters dump " : " | dump ") + kDump;
        }
        w.EndObject();
        c.kStatus = kLine;
        return CMD_DONE;
    };
    return CMD_PENDING;
}
}  // namespace devtools
