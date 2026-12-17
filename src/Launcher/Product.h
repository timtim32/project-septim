// The product's name and release source in one place (openspec: launcher): change kProductName here and every place
// that shows it follows (launcher, window title, release archives).
#pragma once

namespace product
{
constexpr const char* kProductName = "Project Septim";
// Where the project comes from, shown on the launcher's About tab and in the READMEs.
constexpr const char* kOrigin = "Based on viblivion (github.com/new-coke/viblivion), a source port of Oblivion.";
constexpr const char* kTagline = "A source port of the fourth Elder Scrolls";
constexpr const char* kReleaseRepo = "timtim32/project-septim";   // GitHub owner/name for the update notice
#ifdef VIBLIVION_BUILD_VERSION
constexpr const char* kVersion = VIBLIVION_BUILD_VERSION;   // git describe at configure time
#else
constexpr const char* kVersion = "dev";
#endif
}  // namespace product
