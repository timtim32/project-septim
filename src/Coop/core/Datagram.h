// Datagram layer of the co-op transport (design D2): addresses, a clock, the socket interface, an in-process
// loopback hub and the link simulation that sits between a socket and the connection layer.
#ifndef SEPTIM_COOP_DATAGRAM_H
#define SEPTIM_COOP_DATAGRAM_H

#include "Coop/core/Wire.h"

#include <cstdint>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <random>
#include <string>
#include <vector>

namespace coop
{

struct Address
{
    enum Kind : uint8_t
    {
        None = 0,
        Loopback = 1,   // an endpoint of a LoopbackHub; `port` is its id
        IPv4 = 2,
        IPv6 = 3,
    };
    Kind kind = None;
    uint8_t ip[16] = {};   // IPv4 in the first 4 bytes
    uint16_t port = 0;

    static Address MakeLoopback(uint16_t id);
    static Address MakeIPv4(uint8_t a, uint8_t b, uint8_t c, uint8_t d, uint16_t port);
    // "127.0.0.1:27015", "[::1]:27015", "loop:3"; false on anything else.
    static bool Parse(const std::string& text, Address& out);
    std::string ToString() const;
    bool operator==(const Address& o) const;
    bool operator!=(const Address& o) const { return !(*this == o); }
    bool operator<(const Address& o) const;
};

class IClock
{
public:
    virtual ~IClock() = default;
    virtual double NowMs() const = 0;
};

class SteadyClock : public IClock
{
public:
    double NowMs() const override;
};

// A clock tests move by hand, so time-dependent behaviour is deterministic.
class ManualClock : public IClock
{
public:
    double NowMs() const override { return m_now; }
    void Advance(double ms) { m_now += ms; }

private:
    double m_now = 1000.0;
};

class IDatagramSocket
{
public:
    virtual ~IDatagramSocket() = default;
    virtual bool Send(const Address& to, const uint8_t* data, size_t size) = 0;
    // Non-blocking: false when no datagram is waiting.
    virtual bool Receive(Address& from, Bytes& data) = 0;
    virtual Address LocalAddress() const = 0;
};

// In-process "network" of loopback sockets, for unit tests and (later) the host's own player. Thread-safe.
class LoopbackHub
{
public:
    std::unique_ptr<IDatagramSocket> Open(uint16_t id);

private:
    friend class LoopbackSocket;
    struct Datagram
    {
        Address from;
        Bytes data;
    };
    std::mutex m_mutex;
    std::map<uint16_t, std::deque<Datagram>> m_queues;
};

// Simulated link conditions (openspec: coop-transport "Simulated link"). They act on datagrams, below the
// connection layer, so the reliable lane still delivers everything (design D2).
struct LinkConfig
{
    double latencyMs = 0;   // one way, added to every datagram this side sends
    double jitterMs = 0;    // plus a uniform 0..jitter
    double loss = 0;        // 0..1, chance a datagram is dropped
    double reorder = 0;     // 0..1, chance a datagram is held back an extra 0..max(20, latency) ms
    double duplicate = 0;   // 0..1, chance a datagram is sent twice
    bool Active() const { return latencyMs > 0 || jitterMs > 0 || loss > 0 || reorder > 0 || duplicate > 0; }
};

class LinkSimSocket : public IDatagramSocket
{
public:
    LinkSimSocket(IDatagramSocket& inner, const IClock& clock, uint32_t seed = 1);
    void SetDefault(const LinkConfig& config);
    void SetFor(const Address& to, const LinkConfig& config);
    LinkConfig ConfigFor(const Address& to) const;
    // Sends the held datagrams that are due. Receive and Send call it too; the transport calls it every update.
    void Pump();
    bool Send(const Address& to, const uint8_t* data, size_t size) override;
    bool Receive(Address& from, Bytes& data) override;
    Address LocalAddress() const override { return m_inner.LocalAddress(); }
    size_t HeldCount() const { return m_held.size(); }

private:
    struct HeldDatagram
    {
        double due;
        uint64_t order;
        Address to;
        Bytes data;
    };
    static bool Later(const HeldDatagram& a, const HeldDatagram& b)
    {
        return a.due != b.due ? a.due > b.due : a.order > b.order;
    }
    void Hold(const Address& to, const uint8_t* data, size_t size, const LinkConfig& c);
    IDatagramSocket& m_inner;
    const IClock& m_clock;
    std::mt19937 m_rng;
    LinkConfig m_default;
    std::map<Address, LinkConfig> m_perPeer;
    std::vector<HeldDatagram> m_held;   // a heap ordered by due time
    uint64_t m_order = 0;
};

}  // namespace coop

#endif
