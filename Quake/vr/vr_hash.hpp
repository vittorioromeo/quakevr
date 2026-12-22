// vr_hash.hpp -- small deterministic integer hashes shared by the placement code (grass, moss, webs, flies, ...).
//
// The same input gives the same output on every machine and build: the maps' grass, moss, cobwebs and drips are placed
// from these, so changing one moves them all (their tests pin the layouts).

#pragma once

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"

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

// The hash `h` of what came before, with `size` bytes at `data` added (FNV-1a, 64 bits; start with hashBytesSeed).
inline constexpr za::U64     hashBytesSeed = 14695981039346656037ull;
[[nodiscard]] inline za::U64 hashBytes(za::U64 h, const void* data, za::SizeT size)
{
    const auto* p = static_cast<const unsigned char*>(data);
    for (za::SizeT i = 0; i < size; i++)
    {
        h = (h ^ p[i]) * 1099511628211ull;
    }
    return h;
}

} // namespace qvr
