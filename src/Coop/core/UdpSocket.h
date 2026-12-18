// A non-blocking UDP socket for the co-op transport (design D2), on Windows and POSIX. Dual-stack: one IPv6 socket
// that also takes IPv4 (as v4-mapped addresses, reported as IPv4), falling back to an IPv4-only socket where the
// system has no IPv6.
#ifndef SEPTIM_COOP_UDPSOCKET_H
#define SEPTIM_COOP_UDPSOCKET_H

#include "Coop/core/Datagram.h"

#include <memory>
#include <string>

namespace coop
{

class UdpSocket : public IDatagramSocket
{
public:
    // Binds to `port` on every interface (0: the system picks one). Null with the reason on failure.
    static std::unique_ptr<UdpSocket> Open(uint16_t port, std::string* error = nullptr);
    ~UdpSocket() override;
    bool Send(const Address& to, const uint8_t* data, size_t size) override;
    bool Receive(Address& from, Bytes& data) override;
    Address LocalAddress() const override { return m_local; }
    uint16_t Port() const { return m_local.port; }

private:
    UdpSocket() = default;
    intptr_t m_fd = -1;
    bool m_ipv6 = false;
    Address m_local;
};

}  // namespace coop

#endif
