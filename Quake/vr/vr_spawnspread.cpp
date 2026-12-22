// vr_spawnspread.cpp -- spawnspread (docs/vr-port/archive/ROUND28.md): two living players in each other pass through each
// other until they are apart, in deathmatch too (player11: with a bot in his box each of his moves was undone, tiny hops,
// till one died). A player arriving where another stands and no place beside him is
// free (a closet; Quake/game/vr_spawnplace.cpp finds the places) arrives in him: nobody is telefragged, and without
// this both would stand stuck in each other. SV_ClipToLinks asks for a move of one's body (never a shot: point blank,
// its muzzle in the other's box, it hits him as ever) that starts inside the
// other's box (trace.startsolid, with the boxes the clip used); once apart they meet as ever. Only of a body in the
// other where it stands: a monster's step (SV_movestep: walkmove, a bot's too) is no sweep but a trace down at the place
// it asks for, which "starts inside" whoever stands there, and it would have been let into them. (Or `beyond`: of the
// half of a body in a teleporter's gate that is out of the other one: whoever walks up there doesn't meet it.)

#include "q_types.h"
#include "edict.h"
#include "server.h"
#include "vr_api_phys.h"
#include "vr_progs.hpp"

namespace
{
constexpr float gap = 0.02f; // two bodies that meet stop DIST_EPSILON (0.03125) apart: not in each other

// The two bodies' boxes, as their moves meet each other, in each other where they stand.
[[nodiscard]] bool inEachOther(edict_t* mover, edict_t* touch)
{
    vec3_t lo, hi, touchLo, touchHi;
    if (!VR_HullEntBox(mover, mover->v.mins, mover->v.maxs, lo, hi))
    {
        VectorCopy(mover->v.mins, lo);
        VectorCopy(mover->v.maxs, hi);
    }
    if (!VR_HullTouchBox(touch, mover, touchLo, touchHi))
    {
        VectorCopy(touch->v.mins, touchLo);
        VectorCopy(touch->v.maxs, touchHi);
    }
    for (int i = 0; i < 3; i++)
    {
        const float off = touch->v.origin[i] - mover->v.origin[i];
        if (lo[i] > off + touchHi[i] + gap || off + touchLo[i] > hi[i] + gap)
        {
            return false;
        }
    }
    return true;
}
} // namespace

extern "C" int VR_PlayersLetOut(edict_t* mover, edict_t* touch, int beyond)
{
    using qvr::progs::clientSlot;
    return mover != touch && clientSlot(mover) >= 0 && clientSlot(touch) >= 0 && mover->v.health > 0.f &&
                   touch->v.health > 0.f && (beyond || inEachOther(mover, touch))
               ? 1
               : 0;
}
