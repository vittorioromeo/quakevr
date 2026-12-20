#include "vr_modelmetadata.hpp"
#include "vr_fireparticles.hpp"
#include "vr_flamewobble.hpp"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "vr_engine_render.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "tunables/vr_tunables_misc_f.hpp"
#include "vr_mem.hpp"
#include "vr_particles.hpp"
#include "vr_held.hpp"
#include "vr_geom.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "vr_api_core.h"

namespace qvr::fireparticles
{
namespace
{
struct Clock
{
    double          time{-1.0}, owed{0.0};
    const qmodel_t* model{nullptr};
};
struct Emitters
{
    ankerl::unordered_dense::map<int, Clock> clocks;
    auto                                     members()
    {
        return mem::list(clocks);
    }
};
mem::Cache<Emitters> emitters{"fire emitters", mem::MapChange | mem::GameDirChange | mem::ModelReload};
int                  lastFrame     = -1;
int                  particlesMade = 0, staticSources = 0, dynamicSources = 0, torchSources = 0;
int                  pendingTorches = 0;

bool fireparticlesEnabled()
{
    return vr_fire_particles.value && vr_particles.value && r_particles.value && cl.worldmodel &&
           (cl.protocolflags & PRFL_QUAKEVR);
}
void emit(int id, const qmodel_t* model, const glm::vec3& at, float scale, const glm::vec2& lean)
{
    if (!fireparticlesEnabled())
    {
        return;
    }
    Clock& clock = emitters.clocks[id];
    if (clock.model != model || clock.time < 0.0 || cl.time < clock.time || cl.time - clock.time > 0.5)
    {
        clock       = Clock{};
        clock.model = model;
        clock.time  = cl.time;
        return; // no burst of accumulated particles on a newly visible/reused entity, load or rewind
    }
    const double dt = cl.time - clock.time;
    clock.time      = cl.time;
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const float     range     = za::clamp(vr_fire_particles_range.value, 0.f, 4096.f);
    const float     frequency = za::clamp(vr_fire_particles_frequency.value, 0.f, 60.f);
    if (glm::distance(at, eye) > range || frequency <= 0.f || vr_fire_particles_count.value <= 0.f)
    {
        clock.owed = 0.0;
        return;
    }
    clock.owed = za::min(clock.owed + dt * frequency, 8.0); // bound catch-up after a hitch
    while (clock.owed >= 1.0)
    {
        particlesMade += particles::fireSource(at, scale, lean);
        clock.owed -= 1.0;
    }
}
// AD's fires the toolgun makes in any game (tgspawn): their flame's base and top (model units, up its axis) and how far
// forward it leans; only outside AD's rules (in AD's maps AD's own emitters make their particles:
// ad_setup_light_particle, off outside them: QC AD_WorldDefaults). The models' boxes: misc_brazshrt z -16..33,
// misc_braztall -64..30, misc_flame_big -4..177, misc_longtrch -48..25 leaning out +x.
struct AdFire
{
    modelmeta::Id model;
    float         base, top, forward;
};
constexpr AdFire adFires[] = {
    {modelmeta::Id::AdBrazierShort, 8.f, 30.f, 0.f},
    {modelmeta::Id::AdBrazierTall, 6.f, 28.f, 0.f},
    {modelmeta::Id::AdFlameBig, 0.f, 120.f, 0.f},
    {modelmeta::Id::AdLongTorch, 12.f, 24.f, 5.f},
};
[[nodiscard]] const AdFire* adFire(const entity_t& e)
{
    if (vr_ad_rules.value != 0.f)
    {
        return nullptr;
    }
    const auto& info = modelmeta::get(e.model);
    for (const AdFire& f : adFires)
    {
        if (info.is(f.model))
        {
            return &f;
        }
    }
    return nullptr;
}
bool flame(const entity_t& e)
{
    if (!e.model || e.model->type != mod_alias || e.alpha == ENTALPHA_ZERO)
    {
        return false;
    }
    const auto& info = modelmeta::get(e.model);
    return info.is(modelmeta::Id::Flame) || info.is(modelmeta::Id::Flame2) || info.is(modelmeta::Id::Candle) ||
           info.is(modelmeta::Id::Lantern) || adFire(e);
}
void entity(int id, const entity_t& e)
{
    const float scale = ENTSCALE_DECODE(e.scale);
    float       base = 0.f, top = 6.f;
    const auto& info = modelmeta::get(e.model);
    if (info.is(modelmeta::Id::Flame))
    {
        base = 1.28f;
        top  = 30.8f;
    }
    else if (info.is(modelmeta::Id::Flame2))
    {
        // The two flame-ball sizes have different bounds; use the actual frame.
        const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e.model));
        if (hdr && hdr->poseverttype == aliashdr_t::PV_QUAKE1 && hdr->numframes > 0)
        {
            const auto& frame = hdr->frames[za::clamp(int(e.frame), 0, hdr->numframes - 1)];
            base              = hdr->scale_origin[2] + hdr->scale[2] * frame.bboxmin.v[2];
            top               = hdr->scale_origin[2] + hdr->scale[2] * frame.bboxmax.v[2];
        }
    }
    else if (info.is(modelmeta::Id::Candle))
    {
        base = 8.f;
        top  = 12.f;
    }
    else if (info.is(modelmeta::Id::Lantern))
    {
        base = 0.f;
        top  = 8.f;
    }
    float forward = 0.f;
    if (const AdFire* f = adFire(e))
    {
        base    = f->base;
        top     = f->top;
        forward = f->forward;
    }
    const float     fraction = za::clamp(vr_fire_particles_origin.value, 0.f, 1.f);
    const glm::mat3 axes     = held::axesFromAngles(e.angles, false);
    const glm::vec2 lean = flamewobble::blown(&e); // (the wind's: its tongues start on the bent flame, and rise along it)
    const glm::vec3 pos = geom::vec(e.origin) + (axes[2] * glm::mix(base, top, fraction) + axes[0] * forward) * scale +
                          glm::vec3{lean * ((top - base) * fraction * scale), 0.f};
    emit(id, e.model, pos, scale, lean);
}
void stats_f()
{
    Con_Printf("fireparticles: static=%d dynamic=%d torches=%d made=%d clocks=%d\n",
               staticSources,
               dynamicSources,
               torchSources,
               particlesMade,
               int(emitters.clocks.size()));
}
} // namespace
void emitTorch(int id, const glm::vec3& at, float scale, const glm::vec2& lean)
{
    if (!fireparticlesEnabled())
    {
        return;
    }
    ++pendingTorches;
    emit(0x20000 + id, nullptr, at, scale, lean);
}
void frame()
{
    if (lastFrame == host_framecount)
    {
        return;
    }
    lastFrame     = host_framecount;
    staticSources = dynamicSources = 0;
    torchSources                   = pendingTorches;
    pendingTorches                 = 0;
    if (!fireparticlesEnabled())
    {
        emitters.clocks.clear();
        return;
    }
    for (int i = 0; i < cl.num_statics; ++i)
    {
        const entity_t& e = cl_static_entities[i];
        if (flame(e))
        {
            entity(i, e);
            ++staticSources;
        }
    }
    for (int i = 1; i < cl.num_entities; ++i)
    {
        const entity_t& e = cl_entities[i];
        if (e.msgtime == cl.mtime[0] && flame(e))
        {
            entity(0x10000 + i, e);
            ++dynamicSources;
        }
    }
    // Destroyed fires, extinguished torches and reused edicts do not leave a growing cache.
    erase_if(emitters.clocks, [](const auto& pair) { return cl.time - pair.second.time > 1.0; });
}
void clear()
{
    emitters.clocks.clear();
    lastFrame     = -1;
    particlesMade = staticSources = dynamicSources = torchSources = pendingTorches = 0;
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the fires' emitters.
mem::Reset fireparticlesClientStateReset{"fireparticles", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clear};
} // namespace
void registerCommands()
{
    Cmd_AddCommand("vr_fire_particles_stats", stats_f);
}
} // namespace qvr::fireparticles
