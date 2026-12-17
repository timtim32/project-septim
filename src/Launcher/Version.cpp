// The product's name and version for the main menu (openspec: launcher). Its own file: the Switch build has no
// launcher but shows the version line too.
#include "Launcher/Launcher.h"
#include "Launcher/Product.h"

namespace launcher
{
std::string ReleaseVersion()
{
#ifdef VIBLIVION_RELEASE_BUILD
    return product::kVersion;
#else
    return std::string();
#endif
}
std::string ProductLine() { return std::string(product::kProductName) + " " + product::kVersion; }
}  // namespace launcher
