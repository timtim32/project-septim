// What the launcher's screen reports each frame, for vibctl in development builds (Control.cpp).
#pragma once
#include <string>
#include <vector>

namespace launcher
{
struct Row
{
    std::string kId;      // "tab:Mods", "exp:Knights.esp", "mod:DarNified UI", "play"
    std::string kLabel;
    std::string kValue;   // On, Off, open, active, enabled, disabled
    float fX, fY, fW, fH; // window points
    bool bFocused;
};
const std::vector<Row>& Rows();
// Called once per frame after drawing (Control.cpp): vibctl's commands for the launcher in development builds.
void UiHook(std::vector<Row>& akRows);
// A BMP path vibctl asked for (Control.cpp), "" when none.
std::string TakeShotRequest();
// A play (1) or quit (2) vibctl asked for, 0 when none.
int TakeAction();
// A window size vibctl asked for (size W H), false when none.
bool TakeSizeRequest(int* apW, int* apH);
}  // namespace launcher
