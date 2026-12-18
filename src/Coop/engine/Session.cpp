#include "Coop/engine/Session.h"

#include "Coop/core/Hash.h"
#include "Coop/core/Messages.h"
#include "Coop/core/NetWorker.h"
#include "DevTools/DevTools.h"
#include "BSShared/BSUtilities.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"

#include <array>
#include <atomic>
#include <map>
#include <memory>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <thread>

#ifndef VIBLIVION_BUILD_VERSION
#define VIBLIVION_BUILD_VERSION "dev"
#endif

namespace coop
{
namespace engine
{
namespace
{
enum Role
{
    ROLE_NONE,
    ROLE_HOST,
    ROLE_CLIENT
};

struct Peer
{
    bool admitted = false;
    uint8_t playerId = 0;
    std::string name;
};

struct State
{
    Role eRole = ROLE_NONE;
    uint16_t usPort = 0;
    std::string kJoin;
    std::string kName = "Player";
    bool bStarted = false;
    bool bFailed = false;
    NetWorker kNet;
    std::map<PeerId, Peer> kPeers;
    std::vector<PeerId> kAwaitingHash;   // host: Hellos that came before the load-order hash was ready
    std::map<PeerId, Hello> kHellos;
    PeerId uiHost = kNoPeer;             // client: the host's peer id
    bool bHelloSent = false;
    int iPlayerId = -1;                  // client: from Welcome; host: 0
    // The load order (design D5): the plugin list with sizes and CRC-32s, computed on a thread.
    std::thread kHashThread;
    std::atomic<bool> bHashReady{false};
    std::vector<PluginEntry> kPlugins;
    double fHashSeconds = 0;
};

State& S()
{
    static State* s = new State;   // never destroyed: the network thread may outlive static destruction order
    return *s;
}

std::string UserDir()
{
    const char* pRun = getenv("VIBLIVION_USER_DIR");
    if (pRun && *pRun)
        return pRun;
    return BSUtilities::pPersonalPath;
}

// The CRC-32 cache: name, size and write time per plugin, so a second start does not read 300 MB again.
std::string CachePath() { return UserDir() + "/coop-plugin-crc.txt"; }

struct FileJob
{
    std::string kName;
    std::string kPath;
    uint64_t uiSize;
    uint64_t uiTime;
};

uint32_t CrcOfFile(const std::string& path, bool& ok)
{
    ok = false;
    HANDLE h = CreateFileA(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    std::vector<uint8_t> buf(1 << 20);
    uint32_t crc = 0;
    DWORD n = 0;
    while (ReadFile(h, buf.data(), static_cast<DWORD>(buf.size()), &n, nullptr) && n > 0)
        crc = Crc32Update(crc, buf.data(), n);
    CloseHandle(h);
    ok = true;
    return crc;
}

void StartHash()
{
    State& s = S();
    if (s.kHashThread.joinable() || s.bHashReady || !pDataHandler || !pDataHandler->GetCompiledFileCount())
        return;
    std::vector<FileJob> jobs;
    for (UInt32 i = 0; i < pDataHandler->GetCompiledFileCount(); ++i)
    {
        TESFile* f = pDataHandler->GetCompiledFile(i);
        if (!f)
            continue;
        _WIN32_FIND_DATAA* d = f->GetFileData();
        FileJob j;
        j.kName = f->GetFilename();
        j.kPath = std::string(f->GetPath()) + f->GetFilename();
        j.uiSize = (uint64_t(d->nFileSizeHigh) << 32) | d->nFileSizeLow;
        j.uiTime = (uint64_t(d->ftLastWriteTime.dwHighDateTime) << 32) | d->ftLastWriteTime.dwLowDateTime;
        jobs.push_back(j);
    }
    const std::string cache = CachePath();
    devtools::Event(devtools::EV_COOP, "load-order hashing plugins=%d", (int)jobs.size());
    s.kHashThread = std::thread([jobs, cache] {
        double t0 = devtools::Now();
        std::map<std::string, std::string> cached;   // "name|size|time" -> crc hex
        if (FILE* f = fopen(cache.c_str(), "r"))
        {
            char line[1024];
            while (fgets(line, sizeof(line), f))
            {
                char* tab = strrchr(line, '\t');
                if (!tab)
                    continue;
                *tab = 0;
                cached[line] = tab + 1;
            }
            fclose(f);
        }
        std::vector<PluginEntry> plugins;
        std::string out;
        for (const FileJob& j : jobs)
        {
            char key[700];
            snprintf(key, sizeof(key), "%s|%llu|%llu", j.kName.c_str(), (unsigned long long)j.uiSize,
                     (unsigned long long)j.uiTime);
            PluginEntry p;
            p.name = j.kName;
            p.size = j.uiSize;
            auto it = cached.find(key);
            if (it != cached.end())
                p.crc = static_cast<uint32_t>(strtoul(it->second.c_str(), nullptr, 16));
            else
            {
                bool ok;
                p.crc = CrcOfFile(j.kPath, ok);
                if (!ok)
                    devtools::Event(devtools::EV_COOP, "load-order cannot read %s", j.kPath.c_str());
            }
            char line[760];
            snprintf(line, sizeof(line), "%s\t%08x\n", key, p.crc);
            out += line;
            plugins.push_back(p);
        }
        if (FILE* f = fopen(cache.c_str(), "w"))
        {
            fputs(out.c_str(), f);
            fclose(f);
        }
        State& st = S();
        st.kPlugins = plugins;
        st.fHashSeconds = devtools::Now() - t0;
        st.bHashReady = true;
    });
}

Hello MakeHello()
{
    State& s = S();
    Hello h;
    h.build = VIBLIVION_BUILD_VERSION;
    h.playerName = s.kName;
    h.plugins = s.kPlugins;
    h.loadOrderHash = LoadOrderHash(h.plugins);
    return h;
}

size_t AdmittedPlayers()
{
    size_t n = 1;   // the host
    for (auto& kv : S().kPeers)
        n += kv.second.admitted ? 1 : 0;
    return n;
}

uint8_t NextPlayerId()
{
    for (uint8_t id = 1; id < kMaxPlayers; ++id)
    {
        bool used = false;
        for (auto& kv : S().kPeers)
            used = used || (kv.second.admitted && kv.second.playerId == id);
        if (!used)
            return id;
    }
    return 0;
}

void HostAnswer(PeerId peer, const Hello& hello)
{
    State& s = S();
    HostInfo info;
    info.build = VIBLIVION_BUILD_VERSION;
    info.plugins = s.kPlugins;
    Welcome w;
    Refuse r;
    if (Admit(hello, info, AdmittedPlayers(), NextPlayerId(), w, r))
    {
        Peer& p = s.kPeers[peer];
        p.admitted = true;
        p.playerId = w.playerId;
        p.name = hello.playerName;
        s.kNet.Send(peer, Lane::Reliable, Encode(w));
        devtools::Event(devtools::EV_COOP, "player joined peer=%u player=%d name=%s players=%d", peer, w.playerId,
                        hello.playerName.c_str(), (int)AdmittedPlayers());
    }
    else
    {
        s.kNet.Send(peer, Lane::Reliable, Encode(r));
        s.kNet.Disconnect(peer);   // after the Refuse: the transport sends what is queued first
        devtools::Event(devtools::EV_COOP, "refused peer=%u name=%s reason=%s", peer, hello.playerName.c_str(),
                        r.detail.c_str());
    }
}

void HandleMessage(const TransportEvent& e)
{
    State& s = S();
    MsgType t = PeekType(e.data);
    if (s.eRole == ROLE_HOST)
    {
        if (t == MsgType::Hello)
        {
            Hello h;
            // A Hello of another protocol version may not decode; it still gets its refusal (Admit checks first).
            if (!Decode(e.data, h) && h.protocol == kProtocolVersion)
            {
                devtools::Event(devtools::EV_COOP, "bad Hello peer=%u", e.peer);
                s.kNet.Disconnect(e.peer);
                return;
            }
            if (!s.bHashReady)
            {
                s.kHellos[e.peer] = h;  // answered once the hash is ready
                return;
            }
            HostAnswer(e.peer, h);
        }
        return;
    }
    if (t == MsgType::Welcome)
    {
        Welcome w;
        if (Decode(e.data, w))
        {
            s.iPlayerId = w.playerId;
            devtools::Event(devtools::EV_COOP, "joined player=%d max=%d", w.playerId, w.maxPlayers);
        }
    }
    else if (t == MsgType::Refuse)
    {
        Refuse r;
        if (Decode(e.data, r))
            devtools::Event(devtools::EV_COOP, "refused by host: %s", r.detail.c_str());
    }
}

std::string NetlogPath() { return UserDir() + "/coop-netlog.bin"; }
}  // namespace

void ParseCommandLine(const char* apCmdLine)
{
    if (!apCmdLine)
        return;
    State& s = S();
    std::vector<std::string> args;
    std::string cur;
    for (const char* p = apCmdLine;; ++p)
    {
        if (!*p || *p == ' ' || *p == '\t')
        {
            if (!cur.empty())
                args.push_back(cur);
            cur.clear();
            if (!*p)
                break;
        }
        else
            cur += *p;
    }
    for (size_t i = 0; i + 1 < args.size(); ++i)
    {
        if (args[i] == "--coop-host")
        {
            s.eRole = ROLE_HOST;
            s.usPort = static_cast<uint16_t>(atoi(args[i + 1].c_str()));
        }
        else if (args[i] == "--coop-join")
        {
            s.eRole = ROLE_CLIENT;
            s.kJoin = args[i + 1];
        }
        else if (args[i] == "--coop-name")
            s.kName = args[i + 1];
    }
}

bool Active() { return S().eRole != ROLE_NONE; }

void OnSafePoint()
{
    State& s = S();
    if (s.eRole == ROLE_NONE || s.bFailed)
        return;
    if (!s.bStarted)
    {
        if (!BSUtilities::pPersonalPath[0])
            return;  // the user folder is not known yet: the netlog has nowhere to go
        s.bStarted = true;
        NetWorkerOptions o;
        o.host = s.eRole == ROLE_HOST;
        o.port = s.usPort;
        o.maxPeers = kMaxPlayers - 1;
        o.netlogPath = NetlogPath();
        if (s.eRole == ROLE_CLIENT && !Address::Parse(s.kJoin, o.join))
        {
            devtools::Event(devtools::EV_COOP, "bad --coop-join address %s", s.kJoin.c_str());
            s.bFailed = true;
            return;
        }
        std::string err;
        if (!s.kNet.Start(o, &err))
        {
            devtools::Event(devtools::EV_COOP, "socket failed: %s", err.c_str());
            s.bFailed = true;
            return;
        }
        if (s.eRole == ROLE_HOST)
            s.iPlayerId = 0;
        devtools::Event(devtools::EV_COOP, "%s port=%u%s%s", s.eRole == ROLE_HOST ? "hosting" : "joining",
                        s.kNet.Port(), s.eRole == ROLE_CLIENT ? " host=" : "", s.kJoin.c_str());
    }
    s.kNet.SetFrame(static_cast<uint32_t>(devtools::GetFrame()));
    StartHash();
    static bool s_bHashLogged;
    if (s.bHashReady && !s_bHashLogged)
    {
        s_bHashLogged = true;
        uint8_t d[32];
        std::array<uint8_t, 32> h = LoadOrderHash(s.kPlugins);
        memcpy(d, h.data(), 32);
        devtools::Event(devtools::EV_COOP, "load-order hash=%.16s plugins=%d seconds=%.2f", Sha256::Hex(d).c_str(),
                        (int)s.kPlugins.size(), s.fHashSeconds);
        if (s.kHashThread.joinable())
            s.kHashThread.join();
    }

    TransportEvent e;
    while (s.kNet.Poll(e))
    {
        switch (e.type)
        {
            case TransportEvent::Connected:
                devtools::Event(devtools::EV_COOP, "connected peer=%u", e.peer);
                if (s.eRole == ROLE_CLIENT)
                    s.uiHost = e.peer;
                else
                    s.kPeers[e.peer] = Peer();
                break;
            case TransportEvent::Disconnected:
                devtools::Event(devtools::EV_COOP, "disconnected peer=%u reason=%s", e.peer, e.reason.c_str());
                s.kPeers.erase(e.peer);
                s.kHellos.erase(e.peer);
                if (s.eRole == ROLE_CLIENT && e.peer == s.uiHost)
                {
                    s.uiHost = kNoPeer;
                    s.iPlayerId = -1;
                }
                break;
            case TransportEvent::Message: HandleMessage(e); break;
        }
    }
    if (s.bHashReady)
    {
        if (s.eRole == ROLE_CLIENT && s.uiHost != kNoPeer && !s.bHelloSent)
        {
            s.bHelloSent = true;
            s.kNet.Send(s.uiHost, Lane::Reliable, Encode(MakeHello()));
        }
        for (auto& kv : s.kHellos)
            HostAnswer(kv.first, kv.second);
        s.kHellos.clear();
    }
}

void AfterUpdate()
{
    State& s = S();
    if (s.eRole == ROLE_NONE || !s.bStarted || s.bFailed)
        return;
    s.kNet.Flush();
}

std::string Describe()
{
    State& s = S();
    if (s.eRole == ROLE_NONE)
        return "none";
    char buf[256];
    snprintf(buf, sizeof(buf), "%s player=%d port=%u", s.eRole == ROLE_HOST ? "host" : "client", s.iPlayerId,
             s.kNet.Port());
    std::string out = buf;
    for (const auto& p : s.kNet.Snapshot())
    {
        snprintf(buf, sizeof(buf), "\npeer=%u %s rtt=%.1f loss=%.3f resends=%llu", p.id,
                 p.stats.address.ToString().c_str(), p.stats.rttMs, p.stats.loss, (unsigned long long)p.stats.resends);
        out += buf;
    }
    return out;
}

}  // namespace engine
}  // namespace coop
