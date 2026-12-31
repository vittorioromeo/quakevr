// vr_grassburn.cpp -- the grass's burn map (grassv2 phase C; vr_grassburn.hpp).

#include "vr_grassburn.hpp"
#include "vr_api_core.h"
#include "vr_grass.hpp"
#include "vr_seat_dispatch.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"

#include <glm/geometric.hpp>

#include "client.h"
#include "cmd.h"
#include "console.h"
#include "gl_model.h"
#include "glquake.h"
#include "render.h"
#include "sys.h"
#include "world.h"

#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_grass.hpp"
#ifndef QVR_RELEASE
    #include "vr_tunables_api.hpp"
#endif
#include "vr_api_render.h"
#include "vr_mem.hpp"
#include "vr_savefx.hpp"
#include "vr_testkit.hpp"
#include "vr_hash.hpp"
#include "vr_burnfx.hpp"
#include "vr_hotsources.hpp"

namespace qvr::grass::burnmap
{
namespace
{

constexpr int     TEX         = SLOTS * CELLS; // texels across the texture
constexpr za::U32 CHUNK_CELLS = static_cast<za::U32>(CELLS * CELLS);
constexpr float   FLAME_TICK  = 0.1f; // seconds between the flames' burns (cl.time)
constexpr float   FLAME_REACH = 16.f; // a flame's bottom at most this over the floor burns it
constexpr float   REGROW_TICK = 0.5f; // seconds between regrowth's steps (cl.time)
constexpr float   LAVA_STEP   = 8.f;  // units between the points burnt along a lava edge
constexpr float   DEG         = 3.14159265f / 180.f;
// drillburn s3 (his words 2026-12-12: "I like the burning effect applied to the moss when it burns. Could the same
// effect be applied to the grass as well?"): a cell that catches is alight for a while (vr_grass_burn_time), as a moss
// strand: the map's blue is its fire, 1 falling to 0, and the blades over it glow where the fire is, shrivelling and
// charring behind it (gl_shaders.h grass). HOT_MOST cells at once; the rest burn at once, as before. grassfire (brief
// s2: "should read as a fire passing through"): a burnt circle's cells no longer catch together. The fire's front
// leaves the circle's middle at vr_grass_burn_spread units a second, uneven (vr_burnfx.cpp frontWait: lobes some cells
// wide, and each cell a little its own), and a cell waits for it (HotCell::at is then ahead of the clock, its heat 255,
// its blades as they were). Alight for vr_grass_burn_time; within it each blade has its own moment (the shader). The
// burn itself (dyn: what is saved, counted and heard) is the whole circle's at once, as before. Nothing here is
// random: the same explosion burns the same way on every machine.
constexpr za::U32 HOT_MOST  = 8192;
constexpr float   WAIT_MOST = 30.f; // seconds a cell may wait for the front (more: the clock went back)

static_assert((SLOTS & (SLOTS - 1)) == 0, "the burn map's window must be a power of two chunks across");

// A chunk's burns: the events' (dyn, regrown) and the lava edges' (fixed); the texture's red shows the most of the two.
// grasscut: its cuts (the texture's green): 0 none, else 255 x (1 - the stub's height / cutSpan()), the lowest cut kept.
struct BurnChunk
{
    za::I32                        cx{0};
    za::I32                        cy{0};
    za::Array<za::U8, CHUNK_CELLS> dyn{};
    za::Array<za::U8, CHUNK_CELLS> fixed{};
    za::Array<za::U8, CHUNK_CELLS> cut{};
    za::Array<za::U8, CHUNK_CELLS> heat{}; // alight: 255 as it catches to 0 (rebuilt from the hot cells)
    bool                           hasFixed{false};
};

// A window tile: the chunk it shows now (and whether it holds anything but zeros on the GPU).
struct Slot
{
    za::U64 key{0};
    bool    shown{false};
    bool    nonZero{false};
};

// A cell alight: its chunk, its cell, when it caught (cl.time).
struct HotCell
{
    za::U64 key{0};
    za::U32 cell{0};
    double  at{0.0};
};

// Shared world data, independent toroidal GPU windows. A seat's shadow and eye passes read the same window.
struct BurnWindow
{
    static constexpr int seatInlineBytes = 16500; // fixed per-view array, no allocation during updates
    qvk_image            tex{};
    za::Array<Slot, static_cast<za::SizeT>(SLOTS* SLOTS)> slots{};
    glm::ivec2                                            windowMin{0};
    bool                                                  centred{false};
};

struct BurnState
{
    za::Vector<HotCell>                            hot;
    za::Vector<BurnChunk>                          chunks;
    ankerl::unordered_dense::map<za::U64, za::U32> index; // key -> chunks
    za::Vector<za::U64>                            dirty; // chunks changed since the last frame
    ChunkTest                                      chunkTest{nullptr};
    seat::PerSeat<BurnWindow, seat::Lifetime::Managed, seat::Replication::Local> windows;
    const qmodel_t*                    lavaModel{nullptr}; // the lava edges were scanned on
    float                              lavaRadius{-1.f};
    double                             nextFlame{0.0};
    double                             nextRegrow{-1.0};
    double                             nextCutRegrow{-1.0};
    float                              regrowCarry{0.f}; // (a step's fraction: regrow)
    float                              cutRegrowCarry{0.f};
    Stats                              stats;
    za::Array<za::U8, CHUNK_CELLS * 4> upload{}; // a tile being sent (RGBA: burn, cut, heat, 0)
};

// seat-shared: one burn map, the world's (splitscreen seats see the same burnt grass).
BurnState burns;

[[nodiscard]] za::U64 keyOf(const int cx, const int cy)
{
    return (static_cast<za::U64>(static_cast<za::U32>(cx)) << 32) | static_cast<za::U64>(static_cast<za::U32>(cy));
}

[[nodiscard]] BurnChunk* find(const za::U64 key)
{
    const auto it = burns.index.find(key);
    return it == burns.index.end() ? nullptr : &burns.chunks[it->second];
}

[[nodiscard]] BurnChunk& obtain(const int cx, const int cy)
{
    const za::U64 key = keyOf(cx, cy);
    if (BurnChunk* c = find(key))
    {
        return *c;
    }
    burns.index[key] = static_cast<za::U32>(burns.chunks.size());
    burns.chunks.pushBack(BurnChunk{});
    BurnChunk& c = burns.chunks.back();
    c.cx         = cx;
    c.cy         = cy;
    return c;
}

void markDirty(const za::U64 key)
{
    for (const za::U64 k : burns.dirty)
    {
        if (k == key)
        {
            return;
        }
    }
    burns.dirty.pushBack(key);
}

// The chunk at `i` dropped (its burns all grown back): the last moved into its place.
void dropChunk(const za::U32 i)
{
    const za::U64 key = keyOf(burns.chunks[i].cx, burns.chunks[i].cy);
    markDirty(key);
    burns.index.erase(key);
    const za::U32 last = static_cast<za::U32>(burns.chunks.size() - 1);
    if (i != last)
    {
        burns.chunks[i]                                            = burns.chunks[last];
        burns.index[keyOf(burns.chunks[i].cx, burns.chunks[i].cy)] = i;
    }
    burns.chunks.popBack();
}

[[nodiscard]] za::U8 cellValue(const BurnChunk& c, const za::SizeT i)
{
    return za::max(c.dyn[i], c.fixed[i]);
}

[[nodiscard]] bool hasCut(const BurnChunk& c)
{
    for (const za::U8 v : c.cut)
    {
        if (v)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool hasBurn(const BurnChunk& c)
{
    for (const za::U8 v : c.dyn)
    {
        if (v)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] float rawAt(const int gx, const int gy)
{
    const int        cx = static_cast<int>(za::floor(static_cast<float>(gx) / CELLS));
    const int        cy = static_cast<int>(za::floor(static_cast<float>(gy) / CELLS));
    const BurnChunk* c  = find(keyOf(cx, cy));
    if (!c)
    {
        return 0.f;
    }
    const za::SizeT i = static_cast<za::SizeT>((gy - cy * CELLS) * CELLS + (gx - cx * CELLS));
    return static_cast<float>(cellValue(*c, i)) * (1.f / 255.f);
}

// ---- the texture ----------------------------------------------------------------------------------------------------

void ensureTexture(BurnWindow& window)
{
    if (window.tex.id != 0)
    {
        return;
    }
    const qvk_image_desc desc{.name   = "grass burn map",
                              .format = QVK_RGBA8,
                              .width  = TEX,
                              .height = TEX,
                              .use    = QVK_IN_VERTEX | QVK_COPIED};
    window.tex = qvk_image_create(&desc);
    const float clear[4]{};
    qvk_image_clear(window.tex, clear);
    for (Slot& s : window.slots)
    {
        s = Slot{};
    }
    window.centred = false;
}

// Slot (sx, sy) sent the chunk `c` (nullptr: zeros).
void sendTile(const BurnWindow& window, const int sx, const int sy, const BurnChunk* c)
{
    for (za::SizeT i = 0; i < CHUNK_CELLS; ++i)
    {
        burns.upload[i * 4]     = c ? cellValue(*c, i) : za::U8{0};
        burns.upload[i * 4 + 1] = c ? c->cut[i] : za::U8{0};
        burns.upload[i * 4 + 2] = c ? c->heat[i] : za::U8{0};
        burns.upload[i * 4 + 3] = c && c->heat[i] ? za::U8{255} : za::U8{0}; // (alight: the fire's weight)
    }
    qvk_image_write(window.tex, 0, 0, {sx * CELLS, sy * CELLS, CELLS, CELLS}, burns.upload.data(), 0);
    ++burns.stats.uploads;
    ++burns.stats.uploadsTotal;
}

// The chunk the window shows in slot (sx, sy) now.
[[nodiscard]] glm::ivec2 slotChunk(const BurnWindow& window, const int sx, const int sy)
{
    return glm::ivec2{window.windowMin.x + ((sx - window.windowMin.x) & (SLOTS - 1)),
                      window.windowMin.y + ((sy - window.windowMin.y) & (SLOTS - 1))};
}

// Slot (sx, sy) brought up to date: its chunk's burns sent if it shows another one now (or zeros over old burns), or
// `force`d (its chunk changed).
void refreshSlot(BurnWindow& window, const int sx, const int sy, const bool force)
{
    Slot&            s   = window.slots[static_cast<za::SizeT>(sy * SLOTS + sx)];
    const glm::ivec2 ch  = slotChunk(window, sx, sy);
    const za::U64    key = keyOf(ch.x, ch.y);
    if (s.shown && s.key == key && !force)
    {
        return;
    }
    const BurnChunk* c = find(key);
    if (c || s.nonZero)
    {
        sendTile(window, sx, sy, c);
    }
    s.key     = key;
    s.shown   = true;
    s.nonZero = c != nullptr;
}

// ---- the sources ----------------------------------------------------------------------------------------------------

[[nodiscard]] bool underLiquid(const glm::vec3& p)
{
    qmodel_t* const world = cl.worldmodel;
    vec3_t          v{p.x, p.y, p.z};
    const mleaf_t*  leaf = Mod_PointInLeaf(v, world);
    const int       c    = leaf ? VR_LiquidContents(world, v, leaf->contents) : CONTENTS_EMPTY;
    return c == CONTENTS_WATER || c == CONTENTS_SLIME || c == CONTENTS_LAVA ||
           c == CONTENTS_SOLID; // (solid: no trace from it)
}

// The floor under p within `reach` (the world's): its height, or false.
[[nodiscard]] bool floorUnder(const glm::vec3& p, const float reach, float& floorZ)
{
    // (chase.c's TraceLine, with a miss told apart: its end left where it was)
    vec3_t  start{p.x, p.y, p.z + 2.f};
    vec3_t  end{p.x, p.y, p.z - reach};
    trace_t tr{};
    tr.fraction = 1.f;
    tr.allsolid = true;
    VectorCopy(end, tr.endpos);
    SV_RecursiveHullCheck(cl.worldmodel->hulls, 0, 0.f, 1.f, start, end, &tr);
    if (tr.fraction >= 1.f || tr.startsolid)
    {
        return false;
    }
    floorZ = tr.endpos[2];
    return true;
}

[[nodiscard]] bool wanted()
{
    return vr_grass.value != 0.f && cl.worldmodel && burns.chunkTest;
}

// What a disc burnt: how much (cells' worth: a cell burnt half more is half) and its middle (burnfx: the fire heard).
struct Caught
{
    float     cells{0.f};
    glm::vec2 sum{0.f};
    bool      any{false};
};
[[nodiscard]] Caught burnDisc(const glm::vec2& centre, float radius, float strength, bool fixed, bool counted = false);

// The burn told to the fire's sound and smoke (vr_burnfx.cpp), on the floor at `z`.
void tell(const Caught& c, const float z)
{
    if (c.cells > 0.f)
    {
        burnfx::lit(glm::vec3{c.sum / c.cells, z + 3.f}, c.cells);
    }
}

// A flame's circle on the floor under it (flame); `heard`: its burn told.
[[nodiscard]] bool flameAt(const glm::vec3& bottom, const float radius, const bool heard)
{
    if (!wanted() || radius < 1.f || underLiquid(bottom))
    {
        return false;
    }
    float floorZ = 0.f;
    if (!floorUnder(bottom, FLAME_REACH, floorZ))
    {
        return false;
    }
    const Caught c = burnDisc(glm::vec2{bottom.x, bottom.y}, radius, 1.f, false);
    if (heard)
    {
        tell(c, floorZ);
    }
    return c.any;
}

// The hot things seen (vr_hotsources.cpp, the one query: flames, the flamethrower's, a taken torch alight, flares, lava
// nails): each burns the floor under it when it is on it (a torch on a wall, a brazier's flame or a fireball in the
// air: nothing). Those still every FLAME_TICK of cl.time (`tick`); those in flight every frame (a lava nail is on the
// floor one frame, a flamethrower's flame a few). A torch or a flare lying still burns wider the longer it lies.
int burnHot(const za::Span<const hot::Source> hots, const bool tick)
{
    const float r = za::clamp(vr_grass_burn_flame.value, 0.f, 128.f);
    int         n = 0;
    for (za::SizeT i = 0; i < hots.size() && r > 0.f; ++i)
    {
        const hot::Source& s = hots[i];
        if (!tick && !s.moving)
        {
            continue;
        }
        const float rad = r * za::clamp(s.size / 8.f, 0.5f, 3.f) * s.grow;
        // (from its foot; a foot in the floor (a sprite's half under it, a flare lying there): from its middle)
        if (flameAt(glm::vec3{s.at.x, s.at.y, s.bottom}, rad, !s.standing) ||
            (s.at.z > s.bottom + 1.f && flameAt(s.at, rad, !s.standing)))
        {
            ++burns.stats.flames;
            ++n;
        }
    }
    return n;
}

// Lava's edges: points along every edge of the map's lava faces that look up (a pool's top), each a fixed circle of
// vr_grass_burn_lava units (the grass at a lava pool's rim scorched; none grows on the lava itself).
void scanLava(const qmodel_t* m, const float radius)
{
    const double t0 = Sys_DoubleTime();
    for (BurnChunk& c : burns.chunks)
    {
        if (c.hasFixed)
        {
            c.fixed    = {};
            c.hasFixed = false;
            markDirty(keyOf(c.cx, c.cy));
        }
    }
    burns.stats.lavaCells = 0;
    if (radius > 0.f)
    {
        for (int s = 0; s < m->nummodelsurfaces; ++s)
        {
            const msurface_t* surf = &m->surfaces[m->firstmodelsurface + s];
            if (!(surf->flags & SURF_DRAWLAVA) || surf->numedges < 3)
            {
                continue;
            }
            const float nz = (surf->flags & SURF_PLANEBACK) ? -surf->plane->normal[2] : surf->plane->normal[2];
            if (nz < 0.7f)
            {
                continue;
            }
            for (int i = 0; i < surf->numedges; ++i)
            {
                const int e0 = m->surfedges[surf->firstedge + i];
                const int e1 = m->surfedges[surf->firstedge + (i + 1) % surf->numedges];
                const float* a = e0 > 0 ? m->vertexes[m->edges[e0].v[0]].position : m->vertexes[m->edges[-e0].v[1]].position;
                const float* b = e1 > 0 ? m->vertexes[m->edges[e1].v[0]].position : m->vertexes[m->edges[-e1].v[1]].position;
                const glm::vec2 pa{a[0], a[1]};
                const glm::vec2 pb{b[0], b[1]};
                const float     len   = glm::length(pb - pa);
                const int       steps = 1 + static_cast<int>(len / LAVA_STEP);
                for (int k = 0; k <= steps; ++k)
                {
                    disc(pa + (pb - pa) * (static_cast<float>(k) / static_cast<float>(steps)), radius, 1.f, true);
                }
            }
        }
    }
    for (const BurnChunk& c : burns.chunks)
    {
        for (za::SizeT i = 0; c.hasFixed && i < CHUNK_CELLS; ++i)
        {
            burns.stats.lavaCells += c.fixed[i] ? 1u : 0u;
        }
    }
    burns.lavaModel    = m;
    burns.lavaRadius   = radius;
    burns.stats.lavaMs = (Sys_DoubleTime() - t0) * 1000.0;
}

// One step of regrowth, `cuts` false: the events' burns (vr_grass_burn_regrow seconds from fully burnt to grown); true:
// grasscut's cuts (vr_grass_cut_regrow seconds from cut to the tallest blade's height). Every cell's value less a step,
// chunks left with nothing dropped. The step's fraction carried to the next tick (`carry`): any time up to the
// tunables' 36000 s kept, not rounded to whole steps of 255 a tick (gemrev medium 4: 127.5 s at most before).
void regrow(const float seconds, const bool cuts, float& carry)
{
    carry += 255.f * REGROW_TICK / seconds;
    const int step = static_cast<int>(carry);
    if (step <= 0)
    {
        return;
    }
    carry -= static_cast<float>(step);
    for (za::U32 i = 0; i < burns.chunks.size();)
    {
        BurnChunk& c     = burns.chunks[i];
        auto&      cells = cuts ? c.cut : c.dyn;
        bool       any = false, changed = false;
        for (za::SizeT k = 0; k < CHUNK_CELLS; ++k)
        {
            if (cells[k])
            {
                cells[k] = static_cast<za::U8>(za::max(0, static_cast<int>(cells[k]) - step));
                changed  = true;
                any      = any || cells[k] != 0;
            }
        }
        if (!any && !c.hasFixed && !(cuts ? hasBurn(c) : hasCut(c)))
        {
            dropChunk(i);
            continue;
        }
        if (changed)
        {
            markDirty(keyOf(c.cx, c.cy));
        }
        ++i;
    }
}

void countCells()
{
    burns.stats.chunks      = static_cast<za::U32>(burns.chunks.size());
    burns.stats.fixedChunks = 0;
    burns.stats.burntCells  = 0;
    burns.stats.cutCells    = 0;
    for (const BurnChunk& c : burns.chunks)
    {
        burns.stats.fixedChunks += c.hasFixed ? 1u : 0u;
        for (za::SizeT i = 0; i < CHUNK_CELLS; ++i)
        {
            burns.stats.burntCells += cellValue(c, i) ? 1u : 0u;
            burns.stats.cutCells += c.cut[i] ? 1u : 0u;
        }
    }
}

void clientReset()
{
    clear();
}
// seat-shared: a registration, not state.
mem::Reset burnClientStateReset{"grassburn", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clientReset};

} // namespace

void setChunkTest(const ChunkTest test)
{
    burns.chunkTest = test;
}

namespace
{

// (`counted`: an explosion's, its fire summed for vr_grass_fire_info: every machine sees the same explosions)
Caught burnDisc(const glm::vec2& centre, const float radius, const float strength, const bool fixed, const bool counted)
{
    Caught caught;
    if (!burns.chunkTest || radius <= 0.f || strength <= 0.f)
    {
        return caught;
    }
    const int c0x = static_cast<int>(za::floor((centre.x - radius) / CHUNK));
    const int c1x = static_cast<int>(za::floor((centre.x + radius) / CHUNK));
    const int c0y = static_cast<int>(za::floor((centre.y - radius) / CHUNK));
    const int c1y = static_cast<int>(za::floor((centre.y + radius) / CHUNK));
    for (int cy = c0y; cy <= c1y; ++cy)
    {
        for (int cx = c0x; cx <= c1x; ++cx)
        {
            if (!burns.chunkTest(cx, cy))
            {
                continue;
            }
            // (the cells of this chunk inside the circle's bounds)
            const int  gx0   = za::max(cx * CELLS, static_cast<int>(za::floor((centre.x - radius) / CELL)));
            const int  gx1   = za::min(cx * CELLS + CELLS - 1, static_cast<int>(za::floor((centre.x + radius) / CELL)));
            const int  gy0   = za::max(cy * CELLS, static_cast<int>(za::floor((centre.y - radius) / CELL)));
            const int  gy1   = za::min(cy * CELLS + CELLS - 1, static_cast<int>(za::floor((centre.y + radius) / CELL)));
            BurnChunk* chunk = nullptr;
            for (int gy = gy0; gy <= gy1; ++gy)
            {
                for (int gx = gx0; gx <= gx1; ++gx)
                {
                    const glm::vec2 mid{(static_cast<float>(gx) + 0.5f) * CELL, (static_cast<float>(gy) + 0.5f) * CELL};
                    const float     d = glm::length(mid - centre);
                    if (d >= radius)
                    {
                        continue;
                    }
                    // full over most of it, a ragged edge (each cell's own noise)
                    const float v = za::clamp(((1.f - d / radius) * 3.f - 0.15f + burnfx::cellNoise(gx, gy) * 0.7f) * strength,
                                              0.f,
                                              1.f);
                    const auto b = static_cast<za::U8>(v * 255.f + 0.5f);
                    if (b == 0)
                    {
                        continue;
                    }
                    if (!chunk)
                    {
                        chunk = &obtain(cx, cy);
                    }
                    const za::SizeT i    = static_cast<za::SizeT>((gy - cy * CELLS) * CELLS + (gx - cx * CELLS));
                    za::U8&         cell = fixed ? chunk->fixed[i] : chunk->dyn[i];
                    if (b > cell)
                    {
                        const float more = static_cast<float>(b - cell) * (1.f / 255.f);
                        caught.cells += more;
                        caught.sum += mid * more;
                        cell = b;
                        if (!fixed && chunk->heat[i] == 0 && burnfx::fireShown() && burns.hot.size() < HOT_MOST)
                        {
                            chunk->heat[i]   = 255;
                            const float wait = burnfx::frontWait(d, gx, gy);
                            if (counted)
                            {
                                za::U64 v = (keyOf(gx, gy) * 0x9E3779B97F4A7C15ull) ^
                                            static_cast<za::U64>(static_cast<za::I64>(wait * 1000.f + 0.5f));
                                v *= 1099511628211ull;
                                burns.stats.fireSum += v ^ (v >> 29);
                                ++burns.stats.fireCells;
                            }
                            burns.hot.pushBack(
                                HotCell{keyOf(cx, cy), static_cast<za::U32>(i), cl.time + static_cast<double>(wait)});
                        }
                        chunk->hasFixed = chunk->hasFixed || fixed;
                        caught.any      = true;
                        markDirty(keyOf(cx, cy));
                    }
                }
            }
        }
    }
    return caught;
}

} // namespace

bool disc(const glm::vec2& centre, const float radius, const float strength, const bool fixed)
{
    return burnDisc(centre, radius, strength, fixed).any;
}

bool blast(const glm::vec3& pos, const float scale)
{
    const float r = za::clamp(vr_grass_burn_blast.value, 0.f, 512.f) * za::clamp(scale, 0.f, 8.f);
    if (!wanted() || r < CELL || underLiquid(pos))
    {
        return false;
    }
    float floorZ = 0.f;
    if (!floorUnder(pos, r, floorZ))
    {
        return false;
    }
    // (a sphere's cut through the floor: the higher it went off, the smaller its burnt circle)
    const float h  = za::max(pos.z - floorZ, 0.f);
    const float rr = za::sqrt(za::max(r * r - h * h, 0.f));
    if (rr < CELL)
    {
        return false;
    }
    // (disc's own answer, not the dirty list's growth: a chunk already dirty this frame burnt more too; gemrev low)
    const Caught c = burnDisc(glm::vec2{pos.x, pos.y}, rr, 1.f, false, true);
    tell(c, floorZ);
    burns.stats.blasts += c.any ? 1u : 0u;
    return c.any;
}

bool flame(const glm::vec3& bottom, const float radius)
{
    return flameAt(bottom, radius, true);
}

static void releaseWindow(BurnWindow& window)
{
    if (window.tex.id != 0)
    {
        qvk_image_destroy(&window.tex);
        window.centred = false;
    }
}

void frame(const SeatCtx& ctx, const glm::vec3& view, const double now)
{
    burns.stats.uploads = 0;
    burns.windows.forEachStored([](int i, BurnWindow& other)
    {
        if (i && other.tex.id && !seat::plays(i))
        {
            releaseWindow(other);
        }
    });
    if (!wanted())
    {
        return;
    }
    const float lavaRadius = za::clamp(vr_grass_burn_lava.value, 0.f, 128.f);
    if (burns.lavaModel != ctx.client().worldmodel || burns.lavaRadius != lavaRadius)
    {
        scanLava(ctx.client().worldmodel, lavaRadius);
    }
    if (now < burns.nextFlame - 1.0)
    {
        burns.nextFlame = 0.0; // (the clock went back: a new map)
    }
    const bool tick = now >= burns.nextFlame;
    burns.nextFlame = tick ? now + FLAME_TICK : burns.nextFlame;
    (void)burnHot(hot::sources(), tick);
    const float regrowSeconds = za::clamp(vr_grass_burn_regrow.value, 0.f, 36000.f);
    if (regrowSeconds <= 0.f || burns.nextRegrow < 0.0 || now < burns.nextRegrow - 1.0)
    {
        burns.nextRegrow  = now + REGROW_TICK; // (off, or a new clock: the next step a tick from now)
        burns.regrowCarry = 0.f;
    }
    else if (now >= burns.nextRegrow)
    {
        burns.nextRegrow = now + REGROW_TICK;
        regrow(regrowSeconds, false, burns.regrowCarry);
    }
    const float cutRegrowSeconds = za::clamp(vr_grass_cut_regrow.value, 0.f, 36000.f);
    if (cutRegrowSeconds <= 0.f || burns.nextCutRegrow < 0.0 || now < burns.nextCutRegrow - 1.0)
    {
        burns.nextCutRegrow  = now + REGROW_TICK; // (off, or a new clock)
        burns.cutRegrowCarry = 0.f;
    }
    else if (now >= burns.nextCutRegrow)
    {
        burns.nextCutRegrow = now + REGROW_TICK;
        regrow(cutRegrowSeconds, true, burns.cutRegrowCarry);
    }
    // The cells alight: waiting for the front (255), then their fire falling (the map's blue), out after the burn's time.
    const float burnTime = burnfx::fireTime();
    za::U32     waiting  = 0;
    za::SizeT   lit      = 0;
    for (za::SizeT i = 0; i < burns.hot.size(); ++i)
    {
        const HotCell h    = burns.hot[i];
        BurnChunk*    c    = find(h.key);
        const float   age  = static_cast<float>(now - h.at);
        const bool    over = !c || !burnfx::fireShown() || age < -WAIT_MOST || age >= burnTime;
        if (c)
        {
            const auto v = over        ? za::U8{0}
                           : age < 0.f ? za::U8{255}
                                       : static_cast<za::U8>(za::clamp((1.f - age / burnTime) * 254.f, 1.f, 254.f));
            waiting += !over && age < 0.f ? 1u : 0u;
            if (c->heat[h.cell] != v)
            {
                c->heat[h.cell] = v;
                markDirty(h.key);
            }
        }
        if (!over)
        {
            burns.hot[lit++] = h;
        }
    }
    burns.hot.resize(lit, HotCell{});
    burns.stats.hotCells   = static_cast<za::U32>(lit);
    burns.stats.hotWaiting = waiting;
    uploadWindow(ctx, view);
}

void uploadWindow(const SeatCtx& ctx, const glm::vec3& view)
{
    if (!wanted())
    {
        return;
    }
    // A later seat can have cut grass since the first view advanced the fire.
    if (!burns.dirty.empty())
    {
        countCells();
        // Flush each dirty tile to every resident window that contains it,
        // even if its owner already drew. New windows fill from the CPU map.
        burns.windows.forEachStored([](int, BurnWindow& window)
        {
            if (!window.centred)
            {
                return;
            }
            for (const za::U64 key : burns.dirty)
            {
                const int cx = static_cast<int>(static_cast<za::I32>(static_cast<za::U32>(key >> 32)));
                const int cy = static_cast<int>(static_cast<za::I32>(static_cast<za::U32>(key & 0xffffffffu)));
                if (cx >= window.windowMin.x && cx < window.windowMin.x + SLOTS && cy >= window.windowMin.y &&
                    cy < window.windowMin.y + SLOTS)
                {
                    refreshSlot(window, cx & (SLOTS - 1), cy & (SLOTS - 1), true);
                }
            }
        });
        burns.dirty.clear();
    }
    BurnWindow& window = burns.windows.get(ctx);
    if (burns.chunks.empty() && window.tex.id == 0)
    {
        return; // (nothing burnt yet: no texture)
    }
    ensureTexture(window);
    const glm::ivec2 want{static_cast<int>(za::floor(view.x / CHUNK)) - SLOTS / 2,
                          static_cast<int>(za::floor(view.y / CHUNK)) - SLOTS / 2};
    if (!window.centred || want != window.windowMin)
    {
        window.windowMin = want;
        window.centred   = true;
        for (int sy = 0; sy < SLOTS; ++sy)
        {
            for (int sx = 0; sx < SLOTS; ++sx)
            {
                refreshSlot(window, sx, sy, false);
            }
        }
    }
}

void clear()
{
    burns.chunks.clear();
    burns.index.clear();
    burns.dirty.clear();
    burns.hot.clear();
    burns.lavaModel      = nullptr; // (scanned again)
    burns.lavaRadius     = -1.f;
    burns.nextFlame      = 0.0;
    burns.nextRegrow     = -1.0;
    burns.nextCutRegrow  = -1.0;
    burns.regrowCarry    = 0.f;
    burns.cutRegrowCarry = 0.f;
    burns.windows.forEachStored([](int, BurnWindow& window)
    {
        window.centred = false;
        for (Slot& s : window.slots)
        {
            s.shown = false; // old non-zero tiles need clearing on their next use
        }
    });
    const za::U32 total      = burns.stats.uploadsTotal;
    burns.stats              = Stats{};
    burns.stats.uploadsTotal = total;
}

void release()
{
    burns.windows.forEachStored([](int, BurnWindow& window) { releaseWindow(window); });
}

qvk_tex texture(const SeatCtx& ctx)
{
    const qvk_image image = burns.windows.get(ctx).tex;
    return image.id ? qvk_sample(image, QVK_LINEAR | QVK_REPEAT) : 0;
}

glm::vec4 uniform0(const SeatCtx& ctx)
{
    const BurnWindow& window = burns.windows.get(ctx);
    const bool        live   = window.tex.id != 0 && !burns.chunks.empty();
    return glm::vec4{CELL * static_cast<float>(TEX),
                     live ? (vr_grass_burn_show.value != 0.f ? 2.f : 1.f) : 0.f,
                     static_cast<float>(window.windowMin.x),
                     static_cast<float>(window.windowMin.y)};
}

glm::vec4 uniform1()
{
    return glm::vec4{za::clamp(vr_grass_burn_height.value, 0.05f, 1.f),
                     za::clamp(vr_grass_burn_dark.value, 0.f, 1.f),
                     za::clamp(vr_grass_burn_lean.value, 0.f, 88.f) * DEG,
                     za::clamp(vr_grass_burn_still.value, 0.f, 1.f)};
}

const Stats& stats()
{
    return burns.stats;
}

za::U32 bytes()
{
    const za::U32 cpu = static_cast<za::U32>(
        sizeof(burns) + burns.chunks.capacity() * sizeof(BurnChunk) + burns.index.size() * 16u +
        burns.hot.capacity() * sizeof(HotCell) + burns.dirty.capacity() * sizeof(za::U64));
    za::U32 gpu = 0;
    burns.windows.forEachStored([&](int, const BurnWindow& w)
    {
        if (w.tex.id)
            gpu += static_cast<za::U32>(TEX * TEX * 4);
    });
    return cpu + gpu;
}

float read(const glm::vec3& p)
{
    // (as the shader's bilinear read: texel centres at the cells' middles)
    const float fx = p.x / CELL - 0.5f;
    const float fy = p.y / CELL - 0.5f;
    const float x0 = za::floor(fx);
    const float y0 = za::floor(fy);
    const float tx = fx - x0;
    const float ty = fy - y0;
    const int   gx = static_cast<int>(x0);
    const int   gy = static_cast<int>(y0);
    const float a  = rawAt(gx, gy) + (rawAt(gx + 1, gy) - rawAt(gx, gy)) * tx;
    const float b  = rawAt(gx, gy + 1) + (rawAt(gx + 1, gy + 1) - rawAt(gx, gy + 1)) * tx;
    return a + (b - a) * ty;
}

za::U64 hash()
{
    za::Vector<za::U32> order;
    for (za::U32 i = 0; i < burns.chunks.size(); ++i)
    {
        order.pushBack(i);
    }
    za::quickSort(order.begin(), order.end(), [](const za::U32 p, const za::U32 q) {
        return keyOf(burns.chunks[p].cx, burns.chunks[p].cy) < keyOf(burns.chunks[q].cx, burns.chunks[q].cy);
    });
    za::U64 h   = 1469598103934665603ull;
    auto    mix = [&h](const za::U64 v)
    {
        h ^= v;
        h *= 1099511628211ull;
    };
    for (const za::U32 i : order)
    {
        const BurnChunk& c = burns.chunks[i];
        mix(keyOf(c.cx, c.cy));
        for (za::SizeT k = 0; k < CHUNK_CELLS; ++k)
        {
            mix(cellValue(c, k) | (static_cast<za::U64>(c.cut[k]) << 8));
        }
    }
    return h;
}

float cutSpan()
{
    return za::clamp(vr_grass_blade_max.value, 4.f, 64.f) * za::clamp(vr_grass_height.value, 0.4f, 2.f);
}

bool cut(const glm::vec2& xy, const float height)
{
    const float span = cutSpan();
    if (!burns.chunkTest || height >= span)
    {
        return false;
    }
    const int gx = static_cast<int>(za::floor(xy.x / CELL));
    const int gy = static_cast<int>(za::floor(xy.y / CELL));
    const int cx = static_cast<int>(za::floor(static_cast<float>(gx) / CELLS));
    const int cy = static_cast<int>(za::floor(static_cast<float>(gy) / CELLS));
    if (!burns.chunkTest(cx, cy))
    {
        return false;
    }
    const auto      b = static_cast<za::U8>(za::clamp(255.f * (1.f - za::max(height, 0.f) / span) + 0.5f, 1.f, 255.f));
    BurnChunk*      c = find(keyOf(cx, cy));
    const za::SizeT i = static_cast<za::SizeT>((gy - cy * CELLS) * CELLS + (gx - cx * CELLS));
    if (c && c->cut[i] >= b)
    {
        return false; // (cut as low already)
    }
    if (!c)
    {
        c = &obtain(cx, cy);
    }
    c->cut[i] = b;
    markDirty(keyOf(cx, cy));
    return true;
}

float cutAt(const glm::vec3& p)
{
    const int        gx = static_cast<int>(za::floor(p.x / CELL));
    const int        gy = static_cast<int>(za::floor(p.y / CELL));
    const int        cx = static_cast<int>(za::floor(static_cast<float>(gx) / CELLS));
    const int        cy = static_cast<int>(za::floor(static_cast<float>(gy) / CELLS));
    const BurnChunk* c  = find(keyOf(cx, cy));
    const za::U8     b  = c ? c->cut[static_cast<za::SizeT>((gy - cy * CELLS) * CELLS + (gx - cx * CELLS))] : za::U8{0};
    return b ? cutSpan() * (1.f - static_cast<float>(b) / 255.f) : -1.f;
}

void clearCuts()
{
    for (za::U32 i = 0; i < burns.chunks.size();)
    {
        BurnChunk& c = burns.chunks[i];
        if (hasCut(c))
        {
            c.cut = za::Array<za::U8, CHUNK_CELLS>{};
            if (!c.hasFixed && !hasBurn(c))
            {
                dropChunk(i);
                continue;
            }
            markDirty(keyOf(c.cx, c.cy));
        }
        ++i;
    }
    countCells();
}

// ---- savefx: the burnt and cut layers in a saved game ------------------------------------------------------------
//
// u32 chunks, each: i32 cx, i32 cy, u8 layers (1: burns, 2: cuts), each layer's 1024 cells PackBits coded. The lava
// edges' layer is the map's own (scanned again), never saved.

void saveFx(savefx::Writer& w)
{
    za::U32 count = 0;
    for (const BurnChunk& c : burns.chunks)
    {
        count += hasBurn(c) || hasCut(c) ? 1u : 0u;
    }
    w.u32(count);
    for (const BurnChunk& c : burns.chunks)
    {
        const za::U8 layers = static_cast<za::U8>((hasBurn(c) ? 1u : 0u) | (hasCut(c) ? 2u : 0u));
        if (!layers)
        {
            continue;
        }
        w.i32(c.cx);
        w.i32(c.cy);
        w.u8(layers);
        if (layers & 1u)
        {
            w.packed(c.dyn.data(), CHUNK_CELLS);
        }
        if (layers & 2u)
        {
            w.packed(c.cut.data(), CHUNK_CELLS);
        }
    }
    // Optional tail. Older readers stop after the chunks. Keep each
    // ignition time, including cells waiting for the blast front.
    w.u32(static_cast<za::U32>(burns.hot.size()));
    for (const HotCell& h : burns.hot)
    {
        w.u64(h.key);
        w.u32(h.cell);
        w.f32(static_cast<float>(h.at));
    }
}

bool loadFx(savefx::Reader& r, float shift)
{
    const za::U32 count = r.u32();
    if (!r.ok || count > 65536u)
    {
        return false;
    }
    za::Array<za::U8, CHUNK_CELLS> dyn{}, cuts{};
    for (za::U32 k = 0; k < count; ++k)
    {
        const za::I32 cx     = r.i32();
        const za::I32 cy     = r.i32();
        const za::U8  layers = r.u8();
        dyn                  = za::Array<za::U8, CHUNK_CELLS>{};
        cuts                 = za::Array<za::U8, CHUNK_CELLS>{};
        if (((layers & 1u) && !r.packed(dyn.data(), CHUNK_CELLS)) ||
            ((layers & 2u) && !r.packed(cuts.data(), CHUNK_CELLS)) || !r.ok)
        {
            return false;
        }
        BurnChunk& c = obtain(cx, cy);
        for (za::SizeT i = 0; i < CHUNK_CELLS; ++i)
        {
            c.dyn[i] = za::max(c.dyn[i], dyn[i]);
            c.cut[i] = za::max(c.cut[i], cuts[i]);
        }
        markDirty(keyOf(cx, cy));
    }
    if (r.p < r.end)
    {
        const auto hot = r.u32();
        if (!r.ok || hot > HOT_MOST)
            return false;
        for (za::U32 i = 0; i < hot; ++i)
        {
            HotCell h{r.u64(), r.u32(), r.f32() + shift};
            if (!r.ok || h.cell >= CHUNK_CELLS || !(h.at >= -1 && h.at < 1e10))
                return false;
            if (find(h.key))
                burns.hot.pushBack(h);
        }
    }
    countCells();
    return true;
}

bool empty()
{
    for (const BurnChunk& c : burns.chunks)
    {
        if (hasBurn(c) || hasCut(c))
        {
            return false;
        }
    }
    return true;
}

// ---- commands and vr_grass_burn_test ---------------------------------------------------------------------------------

namespace
{

constexpr const char* BURN_TEST    = "vr_grass_burn_test";
constexpr int         TEST_GIVE_UP = 3000; // frames any one step may wait (a safety net: "timed out")
constexpr int         TEST_SETTLE  = 4;    // frames in place before the GPU is asked
constexpr float       TEST_SCALE   = 4.f;  // the test's blast: 4 rockets' burns wide (round you: the view's grass)
constexpr float       TEST_REGROW  = 1.f;  // seconds: the regrowth checked

enum class TestStep : za::U8
{
    Off,
    Load,   // the map loading, the grass built
    Placed, // on a land blade: the grass counted on the GPU before the burn
    Burnt,  // a blast burnt round you: counted again once sent
    Regrow, // regrowth on: waiting for the burns to grow back
};

struct TestTunable
{
    const Tunable* tunable;
    const char*    value;
};
const TestTunable TEST_TUNABLES[6] = {
    {&vr_grass_burn_blast, "72"},
    {&vr_grass_burn_flame, "14"},
    {&vr_grass_burn_height, "0.4"},
    {&vr_grass_burn_lean, "50"},
    {&vr_grass_burn_still, "0.85"},
    {&vr_grass_burn_regrow, "0"},
};
constexpr za::SizeT TEST_TUNABLE_COUNT = 6;

struct BurnTest
{
    TestStep                                  step{TestStep::Off};
    testkit::Tally                            tally;
    za::String                                map;
    int                                       frames{0};
    int                                       settled{0};
    glm::vec3                                 feet{0.f};
    za::U64                                   before{0}; // the grass's GPU samples before the burn
    bool                                      probing{false};
    double                                    regrowFrom{0.0};
    za::String                                savedGrass;
    za::Array<za::String, TEST_TUNABLE_COUNT> saved; // "" where at its default
};

// seat-shared: one test at a time, the local game's (it loads maps).
BurnTest burnTest;

void check(const bool ok, const char* what)
{
    burnTest.tally.check(ok, BURN_TEST, what);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", BURN_TEST, what);
    }
}

// seat-shared: the test's (one game). Burning Glow as it was: the test's burns are measured the frame after, so
// they are made at once (the glow off), as before the blades took 1.8 s to burn down.
float testGlowWas = 1.f; // seat-shared: the test's (one game): Burning Glow as it was

void testTunables(const bool set)
{
    if (set)
    {
        testGlowWas = vr_burnfx_glow.value;
    }
    Cvar_SetValueQuick(&vr_burnfx_glow, set ? 0.f : testGlowWas);
#ifndef QVR_RELEASE
    for (za::SizeT i = 0; i < TEST_TUNABLE_COUNT; ++i)
    {
        const int id = tunableIndex(TEST_TUNABLES[i].tunable->name);
        if (set)
        {
            burnTest.saved[i] = tunableChanged(id) ? za::String{TEST_TUNABLES[i].tunable->string} : za::String{};
            tunableSet(id, TEST_TUNABLES[i].value);
        }
        else if (burnTest.saved[i].empty())
        {
            tunableReset(id);
        }
        else
        {
            tunableSet(id, burnTest.saved[i].cStr());
        }
    }
#else
    (void)set;
#endif
}

// grassfire: what a blast's fire does, from its cells' own clocks (no pictures): every burnt cell alight, the middle
// first and the rim last, the same again from the same blast, and the burn itself whole from the first frame.
struct FrontSeen
{
    za::U64 waits{1469598103934665603ull}; // every cell's wait, hashed in order
    za::U32 cells{0};
    float   least{1e9f};
    float   most{0.f};
    float   inner{0.f}; // the mean wait within a third of the radius
    float   outer{0.f}; // ... and past two thirds
};

[[nodiscard]] FrontSeen frontSeen(const glm::vec2& centre, const float radius)
{
    FrontSeen s;
    float     innerSum = 0.f, outerSum = 0.f;
    za::U32   innerN = 0, outerN = 0;
    for (const HotCell& h : burns.hot)
    {
        const BurnChunk* c = find(h.key);
        if (!c)
        {
            continue;
        }
        const auto      x    = static_cast<int>(h.cell % static_cast<za::U32>(CELLS));
        const auto      y    = static_cast<int>(h.cell / static_cast<za::U32>(CELLS));
        const glm::vec2 mid  = glm::vec2{static_cast<float>(c->cx * CELLS + x) + 0.5f,
                                         static_cast<float>(c->cy * CELLS + y) + 0.5f} *
                               CELL;
        const float     d    = glm::length(mid - centre);
        const float     wait = static_cast<float>(h.at - cl.time);
        s.waits = (s.waits ^ static_cast<za::U64>(static_cast<za::I64>(wait * 1000.f + 0.5f))) * 1099511628211ull;
        s.waits = (s.waits ^ h.key ^ h.cell) * 1099511628211ull;
        s.least = za::min(s.least, wait);
        s.most  = za::max(s.most, wait);
        ++s.cells;
        if (d < radius / 3.f)
        {
            innerSum += wait;
            ++innerN;
        }
        else if (d > radius * 2.f / 3.f)
        {
            outerSum += wait;
            ++outerN;
        }
    }
    s.inner = innerN ? innerSum / static_cast<float>(innerN) : -1.f;
    s.outer = outerN ? outerSum / static_cast<float>(outerN) : -1.f;
    return s;
}

void testFront()
{
    if (!cl.worldmodel || !burns.chunkTest)
    {
        return;
    }
    const float glowWas = vr_burnfx_glow.value;
    Cvar_SetValueQuick(&vr_burnfx_glow, 1.f);
    constexpr float SCALE  = 1.5f;
    const float     radius = za::clamp(vr_grass_burn_blast.value, 0.f, 512.f) * SCALE;
    const float     speed  = burnfx::fireSpeed();
    const float     life   = burnfx::fireTime();
    const glm::vec3 f      = burnTest.feet;
    const glm::vec2 mid{f.x, f.y};
    const glm::vec3 boom = f + glm::vec3{0.f, 0.f, 8.f}; // (a rocket's on the floor)
#ifndef QVR_RELEASE
    tunableSet(tunableIndex(vr_grass_burn_regrow.name), "0"); // (the test's regrowth would take the burn back meanwhile)
#endif
    clear();
    const bool      burnt = blast(boom, SCALE);
    const FrontSeen a     = frontSeen(mid, radius);
    const za::U64   whole = hash();
    za::U32         cells = 0;
    for (const BurnChunk& c : burns.chunks)
    {
        for (za::SizeT i = 0; i < CHUNK_CELLS; ++i)
        {
            cells += c.dyn[i] ? 1u : 0u;
        }
    }
    check(burnt && a.cells > 20 && a.cells == cells,
          va("a blast's fire: every burnt cell alight (%u of %u)", a.cells, cells));
    const float bound = speed > 0.f ? radius / speed + burnfx::FRONT_LOBES + burnfx::FRONT_CELL + 0.01f : 0.f;
    check(speed <= 0.f || (a.least >= 0.f && a.least < 0.05f && a.inner < a.outer &&
                           a.outer - a.inner > 0.25f * radius / speed && a.most <= bound),
          va("the fire's front goes out from the middle (waits: least %.2f s, the inner third %.2f, the outer third %.2f, "
             "most %.2f of %.2f)",
             a.least,
             a.inner,
             a.outer,
             a.most,
             bound));
    // partway: some cells still wait, some burn, none is over; the burn (what a saved game holds) the same
    const auto ctx = seat::currentCtx();
    frame(ctx, f, ctx.client().time + static_cast<double>(a.most) * 0.5);
    const Stats partway = burns.stats;
    check(speed <= 0.f || (partway.hotCells == a.cells && partway.hotWaiting > 0 &&
                           partway.hotWaiting < partway.hotCells && hash() == whole),
          va("halfway through the front's spread: %u cells wait, %u burn, the burn itself whole",
             partway.hotWaiting,
             partway.hotCells - partway.hotWaiting));
    frame(ctx, f, ctx.client().time + static_cast<double>(a.most + life) + 0.05);
    za::U32 warm = 0;
    for (const BurnChunk& c : burns.chunks)
    {
        for (za::SizeT i = 0; i < CHUNK_CELLS; ++i)
        {
            warm += c.heat[i] ? 1u : 0u;
        }
    }
    check(burns.hot.empty() && warm == 0 && hash() == whole,
          va("the fire out %.2f s after the blast (%u cells still warm), the burn as it was", a.most + life, warm));
    // the same blast again: the same cells at the same moments (every machine burns it alike)
    clear();
    (void)blast(boom, SCALE);
    const FrontSeen b = frontSeen(mid, radius);
    check(b.cells == a.cells && b.waits == a.waits && hash() == whole,
          "the same blast again burns the same way, cell by cell");
    clear();
    Cvar_SetValueQuick(&vr_burnfx_glow, glowWas);
}

void finish()
{
    testFront();
    testTunables(false);
    Cvar_SetQuick(&vr_grass, burnTest.savedGrass.cStr());
    burnTest.tally.verdict(BURN_TEST);
    burnTest.step = TestStep::Off;
}

// The texture's tiles of the stored chunks in the window against the CPU's.
[[nodiscard]] int tilesDiffering(int& compared, const SeatCtx& ctx)
{
    compared                 = 0;
    const BurnWindow& window = burns.windows.get(ctx);
    if (window.tex.id == 0)
    {
        return -1;
    }
    za::Vector<za::U8> gpu;
    gpu.resize(static_cast<za::SizeT>(TEX) * TEX * 4, za::U8{0});
    if (!qvk_read(window.tex, 0, 0, {0, 0, TEX, TEX}, QVK_RGBA8, gpu.data()))
    {
        return -1;
    }
    int differing = 0;
    for (int sy = 0; sy < SLOTS; ++sy)
    {
        for (int sx = 0; sx < SLOTS; ++sx)
        {
            const glm::ivec2 ch = slotChunk(window, sx, sy);
            const BurnChunk* c  = find(keyOf(ch.x, ch.y));
            bool             ok = true;
            for (int y = 0; y < CELLS && ok; ++y)
            {
                for (int x = 0; x < CELLS && ok; ++x)
                {
                    const za::SizeT k    = static_cast<za::SizeT>(y * CELLS + x);
                    const za::U8    want = c ? cellValue(*c, k) : za::U8{0};
                    const za::U8    cutW = c ? c->cut[k] : za::U8{0};
                    const za::SizeT g    = static_cast<za::SizeT>((sy * CELLS + y) * TEX + sx * CELLS + x) * 4;
                    ok                   = gpu[g] == want && gpu[g + 1] == cutW && gpu[g + 2] == (c ? c->heat[k] : 0) &&
                                           gpu[g + 3] == (c && c->heat[k] ? 255 : 0);
                }
            }
            compared += c ? 1 : 0;
            differing += ok ? 0 : 1;
        }
    }
    return differing;
}

void testPlaced()
{
    const glm::vec3 f   = burnTest.feet;
    const float     r   = vr_grass_burn_blast.value * TEST_SCALE;
    const glm::vec3 far = f + glm::vec3{r * 1.3f, 0.f, 0.f};

    // An explosion in the air, higher over the grass than its radius (half a rocket's: 36): nothing burnt.
    const za::U64 h0  = hash();
    const bool    air = blast(f + glm::vec3{0.f, 0.f, 60.f}, 0.5f);
    check(!air && hash() == h0, va("an explosion 60 over the grass burns nothing (%u chunks)", burns.stats.chunks));

    // Order: two blasts burnt either way round leave the same map (max: the events' order does not matter).
    const glm::vec3 a = f + glm::vec3{40.f, 0.f, 8.f};
    const glm::vec3 b = f + glm::vec3{-30.f, 50.f, 8.f};
    clear();
    (void)blast(a, 1.f);
    (void)blast(b, 1.f);
    const za::U64 ab = hash();
    clear();
    (void)blast(b, 1.f);
    (void)blast(a, 1.f);
    const za::U64 ba = hash();
    check(ab == ba && burns.chunks.size() > 0,
          va("two blasts either way round: the same burns (%016llx)", static_cast<unsigned long long>(ab)));
    clear();

    // A flame on the floor burns a small circle; one 100 over it nothing.
    const bool  lit   = flame(f + glm::vec3{0.f, 0.f, 4.f}, 24.f);
    const float under = read(f), away = read(f + glm::vec3{40.f, 0.f, 0.f});
    check(lit && under > 0.8f && away == 0.f,
          va("a flame on the floor burns under it (%.2f) and not 40 away (%.2f)", under, away));
    const za::U64 hf = hash();
    check(!flame(f + glm::vec3{0.f, 0.f, 100.f}, 24.f) && hash() == hf, "a flame 100 over the floor burns nothing");
    clear();

    const glm::vec3 along{48.f, 0.f, 0.f};
    burnfx::lightning(f - along + glm::vec3{0.f, 0.f, 6.f}, f + along + glm::vec3{0.f, 0.f, 6.f});
    check(read(f) > 0.f && read(f + glm::vec3{0.f, 40.f, 0.f}) == 0.f, "lightning burns a narrow path through the grass");
    clear();

    // cutburn: the one hot query (vr_hotsources.cpp) on the grass: the flamethrower's flame, a taken torch lying
    // alight, a flare, a lava nail each burn under it; a plain nail and a torch gone out nothing.
    struct HotCase
    {
        const char* model;
        int         frame;
        hot::Kind   kind;
        bool        burns;
    };
    const HotCase hotCases[] = {
        {"progs/s_burst_flame.spr", 0, hot::Kind::Spray, true},
        {"progs/vrtorch.mdl", 10, hot::Kind::Torch, true},
        {"progs/vr_flare.mdl", 0, hot::Kind::Flare, true},
        {"progs/lspike.mdl", 0, hot::Kind::Nail, true},
        {"progs/spike.mdl", 0, hot::Kind::None, false},
        {"progs/vrtorch.mdl", 0, hot::Kind::Torch, false},
    };
    for (const HotCase& c : hotCases)
    {
        clear();
        hot::testClear();
        hot::testAdd(c.model, f + glm::vec3{0.f, 0.f, 2.f}, c.frame);
        (void)burnHot(hot::gatherAt(cl.time), true);
        const float burnt = read(f);
        check(hot::kindOf(c.model) == c.kind && (c.burns ? burnt > 0.5f : burnt == 0.f),
              va("%s (%s%s) on the grass: %s (%.2f under it)",
                 c.model,
                 hot::kindName(hot::kindOf(c.model)),
                 c.frame ? va(", frame %d", c.frame) : "",
                 c.burns ? "burns under it" : "burns nothing",
                 burnt));
    }
    // A torch lying alight: the longer it lies still, the wider it burns
    clear();
    hot::testClear();
    hot::testAdd("progs/vrtorch.mdl", f + glm::vec3{0.f, 0.f, 2.f}, 16);
    (void)burnHot(hot::gatherAt(cl.time), true);
    const glm::vec3 side   = f + glm::vec3{16.f, 0.f, 0.f};
    const float     first  = read(side);
    float           growth = 1.f;
    for (int k = 1; k <= 24; ++k)
    {
        const za::Span<const hot::Source> hs = hot::gatherAt(cl.time + 0.4 * k);
        for (za::SizeT i = 0; i < hs.size(); ++i)
        {
            growth = hs[i].kind == hot::Kind::Torch ? hs[i].grow : growth;
        }
        (void)burnHot(hs, true);
    }
    const float later = read(side);
    check(first < 0.2f && later > 0.5f && growth > hot::GROW_MOST - 0.01f,
          va("a torch lying alight burns wider as it lies (16 away: %.2f at first, %.2f after 9.6 s; x%.2f)",
             first,
             later,
             growth));
    hot::testClear();
    clear();

    // The big blast at your feet, 8 over the floor as a rocket's (cl_tent.c's path: VR_GrassBurn).
    const glm::vec3 boom = f + glm::vec3{0.f, 0.f, 8.f};
    VR_GrassBurn(&boom[0], TEST_SCALE);
    const float mid = read(f), edge = read(far);
    check(mid > 0.95f && edge == 0.f,
          va("a blast burns round it (%.2f at its middle) and not past its radius (%.2f)", mid, edge));
    bool allGrass = true;
    for (const BurnChunk& c : burns.chunks)
    {
        allGrass = allGrass && burns.chunkTest(c.cx, c.cy);
    }
    check(allGrass && !burns.chunks.empty(),
          va("burns kept only on grass chunks (%u chunks)", static_cast<unsigned>(burns.chunks.size())));
    const za::U64 hb = hash();
    check(!blast(f, 1.f) && hash() == hb, "a smaller blast inside the burn again changes nothing (its cells at their most)");

    burnTest.step    = TestStep::Burnt;
    burnTest.frames  = 0;
    burnTest.settled = 0;
}

void testBurnt()
{
    // The window moved off far and back: the burnt tiles sent again, the texture the same as the store.
    int        compared = 0;
    const auto ctx      = seat::currentCtx();
    const int  before   = tilesDiffering(compared, ctx);
    check(before == 0 && compared > 0, va("the texture holds the burns (%d of %d tiles differ)", before, compared));
    const za::U32 sent = burns.stats.uploadsTotal;
    frame(ctx, burnTest.feet + glm::vec3{CHUNK * SLOTS, 0.f, 0.f}, ctx.client().time);
    frame(ctx, burnTest.feet, ctx.client().time);
    const int after = tilesDiffering(compared, ctx);
    check(after == 0 && burns.stats.uploadsTotal > sent,
          va("the window away and back: the tiles sent again (%u) and the same (%d differ)",
             burns.stats.uploadsTotal - sent,
             after));
    // QVK_RGBA8 takes four bytes per texel (burn, cut, heat and weight).
    // Keep the 2 MiB CPU allowance and require just one window in solo play.
    constexpr za::U32 gpu   = TEX * TEX * 4u;
    const za::U32     total = bytes();
    check(texture(ctx) && total >= gpu && total - gpu < 2u * 1024u * 1024u,
          va("one burn window and sparse map %.2f MB (%u chunks)", total / 1048576.0, burns.stats.chunks));

    // Regrowth on: the burns grow back (the lava edges' stay). (A release build's tunables are fixed: not checked.)
#ifdef QVR_RELEASE
    finish();
    return;
#else
    tunableSet(tunableIndex(vr_grass_burn_regrow.name), va("%g", TEST_REGROW));
#endif
    burnTest.regrowFrom = ctx.client().time;
    burnTest.step       = TestStep::Regrow;
    burnTest.frames     = 0;
}

void burnTest_f()
{
    if (burnTest.step != TestStep::Off)
    {
        Con_Printf("%s: already running\n", BURN_TEST);
        return;
    }
    burnTest            = BurnTest{};
    burnTest.map        = za::String{Cmd_Argc() > 1 ? Cmd_Argv(1) : "e1m3"};
    burnTest.savedGrass = za::String{vr_grass.string};
    Cvar_SetQuick(&vr_grass, "1");
    testTunables(true);
    burnTest.step = TestStep::Load;
    Cbuf_AddText(va("map %s\n", Cmd_Quote(burnTest.map.cStr())));
}

// vr_grass_burn_here [scale]: an explosion's burn 96 ahead of you, 8 over your feet's height (a rocket's on the floor:
// Debug > Grass).
void burnHere_f()
{
    if (!cl.worldmodel || cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        return;
    }
    const float     scale = Cmd_Argc() > 1 ? static_cast<float>(Q_atof(Cmd_Argv(1))) : 1.f;
    const float     yaw   = cl.viewangles[YAW] * DEG;
    const entity_t& pe    = cl_entities[cl.viewentity];
    const glm::vec3 at{pe.origin[0] + za::cos(yaw) * 96.f, pe.origin[1] + za::sin(yaw) * 96.f, pe.origin[2] - 16.f};
    Con_Printf("vr_grass_burn_here: %s\n", blast(at, scale) ? "burnt" : "nothing burnt (no grass on the floor there)");
}

// vr_grass_fire_info: the explosions' fires this map (mp_grassfire: the same on every player's machine; a saved game
// loaded mid-burn: the front continues).
void fireInfo_f()
{
    const Stats& s = burns.stats;
    Con_Printf(
        "vr_grass_fire_info: %u blasts caught %u cells (sum %08x%08x), %u alight now (%u wait for the front), %u "
        "cells burnt\n",
        s.blasts,
        s.fireCells,
        static_cast<unsigned>(s.fireSum >> 32),
        static_cast<unsigned>(s.fireSum & 0xffffffffu),
        s.hotCells,
        s.hotWaiting,
        s.burntCells);
}

} // namespace

int textureDiffers(int& compared)
{
    return tilesDiffering(compared, seat::currentCtx());
}

int textureDiffers(int& compared, const SeatCtx& ctx)
{
    return tilesDiffering(compared, ctx);
}

void init()
{
    Cmd_AddCommand("vr_grass_burn_test", burnTest_f); // vr_grass_burn_test [map]
    Cmd_AddCommand("vr_grass_burn_here", burnHere_f); // vr_grass_burn_here [scale]
    Cmd_AddCommand("vr_grass_burn_clear", clear);     // every burn gone
    Cmd_AddCommand("vr_grass_fire_info", fireInfo_f); // the explosions' fires this map, summed
}

void testFrame()
{
    BurnTest& t = burnTest;
    if (t.step == TestStep::Off)
    {
        return;
    }
    if (++t.frames > TEST_GIVE_UP)
    {
        check(false, va("step %d timed out", static_cast<int>(t.step)));
        finish();
        return;
    }
    const bool inGame = cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel && cl.viewentity > 0 &&
                        cl.viewentity < cl.num_entities;
    switch (t.step)
    {
        case TestStep::Load:
        {
            t.settled = (inGame && grass::ready()) ? t.settled + 1 : 0;
            if (t.settled < TEST_SETTLE)
            {
                return;
            }
            glm::vec3 land{0.f};
            if (!grass::landSample(land))
            {
                check(false, va("%s: a land blade to stand on", t.map.cStr()));
                finish();
                return;
            }
            check(stats().lavaMs < 50.0,
                  va("%s: lava edges scanned (%u cells burnt, %.2f ms)", t.map.cStr(), stats().lavaCells, stats().lavaMs));
            t.feet = land;
            Cbuf_AddText(va("setpos %.1f %.1f %.1f\n", land.x, land.y, land.z + 25.f));
            t.step    = TestStep::Placed;
            t.frames  = 0;
            t.settled = 0;
            return;
        }
        case TestStep::Placed:
        {
            // (the player's entity read only in game: cl.viewentity checked first; gemrev low)
            const entity_t* pe = inGame ? &cl_entities[cl.viewentity] : nullptr;
            const glm::vec2 d  = pe ? glm::vec2{pe->origin[0] - t.feet.x, pe->origin[1] - t.feet.y} : glm::vec2{1e9f};
            t.settled          = (pe && glm::dot(d, d) < 48.f * 48.f) ? t.settled + 1 : 0;
            if (t.settled == TEST_SETTLE)
            {
                grass::probeStart(2);
                t.probing = true;
            }
            unsigned long long samples = 0;
            if (t.probing && grass::probeResult(samples))
            {
                t.probing = false;
                t.before  = samples;
                testPlaced();
            }
            return;
        }
        case TestStep::Burnt:
        {
            // (the burns sent at the next drawn frame; then the grass counted again)
            ++t.settled;
            if (t.settled == 2)
            {
                grass::probeStart(2);
                t.probing = true;
                return;
            }
            unsigned long long samples = 0;
            if (t.probing && grass::probeResult(samples))
            {
                t.probing = false;
                check(t.before > 0 && samples < t.before * 85 / 100,
                      va("the burnt grass is lower on the screen: %llu samples, %llu before",
                         static_cast<unsigned long long>(samples),
                         static_cast<unsigned long long>(t.before)));
                testBurnt();
            }
            return;
        }
        case TestStep::Regrow:
        {
            if (cl.time < t.regrowFrom + TEST_REGROW + REGROW_TICK * 3.f)
            {
                return;
            }
            za::U32 dynCells = 0;
            for (const BurnChunk& c : burns.chunks)
            {
                for (za::SizeT i = 0; i < CHUNK_CELLS; ++i)
                {
                    dynCells += c.dyn[i] ? 1u : 0u;
                }
            }
            check(dynCells == 0,
                  va("regrowth on (%.0f s): the burns grown back (%u cells left, %u chunks kept for lava)",
                     TEST_REGROW,
                     dynCells,
                     static_cast<unsigned>(burns.chunks.size())));
            finish();
            return;
        }
        case TestStep::Off:
            return;
    }
}

} // namespace qvr::grass::burnmap

extern "C" void VR_GrassBurn(const vec3_t pos, float scale)
{
    if (!pos)
    {
        return;
    }
    (void)qvr::grass::burnmap::blast(glm::vec3{pos[0], pos[1], pos[2]}, scale);
}
