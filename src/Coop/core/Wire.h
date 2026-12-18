// Co-op wire format (openspec: coop-transport, design D4): little-endian writers and readers and the quantisation
// helpers every message uses. Engine-independent: nothing here may include a game header (lint rule).
#ifndef SEPTIM_COOP_WIRE_H
#define SEPTIM_COOP_WIRE_H

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace coop
{

using Bytes = std::vector<uint8_t>;

class Writer
{
public:
    explicit Writer(Bytes& out) : m_out(out) {}
    void U8(uint8_t v) { m_out.push_back(v); }
    void U16(uint16_t v);
    void U32(uint32_t v);
    void U64(uint64_t v);
    void I16(int16_t v) { U16(static_cast<uint16_t>(v)); }
    void I32(int32_t v) { U32(static_cast<uint32_t>(v)); }
    void F32(float v);
    void VarU32(uint32_t v);   // 7 bits per byte, low first
    void Str(const std::string& s);   // VarU32 length, then the bytes
    void Raw(const void* p, size_t n);

private:
    Bytes& m_out;
};

// Reads what Writer wrote. A read past the end returns zero and sets Failed(); callers check it once at the end.
class Reader
{
public:
    Reader(const uint8_t* p, size_t n) : m_p(p), m_n(n) {}
    explicit Reader(const Bytes& b) : m_p(b.data()), m_n(b.size()) {}
    uint8_t U8();
    uint16_t U16();
    uint32_t U32();
    uint64_t U64();
    int16_t I16() { return static_cast<int16_t>(U16()); }
    int32_t I32() { return static_cast<int32_t>(U32()); }
    float F32();
    uint32_t VarU32();
    std::string Str(size_t maxLen = 4096);
    bool Raw(void* p, size_t n);
    bool Failed() const { return m_failed; }
    size_t Remaining() const { return m_n - m_pos; }
    bool AtEnd() const { return m_pos == m_n; }
    // True when every byte was read and nothing failed: a decoder's last check.
    bool Done() const { return !m_failed && AtEnd(); }

private:
    bool Need(size_t n);
    const uint8_t* m_p;
    size_t m_n;
    size_t m_pos = 0;
    bool m_failed = false;
};

// Quantisation (design D4). Each helper states its error bound, which the round-trip tests check.
namespace quant
{
// World positions in game units as fixed point with 1/16 unit steps: error at most 1/32 unit.
constexpr float kPositionStep = 1.0f / 16.0f;
constexpr float kPositionError = kPositionStep / 2.0f;
int32_t Position(float v);
float Position(int32_t q);

// Angles in radians as 16 bits over a full turn: error at most pi/65536.
constexpr float kAngleError = 3.14159265358979f / 65536.0f;
uint16_t Angle(float radians);
float Angle(uint16_t q);

// Velocities in units per second as 1/8 unit steps, clamped to +-4095: error at most 1/16 inside the range.
constexpr float kVelocityStep = 1.0f / 8.0f;
constexpr float kVelocityMax = 4095.0f;
constexpr float kVelocityError = kVelocityStep / 2.0f;
int16_t Velocity(float v);
float Velocity(int16_t q);

// A value in [lo, hi] as an unsigned integer of `bits` bits: error at most (hi - lo) / (2^bits - 1) / 2.
uint32_t ToRange(float v, float lo, float hi, int bits);
float FromRange(uint32_t q, float lo, float hi, int bits);
}  // namespace quant

}  // namespace coop

#endif
