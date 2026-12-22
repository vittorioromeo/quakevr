#include "vr_mapcheck_files.hpp"
#include "common.h"
#include "console.h"
#include "vr_permanent_path.hpp"
#include "vr_files.hpp"
#include "vr_alloccount.h"
#include "cvars/vr_cvars_mp.hpp"
#include "Zancle/String/String.hpp"
namespace qvr::mapcheck
{
namespace
{
constexpr za::U64 fnvStart = 14695981039346656037ull;
constexpr za::U64 fnvPrime = 1099511628211ull;

[[nodiscard]] za::U64 fnvBytes(za::U64 h, const unsigned char* p, za::U64 n)
{
    for (za::U64 i = 0; i < n; i++)
    {
        h = (h ^ p[i]) * fnvPrime;
    }
    return h;
}

// 8 bytes as a little-endian word (whatever this machine's order).
[[nodiscard]] za::U64 le64(const unsigned char* p)
{
    za::U64 v = 0;
    for (int k = 7; k >= 0; k--)
    {
        v = (v << 8) | p[k];
    }
    return v;
}

void putLe64(unsigned char* out, za::U64 v)
{
    for (int k = 0; k < 8; k++)
    {
        out[k] = static_cast<unsigned char>(v >> (8 * k));
    }
}

// A file's bytes: four lanes of xxHash64's round over 32-byte blocks of little-endian words (a large map in a few ms),
// then FNV-1a of the lanes, the tail and the length, each as little-endian bytes: the same on every platform.
[[nodiscard]] za::U64 hashBytes(const unsigned char* p, za::U64 n)
{
    constexpr za::U64 p1 = 0x9E3779B185EBCA87ull, p2 = 0xC2B2AE3D27D4EB4Full;
    za::U64           lanes[4] = {fnvStart + p1 + p2, fnvStart + p2, fnvStart, fnvStart - p1};
    za::U64           i        = 0;
    for (; i + 32 <= n; i += 32)
    {
        for (int k = 0; k < 4; k++)
        {
            lanes[k] += le64(p + i + 8 * k) * p2;
            lanes[k] = (lanes[k] << 31) | (lanes[k] >> 33);
            lanes[k] *= p1;
        }
    }
    unsigned char words[40];
    for (int k = 0; k < 4; k++)
    {
        putLe64(words + 8 * k, lanes[k]);
    }
    putLe64(words + 32, n);
    za::U64 h = fnvBytes(fnvStart, words, 32);
    h         = fnvBytes(h, p + i, n - i);
    h         = fnvBytes(h, words + 32, 8);
    return h == none ? 1 : h;
}

} // namespace
// A map's .bsp ("maps/e1m1.bsp") as this game's folders find it (the file itself: not a relit copy). none: not found.
[[nodiscard]] za::U64 mapHash(const char* file)
{
    unsigned int pathId = 0;
    byte*        buf    = COM_LoadMallocFile(file, &pathId);
    if (!buf)
    {
        return none;
    }
    const za::U64 size = static_cast<za::U64>(com_filesize);
    if (qvr::vr_mp_test_mapcheck_alter.value != 0.f && size > 0)
    {
        buf[size - 1] ^= 0x5a; // (tests: a modified copy)
    }
    const za::U64 h = hashBytes(buf, size);
    VR_HeapFree(buf);
    return h;
}

// The companion file canonically: each line without its line ending and trailing whitespace, ended by one LF, the empty
// lines at its end dropped (a CRLF checkout and an LF install the same). none: no file, or nothing in it.
[[nodiscard]] za::U64 companionHash(const char* path)
{
    za::String text;
    if (!files::readText(path, text, files::Mode::Binary))
    {
        return none;
    }
    za::String  canon;
    const char* s   = text.cStr();
    const char* end = s + text.size();
    while (s < end)
    {
        const char* eol = s;
        while (eol < end && *eol != '\n')
        {
            eol++;
        }
        const char* last = eol;
        while (last > s && (last[-1] == ' ' || last[-1] == '\t' || last[-1] == '\r'))
        {
            last--;
        }
        canon.append(s, static_cast<za::SizeT>(last - s));
        canon += "\n";
        s = eol < end ? eol + 1 : end;
    }
    while (!canon.empty() && canon.cStr()[canon.size() - 1] == '\n')
    {
        canon.popBack();
    }
    if (canon.empty())
    {
        return none;
    }
    return hashBytes(reinterpret_cast<const unsigned char*>(canon.cStr()), canon.size());
}

[[nodiscard]] Hashes hashesOf(const char* map)
{
    Hashes h;
    h.map = mapHash(va("maps/%s.bsp", map));
    char path[MAX_OSPATH];
    permanent::companionPath(map, path);
    h.companion = companionHash(path);
    return h;
}

void printHashes(const char* map)
{
    if (!map || !map[0])
    {
        Con_Printf(
            "vr_mapcheck [map]: this game's hashes of a map's .bsp and its permanent entities' file (no map in play)\n");
        return;
    }
    const Hashes h = hashesOf(map);
    char         path[MAX_OSPATH];
    permanent::companionPath(map, path);
    Con_Printf("vr_mapcheck: %s map %s permanent %s (%s)\n", map, Hex{h.map}.text, Hex{h.companion}.text, path);
}

} // namespace qvr::mapcheck
