// Co-op messages (openspec: coop-transport; design D4): a u16 type, then a hand-written little-endian body with
// explicit quantisation. Every type has a round-trip test and a golden fixture (tests/fixtures). Changing a body
// changes the wire format: raise kProtocolVersion and rewrite the fixtures in the same change.
#ifndef SEPTIM_COOP_MESSAGES_H
#define SEPTIM_COOP_MESSAGES_H

#include "Coop/core/Wire.h"

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace coop
{

constexpr uint16_t kProtocolVersion = 1;
constexpr size_t kMaxPlayers = 6;   // the host and five clients (decided 2026-12-18)

enum class MsgType : uint16_t
{
    None = 0,
    Hello = 1,         // client -> host, first message
    Welcome = 2,       // host -> client: accepted
    Refuse = 3,        // host -> client: refused, then the host disconnects
    TimeWeather = 4,   // host -> clients, once a second
    PlayerState = 5,   // owner -> host -> others, 30 Hz, unreliable
    PlayerJoined = 6,  // host -> clients: a player's appearance, to make their puppet
    PlayerLeft = 7,    // host -> clients
};

struct PluginEntry
{
    std::string name;
    uint64_t size = 0;
    uint32_t crc = 0;
    bool operator==(const PluginEntry& o) const { return name == o.name && size == o.size && crc == o.crc; }
};

struct Hello
{
    uint16_t protocol = kProtocolVersion;
    std::string build;
    std::string playerName;
    std::vector<PluginEntry> plugins;
    std::array<uint8_t, 32> loadOrderHash{};
    bool operator==(const Hello& o) const
    {
        return protocol == o.protocol && build == o.build && playerName == o.playerName && plugins == o.plugins &&
               loadOrderHash == o.loadOrderHash;
    }
};

struct Welcome
{
    uint8_t playerId = 0;   // 0 is the host
    uint8_t maxPlayers = static_cast<uint8_t>(kMaxPlayers);
    bool operator==(const Welcome& o) const { return playerId == o.playerId && maxPlayers == o.maxPlayers; }
};

enum class RefuseReason : uint8_t
{
    Protocol = 1,
    Build = 2,
    LoadOrder = 3,
    Full = 4,
};

struct Refuse
{
    RefuseReason reason = RefuseReason::Full;
    std::string detail;   // "load order differs: Oblivion.esm", "session full", ...
    bool operator==(const Refuse& o) const { return reason == o.reason && detail == o.detail; }
};

struct TimeWeather
{
    uint16_t year = 0;
    uint8_t month = 0;   // 0..11, as the game's GameMonth
    uint8_t day = 0;
    float gameHour = 0;     // 0..24, sent as 24 bits: error at most 0.0000008 h
    float daysPassed = 0;   // sent as a float
    float timeScale = 0;
    uint32_t weather = 0;       // form ids
    uint32_t prevWeather = 0;
    float transition = 0;   // 0..1, 16 bits
    bool operator==(const TimeWeather& o) const;
};

struct PlayerState
{
    uint8_t playerId = 0;
    uint32_t frame = 0;
    uint32_t cell = 0;         // interior cell form id, or 0 outdoors
    uint32_t worldspace = 0;   // worldspace form id outdoors
    float pos[3] = {};         // 1/16 unit
    float heading = 0;         // radians, 16 bits
    float vel[3] = {};         // 1/8 unit/s, +-4095
    uint16_t moveFlags = 0;
    bool operator==(const PlayerState& o) const;
};

struct PlayerJoined
{
    uint8_t playerId = 0;
    std::string name;
    uint32_t race = 0;   // form id
    uint8_t female = 0;
    Bytes appearance;   // the engine's own encoding of face and body (engine adapter)
    bool operator==(const PlayerJoined& o) const
    {
        return playerId == o.playerId && name == o.name && race == o.race && female == o.female &&
               appearance == o.appearance;
    }
};

struct PlayerLeft
{
    uint8_t playerId = 0;
    std::string reason;
    bool operator==(const PlayerLeft& o) const { return playerId == o.playerId && reason == o.reason; }
};

// The type of an encoded message, or None when it is too short.
MsgType PeekType(const uint8_t* data, size_t size);
inline MsgType PeekType(const Bytes& b) { return PeekType(b.data(), b.size()); }
const char* TypeName(MsgType t);

Bytes Encode(const Hello& m);
Bytes Encode(const Welcome& m);
Bytes Encode(const Refuse& m);
Bytes Encode(const TimeWeather& m);
Bytes Encode(const PlayerState& m);
Bytes Encode(const PlayerJoined& m);
Bytes Encode(const PlayerLeft& m);

// False when the type differs, a field is cut short, or bytes are left over.
bool Decode(const Bytes& b, Hello& m);
bool Decode(const Bytes& b, Welcome& m);
bool Decode(const Bytes& b, Refuse& m);
bool Decode(const Bytes& b, TimeWeather& m);
bool Decode(const Bytes& b, PlayerState& m);
bool Decode(const Bytes& b, PlayerJoined& m);
bool Decode(const Bytes& b, PlayerLeft& m);

// The load-order hash (design D5): SHA-256 over every plugin's name, size and CRC-32, in load order.
std::array<uint8_t, 32> LoadOrderHash(const std::vector<PluginEntry>& plugins);
// The name of the first plugin that differs between two load orders, "" when they are the same.
std::string FirstDifference(const std::vector<PluginEntry>& a, const std::vector<PluginEntry>& b);

// What the host knows about itself when it judges a Hello.
struct HostInfo
{
    std::string build;
    std::vector<PluginEntry> plugins;
};
// The host's answer to a Hello: true with `welcome` filled, or false with `refuse` filled. `players` counts the host.
bool Admit(const Hello& hello, const HostInfo& host, size_t players, uint8_t nextPlayerId, Welcome& welcome,
           Refuse& refuse);

}  // namespace coop

#endif
