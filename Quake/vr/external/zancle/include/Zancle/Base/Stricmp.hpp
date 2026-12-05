#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


namespace za::priv
{
////////////////////////////////////////////////////////////
[[nodiscard, gnu::always_inline, gnu::const]] inline constexpr int asciiToLower(const unsigned char c) noexcept
{
    return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c;
}


////////////////////////////////////////////////////////////
[[nodiscard, gnu::pure]] inline constexpr int strnicmp(const char* const a,
                                                       const char* const b,
                                                       const decltype(sizeof(0)) maxLen) noexcept
{
    for (decltype(sizeof(0)) i = 0; i < maxLen; ++i)
    {
        const int ca = asciiToLower(static_cast<unsigned char>(a[i]));
        const int cb = asciiToLower(static_cast<unsigned char>(b[i]));

        if (ca != cb || ca == '\0')
            return ca - cb;
    }

    return 0;
}


////////////////////////////////////////////////////////////
[[nodiscard, gnu::always_inline, gnu::pure]] inline constexpr int stricmp(const char* const a, const char* const b) noexcept
{
    return strnicmp(a, b, static_cast<decltype(sizeof(0))>(-1));
}

} // namespace za::priv


////////////////////////////////////////////////////////////
#define ZA_STRICMP  ::za::priv::stricmp
#define ZA_STRNICMP ::za::priv::strnicmp


////////////////////////////////////////////////////////////
/// \file
///
/// \brief `ZA_STRICMP(a, b)` / `ZA_STRNICMP(a, b, n)`: ASCII case-insensitive compare
///
/// Portable `_stricmp` / `strcasecmp` (and their `n` forms) for the "C" locale: only
/// `A`-`Z` fold to lower case, every other byte compares as `unsigned char`; no locale,
/// no C library. The result's sign is that of the first lowered difference (0 if equal).
///
////////////////////////////////////////////////////////////
