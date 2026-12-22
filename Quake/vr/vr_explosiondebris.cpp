#include "vr_seat_observations.hpp"
#include "vr_world_probes.hpp"
// The client's: the chunks are entities, drawn and interpolated as any; their fire trail is drawn each frame from where
// the chunk was drawn last to where it is drawn now (VR_ExplosionDebrisTrail from CL_RelinkEntities: its trailorg), the
// nearest ones glow (vr_explosion_debris_lights). How hot one is comes from its age and the life settings' middle (the
// client doesn't know its life), and from its alpha once it fades.
//
// A future option (not done; PERF_DECISIONS.md item 3): a separate, client-only Box3D world for purely visual physics
// (these chunks, spent shell casings, sparks, small gore), built from cl.worldmodel (in single player its mesh shared
// read-only with the server world's, which builds the same one), with kinematic proxies for the brush entities (doors,
// lifts: their client entities' interpolated places) and for the server's props near the view. Effects there need no
// networking at all (no entity slots, no datagram bytes, no cap in multiplayer) and behave the same in single player
// and multiplayer; the price is a second broadphase and step on the client, and props that don't feel them (one-way).

#include "vr_explosiondebris_detail.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_seat.hpp"
#include "vr_svstatus.hpp"
#include "vr_explosiondebris.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "q_items.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_engine_render.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_e.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_particle.hpp"
#include "vr_lighting.hpp"
#include "vr_mem.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_particles.hpp"
#include "vr_units.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"
#include "vr_api_proto.h"

namespace qvr::explosiondebris
{
namespace
{
constexpr int lightKey = -19000;
// ---------------------------------------------------------------------------------------------------------------------
// The client's view of them

struct Seen
{
    double born{-1.0}; // when it was first drawn
    int    pass{-100}; // the last relink pass it was drawn in
};

struct Glow
{
    glm::vec3 pos{0.f};
    float     heat{0.f};
};

struct Client
{
    static constexpr int seatInlineBytes = 4200; // fixed pool, no impact-time allocation
    za::Vector<Seen>     seen;                   // by entity number
    int                  pass{0};
    int                  passFrame{-1}; // host_framecount of the pass
    Glow                 glows[capacity];
    int                  glowCount{0};
    int                  drawn{0}; // chunks drawn in the last pass
    int                  lastFrame{-1};
    int                  trailSamples{0}, lights{0};
};
seat::PerSeat<Client, seat::Lifetime::Client, seat::Replication::Local> bySeat{"explosion debris"};

// How long the chunk has left (s), from its age (the client doesn't know its life: the settings' middle) and its alpha
// once it fades (its last fadeMost seconds: alpha 1 at their start).
[[nodiscard]] float remainingOf(float age, byte alpha)
{
    if (alpha != ENTALPHA_DEFAULT)
    {
        return ENTALPHA_DECODE(alpha) * fadeMost;
    }
    return za::max(0.5f * (lifeMin() + lifeMax()) - age, fadeMost); // (not fading yet: at least the fade)
}

void lights(Client& c, const SeatCtx& ctx)
{
    // Remove last frame's glows before choosing the nearest ones: disabling/reducing the budget takes effect now.
    for (dlight_t& dl : cl_dlights)
    {
        if (dl.key <= lightKey && dl.key > lightKey - capacity)
        {
            dl.radius = 0.f;
            dl.die    = 0.f;
        }
    }
    c.lights = 0;
    bool            chosen[capacity]{};
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const int       count  = static_cast<int>(za::clamp(vr_explosion_debris_lights.value, 0.f, 16.f));
    const float     radius = za::clamp(vr_explosion_debris_light_radius.value, 0.f, 200.f) * units::worldScale();
    if (radius <= 0.f)
    {
        return;
    }
    for (int n = 0; n < count; ++n)
    {
        int   nearest  = -1;
        float distance = 1e30f;
        for (int i = 0; i < c.glowCount; ++i)
        {
            if (chosen[i])
            {
                continue;
            }
            const glm::vec3 delta = c.glows[i].pos - eye;
            const float     d     = glm::dot(delta, delta);
            if (d < distance)
            {
                distance = d;
                nearest  = i;
            }
        }
        if (nearest < 0)
        {
            break;
        }
        chosen[nearest] = true;
        const Glow& g   = c.glows[nearest];
        dlight_t*   dl  = CL_AllocDlight(lightKey - nearest);
        for (int k = 0; k < 3; ++k)
        {
            dl->origin[k] = g.pos[k];
        }
        dl->radius   = radius * g.heat;
        dl->die      = ctx.client().time + 0.05;
        dl->color[0] = 1.f;
        dl->color[1] = vr_colored_lights.value ? 0.35f : 1.f;
        dl->color[2] = vr_colored_lights.value ? 0.05f : 1.f;
        lighting::dlightLook(dl, 0.f, 0.f);
        lighting::dlightNoShadow(dl);
        ++c.lights;
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// Commands

void stats_f()
{
    const auto  ctx = seat::currentCtx({});
    const auto& c   = bySeat.get(ctx);
    qvr::seatobs::fixture().world.chunks.report(c.drawn,
                                                c.trailSamples,
                                                c.lights,
                                                ctx.client().stats[STAT_HEALTH],
                                                particles::largeExplosionCount());
}

void explosiondebrisTest_f()
{
    const auto ctx = seat::currentCtx({});
    if (!ctx.hasWorld())
    {
        return;
    }
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "clear"))
    {
        qvr::seatobs::fixture().world.chunks.clear();
        clear();
        return;
    }
    vec3_t forward, right, up;
    AngleVectors(r_refdef.viewangles, forward, right, up);
    vec3_t pos;
    for (int k = 0; k < 3; ++k)
    {
        pos[k] = r_refdef.vieworg[k] + forward[k] * 64.f;
    }
    Con_DPrintf("explosiondebris test: at %.1f %.1f %.1f, flags=%u enabled=%.0f\n",
                pos[0],
                pos[1],
                pos[2],
                ctx.client().protocolflags,
                vr_explosion_debris.value);
    // The explosion as the client draws it (no blast, no message), and the server's chunks (a listen server's).
    const char* kind = Cmd_Argc() > 1 ? Cmd_Argv(1) : "normal";
    if (!ZA_STRCMP(kind, "colored"))
    {
        R_ParticleExplosion2(pos, 229, 8);
    }
    else if (!ZA_STRCMP(kind, "tar"))
    {
        R_BlobExplosion(pos);
    }
    else if (!ZA_STRCMP(kind, "preset"))
    {
        particles::spawn({pos[0], pos[1], pos[2]}, glm::vec3{0.f}, particles::Preset::Explosion, 1);
    }
    else
    {
        R_ParticleExplosion(pos);
    }
    if (svstatus::local().active)
    {
        qvr::seatobs::fixture().world.chunks.launch({pos[0], pos[1], pos[2]});
    }
    else
    {
        Con_DPrintf("explosiondebris test: chunks are the server's (none on a remote one's client)\n");
    }
}
} // namespace

// ---------------------------------------------------------------------------------------------------------------------
// The client's

int liveCount()
{
    return bySeat.get(seat::currentCtx({})).drawn;
}

void frame()
{
    const auto ctx = seat::currentCtx({});
    Client&    c   = bySeat.get(ctx);
    if (c.lastFrame == host_framecount)
    {
        return;
    }
    c.lastFrame = host_framecount;
    if (c.passFrame != host_framecount)
    {
        c.glowCount = 0; // (no chunk drawn this frame)
        c.drawn     = 0;
    }
    lights(c, ctx);
}

void prepare()
{
    (void)Mod_ForName(modelName, false);
}

void clear()
{
    Client& c = bySeat.get(seat::currentCtx({}));
    c.seen.clear();
    c.glowCount    = 0;
    c.drawn        = 0;
    c.lastFrame    = -1;
    c.passFrame    = -1;
    c.trailSamples = c.lights = 0;
    for (dlight_t& dl : cl_dlights)
    {
        if (dl.key <= lightKey && dl.key > lightKey - capacity)
        {
            dl.radius = 0.f;
            dl.die    = 0.f;
        }
    }
}

void registerCommands()
{
    Cmd_AddCommand("vr_explosion_debris_test", explosiondebrisTest_f);
    Cmd_AddCommand("vr_explosion_debris_stats", stats_f);
}
} // namespace qvr::explosiondebris

// CL_RelinkEntities, each entity drawn without a trail of Quake's (before its trailorg is set to where it is now): an
// explosion's chunk draws its fire trail from where it was drawn last, and is a glow to choose from (frame: lights).
extern "C" void VR_ExplosionDebrisTrail(int num)
{
    using namespace qvr;
    using namespace qvr::explosiondebris;
    const auto ctx = seat::currentCtx({});
    if (num <= 0 || num >= ctx.client().num_entities)
        return;
    const entity_t* e = &ctx.entities()[num];
    if (!e->model || !modelmeta::is(e->model, modelmeta::Id::VrExplosionDebris))
    {
        return;
    }
    Client& c = bySeat.get(ctx);
    if (c.passFrame != host_framecount)
    {
        c.passFrame = host_framecount;
        c.pass++;
        c.glowCount = 0;
        c.drawn     = 0;
    }
    if (num >= static_cast<int>(c.seen.size()))
    {
        c.seen.resize(static_cast<za::SizeT>(num) + 64);
    }
    Seen& s = c.seen[static_cast<za::SizeT>(num)];
    if (s.pass < c.pass - 1)
    {
        s.born = ctx.client().time; // not drawn in the last pass: a new chunk (an entity slot is reused only half a second after)
    }
    s.pass = c.pass;
    c.drawn++;
    const float     age       = static_cast<float>(ctx.client().time - s.born);
    const float     remaining = remainingOf(age, e->alpha);
    const glm::vec3 from{e->trailorg[0], e->trailorg[1], e->trailorg[2]}, to{e->origin[0], e->origin[1], e->origin[2]};
    if (c.glowCount < capacity)
    {
        c.glows[c.glowCount++] = Glow{to, za::clamp(remaining / za::min(1.5f, age + remaining), 0.f, 1.f)};
    }
    if (glm::length(to - from) > 0.01f && vr_explosion_debris_trail.value > 0.f && vr_particles.value &&
        r_particles.value && seat::sharedFxFirst(seat::SharedFx::DebrisTrails, num))
    {
        const float extent = za::max(e->model->maxs[0] - e->model->mins[0],
                                     e->model->maxs[1] - e->model->mins[1],
                                     e->model->maxs[2] - e->model->mins[2],
                                     1.f);
        const float size   = extent * static_cast<float>(e->scale) / ENTSCALE_DEFAULT;
        particles::explosionDebrisTrail(from, to, size, za::clamp(remaining / za::max(age + remaining, 0.1f), 0.f, 1.f));
        ++c.trailSamples;
    }
}
