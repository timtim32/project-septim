// The control channel's server (DevTools.h, README "Live control"): a thread that listens on 127.0.0.1 on a port the
// OS picks, writes it to <user folder>/vibctl.port, takes one client at a time and queues its requests. The main
// thread runs them in Tick, in order, and writes each reply back: one JSON object per line both ways.
//
// Request: {"id":"7","cmd":"state","args":{...}}
// Reply:   {"id":"7","ok":true,"frame":1234,"result":{...}} or {"id":"7","ok":false,"frame":1234,"error":"...",
//          "code":"timeout"}
//
// No game headers here: the socket headers and the game's Windows shims do not mix.
#include "DevTools/DevTools.h"
#include "DevTools/Channel.h"
#include "DevTools/World.h"
#include "RHI/RHI.h"

#include <atomic>
#include <deque>
#include <memory>
#include <mutex>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <thread>
#include <time.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
typedef SOCKET SocketHandle;
static const SocketHandle kNoSocket = INVALID_SOCKET;
static void CloseSocket(SocketHandle h) { closesocket(h); }
static int ProcessId() { return (int)GetCurrentProcessId(); }
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
typedef int SocketHandle;
static const SocketHandle kNoSocket = -1;
static void CloseSocket(SocketHandle h) { close(h); }
static int ProcessId() { return (int)getpid(); }
#endif

namespace devtools
{
namespace
{
struct Pending
{
    std::string kId;
    uint64_t uiClient;   // the connection it came on; a reply to a closed one is dropped
    Command kCommand;
};

std::mutex s_kLock;                       // the queue, the client socket and the status line
std::deque<Pending> s_kQueue;
SocketHandle s_hClient = kNoSocket;
uint64_t s_uiClient = 0;                  // counts connections
bool s_bStarted = false;
std::string s_kPortFile;
std::unique_ptr<Pending> s_pCurrent;     // the pending command being polled (main thread only)

std::string s_kStatus;
double s_fStatusTime = -1.0;
bool s_bStatusError = false;

void SendLine(uint64_t auiClient, const std::string& akLine)
{
    std::lock_guard<std::mutex> kLock(s_kLock);
    if (auiClient != s_uiClient || s_hClient == kNoSocket)
        return;
    std::string kOut = akLine + "\n";
    size_t uiSent = 0;
    while (uiSent < kOut.size())
    {
#if defined(MSG_NOSIGNAL)
        int n = (int)send(s_hClient, kOut.data() + uiSent, (int)(kOut.size() - uiSent), MSG_NOSIGNAL);
#else
        int n = (int)send(s_hClient, kOut.data() + uiSent, (int)(kOut.size() - uiSent), 0);
#endif
        if (n <= 0)
        {
            // An error, or a client that stopped reading (the 2 s send timeout): the frame must not wait on it.
            // Shut it down; the reader then sees the closed socket and drops the client.
#ifdef _WIN32
            shutdown(s_hClient, SD_BOTH);
#else
            shutdown(s_hClient, SHUT_RDWR);
#endif
            return;
        }
        uiSent += (size_t)n;
    }
}

void Reply(Pending& arPending, CommandStatus aeStatus)
{
    Command& c = arPending.kCommand;
    JsonWriter w;
    w.BeginObject().Member("id", arPending.kId).MemberBool("ok", aeStatus == CMD_DONE);
    w.Member("frame", (unsigned long long)GetFrame());
    if (aeStatus == CMD_DONE)
        w.Key("result").Raw(c.kResult.kOut.empty() ? std::string("{}") : c.kResult.kOut);
    else
    {
        w.Member("error", c.kError);
        if (!c.kCode.empty())
            w.Member("code", c.kCode);
    }
    w.EndObject();
    SendLine(arPending.uiClient, w.kOut);
    bool bQuery = c.kName == "ping" || c.kName == "state" || c.kName == "events" || c.kName == "get";
    if (!bQuery || aeStatus != CMD_DONE)   // queries that worked are not worth an event each
        Event(EV_COMMAND, "%s %s%s%s", c.kName.c_str(), aeStatus == CMD_DONE ? "ok" : "failed",
              aeStatus == CMD_DONE ? "" : ": ", aeStatus == CMD_DONE ? "" : c.kError.c_str());
    if (c.kName != "ping" && c.kName != "state" && c.kName != "events" && c.kName != "wait")
    {
        if (aeStatus != CMD_DONE)
            SetStatus(c.kName + ": " + c.kError);
        else
            SetStatus(c.kStatus.empty() ? c.kName : c.kStatus);
    }
}

// Splits the client's bytes into lines and queues each request; a malformed one gets an error reply at once.
void HandleLine(uint64_t auiClient, const std::string& akLine)
{
    if (akLine.find_first_not_of(" \t\r") == std::string::npos)
        return;
    JsonValue kRequest;
    std::string kError;
    Pending p;
    p.uiClient = auiClient;
    if (!JsonParse(akLine, kRequest, kError) || kRequest.eKind != JsonValue::OBJECT)
    {
        p.kCommand.kName = "?";
        p.kCommand.Fail("bad request: " + (kError.empty() ? std::string("not an object") : kError), "args");
        Reply(p, CMD_FAILED);
        return;
    }
    if (const JsonValue* pId = kRequest.Get("id"))
        p.kId = pId->Text();
    if (const JsonValue* pCmd = kRequest.Get("cmd"))
        p.kCommand.kName = pCmd->Text();
    if (const JsonValue* pArgs = kRequest.Get("args"))
        p.kCommand.kArgs = *pArgs;
    if (p.kCommand.kArgs.eKind != JsonValue::OBJECT)
        p.kCommand.kArgs.eKind = JsonValue::OBJECT;
    std::lock_guard<std::mutex> kLock(s_kLock);
    s_kQueue.push_back(std::move(p));
}

void ServeClient(SocketHandle h)
{
    uint64_t uiClient;
    {
        std::lock_guard<std::mutex> kLock(s_kLock);
        s_hClient = h;
        uiClient = ++s_uiClient;
    }
    std::string kBuffer;
    char acChunk[4096];
    for (;;)
    {
        int n = (int)recv(h, acChunk, sizeof(acChunk), 0);
        if (n <= 0)
            break;
        kBuffer.append(acChunk, (size_t)n);
        size_t uiEnd;
        while ((uiEnd = kBuffer.find('\n')) != std::string::npos)
        {
            HandleLine(uiClient, kBuffer.substr(0, uiEnd));
            kBuffer.erase(0, uiEnd + 1);
        }
        if (kBuffer.size() > (1u << 20))
            break;   // no line is this long: not vibctl
    }
    std::lock_guard<std::mutex> kLock(s_kLock);
    CloseSocket(h);
    s_hClient = kNoSocket;
    // Queued requests of this client stay; their replies are dropped. A pending command finishes on its own.
}

void ServerThread(SocketHandle hListen)
{
    for (;;)
    {
        SocketHandle h = accept(hListen, nullptr, nullptr);
        if (h == kNoSocket)
            continue;
#if defined(SO_NOSIGPIPE)
        int iOne = 1;
        setsockopt(h, SOL_SOCKET, SO_NOSIGPIPE, &iOne, sizeof(iOne));
#endif
        int iNoDelay = 1;
        setsockopt(h, IPPROTO_TCP, TCP_NODELAY, (const char*)&iNoDelay, sizeof(iNoDelay));
        // Replies are sent from the main thread: a client that stops reading may hold a frame 2 s at most.
#ifdef _WIN32
        DWORD uiTimeout = 2000;
        setsockopt(h, SOL_SOCKET, SO_SNDTIMEO, (const char*)&uiTimeout, sizeof(uiTimeout));
#else
        timeval kTimeout = {2, 0};
        setsockopt(h, SOL_SOCKET, SO_SNDTIMEO, &kTimeout, sizeof(kTimeout));
#endif
        ServeClient(h);
    }
}

void RemovePortFile()
{
    // Only our own: a second game may have written it since.
    if (FILE* f = fopen(s_kPortFile.c_str(), "r"))
    {
        char acText[256] = {};
        size_t n = fread(acText, 1, sizeof(acText) - 1, f);
        fclose(f);
        acText[n] = 0;
        char acPid[40];
        snprintf(acPid, sizeof(acPid), "\"pid\":%d,", ProcessId());
        if (strstr(acText, acPid))
            remove(s_kPortFile.c_str());
    }
}
}  // namespace

void Start(const char* apUserDir)
{
    if (s_bStarted)
        return;
    s_bStarted = true;
#ifdef _WIN32
    WSADATA kData;
    if (WSAStartup(MAKEWORD(2, 2), &kData) != 0)
    {
        Event(EV_WARNING, "vibctl: WSAStartup failed");
        return;
    }
#endif
    SocketHandle h = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (h == kNoSocket)
    {
        Event(EV_WARNING, "vibctl: no socket");
        return;
    }
    sockaddr_in kAddr = {};
    kAddr.sin_family = AF_INET;
    kAddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);   // loopback only: nothing on the network can connect
    kAddr.sin_port = 0;                              // the OS picks a free port
    socklen_t iLen = sizeof(kAddr);
    if (bind(h, (sockaddr*)&kAddr, sizeof(kAddr)) != 0 || listen(h, 4) != 0 ||
        getsockname(h, (sockaddr*)&kAddr, &iLen) != 0)
    {
        Event(EV_WARNING, "vibctl: cannot listen on 127.0.0.1");
        CloseSocket(h);
        return;
    }
    int iPort = ntohs(kAddr.sin_port);
    s_kPortFile = std::string(apUserDir ? apUserDir : "") + "vibctl.port";
#ifndef _WIN32
    for (char& ch : s_kPortFile)  // the game keeps Windows separators; the port layer maps them, the event shows '/'
        if (ch == '\\')
            ch = '/';
#endif
    if (FILE* f = fopen(s_kPortFile.c_str(), "w"))
    {
        fprintf(f, "{\"pid\":%d,\"port\":%d,\"started\":%lld}\n", ProcessId(), iPort, (long long)time(nullptr));
        fclose(f);
        atexit(RemovePortFile);
    }
    Event(EV_LOAD, "vibctl listening on 127.0.0.1:%d (%s)", iPort, s_kPortFile.c_str());
    StartWatcher();
    std::thread(ServerThread, h).detach();
}

void Tick()
{
    SetFrame(GetFrame() + 1);
    CommandsFrame();
    WatcherFrame();
    ReportFrame();
    // At most a few commands a frame, so a burst cannot stall it; a pending one holds the queue until it finishes.
    for (int i = 0; i < 16; i++)
    {
        if (s_pCurrent)
        {
            CommandStatus e = s_pCurrent->kCommand.kPoll(s_pCurrent->kCommand);
            if (e == CMD_PENDING)
                return;
            Reply(*s_pCurrent, e);
            s_pCurrent.reset();
            continue;
        }
        std::unique_ptr<Pending> p;
        {
            std::lock_guard<std::mutex> kLock(s_kLock);
            if (s_kQueue.empty())
                return;
            p.reset(new Pending(std::move(s_kQueue.front())));
            s_kQueue.pop_front();
        }
        Command& c = p->kCommand;
        c.fStarted = Now();
        c.uiStartFrame = GetFrame();
        CommandStatus e = RunChannelCommand(c);
        if (e == CMD_PENDING && c.kPoll)
        {
            s_pCurrent = std::move(p);
            return;  // first poll next frame
        }
        Reply(*p, e == CMD_PENDING ? CMD_FAILED : e);
    }
}

void SetStatus(const std::string& akText, bool abError)
{
    std::lock_guard<std::mutex> kLock(s_kLock);
    s_kStatus = akText;
    s_fStatusTime = Now();
    s_bStatusError = abError;
}

const char* StatusText()
{
    static std::string s_kShown;
    std::lock_guard<std::mutex> kLock(s_kLock);
    bool bRecent = s_fStatusTime >= 0.0 && Now() - s_fStatusTime <= (s_bStatusError ? 10.0 : 60.0);
    // So do probe mode (Probes.cpp) and the world hold (World.cpp).
    if (!bRecent && !rhi::g_bProbeMode && !WorldHeld())
        return nullptr;
    s_kShown = bRecent ? "vibctl: " + s_kStatus : std::string("vibctl:");
    if (WorldHeld())
        s_kShown += " [world frozen]";
    if (rhi::g_bProbeMode)
        s_kShown += " [probe mode on]";
    return s_kShown.c_str();
}
}  // namespace devtools
