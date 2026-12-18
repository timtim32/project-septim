// The netlog records every message with its size (openspec: coop-transport "Netlog"). The test leaves its netlog in
// the temp folder (septim-netlog-test.bin), so toolchain/tools/netlog.py can be checked against it.
#include "Check.h"
#include "Coop/core/Messages.h"
#include "Coop/core/Netlog.h"

#include <cstdio>
#include <filesystem>

using namespace coop;

TEST_CASE("netlog: totals equal the bytes sent")
{
    ManualClock clock;
    LoopbackHub hub;
    auto hs = hub.Open(1), cs = hub.Open(2);
    DatagramTransport host(*hs, clock, 1), client(*cs, clock, 2);
    host.Listen(6);
    Netlog log(clock);
    const std::string path = (std::filesystem::temp_directory_path() / "septim-netlog-test.bin").string();
    REQUIRE(log.Open(path));
    client.SetTap(log.Tap());
    PeerId toHost = client.Connect(Address::MakeLoopback(1));
    for (int i = 0; i < 50; ++i)
    {
        clock.Advance(2);
        host.Update();
        client.Update();
        TransportEvent e;
        while (host.Poll(e) || client.Poll(e))
        {
        }
    }
    uint64_t sentReliable = 0, sentUnreliable = 0;
    for (uint32_t i = 0; i < 300; ++i)
    {
        log.SetFrame(i);
        PlayerState p;
        p.frame = i;
        Bytes b = Encode(p);
        client.Send(toHost, Lane::Unreliable, b);
        sentUnreliable += b.size();
        if (i % 30 == 0)
        {
            TimeWeather t;
            Bytes tb = Encode(t);
            client.Send(toHost, Lane::Reliable, tb);
            sentReliable += tb.size();
        }
        clock.Advance(33);
        client.Update();
        host.Update();
    }
    log.Close();
    std::vector<NetlogRecord> recs;
    REQUIRE(Netlog::Read(path, recs));
    uint64_t gotReliable = 0, gotUnreliable = 0;
    int stateMessages = 0;
    for (const auto& r : recs)
    {
        if (r.direction != 0)
            continue;
        (r.lane == 0 ? gotReliable : gotUnreliable) += r.size;
        stateMessages += r.type == static_cast<uint16_t>(MsgType::PlayerState);
    }
    CHECK_EQ(gotReliable, sentReliable);
    CHECK_EQ(gotUnreliable, sentUnreliable);
    CHECK_EQ(stateMessages, 300);
    CHECK_EQ(recs.back().frame, 299u);
    PeerStats st;
    REQUIRE(client.Stats(toHost, st));
    CHECK_EQ(st.bytesSent[1], sentUnreliable);
}
