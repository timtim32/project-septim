// Reliable UDP for co-op (design D2). Per datagram: an 8-byte header (magic, version, kind, connection id), and for
// data packets a packet sequence number with an (optional) acknowledgement of the newest received packet and a bitfield
// of the 32 before it. Reliable messages are split into fragments with their own sequence numbers; a fragment is resent
// until a packet that carried it is acknowledged, and the receiver delivers fragments in order and joins them.
// Unreliable messages ride in the same packets and are delivered when their packet is newer than the last one that
// carried any.
#include "Coop/core/Transport.h"

#include <algorithm>
#include <cmath>

namespace coop
{

namespace
{
constexpr uint16_t kMagic = 0x5053;  // "SP"
constexpr uint8_t kVersion = 1;
enum Kind : uint8_t
{
    kConnect = 1,
    kAccept = 2,
    kReject = 3,
    kData = 4,
    kDisconnect = 5,
};
enum Chunk : uint8_t
{
    kChunkReliable = 1,
    kChunkUnreliable = 2,
};
enum RejectReason : uint8_t
{
    kRejectFull = 1,
    kRejectNotListening = 2,
};
constexpr uint8_t kMoreFragments = 1;
constexpr size_t kHeader = 8;
constexpr uint16_t kWindow = 1024;  // reliable fragments in flight
constexpr size_t kSentRing = 1024;  // packets remembered for acknowledgement
constexpr double kConnectRetryMs = 250;
constexpr double kKeepAliveMs = 100;
constexpr double kCloseMs = 2000;
constexpr size_t kMaxReliableMessage = 64u << 20;

bool SeqNewer(uint16_t a, uint16_t b) { return static_cast<int16_t>(static_cast<uint16_t>(a - b)) > 0; }

void WriteHeader(Writer& w, uint8_t kind, uint32_t connId)
{
    w.U16(kMagic);
    w.U8(kVersion);
    w.U8(kind);
    w.U32(connId);
}
}  // namespace

struct DatagramTransport::Peer
{
    PeerId id = kNoPeer;
    Address addr;
    uint32_t connId = 0;
    bool connected = false;
    bool outgoing = false;
    bool closing = false;  // Disconnect asked: goes once the reliable queue is sent, or after kCloseMs
    double closeBy = 0;
    double created = 0, lastRecv = 0, lastSend = -1e9, lastConnectTry = -1e9;

    // Packets sent, for acknowledgements, RTT and loss.
    struct Sent
    {
        bool valid = false;
        bool acked = false;
        uint16_t seq = 0;
        double time = 0;
        std::vector<uint16_t> fragments;
    };
    uint16_t nextPacketSeq = 0;
    std::vector<Sent> sent = std::vector<Sent>(kSentRing);
    std::deque<std::pair<uint16_t, double>> lossPending;  // packets not yet judged acked or lost

    // Packets received, for our acknowledgements.
    bool haveRecv = false;
    uint16_t latestRecv = 0;
    uint32_t recvBits = 0;
    bool ackOwed = false;

    // Reliable fragments to send, oldest unacknowledged first, contiguous ids.
    struct Out
    {
        uint16_t id = 0;
        uint8_t flags = 0;
        Bytes data;
        double lastSent = -1;
        bool acked = false;
    };
    std::deque<Out> out;
    uint16_t nextFragment = 0;
    std::deque<Bytes> unreliable;

    // Reliable fragments received ahead of order, and the message being joined.
    uint16_t expected = 0;
    std::map<uint16_t, std::pair<uint8_t, Bytes>> ahead;
    Bytes joining;
    bool haveUnreliable = false;
    uint16_t lastUnreliableSeq = 0;

    // Statistics.
    bool haveRtt = false;
    double srtt = 0, rttvar = 0, loss = 0;
    uint64_t bytesSent[kLaneCount] = {}, bytesReceived[kLaneCount] = {};
    uint64_t windowSent[kLaneCount] = {}, windowReceived[kLaneCount] = {};
    double rateSent[kLaneCount] = {}, rateReceived[kLaneCount] = {};
    double windowStart = 0;
    uint64_t packetsSent = 0, packetsReceived = 0, resends = 0;

    double Rto() const { return haveRtt ? std::min(1000.0, std::max(50.0, srtt + 4 * rttvar)) : 200.0; }
};

DatagramTransport::DatagramTransport(IDatagramSocket& socket, const IClock& clock, uint32_t seed)
    : m_socket(socket), m_clock(clock), m_seed(seed ? seed : 0x9E3779B9u)
{}

DatagramTransport::~DatagramTransport()
{
    for (auto& kv : m_peers)
        if (kv.second->connected)
            SendControl(kv.second->addr, kDisconnect, kv.second->connId);
}

void DatagramTransport::Listen(size_t maxPeers) { m_maxIncoming = maxPeers; }

PeerId DatagramTransport::Connect(const Address& to)
{
    std::unique_ptr<Peer> p(new Peer);
    p->id = m_nextId++;
    p->addr = to;
    m_seed = m_seed * 1664525u + 1013904223u;
    p->connId = (m_seed ^ (p->id * 2654435761u)) | 1u;
    p->outgoing = true;
    p->created = p->lastRecv = m_clock.NowMs();
    p->windowStart = p->created;
    PeerId id = p->id;
    m_peers[id] = std::move(p);
    return id;
}

bool DatagramTransport::Send(PeerId peer, Lane lane, const uint8_t* data, size_t size)
{
    auto it = m_peers.find(peer);
    if (it == m_peers.end())
        return false;
    Peer& p = *it->second;
    if (p.closing)
        return false;
    if (lane == Lane::Unreliable)
    {
        if (size > kMaxUnreliable || !p.connected)
            return false;
        p.unreliable.emplace_back(data, data + size);
    }
    else
    {
        if (size > kMaxReliableMessage)
            return false;
        size_t pos = 0;
        do
        {
            size_t n = std::min(kMaxFragment, size - pos);
            Peer::Out o;
            o.id = p.nextFragment++;
            o.flags = pos + n < size ? kMoreFragments : 0;
            o.data.assign(data + pos, data + pos + n);
            p.out.push_back(std::move(o));
            pos += n;
        } while (pos < size);
    }
    if (m_tap)
        m_tap(0, peer, lane, data, size);
    return true;
}

void DatagramTransport::SendControl(const Address& to, uint8_t kind, uint32_t connId, uint8_t extra)
{
    Bytes b;
    Writer w(b);
    WriteHeader(w, kind, connId);
    if (kind == kReject)
        w.U8(extra);
    m_socket.Send(to, b.data(), b.size());
}

DatagramTransport::Peer* DatagramTransport::FindByAddress(const Address& a)
{
    for (auto& kv : m_peers)
        if (kv.second->addr == a)
            return kv.second.get();
    return nullptr;
}

void DatagramTransport::Drop(PeerId id, const std::string& reason, bool notifyRemote)
{
    auto it = m_peers.find(id);
    if (it == m_peers.end())
        return;
    if (notifyRemote)
        for (int i = 0; i < 3; ++i)
            SendControl(it->second->addr, kDisconnect, it->second->connId);
    TransportEvent e;
    e.type = TransportEvent::Disconnected;
    e.peer = id;
    e.reason = reason;
    m_events.push_back(std::move(e));
    m_peers.erase(it);
}

void DatagramTransport::Disconnect(PeerId peer)
{
    auto it = m_peers.find(peer);
    if (it == m_peers.end())
        return;
    Peer& p = *it->second;
    if (!p.connected || p.out.empty())
    {
        Drop(peer, "closed", p.connected);
        return;
    }
    p.closing = true;  // what is queued still goes first, such as a Refuse
    p.closeBy = m_clock.NowMs() + kCloseMs;
}

void DatagramTransport::Kill(PeerId peer) { Drop(peer, "killed", false); }

void DatagramTransport::HandleDatagram(const Address& from, const Bytes& data)
{
    Reader r(data);
    if (data.size() < kHeader || r.U16() != kMagic || r.U8() != kVersion)
        return;
    uint8_t kind = r.U8();
    uint32_t connId = r.U32();
    Peer* p = FindByAddress(from);
    const double now = m_clock.NowMs();
    switch (kind)
    {
        case kConnect:
        {
            if (p && p->connId == connId)
            {
                if (!p->outgoing)
                    SendControl(from, kAccept, connId);  // our Accept was lost
                return;
            }
            if (p && !p->outgoing)
                Drop(p->id, "reconnected", false);  // a new connection from the same address
            if (!m_maxIncoming)
            {
                SendControl(from, kReject, connId, kRejectNotListening);
                return;
            }
            size_t incoming = 0;
            for (auto& kv : m_peers)
                incoming += kv.second->outgoing ? 0 : 1;
            if (incoming >= m_maxIncoming)
            {
                SendControl(from, kReject, connId, kRejectFull);
                return;
            }
            std::unique_ptr<Peer> np(new Peer);
            np->id = m_nextId++;
            np->addr = from;
            np->connId = connId;
            np->connected = true;
            np->created = np->lastRecv = np->windowStart = now;
            TransportEvent e;
            e.type = TransportEvent::Connected;
            e.peer = np->id;
            m_events.push_back(std::move(e));
            m_peers[np->id] = std::move(np);
            SendControl(from, kAccept, connId);
            return;
        }
        case kAccept:
            if (p && p->outgoing && p->connId == connId && !p->connected)
            {
                p->connected = true;
                p->lastRecv = now;
                TransportEvent e;
                e.type = TransportEvent::Connected;
                e.peer = p->id;
                m_events.push_back(std::move(e));
            }
            return;
        case kReject:
            if (p && p->outgoing && p->connId == connId && !p->connected)
                Drop(p->id, r.U8() == kRejectFull ? "refused: full" : "refused: not listening", false);
            return;
        case kDisconnect:
            if (p && p->connId == connId)
                Drop(p->id, "closed by peer", false);
            return;
        case kData:
            if (!p || p->connId != connId)
                return;
            if (!p->connected)
            {
                // The host's Accept was lost but its data arrived: the connection stands.
                p->connected = true;
                TransportEvent e;
                e.type = TransportEvent::Connected;
                e.peer = p->id;
                m_events.push_back(std::move(e));
            }
            p->lastRecv = now;
            HandleData(*p, r);
            return;
        default: return;
    }
}

void DatagramTransport::HandleData(Peer& p, Reader& r)
{
    const double now = m_clock.NowMs();
    uint16_t seq = r.U16();
    bool hasAck = r.U8() != 0;
    uint16_t ack = r.U16();
    uint32_t ackBits = r.U32();
    if (r.Failed())
        return;
    ++p.packetsReceived;

    // Their acknowledgements of our packets.
    auto ackPacket = [&](uint16_t s) {
        Peer::Sent& sp = p.sent[s % kSentRing];
        if (!sp.valid || sp.seq != s || sp.acked)
            return;
        sp.acked = true;
        double sample = now - sp.time;
        if (!p.haveRtt)
        {
            p.srtt = sample;
            p.rttvar = sample / 2;
            p.haveRtt = true;
        }
        else
        {
            p.rttvar = 0.75 * p.rttvar + 0.25 * std::fabs(p.srtt - sample);
            p.srtt = 0.875 * p.srtt + 0.125 * sample;
        }
        if (!p.out.empty())
        {
            uint16_t front = p.out.front().id;
            for (uint16_t f : sp.fragments)
            {
                uint16_t idx = static_cast<uint16_t>(f - front);
                if (idx < p.out.size() && p.out[idx].id == f)
                    p.out[idx].acked = true;
            }
        }
    };
    if (hasAck)
    {
        ackPacket(ack);
        for (int i = 0; i < 32; ++i)
            if (ackBits & (1u << i))
                ackPacket(static_cast<uint16_t>(ack - 1 - i));
    }
    while (!p.out.empty() && p.out.front().acked)
        p.out.pop_front();

    // Our record of their packets; a duplicate or very late packet only carries acknowledgements.
    bool fresh = true;
    if (!p.haveRecv)
    {
        p.haveRecv = true;
        p.latestRecv = seq;
        p.recvBits = 0;
    }
    else if (SeqNewer(seq, p.latestRecv))
    {
        uint16_t shift = static_cast<uint16_t>(seq - p.latestRecv);
        p.recvBits = shift >= 32 ? 0 : (p.recvBits << shift);
        if (shift <= 32)
            p.recvBits |= 1u << (shift - 1);
        p.latestRecv = seq;
    }
    else
    {
        uint16_t diff = static_cast<uint16_t>(p.latestRecv - seq);
        if (diff == 0 || diff > 32 || (p.recvBits & (1u << (diff - 1))))
            fresh = false;
        else
            p.recvBits |= 1u << (diff - 1);
    }
    p.ackOwed = true;
    if (!fresh)
        return;

    while (!r.AtEnd() && !r.Failed())
    {
        uint8_t chunk = r.U8();
        if (chunk == kChunkReliable)
        {
            uint16_t id = r.U16();
            uint8_t flags = r.U8();
            uint32_t len = r.VarU32();
            if (r.Failed() || len > kMaxFragment || r.Remaining() < len)
                return;
            Bytes data(len);
            r.Raw(data.data(), len);
            int16_t ahead = static_cast<int16_t>(static_cast<uint16_t>(id - p.expected));
            if (ahead < 0 || ahead >= 2 * kWindow || p.ahead.count(id))
                continue;  // already delivered or out of range
            p.bytesReceived[0] += len;
            p.windowReceived[0] += len;
            p.ahead.emplace(id, std::make_pair(flags, std::move(data)));
            for (auto it = p.ahead.find(p.expected); it != p.ahead.end(); it = p.ahead.find(p.expected))
            {
                Bytes& part = it->second.second;
                bool more = it->second.first & kMoreFragments;
                if (p.joining.size() + part.size() > kMaxReliableMessage)
                    p.joining.clear();
                p.joining.insert(p.joining.end(), part.begin(), part.end());
                p.ahead.erase(it);
                ++p.expected;
                if (!more)
                {
                    TransportEvent e;
                    e.type = TransportEvent::Message;
                    e.peer = p.id;
                    e.lane = Lane::Reliable;
                    e.data.swap(p.joining);
                    if (m_tap)
                        m_tap(1, p.id, Lane::Reliable, e.data.data(), e.data.size());
                    m_events.push_back(std::move(e));
                }
            }
        }
        else if (chunk == kChunkUnreliable)
        {
            uint32_t len = r.VarU32();
            if (r.Failed() || len > kMaxUnreliable || r.Remaining() < len)
                return;
            Bytes data(len);
            r.Raw(data.data(), len);
            if (p.haveUnreliable && SeqNewer(p.lastUnreliableSeq, seq))
                continue;  // an older packet than one already delivered: newest wins
            p.haveUnreliable = true;
            p.lastUnreliableSeq = seq;
            p.bytesReceived[1] += len;
            p.windowReceived[1] += len;
            TransportEvent e;
            e.type = TransportEvent::Message;
            e.peer = p.id;
            e.lane = Lane::Unreliable;
            e.data.swap(data);
            if (m_tap)
                m_tap(1, p.id, Lane::Unreliable, e.data.data(), e.data.size());
            m_events.push_back(std::move(e));
        }
        else
            return;
    }
}

void DatagramTransport::Flush(Peer& p, double now)
{
    const double rto = p.Rto();
    for (int packets = 0; packets < m_budget; ++packets)
    {
        Bytes b;
        b.reserve(kMaxPacket);
        Writer w(b);
        WriteHeader(w, kData, p.connId);
        uint16_t seq = p.nextPacketSeq;
        w.U16(seq);
        w.U8(p.haveRecv ? 1 : 0);
        w.U16(p.latestRecv);
        w.U32(p.recvBits);
        Peer::Sent& sp = p.sent[seq % kSentRing];
        sp.fragments.clear();
        bool any = false;

        while (!p.unreliable.empty() && b.size() + 6 + p.unreliable.front().size() <= kMaxPacket)
        {
            const Bytes& m = p.unreliable.front();
            w.U8(kChunkUnreliable);
            w.VarU32(static_cast<uint32_t>(m.size()));
            w.Raw(m.data(), m.size());
            p.bytesSent[1] += m.size();
            p.windowSent[1] += m.size();
            p.unreliable.pop_front();
            any = true;
        }
        if (!p.out.empty())
        {
            const uint16_t front = p.out.front().id;
            for (Peer::Out& o : p.out)
            {
                if (static_cast<uint16_t>(o.id - front) >= kWindow)
                    break;
                if (o.acked || (o.lastSent >= 0 && now - o.lastSent < rto))
                    continue;
                if (b.size() + 9 + o.data.size() > kMaxPacket)
                    break;
                w.U8(kChunkReliable);
                w.U16(o.id);
                w.U8(o.flags);
                w.VarU32(static_cast<uint32_t>(o.data.size()));
                w.Raw(o.data.data(), o.data.size());
                if (o.lastSent >= 0)
                    ++p.resends;
                o.lastSent = now;
                p.bytesSent[0] += o.data.size();
                p.windowSent[0] += o.data.size();
                sp.fragments.push_back(o.id);
                any = true;
            }
        }
        if (!any && !(packets == 0 && (p.ackOwed || now - p.lastSend >= kKeepAliveMs)))
            break;
        sp.valid = true;
        sp.acked = false;
        sp.seq = seq;
        sp.time = now;
        p.lossPending.emplace_back(seq, now);
        ++p.nextPacketSeq;
        ++p.packetsSent;
        p.lastSend = now;
        p.ackOwed = false;
        m_socket.Send(p.addr, b.data(), b.size());
        if (!any)
            break;
    }
}

void DatagramTransport::Update()
{
    Address from;
    Bytes data;
    for (int i = 0; i < 4096 && m_socket.Receive(from, data); ++i)
        HandleDatagram(from, data);

    const double now = m_clock.NowMs();
    std::vector<PeerId> ids = Peers();
    for (PeerId id : ids)
    {
        auto it = m_peers.find(id);
        if (it == m_peers.end())
            continue;
        Peer& p = *it->second;
        if (!p.connected)
        {
            if (now - p.created > kConnectTimeoutMs)
            {
                Drop(id, "connect timed out", false);
                continue;
            }
            if (now - p.lastConnectTry >= kConnectRetryMs)
            {
                SendControl(p.addr, kConnect, p.connId);
                p.lastConnectTry = now;
            }
            continue;
        }
        if (now - p.lastRecv > kTimeoutMs)
        {
            Drop(id, "timed out", false);
            continue;
        }
        Flush(p, now);
        if (p.closing && (p.out.empty() || now > p.closeBy))
        {
            Drop(id, "closed", true);
            continue;
        }

        // Loss: a packet still unacknowledged well after its RTO is counted lost.
        const double judge = std::max(1000.0, 4 * p.Rto());
        while (!p.lossPending.empty() && now - p.lossPending.front().second > judge)
        {
            uint16_t s = p.lossPending.front().first;
            const Peer::Sent& sp = p.sent[s % kSentRing];
            bool acked = sp.valid && sp.seq == s && sp.acked;
            p.loss = 0.95 * p.loss + 0.05 * (acked ? 0.0 : 1.0);
            p.lossPending.pop_front();
        }
        if (now - p.windowStart >= 1000)
        {
            double secs = (now - p.windowStart) / 1000.0;
            for (int l = 0; l < kLaneCount; ++l)
            {
                p.rateSent[l] = p.windowSent[l] / secs;
                p.rateReceived[l] = p.windowReceived[l] / secs;
                p.windowSent[l] = p.windowReceived[l] = 0;
            }
            p.windowStart = now;
        }
    }
}

bool DatagramTransport::Poll(TransportEvent& event)
{
    if (m_events.empty())
        return false;
    event = std::move(m_events.front());
    m_events.pop_front();
    return true;
}

bool DatagramTransport::Stats(PeerId peer, PeerStats& out) const
{
    auto it = m_peers.find(peer);
    if (it == m_peers.end())
        return false;
    const Peer& p = *it->second;
    out = PeerStats();
    out.address = p.addr;
    out.connected = p.connected;
    out.rttMs = p.srtt;
    out.loss = p.loss;
    for (int l = 0; l < kLaneCount; ++l)
    {
        out.bytesSent[l] = p.bytesSent[l];
        out.bytesReceived[l] = p.bytesReceived[l];
        out.sendBytesPerSec[l] = p.rateSent[l];
        out.recvBytesPerSec[l] = p.rateReceived[l];
    }
    out.packetsSent = p.packetsSent;
    out.packetsReceived = p.packetsReceived;
    out.resends = p.resends;
    out.queuedReliable = p.out.size();
    return true;
}

std::vector<PeerId> DatagramTransport::Peers() const
{
    std::vector<PeerId> ids;
    for (auto& kv : m_peers)
        ids.push_back(kv.first);
    return ids;
}

}  // namespace coop
