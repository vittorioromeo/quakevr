#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/HasBuiltin.hpp"


#if ZA_HAS_BUILTIN(__is_void)

    ////////////////////////////////////////////////////////////
    #define ZA_IS_VOID(...) __is_void(__VA_ARGS__)

#else

namespace za::priv
{
////////////////////////////////////////////////////////////
template <typename>
inline constexpr bool isVoidImpl = false;

////////////////////////////////////////////////////////////
// clang-format off
template <> inline constexpr bool isVoidImpl<void>                = true;
template <> inline constexpr bool isVoidImpl<const void>          = true;
template <> inline constexpr bool isVoidImpl<volatile void>       = true;
template <> inline constexpr bool isVoidImpl<const volatile void> = true;
// clang-format on

} // namespace za::priv

    ////////////////////////////////////////////////////////////
    #define ZA_IS_VOID(...) ::za::priv::isVoidImpl<__VA_ARGS__>

#endif


namespace za
{
////////////////////////////////////////////////////////////
template <typename T>
inline constexpr bool isVoid = ZA_IS_VOID(T);

} // namespace za
