#pragma once
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/String/StringView.hpp"

// Look up owned, case-sensitive string keys by view without constructing a temporary string.
namespace qza
{
struct NameHash
{
    using is_transparent = void;
    [[nodiscard]] za::U64 operator()(za::StringView s) const
    {
        return ankerl::unordered_dense::hash<za::StringView>{}(s);
    }
};
struct NameEqual
{
    using is_transparent = void;
    [[nodiscard]] bool operator()(za::StringView a, za::StringView b) const
    {
        return a == b;
    }
};
} // namespace qza
