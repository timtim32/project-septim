// Shader reload from DevTools (docs/live-control.md "Shader reload"): the `reload-shaders` command and the file
// watcher, which checks the modification times under the shader source folder every 500 ms and asks for a reload when a
// file changed. Saves within 200 ms are taken together (editors often write twice). The reload itself runs on the
// render worker (rhi::Device::ReloadShaders); this side waits for it and for the passes to build again, then reports
// the files, what was rebuilt and any compile error.
#include "DevTools/DevTools.h"
#include "DevTools/Channel.h"
#include "RHI/RHI.h"
#include "RHI/Vulkan/ShaderSources.h"

#include <atomic>
#include <chrono>
#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#endif
#include <map>
#include <memory>
#include <string.h>
#include <string>
#include <thread>
#include <vector>

namespace devtools
{
namespace
{
std::atomic<bool> s_bReloadWanted{false};

using FileTimes = std::map<std::string, long long>;   // path -> modification time (ns or file time)

// Every .glsl file under the folder (two levels: shaders/<pass>/<name>.glsl, any depth is fine).
void ScanInto(const std::string& akDir, FileTimes& k, int aiDepth)
{
    if (aiDepth > 4)
        return;
#ifdef _WIN32
    WIN32_FIND_DATAA d;
    HANDLE h = FindFirstFileA((akDir + "\\*").c_str(), &d);
    if (h == INVALID_HANDLE_VALUE)
        return;
    do
    {
        std::string kName = d.cFileName;
        if (kName == "." || kName == "..")
            continue;
        std::string kPath = akDir + "/" + kName;
        if (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            ScanInto(kPath, k, aiDepth + 1);
        else if (kName.size() > 5 && kName.compare(kName.size() - 5, 5, ".glsl") == 0)
            k[kPath] = ((long long)d.ftLastWriteTime.dwHighDateTime << 32) | d.ftLastWriteTime.dwLowDateTime;
    } while (FindNextFileA(h, &d));
    FindClose(h);
#else
    DIR* pDir = opendir(akDir.c_str());
    if (!pDir)
        return;
    while (dirent* e = readdir(pDir))
    {
        std::string kName = e->d_name;
        if (kName == "." || kName == "..")
            continue;
        std::string kPath = akDir + "/" + kName;
        struct stat st;
        if (stat(kPath.c_str(), &st) != 0)
            continue;
        if (S_ISDIR(st.st_mode))
            ScanInto(kPath, k, aiDepth + 1);
        else if (kName.size() > 5 && kName.compare(kName.size() - 5, 5, ".glsl") == 0)
        {
#ifdef __APPLE__
            k[kPath] = (long long)st.st_mtimespec.tv_sec * 1000000000LL + st.st_mtimespec.tv_nsec;
#else
            k[kPath] = (long long)st.st_mtim.tv_sec * 1000000000LL + st.st_mtim.tv_nsec;
#endif
        }
    }
    closedir(pDir);
#endif
}

FileTimes Scan(const std::string& akDir)
{
    FileTimes k;
    ScanInto(akDir, k, 0);
    return k;
}

void WatcherThread(std::string kDir)
{
    FileTimes kLast = Scan(kDir);
    for (;;)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        FileTimes kNow = Scan(kDir);
        if (kNow == kLast)
            continue;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));   // the editor's second write
        kLast = Scan(kDir);
        s_bReloadWanted = true;
    }
}

// One reload, from its request to the passes built again.
struct ReloadJob
{
    uint32_t uiBefore = 0;
    uint64_t uiSeqBefore = 0;
    bool bDone = false;           // the worker has reloaded
    uint64_t uiDoneFrame = 0;
    rhi::ShaderReloadReport kReport = {};
    std::vector<std::string> kErrors;
    int iCompiled = 0;
};

uint64_t LastSeq()
{
    static EventRecord s_akEvents[64];
    uint64_t uiLast = 0, uiAfter = 0, uiDropped;
    for (;;)   // skip to the newest
    {
        int n = ReadEvents(uiAfter, s_akEvents, 64, &uiDropped);
        if (!n)
            return uiLast;
        uiLast = uiAfter = s_akEvents[n - 1].uiSeq;
    }
}

bool StartJob(ReloadJob& j)
{
    if (!rhi::g_pActiveDevice)
        return false;
    j = ReloadJob();
    j.uiBefore = rhi::ShaderReloadsDone(nullptr);
    j.uiSeqBefore = LastSeq();
    rhi::g_pActiveDevice->ReloadShaders();
    return true;
}

// True once finished: the worker reloaded and no shader compiled and no pipeline was created for 10 frames (the
// passes drawn since built again), or 10 s passed.
bool PollJob(ReloadJob& j, double afStarted)
{
    if (!j.bDone)
    {
        if (rhi::ShaderReloadsDone(&j.kReport) == j.uiBefore)
            return Now() - afStarted > 10.0;
        j.bDone = true;
        j.uiDoneFrame = GetFrame();
    }
    uint64_t uiLast = LastEventFrame(EV_SHADER) > LastEventFrame(EV_PIPELINE) ? LastEventFrame(EV_SHADER)
                                                                              : LastEventFrame(EV_PIPELINE);
    if (uiLast < j.uiDoneFrame)
        uiLast = j.uiDoneFrame;
    if (GetFrame() < uiLast + 10 && Now() - afStarted < 10.0)
        return false;
    static EventRecord s_akEvents[4096];
    uint64_t uiDropped;
    int n = ReadEvents(j.uiSeqBefore, s_akEvents, 4096, &uiDropped);
    for (int i = 0; i < n; i++)
        if (s_akEvents[i].iType == EV_SHADER)
        {
            if (!strncmp(s_akEvents[i].acText, "failed ", 7))
            {
                std::string k = s_akEvents[i].acText + 7;
                bool bSeen = false;   // the watcher may have reloaded the same edit too
                for (const std::string& e : j.kErrors)
                    bSeen |= e == k;
                if (!bSeen)
                    j.kErrors.push_back(k);
            }
            else if (!strncmp(s_akEvents[i].acText, "compiled ", 9))
                j.iCompiled++;
        }
    return true;
}

std::string JobStatus(const ReloadJob& j)
{
    if (!j.bDone)
        return "reload: the renderer did not answer";
    if (!j.kReport.uiFiles)
        return "reload: no shader file changed";
    std::string k = std::string("reload ") + j.kReport.acFiles;
    if (!j.kErrors.empty())
        return k + ": " + j.kErrors[0];
    if (j.kReport.acRestart[0])
        return k + " (needs a restart: " + j.kReport.acRestart + ")";
    return k + ": ok";
}

void WriteJob(JsonWriter& w, const ReloadJob& j)
{
    w.BeginObject().Member("files", (int)j.kReport.uiFiles).Member("names", j.kReport.acFiles);
    w.Member("passes", (int)j.kReport.uiPasses).Member("replacements", (int)j.kReport.uiReplacements);
    w.Member("modules", j.iCompiled).Member("ms", j.kReport.fMs).Member("restart", j.kReport.acRestart);
    w.Key("errors").BeginArray();
    for (const std::string& e : j.kErrors)
        w.String(e);
    w.EndArray().EndObject();
}

ReloadJob s_kWatchJob;
double s_fWatchStarted = -1.0;
}  // namespace

void StartWatcher()
{
    const char* pDir = shaders::SourceDir();
    if (!pDir || !*pDir)
        return;
    if (Scan(pDir).empty())
        return;
    std::thread(WatcherThread, std::string(pDir)).detach();
    Event(EV_LOAD, "watching %s", pDir);
}

void WatcherFrame()
{
    if (s_fWatchStarted >= 0.0)
    {
        if (!PollJob(s_kWatchJob, s_fWatchStarted))
            return;
        s_fWatchStarted = -1.0;
        if (s_kWatchJob.kReport.uiFiles)
            SetStatus(JobStatus(s_kWatchJob), !s_kWatchJob.kErrors.empty());
        return;
    }
    if (s_bReloadWanted.exchange(false) && StartJob(s_kWatchJob))
        s_fWatchStarted = Now();
}

CommandStatus CmdReloadShaders(Command& c)
{
    auto pJob = std::make_shared<ReloadJob>();
    if (!StartJob(*pJob))
        return c.Fail("no renderer", "state");
    c.kPoll = [pJob](Command& c) {
        if (!PollJob(*pJob, c.fStarted))
            return CMD_PENDING;
        if (!pJob->bDone)
            return c.Fail("reload: the renderer did not answer in 10 s", "timeout");
        WriteJob(c.kResult, *pJob);
        c.kStatus = JobStatus(*pJob);
        return CMD_DONE;
    };
    return CMD_PENDING;
}
}  // namespace devtools
