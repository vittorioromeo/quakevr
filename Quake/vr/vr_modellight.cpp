// vr_modellight.cpp -- see vr_modellight.hpp.

#include "vr_modellight.hpp"
#include <stdio.h>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "strl_fn.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "vr_geom.hpp"
#include "vr_main.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "vr_aliasprep.hpp"
#include "vr_evict.hpp"
#include "vr_mem.hpp"
#include "vr_trace_client.hpp"

#include "Zancle/Algorithm/MaxElement.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Base/UIntPtrT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_render.h"
#include "glquake.h"

#include <stdlib.h>

using namespace qvr;

namespace
{

using Light = modellight::MapLight;

struct Cached
{
    glm::vec3            samplePos{0.f};
    worldtrace::WorldKey world{};
    glm::vec4            target{0.f}; // the last computed direction
    glm::vec4            dir{0.f};    // smoothed towards it
    double               computedAt = -1.0;
    int                  frame      = -1;
};

const qmodel_t*                                       loadedWorld      = nullptr;
int                                                   loadedGeneration = -1;
za::Vector<Light>                                     lights;
ankerl::unordered_dense::map<const entity_t*, Cached> cache;
Eviction                                              eviction;
// questopt5-10: directions computed and kept (standing where sampled) since the last vr_model_light_dir_info; with
// r_perf_off 131072 the kept ones computed again and compared
struct DirStats
{
    int computed = 0, kept = 0, checked = 0, differ = 0;
};
DirStats dirStats; // seat-shared: a debug tally

// aliaspool (vr_alias_jobs): an entity's direction run ahead on the job pool from its cached state then (startFrame:
// that state's frame), taken when direction is called for it from the same point (prepBegin, prepEntity, takeAhead)
struct Ahead
{
    bool      ok{false};
    int       startFrame{-1};
    glm::vec3 p{0.f};
    Cached    state;
    glm::vec4 result{0.f};
    DirStats  stats;
};
struct LightDirScratch
{
    za::Vector<Ahead> ahead; // by the R_DrawAliasModels list's order (aliasprep's slots)
    auto              members()
    {
        return qvr::mem::list(ahead);
    }
};
mem::Scratch<LightDirScratch> lightDirScratch{
    "model light ahead"}; // seat-shared: one R_DrawAliasModels list at a time (main thread)

bool      takeAhead(const entity_t* e, Cached& c, float amount, glm::vec4& result);
glm::vec3 midHeight(const entity_t* e);
glm::vec4 advance(const entity_t* e, Cached& c, float amount, DirStats& stats);

// The light entities of the map: classname light*, lit at the start (not "start off" with a
// target name to switch them on).
void loadLights()
{
    lights.clear();
    cache.clear();
    eviction         = {};
    loadedWorld      = cl.worldmodel;
    loadedGeneration = worldGeneration();
    if (!cl.worldmodel || !cl.worldmodel->entities)
    {
        return;
    }

    cache.reserve(128); // Room for the first visible entities as the player moves through the map.
    const char* data = cl.worldmodel->entities;
    while ((data = COM_Parse(data)) && com_token[0] == '{')
    {
        bool      isLight   = false;
        bool      startsOff = false;
        bool      hasTarget = false;
        glm::vec3 origin{0.f};
        float     value = 300.f;
        float     scale = 1.f;
        while ((data = COM_Parse(data)) && com_token[0] != '}')
        {
            char key[64];
            q_strlcpy(key, com_token, sizeof(key));
            if (!(data = COM_Parse(data)))
            {
                break;
            }
            if (!ZA_STRCMP(key, "classname"))
            {
                isLight = !ZA_STRNCMP(com_token, "light", 5);
            }
            else if (!ZA_STRCMP(key, "origin"))
            {
                sscanf(com_token, "%f %f %f", &origin.x, &origin.y, &origin.z);
            }
            else if (!ZA_STRCMP(key, "light") || !ZA_STRCMP(key, "_light"))
            {
                value = static_cast<float>(atof(com_token));
            }
            else if (!ZA_STRCMP(key, "wait"))
            {
                scale = static_cast<float>(atof(com_token));
            }
            else if (!ZA_STRCMP(key, "spawnflags"))
            {
                startsOff = (atoi(com_token) & 1) != 0;
            }
            else if (!ZA_STRCMP(key, "targetname"))
            {
                hasTarget = com_token[0] != '\0';
            }
        }
        if (!data)
        {
            break;
        }
        if (isLight && !(startsOff && hasTarget) && value > 0.f)
        {
            lights.pushBack({origin, value, scale > 0.f ? scale : 1.f});
        }
    }
    Con_DPrintf("VR: %d lights for model shading\n", static_cast<int>(lights.size()));
}

// The direction towards the light reaching `p`: the strongest few lights in reach and in sight,
// weighted by their brightness there. w is how much they agree on a direction.
glm::vec4 compute(const glm::vec3& p)
{
    struct Candidate
    {
        float        weight;
        const Light* light;
    };
    Candidate best[4];
    int       count = 0;
    for (const Light& l : lights)
    {
        const float w = l.value - glm::distance(l.pos, p) * l.scale;
        if (w <= 0.f)
        {
            continue;
        }
        if (count < 4)
        {
            best[count++] = {w, &l};
        }
        else
        {
            Candidate* weakest = za::maxElement(best, best + 4, [](auto& a, auto& b) {
                return b.weight < a.weight;
            }); // (the first weakest: std::min_element's)
            if (w > weakest->weight)
            {
                *weakest = {w, &l};
            }
        }
    }

    glm::vec3 sum{0.f};
    float     total = 0.f;
    for (int i = 0; i < count; i++)
    {
        const glm::vec3 to   = best[i].light->pos - p;
        const float     dist = glm::length(to);
        if (dist < 1.f)
        {
            continue;
        }
        // In sight: nothing in between, or only the wall the light is mounted on.
        const float reached = worldtrace::line(p, best[i].light->pos);
        if (reached < 1.f && (1.f - reached) * dist > 24.f)
        {
            continue;
        }
        sum += to / dist * best[i].weight;
        total += best[i].weight;
    }

    if (total <= 0.f)
    {
        return glm::vec4{0.f};
    }
    const float len = glm::length(sum);
    if (len < 1e-3f)
    {
        return glm::vec4{0.f};
    }
    return glm::vec4{sum / len, len / total};
}

} // namespace

const za::Vector<modellight::MapLight>& modellight::mapLights()
{
    if (cl.worldmodel != loadedWorld ||
        worldGeneration() !=
            loadedGeneration) // the same model can hold another map: a map name loaded again (vr_relit_maps switched)
    {
        loadLights();
    }
    return lights;
}

glm::vec4 modellight::direction(const entity_t* e)
{
    const float amount = CLAMP(0.f, vr_model_lighting.value, 1.f);
    if (amount <= 0.f || !cl.worldmodel || !e || !e->model || mapLights().empty())
    {
        return glm::vec4{0.f};
    }

    Cached& c = cache[e];
    if (c.frame == host_framecount)
    {
        return glm::vec4{glm::vec3{c.dir}, c.dir.w * amount};
    }

    glm::vec4 result;
    if (!takeAhead(e, c, amount, result))
    {
        result = advance(e, c, amount, dirStats);
    }

    // Evict entities not drawn for a while (temporary entities come and go): at most once a frame (vr_evict.hpp).
    evictStale(cache, 2048, 100, host_framecount, eviction);
    return result;
}

bool modellight::prepBegin(za::SizeT count)
{
    const float amount = CLAMP(0.f, vr_model_lighting.value, 1.f);
    lightDirScratch.ahead.clear();
    if (amount <= 0.f || !cl.worldmodel || mapLights().empty() || (r_perf_mask & 131072))
    {
        return false; // (off; or r_perf_off 131072's check, which counts as it goes)
    }
    lightDirScratch.ahead.resize(count);
    return true;
}

void modellight::prepEntity(za::SizeT slot, const entity_t* e)
{
    Ahead& a = lightDirScratch.ahead[slot];
    a.ok     = false;
    if (!e || !e->model)
    {
        return;
    }
    const auto found = cache.find(e); // (read only: the main thread waits at the join)
    a.state          = found != cache.end() ? found->second : Cached{};
    a.startFrame     = a.state.frame;
    if (a.startFrame == host_framecount)
    {
        return;
    }
    a.p      = midHeight(e);
    a.stats  = {};
    a.result = advance(e, a.state, CLAMP(0.f, vr_model_lighting.value, 1.f), a.stats);
    a.ok     = true;
}

namespace
{

// e's direction run ahead (vr_alias_jobs: aliasprep): taken into `c` (as it was when run: no call since, and from the
// same point) when there is one; under vr_alias_jobs 2 worked out here too, compared and this one kept
bool takeAhead(const entity_t* e, Cached& c, float amount, glm::vec4& result)
{
    const int slot = aliasprep::slotOf(e);
    if (slot < 0 || static_cast<za::SizeT>(slot) >= lightDirScratch.ahead.size())
    {
        return false;
    }
    Ahead& a = lightDirScratch.ahead[static_cast<za::SizeT>(slot)];
    if (!a.ok || a.startFrame != c.frame || a.p != midHeight(e))
    {
        return false;
    }
    a.ok = false;
    if (aliasprep::checking())
    {
        result = advance(e, c, amount, dirStats);
        aliasprep::checked(aliasprep::Part::LightDir,
                           result == a.result && c.samplePos == a.state.samplePos && c.world == a.state.world &&
                               c.target == a.state.target && c.dir == a.state.dir &&
                               c.computedAt == a.state.computedAt && c.frame == a.state.frame);
        return true;
    }
    c = a.state;
    dirStats.computed += a.stats.computed;
    dirStats.kept += a.stats.kept;
    result = a.result;
    aliasprep::taken(aliasprep::Part::LightDir);
    return true;
}

// The middle of the model's height: where its direction is read.
glm::vec3 midHeight(const entity_t* e)
{
    return {e->origin[0], e->origin[1], e->origin[2] + (e->model->mins[2] + e->model->maxs[2]) * 0.5f};
}

// direction's step for one entity: its cached `c` (not this frame's yet) moved on to this frame, its direction returned.
// Reads only `e`, the map's lights and the world; writes only `c` and `stats` (run ahead on the job pool: aliasprep).
glm::vec4 advance(const entity_t* e, Cached& c, float amount, DirStats& stats)
{
    const glm::vec3 p = midHeight(e);

    // Recomputed when it moved, or a moment passed since and it moved less, staggered between entities; eased towards
    // it so that it never pops. (questopt5-10: not when it stands where it was sampled and no carve changed the world
    // since: compute's lines are the world's alone, its lights those of the map's start, so it reads the same there:
    // r_perf_off 65536 traced again as before, 131072 traced again and compared, vr_model_light_dir_info. After a blast
    // the models in view trace again over the next 0.3 to 0.5 s, each at its own time, one that comes into view later in
    // its first frame.)
    const double stagger = static_cast<double>(reinterpret_cast<za::UIntPtrT>(e) % 97) * 0.002;
    const bool   fresh   = c.computedAt < 0.0;
    if (fresh || glm::distance(p, c.samplePos) > 12.f || realtime - c.computedAt > 0.3 + stagger)
    {
        const int                  perf  = r_perf_mask;
        const worldtrace::WorldKey world = worldtrace::worldKey();
        if (!fresh && p == c.samplePos && world == c.world && !(perf & 65536))
        {
            stats.kept++;
            if (perf & 131072)
            {
                stats.checked++;
                stats.differ += compute(p) != c.target ? 1 : 0;
            }
        }
        else
        {
            stats.computed++;
            c.target    = compute(p);
            c.samplePos = p;
            c.world     = world;
        }
        c.computedAt = realtime;
    }

    const float k   = fresh ? 1.f : 1.f - za::exp(-static_cast<float>(host_frametime) * 6.f);
    glm::vec3   dir = glm::vec3{c.dir} * c.dir.w;
    dir             = glm::mix(dir, glm::vec3{c.target} * c.target.w, k);
    const float len = glm::length(dir);
    c.dir           = len > 1e-4f ? glm::vec4{dir / len, za::min(1.f, len)} : glm::vec4{0.f};
    c.frame         = host_framecount;
    return glm::vec4{glm::vec3{c.dir}, c.dir.w * amount};
}

} // namespace

extern "C" void VR_AliasLightDir(const entity_t* e, float dir[4])
{
    const glm::vec4 d = modellight::direction(e);
    geom::store(d, dir);
    dir[3] = d.w;
}

// vr_model_light_dir_info [text]: the counts since it was last asked, and the direction of each model drawn with that
// text in its name.
extern "C" void VR_ModelLightDirInfo_f(void)
{
    for (const auto& [e, c] : cache)
    {
        if (Cmd_Argc() > 1 && c.frame >= host_framecount - 2 && e->model && ZA_STRSTR(e->model->name, Cmd_Argv(1)))
        {
            Con_Printf("light direction of %s at %.0f %.0f %.0f: %.3f %.3f %.3f, %.3f\n",
                       e->model->name,
                       e->origin[0],
                       e->origin[1],
                       e->origin[2],
                       c.dir.x,
                       c.dir.y,
                       c.dir.z,
                       c.dir.w);
        }
    }
    Con_Printf("light directions: %d traced, %d kept (standing where sampled); %d kept ones checked, %d differ\n",
               dirStats.computed,
               dirStats.kept,
               dirStats.checked,
               dirStats.differ);
    dirStats = {};
}

void modellight::onGameDirChanged()
{
    lights.clear();
    cache.clear();
    eviction         = {};
    loadedWorld      = nullptr;
    loadedGeneration = -1;
}
