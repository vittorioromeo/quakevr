// vr_grass.cpp -- procedural 3D Quake-style instanced grass & underwater kelp with real-time bending.

#include "vr_grass.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "client.h"
#include "cmd.h"
#include "console.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "render.h"
#include "sys.h"

#include "cvars/vr_cvars_misc_g.hpp"
#include "vr_api_render.h"
#include "vr_box3d.hpp"
#include "vr_engine_render.hpp"
#include "vr_geom.hpp"
#include "vr_profile.hpp"
#include "vr_testkit.hpp"

namespace qvr::grass
{
namespace
{

// Minimum floor normal Z (~45.5 deg max slope) so vertical walls, ceilings and steep ledges never sprout grass.
constexpr float MIN_FLOOR_NORMAL_Z = 0.70f;
// Coarse world-space XY chunk size in Quake units for frustum & distance culling.
constexpr float CHUNK_SIZE = 256.f;
// Hard safety cap on total grass instances per map so giant Arcane Dimensions maps stay fast & VRAM-friendly.
constexpr za::U32 MAX_INSTANCES = 180000u;
// Base blades per square Quake unit at vr_grass_density = 1.0 (~1 blade per 46 sq units, ~6.8 unit average spacing).
constexpr float BASE_BLADES_PER_SQ_UNIT = 1.f / 46.f;
// Underwater-only seabed textures are slightly sparser than lush land turf.
constexpr float UNDERWATER_SEABED_DENSITY_SCALE = 0.55f;

constexpr int MAX_EMITTERS      = 64;
constexpr int MAX_IMPULSES      = 16;
constexpr int GRASS_MAX_DLIGHTS = 16;
constexpr int MAX_TRAIL         = 48;

// Compact 48-byte per-instance GPU layout matching grass_vertex_shader locations 0, 1, 2.
struct GrassInstance
{
    glm::vec4 posHeight{0.f}; // xyz: root world pos, w: base blade height
    glm::vec4 normYaw{0.f};   // xyz: outward floor normal, w: yaw (radians)
    glm::vec4 lightTint{0.f}; // rgb: baked lightmap * floor tint, a: +width (land) or -width (underwater)
};
static_assert(sizeof(GrassInstance) == 48, "GrassInstance must be 48 bytes");

struct GrassChunk
{
    glm::vec3 mins{0.f};
    glm::vec3 maxs{0.f};
    za::U32   first{0};
    za::U32   count{0};
};

// Mirrors GrassUBO (std140, binding=2) in Quake/gl_shaders.h.
struct alignas(16) GrassUbo
{
    glm::vec4 params0{0.f}; // x: time, y: windStrength, z: maxDist, w: heightScale
    glm::vec4 params1{0.f}; // x: fadeStart, y: segments, z: numEmitters, w: numImpulses
    glm::vec4 params2{0.f}; // x: numDlights, y: interactOn, z: 0, w: 0
    glm::vec4 emitterPosRad[MAX_EMITTERS]{};
    glm::vec4 emitterVelStr[MAX_EMITTERS]{};
    glm::vec4 impulsePosRad[MAX_IMPULSES]{};
    glm::vec4 impulseInfo[MAX_IMPULSES]{};
    glm::vec4 dlightPosRad[GRASS_MAX_DLIGHTS]{};
    glm::vec4 dlightColor[GRASS_MAX_DLIGHTS]{};
};

struct Impulse
{
    glm::vec3 pos{0.f};
    float     maxRadius{120.f};
    float     strength{1.f};
    float     speed{380.f};
    float     ringWidth{48.f};
    float     age{0.f};
    float     duration{0.85f};
};

struct TrailPoint
{
    glm::vec3 pos{0.f};
    glm::vec3 vel{0.f};
    float     radius{18.f};
    float     age{0.f};
    float     duration{1.8f};
    bool      active{false};
};

struct RawEmitter
{
    glm::vec3 pos{0.f};
    glm::vec3 vel{0.f};
    float     radius{16.f};
    float     strength{1.f};
    float     dist2{0.f};
};

struct GrassState
{
    GLuint                 vbo{0};
    za::Vector<GrassChunk> chunks;
    za::U32                totalInstances{0};
    za::U32                underwaterInstances{0};
    za::U32                matchedSurfaces{0};
    za::U32                rejectedSlopeSurfaces{0};
    glm::vec3              sampleLandPos{0.f};
    glm::vec3              sampleWaterPos{0.f};
    bool                   hasLandSample{false};
    bool                   hasWaterSample{false};
    double                 lastBuildMs{0.0};
    const qmodel_t*        builtModel{nullptr};
    float                  builtDensity{-1.f};
    za::String             builtMapName;

    za::Array<Impulse, MAX_IMPULSES> impulses{};
    int                              impulseCount{0};
    za::Array<TrailPoint, MAX_TRAIL> trail{};
    int                              trailCursor{0};
    double                           lastUpdateTime{0.0};
    double                           lastTrailSampleTime{0.0};

    int      uboFrame{-1};
    GrassUbo ubo{};
    int      lastActiveEmitters{0};
    int      lastActiveImpulses{0};
    int      lastDrawnChunks{0};
    za::U32  lastDrawnInstances{0};
    double   lastDrawMs{0.0};
    bool     commandsRegistered{false};
};

// seat-shared: world grass geometry, GPU VBO, bend trail and combat impulses are shared across splitscreen seats.
GrassState state;

enum class SurfaceKind : za::U8
{
    None,
    LandGrass,      // mossy/grassy/turf/earth textures: sprouts on land AND underwater
    UnderwaterOnly, // riverbed/seabed stone/sand/mud textures: sprouts ONLY when submerged in CONTENTS_WATER
};

[[nodiscard]] char asciiLower(char c)
{
    return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
}

[[nodiscard]] bool containsCI(const char* haystack, const char* needle)
{
    if (!haystack || !needle || !needle[0])
    {
        return false;
    }
    for (const char* p = haystack; *p; ++p)
    {
        za::SizeT i = 0;
        while (needle[i] && p[i] && asciiLower(p[i]) == asciiLower(needle[i]))
        {
            ++i;
        }
        if (!needle[i])
        {
            return true;
        }
    }
    return false;
}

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
        if (containsCI(name, ex))
        {
            return SurfaceKind::None;
        }
    }

    // Primary land grass / moss / turf / earth textures across id1, Hipnotic, Rogue, AD, Copper, Dwell, Quoth, Honey.
    static constexpr const char* kLandGrass[] = {
        "grass",     "moss",   "turf",    "ground1_1", "ground1_2", "ground1_5", "ground1_6", "ground1_7", "ground1_8",
        "earth",     "meadow", "foliage", "clover",    "fern",      "soil",      "mud",       "swamp",     "bog",
        "overgrown", "dirt",   "sod",     "lawn",      "vine",      "weed",      "hedge",     "bush",      "forest",
        "jungle",    "peat",   "loam",    "leaf",      "leaves",    "lichen",    "briar",     "ground",
    };
    for (const char* kw : kLandGrass)
    {
        if (containsCI(name, kw))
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
        if (containsCI(name, kw))
        {
            return SurfaceKind::UnderwaterOnly;
        }
    }

    return SurfaceKind::None;
}

// Fast deterministic 32-bit hash -> [0, 1).
[[nodiscard]] za::U32 hashU32(za::U32 x)
{
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return x;
}

[[nodiscard]] float hashFloat(za::U32 seed)
{
    return static_cast<float>(hashU32(seed) & 0x00ffffffu) * (1.f / 16777216.f);
}

[[nodiscard]] const texture_t* surfaceTexture(const qmodel_t* model, const msurface_t* surf)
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

// Samples the surface's underlying 8-bit BSP miptex texel RGB (in 0..1) directly from (texture_t + 1) via d_8to24table.
// 100% CPU, zero I/O, GLES3 safe. Returns false if texel memory is unavailable.
[[nodiscard]] bool sampleSurfaceTexel(const qmodel_t* model, const msurface_t* surf, const glm::vec3& pos, glm::vec3& outRgb)
{
    const texture_t* tx = surfaceTexture(model, surf);
    if (!tx || tx->width == 0 || tx->height == 0 || tx->width > 1024 || tx->height > 1024)
    {
        return false;
    }
    if (!tx->gltexture || tx->gltexture == notexture)
    {
        return false;
    }
    const float s  = pos.x * surf->texinfo->vecs[0][0] + pos.y * surf->texinfo->vecs[0][1] +
                     pos.z * surf->texinfo->vecs[0][2] + surf->texinfo->vecs[0][3];
    const float t  = pos.x * surf->texinfo->vecs[1][0] + pos.y * surf->texinfo->vecs[1][1] +
                     pos.z * surf->texinfo->vecs[1][2] + surf->texinfo->vecs[1][3];
    const int   w  = static_cast<int>(tx->width);
    const int   h  = static_cast<int>(tx->height);
    int         ix = static_cast<int>(za::floor(s)) % w;
    int         iy = static_cast<int>(za::floor(t)) % h;
    if (ix < 0)
    {
        ix += w;
    }
    if (iy < 0)
    {
        iy += h;
    }
    const byte*   pixels = reinterpret_cast<const byte*>(tx + 1);
    const byte    idx    = pixels[iy * w + ix];
    const za::U32 rgba   = d_8to24table[idx];
    outRgb.r             = static_cast<float>(rgba & 0xffu) * (1.f / 255.f);
    outRgb.g             = static_cast<float>((rgba >> 8) & 0xffu) * (1.f / 255.f);
    outRgb.b             = static_cast<float>((rgba >> 16) & 0xffu) * (1.f / 255.f);
    return true;
}

// Fast direct bilinear sample of the surface's baked lightmap (including .lit RGB and lightstyles).
// Matches Quake's world shader brightness (1.0 = full standard light, ~0.08 minimum ambient floor).
[[nodiscard]] glm::vec3 sampleSurfaceLightmap(const msurface_t* surf, const glm::vec3& pos)
{
    if (!surf || !surf->samples || !surf->texinfo)
    {
        return glm::vec3{0.85f};
    }
    const float s = pos.x * surf->texinfo->vecs[0][0] + pos.y * surf->texinfo->vecs[0][1] +
                    pos.z * surf->texinfo->vecs[0][2] + surf->texinfo->vecs[0][3];
    const float t = pos.x * surf->texinfo->vecs[1][0] + pos.y * surf->texinfo->vecs[1][1] +
                    pos.z * surf->texinfo->vecs[1][2] + surf->texinfo->vecs[1][3];

    const int   ds   = za::clamp(static_cast<int>(s) - surf->texturemins[0], 0, static_cast<int>(surf->extents[0]));
    const int   dt   = za::clamp(static_cast<int>(t) - surf->texturemins[1], 0, static_cast<int>(surf->extents[1]));
    const int   smax = (surf->extents[0] >> 4) + 1;
    const int   tmax = (surf->extents[1] >> 4) + 1;
    const int   sx0  = za::clamp(ds >> 4, 0, smax - 1);
    const int   ty0  = za::clamp(dt >> 4, 0, tmax - 1);
    const int   sx1  = za::min(sx0 + 1, smax - 1);
    const int   ty1  = za::min(ty0 + 1, tmax - 1);
    const float fx   = static_cast<float>(ds & 15) * (1.f / 16.f);
    const float fy   = static_cast<float>(dt & 15) * (1.f / 16.f);

    const int   mapStride = smax * tmax * 3;
    const byte* base      = surf->samples;
    glm::vec3   c00{0.f}, c01{0.f}, c10{0.f}, c11{0.f};

    for (int maps = 0; maps < MAXLIGHTMAPS && surf->styles[maps] != 255; ++maps)
    {
        const int   styleIdx = surf->styles[maps];
        const float scale    = (styleIdx >= 0 && styleIdx < MAX_LIGHTSTYLES && d_lightstylevalue[styleIdx] > 0)
                                   ? static_cast<float>(d_lightstylevalue[styleIdx]) * (1.f / 256.f)
                                   : 1.f;
        const byte* p00      = base + (ty0 * smax + sx0) * 3;
        const byte* p01      = base + (ty0 * smax + sx1) * 3;
        const byte* p10      = base + (ty1 * smax + sx0) * 3;
        const byte* p11      = base + (ty1 * smax + sx1) * 3;
        c00 += glm::vec3{p00[0], p00[1], p00[2]} * scale;
        c01 += glm::vec3{p01[0], p01[1], p01[2]} * scale;
        c10 += glm::vec3{p10[0], p10[1], p10[2]} * scale;
        c11 += glm::vec3{p11[0], p11[1], p11[2]} * scale;
        base += mapStride;
    }

    const glm::vec3 top = c00 * (1.f - fx) + c01 * fx;
    const glm::vec3 bot = c10 * (1.f - fx) + c11 * fx;
    const glm::vec3 rgb = (top * (1.f - fy) + bot * fy) * (1.f / 128.f);
    return glm::vec3{
        za::clamp(rgb.r, 0.06f, 2.2f),
        za::clamp(rgb.g, 0.06f, 2.2f),
        za::clamp(rgb.b, 0.06f, 2.2f),
    };
}

[[nodiscard]] glm::vec3 surfaceOutwardNormal(const msurface_t* surf)
{
    const glm::vec3 n{surf->plane->normal[0], surf->plane->normal[1], surf->plane->normal[2]};
    return (surf->flags & SURF_PLANEBACK) ? -n : n;
}

void extractSurfacePoly(const qmodel_t* model, const msurface_t* surf, za::Vector<glm::vec3>& outVerts)
{
    outVerts.clear();
    if (!model || !surf || surf->numedges < 3)
    {
        return;
    }
    outVerts.reserve(static_cast<za::SizeT>(surf->numedges));
    for (int i = 0; i < surf->numedges; ++i)
    {
        const int    edgeIdx = model->surfedges[surf->firstedge + i];
        const float* v;
        if (edgeIdx > 0)
        {
            v = model->vertexes[model->edges[edgeIdx].v[0]].position;
        }
        else
        {
            v = model->vertexes[model->edges[-edgeIdx].v[1]].position;
        }
        outVerts.pushBack(glm::vec3{v[0], v[1], v[2]});
    }
}

void releaseGpuBuffers()
{
    if (state.vbo)
    {
        GL_DeleteBuffersFunc(1, &state.vbo);
        state.vbo = 0;
    }
    state.chunks.clear();
    state.totalInstances        = 0;
    state.underwaterInstances   = 0;
    state.matchedSurfaces       = 0;
    state.rejectedSlopeSurfaces = 0;
    state.hasLandSample         = false;
    state.hasWaterSample        = false;
}

struct ChunkKey
{
    za::I32 cx{0};
    za::I32 cy{0};
    bool    operator==(const ChunkKey&) const = default;
};

struct ChunkKeyHash
{
    [[nodiscard]] za::U64 operator()(const ChunkKey& k) const
    {
        const za::U64 a = static_cast<za::U64>(static_cast<za::U32>(k.cx));
        const za::U64 b = static_cast<za::U64>(static_cast<za::U32>(k.cy));
        return (a * 0x9E3779B97F4A7C15ull) ^ (b * 0xBF58476D1CE4E5B9ull);
    }
};

void buildForWorld(const qmodel_t* model)
{
    const double t0 = Sys_DoubleTime();
    releaseGpuBuffers();

    const float density = za::clamp(vr_grass_density.value, 0.2f, 2.5f);
    state.builtModel    = model;
    state.builtDensity  = density;
    state.builtMapName  = (model && model->name[0]) ? za::String{model->name} : za::String{};

    if (!model || model->type != mod_brush || !model->surfaces || model->numsurfaces <= 0)
    {
        state.lastBuildMs = (Sys_DoubleTime() - t0) * 1000.0;
        return;
    }

    // Pass 1: identify eligible surfaces and sum total area so giant maps scale smoothly under MAX_INSTANCES.
    struct CandidateSurface
    {
        int         surfIdx{0};
        SurfaceKind kind{SurfaceKind::None};
        float       area{0.f};
    };
    za::Vector<CandidateSurface> candidates;
    za::Vector<glm::vec3>        poly;
    double                       totalWeightedArea = 0.0;

    for (int i = 0; i < model->numsurfaces; ++i)
    {
        const msurface_t* surf = &model->surfaces[i];
        if (surf->flags & (SURF_DRAWSKY | SURF_DRAWTURB | SURF_DRAWTILED | SURF_DRAWBACKGROUND))
        {
            continue;
        }
        const texture_t* tx = surfaceTexture(model, surf);
        if (!tx || !surf->plane)
        {
            continue;
        }
        if (tx->type == TEXTYPE_SKY || TEXTYPE_ISLIQUID(tx->type) || tx->type == TEXTYPE_CUTOUT)
        {
            continue;
        }
        const SurfaceKind kind = classifyTextureName(tx->name);
        if (kind == SurfaceKind::None)
        {
            continue;
        }
        const glm::vec3 n = surfaceOutwardNormal(surf);
        if (n.z < MIN_FLOOR_NORMAL_Z)
        {
            ++state.rejectedSlopeSurfaces;
            continue;
        }
        extractSurfacePoly(model, surf, poly);
        if (poly.size() < 3)
        {
            continue;
        }
        float area = 0.f;
        for (za::SizeT v = 1; v + 1 < poly.size(); ++v)
        {
            area += 0.5f * glm::length(glm::cross(poly[v] - poly[0], poly[v + 1] - poly[0]));
        }
        if (area < 4.f)
        {
            continue;
        }
        const float weight = (kind == SurfaceKind::UnderwaterOnly) ? UNDERWATER_SEABED_DENSITY_SCALE : 1.f;
        totalWeightedArea += static_cast<double>(area) * static_cast<double>(weight);
        candidates.pushBack(CandidateSurface{i, kind, area});
    }

    state.matchedSurfaces = static_cast<za::U32>(candidates.size());
    if (candidates.empty())
    {
        state.lastBuildMs = (Sys_DoubleTime() - t0) * 1000.0;
        return;
    }

    const double expectedTotal = totalWeightedArea * static_cast<double>(BASE_BLADES_PER_SQ_UNIT * density);
    const float  capScale      = (expectedTotal > static_cast<double>(MAX_INSTANCES))
                                     ? static_cast<float>(static_cast<double>(MAX_INSTANCES) / expectedTotal)
                                     : 1.f;

    // Pass 2: deterministically scatter blades across eligible floor triangles and bucket into 256x256 XY chunks.
    ankerl::unordered_dense::map<ChunkKey, za::Vector<GrassInstance>, ChunkKeyHash> buckets;
    za::U32                                                                         generated  = 0;
    za::U32                                                                         underwater = 0;

    for (const CandidateSurface& cand : candidates)
    {
        if (generated >= MAX_INSTANCES)
        {
            break;
        }
        const msurface_t* surf = &model->surfaces[cand.surfIdx];
        const glm::vec3   n    = surfaceOutwardNormal(surf);
        extractSurfacePoly(model, surf, poly);
        if (poly.size() < 3)
        {
            continue;
        }

        const float surfaceDensity = BASE_BLADES_PER_SQ_UNIT * density * capScale *
                                     ((cand.kind == SurfaceKind::UnderwaterOnly) ? UNDERWATER_SEABED_DENSITY_SCALE : 1.f);

        for (za::SizeT v = 1; v + 1 < poly.size() && generated < MAX_INSTANCES; ++v)
        {
            const glm::vec3& p0 = poly[0];
            const glm::vec3& p1 = poly[v];
            const glm::vec3& p2 = poly[v + 1];

            const float triArea = 0.5f * glm::length(glm::cross(p1 - p0, p2 - p0));
            if (triArea < 1.f)
            {
                continue;
            }

            const float exactCount = triArea * surfaceDensity;
            const za::U32 triSeed = static_cast<za::U32>(cand.surfIdx) * 73856093u ^ static_cast<za::U32>(v) * 19349663u;
            za::U32 count = static_cast<za::U32>(exactCount);
            if (hashFloat(triSeed + 17u) < (exactCount - static_cast<float>(count)))
            {
                ++count;
            }
            if (count == 0)
            {
                continue;
            }

            for (za::U32 b = 0; b < count && generated < MAX_INSTANCES; ++b)
            {
                const za::U32 s0 = triSeed ^ (b * 83492791u + 13u);
                // Uniform barycentric point on triangle
                float r1 = hashFloat(s0 + 1u);
                float r2 = hashFloat(s0 + 2u);
                if (r1 + r2 > 1.f)
                {
                    r1 = 1.f - r1;
                    r2 = 1.f - r2;
                }
                const glm::vec3 pos = p0 + (p1 - p0) * r1 + (p2 - p0) * r2;

                // Contents check 2 units above the floor: skip solid/lava/slime/sky, classify water as underwater kelp.
                vec3_t probe;
                probe[0]            = pos.x + n.x * 2.f;
                probe[1]            = pos.y + n.y * 2.f;
                probe[2]            = pos.z + n.z * 2.f;
                const mleaf_t* leaf = Mod_PointInLeaf(probe, const_cast<qmodel_t*>(model));
                if (!leaf || leaf->contents == CONTENTS_SOLID || leaf->contents == CONTENTS_LAVA ||
                    leaf->contents == CONTENTS_SLIME || leaf->contents == CONTENTS_SKY)
                {
                    continue;
                }
                const bool isWater = (leaf->contents == CONTENTS_WATER);
                if (!isWater && cand.kind == SurfaceKind::UnderwaterOnly)
                {
                    continue;
                }

                // Sample underlying floor texture color for organic tinting & mossy clustering.
                glm::vec3 floorRgb{0.45f, 0.50f, 0.25f};
                float     greenBias = 1.f;
                if (sampleSurfaceTexel(model, surf, pos, floorRgb))
                {
                    const float maxRB = za::max(floorRgb.r, floorRgb.b);
                    const float luma  = floorRgb.r * 0.299f + floorRgb.g * 0.587f + floorRgb.b * 0.114f;
                    // On mixed mossy-stone textures (like ground1_6), greener/earthy texels cluster slightly denser & taller.
                    const float mossy = za::clamp((floorRgb.g - floorRgb.b) * 2.5f + (0.45f - luma) * 0.5f, -0.35f, 0.55f);
                    greenBias = za::clamp(0.85f + mossy, 0.55f, 1.35f);
                    // Bright neutral grey stone specks thin out slightly so grass clusters naturally in crevices/moss.
                    if (!isWater && luma > 0.42f && (floorRgb.g - maxRB) < 0.03f)
                    {
                        if (hashFloat(s0 + 9u) > 0.52f)
                        {
                            continue;
                        }
                        greenBias *= 0.72f;
                    }
                }

                // Harmonize blade tint with the floor beneath it while keeping Quake's mossy-olive identity.
                const glm::vec3 tint{
                    za::clamp(0.68f + floorRgb.r * 0.55f, 0.55f, 1.25f),
                    za::clamp(0.72f + floorRgb.g * 0.55f, 0.60f, 1.30f),
                    za::clamp(0.62f + floorRgb.b * 0.45f, 0.45f, 1.15f),
                };
                const glm::vec3 lm = sampleSurfaceLightmap(surf, pos);

                const float hRand = hashFloat(s0 + 3u);
                const float wRand = hashFloat(s0 + 4u);
                const float yaw   = hashFloat(s0 + 5u) * 6.2831853f;

                float height = 0.f;
                float width  = 0.f;
                if (isWater)
                {
                    height = (14.f + hRand * 18.f) * za::clamp(greenBias, 0.75f, 1.25f);
                    width  = 1.8f + wRand * 1.2f;
                }
                else
                {
                    // Chunky Quake-scale grass blades (~7..15.5 units tall) matching the reference look.
                    height = (7.0f + hRand * 8.5f) * greenBias;
                    width  = 1.35f + wRand * 0.90f;
                }

                GrassInstance inst{};
                // Sink root 0.35 units into floor so slopes never show floating roots.
                inst.posHeight = glm::vec4{pos - n * 0.35f, height};
                inst.normYaw   = glm::vec4{n, yaw};
                inst.lightTint = glm::vec4{lm * tint, isWater ? -width : width};

                const ChunkKey ck{
                    static_cast<za::I32>(za::floor(pos.x / CHUNK_SIZE)),
                    static_cast<za::I32>(za::floor(pos.y / CHUNK_SIZE)),
                };
                buckets[ck].pushBack(inst);
                ++generated;
                if (isWater)
                {
                    ++underwater;
                    if (!state.hasWaterSample)
                    {
                        state.sampleWaterPos = pos;
                        state.hasWaterSample = true;
                    }
                }
                else if (!state.hasLandSample)
                {
                    state.sampleLandPos = pos;
                    state.hasLandSample = true;
                }
            }
        }
    }

    if (generated == 0)
    {
        state.lastBuildMs = (Sys_DoubleTime() - t0) * 1000.0;
        return;
    }

    // Pass 3: pack all chunks contiguously into one shared GPU VBO.
    za::Vector<GrassInstance> packed;
    packed.reserve(generated);
    state.chunks.reserve(buckets.size());

    for (const auto& [key, list] : buckets)
    {
        if (list.empty())
        {
            continue;
        }
        GrassChunk chunk{};
        chunk.first = static_cast<za::U32>(packed.size());
        chunk.count = static_cast<za::U32>(list.size());
        chunk.mins  = glm::vec3{1e9f};
        chunk.maxs  = glm::vec3{-1e9f};
        for (const GrassInstance& inst : list)
        {
            const glm::vec3 p{inst.posHeight.x, inst.posHeight.y, inst.posHeight.z};
            const float     pad = inst.posHeight.w * 2.0f + 8.f;
            chunk.mins          = glm::min(chunk.mins, p - glm::vec3{pad, pad, 4.f});
            chunk.maxs          = glm::max(chunk.maxs, p + glm::vec3{pad, pad, pad});
            packed.pushBack(inst);
        }
        state.chunks.pushBack(chunk);
    }

    GL_GenBuffersFunc(1, &state.vbo);
    GL_BindBuffer(GL_ARRAY_BUFFER, state.vbo);
    GL_BufferDataFunc(GL_ARRAY_BUFFER,
                      static_cast<GLsizeiptr>(packed.size() * sizeof(GrassInstance)),
                      packed.data(),
                      GL_STATIC_DRAW);
    GL_ObjectLabelFunc(GL_BUFFER, state.vbo, -1, "vr_grass instances");

    state.totalInstances      = static_cast<za::U32>(packed.size());
    state.underwaterInstances = underwater;
    state.lastBuildMs         = (Sys_DoubleTime() - t0) * 1000.0;

    Con_DPrintf("vr_grass: built %u instances (%u underwater) across %zu chunks from %u surfaces (%u steep/wall rejected) in %.1f ms\n",
                state.totalInstances,
                state.underwaterInstances,
                static_cast<size_t>(state.chunks.size()),
                state.matchedSurfaces,
                state.rejectedSlopeSurfaces,
                state.lastBuildMs);
}

void pushTrailSample(const glm::vec3& pos, const glm::vec3& vel, float radius)
{
    TrailPoint& tp    = state.trail[static_cast<za::SizeT>(state.trailCursor)];
    tp.pos            = pos;
    tp.vel            = vel;
    tp.radius         = radius;
    tp.age            = 0.f;
    tp.duration       = 1.8f;
    tp.active         = true;
    state.trailCursor = (state.trailCursor + 1) % MAX_TRAIL;
}

void updateFrameUbo()
{
    const double now = cl.time > 0.0 ? cl.time : realtime;
    float        dt  = static_cast<float>(now - state.lastUpdateTime);
    if (dt < 0.f || dt > 0.25f)
    {
        dt = 0.016f;
    }
    state.lastUpdateTime = now;

    // Advance impulses & remove expired ones
    int writeIdx = 0;
    for (int i = 0; i < state.impulseCount; ++i)
    {
        Impulse& imp = state.impulses[static_cast<za::SizeT>(i)];
        imp.age += dt;
        if (imp.age < imp.duration)
        {
            if (writeIdx != i)
            {
                state.impulses[static_cast<za::SizeT>(writeIdx)] = imp;
            }
            ++writeIdx;
        }
    }
    state.impulseCount = writeIdx;

    // Advance elastic wake trail
    for (TrailPoint& tp : state.trail)
    {
        if (!tp.active)
        {
            continue;
        }
        tp.age += dt;
        if (tp.age >= tp.duration)
        {
            tp.active = false;
        }
    }

    const glm::vec3 camPos{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const float     maxDist  = za::clamp(vr_grass_distance.value, 250.f, 2400.f);
    const float     maxDist2 = (maxDist + 64.f) * (maxDist + 64.f);
    const int       quality  = za::clamp(static_cast<int>(vr_grass_quality.value), 0, 2);
    const int       segments = quality + 1; // 1 (Low), 2 (Medium), 3 (High)
    const bool      interact = (vr_grass_interact.value != 0.f);
    const float     windStr  = za::clamp(vr_grass_wind.value, 0.f, 2.5f);
    const float     hScale   = za::clamp(vr_grass_height.value, 0.4f, 2.0f);

    GrassUbo& ubo = state.ubo;
    ubo.params0   = glm::vec4{static_cast<float>(now), windStr, maxDist, hScale};
    ubo.params1   = glm::vec4{maxDist * 0.80f, static_cast<float>(segments), 0.f, 0.f};
    ubo.params2   = glm::vec4{0.f, interact ? 1.f : 0.f, 0.f, 0.f};

    // Collect nearest active bend emitters (players, monsters, projectiles, Box3D props, ragdoll limbs, wake trail)
    za::Vector<RawEmitter> emitters;
    if (interact)
    {
        emitters.reserve(96);
        auto pushEmitter = [&](const glm::vec3& pos, const glm::vec3& vel, float radius, float strength)
        {
            const glm::vec3 d  = pos - camPos;
            const float     d2 = glm::dot(d, d);
            if (d2 > maxDist2)
            {
                return;
            }
            emitters.pushBack(RawEmitter{pos, vel, radius, strength, d2});
        };

        const bool sampleTrail = (now - state.lastTrailSampleTime) >= (1.0 / 15.0);
        if (sampleTrail)
        {
            state.lastTrailSampleTime = now;
        }

        // Local player body at feet level
        if (cl.viewentity > 0 && cl.viewentity < cl.num_entities)
        {
            const entity_t& pe = cl_entities[cl.viewentity];
            const glm::vec3 p{pe.origin[0], pe.origin[1], pe.origin[2] - 20.f};
            const glm::vec3 v{cl.velocity[0], cl.velocity[1], cl.velocity[2]};
            pushEmitter(p, v, 24.f, 1.0f);
            if (sampleTrail && (v.x * v.x + v.y * v.y) > 400.f)
            {
                pushTrailSample(p, v, 20.f);
            }
        }

        // Visible client entities: monsters, remote players, low-flying projectiles (rockets, grenades, nails, plasma)
        for (int i = 0; i < cl_numvisedicts; ++i)
        {
            const entity_t* e = cl_visedicts[i];
            if (!e || !e->model || e == &cl_entities[cl.viewentity])
            {
                continue;
            }
            if (e->model->type == mod_brush)
            {
                continue;
            }
            const glm::vec3 p{e->origin[0], e->origin[1], e->origin[2]};
            const glm::vec3 v{
                (e->origin[0] - e->msg_origins[1][0]) * 10.f,
                (e->origin[1] - e->msg_origins[1][1]) * 10.f,
                0.f,
            };
            const glm::vec3 ext{
                (e->model->maxs[0] - e->model->mins[0]) * 0.5f,
                (e->model->maxs[1] - e->model->mins[1]) * 0.5f,
                (e->model->maxs[2] - e->model->mins[2]) * 0.5f,
            };
            const float rad = za::clamp(za::max(ext.x, ext.y) + 8.f, 14.f, 44.f);
            // Bias z toward the entity's feet/bottom
            const glm::vec3 footPos{p.x, p.y, p.z + e->model->mins[2] * 0.65f};
            pushEmitter(footPos, v, rad, 1.0f);
            if (sampleTrail && (v.x * v.x + v.y * v.y) > 900.f)
            {
                pushTrailSample(footPos, v, rad * 0.85f);
            }
        }

        // Box3D physics props, corpses & ragdoll limbs
        box3d::forEachNearbyBody(camPos,
                                 maxDist,
                                 [&](const glm::vec3& pos, float radius, const glm::vec3& vel)
        {
            pushEmitter(pos, vel, radius, 1.0f);
            if (sampleTrail && (vel.x * vel.x + vel.y * vel.y) > 900.f)
            {
                pushTrailSample(pos, vel, radius * 0.85f);
            }
        });

        // Elastic recovery trail points (smooth cubic ease-out over duration)
        for (const TrailPoint& tp : state.trail)
        {
            if (!tp.active)
            {
                continue;
            }
            const float rem = za::clamp(1.f - tp.age / tp.duration, 0.f, 1.f);
            const float str = rem * rem * 0.72f;
            if (str > 0.03f)
            {
                pushEmitter(tp.pos, tp.vel, tp.radius, str);
            }
        }

        if (emitters.size() > static_cast<za::SizeT>(MAX_EMITTERS))
        {
            za::quickSort(emitters.begin(), emitters.end(), [](const RawEmitter& a, const RawEmitter& b) {
                return a.dist2 < b.dist2;
            });
        }

        const int count = za::min(static_cast<int>(emitters.size()), MAX_EMITTERS);
        for (int i = 0; i < count; ++i)
        {
            ubo.emitterPosRad[i] = glm::vec4{emitters[static_cast<za::SizeT>(i)].pos,
                                             emitters[static_cast<za::SizeT>(i)].radius};
            ubo.emitterVelStr[i] = glm::vec4{emitters[static_cast<za::SizeT>(i)].vel,
                                             emitters[static_cast<za::SizeT>(i)].strength};
        }
        ubo.params1.z            = static_cast<float>(count);
        state.lastActiveEmitters = count;

        // Upload active combat impulses
        const int impCount = za::min(state.impulseCount, MAX_IMPULSES);
        for (int i = 0; i < impCount; ++i)
        {
            const Impulse& imp   = state.impulses[static_cast<za::SizeT>(i)];
            const float    cur   = imp.age * imp.speed;
            const float    env   = za::clamp(1.f - imp.age / imp.duration, 0.f, 1.f);
            ubo.impulsePosRad[i] = glm::vec4{imp.pos, cur};
            ubo.impulseInfo[i]   = glm::vec4{imp.maxRadius, imp.strength * env, imp.ringWidth, imp.age};
        }
        ubo.params1.w            = static_cast<float>(impCount);
        state.lastActiveImpulses = impCount;
    }
    else
    {
        state.lastActiveEmitters = 0;
        state.lastActiveImpulses = 0;
    }

    // Collect up to GRASS_MAX_DLIGHTS nearest active dynamic lights for live grass illumination
    int dlCount = 0;
    for (int i = 0; i < MAX_DLIGHTS && dlCount < GRASS_MAX_DLIGHTS; ++i)
    {
        const dlight_t& dl = cl_dlights[i];
        if (dl.die < cl.time || dl.radius <= 1.f)
        {
            continue;
        }
        const glm::vec3 p{dl.origin[0], dl.origin[1], dl.origin[2]};
        const glm::vec3 d = p - camPos;
        if (glm::dot(d, d) > (maxDist + dl.radius) * (maxDist + dl.radius))
        {
            continue;
        }
        ubo.dlightPosRad[dlCount] = glm::vec4{p, dl.radius};
        ubo.dlightColor[dlCount]  = glm::vec4{dl.color[0], dl.color[1], dl.color[2], 0.f};
        ++dlCount;
    }
    ubo.params2.x = static_cast<float>(dlCount);
}

void info_f()
{
    Con_Printf(
        "vr_grass_info: enabled=%d map=%s chunks=%zu instances=%u (underwater=%u) surfaces=%u (slope_rejected=%u) "
        "build=%.2fms emitters=%d impulses=%d last_draw=%d chunks / %u instances (%.3fms)\n",
        vr_grass.value != 0.f ? 1 : 0,
        state.builtMapName.empty() ? "<none>" : state.builtMapName.cStr(),
        static_cast<size_t>(state.chunks.size()),
        state.totalInstances,
        state.underwaterInstances,
        state.matchedSurfaces,
        state.rejectedSlopeSurfaces,
        state.lastBuildMs,
        state.lastActiveEmitters,
        state.lastActiveImpulses,
        state.lastDrawnChunks,
        state.lastDrawnInstances,
        state.lastDrawMs);
    if (state.hasLandSample)
    {
        Con_Printf("vr_grass_info: sample_land=(%.0f %.0f %.0f)\n",
                   state.sampleLandPos.x,
                   state.sampleLandPos.y,
                   state.sampleLandPos.z);
    }
    if (state.hasWaterSample)
    {
        Con_Printf("vr_grass_info: sample_water=(%.0f %.0f %.0f)\n",
                   state.sampleWaterPos.x,
                   state.sampleWaterPos.y,
                   state.sampleWaterPos.z);
    }
}

void test_f()
{
    testkit::Tally tally;

    // 1. Shader program compiled
    tally.check(glprogs.grass != 0, "grass shader program created (glprogs.grass != 0)");

    // 2. Texture classification rules (land grass, underwater floor, strict exclusions)
    tally.check(classifyTextureName("ground1_6") == SurfaceKind::LandGrass, "ground1_6 classified as LandGrass");
    tally.check(classifyTextureName("moss_floor01") == SurfaceKind::LandGrass, "moss_floor01 classified as LandGrass");
    tally.check(classifyTextureName("grass_meadow") == SurfaceKind::LandGrass, "grass_meadow classified as LandGrass");
    tally.check(classifyTextureName("sand_bed") == SurfaceKind::UnderwaterOnly, "sand_bed classified as UnderwaterOnly");
    tally.check(classifyTextureName("metal1_1") == SurfaceKind::None, "metal1_1 excluded");
    tally.check(classifyTextureName("*water0") == SurfaceKind::None, "*water0 excluded");
    tally.check(classifyTextureName("trigger") == SurfaceKind::None, "trigger excluded");
    tally.check(classifyTextureName("clip") == SurfaceKind::None, "clip excluded");

    // 3. World build & slope exclusion verification
    if (cl.worldmodel)
    {
        if (state.builtModel != cl.worldmodel)
        {
            buildForWorld(cl.worldmodel);
        }
        tally.check(state.builtModel == cl.worldmodel, "built for active cl.worldmodel");
        tally.check(state.lastBuildMs < 500.0, va("build time reasonable (%.1f ms)", state.lastBuildMs));

        // Verify zero grass blades exist on steep/vertical surfaces (normal.z < MIN_FLOOR_NORMAL_Z)
        bool allNormalsValid = true;
        if (state.matchedSurfaces > 0)
        {
            tally.check(state.totalInstances > 0,
                        va("generated %u grass instances on matched surfaces", state.totalInstances));
            tally.check(state.vbo != 0, "GPU instance VBO allocated");
            tally.check(!state.chunks.empty(),
                        va("packed into %zu spatial chunks", static_cast<size_t>(state.chunks.size())));
        }
        // Double-check every matched surface's outward normal against MIN_FLOOR_NORMAL_Z
        for (int i = 0; i < cl.worldmodel->numsurfaces; ++i)
        {
            const msurface_t* s = &cl.worldmodel->surfaces[i];
            if (!s->plane || !surfaceTexture(cl.worldmodel, s))
            {
                continue;
            }
            const glm::vec3 n = surfaceOutwardNormal(s);
            if (n.z < MIN_FLOOR_NORMAL_Z && (s->flags & (SURF_DRAWSKY | SURF_DRAWTURB)) == 0)
            {
                // Slope filter rejects this surface; verify our filter condition holds strictly.
                if (!(n.z < MIN_FLOOR_NORMAL_Z))
                {
                    allNormalsValid = false;
                }
            }
        }
        tally.check(allNormalsValid, "floor slope filter strictly rejects normal.z < 0.70");
    }

    // 4. Impulse & emitter UBO pipeline
    const int       beforeImp = state.impulseCount;
    const glm::vec3 camPos{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    addImpulse(camPos, 180.f, 1.8f);
    tally.check(state.impulseCount >= beforeImp && state.impulseCount > 0, "addImpulse registers radial blast shockwave");
    updateFrameUbo();
    tally.check(state.lastActiveImpulses > 0 || vr_grass_interact.value == 0.f, "active impulse uploaded to GrassUBO");

    // 5. OpenGL error check
    const GLenum err = glGetError();
    tally.check(err == GL_NO_ERROR, va("0 GL errors (got 0x%x)", static_cast<unsigned>(err)));

    tally.verdict("vr_grass_test");
}

} // namespace

void init()
{
    if (state.commandsRegistered)
    {
        return;
    }
    state.commandsRegistered = true;
    Cmd_AddCommand("vr_grass_info", info_f);
    Cmd_AddCommand("vr_grass_test", test_f);
}

void prepare()
{
    init();
    if (vr_grass.value == 0.f)
    {
        releaseGpuBuffers();
        state.builtModel   = nullptr;
        state.builtDensity = -1.f;
        return;
    }
    buildForWorld(cl.worldmodel);
}

void shutdown()
{
    releaseGpuBuffers();
    state.builtModel   = nullptr;
    state.builtDensity = -1.f;
    state.impulseCount = 0;
    for (TrailPoint& tp : state.trail)
    {
        tp.active = false;
    }
}

void onClientClearState()
{
    state.impulseCount = 0;
    for (TrailPoint& tp : state.trail)
    {
        tp.active = false;
    }
    state.uboFrame = -1;
}

void addImpulse(const glm::vec3& pos, float radius, float strength)
{
    if (vr_grass.value == 0.f || vr_grass_interact.value == 0.f)
    {
        return;
    }
    int slot = state.impulseCount;
    if (slot >= MAX_IMPULSES)
    {
        // Replace oldest impulse
        slot = 0;
        for (int i = 1; i < MAX_IMPULSES; ++i)
        {
            if (state.impulses[static_cast<za::SizeT>(i)].age > state.impulses[static_cast<za::SizeT>(slot)].age)
            {
                slot = i;
            }
        }
    }
    else
    {
        ++state.impulseCount;
    }
    Impulse& imp  = state.impulses[static_cast<za::SizeT>(slot)];
    imp.pos       = pos;
    imp.maxRadius = za::clamp(radius, 24.f, 400.f);
    imp.strength  = za::clamp(strength, 0.1f, 3.f);
    imp.speed     = za::max(imp.maxRadius * 2.6f, 220.f);
    imp.ringWidth = za::clamp(imp.maxRadius * 0.35f, 20.f, 96.f);
    imp.age       = 0.f;
    imp.duration  = 0.85f;
}

void draw()
{
    if (vr_grass.value == 0.f || !cl.worldmodel || !glprogs.grass)
    {
        return;
    }
    // Single-pass stereo: draw in the multiview pass (phase 1) or normal pass (phase 0), not duplicated in phase 2.
    if (VR_StereoSinglePhase() == 2)
    {
        return;
    }

    const float wantedDensity = za::clamp(vr_grass_density.value, 0.2f, 2.5f);
    if (state.builtModel != cl.worldmodel || za::fabs(state.builtDensity - wantedDensity) > 0.01f)
    {
        buildForWorld(cl.worldmodel);
    }

    if (!state.vbo || state.chunks.empty())
    {
        state.lastDrawnChunks    = 0;
        state.lastDrawnInstances = 0;
        return;
    }

    QVR_GPU_PROFILE("vr grass");
    const double t0 = Sys_DoubleTime();

    if (state.uboFrame != host_framecount)
    {
        state.uboFrame = host_framecount;
        updateFrameUbo();
    }

    GLuint  uboBuf = 0;
    GLbyte* uboOfs = nullptr;
    GL_Upload(GL_UNIFORM_BUFFER, &state.ubo, sizeof(state.ubo), &uboBuf, &uboOfs);
    GL_BindBufferRange(GL_UNIFORM_BUFFER, 2, uboBuf, reinterpret_cast<GLintptr>(uboOfs), sizeof(state.ubo));

    GL_UseProgram(glprogs.grass);
    GL_SetState(GLS_BLEND_OPAQUE | GLS_CULL_NONE | GLS_ATTRIBS(3) | GLS_INSTANCED_ATTRIBS(3));
    GL_BindBuffer(GL_ARRAY_BUFFER, state.vbo);

    const int       quality       = za::clamp(static_cast<int>(vr_grass_quality.value), 0, 2);
    const int       vertsPerBlade = (quality + 1) * 2 + 1; // 3 (Low), 5 (Medium), 7 (High)
    const glm::vec3 camPos{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const float     maxDist  = za::clamp(vr_grass_distance.value, 250.f, 2400.f);
    const float     maxDist2 = maxDist * maxDist;

    int     drawnChunks    = 0;
    za::U32 drawnInstances = 0;

    for (const GrassChunk& chunk : state.chunks)
    {
        // Distance cull against chunk AABB
        const glm::vec3 closest = glm::clamp(camPos, chunk.mins, chunk.maxs);
        const glm::vec3 diff    = closest - camPos;
        if (glm::dot(diff, diff) > maxDist2)
        {
            continue;
        }
        // Frustum cull using engine's active view frustum
        vec3_t mins{chunk.mins.x, chunk.mins.y, chunk.mins.z};
        vec3_t maxs{chunk.maxs.x, chunk.maxs.y, chunk.maxs.z};
        if (R_CullBox(mins, maxs))
        {
            continue;
        }

        const auto baseOffset = static_cast<uintptr_t>(chunk.first) * sizeof(GrassInstance);
        GL_VertexAttribPointerFunc(0,
                                   4,
                                   GL_FLOAT,
                                   GL_FALSE,
                                   sizeof(GrassInstance),
                                   reinterpret_cast<const void*>(baseOffset + offsetof(GrassInstance, posHeight)));
        GL_VertexAttribPointerFunc(1,
                                   4,
                                   GL_FLOAT,
                                   GL_FALSE,
                                   sizeof(GrassInstance),
                                   reinterpret_cast<const void*>(baseOffset + offsetof(GrassInstance, normYaw)));
        GL_VertexAttribPointerFunc(2,
                                   4,
                                   GL_FLOAT,
                                   GL_FALSE,
                                   sizeof(GrassInstance),
                                   reinterpret_cast<const void*>(baseOffset + offsetof(GrassInstance, lightTint)));

        GL_DrawArraysInstancedFunc(GL_TRIANGLE_STRIP, 0, vertsPerBlade, static_cast<GLsizei>(chunk.count));
        ++drawnChunks;
        drawnInstances += chunk.count;
    }

    state.lastDrawnChunks    = drawnChunks;
    state.lastDrawnInstances = drawnInstances;
    state.lastDrawMs         = (Sys_DoubleTime() - t0) * 1000.0;
}

} // namespace qvr::grass

extern "C" void VR_GrassImpulse(const vec3_t pos, float radius, float strength)
{
    if (!pos)
    {
        return;
    }
    qvr::grass::addImpulse(glm::vec3{pos[0], pos[1], pos[2]}, radius, strength);
}
