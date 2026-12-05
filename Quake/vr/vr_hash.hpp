// vr_hash.hpp -- small deterministic integer hashes shared by the placement code (grass, moss, webs, flies, ...).
//
// The same input gives the same output on every machine and build: the maps' grass, moss, cobwebs and drips are placed
// from these, so changing one moves them all (their tests pin the layouts).

#pragma once

#include "Zancle/Base/IntTypes.hpp"

namespace qvr
{

// A 32-bit integer hash ("lowbias32": two xorshift-multiply rounds); every input bit reaches every output bit.
[[nodiscard]] constexpr za::U32 hashU32(za::U32 x)
{
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return x;
}

} // namespace qvr
