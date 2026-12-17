// Unpacking mod archives (Unpack.cpp).
#pragma once
#include <string>
#include <vector>

namespace launcher
{
struct UnpackInfo
{
    bool bScript = false;   // an OMOD with an install script, which is not run
    std::string kError;
};
// A zip or OMOD into akDest (which must not exist yet), the archive's data root as akDest.
bool UnpackArchive(const std::string& akArchive, const std::string& akDest, UnpackInfo* apInfo);
// A raw .lzma stream (5 props bytes, no size field) of auiOut bytes.
bool LzmaDecode(const unsigned char* apIn, size_t auiIn, std::vector<unsigned char>& akOut, size_t auiOut);
}  // namespace launcher
