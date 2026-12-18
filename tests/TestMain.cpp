// Runs the unit tests: septim_tests [--write-fixtures] [name filter]
#include "Check.h"

#include <chrono>
#include <cstring>
#include <vector>

namespace check
{
namespace
{
struct Case
{
    const char* name;
    const char* file;
    int line;
    TestFn fn;
};

std::vector<Case>& Cases()
{
    static std::vector<Case> cases;
    return cases;
}

int g_failedChecks = 0;
int g_checks = 0;
const char* g_current = "";
bool g_writeFixtures = false;
}  // namespace

Registrar::Registrar(const char* name, const char* file, int line, TestFn fn)
{
    Cases().push_back({name, file, line, fn});
}

bool Report(bool ok, const char* expr, const char* file, int line, const std::string& detail)
{
    ++g_checks;
    if (!ok)
    {
        ++g_failedChecks;
        std::printf("FAIL %s\n  %s:%d: %s%s%s\n", g_current, file, line, expr, detail.empty() ? "" : "  -> ",
                    detail.c_str());
    }
    return ok;
}

const char* FixtureDir()
{
#ifdef SEPTIM_TEST_FIXTURES
    return SEPTIM_TEST_FIXTURES;
#else
    return "tests/fixtures";
#endif
}

bool WriteFixtures() { return g_writeFixtures; }
}  // namespace check

int main(int argc, char** argv)
{
    using namespace check;
    const char* filter = nullptr;
    for (int i = 1; i < argc; ++i)
    {
        if (std::strcmp(argv[i], "--write-fixtures") == 0)
            g_writeFixtures = true;
        else
            filter = argv[i];
    }
    int passed = 0, failed = 0;
    for (const Case& c : Cases())
    {
        if (filter && !std::strstr(c.name, filter))
            continue;
        g_current = c.name;
        int before = g_failedChecks;
        auto t0 = std::chrono::steady_clock::now();
        c.fn();
        double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        if (g_failedChecks == before)
        {
            ++passed;
            std::printf("ok   %s (%.0f ms)\n", c.name, ms);
        }
        else
            ++failed;
    }
    std::printf("%d test cases passed, %d failed (%d checks, %d failed)\n", passed, failed, g_checks, g_failedChecks);
    return failed ? 1 : 0;
}
