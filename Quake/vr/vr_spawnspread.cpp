// vr_spawnspread.cpp -- spawnspread (docs/vr-port/ROUND28.md): two living players in each other pass through each
// other until they are apart, in deathmatch too (player11: with a bot in his box each of his moves was undone, tiny hops,
// till one died). A player arriving where another stands and no place beside him is
// free (a closet; Quake/game/vr_spawnplace.cpp finds the places) arrives in him: nobody is telefragged, and without
// this both would stand stuck in each other. SV_ClipToLinks asks for a move of one's body (never a shot: point blank,
// its muzzle in the other's box, it hits him as ever) that starts inside the
// other's box (trace.startsolid, with the boxes the clip used); once apart they meet as ever.

#include "q_types.h"
#include "progs.h"
#include "server.h"
#include "vr_api_phys.h"
#include "vr_progs.hpp"

extern "C" int VR_PlayersLetOut(edict_t* mover, edict_t* touch)
{
    using qvr::progs::clientSlot;
    return mover != touch && clientSlot(mover) >= 0 && clientSlot(touch) >= 0 && mover->v.health > 0.f && touch->v.health > 0.f
               ? 1
               : 0;
}
