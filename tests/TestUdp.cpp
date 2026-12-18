// The transport over real UDP sockets on the local machine (openspec: coop-transport; task 2.3), in real time.
#include "Check.h"
#include "Coop/core/Transport.h"
#include "Coop/core/NetWorker.h"
#include "Coop/core/UdpSocket.h"

#include <chrono>
#include <cstring>
#include <thread>

using namespace coop;

namespace
{
// Runs host and client until `done` or `seconds` pass.
template <typename Done>
void Pump(DatagramTransport& a, DatagramTransport& b, std::vector<TransportEvent>& aEv,
          std::vector<TransportEvent>& bEv, double seconds, Done done)
{
    auto end = std::chrono::steady_clock::now() + std::chrono::duration<double>(seconds);
    while (std::chrono::steady_clock::now() < end && !done())
    {
        a.Update();
        b.Update();
        TransportEvent e;
        while (a.Poll(e))
            aEv.push_back(e);
        while (b.Poll(e))
            bEv.push_back(e);
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void RunOver(const char* hostText, double loss)
{
    SteadyClock clock;
    std::string err;
    auto hostSock = UdpSocket::Open(0, &err);
    REQUIRE(hostSock != nullptr);
    auto clientSock = UdpSocket::Open(0, &err);
    REQUIRE(clientSock != nullptr);
    LinkSimSocket clientSim(*clientSock, clock, 3);
    LinkConfig lossy;
    lossy.loss = loss;
    clientSim.SetDefault(lossy);
    DatagramTransport host(*hostSock, clock, 1);
    host.Listen(6);
    DatagramTransport client(clientSim, clock, 2);
    Address to;
    REQUIRE(Address::Parse(std::string(hostText) + ":" + std::to_string(hostSock->Port()), to));
    PeerId toHost = client.Connect(to);
    std::vector<TransportEvent> hostEv, clientEv;
    bool connected = false;
    Pump(host, client, hostEv, clientEv, 5, [&] {
        for (auto& e : clientEv)
            connected = connected || e.type == TransportEvent::Connected;
        return connected;
    });
    REQUIRE(connected);
    for (uint32_t i = 0; i < 1000; ++i)
    {
        uint8_t b[16] = {};
        std::memcpy(b, &i, 4);
        client.Send(toHost, Lane::Reliable, b, sizeof(b));
    }
    uint32_t expected = 0;
    bool inOrder = true;
    Pump(host, client, hostEv, clientEv, 15, [&] {
        for (auto& e : hostEv)
            if (e.type == TransportEvent::Message)
            {
                uint32_t n;
                std::memcpy(&n, e.data.data(), 4);
                inOrder = inOrder && n == expected++;
            }
        hostEv.clear();
        return expected == 1000;
    });
    CHECK_EQ(expected, 1000u);
    CHECK(inOrder);
}
}  // namespace

TEST_CASE("udp: reliable delivery over IPv4 at 10% loss") { RunOver("127.0.0.1", 0.10); }

TEST_CASE("udp: reliable delivery over IPv6")
{
    // Some CI machines have no IPv6 loopback; skip there rather than fail.
    auto probe = UdpSocket::Open(0);
    Address self;
    if (!probe || !Address::Parse("[::1]:" + std::to_string(probe->Port()), self))
        return;
    const uint8_t ping[1] = {1};
    if (!probe->Send(self, ping, 1))
    {
        std::printf("note: no IPv6 loopback here, IPv6 case skipped\n");
        return;
    }
    RunOver("[::1]", 0.0);
}

TEST_CASE("networker: host and client threads exchange messages")
{
    NetWorker host, client;
    std::string err;
    NetWorkerOptions ho;
    ho.host = true;
    REQUIRE(host.Start(ho, &err));
    NetWorkerOptions co;
    REQUIRE(Address::Parse("127.0.0.1:" + std::to_string(host.Port()), co.join));
    REQUIRE(client.Start(co, &err));
    PeerId toHost = kNoPeer, toClient = kNoPeer;
    auto until = [&](auto done) {
        auto end = std::chrono::steady_clock::now() + std::chrono::seconds(5);
        while (!done() && std::chrono::steady_clock::now() < end)
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
    };
    std::vector<TransportEvent> hostEv, clientEv;
    auto drain = [&] {
        TransportEvent e;
        while (host.Poll(e))
            hostEv.push_back(e);
        while (client.Poll(e))
            clientEv.push_back(e);
    };
    until([&] {
        drain();
        for (auto& e : hostEv)
            if (e.type == TransportEvent::Connected)
                toClient = e.peer;
        for (auto& e : clientEv)
            if (e.type == TransportEvent::Connected)
                toHost = e.peer;
        return toHost != kNoPeer && toClient != kNoPeer;
    });
    REQUIRE(toHost != kNoPeer && toClient != kNoPeer);
    // Nothing leaves before Flush.
    hostEv.clear();
    client.Send(toHost, Lane::Reliable, Bytes{1, 2, 3});
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    drain();
    CHECK(hostEv.empty());
    client.Flush();
    until([&] {
        drain();
        return !hostEv.empty();
    });
    REQUIRE(!hostEv.empty());
    CHECK(hostEv[0].type == TransportEvent::Message && hostEv[0].data == (Bytes{1, 2, 3}));
    clientEv.clear();
    host.Broadcast(Lane::Unreliable, Bytes{9});
    host.Flush();
    until([&] {
        drain();
        return !clientEv.empty();
    });
    REQUIRE(!clientEv.empty());
    CHECK(clientEv[0].data == Bytes{9});
    std::vector<NetWorker::PeerSnapshot> snap;
    until([&] {
        snap = host.Snapshot();
        return !snap.empty();
    });   // refreshed every 100 ms
    CHECK_EQ(snap.size(), size_t(1));
    // The client stops: the host hears the goodbye.
    hostEv.clear();
    client.Stop();
    until([&] {
        drain();
        for (auto& e : hostEv)
            if (e.type == TransportEvent::Disconnected)
                return true;
        return false;
    });
    bool gone = false;
    for (auto& e : hostEv)
        gone = gone || (e.type == TransportEvent::Disconnected && e.reason == "closed by peer");
    CHECK(gone);
}
