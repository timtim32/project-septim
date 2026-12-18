// The co-op transport (openspec: coop-transport, design D2): ITransport and our own reliable UDP connection layer
// over any IDatagramSocket. Single-threaded: the owner calls Update() and Poll() (NetWorker runs it on a thread).
#ifndef SEPTIM_COOP_TRANSPORT_H
#define SEPTIM_COOP_TRANSPORT_H

#include "Coop/core/Datagram.h"

#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace coop
{

enum class Lane : uint8_t
{
    Reliable = 0,     // ordered, exactly once, any size (split into fragments)
    Unreliable = 1,   // newest wins, at most kMaxUnreliable bytes
};
constexpr int kLaneCount = 2;

using PeerId = uint32_t;
constexpr PeerId kNoPeer = 0;

struct TransportEvent
{
    enum Type : uint8_t
    {
        Connected,
        Disconnected,
        Message,
    };
    Type type = Message;
    PeerId peer = kNoPeer;
    Lane lane = Lane::Reliable;
    Bytes data;
    std::string reason;   // Disconnected: "timed out", "closed by peer", "connect timed out", ...
};

struct PeerStats
{
    Address address;
    bool connected = false;
    double rttMs = 0;
    double loss = 0;   // 0..1, share of packets not acknowledged
    uint64_t bytesSent[kLaneCount] = {};
    uint64_t bytesReceived[kLaneCount] = {};
    double sendBytesPerSec[kLaneCount] = {};   // over the last full second
    double recvBytesPerSec[kLaneCount] = {};
    uint64_t packetsSent = 0, packetsReceived = 0, resends = 0;
    size_t queuedReliable = 0;   // reliable fragments not yet acknowledged
};

// Called for every message sent or delivered: direction (0 sent, 1 received), peer, lane, payload. The netlog uses it.
using MessageTap = std::function<void(int direction, PeerId peer, Lane lane, const uint8_t* data, size_t size)>;

class ITransport
{
public:
    virtual ~ITransport() = default;
    // Accept incoming connections (the socket is already bound).
    virtual void Listen(size_t maxPeers) = 0;
    virtual PeerId Connect(const Address& to) = 0;
    virtual bool Send(PeerId peer, Lane lane, const uint8_t* data, size_t size) = 0;
    bool Send(PeerId peer, Lane lane, const Bytes& data) { return Send(peer, lane, data.data(), data.size()); }
    // Receives, acknowledges, resends and sends what is queued. Call often (every few milliseconds).
    virtual void Update() = 0;
    virtual bool Poll(TransportEvent& event) = 0;
    // Closes after the queued reliable messages are acknowledged (at most 2 s), then tells the peer.
    virtual void Disconnect(PeerId peer) = 0;
    virtual bool Stats(PeerId peer, PeerStats& out) const = 0;
    virtual std::vector<PeerId> Peers() const = 0;
    virtual void SetTap(MessageTap tap) = 0;
};

constexpr size_t kMaxPacket = 1200;       // bytes per datagram, safely below common MTUs
constexpr size_t kMaxFragment = 1000;     // payload bytes per reliable fragment
constexpr size_t kMaxUnreliable = 1100;   // payload bytes of one unreliable message
constexpr double kTimeoutMs = 10000;      // a peer silent this long is gone
constexpr double kConnectTimeoutMs = 5000;

class DatagramTransport : public ITransport
{
public:
    DatagramTransport(IDatagramSocket& socket, const IClock& clock, uint32_t seed = 0);
    ~DatagramTransport() override;
    void Listen(size_t maxPeers) override;
    PeerId Connect(const Address& to) override;
    bool Send(PeerId peer, Lane lane, const uint8_t* data, size_t size) override;
    using ITransport::Send;
    void Update() override;
    bool Poll(TransportEvent& event) override;
    void Disconnect(PeerId peer) override;
    // Debug (`coop kill`): forgets the peer without telling it, as a crash would; the other side times out.
    void Kill(PeerId peer);
    bool Stats(PeerId peer, PeerStats& out) const override;
    std::vector<PeerId> Peers() const override;
    void SetTap(MessageTap tap) override { m_tap = std::move(tap); }
    // Most packets one peer gets per Update (pacing; 64 x 1200 bytes at 500 updates/s is ample for a join).
    void SetPacketBudget(int packetsPerUpdate) { m_budget = packetsPerUpdate; }

    struct Peer;

private:
    void HandleDatagram(const Address& from, const Bytes& data);
    void HandleData(Peer& p, Reader& r);
    void Flush(Peer& p, double now);
    void SendControl(const Address& to, uint8_t kind, uint32_t connId, uint8_t extra = 0);
    void Drop(PeerId id, const std::string& reason, bool notifyRemote);
    Peer* FindByAddress(const Address& a);

    IDatagramSocket& m_socket;
    const IClock& m_clock;
    std::map<PeerId, std::unique_ptr<Peer>> m_peers;
    std::deque<TransportEvent> m_events;
    PeerId m_nextId = 1;
    size_t m_maxIncoming = 0;   // 0: not listening
    uint32_t m_seed;
    int m_budget = 64;
    MessageTap m_tap;
};

}  // namespace coop

#endif
