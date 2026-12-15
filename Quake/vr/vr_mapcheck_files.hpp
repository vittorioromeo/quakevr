#pragma once
#include "Zancle/Base/IntTypes.hpp"
namespace qvr::mapcheck
{
inline constexpr za::U64 none = 0; // no file (a hash is never 0: hashBytes)
struct Hashes
{
    za::U64 map{none};
    za::U64 companion{none};
};

za::U64 mapHash(const char* file);
za::U64 companionHash(const char* path);
Hashes  hashesOf(const char* map);
void    registerServer();
} // namespace qvr::mapcheck
