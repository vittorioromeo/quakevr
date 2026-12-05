#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/HasBuiltin.hpp"


#if ZA_HAS_BUILTIN(__underlying_type)

    ////////////////////////////////////////////////////////////
    #define ZA_UNDERLYING_TYPE(...) __underlying_type(__VA_ARGS__)

#else

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
    #include <type_traits>


    ////////////////////////////////////////////////////////////
    #define ZA_UNDERLYING_TYPE(...) typename ::std::underlying_type<__VA_ARGS__>::type

#endif


namespace za::priv
{
////////////////////////////////////////////////////////////
template <typename T>
struct UnderlyingTypeImpl
{
    using type = ZA_UNDERLYING_TYPE(T);
};

} // namespace za::priv


namespace za
{
////////////////////////////////////////////////////////////
template <typename T>
#if defined(__GNUC__) && !defined(__clang__) // GCC rejects builtin traits in function signatures
using UnderlyingType = typename priv::UnderlyingTypeImpl<T>::type;
#else
using UnderlyingType = ZA_UNDERLYING_TYPE(T);
#endif

} // namespace za
