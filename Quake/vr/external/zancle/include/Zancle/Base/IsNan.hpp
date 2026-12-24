#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/HasBuiltin.hpp"


#if ZA_HAS_BUILTIN(__builtin_isnan)

    ////////////////////////////////////////////////////////////
    #define ZA_ISNAN __builtin_isnan

#else

    #include <cmath>

    ////////////////////////////////////////////////////////////
    #define ZA_ISNAN ::std::isnan

#endif


////////////////////////////////////////////////////////////
/// \file
///
/// \brief Portable wrapper for `__builtin_isnan` / `std::isnan`
///
/// \warning Under `-ffinite-math-only` (implied by `-ffast-math`, which
///          the release presets use), the compiler assumes that no
///          NaN values exist and folds `ZA_ISNAN(x)` to `false`.
///          Guard such checks with `#if !__FINITE_MATH_ONLY__`, or reject infinities
///          and NaNs together with `ZA_ISFINITE_BITS` (`IsFiniteBits.hpp`), which
///          works in every build; a plain bit-pattern test via `ZA_BIT_CAST` does
///          not, as Clang folds it too.
///
////////////////////////////////////////////////////////////
