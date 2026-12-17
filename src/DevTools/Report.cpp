// Issue reports (add-issue-report-bundle, docs/live-control.md "Issue reports"): Shift+F10 or F10 > Debug > Report
// issue saves a bundle in Viblivion-reports/<yyyymmdd-hhmmss>-<place>/ (next to Viblivion-marks.txt, in the working
// folder):
//   report.json  the state (place, player, camera, hour, weather), the crosshair's pick and casters answers
//   shot.png     the frame without the overlay
//   events.txt   the last 200 events;  rhi-tail.log  the last 200 RHI.log lines
//   Oblivion.ini the settings as they were;  <save>.ess  a save of the game at that moment
//   repro.chk    a check that starts a run from the bundle, holds the world and probes the crosshair
// The bundle is built over a few frames at the safe point, through the channel's own commands (state, pick, casters,
// shot, events, console save), so it holds what vibctl would have answered. Only in a loaded world.
#include "DevTools/DevTools.h"
#include "DevTools/Channel.h"
#include "DevTools/Json.h"
#include "DevTools/World.h"
#include "BSShared/BSUtilities.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESWorldSpace.h"

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <deque>
#include <memory>
#include <string>
#include <vector>

extern SettingT<INISettingCollection> sLocalSavePath;

namespace devtools
{
namespace
{
struct Step
{
    const char* pKey;      // its member in report.json (null: not stored)
    std::string kName;     // the channel command
    std::string kArgs;     // its arguments as JSON
};

struct Report
{
    std::string kDir, kName, kSave;
    std::vector<Step> kSteps;
    size_t uiStep = 0;
    std::unique_ptr<Command> pRunning;
    std::vector<std::pair<std::string, std::string>> kResults;  // key, JSON text (or an error object)
    int iPhase = 0;            // 0 the steps, 1 waiting for the save file, 2 done
    double fSaveAsked = 0.0;
    long lLastSize = -1;
    int iStable = 0;
};

bool s_bRequested;
std::unique_ptr<Report> s_pReport;
char s_acLastDir[512];

std::string Quote(const std::string& akText)
{
    JsonWriter w;
    w.String(akText);
    return w.kOut;
}

std::string Cwd()
{
    char ac[1024];
    return getcwd(ac, sizeof(ac)) ? std::string(ac) : std::string(".");
}

long FileSize(const std::string& akPath)
{
    struct stat st;
    return stat(akPath.c_str(), &st) == 0 ? (long)st.st_size : -1;
}

bool CopyFile(const std::string& akFrom, const std::string& akTo)
{
    FILE* pIn = fopen(akFrom.c_str(), "rb");
    if (!pIn)
        return false;
    FILE* pOut = fopen(akTo.c_str(), "wb");
    if (!pOut)
    {
        fclose(pIn);
        return false;
    }
    char ac[65536];
    size_t n;
    while ((n = fread(ac, 1, sizeof(ac), pIn)) > 0)
        fwrite(ac, 1, n, pOut);
    fclose(pIn);
    fclose(pOut);
    return true;
}

// The last lines of a text file.
void Tail(const std::string& akFrom, const std::string& akTo, int aiLines)
{
    FILE* pIn = fopen(akFrom.c_str(), "rb");
    if (!pIn)
        return;
    std::deque<std::string> kLines;
    char ac[4096];
    while (fgets(ac, sizeof(ac), pIn))
    {
        kLines.push_back(ac);
        if ((int)kLines.size() > aiLines)
            kLines.pop_front();
    }
    fclose(pIn);
    if (FILE* pOut = fopen(akTo.c_str(), "wb"))
    {
        for (const std::string& k : kLines)
            fputs(k.c_str(), pOut);
        fclose(pOut);
    }
}

std::string Place()
{
    TESObjectCELL* pCell = pPlayer ? pPlayer->GetParentCell() : nullptr;
    TESWorldSpace* pWorld = pCell ? pCell->GetWorldSpace() : nullptr;
    const char* p = pWorld ? pWorld->GetFormEditorID() : pCell ? pCell->GetFormEditorID() : nullptr;
    std::string k = p && *p ? p : "unknown";
    for (char& ch : k)
        if (!isalnum((unsigned char)ch) && ch != '-' && ch != '_')
            ch = '_';
    return k;
}

void Begin()
{
    s_pReport.reset(new Report);
    Report& r = *s_pReport;
    time_t t = time(nullptr);
    struct tm kTm = *localtime(&t);
    char acStamp[32];
    strftime(acStamp, sizeof(acStamp), "%Y%m%d-%H%M%S", &kTm);
    r.kName = std::string(acStamp) + "-" + Place();
    mkdir("Viblivion-reports", 0755);
    r.kDir = Cwd() + "/Viblivion-reports/" + r.kName;
    mkdir(r.kDir.c_str(), 0755);
    r.kSave = std::string("vibreport-") + acStamp;
    r.kSteps = {
        {"state", "state", "{}"},
        {"pick", "pick", "{}"},  // no x, y: the crosshair (the frame's centre)
        {"casters", "casters", "{\"ref\":\"crosshair\"}"},
        {nullptr, "shot", "{\"path\":" + Quote(r.kDir + "/shot.png") + ",\"scale\":0.5}"},
        {"events", "events", "{\"max\":200}"},
        {nullptr, "console", "{\"command\":" + Quote("SaveGame " + r.kSave) + "}"},
    };
    SetStatus("report: collecting " + r.kName);
}

// Runs the steps one after another, a pending one polled once per frame.
bool RunSteps(Report& r)
{
    while (r.uiStep < r.kSteps.size())
    {
        Step& s = r.kSteps[r.uiStep];
        CommandStatus e;
        if (!r.pRunning)
        {
            r.pRunning.reset(new Command);
            Command& c = *r.pRunning;
            c.kName = s.kName;
            std::string kError;
            // casters asks for the reference pick found at the crosshair (the crosshair has none in the free camera).
            if (s.kName == "casters")
            {
                JsonValue kPick;
                for (const auto& k : r.kResults)
                    if (k.first == "pick")
                        JsonParse(k.second, kPick, kError);
                const JsonValue* pDraw = kPick.Get("draw");
                const JsonValue* pRef = pDraw ? pDraw->Get("reference") : nullptr;
                if (pRef && pRef->Get("ref"))
                    s.kArgs = "{\"ref\":" + Quote(pRef->Get("ref")->Text()) + "}";
            }
            JsonParse(s.kArgs, c.kArgs, kError);
            c.fStarted = Now();
            c.uiStartFrame = GetFrame();
            e = RunChannelCommand(c);
        }
        else
            e = r.pRunning->kPoll(*r.pRunning);
        if (e == CMD_PENDING && r.pRunning->kPoll)
            return false;
        if (s.pKey)
        {
            Command& c = *r.pRunning;
            std::string kValue = e == CMD_DONE ? (c.kResult.kOut.empty() ? "{}" : c.kResult.kOut)
                                               : "{\"error\":" + Quote(c.kError) + "}";
            r.kResults.push_back(std::make_pair(std::string(s.pKey), kValue));
        }
        r.pRunning.reset();
        r.uiStep++;
    }
    return true;
}

const JsonValue* Path(const JsonValue& akRoot, std::initializer_list<const char*> akKeys)
{
    const JsonValue* p = &akRoot;
    for (const char* k : akKeys)
        if (!(p = p->Get(k)))
            return nullptr;
    return p;
}

void Finish(Report& r)
{
    // The settings as they are now: the game writes its ini when a setting changes; write it once more and copy it.
    INISettingCollection& kIni = SettingT<INISettingCollection>::stCollection;
    ((SettingCollection<Setting>*)&kIni)->WriteSettingsToFile(kIni.pSettingFile);
    CopyFile(kIni.pSettingFile, r.kDir + "/Oblivion.ini");
    Tail("RHI.log", r.kDir + "/rhi-tail.log", 200);
    // events.txt from the events step; report.json from the rest.
    JsonValue kState, kPick, kEvents;
    std::string kError;
    std::string kJson = "{\"name\":" + Quote(r.kName) + ",\"frame\":" + std::to_string(GetFrame()) +
                        ",\"save\":" + Quote(r.kSave + ".ess");
    for (const auto& k : r.kResults)
    {
        if (k.first == "events")
        {
            JsonParse(k.second, kEvents, kError);
            if (FILE* f = fopen((r.kDir + "/events.txt").c_str(), "wb"))
            {
                if (const JsonValue* pList = kEvents.Get("events"))
                    for (const JsonValue& e : pList->kArray)
                    {
                        const JsonValue *pT = e.Get("t"), *pType = e.Get("type"), *pText = e.Get("text");
                        fprintf(f, "%10.2f %-10s %s\n", pT ? pT->fValue : 0.0, pType ? pType->Text().c_str() : "",
                                pText ? pText->Text().c_str() : "");
                    }
                fclose(f);
            }
            continue;
        }
        if (k.first == "state")
            JsonParse(k.second, kState, kError);
        if (k.first == "pick")
            JsonParse(k.second, kPick, kError);
        kJson += ",\"" + k.first + "\":" + k.second;
    }
    kJson += "}";
    if (FILE* f = fopen((r.kDir + "/report.json").c_str(), "wb"))
    {
        fputs(kJson.c_str(), f);
        fclose(f);
    }
    // repro.chk: a run from the bundle (its save, its settings, the free camera and the hour put back), the world
    // held, the crosshair probed as the report saw it.
    std::string kChk = "# Reproduction of report " + r.kName +
                       " (written by the report; edit the expectations).\n"
                       "#   toolchain/tools/vibctl/vibctl check " +
                       r.kDir +
                       "/repro.chk\n"
                       "start --report " +
                       r.kDir +
                       " --label repro\n"
                       "wait shaders-idle\nfreeze world\nwait frames 20\n";
    const JsonValue* pX = kPick.Get("x");
    const JsonValue* pY = kPick.Get("y");
    if (pX && pY)
    {
        char ac[64];
        snprintf(ac, sizeof(ac), "pick %d %d\n", (int)pX->fValue, (int)pY->fValue);
        kChk += ac;
        if (const JsonValue* pShader = Path(kPick, {"draw", "shader", "name"}))
            kChk += "expect pick.draw.shader.name == " + pShader->Text() + "\n";
        if (const JsonValue* pRef = Path(kPick, {"draw", "reference", "ref"}))
            kChk += "expect pick.draw.reference.ref == " + pRef->Text() + "\n";
    }
    kChk += "# The fix's expectations, e.g. a setting's effect at the crosshair:\n"
            "#   ab Display:iSomeSetting 0 1 --region crosshair\n"
            "#   expect ab.buffers.world.changed_pct > 1\n"
            "quit\n";
    if (FILE* f = fopen((r.kDir + "/repro.chk").c_str(), "wb"))
    {
        fputs(kChk.c_str(), f);
        fclose(f);
    }
    snprintf(s_acLastDir, sizeof(s_acLastDir), "%s", r.kDir.c_str());
    Event(EV_COMMAND, "report saved: %s", r.kDir.c_str());
    SetStatus("report saved: Viblivion-reports/" + r.kName);
}
}  // namespace

void RequestReport() { s_bRequested = true; }

void ReportFrame()
{
    if (s_bRequested && !s_pReport)
    {
        s_bRequested = false;
        // Only in a loaded world: not in the main menu, not during a load.
        if (!InWorld())
        {
            SetStatus("report: no world loaded", true);
            return;
        }
        Begin();
    }
    if (!s_pReport)
        return;
    Report& r = *s_pReport;
    if (r.iPhase == 0)
    {
        if (!RunSteps(r))
            return;
        r.iPhase = 1;
        r.fSaveAsked = Now();
    }
    if (r.iPhase == 1)
    {
        // The save lands in the Saves folder; once its size holds for a few frames it moves into the bundle, so the
        // save list stays as it was.
        std::string kSaves = std::string(BSUtilities::pPersonalPath) + sLocalSavePath.uValue.str;  // "Saves\\"
        for (char& ch : kSaves)
            if (ch == '\\')
                ch = '/';
        std::string kFile = kSaves + r.kSave + ".ess";
        long lSize = FileSize(kFile);
        if (lSize > 0 && lSize == r.lLastSize)
            r.iStable++;
        else
            r.iStable = 0;
        r.lLastSize = lSize;
        if (r.iStable < 5)
        {
            if (Now() - r.fSaveAsked > 20.0)
            {
                SetStatus("report: the save did not appear; bundle without it", true);
                r.iPhase = 2;
            }
            else
                return;
        }
        if (r.iPhase == 1)
        {
            rename(kFile.c_str(), (r.kDir + "/" + r.kSave + ".ess").c_str());
            std::string kCosave = kSaves + r.kSave + ".obse";
            if (FileSize(kCosave) >= 0)
                rename(kCosave.c_str(), (r.kDir + "/" + r.kSave + ".obse").c_str());
        }
        Finish(r);
        s_pReport.reset();
    }
}

bool ReportBusy() { return s_bRequested || s_pReport != nullptr; }
}  // namespace devtools
