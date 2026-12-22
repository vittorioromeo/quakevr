// vr_amb_fx.cpp -- ambient embers, steam and drips (vr_amb_fx.hpp; docs/vr-port/archive/ROUND26.md, "ambfx").

#include "vr_seat_ctx.hpp"
#include "vr_amb_fx.hpp"
#include "vr_api_core.h"
#include "vr_framestep.hpp"
#include "vr_ambient.hpp"
#include "vr_particles.hpp"
#include "vr_particles_internal.hpp"
#include "vr_decals.hpp"
#include "vr_water.hpp"
#include "vr_smoulder.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_debris.hpp"
#include "vr_profile.hpp"
#include "vr_testkit.hpp"
#include "vr_hash.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "tunables/vr_tunables_amb.hpp"
#include "tunables/vr_tunables_misc_w.hpp"
#include "vr_tunables_api.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"
#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include "q_defs.h"
#include "q_sound.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "vr_gravity.hpp"
#include "vr_wind.hpp"
#include "vr_entlists.hpp"
#include "sys.h"

namespace qvr::ambfx
{
namespace
{
using namespace qvr::particles::detail;

enum Kind : za::U8
{
    KindLava,  // embers off a lava top
    KindGrate, // steam out of a grate or vent floor, in puffs now and then
    KindSlime, // thin steam wisping off slime
    KindDrip,  // drops off a ceiling
    KindCount
};

enum Effect : int
{
    Embers,
    Steam,
    Drips,
    EffectCount
};

constexpr float CELL = 256.f; // the sources' buckets (units)

struct Source
{
    glm::vec3 pos;        // on the face (a drip: on the ceiling)
    float     landZ{0.f}; // a drip: where it lands (the floor, or the liquid's surface)
    za::U32   seed{0};    // its hash: which levels keep it (rank), its rhythm
    Kind      kind{KindLava};
    za::U8    liquid{0}; // a drip: 0 lands on the floor, 1 into water, 2 into slime
    za::U8    damp{0};   // a drip: off a damp texture (else only over a liquid)
};

struct Landing
{
    double    at;
    glm::vec3 where;
    za::U8    liquid;
};

constexpr int MAX_LANDINGS = 48;

// The map's sources and their buckets (prepare), the frame's counts, the drops on their way down.
struct AmbState
{
    za::Vector<Source>  sources;   // sorted by bucket
    za::Vector<za::U32> cellStart; // per bucket: its first source (cellsX * cellsY + 1)
    int                 cellsX{0}, cellsY{0};
    glm::vec2           origin{0.f};
    za::U64             hash{0};
    int                 count[KindCount]{};
    double              buildMs{0.0};
    char                mapName[64]{};
    bool                built{false};

    Landing landings[MAX_LANDINGS]{};
    int     numLandings{0};
    double  lastSound{-1e9};

    // The last frame's, and since the last vr_amb_info / test step.
    int    visited[EffectCount]{}, made[EffectCount]{};
    int    flames{0}, bodies{0};
    double frameMs{0.0}, mostMs{0.0};
    int    total[EffectCount]{};
    int    flameEmbers{0}, landed{0}, landedLiquid{0}, sounds{0}, soundsPlayed{0}, ripples{0};

    sfx_t* plink[4]{};
    sfx_t* tap[3]{};
};
AmbState st; // seat-shared: the map's sources and the effects round the first seat's view (cosmetic, like the grass's chunks)

za::FastNonCryptoRng rng{0xA3B1E5u}; // seat-shared: cosmetic randomness

char lineBuf[4][160]; // seat-shared: Debug > Embers, Steam and Drips' status lines

// ---------------------------------------------------------------------------------------------------------------
// Settings

[[nodiscard]] int levelOf(Effect e)
{
    const cvar_t& c = e == Embers ? vr_amb_embers : e == Steam ? vr_amb_steam : vr_amb_drips;
    return za::clamp(static_cast<int>(c.value), 0, 3);
}

// A level's share of the sources kept, rate and distance (Low's sources are a subset of Medium's: by hash rank).
constexpr float LEVEL_KEEP[4] = {0.f, 0.4f, 0.7f, 1.f};
constexpr float LEVEL_RATE[4] = {0.f, 0.6f, 1.f, 1.35f};
constexpr float LEVEL_DIST[4] = {0.f, 0.6f, 0.8f, 1.f};

[[nodiscard]] Effect effectOf(Kind k)
{
    return k == KindLava ? Embers : k == KindDrip ? Drips : Steam;
}

[[nodiscard]] float rank01(za::U32 seed)
{
    return static_cast<float>((seed >> 8) & 0xFFFFu) * (1.f / 65536.f);
}

// The wind (Debug > Tunables > Graphics > Ambient > Wind): the grass shader's direction, slow gusts.
// The map's gusts (vr_wind.hpp) carry them too.
[[nodiscard]] glm::vec3 windNow(const glm::vec3& head)
{
    const float w = za::clamp(vr_amb_wind.value, 0.f, 200.f);
    if (w <= 0.f)
    {
        return glm::vec3{0.f};
    }
    const float     t     = static_cast<float>(cl.time);
    const float     gust  = 0.65f + 0.35f * za::sin(t * 0.37f + 2.f * za::sin(t * 0.13f));
    const glm::vec2 blown = gusts::at(glm::vec2{head}) * za::clamp(vr_wind_dust.value, 0.f, 500.f);
    return glm::vec3{0.82f, 0.57f, 0.f} * (w * gust * 1.0193f) + // (|(0.82, 0.57)| = 0.9987: unit length)
           glm::vec3{blown, 0.f};
}

// ---------------------------------------------------------------------------------------------------------------
// The scan (prepare)

[[nodiscard]] bool hasCI(const char* s, const char* sub)
{
    return q_strcasestr(s, sub) != nullptr;
}

// The texture lists (his maps: the id1 maps' textures scanned, ROUND26 "ambfx"; a mod's names often match too).
[[nodiscard]] bool grateTexture(const char* n)
{
    // ambfix3 (his flat note e1m1 15-34-59): id1 has no open vent. Its slotted floors (sfloor4_5, sfloor4_7: e1m1's
    // metal steps) and the comp1_4 grille are closed metal with the slots painted on; they puffed steam. Only a
    // texture named as a grate, grille, vent or drain (a mod's) vents now: none in id1 (ROUND26 "ambfix3": the
    // counts per map), so Steam is Off by default and slime keeps its wisps when he turns it on.
    if (!q_strncasecmp(n, "sfloor", 6) || !q_strncasecmp(n, "comp1", 5) || hasCI(n, "step"))
    {
        return false;
    }
    return hasCI(n, "grate") || hasCI(n, "grill") || hasCI(n, "vent") || hasCI(n, "drain");
}

[[nodiscard]] bool dampTexture(const char* n)
{
    return hasCI(n, "rock") || hasCI(n, "swamp") || hasCI(n, "cave") || hasCI(n, "moss") || hasCI(n, "wet") ||
           hasCI(n, "mud") || hasCI(n, "sewer") || hasCI(n, "slime") || hasCI(n, "drip");
}

[[nodiscard]] int contentsAt(const glm::vec3& p)
{
    qmodel_t* const world = cl.worldmodel;
    vec3_t          v{p.x, p.y, p.z};
    const mleaf_t*  leaf = Mod_PointInLeaf(v, world);
    return leaf ? VR_LiquidContents(world, v, leaf->contents) : CONTENTS_SOLID; // (a teleporter: no liquid)
}

[[nodiscard]] bool insidePoly(const za::Vector<glm::vec3>& poly, const glm::vec3& n, const glm::vec3& p)
{
    // Convex: p on the same side of every edge (Quake's faces wind clockwise seen from the front: the inner side is
    // the negative one; either winding taken).
    const za::SizeT c   = poly.size();
    int             neg = 0, pos = 0;
    for (za::SizeT i = 0; i < c; ++i)
    {
        const glm::vec3& a = poly[i];
        const glm::vec3& b = poly[(i + 1) % c];
        const float      s = glm::dot(glm::cross(b - a, p - a), n);
        neg += s < 0.f ? 1 : 0;
        pos += s > 0.f ? 1 : 0;
    }
    return neg == 0 || pos == 0;
}

// A drip's fall from `p` on a ceiling: where it lands and in what; false: none (a liquid or a wall at once, too far).
[[nodiscard]] bool dripFall(const glm::vec3& p, float& landZ, za::U8& liquid)
{
    const glm::vec3 from = p - glm::vec3{0.f, 0.f, 1.5f};
    if (contentsAt(from) != CONTENTS_EMPTY)
    {
        return false;
    }
    const float maxFall = za::clamp(vr_amb_drip_max_fall.value, 32.f, 2048.f);
    glm::vec3   where, normal;
    float       f;
    if (!decals::trace(from, from - glm::vec3{0.f, 0.f, maxFall}, where, normal, f) || normal.z < 0.6f)
    {
        return false;
    }
    if (from.z - where.z < 24.f)
    {
        return false; // (a low ledge: nothing to see fall)
    }
    const int c = contentsAt(where + glm::vec3{0.f, 0.f, 1.f});
    if (c == CONTENTS_WATER || c == CONTENTS_SLIME)
    {
        float lo = where.z, hi = from.z; // the surface between, to half a unit
        for (int i = 0; i < 12 && hi - lo > 0.5f; i++)
        {
            const float mid                              = 0.5f * (lo + hi);
            (contentsAt({p.x, p.y, mid}) == c ? lo : hi) = mid;
        }
        landZ  = lo;
        liquid = c == CONTENTS_WATER ? 1 : 2;
        return from.z - landZ >= 24.f;
    }
    if (c != CONTENTS_EMPTY)
    {
        return false; // lava (it would never reach), or solid
    }
    landZ  = where.z;
    liquid = 0;
    return true;
}

void addFace(const qmodel_t*        m,
             const msurface_t*      surf,
             Kind                   kind,
             bool                   damp,
             za::U32                mapSeed,
             za::Vector<glm::vec3>& poly,
             za::Vector<Source>&    out)
{
    poly.clear();
    for (int i = 0; i < surf->numedges; ++i)
    {
        const int    e = m->surfedges[surf->firstedge + i];
        const float* v = e > 0 ? m->vertexes[m->edges[e].v[0]].position : m->vertexes[m->edges[-e].v[1]].position;
        poly.pushBack(glm::vec3{v[0], v[1], v[2]});
    }
    if (poly.size() < 3)
    {
        return;
    }
    glm::vec3 n{surf->plane->normal[0], surf->plane->normal[1], surf->plane->normal[2]};
    if (surf->flags & SURF_PLANEBACK)
    {
        n = -n;
    }
    const float d = glm::dot(n, poly[0]);
    float       spacing;
    switch (kind)
    {
        case KindLava:
            spacing = vr_amb_ember_spacing.value;
            break;
        case KindGrate:
            spacing = vr_amb_steam_spacing.value;
            break;
        case KindSlime:
            spacing = vr_amb_steam_slime_spacing.value;
            break;
        default:
            spacing = vr_amb_drip_spacing.value;
            break;
    }
    spacing = za::clamp(spacing, 16.f, 1024.f);
    glm::vec2 lo{1e30f}, hi{-1e30f};
    for (const glm::vec3& v : poly)
    {
        lo = glm::min(lo, glm::vec2{v});
        hi = glm::max(hi, glm::vec2{v});
    }
    // A world-aligned jittered grid: coplanar faces share it (a seam gets no double row); the plane's height and the
    // kind in the seed (a ceiling's grid is not its floor's).
    const za::U32 planeSeed = hashU32(mapSeed ^ (static_cast<za::U32>(kind) * 0x9E3779B9u) ^
                                      static_cast<za::U32>(static_cast<za::I32>(za::floor(d * 4.f))) * 0x85EBCA6Bu);
    const int     x0 = static_cast<int>(za::floor(lo.x / spacing)), x1 = static_cast<int>(za::floor(hi.x / spacing));
    const int     y0 = static_cast<int>(za::floor(lo.y / spacing)), y1 = static_cast<int>(za::floor(hi.y / spacing));
    if ((x1 - x0 + 1) * (y1 - y0 + 1) > 20000)
    {
        return; // (a huge face at a tiny spacing: a tunable gone wild)
    }
    for (int cy = y0; cy <= y1; ++cy)
    {
        for (int cx = x0; cx <= x1; ++cx)
        {
            const za::U32 h = hashU32(
                planeSeed ^ hashU32(static_cast<za::U32>(cx) * 73856093u ^ static_cast<za::U32>(cy) * 19349663u));
            const float jx = static_cast<float>(h & 0xFFu) * (1.f / 256.f);
            const float jy = static_cast<float>((h >> 24) & 0xFFu) * (1.f / 256.f);
            glm::vec3   p{(static_cast<float>(cx) + 0.1f + 0.8f * jx) * spacing,
                          (static_cast<float>(cy) + 0.1f + 0.8f * jy) * spacing,
                          0.f};
            p.z = (d - n.x * p.x - n.y * p.y) / n.z;
            if (!insidePoly(poly, n, p))
            {
                continue;
            }
            Source s;
            s.pos  = p;
            s.seed = hashU32(h ^ 0x51ED27u);
            s.kind = kind;
            if (kind == KindDrip)
            {
                if (!dripFall(p, s.landZ, s.liquid))
                {
                    continue;
                }
                s.damp = damp ? 1 : 0;
                // Only a damp ceiling, or one over a liquid (fewer: vr_amb_drip_over_water's share).
                if (!damp &&
                    (s.liquid == 0 || rank01(hashU32(s.seed)) >= za::clamp(vr_amb_drip_over_water.value, 0.f, 1.f)))
                {
                    continue;
                }
            }
            else if (kind == KindGrate && rank01(hashU32(s.seed)) >= za::clamp(vr_amb_steam_keep.value, 0.f, 1.f))
            {
                continue; // (not every grate vents)
            }
            out.pushBack(s);
        }
    }
}

void scan()
{
    const double t0 = Sys_DoubleTime();
    st.sources.clear();
    st.cellStart.clear();
    for (int& c : st.count)
    {
        c = 0;
    }
    st.hash        = 1469598103934665603ull;
    st.built       = false;
    st.numLandings = 0;
    qmodel_t* m    = cl.worldmodel;
    if (!m || m->type != mod_brush || !m->surfaces)
    {
        return;
    }
    q_strlcpy(st.mapName, m->name, sizeof(st.mapName));
    const za::U32 mapSeed = static_cast<za::U32>(debris::hashString(m->name));

    za::Vector<Source>    found;
    za::Vector<glm::vec3> poly;
    const int             first = za::max(m->firstmodelsurface, 0);
    const int             last  = za::min(first + m->nummodelsurfaces, m->numsurfaces);
    for (int i = first; i < last; ++i)
    {
        const msurface_t* surf = &m->surfaces[i];
        if (!surf->plane || !surf->texinfo || surf->texinfo->texnum < 0 || surf->texinfo->texnum >= m->numtextures)
        {
            continue;
        }
        const texture_t* tx = m->textures[surf->texinfo->texnum];
        if (!tx || tx->type == TEXTYPE_SKY || (surf->flags & SURF_DRAWSKY))
        {
            continue;
        }
        float nz = surf->plane->normal[2];
        if (surf->flags & SURF_PLANEBACK)
        {
            nz = -nz;
        }
        if (tx->type == TEXTYPE_LAVA)
        {
            if (nz > 0.7f)
            {
                addFace(m, surf, KindLava, false, mapSeed, poly, found);
            }
            continue;
        }
        if (tx->type == TEXTYPE_SLIME)
        {
            if (nz > 0.7f)
            {
                addFace(m, surf, KindSlime, false, mapSeed, poly, found);
            }
            continue;
        }
        if (TEXTYPE_ISLIQUID(tx->type) || (surf->flags & SURF_DRAWTURB))
        {
            continue;
        }
        if (nz > 0.7f && grateTexture(tx->name))
        {
            addFace(m, surf, KindGrate, false, mapSeed, poly, found);
        }
        else if (nz < -0.7f)
        {
            addFace(m, surf, KindDrip, dampTexture(tx->name), mapSeed, poly, found);
        }
    }

    // Buckets over the map's xy.
    const glm::vec2 lo{m->mins[0], m->mins[1]}, hi{m->maxs[0], m->maxs[1]};
    st.origin         = glm::vec2{za::floor(lo.x / CELL), za::floor(lo.y / CELL)} * CELL;
    st.cellsX         = za::clamp(static_cast<int>((hi.x - st.origin.x) / CELL) + 1, 1, 1024);
    st.cellsY         = za::clamp(static_cast<int>((hi.y - st.origin.y) / CELL) + 1, 1, 1024);
    const auto cellOf = [](const glm::vec3& p)
    {
        const int cx = za::clamp(static_cast<int>((p.x - st.origin.x) / CELL), 0, st.cellsX - 1);
        const int cy = za::clamp(static_cast<int>((p.y - st.origin.y) / CELL), 0, st.cellsY - 1);
        return static_cast<za::U32>(cy * st.cellsX + cx);
    };
    const za::SizeT cells = static_cast<za::SizeT>(st.cellsX) * static_cast<za::SizeT>(st.cellsY);
    st.cellStart.resize(cells + 1, 0u);
    for (const Source& s : found)
    {
        st.cellStart[cellOf(s.pos) + 1]++;
    }
    for (za::SizeT c = 0; c < cells; ++c)
    {
        st.cellStart[c + 1] += st.cellStart[c];
    }
    za::Vector<za::U32> fill;
    fill.resize(cells, 0u);
    st.sources.resize(found.size());
    // (bucketed in the faces' order inside a bucket: the same order, the same hash, on every machine)
    for (const Source& s : found)
    {
        const za::U32 c                       = cellOf(s.pos);
        st.sources[st.cellStart[c] + fill[c]] = s;
        fill[c]++;
    }
    for (const Source& s : st.sources)
    {
        st.count[s.kind]++;
        const za::I32 q[5] = {static_cast<za::I32>(s.pos.x * 8.f),
                              static_cast<za::I32>(s.pos.y * 8.f),
                              static_cast<za::I32>(s.pos.z * 8.f),
                              static_cast<za::I32>(s.landZ * 8.f),
                              static_cast<za::I32>(s.seed ^ (static_cast<za::U32>(s.kind) << 28))};
        for (za::I32 v : q)
        {
            st.hash = (st.hash ^ static_cast<za::U32>(v)) * 1099511628211ull;
        }
    }
    st.built   = true;
    st.buildMs = (Sys_DoubleTime() - t0) * 1000.0;
}

// ---------------------------------------------------------------------------------------------------------------
// The particles

void ember(const glm::vec3& at, float spread, float bright, const glm::vec3& wind)
{
    make(1.f,
         [&](Particle& p, int)
    {
        // A soft round glow (the spark cell's thin streak vanishes at a few metres), pixel-small.
        p.cell           = CellGlow;
        p.additive       = true;
        p.lighting       = Lighting::Emissive;
        p.type           = Custom;
        const float hue  = za::clamp(vr_amb_ember_hue.value + vrand::range(rng, -0.25f, 0.25f), 0.f, 1.f);
        const float b    = za::clamp(vr_amb_ember_bright.value, 0.f, 1.f) * bright * vrand::range(rng, 0.55f, 1.f);
        p.color          = glm::vec4{glm::mix(glm::vec3{0.85f, 0.18f, 0.03f}, glm::vec3{1.f, 0.72f, 0.3f}, hue), b};
        const float life = za::max(0.2f, vr_amb_ember_life.value) * vrand::range(rng, 0.5f, 1.3f);
        p.die            = cl.time + life;
        p.fade           = -b / life;
        p.scale          = za::clamp(vr_amb_ember_size.value, 0.05f, 8.f) * vrand::range(rng, 0.6f, 1.25f);
        p.grow           = -0.5f * p.scale / life; // (cooling: shrinking as it dims)
        p.drag           = 1.1f;
        p.spin           = vrand::range(rng, -7.f, 7.f);
        p.turb           = 40; // (wandering on the swirling flow)
        // Flickering and twinkling as it rises (in the particles' shader: vr_amb_ember_flicker, _rate, _depth), some
        // more than others (by its death time: the random stream as it was, the same embers made with it off).
        const double deep = p.die * 977.0;
        p.flicker         = static_cast<za::U8>(150.0 + 105.0 * (deep - za::floor(deep)));
        const float rise  = za::max(0.f, vr_amb_ember_rise.value);
        // Buoyant: its speed settles at rise + the wind (acc / drag), from a quicker start.
        p.acc = glm::vec3{0.f, 0.f, rise * 1.1f} + wind * 1.1f;
        p.vel = glm::vec3{vrand::range(rng, -8.f, 8.f), vrand::range(rng, -8.f, 8.f), rise * vrand::range(rng, 0.8f, 1.8f)};
        p.org = at + glm::vec3{vrand::range(rng, -spread, spread),
                               vrand::range(rng, -spread, spread),
                               vrand::range(rng, 0.5f, 3.f)};
    },
         false);
}

void steamPuff(const glm::vec3& at, float spread, float alphaMul, const glm::vec3& tint, const glm::vec3& wind)
{
    make(1.f,
         [&](Particle& p, int)
    {
        p.cell           = CellSmoke;
        p.lighting       = Lighting::Lit;
        p.type           = Custom;
        const float a    = za::clamp(vr_amb_steam_alpha.value, 0.f, 1.f) * alphaMul * vrand::range(rng, 0.7f, 1.2f);
        const float g    = vrand::range(rng, 0.92f, 1.05f);
        p.color          = glm::vec4{tint * g, a};
        const float life = za::max(0.3f, vr_amb_steam_life.value) * vrand::range(rng, 0.75f, 1.25f);
        p.die            = cl.time + life;
        // Fading in (soft as it leaves the slots), then out to nothing (Custom's ramp: gunParticle's fadeIn).
        const float in   = za::min(0.5f, 0.3f * life);
        p.ramp           = in;
        p.color.a        = 1e-3f;
        p.fade           = a / in;
        p.scale          = za::clamp(vr_amb_steam_size.value, 0.1f, 20.f) * vrand::range(rng, 0.7f, 1.2f);
        p.grow           = za::clamp(vr_amb_steam_grow.value, 0.f, 20.f) * vrand::range(rng, 0.8f, 1.2f);
        p.drag           = 1.f;
        p.spin           = vrand::range(rng, -0.6f, 0.6f);
        p.turb           = 30;
        const float rise = za::max(0.f, vr_amb_steam_rise.value);
        p.acc            = glm::vec3{0.f, 0.f, rise * 0.6f} + wind;
        p.vel = glm::vec3{vrand::range(rng, -4.f, 4.f), vrand::range(rng, -4.f, 4.f), rise * vrand::range(rng, 0.7f, 1.3f)};
        p.org = at + glm::vec3{vrand::range(rng, -spread, spread),
                               vrand::range(rng, -spread, spread),
                               vrand::range(rng, 1.f, 4.f)};
    },
         false);
}

[[nodiscard]] glm::vec3 waterColor()
{
    return glm::vec3{0.52f, 0.58f, 0.62f};
}

void dropFall(const Source& s)
{
    const float h    = s.pos.z - 1.5f - s.landZ;
    const float g    = za::max(1.f, sv_gravity.value);
    const float fall = za::sqrt(2.f * h / g);
    const float size = za::clamp(vr_amb_drip_size.value, 0.05f, 3.f);
    // The drop gathering under the ceiling a moment, then falling (streaked: Quake VR's drop cell).
    const glm::vec3 at = s.pos - glm::vec3{0.f, 0.f, 1.5f};
    make(1.f,
         [&](Particle& p, int)
    {
        p.cell     = CellDrop;
        p.lighting = Lighting::Lit;
        p.type     = Static;
        p.color    = glm::vec4{waterColor(), 0.85f};
        p.scale    = size * vrand::range(rng, 0.85f, 1.15f);
        p.streak   = 0.025f;
        p.acc      = gravity(1.f);
        p.org      = at;
        p.die      = cl.time + fall + 0.05;
        p.floor    = s.landZ + 0.3f;
    },
         false);
    if (st.numLandings < MAX_LANDINGS)
    {
        st.landings[st.numLandings++] = Landing{cl.time + fall, glm::vec3{at.x, at.y, s.landZ}, s.liquid};
    }
}

void specks(const glm::vec3& at, int n, float up)
{
    make(static_cast<float>(n),
         [&](Particle& p, int)
    {
        p.cell        = CellDrop;
        p.lighting    = Lighting::Lit;
        p.type        = Static;
        p.color       = glm::vec4{waterColor(), 0.75f};
        p.scale       = za::clamp(vr_amb_drip_size.value, 0.05f, 3.f) * vrand::range(rng, 0.3f, 0.55f);
        p.streak      = 0.015f;
        p.acc         = gravity(1.f);
        p.org         = at + glm::vec3{0.f, 0.f, 0.3f};
        const float a = rndAngle();
        p.vel         = glm::vec3{za::cos(a), za::sin(a), 0.f} * vrand::range(rng, 12.f, 30.f) +
                        glm::vec3{0.f, 0.f, vrand::range(rng, 0.6f, 1.f) * up};
        p.die         = cl.time + vrand::range(rng, 0.15f, 0.3f);
        p.floor       = at.z - 0.5f;
    },
         false);
}

// The local players' eyes this frame, the pass's own seat first.
struct Eyes
{
    glm::vec3 at[seat::maxSeats];
    int       seat[seat::maxSeats];
    int       count{0};

    explicit Eyes(const SeatCtx& first)
    {
        add(first);
        seat::forEachLocalSeat([&](const SeatCtx& other)
        {
            if (other.index() != first.index() && other.hasWorld())
            {
                add(other);
            }
        });
    }
    void add(const SeatCtx& ctx)
    {
        at[count]     = ctx.eye();
        seat[count++] = ctx.index();
    }
    // `p` is within the square root of `dist2` of one of the first `n`.
    [[nodiscard]] bool near(const glm::vec3& p, const float dist2, const int n) const
    {
        for (int i = 0; i < n; ++i)
        {
            const glm::vec3 d = p - at[i];
            if (glm::dot(d, d) <= dist2)
            {
                return true;
            }
        }
        return false;
    }
};

void land(const Landing& l, const Eyes& eyes)
{
    st.landed++;
    if (l.liquid != 0)
    {
        st.landedLiquid++;
        const float r = za::clamp(vr_amb_drip_ripple.value, 0.f, 4.f);
        if (r > 0.f)
        {
            water::addRipple(l.where, r);
            st.ripples++;
        }
        specks(l.where, 1 + static_cast<int>(vrand::range(rng, 0.f, 1.99f)), 45.f); // (the jet a drop throws up)
    }
    else
    {
        specks(l.where, 2 + static_cast<int>(vrand::range(rng, 0.f, 1.99f)), 30.f);
    }
    // A quiet drip heard: the nearer ones, not too many.
    const float vol   = za::clamp(vr_amb_drip_volume.value, 0.f, 1.f);
    const float heard = za::clamp(vr_amb_drip_sound_distance.value, 0.f, 2000.f);
    if (vol <= 0.f || !eyes.near(l.where, heard * heard, eyes.count) ||
        (realtime - st.lastSound < za::clamp(vr_amb_drip_sound_gap.value, 0.f, 5.f) && realtime >= st.lastSound))
    {
        return;
    }
    // (counted as heard when chosen: a run without sound (-nosound, the mock) has no sfx loaded to play)
    st.lastSound = realtime;
    st.sounds++;
    sfx_t* sfx = l.liquid != 0 ? st.plink[rng.getI(0, 3)] : st.tap[rng.getI(0, 2)];
    if (!sfx)
    {
        return;
    }
    st.soundsPlayed++;
    vec3_t org{l.where.x, l.where.y, l.where.z};
    S_StartSoundPitch(0, 0, sfx, org, vol * vrand::range(rng, 0.6f, 1.f), 2.5f, vrand::range(rng, 0.88f, 1.12f));
}

// How many of something due `rate` a second over `dt` (the fraction by chance: no state kept per source).
[[nodiscard]] int due(float rate, float dt)
{
    const float x = rate * dt;
    const int   n = static_cast<int>(x);
    return n + (vrand::range(rng, 0.f, 1.f) < x - static_cast<float>(n) ? 1 : 0);
}

// A grate's rhythm: venting for a while, then quiet (its own period and phase, from its seed).
[[nodiscard]] float grateVenting(const Source& s)
{
    const float on  = za::max(0.1f, vr_amb_steam_on.value);
    const float off = za::max(0.f, vr_amb_steam_off.value);
    const float per = (on + off) * (0.7f + 0.6f * rank01(hashU32(s.seed ^ 0x1234u)));
    float       ph  = static_cast<float>(cl.time) / per + rank01(hashU32(s.seed ^ 0xBEEFu));
    ph -= za::floor(ph);
    const float onShare = on / (on + off);
    if (ph >= onShare)
    {
        return 0.f;
    }
    // Swelling and dying inside its burst.
    const float u = ph / onShare;
    return za::sin(u * 3.14159265f);
}

// The flames and burning bodies player `k` of `eyes` (`seat`) sees near, but those an earlier one had.
void flamesAndBodies(const SeatCtx& seat, const Eyes& eyes, int k, float dt, float dist, float rateMul, const glm::vec3& wind, int& budget)
{
    const client_state_t& c     = seat.client();
    const float           r2    = dist * dist;
    const auto            isHis = [&](const glm::vec3& o)
    {
        const glm::vec3 d = o - eyes.at[k];
        return glm::dot(d, d) <= r2 && !eyes.near(o, r2, k);
    };
    if (vr_amb_ember_flames.value != 0.f)
    {
        const float rate = za::max(0.f, vr_amb_ember_flame_rate.value) * rateMul;
        const auto  one  = [&](const entity_t& e)
        {
            if (!e.model || e.model->type != mod_alias || e.alpha == ENTALPHA_ZERO)
            {
                return;
            }
            const auto& info = modelmeta::get(e.model);
            const bool  big  = info.is(modelmeta::Id::Flame2);
            if (!info.is(modelmeta::Id::Flame) && !big)
            {
                return;
            }
            const glm::vec3 o{e.origin[0], e.origin[1], e.origin[2]};
            if (!isHis(o))
            {
                return;
            }
            st.flames++;
            const float     scale = ENTSCALE_DECODE(e.scale);
            const glm::vec3 top   = o + glm::vec3{0.f, 0.f, (big ? 14.f : 22.f) * scale};
            for (int n = due(rate * (big ? 1.6f : 1.f), dt); n > 0 && budget > 0; --n, --budget)
            {
                ember(top, (big ? 6.f : 3.f) * scale, 1.f, wind);
                st.made[Embers]++;
                st.flameEmbers++;
            }
        };
        for (int i = 0; i < c.num_statics; ++i)
        {
            one(seat.statics()[i]);
        }
        for (const int i : entlists::of(seat.entityLists(), ENTLIST_FIRE))
        {
            if (seat.entities()[i].msgtime == c.mtime[0])
            {
                one(seat.entities()[i]);
            }
        }
    }
    if (vr_amb_ember_bodies.value != 0.f)
    {
        int         nums[32];
        const int   nb   = smoulder::burningNow(nums, 32);
        const float rate = za::max(0.f, vr_amb_ember_body_rate.value) * rateMul;
        for (int b = 0; b < nb; ++b)
        {
            if (nums[b] <= 0 || nums[b] >= c.num_entities)
            {
                continue;
            }
            const entity_t& e = seat.entities()[nums[b]];
            if (!e.model)
            {
                continue;
            }
            const glm::vec3 o{e.origin[0], e.origin[1], e.origin[2]};
            if (!isHis(o))
            {
                continue;
            }
            st.bodies++;
            const glm::vec3 lo{e.model->mins[0], e.model->mins[1], e.model->mins[2]};
            const glm::vec3 hi{e.model->maxs[0], e.model->maxs[1], e.model->maxs[2]};
            for (int n = due(rate, dt); n > 0 && budget > 0; --n, --budget)
            {
                const glm::vec3 at = o + glm::vec3{vrand::range(rng, lo.x, hi.x) * 0.6f,
                                                   vrand::range(rng, lo.y, hi.y) * 0.6f,
                                                   vrand::range(rng, glm::mix(lo.z, hi.z, 0.3f), hi.z)};
                ember(at, 2.f, 1.f, wind);
                st.made[Embers]++;
            }
        }
    }
}

[[nodiscard]] bool anyOn()
{
    return levelOf(Embers) > 0 || levelOf(Steam) > 0 || levelOf(Drips) > 0;
}

// ---------------------------------------------------------------------------------------------------------------
// Commands and the test

[[nodiscard]] const char* kindName(Kind k)
{
    return k == KindLava ? "lava embers" : k == KindGrate ? "grate steam" : k == KindSlime ? "slime steam" : "drips";
}

void info_f()
{
    {
        // The particles alive round you (all of Quake VR's: the pool), and the ambient kinds' cells among them (an
        // ember is a glow cell, not a spark).
        const glm::vec3 me{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
        int             near = 0, glows = 0, smoke = 0, drops = 0;
        for (const Particle& p : pool)
        {
            if (glm::length(p.org - me) < 400.f)
            {
                near++;
                glows += p.cell == CellGlow ? 1 : 0;
                smoke += p.cell == CellSmoke ? 1 : 0;
                drops += p.cell == CellDrop ? 1 : 0;
            }
        }
        Con_Printf("ambfx: view %.0f %.0f %.0f; particles %d alive, %d within 400 (glows/embers %d, smoke %d, drops %d)\n",
                   me.x,
                   me.y,
                   me.z,
                   static_cast<int>(pool.size()),
                   near,
                   glows,
                   smoke,
                   drops);
    }
    Con_Printf("ambfx: %s, scan %.2f ms, hash %016llx; %d buckets (%dx%d), %.1f KB\n",
               st.built ? st.mapName : "(no map)",
               st.buildMs,
               static_cast<unsigned long long>(st.hash),
               st.cellsX * st.cellsY,
               st.cellsX,
               st.cellsY,
               static_cast<double>(st.sources.size() * sizeof(Source) + st.cellStart.size() * sizeof(za::U32)) / 1024.0);
    for (int k = 0; k < KindCount; ++k)
    {
        Con_Printf("  %-12s %5d sources\n", kindName(static_cast<Kind>(k)), st.count[k]);
    }
    Con_Printf(
        "  levels: embers %d, steam %d, drips %d; last frame: visited %d/%d/%d, made %d/%d/%d, flames %d, "
        "burning bodies %d, %.3f ms (most %.3f)\n",
        levelOf(Embers),
        levelOf(Steam),
        levelOf(Drips),
        st.visited[0],
        st.visited[1],
        st.visited[2],
        st.made[0],
        st.made[1],
        st.made[2],
        st.flames,
        st.bodies,
        st.frameMs,
        st.mostMs);
    Con_Printf("  since: embers %d (flames %d), steam %d, drops %d; landed %d (in a liquid %d, ripples %d), sounds %d\n",
               st.total[0],
               st.flameEmbers,
               st.total[1],
               st.total[2],
               st.landed,
               st.landedLiquid,
               st.ripples,
               st.sounds);
}

// Where to look at a point from: a spot `back` units away round it, in the open (no wall between), `up` over it.
[[nodiscard]] glm::vec3 viewpointFor(const glm::vec3& target, float back, float up)
{
    glm::vec3 best  = target + glm::vec3{0.f, 0.f, up};
    float     bestF = -1.f;
    for (int i = 0; i < 8; ++i)
    {
        const float     a    = static_cast<float>(i) * 0.785398f;
        const glm::vec3 from = target + glm::vec3{0.f, 0.f, up * 0.5f};
        const glm::vec3 to   = from + glm::vec3{za::cos(a) * back, za::sin(a) * back, up * 0.5f};
        glm::vec3       where, normal;
        float           f = 1.f;
        if (!decals::trace(from, to, where, normal, f))
        {
            f = 1.f;
        }
        if (f > bestF + 0.05f)
        {
            bestF = f;
            best  = from + (to - from) * za::max(0.f, f - 16.f / back);
        }
    }
    return best;
}

[[nodiscard]] int findSource(Kind k, int nth, const glm::vec3& near, bool nearest)
{
    int   found = -1, seen = 0;
    float bestD = 1e30f;
    for (za::SizeT i = 0; i < st.sources.size(); ++i)
    {
        if (st.sources[i].kind != k)
        {
            continue;
        }
        if (nearest)
        {
            const float d = glm::length(st.sources[i].pos - near);
            if (d < bestD)
            {
                bestD = d;
                found = static_cast<int>(i);
            }
        }
        else if (seen++ == nth)
        {
            return static_cast<int>(i);
        }
    }
    return found;
}

[[nodiscard]] bool flameAt(int nth, glm::vec3& out)
{
    int seen = 0;
    for (int i = 0; i < cl.num_statics; ++i)
    {
        const entity_t& e = cl_static_entities[i];
        if (e.model && e.model->type == mod_alias &&
            (modelmeta::get(e.model).is(modelmeta::Id::Flame) || modelmeta::get(e.model).is(modelmeta::Id::Flame2)) &&
            seen++ == nth)
        {
            out = glm::vec3{e.origin[0], e.origin[1], e.origin[2]} + glm::vec3{0.f, 0.f, 20.f};
            return true;
        }
    }
    return false;
}

void lookAt(const glm::vec3& eye, const glm::vec3& target)
{
    const glm::vec3 d     = target - eye;
    const float     yaw   = za::atan2(d.y, d.x) * 57.29578f;
    const float     pitch = -za::atan2(d.z, za::sqrt(d.x * d.x + d.y * d.y)) * 57.29578f;
    // (the eyes over the origin as last drawn: the headset's height in VR, 22 flat)
    const float eyeUp = za::clamp(r_refdef.vieworg[2] - cl_entities[cl.viewentity].origin[2], 0.f, 96.f);
    Cbuf_InsertText(va("setpos %.1f %.1f %.1f %.1f %.1f 0\n", eye.x, eye.y, eye.z - eyeUp, pitch, yaw));
    Cbuf_InsertText("noclip 1\n");
}

// vr_amb_goto <embers|steam|slime|drips|flame> [n]: you float looking at the effect's n-th source (from a spot in the
// open beside it); without n, the nearest to you.
[[nodiscard]] bool gotoWhat(const char* what, int nth)
{
    const entity_t& pe = cl_entities[cl.viewentity];
    const glm::vec3 me{pe.origin[0], pe.origin[1], pe.origin[2]};
    glm::vec3       target;
    if (!q_strcasecmp(what, "flame"))
    {
        if (!flameAt(za::max(0, nth), target))
        {
            return false;
        }
        lookAt(viewpointFor(target, 72.f, 8.f), target);
        return true;
    }
    const Kind k = !q_strcasecmp(what, "embers") || !q_strcasecmp(what, "lava") ? KindLava
                   : !q_strcasecmp(what, "steam")                               ? KindGrate
                   : !q_strcasecmp(what, "slime")                               ? KindSlime
                                                                                : KindDrip;
    int        i = nth >= 0 ? findSource(k, nth, me, false) : -1;
    if (nth < 0)
    {
        // The best lit source of the kind that Medium keeps (dark corners hide steam and drops); ties to the nearest.
        float best = -1e30f;
        for (za::SizeT j = 0; j < st.sources.size(); ++j)
        {
            const Source& c = st.sources[j];
            if (c.kind != k || rank01(c.seed) >= LEVEL_KEEP[2])
            {
                continue;
            }
            const glm::vec3 at = k == KindDrip ? glm::vec3{c.pos.x, c.pos.y, 0.5f * (c.pos.z + c.landZ)}
                                               : c.pos + glm::vec3{0.f, 0.f, 24.f};
            lightcache_t    cache{};
            const float     light = static_cast<float>(ambient::lightPoint(at, cache));
            const float     score = light - 0.02f * glm::length(c.pos - me) + (k == KindDrip && c.liquid ? 40.f : 0.f);
            if (score > best)
            {
                best = score;
                i    = static_cast<int>(j);
            }
        }
    }
    if (i < 0)
    {
        return false;
    }
    const Source& s = st.sources[static_cast<za::SizeT>(i)];
    if (k == KindDrip)
    {
        target = glm::vec3{s.pos.x, s.pos.y, s.landZ + 0.45f * (s.pos.z - s.landZ)};
        lookAt(viewpointFor(glm::vec3{s.pos.x, s.pos.y, s.landZ + 8.f}, 88.f, 40.f), target);
    }
    else
    {
        target = s.pos + glm::vec3{0.f, 0.f, k == KindLava ? 24.f : 32.f};
        lookAt(viewpointFor(s.pos, 110.f, 56.f), target);
    }
    return true;
}

void goto_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf(
            "vr_amb_goto <embers|steam|slime|drips|flame> [n]: look at that effect's n-th source (nearest without n)\n");
        return;
    }
    const int nth = Cmd_Argc() >= 3 ? Q_atoi(Cmd_Argv(2)) : -1;
    if (!gotoWhat(Cmd_Argv(1), nth))
    {
        Con_Printf("vr_amb_goto: no %s on this map\n", Cmd_Argv(1));
    }
}

void resetCounts()
{
    for (int e = 0; e < EffectCount; ++e)
    {
        st.total[e] = 0;
    }
    st.flameEmbers = st.landed = st.landedLiquid = st.sounds = st.soundsPlayed = st.ripples = 0;
    st.mostMs                                                                               = 0.0;
}

// vr_amb_fx_test: three scenes (embers e1m7, steam e1m1, drips e1m4): each map's sources found and their hash the same
// on a second scan; standing at one, that effect's particles made at Medium, none Off (and nothing visited); drops land
// (into water: ripples) and are heard. One verdict line.
struct TestState
{
    int            phase{0}; // 0 idle
    int            scene{0};
    int            wait{0};
    testkit::Tally tally;
    float          saved[3]{};
};
TestState test; // seat-shared: vr_amb_fx_test's steps

struct Scene
{
    const char* map;
    Kind        kind;
    const char* gotoName;
    Effect      effect;
    bool        none{false}; // (ambfix3: the map must have none of these: e1m1's closed slotted steps vent no steam)
};
constexpr Scene SCENES[] = {
    {"e1m7", KindLava, "embers", Embers},
    {"e1m1", KindGrate, "steam", Steam, true},
    {"e1m1", KindSlime, "slime", Steam},
    {"e1m4", KindDrip, "drips", Drips},
};
constexpr int NUM_SCENES = static_cast<int>(sizeof(SCENES) / sizeof(SCENES[0]));

void setLevels(float e, float s, float d)
{
    Cvar_SetValueQuick(&vr_amb_embers, e);
    Cvar_SetValueQuick(&vr_amb_steam, s);
    Cvar_SetValueQuick(&vr_amb_drips, d);
}

void test_f()
{
    test          = TestState{};
    test.saved[0] = vr_amb_embers.value;
    test.saved[1] = vr_amb_steam.value;
    test.saved[2] = vr_amb_drips.value;
    test.phase    = 1;
    Con_Printf("vr_amb_fx_test: started\n");
}

void testCheck(bool ok, const char* what)
{
    (void)test.tally.check(ok, "vr_amb_fx_test", what);
    if (ok)
    {
        Con_Printf("vr_amb_fx_test: ok %s\n", what);
    }
}

// The flicker (emberflick): only the embers flicker (a glow, added), every other particle stays steady (pad 0 for the
// shader: its look unchanged); the shader's depth follows vr_amb_ember_flicker.
void flickerCheck(bool embersScene)
{
    int flickering = 0, notEmber = 0, steadyOthers = 0;
    for (const Particle& p : pool)
    {
        if (p.flicker == 0)
        {
            steadyOthers += p.cell != CellGlow || !p.additive;
            continue;
        }
        flickering++;
        notEmber += p.cell != CellGlow || !p.additive || p.flicker < 150;
    }
    Con_Printf("vr_amb_fx_test: flicker: %d flickering, %d of them not embers, %d steady others; depth %.2f\n",
               flickering,
               notEmber,
               steadyOthers,
               particles::flicker().depth);
    testCheck(notEmber == 0, "only embers flicker");
    if (!embersScene)
    {
        testCheck(steadyOthers > 0, "the scene's other particles (steam, drops) steady");
        return;
    }
    testCheck(flickering > 0, "embers flicker");
    const int   id  = tunableIndex("vr_amb_ember_flicker");
    const float was = vr_amb_ember_flicker.value;
    tunableSet(id, "1");
    const bool on = particles::flicker().depth > 0.f;
    tunableSet(id, "0");
    const bool off = particles::flicker().depth == 0.f;
    tunableSet(id, va("%g", static_cast<double>(was)));
    testCheck(on && off, "the flicker's depth follows vr_amb_ember_flicker");
}

void testEnd()
{
    setLevels(test.saved[0], test.saved[1], test.saved[2]);
    test.phase = 0;
    test.tally.verdict("vr_amb_fx_test");
}

[[nodiscard]] bool mapIs(const char* map)
{
    return cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel && st.built &&
           !q_strcasecmp(st.mapName, va("maps/%s.bsp", map));
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_amb_info", info_f);
    Cmd_AddCommand("vr_amb_goto", goto_f);
    Cmd_AddCommand("vr_amb_fx_test", test_f);
}

void prepare()
{
    scan();
    for (int i = 0; i < 4; ++i)
    {
        st.plink[i] = S_PrecacheSound(va("vr/ambient/plink%d.wav", i + 1));
    }
    for (int i = 0; i < 3; ++i)
    {
        st.tap[i] = S_PrecacheSound(va("vr/ambient/tap%d.wav", i + 1));
    }
    if (developer.value)
    {
        Con_Printf("ambfx: %s: %d lava, %d grate, %d slime, %d drip sources in %.2f ms (hash %016llx)\n",
                   st.mapName,
                   st.count[KindLava],
                   st.count[KindGrate],
                   st.count[KindSlime],
                   st.count[KindDrip],
                   st.buildMs,
                   static_cast<unsigned long long>(st.hash));
    }
}

void frame(const WorldStep& step, const SeatCtx& ctx)
{
    const Eyes eyes(ctx);
    for (int e = 0; e < EffectCount; ++e)
    {
        st.visited[e] = st.made[e] = 0;
    }
    st.flames = st.bodies = 0;
    st.frameMs            = 0.0;
    const double now      = step.now();
    const float  dt       = step.seconds(0.1);
    // Drops already falling land, whatever the setting now.
    for (int i = 0; i < st.numLandings;)
    {
        const bool stale = now < st.landings[i].at - 10.0; // (cl.time gone back: a load; that drop is another time's)
        if (now >= st.landings[i].at || stale)
        {
            if (!stale)
            {
                land(st.landings[i], eyes); // (gemrev low: a stale one landed too, a splash and a sound from nowhere)
            }
            st.landings[i] = st.landings[--st.numLandings];
        }
        else
        {
            ++i;
        }
    }
    if (!anyOn() || !st.built || !cl.worldmodel || cls.state != ca_connected || !particles::enabled() || dt <= 0.f ||
        cl.paused)
    {
        return;
    }
    QVR_PROFILE("ambient fx");
    const double t0 = Sys_DoubleTime();

    float dist[EffectCount], keep[EffectCount], rateMul[EffectCount];
    const float baseDist[EffectCount] = {vr_amb_ember_distance.value, vr_amb_steam_distance.value, vr_amb_drip_distance.value};
    float reach = 0.f;
    for (int e = 0; e < EffectCount; ++e)
    {
        const int l = levelOf(static_cast<Effect>(e));
        dist[e]     = za::clamp(baseDist[e], 0.f, 8192.f) * LEVEL_DIST[l];
        keep[e]     = LEVEL_KEEP[l];
        rateMul[e]  = LEVEL_RATE[l];
        reach       = za::max(reach, dist[e]);
    }
    const bool      lavaOn    = vr_amb_ember_lava.value != 0.f;
    const bool      grateOn   = vr_amb_steam_grates.value != 0.f;
    const bool      slimeOn   = vr_amb_steam_slime.value != 0.f;
    const float     lavaRate  = za::max(0.f, vr_amb_ember_rate.value) * rateMul[Embers];
    const float     grateRate = za::max(0.f, vr_amb_steam_rate.value) * rateMul[Steam];
    const float     slimeRate = za::max(0.f, vr_amb_steam_slime_rate.value) * rateMul[Steam];
    const float     dripRate  = rateMul[Drips] / za::max(0.2f, vr_amb_drip_interval.value);
    const glm::vec3 steamTint{0.74f, 0.76f, 0.78f}, slimeTint{0.6f, 0.68f, 0.56f};

    // Round player `k` of `eyes`, but what an earlier one is near to (made once, however many are there); each has the
    // whole budget, so nobody's room goes without for another's.
    const auto round = [&](const SeatCtx& seat, const int k)
    {
        const glm::vec3 head = eyes.at[k];
        const glm::vec3 wind = windNow(head);
        int             budget[EffectCount];
        for (int e = 0; e < EffectCount; ++e)
        {
            budget[e] = levelOf(static_cast<Effect>(e)) > 0 ? za::clamp(static_cast<int>(vr_amb_budget.value), 0, 1024) : 0;
        }
        const int cx0 = za::clamp(static_cast<int>((head.x - reach - st.origin.x) / CELL), 0, st.cellsX - 1);
        const int cx1 = za::clamp(static_cast<int>((head.x + reach - st.origin.x) / CELL), 0, st.cellsX - 1);
        const int cy0 = za::clamp(static_cast<int>((head.y - reach - st.origin.y) / CELL), 0, st.cellsY - 1);
        const int cy1 = za::clamp(static_cast<int>((head.y + reach - st.origin.y) / CELL), 0, st.cellsY - 1);
        for (int cy = cy0; cy <= cy1; ++cy)
        {
            for (int cx = cx0; cx <= cx1; ++cx)
            {
                const za::U32 c = static_cast<za::U32>(cy * st.cellsX + cx);
                for (za::U32 i = st.cellStart[c]; i < st.cellStart[c + 1]; ++i)
                {
                    const Source& s = st.sources[i];
                    const Effect  e = effectOf(s.kind);
                    if (budget[e] <= 0 || rank01(s.seed) >= keep[e])
                    {
                        continue;
                    }
                    const glm::vec3 d = s.pos - head;
                    if (glm::dot(d, d) > dist[e] * dist[e] || eyes.near(s.pos, dist[e] * dist[e], k))
                    {
                        continue;
                    }
                    st.visited[e]++;
                    int n = 0;
                    switch (s.kind)
                    {
                        case KindLava:
                            if (lavaOn)
                            {
                                for (n = due(lavaRate, dt); n > 0 && budget[e] > 0; --n, --budget[e], st.made[e]++)
                                {
                                    ember(s.pos, 0.3f * vr_amb_ember_spacing.value, 1.f, wind);
                                }
                            }
                            break;
                        case KindGrate:
                            if (grateOn)
                            {
                                const float v = grateVenting(s);
                                for (n = v > 0.f ? due(grateRate * v, dt) : 0; n > 0 && budget[e] > 0;
                                     --n, --budget[e], st.made[e]++)
                                {
                                    steamPuff(s.pos, 10.f, 0.6f + 0.4f * v, steamTint, wind);
                                }
                            }
                            break;
                        case KindSlime:
                            if (slimeOn)
                            {
                                for (n = due(slimeRate, dt); n > 0 && budget[e] > 0; --n, --budget[e], st.made[e]++)
                                {
                                    steamPuff(s.pos, 0.3f * vr_amb_steam_slime_spacing.value, 0.5f, slimeTint, wind);
                                }
                            }
                            break;
                        default:
                            if ((s.damp ? vr_amb_drip_damp.value : vr_amb_drip_water.value) != 0.f)
                            {
                                for (n = due(dripRate, dt); n > 0 && budget[e] > 0; --n, --budget[e], st.made[e]++)
                                {
                                    dropFall(s);
                                }
                            }
                            break;
                    }
                }
            }
        }
        if (levelOf(Embers) > 0)
        {
            flamesAndBodies(seat, eyes, k, dt, dist[Embers], rateMul[Embers], wind, budget[Embers]);
        }
    };
    round(ctx, 0);
    for (int k = 1; k < eyes.count; ++k)
    {
        seat::withLocalSeat(eyes.seat[k], [&](const SeatCtx& other) { round(other, k); });
    }
    for (int e = 0; e < EffectCount; ++e)
    {
        st.total[e] += st.made[e];
    }
    st.frameMs = (Sys_DoubleTime() - t0) * 1000.0;
    st.mostMs  = za::max(st.mostMs, st.frameMs);
}

void testFrame()
{
    if (test.phase == 0)
    {
        return;
    }
    if (++test.wait > 72 * 60)
    {
        testCheck(false, "timed out");
        testEnd();
        return;
    }
    const Scene& sc = SCENES[test.scene];
    switch (test.phase)
    {
        case 1: // load the scene's map (unless it is the one loaded), once any load under way is done
            if (cls.state == ca_connected && cls.signon != SIGNONS)
            {
                break;
            }
            setLevels(2.f, 2.f, 2.f);
            if (!mapIs(sc.map))
            {
                Cbuf_AddText(va("map %s\n", Cmd_Quote(sc.map)));
            }
            test.phase = 2;
            test.wait  = 0;
            break;
        case 2: // loaded: sources there, the scan's hash the same again
            if (mapIs(sc.map) && test.wait > 10)
            {
                const za::U64 h = st.hash;
                const int     n = st.count[sc.kind];
                Con_Printf("vr_amb_fx_test: %s %s: %d sources, hash %016llx\n",
                           sc.map,
                           kindName(sc.kind),
                           n,
                           static_cast<unsigned long long>(h));
                if (sc.none)
                {
                    // ambfix3: his e1m1 steps (sfloor4_5) and id1's comp1_4 grille are closed metal: no steam; a
                    // mod's texture named as a vent still vents.
                    testCheck(n == 0, va("%s has no %s sources (closed metal)", sc.map, kindName(sc.kind)));
                    testCheck(!grateTexture("sfloor4_5") && !grateTexture("SFLOOR4_7") && !grateTexture("comp1_4") &&
                                  grateTexture("metal_grate1") && grateTexture("vent_floor"),
                              "vents by name only (id1's slotted floors and grille are not)");
                    test.scene++;
                    test.phase = test.scene < NUM_SCENES ? 1 : 0;
                    test.wait  = 0;
                    if (test.phase == 0)
                    {
                        testEnd();
                    }
                    break;
                }
                testCheck(n > 0, va("%s has %s sources", sc.map, kindName(sc.kind)));
                scan();
                testCheck(st.hash == h, va("%s: a second scan gives the same hash", sc.map));
                testCheck(gotoWhat(sc.gotoName, -1) || gotoWhat(sc.gotoName, n / 2), va("goto %s", sc.gotoName));
                test.phase = 3;
                test.wait  = 0;
            }
            break;
        case 3: // standing there (a few frames to settle), counted from now
            if (test.wait == 8)
            {
                resetCounts();
            }
            // (drips: until a few have landed and one was heard; the others: two seconds of game time)
            if (test.wait > 8 && ((sc.effect != Drips && test.wait >= 8 + 144) ||
                                  (sc.effect == Drips && st.landed >= 3 && st.sounds >= 1) || test.wait >= 8 + 72 * 20))
            {
                Con_Printf("vr_amb_fx_test: %s Medium: %d made in %d frames (visited %d, most %.3f ms)\n",
                           kindName(sc.kind),
                           st.total[sc.effect],
                           test.wait - 8,
                           st.visited[sc.effect],
                           st.mostMs);
                testCheck(st.total[sc.effect] > 0, va("%s made at Medium", kindName(sc.kind)));
                flickerCheck(sc.effect == Embers);
                if (sc.effect == Drips)
                {
                    Con_Printf("vr_amb_fx_test: drips landed %d (in a liquid %d, ripples %d), heard %d\n",
                               st.landed,
                               st.landedLiquid,
                               st.ripples,
                               st.sounds);
                    testCheck(st.landed >= 3, "drops land");
                    testCheck(st.sounds >= 1, "a drip heard");
                }
                if (sc.effect == Embers)
                {
                    glm::vec3 f;
                    if (flameAt(0, f))
                    {
                        test.phase = 5; // the flames too
                        test.wait  = 0;
                        break;
                    }
                }
                setLevels(0.f, 0.f, 0.f);
                test.phase = 4;
                test.wait  = 0;
            }
            break;
        case 4: // Off: nothing made, nothing visited
            if (test.wait == 2)
            {
                resetCounts();
            }
            if (test.wait >= 74)
            {
                testCheck(st.total[sc.effect] == 0 && st.visited[sc.effect] == 0,
                          va("%s Off: none made, none visited", kindName(sc.kind)));
                test.scene++;
                test.phase = test.scene < NUM_SCENES ? 1 : 0;
                test.wait  = 0;
                if (test.phase == 0)
                {
                    testEnd();
                }
            }
            break;
        case 5: // the embers' scene: at a torch, its embers
            if (test.wait == 1)
            {
                (void)gotoWhat("flame", 0);
            }
            if (test.wait == 9)
            {
                resetCounts();
            }
            if (test.wait >= 9 + 144)
            {
                Con_Printf("vr_amb_fx_test: flames: %d embers off %d flames in view\n", st.flameEmbers, st.flames);
                testCheck(st.flameEmbers > 0, "embers off a torch's flame");
                setLevels(0.f, 0.f, 0.f);
                test.phase = 4;
                test.wait  = 0;
            }
            break;
        default:
            break;
    }
}

const char* embersLine()
{
    q_snprintf(lineBuf[0],
               sizeof(lineBuf[0]),
               "Embers: %d lava sources; last frame %d visited, %d made, %d flames, %d burning",
               st.count[KindLava],
               st.visited[Embers],
               st.made[Embers],
               st.flames,
               st.bodies);
    return lineBuf[0];
}

const char* steamLine()
{
    q_snprintf(lineBuf[1],
               sizeof(lineBuf[1]),
               "Steam: %d grate, %d slime sources; last frame %d visited, %d made",
               st.count[KindGrate],
               st.count[KindSlime],
               st.visited[Steam],
               st.made[Steam]);
    return lineBuf[1];
}

const char* dripsLine()
{
    q_snprintf(lineBuf[2],
               sizeof(lineBuf[2]),
               "Drips: %d sources; %d falling; landed %d, heard %d (since info)",
               st.count[KindDrip],
               st.numLandings,
               st.landed,
               st.sounds);
    return lineBuf[2];
}

const char* scanLine()
{
    q_snprintf(lineBuf[3],
               sizeof(lineBuf[3]),
               "Scan %.2f ms, %.1f KB; frame %.3f ms (most %.3f)",
               st.buildMs,
               static_cast<double>(st.sources.size() * sizeof(Source) + st.cellStart.size() * sizeof(za::U32)) / 1024.0,
               st.frameMs,
               st.mostMs);
    return lineBuf[3];
}

} // namespace qvr::ambfx
