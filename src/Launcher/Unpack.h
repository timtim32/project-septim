// Unpacking mod archives (Unpack.cpp).
#pragma once
#include <string>
#include <vector>

namespace launcher
{
struct UnpackInfo
{
    bool bScript = false;   // an OMOD with an install script
    std::string kError;
};
// A zip or OMOD into akDest (which must not exist yet), the archive's data root as akDest.
bool UnpackArchive(const std::string& akArchive, const std::string& akDest, UnpackInfo* apInfo);
// A zip or OMOD into akDest as the mod's source (openspec: mod-setup): a zip keeps its layout (BAIN sub-packages, a
// wizard.txt, a Data wrapper); an OMOD's data and plugins land at akDest, its script, title, data CRC and plugin list
// in akDest/.septim-source.ini and akDest/.omod/script.txt.
bool UnpackSource(const std::string& akArchive, const std::string& akDest, UnpackInfo* apInfo);
// The data root of a file list ('/'-separated): the shallowest folder holding a plugin, a BSA or a known data folder.
std::string DataRootOf(const std::vector<std::string>& akPaths);
// A raw .lzma stream (5 props bytes, no size field) of auiOut bytes.
bool LzmaDecode(const unsigned char* apIn, size_t auiIn, std::vector<unsigned char>& akOut, size_t auiOut);
}  // namespace launcher
