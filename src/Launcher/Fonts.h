// The launcher's fonts: Cinzel (title, headings, menu) and EB Garamond (text), embedded when their files are in
// src/Launcher/fonts/; until then a serif the system has (Georgia, DejaVu Serif), loaded at run time, not shipped.
#pragma once

struct ImFont;

namespace launcher
{
struct Fonts
{
    ImFont* pTitle = 0;    // Cinzel Bold
    ImFont* pHeading = 0;  // Cinzel SemiBold
    ImFont* pNav = 0;      // Cinzel SemiBold
    ImFont* pBody = 0;     // EB Garamond
    ImFont* pItalic = 0;   // EB Garamond Italic
        // aScale: design to window points; aDpi: window points to pixels.
    void Load(float aScale, float aDpi);
    static const char* Source();   // "embedded", "system", "built-in"
    // The embedded TTF data, for the renderer's boot screen: 0 Cinzel Bold, 1 EB Garamond, 2 EB Garamond Italic.
    // False when the fonts are not embedded.
    static bool Embedded(int aiKind, const unsigned char** appData, int* apiSize);
};
}  // namespace launcher
