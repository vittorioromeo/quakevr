#pragma once
#include "Zancle/Base/IntTypes.hpp"
#include "common.h"
namespace qvr::mapcheck
{
inline constexpr za::U64 none = 0; // no file (a hash is never 0: hashBytes)
struct Hashes
{
    za::U64 map{none};
    za::U64 companion{none};
};

// 16 hex digits, or "none".
struct Hex
{
    char text[20]{};
    explicit Hex(za::U64 h)
    {
        if (h == none)
        {
            q_strlcpy(text, "none", sizeof(text));
        }
        else
        {
            q_snprintf(text, sizeof(text), "%08x%08x", static_cast<unsigned>(h >> 32), static_cast<unsigned>(h));
        }
    }
};

za::U64 mapHash(const char* file);
za::U64 companionHash(const char* path);
Hashes  hashesOf(const char* map);
void    printHashes(const char* map); // vr_mapcheck's line (a client's and a dedicated server's)
void    registerServer();
void    prepareServerMap();
} // namespace qvr::mapcheck
