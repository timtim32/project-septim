#include "Coop/core/NetWorker.h"

#include <chrono>

namespace coop
{

NetWorker::NetWorker() : m_netlog(m_clock) {}

NetWorker::~NetWorker() { Stop(); }

bool NetWorker::Start(const NetWorkerOptions& options, std::string* error)
{
    Stop();
    m_socket = UdpSocket::Open(options.host ? options.port : 0, error);
    if (!m_socket)
        return false;
    m_port = m_socket->Port();
    m_sim.reset(new LinkSimSocket(*m_socket, m_clock, static_cast<uint32_t>(m_port) * 7919u + 1));
    uint32_t seed = static_cast<uint32_t>(std::chrono::steady_clock::now().time_since_epoch().count()) ^ m_port;
    m_transport.reset(new DatagramTransport(*m_sim, m_clock, seed));
    if (!options.netlogPath.empty() && m_netlog.Open(options.netlogPath))
        m_transport->SetTap(m_netlog.Tap());
    if (options.host)
        m_transport->Listen(options.maxPeers);
    else
        m_transport->Connect(options.join);
    m_stop = false;
    m_thread = std::thread([this] { Run(); });
    return true;
}

void NetWorker::Stop()
{
    if (m_thread.joinable())
    {
        m_stop = true;
        m_thread.join();
    }
    m_transport.reset();   // says goodbye to every connected peer
    m_sim.reset();
    m_socket.reset();
    m_netlog.Close();
    std::lock_guard<std::mutex> lock(m_mutex);
    m_pending.clear();
    m_outbox.clear();
}

void NetWorker::Send(PeerId peer, Lane lane, Bytes data)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_pending.push_back({Command::Send, peer, lane, std::move(data), {}});
}

void NetWorker::Broadcast(Lane lane, const Bytes& data)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_pending.push_back({Command::Broadcast, kNoPeer, lane, data, {}});
}

void NetWorker::Flush()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    for (Command& c : m_pending)
        m_outbox.push_back(std::move(c));
    m_pending.clear();
}

bool NetWorker::Poll(TransportEvent& event)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_inbox.empty())
        return false;
    event = std::move(m_inbox.front());
    m_inbox.pop_front();
    return true;
}

void NetWorker::Disconnect(PeerId peer)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_outbox.push_back({Command::Disconnect, peer, Lane::Reliable, {}, {}});
}

void NetWorker::Kill(PeerId peer)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_outbox.push_back({Command::Kill, peer, Lane::Reliable, {}, {}});
}

void NetWorker::SetLink(const LinkConfig& config)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_outbox.push_back({Command::Link, kNoPeer, Lane::Reliable, {}, config});
}

std::vector<NetWorker::PeerSnapshot> NetWorker::Snapshot() const
{
    std::lock_guard<std::mutex> lock(m_statsMutex);
    return m_stats;
}

void NetWorker::Run()
{
    std::vector<Command> work;
    std::vector<TransportEvent> arrived;
    auto lastStats = std::chrono::steady_clock::now() - std::chrono::seconds(1);
    while (!m_stop)
    {
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            work.swap(m_outbox);
        }
        for (Command& c : work)
        {
            switch (c.kind)
            {
                case Command::Send: m_transport->Send(c.peer, c.lane, c.data); break;
                case Command::Broadcast:
                    for (PeerId p : m_transport->Peers())
                    {
                        PeerStats st;
                        if (m_transport->Stats(p, st) && st.connected)
                            m_transport->Send(p, c.lane, c.data);
                    }
                    break;
                case Command::Disconnect: m_transport->Disconnect(c.peer); break;
                case Command::Kill: m_transport->Kill(c.peer); break;
                case Command::Link: m_sim->SetDefault(c.link); break;
            }
        }
        work.clear();
        m_sim->Pump();
        m_transport->Update();
        TransportEvent e;
        while (m_transport->Poll(e))
            arrived.push_back(std::move(e));
        if (!arrived.empty())
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            for (TransportEvent& a : arrived)
                m_inbox.push_back(std::move(a));
            arrived.clear();
        }
        auto now = std::chrono::steady_clock::now();
        if (now - lastStats >= std::chrono::milliseconds(100))
        {
            lastStats = now;
            std::vector<PeerSnapshot> snap;
            for (PeerId p : m_transport->Peers())
            {
                PeerSnapshot s{p, {}};
                if (m_transport->Stats(p, s.stats))
                    snap.push_back(s);
            }
            std::lock_guard<std::mutex> lock(m_statsMutex);
            m_stats.swap(snap);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

}  // namespace coop
