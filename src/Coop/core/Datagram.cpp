#include "Coop/core/Datagram.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>

namespace coop
{

Address Address::MakeLoopback(uint16_t id)
{
    Address a;
    a.kind = Loopback;
    a.port = id;
    return a;
}

Address Address::MakeIPv4(uint8_t a0, uint8_t a1, uint8_t a2, uint8_t a3, uint16_t port)
{
    Address a;
    a.kind = IPv4;
    a.ip[0] = a0;
    a.ip[1] = a1;
    a.ip[2] = a2;
    a.ip[3] = a3;
    a.port = port;
    return a;
}

namespace
{
bool ParsePort(const std::string& s, uint16_t& port)
{
    if (s.empty() || s.size() > 5)
        return false;
    unsigned v = 0;
    for (char c : s)
    {
        if (c < '0' || c > '9')
            return false;
        v = v * 10 + unsigned(c - '0');
    }
    if (v > 65535)
        return false;
    port = static_cast<uint16_t>(v);
    return true;
}

bool ParseIPv4(const std::string& s, uint8_t out[4])
{
    int part = 0;
    unsigned v = 0;
    bool digit = false;
    for (size_t i = 0; i <= s.size(); ++i)
    {
        char c = i < s.size() ? s[i] : '.';
        if (c == '.')
        {
            if (!digit || v > 255 || part > 3)
                return false;
            out[part++] = static_cast<uint8_t>(v);
            v = 0;
            digit = false;
        }
        else if (c >= '0' && c <= '9')
        {
            v = v * 10 + unsigned(c - '0');
            digit = true;
            if (v > 255)
                return false;
        }
        else
            return false;
    }
    return part == 4;
}

int HexDigit(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

bool ParseIPv6(const std::string& s, uint8_t out[16])
{
    // Groups of up to 4 hex digits, at most one "::". No embedded IPv4 or zone ids.
    std::vector<uint16_t> head, tail;
    std::vector<uint16_t>* cur = &head;
    size_t i = 0;
    bool gap = false;
    if (s.compare(0, 2, "::") == 0)
    {
        gap = true;
        cur = &tail;
        i = 2;
    }
    while (i < s.size())
    {
        unsigned v = 0;
        int n = 0;
        while (i < s.size() && HexDigit(s[i]) >= 0)
        {
            v = v * 16 + unsigned(HexDigit(s[i++]));
            if (++n > 4)
                return false;
        }
        if (n == 0)
            return false;
        cur->push_back(static_cast<uint16_t>(v));
        if (i == s.size())
            break;
        if (s[i] != ':')
            return false;
        ++i;
        if (i < s.size() && s[i] == ':')
        {
            if (gap)
                return false;
            gap = true;
            cur = &tail;
            ++i;
        }
        else if (i == s.size())
            return false;
    }
    size_t groups = head.size() + tail.size();
    if (groups > 8 || (!gap && groups != 8))
        return false;
    std::vector<uint16_t> all(head);
    all.resize(8 - tail.size(), 0);
    all.insert(all.end(), tail.begin(), tail.end());
    for (int g = 0; g < 8; ++g)
    {
        out[2 * g] = static_cast<uint8_t>(all[g] >> 8);
        out[2 * g + 1] = static_cast<uint8_t>(all[g]);
    }
    return true;
}
}  // namespace

bool Address::Parse(const std::string& text, Address& out)
{
    Address a;
    if (text.compare(0, 5, "loop:") == 0)
    {
        a.kind = Loopback;
        if (!ParsePort(text.substr(5), a.port))
            return false;
        out = a;
        return true;
    }
    if (!text.empty() && text[0] == '[')
    {
        size_t close = text.find("]:");
        if (close == std::string::npos || !ParseIPv6(text.substr(1, close - 1), a.ip) ||
            !ParsePort(text.substr(close + 2), a.port))
            return false;
        a.kind = IPv6;
        out = a;
        return true;
    }
    size_t colon = text.rfind(':');
    if (colon == std::string::npos || !ParseIPv4(text.substr(0, colon), a.ip) ||
        !ParsePort(text.substr(colon + 1), a.port))
        return false;
    a.kind = IPv4;
    out = a;
    return true;
}

std::string Address::ToString() const
{
    char buf[64];
    switch (kind)
    {
        case Loopback: std::snprintf(buf, sizeof(buf), "loop:%u", unsigned(port)); return buf;
        case IPv4:
            std::snprintf(buf, sizeof(buf), "%u.%u.%u.%u:%u", ip[0], ip[1], ip[2], ip[3], unsigned(port));
            return buf;
        case IPv6:
        {
            std::string s = "[";
            for (int g = 0; g < 8; ++g)
            {
                std::snprintf(buf, sizeof(buf), g ? ":%x" : "%x", unsigned(ip[2 * g] << 8 | ip[2 * g + 1]));
                s += buf;
            }
            std::snprintf(buf, sizeof(buf), "]:%u", unsigned(port));
            return s + buf;
        }
        default: return "none";
    }
}

bool Address::operator==(const Address& o) const
{
    return kind == o.kind && port == o.port && std::memcmp(ip, o.ip, sizeof(ip)) == 0;
}

bool Address::operator<(const Address& o) const
{
    if (kind != o.kind)
        return kind < o.kind;
    if (port != o.port)
        return port < o.port;
    return std::memcmp(ip, o.ip, sizeof(ip)) < 0;
}

double SteadyClock::NowMs() const
{
    using namespace std::chrono;
    return duration<double, std::milli>(steady_clock::now().time_since_epoch()).count();
}

class LoopbackSocket : public IDatagramSocket
{
public:
    LoopbackSocket(LoopbackHub& hub, uint16_t id) : m_hub(hub), m_id(id) {}
    ~LoopbackSocket() override
    {
        std::lock_guard<std::mutex> lock(m_hub.m_mutex);
        m_hub.m_queues.erase(m_id);
    }
    bool Send(const Address& to, const uint8_t* data, size_t size) override
    {
        if (to.kind != Address::Loopback)
            return false;
        std::lock_guard<std::mutex> lock(m_hub.m_mutex);
        auto it = m_hub.m_queues.find(to.port);
        if (it == m_hub.m_queues.end())
            return true;   // like UDP: nobody listening, the datagram is lost
        it->second.push_back({Address::MakeLoopback(m_id), Bytes(data, data + size)});
        return true;
    }
    bool Receive(Address& from, Bytes& data) override
    {
        std::lock_guard<std::mutex> lock(m_hub.m_mutex);
        auto& q = m_hub.m_queues[m_id];
        if (q.empty())
            return false;
        from = q.front().from;
        data.swap(q.front().data);
        q.pop_front();
        return true;
    }
    Address LocalAddress() const override { return Address::MakeLoopback(m_id); }

private:
    LoopbackHub& m_hub;
    uint16_t m_id;
};

std::unique_ptr<IDatagramSocket> LoopbackHub::Open(uint16_t id)
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_queues.count(id))
            return nullptr;
        m_queues[id];
    }
    return std::unique_ptr<IDatagramSocket>(new LoopbackSocket(*this, id));
}

LinkSimSocket::LinkSimSocket(IDatagramSocket& inner, const IClock& clock, uint32_t seed)
    : m_inner(inner), m_clock(clock), m_rng(seed)
{}

void LinkSimSocket::SetDefault(const LinkConfig& config) { m_default = config; }

void LinkSimSocket::SetFor(const Address& to, const LinkConfig& config) { m_perPeer[to] = config; }

LinkConfig LinkSimSocket::ConfigFor(const Address& to) const
{
    auto it = m_perPeer.find(to);
    return it != m_perPeer.end() ? it->second : m_default;
}

void LinkSimSocket::Hold(const Address& to, const uint8_t* data, size_t size, const LinkConfig& c)
{
    std::uniform_real_distribution<double> unit(0.0, 1.0);
    double delay = c.latencyMs + c.jitterMs * unit(m_rng);
    if (c.reorder > 0 && unit(m_rng) < c.reorder)
        delay += std::max(20.0, c.latencyMs) * unit(m_rng);
    m_held.push_back({m_clock.NowMs() + delay, m_order++, to, Bytes(data, data + size)});
    std::push_heap(m_held.begin(), m_held.end(), Later);
}

bool LinkSimSocket::Send(const Address& to, const uint8_t* data, size_t size)
{
    LinkConfig c = ConfigFor(to);
    if (!c.Active())
    {
        Pump();
        return m_inner.Send(to, data, size);
    }
    std::uniform_real_distribution<double> unit(0.0, 1.0);
    if (c.loss > 0 && unit(m_rng) < c.loss)
        return true;   // lost on the way
    Hold(to, data, size, c);
    if (c.duplicate > 0 && unit(m_rng) < c.duplicate)
        Hold(to, data, size, c);
    Pump();
    return true;
}

void LinkSimSocket::Pump()
{
    const double now = m_clock.NowMs();
    while (!m_held.empty() && m_held.front().due <= now)
    {
        std::pop_heap(m_held.begin(), m_held.end(), Later);
        HeldDatagram h = std::move(m_held.back());
        m_held.pop_back();
        m_inner.Send(h.to, h.data.data(), h.data.size());
    }
}

bool LinkSimSocket::Receive(Address& from, Bytes& data)
{
    Pump();
    return m_inner.Receive(from, data);
}

}  // namespace coop
