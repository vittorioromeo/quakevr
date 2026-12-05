#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/Base/IsConstantEvaluated.hpp"
#include "Zancle/Base/Memchr.hpp"
#include "Zancle/Base/SizeT.hpp"

#include "Zancle/Trait/IsIntegral.hpp"
#include "Zancle/Trait/IsSame.hpp"
#include "Zancle/Trait/RemoveCVRef.hpp"


namespace za::priv
{
////////////////////////////////////////////////////////////
template <typename ForwardIt>
inline constexpr bool isMemchrFindable = false;


////////////////////////////////////////////////////////////
template <typename T>
inline constexpr bool isMemchrFindable<T*> = sizeof(T) == 1u && ZA_IS_INTEGRAL(T) && ZA_IS_SAME(T, ZA_REMOVE_CVREF(T));


////////////////////////////////////////////////////////////
template <typename T>
inline constexpr bool isMemchrFindable<const T*> = isMemchrFindable<T*>;

} // namespace za::priv


namespace za
{
////////////////////////////////////////////////////////////
/// \brief Find the first element equal to `target`, or `rangeEnd` if not found
///
/// Pointer ranges of byte-sized integers searched for an integer use `memchr`.
///
////////////////////////////////////////////////////////////
template <typename ForwardIt, typename T>
[[nodiscard, gnu::always_inline]] constexpr ForwardIt find(ForwardIt rangeBegin, const ForwardIt rangeEnd, const T& target)
{
    if constexpr (priv::isMemchrFindable<ForwardIt> && ZA_IS_INTEGRAL(T))
    {
        if (!ZA_IS_CONSTANT_EVALUATED())
        {
            if (rangeBegin == rangeEnd) // avoid `memchr(null, ..., 0)` (UB) for an empty range
                return rangeEnd;

            // An element can only compare equal to `target` if `target` survives conversion
            // to the element type (e.g. no `char` equals `int{0x161}`, but `memchr` would match `0x61`)
            const auto element = static_cast<ZA_REMOVE_CVREF(decltype(*rangeBegin))>(target);

            if (element != target)
                return rangeEnd;

            const auto match = static_cast<ForwardIt>(
                ZA_MEMCHR(rangeBegin, static_cast<unsigned char>(element), static_cast<SizeT>(rangeEnd - rangeBegin)));

            return match == nullptr ? rangeEnd : match;
        }
    }

    for (; rangeBegin != rangeEnd; ++rangeBegin)
        if (*rangeBegin == target)
            return rangeBegin;

    return rangeEnd;
}


////////////////////////////////////////////////////////////
/// \brief Find the first element satisfying `predicate`, or `rangeEnd` if not found
///
////////////////////////////////////////////////////////////
template <typename ForwardIt, typename Predicate>
[[nodiscard, gnu::always_inline]] constexpr ForwardIt findIf(ForwardIt rangeBegin, const ForwardIt rangeEnd, Predicate&& predicate)
{
    for (; rangeBegin != rangeEnd; ++rangeBegin)
        if (predicate(*rangeBegin))
            return rangeBegin;

    return rangeEnd;
}

} // namespace za
