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
#include "vr_mem.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_main.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "vr_evict.hpp"
#include "vr_trace_client.hpp"

#include "Zancle/Algorithm/Copy.hpp"
#include "Zancle/Algorithm/MaxElement.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Base/UIntPtrT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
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
    worldtrace::WorldPoint sample;
    glm::vec4              target{0.f}; // the last computed direction
    glm::vec4              dir{0.f};    // smoothed towards it
    double                 computedAt = -1.0;
    int                    frame      = -1;
};

// questopt5-10: directions computed and kept (standing where sampled) since the last vr_model_light_dir_info; with
// r_perf_off 131072 the kept ones computed again and compared
struct DirStats
{
    int computed = 0, kept = 0, checked = 0, differ = 0;
};
DirStats dirStats; // seat-shared: a debug tally

glm::vec4 advance(const entity_t* e, Cached& c, float amount);

// A hole's rubble: twenty pieces in one place, each with its lines to the strongest lights, took a quarter of a
// millisecond in the frame they were thrown. Those within the same 16 units share one direction for a moment, and a
// frame computes CHIP_COMPUTES at most: a piece over that starts with the last one computed and asks again.
struct ChipDirection
{
    int                    key[3]{};
    worldtrace::WorldPoint sample;
    glm::vec4              dir{0.f};
    double                 at{-1.0}; // realtime
};
constexpr za::SizeT CHIP_SLOTS    = 128; // (a power of two)
constexpr float     CHIP_SIZE     = 16.f;
constexpr double    CHIP_SECONDS  = 0.3;
constexpr int       CHIP_COMPUTES = 2;
struct ChipDirections
{
    za::Array<ChipDirection, CHIP_SLOTS> slots{};
    za::SizeT                            last{0};
    int                                  frame{-1}; // the host frame `made` counts in
    int                                  made{0};
};

// The map's lights, and the directions to them read for its models (every seat's: the one world's).
struct Directions
{
    const qmodel_t*                                       world{nullptr};
    int                                                   generation{-1};
    za::Vector<Light>                                     lights;
    ankerl::unordered_dense::map<const entity_t*, Cached> cache;
    Eviction                                              eviction{};
    ChipDirections                                        chips{};
};
mem::Cache<Directions> kept{"model light directions", mem::MapChange | mem::GameDirChange};

// The light entities of the map: classname light*, lit at the start (not "start off" with a
// target name to switch them on).
void loadLights()
{
    kept.lights.clear();
    kept.cache.clear();
    kept.eviction   = {};
    kept.world      = cl.worldmodel;
    kept.generation = worldGeneration();
    if (!cl.worldmodel || !cl.worldmodel->entities)
    {
        return;
    }

    kept.cache.reserve(128); // Room for the first visible entities as the player moves through the map.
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
            const float fall  = scale > 0.f ? scale : 1.f;
            const float reach = value / fall * 1.001f + 1.f; // (over by more than the rounding)
            kept.lights.pushBack({origin, value, fall, reach * reach});
        }
    }
    Con_DPrintf("VR: %d lights for model shading\n", static_cast<int>(kept.lights.size()));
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
    for (const Light& l : kept.lights)
    {
        const glm::vec3 away = l.pos - p;
        if (glm::dot(away, away) > l.reach2)
        {
            continue; // (most of a big map's thousand: no square root)
        }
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

// `owed`: not its own place's yet.
glm::vec4 chipDirection(const worldtrace::WorldPoint& sample, bool& owed)
{
    const glm::vec3 q      = glm::floor(sample.position / CHIP_SIZE);
    const int       key[3] = {static_cast<int>(q.x), static_cast<int>(q.y), static_cast<int>(q.z)};
    const unsigned  hash   = (static_cast<unsigned>(key[0]) * 73856093u) ^ (static_cast<unsigned>(key[1]) * 19349663u) ^
                             (static_cast<unsigned>(key[2]) * 83492791u);
    const za::SizeT slot   = hash & (CHIP_SLOTS - 1);
    ChipDirection&  c      = kept.chips.slots[slot];
    const auto      recent = [](const ChipDirection& d)
    { return d.at >= 0.0 && realtime >= d.at && realtime - d.at < CHIP_SECONDS; };
    owed = false;
    if (recent(c) && c.key[0] == key[0] && c.key[1] == key[1] && c.key[2] == key[2] && c.sample.world == sample.world)
    {
        return c.dir;
    }
    if (kept.chips.frame != host_framecount)
    {
        kept.chips.frame = host_framecount;
        kept.chips.made  = 0;
    }
    if (kept.chips.made < CHIP_COMPUTES)
    {
        kept.chips.made++;
        za::copy(key, key + 3, c.key);
        c.sample        = sample;
        c.dir           = compute(sample.position);
        c.at            = realtime;
        kept.chips.last = slot;
        return c.dir;
    }
    owed = true;
    return kept.chips.slots[kept.chips.last].dir; // (one computed this frame)
}

} // namespace

const za::Vector<modellight::MapLight>& modellight::mapLights()
{
    if (cl.worldmodel != kept.world ||
        worldGeneration() !=
            kept.generation) // the same model can hold another map: a map name loaded again (vr_relit_maps switched)
    {
        loadLights();
    }
    return kept.lights;
}

glm::vec4 modellight::direction(const entity_t* e)
{
    const float amount = CLAMP(0.f, vr_model_lighting.value, 1.f);
    if (amount <= 0.f || !cl.worldmodel || !e || !e->model || mapLights().empty())
    {
        return glm::vec4{0.f};
    }

    Cached& c = kept.cache[e];
    if (c.frame == host_framecount)
    {
        return glm::vec4{glm::vec3{c.dir}, c.dir.w * amount};
    }

    const glm::vec4 result = advance(e, c, amount);

    // Evict entities not drawn for a while (temporary entities come and go): at most once a frame (vr_evict.hpp).
    evictStale(kept.cache, 2048, 100, host_framecount, kept.eviction);
    return result;
}

namespace
{

// The middle of the model's height: where its direction is read.
glm::vec3 midHeight(const entity_t* e)
{
    return {e->origin[0], e->origin[1], e->origin[2] + (e->model->mins[2] + e->model->maxs[2]) * 0.5f};
}

// direction's step for one entity: its cached `c` (not this frame's yet) moved on to this frame, its direction returned.
glm::vec4 advance(const entity_t* e, Cached& c, float amount)
{
    const glm::vec3 p = midHeight(e);

    // Recomputed when it moved, or a moment passed since and it moved less, staggered between entities; eased towards
    // it so that it never pops. (questopt5-10: not when it stands where it was sampled and no carve changed the world
    // since: compute's lines are the world's alone, its lights those of the map's start, so it reads the same there:
    // r_perf_off 131072 traced again and compared, vr_model_light_dir_info. After a blast
    // the models in view trace again over the next 0.3 to 0.5 s, each at its own time, one that comes into view later
    // in its first frame.)
    const double stagger = static_cast<double>(reinterpret_cast<za::UIntPtrT>(e) % 97) * 0.002;
    const bool   fresh   = c.computedAt < 0.0;
    if (fresh || glm::distance(p, c.sample.position) > 12.f || realtime - c.computedAt > 0.3 + stagger)
    {
        const worldtrace::WorldPoint sample{p, worldtrace::worldKey()};
        if (!fresh && sample == c.sample)
        {
            dirStats.kept++;
            if ((r_perf_mask & 131072) && !modelmeta::has(e->model, modelmeta::Trait::Rubble)) // (those share)
            {
                dirStats.checked++;
                dirStats.differ += compute(p) != c.target ? 1 : 0;
            }
        }
        else
        {
            dirStats.computed++;
            bool owed = false;
            c.target  = modelmeta::has(e->model, modelmeta::Trait::Rubble) ? chipDirection(sample, owed) : compute(p);
            c.sample  = sample;
            if (owed)
            {
                c.sample.position = glm::vec3{1e9f}; // (asked again in the next frame)
            }
        }
        c.computedAt = realtime;
    }

    // (one kept up in its turn: over the frames since, as if asked in each)
    const int   since  = host_framecount - c.frame;
    const int   frames = since > 1 && since <= modellight::KEPT_UP_EVERY ? since : 1;
    const float k = fresh ? 1.f : 1.f - za::exp(-static_cast<float>(host_frametime) * 6.f * static_cast<float>(frames));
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
    for (const auto& [e, c] : kept.cache)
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
    kept.release();
}
