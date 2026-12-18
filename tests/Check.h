// A minimal unit-test harness (openspec: unit-tests, design D10): TEST_CASE registers a function, CHECK and
// REQUIRE test conditions, and main() in TestMain.cpp runs every case (or those whose name contains its argument),
// prints the failures and the totals, and exits non-zero when any check failed.
#ifndef SEPTIM_TESTS_CHECK_H
#define SEPTIM_TESTS_CHECK_H

#include <cstdio>
#include <sstream>
#include <string>

namespace check
{
using TestFn = void (*)();
struct Registrar
{
    Registrar(const char* name, const char* file, int line, TestFn fn);
};
// Records one check's result; returns it so REQUIRE can leave the test.
bool Report(bool ok, const char* expr, const char* file, int line, const std::string& detail);
// The folder of the golden fixtures (tests/fixtures), from the build.
const char* FixtureDir();
// True when the run was started with --write-fixtures: tests then (re)write their fixtures.
bool WriteFixtures();

template <typename A, typename B> std::string Values(const A& a, const B& b)
{
    std::ostringstream s;
    s << a << " vs " << b;
    return s.str();
}
}  // namespace check

#define CHECK_CAT2(a, b) a##b
#define CHECK_CAT(a, b) CHECK_CAT2(a, b)
#define TEST_CASE(name)                                                                                               \
    static void CHECK_CAT(test_fn_, __LINE__)();                                                                      \
    static check::Registrar CHECK_CAT(test_reg_, __LINE__)(name, __FILE__, __LINE__, &CHECK_CAT(test_fn_, __LINE__)); \
    static void CHECK_CAT(test_fn_, __LINE__)()

#define CHECK(expr) check::Report(static_cast<bool>(expr), #expr, __FILE__, __LINE__, std::string())
#define CHECK_EQ(a, b) check::Report((a) == (b), #a " == " #b, __FILE__, __LINE__, check::Values((a), (b)))
#define CHECK_LE(a, b) check::Report((a) <= (b), #a " <= " #b, __FILE__, __LINE__, check::Values((a), (b)))
#define REQUIRE(expr)     \
    do                    \
    {                     \
        if (!CHECK(expr)) \
            return;       \
    } while (0)

#endif
