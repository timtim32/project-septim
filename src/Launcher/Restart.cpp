// Back to the launcher from the main menu (openspec: launcher): the binary starts itself again with the launcher
// forced on. Posix keeps the process (execv), so vibctl's watchdog and run lock stay valid; Windows starts a new one.
#include "Launcher/Launcher.h"
#include "Launcher/Product.h"
#include <cstdio>
#include <cstdlib>
#include <string>
#ifdef _WIN32
#include <windows.h>
#else
#include <fcntl.h>
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
#endif

namespace launcher
{
std::string ProductLine() { return std::string(product::kProductName) + " " + product::kVersion; }

bool Restart()
{
    State& s = Get();
#ifdef _WIN32
    _putenv_s("VIBLIVION_LAUNCHER_SHOW", "1");
    if (!Enabled())
        _putenv_s("VIBLIVION_LAUNCHER", "1");   // a development run: show the launcher to test it
    else
    {
        _putenv_s("VIBLIVION_USER_DIR", s.kDefaultUserDir.c_str());
        _putenv_s("VIBLIVION_PROFILE", "");
    }
    char acExe[MAX_PATH];
    GetModuleFileNameA(0, acExe, sizeof(acExe));
    STARTUPINFOA si = {sizeof(si)};
    PROCESS_INFORMATION pi = {};
    std::string kCmd = std::string("\"") + acExe + "\"";
    if (!CreateProcessA(acExe, &kCmd[0], 0, 0, FALSE, 0, 0, 0, &si, &pi))
        return false;
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    ExitProcess(0);
#else
    setenv("VIBLIVION_LAUNCHER_SHOW", "1", 1);
    if (!Enabled())
        setenv("VIBLIVION_LAUNCHER", "1", 1);
    else
    {
        if (s.kDefaultUserDir.empty())
            unsetenv("VIBLIVION_USER_DIR");
        else
            setenv("VIBLIVION_USER_DIR", s.kDefaultUserDir.c_str(), 1);
        unsetenv("VIBLIVION_PROFILE");
    }
    char acExe[4096] = {};
#ifdef __APPLE__
    uint32_t n = sizeof(acExe);
    if (_NSGetExecutablePath(acExe, &n))
        return false;
#else
    if (readlink("/proc/self/exe", acExe, sizeof(acExe) - 1) <= 0)
        return false;
#endif
    // No socket, file or pipe of this process survives into the new image (the vibctl listener's port).
    for (int fd = 3; fd < 4096; fd++)
        fcntl(fd, F_SETFD, FD_CLOEXEC);
    fprintf(stderr, "launcher: restarting into the launcher\n");
    fflush(0);
    char* aArgs[] = {acExe, 0};
    execv(acExe, aArgs);
    fprintf(stderr, "launcher: restart failed\n");
    return false;
#endif
}
}  // namespace launcher
