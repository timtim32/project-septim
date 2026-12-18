// SHA-256 and CRC-32 for the session handshake's load-order hash (design D5).
#ifndef SEPTIM_COOP_HASH_H
#define SEPTIM_COOP_HASH_H

#include <cstddef>
#include <cstdint>
#include <string>

namespace coop
{

class Sha256
{
public:
    Sha256();
    void Update(const void* data, size_t size);
    void Final(uint8_t out[32]);
    static std::string Hex(const uint8_t digest[32]);

private:
    void Block(const uint8_t* p);
    uint32_t m_h[8];
    uint8_t m_buf[64];
    size_t m_bufLen = 0;
    uint64_t m_total = 0;
};

// CRC-32 (IEEE 802.3, as zip): Crc32Update(0, ...) starts, pass the previous result to continue.
uint32_t Crc32Update(uint32_t crc, const void* data, size_t size);

}  // namespace coop

#endif
