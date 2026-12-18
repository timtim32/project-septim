// Messages, the handshake and the golden fixtures (openspec: coop-transport "Session handshake", unit-tests
// "Golden wire-format fixtures", "Round-trip coverage").
#include "Check.h"
#include "Coop/core/Hash.h"
#include "Coop/core/Messages.h"

#include <cstdio>
#include <random>
#include <string>

using namespace coop;

namespace
{
std::vector<PluginEntry> VanillaPlugins()
{
    return {{"Oblivion.esm", 277303437ull, 0x1a2b3c4du},
            {"DLCShiveringIsles.esp", 220211408ull, 0x55aa55aau},
            {"Knights.esp", 5876125ull, 0x01020304u}};
}

Hello SampleHello()
{
    Hello h;
    h.build = "septim-dev-3ea0a5b";
    h.playerName = "Client One";
    h.plugins = VanillaPlugins();
    h.loadOrderHash = LoadOrderHash(h.plugins);
    return h;
}

TimeWeather SampleTime()
{
    TimeWeather t;
    t.year = 433;
    t.month = 7;
    t.day = 27;
    t.gameHour = quant::FromRange(quant::ToRange(13.25f, 0, 24, 24), 0, 24, 24);
    t.daysPassed = 3.5f;
    t.timeScale = 30.0f;
    t.weather = 0x00038EEE;
    t.prevWeather = 0x0003A6DA;
    t.transition = quant::FromRange(quant::ToRange(0.5f, 0, 1, 16), 0, 1, 16);
    return t;
}

PlayerState SamplePlayer()
{
    PlayerState p;
    p.playerId = 2;
    p.frame = 123456;
    p.worldspace = 0x0000003C;
    p.pos[0] = 47448.0625f;
    p.pos[1] = 82900.5f;
    p.pos[2] = -400.25f;
    p.heading = quant::Angle(quant::Angle(1.5f));
    p.vel[0] = 120.125f;
    p.vel[1] = -40.5f;
    p.vel[2] = 0;
    p.moveFlags = 0x0021;
    return p;
}

PlayerJoined SampleJoined()
{
    PlayerJoined j;
    j.playerId = 3;
    j.name = "Tim";
    j.race = 0x0000907;
    j.female = 0;
    j.appearance = {1, 2, 3, 250, 251, 252};
    return j;
}

// Writes `bytes` to the fixture `name` with --write-fixtures; otherwise compares them with the committed file.
template <typename T> void Fixture(const char* name, const T& expected)
{
    std::string path = std::string(check::FixtureDir()) + "/" + name + ".bin";
    Bytes bytes = Encode(expected);
    if (check::WriteFixtures())
    {
        FILE* f = std::fopen(path.c_str(), "wb");
        REQUIRE(f != nullptr);
        std::fwrite(bytes.data(), 1, bytes.size(), f);
        std::fclose(f);
        return;
    }
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!CHECK(f != nullptr))
    {
        std::printf("  missing fixture %s (run septim_tests --write-fixtures)\n", path.c_str());
        return;
    }
    Bytes file;
    uint8_t buf[4096];
    size_t n;
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0)
        file.insert(file.end(), buf, buf + n);
    std::fclose(f);
    T decoded;
    CHECK(Decode(file, decoded));
    CHECK(decoded == expected);
    CHECK(file == bytes);
}
}  // namespace

TEST_CASE("hash: SHA-256 and CRC-32 known values")
{
    uint8_t d[32];
    Sha256 a;
    a.Update("abc", 3);
    a.Final(d);
    CHECK_EQ(Sha256::Hex(d), std::string("ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"));
    Sha256 e;
    e.Final(d);
    CHECK_EQ(Sha256::Hex(d), std::string("e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"));
    std::string million(1000000, 'a');
    Sha256 m;
    m.Update(million.data(), 333333);
    m.Update(million.data() + 333333, million.size() - 333333);
    m.Final(d);
    CHECK_EQ(Sha256::Hex(d), std::string("cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0"));
    CHECK_EQ(Crc32Update(0, "123456789", 9), 0xCBF43926u);
    CHECK_EQ(Crc32Update(Crc32Update(0, "1234", 4), "56789", 5), 0xCBF43926u);
}

TEST_CASE("messages: round trips")
{
    std::mt19937 rng(99);
    for (int i = 0; i < 2000; ++i)
    {
        PlayerState p;
        p.playerId = static_cast<uint8_t>(rng() % 6);
        p.frame = rng();
        p.cell = rng();
        p.worldspace = rng();
        for (float& v : p.pos)
            v = std::uniform_real_distribution<float>(-262144.0f, 262144.0f)(rng);
        p.heading = std::uniform_real_distribution<float>(0, 6.28f)(rng);
        for (float& v : p.vel)
            v = std::uniform_real_distribution<float>(-1000.0f, 1000.0f)(rng);
        p.moveFlags = static_cast<uint16_t>(rng());
        PlayerState q;
        REQUIRE(Decode(Encode(p), q));
        bool ok = q == p && q.frame == p.frame && q.playerId == p.playerId;
        for (int k = 0; k < 3; ++k)
            ok = ok && std::fabs(q.pos[k] - p.pos[k]) <= quant::kPositionError + 0.02f &&
                 std::fabs(q.vel[k] - p.vel[k]) <= quant::kVelocityError + 1e-4f;
        REQUIRE(ok);
    }
    Hello h = SampleHello(), h2;
    CHECK(Decode(Encode(h), h2) && h2 == h);
    TimeWeather t = SampleTime(), t2;
    CHECK(Decode(Encode(t), t2) && t2 == t);
    CHECK(std::fabs(t2.gameHour - 13.25f) < 1e-5f);
    PlayerJoined j = SampleJoined(), j2;
    CHECK(Decode(Encode(j), j2) && j2 == j);
    Refuse rf{RefuseReason::LoadOrder, "load order differs: Knights.esp"}, rf2;
    CHECK(Decode(Encode(rf), rf2) && rf2 == rf);
    // A message of another type, or one cut short, does not decode.
    Welcome w;
    CHECK(!Decode(Encode(rf), w));
    Bytes cut = Encode(h);
    cut.pop_back();
    CHECK(!Decode(cut, h2));
    CHECK(PeekType(Encode(t)) == MsgType::TimeWeather);
}

TEST_CASE("handshake: admission")
{
    HostInfo host{"septim-dev-3ea0a5b", VanillaPlugins()};
    Welcome w;
    Refuse r;
    Hello ok = SampleHello();
    CHECK(Admit(ok, host, 1, 1, w, r));
    CHECK_EQ(int(w.playerId), 1);
    CHECK_EQ(int(w.maxPlayers), 6);

    Hello bigger = SampleHello();
    bigger.plugins[2].size += 1;   // one plugin of a different size
    bigger.loadOrderHash = LoadOrderHash(bigger.plugins);
    CHECK(!Admit(bigger, host, 1, 1, w, r));
    CHECK(r.reason == RefuseReason::LoadOrder);
    CHECK_EQ(r.detail, std::string("load order differs: Knights.esp"));

    Hello extra = SampleHello();
    extra.plugins.push_back({"Unique Landscapes.esp", 100, 7});
    extra.loadOrderHash = LoadOrderHash(extra.plugins);
    CHECK(!Admit(extra, host, 1, 1, w, r));
    CHECK_EQ(r.detail, std::string("load order differs: Unique Landscapes.esp"));

    Hello oldBuild = SampleHello();
    oldBuild.build = "septim-dev-0000000";
    CHECK(!Admit(oldBuild, host, 1, 1, w, r) && r.reason == RefuseReason::Build);

    Hello oldProtocol = SampleHello();
    oldProtocol.protocol = 0;
    CHECK(!Admit(oldProtocol, host, 1, 1, w, r) && r.reason == RefuseReason::Protocol);

    CHECK(Admit(ok, host, 5, 5, w, r));   // the sixth player
    CHECK(!Admit(ok, host, 6, 6, w, r));  // the seventh
    CHECK(r.reason == RefuseReason::Full);
    CHECK_EQ(r.detail, std::string("session full"));
}

TEST_CASE("fixtures: golden wire format")
{
    Fixture("hello", SampleHello());
    Fixture("welcome", Welcome{4, 6});
    Fixture("refuse", Refuse{RefuseReason::Full, "session full"});
    Fixture("time_weather", SampleTime());
    Fixture("player_state", SamplePlayer());
    Fixture("player_joined", SampleJoined());
    Fixture("player_left", PlayerLeft{3, "timed out"});
}
