#include "vr_cheats.hpp"
#include "q_items.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "glquake.h"
#include "vr_decals.hpp"
#include "vr_wounds.hpp"
#include "vr_bodyblood.hpp"
#include "vr_particles.hpp"
#include "vr_explosiondebris.hpp"
#include "vr_shells.hpp"
#include "vr_rubble.hpp"
#include "vr_autopump.hpp"
#include "vr_smoulder.hpp"
#include "vr_fireparticles.hpp"
#include "vr_flamewobble.hpp"
#include "vr_weaponfx.hpp"
#include "vr_shock.hpp"
#include "Zancle/Base/Memset.hpp"

#include "vr_cheats_scene.hpp"
#include "vr_seat_dispatch.hpp"
namespace qvr::cheats
{
// The client's parts: cleared, or counted.
void clientPartsImpl(int bits, bool clear)
{
    if (cls.state == ca_dedicated)
    {
        return;
    }
    if (!clear)
    {
        Con_Printf("scene (client): decals %d, wound masks %d, particles %d, casings %d, explosion debris %d\n",
                   decals::liveCount(),
                   wounds::liveCount(),
                   particles::liveCount(),
                   shells::liveCount(),
                   explosiondebris::liveCount());
        return;
    }
    if (bits & Decals)
    {
        decals::clear(); // (and the gore's drips, runs and pools: gore::clear)
    }
    if (bits & Wounds)
    {
        wounds::clear(); // every model's mask, the blood on your hands and gear
        bodyblood::clear();
    }
    if (bits & Fires)
    {
        smoulder::clear();
        fireparticles::clear();
        flamewobble::clear();
    }
    if (bits & Effects)
    {
        particles::clear();
        R_ClearParticles();
        explosiondebris::clear();
        explosiondebris::serverClear(); // (the server's chunks: a listen server's)
        shells::clear();
        rubble::clear();
        autopump::clear();
        smoulder::clear();
        fireparticles::clear();
        flamewobble::clear();
        weaponfx::clear();
        shock::clear();
        ZA_MEMSET(cl_dlights, 0, sizeof(cl_dlights));
    }
    if (!(bits & (Decals | Wounds | Effects | Fires)))
    {
        return;
    }
    Con_Printf("scene (client): cleared%s%s%s%s\n",
               bits & Decals ? " decals" : "",
               bits & Wounds ? " wounds" : "",
               bits & Effects ? " effects" : "",
               bits & Fires ? " smoke" : "");
}

const char* stateLine()
{
    if (cls.state != ca_connected)
    {
        return "Not in a game.";
    }

    const auto   ctx   = seat::currentCtx({});
    const Status mode  = hostedStatus(ctx.index());
    const int    items = ctx.client().items;
    const char*  on    = va("%s%s%s%s%s%s%s%s",
                            mode.god ? ", God" : "",
                            mode.noclip ? ", Noclip" : "",
                            mode.notarget ? ", Notarget" : "",
                            mode.fly ? ", Fly" : "",
                            items & IT_QUAD ? ", Quad" : "",
                            items & IT_INVULNERABILITY ? ", Pentagram" : "",
                            items & IT_INVISIBILITY ? ", Ring" : "",
                            items & IT_SUIT ? ", Biosuit" : "");
    return on[0] ? va("On: %s", on + 2) : "No cheats on.";
}

} // namespace qvr::cheats
