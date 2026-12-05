#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/HasBuiltin.hpp"


#if ZA_HAS_BUILTIN(__decay)

    ////////////////////////////////////////////////////////////
    #define ZA_DECAY(...) __decay(__VA_ARGS__)

namespace za::priv
{
////////////////////////////////////////////////////////////
template <typename T>
struct DecayImpl
{
    using type = ZA_DECAY(T);
};

} // namespace za::priv

#else

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
    #include "Zancle/Trait/AddPointer.hpp"
    #include "Zancle/Trait/Conditional.hpp"
    #include "Zancle/Trait/IsConst.hpp"
    #include "Zancle/Trait/RemoveCV.hpp"


namespace za::priv
{
////////////////////////////////////////////////////////////
template <typename U>
struct DecayNonRefImpl
{
    using type = Conditional<ZA_IS_CONST(const U), ZA_REMOVE_CV(U), ZA_ADD_POINTER(U)>;
};


////////////////////////////////////////////////////////////
template <typename U, auto N>
struct DecayNonRefImpl<U[N]>
{
    using type = U*;
};


////////////////////////////////////////////////////////////
template <typename U>
struct DecayNonRefImpl<U[]>
{
    using type = U*;
};


////////////////////////////////////////////////////////////
template <typename T>
struct DecayImpl
{
    using type = typename DecayNonRefImpl<T>::type;
};


////////////////////////////////////////////////////////////
template <typename T>
struct DecayImpl<T&>
{
    using type = typename DecayNonRefImpl<T>::type;
};


////////////////////////////////////////////////////////////
template <typename T>
struct DecayImpl<T&&>
{
    using type = typename DecayNonRefImpl<T>::type;
};

} // namespace za::priv

    ////////////////////////////////////////////////////////////
    #define ZA_DECAY(...) typename ::za::priv::DecayImpl<__VA_ARGS__>::type

#endif


namespace za
{
////////////////////////////////////////////////////////////
template <typename T>
#if defined(__GNUC__) && !defined(__clang__) // GCC rejects builtin traits in function signatures
using Decay = typename priv::DecayImpl<T>::type;
#else
using Decay = ZA_DECAY(T);
#endif

} // namespace za
