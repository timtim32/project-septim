// Wire format and quantisation (openspec: unit-tests "Round-trip coverage").
#include "Check.h"
#include "Coop/core/Wire.h"

#include <cmath>
#include <random>

using namespace coop;

TEST_CASE("wire: scalars and strings round trip")
{
    std::mt19937 rng(1234);
    for (int i = 0; i < 10000; ++i)
    {
        uint8_t a = static_cast<uint8_t>(rng());
        uint16_t b = static_cast<uint16_t>(rng());
        uint32_t c = rng();
        uint64_t d = (uint64_t(rng()) << 32) | rng();
        int32_t e = static_cast<int32_t>(rng());
        float f = std::uniform_real_distribution<float>(-1e6f, 1e6f)(rng);
        uint32_t g = rng() >> (rng() % 32);
        std::string s(rng() % 40, 'x');
        for (char& ch : s)
            ch = static_cast<char>('a' + rng() % 26);
        Bytes buf;
        Writer w(buf);
        w.U8(a);
        w.U16(b);
        w.U32(c);
        w.U64(d);
        w.I32(e);
        w.F32(f);
        w.VarU32(g);
        w.Str(s);
        Reader r(buf);
        bool ok = r.U8() == a && r.U16() == b && r.U32() == c && r.U64() == d && r.I32() == e && r.F32() == f &&
                  r.VarU32() == g && r.Str() == s && r.Done();
        if (!CHECK(ok))
            return;
    }
}

TEST_CASE("wire: little endian layout")
{
    Bytes buf;
    Writer w(buf);
    w.U32(0x11223344u);
    w.U16(0xAABB);
    CHECK_EQ(buf.size(), size_t(6));
    CHECK(buf[0] == 0x44 && buf[1] == 0x33 && buf[2] == 0x22 && buf[3] == 0x11 && buf[4] == 0xBB && buf[5] == 0xAA);
}

TEST_CASE("wire: reading past the end fails without crashing")
{
    Bytes buf{1, 2, 3};
    Reader r(buf);
    r.U16();
    CHECK(!r.Failed());
    r.U32();
    CHECK(r.Failed());
    Bytes bad{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    Reader r2(bad);
    r2.VarU32();
    CHECK(r2.Failed());
    Bytes longStr;
    Writer(longStr).VarU32(100000);
    Reader r3(longStr);
    r3.Str();
    CHECK(r3.Failed());
}

TEST_CASE("quant: positions inside the world bounds")
{
    // Tamriel spans cells -64..64 of 4096 units; the bound tested is 2^20 units either way.
    std::mt19937 rng(42);
    std::uniform_real_distribution<float> pos(-1048576.0f, 1048576.0f);
    float worst = 0;
    for (int i = 0; i < 10000; ++i)
    {
        float v = pos(rng);
        float back = quant::Position(quant::Position(v));
        worst = std::fmax(worst, std::fabs(back - v));
    }
    CHECK_LE(worst, quant::kPositionError + 1e-4f);
}

TEST_CASE("quant: angles, velocities and ranges")
{
    std::mt19937 rng(7);
    std::uniform_real_distribution<float> ang(-20.0f, 20.0f), vel(-4095.0f, 4095.0f), unit(0.0f, 1.0f);
    float worstA = 0, worstV = 0, worstR = 0;
    for (int i = 0; i < 10000; ++i)
    {
        float a = ang(rng);
        float back = quant::Angle(quant::Angle(a));
        float diff = std::fabs(std::remainder(back - a, 6.28318530717959f));
        worstA = std::fmax(worstA, diff);
        float v = vel(rng);
        worstV = std::fmax(worstV, std::fabs(quant::Velocity(quant::Velocity(v)) - v));
        float r = unit(rng) * 24.0f;
        worstR =
            std::fmax(worstR, std::fabs(quant::FromRange(quant::ToRange(r, 0.0f, 24.0f, 16), 0.0f, 24.0f, 16) - r));
    }
    CHECK_LE(worstA, quant::kAngleError + 1e-5f);
    CHECK_LE(worstV, quant::kVelocityError + 1e-4f);
    CHECK_LE(worstR, 24.0f / 65535.0f / 2.0f + 1e-5f);
    CHECK_EQ(quant::Velocity(quant::Velocity(9000.0f)), quant::kVelocityMax);
}
