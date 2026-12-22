// vr_prefcvar.hpp -- a per-player preference's cvar (vr_cvars.inc's QVR_PREF; the list sent: vr_prefs_wire.hpp): how a
// player holds, reloads, grabs, moves. It holds what this game's player chose, so its value has no bare read (`.value`
// doesn't compile): the server asks for the player it judges, the client says that it means its own.
#pragma once

#include "cvar_type.h"

namespace qvr
{

struct PrefCvar : cvar_t
{
    // What the player of the seat drawn or felt now chose. Server code judging a player: clientprefs::of (pref, player).
    [[nodiscard]] float ofThisSeat() const
    {
        return cvar_t::value;
    }

private:
    using cvar_t::value;
};

template <bool Pref>
struct CvarKind
{
    using Type = cvar_t;
};
template <>
struct CvarKind<true>
{
    using Type = PrefCvar;
};

} // namespace qvr
