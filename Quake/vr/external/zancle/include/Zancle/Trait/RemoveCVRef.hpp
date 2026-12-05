#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/HasBuiltin.hpp"


////////////////////////////////////////////////////////////
/// \file
///
/// \brief `std::remove_cvref` replacement
///
/// `RemoveCVRef<T>` strips both references and top-level cv-qualifiers
/// from `T`. The macro form `ZA_REMOVE_CVREF(T)` prefers the compiler
/// builtin when available, and so does the alias, except on GCC, which
/// rejects builtin traits in function signatures (including `requires`
/// constraints): there, the alias goes through a class template instead.
///
/// `RemoveCVRefIndirect<T>` goes through the class template on every compiler.
///
////////////////////////////////////////////////////////////


#if ZA_HAS_BUILTIN(__remove_cvref)

    ////////////////////////////////////////////////////////////
    #define ZA_REMOVE_CVREF(...) __remove_cvref(__VA_ARGS__)

namespace za::priv
{
////////////////////////////////////////////////////////////
template <typename T>
struct RemoveCVRefImpl
{
    using type = ZA_REMOVE_CVREF(T);
};

} // namespace za::priv

#else

namespace za::priv
{
////////////////////////////////////////////////////////////
// clang-format off
template <typename T> struct RemoveCVRefImpl                     { using type = T; };
template <typename T> struct RemoveCVRefImpl<T&>                 { using type = T; };
template <typename T> struct RemoveCVRefImpl<T&&>                { using type = T; };
template <typename T> struct RemoveCVRefImpl<const T>            { using type = T; };
template <typename T> struct RemoveCVRefImpl<const T&>           { using type = T; };
template <typename T> struct RemoveCVRefImpl<const T&&>          { using type = T; };
template <typename T> struct RemoveCVRefImpl<volatile T>         { using type = T; };
template <typename T> struct RemoveCVRefImpl<volatile T&>        { using type = T; };
template <typename T> struct RemoveCVRefImpl<volatile T&&>       { using type = T; };
template <typename T> struct RemoveCVRefImpl<const volatile T>   { using type = T; };
template <typename T> struct RemoveCVRefImpl<const volatile T&>  { using type = T; };
template <typename T> struct RemoveCVRefImpl<const volatile T&&> { using type = T; };
// clang-format on

} // namespace za::priv

    ////////////////////////////////////////////////////////////
    #define ZA_REMOVE_CVREF(...) typename ::za::priv::RemoveCVRefImpl<__VA_ARGS__>::type

#endif


namespace za
{
////////////////////////////////////////////////////////////
template <typename T>
#if defined(__GNUC__) && !defined(__clang__) // GCC rejects builtin traits in function signatures
using RemoveCVRef = typename priv::RemoveCVRefImpl<T>::type;
#else
using RemoveCVRef = ZA_REMOVE_CVREF(T);
#endif

////////////////////////////////////////////////////////////
template <typename T>
using RemoveCVRefIndirect = typename priv::RemoveCVRefImpl<T>::type; // see file docs

} // namespace za
