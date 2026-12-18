// The network thread (design D3): owns the UDP socket, the link simulation and the transport, and runs them every
// millisecond. The game's main thread never touches a socket: it queues what it sends and takes what arrived, through
// two mutex-guarded queues. Statistics are copied out once per thread pass for `coop net` and the overlay.
#ifndef SEPTIM_COOP_NETWORKER_H
#define SEPTIM_COOP_NETWORKER_H

#include "Coop/core/Netlog.h"
#include "Coop/core/Transport.h"
#include "Coop/core/UdpSocket.h"

#include <atomic>
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace coop
{

struct NetWorkerOptions
{
    bool host = false;
    uint16_t port = 0;   // host: the port to listen on; client: 0 (any)
    Address join;        // client: the host's address
    size_t maxPeers = 5;
    std::string netlogPath;   // empty: no netlog
};

class NetWorker
{
public:
    NetWorker();
    ~NetWorker();
    bool Start(const NetWorkerOptions& options, std::string* error);
    void Stop();
    bool Running() const { return m_thread.joinable(); }
    uint16_t Port() const { return m_port; }

    // Main thread. Send and Broadcast queue a message; nothing leaves until Flush, so a frame's messages go together.
    void Send(PeerId peer, Lane lane, Bytes data);
    void Broadcast(Lane lane, const Bytes& data);  // to every connected peer
    void Flush();
    bool Poll(TransportEvent& event);
    void Disconnect(PeerId peer);
    // Debug: the simulated link for every peer (`coop lag`, `coop drop`), and a peer cut without a goodbye
    // (`coop kill`).
    void SetLink(const LinkConfig& config);
    void Kill(PeerId peer);
    struct PeerSnapshot
    {
        PeerId id;
        PeerStats stats;
    };
    std::vector<PeerSnapshot> Snapshot() const;
    void SetFrame(uint32_t frame) { m_netlog.SetFrame(frame); }

private:
    void Run();
    struct Command
    {
        enum Kind
        {
            Send,
            Broadcast,
            Disconnect,
            Kill,
            Link
        } kind;
        PeerId peer;
        Lane lane;
        Bytes data;
        LinkConfig link;
    };
    SteadyClock m_clock;
    Netlog m_netlog;
    std::unique_ptr<UdpSocket> m_socket;
    std::unique_ptr<LinkSimSocket> m_sim;
    std::unique_ptr<DatagramTransport> m_transport;
    std::thread m_thread;
    std::atomic<bool> m_stop{false};
    uint16_t m_port = 0;

    std::mutex m_mutex;
    std::vector<Command> m_pending;  // main thread, until Flush
    std::vector<Command> m_outbox;  // flushed, for the thread
    std::deque<TransportEvent> m_inbox;
    mutable std::mutex m_statsMutex;
    std::vector<PeerSnapshot> m_stats;
};

}  // namespace coop

#endif
