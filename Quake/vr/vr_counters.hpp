// Diagnostic totals whose fields are all additive. Keep peaks and gauges separate.
#pragma once
#include "Zancle/Reflection/Rfl.hpp"

namespace qvr
{
template <class T>
constexpr void addCounters(T& total, const T& sample)
{
    [&]<za::SizeT... I>(za::IndexSequence<I...>)
    {
        static_assert(((__is_same(za::rfl::FieldType<I, T>, int) || __is_same(za::rfl::FieldType<I, T>, double)) && ...));
        ((za::rfl::getField<I>(total) += za::rfl::getField<I>(sample)), ...);
    }(za::MakeIndexSequence<za::rfl::numFields<T>>{});
}
} // namespace qvr
