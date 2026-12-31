// One bounded record per player, from the owning client to its server
// slot, into the save and back only to that player's signon.
#pragma once
#include "Zancle/Base/IntTypes.hpp"

namespace qvr
{
struct PlayerSnapshot
{
    static constexpr int    capacity = 512;
    static constexpr za::U8 version  = 1;
    za::U16                 size{};
    za::U8                  bytes[capacity]{};

    // Unique sections [tag, little-endian length, data]. Only the owner
    // interprets payloads. Unknown tags can be skipped.
    [[nodiscard]] bool valid() const
    {
        if (size < 1 || size > capacity || bytes[0] != version)
            return false;
        bool seen[256]{};
        for (int p = 1; p < size;)
        {
            if (size - p < 3)
                return false;
            const auto tag = bytes[p++];
            const int  n   = bytes[p] | (bytes[p + 1] << 8);
            p += 2;
            if (!tag || seen[tag] || n < 1 || n > size - p)
                return false;
            seen[tag] = true;
            p += n;
        }
        return true;
    }
};
} // namespace qvr
