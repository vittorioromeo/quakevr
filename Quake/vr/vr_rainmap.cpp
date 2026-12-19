// vr_rainmap.cpp -- where the rain falls (vr_rainmap.hpp).

#include "vr_rainmap.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>

#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "render.h"
#include "sys.h"

#include "tunables/vr_tunables_misc_r.hpp"
#include "vr_ambient.hpp"
#include "vr_engine_render.hpp"
#include "vr_geom.hpp"
#include "vr_glsl_wet.h"
#include "vr_jobs.hpp"
#include "vr_profile.hpp"
#include "vr_trace_client.hpp"
#include "vr_worldcells.hpp"

namespace qvr::rainmap
{
namespace
{

#ifdef __ANDROID__
constexpr int CELLS_MOST = 640 * 1024; // 5 MB of the GPU's
#else
constexpr int CELLS_MOST = 1200 * 1024; // 10 MB
#endif
constexpr int   SIDE_MOST   = 2048;
constexpr float LIGHT_CELL  = 48.f; // units between the light's points
constexpr int   LIGHT_MOST  = 80;   // ... at most this many a side
constexpr float LIGHT_LOW   = 24.f; // above the ground
constexpr float LIGHT_HIGH  = 160.f;
constexpr int   LIGHT_AGAIN = 6;   // points read again a frame
constexpr float GAP         = 1.f; // units: a stretch of rain shorter than this is none
constexpr int   BRUSH_SHARE = 8;   // the brush entities looked at in this many frames
constexpr int   NONE_TOP    = -32768;
constexpr int   NONE_BOTTOM = 32766;

struct Cell
{
    za::I16 top0{NONE_TOP}, bottom0{NONE_BOTTOM}, top1{NONE_TOP}, bottom1{NONE_BOTTOM};
};

struct Leaf
{
    float t0, t1;
    int   contents;
    bool  skyIn; // air entered from solid through a sky face (a sky brush compiled solid: the face says sky)
};

// A brush entity as it was when the cells under it were traced.
struct Brush
{
    const qmodel_t* model{nullptr};
    glm::vec3       origin{0.f}, angles{0.f};
    glm::vec3       lastOrigin{0.f}, lastAngles{0.f}; // at the last look: moving while it differs
};

struct State
{
    const qmodel_t*     model{nullptr};
    glm::vec2           slope{0.f};
    glm::vec2           origin{0.f}; // the map's corner (p.xy + slope * p.z)
    float               step{0.25f}; // units a height step
    float               zTop{0.f}, zBottom{0.f};
    Stats               stats;
    za::Vector<Cell>    cells;
    za::Vector<za::U32> waiting;
    za::Vector<za::U8>  marked; // per cell: in `waiting`
    za::Vector<Brush>   brushes;
    int                 brushAt{0};
    // The light's points: lx x ly, low then high.
    int                lx{0}, ly{0};
    za::Vector<za::U8> light; // rgba
    int                lightAt{0};
    GLuint             tex{0}, lightTex{0};
    bool               uploaded{false}, lightUploaded{false};
    int                dirtyX0{0}, dirtyY0{0}, dirtyX1{-1}, dirtyY1{-1}; // cells to send to the GPU
    za::Vector<Cell>   rows;                                             // (the sent box's)
    za::Vector<Leaf>   leaves;                                           // (one column's, on the main thread)
};
State state; // seat-shared: the map's rain map

jobs::Site        columnsSite{"rain map columns"};                            // seat-shared: the bake's job site
cells::Subscriber carveCells{"rain", cells::KindBox | cells::KindBrush, 1.f}; // seat-shared: the carves' cells
cells::Taken      carveTaken;                                                 // seat-shared: frame's scratch

[[nodiscard]] glm::vec3 edgeStart(const qmodel_t* m, const int se)
{
    const int    e = m->surfedges[se];
    const float* p = e >= 0 ? m->vertexes[m->edges[e].v[0]].position : m->vertexes[m->edges[-e].v[1]].position;
    return glm::vec3{p[0], p[1], p[2]};
}

[[nodiscard]] bool skyFaceAt(const qmodel_t* m, const mnode_t* node, const glm::vec3& p)
{
    const glm::vec3 n = geom::vec(node->plane->normal);
    for (unsigned s = 0; s < node->numsurfaces; ++s)
    {
        const msurface_t* f = m->surfaces + node->firstsurface + s;
        if (!(f->flags & SURF_DRAWSKY) || f->numedges < 3)
        {
            continue;
        }
        int pos = 0, neg = 0;
        for (int k = 0; k < f->numedges; ++k)
        {
            const glm::vec3 v0 = edgeStart(m, f->firstedge + k);
            const glm::vec3 v1 = edgeStart(m, f->firstedge + (k + 1) % f->numedges);
            const float     c  = glm::dot(glm::cross(v1 - v0, p - v0), n) / za::max(0.001f, glm::length(v1 - v0));
            pos += c > 0.5f ? 1 : 0;
            neg += c < -0.5f ? 1 : 0;
        }
        if (pos == 0 || neg == 0)
        {
            return true;
        }
    }
    return false;
}

// The leaves along a + d t, t0..t1, in order (as the sun volume's walk: each column its own).
void walk(za::Vector<Leaf>& out,
          const qmodel_t*   m,
          const mnode_t*    node,
          const glm::vec3&  a,
          const glm::vec3&  d,
          const float       t0,
          const float       t1,
          const mnode_t*    enter)
{
    if (node->contents < 0)
    {
        if (t1 > t0)
        {
            const bool fromSolid = !out.empty() && out.back().contents == CONTENTS_SOLID;
            const bool sky = node->contents != CONTENTS_SOLID && fromSolid && enter && skyFaceAt(m, enter, a + d * t0);
            out.pushBack(Leaf{t0, t1, node->contents, sky});
        }
        return;
    }
    const mplane_t* p  = node->plane;
    const glm::vec3 n  = geom::vec(p->normal);
    const float     d0 = glm::dot(n, a + d * t0) - p->dist;
    const float     d1 = glm::dot(n, a + d * t1) - p->dist;
    if (d0 >= 0.f && d1 >= 0.f)
    {
        walk(out, m, node->children[0], a, d, t0, t1, enter);
        return;
    }
    if (d0 < 0.f && d1 < 0.f)
    {
        walk(out, m, node->children[1], a, d, t0, t1, enter);
        return;
    }
    const float tm   = t0 + (t1 - t0) * (d0 / (d0 - d1));
    const int   side = d0 < 0.f ? 1 : 0;
    walk(out, m, node->children[side], a, d, t0, tm, enter);
    walk(out, m, node->children[side ^ 1], a, d, tm, t1, node);
}

[[nodiscard]] bool isLiquidLeaf(const int c)
{
    return c == CONTENTS_WATER || c == CONTENTS_SLIME || c == CONTENTS_LAVA;
}

[[nodiscard]] za::I16 topOf(const float z)
{
    return static_cast<za::I16>(za::clamp(static_cast<int>(za::floor(z / state.step)), -32767, 32767));
}

// (the lowest bit: a liquid)
[[nodiscard]] za::I16 bottomOf(const float z, const bool liquid)
{
    // (up to an even step: never below what the rain lands on)
    const int q = za::clamp(static_cast<int>(za::ceil(z / (2.f * state.step))) * 2, -32766, 32764);
    return static_cast<za::I16>(q | (liquid ? 1 : 0));
}

[[nodiscard]] float heightOf(const za::I16 q)
{
    return static_cast<float>(q) * state.step;
}

// The map's place of column (x, y)'s middle at height z.
[[nodiscard]] glm::vec3 columnAt(const int x, const int y, const float z)
{
    const glm::vec2 c = state.origin + (glm::vec2{static_cast<float>(x), static_cast<float>(y)} + 0.5f) * state.stats.cell;
    return glm::vec3{c - state.slope * z, z};
}

[[nodiscard]] Cell cellFrom(const za::Vector<Leaf>& leaves)
{
    Cell       c;
    int        found = 0;
    bool       rain  = false;
    float      from  = 0.f;
    const auto stop  = [&](const float t, const bool liquid)
    {
        if (rain && t - from > GAP && found < 2)
        {
            (found == 0 ? c.top0 : c.top1)       = topOf(state.zTop - from);
            (found == 0 ? c.bottom0 : c.bottom1) = bottomOf(state.zTop - t, liquid);
            ++found;
        }
        rain = false;
    };
    for (const Leaf& l : leaves)
    {
        if (l.contents == CONTENTS_SKY)
        {
            stop(l.t0, false);
            rain = true;
            from = l.t1;
            continue;
        }
        if (l.skyIn && !rain)
        {
            rain = true;
            from = l.t0;
        }
        if (l.contents == CONTENTS_SOLID || isLiquidLeaf(l.contents))
        {
            stop(l.t0, l.contents != CONTENTS_SOLID);
        }
    }
    return c;
}

void walkColumn(za::Vector<Leaf>& leaves, const int x, const int y)
{
    leaves.clear();
    walk(leaves,
         state.model,
         state.model->nodes,
         columnAt(x, y, state.zTop),
         glm::vec3{state.slope, -1.f},
         0.f,
         state.zTop - state.zBottom,
         nullptr);
}

// A cell's stretches again, from their tops: the world as it is now (the carve, the brush entities).
[[nodiscard]] Cell retraced(const int x, const int y, Cell c)
{
    walkColumn(state.leaves, x, y);
    for (int k = 0; k < 2; ++k)
    {
        const za::I16 top = k == 0 ? c.top0 : c.top1;
        if (top == NONE_TOP)
        {
            break;
        }
        const float     z    = heightOf(top);
        const glm::vec3 a    = columnAt(x, y, z - 1.f);
        const glm::vec3 b    = columnAt(x, y, state.zBottom);
        const trace_t   tr   = worldtrace::world(a, b, true, true);
        float           stop = tr.startsolid ? z : a.z + (b.z - a.z) * tr.fraction;
        bool            wet  = false;
        // The first liquid under it (no trace stops at one).
        for (const Leaf& l : state.leaves)
        {
            const float lz = state.zTop - l.t0;
            if (isLiquidLeaf(l.contents) && lz < z && state.zTop - l.t1 < z)
            {
                if (lz > stop)
                {
                    stop = lz;
                    wet  = true;
                }
                break;
            }
        }
        (k == 0 ? c.bottom0 : c.bottom1) = bottomOf(stop, wet);
    }
    return c;
}

void mark(const za::U32 i)
{
    if (!state.marked[i] && state.cells[i].top0 != NONE_TOP)
    {
        state.marked[i] = 1;
        state.waiting.pushBack(i);
    }
}

// Every cell whose column meets the box lo..hi.
void markBox(const glm::vec3& lo, const glm::vec3& hi)
{
    const glm::vec2 a0 = state.slope * za::max(lo.z, state.zBottom), a1 = state.slope * za::min(hi.z, state.zTop);
    const glm::vec2 c0 = (glm::vec2{lo} + glm::min(a0, a1) - state.origin) / state.stats.cell;
    const glm::vec2 c1 = (glm::vec2{hi} + glm::max(a0, a1) - state.origin) / state.stats.cell;
    const int x0 = za::max(0, static_cast<int>(za::floor(c0.x))), y0 = za::max(0, static_cast<int>(za::floor(c0.y)));
    const int x1 = za::min(state.stats.nx - 1, static_cast<int>(za::floor(c1.x)));
    const int y1 = za::min(state.stats.ny - 1, static_cast<int>(za::floor(c1.y)));
    for (int y = y0; y <= y1; ++y)
    {
        for (int x = x0; x <= x1; ++x)
        {
            mark(static_cast<za::U32>(y * state.stats.nx + x));
        }
    }
}

void markBrush(const Brush& b)
{
    if (!b.model)
    {
        return;
    }
    glm::vec3 lo = geom::vec(b.model->mins), hi = geom::vec(b.model->maxs);
    if (b.angles != glm::vec3{0.f}) // (turned: any way round)
    {
        const float r = glm::length(glm::max(glm::abs(lo), glm::abs(hi)));
        lo            = glm::vec3{-r};
        hi            = glm::vec3{r};
    }
    markBox(b.origin + lo, b.origin + hi);
}

// Whether the server would be sending an entity standing where `b` was (a leaf of its box in the view's PVS): the
// client forgets one out of it, and that one still stands there.
[[nodiscard]] bool wouldBeSeen(const Brush& b)
{
    qmodel_t* m = cl.worldmodel;
    vec3_t    eye;
    geom::store(geom::vec(r_refdef.vieworg), eye);
    mleaf_t* from = Mod_PointInLeaf(eye, m);
    if (!from || from->contents == CONTENTS_SOLID)
    {
        return false;
    }
    const byte*     vis = Mod_LeafPVS(from, m);
    const glm::vec3 lo = b.origin + geom::vec(b.model->mins) - 1.f, hi = b.origin + geom::vec(b.model->maxs) + 1.f;
    for (int k = 0; k < 9; ++k)
    {
        const glm::vec3 p = k == 8 ? (lo + hi) * 0.5f
                                   : glm::vec3{(k & 1) ? hi.x : lo.x, (k & 2) ? hi.y : lo.y, (k & 4) ? hi.z : lo.z};
        vec3_t          v;
        geom::store(p, v);
        const int leaf = static_cast<int>(Mod_PointInLeaf(v, m) - m->leafs) - 1;
        if (leaf >= 0 && (vis[leaf >> 3] & (1 << (leaf & 7))) != 0)
        {
            return true;
        }
    }
    return false;
}

// The brush entities: one at rest where its cells don't have it yet (or gone) marks them, there and where it was.
void watchBrushes(const bool all)
{
    if (cls.signon != SIGNONS || !cl_entities)
    {
        return;
    }
    const int n = za::max(cl.num_entities, static_cast<int>(state.brushes.size()));
    if (static_cast<int>(state.brushes.size()) < n)
    {
        state.brushes.resize(static_cast<za::SizeT>(n));
    }
    const int share = all ? n : za::min(n, n / BRUSH_SHARE + 1);
    for (int k = 0; k < share; ++k)
    {
        state.brushAt = state.brushAt + 1 < n ? state.brushAt + 1 : 1;
        if (state.brushAt >= n)
        {
            return;
        }
        const entity_t* e  = state.brushAt < cl.num_entities ? &cl_entities[state.brushAt] : nullptr;
        Brush&          b  = state.brushes[static_cast<za::SizeT>(state.brushAt)];
        const bool      is = e && e->model && e->model->type == mod_brush && e->model != cl.worldmodel;
        if (!is)
        {
            if (b.model && wouldBeSeen(b))
            {
                markBrush(b);
                b = Brush{};
            }
            continue;
        }
        const glm::vec3 at = geom::vec(e->origin), turn = geom::vec(e->angles);
        const bool      moving = !all && b.model && (at != b.lastOrigin || turn != b.lastAngles);
        b.lastOrigin           = at;
        b.lastAngles           = turn;
        if (moving || (b.model == e->model && b.origin == at && b.angles == turn))
        {
            continue;
        }
        markBrush(b);
        b.model  = e->model;
        b.origin = at;
        b.angles = turn;
        markBrush(b);
    }
}

void watchCarves()
{
    if (!cells::take(carveCells, carveTaken))
    {
        return;
    }
    if (!carveTaken.all)
    {
        for (const za::U32 c : carveTaken.cells)
        {
            glm::vec3 lo, hi;
            cells::cellBounds(c, lo, hi);
            markBox(lo, hi);
        }
        return;
    }
    // (a load's carve, all at once: its boxes' cells, not the whole map's)
    const cells::DynIndex& boxes = cells::boxIndex();
    for (za::SizeT i = 0; i < boxes.lo.size(); ++i)
    {
        if (boxes.lo[i].x <= boxes.hi[i].x)
        {
            markBox(boxes.lo[i], boxes.hi[i]);
        }
    }
}

// Waiting cells traced until `seconds` passed (below 0: all of them).
void retrace(const double seconds)
{
    const double from = Sys_DoubleTime();
    while (!state.waiting.empty())
    {
        const za::U32 i = state.waiting.back();
        state.waiting.popBack();
        state.marked[i] = 0;
        const int  x = static_cast<int>(i) % state.stats.nx, y = static_cast<int>(i) / state.stats.nx;
        const Cell was = state.cells[i];
        const Cell c   = retraced(x, y, was);
        state.stats.retraced++;
        if (c.bottom0 != was.bottom0 || c.bottom1 != was.bottom1)
        {
            state.cells[i]  = c;
            const bool none = state.dirtyX1 < state.dirtyX0;
            state.dirtyX0   = none ? x : za::min(state.dirtyX0, x);
            state.dirtyY0   = none ? y : za::min(state.dirtyY0, y);
            state.dirtyX1   = none ? x : za::max(state.dirtyX1, x);
            state.dirtyY1   = none ? y : za::max(state.dirtyY1, y);
        }
        if (seconds >= 0.0 && Sys_DoubleTime() - from > seconds) // (a cell: up to 0.1 ms)
        {
            break;
        }
    }
    state.stats.waiting = static_cast<int>(state.waiting.size());
}

// The light at point `i` of the grid (low points first, then the high ones).
void lightPointAt(const int i)
{
    const int  half = state.lx * state.ly;
    const int  k    = i % half;
    const bool high = i >= half;
    const int  lx = k % state.lx, ly = k / state.lx;
    const int  x   = za::min(state.stats.nx - 1, (lx * state.stats.nx + state.stats.nx / 2) / state.lx);
    const int  y   = za::min(state.stats.ny - 1, (ly * state.stats.ny + state.stats.ny / 2) / state.ly);
    za::U8*    out = state.light.data() + static_cast<za::SizeT>(i) * 4;
    out[3]         = 255;
    const Cell& c = state.cells[static_cast<za::SizeT>(y) * static_cast<za::SizeT>(state.stats.nx) + static_cast<za::SizeT>(x)];
    if (c.top0 == NONE_TOP)
    {
        // (no rain in this column: its neighbours' light where they have some, so that an edge doesn't darken)
        out[0] = out[1] = out[2] = 0;
        for (int d = 0; d < 4; ++d)
        {
            const int nx = lx + (d == 0) - (d == 1), ny = ly + (d == 2) - (d == 3);
            if (nx >= 0 && ny >= 0 && nx < state.lx && ny < state.ly)
            {
                const za::U8* o = state.light.data() + static_cast<za::SizeT>((high ? half : 0) + ny * state.lx + nx) * 4;
                for (int q = 0; q < 3; ++q)
                {
                    out[q] = za::max(out[q], o[q]);
                }
            }
        }
        return;
    }
    const float  ground = heightOf(c.bottom0), top = heightOf(c.top0);
    const float  z = za::min(ground + (high ? LIGHT_HIGH : LIGHT_LOW), ground + (top - ground) * (high ? 0.9f : 0.5f));
    lightcache_t cache{};
    (void)ambient::lightPoint(columnAt(x, y, z), cache);
    for (int q = 0; q < 3; ++q)
    {
        out[q] = static_cast<za::U8>(za::clamp(lightcolor[q] * 0.5f, 0.f, 255.f)); // (255: twice Quake's full light)
    }
}

void bakeLight()
{
    const double t0 = Sys_DoubleTime();
    const float  w  = static_cast<float>(state.stats.nx) * state.stats.cell,
                 h  = static_cast<float>(state.stats.ny) * state.stats.cell;
    state.lx        = za::clamp(static_cast<int>(za::ceil(w / LIGHT_CELL)), 1, LIGHT_MOST);
    state.ly        = za::clamp(static_cast<int>(za::ceil(h / LIGHT_CELL)), 1, LIGHT_MOST);
    const int n     = state.lx * state.ly * 2;
    state.light.assign(static_cast<za::SizeT>(n) * 4, 0);
    for (int i = 0; i < n; ++i)
    {
        lightPointAt(i);
    }
    state.lightAt       = 0;
    state.lightUploaded = false;
    state.stats.lightMs = (Sys_DoubleTime() - t0) * 1000.0;
}

[[nodiscard]] const Cell* cellAt(const glm::vec3& p)
{
    if (state.cells.empty())
    {
        return nullptr;
    }
    const glm::vec2 c = (glm::vec2{p} + state.slope * p.z - state.origin) / state.stats.cell;
    const int       x = static_cast<int>(za::floor(c.x)), y = static_cast<int>(za::floor(c.y));
    if (x < 0 || y < 0 || x >= state.stats.nx || y >= state.stats.ny)
    {
        return nullptr;
    }
    return &state.cells[static_cast<za::SizeT>(y) * static_cast<za::SizeT>(state.stats.nx) + static_cast<za::SizeT>(x)];
}

void nearestTexels(const GLenum target)
{
    glTexParameteri(target, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(target, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

} // namespace

const Stats& stats()
{
    return state.stats;
}

bool ready()
{
    return !state.cells.empty() && state.model == cl.worldmodel;
}

glm::vec2 slope()
{
    return state.slope;
}

void release()
{
    if (state.tex)
    {
        GL_DeleteNativeTexture(state.tex);
    }
    if (state.lightTex)
    {
        GL_DeleteNativeTexture(state.lightTex);
    }
    state = State{};
}

void bake(const glm::vec2& slope)
{
    release();
    const qmodel_t* m = cl.worldmodel;
    if (!m || !m->nodes)
    {
        return;
    }
    const double t0 = Sys_DoubleTime();
    state.model     = m;
    state.slope     = slope;
    // The sky's faces: where rain can come from.
    glm::vec2 lo{1e30f}, hi{-1e30f};
    float     zTop = -1e30f;
    for (int i = 0; i < m->nummodelsurfaces; ++i)
    {
        const msurface_t& f = m->surfaces[m->firstmodelsurface + i];
        if (!(f.flags & SURF_DRAWSKY))
        {
            continue;
        }
        for (int k = 0; k < f.numedges; ++k)
        {
            const glm::vec3 p = edgeStart(m, f.firstedge + k);
            const glm::vec2 c = glm::vec2{p} + slope * p.z;
            lo                = glm::min(lo, c);
            hi                = glm::max(hi, c);
            zTop              = za::max(zTop, p.z);
        }
    }
    if (lo.x >= hi.x || lo.y >= hi.y)
    {
        release();
        return; // (no sky)
    }
    // (from a little over the highest sky face: the walk enters through it)
    state.zTop          = zTop + 16.f;
    state.zBottom       = m->mins[2] - 8.f;
    state.step          = za::max(0.125f, za::max(state.zTop, -state.zBottom) / 32000.f);
    float      cell     = za::clamp(vr_rain_cell.value, 2.f, 64.f);
    const auto cellsFor = [&](const float size, int& nx, int& ny)
    {
        nx = static_cast<int>(za::ceil((hi.x - lo.x) / size)) + 2;
        ny = static_cast<int>(za::ceil((hi.y - lo.y) / size)) + 2;
    };
    int nx = 0, ny = 0;
    cellsFor(cell, nx, ny);
    while (nx > SIDE_MOST || ny > SIDE_MOST || static_cast<double>(nx) * ny > CELLS_MOST)
    {
        cell *= 1.1f;
        cellsFor(cell, nx, ny);
    }
    state.origin      = lo - cell;
    state.stats.nx    = nx;
    state.stats.ny    = ny;
    state.stats.cell  = cell;
    const za::SizeT n = static_cast<za::SizeT>(nx) * static_cast<za::SizeT>(ny);
    state.cells.assign(n, Cell{});
    state.marked.assign(n, 0);
    jobs::parallelFor(columnsSite,
                      static_cast<za::SizeT>(ny),
                      4,
                      [&](const za::SizeT j0, const za::SizeT j1)
    {
        za::Vector<Leaf> leaves;
        for (int y = static_cast<int>(j0); y < static_cast<int>(j1); ++y)
        {
            for (int x = 0; x < nx; ++x)
            {
                walkColumn(leaves, x, y);
                state.cells[static_cast<za::SizeT>(y) * static_cast<za::SizeT>(nx) + static_cast<za::SizeT>(x)] = cellFrom(
                    leaves);
            }
        }
    });
    for (const Cell& c : state.cells)
    {
        state.stats.open += c.top0 != NONE_TOP ? 1 : 0;
    }
    // (what is carved already: its boxes' cells traced again; what else changed before now is in the walk or the list)
    (void)cells::take(carveCells, carveTaken);
    const cells::DynIndex& boxes = cells::boxIndex();
    for (za::SizeT i = 0; i < boxes.lo.size(); ++i)
    {
        if (boxes.lo[i].x <= boxes.hi[i].x)
        {
            markBox(boxes.lo[i], boxes.hi[i]);
        }
    }
    state.stats.bakeMs = (Sys_DoubleTime() - t0) * 1000.0;
    bakeLight();
}

void frame()
{
    if (!ready())
    {
        return;
    }
    QVR_PROFILE("rain map");
    const double t0 = Sys_DoubleTime();
    watchCarves();
    const double t1 = Sys_DoubleTime();
    watchBrushes(false);
    const double t2 = Sys_DoubleTime();
    if (!state.waiting.empty())
    {
        retrace(static_cast<double>(za::clamp(vr_rain_budget.value, 0.02f, 10.f)) * 0.001);
    }
    const double t3 = Sys_DoubleTime();
    const int    n  = state.lx * state.ly * 2;
    for (int k = 0; k < LIGHT_AGAIN && n > 0; ++k)
    {
        state.lightAt = (state.lightAt + 1) % n;
        lightPointAt(state.lightAt);
    }
    if (n > 0 && state.lightAt < LIGHT_AGAIN)
    {
        state.lightUploaded = false; // (once round the grid: sent again, a few KB)
    }
    state.stats.frameMs = (Sys_DoubleTime() - t0) * 1000.0;
    state.stats.slowFrames += state.stats.frameMs > 1.0 ? 1 : 0;
    if (state.stats.frameMs > state.stats.worstMs)
    {
        state.stats.worstMs      = state.stats.frameMs;
        state.stats.worstPart[0] = (t1 - t0) * 1000.0;
        state.stats.worstPart[1] = (t2 - t1) * 1000.0;
        state.stats.worstPart[2] = (t3 - t2) * 1000.0;
    }
}

void finish()
{
    if (!ready())
    {
        return;
    }
    watchCarves();
    watchBrushes(true);
    retrace(-1.0);
}

bool fallAt(const glm::vec3& p, Fall& out)
{
    const Cell* c = cellAt(p);
    if (!c || c->top0 == NONE_TOP)
    {
        return false;
    }
    const bool    second = c->top1 != NONE_TOP && p.z < heightOf(c->bottom0) - 1.f && p.z < heightOf(c->top1);
    const za::I16 b      = second ? c->bottom1 : c->bottom0;
    out.top              = heightOf(second ? c->top1 : c->top0);
    out.bottom           = heightOf(static_cast<za::I16>(b & ~1));
    out.liquid           = (b & 1) != 0;
    return true;
}

bool rainsAt(const glm::vec3& p)
{
    Fall f;
    return fallAt(p, f) && p.z >= f.bottom && p.z <= f.top;
}

bool roofAbove(const glm::vec3& p, const float reach, glm::vec3& at)
{
    Fall f;
    if (!fallAt(p, f) || p.z >= f.bottom || f.bottom - p.z > reach)
    {
        return false;
    }
    at = glm::vec3{glm::vec2{p} - state.slope * (f.bottom - p.z), f.bottom};
    return true;
}

glm::vec3 skyLight()
{
    glm::vec3   sum{0.f};
    const int   n     = state.lx * state.ly;
    const auto* light = reinterpret_cast<const za::U8*>(state.light.data());
    if (n <= 0 || state.light.size() == 0)
    {
        return sum;
    }
    for (int i = n; i < n * 2; ++i) // (the high points: the second half)
    {
        sum += glm::vec3{light[i * 4], light[i * 4 + 1], light[i * 4 + 2]};
    }
    return sum * (2.f / 255.f / static_cast<float>(n));
}

glm::vec3 cellMiddle(const glm::vec3& p)
{
    const float     cell = state.stats.cell;
    const glm::vec2 c    = glm::vec2{p} + state.slope * p.z - state.origin;
    const glm::vec2 m    = (glm::floor(c / cell) + 0.5f) * cell + state.origin - state.slope * p.z;
    return glm::vec3{m, p.z};
}

bool bind(Binding& out)
{
    if (!ready())
    {
        return false;
    }
    const int nx = state.stats.nx, ny = state.stats.ny;
    if (!state.tex)
    {
        glGenTextures(1, &state.tex);
    }
    GL_BindNative(GL_TEXTURE0 + QVR_WET_UNIT, GL_TEXTURE_2D, state.tex);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    if (!state.uploaded)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16I, nx, ny, 0, GL_RGBA_INTEGER, GL_SHORT, state.cells.data());
        nearestTexels(GL_TEXTURE_2D);
        GL_ObjectLabelFunc(GL_TEXTURE, state.tex, -1, "vr rain map");
        state.uploaded = true;
        state.dirtyX1  = state.dirtyX0 - 1;
    }
    else if (state.dirtyX1 >= state.dirtyX0)
    {
        const int w = state.dirtyX1 - state.dirtyX0 + 1, h = state.dirtyY1 - state.dirtyY0 + 1;
        state.rows.resize(static_cast<za::SizeT>(w) * static_cast<za::SizeT>(h));
        for (int y = 0; y < h; ++y)
        {
            for (int x = 0; x < w; ++x)
            {
                state.rows[static_cast<za::SizeT>(y * w + x)] = state.cells[static_cast<za::SizeT>(
                    (state.dirtyY0 + y) * nx + state.dirtyX0 + x)];
            }
        }
        glTexSubImage2D(GL_TEXTURE_2D, 0, state.dirtyX0, state.dirtyY0, w, h, GL_RGBA_INTEGER, GL_SHORT, state.rows.data());
        state.dirtyX1 = state.dirtyX0 - 1;
    }
    const bool first = !state.lightTex;
    if (first)
    {
        glGenTextures(1, &state.lightTex);
    }
    GL_BindNative(GL_TEXTURE6, GL_TEXTURE_2D, state.lightTex);
    if (first)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, state.lx, state.ly * 2, 0, GL_RGBA, GL_UNSIGNED_BYTE, state.light.data());
        nearestTexels(GL_TEXTURE_2D);
        GL_ObjectLabelFunc(GL_TEXTURE, state.lightTex, -1, "vr rain light");
    }
    else if (!state.lightUploaded)
    {
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, state.lx, state.ly * 2, GL_RGBA, GL_UNSIGNED_BYTE, state.light.data());
    }
    state.lightUploaded = true;
    out.map             = glm::vec4{state.origin, 1.f / state.stats.cell, state.step};
    out.dims            = glm::vec4{static_cast<float>(nx),
                                    static_cast<float>(ny),
                                    static_cast<float>(state.lx),
                                    static_cast<float>(state.ly)};
    return true;
}

} // namespace qvr::rainmap
