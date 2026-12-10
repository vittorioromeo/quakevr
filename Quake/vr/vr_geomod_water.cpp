// vr_geomod_water.cpp -- the carved world's floods; see vr_geomod_water.hpp.

#include "q_types.h"
#include <stdio.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "server.h"
#include "client.h"
#include "render.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "strl_fn.h"
#include "sys.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_api_render.h"
#include "vr_blastcarve.hpp"
#include "vr_brushes.hpp"
#include "vr_brushes_internal.hpp"
#include "vr_geomod.hpp"
#include "vr_hull.hpp"
#include "vr_mem.hpp"
#include "vr_physics.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace.hpp"
#include "vr_geomod_water.hpp"

namespace qvr::geomodwater
{
namespace
{

using brushes::detail::Winding;

constexpr double cell        = 8.0;   // the grid's cell (units)
constexpr double riseSeconds = 0.8;   // a new flood's rise from its lowest cell to the surface
constexpr double fxEvery     = 0.2;   // its splashes and sloshes at the breach while it rises (seconds apart)
constexpr int    maxCells    = 40000; // the most cells flooded (a flood past it stops there: 20M cubic units)
constexpr double below       = 0.05;  // the surface's outline taken this far under it

// A liquid met: its kind, surface height and look (one a kind and height: two pools at one height share it).
struct Source
{
    int        contents = CONTENTS_WATER;
    double     level    = 0.0;
    texture_t* tex      = nullptr;
    float      vecs[2][4]{};
};

// The flood's part a working out added: it rises from zStart (its lowest cell's bottom) to the level.
struct Rise
{
    double     t0 = 0.0, zStart = 0.0, level = 0.0;
    glm::dvec3 breach{0.0}; // its cells' middle that met the liquid, at the surface
    int        source  = 0;
    bool       settled = false;
    double     fxNext  = 0.0;
    int        fxCount = 0;
};

struct Cell
{
    za::U16 source = 0;
    za::U16 rise   = 0;
};

// A surface's model: the polygons of one rise, both ways up, in one runtime brush slot.
struct FloodModel
{
    brushes::detail::Built built;
    qmodel_t               mod{};
    entity_t               ent{};
    int                    slot = -1;
    int                    rise = 0;
    za::U32                epoch{0};
    bool                   uploaded{false};
};

// A world piece (a promoted brush's part, vr_geomod.cpp) as the cells' test meets it.
struct Piece
{
    glm::dvec3             lo{0.0}, hi{0.0};
    za::Vector<glm::dvec4> planes; // outward normal, distance
};
struct PieceBounds
{
    za::U32    rev = 0;
    bool       ok  = false;
    glm::dvec3 lo{0.0}, hi{0.0};
};

struct Surface
{
    Winding w;
    int     rise = 0;
};

struct State
{
    const qmodel_t*                                world   = nullptr;
    unsigned                                       version = 0;
    za::U32                                        serial  = 0;
    int                                            boxes   = 0;
    ankerl::unordered_dense::map<za::U64, Cell>    cells;
    glm::dvec3                                     lo{0.0}, hi{0.0}; // the flooded cells' bounds
    za::Vector<Source>                             sources;
    za::Vector<Rise>                               rises;
    za::Vector<Surface>                            surfaces;
    za::Vector<za::UniquePtr<FloodModel>>          models;
    ankerl::unordered_dense::map<int, PieceBounds> pieceBounds; // a world piece's bounds by its id (its revision's)
    za::Vector<unsigned>                           flatLight;   // a slot's lightmap: the light straight on
    bool                                           modelsStale = false;
    bool                                           settle      = false;
    Stats                                          st;
};
State state; // seat-shared: the carved world's floods (one world: the server's, or a remote client's replica)

void dropModels()
{
    for (const za::UniquePtr<FloodModel>& m : state.models)
    {
        if (m->slot >= 0 && m->epoch == brushes::slotEpoch())
        {
            R_RuntimeBrushUpload(m->slot, nullptr, 0, nullptr, 0, nullptr, 0);
            brushes::freeRenderSlot(m->slot);
        }
    }
    state.models.clear();
}

void reset()
{
    dropModels();
    state.cells.clear();
    state.sources.clear();
    state.rises.clear();
    state.surfaces.clear();
    state.pieceBounds.clear();
    state.world   = nullptr;
    state.version = 0;
    state.serial  = 0;
    state.boxes   = 0;
    state.st      = Stats{};
}
mem::Reset serverWorldReset{"geomodwater", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &reset}; // seat-shared: a registration
mem::Reset clientStateReset{"geomodwater replica",
                            mem::ResetEvent::ClientState,
                            mem::ResetPhase::State,
                            &reset}; // seat-shared: a registration

// ---------------------------------------------------------------------------------------------------------------------
// The world as compiled and as carved.

[[nodiscard]] int compiledAt(const qmodel_t* world, const glm::dvec3& p)
{
    vec3_t    q{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
    const int c = Mod_PointInLeaf(q, const_cast<qmodel_t*>(world))->contents;
    return worldtrace::liquidKind(c) ? worldtrace::liquidKind(c) : c;
}

// Whether a liquid leaf of the world meets lo..hi (its BSP walked over the box).
[[nodiscard]] bool liquidIn(const mnode_t* node, const glm::dvec3& lo, const glm::dvec3& hi)
{
    while (node->contents >= 0)
    {
        const mplane_t* p    = node->plane;
        double          dmin = 0.0, dmax = 0.0;
        for (int i = 0; i < 3; ++i)
        {
            const double n = p->normal[i];
            dmin += n * (n > 0.0 ? lo[i] : hi[i]);
            dmax += n * (n > 0.0 ? hi[i] : lo[i]);
        }
        if (dmin >= p->dist)
        {
            node = node->children[0];
        }
        else if (dmax < p->dist)
        {
            node = node->children[1];
        }
        else
        {
            if (liquidIn(node->children[0], lo, hi))
            {
                return true;
            }
            node = node->children[1];
        }
    }
    return worldtrace::isLiquid(node->contents);
}

[[nodiscard]] za::U64 keyOf(int x, int y, int z)
{
    return (static_cast<za::U64>(static_cast<za::U16>(x + 32768)) << 32) |
           (static_cast<za::U64>(static_cast<za::U16>(y + 32768)) << 16) |
           static_cast<za::U64>(static_cast<za::U16>(z + 32768));
}

[[nodiscard]] glm::ivec3 cellOf(const glm::dvec3& p)
{
    return glm::ivec3{static_cast<int>(za::floor(p.x / cell)),
                      static_cast<int>(za::floor(p.y / cell)),
                      static_cast<int>(za::floor(p.z / cell))};
}

[[nodiscard]] glm::dvec3 middleOf(const glm::ivec3& c)
{
    return (glm::dvec3{c} + 0.5) * cell;
}

// The world pieces, bucketed on a 64-unit grid for the cells' test.
struct Pieces
{
    za::Vector<Piece>                                      all;
    ankerl::unordered_dense::map<za::U64, za::Vector<int>> grid;
};

constexpr double bucket = 64.0;

void gatherPieces(Pieces& out)
{
    ankerl::unordered_dense::map<int, PieceBounds> keep;
    brushes::forEach([&](const brushes::Brush& b)
    {
        if (!geomod::isWorldPiece(b.group))
        {
            return;
        }
        PieceBounds pb;
        const auto  it = state.pieceBounds.find(b.id);
        if (it != state.pieceBounds.end() && it->second.rev == b.rev)
        {
            pb = it->second;
        }
        else
        {
            pb.rev = b.rev;
            pb.ok  = brushes::bounds(b, pb.lo, pb.hi);
        }
        keep[b.id] = pb;
        if (!pb.ok)
        {
            return;
        }
        Piece p;
        p.lo = pb.lo;
        p.hi = pb.hi;
        for (const brushes::Face& f : b.faces)
        {
            p.planes.pushBack(glm::dvec4{f.normal, f.dist});
        }
        const int index = static_cast<int>(out.all.size());
        out.all.pushBack(ZA_MOVE(p));
        const glm::ivec3 a = glm::ivec3{glm::floor(pb.lo / bucket)}, z = glm::ivec3{glm::floor(pb.hi / bucket)};
        for (int x = a.x; x <= z.x; ++x)
        {
            for (int y = a.y; y <= z.y; ++y)
            {
                for (int w = a.z; w <= z.z; ++w)
                {
                    out.grid[keyOf(x, y, w)].pushBack(index);
                }
            }
        }
    });
    state.pieceBounds = ZA_MOVE(keep);
}

[[nodiscard]] bool inPiece(const Pieces& pieces, const glm::dvec3& p)
{
    const glm::ivec3 b  = glm::ivec3{glm::floor(p / bucket)};
    const auto       it = pieces.grid.find(keyOf(b.x, b.y, b.z));
    if (it == pieces.grid.end())
    {
        return false;
    }
    for (const int i : it->second)
    {
        const Piece& pc = pieces.all[static_cast<za::SizeT>(i)];
        if (p.x < pc.lo.x || p.y < pc.lo.y || p.z < pc.lo.z || p.x > pc.hi.x || p.y > pc.hi.y || p.z > pc.hi.z)
        {
            continue;
        }
        bool inside = true;
        for (const glm::dvec4& pl : pc.planes)
        {
            if (glm::dot(p, glm::dvec3{pl}) - pl.w >= 0.0)
            {
                inside = false;
                break;
            }
        }
        if (inside)
        {
            return true;
        }
    }
    return false;
}

// Carved space: solid as the map was compiled, opened by the carve (the hull's carve: in a box, of a promoted brush,
// outside its pieces past the boxes) and in no world piece.
[[nodiscard]] bool carvedOpen(const qmodel_t* world, const Pieces& pieces, const glm::dvec3& p)
{
    if (compiledAt(world, p) != CONTENTS_SOLID)
    {
        return false;
    }
    int c = 0;
    return hull::carvedContents(glm::vec3{p}, c) && c == CONTENTS_EMPTY && !inPiece(pieces, p);
}

// ---------------------------------------------------------------------------------------------------------------------
// The liquids met: their surface's height (the compiled contents up from the breach) and look.

[[nodiscard]] double levelAbove(const qmodel_t* world, const glm::dvec3& p, int kind)
{
    double lo = p.z, hi = p.z;
    for (int k = 0; k < 2048; ++k)
    {
        hi = lo + 4.0;
        if (compiledAt(world, glm::dvec3{p.x, p.y, hi}) != kind)
        {
            break;
        }
        lo = hi;
    }
    for (int k = 0; k < 14; ++k)
    {
        const double mid                                                 = (lo + hi) * 0.5;
        (compiledAt(world, glm::dvec3{p.x, p.y, mid}) == kind ? lo : hi) = mid;
    }
    const double l = (lo + hi) * 0.5;
    return za::fabs(l - za::round(l)) < 0.05 ? za::round(l) : l;
}

[[nodiscard]] int textypeOf(int contents)
{
    return contents == CONTENTS_SLIME ? TEXTYPE_SLIME : contents == CONTENTS_LAVA ? TEXTYPE_LAVA : TEXTYPE_WATER;
}

// The liquid's texture and alignment: a liquid face of the leaf just under its surface over p (the surface itself,
// mostly), else the map's first texture of its kind (Quake's default axes).
void lookOf(const qmodel_t* world, const glm::dvec3& p, Source& s)
{
    vec3_t            q{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(s.level - 1.0)};
    const mleaf_t*    leaf = Mod_PointInLeaf(q, const_cast<qmodel_t*>(world));
    const int         type = textypeOf(s.contents);
    const mtexinfo_t* best = nullptr;
    for (int i = 0; leaf && i < leaf->nummarksurfaces; ++i)
    {
        const int index = leaf->firstmarksurface[i];
        if (index < 0 || index >= world->numsurfaces)
        {
            continue;
        }
        const msurface_t& sf = world->surfaces[index];
        const int         t  = sf.texinfo ? sf.texinfo->texnum : -1;
        if (!(sf.flags & SURF_DRAWTURB) || (sf.flags & SURF_DRAWTELE) || t < 0 || t >= world->numtextures ||
            !world->textures[t] || world->textures[t]->type != type)
        {
            continue;
        }
        if (!best || za::fabs(sf.plane->normal[2]) > 0.9f)
        {
            best = sf.texinfo;
        }
    }
    if (best)
    {
        s.tex = world->textures[best->texnum];
        for (int a = 0; a < 2; ++a)
        {
            for (int i = 0; i < 4; ++i)
            {
                s.vecs[a][i] = best->vecs[a][i];
            }
        }
        return;
    }
    for (int i = 0; i < world->numtextures; ++i)
    {
        if (world->textures[i] && world->textures[i]->type == type)
        {
            s.tex        = world->textures[i];
            s.vecs[0][0] = 1.f;
            s.vecs[1][1] = -1.f;
            return;
        }
    }
}

[[nodiscard]] int sourceFor(const qmodel_t* world, const glm::dvec3& p, int kind)
{
    const double level = levelAbove(world, p, kind);
    for (za::SizeT i = 0; i < state.sources.size(); ++i)
    {
        if (state.sources[i].contents == kind && za::fabs(state.sources[i].level - level) < 0.01)
        {
            return static_cast<int>(i);
        }
    }
    Source s;
    s.contents = kind;
    s.level    = level;
    lookOf(world, p, s);
    state.sources.pushBack(s);
    return static_cast<int>(state.sources.size()) - 1;
}

[[nodiscard]] double riseHeight(const Rise& r, double now)
{
    if (r.settled)
    {
        return r.level;
    }
    const double f = za::clamp((now - r.t0) / riseSeconds, 0.0, 1.0);
    return r.zStart + (r.level - r.zStart) * f * f * (3.0 - 2.0 * f);
}

// ---------------------------------------------------------------------------------------------------------------------
// The surface: at each flooded height, the promoted brushes' sections less the world pieces', the parts over flooded
// cells kept.

[[nodiscard]] double area(const Winding& w)
{
    glm::dvec3 a{0.0};
    for (za::SizeT i = 2; i < w.size(); ++i)
    {
        a += glm::cross(w[i - 1] - w[0], w[i] - w[0]);
    }
    return glm::length(a) * 0.5;
}

[[nodiscard]] Winding rect(double x0, double y0, double x1, double y1, double z)
{
    Winding w; // (clockwise seen from above)
    w.pushBack(glm::dvec3{x0, y0, z});
    w.pushBack(glm::dvec3{x0, y1, z});
    w.pushBack(glm::dvec3{x1, y1, z});
    w.pushBack(glm::dvec3{x1, y0, z});
    return w;
}

// `frags` less the convex `planes` (a piece) where it meets them.
void subtract(za::Vector<Winding>& frags, const za::Vector<glm::dvec4>& planes)
{
    za::Vector<Winding> out;
    for (Winding& f : frags)
    {
        Winding inter = f;
        for (const glm::dvec4& p : planes)
        {
            brushes::detail::clipWinding(inter, glm::dvec3{p}, p.w);
            if (inter.size() < 3)
            {
                break;
            }
        }
        if (inter.size() < 3 || area(inter) < 0.01)
        {
            out.pushBack(ZA_MOVE(f));
            continue;
        }
        Winding rest = ZA_MOVE(f);
        for (const glm::dvec4& p : planes)
        {
            Winding front = rest;
            brushes::detail::clipWinding(front, -glm::dvec3{p}, -p.w);
            if (front.size() >= 3 && area(front) > 0.01)
            {
                out.pushBack(ZA_MOVE(front));
            }
            brushes::detail::clipWinding(rest, glm::dvec3{p}, p.w);
            if (rest.size() < 3)
            {
                break;
            }
        }
    }
    frags = ZA_MOVE(out);
}

// The flooded cell at p for a surface at `level` (its own, else a neighbour's below it), or null.
[[nodiscard]] const Cell* floodedFor(const glm::dvec3& p, double level)
{
    const glm::ivec3 c = cellOf(p);
    for (int dz = 0; dz >= -1; --dz)
    {
        for (int k = 0; k < 5; ++k)
        {
            const int  dx = k == 1 ? 1 : k == 2 ? -1 : 0, dy = k == 3 ? 1 : k == 4 ? -1 : 0;
            const auto it = state.cells.find(keyOf(c.x + dx, c.y + dy, c.z + dz));
            if (it != state.cells.end() && za::fabs(state.sources[it->second.source].level - level) < 0.01)
            {
                return &it->second;
            }
        }
    }
    return nullptr;
}

void makeSurfaces(const qmodel_t* world, const Pieces& pieces)
{
    state.surfaces.clear();
    const za::Vector<glm::dvec3>& boxes = geomod::boxList();
    const za::Vector<int>&        promo = geomod::promotedList();
    for (za::SizeT si = 0; si < state.sources.size(); ++si)
    {
        bool used = false;
        for (const auto& kv : state.cells)
        {
            used |= kv.second.source == si;
        }
        if (!used)
        {
            continue;
        }
        const double level = state.sources[si].level, z = level - below;
        // The boxes at that height as disjoint rectangles (an earlier box's part taken out of a later one).
        za::Vector<glm::dvec4> rects; // x0 y0 x1 y1
        for (za::SizeT k = 0; k + 1 < boxes.size(); k += 2)
        {
            const glm::dvec3 &lo = boxes[k], &hi = boxes[k + 1];
            if (z <= lo.z || z >= hi.z || hi.x < state.lo.x || hi.y < state.lo.y || lo.x > state.hi.x || lo.y > state.hi.y)
            {
                continue;
            }
            za::Vector<glm::dvec4> parts;
            parts.pushBack(glm::dvec4{lo.x, lo.y, hi.x, hi.y});
            for (const glm::dvec4& e : rects)
            {
                za::Vector<glm::dvec4> next;
                for (const glm::dvec4& r : parts)
                {
                    if (r.x >= e.z || r.z <= e.x || r.y >= e.w || r.w <= e.y)
                    {
                        next.pushBack(r);
                        continue;
                    }
                    if (r.x < e.x)
                    {
                        next.pushBack(glm::dvec4{r.x, r.y, e.x, r.w});
                    }
                    if (r.z > e.z)
                    {
                        next.pushBack(glm::dvec4{e.z, r.y, r.z, r.w});
                    }
                    const double x0 = za::max(r.x, e.x), x1 = za::min(r.z, e.z);
                    if (r.y < e.y)
                    {
                        next.pushBack(glm::dvec4{x0, r.y, x1, e.y});
                    }
                    if (r.w > e.w)
                    {
                        next.pushBack(glm::dvec4{x0, e.w, x1, r.w});
                    }
                }
                parts = ZA_MOVE(next);
            }
            for (const glm::dvec4& r : parts)
            {
                rects.pushBack(r);
            }
        }
        if (rects.empty())
        {
            continue;
        }
        for (const int bi : promo)
        {
            glm::dvec3 blo{0.0}, bhi{0.0};
            if (!hull::worldSolidBounds(bi, blo, bhi) || z <= blo.z || z >= bhi.z)
            {
                continue;
            }
            za::Vector<glm::dvec4> faces;
            bool                   facesMade = false;
            for (const glm::dvec4& r : rects)
            {
                if (r.x >= bhi.x || r.z <= blo.x || r.y >= bhi.y || r.w <= blo.y)
                {
                    continue;
                }
                if (!facesMade)
                {
                    facesMade    = true;
                    int contents = 0;
                    (void)hull::worldSolid(bi, contents, blo, bhi, [&](const glm::dvec3& n, double d, const glm::dvec3*, int) {
                        faces.pushBack(glm::dvec4{n, d});
                    });
                }
                za::Vector<Winding> frags;
                frags.pushBack(rect(r.x, r.y, r.z, r.w, z));
                for (const glm::dvec4& f : faces)
                {
                    brushes::detail::clipWinding(frags[0], glm::dvec3{f}, f.w);
                    if (frags[0].size() < 3)
                    {
                        break;
                    }
                }
                if (frags[0].size() < 3 || area(frags[0]) < 0.01)
                {
                    continue;
                }
                glm::dvec3 flo{1e30}, fhi{-1e30};
                for (const glm::dvec3& q : frags[0])
                {
                    flo = glm::min(flo, q);
                    fhi = glm::max(fhi, q);
                }
                // The pieces it meets (each once: a piece in several buckets).
                za::Vector<int>  near;
                const glm::ivec3 a = glm::ivec3{glm::floor(flo / bucket)}, b = glm::ivec3{glm::floor(fhi / bucket)};
                for (int x = a.x; x <= b.x; ++x)
                {
                    for (int y = a.y; y <= b.y; ++y)
                    {
                        const auto it = pieces.grid.find(keyOf(x, y, a.z));
                        if (it == pieces.grid.end())
                        {
                            continue;
                        }
                        for (const int i : it->second)
                        {
                            const Piece& pc = pieces.all[static_cast<za::SizeT>(i)];
                            if (pc.lo.z < z && pc.hi.z > z && pc.lo.x < fhi.x && pc.hi.x > flo.x && pc.lo.y < fhi.y &&
                                pc.hi.y > flo.y)
                            {
                                bool seen = false;
                                for (const int j : near)
                                {
                                    seen |= j == i;
                                }
                                if (!seen)
                                {
                                    near.pushBack(i);
                                }
                            }
                        }
                    }
                }
                for (const int i : near)
                {
                    subtract(frags, pieces.all[static_cast<za::SizeT>(i)].planes);
                    if (frags.empty())
                    {
                        break;
                    }
                }
                for (Winding& w : frags)
                {
                    if (w.size() < 3 || w.size() > 40 || area(w) < 0.25)
                    {
                        continue;
                    }
                    glm::dvec3 mid{0.0};
                    for (glm::dvec3& q : w)
                    {
                        q.z = level; // (drawn at the surface itself)
                        mid += q;
                    }
                    mid /= static_cast<double>(w.size());
                    const Cell* c = floodedFor(glm::dvec3{mid.x, mid.y, z}, level);
                    if (c)
                    {
                        state.surfaces.pushBack(Surface{ZA_MOVE(w), c->rise});
                    }
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// Working out the floods.

[[nodiscard]] za::U32 mix(za::U64 x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdull;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ull;
    x ^= x >> 33;
    return static_cast<za::U32>(x);
}

void build(const qmodel_t* world)
{
    const double                                t0  = Sys_DoubleTime();
    const double                                now = realtime;
    ankerl::unordered_dense::map<za::U64, Cell> old = ZA_MOVE(state.cells);
    state.cells.clear();
    const bool settle = state.settle || state.world != world;
    state.settle      = false;
    if (state.world != world)
    {
        state.sources.clear();
        state.rises.clear();
        old.clear();
    }
    const za::Vector<glm::dvec3>& boxes = geomod::boxList();
    // The boxes a liquid meets (a cell's reach round them): nothing more done without one.
    za::Vector<int> wet;
    for (za::SizeT k = 0; k + 1 < boxes.size(); k += 2)
    {
        if (liquidIn(world->nodes, boxes[k] - cell, boxes[k + 1] + cell))
        {
            wet.pushBack(static_cast<int>(k));
        }
    }
    za::Vector<za::U64> breach; // the cells that met a liquid first (their sources in `state.cells`)
    if (!wet.empty())
    {
        Pieces pieces;
        gatherPieces(pieces);
        ankerl::unordered_dense::map<za::U64, za::U8> tested; // 1: not carved open; 2: flooded
        za::Vector<glm::ivec3>                        queue;
        // The carved cells in a wet box that meet a liquid below its surface.
        ankerl::unordered_dense::map<const mleaf_t*, int> leafSource; // (a liquid leaf's source: its height probed once)
        za::Vector<int> grid; // the box's cells and a cell round it, as compiled
        for (const int k : wet)
        {
            const glm::ivec3 a = cellOf(boxes[static_cast<za::SizeT>(k)]), b = cellOf(boxes[static_cast<za::SizeT>(k) + 1]);
            const glm::ivec3 dim = b - a + 3;
            grid.clear();
            grid.resize(static_cast<za::SizeT>(dim.x) * static_cast<za::SizeT>(dim.y) * static_cast<za::SizeT>(dim.z), 0);
            const auto at = [&](int x, int y, int z) -> int&
            {
                return grid[(static_cast<za::SizeT>(x - a.x + 1) * static_cast<za::SizeT>(dim.y) +
                             static_cast<za::SizeT>(y - a.y + 1)) *
                                static_cast<za::SizeT>(dim.z) +
                            static_cast<za::SizeT>(z - a.z + 1)];
            };
            for (int x = a.x - 1; x <= b.x + 1; ++x)
            {
                for (int y = a.y - 1; y <= b.y + 1; ++y)
                {
                    for (int z = a.z - 1; z <= b.z + 1; ++z)
                    {
                        at(x, y, z) = compiledAt(world, middleOf(glm::ivec3{x, y, z}));
                    }
                }
            }
            for (int x = a.x; x <= b.x; ++x)
            {
                for (int y = a.y; y <= b.y; ++y)
                {
                    for (int z = a.z; z <= b.z; ++z)
                    {
                        if (at(x, y, z) != CONTENTS_SOLID)
                        {
                            continue;
                        }
                        bool nextTo = false;
                        for (int n = 0; n < 6 && !nextTo; ++n)
                        {
                            glm::ivec3 d{x, y, z};
                            d[n >> 1] += (n & 1) ? -1 : 1;
                            nextTo = worldtrace::isLiquid(at(d.x, d.y, d.z));
                        }
                        const za::U64 key = keyOf(x, y, z);
                        if (!nextTo || tested.find(key) != tested.end())
                        {
                            continue;
                        }
                        const glm::dvec3 m = middleOf(glm::ivec3{x, y, z});
                        if (!carvedOpen(world, pieces, m))
                        {
                            tested[key] = 1;
                            continue;
                        }
                        for (int n = 0; n < 6; ++n)
                        {
                            glm::ivec3 d{x, y, z};
                            d[n >> 1] += (n & 1) ? -1 : 1;
                            const int kind = at(d.x, d.y, d.z);
                            if (!worldtrace::isLiquid(kind))
                            {
                                continue;
                            }
                            const glm::dvec3 q = middleOf(d);
                            vec3_t qf{static_cast<float>(q.x), static_cast<float>(q.y), static_cast<float>(q.z)};
                            const mleaf_t* leaf = Mod_PointInLeaf(qf, const_cast<qmodel_t*>(world));
                            const auto     li   = leafSource.find(leaf);
                            const int      src  = li != leafSource.end() ? li->second : sourceFor(world, q, kind);
                            leafSource[leaf]    = src;
                            if (m.z >= state.sources[static_cast<za::SizeT>(src)].level)
                            {
                                continue;
                            }
                            tested[key] = 2;
                            Cell c;
                            c.source         = static_cast<za::U16>(src);
                            state.cells[key] = c;
                            queue.pushBack(glm::ivec3{x, y, z});
                            breach.pushBack(key);
                            break;
                        }
                    }
                }
            }
        }
        // Through the carved cells below the surface.
        for (za::SizeT qi = 0; qi < queue.size() && state.cells.size() < static_cast<za::SizeT>(maxCells); ++qi)
        {
            const glm::ivec3 c   = queue[qi];
            const Cell       src = state.cells[keyOf(c.x, c.y, c.z)];
            const double     lvl = state.sources[src.source].level;
            for (int n = 0; n < 6; ++n)
            {
                glm::ivec3 d = c;
                d[n >> 1] += (n & 1) ? -1 : 1;
                const glm::dvec3 m = middleOf(d);
                if (m.z >= lvl)
                {
                    continue;
                }
                const za::U64 key = keyOf(d.x, d.y, d.z);
                if (tested.find(key) != tested.end())
                {
                    continue;
                }
                if (!carvedOpen(world, pieces, m))
                {
                    tested[key] = 1;
                    continue;
                }
                tested[key]      = 2;
                state.cells[key] = src;
                queue.pushBack(d);
            }
        }
    }
    // The new cells: a rise a source (its lowest cell to the surface); the old keep theirs.
    za::Vector<int> riseOf, breachCount;
    riseOf.resize(state.sources.size(), -1);
    breachCount.resize(state.sources.size(), 0);
    state.lo = glm::dvec3{1e30};
    state.hi = glm::dvec3{-1e30};
    for (auto& kv : state.cells)
    {
        const za::U64    key = kv.first;
        const glm::ivec3 ci{static_cast<int>((key >> 32) & 0xffff) - 32768,
                            static_cast<int>((key >> 16) & 0xffff) - 32768,
                            static_cast<int>(key & 0xffff) - 32768};
        state.lo      = glm::min(state.lo, glm::dvec3{ci} * cell);
        state.hi      = glm::max(state.hi, (glm::dvec3{ci} + 1.0) * cell);
        const auto it = old.find(key);
        if (it != old.end() && it->second.source == kv.second.source)
        {
            kv.second.rise = it->second.rise;
            continue;
        }
        int& r = riseOf[kv.second.source];
        if (r < 0)
        {
            Rise nr;
            nr.t0      = now;
            nr.zStart  = 1e30;
            nr.level   = state.sources[kv.second.source].level;
            nr.source  = kv.second.source;
            nr.settled = settle;
            nr.fxNext  = now;
            state.rises.pushBack(nr);
            r = static_cast<int>(state.rises.size()) - 1;
        }
        Rise& rise     = state.rises[static_cast<za::SizeT>(r)];
        rise.zStart    = za::min(rise.zStart, static_cast<double>(ci.z) * cell);
        kv.second.rise = static_cast<za::U16>(r);
    }
    for (const za::U64 key : breach)
    {
        const Cell& c = state.cells[key];
        if (riseOf[c.source] < 0 || c.rise != riseOf[c.source])
        {
            continue;
        }
        Rise&            r = state.rises[c.rise];
        const glm::ivec3 ci{static_cast<int>((key >> 32) & 0xffff) - 32768,
                            static_cast<int>((key >> 16) & 0xffff) - 32768,
                            static_cast<int>(key & 0xffff) - 32768};
        r.breach += middleOf(ci);
        ++breachCount[c.source];
    }
    for (za::SizeT s = 0; s < riseOf.size(); ++s)
    {
        if (riseOf[s] >= 0)
        {
            Rise& r = state.rises[static_cast<za::SizeT>(riseOf[s])];
            r.breach = breachCount[s] > 0 ? r.breach / static_cast<double>(breachCount[s]) : (state.lo + state.hi) * 0.5;
            r.breach.z = r.level;
        }
    }
    za::U32 h = 0;
    for (const auto& kv : state.cells)
    {
        const Source& s = state.sources[kv.second.source];
        h += mix(kv.first ^ (static_cast<za::U64>(static_cast<za::U32>(s.contents) & 0xff) << 56) ^
                 (static_cast<za::U64>(static_cast<za::U32>(static_cast<int>(za::round(s.level * 8.0)))) << 24));
    }
    if (!state.cells.empty())
    {
        Pieces pieces;
        gatherPieces(pieces);
        makeSurfaces(world, pieces);
    }
    else
    {
        state.surfaces.clear();
    }
    state.modelsStale = true;
    state.world       = world;
    int floods        = 0;
    for (za::SizeT s = 0; s < state.sources.size(); ++s)
    {
        bool used = false;
        for (const auto& kv : state.cells)
        {
            used |= kv.second.source == s;
        }
        floods += used ? 1 : 0;
    }
    state.st.floods = floods;
    state.st.cells  = static_cast<int>(state.cells.size());
    state.st.polys  = static_cast<int>(state.surfaces.size());
    state.st.hash   = h;
    state.st.builds++;
    state.st.ms = (Sys_DoubleTime() - t0) * 1000.0;
}

// The floods worked out again when the carved world changed (not while a promote is under way: its pieces hidden).
void update()
{
    const qmodel_t* world = hull::carvedWorldModel();
    if (!world)
    {
        return;
    }
    const int boxes = geomod::boxCount();
    if (boxes == 0)
    {
        if (state.world != world || !state.cells.empty() || !state.models.empty())
        {
            reset();
            state.world = world;
        }
        return;
    }
    if (state.world == world && state.version == geomod::version() && state.serial == brushes::editSerial() &&
        state.boxes == boxes)
    {
        return;
    }
    if (geomod::staging() || (sv.active && blastcarve::pending() > 0))
    {
        return; // (a crater's steps under way: worked out once, when its last is made)
    }
    build(world);
    state.version = geomod::version();
    state.serial  = brushes::editSerial();
    state.boxes   = boxes;
}

// ---------------------------------------------------------------------------------------------------------------------
// The surfaces' models.

void fillModel(FloodModel& fm, const za::Vector<const Surface*>& polys, const Source& src, int index)
{
    using brushes::detail::Built;
    Built& b            = fm.built;
    b                   = Built{};
    b.leafs[0].contents = CONTENTS_EMPTY;
    b.leafs[1].contents = CONTENTS_EMPTY;
    const double level  = src.level;
    mplane_t     plane{};
    plane.normal[2] = 1.f;
    plane.dist      = static_cast<float>(level);
    plane.type      = PLANE_Z;
    b.planes.pushBack(plane);
    mtexinfo_t ti{};
    for (int a = 0; a < 2; ++a)
    {
        for (int i = 0; i < 4; ++i)
        {
            ti.vecs[a][i] = src.vecs[a][i];
        }
    }
    ti.texnum = 0;
    ti.flags  = TEX_SPECIAL;
    b.texinfo.pushBack(ti);
    b.textures.pushBack(src.tex);
    b.used.pushBack(0);
    const int type = src.tex ? src.tex->type : TEXTYPE_WATER;
    for (int i = 0; i <= TEXTYPE_COUNT; ++i)
    {
        b.texofs[i] = i > type ? 1 : 0;
    }
    const int liquidFlag = src.contents == CONTENTS_SLIME  ? SURF_DRAWSLIME
                           : src.contents == CONTENTS_LAVA ? SURF_DRAWLAVA
                                                           : SURF_DRAWWATER;
    glm::vec3 lo{1e30f}, hi{-1e30f};
    b.edges.pushBack(medge_t{}); // (edge 0 unused: Quake's signed surfedges)
    for (const Surface* s : polys)
    {
        for (int side = 0; side < 2; ++side)
        {
            const int n     = static_cast<int>(s->w.size());
            const int first = static_cast<int>(b.surfedges.size());
            const int vbase = static_cast<int>(b.vertexes.size());
            for (int i = 0; i < n; ++i)
            {
                const glm::dvec3& p = s->w[static_cast<za::SizeT>(side == 0 ? i : n - 1 - i)];
                mvertex_t         v{};
                v.position[0] = static_cast<float>(p.x);
                v.position[1] = static_cast<float>(p.y);
                v.position[2] = static_cast<float>(p.z);
                b.vertexes.pushBack(v);
                lo = glm::min(lo, glm::vec3{p});
                hi = glm::max(hi, glm::vec3{p});
            }
            for (int i = 0; i < n; ++i)
            {
                medge_t e{};
                e.v[0] = static_cast<unsigned>(vbase + i);
                e.v[1] = static_cast<unsigned>(vbase + (i + 1) % n);
                b.surfedges.pushBack(static_cast<int>(b.edges.size()));
                b.edges.pushBack(e);
            }
            msurface_t sf{};
            sf.plane              = nullptr; // (set below: the planes' storage settled)
            sf.flags              = SURF_DRAWTURB | liquidFlag | (side ? SURF_PLANEBACK : 0);
            sf.firstedge          = first;
            sf.numedges           = static_cast<short>(n);
            sf.vbo_firstvert      = -1;
            sf.lightmaptexturenum = -1;
            sf.styles[0]          = 0;
            for (int i = 1; i < MAXLIGHTMAPS; ++i)
            {
                sf.styles[i] = 255;
            }
            b.surfaces.pushBack(sf);
        }
    }
    b.nodes.resize(b.surfaces.size());
    for (za::SizeT k = 0; k < b.surfaces.size(); ++k)
    {
        msurface_t& sf = b.surfaces[k];
        sf.plane       = &b.planes[0];
        sf.texinfo     = &b.texinfo[0];
        for (int i = 0; i < 3; ++i)
        {
            sf.mins[i] = lo[i];
            sf.maxs[i] = hi[i];
        }
        mnode_t& nd     = b.nodes[k];
        nd              = mnode_t{};
        nd.plane        = &b.planes[0];
        nd.firstsurface = static_cast<unsigned>(k);
        nd.numsurfaces  = 1;
        for (int i = 0; i < 3; ++i)
        {
            nd.minmaxs[i]     = lo[i];
            nd.minmaxs[3 + i] = hi[i];
        }
    }
    for (za::SizeT k = 0; k < b.nodes.size(); ++k)
    {
        mnode_t& nd    = b.nodes[k];
        nd.children[0] = k + 1 < b.nodes.size() ? &b.nodes[k + 1] : reinterpret_cast<mnode_t*>(&b.leafs[1]);
        nd.children[1] = reinterpret_cast<mnode_t*>(&b.leafs[1]);
        if (k + 1 < b.nodes.size())
        {
            b.nodes[k + 1].parent = &nd;
        }
    }
    for (mleaf_t& l : b.leafs)
    {
        for (int i = 0; i < 3; ++i)
        {
            l.minmaxs[i]     = lo[i];
            l.minmaxs[3 + i] = hi[i];
        }
    }
    b.mins = lo - 1.f;
    b.maxs = hi + 1.f;
    q_snprintf(fm.mod.name, sizeof(fm.mod.name), "*qvrflood/%d", index);
    brushes::detail::apply(&fm.mod, &b, 0x4000 + index);
    for (int i = 0; i <= TEXTYPE_COUNT; ++i)
    {
        fm.mod.texofs[i] = 0; // (drawn once its slot is written)
    }
}

void upload(FloodModel& fm)
{
    const qvr_brush_reserve_t* r = R_RuntimeBrushReserve();
    if (fm.slot < 0 || fm.slot >= r->slots || !r->lmxy)
    {
        return;
    }
    brushes::detail::Built&                             b          = fm.built;
    const int                                           firstVert  = r->firstvert + fm.slot * QVR_BRUSH_SLOT_VERTS;
    const int                                           firstIndex = r->firstindex + fm.slot * QVR_BRUSH_SLOT_INDEXES;
    za::InPlaceVector<glvert_t, QVR_BRUSH_SLOT_VERTS>   verts;
    za::InPlaceVector<unsigned, QVR_BRUSH_SLOT_INDEXES> indexes;
    za::InPlaceVector<bmodel_draw_indirect_t, QVR_BRUSH_SLOT_CMDS> cmds;
    const float lu = (static_cast<float>(r->lmxy[fm.slot * 2]) + 0.5f * QVR_BRUSH_SLOT_LMW) / static_cast<float>(r->lmwidth);
    const float            lv = (static_cast<float>(r->lmxy[fm.slot * 2 + 1]) + 0.5f * QVR_BRUSH_SLOT_LMH) /
                                static_cast<float>(r->lmheight);
    const texture_t*       t  = b.textures.empty() ? nullptr : b.textures[0];
    const float            tw = t && t->width ? static_cast<float>(t->width) : 64.f;
    const float            th = t && t->height ? static_cast<float>(t->height) : 64.f;
    bmodel_draw_indirect_t cmd{};
    cmd.firstIndex    = static_cast<GLuint>(firstIndex);
    cmd.instanceCount = 1;
    for (msurface_t& s : b.surfaces)
    {
        s.vbo_firstvert = firstVert + static_cast<int>(verts.size());
        for (int i = 0; i < s.numedges; ++i)
        {
            const int    se = b.surfedges[static_cast<za::SizeT>(s.firstedge + i)];
            const float* v  = b.vertexes[b.edges[static_cast<za::SizeT>(se)].v[0]].position;
            glvert_t     gv{};
            VectorCopy(v, gv.pos);
            gv.st[0]  = (DotProduct(v, s.texinfo->vecs[0]) + s.texinfo->vecs[0][3]) / tw;
            gv.st[1]  = (DotProduct(v, s.texinfo->vecs[1]) + s.texinfo->vecs[1][3]) / th;
            gv.st[2]  = lu;
            gv.st[3]  = lv;
            gv.lmofs  = 0.f;
            gv.styles = 0xffffff00u;
            VectorCopy(v, gv.centre);
            verts.pushBack(gv);
        }
        for (int i = 2; i < s.numedges; ++i)
        {
            indexes.pushBack(static_cast<unsigned>(s.vbo_firstvert));
            indexes.pushBack(static_cast<unsigned>(s.vbo_firstvert + i - 1));
            indexes.pushBack(static_cast<unsigned>(s.vbo_firstvert + i));
        }
    }
    cmd.count = static_cast<GLuint>(indexes.size());
    cmds.pushBack(cmd);
    R_RuntimeBrushUpload(fm.slot,
                         verts.data(),
                         static_cast<int>(verts.size()),
                         indexes.data(),
                         static_cast<int>(indexes.size()),
                         cmds.data(),
                         static_cast<int>(cmds.size()));
    if (state.flatLight.size() != static_cast<za::SizeT>(QVR_BRUSH_SLOT_LMW * QVR_BRUSH_SLOT_LMH))
    {
        state.flatLight.clear();
        state.flatLight.resize(static_cast<za::SizeT>(QVR_BRUSH_SLOT_LMW * QVR_BRUSH_SLOT_LMH), 0xff808080u);
    }
    R_RuntimeBrushLightmap(fm.slot, state.flatLight.data(), nullptr);
    fm.mod.firstcmd = r->firstcmd + fm.slot * QVR_BRUSH_SLOT_CMDS;
    for (int i = 0; i <= TEXTYPE_COUNT; ++i)
    {
        fm.mod.texofs[i] = b.texofs[i];
    }
    fm.uploaded = true;
}

// The models made again from the surfaces (a rise's polygons in slots of up to a slot's vertices and indices).
void makeModels()
{
    dropModels();
    state.modelsStale = false;
    za::Vector<za::Vector<const Surface*>> groups;
    za::Vector<int>                        groupRise;
    za::Vector<int>                        verts, indexes;
    for (const Surface& s : state.surfaces)
    {
        const int n  = static_cast<int>(s.w.size());
        const int nv = 2 * n, ni = 2 * (n - 2) * 3;
        int       g = -1;
        for (za::SizeT k = 0; k < groups.size(); ++k)
        {
            if (groupRise[k] == s.rise && verts[k] + nv <= QVR_BRUSH_SLOT_VERTS && indexes[k] + ni <= QVR_BRUSH_SLOT_INDEXES)
            {
                g = static_cast<int>(k);
            }
        }
        if (g < 0)
        {
            groups.emplaceBack();
            groupRise.pushBack(s.rise);
            verts.pushBack(0);
            indexes.pushBack(0);
            g = static_cast<int>(groups.size()) - 1;
        }
        groups[static_cast<za::SizeT>(g)].pushBack(&s);
        verts[static_cast<za::SizeT>(g)] += nv;
        indexes[static_cast<za::SizeT>(g)] += ni;
    }
    for (za::SizeT k = 0; k < groups.size(); ++k)
    {
        const Rise&   r   = state.rises[static_cast<za::SizeT>(groupRise[k])];
        const Source& src = state.sources[static_cast<za::SizeT>(r.source)];
        if (!src.tex)
        {
            continue;
        }
        const int slot = brushes::takeRenderSlot();
        if (slot < 0)
        {
            break; // (the map's runtime brush room taken: the rest not drawn)
        }
        za::UniquePtr<FloodModel> fm = za::makeUnique<FloodModel>();
        fm->slot                     = slot;
        fm->epoch                    = brushes::slotEpoch();
        fm->rise                     = groupRise[k];
        fillModel(*fm, groups[k], src, static_cast<int>(k));
        upload(*fm);
        state.models.pushBack(ZA_MOVE(fm));
    }
    state.st.models = static_cast<int>(state.models.size());
}

} // namespace

// ---------------------------------------------------------------------------------------------------------------------

void serverFrame()
{
    if (!sv.active)
    {
        return;
    }
    update();
    const double now    = realtime;
    int          rising = 0;
    for (Rise& r : state.rises)
    {
        if (r.settled)
        {
            continue;
        }
        if (now - r.t0 >= riseSeconds)
        {
            r.settled = true;
            continue;
        }
        ++rising;
        if (now < r.fxNext)
        {
            continue;
        }
        r.fxNext = now + fxEvery;
        const progs::ServerVm vm;
        const glm::vec3       at{r.breach};
        // The breach: one big splash, then the water's sloshing while it pours in.
        physics::waterSplash(at,
                             glm::vec3{0.f, 0.f, -1.f},
                             r.fxCount == 0 ? 30.f : 10.f,
                             r.fxCount == 0 ? physics::SplashSound::Thing : physics::SplashSound::None);
        if (r.fxCount > 0)
        {
            physics::flowSound(at, 0.8f);
        }
        ++r.fxCount;
    }
    state.st.rising = rising;
}

void addToScene()
{
    if (!sv.active)
    {
        update();
    }
    if (state.cells.empty() && state.models.empty())
    {
        return;
    }
    bool stale = state.modelsStale;
    for (const za::UniquePtr<FloodModel>& m : state.models)
    {
        stale |= m->epoch != brushes::slotEpoch();
    }
    if (stale)
    {
        makeModels();
    }
    const double now = realtime;
    for (const za::UniquePtr<FloodModel>& m : state.models)
    {
        if (!m->uploaded)
        {
            upload(*m);
        }
        if (!m->uploaded || cl_numvisedicts >= MAX_VISEDICTS)
        {
            continue;
        }
        const Rise& r = state.rises[static_cast<za::SizeT>(m->rise)];
        entity_t&   e = m->ent;
        e.model       = &m->mod;
        e.colormap    = vid.colormap;
        e.alpha       = ENTALPHA_DEFAULT;
        e.scale       = ENTSCALE_DEFAULT;
        for (int i = 0; i < 3; ++i)
        {
            e.origin[i] = 0.f;
            e.angles[i] = 0.f;
        }
        e.origin[2]                     = static_cast<float>(riseHeight(r, now) - r.level);
        cl_visedicts[cl_numvisedicts++] = &e;
    }
}

int contents(const float* p, int c)
{
    if (state.cells.empty() || (c != CONTENTS_EMPTY && c != CONTENTS_SOLID))
    {
        return c;
    }
    const glm::dvec3 q{p[0], p[1], p[2]};
    if (q.x < state.lo.x - cell || q.y < state.lo.y - cell || q.z < state.lo.z - cell || q.x > state.hi.x + cell ||
        q.y > state.hi.y + cell || q.z > state.hi.z + cell)
    {
        return c;
    }
    if (int carved = 0; c == CONTENTS_SOLID && (!hull::carvedContents(glm::vec3{q}, carved) || carved != CONTENTS_EMPTY))
    {
        return c; // (solid as compiled and not carved open: the rock round the crater)
    }
    const glm::ivec3 ci  = cellOf(q);
    const Cell*      hit = nullptr;
    auto             own = state.cells.find(keyOf(ci.x, ci.y, ci.z));
    if (own != state.cells.end())
    {
        hit = &own->second;
    }
    else
    {
        // A neighbour's (the part of a cell at the crater's wall whose middle is in the rock): solid as compiled.
        for (int n = 0; n < 6 && !hit; ++n)
        {
            glm::ivec3 d = ci;
            d[n >> 1] += (n & 1) ? -1 : 1;
            const auto it = state.cells.find(keyOf(d.x, d.y, d.z));
            if (it != state.cells.end())
            {
                hit = &it->second;
            }
        }
        if (hit && state.world && compiledAt(state.world, q) != CONTENTS_SOLID)
        {
            hit = nullptr;
        }
    }
    if (!hit)
    {
        return c;
    }
    const Rise& r = state.rises[hit->rise];
    return q.z < riseHeight(r, realtime) ? state.sources[hit->source].contents : c;
}

void settleNext()
{
    state.settle = true;
}

void reupload()
{
    for (const za::UniquePtr<FloodModel>& m : state.models)
    {
        m->uploaded = false;
        for (int i = 0; i <= TEXTYPE_COUNT; ++i)
        {
            m->mod.texofs[i] = 0;
        }
    }
}

bool isFloodModel(const qmodel_t* m)
{
    for (const za::UniquePtr<FloodModel>& fm : state.models)
    {
        if (&fm->mod == m)
        {
            return true;
        }
    }
    return false;
}

Stats stats()
{
    Stats s  = state.st;
    s.models = static_cast<int>(state.models.size());
    s.rising = 0;
    for (const Rise& r : state.rises)
    {
        s.rising += !r.settled && realtime - r.t0 < riseSeconds ? 1 : 0;
    }
    return s;
}

namespace
{

// `vr_geomod_water boxes`: each box, whether a liquid meets it, its carved cells and those next to a liquid.
void dumpBoxes()
{
    const qmodel_t* world = hull::carvedWorldModel();
    if (!world)
    {
        return;
    }
    Pieces pieces;
    gatherPieces(pieces);
    const za::Vector<glm::dvec3>& boxes = geomod::boxList();
    for (za::SizeT k = 0; k + 1 < boxes.size(); k += 2)
    {
        const bool       wet  = liquidIn(world->nodes, boxes[k] - cell, boxes[k + 1] + cell);
        int              open = 0, nextTo = 0;
        const glm::ivec3 a = cellOf(boxes[k]), b = cellOf(boxes[k + 1]);
        for (int x = a.x; wet && x <= b.x; ++x)
        {
            for (int y = a.y; y <= b.y; ++y)
            {
                for (int z = a.z; z <= b.z; ++z)
                {
                    const glm::dvec3 m = middleOf(glm::ivec3{x, y, z});
                    if (!carvedOpen(world, pieces, m))
                    {
                        continue;
                    }
                    ++open;
                    for (int n = 0; n < 6; ++n)
                    {
                        glm::dvec3 q = m;
                        q[n >> 1] += (n & 1) ? -cell : cell;
                        nextTo += worldtrace::isLiquid(compiledAt(world, q)) ? 1 : 0;
                    }
                }
            }
        }
        Con_Printf("geomodwater_box: %d (%.0f %.0f %.0f)-(%.0f %.0f %.0f) wet=%d open=%d nextto=%d\n",
                   static_cast<int>(k / 2),
                   boxes[k].x,
                   boxes[k].y,
                   boxes[k].z,
                   boxes[k + 1].x,
                   boxes[k + 1].y,
                   boxes[k + 1].z,
                   wet ? 1 : 0,
                   open,
                   nextTo);
    }
}

QVR_DEBUG_CMD void water_f()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "boxes"))
    {
        dumpBoxes();
        return;
    }
    update();
    const Stats s = stats();
    Con_Printf("geomodwater: side=%s floods=%d cells=%d polys=%d models=%d rising=%d builds=%d ms=%.2f hash=%08x\n",
               sv.active ? "server" : "replica",
               s.floods,
               s.cells,
               s.polys,
               s.models,
               s.rising,
               s.builds,
               s.ms,
               s.hash);
}

} // namespace

void registerTestCommands(); // (vr_geomodwater_test.cpp)

void registerCommands()
{
    Cmd_AddCommand("vr_geomod_water", water_f);
    registerTestCommands();
}

} // namespace qvr::geomodwater
