#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/HasBuiltin.hpp"


#if ZA_HAS_BUILTIN(__builtin_strnlen)

    ////////////////////////////////////////////////////////////
    #define ZA_STRNLEN __builtin_strnlen

#else

namespace za::priv
{
////////////////////////////////////////////////////////////
[[nodiscard, gnu::always_inline, gnu::pure]] inline constexpr decltype(sizeof(0)) strnlen(const char* const s,
                                                                                         const decltype(sizeof(0)) maxLen) noexcept
{
    // Reads at most `maxLen` characters: `s` need not be terminated within them
    decltype(sizeof(0)) n = 0;

    while (n < maxLen && s[n] != '\0')
        ++n;

    return n;
}

} // namespace za::priv


    ////////////////////////////////////////////////////////////
    #define ZA_STRNLEN ::za::priv::strnlen

#endif


////////////////////////////////////////////////////////////
/// \file
///
/// \brief `ZA_STRNLEN(s, maxLen)`: the length of `s`, at most `maxLen` (POSIX `strnlen`)
///
/// No compiler has a `__builtin_strnlen` yet, so this is a small loop that reads no
/// further than `maxLen` characters (fixed-size, possibly unterminated name fields).
///
////////////////////////////////////////////////////////////
