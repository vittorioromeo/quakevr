#pragma once
#include "q_limits.h"
#include "Zancle/Base/SizeT.hpp"
namespace qvr::saves
{
// What a save was played as (its context lines, else what an older save has), and its titles.
struct SaveContext
{
    char map[MAX_QPATH]{};
    int  campaign{-1};        // -1: the save doesn't say
    bool packageKnown{false}; // the save says which map package (none included)
    char package[72]{};       // its sha256 ("": none)
    char packageTitle[64]{};  // its title; none known: "map package <id>" (packageName: the id alone)
    char packageId[9]{};      // its sha256's first 8 characters, for a sentence that says "the map package" already
    char mapTitle[64]{};      // the level's title ("The Gateway"); the map's name when it has none
};

void        saveLine(const char* text, int n, char* out, za::SizeT size);
bool        contextLine(const char* text, const char* key, char* out, za::SizeT size);
void        packageTitleNow(const char* sha, char* out, za::SizeT size);
void        readContext(const char* text, const char* path, SaveContext& ctx);
const char* packageName(const SaveContext& ctx);
} // namespace qvr::saves
