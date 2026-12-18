// The reliable UDP layer over the loopback hub and the link simulation (openspec: coop-transport "Reliable and
// unreliable lanes", "Simulated link"). Time is a ManualClock, so every run is the same.
#include "Check.h"
#include "Coop/core/Transport.h"

#include <cstring>
#include <memory>

using namespace coop;

namespace
{
// A host and n clients on one loopback hub, each side behind its own link simulation.
struct Net
{
    ManualClock clock;
    LoopbackHub hub;
    std::unique_ptr<IDatagramSocket> hostRaw;
    std::unique_ptr<LinkSimSocket> hostSim;
    std::unique_ptr<DatagramTransport> host;
    struct Client
    {
        std::unique_ptr<IDatagramSocket> raw;
        std::unique_ptr<LinkSimSocket> sim;
        std::unique_ptr<DatagramTransport> t;
        PeerId toHost = kNoPeer;
    };
    std::vector<Client> clients;

    explicit Net(int n, LinkConfig link = LinkConfig(), size_t maxPeers = 8)
    {
        hostRaw = hub.Open(1);
        hostSim.reset(new LinkSimSocket(*hostRaw, clock, 11));
        hostSim->SetDefault(link);
        host.reset(new DatagramTransport(*hostSim, clock, 5));
        host->Listen(maxPeers);
        for (int i = 0; i < n; ++i)
        {
            Client c;
            c.raw = hub.Open(static_cast<uint16_t>(100 + i));
            c.sim.reset(new LinkSimSocket(*c.raw, clock, 23 + i));
            c.sim->SetDefault(link);
            c.t.reset(new DatagramTransport(*c.sim, clock, 7 + i));
            c.toHost = c.t->Connect(Address::MakeLoopback(1));
            clients.push_back(std::move(c));
        }
    }
    // Advance time in 2 ms steps, updating every endpoint, and collect events.
    void Run(double ms, std::vector<TransportEvent>* hostEvents = nullptr,
             std::vector<std::vector<TransportEvent>>* clientEvents = nullptr)
    {
        if (clientEvents)
            clientEvents->resize(clients.size());
        for (double t = 0; t < ms; t += 2)
        {
            clock.Advance(2);
            host->Update();
            for (size_t i = 0; i < clients.size(); ++i)
                clients[i].t->Update();
            TransportEvent e;
            while (host->Poll(e))
                if (hostEvents)
                    hostEvents->push_back(e);
            for (size_t i = 0; i < clients.size(); ++i)
                while (clients[i].t->Poll(e))
                    if (clientEvents)
                        (*clientEvents)[i].push_back(e);
        }
    }
};

Bytes Numbered(uint32_t n, size_t size = 8)
{
    Bytes b(size, static_cast<uint8_t>(n * 31));
    std::memcpy(b.data(), &n, 4);
    return b;
}

uint32_t NumberOf(const Bytes& b)
{
    uint32_t n = 0;
    if (b.size() >= 4)
        std::memcpy(&n, b.data(), 4);
    return n;
}

PeerId FirstConnected(const std::vector<TransportEvent>& events)
{
    for (const auto& e : events)
        if (e.type == TransportEvent::Connected)
            return e.peer;
    return kNoPeer;
}
}  // namespace

TEST_CASE("transport: connect over loopback")
{
    Net net(1);
    std::vector<TransportEvent> hostEv;
    std::vector<std::vector<TransportEvent>> clientEv;
    net.Run(100, &hostEv, &clientEv);
    CHECK(FirstConnected(hostEv) != kNoPeer);
    CHECK(FirstConnected(clientEv[0]) == net.clients[0].toHost);
}

TEST_CASE("transport: reliable order under 10% loss, reordering and duplication")
{
    LinkConfig bad;
    bad.latencyMs = 30;
    bad.jitterMs = 20;
    bad.loss = 0.10;
    bad.reorder = 0.10;
    bad.duplicate = 0.05;
    Net net(1, bad);
    std::vector<TransportEvent> hostEv;
    net.Run(1000, &hostEv);
    REQUIRE(FirstConnected(hostEv) != kNoPeer);
    hostEv.clear();
    for (uint32_t i = 0; i < 1000; ++i)   // a few per update, so they spread over many packets
    {
        net.clients[0].t->Send(net.clients[0].toHost, Lane::Reliable, Numbered(i));
        if (i % 4 == 3)
            net.Run(2, &hostEv);
    }
    net.Run(20000, &hostEv);
    std::vector<uint32_t> got;
    for (const auto& e : hostEv)
        if (e.type == TransportEvent::Message && e.lane == Lane::Reliable)
            got.push_back(NumberOf(e.data));
    CHECK_EQ(got.size(), size_t(1000));
    bool inOrder = true;
    for (size_t i = 0; i < got.size(); ++i)
        inOrder = inOrder && got[i] == i;
    CHECK(inOrder);
    PeerStats st;
    REQUIRE(net.clients[0].t->Stats(net.clients[0].toHost, st));
    CHECK(st.resends > 0);
    CHECK_EQ(st.queuedReliable, size_t(0));
}

TEST_CASE("transport: unreliable lane is not blocked by a reliable gap")
{
    Net net(1);
    std::vector<TransportEvent> hostEv;
    net.Run(100, &hostEv);
    PeerId client = FirstConnected(hostEv);
    REQUIRE(client != kNoPeer);
    // Every datagram the client sends from now on is lost except those sent while loss is off: send one reliable
    // message into total loss, then unreliable messages with the link healed. The reliable one is still missing
    // (its resend waits for the RTO) when the unreliable ones arrive.
    LinkConfig dead;
    dead.loss = 1.0;
    net.clients[0].sim->SetDefault(dead);
    net.clients[0].t->Send(net.clients[0].toHost, Lane::Reliable, Numbered(77));
    net.Run(4);
    net.clients[0].sim->SetDefault(LinkConfig());
    for (uint32_t i = 0; i < 5; ++i)
        net.clients[0].t->Send(net.clients[0].toHost, Lane::Unreliable, Numbered(1000 + i));
    hostEv.clear();
    net.Run(10, &hostEv);
    int unreliable = 0, reliable = 0;
    for (const auto& e : hostEv)
        if (e.type == TransportEvent::Message)
            (e.lane == Lane::Unreliable ? unreliable : reliable)++;
    CHECK_EQ(unreliable, 5);
    CHECK_EQ(reliable, 0);
    hostEv.clear();
    net.Run(1000, &hostEv);
    reliable = 0;
    for (const auto& e : hostEv)
        if (e.type == TransportEvent::Message && e.lane == Lane::Reliable && NumberOf(e.data) == 77)
            ++reliable;
    CHECK_EQ(reliable, 1);
}

TEST_CASE("transport: unreliable newest wins")
{
    LinkConfig jumbled;
    jumbled.latencyMs = 10;
    jumbled.reorder = 0.5;
    Net net(1, jumbled);
    std::vector<TransportEvent> hostEv;
    net.Run(200, &hostEv);
    hostEv.clear();
    for (uint32_t i = 0; i < 200; ++i)
    {
        net.clients[0].t->Send(net.clients[0].toHost, Lane::Unreliable, Numbered(i));
        net.Run(2, &hostEv);
    }
    net.Run(500, &hostEv);
    uint32_t last = 0;
    bool increasing = true;
    int count = 0;
    for (const auto& e : hostEv)
        if (e.type == TransportEvent::Message)
        {
            uint32_t n = NumberOf(e.data);
            increasing = increasing && (count == 0 || n > last);
            last = n;
            ++count;
        }
    CHECK(increasing);
    CHECK(count > 50);
}

TEST_CASE("transport: a 4 MB message arrives intact at 2% loss")
{
    LinkConfig lossy;
    lossy.latencyMs = 20;
    lossy.loss = 0.02;
    Net net(1, lossy);
    std::vector<TransportEvent> hostEv;
    std::vector<std::vector<TransportEvent>> clientEv;
    net.Run(300, &hostEv);
    PeerId client = FirstConnected(hostEv);
    REQUIRE(client != kNoPeer);
    Bytes big(4u << 20);
    for (size_t i = 0; i < big.size(); ++i)
        big[i] = static_cast<uint8_t>((i * 2654435761u) >> 13);
    REQUIRE(net.host->Send(client, Lane::Reliable, big));
    net.Run(30000, nullptr, &clientEv);
    const Bytes* got = nullptr;
    for (const auto& e : clientEv[0])
        if (e.type == TransportEvent::Message && e.lane == Lane::Reliable)
            got = &e.data;
    REQUIRE(got != nullptr);
    CHECK_EQ(got->size(), big.size());
    CHECK(*got == big);
}

TEST_CASE("transport: soak of 100,000 messages")
{
    LinkConfig bad;
    bad.latencyMs = 15;
    bad.jitterMs = 10;
    bad.loss = 0.05;
    bad.reorder = 0.05;
    bad.duplicate = 0.02;
    Net net(1, bad);
    std::vector<TransportEvent> hostEv;
    net.Run(300, &hostEv);
    REQUIRE(FirstConnected(hostEv) != kNoPeer);
    hostEv.clear();
    uint32_t next = 0, expected = 0;
    bool ok = true;
    for (int step = 0; step < 40000 && expected < 100000; ++step)
    {
        for (int k = 0; k < 4 && next < 100000; ++k)
            net.clients[0].t->Send(net.clients[0].toHost, Lane::Reliable, Numbered(next++, 4 + next % 60));
        net.Run(2, &hostEv);
        for (const auto& e : hostEv)
            if (e.type == TransportEvent::Message)
                ok = ok && NumberOf(e.data) == expected++;
        hostEv.clear();
    }
    CHECK(ok);
    CHECK_EQ(expected, 100000u);
}

TEST_CASE("transport: RTT follows the simulated latency")
{
    LinkConfig slow;
    slow.latencyMs = 100;
    Net net(1, slow);
    net.Run(3000);
    PeerStats st;
    REQUIRE(net.clients[0].t->Stats(net.clients[0].toHost, st));
    CHECK(st.rttMs >= 190 && st.rttMs <= 260);
}

TEST_CASE("transport: refused when full, timeout, disconnect")
{
    Net net(3, LinkConfig(), 2);
    std::vector<TransportEvent> hostEv;
    std::vector<std::vector<TransportEvent>> clientEv;
    net.Run(500, &hostEv, &clientEv);
    int refused = 0, connected = 0;
    for (auto& evs : clientEv)
        for (auto& e : evs)
        {
            if (e.type == TransportEvent::Disconnected && e.reason == "refused: full")
                ++refused;
            if (e.type == TransportEvent::Connected)
                ++connected;
        }
    CHECK_EQ(refused, 1);
    CHECK_EQ(connected, 2);

    // Client 0 goes silent: the host times it out after 10 s.
    PeerId first = kNoPeer;
    for (auto& e : hostEv)
        if (e.type == TransportEvent::Connected)
        {
            first = e.peer;
            break;
        }
    LinkConfig dead;
    dead.loss = 1.0;
    hostEv.clear();
    clientEv.clear();
    net.clients[0].sim->SetDefault(dead);
    net.Run(11000, &hostEv, &clientEv);
    bool timedOut = false;
    for (auto& e : hostEv)
        timedOut = timedOut || (e.type == TransportEvent::Disconnected && e.peer == first && e.reason == "timed out");
    CHECK(timedOut);

    // Client 1 closes: the host hears it at once.
    hostEv.clear();
    net.clients[1].t->Disconnect(net.clients[1].toHost);
    net.Run(50, &hostEv);
    bool closed = false;
    for (auto& e : hostEv)
        closed = closed || (e.type == TransportEvent::Disconnected && e.reason == "closed by peer");
    CHECK(closed);
}

TEST_CASE("transport: connect to nobody times out")
{
    ManualClock clock;
    LoopbackHub hub;
    auto raw = hub.Open(5);
    DatagramTransport t(*raw, clock);
    PeerId p = t.Connect(Address::MakeLoopback(99));
    bool failed = false;
    for (int i = 0; i < 3000 && !failed; ++i)
    {
        clock.Advance(2);
        t.Update();
        TransportEvent e;
        while (t.Poll(e))
            failed =
                failed || (e.type == TransportEvent::Disconnected && e.peer == p && e.reason == "connect timed out");
    }
    CHECK(failed);
}

TEST_CASE("address: parse and print")
{
    Address a;
    CHECK(Address::Parse("127.0.0.1:27015", a));
    CHECK(a.kind == Address::IPv4 && a.port == 27015 && a.ToString() == "127.0.0.1:27015");
    CHECK(Address::Parse("[::1]:80", a));
    CHECK(a.kind == Address::IPv6 && a.ip[15] == 1 && a.port == 80);
    CHECK(Address::Parse("[fe80::1:2]:1", a));
    CHECK(a.ToString() == "[fe80:0:0:0:0:0:1:2]:1");
    CHECK(Address::Parse("loop:7", a) && a.kind == Address::Loopback && a.port == 7);
    CHECK(!Address::Parse("256.0.0.1:1", a));
    CHECK(!Address::Parse("1.2.3:1", a));
    CHECK(!Address::Parse("1.2.3.4", a));
    CHECK(!Address::Parse("[::1::2]:1", a));
    CHECK(!Address::Parse("1.2.3.4:70000", a));
}

TEST_CASE("transport: disconnect sends what is queued first")
{
    LinkConfig lossy;
    lossy.latencyMs = 20;
    lossy.loss = 0.2;
    Net net(1, lossy);
    std::vector<TransportEvent> hostEv;
    std::vector<std::vector<TransportEvent>> clientEv;
    net.Run(500, &hostEv);
    PeerId client = FirstConnected(hostEv);
    REQUIRE(client != kNoPeer);
    REQUIRE(net.host->Send(client, Lane::Reliable, Numbered(5, 3000)));
    net.host->Disconnect(client);
    CHECK(!net.host->Send(client, Lane::Reliable, Numbered(6)));   // closing: nothing new
    net.Run(3000, nullptr, &clientEv);
    int got = 0;
    bool closedAfter = false;
    for (auto& e : clientEv[0])
    {
        if (e.type == TransportEvent::Message && NumberOf(e.data) == 5)
            ++got;
        if (e.type == TransportEvent::Disconnected)
            closedAfter = got == 1;
    }
    CHECK_EQ(got, 1);
    CHECK(closedAfter);
}
