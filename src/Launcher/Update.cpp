// The update notice (openspec: launcher): at most once a day, the fork's latest GitHub release through the system's
// curl on a thread. Nothing is downloaded; a failure is only logged.
#include "Launcher/Launcher.h"
#include "Launcher/Product.h"
#include <atomic>
#include <cstdio>
#include <ctime>
#include <mutex>
#include <thread>

namespace launcher
{
namespace
{
std::thread s_kThread;
std::atomic<int> s_iDone{0};   // 0 idle or running, 1 result ready, 2 failed
std::mutex s_kLock;
std::string s_kTag, s_kUrl;

std::string Field(const std::string& akJson, const char* apKey)
{
    std::string k = std::string("\"") + apKey + "\"";
    size_t a = akJson.find(k);
    if (a == std::string::npos)
        return "";
    a = akJson.find('"', akJson.find(':', a + k.size()) + 1);
    size_t b = a == std::string::npos ? a : akJson.find('"', a + 1);
    return b == std::string::npos ? "" : akJson.substr(a + 1, b - a - 1);
}

std::vector<int> Numbers(const std::string& s)
{
    std::vector<int> k;
    size_t i = 0;
    while (i < s.size() && !isdigit((unsigned char)s[i]))
        i++;
    while (i < s.size() && k.size() < 3)
    {
        int n = 0;
        bool b = false;
        while (i < s.size() && isdigit((unsigned char)s[i]))
        {
            n = n * 10 + (s[i++] - '0');
            b = true;
        }
        if (b)
            k.push_back(n);
        if (i >= s.size() || s[i] != '.')
            break;
        i++;
    }
    while (k.size() < 3)
        k.push_back(0);
    return k;
}
}  // namespace

bool NewerVersion(const std::string& akLatest, const std::string& akRunning)
{
    if (akLatest.empty() || akRunning == "dev")
        return false;
    return Numbers(akLatest) > Numbers(akRunning);
}

void StartUpdateCheck(State& s)
{
    long long iNow = (long long)time(0);
    if (!s.bUpdateCheck || iNow - s.iLastUpdateCheck < 24LL * 3600 || s_kThread.joinable())
        return;
    s.iLastUpdateCheck = iNow;
    std::string kCmd = std::string("curl -fsSL -m 5 -H \"Accept: application/vnd.github+json\" ") +
                       "https://api.github.com/repos/" + product::kReleaseRepo + "/releases/latest";
#ifdef _WIN32
    kCmd += " 2>NUL";
#else
    kCmd += " 2>/dev/null";
#endif
    s_kThread = std::thread([kCmd] {
#ifdef _WIN32
        FILE* f = _popen(kCmd.c_str(), "r");
#else
        FILE* f = popen(kCmd.c_str(), "r");   // NOLINT(bugprone-command-processor): a fixed curl line, no input
#endif
        std::string kOut;
        if (f)
        {
            char ac[4096];
            size_t n;
            while ((n = fread(ac, 1, sizeof(ac), f)) > 0 && kOut.size() < 1048576u)
                kOut.append(ac, n);
#ifdef _WIN32
            _pclose(f);
#else
            pclose(f);
#endif
        }
        std::string kTag = Field(kOut, "tag_name"), kUrl = Field(kOut, "html_url");
        std::lock_guard<std::mutex> l(s_kLock);
        s_kTag = kTag;
        s_kUrl = kUrl;
        s_iDone = kTag.empty() ? 2 : 1;
    });
}

void DetachUpdateCheck()
{
    if (s_kThread.joinable())
        s_kThread.detach();
}

void PollUpdateCheck(State& s)
{
    int d = s_iDone.exchange(0);
    if (!d)
        return;
    if (s_kThread.joinable())
        s_kThread.join();
    if (d == 2)
    {
        fprintf(stderr, "launcher: update check failed (no network or no release)\n");
        return;
    }
    std::lock_guard<std::mutex> l(s_kLock);
    s.kLatestVersion = s_kTag;
    s.kLatestUrl = s_kUrl;
    fprintf(stderr, "launcher: latest release %s (running %s)\n", s_kTag.c_str(), product::kVersion);
    SaveIni(s);
}
}  // namespace launcher
