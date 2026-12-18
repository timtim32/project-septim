#include "Coop/core/Wire.h"

#include <cmath>
#include <cstring>

namespace coop
{

void Writer::U16(uint16_t v)
{
    m_out.push_back(static_cast<uint8_t>(v));
    m_out.push_back(static_cast<uint8_t>(v >> 8));
}

void Writer::U32(uint32_t v)
{
    for (int i = 0; i < 4; ++i)
        m_out.push_back(static_cast<uint8_t>(v >> (8 * i)));
}

void Writer::U64(uint64_t v)
{
    for (int i = 0; i < 8; ++i)
        m_out.push_back(static_cast<uint8_t>(v >> (8 * i)));
}

void Writer::F32(float v)
{
    uint32_t u;
    std::memcpy(&u, &v, 4);
    U32(u);
}

void Writer::VarU32(uint32_t v)
{
    while (v >= 0x80)
    {
        m_out.push_back(static_cast<uint8_t>(v | 0x80));
        v >>= 7;
    }
    m_out.push_back(static_cast<uint8_t>(v));
}

void Writer::Str(const std::string& s)
{
    VarU32(static_cast<uint32_t>(s.size()));
    Raw(s.data(), s.size());
}

void Writer::Raw(const void* p, size_t n)
{
    const uint8_t* b = static_cast<const uint8_t*>(p);
    m_out.insert(m_out.end(), b, b + n);
}

bool Reader::Need(size_t n)
{
    if (m_failed || m_n - m_pos < n)
    {
        m_failed = true;
        return false;
    }
    return true;
}

uint8_t Reader::U8()
{
    if (!Need(1))
        return 0;
    return m_p[m_pos++];
}

uint16_t Reader::U16()
{
    if (!Need(2))
        return 0;
    uint16_t v = static_cast<uint16_t>(m_p[m_pos] | (m_p[m_pos + 1] << 8));
    m_pos += 2;
    return v;
}

uint32_t Reader::U32()
{
    if (!Need(4))
        return 0;
    uint32_t v = 0;
    for (int i = 0; i < 4; ++i)
        v |= static_cast<uint32_t>(m_p[m_pos + i]) << (8 * i);
    m_pos += 4;
    return v;
}

uint64_t Reader::U64()
{
    if (!Need(8))
        return 0;
    uint64_t v = 0;
    for (int i = 0; i < 8; ++i)
        v |= static_cast<uint64_t>(m_p[m_pos + i]) << (8 * i);
    m_pos += 8;
    return v;
}

float Reader::F32()
{
    uint32_t u = U32();
    float v;
    std::memcpy(&v, &u, 4);
    return v;
}

uint32_t Reader::VarU32()
{
    uint32_t v = 0;
    for (int shift = 0; shift < 35; shift += 7)
    {
        uint8_t b = U8();
        if (m_failed)
            return 0;
        v |= static_cast<uint32_t>(b & 0x7F) << shift;
        if (!(b & 0x80))
            return v;
    }
    m_failed = true;   // more than five bytes: not a VarU32
    return 0;
}

std::string Reader::Str(size_t maxLen)
{
    uint32_t n = VarU32();
    if (m_failed || n > maxLen || !Need(n))
    {
        m_failed = true;
        return std::string();
    }
    std::string s(reinterpret_cast<const char*>(m_p + m_pos), n);
    m_pos += n;
    return s;
}

bool Reader::Raw(void* p, size_t n)
{
    if (!Need(n))
        return false;
    std::memcpy(p, m_p + m_pos, n);
    m_pos += n;
    return true;
}

namespace quant
{
namespace
{
constexpr float kTwoPi = 6.28318530717959f;

int32_t ClampToI32(double v)
{
    if (v >= 2147483647.0)
        return 2147483647;
    if (v <= -2147483648.0)
        return -2147483647 - 1;
    return static_cast<int32_t>(v);
}
}  // namespace

int32_t Position(float v) { return ClampToI32(std::floor(static_cast<double>(v) / kPositionStep + 0.5)); }

float Position(int32_t q) { return static_cast<float>(q * static_cast<double>(kPositionStep)); }

uint16_t Angle(float radians)
{
    double turns = static_cast<double>(radians) / kTwoPi;
    turns -= std::floor(turns);   // [0, 1)
    uint32_t q = static_cast<uint32_t>(std::floor(turns * 65536.0 + 0.5));
    return static_cast<uint16_t>(q & 0xFFFF);
}

float Angle(uint16_t q) { return static_cast<float>(q * (kTwoPi / 65536.0)); }

int16_t Velocity(float v)
{
    if (v > kVelocityMax)
        v = kVelocityMax;
    if (v < -kVelocityMax)
        v = -kVelocityMax;
    return static_cast<int16_t>(std::floor(v / kVelocityStep + 0.5f));
}

float Velocity(int16_t q) { return q * kVelocityStep; }

uint32_t ToRange(float v, float lo, float hi, int bits)
{
    const double maxQ = static_cast<double>((uint64_t(1) << bits) - 1);
    if (!(v > lo))
        return 0;
    if (v >= hi)
        return static_cast<uint32_t>(maxQ);
    return static_cast<uint32_t>(std::floor((v - lo) / static_cast<double>(hi - lo) * maxQ + 0.5));
}

float FromRange(uint32_t q, float lo, float hi, int bits)
{
    const double maxQ = static_cast<double>((uint64_t(1) << bits) - 1);
    return static_cast<float>(lo + (hi - lo) * (q / maxQ));
}
}  // namespace quant

}  // namespace coop
