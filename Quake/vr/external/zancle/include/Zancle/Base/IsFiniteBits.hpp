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
// Under `-ffinite-math-only`, Clang turns the exponent test below into a floating-point class test and folds it
// to `true`. An empty asm statement hides where the bits come from, which keeps the test.
template <typename T>
[[nodiscard, gnu::always_inline]] inline constexpr T opaqueBits(T bits) noexcept
{
#if __FINITE_MATH_ONLY__ && (defined(__GNUC__) || defined(__clang__))
    if !consteval
    {
        __asm__("" : "+r"(bits));
    }
#endif

    return bits;
}


////////////////////////////////////////////////////////////
[[nodiscard, gnu::always_inline, gnu::const]] inline constexpr bool isFiniteBits(const float x) noexcept
{
    // Finite unless every exponent bit is set (an infinity or a NaN)
    return (opaqueBits(ZA_BIT_CAST(U32, x)) & 0x7F'80'00'00u) != 0x7F'80'00'00u;
}


////////////////////////////////////////////////////////////
[[nodiscard, gnu::always_inline, gnu::const]] inline constexpr bool isFiniteBits(const double x) noexcept
{
    return (opaqueBits(ZA_BIT_CAST(U64, x)) & 0x7F'F0'00'00'00'00'00'00ull) != 0x7F'F0'00'00'00'00'00'00ull;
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
