#include "vr_carve_view.hpp"
#include "q_types.h"
#include "common.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include <glm/geometric.hpp>
#include "vr_drillfx.hpp"
#include "vr_rubble.hpp"
#include "vr_random.hpp"
#include "vr_carveperf.hpp"
#include "Zancle/Math/Cbrt.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_geomod.hpp"
namespace qvr::carveview
{
void replicaBrushesImpl(See see)
{
    for (int e = 1; e < cl.num_entities; ++e)
    {
        const entity_t& ent = cl_entities[e];
        if (ent.model)
        {
            see(ent.model->name, ent.origin, ent.angles, ent.frame, ent.alpha, false);
        }
    }
    for (int s = 0; s < cl.num_statics; ++s)
    {
        const entity_t& ent = cl_static_entities[s];
        if (ent.model)
        {
            see(ent.model->name, ent.origin, ent.angles, ent.frame, ent.alpha, true);
        }
    }
}
int lightAt(const qmodel_t* world, float* at)
{
    lightcache_t cache{};
    return cl.worldmodel == world ? R_LightPoint(at, 0.f, &cache) : -1;
}

constexpr int islandChunks = 12; // carveislands: the most debris chunks a cut's islands throw
// carveislands: the taken islands' pieces as debris (the client's own, as a crater's rubble: vr_rubble.cpp's chunks
// of each piece's texture and size, falling from where it hung, pushed a little away from the hole at `from`); an
// island under vr_geomod_island_small just goes. `bits` emptied.
void throwIslandsImpl(za::Vector<IslandBit>& bits, const glm::dvec3& from, za::U32 seed)
{
    const float small  = static_cast<float>(vr_geomod_island_small.value);
    int         thrown = 0;
    for (const IslandBit& b : bits)
    {
        if (b.islandVolume < small || b.volume < 1.f || thrown >= islandChunks)
        {
            continue;
        }
        za::U32         s    = (seed += 0x9E3779B9u) | 1u;
        const glm::vec3 away = b.at - glm::vec3{from};
        const float     len  = glm::length(away);
        const glm::vec3 vel  = (len > 1e-3f ? away / len : glm::vec3{0.f}) * vrand::xorshiftRange(s, 10.f, 40.f) +
                               glm::vec3{vrand::xorshiftRange(s, -12.f, 12.f),
                                         vrand::xorshiftRange(s, -12.f, 12.f),
                                         vrand::xorshiftRange(s, 0.f, 20.f)};
        // (a chunk is a block of 8 units at size 1)
        rubble::fling(b.texture, b.at, vel, za::clamp(za::cbrt(b.volume) / 8.f, 0.12f, 3.f), s);
        ++thrown;
    }
    bits.clear();
}

void boreImpl(const glm::vec3& centre, const glm::vec3& normal, float radius, const char* texture, za::U32 seed)
{
    if (cls.state == ca_connected && !cls.demoplayback)
        drillfx::carved(centre, normal, radius, texture, seed);
}
void rubbleFxImpl(za::Vector<IslandBit>& bits,
                  const glm::dvec3&      centre,
                  const glm::dvec3&      normal,
                  double                 radius,
                  za::U32                seed,
                  const char*            texture,
                  double                 standOff)
{
    if (cls.state != ca_connected || cls.demoplayback)
    {
        bits.clear();
        return;
    }
    {
        QVR_CARVE_PERF(Rubble);
        throwIslands(bits, centre, seed);
    }
    if (texture[0] && vr_geomod_rubble.value != 0.f)
    {
        const auto size  = static_cast<float>(radius);
        const int  count = rubble::countFor(texture, size);
        QVR_CARVE_PERF(Rubble);
        rubble::spawn(texture, glm::vec3{centre - normal * (radius * standOff)}, glm::vec3{normal}, size, count, seed);
    }
}
} // namespace qvr::carveview
