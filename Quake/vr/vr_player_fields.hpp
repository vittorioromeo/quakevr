// Walk both directions in declaration order. Exact reference overloads
// prevent conversions (e.g. a pointer silently becoming a boolean).
#pragma once
#include "vr_savefx.hpp"
#include "Zancle/Base/IsFiniteBits.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Reflection/Rfl.hpp"
#include "Zancle/Trait/IsTriviallyCopyable.hpp"
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::player
{
inline void fields(savefx::Writer& w, bool& v)
{
    w.u8(v);
}
inline void fields(savefx::Writer& w, int& v)
{
    w.i32(v);
}
inline void fields(savefx::Writer& w, float& v)
{
    w.f32(v);
}
// The signed indices (hand or lean direction) use zero for -1.
inline void fields(savefx::Writer& w, za::I8& v)
{
    w.u8(static_cast<za::U8>(v + 1));
}

inline void fields(savefx::Reader& r, bool& v)
{
    const auto b = r.u8();
    r.ok &= b <= 1;
    v = b != 0;
}
inline void fields(savefx::Reader& r, int& v)
{
    v = r.i32();
}
inline void fields(savefx::Reader& r, float& v)
{
    v = r.f32();
    r.ok &= ZA_ISFINITE_BITS(v);
}
inline void fields(savefx::Reader& r, za::I8& v)
{
    const int index = r.u8() - 1;
    r.ok &= index <= 1;
    v = static_cast<za::I8>(index);
}

template <class Stream, class T>
void fields(Stream& io, T& value);

template <class Stream, class T, za::SizeT N>
void fields(Stream& io, za::Array<T, N>& items)
{
    for (auto& item : items)
        fields(io, item);
}

template <class Stream, class T>
void fields(Stream& io, T& value)
{
    if constexpr (__is_same(T, glm::vec3) || __is_same(T, glm::quat))
    {
        for (int i = 0; i < value.length(); ++i)
            fields(io, value[i]);
    }
    else if constexpr (__is_enum(T))
    {
        static_assert(__is_same(__underlying_type(T), za::U8));
        if constexpr (__is_same(Stream, savefx::Reader))
            value = static_cast<T>(io.u8());
        else
            io.u8(static_cast<za::U8>(value));
    }
    else if constexpr (__is_aggregate(T) && __is_class(T) && ZA_IS_TRIVIALLY_COPYABLE(T))
    {
        static_assert(za::rfl::numFields<T> > 0);
        za::rfl::forEachField(value, [&](auto& member) { fields(io, member); });
    }
    else
        static_assert(sizeof(T) == 0, "Unsupported persistent player field. Store a value or move it to transient state.");
}
} // namespace qvr::player
