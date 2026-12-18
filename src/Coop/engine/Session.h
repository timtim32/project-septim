// The co-op session in the game (openspec change coop-m0-spikes-and-tooling; docs/coop-research/08). Development
// builds only for M0: `--coop-host PORT` or `--coop-join ADDR:PORT` on the command line make the game a host or a
// client. Without either, every call here returns at once and no socket is opened.
#ifndef SEPTIM_COOP_ENGINE_SESSION_H
#define SEPTIM_COOP_ENGINE_SESSION_H

#include <stdint.h>
#include <string>
#include <vector>

namespace coop
{
namespace engine
{
// WinMain: reads --coop-host, --coop-join and --coop-name from the command line.
void ParseCommandLine(const char* apCmdLine);
// A host or client was asked for on the command line.
bool Active();
// Main::OnIdle, at the safe point after IO post-processing: starts the network thread once the user folder is known,
// takes what arrived and answers the handshake.
void OnSafePoint();
// Main::OnIdle, after projectiles: hands the frame's messages to the network thread.
void AfterUpdate();
// For vibctl (`coop net`, `state`): one line per peer and the session's role and player id.
std::string Describe();
}  // namespace engine
}  // namespace coop

#endif
