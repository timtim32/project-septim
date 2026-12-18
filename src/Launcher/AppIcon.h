// Project Septim's icon on a window (assets/icon, made by toolchain/tools/make_app_icon.py). The title bar and task
// bar on Linux, the Dock on macOS, where the release is a bare binary without an app bundle. Windows takes the exe's
// own icon (build/link/Oblivion.res), so there this is a no-op when the icon is not embedded.
#pragma once

struct SDL_Window;

namespace launcher
{
void SetAppIcon(SDL_Window* apWindow);
}  // namespace launcher
