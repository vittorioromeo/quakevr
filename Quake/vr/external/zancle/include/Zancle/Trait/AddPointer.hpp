#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/HasBuiltin.hpp"


#if ZA_HAS_BUILTIN(__add_pointer)

    ////////////////////////////////////////////////////////////
    #define ZA_ADD_POINTER(...) __add_pointer(__VA_ARGS__)

namespace za::priv
{
////////////////////////////////////////////////////////////
template <typename T>
struct AddPointerImpl
{
    using type = ZA_ADD_POINTER(T);
};

} // namespace za::priv

#else

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
    #include "Zancle/Trait/VoidT.hpp"


namespace za::priv
{
////////////////////////////////////////////////////////////
template <typename T, typename = void>
struct AddPointerImpl // not pointable (e.g. `void() const`): unchanged
{
    using type = T;
};


////////////////////////////////////////////////////////////
template <typename T>
struct AddPointerImpl<T, VoidT<T*>>
{
    using type = T*;
};


////////////////////////////////////////////////////////////
template <typename T>
struct AddPointerImpl<T&>
{
    using type = T*;
};


////////////////////////////////////////////////////////////
template <typename T>
struct AddPointerImpl<T&&>
{
    using type = T*;
};

} // namespace za::priv

    ////////////////////////////////////////////////////////////
    #define ZA_ADD_POINTER(...) typename ::za::priv::AddPointerImpl<__VA_ARGS__>::type

#endif


namespace za
{
////////////////////////////////////////////////////////////
template <typename T>
#if defined(__GNUC__) && !defined(__clang__) // GCC rejects builtin traits in function signatures
using AddPointer = typename priv::AddPointerImpl<T>::type;
#else
using AddPointer = ZA_ADD_POINTER(T);
#endif

} // namespace za
