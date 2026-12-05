#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/HasBuiltin.hpp"


#if ZA_HAS_BUILTIN(__is_function)

    ////////////////////////////////////////////////////////////
    #define ZA_IS_FUNCTION(...) __is_function(__VA_ARGS__)

#else

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
    #include "Zancle/Trait/IsConst.hpp"
    #include "Zancle/Trait/IsReference.hpp"


namespace za::priv
{
////////////////////////////////////////////////////////////
// Only function and reference types cannot be `const`-qualified. A template, so that
// `const T` qualifies the whole type (`int* const`, not the `const int*` of macro text)
template <typename T>
inline constexpr bool isFunctionImpl = !ZA_IS_CONST(const T) && !ZA_IS_REFERENCE(T);

} // namespace za::priv

    ////////////////////////////////////////////////////////////
    #define ZA_IS_FUNCTION(...) ::za::priv::isFunctionImpl<__VA_ARGS__>

#endif


namespace za
{
////////////////////////////////////////////////////////////
template <typename T>
inline constexpr bool isFunction = ZA_IS_FUNCTION(T);

} // namespace za
