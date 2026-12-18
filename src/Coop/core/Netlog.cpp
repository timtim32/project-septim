#include "Coop/core/Netlog.h"

#include "Coop/core/Messages.h"

#include <cstring>

namespace coop
{

namespace
{
const char kMagic[4] = {'S', 'P', 'N', 'L'};
constexpr uint32_t kVersion = 1;
constexpr size_t kRecord = 28;

void Put(Bytes& b, const NetlogRecord& r)
{
    Writer w(b);
    uint64_t t;
    static_assert(sizeof(t) == sizeof(r.timeMs), "double is 64 bits");
    std::memcpy(&t, &r.timeMs, 8);
    w.U64(t);
    w.U32(r.frame);
    w.U8(r.direction);
    w.U8(r.lane);
    w.U16(r.type);
    w.U32(r.peer);
    w.U32(r.size);
    w.U32(0);   // reserved
}
}  // namespace

bool Netlog::Open(const std::string& path)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_file)
        std::fclose(m_file);
    m_file = std::fopen(path.c_str(), "wb");
    if (!m_file)
        return false;
    Bytes h;
    Writer w(h);
    w.Raw(kMagic, 4);
    w.U32(kVersion);
    std::fwrite(h.data(), 1, h.size(), m_file);
    return true;
}

void Netlog::Close()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_file)
        std::fclose(m_file);
    m_file = nullptr;
}

void Netlog::Record(int direction, PeerId peer, Lane lane, const uint8_t* data, size_t size)
{
    NetlogRecord r;
    r.timeMs = m_clock.NowMs();
    r.frame = m_frame.load(std::memory_order_relaxed);
    r.direction = static_cast<uint8_t>(direction);
    r.lane = static_cast<uint8_t>(lane);
    r.type = static_cast<uint16_t>(PeekType(data, size));
    r.peer = peer;
    r.size = static_cast<uint32_t>(size);
    Bytes b;
    b.reserve(kRecord);
    Put(b, r);
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_file)
        std::fwrite(b.data(), 1, b.size(), m_file);
}

MessageTap Netlog::Tap()
{
    return [this](int direction, PeerId peer, Lane lane, const uint8_t* data, size_t size) {
        Record(direction, peer, lane, data, size);
    };
}

bool Netlog::Read(const std::string& path, std::vector<NetlogRecord>& out)
{
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f)
        return false;
    Bytes all;
    uint8_t buf[65536];
    size_t n;
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0)
        all.insert(all.end(), buf, buf + n);
    std::fclose(f);
    Reader r(all);
    char magic[4];
    if (!r.Raw(magic, 4) || std::memcmp(magic, kMagic, 4) != 0 || r.U32() != kVersion)
        return false;
    out.clear();
    while (r.Remaining() >= kRecord)
    {
        NetlogRecord rec;
        uint64_t t = r.U64();
        std::memcpy(&rec.timeMs, &t, 8);
        rec.frame = r.U32();
        rec.direction = r.U8();
        rec.lane = r.U8();
        rec.type = r.U16();
        rec.peer = r.U32();
        rec.size = r.U32();
        r.U32();
        out.push_back(rec);
    }
    return !r.Failed();
}

}  // namespace coop
