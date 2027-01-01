#include <stdint.h>
#include <stdio.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_defs.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "bspfile.h"
#include "progs.h"
#include "console.h"
#include "gl_model.h"
#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Algorithm/Rotate.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/BitCast.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Vocabulary/Pair.hpp"
#include "vr_attach.hpp"
#include "vr_brushes.hpp"
#include "vr_convex.hpp"
#include "vr_diskcache.hpp"
#include "vr_held.hpp"
#include "vr_hull.hpp"
#include "vr_jobs.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_progs.hpp"
#include "vr_tracy.h"
#include "vr_weapons.hpp"
// vr_box3d_mesh.cpp -- the world mesh (its build and cache), the convex hulls of brush models, guns' pieces (and their
// disk cache), magazines and props, the shape definitions.
// Split from vr_box3d.cpp (see its comment for the whole); the shared declarations are in
// vr_box3d_internal.hpp.

#include "vr_box3d_internal.hpp"
#include "vr_entclass.hpp"
#include "vr_cvars.hpp"
#include "tunables/vr_tunables_throw.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_runtime.h"

namespace box3d::detail
{
namespace
{
jobs::Site meshSite{"box3d world mesh"}; // (its parallelFor: vr_jobs_sites)
} // namespace

// (Only reads the map: made on the game's thread pool while the map spawns, see beforeLoad.)
[[nodiscard]] LevelTriangles worldMesh(const qmodel_t* map, float m2u, MeshStats& stats)
{
    const double t0 = Sys_DoubleTime();
    struct Face
    {
        int       first, count; // into corners
        glm::vec3 normal;
    };
    za::Vector<Face>   faces;
    za::Vector<int>    corners; // BSP vertex numbers, each face's outline in order
    za::Vector<za::U8> used(static_cast<za::SizeT>(map->numvertexes), 0);
    const auto         position = [&](int v) { return vec(map->vertexes[v].position); };
    for (int i = 0; i < map->nummodelsurfaces; i++)
    {
        const msurface_t& surf = map->surfaces[map->firstmodelsurface + i];
        if (surf.flags & (SURF_DRAWSKY | SURF_DRAWTURB) || surf.numedges < 3)
        {
            continue;
        }
        glm::vec3 normal = vec(surf.plane->normal);
        if (surf.flags & SURF_PLANEBACK)
        {
            normal = -normal;
        }
        faces.pushBack({static_cast<int>(corners.size()), surf.numedges, normal});
        for (int k = 0; k < surf.numedges; k++)
        {
            const int e = map->surfedges[surf.firstedge + k];
            const int v = static_cast<int>(e >= 0 ? map->edges[e].v[0] : map->edges[-e].v[1]);
            corners.pushBack(v);
            used[static_cast<za::SizeT>(v)] = 1;
        }
    }

    // The corners in a grid (cells of `cell` units, sorted by cell), to find those near an edge.
    constexpr float cell   = 64.f;
    constexpr float onEdge = 0.1f; // units from the edge's line: in it
    const auto      cellOf = [](const glm::vec3& p) { return glm::ivec3{glm::floor(p / cell)}; };
    const auto      keyOf  = [](const glm::ivec3& c)
    {
        const auto part = [](int v) { return static_cast<za::U64>(static_cast<za::U32>(v) & 0x1fffffu); };
        return (part(c.x) << 42) | (part(c.y) << 21) | part(c.z);
    };
    za::Vector<za::Pair<za::U64, int>> grid;
    for (int v = 0; v < map->numvertexes; v++)
    {
        if (used[static_cast<za::SizeT>(v)])
        {
            grid.emplaceBack(keyOf(cellOf(position(v))), v);
        }
    }
    za::quickSort(grid.begin(), grid.end());
    // Each cell's run in the grid (looked up by key: a binary search of the grid for each of 27 cells round each step
    // along each edge was most of vrstart's 570 ms mesh, 90k faces).
    ankerl::unordered_dense::map<za::U64, za::Pair<int, int>> cellRuns;
    cellRuns.reserve(grid.size());
    for (za::SizeT i = 0; i < grid.size();)
    {
        za::SizeT j = i + 1;
        while (j < grid.size() && grid[j].first == grid[i].first)
        {
            ++j;
        }
        cellRuns.emplace(grid[i].first, za::makePair(static_cast<int>(i), static_cast<int>(j)));
        i = j;
    }

    za::Vector<za::I32>  remap(static_cast<za::SizeT>(map->numvertexes), -1);
    LevelTriangles       out;
    za::Vector<b3Vec3>&  vertices = out.vertices;
    za::Vector<za::I32>& indices  = out.indices;
    const auto           index    = [&](int v)
    {
        za::I32& r = remap[static_cast<za::SizeT>(v)];
        if (r < 0)
        {
            r                 = static_cast<za::I32>(vertices.size());
            const glm::vec3 p = position(v) / m2u;
            vertices.pushBack(b3Vec3{p.x, p.y, p.z});
        }
        return r;
    };
    const auto triangle =
        [&](za::I32 a, za::I32 b, za::I32 c, const glm::vec3& pa, const glm::vec3& pb, const glm::vec3& pc, const glm::vec3& normal)
    {
        const glm::vec3 n = glm::cross(pb - pa, pc - pa);
        if (glm::length(n) < 1e-3f)
        {
            return; // degenerate
        }
        if (glm::dot(n, normal) < 0.f)
        {
            za::genericSwap(b, c);
        }
        // (b3CreateMesh's own test, on the corners in metres: a sliver it would leave out of a chunk isn't cut into one)
        const b3Vec3 &ma = vertices[static_cast<za::SizeT>(a)], &mb = vertices[static_cast<za::SizeT>(b)],
                     &mc = vertices[static_cast<za::SizeT>(c)];
        if (0.5f * b3Length(b3Cross(b3Sub(mb, ma), b3Sub(mc, ma))) < 0.01f * B3_LINEAR_SLOP * B3_LINEAR_SLOP)
        {
            return;
        }
        indices.pushBack(a);
        indices.pushBack(b);
        indices.pushBack(c);
    };

    // A face's outline: its corners, and the T-junctions put into its edges. Found for runs of faces at once on the
    // pool (each run's outlines one after the other; read only: the map, the grid), then made into triangles in the
    // faces' order, as on one thread (the same mesh; vrstart's 90k faces: 430 ms of searching on one thread).
    struct Outlines
    {
        za::Vector<int>    outline;
        za::Vector<za::U8> corner; // per outline entry: one of the face's own corners (else a T-junction put in)
        za::Vector<int>    start;  // [face of the run]: its outline's first entry (and one past the last's end)
        za::Vector<za::U8> split;  // [face of the run]: it got a T-junction
        int                junctions{0};
    };
    const auto findOutline =
        [&](const Face& f, Outlines& o, za::Vector<za::Pair<float, int>>& between, za::Vector<za::U64>& nearCells)
    {
        za::Vector<int>&    outline = o.outline;
        za::Vector<za::U8>& corner  = o.corner;
        bool                split   = false;
        for (int k = 0; k < f.count; k++)
        {
            const int a = corners[static_cast<za::SizeT>(f.first + k)],
                      b = corners[static_cast<za::SizeT>(f.first + (k + 1) % f.count)];
            outline.pushBack(a);
            corner.pushBack(1);
            const glm::vec3 pa = position(a), pb = position(b);
            const glm::vec3 d      = pb - pa;
            const float     length = glm::length(d);
            if (length < 4.f * onEdge)
            {
                continue;
            }
            const glm::vec3 dir = d / length;
            // The cells along the edge (and those round them), in steps of half a cell; each looked in once (a corner
            // found twice was found at the same t, and dropped as one below either way).
            between.clear();
            nearCells.clear();
            const int  steps = za::max(1, static_cast<int>(za::ceil(length / (cell * 0.5f))));
            glm::ivec3 last{INT32_MIN};
            for (int step = 0; step <= steps; step++)
            {
                const glm::ivec3 c = cellOf(pa + d * (static_cast<float>(step) / static_cast<float>(steps)));
                if (c == last)
                {
                    continue;
                }
                last = c;
                for (int dz = -1; dz <= 1; dz++)
                {
                    for (int dy = -1; dy <= 1; dy++)
                    {
                        for (int dx = -1; dx <= 1; dx++)
                        {
                            nearCells.pushBack(keyOf(c + glm::ivec3{dx, dy, dz}));
                        }
                    }
                }
            }
            za::quickSort(nearCells.begin(), nearCells.end());
            for (za::SizeT i = 0; i < nearCells.size(); ++i)
            {
                if (i > 0 && nearCells[i] == nearCells[i - 1])
                {
                    continue;
                }
                const auto run = cellRuns.find(nearCells[i]);
                if (run == cellRuns.end())
                {
                    continue;
                }
                for (int g = run->second.first; g < run->second.second; ++g)
                {
                    const int v = grid[static_cast<za::SizeT>(g)].second;
                    if (v == a || v == b)
                    {
                        continue;
                    }
                    const glm::vec3 p = position(v);
                    const float     t = glm::dot(p - pa, dir);
                    if (t > 2.f * onEdge && t < length - 2.f * onEdge && glm::length(p - (pa + dir * t)) <= onEdge)
                    {
                        between.emplaceBack(t, v);
                    }
                }
            }
            if (between.empty())
            {
                continue;
            }
            za::quickSort(between.begin(), between.end());
            float lastT = 0.f;
            for (const auto& [t, v] : between)
            {
                if (t - lastT < 2.f * onEdge)
                {
                    continue; // (found from two cells, or two BSP vertices at one place)
                }
                lastT = t;
                outline.pushBack(v);
                corner.pushBack(0);
                o.junctions++;
                split = true;
            }
        }
        return split;
    };
    constexpr za::SizeT  runFaces = 1024;
    za::Vector<Outlines> runs((faces.size() + runFaces - 1) / runFaces);
    jobs::parallelFor(meshSite,
                      runs.size(),
                      1,
                      [&](za::SizeT begin, za::SizeT end)
    {
        za::Vector<za::Pair<float, int>> between;
        za::Vector<za::U64>              nearCells;
        for (za::SizeT r = begin; r < end; ++r)
        {
            Outlines&       o    = runs[r];
            const za::SizeT last = za::min(faces.size(), (r + 1) * runFaces);
            for (za::SizeT i = r * runFaces; i < last; ++i)
            {
                o.start.pushBack(static_cast<int>(o.outline.size()));
                o.split.pushBack(findOutline(faces[i], o, between, nearCells) ? 1 : 0);
            }
            o.start.pushBack(static_cast<int>(o.outline.size()));
        }
    });
    za::Vector<int>    outline;
    za::Vector<za::U8> corner;
    for (za::SizeT i = 0; i < faces.size(); ++i)
    {
        const Face&     f     = faces[i];
        const Outlines& o     = runs[i / runFaces];
        const za::SizeT j     = i % runFaces;
        const auto      first = static_cast<za::SizeT>(o.start[j]), past = static_cast<za::SizeT>(o.start[j + 1]);
        outline.clear();
        corner.clear();
        outline.emplaceBackRange(o.outline.data() + first, past - first);
        corner.emplaceBackRange(o.corner.data() + first, past - first);
        const bool split = o.split[j] != 0;
        stats.faces++;
        if (!split)
        {
            const int a = outline[0];
            for (za::SizeT k = 2; k < outline.size(); k++)
            {
                triangle(index(a),
                         index(outline[k - 1]),
                         index(outline[k]),
                         position(a),
                         position(outline[k - 1]),
                         position(outline[k]),
                         f.normal);
            }
            continue;
        }
        // Fanned from one of its corners whose two edges have no junction in them (the fan's triangles then have every
        // piece of the outline as an edge, none of them flat), else from a new vertex in its middle.
        stats.junctionFaces++;
        const za::SizeT n    = outline.size();
        za::SizeT       from = n;
        for (za::SizeT k = 0; k < n && from == n; k++)
        {
            if (corner[k] && corner[(k + 1) % n] && corner[(k + n - 1) % n])
            {
                from = k;
            }
        }
        if (from < n)
        {
            const int a = outline[from];
            for (za::SizeT k = 2; k < n; k++)
            {
                const int b = outline[(from + k - 1) % n], c = outline[(from + k) % n];
                triangle(index(a), index(b), index(c), position(a), position(b), position(c), f.normal);
            }
            continue;
        }
        stats.middleFans++;
        glm::vec3 middle{0.f};
        for (const int v : outline)
        {
            middle += position(v);
        }
        middle /= static_cast<float>(outline.size());
        const za::I32 m = static_cast<za::I32>(vertices.size());
        vertices.pushBack(b3Vec3{middle.x / m2u, middle.y / m2u, middle.z / m2u});
        for (za::SizeT k = 0; k < outline.size(); k++)
        {
            const int a = outline[k], b = outline[(k + 1) % outline.size()];
            triangle(m, index(a), index(b), middle, position(a), position(b), f.normal);
        }
    }
    for (const Outlines& o : runs)
    {
        stats.junctions += o.junctions;
    }
    stats.triangles = static_cast<int>(indices.size() / 3);
    stats.ms        = (Sys_DoubleTime() - t0) * 1000.0;
    return out;
}

namespace
{
constexpr za::SizeT meshCacheScales = 4;

[[nodiscard]] za::U32 floatWord(float f)
{
    return ZA_BIT_CAST(za::U32, f);
}
} // namespace

MeshKey meshKeyOf(const qmodel_t* map)
{
    if (meshInputs.map == map)
    {
        return meshInputs.key;
    }
    za::U64             h = 14695981039346656037ull; // (FNV-1a over the words)
    diskcache::WideHash wide{diskcache::fnvStart};
    za::Vector<za::U32> words; // (a face's)
    const auto          take = [&]
    {
        for (const za::U32 w : words)
        {
            h = (h ^ w) * 1099511628211ull;
        }
        wide.add(words.data(), words.size() * sizeof(za::U32));
        words.clear();
    };
    words.pushBack(static_cast<za::U32>(map->numvertexes));
    take();
    for (int i = 0; i < map->nummodelsurfaces; i++)
    {
        const msurface_t& surf = map->surfaces[map->firstmodelsurface + i];
        if (surf.flags & (SURF_DRAWSKY | SURF_DRAWTURB) || surf.numedges < 3) // (worldMesh's)
        {
            continue;
        }
        const float sign = (surf.flags & SURF_PLANEBACK) ? -1.f : 1.f;
        words.pushBack(static_cast<za::U32>(surf.numedges));
        for (int k = 0; k < 3; k++)
        {
            words.pushBack(floatWord(sign * surf.plane->normal[k]));
        }
        for (int k = 0; k < surf.numedges; k++)
        {
            const int      e = map->surfedges[surf.firstedge + k];
            const unsigned v = e >= 0 ? map->edges[e].v[0] : map->edges[-e].v[1];
            words.pushBack(v);
            for (int c = 0; c < 3; c++)
            {
                words.pushBack(floatWord(map->vertexes[v].position[c]));
            }
        }
        take();
    }
    meshInputs = MeshInputs{map, MeshKey{wide.value(), h}};
    return meshInputs.key;
}

namespace
{
[[nodiscard]] bool sameMap(const MeshCache& c, const qmodel_t* map)
{
    return ZA_STRCMP(c.name, map->name) == 0 && c.vertexes == map->numvertexes && c.surfaces == map->numsurfaces &&
           c.made == meshKeyOf(map);
}
} // namespace

[[nodiscard]] MeshCache* findMesh(const qmodel_t* map, float m2u)
{
    settleMesh(); // (the one beforeLoad made, if any)
    for (MeshCache& c : meshCache)
    {
        if (c.m2u == m2u && sameMap(c, map))
        {
            return &c;
        }
    }
    return nullptr;
}

// Whether the mesh of that serial is this map's at this scale (else the world is made again: destroyed first, as its
// shape uses the mesh).
[[nodiscard]] bool meshCurrent(const qmodel_t* map, float m2u, za::U32 serial)
{
    const MeshCache* c = findMesh(map, m2u);
    return c && c->serial == serial;
}

namespace
{
// (Only with the world destroyed: a mesh let go may be the one its shape used.)
// A mesh made, into the cache (the latest used last): the least recently used let go first, beyond the few scales of
// this map and the few other maps kept (vr_box3d_mesh_keep_maps; another setting's, at once).
MeshCache& addMesh(MeshCache&& made, const qmodel_t* map)
{
    const int keepMaps = za::clamp(static_cast<int>(vr_box3d_mesh_keep_maps.value), 0, 8);
    // Kept: this map's newest scales, then the other maps' newest (one scale each), newest first.
    za::Vector<za::U8> keep(meshCache.size(), 0);
    {
        za::SizeT                    scales = 1; // (the one being added)
        za::Vector<const MeshCache*> others;
        for (za::SizeT i = meshCache.size(); i-- > 0;)
        {
            const MeshCache& c = meshCache[i];
            if (sameMap(c, map))
            {
                if (scales < meshCacheScales)
                {
                    keep[i] = 1;
                    scales++;
                }
                continue;
            }
            bool counted = false;
            for (const MeshCache* o : others)
            {
                counted = counted || (!ZA_STRCMP(o->name, c.name) && o->made == c.made);
            }
            if (!counted && others.size() < static_cast<za::SizeT>(keepMaps))
            {
                others.pushBack(&c);
                keep[i] = 1;
            }
        }
    }
    za::SizeT index = 0;
    for (auto it = meshCache.begin(); it != meshCache.end(); index++)
    {
        if (!keep[index] && !(world && world->meshSerial == it->serial)) // (never the one the world's shapes use)
        {
            for (const LevelChunk& chunk : it->chunks)
            {
                b3DestroyMesh(chunk.mesh);
            }
            it = meshCache.erase(it);
        }
        else
        {
            ++it;
        }
    }
    za::U32 serial = 1; // (no kept mesh's, so not the world's either)
    for (const MeshCache& kept : meshCache)
    {
        serial = za::max(serial, kept.serial + 1);
    }
    MeshCache& c = meshCache.emplaceBack(ZA_MOVE(made));
    c.made       = meshKeyOf(map);
    c.serial     = serial;
    if (vr_debug_box3d.value)
    {
        // (its bytes' hash, FNV-1a: the same made on the pool or not)
        za::U32 hash = 2166136261u;
        for (const LevelChunk& chunk : c.chunks)
        {
            const auto* bytes = reinterpret_cast<const unsigned char*>(chunk.mesh);
            for (za::I32 i = 0; i < chunk.mesh->byteCount; i++)
            {
                hash = (hash ^ bytes[i]) * 16777619u;
            }
        }
        Con_Printf("box3d: the mesh of %s: %d faces, %d triangles, %d T-junctions joined in %d faces (%d fanned from the middle), %.1f ms, hash %08x; %d chunks of %.0f units, %.1f ms\n",
                   c.name,
                   c.stats.faces,
                   c.stats.triangles,
                   c.stats.junctions,
                   c.stats.junctionFaces,
                   c.stats.middleFans,
                   c.stats.ms,
                   static_cast<unsigned>(hash),
                   static_cast<int>(c.chunks.size()),
                   levelChunk,
                   c.chunkMs);
    }
    return c;
}
} // namespace

void settleMesh()
{
    if (!pendingMesh.job.valid())
    {
        return;
    }
    const double t0 = Sys_DoubleTime();
    (void)pendingMesh.job.get();
    VR_TimeAdd("box3d: the world's mesh, waited for (made on the pool)", Sys_DoubleTime() - t0);
    (void)addMesh(ZA_MOVE(pendingMesh.made), pendingMesh.map);
}

void makeMesh(MeshCache& c, const qmodel_t* map)
{
    const LevelTriangles level = worldMesh(map, c.m2u, c.stats);
    const double         t0    = Sys_DoubleTime();
    c.chunks                   = chunksOf(level, c.m2u);
    c.chunkMs                  = (Sys_DoubleTime() - t0) * 1000.0;
}

[[nodiscard]] MeshCache& cachedWorldMesh(const qmodel_t* map, float m2u)
{
    if (MeshCache* found = findMesh(map, m2u))
    {
        za::rotate(found, found + 1, meshCache.data() + meshCache.size()); // the latest used last
        return meshCache.back();
    }
    MeshCache made;
    q_strlcpy(made.name, map->name, sizeof(made.name));
    made.vertexes = map->numvertexes;
    made.surfaces = map->numsurfaces;
    made.m2u      = m2u;
    makeMesh(made, map);
    return addMesh(ZA_MOVE(made), map);
}
namespace
{
// The part of a line inside every half space: base + dir * from .. to (empty: from > to).
struct LineSpan
{
    glm::dvec3 base{0.0};
    double     from{-1e300}, to{1e300};
};

// corners' test (0.01 out at most) for a whole line, looser by far more than its points' rounding (0.02 at the least
// determinant it takes, on a map's scale): no corner it would find lies outside.
constexpr double cornerSlack = 0.01 + 0.05;

// The line planes `i` and `j` meet in; `dir`: their normals' cross product.
[[nodiscard]] LineSpan clippedLine(za::Span<const HalfSpace> planes, za::SizeT i, za::SizeT j, const glm::dvec3& dir)
{
    LineSpan s;
    s.base = (glm::cross(planes[j].n, dir) * planes[i].d + glm::cross(dir, planes[i].n) * planes[j].d) / glm::dot(dir, dir);
    for (const HalfSpace& h : planes)
    {
        const double along = glm::dot(dir, h.n);
        const double room  = h.d + cornerSlack - glm::dot(h.n, s.base);
        if (along > 1e-9)
        {
            s.to = za::min(s.to, room / along);
        }
        else if (along < -1e-9)
        {
            s.from = za::max(s.from, room / along);
        }
        else if (room < 0.0)
        {
            s.to   = -1e300; // (parallel to it, outside)
            s.from = 1e300;
        }
        if (s.from > s.to)
        {
            break;
        }
    }
    return s;
}
using HullCorners = za::SmallVector<b3Vec3, 16>;

// The convex piece's corners: where three planes meet inside all the others. Each two planes' line is clipped by all of
// them first (fightsync, 2026-12-23): most miss the piece, and the rest meet it in two points, so few third planes are
// left to try. Every third plane was tried for every two: a brush entity of many planes switched on in ad_tears' fight
// stood the Quest still for 0.49 s. The points and their order are the same.
[[nodiscard]] HullCorners corners(za::Span<const HalfSpace> planes, float m2u)
{
    za::SmallVector<glm::dvec3, 16> points;
    const za::SizeT                 count = planes.size();
    for (za::SizeT i = 0; i < count; i++)
    {
        for (za::SizeT j = i + 1; j < count; j++)
        {
            const glm::dvec3 ij = glm::cross(planes[i].n, planes[j].n);
            if (glm::dot(ij, ij) < 1e-12)
            {
                continue;
            }
            LineSpan span;
            if (glm::dot(ij, ij) > 1e-6) // (nearly parallel: their line isn't known well enough to clip)
            {
                span = clippedLine(planes, i, j, ij);
                if (span.from > span.to)
                {
                    continue;
                }
            }
            for (za::SizeT k = j + 1; k < count; k++)
            {
                const double det = glm::dot(ij, planes[k].n);
                if (za::abs(det) < 1e-9)
                {
                    continue;
                }
                const double at = (planes[k].d - glm::dot(planes[k].n, span.base)) / det;
                if (at < span.from || at > span.to)
                {
                    continue;
                }
                const glm::dvec3 p      = (glm::cross(planes[j].n, planes[k].n) * planes[i].d +
                                           glm::cross(planes[k].n, planes[i].n) * planes[j].d + ij * planes[k].d) /
                                          det;
                bool             inside = true;
                for (za::SizeT m = 0; m < count && inside; m++)
                {
                    inside = glm::dot(planes[m].n, p) <= planes[m].d + 0.01;
                }
                if (inside && !za::anyOf(points.begin(), points.end(), [&](const glm::dvec3& q) {
                    return glm::distance(p, q) < 0.05;
                }))
                {
                    points.pushBack(p);
                }
            }
        }
    }
    HullCorners out;
    out.reserve(points.size());
    for (const glm::dvec3& p : points)
    {
        out.pushBack(b3Vec3{static_cast<float>(p.x / m2u), static_cast<float>(p.y / m2u), static_cast<float>(p.z / m2u)});
    }
    return out;
}

[[nodiscard]] HullCorners partCorners(za::Span<const glm::dvec4> planes)
{
    za::SmallVector<HalfSpace, 12> path;
    path.reserve(planes.size());
    for (const glm::dvec4& p : planes)
        path.pushBack({glm::dvec3{p}, p.w});
    return corners(path, world->m2u);
}

// A group's pieces (vr_brushes.cpp), or a carved static brush model's (its brushes less the boxes), one by one; false:
// neither (as compiled).
[[nodiscard]] bool eachPart(const qmodel_t* model, za::FunctionRef<void(za::Span<const glm::dvec4> planes)> f)
{
    return brushes::forEachPart(model, f) || (carvedMover(model) && qvr::hull::carvedSubParts(model->brush_id, f));
}

// A brush model's convex pieces (its hull 0's solid leaves, else its bounds): reads only the model and the world's
// scale, so the pool can make several models' at once (prebuildMoverHulls), the same pieces as on the main thread.
struct PartHull
{
    za::U64     key;
    b3HullData* hull; // (a clone of the body's: partHulls' master copy)
};

// A group piece's planes as partHulls' key.
[[nodiscard]] za::U64 planesKey(za::Span<const glm::dvec4> planes)
{
    za::U64 h = 1469598103934665603ull;
    for (const glm::dvec4& p : planes)
    {
        for (int i = 0; i < 4; i++)
        {
            za::U64 bits = 0;
            ZA_MEMCPY(&bits, &p[i], sizeof(bits));
            h = (h ^ bits) * 1099511628211ull;
        }
    }
    return h;
}

// `fresh`: the group pieces' hulls made here (not in partHulls: read only, so the pool may run several at once), for
// storeMoverHulls to keep.
// carvefast5 (4b): `keys`: a group's pieces' keys, one a hull returned, in their order (a piece that makes no hull:
// none).
[[nodiscard]] za::Vector<b3HullData*> buildMoverHulls(const qmodel_t* model, za::Vector<PartHull>& fresh, za::Vector<za::U64>& keys)
{
    keys.clear();
    za::Vector<b3HullData*> hulls;
    // geomodcap2: a group of world pieces (vr_brushes.cpp): each piece a convex part (its hull is their union, a leaf's
    // pieces chained: its solid leaves would be many more)
    const bool                        group = eachPart(model,
                                                       [&](za::Span<const glm::dvec4> planes)
    {
        const za::U64 key = planesKey(planes);
        if (const auto it = world->partHulls.find(key); it != world->partHulls.end())
        {
            hulls.pushBack(b3CloneHull(it->second)); // (geomoddraw: a piece the group kept)
            keys.pushBack(key);
            return;
        }
        const auto points = partCorners(planes);
        if (points.size() >= 4)
        {
            if (b3HullData* h = b3CreateHull(points.data(), static_cast<int>(points.size()), 64))
            {
                hulls.pushBack(h);
                keys.pushBack(key);
                fresh.pushBack({key, b3CloneHull(h)});
            }
        }
    });
    za::Vector<za::Vector<HalfSpace>> leaves;
    if (!group)
    {
        hullleaves::solidLeaves(model, leaves);
    }
    for (const za::Vector<HalfSpace>& leaf : leaves)
    {
        const auto points = corners(leaf, world->m2u);
        if (points.size() >= 4)
        {
            if (b3HullData* h = b3CreateHull(points.data(), static_cast<int>(points.size()), 64))
            {
                hulls.pushBack(h);
            }
        }
    }
    if (hulls.empty() && !carvedMover(model)) // nothing solid found: its bounds (carved: all gone)
    {
        const glm::vec3      lo = vec(model->mins), hi = vec(model->maxs);
        za::Array<b3Vec3, 8> points{};
        for (int i = 0; i < 8; i++)
        {
            points[i] = world->toM(glm::vec3{(i & 1) ? hi.x : lo.x, (i & 2) ? hi.y : lo.y, (i & 4) ? hi.z : lo.z});
        }
        if (b3HullData* h = b3CreateHull(points.data(), 8, 8))
        {
            hulls.pushBack(h);
        }
    }
    return hulls;
}

// The model's pieces are made and current (its revision's).
[[nodiscard]] bool moverHullsCurrent(const qmodel_t* model)
{
    if (!world->moverHulls.contains(model))
    {
        return false;
    }
    const auto r = world->moverHullRevs.find(model);
    return (r == world->moverHullRevs.end() ? 0u : r->second) == moverRevision(model);
}

// moverHulls' lookup, with the pieces already made (prebuildMoverHulls) or made here.
const za::Vector<b3HullData*>& storeMoverHulls(qmodel_t*                model,
                                               za::Vector<b3HullData*>* made,
                                               za::Vector<PartHull>*    madeFresh,
                                               za::Vector<za::U64>*     madeKeys)
{
    auto          it  = world->moverHulls.find(model);
    const za::U32 rev = moverRevision(model);
    if (it != world->moverHulls.end())
    {
        const auto    r      = world->moverHullRevs.find(model);
        const za::U32 oldRev = r == world->moverHullRevs.end() ? 0u : r->second;
        if (oldRev == rev)
        {
            return it->second;
        }
        for (b3HullData* hull : it->second)
        {
            world->retiredHulls.pushBack({model, oldRev, hull});
        }
        world->moverHulls.erase(it);
    }
    if (rev)
    {
        world->moverHullRevs[model] = rev;
    }
    za::Vector<PartHull>    fresh;
    za::Vector<za::U64>     keys;
    za::Vector<b3HullData*> hulls = made ? ZA_MOVE(*made) : buildMoverHulls(model, fresh, keys);
    if (madeKeys)
    {
        keys = ZA_MOVE(*madeKeys);
    }
    world->moverHullKeys[model] = ZA_MOVE(keys);
    if (madeFresh)
    {
        fresh = ZA_MOVE(*madeFresh);
    }
    if (world->partHulls.size() + fresh.size() > 32768) // (the pieces of craters long gone: all let go, made again)
    {
        for (auto& [key, hull] : world->partHulls)
        {
            b3DestroyHull(hull);
        }
        world->partHulls.clear();
    }
    for (const PartHull& p : fresh)
    {
        if (!world->partHulls.emplace(p.key, p.hull).second)
        {
            b3DestroyHull(p.hull); // (two pieces the same)
        }
    }
    if (vr_debug_box3d.value)
    {
        // (the pieces' own content hashes combined: the same made on the pool or not)
        za::U64 hash = 1469598103934665603ull;
        for (const b3HullData* h : hulls)
        {
            hash = (hash ^ h->hash) * 1099511628211ull;
        }
        Con_Printf("box3d: %s: %d convex pieces, hash %016llx\n",
                   model->name,
                   static_cast<int>(hulls.size()),
                   static_cast<unsigned long long>(hash));
    }
    return world->moverHulls.emplace(model, ZA_MOVE(hulls)).first->second;
}

jobs::Site moverHullSite{"box3d mover hulls"}; // seat-shared: the call site's counters (vr_jobs_sites)
} // namespace

[[nodiscard]] const za::Vector<b3HullData*>& moverHulls(qmodel_t* model)
{
    return storeMoverHulls(model, nullptr, nullptr, nullptr);
}

[[nodiscard]] bool moverPartKeys(qmodel_t* model, za::Vector<za::U64>& keys)
{
    const za::SizeT hulls = moverHulls(model).size(); // (made, its keys with them)
    const auto      it    = world->moverHullKeys.find(model);
    keys.clear();
    if (it != world->moverHullKeys.end())
    {
        keys = it->second;
    }
    return !keys.empty() && keys.size() == hulls;
}

[[nodiscard]] bool forEachMoverPart(const qmodel_t*                                                       model,
                                    za::FunctionRef<void(za::U64 key, za::Span<const glm::dvec4> planes)> f)
{
    return eachPart(model, [&](za::Span<const glm::dvec4> planes) { f(planesKey(planes), planes); });
}

[[nodiscard]] const b3HullData* partHull(za::U64 key, za::Span<const glm::dvec4> planes)
{
    if (const auto it = world->partHulls.find(key); it != world->partHulls.end())
    {
        return it->second;
    }
    // (as buildMoverHulls makes a piece the world has no copy of: the same corners, the same hull)
    const auto  points = partCorners(planes);
    b3HullData* h = points.size() >= 4 ? b3CreateHull(points.data(), static_cast<int>(points.size()), 64) : nullptr;
    if (!h)
    {
        return nullptr;
    }
    if (world->partHulls.size() >= 32768) // (the pieces of craters long gone: all let go, as storeMoverHulls)
    {
        for (auto& [k, hull] : world->partHulls)
        {
            b3DestroyHull(hull);
        }
        world->partHulls.clear();
    }
    world->partHulls.emplace(key, h);
    return h;
}

void prebuildMoverHulls(const za::Vector<qmodel_t*>& models)
{
    za::Vector<qmodel_t*> todo;
    for (qmodel_t* m : models)
    {
        if (m && !moverHullsCurrent(m) && za::find(todo.begin(), todo.end(), m) == todo.end())
        {
            todo.pushBack(m);
        }
    }
    if (todo.empty())
    {
        return;
    }
    const double                        t0 = Sys_DoubleTime();
    za::Vector<za::Vector<b3HullData*>> made;
    za::Vector<za::Vector<PartHull>>    fresh;
    za::Vector<za::Vector<za::U64>>     keys;
    made.resize(todo.size());
    fresh.resize(todo.size());
    keys.resize(todo.size());
    jobs::parallelFor(moverHullSite,
                      todo.size(),
                      1,
                      [&](za::SizeT i0, za::SizeT i1)
    {
        for (za::SizeT i = i0; i < i1; i++)
        {
            made[i] = buildMoverHulls(todo[i], fresh[i], keys[i]);
        }
    });
    for (za::SizeT i = 0; i < todo.size(); i++)
    {
        // (in the order the bodies will ask: the same as made one by one)
        (void)storeMoverHulls(todo[i], &made[i], &fresh[i], &keys[i]);
    }
    VR_TimeAdd("box3d: the brush movers' pieces (made on the pool)", Sys_DoubleTime() - t0); // load timing (vr_startup_times)
}

namespace
{
// How far the drawn corners reach out of a hull made of some of them (the most any is beyond one of its faces).
[[nodiscard]] float hullShortfall(const b3HullData* hull, const za::Vector<b3Vec3>& points)
{
    const b3Plane* planes = b3GetHullPlanes(hull);
    float          most   = 0.f;
    for (const b3Vec3& p : points)
    {
        float out = -1e9f;
        for (int i = 0; i < hull->faceCount; i++)
        {
            out = za::max(out, b3Dot(planes[i].normal, p) - planes[i].offset);
        }
        most = za::max(most, out);
    }
    return most;
}

// A hull of the drawn corners (metres) with at least `budget` vertices, more as needed to leave none of them further
// out than hullTolerance units (Box3D's limit is 128).
constexpr float hullTolerance = 0.2f;
} // namespace

[[nodiscard]] b3HullData* fittedHull(const za::Vector<b3Vec3>& points, int budget, float m2u)
{
    b3HullData* hull = b3CreateHull(points.data(), static_cast<int>(points.size()), budget);
    while (hull && budget < B3_MAX_HULL_VERTICES && hull->vertexCount >= budget &&
           hullShortfall(hull, points) * m2u > hullTolerance)
    {
        budget           = za::min(budget * 3 / 2, B3_MAX_HULL_VERTICES);
        b3HullData* more = b3CreateHull(points.data(), static_cast<int>(points.size()), budget);
        if (!more)
        {
            break;
        }
        b3DestroyHull(hull);
        hull = more;
    }
    return hull;
}

namespace
{
// The guns' pieces kept on disk (vr_gun_pieces_cache; vr_diskcache.hpp, cache/gunpieces): a gun's first cut in a
// session (10-85 ms) read back instead from a session before. The key: a hash of all that decompose reads (the triangles
// in their order, the settings); the folder: decompose's build (convex::build).
// The file: the report, each piece's end in points, the points (model units), exactly as cut.
constexpr char     gunPiecesMagic[5] = "QVRG";
constexpr unsigned gunPiecesMostFile = 64; // (a file claiming more pieces is not ours)

[[nodiscard]] unsigned long long gunPiecesKey(const za::Vector<glm::vec3>& triangles, const convex::Settings& settings)
{
    QVR_TRACY_SCOPE(tracyScope, "gun pieces key");
    unsigned long long h = diskcache::fnvStart;
    h                    = diskcache::fnv(h, &settings.cell, sizeof(settings.cell));
    h                    = diskcache::fnv(h, &settings.tolerance, sizeof(settings.tolerance));
    h                    = diskcache::fnv(h, &settings.maxPieces, sizeof(settings.maxPieces));
    const za::U64 count  = triangles.size();
    h                    = diskcache::fnv(h, &count, sizeof(count));
    return diskcache::fnv(h, triangles.data(), triangles.size() * sizeof(glm::vec3));
}

[[nodiscard]] bool readGunPieces(unsigned long long key, za::Vector<convex::Piece>& pieces, convex::Report& report, const char* name)
{
    QVR_TRACY_SCOPE(tracyScope, "gun pieces read");
    unsigned         count = 0, points = 0;
    za::Vector<char> data;
    char             what[96];
    snprintf(what, sizeof(what), "(%s, %016llx)", name ? name : "a gun", key);
    if (!diskcache::read(diskcache::Product::GunPieces, convex::build(), key, "gpc", gunPiecesMagic, count, points, data, what) ||
        count > gunPiecesMostFile ||
        data.size() != sizeof(convex::Report) + count * sizeof(za::I32) + static_cast<za::SizeT>(points) * sizeof(glm::vec3))
    {
        return false;
    }
    ZA_MEMCPY(&report, data.data(), sizeof(report));
    const char* ends = data.data() + sizeof(report);
    const char* at   = ends + count * sizeof(za::I32);
    pieces.clear();
    pieces.resize(count);
    za::I32 begin = 0;
    for (unsigned i = 0; i < count; i++)
    {
        za::I32 end = 0;
        ZA_MEMCPY(&end, ends + i * sizeof(za::I32), sizeof(end));
        if (end < begin || end > static_cast<za::I32>(points))
        {
            pieces.clear();
            return false;
        }
        pieces[i].points.resize(static_cast<za::SizeT>(end - begin));
        ZA_MEMCPY(pieces[i].points.data(),
                  at + static_cast<za::SizeT>(begin) * sizeof(glm::vec3),
                  static_cast<za::SizeT>(end - begin) * sizeof(glm::vec3));
        begin = end;
    }
    if (begin != static_cast<za::I32>(points))
    {
        pieces.clear();
        return false;
    }
    return true;
}

void writeGunPieces(unsigned long long key, const za::Vector<convex::Piece>& pieces, const convex::Report& report)
{
    QVR_TRACY_SCOPE(tracyScope, "gun pieces write");
    za::I32 points = 0;
    for (const convex::Piece& piece : pieces)
    {
        points += static_cast<za::I32>(piece.points.size());
    }
    za::Vector<char> data;
    data.resize(sizeof(report) + pieces.size() * sizeof(za::I32) + static_cast<za::SizeT>(points) * sizeof(glm::vec3));
    ZA_MEMCPY(data.data(), &report, sizeof(report));
    char*   ends = data.data() + sizeof(report);
    char*   at   = ends + pieces.size() * sizeof(za::I32);
    za::I32 end  = 0;
    for (za::SizeT i = 0; i < pieces.size(); i++)
    {
        ZA_MEMCPY(at + static_cast<za::SizeT>(end) * sizeof(glm::vec3),
                  pieces[i].points.data(),
                  pieces[i].points.size() * sizeof(glm::vec3));
        end += static_cast<za::I32>(pieces[i].points.size());
        ZA_MEMCPY(ends + i * sizeof(za::I32), &end, sizeof(end));
    }
    diskcache::write(diskcache::Product::GunPieces,
                     convex::build(),
                     key,
                     "gpc",
                     gunPiecesMagic,
                     static_cast<unsigned>(pieces.size()),
                     static_cast<unsigned>(points),
                     data.data(),
                     data.size());
}

[[nodiscard]] bool samePieces(const za::Vector<convex::Piece>& a, const za::Vector<convex::Piece>& b)
{
    if (a.size() != b.size())
    {
        return false;
    }
    for (za::SizeT i = 0; i < a.size(); i++)
    {
        if (a[i].points.size() != b[i].points.size() ||
            ZA_MEMCMP(a[i].points.data(), b[i].points.data(), a[i].points.size() * sizeof(glm::vec3)) != 0)
        {
            return false;
        }
    }
    return true;
}
} // namespace

// A gun's convex pieces (decompose), read from the disk when a session before cut them (vr_gun_pieces_cache 1: the
// same pieces; 2: cut as well and compared, the cut ones used); true: read.
[[nodiscard]] bool cutGun(const za::Vector<glm::vec3>& triangles,
                          const convex::Settings&      settings,
                          za::Vector<convex::Piece>&   pieces,
                          convex::Report&              report,
                          const char*                  name)
{
    QVR_TRACY_SCOPE(tracyScope, "gun pieces cut");
    const int                mode     = static_cast<int>(za::clamp(vr_gun_pieces_cache.value, 0.f, 2.f));
    const unsigned long long key      = mode ? gunPiecesKey(triangles, settings) : 0;
    const double             t0       = Sys_DoubleTime();
    const bool               fromDisk = mode && readGunPieces(key, pieces, report, name);
#ifdef QVR_TRACY
    char detail[192];
    snprintf(detail,
             sizeof(detail),
             "%s mode=%d hit=%d key=%016llx corners=%zu most=%d",
             name,
             mode,
             fromDisk,
             key,
             static_cast<za::SizeT>(triangles.size()),
             settings.maxPieces);
    VR_TracyText(detail);
#endif
    if (fromDisk)
    {
        gunPiecesDisk.read.fetchAddSeqCst(1);
        report.ms = (Sys_DoubleTime() - t0) * 1000.0; // (the read's time)
        if (mode < 2)
        {
            return true;
        }
    }
    za::Vector<convex::Piece> cut;
    convex::Report            cutReport;
    if (!convex::decompose(triangles, settings, cut, &cutReport))
    {
        cut.clear();
    }
    gunPiecesDisk.cut.fetchAddSeqCst(1);
    if (fromDisk)
    {
        gunPiecesDisk.checked.fetchAddSeqCst(1);
        diskcache::noteChecked(diskcache::Product::GunPieces, samePieces(pieces, cut), name);
        if (!samePieces(pieces, cut))
        {
            gunPiecesDisk.differed.fetchAddSeqCst(1);
            Con_Warning("vr_gun_pieces_cache 2: %s's convex pieces differ from their file (%d of %d so far)\n",
                        name,
                        gunPiecesDisk.differed.loadSeqCst(),
                        gunPiecesDisk.checked.loadSeqCst());
        }
    }
    else if (mode)
    {
        writeGunPieces(key, cut, cutReport);
        gunPiecesDisk.written.fetchAddSeqCst(1);
    }
    pieces = ZA_MOVE(cut);
    report = cutReport;
    return false;
}

[[nodiscard]] PropHullKey gunKey(const qmodel_t* model, const glm::vec3& scale, const glm::vec3& scaleOrigin, const glm::vec3& offset)
{
    glm::vec3 lo, hi;
    held::modelBox(model, scale, scaleOrigin, offset, lo, hi);
    return PropHullKey{model, inHandFrame, {lo.x, lo.y, lo.z, hi.x, hi.y, hi.z}};
}

[[nodiscard]] PropHullKey lyingGunKey(edict_t* ent, qmodel_t* model, float open, const glm::vec3& lo, const glm::vec3& hi)
{
    if (open > 0.f)
    {
        return posedKey(ent, model, open, lo, hi);
    }
    if (const int frame = static_cast<int>(ent->v.frame); frame != 0)
    {
        return PropHullKey{model, frame, {lo.x, lo.y, lo.z, hi.x, hi.y, hi.z}};
    }
    const FieldOffsets& f = fields();
    return gunKey(model, fieldVec(ent, f.model_scale), fieldVec(ent, f.model_scale_origin), fieldVec(ent, f.model_offset));
}

[[nodiscard]] const GunShapeCache::Entry* findGunShape(const PropHullKey& key, int most)
{
    const auto it = za::findIf(gunShapes.entries.begin(),
                               gunShapes.entries.end(),
                               [&](const GunShapeCache::Entry& e)
    {
        return e.most == most &&
               (e.key == key || (key.frame == inHandFrame && e.key.frame == inHandFrame && e.key.model == key.model));
    });
    return it != gunShapes.entries.end() ? &*it : nullptr;
}

const GunShapeCache::Entry& addGunShape(const PropHullKey&               key,
                                        int                              most,
                                        const za::Vector<convex::Piece>& pieces,
                                        const convex::Report&            report)
{
    const int first = static_cast<int>(gunShapes.pieceEnds.size());
    for (const convex::Piece& piece : pieces)
    {
        gunShapes.points.emplaceBackRange(piece.points.data(), piece.points.size());
        gunShapes.pieceEnds.pushBack(static_cast<int>(gunShapes.points.size()));
    }
    gunShapes.entries.pushBack(GunShapeCache::Entry{key, most, first, static_cast<int>(pieces.size()), report});
    return gunShapes.entries.back();
}

// A held gun's pieces mirrored (the off hand's: y negated), from the main hand's (`base`, `baseKey`).
[[nodiscard]] const za::Vector<b3HullData*>& mirroredPieces(const PropHullKey& baseKey, const za::Vector<b3HullData*>& base)
{
    const PropHullKey key{baseKey.model, mirroredFrame, baseKey.box};
    auto              it = world->gunPieces.find(key);
    if (it != world->gunPieces.end())
    {
        return it->second;
    }
    za::Vector<b3HullData*> hulls;
    za::Vector<b3Vec3>      points;
    for (const b3HullData* piece : base)
    {
        points.clear();
        for (int i = 0; i < piece->vertexCount; i++)
        {
            const b3Vec3 p = b3GetHullPoints(piece)[i];
            points.pushBack(b3Vec3{p.x, -p.y, p.z});
        }
        if (b3HullData* hull = convex::hull(points.data(), static_cast<int>(points.size()), static_cast<int>(points.size())))
        {
            hulls.pushBack(hull);
        }
    }
    if (const auto report = world->gunReports.find(baseKey); report != world->gunReports.end())
    {
        world->gunReports[key] = report->second;
    }
    return world->gunPieces.emplace(key, ZA_MOVE(hulls)).first->second;
}

// A gun's seated magazine (vr_reload_mag_collide: solid with the gun) as one hull (metres) of its drawn `vertices`
// (units, in the gun's entity's axes: held::magazineVertices), kept a world by its model, `code` (a held gun's -4, -5
// mirrored; a lying one's -6) and its vertices' box (the gun's drawn transform). nullptr: none.
[[nodiscard]] const b3HullData* magazineHull(const qmodel_t* mag, int code, const za::Vector<glm::vec3>& vertices)
{
    if (vertices.size() < 4)
    {
        return nullptr;
    }
    glm::vec3 lo{1e30f}, hi{-1e30f};
    for (const glm::vec3& v : vertices)
    {
        lo = glm::min(lo, v);
        hi = glm::max(hi, v);
    }
    const PropHullKey key{mag, code, {lo.x, lo.y, lo.z, hi.x, hi.y, hi.z}};
    auto              it = world->propHulls.find(key);
    if (it != world->propHulls.end())
    {
        return it->second;
    }
    za::Vector<b3Vec3> points;
    points.reserve(vertices.size());
    for (const glm::vec3& v : vertices)
    {
        points.pushBack(world->toM(v));
    }
    b3HullData* hull = convex::hull(points.data(), static_cast<int>(points.size()), 32);
    if (vr_debug_box3d.value && hull)
    {
        Con_Printf("box3d: %s seated: a hull of %d vertices, %.2f x %.2f x %.2f units\n",
                   mag->name,
                   hull->vertexCount,
                   hi.x - lo.x,
                   hi.y - lo.y,
                   hi.z - lo.z);
    }
    world->propHulls.emplace(key, hull);
    return hull;
}
[[nodiscard]] bool isGun(edict_t* ent)
{
    return entclass::isGun(ent);
}

namespace
{
void noteHullBuild(const qmodel_t* model, int frame, double ms)
{
    HullBuildStats& s = hullBuilds;
    s.built++;
    s.ms += ms;
    s.mostMs     = za::max(s.mostMs, ms);
    za::SizeT at = s.slowest.size();
    while (at > 0 && s.slowest[at - 1].ms < ms)
    {
        at--;
    }
    if (at >= s.slowest.size())
    {
        return;
    }
    for (za::SizeT i = s.slowest.size() - 1; i > at; i--)
    {
        s.slowest[i] = s.slowest[i - 1];
    }
    HullBuildStats::Slow& slow = s.slowest[at];
    q_strlcpy(slow.model, model ? model->name : "?", sizeof(slow.model));
    slow.frame = frame;
    slow.ms    = ms;
    slow.time  = qcvm ? qcvm->time : 0.0;
}
} // namespace

// The prop's drawn corners (metres), false if it has too few for a hull.
[[nodiscard]] bool propHullPoints(edict_t* ent, za::Vector<b3Vec3>& points)
{
    // The thin bevels and bands compete for the hull budget, leaving an asymmetric
    // support polygon. Keep the six outer ends on each flat cap of the bundle.
    if (const auto* model = modelOf(ent); model && modelmeta::is(model, modelmeta::Id::VrDynbundle))
    {
        points.clear();
        // As for a mesh's drawn vertices, including non-uniform scaling about a pivot and
        // Held Object Offsets. The hull cache already keys on these transformed bounds.
        const auto add = [&](const glm::vec3& point) { points.pushBack(world->toM(held::drawnModelPoint(ent, point))); };
        constexpr float radius = 2.43f; // 1.63 centre spacing plus the outer tube
        constexpr float y      = 0.8660254f * radius;
        for (float z : {-4.5f, 4.5f})
        {
            for (float sign : {-1.f, 1.f})
            {
                add(glm::vec3{sign * radius, 0.f, z});
                add(glm::vec3{sign * radius * 0.5f, y, z});
                add(glm::vec3{sign * radius * 0.5f, -y, z});
            }
        }
        return true;
    }
    za::Vector<glm::vec3>& vertices = scratch.propVerts;
    if (!held::drawnVertices(ent, vertices) || vertices.size() < 4)
    {
        return false;
    }
    points.clear();
    points.reserve(vertices.size());
    for (const glm::vec3& v : vertices)
    {
        points.pushBack(world->toM(v));
    }
    return true;
}

// A loose stone has 14 corners and no more: with the 24 to 36 that reach every drawn one it is a ball of small faces,
// and one in fifty rocked from face to face for good. 14 leave a drawn corner at most 0.6 units out.
// (Weapons first: a rocket launcher's name begins as a rock's.)
[[nodiscard]] HullDetail hullDetail(edict_t* ent, const qmodel_t* model)
{
    if (isWeaponLike(ent))
    {
        return {32, true};
    }
    return modelmeta::has(model, modelmeta::Trait::Rock) ? HullDetail{14, false} : HullDetail{16, true};
}

// The prop's hull of its drawn corners (any thread: prebuildPropHulls). A weapon's shape in detail (budget 32: it rests
// on its side, its grip, its magazine); the rest a little blockier (16: a backpack, a gib: a rounded hull rolls down a
// slope, a real one's give stops it). But never short of the drawn surface by more than hullTolerance: the hull is a
// subset of the drawn corners (Box3D's quickhull stops at the budget), and a corner left out is drawn inside what the
// body rests on (a corpse's 16-corner hull left its drawn back 1.3 units in the floor). The budget grows until every
// drawn corner is within it (a stone's doesn't: hullDetail). A flat model's hull is thinner than Box3D can collide
// well: none (its box instead).
[[nodiscard]] b3HullData* propHullOf(const za::Vector<b3Vec3>& points, HullDetail detail, float m2u)
{
    b3HullData* hull = detail.grows ? fittedHull(points, detail.corners, m2u)
                                    : b3CreateHull(points.data(), static_cast<int>(points.size()), detail.corners);
    if (hull && hull->innerRadius * m2u < 0.25f)
    {
        b3DestroyHull(hull);
        hull = nullptr;
    }
    return hull;
}

// The prop's hull: the convex hull of its drawn surface (an alias model's frame, a brush model's faces: the ammo and
// health boxes as drawn, not Quake's padded box), or none (nullptr: its box).
[[nodiscard]] b3HullData* propHull(edict_t* ent, qmodel_t* model, const glm::vec3& lo, const glm::vec3& hi)
{
    const PropHullKey key{model, static_cast<int>(ent->v.frame), {lo.x, lo.y, lo.z, hi.x, hi.y, hi.z}};
    auto              it = world->propHulls.find(key);
    if (it != world->propHulls.end())
    {
        return it->second;
    }
    const double       t0   = Sys_DoubleTime();
    b3HullData*        hull = nullptr;
    za::Vector<b3Vec3> points;
    if (const auto pending = world->pendingHulls.find(key); pending != world->pendingHulls.end())
    {
        hull = pending->second.get(); // (built ahead: done, or waited for, or built here if no worker came to it)
        world->pendingHulls.erase(pending);
        hullBuilds.ahead++;
    }
    else if (propHullPoints(ent, points))
    {
        hull = propHullOf(points, hullDetail(ent, model), world->m2u);
    }
    if (vr_debug_box3d.value)
    {
        Con_Printf("box3d: %s frame %d: %s\n",
                   model->name,
                   key.frame,
                   hull ? va("a hull of %d vertices, %.0f cm^3", hull->vertexCount, hull->volume * 1e6f) : "a box");
    }
    noteHullBuild(model, key.frame, (Sys_DoubleTime() - t0) * 1000.0);
    world->propHulls.emplace(key, hull);
    return hull;
}

// propguns: the key of gun `ent`'s shape with its parts posed `open` degrees (view::gunParts): its frame's place in the
// key a code of its own (below -1000: not a frame, nor actorHull's -1, inHandFrame or mirroredFrame).
[[nodiscard]] PropHullKey posedKey(edict_t* ent, qmodel_t* model, float open, const glm::vec3& lo, const glm::vec3& hi)
{
    return PropHullKey{model,
                       -1000 - static_cast<int>(open * 10.f + 0.5f) -
                           100000 * za::clamp(static_cast<int>(ent->v.frame), 0, 99),
                       {lo.x, lo.y, lo.z, hi.x, hi.y, hi.z}};
}

// propguns (his VR note 2026-12-04: "the cylinder doesn't contribute to its collision mesh, so it goes through walls"):
// the hull of the gun `ent` with its parts posed `open` degrees (held::drawnPosedVertices: the open super shotgun's
// barrels turned down, the revolver's crane and cylinder swung out), as propHull's of its own frame; nullptr none.
[[nodiscard]] b3HullData* posedPropHull(edict_t* ent, qmodel_t* model, float open, const glm::vec3& lo, const glm::vec3& hi)
{
    const PropHullKey key = posedKey(ent, model, open, lo, hi);
    if (auto it = world->propHulls.find(key); it != world->propHulls.end())
    {
        return it->second;
    }
    b3HullData*            hull     = nullptr;
    za::Vector<glm::vec3>& vertices = scratch.propVerts;
    if (held::drawnPosedVertices(ent, open, vertices) && vertices.size() >= 4)
    {
        za::Vector<b3Vec3> points;
        points.reserve(vertices.size());
        for (const glm::vec3& v : vertices)
        {
            points.pushBack(world->toM(v));
        }
        hull = propHullOf(points, {32, true}, world->m2u);
    }
    if (vr_debug_box3d.value)
    {
        Con_Printf("box3d: %s posed %.0f deg open: %s\n",
                   model->name,
                   open,
                   hull ? va("a hull of %d vertices", hull->vertexCount) : "none");
    }
    world->propHulls.emplace(key, hull);
    return hull;
}

// A monster's (or another solid alias model's) hull: its drawn model at rest (frame 0, its first stand frame), as
// props' are (propHull's cache, frame -1), turned with its yaw: props rest against the monster, not against Quake's
// box round it (a grunt's is 32 units wide, its drawn body half that). The one shape for all its frames: a body's
// shape made again as it animates would lose its contacts (their warm start, and a new touch each time). nullptr: its
// box.
[[nodiscard]] b3HullData* actorHull(edict_t* ent, qmodel_t* model)
{
    const PropHullKey key{model, -1, {}};
    auto              it = world->propHulls.find(key);
    if (it != world->propHulls.end())
    {
        return it->second;
    }
    const double           t0       = Sys_DoubleTime();
    b3HullData*            hull     = nullptr;
    za::Vector<glm::vec3>& vertices = scratch.actorVerts;
    const float            frame    = ent->v.frame;
    ent->v.frame                    = 0.f;
    const bool drawn                = held::drawnVertices(ent, vertices);
    ent->v.frame                    = frame;
    if (drawn && vertices.size() >= 4)
    {
        za::Vector<b3Vec3> points;
        points.reserve(vertices.size());
        for (const glm::vec3& v : vertices)
        {
            points.pushBack(world->toM(v));
        }
        hull = b3CreateHull(points.data(), static_cast<int>(points.size()), 24);
        if (hull && hull->innerRadius * world->m2u < 2.f)
        {
            b3DestroyHull(hull); // a thin thing (a sprite-like model): Quake's box
            hull = nullptr;
        }
    }
    if (vr_debug_box3d.value)
    {
        Con_Printf("box3d: %s at rest: %s\n",
                   model->name,
                   hull ? va("a hull of %d vertices, %.0f litres", hull->vertexCount, hull->volume * 1e3f) : "its box");
    }
    noteHullBuild(model, -1, (Sys_DoubleTime() - t0) * 1000.0);
    world->propHulls.emplace(key, hull);
    return hull;
}
[[nodiscard]] b3ShapeDef shapeDef(int num, za::U64 category, za::U64 mask)
{
    b3ShapeDef def               = b3DefaultShapeDef();
    def.userData                 = userOf(num);
    def.filter.categoryBits      = category;
    def.filter.maskBits          = mask;
    def.baseMaterial.friction    = za::max(vr_throw_friction.value, 0.f);
    def.baseMaterial.restitution = 0.f;
    def.density                  = 1.f;
    return def;
}

// An explosion's chunk (vr_explosiondebris.cpp: progs/vr_explosion_debris.mdl, its size its box).
[[nodiscard]] bool isChunk(const qmodel_t* model)
{
    return model && modelmeta::is(model, modelmeta::Id::VrExplosionDebris);
}

// Whether a contact's shapes are a chunk's: its sounds, touches and impacts are left out (a chunk at 9 m/s would
// knock a crate's sound, touch a door, set off an explosive box's hard hit).
[[nodiscard]] bool chunkPair(b3ShapeId a, b3ShapeId b)
{
    return ((b3Shape_GetFilter(a).categoryBits | b3Shape_GetFilter(b).categoryBits) & catChunk) != 0;
}

// A chunk's shape: a sphere as wide as its box (its entity's size), its own mass (.vr_prop_mass), bouncing as
// vr_explosion_debris_bounce, no events or filtering of its own (made inside a monster, Box3D pushes it out).
void addChunkShape(edict_t* ent, int num, b3BodyId body)
{
    b3ShapeDef  def                    = shapeDef(num, catProp | catChunk, chunkMask);
    const float radius                 = za::max(ent->v.maxs[0], 0.25f) / world->m2u;
    const float volume                 = 4.18879f * radius * radius * radius;
    def.density                        = za::max(massSetting(ent, nullptr), 1e-4f) / za::max(volume, 1e-9f);
    def.baseMaterial.restitution       = CLAMP(0.f, vr_explosion_debris_bounce.value, 1.f);
    def.baseMaterial.rollingResistance = 0.2f; // (a sphere: it settles instead of rolling across the floor)
    def.enableContactEvents            = false;
    def.enableHitEvents                = false;
    def.enablePreSolveEvents           = false;
    def.enableCustomFiltering          = false;
    const b3Sphere sphere{b3Vec3{0.f, 0.f, 0.f}, radius};
    b3CreateSphereShape(body, &def, &sphere);
}

// One cache entry per mount in this physics world. No view or local seat is needed.
const qmodel_t* magazineModelOf(const qmodel_t* gun)
{
    const MagMount* mount = magMountFor(gun);
    return mount ? loadedModel(world->magazines[mount - magMounts], mount->model, world->generation) : nullptr;
}

// The magazine seated in the gun `ent` lying about (drawn by the client: immersive reloading, its magazine in, not
// QVR_WPNFLAG_NOMAG), solid with it (vr_reload_mag_collide): its model (magazineModelOf), nullptr none.
[[nodiscard]] const qmodel_t* seatedMagazine(edict_t* ent, const qmodel_t* model)
{
    if (!vr_reload_mag_collide.value || reloadModeBest() != 3 || !model || model->type != mod_alias || !isGun(ent))
    {
        return nullptr;
    }
    constexpr int weaponFlagNoMag = 16; // QC's QVR_WPNFLAG_NOMAG (vr_defs.qc)
    if (static_cast<int>(fieldFloatOr(ent, fields().weaponflags, 0.f)) & weaponFlagNoMag)
    {
        return nullptr;
    }
    return magazineModelOf(model);
}

// The attachment on the gun `ent` lying about or flying (its weapon record's, vr_attach.hpp: a bayonet), when its
// weapon takes it: its kind, attach::None if none.
[[nodiscard]] int fittedAttachment(edict_t* ent, const qmodel_t* model)
{
    if (!model || model->type != mod_alias || !isGun(ent))
    {
        return qvr::attach::None;
    }
    const int kind = qvr::attach::kindOfRef(ent, fields().weaponinst);
    return kind != qvr::attach::None && qvr::attach::mount(weapons::slotForModel(model), kind).fits ? kind : qvr::attach::None;
}

// That attachment as one hull of its drawn vertices (held::drawnAttachmentVertices), solid with the gun (addPropShapes):
// it collides by it, and a bayonet leads a gun thrown point first into what its point sticks in. nullptr: none.
[[nodiscard]] const b3HullData* attachmentHull(edict_t* ent, const qmodel_t* model)
{
    const int                          kind     = fittedAttachment(ent, model);
    const qvr::attach::KindInfo* const info     = qvr::attach::info(kind);
    qmodel_t* const                    att      = info ? Mod_ForName(info->model, false) : nullptr;
    za::Vector<glm::vec3>&             vertices = scratch.magVerts;
    if (!att || !held::drawnAttachmentVertices(ent, kind, vertices))
    {
        return nullptr;
    }
    return magazineHull(att, -7, vertices); // (kept by its model and its box: the gun's mount and drawn transform)
}
} // namespace box3d::detail

za::SizeT qvr::box3d::meshBytes()
{
    za::SizeT bytes = 0;
    for (const MeshCache& c : meshCache)
    {
        for (const LevelChunk& chunk : c.chunks)
        {
            bytes += static_cast<za::SizeT>(chunk.mesh->byteCount);
        }
    }
    return bytes;
}
