#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Small fork of Boost.PFR that does not depend on the Standard Libary.
// Also uses ideas from ZXShady's lahzam: https://github.com/ZXShady/lahzam
//
// Boost.PFR license:
/*
   Copyright (c) 2016-2025 Antony Polukhin

   Distributed under the Boost Software License, Version 1.0. (See accompanying
   file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
//
// Lazham license:
/*
MIT License

Copyright (c) 2025 ZXShady

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
////////////////////////////////////////////////////////////

#include "Zancle/HasBuiltin.hpp"

#include "Zancle/Base/IndexSequence.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/MakeIndexSequence.hpp"
#include "Zancle/Base/NoUniqueAddress.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/TypePackElement.hpp"

#include "Zancle/Trait/DeclVal.hpp"
#include "Zancle/Trait/IsReference.hpp"
#include "Zancle/Trait/IsUnion.hpp"
#include "Zancle/Trait/RemoveCVRef.hpp"
#include "Zancle/Trait/RemoveReference.hpp"


////////////////////////////////////////////////////////////
// The tests define `ZA_PRIV_RFL_FORCE_FALLBACK` to cover the code for compilers that have neither of these
#ifndef ZA_PRIV_RFL_FORCE_FALLBACK

    // Clang 21, GCC 16
    #if ZA_HAS_BUILTIN(__builtin_structured_binding_size)
        #define ZA_PRIV_RFL_HAS_SIZE_BUILTIN
    #endif

    // `auto& [... fields] = obj`: Clang 21, in C++23 mode too. GCC 16 also supports it, but `-flto` then
    // crashes ("tree code 'decltype_type' is not supported in LTO streams")
    #if defined(__clang__) && __cpp_structured_bindings >= 202'411L
        #define ZA_PRIV_RFL_HAS_PACKS
    #endif

#endif


namespace za::rfl::priv
{
////////////////////////////////////////////////////////////
template <SizeT N, typename T>
struct TupleMember
{
    ////////////////////////////////////////////////////////////
    ZA_NO_UNIQUE_ADDRESS T value;
};


////////////////////////////////////////////////////////////
template <typename IdxSeq, typename... Ts>
struct TupleBase;


////////////////////////////////////////////////////////////
template <SizeT... Is, typename... Ts>
struct TupleBase<IndexSequence<Is...>, Ts...> : TupleMember<Is, Ts>...
{
    ////////////////////////////////////////////////////////////
    enum : SizeT
    {
        memberCount = sizeof...(Ts)
    };


    ////////////////////////////////////////////////////////////
    constexpr TupleBase() = default;


    ////////////////////////////////////////////////////////////
    constexpr TupleBase(const TupleBase&) = default;
    constexpr TupleBase(TupleBase&&)      = default;


    ////////////////////////////////////////////////////////////
    [[gnu::always_inline]] constexpr TupleBase(Ts... v) : TupleMember<Is, Ts>{v}...
    {
    }


    ////////////////////////////////////////////////////////////
    template <SizeT I>
    [[gnu::always_inline]] constexpr auto& get()
    {
        return static_cast<TupleMember<I, ZA_TYPE_PACK_ELEMENT(I, Ts...)>&>(*this).value;
    }


    ////////////////////////////////////////////////////////////
    template <SizeT I>
    [[nodiscard, gnu::always_inline]] constexpr const auto& get() const
    {
        return static_cast<const TupleMember<I, ZA_TYPE_PACK_ELEMENT(I, Ts...)>&>(*this).value;
    }


    ////////////////////////////////////////////////////////////
    [[gnu::always_inline]] constexpr void forEach(auto&& f)
    {
        (..., f(static_cast<TupleMember<Is, Ts>&>(*this).value));
    }


    ////////////////////////////////////////////////////////////
    [[gnu::always_inline]] constexpr void forEach(auto&& f) const
    {
        (..., f(static_cast<const TupleMember<Is, Ts>&>(*this).value));
    }
};


////////////////////////////////////////////////////////////
template <>
struct TupleBase<IndexSequence<>>
{
    ////////////////////////////////////////////////////////////
    enum : SizeT
    {
        memberCount = 0u
    };


    ////////////////////////////////////////////////////////////
    constexpr TupleBase() = default;


    ////////////////////////////////////////////////////////////
    [[gnu::always_inline]] constexpr void forEach(auto&&) const
    {
    }
};


////////////////////////////////////////////////////////////
template <typename... Ts>
struct Tuple : TupleBase<ZA_INDEX_SEQUENCE_FOR(Ts), Ts...>
{
    ////////////////////////////////////////////////////////////
    using TupleBase<ZA_INDEX_SEQUENCE_FOR(Ts), Ts...>::TupleBase;
};


#ifdef ZA_PRIV_RFL_HAS_SIZE_BUILTIN

////////////////////////////////////////////////////////////
/// \brief Number of fields of `T`, as the compiler counts them for a structured binding
///
/// Unlike the fallback below, this takes no template instantiation per
/// field, and it counts exactly what `tieAsTuple` binds: C-style array
/// members and fields inherited from a single base class are supported
/// too.
///
////////////////////////////////////////////////////////////
template <typename T>
[[nodiscard]] consteval SizeT countFields()
{
    static_assert(!ZA_IS_UNION(T), "union reflection is forbidden");

    // GCC 16 does not instantiate a class template specialization for the
    // builtin, and then rejects it as incomplete: `sizeof` completes it first
    static_assert(sizeof(T) > 0u, "cannot reflect an incomplete type");

    return __builtin_structured_binding_size(T);
}

#else

////////////////////////////////////////////////////////////
struct Anything
{
    ////////////////////////////////////////////////////////////
    template <typename T>
    [[nodiscard]] consteval operator T&() const;
};


////////////////////////////////////////////////////////////
enum : SizeT
{
    maxFields = 64u //!< Limited by the number of structured binding branches in `tieAsTuple`
};


////////////////////////////////////////////////////////////
template <SizeT>
using IndexedAnything = Anything;


////////////////////////////////////////////////////////////
template <typename T, typename IdxSeq>
inline constexpr bool isInitializableWithAnythings = false;


////////////////////////////////////////////////////////////
template <typename T, SizeT... Is>
inline constexpr bool isInitializableWithAnythings<T, IndexSequence<Is...>> = requires { T{IndexedAnything<Is>{}...}; };


////////////////////////////////////////////////////////////
/// \brief Number of fields of the aggregate `T`, found by scanning initializer counts upwards from `N`
///
/// The valid initializer counts of an aggregate form a range: fewer
/// values than fields are fine as long as the remaining fields can be
/// default-initialized, so the range can start above zero (e.g. with
/// reference members). The field count is the end of that range, found
/// in `fieldCount + 2` cheap checks (typical aggregates are small).
///
/// C-style array members are counted element by element (their
/// elements are initialized via brace elision), which is why they are
/// not supported.
///
////////////////////////////////////////////////////////////
template <typename T, SizeT N>
[[nodiscard]] consteval SizeT countFieldsFrom()
{
    if constexpr (N > maxFields)
    {
        static_assert(sizeof(T) == 0, "Type is not aggregate initializable or has more than 64 fields.");
        return 0u;
    }
    else if constexpr (!isInitializableWithAnythings<T, ZA_MAKE_INDEX_SEQUENCE(N)>)
    {
        return countFieldsFrom<T, N + 1u>(); // not yet at the start of the valid range
    }
    else if constexpr (isInitializableWithAnythings<T, ZA_MAKE_INDEX_SEQUENCE(N + 1u)>)
    {
        return countFieldsFrom<T, N + 1u>();
    }
    else
    {
        return N;
    }
}


////////////////////////////////////////////////////////////
template <typename T>
[[nodiscard]] consteval SizeT countFields()
{
    static_assert(!ZA_IS_UNION(T), "union reflection is forbidden");
    return countFieldsFrom<T, 0u>();
}

#endif // ZA_PRIV_RFL_HAS_SIZE_BUILTIN


////////////////////////////////////////////////////////////
#ifdef __clang__
    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wundefined-internal"
    #pragma clang diagnostic ignored "-Wundefined-var-template"
#endif


////////////////////////////////////////////////////////////
template <typename T>
struct FakeObjectWrapper
{
    const T value;
};


////////////////////////////////////////////////////////////
template <typename T>
extern const FakeObjectWrapper<T> fakeObjectImpl;


////////////////////////////////////////////////////////////
template <typename T>
[[nodiscard]] consteval const T& getFakeObject() noexcept
{
    return fakeObjectImpl<T>.value;
}


////////////////////////////////////////////////////////////
#ifdef __clang__
    #pragma clang diagnostic pop
#endif


////////////////////////////////////////////////////////////
template <typename... Ts>
[[gnu::always_inline]] constexpr auto makeRefTuple(Ts&... args)
{
    return Tuple<Ts&...>{args...};
}

} // namespace za::rfl::priv


namespace za::rfl
{
////////////////////////////////////////////////////////////
template <typename T>
    requires(!za::isUnion<T>)
inline constexpr SizeT numFields = priv::countFields<T>();


////////////////////////////////////////////////////////////
template <typename T>
    requires(za::isReference<T> && !za::isUnion<za::RemoveCVRefIndirect<T>>) // no dangling references to temporaries
[[nodiscard, gnu::always_inline]] constexpr auto tieAsTuple(T&& obj)
{
#ifdef ZA_PRIV_RFL_HAS_PACKS

    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wc++26-extensions"

    auto& [... fields] = obj;
    return priv::makeRefTuple(fields...);

    #pragma clang diagnostic pop

#else

    enum : SizeT
    {
        fieldCount = priv::countFields<ZA_REMOVE_CVREF(T)>()
    };

    #define ZA_PRIV_RFL_TIE(...)   \
        auto& [__VA_ARGS__] = obj; \
        return priv::makeRefTuple(__VA_ARGS__)

    // NOLINTBEGIN(readability-misleading-indentation)

    // Spelled out: with the `if constexpr (...)` inside a macro, clang-format takes exponential time
    // clang-format off
         if constexpr (fieldCount == 0)  { return priv::Tuple<>{}; }
    else if constexpr (fieldCount == 1)  { ZA_PRIV_RFL_TIE(a); }
    else if constexpr (fieldCount == 2)  { ZA_PRIV_RFL_TIE(a,b); }
    else if constexpr (fieldCount == 3)  { ZA_PRIV_RFL_TIE(a,b,c); }
    else if constexpr (fieldCount == 4)  { ZA_PRIV_RFL_TIE(a,b,c,d); }
    else if constexpr (fieldCount == 5)  { ZA_PRIV_RFL_TIE(a,b,c,d,e); }
    else if constexpr (fieldCount == 6)  { ZA_PRIV_RFL_TIE(a,b,c,d,e,f); }
    else if constexpr (fieldCount == 7)  { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g); }
    else if constexpr (fieldCount == 8)  { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h); }
    else if constexpr (fieldCount == 9)  { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i); }
    else if constexpr (fieldCount == 10) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j); }
    else if constexpr (fieldCount == 11) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k); }
    else if constexpr (fieldCount == 12) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l); }
    else if constexpr (fieldCount == 13) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m); }
    else if constexpr (fieldCount == 14) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n); }
    else if constexpr (fieldCount == 15) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o); }
    else if constexpr (fieldCount == 16) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p); }
    else if constexpr (fieldCount == 17) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q); }
    else if constexpr (fieldCount == 18) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r); }
    else if constexpr (fieldCount == 19) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s); }
    else if constexpr (fieldCount == 20) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t); }
    else if constexpr (fieldCount == 21) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u); }
    else if constexpr (fieldCount == 22) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v); }
    else if constexpr (fieldCount == 23) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w); }
    else if constexpr (fieldCount == 24) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x); }
    else if constexpr (fieldCount == 25) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y); }
    else if constexpr (fieldCount == 26) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z); }
    else if constexpr (fieldCount == 27) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A); }
    else if constexpr (fieldCount == 28) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B); }
    else if constexpr (fieldCount == 29) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C); }
    else if constexpr (fieldCount == 30) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D); }
    else if constexpr (fieldCount == 31) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E); }
    else if constexpr (fieldCount == 32) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F); }
    else if constexpr (fieldCount == 33) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G); }
    else if constexpr (fieldCount == 34) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H); }
    else if constexpr (fieldCount == 35) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J); }
    else if constexpr (fieldCount == 36) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K); }
    else if constexpr (fieldCount == 37) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L); }
    else if constexpr (fieldCount == 38) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M); }
    else if constexpr (fieldCount == 39) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N); }
    else if constexpr (fieldCount == 40) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O); }
    else if constexpr (fieldCount == 41) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P); }
    else if constexpr (fieldCount == 42) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q); }
    else if constexpr (fieldCount == 43) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R); }
    else if constexpr (fieldCount == 44) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S); }
    else if constexpr (fieldCount == 45) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U); }
    else if constexpr (fieldCount == 46) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V); }
    else if constexpr (fieldCount == 47) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W); }
    else if constexpr (fieldCount == 48) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X); }
    else if constexpr (fieldCount == 49) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y); }
    else if constexpr (fieldCount == 50) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y,Z); }
    else if constexpr (fieldCount == 51) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y,Z,aa); }
    else if constexpr (fieldCount == 52) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y,Z,aa,bb); }
    else if constexpr (fieldCount == 53) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y,Z,aa,bb,cc); }
    else if constexpr (fieldCount == 54) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y,Z,aa,bb,cc,dd); }
    else if constexpr (fieldCount == 55) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y,Z,aa,bb,cc,dd,ee); }
    else if constexpr (fieldCount == 56) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y,Z,aa,bb,cc,dd,ee,ff); }
    else if constexpr (fieldCount == 57) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y,Z,aa,bb,cc,dd,ee,ff,gg); }
    else if constexpr (fieldCount == 58) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y,Z,aa,bb,cc,dd,ee,ff,gg,hh); }
    else if constexpr (fieldCount == 59) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y,Z,aa,bb,cc,dd,ee,ff,gg,hh,ii); }
    else if constexpr (fieldCount == 60) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y,Z,aa,bb,cc,dd,ee,ff,gg,hh,ii,jj); }
    else if constexpr (fieldCount == 61) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y,Z,aa,bb,cc,dd,ee,ff,gg,hh,ii,jj,kk); }
    else if constexpr (fieldCount == 62) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y,Z,aa,bb,cc,dd,ee,ff,gg,hh,ii,jj,kk,ll); }
    else if constexpr (fieldCount == 63) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y,Z,aa,bb,cc,dd,ee,ff,gg,hh,ii,jj,kk,ll,mm); }
    else if constexpr (fieldCount == 64) { ZA_PRIV_RFL_TIE(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z,A,B,C,D,E,F,G,H,J,K,L,M,N,O,P,Q,R,S,U,V,W,X,Y,Z,aa,bb,cc,dd,ee,ff,gg,hh,ii,jj,kk,ll,mm,nn); }
    // clang-format on
    else
    {
        static_assert(sizeof(T) == 0, "`tieAsTuple` supports up to 64 fields.");
    }

    // NOLINTEND(readability-misleading-indentation)

    #undef ZA_PRIV_RFL_TIE

#endif // ZA_PRIV_RFL_HAS_PACKS
}


////////////////////////////////////////////////////////////
template <SizeT I, typename T>
    requires(za::isReference<T> && !za::isUnion<za::RemoveCVRefIndirect<T>>) // no dangling references to temporaries
[[nodiscard, gnu::always_inline]] constexpr auto& getField(T&& obj)
{
    static_assert(I < numFields<za::RemoveCVRef<T>>, "field index out of range");
    return tieAsTuple(obj).template get<I>(); // refers to the field, not to the temporary tuple
}


////////////////////////////////////////////////////////////
/// \brief Type of the `I`-th field of `T`, with references removed
///
/// A reference member (e.g. `int&`) yields the referred-to type (`int`),
/// as that is the type of the object `getField` accesses. Cv-qualifiers
/// are kept (e.g. `const int` for a `const int` member).
///
////////////////////////////////////////////////////////////
template <SizeT I, typename T>
using FieldType = za::RemoveReference<decltype(getField<I>(declVal<T&>()))>;


////////////////////////////////////////////////////////////
template <typename T>
    requires(!za::isUnion<za::RemoveCVRefIndirect<T>>)
[[gnu::always_inline]] constexpr void forEachField(T&& obj, auto&& f)
{
    tieAsTuple(obj).forEach(f); // `obj` is an lvalue here, so temporaries are fine: they outlive this call
}

} // namespace za::rfl


////////////////////////////////////////////////////////////
/// \file
///
/// \brief Compile-time reflection for aggregate types (core)
///
/// `za::rfl` is a small fork of Boost.PFR that does not depend on the
/// C++ standard library. This header carries the structural core:
///
/// - `numFields<T>` -- number of fields
/// - `tieAsTuple(obj)` -- bind every field of `obj` into a tuple of references
/// - `getField<I>(obj)` -- reference to the `I`-th field
/// - `forEachField(obj, fn)` -- invoke `fn` on each field in declaration order
/// - `FieldType<I, T>` -- type of the `I`-th field
///
/// Supported types are aggregates with up to 64 fields, whose fields
/// are all declared in the same class (as required by structured
/// bindings). Types with more fields fail to compile, except on Clang
/// 21+, which has no limit. Also supported:
///
/// - Reference members: they are accessed through (and `FieldType`
///   reports) the referred-to object, e.g. `FieldType` of an `int&`
///   member is `int`. `getFieldName` does not support them, though.
/// - C-style arrays as the reflected type itself (e.g. `int[3]`), whose
///   elements are its fields.
///
/// Not supported:
///
/// - Unions: rejected at compile time.
/// - Bit-field members: references cannot bind to them, so reflection
///   fails to compile.
///
/// Where the compiler provides `__builtin_structured_binding_size`
/// (Clang 21+, GCC 16+), fields are counted by it, which is cheaper to
/// compile and counts exactly what a structured binding binds. Elsewhere
/// they are counted by probing how many initializers the type accepts,
/// which additionally does not support:
///
/// - C-style array members: they are counted per element (brace
///   elision), so reflection fails to compile.
/// - Types whose fields are all inherited from a base class, unless
///   that base has a single field.
/// - Members that can be neither copied nor moved.
///
/// `tieAsTuple` and `getField` only accept lvalues, as they return
/// references into the object. `forEachField` also accepts temporaries.
///
/// For compile-time **field-name** extraction, include
/// `Zancle/Reflection/RflNames.hpp` instead. Field names live in a
/// separate header because they pull in `String/StringView` and
/// `Container/Array`, which most users of structural reflection do not
/// need.
///
////////////////////////////////////////////////////////////
