// The control channel's commands (README "Live control"). Each runs on the main thread at the frame's safe point
// (Server.cpp's Tick); one that needs later frames (wait, shot, mark to another place) returns CMD_PENDING with a poll.
// The harness's own console commands (FlyCam, Heading, RunScriptFile, ...) are FpsUnlock::RunCommand, shared with the
// sHarnessConsole timeline, so `vibctl console` runs exactly what a bench scene runs.
#include "DevTools/DevTools.h"
#include "DevTools/Channel.h"
#include "DevTools/World.h"

#include "FpsUnlock.h"
#include "Oblivion/Misc/PlayerOptions.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "BSShared/BSUtilities.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/PauseMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "OBSE/Access.h"
#include "Oblivion/Misc/Main.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/TES.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Port/Platform.h"
#include "RHI/DebugOverlay.h"
#include "RHI/RHI.h"

#include <math.h>
#include <functional>
#include <memory>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>

namespace devtools
{
namespace
{
const float kDeg = 57.29578f;

// ---- frame timing (CommandsFrame): the mean of the last 30 frames, so a load's long frames leave it at once --------
double s_fLastFrame = 0.0, s_fFrameMs = 0.0;
double s_afRecent[30];
int s_iRecent = 0, s_iRecentCount = 0;

// ---- console capture ------------------------------------------------------------------------------------------------
bool s_bCapturing = false;
std::vector<std::string> s_kCaptured;
}  // namespace

bool InWorld() { return pPlayer && pPlayer->GetParentCell() && pSaveLoadGame && !pSaveLoadGame->GetLoading(); }

std::string Hex(UInt32 auiId)
{
    char ac[16];
    snprintf(ac, sizeof(ac), "%08X", auiId);
    return ac;
}

// A form's editor ID, or its form ID in hex when the game kept none.
std::string FormName(TESForm* apForm)
{
    if (!apForm)
        return std::string();
    const char* p = apForm->GetFormEditorID();
    return p && *p ? std::string(p) : Hex(apForm->GetFormID());
}

float WrapDegrees(float afDeg)
{
    afDeg = fmodf(afDeg, 360.0f);
    return afDeg < 0.0f ? afDeg + 360.0f : afDeg;
}

CameraInfo GetCameraInfo()
{
    CameraInfo k;
    SceneGraph* pGraph = Main::GetWorldSceneGraph();
    NiCamera* pCamera = pGraph ? pGraph->GetCamera() : nullptr;
    if (pCamera)
    {
        k.kPos = pCamera->GetWorldTranslate();
        NiPoint3 kDir = pCamera->GetWorldDirection();
        k.fHeading = WrapDegrees(atan2f(kDir.x, kDir.y) * kDeg);
        k.fPitch = asinf(kDir.z < -1.0f ? 1.0f : kDir.z > 1.0f ? -1.0f : -kDir.z) * kDeg;
        const NiFrustum& f = pCamera->GetViewFrustum();
        if (!f.m_bOrtho)
        {
            k.fFovX = 2.0f * atanf((f.m_fRight - f.m_fLeft) * 0.5f) * kDeg;
            k.fFovY = 2.0f * atanf((f.m_fTop - f.m_fBottom) * 0.5f) * kDeg;
        }
    }
    if (pPlayer && pPlayer->IsFlyCam())  // what `cam` set, exactly, so a reply's camera can be replayed
    {
        k.bFree = true;
        k.kPos = pPlayer->GetFlyCamPos();
        k.fHeading = WrapDegrees(pPlayer->GetFlyCamHeading() * kDeg);
        k.fPitch = pPlayer->GetFlyCamPitch() * kDeg;
    }
    return k;
}

namespace
{
void WriteCamera(JsonWriter& w, const CameraInfo& k)
{
    w.BeginObject();
    w.Member("x", k.kPos.x).Member("y", k.kPos.y).Member("z", k.kPos.z);
    w.Member("heading", k.fHeading).Member("pitch", k.fPitch);
    w.Member("fov", k.fFovX).Member("fov_y", k.fFovY);
    w.MemberBool("free", k.bFree);
    w.EndObject();
}

void SetGameHour(float afHour)
{
    if (TESGlobal* pHour = (TESGlobal*)TESForm::GetFormByNumericID(0x38))
        pHour->SetValue(afHour);
}

// The open menus (top first, the HUD left out) and the focused tile, for checks that drive menus with key/pad/click.
void WriteMenus(JsonWriter& w)
{
    Interface::enumMenus eTop = Interface::GetTopMenuID();
    auto MenuName = [](SInt32 aiId) {
        Tile* pTile = Tile::GetMenuByClass(aiId);
        const char* p = pTile ? pTile->GetName() : nullptr;
        if (p && *p)
            return std::string(p);
        char ac[16];
        snprintf(ac, sizeof(ac), "%d", (int)aiId);
        return std::string(ac);
    };
    w.MemberBool("overlay", overlay::WantsInput());
    w.Key("menus").BeginArray();
    // Out of menu mode the game keeps some menus flagged visible (the quick keys); only menu mode lists them.
    bool bMenuMode = Interface::GetMenuMode();
    if (bMenuMode && eTop > Interface::eConsoleMenu)
        w.String(MenuName(eTop));
    for (SInt32 i = Interface::eMessageMenu; bMenuMode && i <= Interface::eTextEditMenu; i++)
    {
        if (i == eTop || (i >= Interface::eHUDMainMenu && i <= Interface::eHUDReticle))
            continue;
        if (Interface::IsMenuIDVisible((Interface::enumMenus)i, 0))
            w.String(MenuName(i));
    }
    w.EndArray();
    InterfaceManager* pIM = InterfaceManager::Instance(false, true);
    Tile* pFocus = pIM ? pIM->GetCurrentFocusTarget() : nullptr;
    if (!pFocus && pIM)
        pFocus = pIM->pOverTileTarget;
    const char* pText = nullptr;
    if (pFocus)
    {
        pText = pFocus->GetString(Tile::eString);
        for (NiTListItem<Tile*>* p = pFocus->xChildren.m_pkHead; (!pText || !*pText) && p; p = p->m_pkNext)
            pText = p->m_element ? p->m_element->GetString(Tile::eString) : nullptr;
    }
    w.Member("focus", pFocus && pFocus->GetName() ? pFocus->GetName() : "");
    w.Member("focus_text", pText ? pText : "");
    Tile* pOver = pIM ? pIM->GetMouseOverTarget() : nullptr;
    w.Member("over", pOver && pOver->GetName() ? pOver->GetName() : "");
    w.MemberBool("pad_ui", PAD_UI());
}

// ---- state ---------------------------------------------------------------------------------------------------------
CommandStatus CmdState(Command& c)
{
    JsonWriter& w = c.kResult;
    w.BeginObject();
    bool bWorld = InWorld();
    w.MemberBool("in_world", bWorld);
    w.MemberBool("loading", pSaveLoadGame && pSaveLoadGame->GetLoading());
    w.MemberBool("menu", Interface::GetMenuMode());
    w.Member("fps", s_fFrameMs > 0.0 ? 1000.0 / s_fFrameMs : 0.0).Member("frame_ms", s_fFrameMs);
    const char* pStatus = StatusText();  // what the status line shows now ("": hidden)
    w.Member("status", pStatus ? pStatus : "");
    w.MemberBool("world_frozen", WorldHeld());
    WriteMenus(w);
    if (bWorld)
    {
        TESObjectCELL* pCell = pPlayer->GetParentCell();
        TESWorldSpace* pWorld = pCell->GetWorldSpace();
        NiPoint3 kPos = pPlayer->GetLocationOnReference();
        w.MemberBool("interior", pWorld == nullptr);
        w.Member("worldspace", pWorld ? FormName(pWorld) : std::string());
        if (pWorld)
        {
            char ac[32];
            snprintf(ac, sizeof(ac), "%d,%d", (int)floorf(kPos.x / 4096.0f), (int)floorf(kPos.y / 4096.0f));
            w.Member("cell", ac);
        }
        else
            w.Member("cell", FormName(pCell));
        w.Key("player").BeginObject();
        w.Member("x", kPos.x).Member("y", kPos.y).Member("z", kPos.z);
        w.Member("heading", WrapDegrees(pPlayer->GetAngleOnReference().z * kDeg));
        w.Member("pitch", pPlayer->GetAngleOnReference().x * kDeg);
        w.EndObject();
        w.Key("camera");
        WriteCamera(w, GetCameraInfo());
        Sky* pSky = Sky::GetInstance();
        w.Member("hour", pSky ? pSky->GetCurrentGameHour() : 0.0f);
        w.Member("weather", pSky && pSky->GetCurrentWeather() ? FormName(pSky->GetCurrentWeather()) : std::string());
        w.MemberBool("collision", !TES::QCollisionDisableFlag());
    }
    w.EndObject();
    return CMD_DONE;
}

// ---- settings ------------------------------------------------------------------------------------------------------
// Settings the Video menu's Apply picks up (a new device or swapchain); the rest that no overlay row shows are read
// at startup.
const char* const kApplySettings[] = {"iSize W:Display",      "iSize H:Display",  "bFull Screen:Display",
                                      "iMultiSample:Display", "iAdapter:Display", "iPresentInterval:Display",
                                      "bBorderless:Display"};

// "Display:iMaxFPS" (as bench.py and vibctl write it) to the game's "iMaxFPS:Display".
std::string GameKey(const std::string& akName)
{
    size_t i = akName.find(':');
    if (i == std::string::npos)
        return akName;
    std::string kLeft = akName.substr(0, i), kRight = akName.substr(i + 1);
    // The key starts with its type letter in lower case; a section starts upper case.
    if (!kLeft.empty() && islower((unsigned char)kLeft[0]) && !kRight.empty() && isupper((unsigned char)kRight[0]))
        return akName;
    return kRight + ":" + kLeft;
}

std::string ValueText(Setting* apSetting)
{
    char ac[64];
    switch (Setting::DataType(apSetting->Key()))
    {
        case Setting::ST_BINARY: return apSetting->uValue.b ? "1" : "0";
        case Setting::ST_INT: snprintf(ac, sizeof(ac), "%d", (int)apSetting->uValue.i); return ac;
        case Setting::ST_UINT: snprintf(ac, sizeof(ac), "%u", (unsigned)apSetting->uValue.u); return ac;
        case Setting::ST_FLOAT: snprintf(ac, sizeof(ac), "%g", apSetting->uValue.f); return ac;
        case Setting::ST_STRING: return apSetting->uValue.str ? apSetting->uValue.str : "";
        default: snprintf(ac, sizeof(ac), "0x%08X", (unsigned)apSetting->uValue.u); return ac;
    }
}

Setting* FindSetting(Command& c, std::string& arKey)
{
    arKey = GameKey(c.Arg("name"));
    Setting* p = arKey.empty() ? nullptr : SettingT<INISettingCollection>::stCollection.GetPtr(arKey.c_str());
    if (!p)
        c.Fail("unknown setting " + c.Arg("name"), "unknown");
    return p;
}

// The external Section:key form of a game key.
std::string DisplayKey(const char* apKey)
{
    std::string k = apKey;
    size_t i = k.find(':');
    return i == std::string::npos ? k : k.substr(i + 1) + ":" + k.substr(0, i);
}

const char* Applies(Setting* apSetting)
{
    if (overlay::IsBound(&apSetting->uValue) || PlayerOptions::IsMember(apSetting) ||
        !_stricmp(apSetting->Key(), "bOriginalOblivion:General"))
        return "live";  // members and Original Oblivion itself are read every frame
    for (const char* p : kApplySettings)
        if (!_stricmp(p, apSetting->Key()))
            return "apply";
    return "restart";
}

// "active" (and "needs" when false): whether the overlay row of this value has an effect now (overlay::SetDependency).
void WriteActive(JsonWriter& w, const void* apValue)
{
    const char* pNeeds = nullptr;
    bool bActive = overlay::IsActive(apValue, &pNeeds);
    w.MemberBool("active", bActive);
    if (!bActive)
        w.Member("needs", pNeeds ? pNeeds : "");
}

// Parses akValue for the setting's type and, with abStore, stores it; false with arError for a value it cannot take.
bool StoreValue(Setting* p, const std::string& kValue, bool abStore, std::string& arError)
{
    char* pEnd = nullptr;
    switch (Setting::DataType(p->Key()))
    {
        case Setting::ST_BINARY:
        {
            bool bOn = kValue == "1" || !_stricmp(kValue.c_str(), "true") || !_stricmp(kValue.c_str(), "on");
            bool bOff = kValue == "0" || !_stricmp(kValue.c_str(), "false") || !_stricmp(kValue.c_str(), "off");
            if (!bOn && !bOff)
                return arError = "not a boolean: " + kValue, false;
            if (abStore)
                p->uValue.b = bOn;
            return true;
        }
        case Setting::ST_INT:
        {
            long v = strtol(kValue.c_str(), &pEnd, 0);
            if (pEnd == kValue.c_str() || *pEnd)
                return arError = "not an integer: " + kValue, false;
            if (abStore)
                p->uValue.i = (SInt32)v;
            return true;
        }
        case Setting::ST_UINT:
        {
            unsigned long v = strtoul(kValue.c_str(), &pEnd, 0);
            if (pEnd == kValue.c_str() || *pEnd)
                return arError = "not an integer: " + kValue, false;
            if (abStore)
                p->uValue.u = (UInt32)v;
            return true;
        }
        case Setting::ST_FLOAT:
        {
            double v = strtod(kValue.c_str(), &pEnd);
            if (pEnd == kValue.c_str() || *pEnd)
                return arError = "not a number: " + kValue, false;
            if (abStore)
                p->uValue.f = (float)v;
            return true;
        }
        case Setting::ST_STRING:
            if (abStore)
                *p = kValue.c_str();
            return true;
        default: return arError = "setting type not supported: " + DisplayKey(p->Key()), false;
    }
}

CommandStatus CmdGet(Command& c)
{
    std::string kKey;
    Setting* p = FindSetting(c, kKey);
    if (!p)
        return CMD_FAILED;
    c.kResult.BeginObject().Member("name", DisplayKey(p->Key()));
    SInt32 iStored = 0;
    if (PlayerOptions::IsForced(p) && PlayerOptions::StoredValue(p, iStored))
    {
        // Original Oblivion holds it at its vanilla value: "value" is the player's own, "live" what the game uses.
        c.kResult.Member("value", std::to_string(iStored)).Member("live", ValueText(p));
    }
    else
        c.kResult.Member("value", ValueText(p));
    c.kResult.Member("applies", Applies(p));
    WriteActive(c.kResult, &p->uValue);
    c.kResult.EndObject();
    return CMD_DONE;
}

// The newest frame a shader module was compiled or a pipeline created in (0: none yet).
uint64_t LastBuildFrame()
{
    uint64_t a = LastEventFrame(EV_SHADER), b = LastEventFrame(EV_PIPELINE);
    return a > b ? a : b;
}

CommandStatus CmdSet(Command& c)
{
    std::string kKey;
    Setting* p = FindSetting(c, kKey);
    if (!p)
        return CMD_FAILED;
    if (!c.Has("value"))
        return c.Fail("set needs a value", "args");
    std::string kOld = ValueText(p), kError;
    if (!StoreValue(p, c.Arg("value"), true, kError))
        return c.Fail(kError, "args");  // checked first: a bad value changes nothing
    std::string kName = DisplayKey(p->Key()), kNew = ValueText(p);
    const char* pApplies = Applies(p);
    Event(EV_SETTING, "%s %s -> %s (%s)", kName.c_str(), kOld.c_str(), kNew.c_str(), pApplies);
    // The reply waits until the value has been drawn (README "Live control"): this frame reads it, so once the frame
    // counter has moved on it was presented. A value that builds a shader, pipeline or resource lazily waits until no
    // shader or pipeline event for 2 frames, at most 1 s. applied_frame is the last frame that built something for it
    // (the set's own frame when nothing was built).
    const void* pValue = &p->uValue;
    std::string kStatus = "set " + kName + " " + kOld + " -> " + kNew;
    if (strcmp(pApplies, "live"))
        kStatus += std::string(" (needs ") + (strcmp(pApplies, "apply") ? "restart" : "Apply") + ")";
    c.kPoll = [kName, kOld, kNew, pApplies, pValue, kStatus](Command& c) {
        uint64_t uiApplied = LastBuildFrame();
        if (uiApplied < c.uiStartFrame)
            uiApplied = c.uiStartFrame;
        bool bIdle = GetFrame() >= uiApplied + 2;
        if (!bIdle && Now() - c.fStarted < 1.0)
            return CMD_PENDING;
        c.kResult.BeginObject().Member("name", kName).Member("old", kOld).Member("value", kNew);
        c.kResult.Member("applies", pApplies);
        WriteActive(c.kResult, pValue);
        c.kResult.Member("applied_frame", (unsigned long long)uiApplied);
        if (!bIdle)
            c.kResult.MemberBool("still_building", true);  // 1 s ran out while shaders or pipelines were built
        c.kResult.EndObject();
        const char* pNeeds = nullptr;
        c.kStatus = overlay::IsActive(pValue, &pNeeds) ? kStatus : kStatus + " (inactive: needs " + pNeeds + ")";
        return CMD_DONE;
    };
    return CMD_PENDING;
}

// ---- rows ----------------------------------------------------------------------------------------------------------
// Every overlay setting row (sliders, checkboxes, choice lists) with its Section:Key name, for the settings sweep.
struct RowsContext
{
    JsonWriter* pWriter;
    std::vector<std::pair<const void*, Setting*>> kSettings;  // bound value -> setting
    int iRows = 0;
    std::vector<std::string> kUnnamed;  // rows bound to something that is not an ini setting
};

void WriteRow(const overlay::RowInfo& k, void* apContext)
{
    RowsContext& x = *(RowsContext*)apContext;
    Setting* pSetting = nullptr;
    for (const auto& e : x.kSettings)
        if (e.first == k.pValue)
            pSetting = e.second;
    if (!pSetting)
    {
        x.kUnnamed.push_back(std::string(k.pSection) + " / " + k.pLabel);
        return;
    }
    JsonWriter& w = *x.pWriter;
    const char* pKind = k.eKind == overlay::RowInfo::INT    ? "int"
                        : k.eKind == overlay::RowInfo::BOOL ? "bool"
                                                            : "choice";
    w.BeginObject().Member("section", k.pSection).Member("label", k.pLabel);
    w.Member("name", DisplayKey(pSetting->Key())).Member("kind", pKind);
    if (k.eKind == overlay::RowInfo::INT)
        w.Member("min", k.iMin).Member("max", k.iMax);
    else if (k.eKind == overlay::RowInfo::CHOICE)
    {
        w.Key("choices").BeginArray();
        for (int i = 0; i <= k.iMax; i++)
            w.String(k.ppNames && k.ppNames[i] ? k.ppNames[i] : "");
        w.EndArray();
    }
    w.Member("value", ValueText(pSetting)).MemberBool("active", k.bActive);
    if (!k.bActive)
        w.Member("needs", k.pNeeds ? k.pNeeds : "");
    w.EndObject();
    x.iRows++;
}

CommandStatus CmdRows(Command& c)
{
    RowsContext x;
    x.pWriter = &c.kResult;
    for (BSSimpleList<Setting*>* p = &SettingT<INISettingCollection>::stCollection.SettingsA; p; p = p->m_pkNext)
        if (p->m_item)
            x.kSettings.push_back(std::make_pair((const void*)&p->m_item->uValue, p->m_item));
    c.kResult.BeginObject().Key("rows").BeginArray();
    overlay::ForEachRow(WriteRow, &x);
    c.kResult.EndArray().Member("count", x.iRows).Key("unnamed").BeginArray();
    for (const std::string& k : x.kUnnamed)
        c.kResult.String(k);
    c.kResult.EndArray().EndObject();
    char ac[64];
    snprintf(ac, sizeof(ac), "rows: %d setting rows", x.iRows);
    c.kStatus = ac;
    return CMD_DONE;
}

// ---- console -------------------------------------------------------------------------------------------------------
CommandStatus CmdConsole(Command& c)
{
    std::string kCmd = c.Arg("command");
    if (kCmd.empty())
        return c.Fail("console needs a command", "args");
    if (!InWorld())
        return c.Fail("not in the world", "state");
    // The calling reference: --ref, else the console's selected one (prid, a click), as the game's console runs it.
    TESObjectREFR* pRef = nullptr;
    if (c.Has("ref"))
    {
        std::string kError, kCode;
        pRef = ResolveRef(c.Arg("ref"), kError, kCode);
        if (!pRef)
            return c.Fail(kError, kCode.c_str());
    }
    else if (InterfaceManager* pIM = InterfaceManager::Instance(false, true))
        pRef = PRIV(pIM, InterfaceManager_pPickRef);
    s_kCaptured.clear();
    s_bCapturing = true;
    FpsUnlock::RunCommand(kCmd.c_str(), pRef);
    s_bCapturing = false;
    JsonWriter& w = c.kResult;
    w.BeginObject().Member("command", kCmd).Member("ref", pRef ? Hex(pRef->GetFormID()) : std::string());
    w.Key("lines").BeginArray();
    for (const std::string& k : s_kCaptured)
        w.String(k);
    w.EndArray().Member("note", "lines printed in later frames are not captured").EndObject();
    c.kStatus = "console " + kCmd + (s_kCaptured.empty() ? std::string() : ": " + s_kCaptured.back());
    s_kCaptured.clear();
    return CMD_DONE;
}

// ---- camera, marks and focus ---------------------------------------------------------------------------------------
void PlaceCamera(float x, float y, float z, float afHeadingDeg, float afPitchDeg)
{
    pPlayer->SetFlyCam(NiPoint3(x, y, z), afHeadingDeg / kDeg, afPitchDeg / kDeg);
}

CommandStatus CmdCam(Command& c)
{
    if (!InWorld())
        return c.Fail("not in the world", "state");
    if (c.Arg("off") == "1")
    {
        if (pPlayer->IsFlyCam())
            pPlayer->ToggleFlyCam();
        c.kResult.BeginObject().MemberBool("free", false).EndObject();
        c.kStatus = "camera back to the player";
        return CMD_DONE;
    }
    for (const char* k : {"x", "y", "z"})
        if (!c.Has(k))
            return c.Fail("cam needs x y z [heading pitch]", "args");
    CameraInfo kNow = GetCameraInfo();
    float fHeading = (float)c.Num("heading", kNow.fHeading), fPitch = (float)c.Num("pitch", kNow.fPitch);
    PlaceCamera((float)c.Num("x", 0), (float)c.Num("y", 0), (float)c.Num("z", 0), fHeading, fPitch);
    c.kResult.BeginObject().Key("camera");
    WriteCamera(c.kResult, GetCameraInfo());
    c.kResult.EndObject();
    char ac[120];
    snprintf(ac, sizeof(ac), "cam %.0f %.0f %.0f %.1f %.1f", c.Num("x", 0), c.Num("y", 0), c.Num("z", 0), fHeading,
             fPitch);
    c.kStatus = ac;
    return CMD_DONE;
}

std::string Trim(const std::string& s)
{
    size_t b = s.find_first_not_of(" \t\r\n"), e = s.find_last_not_of(" \t\r\n");
    return b == std::string::npos ? std::string() : s.substr(b, e - b + 1);
}

// Viblivion-marks.txt in the working folder (F10 Cheats > Teleport > Mark spot), as bench.py reads it.
std::vector<Mark> ReadMarks()
{
    std::vector<Mark> k;
    FILE* f = fopen("Viblivion-marks.txt", "r");
    if (!f)
        return k;
    char acLine[512];
    while (fgets(acLine, sizeof(acLine), f))
    {
        std::string s = acLine;
        if (Trim(s).empty() || Trim(s)[0] == ';')
            continue;
        std::vector<std::string> kField;
        size_t uiStart = 0, uiBar;
        while ((uiBar = s.find('|', uiStart)) != std::string::npos)
        {
            kField.push_back(Trim(s.substr(uiStart, uiBar - uiStart)));
            uiStart = uiBar + 1;
        }
        kField.push_back(Trim(s.substr(uiStart)));
        if (kField.size() < 6)
            continue;
        Mark m;
        m.kName = kField[0];
        size_t uiSpace = kField[1].find(' ');
        if (uiSpace == std::string::npos)
            continue;
        m.kKind = kField[1].substr(0, uiSpace);
        m.kPlace = Trim(kField[1].substr(uiSpace + 1));
        if (sscanf(kField[2].c_str(), "%f %f %f", &m.x, &m.y, &m.z) != 3 ||
            sscanf(kField[3].c_str(), "%f %f", &m.fHeading, &m.fPitch) != 2)
            continue;
        m.fHour = (float)atof(kField[4].c_str());
        m.iMode = atoi(kField[5].c_str());
        k.push_back(m);
    }
    fclose(f);
    return k;
}
}  // namespace

bool FindMark(const std::string& akName, Mark& arMark, std::string& arError)
{
    std::vector<Mark> kMarks = ReadMarks();
    const Mark* pMark = nullptr;
    for (const Mark& m : kMarks)
        if (m.kName == akName)
            pMark = &m;
    if (!pMark)
        for (const Mark& m : kMarks)  // as bench.py: an exact name, else the last one it starts
            if (akName.size() && !_strnicmp(m.kName.c_str(), akName.c_str(), akName.size()))
                pMark = &m;
    if (!pMark)
    {
        std::string kList;
        for (const Mark& m : kMarks)
            kList += (kList.empty() ? "" : ", ") + m.kName;
        arError = "no mark \"" + akName + "\" in Viblivion-marks.txt; marks: " + (kList.empty() ? "none" : kList);
        return false;
    }
    arMark = *pMark;
    return true;
}

bool MarkIsHere(const Mark& m)
{
    TESObjectCELL* pCell = pPlayer->GetParentCell();
    TESWorldSpace* pWorld = pCell->GetWorldSpace();
    return m.kKind == "interior" ? !pWorld && FormName(pCell) == m.kPlace : pWorld && FormName(pWorld) == m.kPlace;
}

namespace
{

// Puts the player (and for a free-camera mark, the camera) at the mark, in the place the player is in now.
void ApplyMark(const Mark& m)
{
    bool bWantCollisionOff = m.iMode != 0;  // bench: with the free camera too, so the player floats there
    if (bWantCollisionOff != TES::QCollisionDisableFlag())
        FpsUnlock::RunCommand("tcl");
    char ac[96];
    snprintf(ac, sizeof(ac), "player.setpos x %.0f", m.x);
    FpsUnlock::RunCommand(ac);
    snprintf(ac, sizeof(ac), "player.setpos y %.0f", m.y);
    FpsUnlock::RunCommand(ac);
    snprintf(ac, sizeof(ac), "player.setpos z %.0f", m.z);
    FpsUnlock::RunCommand(ac);
    snprintf(ac, sizeof(ac), "player.setangle z %.1f", m.fHeading);
    FpsUnlock::RunCommand(ac);
    snprintf(ac, sizeof(ac), "player.setangle x %.1f", m.fPitch);
    FpsUnlock::RunCommand(ac);
    if (m.iMode == 2)
        PlaceCamera(m.x, m.y, m.z, m.fHeading, m.fPitch);
    else if (pPlayer->IsFlyCam())
        pPlayer->ToggleFlyCam();
    SetGameHour(m.fHour);
}

void WriteMark(Command& c, const Mark& m)
{
    JsonWriter& w = c.kResult;
    w.BeginObject().Member("name", m.kName).Member("kind", m.kKind).Member("place", m.kPlace);
    w.Member("x", m.x).Member("y", m.y).Member("z", m.z).Member("heading", m.fHeading).Member("pitch", m.fPitch);
    w.Member("hour", m.fHour).Member("mode", m.iMode);
    if (m.iMode == 2)
    {
        w.Key("camera");
        WriteCamera(w, GetCameraInfo());
    }
    w.EndObject();
    c.kStatus = "mark " + m.kName;
}

CommandStatus CmdMark(Command& c)
{
    if (!InWorld())
        return c.Fail("not in the world", "state");
    Mark m;
    std::string kError;
    if (!FindMark(c.Arg("name"), m, kError))
        return c.Fail(kError, "unknown");
    if (MarkIsHere(m))
    {
        ApplyMark(m);
        WriteMark(c, m);
        return CMD_DONE;
    }
    // Another place: coc for an interior; cow for another worldspace's cell, the CenterOnCell path coc takes
    // (player.positionworld into ICMarketDistrict from City Isle stalled on the load screen).
    char ac[200];
    if (m.kKind == "interior")
        snprintf(ac, sizeof(ac), "coc %s", m.kPlace.c_str());
    else
        snprintf(ac, sizeof(ac), "cow %s %d %d", m.kPlace.c_str(), (int)floorf(m.x / 4096.0f),
                 (int)floorf(m.y / 4096.0f));
    FpsUnlock::RunCommand(ac);
    // The load takes some frames; then a short settle so the cell is attached before the player is placed.
    auto kSettled = std::make_shared<uint64_t>(0);
    c.kPoll = [m, kSettled](Command& c) {
        if (Now() - c.fStarted > 30.0)
            return c.Fail("mark: the load did not finish in 30 s", "timeout");
        if (!InWorld() || Interface::GetMenuMode())
        {
            *kSettled = 0;
            return CMD_PENDING;
        }
        if (!*kSettled)
            *kSettled = GetFrame();
        if (GetFrame() - *kSettled < 30)
            return CMD_PENDING;
        ApplyMark(m);
        WriteMark(c, m);
        return CMD_DONE;
    };
    return CMD_PENDING;
}

CommandStatus CmdFocus(Command& c)
{
    if (!InWorld())
        return c.Fail("not in the world", "state");
    std::string kError, kCode;
    TESObjectREFR* pRef = ResolveRef(c.Arg("ref"), kError, kCode);
    if (!pRef)
        return c.Fail(kError, kCode.c_str());
    UInt32 uiId = pRef->GetFormID();
    NiAVObject* p3D = pRef->Get3D();
    std::string kAngle = c.Arg("angle", "45");
    const NiBound& kBound = p3D->GetWorldBound();
    CameraInfo kNow = GetCameraInfo();
    float fFov = kNow.fFovX > 0.0f && kNow.fFovY > 0.0f ? (kNow.fFovX < kNow.fFovY ? kNow.fFovX : kNow.fFovY) : 60.0f;
    float fRadius = kBound.m_fRadius > 1.0f ? kBound.m_fRadius : 1.0f;
    float fDist = fRadius / sinf(fFov * 0.5f / kDeg) * 1.15f;
    float fRefHeading = pRef->GetAngleOnReference().z * kDeg;
    // Camera heading and pitch (positive looks down), relative to the reference's own facing.
    float fHeading, fPitch;
    if (kAngle == "front")
        fHeading = fRefHeading + 180.0f, fPitch = 0.0f;
    else if (kAngle == "side")
        fHeading = fRefHeading - 90.0f, fPitch = 0.0f;  // from its right, looking left
    else if (kAngle == "top")
        fHeading = fRefHeading + 180.0f, fPitch = 89.0f;
    else if (kAngle == "45")
        fHeading = fRefHeading + 225.0f, fPitch = 30.0f;  // front-right, 30 degrees above
    else
        return c.Fail("angle must be front, side, top or 45", "args");
    fHeading = WrapDegrees(fHeading);
    float fH = fHeading / kDeg, fP = fPitch / kDeg;
    NiPoint3 kDir(sinf(fH) * cosf(fP), cosf(fH) * cosf(fP), -sinf(fP));
    NiPoint3 kCentre = kBound.m_kCenter;
    NiPoint3 kPos(kCentre.x - kDir.x * fDist, kCentre.y - kDir.y * fDist, kCentre.z - kDir.z * fDist);
    PlaceCamera(kPos.x, kPos.y, kPos.z, fHeading, fPitch);

    TESBoundObject* pBase = pRef->GetObjectReference();
    TESModel* pModel = pBase && pModelLoader ? pModelLoader->GetModelForBoundObject(pBase, pRef) : nullptr;
    const char* pName = pBase ? TESFullName::GetFullName((TESForm*)pBase) : nullptr;
    JsonWriter& w = c.kResult;
    w.BeginObject().Member("ref", Hex(uiId)).Member("editor_id", FormName(pRef));
    w.Key("base").BeginObject().Member("id", pBase ? Hex(pBase->GetFormID()) : std::string());
    w.Member("editor_id", pBase ? FormName(pBase) : std::string()).Member("name", pName ? pName : "").EndObject();
    w.Member("model", pModel && pModel->GetModel() ? pModel->GetModel() : "");
    w.Key("bound").BeginObject().Member("x", kCentre.x).Member("y", kCentre.y).Member("z", kCentre.z);
    w.Member("radius", fRadius).EndObject();
    w.Member("angle", kAngle).Key("camera");
    CameraInfo kCam = GetCameraInfo();
    WriteCamera(w, kCam);
    w.EndObject();
    std::string kLabel = pName && *pName ? std::string(pName) : FormName(pBase ? (TESForm*)pBase : (TESForm*)pRef);
    c.kStatus = "focus " + Hex(uiId) + " " + kLabel + " (" + kAngle + ")";
    return CMD_DONE;
}

// ---- wait ----------------------------------------------------------------------------------------------------------
CommandStatus CmdWait(Command& c)
{
    std::string kWhat = c.Arg("what");
    double fTimeout = c.Num("timeout", 60.0);
    uint64_t uiFrames = (uint64_t)c.Num("frames", 0);
    double fSeconds = c.Num("seconds", 0.0);
    int iIdle = (int)c.Num("idle_frames", 30);
    if (kWhat != "in-world" && kWhat != "frames" && kWhat != "seconds" && kWhat != "shaders-idle" && kWhat != "fade")
        return c.Fail("wait in-world | frames N | seconds S | shaders-idle | fade", "args");
    c.kPoll = [=](Command& c) {
        bool bDone;
        if (kWhat == "in-world")
            bDone = InWorld() && !Interface::GetMenuMode();
        else if (kWhat == "frames")
            bDone = GetFrame() >= c.uiStartFrame + uiFrames;
        else if (kWhat == "seconds")
            bDone = Now() >= c.fStarted + fSeconds;
        else if (kWhat == "fade")  // a load's fade from black: its loading menu closed, the fader not let go yet
            bDone = InWorld() && pFaderManager && pFaderManager->IsFaderVisible(FADER_TO_BLACK) &&
                    !Tile::GetMenuByClass(Interface::eLoadingMenu);
        else
        {
            uint64_t uiLast = LastEventFrame(EV_SHADER);
            if (LastEventFrame(EV_PIPELINE) > uiLast)
                uiLast = LastEventFrame(EV_PIPELINE);
            if (c.uiStartFrame > uiLast)
                uiLast = c.uiStartFrame;
            bDone = GetFrame() >= uiLast + (uint64_t)iIdle;
        }
        if (bDone)
        {
            c.kResult.BeginObject()
                .Member("what", kWhat)
                .Member("frames", (unsigned long long)(GetFrame() - c.uiStartFrame));
            c.kResult.Member("seconds", Now() - c.fStarted).EndObject();
            return CMD_DONE;
        }
        if (Now() - c.fStarted > fTimeout)
        {
            char ac[120];
            snprintf(ac, sizeof(ac), "wait %s: timed out after %g s", kWhat.c_str(), fTimeout);
            return c.Fail(ac, "timeout");
        }
        return CMD_PENDING;
    };
    return c.kPoll(c);  // may hold already (wait in-world in the world)
}

// ---- events --------------------------------------------------------------------------------------------------------
CommandStatus CmdEvents(Command& c)
{
    std::string kType = c.Arg("type");
    int iType = -1;
    if (!kType.empty())
    {
        for (int i = 0; i < EV_COUNT; i++)
            if (kType == EventTypeName(i))
                iType = i;
        if (iType < 0)
            return c.Fail("unknown event type " + kType +
                              " (load setting shader pipeline cell validation warning command)",
                          "args");
    }
    uint64_t uiAfter = (uint64_t)c.Num("after", 0);
    double fFrom = c.Has("since") ? Now() - c.Num("since", 0.0) : -1.0;
    int iMax = (int)c.Num("max", 500);
    static EventRecord s_akEvents[4096];
    uint64_t uiDropped = 0;
    int n = ReadEvents(uiAfter, s_akEvents, 4096, &uiDropped);
    std::vector<const EventRecord*> kHits;
    for (int i = 0; i < n; i++)
        if ((iType < 0 || s_akEvents[i].iType == iType) && s_akEvents[i].fTime >= fFrom)
            kHits.push_back(&s_akEvents[i]);
    size_t uiFirst = kHits.size() > (size_t)iMax ? kHits.size() - (size_t)iMax : 0;  // the newest iMax
    JsonWriter& w = c.kResult;
    w.BeginObject().Member("now", Now()).Member("last", (unsigned long long)(n ? s_akEvents[n - 1].uiSeq : uiAfter));
    w.Member("dropped", (unsigned long long)uiDropped).Member("skipped", (unsigned long long)uiFirst);
    w.Key("events").BeginArray();
    for (size_t i = uiFirst; i < kHits.size(); i++)
    {
        const EventRecord& e = *kHits[i];
        w.BeginObject().Member("seq", (unsigned long long)e.uiSeq).Member("t", e.fTime);
        w.Member("frame", (unsigned long long)e.uiFrame).Member("type", EventTypeName(e.iType));
        w.Member("text", e.acText).EndObject();
    }
    w.EndArray().EndObject();
    return CMD_DONE;
}

// ---- shot ----------------------------------------------------------------------------------------------------------
CommandStatus CmdShot(Command& c)
{
    rhi::ShotRegion kRegion = {};
    if (c.Has("x0"))
    {
        kRegion.x0 = (int)c.Num("x0", 0), kRegion.y0 = (int)c.Num("y0", 0);
        kRegion.x1 = (int)c.Num("x1", 0), kRegion.y1 = (int)c.Num("y1", 0);
        if (kRegion.x1 <= kRegion.x0 || kRegion.y1 <= kRegion.y0)
            return c.Fail("shot region needs x0 < x1 and y0 < y1", "args");
    }
    kRegion.fScale = (float)c.Num("scale", 1.0);
    if (kRegion.fScale <= 0.0f || kRegion.fScale > 1.0f)
        return c.Fail("scale must be in (0, 1]", "args");
    std::string kPath = c.Arg("path");
    if (kPath.empty())
    {
        char ac[64];
        snprintf(ac, sizeof(ac), "Shots/shot-%06llu.png", (unsigned long long)GetFrame());
        CreateDirectoryA("Shots", nullptr);
        kPath = ac;
    }
    uint32_t uiBefore = rhi::ScreenshotsDone(nullptr, nullptr, nullptr);
    rhi::RequestScreenshot(kPath.c_str(), &kRegion);
    char acCwd[1024] = {};
    std::string kFull = kPath;
    if (kPath[0] != '/' && kPath.find(':') == std::string::npos && GetCurrentDirectoryA(sizeof(acCwd), acCwd))
        kFull = std::string(acCwd) + "/" + kPath;
    c.kPoll = [uiBefore, kFull](Command& c) {
        bool bOk = false;
        int w = 0, h = 0;
        if (rhi::ScreenshotsDone(&bOk, &w, &h) == uiBefore)
        {
            if (Now() - c.fStarted > 10.0)
                return c.Fail("shot: no frame was presented in 10 s", "timeout");
            return CMD_PENDING;
        }
        if (!bOk)
            return c.Fail("shot: writing " + kFull + " failed");
        c.kResult.BeginObject().Member("path", kFull).Member("width", w).Member("height", h).EndObject();
        c.kStatus = "shot " + kFull.substr(kFull.find_last_of("/\\") + 1);
        return CMD_DONE;
    };
    return CMD_PENDING;
}

// ---- input: key, pad, click ----------------------------------------------------------------------------------------
// Each presses, holds for `hold` ms (default 60, and at least two frames, so a poll sees it), releases, and replies a
// frame after the release, so the next command sees the result of the press.
int ParseMods(const std::string& akMods)
{
    int iMods = 0;
    if (akMods.find("shift") != std::string::npos)
        iMods |= port::INPUT_MOD_SHIFT;
    if (akMods.find("ctrl") != std::string::npos)
        iMods |= port::INPUT_MOD_CTRL;
    if (akMods.find("alt") != std::string::npos)
        iMods |= port::INPUT_MOD_ALT;
    return iMods;
}

const char* const kModKeys[3] = {"Left Shift", "Left Ctrl", "Left Alt"};

void SendMods(int aiMods, bool abDown)
{
    for (int i = 0; i < 3; i++)
        if (aiMods & (1 << i))
            port::InputSendKey(kModKeys[i], 0, abDown);
}

// Holds, then calls apfnRelease once, then replies a frame later. afSettle: seconds to wait before the press
// (apfnPress), for a virtual pad that SDL reports only after its first frames.
CommandStatus PressAndRelease(Command& c, double afHoldMs, double afSettle, const std::function<void()>& akPress,
                              const std::function<void()>& akRelease)
{
    afHoldMs = afHoldMs < 0.0 ? 0.0 : afHoldMs;
    struct Step
    {
        int iPhase = 0;
        double fAt = 0.0;
        uint64_t uiFrame = 0;
    };
    auto pStep = std::make_shared<Step>();
    if (afSettle <= 0.0)
    {
        akPress();
        pStep->iPhase = 1;
        pStep->fAt = Now();
        pStep->uiFrame = GetFrame();
    }
    else
        pStep->fAt = Now() + afSettle;
    c.kPoll = [pStep, afHoldMs, akPress, akRelease](Command& c) {
        Step& s = *pStep;
        if (s.iPhase == 0)
        {
            if (Now() < s.fAt)
                return CMD_PENDING;
            akPress();
            s.iPhase = 1, s.fAt = Now(), s.uiFrame = GetFrame();
            return CMD_PENDING;
        }
        if (s.iPhase == 1)
        {
            if ((Now() - s.fAt) * 1000.0 < afHoldMs || GetFrame() < s.uiFrame + 2)
                return CMD_PENDING;
            akRelease();
            s.iPhase = 2, s.uiFrame = GetFrame();
            return CMD_PENDING;
        }
        if (GetFrame() < s.uiFrame + 2)
            return CMD_PENDING;
        c.kResult.EndObject();
        return CMD_DONE;
    };
    return CMD_PENDING;
}

CommandStatus CmdKey(Command& c)
{
    std::string kName = c.Arg("key");
    if (kName.empty())
        return c.Fail("key KEY [--mod shift|ctrl|alt] [--hold MS]", "args");
    int iMods = ParseMods(c.Arg("mod"));
    if (!port::InputKeyKnown(kName.c_str()))
        return c.Fail("unknown key " + kName + " (known: " + port::InputKeyNames() + ")", "args");
    c.kResult.BeginObject().Member("key", kName).Member("mods", iMods);
    c.kStatus = "key " + (iMods ? c.Arg("mod") + "+" : std::string()) + kName;
    return PressAndRelease(
        c, c.Num("hold", 60.0), 0.0,
        [kName, iMods] {
            SendMods(iMods, true);
            port::InputSendKey(kName.c_str(), iMods, true);
        },
        [kName, iMods] {
            port::InputSendKey(kName.c_str(), iMods, false);
            SendMods(iMods, false);
        });
}

CommandStatus CmdPad(Command& c)
{
    static bool s_bAttached = false;
    std::string kName = c.Arg("button");
    if (kName.empty())
        return c.Fail(std::string("pad BUTTON [--hold MS] (") + FpsUnlock::PadNames() + ")", "args");
    if (!FpsUnlock::PadButtonByName(kName.c_str(), false))  // attaches the virtual pad on first use
        return c.Fail("unknown pad button " + kName + " (known: " + FpsUnlock::PadNames() + ")", "args");
    double fSettle = s_bAttached ? 0.0 : 1.0;  // SDL reports a new virtual pad after a frame or two
    s_bAttached = true;
    c.kResult.BeginObject().Member("button", kName);
    c.kStatus = "pad " + kName;
    return PressAndRelease(
        c, c.Num("hold", 100.0), fSettle, [kName] { FpsUnlock::PadButtonByName(kName.c_str(), true); },
        [kName] { FpsUnlock::PadButtonByName(kName.c_str(), false); });
}

CommandStatus MouseClick(Command& c, float fX, float fY);

CommandStatus CmdClick(Command& c)
{
    if (!c.Has("x") || !c.Has("y"))
        return c.Fail("click X Y [--right] [--hold MS] (back buffer pixels, as a full-size shot)", "args");
    return MouseClick(c, (float)c.Num("x", 0.0), (float)c.Num("y", 0.0));
}

// A mouse press and release at a back buffer point (click, and ui click --mouse).
CommandStatus MouseClick(Command& c, float fX, float fY)
{
    UInt32 uiW = (UInt32)InterfaceManager::GetRealScreenWidth(), uiH = (UInt32)InterfaceManager::GetRealScreenHeight();
    if (fX < 0.0f || fY < 0.0f || fX >= uiW || fY >= uiH)
        return c.Fail("click outside the image", "args");
    int iButton = c.Has("right") && c.Arg("right") != "false" && c.Arg("right") != "0" ? 1 : 0;
    // The game's menus follow their own cursor (moved by the relative mouse) and pick the tile under it only on a frame
    // that saw it move: SetCursorPos flags that only when the position changes, and a menu that opens clears it
    // (GetDefaultFocus). So the cursor is put there and flagged as moving at the press, whose button event arrives the
    // next frame, after that frame's pick.
    auto Point = [=] {
        if (InterfaceManager* pIM = InterfaceManager::Instance(false, true))
        {
            pIM->SetCursorPos(fX / uiW, fY / uiH);
            pIM->bMouseInMotion = true;
        }
    };
    Point();
    c.kResult.BeginObject().Member("x", fX).Member("y", fY).Member("button", iButton ? "right" : "left");
    char ac[64];
    snprintf(ac, sizeof(ac), "click %d %d", (int)fX, (int)fY);
    c.kStatus = ac;
    // A frame for the menus to find the tile under the new cursor before the press.
    return PressAndRelease(
        c, c.Num("hold", 60.0), 0.05,
        [=] {
            Point();
            port::InputSendMouseButton(iButton, fX, fY, uiW, uiH, true);
        },
        [=] { port::InputSendMouseButton(iButton, fX, fY, uiW, uiH, false); });
}

// ---- ui ------------------------------------------------------------------------------------------------------------
// The menus as tiles: list what can be clicked in the top menu with its place on screen, activate one by its id, name
// or text the way the pad's A does (the game's own activate path: sound, click traits, the menu's DoClick), or click
// its centre with the mouse; open a menu through the buttons a player would use.
std::string Lower(std::string k)
{
    for (char& ch : k)
        ch = (char)tolower((unsigned char)ch);
    return k;
}

struct UiTile
{
    Tile* pTile;
    std::string kName, kText;
    int iID;
    bool bTarget;
    float fX, fY, fW, fH;  // back buffer pixels, top left and size
    float fAlpha, fUser0;  // what menus use for selection and state (a tab's highlight, a greyed row)
};

// The tile's text and its visible children's (a row's label and value), joined with " | ".
void TileTexts(Tile* apTile, int aiDepth, std::string& rk)
{
    const char* p = apTile->GetString(Tile::eString);
    if (p && *p && rk.find(p) == std::string::npos)
        rk += std::string(rk.empty() ? "" : " | ") + p;
    for (NiTListItem<Tile*>* pItem = apTile->xChildren.m_pkHead; aiDepth > 0 && pItem; pItem = pItem->m_pkNext)
        if (pItem->m_element && !(pItem->m_element->GetModel() && pItem->m_element->GetModel()->GetAppCulled()))
            TileTexts(pItem->m_element, aiDepth - 1, rk);
}

std::string TileText(Tile* apTile, int aiDepth)
{
    std::string k;
    TileTexts(apTile, aiDepth, k);
    return k;
}

void CollectTiles(Tile* apTile, bool abAll, std::vector<UiTile>& rkOut, int aiDepth)
{
    // Tile booleans are 2 (true) and 1 (false); a hidden tile's model is culled, which IsVisible reads up the parents.
    if (!apTile || aiDepth > 24 || (apTile->GetModel() && apTile->GetModel()->GetAppCulled()))
        return;
    bool bTarget = apTile->GetFloat(Tile::eTarget) == 2.0f;
    if (bTarget || abAll)
    {
        UiTile k;
        k.pTile = apTile;
        k.kName = apTile->GetName() ? apTile->GetName() : "";
        k.kText = TileText(apTile, 4);
        k.iID = (int)apTile->GetFloat(Tile::eID);
        k.bTarget = bTarget;
        k.fAlpha = apTile->GetFloat(Tile::eAlpha);
        k.fUser0 = apTile->GetFloat(Tile::eUser0);
        // Menu space: x to the right from the screen's centre, z up; a tile's node sits at its top left.
        float fSW = InterfaceManager::GetRealScreenWidth(), fSH = InterfaceManager::GetRealScreenHeight();
        // World units are the base canvas: the interface root already scales by the UI scale.
        float fUI = InterfaceManager::QUIScale();
        float fKX = fSW / (InterfaceManager::GetScreenWidth() * fUI),
              fKY = fSH / (InterfaceManager::GetScreenHeight() * fUI);
        // A tile without locus keeps its node at its parent's place and moves its shapes by x, y (Tile::Update).
        NiNode* pModel = apTile->GetModel();
        NiPoint3 kAt = pModel ? pModel->GetWorldTranslate() : NiPoint3(0.0f, 0.0f, 0.0f);
        float fScale = pModel ? pModel->GetWorldTransform().m_fScale : 1.0f;
        InterfaceManager* pIM = InterfaceManager::Instance(false, true);
        if (apTile->GetFloat(Tile::eLocus) != 2.0f && (!pIM || apTile->GetParent() != pIM->GetMenusRoot()))
        {
            kAt.x += apTile->GetFloat(Tile::eX) * fScale;
            kAt.z -= apTile->GetFloat(Tile::eY) * fScale;
        }
        k.fX = fSW * 0.5f + kAt.x * fKX;
        k.fY = fSH * 0.5f - kAt.z * fKY;
        k.fW = apTile->GetFloat(Tile::eWidth) * fScale * fKX;
        k.fH = apTile->GetFloat(Tile::eHeight) * fScale * fKY;
        rkOut.push_back(k);
    }
    for (NiTListItem<Tile*>* p = apTile->xChildren.m_pkHead; p; p = p->m_pkNext)
        CollectTiles(p->m_element, abAll, rkOut, aiDepth + 1);
}

std::string MenuTileName(SInt32 aiClass)
{
    Tile* pTile = Tile::GetMenuByClass(aiClass);
    return pTile && pTile->GetName() ? pTile->GetName() : std::string();
}

// The menu to work in: --menu NAME (its tile name, any case, "Menu" optional) or the top menu.
Tile* UiMenu(Command& c)
{
    std::string kWant = Lower(c.Arg("menu"));
    if (kWant.empty())
        return Interface::GetMenuMode() ? Tile::GetMenuByClass(Interface::GetTopMenuID()) : nullptr;
    for (SInt32 i = Interface::eMessageMenu; i <= Interface::eTextEditMenu; i++)
    {
        std::string k = Lower(MenuTileName(i));
        if (!k.empty() && (k == kWant || k == kWant + "menu") && Interface::IsMenuIDVisible((Interface::enumMenus)i, 0))
            return Tile::GetMenuByClass(i);
    }
    return nullptr;
}

void WriteTile(JsonWriter& w, const UiTile& k)
{
    w.BeginObject().Member("id", k.iID).Member("name", k.kName).Member("text", k.kText);
    w.MemberBool("target", k.bTarget);
    w.Member("x", (int)k.fX).Member("y", (int)k.fY).Member("w", (int)k.fW).Member("h", (int)k.fH);
    w.Member("cx", (int)(k.fX + k.fW * 0.5f)).Member("cy", (int)(k.fY + k.fH * 0.5f));
    w.Member("alpha", k.fAlpha).Member("user0", k.fUser0).EndObject();
}

// Finds a clickable tile: #ID; else the name; else the text or one of its " | " parts; else a part of the text (any
// case). Among several, the one with the shortest text wins: a row before the list that holds it.
const UiTile* FindTile(const std::vector<UiTile>& akTiles, const std::string& akQuery, int& riMatches)
{
    riMatches = 0;
    if (akQuery.size() > 1 && akQuery[0] == '#')
    {
        int iID = (int)strtol(akQuery.c_str() + 1, nullptr, 10);
        const UiTile* pFound = nullptr;
        for (const UiTile& k : akTiles)
            if (k.iID == iID && (riMatches++, !pFound))
                pFound = &k;
        return pFound;
    }
    std::string kQuery = Lower(akQuery);
    auto Part = [&](const std::string& akText) {
        std::string k = " | " + Lower(akText) + " | ";
        return k.find(" | " + kQuery + " | ") != std::string::npos;
    };
    for (int iPass = 0; iPass < 3; iPass++)
    {
        const UiTile* pFound = nullptr;
        for (const UiTile& k : akTiles)
        {
            bool b = iPass == 0   ? Lower(k.kName) == kQuery
                     : iPass == 1 ? Part(k.kText)
                                  : Lower(k.kText).find(kQuery) != std::string::npos;
            if (!b)
                continue;
            riMatches++;
            if (!pFound || k.kText.size() < pFound->kText.size())
                pFound = &k;
        }
        if (pFound)
            return pFound;
    }
    return nullptr;
}

// Activates a tile as the pad's A does.
void Activate(Tile* apTile)
{
    if (InterfaceManager* pIM = InterfaceManager::Instance(false, true))
        pIM->SetCurrentFocusTarget(apTile, 0xFE1, 0);
}

// Waits a few frames for the menus to settle and adds them to the result.
CommandStatus AfterFrames(Command& c, int aiFrames)
{
    uint64_t uiUntil = GetFrame() + aiFrames;
    c.kPoll = [uiUntil](Command& c) {
        if (GetFrame() < uiUntil)
            return CMD_PENDING;
        WriteMenus(c.kResult);
        c.kResult.EndObject();
        return CMD_DONE;
    };
    return CMD_PENDING;
}

struct OpenStep
{
    const char* pName;
    SInt32 iClass;  // the menu this step opens
    SInt32 iParent;  // the menu its button is in (0: none, the step creates it)
    int iButton;  // that button's id
};
const OpenStep kOpenSteps[] = {
    {"pause", Interface::ePauseMenu, 0, 0},
    {"options", Interface::eOptionsMenu, Interface::ePauseMenu, 7},
    {"save", Interface::eSaveMenu, Interface::ePauseMenu, 4},
    {"load", Interface::eLoadMenu, Interface::ePauseMenu, 5},
    {"gameplay", Interface::eGameplayMenu, Interface::eOptionsMenu, 5},
    {"video", Interface::eVideoMenu, Interface::eOptionsMenu, 6},
    {"gamefeel", Interface::eVideoMenu, Interface::eOptionsMenu, 10},  // the Game Feel page, in the Video menu's host
    {"audio", Interface::eAudioMenu, Interface::eOptionsMenu, 7},
    {"controls", Interface::eControlsMenu, Interface::eOptionsMenu, 8},
};

const OpenStep* FindOpenStep(const std::string& akName)
{
    for (const OpenStep& k : kOpenSteps)
        if (akName == k.pName)
            return &k;
    return nullptr;
}

// A menu takes clicks once it has faded in: a press while it fades lands on whatever had the focus.
bool MenuSettled(Tile* apMenu)
{
    Menu* pMenu = apMenu ? apMenu->GetMenu() : nullptr;
    return pMenu && pMenu->xFadeState == Menu::FADE_SHOWN;
}

bool MenuOnTop(SInt32 aiClass)
{
    return Interface::GetMenuMode() && Interface::GetTopMenuID() == aiClass &&
           MenuSettled(Tile::GetMenuByClass(aiClass));
}

CommandStatus UiOpen(Command& c)
{
    std::string kName = Lower(c.Arg("arg"));
    const OpenStep* pTarget = FindOpenStep(kName);
    if (!pTarget)
    {
        std::string kKnown;
        for (const OpenStep& k : kOpenSteps)
            kKnown += std::string(kKnown.empty() ? "" : ", ") + k.pName;
        return c.Fail("ui open MENU (" + kKnown + ")", "args");
    }
    // The chain from the pause menu down to the target.
    auto pChain = std::make_shared<std::vector<const OpenStep*>>();
    for (const OpenStep* p = pTarget; p;)
    {
        pChain->insert(pChain->begin(), p);
        const OpenStep* pUp = nullptr;
        for (const OpenStep& k : kOpenSteps)
            if (p->iParent && k.iClass == p->iParent)
                pUp = &k;
        p = pUp;
    }
    c.kResult.BeginObject().Member("menu", kName);
    c.kStatus = "ui open " + kName;
    struct State
    {
        size_t uiStep = 0;
        double fClickedAt = -1.0, fStart = 0.0;
    };
    auto pState = std::make_shared<State>();
    pState->fStart = Now();
    c.kPoll = [pChain, pState, pTarget](Command& c) {
        State& s = *pState;
        if (Now() - s.fStart > 8.0)
            return c.Fail(std::string("ui open: ") + pTarget->pName + " did not open (top menu " +
                              MenuTileName(Interface::GetTopMenuID()) + ")",
                          "timeout");
        // Skip the steps whose menu is already open: start below the deepest one on top or visible.
        while (s.uiStep < pChain->size() && s.fClickedAt < 0.0)
        {
            bool bLater = false;
            for (size_t i = s.uiStep + 1; i < pChain->size(); i++)
                bLater |= MenuOnTop((*pChain)[i]->iClass);
            if (!bLater && !MenuOnTop((*pChain)[s.uiStep]->iClass))
                break;
            s.uiStep++;
        }
        if (s.uiStep >= pChain->size())
        {
            WriteMenus(c.kResult);
            c.kResult.EndObject();
            return CMD_DONE;
        }
        const OpenStep& k = *(*pChain)[s.uiStep];
        if (MenuOnTop(k.iClass))
        {
            s.uiStep++, s.fClickedAt = -1.0;
            return CMD_PENDING;
        }
        if (s.fClickedAt >= 0.0 && Now() - s.fClickedAt < 1.5)
            return CMD_PENDING;  // the menu fades in
        if (!k.iParent)
        {
            if (Interface::GetMenuMode())
                return c.Fail("ui open: another menu is open (" + MenuTileName(Interface::GetTopMenuID()) +
                                  "); close it first",
                              "state");
            PauseMenu::Create();
        }
        else
        {
            if (!MenuOnTop(k.iParent))
                return CMD_PENDING;
            std::vector<UiTile> kTiles;
            CollectTiles(Tile::GetMenuByClass(k.iParent), false, kTiles, 0);
            const UiTile* pButton = nullptr;
            for (const UiTile& t : kTiles)
                if (t.iID == k.iButton)
                    pButton = &t;
            if (!pButton)
                return CMD_PENDING;  // not built yet
            Activate(pButton->pTile);
        }
        s.fClickedAt = Now();
        return CMD_PENDING;
    };
    return CMD_PENDING;
}

CommandStatus UiClose(Command& c)
{
    // Back to the game the way a player leaves: the top menu's Return (or Back, Exit, Done) each time it has faded
    // in, Escape where a menu has none.
    c.kResult.BeginObject();
    c.kStatus = "ui close";
    struct State
    {
        double fStart = 0.0, fLast = -10.0;
    };
    auto pState = std::make_shared<State>();
    pState->fStart = Now();
    c.kPoll = [pState](Command& c) {
        State& s = *pState;
        if (!Interface::GetMenuMode())
        {
            WriteMenus(c.kResult);
            c.kResult.EndObject();
            return CMD_DONE;
        }
        if (Now() - s.fStart > 10.0)
            return c.Fail("ui close: still in menu mode (top menu " + MenuTileName(Interface::GetTopMenuID()) + ")",
                          "timeout");
        Tile* pTop = Tile::GetMenuByClass(Interface::GetTopMenuID());
        if (!MenuSettled(pTop) || Now() - s.fLast < 0.3)
            return CMD_PENDING;
        s.fLast = Now();
        std::vector<UiTile> kTiles;
        CollectTiles(pTop, false, kTiles, 0);
        const UiTile* pBack = nullptr;
        int iMatches = 0;
        for (const char* p : {"return", "back", "exit", "done"})
            if (!pBack)
                pBack = FindTile(kTiles, p, iMatches);
        if (pBack && Lower(pBack->kText).find(" | ") == std::string::npos)
            Activate(pBack->pTile);
        else
        {
            port::InputSendKey("Escape", 0, true);
            port::InputSendKey("Escape", 0, false);
        }
        return CMD_PENDING;
    };
    return CMD_PENDING;
}

CommandStatus CmdUi(Command& c)
{
    std::string kVerb = c.Arg("verb");
    if (kVerb == "open")
        return UiOpen(c);
    if (kVerb == "close")
        return UiClose(c);
    if (kVerb != "list" && kVerb != "click" && kVerb != "find" && kVerb != "hover")
        return c.Fail("ui list|find|click|hover|open|close ...", "args");
    Tile* pMenu = UiMenu(c);
    if (!pMenu)
        return c.Fail(c.Has("menu") ? "ui: no open menu " + c.Arg("menu") : "ui: no menu open", "state");
    bool bAll = c.Has("all") && c.Arg("all") != "false";
    std::vector<UiTile> kTiles;
    CollectTiles(pMenu, bAll, kTiles, 0);
    if (kVerb == "list")
    {
        JsonWriter& w = c.kResult;
        w.BeginObject().Member("menu", pMenu->GetName() ? pMenu->GetName() : "");
        w.Key("tiles").BeginArray();
        for (const UiTile& k : kTiles)
            WriteTile(w, k);
        w.EndArray().EndObject();
        return CMD_DONE;
    }
    std::string kQuery = c.Arg("arg");
    if (kQuery.empty())
        return c.Fail("ui " + kVerb + " #ID|NAME|TEXT [--menu NAME] [--mouse]", "args");
    int iMatches = 0;
    const UiTile* pTile = FindTile(kTiles, kQuery, iMatches);
    if (!pTile)
        return c.Fail("ui: nothing clickable matches \"" + kQuery + "\" in " +
                          (pMenu->GetName() ? pMenu->GetName() : "") + " (ui list shows what is there)",
                      "not-found");
    if (kVerb == "find")
    {
        c.kResult.BeginObject().Member("menu", pMenu->GetName() ? pMenu->GetName() : "").Member("matches", iMatches);
        c.kResult.Key("tile");
        WriteTile(c.kResult, *pTile);
        c.kResult.EndObject();
        return CMD_DONE;
    }
    if (kVerb == "hover")
    {
        // The menu cursor over the tile's centre, flagged as moving for a few frames so the menu picks it, and the
        // focus set as the D-pad does (after pad input the menus follow the focus and ignore the cursor).
        float fX = pTile->fX + pTile->fW * 0.5f, fY = pTile->fY + pTile->fH * 0.5f;
        Tile* pHover = pTile->pTile;
        auto Point = [fX, fY] {
            if (InterfaceManager* pIM = InterfaceManager::Instance(false, true))
            {
                pIM->SetCursorPos(fX / InterfaceManager::GetRealScreenWidth(),
                                  fY / InterfaceManager::GetRealScreenHeight());
                pIM->bMouseInMotion = true;
            }
        };
        Point();
        if (InterfaceManager* pIM = InterfaceManager::Instance(false, true))
            pIM->SetCurrentFocusTarget(pHover, 0xFDD, 0);
        c.kResult.BeginObject().MemberBool("hover", true).Member("matches", iMatches).Key("tile");
        WriteTile(c.kResult, *pTile);
        c.kStatus = "ui hover " + (pTile->kText.empty() ? pTile->kName : pTile->kText);
        uint64_t uiUntil = GetFrame() + 4;
        c.kPoll = [Point, uiUntil](Command& c) {
            if (GetFrame() < uiUntil)
            {
                Point();
                return CMD_PENDING;
            }
            WriteMenus(c.kResult);
            c.kResult.EndObject();
            return CMD_DONE;
        };
        return CMD_PENDING;
    }
    bool bMouse = c.Has("mouse") && c.Arg("mouse") != "false";
    UiTile kTile = *pTile;
    std::function<CommandStatus(Command&)> kAct = [bMouse, kTile, iMatches](Command& c) {
        if (bMouse)
            return MouseClick(c, kTile.fX + kTile.fW * 0.5f, kTile.fY + kTile.fH * 0.5f);
        c.kResult.BeginObject().Member("matches", iMatches).Key("tile");
        WriteTile(c.kResult, kTile);
        c.kStatus = "ui click " + (kTile.kText.empty() ? kTile.kName : kTile.kText);
        Activate(kTile.pTile);
        return AfterFrames(c, 3);
    };
    if (MenuSettled(pMenu))
        return kAct(c);
    // Waits for the menu to fade in (3 s at most). kAct replaces this poll, so it runs from a copy and nothing of this
    // lambda is touched after it.
    double fStart = Now();
    c.kPoll = [kAct, pMenu, fStart](Command& c) {
        if (!MenuSettled(pMenu) && Now() - fStart < 3.0)
            return CMD_PENDING;
        std::function<CommandStatus(Command&)> kRun = kAct;
        return kRun(c);
    };
    return CMD_PENDING;
}

// ---- misc ----------------------------------------------------------------------------------------------------------
CommandStatus CmdPing(Command& c)
{
    c.kResult.BeginObject().Member("protocol", 1).MemberBool("in_world", InWorld());
    c.kResult.Member("time", Now()).EndObject();
    return CMD_DONE;
}

CommandStatus CmdOverlay(Command& c)
{
    std::string kState = c.Arg("state");
    if (kState != "on" && kState != "off")
        return c.Fail("overlay on|off", "args");
    overlay::Show(kState == "on");
    c.kResult.BeginObject().MemberBool("visible", kState == "on").EndObject();
    c.kStatus = "overlay " + kState;
    return CMD_DONE;
}

CommandStatus CmdQuit(Command& c)
{
    // The reply goes out this frame; the game quits the next.
    int iReleased = ReleaseAllFrozen();
    c.kResult.BeginObject().MemberBool("quitting", true).Member("released", iReleased).EndObject();
    c.kPoll = [](Command& c) {
        FpsUnlock::Quit();
        return CMD_DONE;
    };
    return CMD_PENDING;
}

struct Entry
{
    const char* pName;
    CommandStatus (*pfn)(Command&);
};
const Entry kCommands[] = {
    {"ping", CmdPing},       {"state", CmdState},
    {"get", CmdGet},         {"set", CmdSet},
    {"console", CmdConsole}, {"cam", CmdCam},
    {"mark", CmdMark},       {"focus", CmdFocus},
    {"wait", CmdWait},       {"events", CmdEvents},
    {"shot", CmdShot},       {"quit", CmdQuit},
    {"overlay", CmdOverlay}, {"reload-shaders", CmdReloadShaders},
    {"rows", CmdRows},       {"move", CmdMove},
    {"freeze", CmdFreeze},   {"unfreeze", CmdUnfreeze},
    {"ref", CmdRef},         {"refs", CmdRefs},
    {"key", CmdKey},         {"pad", CmdPad},
    {"click", CmdClick},     {"ui", CmdUi},
    {"casters", CmdCasters},
};
}  // namespace

Setting* LookupSetting(const std::string& akName)
{
    std::string kKey = GameKey(akName);
    return kKey.empty() ? nullptr : SettingT<INISettingCollection>::stCollection.GetPtr(kKey.c_str());
}

std::string SettingName(Setting* apSetting) { return DisplayKey(apSetting->Key()); }
std::string SettingValue(Setting* apSetting) { return ValueText(apSetting); }
const char* SettingApplies(Setting* apSetting) { return Applies(apSetting); }

bool SetSetting(Setting* apSetting, const std::string& akValue, bool abStore, std::string& arError)
{
    std::string kOld = ValueText(apSetting);
    if (!StoreValue(apSetting, akValue, abStore, arError))
        return false;
    if (abStore)
        Event(EV_SETTING, "%s %s -> %s (%s)", DisplayKey(apSetting->Key()).c_str(), kOld.c_str(),
              ValueText(apSetting).c_str(), Applies(apSetting));
    return true;
}

uint64_t LastSettingBuildFrame() { return LastBuildFrame(); }

void CommandsFrame()
{
    double fNow = Now();
    if (s_fLastFrame > 0.0)
    {
        s_afRecent[s_iRecent] = (fNow - s_fLastFrame) * 1000.0;
        s_iRecent = (s_iRecent + 1) % 30;
        s_iRecentCount = s_iRecentCount < 30 ? s_iRecentCount + 1 : 30;
        double fSum = 0.0;
        for (int i = 0; i < s_iRecentCount; i++)
            fSum += s_afRecent[i];
        s_fFrameMs = fSum / s_iRecentCount;
    }
    s_fLastFrame = fNow;

    // Load phases as events, so slow ones show in data: the main menu, a load starting, in the world, shaders idle
    // (no shader compiled and no pipeline created for 30 frames after reaching the world).
    static bool s_bMenuSeen, s_bWasLoading, s_bWasInWorld, s_bIdleSeen;
    static uint64_t s_uiInWorldFrame;
    static TESObjectCELL* s_pLastCell;
    bool bLoading = pSaveLoadGame && pSaveLoadGame->GetLoading();
    bool bInWorld = InWorld() && !Interface::GetMenuMode();
    if (!s_bMenuSeen && !bInWorld && !bLoading && Interface::GetMenuMode())
    {
        s_bMenuSeen = true;
        Event(EV_LOAD, "main menu at %.2f s", fNow);
    }
    if (bLoading && !s_bWasLoading)  // a load that spans frames; the harness's save load posts its own
        Event(EV_LOAD, "load started at %.2f s", fNow);
    if (bInWorld && !s_bWasInWorld)
    {
        Event(EV_LOAD, "in world at %.2f s", fNow);
        s_bIdleSeen = false;
        s_uiInWorldFrame = GetFrame();
    }
    if (bInWorld && !s_bIdleSeen)
    {
        uint64_t uiLast = LastEventFrame(EV_SHADER) > LastEventFrame(EV_PIPELINE) ? LastEventFrame(EV_SHADER)
                                                                                  : LastEventFrame(EV_PIPELINE);
        if (uiLast < s_uiInWorldFrame)
            uiLast = s_uiInWorldFrame;
        if (GetFrame() >= uiLast + 30)
        {
            s_bIdleSeen = true;
            Event(EV_LOAD, "shaders idle at %.2f s", fNow);
        }
    }
    WorldFrame(bLoading);
    s_bWasLoading = bLoading;
    s_bWasInWorld = bInWorld;
    TESObjectCELL* pCell = InWorld() ? pPlayer->GetParentCell() : nullptr;
    if (pCell != s_pLastCell && pCell)
    {
        TESWorldSpace* pWorld = pCell->GetWorldSpace();
        NiPoint3 kPos = pPlayer->GetLocationOnReference();
        if (pWorld)
            Event(EV_CELL, "player in %s %d,%d", FormName(pWorld).c_str(), (int)floorf(kPos.x / 4096.0f),
                  (int)floorf(kPos.y / 4096.0f));
        else
            Event(EV_CELL, "player in interior %s", FormName(pCell).c_str());
    }
    s_pLastCell = pCell;
}

CommandStatus RunChannelCommand(Command& c)
{
    for (const Entry& e : kCommands)
        if (c.kName == e.pName)
            return e.pfn(c);
    bool bHandled = false;
    CommandStatus eProbe = RunProbeCommand(c, bHandled);
    if (bHandled)
        return eProbe;
    std::string kList;
    for (const Entry& e : kCommands)
        kList += std::string(kList.empty() ? "" : " ") + e.pName;
    kList += std::string(" ") + kProbeCommandNames;
    return c.Fail("unknown command " + c.kName + " (" + kList + ")", "unknown");
}

void ConsoleLine(const char* apFormat, va_list aArgs)
{
    if (!s_bCapturing)
        return;
    char acLine[1024];
    vsnprintf(acLine, sizeof(acLine), apFormat, aArgs);
    s_kCaptured.push_back(acLine);
}
}  // namespace devtools
