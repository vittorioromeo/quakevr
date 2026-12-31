// Shared cache formulas. Keep the key types distinct and equality defaulted.
#pragma once
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Reflection/Rfl.hpp"

struct qmodel_s;

namespace qvr::cachekey
{
// Model + frame or pose. The binding rejects an extra field.
struct ModelIndexHash
{
    template <class Key>
    [[nodiscard]] za::SizeT operator()(const Key& key) const
    {
        const auto& [model, index] = key;
        static_assert(__is_same(decltype(model), const qmodel_s* const) && __is_same(decltype(index), const int));
        return ankerl::unordered_dense::hash<const void*>{}(model) ^ (static_cast<za::SizeT>(index) * 2654435761u);
    }
};

// One multiplier per coordinate in declaration order. Negative chunk
// coordinates are first converted to 32-bit unsigned, then widened.
template <za::U64... Multipliers>
struct CoordinateHash
{
    template <class Key>
    [[nodiscard]] constexpr za::U64 operator()(const Key& key) const noexcept
    {
        static_assert(za::rfl::numFields<Key> == sizeof...(Multipliers));
        constexpr za::U64 weights[]{Multipliers...};
        za::U64           hash{};
        za::SizeT         i{};
        za::rfl::forEachField(key,
                              [&]<class T>(const T& coordinate)
        {
            static_assert(__is_same(T, za::I32) || __is_same(T, za::U32));
            hash ^= static_cast<za::U32>(coordinate) * weights[i++];
        });
        return hash;
    }
};

using ChunkKeyHash = CoordinateHash<0x9E3779B97F4A7C15ull, 0xBF58476D1CE4E5B9ull>;
} // namespace qvr::cachekey
