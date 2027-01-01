#pragma once
#include "Zancle/Base/IntTypes.hpp"

namespace qvr::savefx
{
// Only hand indices and lean directions use the three-value signed encoding (-1, 0, 1).
struct SignedIndex
{
    za::I8 value{};
    constexpr SignedIndex() = default;
    constexpr SignedIndex(int v) : value(static_cast<za::I8>(v))
    {
    }
    constexpr operator int() const
    {
        return value;
    }
};
} // namespace qvr::savefx
