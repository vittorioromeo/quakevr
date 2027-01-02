// vr_rubble.cpp -- a crater's rubble; see vr_rubble.hpp (docs/vr-port/DEFORMATION.md, "Path 3 stage C").

#include "vr_map_resources.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "common.h"
#include "mathlib.h"
#include "modelgen.h"
#include "edict.h"
#include "client.h"
#include "render.h"
#include "gl_model.h"
#include "glquake.h"
#include "strl_fn.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_alloccount.h"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "tunables/vr_tunables_geomod.hpp"
#include "vr_geomod.hpp"
#include "vr_geomodtex.hpp"
#include "vr_framestep.hpp"
#include "vr_players_iter.hpp"
#include "vr_hands.hpp"
#include "vr_mdlbuild.hpp"
#include "vr_mem_reset.hpp"
#include "vr_particles.hpp"
#include "vr_physsound_client.hpp"
#include "vr_profile.hpp"
#include "vr_random.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"
#include "vr_worldcells.hpp"
#include "vr_rubble.hpp"
#include "vr_savefx.hpp"
#include "vr_carve_view.hpp"
#include "vr_api_render.h"
#include "vr_blastkinds.hpp"
#include "vr_aftermath.hpp"
#include "vr_textweaks.hpp"

namespace qvr::rubble
{
namespace
{

using blastcarve::Material;
constexpr const char* prefix    = "progs/vr_rubble.mdl#";
constexpr int         capacity  = 512; // the most the pool holds (vr_geomod_rubble_max clamped to it)
constexpr int         shapes    = 6;   // the model's frames: six blocks
constexpr float       half      = 4.f; // a block's half size (model units) before its entity's scale
constexpr float       fadeTime  = 1.f;
constexpr float       bounce    = 0.3f;  // the speed kept off a surface
constexpr float       slide     = 0.65f; // ... along it
constexpr float       restSpeed = 40.f;  // slower than this on a floor: settled
constexpr float       gravity   = 800.f; // (sv_gravity's default: the client's own)
constexpr int         skinMost  = 256;   // a skin's side at most (texels; a bigger texture's corner)

struct Chunk
{
    glm::vec3 pos{0.f}, vel{0.f}, spin{0.f}; // spin: an axis times radians a second
    glm::quat rot{1.f, 0.f, 0.f, 0.f};
    float     size{1.f}; // its entity's scale
    double    born{0.0}, die{0.0}, nextCheck{0.0};
    int       shape{0};
    int       model{0}; // index into State::models
    unsigned  id{}, baseId{};
    int       base{-1};
    za::U8    layer{}, rolls{};
    float     height{};
    bool      keep{};
    bool      resting{false}, posed{false};
    bool      worldSupported{false}; // last scheduled probe hit the static BSP
    bool      heard{false};          // (yardmaps) its landing played
    za::U8    sound{0};              // a physsound::Material: what it is made of
    entity_t  ent{};
};

struct State
{
    za::Vector<carveview::Burst> published;
    za::Vector<Chunk>            chunks; // stable slots, an id of zero is vacant
    za::SizeT                    cursor{};
    int                          live{};
    Activity                     activity;
    double                       nextFoot{};
    glm::vec3                    feet[MAX_SCOREBOARD]{};
    cells::Subscriber     supports{"rubble", cells::KindBox | cells::KindBrush, 1.f}; // the world's changes under them
    cells::Taken          dirty;                                                      // ... taken (reused)
    za::Vector<qmodel_t*> models; // by the textures met (Mod_ForName's, kept)
    za::Vector<za::U32>   modelKeys;
    double                lastLanding{-1.0}; // (yardmaps) the last landing heard, cl.time
    int                   thrown{0};
    // drillfx: the textures' average colours met (colourOf), by name key; forgotten with the map's models.
    za::Vector<za::U32>   colourKeys;
    za::Vector<glm::vec3> colours;
};
State state; // seat-shared: the rubble lies in the one world every seat sees (each seat's view draws it)

// FNV-1a of a texture name, case folded.
[[nodiscard]] za::U32 nameKey(const char* s)
{
    za::U32 h = 2166136261u;
    for (; *s; ++s)
    {
        const char c = (*s >= 'A' && *s <= 'Z') ? static_cast<char>(*s - 'A' + 'a') : *s;
        h ^= static_cast<za::U8>(c);
        h *= 16777619u;
    }
    return h;
}

[[nodiscard]] int modelFor(const char* texture)
{
    const za::U32 key = nameKey(texture);
    for (za::SizeT i = 0; i < state.modelKeys.size(); ++i)
    {
        if (state.modelKeys[i] == key)
        {
            return state.models[i] ? static_cast<int>(i) : -1;
        }
    }
    QVR_PROFILE("rubble model"); // (its first rubble's: the model made and loaded)
    char name[MAX_QPATH];
    q_snprintf(name, sizeof(name), "%s%s", prefix, texture);
    qmodel_t* m = Mod_ForName(name, false);
    state.modelKeys.pushBack(key);
    state.models.pushBack(m && m->type == mod_alias ? m : nullptr);
    return state.models.back() ? static_cast<int>(state.models.size() - 1) : -1;
}

// ---------------------------------------------------------------------------------------------------------------------
// The model's file.

void put(za::Vector<byte>& out, int v)
{
    for (int i = 0; i < 4; ++i)
    {
        out.pushBack(static_cast<byte>((static_cast<za::U32>(v) >> (i * 8)) & 0xffu));
    }
}

void putf(za::Vector<byte>& out, float v)
{
    za::U32 u = 0;
    ZA_MEMCPY(&u, &v, sizeof(u));
    put(out, static_cast<int>(u));
}

[[nodiscard]] texture_t* findTexture(const char* name)
{
    const auto*     map       = mapresources::world();
    const auto*     localMap  = cl.worldmodel;
    const qmodel_t* worlds[2] = {localMap, map != localMap ? map : nullptr};
    for (const qmodel_t* w : worlds)
    {
        if (!w || !w->textures)
        {
            continue;
        }
        for (int i = 0; i < w->numtextures; ++i)
        {
            texture_t* t = w->textures[i];
            if (t && t->width > 0 && t->height > 0 && !q_strcasecmp(t->name, name))
            {
                return t;
            }
        }
    }
    return geomod::rockTexture(name); // (a crater's own faces: the bedrock's, the walls' insides -- geomodinsides)
}

// A cube's corner i (bits: x, y, z) at +-1.
[[nodiscard]] glm::vec3 corner(int i)
{
    return glm::vec3{(i & 1) ? 1.f : -1.f, (i & 2) ? 1.f : -1.f, (i & 4) ? 1.f : -1.f};
}

// The six faces: their outward axis and corners (each made clockwise seen from outside below).
constexpr int faceCorners[6][4] = {
    {1, 3, 7, 5}, // +x
    {0, 4, 6, 2}, // -x
    {2, 6, 7, 3}, // +y
    {0, 1, 5, 4}, // -y
    {4, 5, 7, 6}, // +z
    {0, 2, 3, 1}, // -z
};

[[nodiscard]] byte* build(texture_t* tex, unsigned int* path_id)
{
    const int w = za::min(static_cast<int>(tex->width) & ~3, skinMost),
              h = za::min(static_cast<int>(tex->height), skinMost);
    if (w < 8 || h < 8)
    {
        return nullptr;
    }
    za::U32 s = nameKey(tex->name) | 1u;

    // The blocks: each corner of the cube pushed about, the block's proportions varied (slabs, wedges, lumps).
    const auto material = blastcarve::materialOf(tex->name);
    const bool vertical = material == Material::Wood && geomod::verticalGrain(tex->name);
    glm::vec3  pos[shapes][8];
    for (auto& shapePos : pos)
    {
        const glm::vec3 prop{vrand::xorshiftRange(s, 0.6f, 1.2f),
                             vrand::xorshiftRange(s, 0.5f, 1.1f),
                             vrand::xorshiftRange(s, 0.35f, 0.9f)};
        for (int c = 0; c < 8; ++c)
        {
            const glm::vec3 jitter{vrand::xorshiftRange(s, -0.35f, 0.35f),
                                   vrand::xorshiftRange(s, -0.35f, 0.35f),
                                   vrand::xorshiftRange(s, -0.35f, 0.35f)};
            // The six frames still share one skin and twelve triangles.
            glm::vec3 p = (corner(c) + jitter) * prop;
            switch (material)
            {
                case Material::Wood:
                    p *= glm::vec3{1.95f, c & 1 ? 0.19f : 0.65f, 0.45f};
                    break;
                case Material::Glass:
                    p *= glm::vec3{1.3f, c & 1 ? 0.10f : 0.96f, 0.15f};
                    break;
                case Material::Metal:
                    p.z = p.z * 0.22f + ((c & 3) == 3 ? 0.3f : 0.f);
                    break;
                case Material::Brick:
                    p = (corner(c) + jitter * 0.4f) * prop * glm::vec3{1.35f, 1.f, 1.f};
                    break;
                case Material::Rock:
                case Material::Stone:
                    p.x *= c & 4 ? 0.62f : 1.15f;
                    break;
                default:
                    break;
            }
            shapePos[c] = p * half;
        }
    }
    // Each face's corners in clockwise order seen from outside (as the cube's), its patch of the skin.
    int order[6][4];
    for (int f = 0; f < 6; ++f)
    {
        const glm::vec3 p0 = corner(faceCorners[f][0]), p1 = corner(faceCorners[f][1]), p2 = corner(faceCorners[f][2]);
        const glm::vec3 out = (p0 + p2) * 0.5f;
        const bool      ccw = glm::dot(glm::cross(p1 - p0, p2 - p0), out) > 0.f; // (right-handed: outward is CCW)
        for (int k = 0; k < 4; ++k)
        {
            order[f][k] = faceCorners[f][ccw ? 3 - k : k];
        }
    }
    const int numVerts = 24, numTris = 12;
    glm::vec3 lo{1e9f}, hi{-1e9f};
    float     radius = 0.f;
    for (const auto& shapePos : pos)
    {
        for (const glm::vec3& p : shapePos)
        {
            lo     = glm::min(lo, p);
            hi     = glm::max(hi, p);
            radius = za::max(radius, glm::length(p));
        }
    }
    const glm::vec3 scale = glm::max((hi - lo) / 255.f, glm::vec3{1e-4f});

    za::Vector<byte> f;
    f.reserve(static_cast<za::SizeT>(84 + 4 + w * h + numVerts * 12 + numTris * 16 + shapes * (28 + numVerts * 4)));
    put(f, IDPOLYHEADER);
    put(f, ALIAS_VERSION);
    putf(f, scale.x);
    putf(f, scale.y);
    putf(f, scale.z);
    putf(f, lo.x);
    putf(f, lo.y);
    putf(f, lo.z);
    putf(f, radius);
    putf(f, 0.f);
    putf(f, 0.f);
    putf(f, 0.f);
    put(f, 1); // skins
    put(f, w);
    put(f, h);
    put(f, numVerts);
    put(f, numTris);
    put(f, shapes);
    put(f, 0); // ST_SYNC
    put(f, 0); // flags
    putf(f, half * 2.f);
    // The skin: the texture's own texels (its top-left corner when bigger).
    put(f, 0); // ALIAS_SKIN_SINGLE
    const byte* px = reinterpret_cast<const byte*>(tex + 1);
    za::U8      look[256]; // (textweaks: the wall's look, in the palette's nearest colours)
    const bool  tweaked = textweaks::paletteOf(tex, look);
    // skylight: a chunk of a lamp doesn't glow on the floor of the room it left dark -- the texture's fullbright texels
    // (the palette's last 32) go into the skin as the nearest lit colour to half their brightness: broken glass.
    za::U8 unlit[32];
    for (int i = 0; i < 32; ++i)
    {
        const za::U32 full = d_8to24table[224 + i];
        const int     r = static_cast<int>(full & 0xffu) / 2, g = static_cast<int>((full >> 8) & 0xffu) / 2,
                      b    = static_cast<int>((full >> 16) & 0xffu) / 2;
        int           best = 0, least = 1 << 30;
        for (int k = 0; k < 224; ++k)
        {
            const za::U32 c  = d_8to24table[k];
            const int     dr = static_cast<int>(c & 0xffu) - r, dg = static_cast<int>((c >> 8) & 0xffu) - g,
                          db = static_cast<int>((c >> 16) & 0xffu) - b;
            if (const int d = dr * dr + dg * dg + db * db; d < least)
            {
                least = d;
                best  = k;
            }
        }
        unlit[i] = static_cast<za::U8>(best);
    }
    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            const byte c = tweaked ? look[px[y * tex->width + x]] : px[y * tex->width + x];
            f.pushBack(c >= 224 ? unlit[c - 224] : c);
        }
    }
    // The texture coordinates: each face a patch of the skin at a texel a unit (the block's 8 units: 8 texels).
    for (int face = 0; face < 6; ++face)
    {
        const int  axis = face / 2;
        const bool turn = material == Material::Wood && axis && (vertical == (axis == 2));
        const int  u = (axis + (turn ? 2 : 1)) % 3, v = (axis + (turn ? 1 : 2)) % 3;
        const int  offS = static_cast<int>(vrand::xorshiftRange(s, 0.f, static_cast<float>(w - 10)));
        const int  offT = static_cast<int>(vrand::xorshiftRange(s, 0.f, static_cast<float>(h - 10)));
        for (int k = 0; k < 4; ++k)
        {
            const glm::vec3 c = corner(order[face][k]);
            put(f, 0); // onseam
            put(f, za::clamp(offS + static_cast<int>((c[u] + 1.f) * half), 0, w - 1));
            put(f, za::clamp(offT + static_cast<int>((1.f - c[v]) * half), 0, h - 1));
        }
    }
    for (int face = 0; face < 6; ++face)
    {
        const int b          = face * 4;
        const int tris[2][3] = {{b, b + 1, b + 2}, {b, b + 2, b + 3}};
        for (const auto& t : tris)
        {
            put(f, 1); // facesfront
            put(f, t[0]);
            put(f, t[1]);
            put(f, t[2]);
        }
    }
    const auto pack = [&](const glm::vec3& p, byte(&v)[3])
    {
        for (int i = 0; i < 3; ++i)
        {
            v[i] = static_cast<byte>(za::clamp(static_cast<int>((p[i] - lo[i]) / scale[i] + 0.5f), 0, 255));
        }
    };
    for (int sh = 0; sh < shapes; ++sh)
    {
        put(f, 0); // ALIAS_SINGLE
        byte bmin[3], bmax[3];
        pack(lo, bmin);
        pack(hi, bmax);
        for (const byte c : bmin)
        {
            f.pushBack(c);
        }
        f.pushBack(0);
        for (const byte c : bmax)
        {
            f.pushBack(c);
        }
        f.pushBack(0);
        char name[16]{};
        q_snprintf(name, sizeof(name), "rubble%d", sh);
        for (const char c : name)
        {
            f.pushBack(static_cast<byte>(c));
        }
        for (int face = 0; face < 6; ++face)
        {
            const glm::vec3* q = pos[sh];
            const glm::vec3 a = q[order[face][0]], bq = q[order[face][1]], c = q[order[face][2]], d = q[order[face][3]];
            // (clockwise seen from outside: the cross product points in)
            const glm::vec3 out = -glm::normalize(glm::cross(bq - a, c - a) + glm::cross(c - a, d - a));
            const byte      ni  = mdlbuild::nearestNormal(out);
            for (int k = 0; k < 4; ++k)
            {
                byte v[3];
                pack(q[order[face][k]], v);
                f.pushBack(v[0]);
                f.pushBack(v[1]);
                f.pushBack(v[2]);
                f.pushBack(ni);
            }
        }
    }
    byte* out = static_cast<byte*>(VR_HeapMalloc(f.size() + 1));
    ZA_MEMCPY(out, f.data(), f.size());
    out[f.size()] = 0;
    com_filesize  = static_cast<int>(f.size());
    if (path_id)
    {
        *path_id = 0;
    }
    return out;
}

// ---------------------------------------------------------------------------------------------------------------------
// The chunks.

[[nodiscard]] int most()
{
    return za::clamp(static_cast<int>(vr_geomod_rubble_max.value), 0, capacity);
}

// (yardmaps) A chunk's first hard landing heard as what it is made of (physsound's knocks, the client's own: no entity,
// no network): the light ones for the crumbs, the medium for the blocks, higher the smaller it is. At most one every
// landGap seconds: a crater's thirty chunks patter, they don't roar (one that lands in another's gap may be heard at
// its next bounce).
constexpr float  landSpeed = 140.f; // into the surface, units a second: slower lands unheard
constexpr double landGap   = 0.07;  // seconds between two landings heard
void             landed(Chunk& c, float into, double now)
{
    const float volume = static_cast<float>(vr_geomod_rubble_sound.value);
    if (c.heard || into < landSpeed || volume <= 0.f || now - state.lastLanding < landGap)
    {
        return;
    }
    c.heard           = true;
    state.lastLanding = now;
    physsound::localImpact(static_cast<physsound::Material>(c.sound),
                           c.size >= 1.f ? 1 : 0,
                           c.pos,
                           volume * za::clamp(into / 500.f, 0.25f, 1.f) * za::clamp(c.size, 0.4f, 1.f),
                           za::clamp(1.25f - 0.25f * c.size, 0.8f, 1.3f));
}

void retire(Chunk& c)
{
    if (c.id)
    {
        c.id = 0;
        --state.live;
    }
}

void trimChunks(int limit)
{
    while (state.chunks.size() > static_cast<za::SizeT>(limit))
    {
        retire(state.chunks.back());
        state.chunks.popBack();
    }
}

// Fill vacancies, then overwrite in a ring. This avoids moving every entity for every fragment.
// A pile references both a slot and its occupant so eviction wakes anything sitting on it.
Chunk& newChunk(int limit)
{
    trimChunks(limit);
    if (state.live == static_cast<int>(state.chunks.size()) && state.live < limit)
        state.chunks.pushBack(Chunk{});
    if (state.cursor >= state.chunks.size())
        state.cursor = 0;
    if (state.live < static_cast<int>(state.chunks.size()))
    {
        while (state.chunks[state.cursor].id)
            state.cursor = (state.cursor + 1) % state.chunks.size();
        ++state.live;
    }
    Chunk& c = state.chunks[state.cursor++];
    c        = {};
    c.id     = static_cast<unsigned>(++state.thrown);
    return c;
}

float thickness(Material m)
{
    switch (m)
    {
        case Material::Wood:
            return 0.27f;
        case Material::Glass:
            return 0.11f;
        case Material::Metal:
            return 0.19f;
        default:
            return 0.6f;
    }
}

glm::vec3 supportEnd(const Chunk& c)
{
    return c.pos - glm::vec3{0.f, 0.f, c.size * half + 2.f};
}

void wake(Chunk& c)
{
    c.base    = -1;
    c.layer   = 0;
    c.rolls   = 0;
    c.resting = c.worldSupported = c.heard = c.posed = false;
    c.born                                           = cl.time;
}

// Only the last, slow bounce looks for neighbours. Never do pairwise physics on sleeping chunks.
bool pile(Chunk& c)
{
    int       best = -1;
    float     high = c.pos.z;
    glm::vec3 offset{};
    float     radius{};
    for (za::SizeT i = 0; i < state.chunks.size(); ++i)
    {
        const Chunk& base = state.chunks[i];
        if (!base.id || !base.keep || !base.resting || base.layer >= 3)
            continue;
        glm::vec3   delta = c.pos - base.pos;
        const float h     = base.pos.z + base.height + c.height;
        if (h <= high || h - c.pos.z > 24.f || delta.z > c.height + base.height)
            continue;
        delta.z           = 0.f;
        const float reach = (base.size + c.size) * half * 0.84f;
        if (glm::dot(delta, delta) < reach * reach)
        {
            best   = static_cast<int>(i);
            high   = h;
            radius = reach;
            offset = delta;
        }
    }
    if (best < 0)
        return false;
    auto top         = c.pos;
    top.z            = high;
    const auto clear = worldtrace::move(c.pos, {}, {}, top, MOVE_NOMONSTERS);
    if (!clear || clear->startsolid || clear->fraction < 1.f)
        return false;
    c.pos = top;
    if (glm::dot(offset, offset) > radius * radius * 0.45f && c.rolls < 2)
    {
        const auto side = glm::normalize(offset);
        c.vel           = side * 42.f;
        c.vel.z         = 14.f;
        c.spin          = glm::vec3{-side.y, side.x, 0.f} * 10.f;
        ++c.rolls;
        ++state.activity.rolled;
        return true;
    }
    const Chunk& base = state.chunks[static_cast<za::SizeT>(best)];
    c.base            = best;
    c.baseId          = base.id;
    c.layer           = base.layer + 1;
    ++state.activity.stacked;
    return false;
}

void settle(Chunk& c, const glm::vec3& n, double now)
{
    if (c.keep && pile(c))
        return;
    c.vel       = {};
    c.spin      = {};
    c.resting   = true;
    c.nextCheck = now + 0.5;
    // Lay the broad face down, keeping its heading. Splinters should never stand on end.
    auto across = glm::cross(n, c.rot * glm::vec3{1.f, 0.f, 0.f});
    if (glm::dot(across, across) < 0.001f)
        across = glm::cross(n, glm::vec3{1.f, 0.f, 0.f});
    across = glm::normalize(across);
    c.rot  = glm::quat_cast(glm::mat3{glm::cross(across, n), across, n});
}

void step(Chunk& c, float dt, double now)
{
    if (c.resting)
    {
        if (c.base >= 0)
        {
            const auto idx = static_cast<za::SizeT>(c.base);
            if (idx >= state.chunks.size() || state.chunks[idx].id != c.baseId || !state.chunks[idx].resting)
            {
                wake(c);
                ++state.activity.dropped;
            }
            return;
        }
        if (c.nextCheck < 0.0)
        {
            // Restored during VR_NewMap before svc_time set cl.time; anchor clocks on the first live tick.
            c.born      = now;
            c.die       = now + fadeTime;
            c.nextCheck = now + (-c.nextCheck - 1.0);
        }
        if (now < c.nextCheck)
        {
            return;
        }
        // Even a skipped probe advances the clock. A later carve must wake this piece on the same tick.
        c.nextCheck = now + 0.5;
        if (c.worldSupported)
            return;
        const auto down = worldtrace::move(c.pos, glm::vec3{0.f}, glm::vec3{0.f}, supportEnd(c), MOVE_NOMONSTERS);
        if (down.hasValue() && down.value().fraction >= 1.f && !down.value().startsolid)
        {
            wake(c); // the floor under it carved away
            ++state.activity.dropped;
        }
        // MOVE_NOMONSTERS can only stop on BSP solids. Keep polling doors, lifts, ambiguous starts and
        // remote traces (no edict to distinguish a moving brush from the world).
        else if (down && down->fraction < 1.f && !down->startsolid && down->ent && !worldtrace::host().hitNonPlayer(*down))
            c.worldSupported = true;
        return;
    }
    c.vel.z -= gravity * dt;
    const glm::vec3             to = c.pos + c.vel * dt;
    const za::Optional<trace_t> tr = worldtrace::move(c.pos, glm::vec3{0.f}, glm::vec3{0.f}, to, MOVE_NOMONSTERS);
    const float                 r  = c.height;
    if (tr.hasValue() && tr.value().startsolid)
    {
        retire(c); // hidden inside a solid, no support probes or draw slots
        return;
    }
    if (!tr.hasValue() || tr.value().fraction >= 1.f)
    {
        c.pos = to;
    }
    else
    {
        const trace_t&  t = tr.value();
        const glm::vec3 n{t.plane.normal[0], t.plane.normal[1], t.plane.normal[2]};
        c.pos          = glm::vec3{t.endpos[0], t.endpos[1], t.endpos[2]} + n * za::min(r, 1.f);
        const float vn = glm::dot(c.vel, n);
        landed(c, -vn, now);
        const glm::vec3 tan = c.vel - n * vn;
        c.vel               = tan * slide - n * (vn * bounce);
        c.spin *= 0.6f;
        if (n.z > 0.7f && glm::length(c.vel) < restSpeed)
        {
            c.pos += n * (r - za::min(r, 1.f));
            settle(c, n, now);
        }
    }
    const float turn = glm::length(c.spin) * dt;
    if (turn > 1e-5f)
    {
        c.rot = glm::normalize(glm::angleAxis(turn, glm::normalize(c.spin)) * c.rot);
    }
}

void addToScene(Chunk& c)
{
    qmodel_t*   model = c.model >= 0 && c.model < static_cast<int>(state.models.size())
                            ? state.models[static_cast<za::SizeT>(c.model)]
                            : nullptr;
    const float left  = c.keep ? fadeTime : static_cast<float>(c.die - cl.time);
    const float alpha = za::clamp(left / fadeTime, 0.f, 1.f);
    if (!model || cl_numvisedicts >= MAX_VISEDICTS || alpha <= 0.f)
    {
        return;
    }
    entity_t& e = c.ent;
    if (e.model != model)
    {
        e = entity_t{};
        e.lerpflags |= LERP_RESETANIM | LERP_RESETMOVE;
        c.posed = false;
    }
    e.model    = model;
    e.frame    = c.shape;
    e.skinnum  = 0;
    e.colormap = vid.colormap;
    e.scale = static_cast<unsigned char>(za::clamp(units::worldScale() * ENTSCALE_DEFAULT * c.size + 0.5f, 1.f, 255.f));
    e.alpha = alpha >= 1.f ? ENTALPHA_DEFAULT : static_cast<unsigned char>(ENTALPHA_ENCODE(alpha));
    // Keep a settled piece's transform across frames, stereo eyes and extra seats.
    if (!c.posed)
    {
        const glm::mat3 m = glm::mat3_cast(c.rot);
        const glm::vec3 a = hands::anglesFromVectors(m[0], m[2]);
        const glm::vec3 angles{-a.x, a.y, a.z}; // alias models' pitch is the other way
        for (int i = 0; i < 3; i++)
        {
            e.origin[i] = c.pos[i];
            e.angles[i] = angles[i];
        }
        c.posed = c.resting;
    }
    cl_visedicts[cl_numvisedicts++] = &e;
}

} // namespace

void published(const carveview::Burst& hit)
{
    if (hit.effect != carveview::Effect::None && (hit.texture[0] || hit.effect == carveview::Effect::Drill))
        state.published.pushBack(hit);
}

void burst(const carveview::Burst& hit)
{
    if (hit.effect == carveview::Effect::None || !hit.texture[0] || vr_geomod_rubble.value == 0.f)
        return;
    const int count = countFor(hit.texture, hit.radius);
    if (!count)
        return;
    // Reserve room in a brick spray for the loose props. Keep the same total piece budget.
    const bool bricks = vr_geomod_loose.value &&
                        (hit.effect == carveview::Effect::Blast || hit.effect == carveview::Effect::Blow) &&
                        hit.radius >= 24.f && glm::abs(hit.normal.z) < 0.7f &&
                        blastcarve::materialOf(hit.texture) == Material::Brick;
    spawn(hit.texture, hit.at, hit.normal, hit.radius, bricks ? za::max(1, count - 2) : count, hit.seed);
    if (hit.through())
        spawn(hit.texture, hit.tip, -hit.normal, hit.radius * 1.4f, count, hit.seed ^ 0x7f4a7c15u);
}

int countFor(const char* texture, const float radius)
{
    const double times = static_cast<double>(vr_geomod_rubble_amount.value) *
                         static_cast<double>(za::max(geomodtex::marksOf(texture).debris, 0.f));
    return static_cast<int>(za::clamp(static_cast<double>(radius) / 3.3 * times, 0.0, 32.0) + 0.5);
}

void spawn(const char* texture, const glm::vec3& at, const glm::vec3& normal, float radius, int count, za::U32 seed)
{
    if (!vr_geomod_rubble.value || !cl.worldmodel || !texture || !texture[0] || radius <= 0.f)
    {
        return;
    }
    za::U32         s   = seed | 1u;
    const glm::vec3 n   = glm::length(normal) > 1e-4f ? glm::normalize(normal) : glm::vec3{0.f, 0.f, 1.f};
    const glm::vec3 ref = glm::abs(n.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 t1 = glm::normalize(glm::cross(n, ref)), t2 = glm::cross(n, t1);
    if (!vr_geomod_aftermath.value && count > 0)
        (void)particles::spawn(at + n * 4.f, n, particles::Preset::WallDust, za::min(48, count * 4));

    const int limit = most();
    const int model = limit > 0 && count > 0 ? modelFor(texture) : -1;
    if (model < 0)
    {
        return;
    }
    const float life   = za::max(static_cast<float>(vr_geomod_rubble_life.value), 0.f);
    const float height = half * thickness(blastcarve::materialOf(texture));
    const auto  sound  = static_cast<za::U8>(physsound::materialOfTexture(texture));
    for (int i = 0; i < count; ++i)
    {
        Chunk&          c    = newChunk(limit);
        const float     ang  = vrand::xorshiftRange(s, 0.f, 6.2831853f);
        const float     dist = radius * 0.6f * glm::sqrt(vrand::xorshiftRange(s, 0.f, 1.f));
        const glm::vec3 side = t1 * glm::cos(ang) + t2 * glm::sin(ang);
        c.pos                = at + side * dist + n * vrand::xorshiftRange(s, 3.f, 8.f);
        c.vel                = n * vrand::xorshiftRange(s, 120.f, 300.f) + side * vrand::xorshiftRange(s, 20.f, 140.f) +
                               glm::vec3{0.f, 0.f, vrand::xorshiftRange(s, 30.f, 150.f)};
        c.spin               = glm::vec3{vrand::xorshiftRange(s, -12.f, 12.f),
                                         vrand::xorshiftRange(s, -12.f, 12.f),
                                         vrand::xorshiftRange(s, -12.f, 12.f)};
        c.rot    = glm::angleAxis(vrand::xorshiftRange(s, 0.f, 6.2831853f), glm::normalize(c.spin + glm::vec3{0.01f}));
        c.size   = vrand::xorshiftRange(s, 0.3f, 1.0f) * za::clamp(radius / 40.f, 0.6f, 1.6f);
        c.shape  = static_cast<int>(vrand::xorshiftRange(s, 0.f, static_cast<float>(shapes) - 0.01f));
        c.model  = model;
        c.sound  = sound;
        c.born   = cl.time;
        c.die    = c.born + life * vrand::xorshiftRange(s, 0.8f, 1.2f) + fadeTime;
        c.height = c.size * height;
        c.keep   = vr_geomod_rubble_keep.value && c.size >= 0.44f;
        if (c.keep && !(i % 3))
            c.vel *= 0.28f; // heavier pieces slump at the foot of the wall
    }
}

void fling(const char* texture, const glm::vec3& at, const glm::vec3& vel, float size, za::U32 seed)
{
    if (!vr_geomod_rubble.value || !cl.worldmodel || !texture || !texture[0] || size <= 0.f)
    {
        return;
    }
    const int limit = most();
    const int model = limit > 0 ? modelFor(texture) : -1;
    if (model < 0)
    {
        return;
    }
    za::U32 s = seed | 1u;
    Chunk&  c = newChunk(limit);
    c.pos     = at;
    c.vel     = vel;
    c.spin    = glm::vec3{vrand::xorshiftRange(s, -20.f, 20.f),
                          vrand::xorshiftRange(s, -20.f, 20.f),
                          vrand::xorshiftRange(s, -20.f, 20.f)};
    c.rot     = glm::angleAxis(vrand::xorshiftRange(s, 0.f, 6.2831853f), glm::normalize(c.spin + glm::vec3{0.01f}));
    c.size    = size;
    c.shape   = static_cast<int>(vrand::xorshiftRange(s, 0.f, static_cast<float>(shapes) - 0.01f));
    c.model   = model;
    c.sound   = static_cast<za::U8>(physsound::materialOfTexture(texture));
    c.born    = cl.time;
    // (a drill's crumbs: half a crater's chunks' life)
    c.die = c.born +
            za::max(static_cast<float>(vr_geomod_rubble_life.value), 0.f) * 0.5f * vrand::xorshiftRange(s, 0.8f, 1.2f) +
            fadeTime;
    c.height = c.size * half * thickness(blastcarve::materialOf(texture));
    c.keep   = vr_geomod_rubble_keep.value && c.size >= 0.44f;
}

bool colourOf(const char* texture, glm::vec3& out)
{
    if (!texture || !texture[0])
    {
        return false;
    }
    const za::U32 key = nameKey(texture);
    for (za::SizeT i = 0; i < state.colourKeys.size(); ++i)
    {
        if (state.colourKeys[i] == key)
        {
            out = state.colours[i];
            return true;
        }
    }
    const texture_t* tex = findTexture(texture);
    if (!tex || tex->width == 0 || tex->height == 0)
    {
        return false;
    }
    // Every 4th texel of every 4th row of its top mip (the map's palette; a 64x64 texture: 256 of them).
    const byte* px = reinterpret_cast<const byte*>(tex + 1);
    glm::vec3   sum{0.f};
    int         n = 0;
    for (unsigned y = 0; y < tex->height; y += 4)
    {
        for (unsigned x = 0; x < tex->width; x += 4)
        {
            const za::U32 c = d_8to24table[px[y * tex->width + x]];
            sum += glm::vec3{static_cast<float>(c & 255u),
                             static_cast<float>((c >> 8) & 255u),
                             static_cast<float>((c >> 16) & 255u)};
            ++n;
        }
    }
    out = n > 0 ? sum / (255.f * static_cast<float>(n)) : glm::vec3{0.5f};
    if (textweaks::Transform t; textweaks::transformOf(tex, t)) // (the wall as it looks)
    {
        out = textweaks::apply(t, out);
    }
    state.colourKeys.pushBack(key);
    state.colours.pushBack(out);
    return true;
}

void forgetColours()
{
    state.colourKeys.clear();
    state.colours.clear();
}

Activity activity()
{
    return state.activity;
}

void scatter(const glm::vec3& at)
{
    if (!state.live || !vr_geomod_rubble.value)
        return;
    constexpr float reach = 168.f;
    for (auto& c : state.chunks)
    {
        if (!c.id || !c.resting)
            continue;
        const glm::vec3 delta = c.pos - at;
        const float     d2    = glm::dot(delta, delta);
        if (d2 >= reach * reach)
            continue;
        const auto tr = worldtrace::move(at, {}, {}, c.pos, MOVE_NOMONSTERS);
        if (tr && (tr->startsolid || tr->fraction < 0.98f))
            continue;
        const float d     = glm::sqrt(d2);
        const float speed = (1.f - d / reach) * 360.f / (0.65f + c.size);
        wake(c);
        c.vel   = delta * (speed / za::max(d, 1.f));
        c.vel.z = glm::abs(c.vel.z) * 0.4f + speed * 0.75f;
        c.spin  = glm::vec3{-c.vel.y, c.vel.x, c.vel.z} * 0.055f;
        ++state.activity.scattered;
    }
}

namespace
{
void footsteps(double now)
{
    if (!vr_geomod_aftermath.value || now < state.nextFoot)
        return;
    state.nextFoot = now + 0.12;

    // Each seat can see a different group of players, but all step in the same rubble.
    bool       seen[MAX_SCOREBOARD]{};
    const auto visit = [&](const PlayerSample& player)
    {
        const int slot = player.entNum - 1;
        if (slot < 0 || slot >= MAX_SCOREBOARD || seen[slot])
            return;
        seen[slot]         = true;
        const auto& pos    = player.feet;
        auto&       last   = state.feet[slot];
        const auto  delta  = pos - last;
        const float travel = delta.x * delta.x + delta.y * delta.y;
        if (travel < 100.f)
            return;
        last = pos;
        if (travel > 96.f * 96.f || glm::abs(delta.z) > 16.f)
            return;
        for (const auto& c : state.chunks)
        {
            if (!c.id || !c.resting)
                continue;
            const auto diff = c.pos - pos;
            if (glm::abs(diff.z) > 9.f || glm::dot(diff, diff) > 16.f * 16.f)
                continue;
            (void)particles::spawn(c.pos, {0.f, 0.f, 1.f}, particles::Preset::WallDust, 4);
            ++state.activity.footsteps;
            break;
        }
    };
    seat::forEachLocalSeat([&](const SeatCtx& view)
    {
        if (view.signedOn())
            forEachVisiblePlayer(view, visit);
    });
}
} // namespace

void step(const WorldStep& now)
{
    // The local server can publish before its brush entities reach the client.
    // Resolve against the visible models once, before this frame's decal upload.
    for (const auto& hit : state.published)
        aftermath::begin(hit, cl);
    state.published.clear();
    const float dt = now.seconds(0.05);
    if (dt > 0.f)
        aftermath::step(now.now());
    if (dt <= 0.f || !state.live)
        return;
    trimChunks(vr_geomod_rubble.value ? most() : 0);
    const bool changed = cells::take(state.supports, state.dirty);
    for (Chunk& c : state.chunks)
    {
        if (!c.id)
            continue;
        if (!vr_geomod_rubble_keep.value)
            c.keep = false;
        if ((!c.keep && now.now() >= c.die) || (!c.resting && now.now() - c.born > 12.0))
        {
            retire(c);
            continue;
        }
        if (changed && c.resting && state.dirty.meets(supportEnd(c), c.pos))
        {
            c.worldSupported = false;
            c.nextCheck      = 0.0;
        }
        step(c, dt, now.now());
    }
    footsteps(now.now());
}

void draw()
{
    if (!state.live)
        return;
    for (Chunk& c : state.chunks)
    {
        if (c.id)
            addToScene(c);
    }
}

namespace
{
// The models' slots may be another's now: the chunks name theirs by its place in the list, so they go too.
void forgetModels()
{
    clear();
    state.models.clear();
    state.modelKeys.clear();
}
mem::Reset rubbleModelSlotsReset{"rubble", mem::ResetEvent::ModelSlots, mem::ResetPhase::State, &forgetModels};
} // namespace

// Store sleeping pieces bottom first. A smaller pool on load can take any prefix
// without losing its supports. A texture key is enough to find a precached model.
void saveFx(savefx::Writer& w)
{
    if (!state.live || !vr_geomod_rubble_keep.value)
        return;
    za::U16 saved[capacity]{};
    za::U16 written = 0;
    for (int layer = 0; layer <= 3; ++layer)
        for (za::SizeT i = 0; i < state.chunks.size(); ++i)
        {
            const Chunk& c = state.chunks[i];
            if (!c.id || !c.keep || !c.resting || c.layer != layer)
                continue;
            const auto base = static_cast<za::SizeT>(c.base);
            if (layer && (base >= state.chunks.size() || c.baseId != state.chunks[base].id || !saved[base]))
                continue;
            saved[i] = ++written;
            w.u16(layer ? saved[base] : 0);
            w.u32(state.modelKeys[c.model]);
            w.u8(static_cast<za::U8>(c.shape));
            w.f32(c.size);
            for (int k = 0; k < 3; ++k)
                w.f32(c.pos[k]);
            for (int k = 0; k < 4; ++k)
                w.f32(c.rot[k]);
        }
}

namespace
{
void restorePiles()
{
    float     shift{};
    auto      r     = savefx::take(savefx::Section::Rubble, cl.mapname, shift);
    const int limit = most();
    while (r.ok && r.p < r.end && state.live < limit && vr_geomod_rubble_keep.value)
    {
        const int  base  = static_cast<int>(r.u16()) - 1;
        const auto key   = r.u32();
        za::SizeT  model = 0;
        while (model < state.modelKeys.size() && state.modelKeys[model] != key)
            ++model;
        const auto* texture = model < state.models.size() && state.models[model] ? textureOf(state.models[model]->name) : nullptr;
        if (!texture || base >= state.live || (base >= 0 && state.chunks[base].layer >= 3))
            return;
        Chunk& c = newChunk(limit);
        c.shape  = r.u8();
        c.size   = r.f32();
        for (int k = 0; k < 3; ++k)
            c.pos[k] = r.f32();
        for (int k = 0; k < 4; ++k)
            c.rot[k] = r.f32();
        const bool valid = c.size > 0.f && c.size <= 3.f && glm::length(c.pos) < 1e6f &&
                           glm::abs(glm::length(c.rot) - 1.f) < 0.001f;
        if (!r.ok || c.shape >= shapes || !valid)
        {
            retire(c);
            return;
        }
        c.model  = static_cast<int>(model);
        c.sound  = static_cast<za::U8>(physsound::materialOfTexture(texture));
        c.height = c.size * half * thickness(blastcarve::materialOf(texture));
        c.heard = c.keep = c.resting = true;
        c.born                       = 0.0;
        c.die                        = fadeTime;
        c.nextCheck                  = -1.0 - (state.live % 32) / 64.0;
        if (base >= 0)
        {
            c.base   = base;
            c.baseId = state.chunks[base].id;
            c.layer  = state.chunks[base].layer + 1;
        }
    }
}
} // namespace

void prepare()
{
    clear();
    physsound::localPrecache(); // (yardmaps: the landings' recordings)
    forgetModels();             // (Mod_ForName finds them again: a new map's textures)
    forgetColours();
    // geomodperf4: each world texture's model made now, behind the loading screen, with carving on: a texture's first
    // crater made it on the frame its rubble flew (0.3-1 ms each, but 50-620 ms frames seen on vrstart in the soak).
    // The textures a crater can take (vr_blastcarve.cpp pickTexture): not liquids or sky. Carving turned on later:
    // each made at its first crater, as before. (e1m1: 79 models in 17.5 ms of the load)
    const qmodel_t* w = cl.worldmodel;
    if (vr_geomod.value == 0.f || vr_geomod_rubble.value == 0.f || !w || !w->textures)
    {
        return;
    }
    // The scene keeps pointers into the pool. Reserve once so an explosion need not move live entities.
    state.chunks.reserve(static_cast<za::SizeT>(most()));
    for (int i = 0; i < w->numtextures; ++i)
    {
        const texture_t* t = w->textures[i];
        if (t && t->width > 0 && t->height > 0 && t->name[0] && t->name[0] != '*' && q_strncasecmp(t->name, "sky", 3))
        {
            (void)modelFor(t->name);
        }
    }
    // A second hit can strike the exposed inside of a cut. These textures aren't
    // in the BSP. Include them in the model table before decoding saved piles.
    (void)modelFor(geomod::rockName);
    (void)modelFor(geomod::coreName);
    for (const char* name : geomod::insideNames)
        if (geomod::usesInside(name))
            (void)modelFor(name);
    restorePiles();
}

void clear()
{
    state.published.clear();
    aftermath::clear();
    state.chunks.clear();
    state.cursor   = 0;
    state.live     = 0;
    state.activity = {};
    state.nextFoot = 0.0;
    for (auto& p : state.feet)
        p = glm::vec3{1e6f};
    state.lastLanding = -1.0;
}

int liveCount()
{
    return state.live;
}

int movingCount()
{
    int n = 0;
    for (const Chunk& c : state.chunks)
    {
        n += c.id && !c.resting ? 1 : 0;
    }
    return n;
}

int thrownCount()
{
    return state.thrown;
}

bool isModel(const char* name)
{
    return textureOf(name) != nullptr;
}

const char* textureOf(const char* name)
{
    const za::SizeT n = ZA_STRLEN(prefix);
    return name && ZA_STRNCMP(name, prefix, n) == 0 ? name + n : nullptr;
}

byte* derivedFile(const char* name, unsigned int* path_id)
{
    const za::SizeT n = ZA_STRLEN(prefix);
    if (!name || ZA_STRNCMP(name, prefix, n) != 0)
    {
        return nullptr;
    }
    texture_t* tex = findTexture(name + n);
    return tex ? build(tex, path_id) : nullptr;
}

} // namespace qvr::rubble

extern "C" void VR_RubbleBlast(const vec3_t pos)
{
    qvr::rubble::scatter({pos[0], pos[1], pos[2]});
}
