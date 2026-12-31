#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include "Zancle/Reflection/Rfl.hpp"

#include "Zancle/String/StringView.hpp"

#include "Zancle/Container/Array.hpp"

#include "Zancle/Base/IndexSequence.hpp"
#include "Zancle/Base/MakeIndexSequence.hpp"
#include "Zancle/Base/SizeT.hpp"

#include "Zancle/Trait/IsArray.hpp"
#include "Zancle/Trait/IsUnion.hpp"


namespace za::rfl::priv
{
////////////////////////////////////////////////////////////
// All field names of `T` are extracted from a single `__PRETTY_FUNCTION__`,
// shaped like:
//
//   Clang: `... Refs = <wImpl.value.f0, wImpl.value.f1, ...>]`
//   GCC:   `... Refs = {wImpl<T>.Wrap<T>::value.T::f0, wImpl<T>.Wrap<T>::value.T::f1, ...}]`
//
// On GCC the type T is rendered inline (e.g. `Members<0, int>`, `{anonymous}::Foo`
// for types in an unnamed namespace, or `f(int, int)::Foo` for types local to a
// function) so segments may contain `,`, `<`, `>`, `{`, `}`, `(`, and `)` at depth > 0.
// The parser counts `<>`, `{}`, and `()` as balanced bracket pairs and only treats
// those characters as separators or close markers at depth 0.
//
// On Clang the type and the `<...>` template arguments are elided from the NTTP printout, so
// segments are simple identifier chains -- the bracket tracking is harmless there. A field
// inherited from a base class is the exception: it is printed as `wImpl.value.Base::f0`.
//
// On both compilers, the field name therefore follows the last depth-0 `.` or `::` of its segment.
////////////////////////////////////////////////////////////
#if defined(__clang__)

inline constexpr char kOpenMarker[] = "Refs = <";

enum : char
{
    kCloseChar = '>'
};

#elif defined(__GNUC__)

inline constexpr char kOpenMarker[] = "Refs = {";

enum : char
{
    kCloseChar = '}'
};

#else

    // e.g. MSVC: its `__FUNCSIG__` omits member names, and field-reference template arguments crash it
    #define ZA_PRIV_RFL_NO_FIELD_NAMES

#endif


#ifndef ZA_PRIV_RFL_NO_FIELD_NAMES

    ////////////////////////////////////////////////////////////
    #ifdef __clang__
        #pragma clang diagnostic push
        #pragma clang diagnostic ignored "-Wundefined-var-template"
    #endif


////////////////////////////////////////////////////////////
// The single NTTP-heavy template. Carrying all field references into one
// `__PRETTY_FUNCTION__` is the whole point; downstream parsing happens in
// non-NTTP code so we do not pay mangling cost for the same pack three times.
////////////////////////////////////////////////////////////
template <auto&... Refs>
[[nodiscard]] consteval const char* getRawSignature() noexcept
{
    return __PRETTY_FUNCTION__;
}


////////////////////////////////////////////////////////////
// The parsing functions below are plain (non-template) `consteval`
// functions: they are compiled once, no matter how many types are
// reflected. Only `findFieldNameRangesOf` and `computeStoredFieldNames`
// are instantiated per type.
////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////
/// \brief Skip a character or string literal (e.g. in `Tmpl<'{'>`), returning the position past it
///
////////////////////////////////////////////////////////////
[[nodiscard]] consteval const char* skipQuoted(const char* p) noexcept
{
    const char quote = *p++;

    while (*p != quote)
        p += (*p == '\\') ? 2 : 1; // skip escaped characters, including quotes

    return p + 1;
}


////////////////////////////////////////////////////////////
/// \brief Skip a balanced `<...>`, `{...}`, or `(...)` group, returning the position past it
///
/// Quoted literals are skipped as a whole, as they may contain brackets.
///
/// Known limitation: a type local to an operator with an unmatched `<` (e.g.
/// `operator<`, `operator<<`) unbalances the count, and GCC fails to compile it.
///
////////////////////////////////////////////////////////////
[[nodiscard]] consteval const char* skipBracketed(const char* p) noexcept
{
    int depth = 0;

    do
    {
        const char c = *p;

        if (c == '\'' || c == '"')
        {
            p = skipQuoted(p);
            continue;
        }

        if (c == '<' || c == '{' || c == '(')
            ++depth;
        else if (c == '>' || c == '}' || c == ')')
            --depth;

        ++p;
    } while (depth > 0);

    return p;
}


////////////////////////////////////////////////////////////
/// \brief Position of the first segment of the reference pack in `sig`
///
////////////////////////////////////////////////////////////
[[nodiscard]] consteval const char* findFirstSegment(const char* p) noexcept
{
    while (true)
    {
        SizeT k = 0u;

        while (kOpenMarker[k] != '\0' && p[k] == kOpenMarker[k])
            ++k;

        if (kOpenMarker[k] == '\0')
            return p + k;

        ++p;
    }
}


////////////////////////////////////////////////////////////
struct NameRange
{
    const char* begin;
    const char* end;
};


////////////////////////////////////////////////////////////
/// \brief Extract the field name of the segment starting at `p`, and advance `p` to the next segment
///
/// The name starts after the rightmost depth-0 `.` or `:` (i.e. `::`).
///
////////////////////////////////////////////////////////////
[[nodiscard]] consteval NameRange parseNextName(const char*& p) noexcept
{
    const char* nameStart = p;

    while (true)
    {
        const char c = *p;

        if (c == ',' || c == kCloseChar)
            break;

        if (c == '.' || c == ':')
        {
            nameStart = ++p;
        }
        else if (c == '<' || c == '{' || c == '(')
        {
            p = skipBracketed(p);
        }
        else if (c == '\'' || c == '"')
        {
            p = skipQuoted(p);
        }
        else
        {
            ++p;
        }
    }

    const NameRange result{nameStart, p};

    if (*p == ',')
        p += 2u; // skip ", "

    return result;
}


////////////////////////////////////////////////////////////
/// \brief Locations of the `N` field names within a signature, and their total length
///
////////////////////////////////////////////////////////////
template <SizeT N>
struct FieldNameRanges
{
    NameRange ranges[N];
    SizeT     totalLength;
};


////////////////////////////////////////////////////////////
/// \brief Find the `N` field names in `sig` in a single pass
///
/// Keyed on `N` only: shared by every type with the same field count.
///
////////////////////////////////////////////////////////////
template <SizeT N>
[[nodiscard]] consteval FieldNameRanges<N> findFieldNameRanges(const char* sig) noexcept
{
    FieldNameRanges<N> result{};

    const char* p = findFirstSegment(sig);

    for (SizeT i = 0u; i < N; ++i)
    {
        result.ranges[i] = parseNextName(p);
        result.totalLength += static_cast<SizeT>(result.ranges[i].end - result.ranges[i].begin);
    }

    return result;
}


////////////////////////////////////////////////////////////
template <SizeT N, SizeT TotalChars>
struct PackedFieldNames
{
    // The branch that returns `PackedFieldNames<0, 0>` for empty aggregates is
    // discarded by `if constexpr`, but the type is still instantiated. Clamp
    // the chars array size so `Array<char, 0>` (unsupported) never appears.
    Array<char, (TotalChars == 0u ? 1u : TotalChars)> chars{};
    Array<unsigned short, N + 1u>                     offsets{};
};


////////////////////////////////////////////////////////////
/// \brief Find the field names of `T`, which must have at least one field
///
////////////////////////////////////////////////////////////
template <typename T, SizeT... Is>
[[nodiscard]] consteval auto findFieldNameRangesOf(IndexSequence<Is...>) noexcept
{
    // A constexpr lvalue tuple is required so its `.get<I>()` lvalue refs
    // are valid as `auto&` non-type template arguments.
    constexpr auto fakeTuple = tieAsTuple(getFakeObject<T>());

    return findFieldNameRanges<sizeof...(Is)>(getRawSignature<fakeTuple.template get<Is>()...>());
}


////////////////////////////////////////////////////////////
// A variable, not a `constexpr` local of `computeStoredFieldNames`: the
// initializer of such a local is evaluated once for the local itself and
// again whenever its function is, which parsed every signature twice.
////////////////////////////////////////////////////////////
template <typename T>
inline constexpr auto fieldNameRanges = findFieldNameRangesOf<T>(MakeIndexSequence<numFields<T>>{});


////////////////////////////////////////////////////////////
template <typename T>
[[nodiscard]] consteval auto computeStoredFieldNames() noexcept
{
    constexpr SizeT n = numFields<T>;

    if constexpr (n == 0u)
    {
        return PackedFieldNames<0u, 0u>{};
    }
    else
    {
        static_assert(fieldNameRanges<T>.totalLength <= 0xFF'FFu, "field names are too long");

        // Exactly sized: only the name characters are stored
        PackedFieldNames<n, fieldNameRanges<T>.totalLength> packed{};

        // Raw pointers: constant evaluation interprets every call, and
        // `Array::operator[]` would be one per character
        char*            chars   = packed.chars.data();
        unsigned short*  offsets = packed.offsets.data();
        const NameRange* range   = fieldNameRanges<T>.ranges;

        SizeT writeIdx = 0u;

        for (SizeT i = 0u; i < n; ++i, ++range)
        {
            offsets[i] = static_cast<unsigned short>(writeIdx);

            for (const char* c = range->begin; c != range->end; ++c)
                chars[writeIdx++] = *c;
        }

        offsets[n] = static_cast<unsigned short>(writeIdx);
        return packed;
    }
}


////////////////////////////////////////////////////////////
template <typename T>
inline constexpr auto storedFieldNames = computeStoredFieldNames<T>();


    ////////////////////////////////////////////////////////////
    #ifdef __clang__
        #pragma clang diagnostic pop
    #endif

#endif // ZA_PRIV_RFL_NO_FIELD_NAMES


////////////////////////////////////////////////////////////
template <SizeT>
using AlwaysStringView = StringView;

} // namespace za::rfl::priv


namespace za::rfl
{
////////////////////////////////////////////////////////////
template <typename T, SizeT I>
constexpr StringView getFieldName() noexcept
{
#ifdef ZA_PRIV_RFL_NO_FIELD_NAMES
    static_assert(sizeof(T) == 0, "field-name reflection is only supported with GCC and Clang (including clang-cl)");
    return {};
#else
    static_assert(!ZA_IS_UNION(T), "union reflection is forbidden");
    static_assert(!ZA_IS_ARRAY(T), "impossible to extract name from C-style array");
    static_assert(I < numFields<T>, "field index out of range");

    constexpr const auto& packed = priv::storedFieldNames<T>;

    return StringView{packed.chars.data() + packed.offsets[I],
                      static_cast<SizeT>(packed.offsets[I + 1u] - packed.offsets[I])};
#endif
}


////////////////////////////////////////////////////////////
template <typename T>
constexpr auto tieAsFieldNamesTuple() noexcept
{
    static_assert(!ZA_IS_UNION(T), "union reflection is forbidden");
    static_assert(!ZA_IS_ARRAY(T), "impossible to extract name from C-style array");

    return []<SizeT... Is>(IndexSequence<Is...>)
    { return priv::Tuple<priv::AlwaysStringView<Is>...>{getFieldName<T, Is>()...}; }(MakeIndexSequence<numFields<T>>{});
}

} // namespace za::rfl


#ifndef ZA_PRIV_RFL_NO_FIELD_NAMES

////////////////////////////////////////////////////////////
namespace za::rfl::priv
{
////////////////////////////////////////////////////////////
// Sanity-check on include.
struct FieldNameSelfCheck
{
    int  alpha;
    char beta;
};

static_assert(getFieldName<FieldNameSelfCheck, 0u>() == StringView{"alpha"});
static_assert(getFieldName<FieldNameSelfCheck, 1u>() == StringView{"beta"});

} // namespace za::rfl::priv

#endif // ZA_PRIV_RFL_NO_FIELD_NAMES


////////////////////////////////////////////////////////////
/// \file
///
/// \brief Compile-time field-name extraction for aggregate types
///
/// Adds `getFieldName<T, I>()` and `tieAsFieldNamesTuple<T>()` to the
/// `za::rfl` core (see `Zancle/Reflection/Rfl.hpp`). Field names are
/// recovered by parsing the compiler's `__PRETTY_FUNCTION__` of a
/// single NTTP-heavy template, with results memoized per type.
///
/// Supports the same types as the core, except:
///
/// - Types with reference members fail to compile: extracting names
///   requires constant references to the fields of a never-created
///   object, and a reference member has nothing to refer to.
/// - C-style arrays as the reflected type are rejected, as their
///   elements have no names.
///
/// Only supported with GCC and Clang (including clang-cl): elsewhere (e.g.
/// MSVC), this header compiles, but using its functions does not.
///
////////////////////////////////////////////////////////////
