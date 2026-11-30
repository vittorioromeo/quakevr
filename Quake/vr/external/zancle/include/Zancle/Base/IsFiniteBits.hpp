#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/Base/BitCast.hpp"
#include "Zancle/Base/IntTypes.hpp"


namespace za::priv
{
////////////////////////////////////////////////////////////
[[nodiscard, gnu::always_inline, gnu::const]] inline constexpr bool isFiniteBits(const float x) noexcept
{
    // Finite unless every exponent bit is set (an infinity or a NaN)
    return (ZA_BIT_CAST(U32, x) & 0x7F80'0000u) != 0x7F80'0000u;
}


////////////////////////////////////////////////////////////
[[nodiscard, gnu::always_inline, gnu::const]] inline constexpr bool isFiniteBits(const double x) noexcept
{
    return (ZA_BIT_CAST(U64, x) & 0x7FF0'0000'0000'0000ull) != 0x7FF0'0000'0000'0000ull;
}

} // namespace za::priv


////////////////////////////////////////////////////////////
#define ZA_ISFINITE_BITS(...) ::za::priv::isFiniteBits(__VA_ARGS__)


////////////////////////////////////////////////////////////
/// \file
///
/// \brief `ZA_ISFINITE_BITS(x)`: `true` unless the `float` or `double` `x` is an infinity or a NaN
///
/// Tests the exponent bits of the value's representation, so it stays correct under
/// `-ffinite-math-only` / `-ffast-math`, where `ZA_ISFINITE` (`__builtin_isfinite`) folds
/// to `true`. Takes exactly `float` or `double` (no `long double`: its layout varies).
///
////////////////////////////////////////////////////////////
