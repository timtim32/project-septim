#include "Coop/core/Messages.h"

#include "Coop/core/Hash.h"

namespace coop
{

namespace
{
constexpr size_t kMaxPlugins = 1024;

Writer Begin(Bytes& b, MsgType t)
{
    Writer w(b);
    w.U16(static_cast<uint16_t>(t));
    return w;
}

bool BeginRead(Reader& r, MsgType t) { return r.U16() == static_cast<uint16_t>(t) && !r.Failed(); }
}  // namespace

MsgType PeekType(const uint8_t* data, size_t size)
{
    if (size < 2)
        return MsgType::None;
    return static_cast<MsgType>(data[0] | (data[1] << 8));
}

const char* TypeName(MsgType t)
{
    switch (t)
    {
        case MsgType::Hello: return "Hello";
        case MsgType::Welcome: return "Welcome";
        case MsgType::Refuse: return "Refuse";
        case MsgType::TimeWeather: return "TimeWeather";
        case MsgType::PlayerState: return "PlayerState";
        case MsgType::PlayerJoined: return "PlayerJoined";
        case MsgType::PlayerLeft: return "PlayerLeft";
        default: return "?";
    }
}

Bytes Encode(const Hello& m)
{
    Bytes b;
    Writer w = Begin(b, MsgType::Hello);
    w.U16(m.protocol);
    w.Str(m.build);
    w.Str(m.playerName);
    w.VarU32(static_cast<uint32_t>(m.plugins.size()));
    for (const PluginEntry& p : m.plugins)
    {
        w.Str(p.name);
        w.U64(p.size);
        w.U32(p.crc);
    }
    w.Raw(m.loadOrderHash.data(), m.loadOrderHash.size());
    return b;
}

bool Decode(const Bytes& b, Hello& m)
{
    Reader r(b);
    if (!BeginRead(r, MsgType::Hello))
        return false;
    m.protocol = r.U16();
    // A Hello from another protocol version may not parse past this point; the host still answers it.
    m.build = r.Str(256);
    m.playerName = r.Str(256);
    uint32_t n = r.VarU32();
    if (n > kMaxPlugins)
        return false;
    m.plugins.resize(n);
    for (PluginEntry& p : m.plugins)
    {
        p.name = r.Str(512);
        p.size = r.U64();
        p.crc = r.U32();
    }
    r.Raw(m.loadOrderHash.data(), m.loadOrderHash.size());
    return r.Done();
}

Bytes Encode(const Welcome& m)
{
    Bytes b;
    Writer w = Begin(b, MsgType::Welcome);
    w.U8(m.playerId);
    w.U8(m.maxPlayers);
    return b;
}

bool Decode(const Bytes& b, Welcome& m)
{
    Reader r(b);
    if (!BeginRead(r, MsgType::Welcome))
        return false;
    m.playerId = r.U8();
    m.maxPlayers = r.U8();
    return r.Done();
}

Bytes Encode(const Refuse& m)
{
    Bytes b;
    Writer w = Begin(b, MsgType::Refuse);
    w.U8(static_cast<uint8_t>(m.reason));
    w.Str(m.detail);
    return b;
}

bool Decode(const Bytes& b, Refuse& m)
{
    Reader r(b);
    if (!BeginRead(r, MsgType::Refuse))
        return false;
    m.reason = static_cast<RefuseReason>(r.U8());
    m.detail = r.Str(1024);
    return r.Done();
}

Bytes Encode(const TimeWeather& m)
{
    Bytes b;
    Writer w = Begin(b, MsgType::TimeWeather);
    w.U16(m.year);
    w.U8(m.month);
    w.U8(m.day);
    uint32_t hour = quant::ToRange(m.gameHour, 0.0f, 24.0f, 24);
    w.U16(static_cast<uint16_t>(hour));
    w.U8(static_cast<uint8_t>(hour >> 16));
    w.F32(m.daysPassed);
    w.F32(m.timeScale);
    w.U32(m.weather);
    w.U32(m.prevWeather);
    w.U16(static_cast<uint16_t>(quant::ToRange(m.transition, 0.0f, 1.0f, 16)));
    return b;
}

bool Decode(const Bytes& b, TimeWeather& m)
{
    Reader r(b);
    if (!BeginRead(r, MsgType::TimeWeather))
        return false;
    m.year = r.U16();
    m.month = r.U8();
    m.day = r.U8();
    uint32_t hour = r.U16();
    hour |= uint32_t(r.U8()) << 16;
    m.gameHour = quant::FromRange(hour, 0.0f, 24.0f, 24);
    m.daysPassed = r.F32();
    m.timeScale = r.F32();
    m.weather = r.U32();
    m.prevWeather = r.U32();
    m.transition = quant::FromRange(r.U16(), 0.0f, 1.0f, 16);
    return r.Done();
}

bool TimeWeather::operator==(const TimeWeather& o) const { return Encode(*this) == Encode(o); }

Bytes Encode(const PlayerState& m)
{
    Bytes b;
    Writer w = Begin(b, MsgType::PlayerState);
    w.U8(m.playerId);
    w.U32(m.frame);
    w.U32(m.cell);
    w.U32(m.worldspace);
    for (float v : m.pos)
        w.I32(quant::Position(v));
    w.U16(quant::Angle(m.heading));
    for (float v : m.vel)
        w.I16(quant::Velocity(v));
    w.U16(m.moveFlags);
    return b;
}

bool Decode(const Bytes& b, PlayerState& m)
{
    Reader r(b);
    if (!BeginRead(r, MsgType::PlayerState))
        return false;
    m.playerId = r.U8();
    m.frame = r.U32();
    m.cell = r.U32();
    m.worldspace = r.U32();
    for (float& v : m.pos)
        v = quant::Position(r.I32());
    m.heading = quant::Angle(r.U16());
    for (float& v : m.vel)
        v = quant::Velocity(r.I16());
    m.moveFlags = r.U16();
    return r.Done();
}

bool PlayerState::operator==(const PlayerState& o) const { return Encode(*this) == Encode(o); }

Bytes Encode(const PlayerJoined& m)
{
    Bytes b;
    Writer w = Begin(b, MsgType::PlayerJoined);
    w.U8(m.playerId);
    w.Str(m.name);
    w.U32(m.race);
    w.U8(m.female);
    w.VarU32(static_cast<uint32_t>(m.appearance.size()));
    w.Raw(m.appearance.data(), m.appearance.size());
    return b;
}

bool Decode(const Bytes& b, PlayerJoined& m)
{
    Reader r(b);
    if (!BeginRead(r, MsgType::PlayerJoined))
        return false;
    m.playerId = r.U8();
    m.name = r.Str(256);
    m.race = r.U32();
    m.female = r.U8();
    uint32_t n = r.VarU32();
    if (r.Failed() || n > r.Remaining())
        return false;
    m.appearance.resize(n);
    r.Raw(m.appearance.data(), n);
    return r.Done();
}

Bytes Encode(const PlayerLeft& m)
{
    Bytes b;
    Writer w = Begin(b, MsgType::PlayerLeft);
    w.U8(m.playerId);
    w.Str(m.reason);
    return b;
}

bool Decode(const Bytes& b, PlayerLeft& m)
{
    Reader r(b);
    if (!BeginRead(r, MsgType::PlayerLeft))
        return false;
    m.playerId = r.U8();
    m.reason = r.Str(256);
    return r.Done();
}

std::array<uint8_t, 32> LoadOrderHash(const std::vector<PluginEntry>& plugins)
{
    Sha256 h;
    for (const PluginEntry& p : plugins)
    {
        Bytes b;
        Writer w(b);
        w.Str(p.name);
        w.U64(p.size);
        w.U32(p.crc);
        h.Update(b.data(), b.size());
    }
    std::array<uint8_t, 32> out{};
    h.Final(out.data());
    return out;
}

std::string FirstDifference(const std::vector<PluginEntry>& a, const std::vector<PluginEntry>& b)
{
    size_t n = a.size() < b.size() ? a.size() : b.size();
    for (size_t i = 0; i < n; ++i)
        if (!(a[i] == b[i]))
            return a[i].name == b[i].name ? a[i].name : a[i].name + " / " + b[i].name;
    if (a.size() > n)
        return a[n].name;
    if (b.size() > n)
        return b[n].name;
    return std::string();
}

bool Admit(const Hello& hello, const HostInfo& host, size_t players, uint8_t nextPlayerId, Welcome& welcome,
           Refuse& refuse)
{
    if (hello.protocol != kProtocolVersion)
    {
        refuse = {RefuseReason::Protocol, "protocol differs: host " + std::to_string(kProtocolVersion) + ", client " +
                                              std::to_string(hello.protocol)};
        return false;
    }
    if (hello.build != host.build)
    {
        refuse = {RefuseReason::Build, "build differs: host " + host.build + ", client " + hello.build};
        return false;
    }
    if (hello.loadOrderHash != LoadOrderHash(host.plugins) || LoadOrderHash(hello.plugins) != hello.loadOrderHash)
    {
        std::string which = FirstDifference(host.plugins, hello.plugins);
        refuse = {RefuseReason::LoadOrder, "load order differs: " + (which.empty() ? "hash" : which)};
        return false;
    }
    if (players >= kMaxPlayers)
    {
        refuse = {RefuseReason::Full, "session full"};
        return false;
    }
    welcome.playerId = nextPlayerId;
    welcome.maxPlayers = static_cast<uint8_t>(kMaxPlayers);
    return true;
}

}  // namespace coop
