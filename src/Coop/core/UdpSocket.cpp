#include "Coop/core/UdpSocket.h"

#include <cstring>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <mstcpip.h>
#else
#include <arpa/inet.h>
#include <cerrno>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace coop
{

namespace
{
#ifdef _WIN32
using SockLen = int;
bool InitSockets()
{
    static bool ok = [] {
        WSADATA wsa;
        return WSAStartup(MAKEWORD(2, 2), &wsa) == 0;
    }();
    return ok;
}
void CloseFd(intptr_t fd) { closesocket(static_cast<SOCKET>(fd)); }
bool SetNonBlocking(intptr_t fd)
{
    u_long on = 1;
    return ioctlsocket(static_cast<SOCKET>(fd), FIONBIO, &on) == 0;
}
std::string LastError() { return "error " + std::to_string(WSAGetLastError()); }
#else
using SockLen = socklen_t;
bool InitSockets() { return true; }
void CloseFd(intptr_t fd) { close(static_cast<int>(fd)); }
bool SetNonBlocking(intptr_t fd)
{
    int flags = fcntl(static_cast<int>(fd), F_GETFL, 0);
    return flags >= 0 && fcntl(static_cast<int>(fd), F_SETFL, flags | O_NONBLOCK) == 0;
}
std::string LastError() { return std::strerror(errno); }
#endif

const uint8_t kV4Mapped[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0xFF};

Address FromSockaddr(const sockaddr_storage& ss)
{
    Address a;
    if (ss.ss_family == AF_INET)
    {
        const sockaddr_in& in = reinterpret_cast<const sockaddr_in&>(ss);
        a.kind = Address::IPv4;
        std::memcpy(a.ip, &in.sin_addr, 4);
        a.port = ntohs(in.sin_port);
    }
    else if (ss.ss_family == AF_INET6)
    {
        const sockaddr_in6& in6 = reinterpret_cast<const sockaddr_in6&>(ss);
        const uint8_t* b = reinterpret_cast<const uint8_t*>(&in6.sin6_addr);
        if (std::memcmp(b, kV4Mapped, 12) == 0)
        {
            a.kind = Address::IPv4;
            std::memcpy(a.ip, b + 12, 4);
        }
        else
        {
            a.kind = Address::IPv6;
            std::memcpy(a.ip, b, 16);
        }
        a.port = ntohs(in6.sin6_port);
    }
    return a;
}

bool ToSockaddr(const Address& a, bool ipv6Socket, sockaddr_storage& ss, SockLen& len)
{
    std::memset(&ss, 0, sizeof(ss));
    if (a.kind == Address::IPv4 && !ipv6Socket)
    {
        sockaddr_in& in = reinterpret_cast<sockaddr_in&>(ss);
        in.sin_family = AF_INET;
        std::memcpy(&in.sin_addr, a.ip, 4);
        in.sin_port = htons(a.port);
        len = sizeof(sockaddr_in);
        return true;
    }
    if ((a.kind == Address::IPv4 || a.kind == Address::IPv6) && ipv6Socket)
    {
        sockaddr_in6& in6 = reinterpret_cast<sockaddr_in6&>(ss);
        in6.sin6_family = AF_INET6;
        uint8_t* b = reinterpret_cast<uint8_t*>(&in6.sin6_addr);
        if (a.kind == Address::IPv4)
        {
            std::memcpy(b, kV4Mapped, 12);
            std::memcpy(b + 12, a.ip, 4);
        }
        else
            std::memcpy(b, a.ip, 16);
        in6.sin6_port = htons(a.port);
        len = sizeof(sockaddr_in6);
        return true;
    }
    return false;
}
}  // namespace

std::unique_ptr<UdpSocket> UdpSocket::Open(uint16_t port, std::string* error)
{
    auto fail = [&](const std::string& what) -> std::unique_ptr<UdpSocket> {
        if (error)
            *error = what;
        return nullptr;
    };
    if (!InitSockets())
        return fail("socket library failed to start");
    std::unique_ptr<UdpSocket> s(new UdpSocket);

    intptr_t fd = static_cast<intptr_t>(socket(AF_INET6, SOCK_DGRAM, IPPROTO_UDP));
    bool ipv6 = fd >= 0;
#ifdef _WIN32
    ipv6 = static_cast<SOCKET>(fd) != INVALID_SOCKET;
#endif
    if (ipv6)
    {
        int off = 0;
        setsockopt(static_cast<decltype(socket(0, 0, 0))>(fd), IPPROTO_IPV6, IPV6_V6ONLY,
                   reinterpret_cast<const char*>(&off), sizeof(off));
        sockaddr_in6 in6;
        std::memset(&in6, 0, sizeof(in6));
        in6.sin6_family = AF_INET6;
        in6.sin6_addr = in6addr_any;
        in6.sin6_port = htons(port);
        if (bind(static_cast<decltype(socket(0, 0, 0))>(fd), reinterpret_cast<sockaddr*>(&in6), sizeof(in6)) != 0)
        {
            std::string e = LastError();
            CloseFd(fd);
            return fail("bind [::]:" + std::to_string(port) + ": " + e);
        }
    }
    else
    {
        fd = static_cast<intptr_t>(socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP));
#ifdef _WIN32
        if (static_cast<SOCKET>(fd) == INVALID_SOCKET)
#else
        if (fd < 0)
#endif
            return fail("socket: " + LastError());
        sockaddr_in in;
        std::memset(&in, 0, sizeof(in));
        in.sin_family = AF_INET;
        in.sin_addr.s_addr = htonl(INADDR_ANY);
        in.sin_port = htons(port);
        if (bind(static_cast<decltype(socket(0, 0, 0))>(fd), reinterpret_cast<sockaddr*>(&in), sizeof(in)) != 0)
        {
            std::string e = LastError();
            CloseFd(fd);
            return fail("bind 0.0.0.0:" + std::to_string(port) + ": " + e);
        }
    }
    if (!SetNonBlocking(fd))
    {
        CloseFd(fd);
        return fail("non-blocking: " + LastError());
    }
#ifdef _WIN32
    // A UDP send to a closed port makes the next recvfrom fail with WSAECONNRESET; turn that off.
    BOOL no = FALSE;
    DWORD ret = 0;
    WSAIoctl(static_cast<SOCKET>(fd), SIO_UDP_CONNRESET, &no, sizeof(no), nullptr, 0, &ret, nullptr, nullptr);
#endif
    sockaddr_storage ss;
    SockLen len = sizeof(ss);
    getsockname(static_cast<decltype(socket(0, 0, 0))>(fd), reinterpret_cast<sockaddr*>(&ss), &len);
    s->m_fd = fd;
    s->m_ipv6 = ipv6;
    s->m_local = FromSockaddr(ss);
    return s;
}

UdpSocket::~UdpSocket()
{
    if (m_fd >= 0)
        CloseFd(m_fd);
}

bool UdpSocket::Send(const Address& to, const uint8_t* data, size_t size)
{
    sockaddr_storage ss;
    SockLen len = 0;
    if (!ToSockaddr(to, m_ipv6, ss, len))
        return false;
    auto n = sendto(static_cast<decltype(socket(0, 0, 0))>(m_fd), reinterpret_cast<const char*>(data),
                    static_cast<int>(size), 0, reinterpret_cast<sockaddr*>(&ss), len);
    return n == static_cast<decltype(n)>(size);
}

bool UdpSocket::Receive(Address& from, Bytes& data)
{
    uint8_t buf[2048];
    for (;;)
    {
        sockaddr_storage ss;
        SockLen len = sizeof(ss);
        auto n = recvfrom(static_cast<decltype(socket(0, 0, 0))>(m_fd), reinterpret_cast<char*>(buf), sizeof(buf), 0,
                          reinterpret_cast<sockaddr*>(&ss), &len);
        if (n < 0)
        {
#ifdef _WIN32
            if (WSAGetLastError() == WSAECONNRESET || WSAGetLastError() == WSAEMSGSIZE)
                continue;
#endif
            return false;   // would block, or an error: nothing to read
        }
        from = FromSockaddr(ss);
        data.assign(buf, buf + n);
        return true;
    }
}

}  // namespace coop
