// A Dear ImGui platform and renderer backend on SDL2's 2D renderer, for the launcher's own window (no Vulkan, no game
// data): textures through SDL_CreateTexture, draw lists through SDL_RenderGeometry.
#pragma once
#include <SDL.h>

struct ImDrawData;

namespace launcher
{
bool ImGuiSdlInit(SDL_Window* apWindow, SDL_Renderer* apRenderer);
void ImGuiSdlShutdown();
void ImGuiSdlProcessEvent(const SDL_Event& akEvent);
void ImGuiSdlNewFrame();
void ImGuiSdlRender(ImDrawData* apData);
// A texture from RGBA pixels, as an ImTextureID.
void* ImGuiSdlTexture(const unsigned char* apRGBA, int aiW, int aiH);
// Rebuild the font atlas texture after fonts change.
void ImGuiSdlRebuildFonts();
}  // namespace launcher
