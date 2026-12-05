#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/Base/IsConstantEvaluated.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"

#include "Zancle/Trait/IsIntegral.hpp"
#include "Zancle/Trait/IsSame.hpp"
#include "Zancle/Trait/RemoveCV.hpp"


namespace za::priv
{
////////////////////////////////////////////////////////////
template <typename ForwardIt>
inline constexpr bool isMemsetFillable = false;


////////////////////////////////////////////////////////////
template <typename T>
inline constexpr bool isMemsetFillable<T*> = sizeof(T) == 1u && ZA_IS_INTEGRAL(T) && ZA_IS_SAME(T, ZA_REMOVE_CV(T));

} // namespace za::priv


namespace za
{
////////////////////////////////////////////////////////////
/// \brief Assign `value` to every element of `[first, last)`
///
/// Same semantics as `std::fill`. Pointer ranges of byte-sized
/// integers use `memset`.
///
////////////////////////////////////////////////////////////
template <typename ForwardIt, typename T>
[[gnu::always_inline]] constexpr void fill(ForwardIt first, const ForwardIt last, const T& value)
{
    if constexpr (priv::isMemsetFillable<ForwardIt>)
    {
        if (!ZA_IS_CONSTANT_EVALUATED())
        {
            if (first == last) // avoid `memset(null, ..., 0)` (UB) for an empty range
                return;

            *first = value; // converts `value` to the element type, as the loop below does
            ZA_MEMSET(first + 1, static_cast<unsigned char>(*first), static_cast<SizeT>(last - first - 1));
            return;
        }
    }

    for (; first != last; ++first)
        *first = value;
}


////////////////////////////////////////////////////////////
/// \brief Assign `value` to every element of `range` (e.g. a `za::Array`, `za::Vector`, or `za::Span`)
///
////////////////////////////////////////////////////////////
template <typename Range, typename T>
    requires requires(Range&& range) {
        range.begin();
        range.end();
    }
[[gnu::always_inline]] constexpr void fill(Range&& range, const T& value)
{
    za::fill(range.begin(), range.end(), value);
}


////////////////////////////////////////////////////////////
/// \brief Assign `value` to every element of a C-style array
///
////////////////////////////////////////////////////////////
template <typename Element, SizeT N, typename T>
[[gnu::always_inline]] constexpr void fill(Element (&array)[N], const T& value)
{
    za::fill(array + 0, array + N, value);
}

} // namespace za
