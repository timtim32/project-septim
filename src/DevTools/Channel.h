// The control channel's inside: requests from the server thread (Server.cpp) and the command table that runs them
// on the main thread (Commands.cpp). Not for the rest of the game; it calls DevTools.h.
#ifndef DEVTOOLS_CHANNEL_H
#define DEVTOOLS_CHANNEL_H

#include "DevTools/Json.h"
#include <functional>
#include <string>

class Setting;

namespace devtools
{
enum CommandStatus
{
    CMD_DONE,      // the result is complete
    CMD_FAILED,    // kError says why; kCode is "timeout" for a wait that ran out
    CMD_PENDING    // kPoll is called once per frame until it returns DONE or FAILED
};

struct Command
{
    std::string kName;
    JsonValue kArgs;            // an object; vibctl names every argument
    JsonWriter kResult;         // the reply's "result" value (one JSON value)
    std::string kError;
    std::string kCode;          // a machine-readable error kind: "timeout", "unknown", "args", "state"
    std::string kStatus;        // the status line's text after this command (empty: name and result)
    double fStarted = 0.0;      // Now() when it started
    uint64_t uiStartFrame = 0;
    std::function<CommandStatus(Command&)> kPoll;

    // Argument helpers: the value as text, a number (afDefault when absent), or whether it is present.
    std::string Arg(const char* apKey, const char* apDefault = "") const
    {
        const JsonValue* p = kArgs.Get(apKey);
        return p && p->eKind != JsonValue::NUL ? p->Text() : std::string(apDefault);
    }
    double Num(const char* apKey, double afDefault) const
    {
        const JsonValue* p = kArgs.Get(apKey);
        if (!p || p->eKind == JsonValue::NUL)
            return afDefault;
        if (p->eKind == JsonValue::NUMBER)
            return p->fValue;
        return p->eKind == JsonValue::STRING && !p->kString.empty() ? atof(p->kString.c_str()) : afDefault;
    }
    bool Has(const char* apKey) const
    {
        const JsonValue* p = kArgs.Get(apKey);
        return p && p->eKind != JsonValue::NUL;
    }
    CommandStatus Fail(const std::string& akError, const char* apCode = "")
    {
        kError = akError;
        kCode = apCode;
        return CMD_FAILED;
    }
};

// Commands.cpp: runs a command's first step (main thread, at the safe point).
CommandStatus RunChannelCommand(Command& arCommand);
// Probes.cpp: the render probe commands (probe, region, line, temporal, pick, draws, coverage); arHandled false for
// any other name. kProbeCommandNames lists them for the unknown-command reply.
CommandStatus RunProbeCommand(Command& arCommand, bool& arHandled);
extern const char* const kProbeCommandNames;
// Commands.cpp: settings as `get` and `set` see them. LookupSetting takes Section:Key or the game's key; SetSetting
// parses the value for the setting's type and, with abStore, stores it and logs the setting event (false with
// arError: a value it cannot take, nothing changed). LastSettingBuildFrame: the newest frame that compiled a shader or
// created a pipeline, which `set` waits on.
Setting* LookupSetting(const std::string& akName);
std::string SettingName(Setting* apSetting);
std::string SettingValue(Setting* apSetting);
const char* SettingApplies(Setting* apSetting);  // "live", "apply" or "restart"
bool SetSetting(Setting* apSetting, const std::string& akValue, bool abStore, std::string& arError);
uint64_t LastSettingBuildFrame();
// Commands.cpp: once per frame before the queue, for state the commands keep (frame time).
void CommandsFrame();
// Watcher.cpp: the shader file watcher (started with the channel), its per-frame step, and `reload-shaders`.
void StartWatcher();
void WatcherFrame();
CommandStatus CmdReloadShaders(Command& arCommand);
// Server.cpp: sets the status line (shown for 60 s; abError: an error from the file watcher, shown for 10 s).
void SetStatus(const std::string& akText, bool abError = false);
}  // namespace devtools

#endif
