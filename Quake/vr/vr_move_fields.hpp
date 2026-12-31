// Check each leaf against the addresses consumed by each move codec.
// Vectors and rotations travel as units. Visit za::Array elements directly
// so even the fallback reflection path sees nested arrays one member at a time.
#pragma once
#include "vr_move.hpp"
#include "Zancle/Reflection/Rfl.hpp"

namespace qvr::movefields
{
struct Coverage
{
    const void* seen[768]{};
    int         count{};

    constexpr void touch(const auto& leaf)
    {
        seen[count++] = &leaf;
    }

    // A raw array could compare equal to its first element by address.
    // Use za::Array for move members so every element is checked.
    template <class T, za::SizeT N>
    constexpr bool complete(const T (&)[N]) const = delete;

    template <class T>
    constexpr bool complete(const T& value) const
    {
        if constexpr (__is_class(T) && !__is_same(T, glm::vec3) && !__is_same(T, glm::quat))
        {
            static_assert(__is_aggregate(T) && za::rfl::numFields<T> > 0);
            bool ok = true;
            za::rfl::forEachField(value, [&](const auto& member) { ok &= complete(member); });
            return ok;
        }
        else
        {
            for (int i = 0; i < count; ++i)
                if (seen[i] == &value)
                    return true;
            return false;
        }
    }
    template <class T, za::SizeT N>
    constexpr bool complete(const za::Array<T, N>& array) const
    {
        for (const auto& item : array)
            if (!complete(item))
                return false;
        return true;
    }
};

// A fully populated move exercises every optional branch which sends fields.
// The bot-only solved hand is a strict subset of the normally drawn hand.
constexpr void populate(VrMove& m)
{
    m.kick.flags       = VrKick::active | VrKick::posed;
    m.legs.shown       = (1 << (2 * VrLegs::parts)) - 1;
    m.lampLit          = true;
    m.body.valid       = true;
    m.body.action.kind = bodyaction::Kick;
    m.holsters.valid   = true;
    m.holsters.weapons = (1 << VrDrawnHolsters::count) - 1;
    m.gear.shown       = (1 << VrDrawnGear::count) - 1;
    m.lamp.flags       = VrDrawnLamp::placedBit | VrDrawnLamp::litBit | VrDrawnLamp::lighterBit;
    for (auto& h : m.drawn)
        h.flags = VrDrawnHand::handBit | VrDrawnHand::weaponBit;
}
} // namespace qvr::movefields
