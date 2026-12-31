// Map geometry, texture rules and fire timing used by both simulation and presentation.
#include "vr_grasssurf.hpp"
#include "vr_grassmarks.hpp"
#include "vr_burn_clock.hpp"
#include "tunables/vr_tunables_grass.hpp"
#include "q_types.h"
#include "common.h"
#include "gl_model.h"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::burnfx
{
float fireSpeed()
{
    return za::max(vr_grass_burn_spread.value, 0.f);
}

float fireTime()
{
    return za::clamp(vr_grass_burn_time.value, 0.2f, 20.f);
}

} // namespace qvr::burnfx

namespace qvr::grass
{
[[nodiscard]] SurfaceKind classifyTextureName(const char* name)
{
    if (!name || !name[0])
    {
        return SurfaceKind::None;
    }
    // Skip special BSP markers (*liquid, sky, +anim triggers if non-natural, {fence)
    if (name[0] == '*' || name[0] == '{')
    {
        return SurfaceKind::None;
    }

    // Strict exclusions: never sprout grass on non-natural / architectural / tech / hazard surfaces.
    static constexpr const char* kExclude[] = {
        "clip",   "trigger", "hint",  "skip",   "nodraw", "metal",  "mmetal", "wmet",  "wood",  "tech",  "door",
        "window", "grate",   "crate", "box",    "plat",   "button", "tele",   "lava",  "slime", "water", "sky",
        "light",  "lamp",    "brick", "tile",   "runic",  "slip",   "wiz",    "city",  "comp",  "ecop",  "sfloor",
        "tlight", "key",     "exit",  "switch", "copper", "bronze", "iron",   "steel", "rust",  "pipe",  "wire",
        "glass",  "panel",   "sign",  "rune",   "carpet", "rug",    "cloth",  "flesh", "meat",  "blood", "bone",
        "skull",  "stair",   "step",  "trim",   "arch",   "pillar", "beam",   "frame", "vent",
    };
    for (const char* ex : kExclude)
    {
        if (q_strcasestr(name, ex))
        {
            return SurfaceKind::None;
        }
    }

    // Primary land grass / moss / turf / earth textures across id1, Hipnotic, Rogue, AD, Copper, Dwell, Quoth, Honey.
    // (Not "vine": id's vine1_2 is a wall texture; its rare floor faces looked like stray grass on stone.)
    static constexpr const char* kLandGrass[] = {
        "grass",
        "moss",
        "turf",
        "ground1_1",
        "ground1_2",
        "ground1_5",
        "ground1_6",
        "ground1_7",
        "ground1_8",
        "earth",
        "meadow",
        "foliage",
        "clover",
        "fern",
        "soil",
        "mud",
        "swamp",
        "bog",
        "overgrown",
        "dirt",
        "sod",
        "lawn",
        "weed",
        "hedge",
        "bush",
        "forest",
        "jungle",
        "peat",
        "loam",
        "leaf",
        "leaves",
        "lichen",
        "briar",
        "ground",
        // (the wizard set's copies of ground1_*: wgrnd1_5/6/8, AD's wgrnd_blend2; AD's rtex080 is a grass texture)
        "wgrnd",
        "rtex080",
    };
    for (const char* kw : kLandGrass)
    {
        if (q_strcasestr(name, kw))
        {
            return SurfaceKind::LandGrass;
        }
    }

    // Underwater-eligible seabed / riverbed floor textures (aquatic grass / kelp only when CONTENTS_WATER).
    static constexpr const char* kUnderwaterFloor[] = {
        "sand",
        "gravel",
        "pebble",
        "silt",
        "clay",
        "rock",
        "stone",
        "cliff",
        "cave",
        "cobble",
        "cfloor",
        "rubble",
        "slate",
        "shale",
        "floor01",
        "floor02",
        "dung",
    };
    for (const char* kw : kUnderwaterFloor)
    {
        if (q_strcasestr(name, kw))
        {
            return SurfaceKind::UnderwaterOnly;
        }
    }

    return SurfaceKind::None;
}

namespace surf
{
bool turf(const texture_t* tx)
{
    const TextureMark* m    = findMark(tx->name);
    const Mark         mark = m ? m->kind : Mark::Auto;
    return mark == Mark::Grass || (mark == Mark::Auto && classifyTextureName(tx->name) == SurfaceKind::LandGrass);
}

[[nodiscard]] const texture_t* texture(const qmodel_t* model, const msurface_t* surf)
{
    if (!model || !surf || !surf->texinfo || !model->textures)
    {
        return nullptr;
    }
    const int texnum = surf->texinfo->texnum;
    if (texnum < 0 || texnum >= model->numtextures)
    {
        return nullptr;
    }
    return model->textures[texnum];
}

[[nodiscard]] glm::vec3 outwardNormal(const msurface_t* surf)
{
    const glm::vec3 n{surf->plane->normal[0], surf->plane->normal[1], surf->plane->normal[2]};
    return (surf->flags & SURF_PLANEBACK) ? -n : n;
}

[[nodiscard]] glm::vec3 corner(const qmodel_t* model, const msurface_t* surf, int i)
{
    const int    edge = model->surfedges[surf->firstedge + i];
    const auto   v    = edge > 0 ? model->edges[edge].v[0] : model->edges[-edge].v[1];
    const float* p    = model->vertexes[v].position;
    return {p[0], p[1], p[2]};
}

void polygon(const qmodel_t* model, const msurface_t* surf, za::Vector<glm::vec3>& outVerts)
{
    outVerts.clear();
    if (!model || !surf || surf->numedges < 3)
    {
        return;
    }
    outVerts.reserve(static_cast<za::SizeT>(surf->numedges));
    for (int i = 0; i < surf->numedges; ++i)
    {
        outVerts.pushBack(corner(model, surf, i));
    }
}

} // namespace surf
} // namespace qvr::grass
