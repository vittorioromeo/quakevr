// vr_rainmap.cpp -- where the rain falls (vr_rainmap.hpp).

#include "console.h"
#include "vr_rainmap.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>

#include <stdio.h>
#include <stdlib.h>

#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "render.h"
#include "sys.h"

#include "tunables/vr_tunables_rain.hpp"
#include "vr_ambient.hpp"
#include "vr_brushes.hpp"
#include "vr_carve_budget.hpp"
#include "vr_engine_render.hpp"
#include "vr_geom.hpp"
#include "vr_geomod_net.hpp"
#include "vr_jobs.hpp"
#include "vr_mem.hpp"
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
constexpr int    SIDE_MOST   = 2048;
constexpr float  LIGHT_CELL  = 48.f; // units between the light's points
constexpr int    LIGHT_MOST  = 80;   // ... at most this many a side
constexpr float  LIGHT_LOW   = 24.f; // above the ground
constexpr float  LIGHT_HIGH  = 160.f;
constexpr int    LIGHT_AGAIN = 6;           // points read again a frame
constexpr double LIGHT_FRAME = 0.001;       // seconds a frame for the light's points, when the job was late
constexpr float  GAP         = 1.f;         // units: a stretch of rain shorter than this is none
constexpr int    TILES[]     = {64, 16, 4}; // the bake's tiles, cells a side, each cut from the one before
constexpr float  TILE_SPARE  = 0.1f; // units a tile's box is looked at larger: no column's rounding falls outside it
constexpr float  FALL_SPARE  = 3.f;  // units over and under a cell's rain a change may still be of account to it
constexpr int    BRUSH_SHARE = 8;    // the brush entities looked at in this many frames
constexpr int    NONE_TOP    = -32768;
constexpr int    NONE_BOTTOM = 32766;
constexpr int    NO_HEIGHT   = 32767; // a Reach's: none is rained on at any height (low), some never is (high)
constexpr float  FLOOR_READS = 31.4f; // units from a place to the cells WetReach reads, each way: its noise's (at most
constexpr float  WALL_READS  = 33.2f; // 17.5 each way, turned along the face) and 12 beside; a floor's normal z > 0.7
constexpr float  WET_BESIDE  = 12.f;
#ifdef __ANDROID__
constexpr bool WET_LOOK = false; // (the Quest world shader has no wet look)
#else
constexpr bool WET_LOOK = true;
#endif

struct Cell
{
    za::I16 top0{NONE_TOP}, bottom0{NONE_BOTTOM}, top1{NONE_TOP}, bottom1{NONE_BOTTOM};
};

// What the wet ground's shader (WetReach in shaders/world/world.frag) can find in any cell it looks at from a place in this one, in
// height steps: below `low` none is rained on, from `high` on every one is. `high` is kept negative (widening is a min).
struct Reach
{
    za::I16 low{NO_HEIGHT}, high{-NO_HEIGHT};         // from a floor
    za::I16 wallLow{NO_HEIGHT}, wallHigh{-NO_HEIGHT}; // from any other face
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
    const qmodel_t*  model{nullptr};
    glm::vec2        slope{0.f};
    glm::vec2        origin{0.f}; // the map's corner (p.xy + slope * p.z)
    float            step{0.25f}; // units a height step
    float            zTop{0.f}, zBottom{0.f};
    Stats            stats;
    za::Vector<Cell> cells;
    za::Vector<za::I16> boughTops; // per cell: the height of the bough that stops its rain (NONE_TOP: none); empty: no boughs
    za::Vector<Reach>   reach;                       // per cell (empty: no wet look in this build)
    int                 floorCells{0}, wallCells{0}; // ... how many cells each way it covers
    za::Vector<za::U32> waiting;
    za::Vector<za::U8>  marked; // per cell: in `waiting`
    za::Vector<Brush>   brushes;
    int                 brushAt{0};
    // The light's points: lx x ly, low then high.
    int                lx{0}, ly{0};
    za::Vector<za::U8> light; // rgba
    glm::vec3          skyLight{0.f};
    int                lightAt{0};
    qvk_image          tex{}, lightTex{};
    Binding            binding{};
    bool               lightUploaded{false};
    int                lit{0};      // the light's points read so far
    bool               made{false}; // the cells and their light are there
    jobs::Future<void> job;         // making the cells: until it is taken in, all of the above is the job's
    int                dirtyX0{0}, dirtyY0{0}, dirtyX1{-1}, dirtyY1{-1}; // cells to send to the GPU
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

[[nodiscard]] bool anySkyFace(const qmodel_t* m, const mnode_t* node)
{
    for (unsigned s = 0; s < node->numsurfaces; ++s)
    {
        if (m->surfaces[node->firstsurface + s].flags & SURF_DRAWSKY)
        {
            return true;
        }
    }
    return false;
}

// The world's tree as the walks read it: the model's own nodes...
struct WorldTree
{
    using Ref = const mnode_t*;
    [[nodiscard]] static int contents(const Ref r)
    {
        return r->contents;
    } // (below 0: a leaf)
    [[nodiscard]] static glm::vec3 normal(const Ref r)
    {
        return geom::vec(r->plane->normal);
    }
    [[nodiscard]] static float dist(const Ref r)
    {
        return r->plane->dist;
    }
    [[nodiscard]] static Ref child(const Ref r, const int side)
    {
        return r->children[side];
    }
    [[nodiscard]] static const mnode_t* node(const Ref r)
    {
        return r;
    }
};

// ... or a tile's: only the nodes that part its columns.
struct Split
{
    glm::vec3      normal{0.f};
    float          dist{0.f};
    int            child[2]{CONTENTS_SOLID, CONTENTS_SOLID}; // a split, or (below 0) a leaf's contents
    const mnode_t* node{nullptr};
};

struct TileTree
{
    using Ref = int;
    za::Vector<Split>    splits;
    bool                 level{false}; // every split level and without sky: all columns fall the same
    Ref                  root{CONTENTS_SOLID};
    [[nodiscard]] Split& at(const Ref r)
    {
        return splits[static_cast<za::SizeT>(r)];
    }
    const Split& at(const Ref r) const
    {
        return splits[static_cast<za::SizeT>(r)];
    }
    [[nodiscard]] static int contents(const Ref r)
    {
        return r < 0 ? r : 0;
    }
    [[nodiscard]] glm::vec3 normal(const Ref r) const
    {
        return at(r).normal;
    }
    [[nodiscard]] float dist(const Ref r) const
    {
        return at(r).dist;
    }
    [[nodiscard]] Ref child(const Ref r, const int side) const
    {
        return at(r).child[side];
    }
    [[nodiscard]] const mnode_t* node(const Ref r) const
    {
        return at(r).node;
    }
};

// The leaves along a + d t, t0..t1, in order (as the sun volume's walk: each column its own).
template <class Tree>
void walk(za::Vector<Leaf>&        out,
          const qmodel_t*          m,
          const Tree&              tree,
          const typename Tree::Ref at,
          const glm::vec3&         a,
          const glm::vec3&         d,
          const float              t0,
          const float              t1,
          const mnode_t*           enter)
{
    const int contents = tree.contents(at);
    if (contents < 0)
    {
        if (t1 > t0)
        {
            const bool fromSolid = !out.empty() && out.back().contents == CONTENTS_SOLID;
            const bool sky       = contents != CONTENTS_SOLID && fromSolid && enter && skyFaceAt(m, enter, a + d * t0);
            out.pushBack(Leaf{t0, t1, contents, sky});
        }
        return;
    }
    const glm::vec3 n  = tree.normal(at);
    const float     d0 = glm::dot(n, a + d * t0) - tree.dist(at);
    const float     d1 = glm::dot(n, a + d * t1) - tree.dist(at);
    if (d0 >= 0.f && d1 >= 0.f)
    {
        walk(out, m, tree, tree.child(at, 0), a, d, t0, t1, enter);
        return;
    }
    if (d0 < 0.f && d1 < 0.f)
    {
        walk(out, m, tree, tree.child(at, 1), a, d, t0, t1, enter);
        return;
    }
    const float tm   = t0 + (t1 - t0) * (d0 / (d0 - d1));
    const int   side = d0 < 0.f ? 1 : 0;
    walk(out, m, tree, tree.child(at, side), a, d, t0, tm, enter);
    walk(out, m, tree, tree.child(at, side ^ 1), a, d, tm, t1, tree.node(at));
}

// A tile of columns: `a` its middle's start, `half` how far its outermost columns are from it.
struct Tile
{
    glm::vec3 a, d;
    glm::vec2 half;
};

// What of `tree` the tile's columns can meet between t0 and t1, into `out`: a plane with all of them on one side is
// left out, as each column's walk would pass it by. The columns come out of it just as of the whole tree.
template <class Tree>
[[nodiscard]] int prune(TileTree& out, const Tree& tree, typename Tree::Ref at, const Tile& tile, const float t0, const float t1)
{
    while (tree.contents(at) >= 0)
    {
        const glm::vec3 n     = tree.normal(at);
        const float     from  = glm::dot(n, tile.a) - tree.dist(at);
        const float     slope = glm::dot(n, tile.d);
        const float     half  = za::fabs(n.x) * tile.half.x + za::fabs(n.y) * tile.half.y + TILE_SPARE;
        const float     e0 = from + slope * t0, e1 = from + slope * t1;
        if (za::min(e0, e1) - half >= 0.f)
        {
            at = tree.child(at, 0);
            continue;
        }
        if (za::max(e0, e1) + half < 0.f)
        {
            at = tree.child(at, 1);
            continue;
        }
        // (the stretch on each side: in front from + slope t > -half, behind < half)
        float f0 = t0, f1 = t1, b0 = t0, b1 = t1;
        if (slope > 0.f)
        {
            f0 = za::max(t0, (-half - from) / slope);
            b1 = za::min(t1, (half - from) / slope);
        }
        else if (slope < 0.f)
        {
            f1 = za::min(t1, (-half - from) / slope);
            b0 = za::max(t0, (half - from) / slope);
        }
        const int s = static_cast<int>(out.splits.size());
        out.splits.pushBack(Split{n, tree.dist(at), {CONTENTS_SOLID, CONTENTS_SOLID}, tree.node(at)});
        const int front = prune(out, tree, tree.child(at, 0), tile, f0, f1);
        const int back  = prune(out, tree, tree.child(at, 1), tile, b0, b1);
        if (front < 0 && front == back) // (the same on both sides: no split)
        {
            out.splits.resize(static_cast<za::SizeT>(s));
            return front;
        }
        out.at(s).child[0] = front;
        out.at(s).child[1] = back;
        return s;
    }
    return tree.contents(at);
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

template <class Tree>
void walkColumn(za::Vector<Leaf>&        leaves,
                const Tree&              tree,
                const typename Tree::Ref root,
                const int                x,
                const int                y,
                const float              zFrom,
                const float              zTo)
{
    leaves.clear();
    walk(leaves,
         state.model,
         tree,
         root,
         columnAt(x, y, state.zTop),
         glm::vec3{state.slope, -1.f},
         state.zTop - zFrom,
         state.zTop - zTo,
         nullptr);
}

// ... from top to bottom.
template <class Tree>
void walkColumn(za::Vector<Leaf>& leaves, const Tree& tree, const typename Tree::Ref root, const int x, const int y)
{
    walkColumn(leaves, tree, root, x, y, state.zTop, state.zBottom);
}

[[nodiscard]] za::SizeT indexOf(const int x, const int y)
{
    return static_cast<za::SizeT>(y) * static_cast<za::SizeT>(state.stats.nx) + static_cast<za::SizeT>(x);
}

// One worker's trees, a size of tile each, and its column.
struct Trees
{
    TileTree         of[sizeof(TILES) / sizeof(TILES[0])];
    za::Vector<Leaf> leaves;
};

// The cells of the tile at (x0, y0), of TILES[level]: its part of `tree`, then its smaller tiles or its columns.
template <class Tree>
void bakeTile(za::Vector<Cell>&        out,
              Trees&                   trees,
              const int                level,
              const Tree&              tree,
              const typename Tree::Ref root,
              const int                x0,
              const int                y0)
{
    const int   x1 = za::min(x0 + TILES[level], state.stats.nx), y1 = za::min(y0 + TILES[level], state.stats.ny);
    const float cell = state.stats.cell;
    Tile        tile;
    const glm::vec2 c = state.origin + glm::vec2{static_cast<float>(x0 + x1), static_cast<float>(y0 + y1)} * 0.5f * cell;
    tile.a         = glm::vec3{c - state.slope * state.zTop, state.zTop};
    tile.d         = glm::vec3{state.slope, -1.f};
    tile.half      = glm::vec2{static_cast<float>(x1 - x0 - 1), static_cast<float>(y1 - y0 - 1)} * 0.5f * cell;
    TileTree& mine = trees.of[level];
    mine.splits.clear();
    mine.root  = prune(mine, tree, root, tile, 0.f, state.zTop - state.zBottom);
    mine.level = true;
    for (const Split& s : mine.splits)
    {
        mine.level = mine.level && s.normal.x == 0.f && s.normal.y == 0.f && !anySkyFace(state.model, s.node);
    }
    if (mine.level)
    {
        walkColumn(trees.leaves, mine, mine.root, x0, y0);
        const Cell all = cellFrom(trees.leaves);
        for (int y = y0; y < y1; ++y)
        {
            for (int x = x0; x < x1; ++x)
            {
                out[indexOf(x, y)] = all;
            }
        }
        return;
    }
    if (level + 1 < static_cast<int>(sizeof(TILES) / sizeof(TILES[0])))
    {
        const int step = TILES[level + 1];
        for (int y = y0; y < y1; y += step)
        {
            for (int x = x0; x < x1; x += step)
            {
                bakeTile(out, trees, level + 1, mine, mine.root, x, y);
            }
        }
        return;
    }
    for (int y = y0; y < y1; ++y)
    {
        for (int x = x0; x < x1; ++x)
        {
            walkColumn(trees.leaves, mine, mine.root, x, y);
            out[indexOf(x, y)] = cellFrom(trees.leaves);
        }
    }
}

void bakeColumns(za::Vector<Cell>& out)
{
    const int tx = (state.stats.nx + TILES[0] - 1) / TILES[0], ty = (state.stats.ny + TILES[0] - 1) / TILES[0];
    jobs::parallelFor(columnsSite,
                      static_cast<za::SizeT>(tx) * static_cast<za::SizeT>(ty),
                      2,
                      [&](const za::SizeT from, const za::SizeT to)
    {
        Trees trees;
        for (int i = static_cast<int>(from); i < static_cast<int>(to); ++i)
        {
            bakeTile(out, trees, 0, WorldTree{}, state.model->nodes, i % tx * TILES[0], i / tx * TILES[0]);
        }
    });
}

// ---- The boughs: a cut-out face of a func_illusionary (a pine's needles) is no solid, so no trace stops at it. Its
// cells' rain stops there but for a share of them (vr_rain_boughs), other ones at each bough: the deeper under a tree,
// the fewer drops come through.
[[nodiscard]] bool passes(const int x, const int y, const int face, const float share)
{
    za::U32 h = static_cast<za::U32>(x) * 0x8da6b343u ^ static_cast<za::U32>(y) * 0xd8163841u ^
                static_cast<za::U32>(face) * 0xcb1ab31fu;
    h         = (h ^ (h >> 15)) * 0x2c1b3c6du;
    h         = (h ^ (h >> 12)) * 0x297a2d39u;
    h ^= h >> 15;
    return static_cast<float>(h >> 8) * (1.f / 16777216.f) < share;
}

void boughFace(const msurface_t& f, const int face, const glm::vec3& origin, const float share)
{
    const glm::vec3 n    = geom::vec(f.plane->normal) * ((f.flags & SURF_PLANEBACK) ? -1.f : 1.f);
    const float     down = n.z - glm::dot(glm::vec2{n}, state.slope);
    if (down <= 0.05f || f.numedges < 3 || f.numedges > 32) // (an underside, or along the rain)
    {
        return;
    }
    const float cell = state.stats.cell;
    glm::vec2   c[32], lo{1e30f}, hi{-1e30f};
    for (int k = 0; k < f.numedges; ++k)
    {
        const glm::vec3 p = edgeStart(state.model, f.firstedge + k) + origin;
        c[k]              = (glm::vec2{p} + state.slope * p.z - state.origin) / cell - 0.5f; // (a cell's middle: whole)
        lo                = glm::min(lo, c[k]);
        hi                = glm::max(hi, c[k]);
    }
    const float dist = glm::dot(n, edgeStart(state.model, f.firstedge) + origin);
    const int   x0 = za::max(0, static_cast<int>(za::ceil(lo.x))), y0 = za::max(0, static_cast<int>(za::ceil(lo.y)));
    const int   x1 = za::min(state.stats.nx - 1, static_cast<int>(za::floor(hi.x)));
    const int   y1 = za::min(state.stats.ny - 1, static_cast<int>(za::floor(hi.y)));
    for (int y = y0; y <= y1; ++y)
    {
        for (int x = x0; x <= x1; ++x)
        {
            const glm::vec2 p{static_cast<float>(x), static_cast<float>(y)};
            bool            left = false, right = false;
            for (int k = 0; k < f.numedges; ++k)
            {
                const glm::vec2 e = c[(k + 1) % f.numedges] - c[k], q = p - c[k];
                const float     side = e.x * q.y - e.y * q.x;
                left                 = left || side > 0.f;
                right                = right || side < 0.f;
            }
            if ((left && right) || passes(x, y, face, share))
            {
                continue;
            }
            // (the column's place on the face: n . (c - slope z, z) = dist)
            const glm::vec2 at = state.origin + (p + 0.5f) * cell;
            const za::I16   z  = bottomOf((dist - glm::dot(glm::vec2{n}, at)) / down, false);
            za::I16&        is = state.boughTops[indexOf(x, y)];
            is                 = za::max(is, z);
        }
    }
}

void findBoughs()
{
    const float share = za::clamp(vr_rain_boughs.value, 0.f, 1.f);
    const char* data  = state.model->entities;
    if (share >= 1.f || !data)
    {
        return;
    }
    while ((data = COM_Parse(data)) && com_token[0] == '{')
    {
        bool      is  = false;
        int       sub = 0;
        glm::vec3 origin{0.f};
        while ((data = COM_Parse(data)) && com_token[0] != '}')
        {
            char key[64];
            q_strlcpy(key, com_token, sizeof(key));
            if (!(data = COM_Parse(data)))
            {
                return;
            }
            if (!ZA_STRCMP(key, "classname"))
            {
                is = !ZA_STRCMP(com_token, "func_illusionary");
            }
            else if (!ZA_STRCMP(key, "model") && com_token[0] == '*')
            {
                sub = atoi(com_token + 1);
            }
            else if (!ZA_STRCMP(key, "origin"))
            {
                sscanf(com_token, "%f %f %f", &origin.x, &origin.y, &origin.z);
            }
        }
        if (!data)
        {
            return;
        }
        if (!is || sub <= 0 || sub >= state.model->numsubmodels)
        {
            continue;
        }
        const dmodel_t& m = state.model->submodels[sub];
        for (int i = m.firstface; i < m.firstface + m.numfaces; ++i)
        {
            const msurface_t& f = state.model->surfaces[i];
            if (!(f.flags & SURF_DRAWFENCE))
            {
                continue;
            }
            if (state.boughTops.empty())
            {
                state.boughTops.assign(state.cells.size(), static_cast<za::I16>(NONE_TOP));
            }
            boughFace(f, i, origin, share);
        }
    }
}

// The cell's rain stopped at its bough, when that is in its first stretch.
[[nodiscard]] Cell underBough(Cell c, const za::SizeT i)
{
    if (!state.boughTops.empty() && c.top0 != NONE_TOP && state.boughTops[i] > c.bottom0 && state.boughTops[i] < c.top0)
    {
        c.bottom0 = state.boughTops[i];
    }
    return c;
}

// A cell's stretches again, from their tops: the world as it is now (the carve, the brush entities).
[[nodiscard]] Cell retraced(const int x, const int y, Cell c)
{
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
        // The first liquid over where it stopped (no trace stops at one).
        walkColumn(state.leaves, WorldTree{}, state.model->nodes, x, y, z, stop);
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
    return underBough(c, indexOf(x, y));
}

void mark(const za::U32 i)
{
    if (!state.marked[i] && state.cells[i].top0 != NONE_TOP)
    {
        state.marked[i] = 1;
        state.waiting.pushBack(i);
    }
}

// Whether a change between the heights lo and hi can change the cell: its rain falls, starts or ends there. Under what
// stops the rain (a hole in a room's walls, its roof whole) no change can.
[[nodiscard]] bool fallsIn(const Cell& c, const float lo, const float hi)
{
    const auto in = [&](const za::I16 top, const za::I16 bottom)
    { return top != NONE_TOP && hi + FALL_SPARE >= heightOf(bottom) && lo - FALL_SPARE <= heightOf(top); };
    return in(c.top0, c.bottom0) || in(c.top1, c.bottom1);
}

// Every cell whose column meets the box lo..hi with its rain.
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
            const auto i = static_cast<za::U32>(y * state.stats.nx + x);
            if (fallsIn(state.cells[i], lo.z, hi.z))
            {
                mark(i);
            }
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
    const int  share  = all ? n : za::min(n, n / BRUSH_SHARE + 1);
    const bool pieces = geomodnet::worldTraceMeetsPieces();
    for (int k = 0; k < share; ++k)
    {
        state.brushAt = state.brushAt + 1 < n ? state.brushAt + 1 : 1;
        if (state.brushAt >= n)
        {
            return;
        }
        const entity_t* e = state.brushAt < cl.num_entities ? &cl_entities[state.brushAt] : nullptr;
        Brush&          b = state.brushes[static_cast<za::SizeT>(state.brushAt)];
        // (a group's entity is the carved world's pieces: the carve's own changes tell of them, watchCarves)
        const bool is = e && e->model && e->model->type == mod_brush && e->model != cl.worldmodel &&
                        !(pieces && brushes::isGroup(e->model));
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
        for (za::SizeT k = 0; k + 1 < carveTaken.boxes.size(); k += 2)
        {
            markBox(carveTaken.boxes[k], carveTaken.boxes[k + 1]);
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

// A cell's own (nothing but itself looked at).
[[nodiscard]] Reach reachOf(const Cell& c)
{
    if (c.top0 == NONE_TOP)
    {
        return {};
    }
    const int  low1 = c.top1 != NONE_TOP ? c.bottom1 & ~1 : NO_HEIGHT;
    const auto low = static_cast<za::I16>(za::min(c.bottom0 & ~1, low1)), high = static_cast<za::I16>(-c.bottom0);
    return {low, high, low, high};
}

// Each of w x h pairs becomes the least of those up to r columns and rows away.
void spread(za::Vector<za::I16>& a, const int w, const int h, const int r)
{
    if (r == 0)
    {
        return;
    }
    const auto least = [](za::I16* to, const za::I16* from, const int n)
    {
        for (int i = 0; i < n; ++i)
        {
            to[i] = za::min(to[i], from[i]);
        }
    };
    za::Vector<za::I16> was = a;
    for (int y = 0; y < h; ++y)
    {
        za::I16*       to   = a.data() + static_cast<za::SizeT>(y) * static_cast<za::SizeT>(w) * 2;
        const za::I16* from = was.data() + static_cast<za::SizeT>(y) * static_cast<za::SizeT>(w) * 2;
        for (int k = 1; k <= za::min(r, w - 1); ++k)
        {
            least(to, from + k * 2, (w - k) * 2);
            least(to + k * 2, from, (w - k) * 2);
        }
    }
    was = a;
    for (int y = 0; y < h; ++y)
    {
        za::I16* to = a.data() + static_cast<za::SizeT>(y) * static_cast<za::SizeT>(w) * 2;
        for (int k = za::max(y - r, 0); k <= za::min(y + r, h - 1); ++k)
        {
            if (k == y)
            {
                continue;
            }
            least(to, was.data() + static_cast<za::SizeT>(k) * static_cast<za::SizeT>(w) * 2, w * 2);
        }
    }
}

// Every cell's reach, the map with a border of cells none rained on.
void makeReach()
{
    const int           nx = state.stats.nx, ny = state.stats.ny, b = state.wallCells;
    const int           w = nx + b * 2, h = ny + b * 2;
    za::Vector<za::I16> pairs;
    pairs.resize(static_cast<za::SizeT>(w) * static_cast<za::SizeT>(h) * 2);
    const auto pairAt = [&](const int x, const int y) { return static_cast<za::SizeT>((y + b) * w + x + b) * 2; };
    for (int y = -b; y < ny + b; ++y)
    {
        for (int x = -b; x < nx + b; ++x)
        {
            const bool  in          = x >= 0 && y >= 0 && x < nx && y < ny;
            const Reach r           = in ? reachOf(state.cells[static_cast<za::SizeT>(y * nx + x)]) : Reach{};
            pairs[pairAt(x, y)]     = r.low;
            pairs[pairAt(x, y) + 1] = r.high;
        }
    }
    state.reach.resize(state.cells.size());
    for (int wall = 0; wall < 2; ++wall)
    {
        spread(pairs, w, h, wall ? state.wallCells - state.floorCells : state.floorCells);
        for (int y = 0; y < ny; ++y)
        {
            for (int x = 0; x < nx; ++x)
            {
                Reach& r                     = state.reach[static_cast<za::SizeT>(y * nx + x)];
                (wall ? r.wallLow : r.low)   = pairs[pairAt(x, y)];
                (wall ? r.wallHigh : r.high) = pairs[pairAt(x, y) + 1];
            }
        }
    }
}

// Cell x, y has changed: the cells that look at it take the new heights in (the old ones stay in: never wrong, the
// shader only looks closer there).
void widenReach(const int x, const int y, const Cell& c)
{
    if (state.reach.empty())
    {
        return;
    }
    const Reach own = reachOf(c);
    const int   n   = state.wallCells;
    for (int cy = za::max(y - n, 0); cy <= za::min(y + n, state.stats.ny - 1); ++cy)
    {
        for (int cx = za::max(x - n, 0); cx <= za::min(x + n, state.stats.nx - 1); ++cx)
        {
            Reach& r   = state.reach[static_cast<za::SizeT>(cy * state.stats.nx + cx)];
            r.wallLow  = za::min(r.wallLow, own.low);
            r.wallHigh = za::min(r.wallHigh, own.high);
            if (za::max(abs(cx - x), abs(cy - y)) <= state.floorCells)
            {
                r.low  = za::min(r.low, own.low);
                r.high = za::min(r.high, own.high);
            }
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
            state.cells[i] = c;
            widenReach(x, y, c);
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

// The high points' light on the whole.
void sumSkyLight()
{
    glm::vec3 sum{0.f};
    const int n = state.lx * state.ly;
    for (int i = n; i < n * 2; ++i)
    {
        const za::U8* l = state.light.data() + static_cast<za::SizeT>(i) * 4;
        sum += glm::vec3{l[0], l[1], l[2]};
    }
    state.skyLight = n > 0 ? sum * (2.f / 255.f / static_cast<float>(n)) : sum;
}

// The light's points, as many as fit in `seconds` (below 0: all of them); with the last one the map is made.
void lightSome(const double seconds)
{
    const double from = Sys_DoubleTime();
    const int    n    = state.lx * state.ly * 2;
    for (int k = 1; state.lit < n; ++k)
    {
        lightPointAt(state.lit++);
        if (seconds >= 0.0 && k % 16 == 0 && Sys_DoubleTime() - from > seconds)
        {
            break;
        }
    }
    state.stats.lightMs += (Sys_DoubleTime() - from) * 1000.0;
    if (state.lit >= n)
    {
        state.lightAt       = 0;
        state.lightUploaded = false;
        state.made          = true;
        sumSkyLight();
    }
}

// The job's part: the columns, their boughs.
void makeCells()
{
    const double t0 = Sys_DoubleTime();
    bakeColumns(state.cells);
    for (za::SizeT i = 0; i < state.cells.size(); ++i)
    {
        const Cell c = underBough(state.cells[i], i);
        state.stats.open += c.top0 != NONE_TOP ? 1 : 0;
        state.stats.boughs += c.bottom0 != state.cells[i].bottom0 ? 1 : 0;
        state.cells[i] = c;
    }
    if (WET_LOOK)
    {
        makeReach();
    }
    state.stats.bakeMs = (Sys_DoubleTime() - t0) * 1000.0;
}

// The job's cells are there: what is carved by now traced again, the light's grid laid out.
void takeIn()
{
    const double t0 = Sys_DoubleTime();
    state.job       = jobs::Future<void>{};
    // (its boxes' cells; what else changed before now is in the walk or the list)
    (void)cells::take(carveCells, carveTaken);
    const cells::DynIndex& boxes = cells::boxIndex();
    for (za::SizeT i = 0; i < boxes.lo.size(); ++i)
    {
        if (boxes.lo[i].x <= boxes.hi[i].x)
        {
            markBox(boxes.lo[i], boxes.hi[i]);
        }
    }
    const float w = static_cast<float>(state.stats.nx) * state.stats.cell,
                h = static_cast<float>(state.stats.ny) * state.stats.cell;
    state.lx      = za::clamp(static_cast<int>(za::ceil(w / LIGHT_CELL)), 1, LIGHT_MOST);
    state.ly      = za::clamp(static_cast<int>(za::ceil(h / LIGHT_CELL)), 1, LIGHT_MOST);
    state.light.assign(static_cast<za::SizeT>(state.lx * state.ly * 2) * 4, 0);
    state.lit = 0;
    state.stats.mainMs += (Sys_DoubleTime() - t0) * 1000.0;
}

// The old map's model is about to go: the job done with it, nothing of it left.
void forgetWorld()
{
    state.job = jobs::Future<void>{}; // (waits)
    state.cells.clear();
    state.model = nullptr;
    state.made  = false;
}
mem::Reset worldReset{"rain map", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &forgetWorld}; // seat-shared: a registration

[[nodiscard]] const Cell* cellAt(const glm::vec3& p)
{
    if (!state.made)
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

// A dirty rectangle, with its source stride. Reach lies in the rows past the cells.
template <typename T>
void sendBox(const za::Vector<T>& from, int x0, int y0, int x1, int y1, const int rowsDown)
{
    static_assert(sizeof(T) == 8); // RGBA16I
    const int nx      = state.stats.nx;
    x0                = za::max(x0, 0);
    y0                = za::max(y0, 0);
    x1                = za::min(x1, nx - 1);
    y1                = za::min(y1, state.stats.ny - 1);
    const auto* start = from.data() + static_cast<za::SizeT>(y0 * nx + x0);
    qvk_image_write(state.tex, 0, 0, {x0, y0 + rowsDown, x1 - x0 + 1, y1 - y0 + 1}, start, nx * static_cast<int>(sizeof(T)));
}

} // namespace

const Stats& stats()
{
    return state.stats;
}

bool ready()
{
    return state.made && state.model == cl.worldmodel;
}

glm::vec2 slope()
{
    return state.slope;
}

void release()
{
    state.job.wait();
    qvk_image_destroy(&state.tex);
    qvk_image_destroy(&state.lightTex);
    state = State{};
}

void bake(const glm::vec2& slope, const bool now)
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
    state.origin     = lo - cell;
    state.stats.nx   = nx;
    state.stats.ny   = ny;
    state.stats.cell = cell;
    // (the farthest cell WetReach reads from a place's own: one beside it, or one of the four it blends)
    const auto readsTo = [&](const float units)
    { return static_cast<int>(za::max(units / cell, (units - WET_BESIDE) / cell + 0.5f)) + 1; };
    state.floorCells  = readsTo(FLOOR_READS);
    state.wallCells   = za::max(readsTo(WALL_READS), state.floorCells);
    const za::SizeT n = static_cast<za::SizeT>(nx) * static_cast<za::SizeT>(ny);
    state.cells.assign(n, Cell{});
    state.marked.assign(n, 0);
    findBoughs();
    state.stats.mainMs = (Sys_DoubleTime() - t0) * 1000.0;
    state.job          = jobs::async([] { makeCells(); });
    if (now)
    {
        finish();
    }
}

void lightIfMade()
{
    if (state.job.ready())
    {
        takeIn();
        lightSome(-1.0);
    }
}

void frame()
{
    QVR_PROFILE("rain map");
    if (!state.made && !state.cells.empty())
    {
        // (the job wasn't done by the load's end: taken in now, its light over the next frames)
        if (state.job.valid())
        {
            if (!state.job.ready())
            {
                return;
            }
            takeIn();
        }
        lightSome(LIGHT_FRAME);
        return;
    }
    if (!ready())
    {
        return;
    }
    const double t0 = Sys_DoubleTime();
    watchCarves();
    const double t1 = Sys_DoubleTime();
    watchBrushes(false);
    const double t2 = Sys_DoubleTime();
    if (!state.waiting.empty() && !carve::tickFrame())
    {
        retrace(carve::smallShare(static_cast<double>(za::clamp(vr_rain_budget.value, 0.02f, 10.f))) * 0.001);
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
        sumSkyLight();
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
    if (!state.made && !state.cells.empty())
    {
        if (state.job.valid())
        {
            state.job.wait();
            takeIn();
        }
        lightSome(-1.0);
    }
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

bool underBoughs(const glm::vec3& p)
{
    const Cell* c = cellAt(p);
    if (!c || state.boughTops.empty() || c->top0 == NONE_TOP)
    {
        return false;
    }
    const za::I16 b = state.boughTops[static_cast<za::SizeT>(c - state.cells.data())];
    return b == c->bottom0 && p.z < heightOf(b);
}

int bakeDiffers()
{
    if (!ready())
    {
        return -1;
    }
    za::Vector<Cell> tiled, plain;
    tiled.assign(state.cells.size(), Cell{});
    plain.assign(state.cells.size(), Cell{});
    const double t0 = Sys_DoubleTime();
    bakeColumns(tiled);
    const double t1 = Sys_DoubleTime();
    jobs::parallelFor(columnsSite,
                      static_cast<za::SizeT>(state.stats.ny),
                      4,
                      [&](const za::SizeT from, const za::SizeT to)
    {
        za::Vector<Leaf> leaves;
        for (int y = static_cast<int>(from); y < static_cast<int>(to); ++y)
        {
            for (int x = 0; x < state.stats.nx; ++x)
            {
                walkColumn(leaves, WorldTree{}, state.model->nodes, x, y);
                plain[indexOf(x, y)] = cellFrom(leaves);
            }
        }
    });
    Con_Printf("rain map: the columns again: by tiles %.1f ms, one by one %.1f ms\n",
               (t1 - t0) * 1000.0,
               (Sys_DoubleTime() - t1) * 1000.0);
    int differ = 0;
    for (za::SizeT i = 0; i < plain.size(); ++i)
    {
        const Cell &a = tiled[i], &b = plain[i];
        differ += a.top0 != b.top0 || a.bottom0 != b.bottom0 || a.top1 != b.top1 || a.bottom1 != b.bottom1 ? 1 : 0;
    }
    return differ;
}

int reachWrong()
{
    if (!ready() || state.reach.empty())
    {
        return 0;
    }
    const int nx = state.stats.nx, ny = state.stats.ny, n = state.wallCells;
    int       wrong = 0;
    for (int y = 0; y < ny; ++y)
    {
        for (int x = 0; x < nx; ++x)
        {
            const Reach& r  = state.reach[static_cast<za::SizeT>(y * nx + x)];
            bool         ok = true;
            for (int cy = y - n; cy <= y + n; ++cy)
            {
                for (int cx = x - n; cx <= x + n; ++cx)
                {
                    const bool  in    = cx >= 0 && cy >= 0 && cx < nx && cy < ny;
                    const Reach c     = in ? reachOf(state.cells[static_cast<za::SizeT>(cy * nx + cx)]) : Reach{};
                    const bool  floor = za::max(abs(cx - x), abs(cy - y)) <= state.floorCells;
                    ok                = ok && r.wallLow <= c.low && r.wallHigh <= c.high &&
                                        (!floor || (r.low <= c.low && r.high <= c.high));
                }
            }
            wrong += ok ? 0 : 1;
        }
    }
    return wrong;
}

bool roofAbove(const glm::vec3& p, const float reach, glm::vec3& at)
{
    Fall f;
    if (!fallAt(p, f) || p.z >= f.bottom || f.bottom - p.z > reach || underBoughs(p))
    {
        return false;
    }
    at = glm::vec3{glm::vec2{p} - state.slope * (f.bottom - p.z), f.bottom};
    return true;
}

glm::vec3 skyLight()
{
    return state.skyLight;
}

glm::vec3 cellMiddle(const glm::vec3& p)
{
    const float     cell = state.stats.cell;
    const glm::vec2 c    = glm::vec2{p} + state.slope * p.z - state.origin;
    const glm::vec2 m    = (glm::floor(c / cell) + 0.5f) * cell + state.origin - state.slope * p.z;
    return glm::vec3{m, p.z};
}

void upload()
{
    if (!ready())
    {
        return;
    }
    const int nx = state.stats.nx, ny = state.stats.ny;
    if (!state.tex.id)
    {
        const bool           wet = !state.reach.empty();
        const qvk_image_desc desc{.name   = "vr rain map",
                                  .format = QVK_RGBA16I,
                                  .width  = nx,
                                  .height = wet ? ny * 2 : ny,
                                  .use    = QVK_IN_VERTEX};
        state.tex = qvk_image_create(&desc);
        qvk_image_write(state.tex, 0, 0, {0, 0, nx, ny}, state.cells.data(), 0);
        if (wet)
        {
            qvk_image_write(state.tex, 0, 0, {0, ny, nx, ny}, state.reach.data(), 0);
        }
        state.dirtyX1 = state.dirtyX0 - 1;
        const qvk_image_desc light{.name   = "vr rain light",
                                   .format = QVK_RGBA8,
                                   .width  = state.lx,
                                   .height = state.ly * 2,
                                   .use    = QVK_IN_VERTEX};
        state.lightTex      = qvk_image_create(&light);
        state.binding.cells = qvk_sample(state.tex, QVK_NEAREST);
        state.binding.light = qvk_sample(state.lightTex, QVK_NEAREST);
        state.binding.map   = glm::vec4{state.origin, 1.f / state.stats.cell, state.step};
        state.binding.dims  = glm::vec4{static_cast<float>(nx),
                                        static_cast<float>(ny),
                                        static_cast<float>(state.lx),
                                        static_cast<float>(state.ly)};
        state.lightUploaded = false;
    }
    else if (state.dirtyX1 >= state.dirtyX0)
    {
        sendBox(state.cells, state.dirtyX0, state.dirtyY0, state.dirtyX1, state.dirtyY1, 0);
        if (!state.reach.empty())
        {
            const int n = state.wallCells;
            sendBox(state.reach, state.dirtyX0 - n, state.dirtyY0 - n, state.dirtyX1 + n, state.dirtyY1 + n, ny);
        }
        state.dirtyX1 = state.dirtyX0 - 1;
    }
    if (!state.lightUploaded)
    {
        qvk_image_write(state.lightTex, 0, 0, {0, 0, state.lx, state.ly * 2}, state.light.data(), 0);
        state.lightUploaded = true;
    }
}

const Binding& textures()
{
    return state.binding;
}

} // namespace qvr::rainmap
