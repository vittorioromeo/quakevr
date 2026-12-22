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
#include "vr_menu_server.hpp"
#include "vr_protocol.hpp"
#include "vr_map_authority.h"
#include "Zancle/Base/Strcmp.hpp"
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
        shells::clear();
        rubble::clear();
        autopump::clear();
        smoulder::clear();
        fireparticles::clear();
        flamewobble::clear();
        weaponfx::clear();
        shock::clear();
        seat::forEachLocalSeat(shock::clearOwn);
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

// A listen player reads its own edict immediately. Each remote seat receives
// its own movement and cheat bits through the existing stat delta.
static int playerFlags(const SeatCtx& ctx)
{
    return VR_HostsWorld() ? menuserver::local().playerBits(ctx.index()) : ctx.client().stats[protocol::STAT_QVR_MOVESTATE];
}

static SeatCtx currentView()
{
    return seat::currentCtx({});
}

bool noclip(const SeatCtx& ctx)
{
    return (playerFlags(ctx) & protocol::moveStateNoclip) != 0;
}
bool enabled(const char* command)
{
    if (!command)
        return false;
    const int flags = playerFlags(currentView());
    if (!ZA_STRCMP(command, "god"))
        return (flags & protocol::moveStateGod) != 0;
    if (!ZA_STRCMP(command, "noclip"))
        return (flags & protocol::moveStateNoclip) != 0;
    if (!ZA_STRCMP(command, "notarget"))
        return (flags & protocol::moveStateNotarget) != 0;
    if (!ZA_STRCMP(command, "infstamina"))
        return (flags & protocol::moveStateStamina) != 0;
    if (!ZA_STRCMP(command, "fly"))
        return (flags & protocol::moveStateFly) != 0;
    return false;
}
const char* stateLine()
{
    if (cls.state != ca_connected)
    {
        return "Not in a game.";
    }

    const auto  ctx   = currentView();
    const int   flags = playerFlags(ctx), items = ctx.client().items;
    const char* on = va("%s%s%s%s%s%s%s%s%s",
                        flags & protocol::moveStateGod ? ", God" : "",
                        flags & protocol::moveStateStamina ? ", Infinite Stamina" : "",
                        flags & protocol::moveStateNoclip ? ", Noclip" : "",
                        flags & protocol::moveStateNotarget ? ", Notarget" : "",
                        flags & protocol::moveStateFly ? ", Fly" : "",
                        items & IT_QUAD ? ", Quad" : "",
                        items & IT_INVULNERABILITY ? ", Pentagram" : "",
                        items & IT_INVISIBILITY ? ", Ring" : "",
                        items & IT_SUIT ? ", Biosuit" : "");
    return on[0] ? va("On: %s", on + 2) : "No cheats on.";
}

} // namespace qvr::cheats

extern "C" qboolean CL_NoclipActive()
{
    return qvr::cheats::noclip(qvr::cheats::currentView());
}
