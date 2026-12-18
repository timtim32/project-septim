// Unpacking mods (openspec: mod-overlay): zip (stored and deflate, through the engine's zlib) and OMOD (a zip with LZMA
// or zip streams of data and plugins). Files land under the destination with the archive's data root as its root.
#include "Launcher/Unpack.h"
#include "SDK/zlib/zlib121/zlib.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>

// NOLINTBEGIN(bugprone-signed-bitwise): LZMA and zip bit reading; the shifted bytes are promoted unsigned chars.

namespace fs = std::filesystem;

namespace launcher
{
namespace
{
// ---- LZMA (the classic .lzma decoder: range coder, literals, matches, rep0-3) ----
class Lzma
{
public:
    bool Decode(const unsigned char* apIn, size_t auiIn, std::vector<unsigned char>& akOut, size_t auiOut)
    {
        if (auiIn < 5)
            return false;
        unsigned d = apIn[0];
        if (d >= 9 * 5 * 5)
            return false;
        lc = d % 9;
        d /= 9;
        lp = d % 5;
        pb = d / 5;
        uint32_t uiDict = apIn[1] | (apIn[2] << 8) | (apIn[3] << 16) | ((uint32_t)apIn[4] << 24);
        (void)uiDict;  // the whole output stays in memory: the window is the output itself
        p = apIn + 5;
        end = apIn + auiIn;
        Init();
        akOut.clear();
        akOut.reserve(auiOut);
        unsigned state = 0;
        uint32_t rep0 = 0, rep1 = 0, rep2 = 0, rep3 = 0;
        while (akOut.size() < auiOut)
        {
            unsigned posState = akOut.size() & ((1u << pb) - 1);
            if (!Bit(isMatch[(state << 4) + posState]))
            {
                unsigned char prev = akOut.empty() ? 0 : akOut.back();
                uint16_t* probs = &literal[0x300 * (((akOut.size() & ((1u << lp) - 1)) << lc) + (prev >> (8 - lc)))];
                unsigned sym = 1;
                if (state >= 7)
                {
                    unsigned match = akOut[akOut.size() - rep0 - 1];
                    do
                    {
                        unsigned matchBit = (match >> 7) & 1;
                        match <<= 1;
                        unsigned bit = Bit(probs[((1 + matchBit) << 8) + sym]);
                        sym = (sym << 1) | bit;
                        if (matchBit != bit)
                            break;
                    } while (sym < 0x100);
                }
                while (sym < 0x100)
                    sym = (sym << 1) | Bit(probs[sym]);
                akOut.push_back((unsigned char)sym);
                state = state < 4 ? 0 : state < 10 ? state - 3 : state - 6;
                continue;
            }
            unsigned len;
            if (Bit(isRep[state]))
            {
                if (akOut.empty())
                    return false;
                if (!Bit(isRepG0[state]))
                {
                    if (!Bit(isRep0Long[(state << 4) + posState]))
                    {
                        state = state < 7 ? 9 : 11;
                        akOut.push_back(akOut[akOut.size() - rep0 - 1]);
                        continue;
                    }
                }
                else
                {
                    uint32_t dist;
                    if (!Bit(isRepG1[state]))
                        dist = rep1;
                    else
                    {
                        if (!Bit(isRepG2[state]))
                            dist = rep2;
                        else
                        {
                            dist = rep3;
                            rep3 = rep2;
                        }
                        rep2 = rep1;
                    }
                    rep1 = rep0;
                    rep0 = dist;
                }
                len = Len(repLen, posState);
                state = state < 7 ? 8 : 11;
            }
            else
            {
                rep3 = rep2;
                rep2 = rep1;
                rep1 = rep0;
                len = Len(matchLen, posState);
                state = state < 7 ? 7 : 10;
                rep0 = Distance(len);
                if (rep0 == 0xFFFFFFFF)
                    break;  // end marker
            }
            len += 2;
            if (rep0 >= akOut.size())
                return false;
            for (; len && akOut.size() < auiOut; len--)
                akOut.push_back(akOut[akOut.size() - rep0 - 1]);
        }
        return akOut.size() == auiOut;
    }

private:
    struct LenCoder
    {
        uint16_t choice, choice2, low[16][8], mid[16][8], high[256];
    };
    unsigned lc = 3, lp = 0, pb = 2;
    const unsigned char* p = 0;
    const unsigned char* end = 0;
    uint32_t range = 0, code = 0;
    std::vector<uint16_t> literal;
    uint16_t isMatch[12 << 4], isRep[12], isRepG0[12], isRepG1[12], isRepG2[12], isRep0Long[12 << 4];
    uint16_t posSlot[4][64], posDecoders[115], align[16];
    LenCoder matchLen, repLen;

    unsigned char Next() { return p < end ? *p++ : 0; }

    void Init()
    {
        literal.assign(0x300u << (lc + lp), 1024);
        auto Fill = [](uint16_t* a, size_t n) { std::fill(a, a + n, (uint16_t)1024); };
        Fill(isMatch, sizeof(isMatch) / 2);
        Fill(isRep, 12);
        Fill(isRepG0, 12);
        Fill(isRepG1, 12);
        Fill(isRepG2, 12);
        Fill(isRep0Long, sizeof(isRep0Long) / 2);
        Fill(&posSlot[0][0], sizeof(posSlot) / 2);
        Fill(posDecoders, 115);
        Fill(align, 16);
        Fill((uint16_t*)&matchLen, sizeof(LenCoder) / 2);
        Fill((uint16_t*)&repLen, sizeof(LenCoder) / 2);
        range = 0xFFFFFFFF;
        code = 0;
        Next();
        for (int i = 0; i < 4; i++)
            code = (code << 8) | Next();
    }

    void Normalize()
    {
        if (range < (1u << 24))
        {
            range <<= 8;
            code = (code << 8) | Next();
        }
    }

    unsigned Bit(uint16_t& prob)
    {
        uint32_t bound = (range >> 11) * prob;
        unsigned b;
        if (code < bound)
        {
            range = bound;
            prob += (2048 - prob) >> 5;
            b = 0;
        }
        else
        {
            range -= bound;
            code -= bound;
            prob -= prob >> 5;
            b = 1;
        }
        Normalize();
        return b;
    }

    unsigned Direct(unsigned n)
    {
        unsigned r = 0;
        while (n--)
        {
            range >>= 1;
            unsigned b = code >= range ? 1 : 0;
            if (b)
                code -= range;
            r = (r << 1) | b;
            Normalize();
        }
        return r;
    }

    unsigned Tree(uint16_t* probs, unsigned bits)
    {
        unsigned m = 1;
        for (unsigned i = 0; i < bits; i++)
            m = (m << 1) | Bit(probs[m]);
        return m - (1u << bits);
    }

    unsigned TreeReverse(uint16_t* probs, unsigned bits)
    {
        unsigned m = 1, sym = 0;
        for (unsigned i = 0; i < bits; i++)
        {
            unsigned b = Bit(probs[m]);
            m = (m << 1) | b;
            sym |= b << i;
        }
        return sym;
    }

    unsigned Len(LenCoder& c, unsigned posState)
    {
        if (!Bit(c.choice))
            return Tree(c.low[posState], 3);
        if (!Bit(c.choice2))
            return 8 + Tree(c.mid[posState], 3);
        return 16 + Tree(c.high, 8);
    }

    uint32_t Distance(unsigned len)
    {
        unsigned lenState = len < 3 ? len : 3;
        unsigned slot = Tree(posSlot[lenState], 6);
        if (slot < 4)
            return slot;
        unsigned numBits = (slot >> 1) - 1;
        uint32_t dist = (2 | (slot & 1)) << numBits;
        if (slot < 14)
            dist += TreeReverse(posDecoders + dist - slot, numBits);
        else
        {
            dist += Direct(numBits - 4) << 4;
            dist += TreeReverse(align, 4);
        }
        return dist;
    }
};

// ---- zip ----
struct ZipEntry
{
    std::string kName;
    uint32_t uiMethod, uiCompSize, uiSize, uiLocal;
};

uint32_t U32(const unsigned char* p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((uint32_t)p[3] << 24); }
uint16_t U16(const unsigned char* p) { return (uint16_t)(p[0] | (p[1] << 8)); }

bool ZipList(const std::vector<unsigned char>& z, std::vector<ZipEntry>& akOut)
{
    if (z.size() < 22)
        return false;
    size_t e = z.size() - 22;
    size_t stop = z.size() > 65557 ? z.size() - 65557 : 0;
    while (e > stop && U32(&z[e]) != 0x06054b50)
        e--;
    if (U32(&z[e]) != 0x06054b50)
        return false;
    unsigned n = U16(&z[e + 10]);
    size_t p = U32(&z[e + 16]);
    for (unsigned i = 0; i < n; i++)
    {
        if (p + 46 > z.size() || U32(&z[p]) != 0x02014b50)
            return false;
        ZipEntry k;
        k.uiMethod = U16(&z[p + 10]);
        k.uiCompSize = U32(&z[p + 20]);
        k.uiSize = U32(&z[p + 24]);
        unsigned nl = U16(&z[p + 28]), xl = U16(&z[p + 30]), cl = U16(&z[p + 32]);
        k.uiLocal = U32(&z[p + 42]);
        k.kName.assign((const char*)&z[p + 46], nl);
        akOut.push_back(k);
        p += 46 + nl + xl + cl;
    }
    return true;
}

bool ZipRead(const std::vector<unsigned char>& z, const ZipEntry& k, std::vector<unsigned char>& akOut)
{
    size_t p = k.uiLocal;
    if (p + 30 > z.size() || U32(&z[p]) != 0x04034b50)
        return false;
    p += 30 + U16(&z[p + 26]) + U16(&z[p + 28]);
    if (p + k.uiCompSize > z.size())
        return false;
    akOut.resize(k.uiSize);
    if (k.uiMethod == 0)
    {
        memcpy(akOut.data(), &z[p], k.uiSize);
        return true;
    }
    if (k.uiMethod != 8)
        return false;
    z_stream s = {};
    if (inflateInit2(&s, -MAX_WBITS) != Z_OK)
        return false;
    s.next_in = (Bytef*)&z[p];
    s.avail_in = k.uiCompSize;
    s.next_out = akOut.data();
    s.avail_out = k.uiSize;
    int r = inflate(&s, Z_FINISH);
    inflateEnd(&s);
    return r == Z_STREAM_END || (r == Z_OK && s.avail_out == 0);
}

bool ReadFile(const fs::path& p, std::vector<unsigned char>& akOut)
{
    std::ifstream f(p, std::ios::binary);
    if (!f)
        return false;
    akOut.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    return true;
}

bool WriteFile(const fs::path& p, const unsigned char* apData, size_t auiSize)
{
    std::error_code e;
    fs::create_directories(p.parent_path(), e);
    std::ofstream f(p, std::ios::binary | std::ios::trunc);
    f.write((const char*)apData, (std::streamsize)auiSize);
    return (bool)f;
}

std::string Lower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return (char)tolower(c); });
    return s;
}

// A path inside the archive, made safe: forward slashes, no drive, no "..", no leading slash.
std::string Safe(std::string k)
{
    std::replace(k.begin(), k.end(), '\\', '/');
    std::string out;
    size_t i = 0;
    while (i <= k.size())
    {
        size_t j = k.find('/', i);
        if (j == std::string::npos)
            j = k.size();
        std::string part = k.substr(i, j - i);
        if (!part.empty() && part != "." && part != ".." && part.find(':') == std::string::npos)
            out += (out.empty() ? "" : "/") + part;
        i = j + 1;
    }
    return out;
}

bool IsDataName(const std::string& akLower)
{
    static const char* const kap[] = {"meshes",     "textures", "sound", "music",       "menus",   "fonts", "shaders",
                                      "distantlod", "trees",    "video", "lodsettings", "facegen", "obse"};
    for (const char* p : kap)
        if (akLower == p)
            return true;
    size_t n = akLower.size();
    return (n > 4 && (akLower.compare(n - 4, 4, ".esp") == 0 || akLower.compare(n - 4, 4, ".esm") == 0 ||
                      akLower.compare(n - 4, 4, ".bsa") == 0));
}

// The data root: the shallowest folder holding a plugin, a BSA or a known data folder ("" = the top).
std::string DataRoot(const std::vector<std::string>& akPaths)
{
    std::string best;
    size_t bestDepth = (size_t)-1;
    for (const std::string& p : akPaths)
    {
        size_t depth = 0, i = 0;
        while (true)
        {
            size_t j = p.find('/', i);
            std::string part = Lower(p.substr(i, j == std::string::npos ? std::string::npos : j - i));
            if (IsDataName(part))
            {
                if (depth < bestDepth)
                {
                    bestDepth = depth;
                    best = i ? p.substr(0, i - 1) : "";
                }
                break;
            }
            if (j == std::string::npos)
                break;
            i = j + 1;
            depth++;
        }
    }
    return best;
}

bool Place(const fs::path& akDest, const std::string& akRoot, const std::string& akPath, const unsigned char* apData,
           size_t auiSize)
{
    std::string k = akPath;
    if (!akRoot.empty())
    {
        if (Lower(k.substr(0, akRoot.size() + 1)) != Lower(akRoot + "/"))
            return true;  // outside the data root: docs, screenshots
        k = k.substr(akRoot.size() + 1);
    }
    return k.empty() || WriteFile(akDest / k, apData, auiSize);
}

bool UnpackZipBytes(const std::vector<unsigned char>& z, const fs::path& akDest, std::string* apError,
                    bool abRaw = false)
{
    std::vector<ZipEntry> k;
    if (!ZipList(z, k))
    {
        *apError = "not a zip archive";
        return false;
    }
    std::vector<std::string> kNames;
    for (ZipEntry& e : k)
    {
        e.kName = Safe(e.kName);
        if (!e.kName.empty() && e.kName.back() != '/')
            kNames.push_back(e.kName);
    }
    std::string kRoot = abRaw ? std::string() : DataRoot(kNames);
    std::vector<unsigned char> b;
    for (const ZipEntry& e : k)
    {
        if (e.kName.empty() || (e.uiSize == 0 && e.uiCompSize == 0 && e.kName.back() == '/'))
            continue;
        if (!ZipRead(z, e, b))
        {
            *apError = "cannot read " + e.kName + " (method " + std::to_string(e.uiMethod) + ")";
            return false;
        }
        if (!Place(akDest, kRoot, e.kName, b.data(), b.size()))
        {
            *apError = "cannot write " + e.kName;
            return false;
        }
    }
    return true;
}

// An OMOD stream: a .crc list (7-bit-length names, crc32, int64 size) and its data (LZMA or zip).
bool UnpackOmodStream(const std::vector<unsigned char>& crc, const std::vector<unsigned char>& data,
                      const fs::path& akDest, std::string* apError, std::vector<std::string>* apNames = nullptr)
{
    struct File
    {
        std::string kName;
        uint64_t uiSize;
    };
    std::vector<File> k;
    uint64_t uiTotal = 0;
    for (size_t p = 0; p < crc.size();)
    {
        uint32_t n = 0;
        for (int shift = 0; p < crc.size(); shift += 7)
        {
            unsigned char c = crc[p++];
            n |= (uint32_t)(c & 0x7F) << shift;
            if (!(c & 0x80))
                break;
        }
        if (p + n + 12 > crc.size())
        {
            *apError = "broken file list";
            return false;
        }
        File f;
        f.kName = Safe(std::string((const char*)&crc[p], n));
        p += n + 4;  // name, crc32
        f.uiSize = 0;
        for (int i = 0; i < 8; i++)
            f.uiSize |= (uint64_t)crc[p + i] << (8 * i);
        p += 8;
        uiTotal += f.uiSize;
        k.push_back(f);
        if (apNames)
            apNames->push_back(f.kName);
    }
    if (data.size() >= 4 && U32(data.data()) == 0x04034b50)
        return UnpackZipBytes(data, akDest, apError);  // a zip-compressed OMOD
    std::vector<unsigned char> out;
    Lzma kLzma;
    if (!kLzma.Decode(data.data(), data.size(), out, (size_t)uiTotal))
    {
        *apError = "LZMA data is damaged";
        return false;
    }
    size_t pos = 0;
    for (const File& f : k)
    {
        if (!f.kName.empty() && !WriteFile(akDest / f.kName, out.data() + pos, (size_t)f.uiSize))
        {
            *apError = "cannot write " + f.kName;
            return false;
        }
        pos += (size_t)f.uiSize;
    }
    return true;
}
}  // namespace

bool LzmaDecode(const unsigned char* apIn, size_t auiIn, std::vector<unsigned char>& akOut, size_t auiOut)
{
    Lzma k;
    return k.Decode(apIn, auiIn, akOut, auiOut);
}

static bool UnpackBytes(std::vector<unsigned char>& z, const std::string& ext, const std::string& akDest,
                        UnpackInfo* apInfo, int aiDepth, bool abSource = false);

std::string DataRootOf(const std::vector<std::string>& akPaths) { return DataRoot(akPaths); }

// A .NET string as the OMOD writes it: a 7-bit length, then the bytes.
static std::string NetString(const std::vector<unsigned char>& b, size_t& p)
{
    uint32_t n = 0;
    for (int shift = 0; p < b.size(); shift += 7)
    {
        unsigned char c = b[p++];
        n |= (uint32_t)(c & 0x7F) << shift;
        if (!(c & 0x80))
            break;
    }
    if (p + n > b.size())
        n = (uint32_t)(b.size() - p);
    std::string k((const char*)b.data() + p, n);
    p += n;
    return k;
}

// The one archive inside a zip that holds nothing else of a mod (a Nexus download of an OMOD: a zip with one .omod
// and maybe a readme), or an empty name.
static std::string NestedArchive(const std::vector<ZipEntry>& k)
{
    std::string kFound;
    for (const ZipEntry& e : k)
    {
        if (e.kName.empty() || e.kName.back() == '/')
            continue;
        std::string n = Lower(e.kName);
        std::string x = Lower(fs::path(n).extension().string());
        if (x == ".omod" || x == ".zip")
        {
            if (!kFound.empty())
                return "";
            kFound = e.kName;
        }
        else if (x != ".txt" && x != ".pdf" && x != ".rtf" && x != ".htm" && x != ".html" && x != ".url" &&
                 x != ".jpg" && x != ".png" && x != ".doc" && x != ".docx" && x != ".md")
            return "";  // a mod file of its own: unpack the zip as it is
    }
    return kFound;
}

bool UnpackSource(const std::string& akArchive, const std::string& akDest, UnpackInfo* apInfo)
{
    std::vector<unsigned char> z;
    if (!ReadFile(akArchive, z))
    {
        apInfo->kError = "cannot read the archive";
        return false;
    }
    return UnpackBytes(z, Lower(fs::path(akArchive).extension().string()), akDest, apInfo, 0, true);
}

bool UnpackArchive(const std::string& akArchive, const std::string& akDest, UnpackInfo* apInfo)
{
    std::vector<unsigned char> z;
    if (!ReadFile(akArchive, z))
    {
        apInfo->kError = "cannot read the archive";
        return false;
    }
    return UnpackBytes(z, Lower(fs::path(akArchive).extension().string()), akDest, apInfo, 0);
}

static bool UnpackBytes(std::vector<unsigned char>& z, const std::string& ext, const std::string& akDest,
                        UnpackInfo* apInfo, int aiDepth, bool abSource)
{
    if (ext != ".omod")
    {
        std::vector<ZipEntry> kList;
        if (aiDepth < 2 && ZipList(z, kList))
        {
            std::string kInner = NestedArchive(kList);
            for (const ZipEntry& e : kList)
                if (!kInner.empty() && e.kName == kInner)
                {
                    std::vector<unsigned char> b;
                    if (!ZipRead(z, e, b))
                    {
                        apInfo->kError = "cannot read " + e.kName;
                        return false;
                    }
                    return UnpackBytes(b, Lower(fs::path(kInner).extension().string()), akDest, apInfo, aiDepth + 1,
                                       abSource);
                }
        }
        return UnpackZipBytes(z, akDest, &apInfo->kError, abSource);
    }
    std::vector<ZipEntry> k;
    if (!ZipList(z, k))
    {
        apInfo->kError = "not an OMOD";
        return false;
    }
    std::map<std::string, std::vector<unsigned char>> kParts;
    for (const ZipEntry& e : k)
    {
        std::string n = Lower(e.kName);
        if (n == "data" || n == "data.crc" || n == "plugins" || n == "plugins.crc" || n == "script" || n == "config")
            if (!ZipRead(z, e, kParts[n]))
            {
                apInfo->kError = "cannot read " + e.kName;
                return false;
            }
    }
    apInfo->bScript = kParts.count("script") && !kParts["script"].empty();
    if (kParts.count("data") && !UnpackOmodStream(kParts["data.crc"], kParts["data"], akDest, &apInfo->kError))
        return false;
    std::vector<std::string> kPlugins;
    if (kParts.count("plugins") &&
        !UnpackOmodStream(kParts["plugins.crc"], kParts["plugins"], akDest, &apInfo->kError, &kPlugins))
        return false;
    if (!abSource)
        return true;
    // The source keeps what a setup needs: the script (its first character names the language: OBMM, Python, C#,
    // VB), the OMOD's title from its config, the data stream's CRC (recipes) and which files are plugins.
    std::string kScript, kType = "none", kTitle;
    if (apInfo->bScript)
    {
        size_t p = 0;
        kScript = NetString(kParts["script"], p);
        kType = "obmm";
        if (!kScript.empty() && (unsigned char)kScript[0] < 4)
        {
            static const char* const kapTypes[] = {"obmm", "python", "csharp", "vb"};
            kType = kapTypes[(unsigned char)kScript[0]];
            kScript.erase(0, 1);
        }
        WriteFile(fs::path(akDest) / ".omod" / "script.txt", (const unsigned char*)kScript.data(), kScript.size());
    }
    if (kParts.count("config") && kParts["config"].size() > 1)
    {
        size_t p = 1;  // a version byte, then the name
        kTitle = NetString(kParts["config"], p);
    }
    unsigned long uiCrc = 0;
    if (kParts.count("data"))
        uiCrc = crc32(0, kParts["data"].data(), (uInt)kParts["data"].size());
    char acCrc[16];
    snprintf(acCrc, sizeof(acCrc), "%08lX", uiCrc);
    std::string kIni = "[source]\nform=omod\ntitle=" + kTitle + "\nscript=" + kType + "\ndatacrc=" + acCrc + "\n";
    for (const std::string& n : kPlugins)
        kIni += "plugin=" + n + "\n";
    WriteFile(fs::path(akDest) / ".septim-source.ini", (const unsigned char*)kIni.data(), kIni.size());
    return true;
}
}  // namespace launcher
// NOLINTEND(bugprone-signed-bitwise)
