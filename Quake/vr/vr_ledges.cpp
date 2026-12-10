// vr_ledges.cpp -- the ledge map (vr_ledges.hpp): every ledge of each brush model, found once from the BSP, for
// climbing (vr_climb.cpp) to look holds up in instead of searching the space round the hand with traces.
//
// What a ledge is. The lip of a walkable top (a drawn face whose normal's z is at least minTopNormal; not sky, not a
// liquid's surface): an edge of the face with open space just beyond it, under the top's level (the top ends there:
// not a floor going on in the next face, not a wall rising from it), room for a hand over it (handRoom, at the hold),
// and a drop beyond it: going out square to the lip at a hand's height over the top, within edgeReach, a column from 2
// units over the top to minDrop under it with nothing in it. Steps down on the way out are passed over (a trim under
// the lip, the next rung down); a wall on the way ends it (no drop). So stairs aren't ledges (their treads come every
// 8 to 16 units down), nor are floors or walls; a rung, a beam or a thin wall's top is a ledge on each side that has a
// drop (a rung against a wall: its front and its ends).
//
// How it is found. For each brush model (the world, and each of its inline models "*N", in their own space), once:
// the edges of its walkable faces that pass the tests at their middle are joined when they lie on one line (the BSP
// splits faces, and one lip is often several faces' edges, split in different places: T-junctions don't matter here,
// the pieces are joined along the line); then along each line, every sampleStep units, the tests again, and runs of
// passing samples are the ledges (where one starts or ends between two samples: found to an eighth of a unit by
// halving). For each sample, also: how far out the drop starts (dropOut: a hand over the top takes a lip only this much
// less than edgeReach in), and how deep the top is from the lip in (up to maxDepth: the mantle's footing). The tests
// use the model's own hull 0 (what the hands' probes, Quake's point traces, collide with; clip brushes aren't in it),
// so another model's solid (a door over a world ledge, the world under a plat's lip) is checked when a hold is taken
// (vr_climb.cpp: the room over the hold, the drop, the line of sight).
//
// A clip brush is the mapper's word that a body doesn't go there, so a hold inside one is no ledge either (a map's way of
// making a wall flat: a trim behind a clip can be seen and touched, not climbed). A BSP keeps its clip brushes only in the
// bodies' hulls, grown by the box and merged with the rest, which can't say where one is; so the brushes come from the
// file's BRUSHLIST lump (qbsp -wrbrushes), read once for each map. A map compiled without it: its ledges as ever.
//
// A grid of 64-unit cells lists the ledges in each cell (a sorted vector of (cell, ledge)), for the ledges near a hand.
//
// Kept until the map changes (a different world model); a saved game of the same map keeps them. Not affected by
// vr_world_scale: a ledge is geometry, in map units.

#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "glquake.h"
#include "host.h"
#include "vr_engine_server.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_ledges.hpp"
#include "vr_box3d.hpp"
#include "vr_brushes.hpp"
#include "vr_hull.hpp"
#include "cvars/vr_cvars_climb.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "vr_jobs.hpp"
#include "vr_lines.hpp"
#include "vr_mem.hpp"
#include "vr_progs.hpp"
#include "vr_relight.hpp"

#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Algorithm/LowerBound.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Llround.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/Pair.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_zancle.hpp"
#include "vr_geom.hpp"


namespace qvr::ledges
{

namespace
{

// A ledge's tests' buffers: each task's own (a map's lip lines are tested on the game's thread pool, build).
struct LedgeScratch
{
    za::Vector<glm::vec2> rows[3]; // the open spans along three lines out from the lip (test: the drop)
    za::Vector<glm::vec2> under;   // the solid under the top, going in (test: the depth)
    za::Vector<glm::vec2> over;    // the open over it
};

using geom::vec;

// One model's clip brushes (the BSPX lump BRUSHLIST), in its own space: bounds and any slanted planes, inside all of them.
struct ClipBrushes
{
    struct Brush
    {
        glm::vec3 mins{0.f}, maxs{0.f};
        int       firstPlane{0}, planes{0};
    };
    za::Vector<Brush>     brushes;
    za::Vector<glm::vec4> planes;

    [[nodiscard]] bool contains(const glm::vec3& p) const
    {
        return za::anyOf(brushes.begin(),
                         brushes.end(),
                         [&](const Brush& b)
        {
            if (p.x <= b.mins.x || p.y <= b.mins.y || p.z <= b.mins.z || p.x >= b.maxs.x || p.y >= b.maxs.y ||
                p.z >= b.maxs.z)
            {
                return false;
            }
            for (int i = 0; i < b.planes; i++)
            {
                const glm::vec4& q = planes[static_cast<za::SizeT>(b.firstPlane + i)];
                if (q.x * p.x + q.y * p.y + q.z * p.z >= q.w)
                {
                    return false;
                }
            }
            return true;
        });
    }
};

// The world model the maps are of: the server's, else the client's (a remote client's replay looks holds up in the same
// maps, built from the same BSP: MP B8j part 2).
[[nodiscard]] const qmodel_t* worldModel()
{
    return sv.active && sv.worldmodel ? sv.worldmodel : cl.worldmodel;
}

// The current map's, by model number (the world 0, "*N" N), for the world model they were read for.
struct WorldClips
{
    char                                           world[MAX_QPATH]{};
    int                                            vertexes{0}, surfaces{0};
    ankerl::unordered_dense::map<int, ClipBrushes> models;
} worldClips;

// BRUSHLIST: for each model a header (version, the model's number, its brushes, their planes), then for each brush its
// bounds (6 floats), its contents and plane count (2 shorts), its planes (4 floats each: normal, distance).
void readClipBrushes(const qmodel_t* w)
{
    constexpr int contentsClip = -8; // (qbsp's BSPXBRUSHES_CONTENTS_CLIP)
    worldClips.models.clear();
    q_strlcpy(worldClips.world, w->name, sizeof(worldClips.world));
    worldClips.vertexes                   = w->numvertexes;
    worldClips.surfaces                   = w->numsurfaces;
    const za::Vector<unsigned char> lump  = relight::mapBspxLump(w->name, "BRUSHLIST");
    const unsigned char* const      d     = lump.data();
    const za::SizeT                 n     = lump.size();
    const auto                      i32At = [&](za::SizeT at)
    {
        int v = 0;
        ZA_MEMCPY(&v, d + at, 4);
        return v;
    };
    const auto f32At = [&](za::SizeT at)
    {
        float v = 0.f;
        ZA_MEMCPY(&v, d + at, 4);
        return v;
    };
    za::SizeT at = 0;
    while (at + 16 <= n)
    {
        const int version = i32At(at), modelNum = i32At(at + 4), brushCount = i32At(at + 8);
        at += 16;
        if (version != 1)
        {
            return;
        }
        ClipBrushes& out = worldClips.models[modelNum];
        for (int b = 0; b < brushCount && at + 28 <= n; b++)
        {
            ClipBrushes::Brush brush;
            brush.mins              = glm::vec3{f32At(at), f32At(at + 4), f32At(at + 8)};
            brush.maxs              = glm::vec3{f32At(at + 12), f32At(at + 16), f32At(at + 20)};
            short          contents = 0;
            unsigned short planes   = 0;
            ZA_MEMCPY(&contents, d + at + 24, 2);
            ZA_MEMCPY(&planes, d + at + 26, 2);
            at += 28;
            if (at + static_cast<za::SizeT>(planes) * 16 > n)
            {
                return;
            }
            brush.firstPlane = static_cast<int>(out.planes.size());
            brush.planes     = planes;
            if (contents == contentsClip)
            {
                for (int p = 0; p < planes; p++)
                {
                    const za::SizeT q = at + static_cast<za::SizeT>(p) * 16;
                    out.planes.pushBack(glm::vec4{f32At(q), f32At(q + 4), f32At(q + 8), f32At(q + 12)});
                }
                out.brushes.pushBack(brush);
            }
            at += static_cast<za::SizeT>(planes) * 16;
        }
    }
}

// The model's clip brushes (nullptr: none, or a map without the lump).
[[nodiscard]] const ClipBrushes* clipBrushesOf(const qmodel_t* model)
{
    const qmodel_t* w = worldModel();
    if (!w)
    {
        return nullptr;
    }
    if (ZA_STRCMP(worldClips.world, w->name) != 0 || worldClips.vertexes != w->numvertexes ||
        worldClips.surfaces != w->numsurfaces)
    {
        readClipBrushes(w);
    }
    const int  num = model->name[0] == '*' ? Q_atoi(model->name + 1) : 0;
    const auto it  = worldClips.models.find(num);
    return it != worldClips.models.end() && !it->second.brushes.empty() ? &it->second : nullptr;
}

// A model's hull 0, in its own space (and where its clip brushes are).
struct Hull
{
    hull_t*            hull;
    const ClipBrushes* clips;

    [[nodiscard]] bool solid(const glm::vec3& p) const
    {
        vec3_t v{p.x, p.y, p.z};
        return SV_HullPointContents(hull, hull->firstclipnode, v) == CONTENTS_SOLID;
    }

    [[nodiscard]] trace_t trace(const glm::vec3& a, const glm::vec3& b) const
    {
        trace_t tr;
        ZA_MEMSET(&tr, 0, sizeof(tr));
        tr.fraction = 1.f;
        tr.allsolid = true;
        vec3_t s{a.x, a.y, a.z}, e{b.x, b.y, b.z};
        VectorCopy(e, tr.endpos);
        SV_RecursiveHullCheck(hull, hull->firstclipnode, 0.f, 1.f, s, e, &tr);
        return tr;
    }

    // The parts of the line from `a` to `b` in solid, as fractions of it (in order).
    void spans(const glm::vec3& a, const glm::vec3& b, za::Vector<glm::vec2>& out) const
    {
        out.clear();
        spansOf(hull->firstclipnode, 0.f, 1.f, a, b, out);
    }
    void spansOf(int num, float f0, float f1, const glm::vec3& a, const glm::vec3& b, za::Vector<glm::vec2>& out) const
    {
        while (num >= 0)
        {
            const mclipnode_t& node  = hull->clipnodes[num];
            const mplane_t&    plane = hull->planes[node.planenum];
            const glm::vec3    p0 = a + (b - a) * f0, p1 = a + (b - a) * f1;
            const glm::vec3    n{plane.normal[0], plane.normal[1], plane.normal[2]};
            const float        d0 = glm::dot(n, p0) - plane.dist, d1 = glm::dot(n, p1) - plane.dist;
            if (d0 >= 0.f && d1 >= 0.f)
            {
                num = node.children[0];
                continue;
            }
            if (d0 < 0.f && d1 < 0.f)
            {
                num = node.children[1];
                continue;
            }
            const float fm    = f0 + (f1 - f0) * (d0 / (d0 - d1));
            const int   first = d0 < 0.f ? 1 : 0;
            spansOf(node.children[first], f0, fm, a, b, out);
            num = node.children[first ^ 1];
            f0  = fm;
        }
        if (num == CONTENTS_SOLID && f1 > f0)
        {
            if (!out.empty() && out.back().y >= f0 - 1e-6f)
            {
                out.back().y = f1;
            }
            else
            {
                out.emplaceBack(f0, f1);
            }
        }
    }

    // Nothing solid from `a` to `b`.
    [[nodiscard]] bool clear(const glm::vec3& a, const glm::vec3& b) const
    {
        const trace_t tr = trace(a, b);
        return !tr.allsolid && !tr.startsolid && tr.fraction >= 1.f;
    }
};

// A lip piece: an edge of a walkable face, the face's side of it in, `out` beyond it.
struct Piece
{
    glm::vec3 v0, v1;
    glm::vec3 out, normal;
};

// A line of lip: pieces joined. Points on it: `base` + `along` * s, the height rising `slope` a unit along.
struct Line
{
    glm::vec3 out, normal;
    glm::vec3 along;     // horizontal, square to `out` (out turned a quarter anticlockwise)
    float     offset;    // dot(xy, out) on the line
    float     z0, slope; // the height at s = 0, and its rise per unit of s
    float     s0, s1;    // the lip's extent

    [[nodiscard]] glm::vec3 at(float s) const
    {
        const glm::vec3 xy = out * offset + along * s;
        return {xy.x, xy.y, z0 + slope * s};
    }
};

// The height at `p` of the plane through `lip` with the normal `n` (a top).
[[nodiscard]] float topHeight(const glm::vec3& lip, const glm::vec3& n, const glm::vec3& p)
{
    return lip.z - (n.x * (p.x - lip.x) + n.y * (p.y - lip.y)) / n.z;
}

// The tests at a point of lip (see the top of the file).
struct LedgesTest
{
    bool   ok{false};
    Sample sample;
};

[[nodiscard]] LedgesTest test(const Hull& h, const Line& line, float s, LedgeScratch& scratch)
{
    LedgesTest       r;
    const glm::vec3  lip = line.at(s);
    const glm::vec3& o   = line.out;
    const glm::vec3  up{0.f, 0.f, 1.f};
    // The top ends here: open beyond it under its level, open over it just in.
    if (h.solid(lip + o * 0.5f - up) || h.solid(lip - o * 0.5f + up))
    {
        return r;
    }
    // The drop: going out (half a unit, then every unit to edgeReach), the first column with nothing from 2 over the
    // top to minDrop under it; a wall on the way there, at the hand's height over the top, and there is none. A column
    // is traced only where three lines out from the lip (near the column's foot, its middle, just under the top) are
    // in the open (spans): a floor or a step below, the usual miss, needs no trace.
    const float top                 = lip.z;
    float       dropOut             = -1.f;
    za::Vector<glm::vec2>(&rows)[3] = scratch.rows;
    const float     rowZ[3]         = {top - minDrop + 0.5f, top - 0.5f * minDrop, top - 1.f};
    const glm::vec3 near0 = lip + o * 0.5f, far0 = lip + o * edgeReach;
    for (int k = 0; k < 3; k++)
    {
        h.spans(glm::vec3{near0.x, near0.y, rowZ[k]}, glm::vec3{far0.x, far0.y, rowZ[k]}, rows[k]);
    }
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): sampling by a tuned step: a last-sample drift is harmless
    for (float u = 0.5f; u <= edgeReach + 1e-3f; u = u < 1.f ? 1.f : u + 1.f)
    {
        const float f       = (u - 0.5f) / (edgeReach - 0.5f);
        const auto  solidAt = [&](const za::Vector<glm::vec2>& sp)
        {
            return za::anyOf(sp.begin(), sp.end(), [&](const glm::vec2& x) {
                return f >= x.x - 1e-4f && f <= x.y + 1e-4f;
            });
        };
        if (solidAt(rows[0]) || solidAt(rows[1]) || solidAt(rows[2]))
        {
            continue;
        }
        const glm::vec3 p = lip + o * u;
        if (h.clear(p + up * 2.f, glm::vec3{p.x, p.y, top - minDrop}))
        {
            dropOut = u;
            break;
        }
    }
    if (dropOut < 0.f || (dropOut > 0.5f && !h.clear(lip + o * 0.5f + up * 2.f, lip + o * dropOut + up * 2.f)))
    {
        return r;
    }
    // Room for the hand over the hold.
    glm::vec3 hold = lip - o * holdInset;
    hold.z         = topHeight(lip, line.normal, hold);
    if (!h.clear(hold + up * 2.f, hold + up * (2.f + handRoom)))
    {
        return r;
    }
    // A clip brush there: the mapper says no body goes there, so no hand either.
    if (h.clips && h.clips->contains(hold + up * 2.f))
    {
        return r;
    }
    // The top's depth: going in from the lip (every unit, from half a unit in), as far as there's solid within 3 under
    // the top (its plane), and none 1 over it (a wall rising behind the top ends it: a rung against a wall is 8 deep,
    // not the wall's depth more). The solid along a line half a unit under the top, and along one 1 over it, found once
    // (spans): a point under the top in solid, or over it in the open, needs nothing more.
    const glm::vec3 inward = -o;
    const glm::vec3 from = lip + inward * 0.5f, to = lip + inward * (maxDepth + 0.5f);
    const auto      onPlane = [&](const glm::vec3& p, float dz)
    { return glm::vec3{p.x, p.y, topHeight(lip, line.normal, p) + dz}; };
    za::Vector<glm::vec2>& under = scratch.under;
    za::Vector<glm::vec2>& over  = scratch.over;
    h.spans(onPlane(from, -0.5f), onPlane(to, -0.5f), under);
    h.spans(onPlane(from, 1.f), onPlane(to, 1.f), over);
    const auto inSpans = [](const za::Vector<glm::vec2>& spans, float f)
    { return za::anyOf(spans.begin(), spans.end(), [&](const glm::vec2& sp) { return f > sp.x && f < sp.y; }); };
    float depth = 0.f;
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
    for (float d = 0.5f; d <= maxDepth; d += 1.f)
    {
        const float f = (d - 0.5f) / maxDepth; // along from..to
        if (inSpans(over, f))
        {
            break; // a wall
        }
        bool onTop = inSpans(under, f);
        if (!onTop)
        {
            const glm::vec3 p = lip + inward * d;
            const float     z = topHeight(lip, line.normal, p);
            const trace_t   t = h.trace(glm::vec3{p.x, p.y, z + 1.f}, glm::vec3{p.x, p.y, z - 4.f});
            onTop             = t.fraction < 1.f && t.endpos[2] >= z - 3.f;
        }
        if (!onTop)
        {
            break;
        }
        depth = d + 0.5f;
    }
    r.ok     = true;
    r.sample = Sample{dropOut, depth};
    return r;
}

// The lip pieces of the model's walkable faces.
void findPiecesIn(const qmodel_t* model, const Hull& h, int begin, int end, za::Vector<Piece>& pieces, int& faces)
{
    za::Vector<glm::vec3> poly;
    for (int i = begin; i < end; i++)
    {
        const msurface_t& surf = model->surfaces[model->firstmodelsurface + i];
        if (surf.flags & (SURF_DRAWSKY | SURF_DRAWTURB) || surf.numedges < 3)
        {
            continue;
        }
        glm::vec3 normal = vec(surf.plane->normal);
        if (surf.flags & SURF_PLANEBACK)
        {
            normal = -normal;
        }
        if (normal.z < minTopNormal)
        {
            continue;
        }
        faces++;
        poly.clear();
        glm::vec3 centre{0.f};
        for (int k = 0; k < surf.numedges; k++)
        {
            const int e = model->surfedges[surf.firstedge + k];
            const int v = static_cast<int>(e >= 0 ? model->edges[e].v[0] : model->edges[-e].v[1]);
            poly.pushBack(vec(model->vertexes[v].position));
            centre += poly.back();
        }
        centre /= static_cast<float>(poly.size());
        for (za::SizeT k = 0; k < poly.size(); k++)
        {
            const glm::vec3 v0 = poly[k], v1 = poly[(k + 1) % poly.size()];
            const glm::vec2 e{v1.x - v0.x, v1.y - v0.y};
            if (glm::length(e) < 0.25f)
            {
                continue;
            }
            glm::vec3       out = glm::normalize(glm::vec3{e.y, -e.x, 0.f});
            const glm::vec3 mid = 0.5f * (v0 + v1);
            if (glm::dot(glm::vec2{out}, glm::vec2{mid - centre}) < 0.f)
            {
                out = -out;
            }
            // A quick look (the middle and near the ends): most edges are between faces of one floor, or at a wall's
            // foot.
            const glm::vec3 down{0.f, 0.f, 1.f};
            const glm::vec3 along = (v1 - v0) / glm::distance(v0, v1) * 0.125f;
            if (h.solid(mid + out * 0.5f - down) && h.solid(v0 + along + out * 0.5f - down) &&
                h.solid(v1 - along + out * 0.5f - down))
            {
                continue;
            }
            pieces.pushBack(Piece{v0, v1, out, normal});
        }
    }
}

jobs::Site piecesSite{"ledge pieces"}; // (its parallelFor: vr_jobs_sites)

// The model's faces' pieces, found for runs of faces at once on the pool (each run into its own list, joined in the
// faces' order: the same pieces as on one thread; vrstart's floor faces, three hull 0 point tests an edge: 110 ms on
// one thread).
void findPieces(const qmodel_t* model, const Hull& h, za::Vector<Piece>& pieces, int& faces)
{
    constexpr int runFaces = 2048;
    struct Run
    {
        za::Vector<Piece> pieces;
        int               faces{0};
    };
    za::Vector<Run> runs(static_cast<za::SizeT>((model->nummodelsurfaces + runFaces - 1) / runFaces));
    jobs::parallelFor(piecesSite,
                      runs.size(),
                      1,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT r = begin; r < end; ++r)
        {
            const int first = static_cast<int>(r) * runFaces;
            findPiecesIn(model, h, first, za::min(model->nummodelsurfaces, first + runFaces), runs[r].pieces, runs[r].faces);
        }
    });
    for (const Run& r : runs)
    {
        pieces.emplaceBackRange(r.pieces.data(), r.pieces.size());
        faces += r.faces;
    }
}

// The pieces joined into lines (those on one line, the same way out, touching or overlapping).
void joinPieces(const za::Vector<Piece>& pieces, za::Vector<Line>& lines)
{
    struct Keyed
    {
        za::Array<za::I64, 4> key;
        Line                  line;
    };
    za::Vector<Keyed> keyed;
    keyed.reserve(pieces.size());
    for (const Piece& p : pieces)
    {
        Line l{};
        l.out    = p.out;
        l.normal = p.normal;
        l.along  = glm::vec3{-p.out.y, p.out.x, 0.f};
        l.offset = glm::dot(glm::vec2{p.v0}, glm::vec2{p.out});
        float a = glm::dot(glm::vec2{p.v0}, glm::vec2{l.along}), b = glm::dot(glm::vec2{p.v1}, glm::vec2{l.along});
        float za = p.v0.z, zb = p.v1.z;
        if (a > b)
        {
            za::genericSwap(a, b);
            za::genericSwap(za, zb);
        }
        l.slope      = b - a > 1e-4f ? (zb - za) / (b - a) : 0.f;
        l.z0         = za - l.slope * a;
        l.s0         = a;
        l.s1         = b;
        const auto q = [](float v, float scale) { return static_cast<za::I64>(za::llround(v * scale)); };
        keyed.pushBack(
            Keyed{{q(za::atan2(p.out.y, p.out.x), 2000.f), q(l.offset, 8.f), q(l.z0, 8.f), q(l.slope, 1000.f)}, l});
    }
    za::quickSort(keyed.begin(), keyed.end(), [](const Keyed& x, const Keyed& y) {
        return x.key != y.key ? x.key < y.key : x.line.s0 < y.line.s0;
    });
    for (za::SizeT i = 0; i < keyed.size();)
    {
        Line      line = keyed[i].line;
        za::SizeT j    = i + 1;
        for (; j < keyed.size() && keyed[j].key == keyed[i].key; j++)
        {
            const Line& next = keyed[j].line;
            if (next.s0 <= line.s1 + 0.05f)
            {
                line.s1 = za::max(line.s1, next.s1);
                continue;
            }
            lines.pushBack(line);
            line = next;
        }
        lines.pushBack(line);
        i = j;
    }
}

// The ledges along a line: runs of samples that pass the tests.
// A line's ledges: its edges (their first samples counted in `samples`) and their samples.
void lineLedges(const Hull& h, const Line& line, za::Vector<Edge>& edges, za::Vector<Sample>& samples, LedgeScratch& scratch)
{
    const float length = line.s1 - line.s0;
    if (length < 0.25f)
    {
        return;
    }
    constexpr float        endInset = 0.125f; // the tests just inside the lip's ends (not on a corner's planes)
    const auto             sAt      = [&](float t) { return line.s0 + za::clamp(t, endInset, length - endInset); };
    const int              count    = static_cast<int>(za::ceil(length / sampleStep - 1e-4f)) + 1;
    za::Vector<LedgesTest> tests(static_cast<za::SizeT>(count));
    za::Vector<float>      ts(static_cast<za::SizeT>(count));
    // Every fourth sample first, then those between: one between two that agree (the ledge or not, how far out the drop
    // starts, how deep the top is) is the same, else it is tested too. (A feature narrower than a few units along a
    // lip, between two samples that agree, is left out: a gap in a railing too narrow for a hand; the checks when a
    // hold is taken see what is there.)
    const auto same = [](const LedgesTest& x, const LedgesTest& y)
    { return x.ok == y.ok && (!x.ok || (x.sample.dropOut == y.sample.dropOut && x.sample.depth == y.sample.depth)); };
    for (int i = 0; i < count; i++)
    {
        ts[i] = za::min(static_cast<float>(i) * sampleStep, length);
        if (i % 4 == 0 || i == count - 1)
        {
            tests[i] = test(h, line, sAt(ts[i]), scratch);
        }
    }
    for (const int stride : {2, 1})
    {
        for (int i = stride; i < count - 1; i += 2 * stride)
        {
            const int lo = i - stride, hi = za::min(i + stride, count - 1);
            tests[i] = same(tests[lo], tests[hi]) ? tests[lo] : test(h, line, sAt(ts[i]), scratch);
        }
    }
    // Where the tests change between two samples: halved three times (to an eighth of a unit).
    const auto boundary = [&](float okT, float badT)
    {
        for (int k = 0; k < 3; k++)
        {
            const float mid                                    = 0.5f * (okT + badT);
            (test(h, line, sAt(mid), scratch).ok ? okT : badT) = mid;
        }
        return okT;
    };
    const float stretch = za::sqrt(1.f + line.slope * line.slope); // a unit along s is this long along the lip
    for (int i = 0; i < count;)
    {
        if (!tests[i].ok)
        {
            i++;
            continue;
        }
        int j = i;
        while (j + 1 < count && tests[j + 1].ok)
        {
            j++;
        }
        const float start = i > 0 ? boundary(ts[i], ts[i - 1]) : 0.f;
        const float end   = j + 1 < count ? boundary(ts[j], ts[j + 1]) : length;
        if (end - start >= 0.25f)
        {
            Edge e;
            e.a               = line.at(line.s0 + start);
            const glm::vec3 b = line.at(line.s0 + end);
            e.len             = glm::distance(e.a, b);
            e.dir             = e.len > 1e-4f ? (b - e.a) / e.len : line.along;
            e.out             = line.out;
            e.normal          = line.normal;
            e.firstSample     = static_cast<int>(samples.size());
            e.samples         = j - i + 1;
            e.sampleStart     = (ts[i] - start) * stretch;
            e.spacing         = sampleStep * stretch;
            for (int k = i; k <= j; k++)
            {
                samples.pushBack(tests[k].sample);
            }
            e.mins = glm::min(e.a, b);
            e.maxs = glm::max(e.a, b);
            edges.pushBack(e);
        }
        i = j + 1;
    }
}

jobs::Site linesSite{"ledge lines"}; // (its parallelFor: vr_jobs_sites)
za::U32    lastSerial = 0;           // the last map made's Map::serial (build, the main thread)

[[nodiscard]] za::UniquePtr<Map> build(const qmodel_t* model)
{
    auto map          = za::makeUnique<Map>();
    map->serial       = ++lastSerial;
    const double t0   = Sys_DoubleTime();
    hull_t*      hull = const_cast<hull_t*>(&model->hulls[0]);
    if (model->type == mod_brush && hull->clipnodes && hull->planes && model->surfaces)
    {
        const Hull        h{hull, clipBrushesOf(model)};
        za::Vector<Piece> pieces;
        findPieces(model, h, pieces, map->faces);
        map->pieces = static_cast<int>(pieces.size());
        za::Vector<Line> lines;
        joinPieces(pieces, lines);
        map->lines = static_cast<int>(lines.size());
        // The lines tested on the pool, each into its own lists, joined in their order (the same map as on one thread).
        struct Out
        {
            za::Vector<Edge>   edges;
            za::Vector<Sample> samples;
        };
        za::Vector<Out> outs(lines.size());
        jobs::parallelFor(linesSite,
                          lines.size(),
                          4,
                          [&](za::SizeT begin, za::SizeT end)
        {
            LedgeScratch scratch;
            for (za::SizeT i = begin; i < end; ++i)
            {
                lineLedges(h, lines[i], outs[i].edges, outs[i].samples, scratch);
            }
        });
        for (const Out& o : outs)
        {
            const int base = static_cast<int>(map->samples.size());
            for (Edge e : o.edges)
            {
                e.firstSample += base;
                map->edges.pushBack(e);
            }
            map->samples.emplaceBackRange(o.samples.data(), o.samples.size());
        }
    }
    map->finish();
    map->ms = (Sys_DoubleTime() - t0) * 1000.0;
    return map;
}

// The maps made, by model name ("*N" for the world's inline models), for the world model they were made with.
struct Cache
{
    char                                                         world[MAX_QPATH]{};
    int                                                          vertexes{0}, surfaces{0};
    ankerl::unordered_dense::map<za::String, za::UniquePtr<Map>> maps;
} cache;

[[nodiscard]] bool cacheCurrent()
{
    const qmodel_t* w = worldModel();
    return w && !ZA_STRCMP(cache.world, w->name) && cache.vertexes == w->numvertexes && cache.surfaces == w->numsurfaces;
}

int dropped   = 0; // generation()
int forgotten = 0; // forgets()

void resetCache()
{
    dropped++;
    cache.maps.clear();
    cache.world[0] = 0;
    if (const qmodel_t* w = worldModel())
    {
        q_strlcpy(cache.world, w->name, sizeof(cache.world));
        cache.vertexes = w->numvertexes;
        cache.surfaces = w->numsurfaces;
    }
}

// Whether `model` is the world or one of its inline models (the ones built from the map's BSP).
[[nodiscard]] bool fromThisMap(const qmodel_t* model)
{
    const qmodel_t* w = worldModel();
    return model && model->type == mod_brush && w &&
           (model == w || (qvr::modelmeta::has(model, qvr::modelmeta::Trait::Submodel) && model->surfaces == w->surfaces) ||
            qvr::brushes::isRuntime(model)); // (a box made in the game: vr_brushes.cpp)
}

// Totals over the maps made (vr_ledges, and the load's line with developer or vr_climb_debug).
void printStats(const char* when)
{
    int        edges = 0, samples = 0;
    za::SizeT  bytes  = 0;
    double     ms     = 0.0;
    float      length = 0.f;
    const Map* world  = nullptr;
    const auto maps = qza::sortedByKey(cache.maps); // (in the names' order, as a std::map had them: the sums and the hash)
    for (const auto* entry : maps)
    {
        const auto& [name, m] = *entry;
        edges += static_cast<int>(m->edges.size());
        samples += static_cast<int>(m->samples.size());
        bytes += m->bytes();
        ms += m->ms;
        for (const Edge& e : m->edges)
        {
            length += e.len;
        }
        if (worldModel() && name == worldModel()->name)
        {
            world = m.get();
        }
    }
    Con_Printf("ledges%s: %s: %d models, %d ledges (%.0f units of lip), %d samples, %.1f KB, built in %.1f ms",
               when,
               cache.world,
               static_cast<int>(cache.maps.size()),
               edges,
               length,
               samples,
               static_cast<double>(bytes) / 1024.0,
               ms);
    if (world)
    {
        Con_Printf("; the world: %d walkable faces, %d lip pieces in %d lines, %d ledges, %.1f ms",
                   world->faces,
                   world->pieces,
                   world->lines,
                   static_cast<int>(world->edges.size()),
                   world->ms);
    }
    // Their contents' hash (FNV-1a: the same on the pool and on one thread).
    za::U32    hash = 2166136261u;
    const auto add  = [&hash](const void* data, za::SizeT size)
    {
        for (za::SizeT i = 0; i < size; i++)
        {
            hash = (hash ^ static_cast<const unsigned char*>(data)[i]) * 16777619u;
        }
    };
    for (const auto* entry : maps)
    {
        const auto& m = entry->second;
        add(m->edges.data(), m->edges.size() * sizeof(Edge));
        add(m->samples.data(), m->samples.size() * sizeof(Sample));
    }
    Con_Printf("; hash %08x\n", static_cast<unsigned>(hash));
}

void ledges_f()
{
    if (!sv.active || !sv.worldmodel)
    {
        Con_Printf("vr_ledges: no map\n");
        return;
    }
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "rebuild"))
    {
        resetCache();
    }
    (void)of(sv.worldmodel);
    for (int i = 1; i < sv.worldmodel->numsubmodels; i++)
    {
        (void)of(Mod_ForName(va("*%d", i), false));
    }
    printStats("");
}

} // namespace

namespace
{

// propLedges: how far the walkable top of a prop goes in from `from` (on the edge `edge` of face `f`), horizontally
// against `out`, across face after face (up to maxDepth).
[[nodiscard]] float topDepth(const box3d::ClimbShape& shape,
                             const box3d::ClimbBody&  body,
                             int                      f,
                             int                      edge,
                             glm::vec3                from,
                             const glm::vec3&         out)
{
    const auto point = [&](int corner)
    {
        return body.origin + body.turn * shape.points[static_cast<za::SizeT>(shape.corner[static_cast<za::SizeT>(corner)])];
    };
    float walked = 0.f;
    for (int hop = 0; hop < 16 && walked < maxDepth; hop++)
    {
        const box3d::ClimbShape::Face& face = shape.faces[static_cast<za::SizeT>(f)];
        const glm::vec3                n    = body.turn * face.normal;
        if (n.z < minTopNormal)
        {
            break;
        }
        const glm::vec3 w{-out.x, -out.y, (out.x * n.x + out.y * n.y) / n.z}; // in along the face, a unit horizontally
        glm::vec3       centre{0.f};
        for (int k = 0; k < face.count; k++)
        {
            centre += point(face.first + k);
        }
        centre /= static_cast<float>(face.count);
        float exit     = 1e9f;
        int   exitEdge = -1;
        for (int j = 0; j < face.count; j++)
        {
            if (j == edge)
            {
                continue;
            }
            const glm::vec3 pj = point(face.first + j), qj = point(face.first + (j + 1) % face.count);
            glm::vec3       inward = glm::cross(n, qj - pj);
            if (glm::dot(inward, centre - pj) < 0.f)
            {
                inward = -inward;
            }
            const float along = glm::dot(w, inward);
            if (along < -1e-6f)
            {
                const float s = glm::dot(pj - from, inward) / along;
                if (s > -1e-3f && s < exit)
                {
                    exit     = s;
                    exitEdge = j;
                }
            }
        }
        if (exitEdge < 0)
        {
            break;
        }
        walked += za::max(0.f, exit);
        from += w * za::max(0.f, exit);
        // On across that edge: the face beyond, entered by its edge back to this one.
        const int                      next = shape.across[static_cast<za::SizeT>(face.first + exitEdge)];
        const box3d::ClimbShape::Face& nf   = shape.faces[static_cast<za::SizeT>(next)];
        edge                                = -1;
        for (int j = 0; j < nf.count; j++)
        {
            if (shape.across[static_cast<za::SizeT>(nf.first + j)] == f)
            {
                edge = j;
            }
        }
        f = next;
    }
    return za::min(walked, maxDepth);
}

// propLedges: a lip shorter than this is none (a cut corner's sliver of an edge).
static constexpr float minPropLip = 2.f;

// propLedges: how far out past the lip (from `a`, `len` along `dir`, out along `out`) the prop reaches between the
// heights `lo` and `hi`, beside the lip only (a unit of slack at its ends): its points there and its edges' crossings
// at `lo` (a convex piece reaches out furthest at one of them). Zero or more.
[[nodiscard]] float dropFlare(
    const box3d::ClimbShape& shape,
    const box3d::ClimbBody&  body,
    const glm::vec3&         a,
    const glm::vec3&         dir,
    float                    len,
    const glm::vec3&         out,
    float                    hi,
    float                    lo)
{
    float      most  = 0.f;
    const auto reach = [&](const glm::vec3& q)
    {
        const float along = glm::dot(q - a, dir);
        if (along > -1.f && along < len + 1.f)
        {
            most = za::max(most, glm::dot(q - a, out));
        }
    };
    const auto point = [&](int i) { return body.origin + body.turn * shape.points[static_cast<za::SizeT>(i)]; };
    for (za::SizeT i = 0; i < shape.points.size(); i++)
    {
        const glm::vec3 q = point(static_cast<int>(i));
        if (q.z >= lo && q.z <= hi)
        {
            reach(q);
        }
    }
    for (const box3d::ClimbShape::Face& face : shape.faces)
    {
        for (int k = 0; k < face.count; k++)
        {
            const glm::vec3 p = point(shape.corner[static_cast<za::SizeT>(face.first + k)]);
            const glm::vec3 q = point(shape.corner[static_cast<za::SizeT>(face.first + (k + 1) % face.count)]);
            if ((p.z - lo) * (q.z - lo) < 0.f)
            {
                reach(p + (q - p) * ((lo - p.z) / (q.z - p.z)));
            }
        }
    }
    return most;
}

} // namespace

void propLedges(int                      num,
                const box3d::ClimbShape& shape,
                const box3d::ClimbBody&  body,
                const glm::vec3&         mins,
                const glm::vec3&         maxs,
                Map&                     out,
                za::Vector<int>&         nums)
{
    constexpr int                    maxCorners = 64;
    za::Array<glm::vec3, maxCorners> p{};
    for (const box3d::ClimbShape::Face& face : shape.faces)
    {
        const glm::vec3 n = body.turn * face.normal;
        if (n.z < minTopNormal || face.count < 3 || face.count > maxCorners)
        {
            continue;
        }
        glm::vec3 centre{0.f}, lo{1e9f}, hi{-1e9f};
        for (int k = 0; k < face.count; k++)
        {
            p[k] = body.origin +
                   body.turn * shape.points[static_cast<za::SizeT>(shape.corner[static_cast<za::SizeT>(face.first + k)])];
            centre += p[k];
            lo = glm::min(lo, p[k]);
            hi = glm::max(hi, p[k]);
        }
        if (lo.x > maxs.x || lo.y > maxs.y || lo.z > maxs.z || hi.x < mins.x || hi.y < mins.y || hi.z < mins.z)
        {
            continue;
        }
        centre /= static_cast<float>(face.count);
        // A bevel is walkable too, but its plane stops where the main top begins. Extending that plane inward
        // made a crate's apparent top rise with arm extension (and depended on which bevel the hand reached).
        // Use the most upright connected walkable face for the lip's top plane; retain its outer boundary.
        const box3d::ClimbShape::Face* top       = &face;
        glm::vec3                      topNormal = n;
        for (int pass = 0; pass < maxCorners; pass++)
        {
            const box3d::ClimbShape::Face* next = top;
            for (int j = 0; j < top->count; j++)
            {
                const auto& adjacent = shape.faces[static_cast<za::SizeT>(shape.across[static_cast<za::SizeT>(top->first + j)])];
                const glm::vec3 normal = body.turn * adjacent.normal;
                if (normal.z > topNormal.z + 1e-4f)
                {
                    next      = &adjacent;
                    topNormal = normal;
                }
            }
            if (next == top)
            {
                break;
            }
            top = next;
        }
        const glm::vec3 topPoint = body.origin +
                                   body.turn *
                                       shape.points[static_cast<za::SizeT>(shape.corner[static_cast<za::SizeT>(top->first)])];
        for (int k = 0; k < face.count; k++)
        {
            glm::vec3 a = p[k], b = p[(k + 1) % face.count];
            float     len = glm::distance(a, b);
            const glm::vec3
                m = body.turn *
                    shape.faces[static_cast<za::SizeT>(shape.across[static_cast<za::SizeT>(face.first + k)])].normal;
            if (len < 1.f || m.z >= minTopNormal)
            {
                continue; // (a crease between two tops: the top goes on beyond it)
            }
            glm::vec3 dir = (b - a) / len;
            glm::vec3 o{dir.y, -dir.x, 0.f}; // horizontal, square to the lip,
            if (glm::length(o) < 0.3f)
            {
                continue;
            }
            o = glm::normalize(o);
            if (glm::dot(o, 0.5f * (a + b) - centre) < 0.f)
            {
                o = -o; // away from the top
            }
            if (glm::dot(glm::vec2{dir}, glm::vec2{-o.y, o.x}) < 0.f)
            {
                za::genericSwap(a, b); // (`dir` along `out` turned a quarter anticlockwise, as the map's)
                dir = -dir;
            }
            // Only a bevel's (a narrow chamfer: a lift of a few units) takes the top's plane: a long walkable slope
            // (a wedge's, a ramp's) keeps its own lip, or the hold would float above it by the slope's height.
            static constexpr float maxBevelLift = 6.f;
            const float az = topPoint.z -
                             (topNormal.x * (a.x - topPoint.x) + topNormal.y * (a.y - topPoint.y)) / topNormal.z;
            const float bz = topPoint.z -
                             (topNormal.x * (b.x - topPoint.x) + topNormal.y * (b.y - topPoint.y)) / topNormal.z;
            if (za::max(ZA_MATH_FABSF(az - a.z), ZA_MATH_FABSF(bz - b.z)) <= maxBevelLift)
            {
                a.z = az;
                b.z = bz;
            }
            len = glm::distance(a, b);
            if (len < minPropLip)
            {
                continue; // (a sliver: a cut corner's edge, lifted to the top's plane)
            }
            dir                   = (b - a) / len;
            const glm::vec3 eMins = glm::min(a, b), eMaxs = glm::max(a, b);
            if (eMins.x > maxs.x || eMins.y > maxs.y || eMins.z > maxs.z || eMaxs.x < mins.x || eMaxs.y < mins.y ||
                eMaxs.z < mins.z)
            {
                continue;
            }
            glm::vec3 down = glm::cross(m, dir);
            if (down.z > 0.f)
            {
                down = -down;
            }
            if (down.z > -0.3f)
            {
                continue; // (the face beyond hardly falls away)
            }
            // The drop: how far the prop's own side reaches out past the lip over minDrop under it (dropFlare). Not the
            // face beyond's slope taken all the way down: a hull's cut corner (a sliver of a steep face under a lying
            // crate's end) made the whole end no ledge.
            const float dropOut = 0.5f + dropFlare(shape, body, a, dir, len, o, eMaxs.z, eMins.z - minDrop);
            if (dropOut > edgeReach)
            {
                continue;
            }
            // The top's depth from the middle of the lip, in square to it (horizontally, along the top): across this
            // face and on across the walkable faces beyond (a bevelled lip's strip, then the top), to where the top ends.
            const float depth = topDepth(shape, body, static_cast<int>(&face - shape.faces.data()), k, 0.5f * (a + b), o);
            Edge e;
            e.a           = a;
            e.dir         = dir;
            e.len         = len;
            e.out         = o;
            e.normal      = topNormal;
            e.firstSample = static_cast<int>(out.samples.size());
            e.samples     = 1;
            e.sampleStart = 0.f;
            e.spacing     = za::max(len, sampleStep);
            e.mins        = eMins;
            e.maxs        = eMaxs;
            out.edges.pushBack(e);
            out.samples.pushBack(Sample{dropOut, za::max(0.f, depth)});
            nums.pushBack(num);
        }
    }
}

const Sample& Map::sampleAt(const Edge& e, float t) const
{
    const int i = za::clamp(static_cast<int>(za::lround((t - e.sampleStart) / e.spacing)), 0, e.samples - 1);
    return samples[static_cast<za::SizeT>(e.firstSample + i)];
}

namespace
{

[[nodiscard]] glm::ivec3 cellOf(const glm::vec3& p, float size)
{
    return glm::ivec3{glm::floor(p / size)};
}

[[nodiscard]] za::U64 keyOf(const glm::ivec3& c)
{
    const auto part = [](int v) { return static_cast<za::U64>(static_cast<za::U32>(v) & 0x1fffffu); };
    return (part(c.x) << 42) | (part(c.y) << 21) | part(c.z);
}

// Show Ledges' buffers (debugDraw, the main thread).
struct DrawScratch
{
    Map             props; // the solid props' ledges as they lie now
    za::Vector<int> nums;  // and each one's prop
    auto            members()
    {
        return mem::list(props, nums);
    }
};
mem::Scratch<DrawScratch> drawScratch{"ledges draw"};

} // namespace

void Map::finish()
{
    cells.clear();
    for (za::SizeT i = 0; i < edges.size(); i++)
    {
        const glm::ivec3 lo = cellOf(edges[i].mins, cellSize), hi = cellOf(edges[i].maxs, cellSize);
        for (int x = lo.x; x <= hi.x; x++)
        {
            for (int y = lo.y; y <= hi.y; y++)
            {
                for (int z = lo.z; z <= hi.z; z++)
                {
                    cells.emplaceBack(keyOf(glm::ivec3{x, y, z}), static_cast<int>(i));
                }
            }
        }
    }
    za::quickSort(cells.begin(), cells.end());
    seen.clear();
    seen.resize(edges.size(), 0u);
    stamp = 0;
}

void Map::nearby(const glm::vec3& mins, const glm::vec3& maxs, za::Vector<int>& out) const
{
    if (edges.empty())
    {
        return;
    }
    if (++stamp == 0)
    {
        za::fill(seen, 0u);
        stamp = 1;
    }
    const glm::ivec3 lo = cellOf(mins, cellSize), hi = cellOf(maxs, cellSize);
    for (int x = lo.x; x <= hi.x; x++)
    {
        for (int y = lo.y; y <= hi.y; y++)
        {
            for (int z = lo.z; z <= hi.z; z++)
            {
                const za::U64 key = keyOf(glm::ivec3{x, y, z});
                auto          it  = za::lowerBound(cells.begin(), cells.end(), za::makePair(key, 0));
                for (; it != cells.end() && it->first == key; ++it)
                {
                    const Edge& e = edges[static_cast<za::SizeT>(it->second)];
                    if (seen[static_cast<za::SizeT>(it->second)] == stamp || e.mins.x > maxs.x || e.mins.y > maxs.y ||
                        e.mins.z > maxs.z || e.maxs.x < mins.x || e.maxs.y < mins.y || e.maxs.z < mins.z)
                    {
                        continue;
                    }
                    seen[static_cast<za::SizeT>(it->second)] = stamp;
                    out.pushBack(it->second);
                }
            }
        }
    }
}

za::SizeT Map::bytes() const
{
    return sizeof(Map) + edges.capacity() * sizeof(Edge) + samples.capacity() * sizeof(Sample) +
           cells.capacity() * sizeof(cells[0]) + seen.capacity() * sizeof(za::U32);
}

int generation()
{
    return dropped;
}

void forget(const qmodel_t* model)
{
    if (!model)
    {
        return;
    }
    const auto it = cache.maps.find(za::String{model->name});
    if (it != cache.maps.end())
    {
        cache.maps.erase(it);
        forgotten++;
    }
}

int forgets()
{
    return forgotten;
}

bool alive(const Map* m, za::U32 serial)
{
    for (const auto& kv : cache.maps)
    {
        if (kv.second.get() == m)
        {
            return m->serial == serial;
        }
    }
    return false;
}

const Map* of(const qmodel_t* model)
{
    if (!fromThisMap(model))
    {
        return nullptr;
    }
    if (!cacheCurrent())
    {
        resetCache();
    }
    auto it = cache.maps.find(model->name);
    if (it == cache.maps.end())
    {
        it                  = cache.maps.emplace(model->name, build(model)).first;
        it->second->ofWorld = model == worldModel();
    }
    return it->second.get();
}

bool carvedAway(const Map& m, const glm::vec3& lip)
{
    return hull::carvedReach(lip, lip) && m.ofWorld;
}

const Map* world()
{
    return of(worldModel());
}

void afterLoad()
{
    if (!sv.worldmodel)
    {
        return;
    }
    const bool fresh = !cacheCurrent();
    if (fresh)
    {
        resetCache();
    }
    (void)of(sv.worldmodel);
    for (int i = 1; i < sv.worldmodel->numsubmodels; i++)
    {
        (void)of(Mod_ForName(va("*%d", i), false));
    }
    if (fresh && (developer.value || vr_climb_debug.value))
    {
        printStats(" (map load)");
    }
}

void init()
{
    Cmd_AddCommand("vr_ledges", ledges_f);
}

void debugDraw()
{
    if (!vr_debug_ledges.value || !sv.active || !sv.worldmodel || cls.state != ca_connected)
    {
        return;
    }
    progs::ServerVm serverVm;
    const glm::vec3 eye   = vec(r_refdef.vieworg);
    const float     range = za::max(64.f, vr_debug_ledges.value > 1.f ? vr_debug_ledges.value : 512.f);
    const glm::vec3 lipColour{0.2f, 1.f, 0.3f}, trimColour{1.f, 0.9f, 0.1f}, moverColour{1.f, 0.45f, 0.9f};
    za::Vector<int> nearby;
    const auto      drawMap = [&](const Map& m, const glm::vec3& offset, bool mover)
    {
        nearby.clear();
        m.nearby(eye - offset - glm::vec3{range}, eye - offset + glm::vec3{range}, nearby);
        for (const int i : nearby)
        {
            const Edge&     e = m.edges[static_cast<za::SizeT>(i)];
            const glm::vec3 a = e.a + offset, b = e.point(e.len) + offset;
            const glm::vec3 base = mover ? moverColour : lipColour;
            // (geomodledge: a world ledge reaching a carved box is drawn in 8-unit pieces, those carved away left out)
            const bool carved = m.ofWorld && hull::carvedReach(e.mins, e.maxs);
            if (!carved)
            {
                lines::glow(a, b, 0.8f, glm::vec4{base, 1.f}, glm::vec4{base, 1.f});
            }
            // Every 8 units: the way out (a tick, yellow where the drop starts further out than 2 units: a trim, a rung
            // below), and the top's depth in (grey; a short stub for a top deeper than maxDepth).
            // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
            for (float t = 0.f; t <= e.len + 1e-3f; t += 8.f)
            {
                const float at = za::min(t, e.len);
                if (carved)
                {
                    const float next = za::min(t + 8.f, e.len);
                    if (carvedAway(m, e.point(at)))
                    {
                        continue;
                    }
                    if (next > at && !carvedAway(m, e.point(next)))
                    {
                        lines::glow(e.point(at) + offset,
                                    e.point(next) + offset,
                                    0.8f,
                                    glm::vec4{base, 1.f},
                                    glm::vec4{base, 1.f});
                    }
                }
                const Sample&   s    = m.sampleAt(e, at);
                const glm::vec3 p    = e.point(at) + offset;
                const glm::vec3 tick = s.dropOut > 2.f ? trimColour : base;
                lines::glow(p, p + e.out * 4.f, 0.6f, glm::vec4{tick, 1.f}, glm::vec4{tick, 0.6f});
                // (a top deeper than the map measures: a short stub)
                const float depth = s.depth >= maxDepth ? 6.f : s.depth;
                lines::line(p,
                            p - e.out * depth,
                            0.3f,
                            glm::vec4{0.85f, 0.85f, 0.85f, 0.8f},
                            glm::vec4{0.85f, 0.85f, 0.85f, 0.2f});
            }
        }
    };
    if (const Map* world = of(sv.worldmodel))
    {
        drawMap(*world, glm::vec3{0.f}, false);
    }
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t*  ent   = EDICT_NUM(i);
        const int index = static_cast<int>(ent->v.modelindex);
        if (ent->free || static_cast<int>(ent->v.solid) != SOLID_BSP || index <= 0 || index >= MAX_MODELS)
        {
            continue;
        }
        if (const Map* m = of(sv.models[index]))
        {
            drawMap(*m, vec(ent->v.origin), true);
        }
    }
    // The solid props' ledges as they lie now (vr_climb_props), orange; their ticks every 8 units as above.
    if (vr_climb_props.value != 0.f)
    {
        const glm::vec3  propColour{1.f, 0.55f, 0.1f};
        Map&             props = drawScratch.props;
        za::Vector<int>& nums  = drawScratch.nums;
        props.edges.clear();
        props.samples.clear();
        nums.clear();
        for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
        {
            box3d::ClimbBody body;
            if (const box3d::ClimbShape* shape = box3d::climbShape(i, body);
                shape && glm::distance(body.origin, eye) < range + 64.f)
            {
                propLedges(i, *shape, body, eye - glm::vec3{range}, eye + glm::vec3{range}, props, nums);
            }
        }
        for (const Edge& e : props.edges)
        {
            const Sample& s = props.sampleAt(e, 0.f);
            lines::glow(e.a, e.point(e.len), 0.8f, glm::vec4{propColour, 1.f}, glm::vec4{propColour, 1.f});
            // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
            for (float t = 0.f; t <= e.len + 1e-3f; t += 8.f)
            {
                const glm::vec3 q    = e.point(za::min(t, e.len));
                const glm::vec3 tick = s.dropOut > 2.f ? trimColour : propColour;
                lines::glow(q, q + e.out * 4.f, 0.6f, glm::vec4{tick, 1.f}, glm::vec4{tick, 0.6f});
                lines::line(q,
                            q - e.out * za::min(s.depth, maxDepth),
                            0.3f,
                            glm::vec4{0.85f, 0.85f, 0.85f, 0.8f},
                            glm::vec4{0.85f, 0.85f, 0.85f, 0.2f});
            }
        }
    }
}

} // namespace qvr::ledges
