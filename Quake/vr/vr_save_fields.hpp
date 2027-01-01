// Walk both directions in declaration order. Exact reference overloads
// prevent conversions (e.g. a pointer silently becoming a boolean).
#pragma once
#include "vr_savefx.hpp"
#include "vr_signed_index.hpp"
#include "Zancle/Base/IsFiniteBits.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Reflection/Rfl.hpp"
#include "Zancle/Trait/IsTriviallyCopyable.hpp"
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>

// The layouts' fingerprints need the fields' names, which Clang reads at compile time from version 19 on. The Quest's
// NDK has 18: there the sizes alone are worked out, and the PC's build, of the same records, checks the fingerprints.
#if defined(__clang__) && __clang_major__ < 19
    #define QVR_SAVE_FINGERPRINTS 0
#else
    #define QVR_SAVE_FINGERPRINTS 1
    #include "Zancle/Reflection/RflNames.hpp"
#endif

namespace qvr::savefx
{
// Run the writer at compile time. Conditional records include every optional
// payload when measuring, regardless of their default runtime state.
struct MaxBytes
{
    int size{};
    // FNV-1a over the ordered names and encoding tags. Only used at compile
    // time. A field swap can leave the byte budget exactly the same.
    za::U64 fingerprint{14695981039346656037ull};

    constexpr void tag(char c)
    {
        fingerprint = (fingerprint ^ static_cast<za::U8>(c)) * 1099511628211ull;
    }

    constexpr void u8(za::U8)
    {
        tag('b');
        ++size;
    }
    constexpr void u32(za::U32)
    {
        tag('u');
        size += 4;
    }
    constexpr void i32(int)
    {
        tag('i');
        size += 4;
    }
    constexpr void f32(float)
    {
        tag('f');
        size += 4;
    }
};

constexpr void fields(auto& w, bool& v)
{
    w.u8(v);
}
constexpr void fields(auto& w, int& v)
{
    w.i32(v);
}
constexpr void fields(auto& w, za::U32& v)
{
    w.u32(v);
}
constexpr void fields(auto& w, float& v)
{
    w.f32(v);
}
// The signed indices (hand or lean direction) use zero for -1.
constexpr void fields(auto& w, SignedIndex& v)
{
    if constexpr (__is_same(decltype(w), MaxBytes&))
        w.tag('s');
    w.u8(static_cast<za::U8>(v + 1));
}

inline void fields(Reader& r, bool& v)
{
    const auto b = r.u8();
    r.ok &= b <= 1;
    v = b != 0;
}
inline void fields(Reader& r, int& v)
{
    v = r.i32();
}
inline void fields(Reader& r, za::U32& v)
{
    v = r.u32();
}
inline void fields(Reader& r, float& v)
{
    v = r.f32();
    r.ok &= ZA_ISFINITE_BITS(v);
}
inline void fields(Reader& r, SignedIndex& v)
{
    const int index = r.u8() - 1;
    r.ok &= index <= 1;
    v = index;
}

template <class Stream, class T>
constexpr void fields(Stream& io, T& value);

template <class Stream, class T, za::SizeT N>
constexpr void fields(Stream& io, za::Array<T, N>& items)
{
    if constexpr (__is_same(Stream, MaxBytes))
        io.tag('[');
    for (auto& item : items)
        fields(io, item);
    if constexpr (__is_same(Stream, MaxBytes))
        io.tag(']');
}

template <class Stream, class T>
constexpr void fields(Stream& io, T& value)
{
    if constexpr (__is_same(T, glm::vec3) || __is_same(T, glm::quat))
    {
        if constexpr (__is_same(Stream, MaxBytes))
            io.tag(__is_same(T, glm::vec3) ? 'v' : 'q');
        for (int i = 0; i < value.length(); ++i)
            if constexpr (__is_same(Stream, MaxBytes))
                io.f32(0.f); // GLM quaternion indexing is not constexpr.
            else
                fields(io, value[i]);
    }
    else if constexpr (__is_enum(T))
    {
        static_assert(__is_same(__underlying_type(T), za::U8));
        if constexpr (__is_same(Stream, MaxBytes))
            io.tag('e');
        if constexpr (__is_same(Stream, Reader))
            value = static_cast<T>(io.u8());
        else
            io.u8(static_cast<za::U8>(value));
    }
    else if constexpr (__is_aggregate(T) && __is_class(T) && ZA_IS_TRIVIALLY_COPYABLE(T))
    {
        static_assert(za::rfl::numFields<T> > 0);
        if constexpr (__is_same(Stream, MaxBytes))
        {
            io.tag('{');
#if QVR_SAVE_FINGERPRINTS
            za::rfl::tieAsFieldNamesTuple<T>().forEach([&](za::StringView name)
            {
                for (char c : name)
                    io.tag(c);
                io.tag(0);
            });
#endif
        }
        za::rfl::forEachField(value, [&](auto& member) { fields(io, member); });
        if constexpr (__is_same(Stream, MaxBytes))
            io.tag('}');
    }
    else
        static_assert(sizeof(T) == 0, "Unsupported save field. Store a value or move it to transient state.");
}

template <class T>
consteval MaxBytes layout()
{
    T        record{};
    MaxBytes count;
    fields(count, record);
    return count;
}

// Review the version and migration path before accepting a new fingerprint.
template <class T, za::U64 Expected>
consteval int checkedBytes()
{
    constexpr auto actual = layout<T>();
#if QVR_SAVE_FINGERPRINTS
    static_assert(actual.fingerprint == Expected, "Saved layout changed. Check format compatibility and version.");
#endif
    return actual.size;
}

// A const source only needs a copy for the duration of the write.
template <class T>
void fields(Writer& w, const T& source)
{
    T copy = source;
    fields(w, copy);
}
} // namespace qvr::savefx
