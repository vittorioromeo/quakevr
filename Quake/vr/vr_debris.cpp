#include "vr_debris_colour.hpp"
#include "vr_brush_materials.hpp"
#include <stdlib.h>
#include "q_types.h"
#include "cvar_type.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vector_relational.hpp>
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "vr_palette.h"
#include "host.h"
#include "vr_strings.hpp"
#include "vr_alloccount.h"
#include "vr_trace_server.hpp"
// vr_debris.cpp -- rocks and bricks lying about the maps; see vr_debris.hpp and docs/vr-port/archive/ROUND21.md, "Rocks
// and bricks". The models are Misc/quakevr/make_debris.py's; QC vr_debris.qc spawns and handles them.

#include "vr_modelmetadata.hpp"
#include "vr_debris.hpp"
#include "vr_carve_view.hpp"
#include "vr_blastkinds.hpp"
#include "vr_geomodtex.hpp"
#include "vr_entref.hpp"
#include "vr_edictindex.hpp"
#include "cvars/vr_cvars_misc_g.hpp"

#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "tunables/vr_tunables_misc_d.hpp"
#include "vr_held.hpp"
#include "vr_mem.hpp"
#include "vr_shared_world.hpp"
#include "vr_progs.hpp"
#include "vr_srvrandom.hpp"

#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Algorithm/StableSort.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/Pair.hpp"
#include "vr_geom.hpp"
#include "vr_api_progs.h"

#include <ctype.h>
#include <stdio.h>

namespace qvr::debris
{
namespace
{

using progs::fields;

// ---------------------------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------------------------
// The models: their size and their skins' colours, from the files

struct ModelInfo
{
    modelmeta::Id             id;
    [[nodiscard]] const char* name() const
    {
        return modelmeta::path(id);
    }
    int                   kind;   // 1 rock, 2 brick
    float                 weight; // how often it is picked among its kind
    bool                  loaded{false};
    glm::vec3             lo{0.f}, hi{0.f}; // frame 0's box, model units
    za::Vector<glm::vec3> skinLab;          // each skin's average colour (OKLab)
};

[[nodiscard]] za::I32 readInt(const byte* p)
{
    za::I32 v;
    ZA_MEMCPY(&v, p, 4);
    return v;
}

[[nodiscard]] float readFloat(const byte* p)
{
    float v;
    ZA_MEMCPY(&v, p, 4);
    return v;
}

// Reads a model's box and skin colours from its file (an .mdl: its header, skins and first frame).
void loadModel(ModelInfo& m)
{
    m.loaded = true;
    m.skinLab.clear();
    unsigned int pathId = 0;
    byte*        data   = COM_LoadMallocFile(m.name(), &pathId);
    if (!data)
    {
        Con_DPrintf("debris: no %s\n", m.name());
        return;
    }
    const int  size = com_filesize;
    const auto fail = [&](const char* why)
    {
        Con_Printf("debris: %s: %s\n", m.name(), why);
        m.skinLab.clear();
        VR_HeapFree(data);
    };
    if (size < 84 || ZA_MEMCMP(data, "IDPO", 4) != 0 || readInt(data + 4) != 6)
    {
        return fail("not an alias model");
    }
    const glm::vec3 scale{readFloat(data + 8), readFloat(data + 12), readFloat(data + 16)};
    const glm::vec3 origin{readFloat(data + 20), readFloat(data + 24), readFloat(data + 28)};
    const int       numSkins = readInt(data + 48), w = readInt(data + 52), h = readInt(data + 56);
    const int       numVerts = readInt(data + 60), numTris = readInt(data + 64);
    int             off     = 84;
    const auto*     palette = VR_BasePalette();
    for (int k = 0; k < numSkins; k++)
    {
        if (off + 4 > size)
        {
            return fail("cut short");
        }
        int        count = 1;
        const bool group = readInt(data + off) != 0;
        off += 4;
        if (group)
        {
            count = readInt(data + off);
            off += 4 + 4 * count;
        }
        if (off + w * h * count > size)
        {
            return fail("cut short");
        }
        glm::vec3 sum{0.f};
        for (int i = 0; i < w * h; i++)
        {
            sum += paletteRgb(palette, data[off + i]);
        }
        m.skinLab.pushBack(okLab(sum / static_cast<float>(za::max(w * h, 1))));
        off += w * h * count;
    }
    off += 12 * numVerts + 16 * numTris;
    if (off + 4 + 24 + 4 * numVerts > size || readInt(data + off) != 0)
    {
        return fail("no first frame");
    }
    const byte* v = data + off + 4 + 24;
    m.lo          = glm::vec3{1e9f};
    m.hi          = glm::vec3{-1e9f};
    for (int i = 0; i < numVerts; i++)
    {
        const glm::vec3 p = origin + scale * glm::vec3{v[4 * i], v[4 * i + 1], v[4 * i + 2]};
        m.lo              = glm::min(m.lo, p);
        m.hi              = glm::max(m.hi, p);
    }
    VR_HeapFree(data);
}

// ---------------------------------------------------------------------------------------------------------------------
// Random numbers: a seed from the map's name, the same sequence at every load

struct Rng
{
    za::U64 s;
    za::U64 next()
    {
        za::U64 z = (s += 0x9E3779B97F4A7C15ull);
        z         = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
        z         = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
        return z ^ (z >> 31);
    }
    float uniform()
    {
        return static_cast<float>(next() >> 40) / static_cast<float>(1ull << 24);
    }
    float range(float a, float b)
    {
        return a + (b - a) * uniform();
    }
};

// ---------------------------------------------------------------------------------------------------------------------
// The map's faces

struct MapFace
{
    glm::vec3 normal{};
    float     dist{};
    za::SmallVector<glm::vec3, 8> pts; // (a face's edges: 4-8 typical, kept inline: 65 K allocations a big map's load otherwise)
    Material         material{};
    const texture_t* texture{};
    int              surf{}; // its msurface_t in the world model
};

// The map's static entities (makestatic: wall torches, flames), which leave no entity to keep clear of (VR_OnMakeStatic).
struct StaticThing
{
    glm::vec3  lo, hi;
    za::String classname;
};

// How lit the floor at `p` on surface `surf` is: its lightmap there (all its styles at their normal brightness), 0 to
// 255 (Quake's normal full light is about 128 in the models' terms, a bright spot 200 and more). 255 for a map without
// light (drawn fullbright). The map's own data: the same at every load, whatever the client has.
[[nodiscard]] float floorLight(const qmodel_t* map, int surf, const glm::vec3& p)
{
    if (!map->lightdata)
    {
        return 255.f;
    }
    const msurface_t& sf = map->surfaces[surf];
    if (!sf.samples || (sf.flags & SURF_DRAWTILED))
    {
        return 0.f;
    }
    const float* v0   = sf.texinfo->vecs[0];
    const float* v1   = sf.texinfo->vecs[1];
    const int    ds   = za::clamp(static_cast<int>(p.x * v0[0] + p.y * v0[1] + p.z * v0[2] + v0[3]) - sf.texturemins[0],
                                  0,
                                  static_cast<int>(sf.extents[0]));
    const int    dt   = za::clamp(static_cast<int>(p.x * v1[0] + p.y * v1[1] + p.z * v1[2] + v1[3]) - sf.texturemins[1],
                                  0,
                                  static_cast<int>(sf.extents[1]));
    const int    smax = (sf.extents[0] >> 4) + 1, tmax = (sf.extents[1] >> 4) + 1;
    const byte*  lm  = sf.samples + ((dt >> 4) * smax + (ds >> 4)) * 3;
    float        sum = 0.f;
    for (int k = 0; k < MAXLIGHTMAPS && sf.styles[k] != 255; k++, lm += smax * tmax * 3)
    {
        sum += (static_cast<float>(lm[0]) + lm[1] + lm[2]) / 3.f;
    }
    return za::min(sum, 255.f);
}

struct Placement
{
    int       model;
    int       skin;
    glm::vec3 floor;  // under its middle
    glm::vec3 normal; // the floor's
    float     yaw;    // degrees
    bool      onSide; // a brick lying on its side
    glm::vec3 scale;  // per axis: its size times vr_world_scale
    glm::vec2 out;    // the way out of the wall it lies by (vr_debug_debris)
};

// Only this server world's spawn may consume a plan. The cached layout below
// survives a restart, while model bounds and map-authored obstacles are reloaded.
struct DebrisWorld
{
    EntRef                  loose[looseLimit];
    int                     cursor{};
    double                  spawnStart{}, planMs{};
    bool                    hasPlan{};
    za::Vector<StaticThing> statics;
    ModelInfo               models[9] = {
        {modelmeta::Id::VrRock1, 1, 1.f},
        {modelmeta::Id::VrRock2, 1, 1.f},
        {modelmeta::Id::VrRock3, 1, 1.f},
        {modelmeta::Id::VrRock4, 1, 1.f},
        {modelmeta::Id::VrRock5, 1, 1.f},
        {modelmeta::Id::VrBrick1, 2, 0.3f},  // whole
        {modelmeta::Id::VrBrick2, 2, 0.25f}, // whole, chipped
        {modelmeta::Id::VrBrick3, 2, 0.25f}, // a half
        {modelmeta::Id::VrBrick4, 2, 0.2f},  // a broken piece
    };
};
seat::SharedWorld<DebrisWorld, seat::Replication::Authoritative> debrisWorld{"debris"};


// The last plan, kept for its key (PlanKey: the map, the settings, the entities) for the session: a restart of the
// map plans the same pieces. Another game directory drops it.
struct KeptPlan
{
    bool                  valid = false;
    za::U64               key   = 0;
    za::Vector<Placement> placements;
};
mem::Cache<KeptPlan> kept{"debris plan", mem::GameDirChange};

// The plan's checksum (vr_debug_debris, developer): the pieces' models, skins, places and turns.
[[nodiscard]] unsigned layoutHash()
{
    za::U64 layout = 1469598103934665603ull;
    for (const Placement& p : kept.placements)
    {
        const int q[5] = {p.model,
                          p.skin,
                          static_cast<int>(za::lround(p.floor.x * 8.f)),
                          static_cast<int>(za::lround(p.floor.y * 8.f)),
                          static_cast<int>(za::lround(p.yaw * 10.f))};
        for (const int v : q)
        {
            layout = (layout ^ static_cast<za::U32>(v)) * 1099511628211ull;
        }
    }
    return static_cast<unsigned>(layout ^ (layout >> 32));
}

using geom::vec;

} // namespace

namespace
{

// The placement's buffers (the server's spawn: the main thread).
struct DebrisScratch
{
    za::Vector<glm::vec3> verts; // a piece's drawn vertices (put)
};
mem::Scratch<DebrisScratch> debrisScratch{"debris"};

// Up-facing faces in a grid of cells, to find the one under a point (its texture).
struct FloorGrid
{
    static constexpr float                                 cell = 128.f;
    ankerl::unordered_dense::map<za::I64, za::Vector<int>> cells;

    [[nodiscard]] static za::I64 key(int x, int y)
    {
        return (static_cast<za::I64>(x) << 32) ^ static_cast<za::U32>(y);
    }

    void add(int index, const MapFace& f)
    {
        glm::vec2 lo{1e9f}, hi{-1e9f};
        for (const glm::vec3& p : f.pts)
        {
            lo = glm::min(lo, glm::vec2{p});
            hi = glm::max(hi, glm::vec2{p});
        }
        for (int x = static_cast<int>(za::floor(lo.x / cell)); x <= static_cast<int>(za::floor(hi.x / cell)); x++)
        {
            for (int y = static_cast<int>(za::floor(lo.y / cell)); y <= static_cast<int>(za::floor(hi.y / cell)); y++)
            {
                cells[key(x, y)].pushBack(index);
            }
        }
    }

    [[nodiscard]] int at(const za::Vector<MapFace>& faces, const glm::vec3& p) const
    {
        auto it = cells.find(key(static_cast<int>(za::floor(p.x / cell)), static_cast<int>(za::floor(p.y / cell))));
        if (it == cells.end())
        {
            return -1;
        }
        for (const int i : it->second)
        {
            const MapFace& f = faces[static_cast<za::SizeT>(i)];
            if (za::abs(glm::dot(f.normal, p) - f.dist) > 1.f)
            {
                continue;
            }
            bool inside = false; // crossings of a ray along +x, in the xy plane
            for (za::SizeT a = 0, b = f.pts.size() - 1; a < f.pts.size(); b = a++)
            {
                const glm::vec3 &pa = f.pts[a], &pb = f.pts[b];
                if ((pa.y > p.y) != (pb.y > p.y) && p.x < (pb.x - pa.x) * (p.y - pa.y) / (pb.y - pa.y) + pa.x)
                {
                    inside = !inside;
                }
            }
            if (inside)
            {
                return i;
            }
        }
        return -1;
    }
};

void obstaclesOf(za::Vector<Obstacle>& out, float extra)
{
    for (const StaticThing& t : debrisWorld.get().statics)
    {
        // A static brush (a func_illusionary: fake walls, cobwebs, a secret's way through) only as a still brush is
        // for the crates (an `extra`); the rocks keep 40 from every static thing, as they always did.
        const float margin = extra > 0.f && qvr::strings::startsWith(t.classname.cStr(), "func_") ? 8.f : 40.f + extra;
        out.pushBack({t.lo - glm::vec3{margin}, t.hi + glm::vec3{margin}, t.classname.cStr()});
    }
    progs::forEachEdict(svs.maxclients + 1,
                        [&](edict_t* e)
    {
        const char* klass = PR_GetString(e->v.classname);
        glm::vec3   lo = vec(e->v.absmin), hi = vec(e->v.absmax);
        if (glm::any(glm::greaterThan(lo, hi)) || (lo == glm::vec3{0.f} && hi == glm::vec3{0.f}))
        {
            lo = hi = vec(e->v.origin);
        }
        const glm::vec3 size   = hi - lo;
        float           margin = 0.f;
        const char*     why    = klass;
        glm::vec3       reach{0.f};
        if (qvr::strings::startsWith(klass, "func_"))
        {
            if (!ZA_STRCMP(klass, "func_wall") || !ZA_STRCMP(klass, "func_illusionary") ||
                !ZA_STRCMP(klass, "func_episodegate") || !ZA_STRCMP(klass, "func_bossgate") ||
                qvr::strings::startsWith(klass, "func_detail") || !ZA_STRCMP(klass, "func_group"))
            {
                margin = 8.f; // still brushes: not under or in them
            }
            else
            {
                // Doors, lifts, trains, buttons, what turns or moves: clear of where they go, as far as their own size
                // (a door slides about its width, a lift goes down its height).
                margin = 48.f;
                reach  = glm::min(size, glm::vec3{128.f});
                if (qvr::strings::startsWith(klass, "func_plat") || qvr::strings::startsWith(klass, "func_new_plat") ||
                    qvr::strings::startsWith(klass, "func_elvtr"))
                {
                    reach.z = za::max(reach.z, 256.f);
                }
            }
        }
        else if (!ZA_STRCMP(klass, "trigger_teleport") || !ZA_STRCMP(klass, "info_teleport_destination") ||
                 qvr::strings::startsWith(klass, "info_player") || qvr::strings::startsWith(klass, "trigger_changelevel"))
        {
            margin = 64.f;
        }
        else if (qvr::strings::startsWith(klass, "trigger_"))
        {
            margin = 24.f;
        }
        else if (qvr::strings::startsWith(klass, "item_") || qvr::strings::startsWith(klass, "weapon_") ||
                 qvr::strings::startsWith(klass, "ammo_") || qvr::strings::startsWith(klass, "misc_explobox") ||
                 qvr::strings::startsWith(klass, "monster_") || qvr::strings::startsWith(klass, "path_corner") ||
                 qvr::strings::startsWith(klass, "light_torch") || qvr::strings::startsWith(klass, "light_flame") ||
                 qvr::strings::startsWith(klass, "func_weapon"))
        {
            margin = 40.f;
        }
        else if ((static_cast<int>(e->v.solid) == SOLID_NOT || static_cast<int>(e->v.solid) == SOLID_TRIGGER) &&
                 static_cast<int>(e->v.movetype) == MOVETYPE_NOCLIP)
        {
            return; // a bubble rising (AD's misc_bubble: a noclip trigger), a spark: passing, nothing to keep off
                    // (and where it was at the plan's moment differed from load to load: the plans and their keys,
                    // with it)
        }
        else if (e->v.modelindex > 0.f || static_cast<int>(e->v.solid) != SOLID_NOT)
        {
            margin = 24.f; // anything else there is to see or touch
        }
        else
        {
            return; // lights, info_null, ambient sounds: nothing to keep off
        }
        out.pushBack({lo - glm::vec3{margin + extra} - reach, hi + glm::vec3{margin + extra} + reach, why});
    });
}

// A number the worldspawn sets for Quake VR ("_vr_debris", "_vr_crates": `absent` if it has none): 0 none in this map,
// another number times the chance.
[[nodiscard]] float worldspawnKey(const char* wanted, float absent)
{
    const auto* map = sv.worldmodel;
    if (!map || !map->entities)
    {
        return absent;
    }
    const char* data = COM_Parse(map->entities);
    if (!data || com_token[0] != '{')
    {
        return absent;
    }
    while (true)
    {
        data = COM_Parse(data);
        if (!data || com_token[0] == '}')
        {
            return absent;
        }
        const za::String key = com_token;
        data                 = COM_Parse(data);
        if (!data)
        {
            return absent;
        }
        if (key == wanted)
        {
            return za::max(static_cast<float>(atof(com_token)), 0.f);
        }
    }
}

[[nodiscard]] bool nameInList(const char* list, const char* name)
{
    const za::SizeT len = ZA_STRLEN(name);
    for (const char* p = list; *p;)
    {
        while (*p == ' ' || *p == ',' || *p == ';')
        {
            p++;
        }
        const char* start = p;
        while (*p && *p != ' ' && *p != ',' && *p != ';')
        {
            p++;
        }
        if (static_cast<za::SizeT>(p - start) == len && !q_strncasecmp(start, name, len))
        {
            return true;
        }
    }
    return false;
}

// Rejection reasons, counted for vr_debug_debris.
enum Reason
{
    RNoFloor,
    RSlope,
    RLow,
    RLiquid,
    RCramped,
    RUneven,
    REntity,
    RSpacing,
    RArea,
    RCount
};
constexpr const char* reasonNames[RCount] =
    {"no floor at the wall",
     "sloped",
     "under something or a low wall",
     "liquid",
     "no room",
     "uneven or an edge",
     "by an entity",
     "too near another",
     "the area is full"};

struct Planner
{
    Rng                  rng{};
    za::Vector<float>    skinWeights; // reused across every placement in the plan
    za::Vector<MapFace>  faces;
    FloorGrid            floors;
    za::Vector<Obstacle> obstacles;
    int                  rejected[RCount]{};
    float                worldScale{1.25f};

    // The horizontal half-extent of piece `m` (scaled) along the unit vector `d` (world, horizontal), turned by `yaw`.
    [[nodiscard]] static float halfAlong(const ModelInfo& m, const glm::vec3& scale, bool onSide, float yaw, const glm::vec2& d)
    {
        const glm::vec3 half = (m.hi - m.lo) * 0.5f * scale;
        const float     hx = half.x, hy = onSide ? half.z : half.y;
        const float     c = za::cos(glm::radians(yaw)), s = za::sin(glm::radians(yaw));
        const glm::vec2 ax{c, s}, ay{-s, c};
        return za::abs(glm::dot(d, ax)) * hx + za::abs(glm::dot(d, ay)) * hy;
    }

    // Checks the place of a piece whose middle is over `p` (on the floor at z): room round it, a flat floor of the
    // world under all of it, no liquid, clear of entities. Fills the floor's point and normal.
    [[nodiscard]] bool fits(const ModelInfo& m,
                            const glm::vec3& scale,
                            bool             onSide,
                            float            yaw,
                            glm::vec3        p,
                            glm::vec3&       floor,
                            glm::vec3&       normal,
                            int&             reason)
    {
        const float   height = (onSide ? (m.hi.y - m.lo.y) * scale.y : (m.hi.z - m.lo.z) * scale.z);
        const trace_t down   = worldtrace::serverLine(p + glm::vec3{0.f, 0.f, 6.f}, p - glm::vec3{0.f, 0.f, 6.f});
        if (down.fraction >= 1.f || down.startsolid || down.ent != qcvm->edicts)
        {
            reason = RUneven;
            return false;
        }
        floor  = vec(down.endpos);
        normal = vec(down.plane.normal);
        if (normal.z < 0.9f)
        {
            reason = RSlope;
            return false;
        }
        // Clear of the entities first (no traces; the same answer: every test must pass)
        const glm::vec3 half = (m.hi - m.lo) * 0.5f * scale;
        const float     r    = za::max(half.x, za::max(half.y, half.z));
        if (!clearOfEntities(floor, r, height, reason))
        {
            return false;
        }
        const glm::vec3 mid = floor + glm::vec3{0.f, 0.f, za::max(height * 0.5f, 0.6f)};
        if (worldtrace::contents(floor + glm::vec3{0.f, 0.f, 0.5f}) != CONTENTS_EMPTY ||
            worldtrace::contents(floor + glm::vec3{0.f, 0.f, height + 4.f}) != CONTENTS_EMPTY)
        {
            reason = RLiquid;
            return false;
        }
        // Room round it: along eight ways, its own extent that way and a little more.
        for (int k = 0; k < 8; k++)
        {
            const float     a = static_cast<float>(k) * 0.785398f;
            const glm::vec2 d{za::cos(a), za::sin(a)};
            const float     reach = halfAlong(m, scale, onSide, yaw, d) + 0.3f;
            if (worldtrace::serverLine(mid, mid + glm::vec3{d * reach, 0.f}).fraction < 1.f)
            {
                reason = RCramped;
                return false;
            }
        }
        // Flat under all of it: the floor at its footprint's corners (a little in) as high as under its middle.
        const float c = za::cos(glm::radians(yaw)), s = za::sin(glm::radians(yaw));
        const float hx = half.x * 0.8f, hy = (onSide ? half.z : half.y) * 0.8f;
        for (const glm::vec2 corner : {glm::vec2{hx, hy}, glm::vec2{-hx, hy}, glm::vec2{hx, -hy}, glm::vec2{-hx, -hy}})
        {
            const glm::vec3 at = floor + glm::vec3{c * corner.x - s * corner.y, s * corner.x + c * corner.y, 0.f};
            const trace_t   t  = worldtrace::serverLine(at + glm::vec3{0.f, 0.f, 3.f}, at - glm::vec3{0.f, 0.f, 3.f});
            if (t.fraction >= 1.f || t.startsolid || t.ent != qcvm->edicts || za::abs(t.endpos[2] - floor.z) > 1.f ||
                t.plane.normal[2] < 0.9f)
            {
                reason = RUneven;
                return false;
            }
        }
        // Open above (not under a step or a low ledge).
        if (worldtrace::serverLine(floor + glm::vec3{0.f, 0.f, 0.5f}, floor + glm::vec3{0.f, 0.f, 40.f}).fraction < 1.f)
        {
            reason = RLow;
            return false;
        }
        return true;
    }

    [[nodiscard]] bool clearOfEntities(const glm::vec3& floor, float r, float height, int& reason) const
    {
        for (const Obstacle& o : obstacles)
        {
            if (floor.x + r > o.lo.x && floor.x - r < o.hi.x && floor.y + r > o.lo.y && floor.y - r < o.hi.y &&
                floor.z + height > o.lo.z && floor.z < o.hi.z)
            {
                if (vr_debug_debris.value >= 3)
                {
                    Con_Printf("debris: (%.0f %.0f %.0f) by %s\n", floor.x, floor.y, floor.z, o.why);
                }
                reason = REntity;
                return false;
            }
        }
        return true;
    }

    [[nodiscard]] int pickModel(int kind)
    {
        const auto& models = debrisWorld.get().models;
        float       total  = 0.f;
        for (const ModelInfo& m : models)
        {
            total += m.kind == kind && !m.skinLab.empty() ? m.weight : 0.f;
        }
        float u    = rng.uniform() * total;
        int   last = -1;
        for (int i = 0; i < static_cast<int>(za::getArraySize(models)); i++)
        {
            if (models[i].kind != kind || models[i].skinLab.empty())
            {
                continue;
            }
            last = i;
            u -= models[i].weight;
            if (u <= 0.f)
            {
                return i;
            }
        }
        return last;
    }

    // A skin near the colour of what it lies by: weighted by how near (bricks keenly: a red wall sheds red bricks;
    // rocks loosely: a grey stone on brown earth is no surprise).
    [[nodiscard]] int pickSkin(const ModelInfo& m, const glm::vec3& lab, bool keen)
    {
        const float sigma = keen ? 0.025f : 0.06f, floorWeight = keen ? 0.02f : 0.35f;
        auto&       w = skinWeights;
        w.resize(m.skinLab.size());
        float total = 0.f;
        for (za::SizeT k = 0; k < w.size(); k++)
        {
            glm::vec3 d = m.skinLab[k] - lab;
            d.x *= 0.3f; // lightness counts less than hue: the world's lightmaps and the models' shading differ
            w[k] = floorWeight + za::exp(-glm::dot(d, d) / (sigma * sigma));
            total += w[k];
        }
        float u = rng.uniform() * total;
        for (za::SizeT k = 0; k < w.size(); k++)
        {
            u -= w[k];
            if (u <= 0.f)
            {
                return static_cast<int>(k);
            }
        }
        return static_cast<int>(w.size()) - 1;
    }

    [[nodiscard]] glm::vec3 pickScale(int kind)
    {
        const float spread = za::clamp(vr_debris_size.value, 0.f, 0.6f) * (kind == 2 ? 0.4f : 1.f);
        const float k      = 1.f + spread * (2.f * rng.uniform() - 1.f);
        const float axis   = kind == 2 ? 0.02f : 0.07f; // a little more one way than another
        return glm::vec3{k * (1.f + rng.range(-axis, axis)),
                         k * (1.f + rng.range(-axis, axis)),
                         k * (1.f + rng.range(-axis, axis))} *
               worldScale;
    }
};

// A place at a wall's foot: a point of its bottom edge, the way out of the wall, along it, and what is there.
struct Spot
{
    glm::vec3 at;
    glm::vec2 out, along;
    float     rockWeight, brickWeight;
    glm::vec3 rockLab, brickLab;
    float     light; // the floor's lightmap there (floorLight)
};

// "vr_debris_list [lit]": the pieces in the map now (the server's entities), each with its model, skin, place, whether
// it rests (asleep, on the ground) and the light there (the client's R_LightPoint: 128 is Quake's full light); "lit":
// the brightest first (to find ones to look at).
void list_f()
{
    if (!sv.active)
    {
        return;
    }
    qcvm_t* oldVm = nullptr;
    PR_PushQCVM(&sv.qcvm, &oldVm);
    struct Row
    {
        int        num, light;
        za::String text;
    };
    za::Vector<Row> rows;
    const auto*     view = brushes::materialView();
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t*    e     = EDICT_NUM(i);
        const char* klass = e->free ? "" : PR_GetString(e->v.classname);
        if (ZA_STRCMP(klass, "vr_rock") != 0 && ZA_STRCMP(klass, "vr_brick") != 0)
        {
            continue;
        }
        vec3_t    at{e->v.origin[0], e->v.origin[1], e->v.origin[2] + 4.f};
        const int light = view ? view->lightAt(sv.worldmodel, at) : -1;
        rows.pushBack(
            {i,
             light,
             va("%d %s %s skin %d at (%.1f %.1f %.1f) angles (%.0f %.0f %.0f)%s light %d",
                i,
                klass,
                PR_GetString(e->v.model) + 6,
                static_cast<int>(e->v.skin),
                e->v.origin[0],
                e->v.origin[1],
                e->v.origin[2],
                e->v.angles[0],
                e->v.angles[1],
                e->v.angles[2],
                (static_cast<int>(e->v.flags) & FL_ONGROUND) ? ", resting" : "",
                light)});
    }
    PR_PopQCVM(oldVm);
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "lit"))
    {
        za::stableSort(rows.begin(), rows.end(), [](const Row& a, const Row& b) { return a.light > b.light; });
    }
    for (const Row& r : rows)
    {
        Con_Printf("debris: %s\n", r.text.cStr());
    }
    Con_Printf("debris: %d pieces\n", static_cast<int>(rows.size()));
}

} // namespace

void gatherObstacles(za::Vector<Obstacle>& out, float extra)
{
    obstaclesOf(out, extra);
}

float worldspawnValue(const char* key, float absent)
{
    return worldspawnKey(key, absent);
}

void PlanKey::add(const void* data, za::SizeT bytes)
{
    // Eight bytes a step (a world's light is megabytes), the rest a byte at a time.
    const auto* p = static_cast<const unsigned char*>(data);
    za::SizeT   i = 0;
    for (; i + 8 <= bytes; i += 8)
    {
        za::U64 w;
        ZA_MEMCPY(&w, p + i, 8);
        h = (h ^ w) * 1099511628211ull;
        h ^= h >> 29;
    }
    for (; i < bytes; i++)
    {
        h = (h ^ p[i]) * 1099511628211ull;
    }
}

void PlanKey::add(const char* s)
{
    add(s, s ? ZA_STRLEN(s) + 1 : 0);
}

PlanKey hostedPlanKey()
{
    const progs::ServerVm vm;
    return planKey({});
}
PlanKey planKey(const za::Vector<Obstacle>& obstacles)
{
    PlanKey k;
    k.add(sv.name);
    k.add(com_gamedir);
    k.add(svs.maxclients);
    k.add(qcvm->num_edicts);
    k.add(qcvm->max_edicts);
    // The settings: every cvar of the planners' own (vr_crate*, vr_debris*, vr_place_*: their switches, densities,
    // seeds, limits; not the vr_debug_* reports) and the world's scale, by their values as typed.
    for (const cvar_t* v = Cvar_FindVarAfter("", 0); v; v = v->next)
    {
        if (!ZA_STRNCMP(v->name, "vr_crate", 8) || !ZA_STRNCMP(v->name, "vr_debris", 9) ||
            !ZA_STRNCMP(v->name, "vr_place_", 9) || !ZA_STRCMP(v->name, "vr_world_scale"))
        {
            k.add(v->name);
            k.add(v->string);
        }
    }
    k.add(static_cast<int>(srvrandom::mapSeed())); // (the map's content seed: vr_fresh_map_seeds)
    k.parts[0] = k.h;
    // The map: its entities' text (the worldspawn's keys), geometry, textures and light.
    const qmodel_t* map = sv.worldmodel;
    if (map)
    {
        k.add(map->entities);
        k.add(map->numvertexes);
        for (int i = 0; i < map->numvertexes; i++)
        {
            k.add(map->vertexes[i].position, sizeof(map->vertexes[i].position));
        }
        k.add(map->numplanes);
        for (int i = 0; i < map->numplanes; i++)
        {
            k.add(map->planes[i].normal, sizeof(map->planes[i].normal));
            k.add(map->planes[i].dist);
        }
        k.add(map->numtextures);
        for (int i = 0; i < map->numtextures; i++)
        {
            const texture_t* t = map->textures[i];
            k.add(t ? t->name : "");
            k.add(t ? static_cast<int>(t->width) : 0);
            k.add(t ? static_cast<int>(t->height) : 0);
        }
        const auto* view = brushes::materialView();
        k.add(view ? static_cast<int>(view->settledGeneration()) : 0);
        k.add(map->numsurfaces);
        for (int i = 0; i < map->numsurfaces; i++)
        {
            const msurface_t& s = map->surfaces[i];
            k.add(s.numedges);
            k.add(s.flags);
            k.add(s.styles, sizeof(s.styles));
            k.add(s.extents, sizeof(s.extents));
            if (s.samples && map->lightdata)
            {
                int styles = 0;
                while (styles < MAXLIGHTMAPS && s.styles[styles] != 255)
                {
                    styles++;
                }
                k.add(s.samples,
                      static_cast<za::SizeT>(((s.extents[0] >> 4) + 1) * ((s.extents[1] >> 4) + 1) * 3 * styles));
            }
        }
    }
    k.parts[1] = k.h;
    // The entities as the plan finds them: their boxes and kinds.
    k.add(static_cast<int>(obstacles.size()));
    for (const Obstacle& o : obstacles)
    {
        k.add(&o.lo, sizeof(o.lo));
        k.add(&o.hi, sizeof(o.hi));
        k.add(o.why);
    }
    k.parts[2] = k.h;
    if (vr_debug_crates.value >= 3 || vr_debug_debris.value >= 3) // (which entity's box differs from one load to the next)
    {
        for (const Obstacle& o : obstacles)
        {
            Con_Printf("plan key: %s %.2f %.2f %.2f - %.2f %.2f %.2f\n", o.why, o.lo.x, o.lo.y, o.lo.z, o.hi.x, o.hi.y, o.hi.z);
        }
    }
    return k;
}

bool inList(const char* list, const char* name)
{
    return nameInList(list, name);
}

bool enabledHere()
{
    return vr_debris.value != 0.f && progs::serverReady() && (svs.maxclients == 1 || vr_debris_mp_max.value != 0.f) &&
           !inList(vr_debris_exclude.string, sv.name) && worldspawnValue("_vr_debris") > 0.f;
}

void registerCommands()
{
    Cmd_AddCommand("vr_debris_list", list_f);
}

int plan()
{
    auto& state      = debrisWorld.get();
    auto& models     = state.models;
    auto& planMs     = state.planMs;
    auto& placements = kept.placements;
    state.hasPlan    = false;
    if (!enabledHere())
    {
        if (vr_debug_debris.value && sv.active)
        {
            const char* why = vr_debris.value == 0.f                      ? "vr_debris 0"
                              : svs.maxclients != 1                       ? "multiplayer, vr_debris_mp_max 0"
                              : inList(vr_debris_exclude.string, sv.name) ? "in vr_debris_exclude"
                                                                          : "its worldspawn's _vr_debris is 0";
            Con_Printf("debris: %s: none (%s)\n", sv.name, why);
        }
        return 0;
    }
    const double t0 = Sys_DoubleTime();
    for (ModelInfo& m : models)
    {
        loadModel(m); // (every map: a repainted skin counts at once)
    }

    Planner pl;
    pl.rng.s = hashString(sv.name) ^
               (static_cast<za::U64>(static_cast<za::I64>(vr_debris_seed.value)) * 0x9E3779B97F4A7C15ull) ^
               (static_cast<za::U64>(srvrandom::mapSeed()) * 0xE7037ED1A0B428DBull); // (the map's content seed: 0, as before)
    pl.worldScale      = za::clamp(vr_world_scale.value, 0.5f, 3.f);
    const float chance = za::max(vr_debris_chance.value, 0.f) * worldspawnValue("_vr_debris");
    const bool  rocks = vr_debris_rocks.value != 0.f, bricks = vr_debris_bricks.value != 0.f;

    // The same map, settings and entities as the last plan: its pieces again.
    gatherObstacles(pl.obstacles);
    PlanKey key = planKey(pl.obstacles);
    for (const ModelInfo& m : models)
    {
        key.add(&m.lo, sizeof(m.lo));
        key.add(&m.hi, sizeof(m.hi));
        key.add(m.skinLab.data(), m.skinLab.size() * sizeof(glm::vec3));
    }
    if (vr_debug_debris.value)
    {
        Con_Printf("debris: plan key: settings %08x, map %08x, entities %08x, all %08x\n",
                   static_cast<unsigned>(key.parts[0]),
                   static_cast<unsigned>(key.parts[1]),
                   static_cast<unsigned>(key.parts[2]),
                   static_cast<unsigned>(key.h));
    }
    if (kept.valid && kept.key == key.h)
    {
        state.hasPlan = true;
        planMs        = (Sys_DoubleTime() - t0) * 1000.0;
        if (vr_debug_debris.value || developer.value)
        {
            Con_Printf("debris: %s: %d pieces, the last plan's (the same map, settings and entities); %.1f ms; layout %08x\n",
                       sv.name,
                       static_cast<int>(placements.size()),
                       planMs,
                       layoutHash());
        }
        return static_cast<int>(placements.size());
    }

    kept.valid = false;
    placements.clear();
    // The world's faces, their materials; the floors in a grid.
    const qmodel_t* map = sv.worldmodel;
    pl.faces.reserve(static_cast<za::SizeT>(map->nummodelsurfaces));
    for (int i = 0; i < map->nummodelsurfaces; i++)
    {
        const msurface_t& surf = map->surfaces[map->firstmodelsurface + i];
        if (surf.numedges < 3 || !surf.texinfo)
        {
            continue;
        }
        MapFace f;
        f.normal = vec(surf.plane->normal);
        f.dist   = surf.plane->dist;
        if (surf.flags & SURF_PLANEBACK)
        {
            f.normal = -f.normal;
            f.dist   = -f.dist;
        }
        const int texnum = surf.texinfo->texnum;
        f.texture        = texnum >= 0 && texnum < map->numtextures ? map->textures[texnum] : nullptr;
        f.material       = (surf.flags & (SURF_DRAWSKY | SURF_DRAWTURB))
                               ? Material::None
                               : materialOf(f.texture ? f.texture->name : "");
        for (int k = 0; k < surf.numedges; k++)
        {
            const int e = map->surfedges[surf.firstedge + k];
            const int v = static_cast<int>(e >= 0 ? map->edges[e].v[0] : map->edges[-e].v[1]);
            f.pts.pushBack(vec(map->vertexes[v].position));
        }
        f.surf = map->firstmodelsurface + i;
        pl.faces.pushBack(ZA_MOVE(f));
        if (pl.faces.back().normal.z >= 0.7f && pl.faces.back().material != Material::None)
        {
            pl.floors.add(static_cast<int>(pl.faces.size()) - 1, pl.faces.back());
        }
    }

    // The spots: along each wall's bottom edge, every 16 units, where a floor meets it.
    za::Vector<Spot> spots;
    int              edgesSeen = 0;
    for (za::SizeT fi = 0; fi < pl.faces.size(); fi++)
    {
        const MapFace&  f = pl.faces[fi];
        const glm::vec2 outFull{f.normal};
        if (f.normal.z < -0.3f || f.normal.z > 0.6f || glm::length(outFull) < 0.5f || f.material == Material::None)
        {
            continue;
        }
        float wallRock = 0.f, wallBrick = 0.f;
        switch (f.material)
        {
            case Material::Natural:
                wallRock = 1.f;
                break;
            case Material::Fieldstone:
                wallRock = 0.8f;
                break;
            case Material::Masonry:
                wallRock = 0.25f;
                break;
            case Material::Brick:
                wallBrick = 1.f;
                break;
            default:
                break;
        }
        float lo = 1e9f;
        for (const glm::vec3& p : f.pts)
        {
            lo = za::min(lo, p.z);
        }
        const glm::vec2 out = glm::normalize(outFull);
        for (za::SizeT k = 0; k < f.pts.size(); k++)
        {
            const glm::vec3 a = f.pts[k], b = f.pts[(k + 1) % f.pts.size()];
            if (za::abs(a.z - lo) > 0.5f || za::abs(b.z - lo) > 0.5f || glm::length(b - a) < 8.f)
            {
                continue;
            }
            edgesSeen++;
            const glm::vec3 edge  = b - a;
            const float     len   = glm::length(edge);
            const glm::vec2 along = glm::normalize(glm::vec2{edge});
            // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
            for (float t = 6.f; t < len - 2.f; t += 16.f)
            {
                const glm::vec3 at = a + edge * (t / len);
                // The floor that meets it (a point just out from the wall, at the edge's height).
                const glm::vec3 probe = at + glm::vec3{out * 2.f, 0.f};
                const trace_t   down  = worldtrace::serverLine(probe + glm::vec3{0.f, 0.f, 4.f},
                                                               probe - glm::vec3{0.f, 0.f, 4.f});
                if (down.fraction >= 1.f || down.startsolid || za::abs(down.endpos[2] - at.z) > 1.5f)
                {
                    pl.rejected[RNoFloor]++;
                    continue;
                }
                const int      floorFace  = pl.floors.at(pl.faces, vec(down.endpos));
                const Material floorMat   = floorFace >= 0 ? pl.faces[static_cast<za::SizeT>(floorFace)].material
                                                           : Material::Other;
                const float    floorRock  = floorMat == Material::Natural ? 1.f : 0.f;
                const float    floorBrick = floorMat == Material::Brick ? 0.25f : 0.f;
                Spot           s{};
                s.at          = vec(down.endpos);
                s.out         = out;
                s.along       = along;
                s.rockWeight  = rocks ? za::max(wallRock, floorRock) : 0.f;
                s.brickWeight = bricks ? za::max(wallBrick, floorBrick) : 0.f;
                if (s.rockWeight <= 0.f && s.brickWeight <= 0.f)
                {
                    continue;
                }
                const texture_t* floorTex = floorFace >= 0 ? pl.faces[static_cast<za::SizeT>(floorFace)].texture : nullptr;
                s.rockLab  = colourOf(wallRock >= floorRock ? f.texture : floorTex);
                s.brickLab = colourOf(wallBrick >= floorBrick ? f.texture : floorTex);
                s.light    = floorFace >= 0 ? floorLight(map,
                                                         pl.faces[static_cast<za::SizeT>(floorFace)].surf,
                                                         s.at + glm::vec3{out * 4.f, 0.f})
                                            : 255.f;
                spots.pushBack(s);
            }
        }
    }

    // In a random order (the same each load), so that the limits leave no part of the map favoured.
    for (za::SizeT i = spots.size(); i > 1; i--)
    {
        za::genericSwap(spots[i - 1], spots[pl.rng.next() % i]);
    }

    const int freeEdicts = qcvm->max_edicts - qcvm->num_edicts - static_cast<int>(za::max(vr_debris_edicts_left.value, 0.f));
    int most = za::min(static_cast<int>(za::max(vr_debris_max.value, 0.f)), za::max(freeEdicts, 0));
    if (svs.maxclients != 1 && vr_debris_mp_max.value >= 0.f) // (below 0: as in single player)
    {
        most = za::min(most, static_cast<int>(vr_debris_mp_max.value)); // (each in sight costs every client)
    }
    const float                                areaSize   = za::max(vr_debris_area_size.value, 32.f);
    const int                                  areaMax    = static_cast<int>(za::max(vr_debris_area_max.value, 1.f));
    const float                                spacing    = za::max(vr_debris_spacing.value, 0.f);
    const int                                  clusterMax = za::clamp(static_cast<int>(vr_debris_cluster.value), 1, 6);
    ankerl::unordered_dense::map<za::I64, int> areas;
    za::Vector<glm::vec3>                      anchors;
    int                                        corners = 0, rolled = 0;

    for (const Spot& s : spots)
    {
        if (static_cast<int>(placements.size()) >= most)
        {
            break;
        }
        const float weight = za::max(s.rockWeight, s.brickWeight);
        // Fewer where it is dark (where nobody sees them: the foot of a wall is often the darkest of a room).
        const float dark       = za::clamp(vr_debris_dark.value, 0.f, 1.f);
        const float lit        = dark + (1.f - dark) * za::clamp((s.light - 8.f) / 32.f, 0.f, 1.f);
        const float cornerMult = za::max(vr_debris_corner.value, 0.f);
        // Most spots lose whether in a corner or not: rolled before the traces that tell.
        const float roll = pl.rng.uniform();
        if (roll >= chance * weight * lit * za::max(cornerMult, 1.f))
        {
            continue;
        }
        // A corner: a wall beside the spot, along its own wall (either way).
        const glm::vec3 side   = s.at + glm::vec3{s.out * 6.f, 5.f};
        const bool      corner = worldtrace::serverLine(side, side + glm::vec3{s.along * 20.f, 0.f}).fraction < 1.f ||
                                 worldtrace::serverLine(side, side - glm::vec3{s.along * 20.f, 0.f}).fraction < 1.f;
        if (roll >= chance * weight * lit * (corner ? cornerMult : 1.f))
        {
            continue;
        }
        rolled++;
        const int       kind  = pl.rng.uniform() * (s.rockWeight + s.brickWeight) < s.brickWeight ? 2 : 1;
        const glm::vec3 lab   = kind == 2 ? s.brickLab : s.rockLab;
        bool            first = true;
        const int       n     = za::min(clusterMax,
                                        1 + (pl.rng.uniform() < (corner ? 0.5f : 0.3f)) +
                                            (pl.rng.uniform() < (corner ? 0.25f : 0.1f)));
        glm::vec3       anchor{0.f};
        float           anchorHalf = 0.f;
        za::Vector<za::Pair<glm::vec3, float>> cluster;
        for (int piece = 0; piece < n && static_cast<int>(placements.size()) < most; piece++)
        {
            Placement p{};
            p.model = pl.pickModel(kind);
            if (p.model < 0)
            {
                break;
            }
            const ModelInfo& m  = models[p.model];
            p.scale             = pl.pickScale(kind);
            p.onSide            = kind == 2 && pl.rng.uniform() < 0.2f;
            const float wallYaw = glm::degrees(za::atan2(s.along.y, s.along.x));
            p.yaw = kind == 2 && pl.rng.uniform() < 0.5f ? wallYaw + pl.rng.range(-20.f, 20.f) : pl.rng.range(0.f, 360.f);
            const float half          = Planner::halfAlong(m, p.scale, p.onSide, p.yaw, s.out);
            const float halfAlongWall = Planner::halfAlong(m, p.scale, p.onSide, p.yaw, s.along);
            glm::vec3   at;
            if (first)
            {
                at = s.at + glm::vec3{s.out * (half + pl.rng.range(0.3f, 1.5f)), 0.f};
            }
            else
            {
                // Beside the first, along the wall, or just out from it.
                const float dir = pl.rng.uniform() < 0.5f ? -1.f : 1.f;
                const float gap = anchorHalf + halfAlongWall + pl.rng.range(0.3f, 2.5f);
                at = anchor + glm::vec3{s.along * (dir * gap), 0.f} + glm::vec3{s.out * pl.rng.range(-0.5f, 2.f), 0.f};
                at = s.at + glm::vec3{s.out * za::max(glm::dot(glm::vec2{at - s.at}, s.out), half + 0.3f), 0.f} +
                     glm::vec3{s.along * glm::dot(glm::vec2{at - s.at}, s.along), 0.f};
            }
            at.z  = s.at.z;
            p.yaw = za::fmod(p.yaw + 360.f, 360.f);
            glm::vec3   floor, normal;
            int         reason = RCount;
            const float r      = za::max(half, halfAlongWall);
            bool        ok     = pl.fits(m, p.scale, p.onSide, p.yaw, at, floor, normal, reason);
            if (ok)
            {
                for (const auto& [c, cr] : cluster)
                {
                    if (glm::length(glm::vec2{c - floor}) < cr + r * 0.9f)
                    {
                        ok     = false;
                        reason = RCramped;
                    }
                }
            }
            if (ok && first)
            {
                for (const glm::vec3& a : anchors)
                {
                    if (glm::length(a - floor) < spacing)
                    {
                        ok     = false;
                        reason = RSpacing;
                        break;
                    }
                }
            }
            const za::I64 area = (static_cast<za::I64>(za::floor(floor.x / areaSize)) << 42) ^
                                 (static_cast<za::I64>(za::floor(floor.y / areaSize)) << 21) ^
                                 (static_cast<za::I64>(za::floor(floor.z / areaSize)) & 0x1fffff);
            if (ok && areas[area] >= areaMax)
            {
                ok     = false;
                reason = RArea;
            }
            if (!ok)
            {
                pl.rejected[reason]++;
                if (first)
                {
                    break; // the spot itself won't do
                }
                continue;
            }
            p.floor  = floor;
            p.normal = normal;
            p.out    = s.out;
            p.skin   = pl.pickSkin(m, lab, kind == 2);
            placements.pushBack(p);
            areas[area]++;
            cluster.emplaceBack(floor, r);
            if (first)
            {
                anchors.pushBack(floor);
                anchor     = floor;
                anchorHalf = halfAlongWall;
                first      = false;
                corners += corner;
            }
        }
    }

    kept.valid    = true;
    kept.key      = key.h;
    state.hasPlan = true;

    if (vr_debug_debris.value || developer.value)
    {
        int numRocks = 0;
        for (const Placement& p : placements)
        {
            numRocks += models[p.model].kind == 1;
        }
        Con_Printf(
            "debris: %s: %d pieces (%d rocks, %d bricks; %d spots in corners) from %d spots on %d wall edges, %d "
            "rolled; limit %d (%d entities, %d free); %.1f ms; layout %08x\n",
            sv.name,
            static_cast<int>(placements.size()),
            numRocks,
            static_cast<int>(placements.size()) - numRocks,
            corners,
            static_cast<int>(spots.size()),
            edgesSeen,
            rolled,
            most,
            qcvm->num_edicts,
            qcvm->max_edicts - qcvm->num_edicts,
            (Sys_DoubleTime() - t0) * 1000.0,
            layoutHash());
        planMs = (Sys_DoubleTime() - t0) * 1000.0;
        if (vr_debug_debris.value >= 1)
        {
            za::String why;
            for (int r = 0; r < RCount; r++)
            {
                if (pl.rejected[r])
                {
                    why += va("%s%d %s", why.empty() ? "" : ", ", pl.rejected[r], reasonNames[r]);
                }
            }
            Con_Printf("debris: rejected: %s\n", why.empty() ? "none" : why.cStr());
        }
        if (vr_debug_debris.value >= 2)
        {
            for (za::SizeT i = 0; i < placements.size(); i++)
            {
                const Placement& p = placements[i];
                Con_Printf("debris: %d %s skin %d at (%.1f %.1f %.1f) yaw %.0f%s size %.2f, out (%.2f %.2f)\n",
                           static_cast<int>(i),
                           models[p.model].name() + 6,
                           p.skin,
                           p.floor.x,
                           p.floor.y,
                           p.floor.z,
                           p.yaw,
                           p.onSide ? " on its side" : "",
                           p.scale.x / pl.worldScale,
                           p.out.x,
                           p.out.y);
            }
        }
    }
    return static_cast<int>(placements.size());
}

const char* modelOf(int i)
{
    const auto& placements = kept.placements;
    const auto& models     = debrisWorld.get().models;
    return debrisWorld.get().hasPlan && kept.valid && i >= 0 && i < static_cast<int>(placements.size())
               ? models[placements[static_cast<za::SizeT>(i)].model].name()
               : "";
}

namespace
{

// Rests `e` (model `m`, its scale and angles set) on `floor`, up `n`: its lowest corner there (along n), its box round
// it as it lies, on the ground and still.
void restOn(edict_t* e, const glm::vec3& floor, const glm::vec3& n, const ModelInfo& m, const glm::vec3& scale)
{
    const glm::mat3        drawn = held::axesFromAngles(e->v.angles, false);
    za::Vector<glm::vec3>& verts = debrisScratch.verts;
    glm::vec3              lo{1e9f}, hi{-1e9f};
    float                  lowest = 0.f;
    if (held::drawnVertices(e, verts) && !verts.empty())
    {
        lowest = 1e9f;
        for (const glm::vec3& v : verts)
        {
            const glm::vec3 w = drawn * v;
            lowest            = za::min(lowest, glm::dot(w, n));
            lo                = glm::min(lo, w);
            hi                = glm::max(hi, w);
        }
    }
    else
    {
        lo     = m.lo * scale;
        hi     = m.hi * scale;
        lowest = lo.z;
    }
    const glm::vec3 origin = floor - n * lowest + n * 0.02f;
    for (int k = 0; k < 3; k++)
    {
        e->v.origin[k] = origin[k];
        e->v.mins[k]   = lo[k];
        e->v.maxs[k]   = hi[k];
        e->v.size[k]   = hi[k] - lo[k];
    }
    e->v.flags        = static_cast<float>(static_cast<int>(e->v.flags) | FL_ONGROUND);
    e->v.groundentity = EDICT_TO_PROG(qcvm->edicts);
    e->v.velocity[0] = e->v.velocity[1] = e->v.velocity[2] = 0.f;
    SV_LinkEdict(e, false);
}

} // namespace

int put(edict_t* e, int i)
{
    const auto& placements = kept.placements;
    const auto& models     = debrisWorld.get().models;
    if (!debrisWorld.get().hasPlan || !kept.valid || i < 0 || i >= static_cast<int>(placements.size()))
    {
        return 0;
    }
    const Placement&           p = placements[static_cast<za::SizeT>(i)];
    const progs::FieldOffsets& f = fields();
    e->v.skin                    = static_cast<float>(p.skin);
    e->v.frame                   = 0.f;
    progs::setFieldVec(e, f.model_scale, p.scale - glm::vec3{1.f});

    // Its turn: its base on the floor (up the floor's normal), turned by its yaw about it; a brick on its side has its
    // width up.
    const glm::vec3 n = glm::normalize(p.normal);
    const glm::vec3 f0{za::cos(glm::radians(p.yaw)), za::sin(glm::radians(p.yaw)), 0.f};
    const glm::vec3 fwd  = glm::normalize(f0 - n * glm::dot(f0, n));
    const glm::mat3 axes = p.onSide ? glm::mat3{fwd, n, glm::cross(fwd, n)} : glm::mat3{fwd, glm::cross(n, fwd), n};
    held::anglesFromAxes(axes, e->v.angles, false);

    restOn(e, p.floor, n, models[p.model], p.scale);
    return models[p.model].kind;
}

int putPlaced(edict_t* e)
{
    auto&      models = debrisWorld.get().models;
    const auto id     = modelmeta::identifyPath(PR_GetString(e->v.model));
    const auto m      = za::findIf(models, models + za::getArraySize(models), [&](const ModelInfo& info) {
        return info.id == id;
    });
    if (m == (models + za::getArraySize(models)))
    {
        return 0;
    }
    if (!m->loaded)
    {
        loadModel(*m); // (its box, if its vertices can't be had)
    }
    // As big as the pieces lying about (pickScale's middle), level, turned by its "angle".
    const glm::vec3 scale{za::clamp(vr_world_scale.value, 0.5f, 3.f)};
    progs::setFieldVec(e, fields().model_scale, scale - glm::vec3{1.f});
    e->v.frame          = 0.f;
    const float     yaw = glm::radians(e->v.angles[1]);
    const glm::vec3 up{0.f, 0.f, 1.f};
    const glm::vec3 fwd{za::cos(yaw), za::sin(yaw), 0.f};
    held::anglesFromAxes(glm::mat3{fwd, glm::cross(up, fwd), up}, e->v.angles, false);
    restOn(e, geom::vec(e->v.origin), up, *m, scale);
    return m->kind;
}

namespace
{
bool looseClass(edict_t* e)
{
    const char* name = PR_GetString(e->v.classname);
    return !q_strcasecmp(name, "vr_rock") || !q_strcasecmp(name, "vr_brick") || !q_strcasecmp(name, "vr_crate_piece");
}

bool expendable(edict_t* e)
{
    // A thrown piece has zero speed at the top of its arc. Only recycle resting props.
    const auto& f = fields();
    if (!looseClass(e) || e->v.owner || !e->v.modelindex || static_cast<int>(e->v.movetype) != MOVETYPE_TOSS ||
        !(static_cast<int>(e->v.flags) & FL_ONGROUND) || static_cast<int>(e->v.solid) == SOLID_NOT ||
        f.carry_player < 0 || progs::fieldInt(e, f.carry_player) || glm::length(geom::vec(e->v.velocity)) >= 5.f)
        return false;
    // A slack grappling rope can leave its target at rest on the ground.
    for (int i = edictindex::nextClassname(0, "hook"); i; i = edictindex::nextClassname(i, "hook"))
        if (EDICT_NUM(i)->v.enemy == EDICT_TO_PROG(e))
            return false;
    return true;
}

int skinFor(const ModelInfo& model, const char* wall)
{
    if (model.skinLab.empty())
        return 0; // no map-scatter plan on this map. Never read a file mid-combat.
    const auto* map = sv.worldmodel;
    for (int i = 0; i < map->numtextures; ++i)
    {
        const auto* t = map->textures[i];
        if (!t || q_strcasecmp(t->name, wall))
            continue;
        const auto lab  = colourOf(t);
        float      best = 1e9f;
        int        skin = 0;
        for (za::SizeT k = 0; k < model.skinLab.size(); ++k)
        {
            const auto  delta    = lab - model.skinLab[k];
            const float distance = glm::dot(delta, delta);
            if (distance < best)
            {
                best = distance;
                skin = static_cast<int>(k);
            }
        }
        return skin;
    }
    return 0;
}
} // namespace

edict_t* looseAt(int index)
{
    return index >= 0 && index < looseLimit ? debrisWorld.get().loose[index].get() : nullptr;
}

static void ejectPiece(const carveview::Burst& h, bool second)
{
    using blastcarve::Material;
    // A broad second-stage chop can already break a thin board free. Blind
    // pits need a larger bite. A nail puncture never sheds a full-sized prop.
    if (!vr_geomod_loose.value || h.radius < (h.through() ? 12.f : 13.f) || !h.texture[0] ||
        h.effect == carveview::Effect::None)
        return;
    const auto marks = geomodtex::marksOf(h.texture);
    const auto mat   = blastcarve::materialOf(h.texture, marks);
    const bool wood  = mat == Material::Wood;
    const bool brick = mat == Material::Brick;
    if (second && !brick)
        return;
    if (!brick && h.radius < (h.through() ? 14.f : 19.f))
        return;
    if (marks.debris <= 0.f || (!wood && !brick && mat != Material::Stone && mat != Material::Rock))
        return;

    const progs::ServerVm vm;
    if (progs::spareEdicts() <= za::max(64.f, vr_debris_edicts_left.value))
        return;
    auto& w     = debrisWorld.get();
    int   limit = looseLimit;
    if (svs.maxclients > 1)
    {
        limit = 4;
        if (vr_debris_mp_max.value >= 0.f)
        {
            const int placed = w.hasPlan ? static_cast<int>(kept.placements.size()) : 0;
            limit            = za::min(limit, static_cast<int>(vr_debris_mp_max.value) - placed);
        }
    }
    int slot = -1;
    for (int i = 0; i < limit; ++i)
    {
        const int j = (w.cursor + i) % limit;
        if (!w.loose[j])
        {
            slot = j;
            break;
        }
        if (slot < 0 && expendable(w.loose[j].get()))
            slot = j;
    }
    if (slot < 0)
        return;

    const za::U32 seed     = h.seed ^ (second ? 1u : 0u);
    const auto&   model    = w.models[brick ? 7 + (seed & 1u) : seed % 5u];
    const char*   name     = wood ? "progs/vr_plank3.mdl" : model.name();
    const auto&   precache = sv.model_precache;
    const auto&   models   = sv.models;
    int           index    = 1;
    while (index < MAX_MODELS && precache[index] && q_strcasecmp(precache[index], name))
        ++index;
    if (index >= MAX_MODELS || !precache[index] || !models[index])
        return;

    const glm::vec3 scale{wood ? 0.f : za::clamp(vr_world_scale.value, 0.5f, 3.f) - 1.f};
    glm::vec3       lo{}, hi{};
    held::modelBox(models[index], scale, {}, {}, lo, hi);
    // Quake rounds boxes this small up to a player hull outside the cut.
    // Check the way out and the model's corners with hull 0, as for map debris.
    auto normal = h.normal;
    // A second brick uses a separate path and a free slot, never another eviction.
    if (second && w.loose[slot])
        return;
    const auto offset = second ? glm::cross(normal, glm::vec3{0.f, 0.f, 1.f}) * 16.f : glm::vec3{};
    auto       at     = h.at + normal * 20.f + offset;
    const auto clear  = [](const glm::vec3& a, const glm::vec3& b)
    {
        const auto tr = worldtrace::serverLine(a, b, nullptr, MOVE_NORMAL);
        return !tr.startsolid && tr.fraction == 1.f;
    };
    const auto fits = [&](const glm::vec3& mouth)
    {
        if (!clear(mouth + normal, at))
            return false;
        for (int i = 0; i < 8; ++i)
            if (!clear(at, at + glm::vec3{i & 1 ? hi.x : lo.x, i & 2 ? hi.y : lo.y, i & 4 ? hi.z : lo.z}))
                return false;
        return true;
    };
    if (!fits(h.at))
    {
        // With the player close enough to chop, the entry is often occupied.
        // A confirmed exit offers another clear path for the same single piece.
        if (!h.through())
            return;
        normal = -normal;
        at     = h.tip + normal * 20.f + offset;
        if (!fits(h.tip))
            return;
    }

    if (edict_t* old = w.loose[slot].get())
        ED_Free(old);
    edict_t* e      = ED_Alloc();
    e->v.model      = PR_SetEngineString(precache[index]);
    e->v.modelindex = static_cast<float>(index);
    e->v.skin       = wood ? 0.f : static_cast<float>(skinFor(model, h.texture));
    geom::store(at, e->v.origin);
    geom::store(lo, e->v.mins);
    geom::store(hi, e->v.maxs);
    geom::store(hi - lo, e->v.size);
    progs::setFieldVec(e, fields().model_scale, scale);
    qc::VR_Loose_Setup(e, wood ? 0 : model.kind);
    // The impact cannot score a second hit. Only a subsequent deliberate throw arms damage.
    geom::store(normal * 82.f + offset * 3.f + glm::vec3{0.f, 0.f, 53.f}, e->v.velocity);
    progs::setFieldVec(e, fields().vr_spin, {3.f, seed & 1u ? -5.f : 5.f, 1.5f});
    SV_LinkEdict(e, false);
    w.loose[slot] = EntRef{e};
    w.cursor      = (slot + 1) % limit;
}

void eject(const carveview::Burst& h)
{
    ejectPiece(h, false);
    if ((h.effect == carveview::Effect::Blast || h.effect == carveview::Effect::Blow) && h.radius >= 24.f &&
        glm::abs(h.normal.z) < 0.7f)
        ejectPiece(h, true);
}

void appendLoose(za::String& text)
{
    const auto& w = debrisWorld.get();
    for (int i = 0; i < looseLimit; ++i)
    {
        const auto& ref = w.loose[(w.cursor + i) % looseLimit];
        if (ref)
            text += va("// qvrworld loose %d\n", ref.number());
    }
}

void restoreLoose(const za::Vector<za::String>& lines)
{
    auto& w = debrisWorld.get();
    int   n = 0;
    for (const auto& line : lines)
    {
        int id = 0;
        if (n < looseLimit && sscanf(line.cStr(), "loose %d", &id) == 1)
            if (auto* e = progs::edictAt(id); e && looseClass(e))
                w.loose[n++] = EntRef{e};
    }
    w.cursor = n % looseLimit;
}

void beforeLoad()
{
    debrisWorld.get().spawnStart = Sys_DoubleTime();
}

void afterLoad()
{
    auto&      spawnStart = debrisWorld.get().spawnStart;
    const auto planMs     = debrisWorld.get().planMs;
    if (vr_debug_debris.value && spawnStart > 0.0)
    {
        Con_Printf("debris: %s: the server spawned in %.1f ms (%d entities; placing the pieces %.1f ms)\n",
                   sv.name,
                   (Sys_DoubleTime() - spawnStart) * 1000.0,
                   qcvm->num_edicts,
                   planMs);
    }
    spawnStart = 0.0;
}

} // namespace qvr::debris

extern "C" void VR_OnMakeStatic(edict_t* ent)
{
    using namespace qvr::debris;
    if (sv.state != ss_loading || !ent)
    {
        return;
    }
    const glm::vec3 o  = vec(ent->v.origin);
    const glm::vec3 lo = glm::min(vec(ent->v.mins), glm::vec3{-16.f}), hi = glm::max(vec(ent->v.maxs), glm::vec3{16.f});
    debrisWorld.get().statics.pushBack({o + lo, o + hi, PR_GetString(ent->v.classname)});
}
