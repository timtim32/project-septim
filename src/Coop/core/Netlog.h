// The netlog (openspec: coop-transport "Netlog"): every co-op message an instance sends or receives, with time,
// frame, direction, lane, peer, type and size, as fixed 28-byte records after an 8-byte header ("SPNL", version).
// toolchain/tools/netlog.py summarises a netlog. Thread-safe: the network thread records, the main thread sets the
// frame number.
#ifndef SEPTIM_COOP_NETLOG_H
#define SEPTIM_COOP_NETLOG_H

#include "Coop/core/Transport.h"

#include <atomic>
#include <cstdio>
#include <mutex>
#include <string>

namespace coop
{

struct NetlogRecord
{
    double timeMs = 0;   // the instance's clock
    uint32_t frame = 0;
    uint8_t direction = 0;   // 0 sent, 1 received
    uint8_t lane = 0;
    uint16_t type = 0;   // MsgType
    uint32_t peer = 0;
    uint32_t size = 0;   // payload bytes
};

class Netlog
{
public:
    explicit Netlog(const IClock& clock) : m_clock(clock) {}
    ~Netlog() { Close(); }
    bool Open(const std::string& path);
    void Close();
    bool IsOpen() const { return m_file != nullptr; }
    void SetFrame(uint32_t frame) { m_frame.store(frame, std::memory_order_relaxed); }
    void Record(int direction, PeerId peer, Lane lane, const uint8_t* data, size_t size);
    // A tap for ITransport::SetTap that records into this netlog.
    MessageTap Tap();
    // Reads a netlog back (tests and tools).
    static bool Read(const std::string& path, std::vector<NetlogRecord>& out);

private:
    const IClock& m_clock;
    std::mutex m_mutex;
    FILE* m_file = nullptr;
    std::atomic<uint32_t> m_frame{0};
};

}  // namespace coop

#endif
