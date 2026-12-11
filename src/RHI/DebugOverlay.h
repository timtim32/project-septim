// In-game debug overlay (Dear ImGui): F10, or Cmd/Ctrl+D, shows a panel of live settings over the game. While it is
// open the mouse and keyboard go to the panel and not to the game. Settings register themselves (overlay::AddInt and
// friends) and are changed in place, so the ini keeps the last value as with the Video menu.
#ifndef RHI_DEBUGOVERLAY_H
#define RHI_DEBUGOVERLAY_H

union SDL_Event;

namespace rhi
{
class Device;
}

namespace overlay
{
// Every SDL event, before the game sees it. True when the overlay took it (the game must ignore it).
bool HandleEvent(const SDL_Event& akEvent);
// The panel is open: the game reads no keyboard or mouse.
bool WantsInput();
// Builds the frame's panel and queues it for the next Present. Called by the render backend just before Present.
void Frame(rhi::Device* apDevice);

// Rows of the panel, grouped under apSection headers in the order added. The pointers must stay valid.
void AddInt(const char* apSection, const char* apLabel, int* apValue, int aiMin, int aiMax, const char* apFormat = "%d");
void AddBool(const char* apSection, const char* apLabel, bool* apValue);
// A drop-down of aiCount names; *apValue is the index.
void AddChoice(const char* apSection, const char* apLabel, int* apValue, const char* const* apNames, int aiCount);
// A line of text from apfnText(), redrawn every frame.
void AddText(const char* apSection, const char* (*apfnText)());
}

#endif
