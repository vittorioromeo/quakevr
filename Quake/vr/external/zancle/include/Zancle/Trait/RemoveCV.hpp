#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/HasBuiltin.hpp"


#if ZA_HAS_BUILTIN(__remove_cv)

    ////////////////////////////////////////////////////////////
    #define ZA_REMOVE_CV(...) __remove_cv(__VA_ARGS__)

namespace za::priv
{
////////////////////////////////////////////////////////////
template <typename T>
struct RemoveCVImpl
{
    using type = ZA_REMOVE_CV(T);
};

} // namespace za::priv

#else

namespace za::priv
{
////////////////////////////////////////////////////////////
// clang-format off
template <typename T> struct RemoveCVImpl                   { using type = T; };
template <typename T> struct RemoveCVImpl<const T>          { using type = T; };
template <typename T> struct RemoveCVImpl<volatile T>       { using type = T; };
template <typename T> struct RemoveCVImpl<const volatile T> { using type = T; };
// clang-format on

} // namespace za::priv

    ////////////////////////////////////////////////////////////
    #define ZA_REMOVE_CV(...) typename ::za::priv::RemoveCVImpl<__VA_ARGS__>::type

#endif


namespace za
{
////////////////////////////////////////////////////////////
template <typename T>
#if defined(__GNUC__) && !defined(__clang__) // GCC rejects builtin traits in function signatures
using RemoveCV = typename priv::RemoveCVImpl<T>::type;
#else
using RemoveCV = ZA_REMOVE_CV(T);
#endif

} // namespace za
