// The runtime owner consists of exactly two groups. Gameplay keeps direct
// member access. Only the persistent base is a save record.
#pragma once

namespace qvr::player
{
template <class Persistent, class Transient>
struct State final : Persistent, Transient
{
    [[nodiscard]] Persistent& persistent()
    {
        return *this;
    }
    [[nodiscard]] const Persistent& persistent() const
    {
        return *this;
    }
};
} // namespace qvr::player
