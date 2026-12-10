// vr_box3d_carve.cpp -- the carved world in Box3D's world (geomodphys; DEFORMATION.md "Path 3", ROUND28 "geomodphys"):
// props, corpses and ragdolls fall through a crater and through a hole in a wall instead of resting on the faces the
// carve took away. The level's shape is its faces as a triangle mesh made once a map (vr_box3d_mesh.cpp worldMesh);
// a carve promotes the world inside a box to runtime brushes (vr_geomod.hpp), which Box3D already has as movers (their
// hull 0's convex pieces), but the mesh still held the world's own faces there. Now each time the boxes change
// (geomod::version) the mesh is made again less the boxes, on the job pool, and the shape takes it the next frame:
// every triangle meeting a box clipped to its parts outside all of them (a face's part inside a box is the promoted
// pieces' to collide with, with the crater cut in them). Shared by Path 3's commands, the explosions' craters and a
// saved game's boxes (restoreAfterLoad); no box left (a new map): the cached mesh again.
//
// geomodbox3d (ROUND28): the level is in chunks (cubes of vr_box3d_level_chunk units, chunksOf: each chunk its own
// mesh shape on the level's one static body, its triangles with their neighbours as context, so the seams collide as
// the whole mesh did), and a carve makes again only the chunks its boxes meet: each less the boxes meeting it, its
// shape destroyed and made again (which wakes the bodies touching it). A big map's carve no longer remakes the whole
// level's mesh (vrstart: ~300k triangles).
//
// Debug: vr_debug_box3d prints each carve's chunks made again, their triangles and time.
#include "vr_box3d_internal.hpp"
#include "vr_geomod.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace box3d::detail
{
namespace
{
// (units) a triangle this near a box meets it; the clipped parts thinner than this are dropped
constexpr double touch = 1e-3;
// (frames) the most the shape waits for the pool's mesh before waiting for it on this thread
constexpr int waitFrames = 3;

struct Poly
{
    za::Array<glm::dvec3, 16> p{};
    int                       n{0};
};

[[nodiscard]] bool meets(const Poly& poly, const glm::dvec3& lo, const glm::dvec3& hi)
{
    glm::dvec3 a{1e30}, b{-1e30};
    for (int i = 0; i < poly.n; i++)
    {
        a = glm::min(a, poly.p[static_cast<za::SizeT>(i)]);
        b = glm::max(b, poly.p[static_cast<za::SizeT>(i)]);
    }
    return a.x < hi.x - touch && b.x > lo.x + touch && a.y < hi.y - touch && b.y > lo.y + touch && a.z < hi.z - touch &&
           b.z > lo.z + touch;
}

// `in` split by the plane axis = at: the part on the side `sign` (+1: above) into `out` (Sutherland-Hodgman; the
// vertices' order kept, so the winding is).
void clipSide(const Poly& in, int axis, double at, double sign, Poly& out)
{
    out.n = 0;
    for (int i = 0; i < in.n; i++)
    {
        const glm::dvec3& a  = in.p[static_cast<za::SizeT>(i)];
        const glm::dvec3& b  = in.p[static_cast<za::SizeT>((i + 1) % in.n)];
        const double      da = (a[axis] - at) * sign, db = (b[axis] - at) * sign;
        if (da >= 0.0 && out.n < 16)
        {
            out.p[static_cast<za::SizeT>(out.n++)] = a;
        }
        if (((da > 0.0 && db < 0.0) || (da < 0.0 && db > 0.0)) && out.n < 16)
        {
            // (the same point from either triangle sharing the edge: from its lower end, by the coordinates)
            const bool        ab = a.x < b.x || (a.x == b.x && (a.y < b.y || (a.y == b.y && a.z < b.z)));
            const glm::dvec3& p  = ab ? a : b;
            const glm::dvec3& q  = ab ? b : a;
            const double      t  = (at - p[axis]) / (q[axis] - p[axis]);
            glm::dvec3        x  = p + (q - p) * t;
            x[axis]              = at;
            out.p[static_cast<za::SizeT>(out.n++)] = x;
        }
    }
}

// The parts of `in` outside the box lo..hi appended to `out` (at most six: each side's slab peeled off in turn).
void subtractBox(const Poly& in, const glm::dvec3& lo, const glm::dvec3& hi, za::Vector<Poly>& out)
{
    Poly rest = in, part, inner;
    for (int side = 0; side < 6 && rest.n >= 3; side++)
    {
        const int    axis = side / 2;
        const bool   high = side & 1;
        const double at   = high ? hi[axis] : lo[axis];
        clipSide(rest, axis, at, high ? 1.0 : -1.0, part); // outside this side
        if (part.n >= 3)
        {
            out.pushBack(part);
        }
        clipSide(rest, axis, at, high ? -1.0 : 1.0, inner); // inside it: on to the next side
        rest = inner;
    }
}
} // namespace

// The parts of `base` outside every box (each triangle meeting one clipped to its parts outside all of them), its
// context triangles (b3_contextTriangle: a level chunk's) clipped the same and kept as context. Null: none of its own
// left.
b3MeshData* carvedMeshOf(const b3MeshData* base, const za::Vector<glm::dvec3>& boxes, float m2u)
{
    const b3Vec3*         verts = b3GetMeshVertices(base);
    const b3MeshTriangle* tris  = b3GetMeshTriangles(base);
    const uint8_t*        flags = b3GetMeshFlags(base);
    if (!verts || !tris || base->triangleCount <= 0)
    {
        return nullptr;
    }
    const double        u = m2u;
    za::Vector<b3Vec3>  vertices(verts, verts + base->vertexCount);
    za::Vector<za::I32> own, context;
    own.reserve(static_cast<za::SizeT>(base->triangleCount) * 3);
    const za::SizeT  boxCount = boxes.size() / 2;
    za::Vector<Poly> parts, next;
    const auto       unitsOf = [&](za::I32 i)
    {
        const b3Vec3& v = verts[i];
        return glm::dvec3{v.x, v.y, v.z} * u;
    };
    for (za::I32 t = 0; t < base->triangleCount; t++)
    {
        const b3MeshTriangle& tri     = tris[t];
        za::Vector<za::I32>&  indices = flags && (flags[t] & b3_contextTriangle) ? context : own;
        Poly                  poly;
        poly.n    = 3;
        poly.p[0] = unitsOf(tri.index1);
        poly.p[1] = unitsOf(tri.index2);
        poly.p[2] = unitsOf(tri.index3);
        bool any  = false;
        for (za::SizeT b = 0; b < boxCount && !any; b++)
        {
            any = meets(poly, boxes[2 * b], boxes[2 * b + 1]);
        }
        if (!any)
        {
            indices.pushBack(tri.index1);
            indices.pushBack(tri.index2);
            indices.pushBack(tri.index3);
            continue;
        }
        parts.clear();
        parts.pushBack(poly);
        for (za::SizeT b = 0; b < boxCount && !parts.empty(); b++)
        {
            next.clear();
            for (const Poly& part : parts)
            {
                if (meets(part, boxes[2 * b], boxes[2 * b + 1]))
                {
                    subtractBox(part, boxes[2 * b], boxes[2 * b + 1], next);
                }
                else
                {
                    next.pushBack(part);
                }
            }
            parts.swap(next);
        }
        for (const Poly& part : parts)
        {
            const auto first = static_cast<za::I32>(vertices.size());
            for (int k = 0; k < part.n; k++)
            {
                const glm::dvec3 m = part.p[static_cast<za::SizeT>(k)] / u;
                vertices.pushBack(b3Vec3{static_cast<float>(m.x), static_cast<float>(m.y), static_cast<float>(m.z)});
            }
            for (int k = 2; k < part.n; k++)
            {
                const glm::dvec3 e1 = part.p[static_cast<za::SizeT>(k - 1)] - part.p[0];
                const glm::dvec3 e2 = part.p[static_cast<za::SizeT>(k)] - part.p[0];
                if (glm::length(glm::cross(e1, e2)) < touch)
                {
                    continue; // (a sliver)
                }
                indices.pushBack(first);
                indices.pushBack(first + k - 1);
                indices.pushBack(first + k);
            }
        }
    }
    if (own.empty())
    {
        return nullptr;
    }
    const auto contextCount = static_cast<int>(context.size() / 3);
    own.insert(own.end(), context.begin(), context.end());
    b3MeshDef def{};
    def.vertices        = vertices.data();
    def.stride          = 0;
    def.indices         = own.data();
    def.materialIndices = nullptr;
    def.vertexCount     = static_cast<int>(vertices.size());
    def.triangleCount   = static_cast<int>(own.size() / 3);
    def.weldVertices = true; // (the clipped parts' corners joined with each other's and the mesh's: their edges shared)
    def.weldTolerance        = static_cast<float>(0.01 / u);
    def.useMedianSplit       = false;
    def.identifyEdges        = true;
    def.clockWiseWinding     = false;
    def.contextTriangleCount = contextCount;
    return b3CreateMesh(&def, nullptr, 0);
}

namespace
{
jobs::Site chunkSite{"box3d level chunks"};  // seat-shared: chunksOf's parallelFor counters (vr_jobs_sites)
jobs::Site carveSite{"box3d carved chunks"}; // seat-shared: the carve job's parallelFor counters (vr_jobs_sites)
} // namespace

za::Vector<b3MeshData*> chunksOf(const b3MeshData* mesh, float cell, float m2u)
{
    za::Vector<b3MeshData*> out;
    const b3Vec3*           verts = mesh ? b3GetMeshVertices(mesh) : nullptr;
    const b3MeshTriangle*   tris  = mesh ? b3GetMeshTriangles(mesh) : nullptr;
    if (!verts || !tris || mesh->triangleCount <= 0 || cell <= 0.f)
    {
        return out;
    }
    const auto triangleCount = static_cast<za::SizeT>(mesh->triangleCount);
    const auto vertexCount   = static_cast<za::SizeT>(mesh->vertexCount);
    const auto corner        = [&](za::SizeT t, int k)
    {
        const b3MeshTriangle& tri = tris[t];
        return k == 0 ? tri.index1 : k == 1 ? tri.index2 : tri.index3;
    };
    // Each triangle into the cube its middle is in (the chunks in the order their first triangle comes).
    const auto keyOf = [](const glm::ivec3& c)
    {
        const auto part = [](int v) { return static_cast<za::U64>(static_cast<za::U32>(v) & 0x1fffffu); };
        return (part(c.x) << 42) | (part(c.y) << 21) | part(c.z);
    };
    const double                                   perCell = static_cast<double>(m2u) / cell; // (cells a metre)
    ankerl::unordered_dense::map<za::U64, za::I32> chunkOfKey;
    za::Vector<za::Vector<za::I32>>                own;
    for (za::SizeT t = 0; t < triangleCount; t++)
    {
        glm::dvec3 middle{0.0};
        for (int k = 0; k < 3; k++)
        {
            const b3Vec3& v = verts[corner(t, k)];
            middle += glm::dvec3{v.x, v.y, v.z} / 3.0;
        }
        const auto [it, made] = chunkOfKey.try_emplace(keyOf(glm::ivec3{glm::floor(middle * perCell)}),
                                                       static_cast<za::I32>(own.size()));
        if (made)
        {
            own.emplaceBack();
        }
        own[static_cast<za::SizeT>(it->second)].pushBack(static_cast<za::I32>(t));
    }
    // Each corner's triangles (its fan).
    za::Vector<za::I32> fanStart(vertexCount + 1, 0), fans(triangleCount * 3);
    for (za::SizeT t = 0; t < triangleCount; t++)
    {
        for (int k = 0; k < 3; k++)
        {
            fanStart[static_cast<za::SizeT>(corner(t, k)) + 1]++;
        }
    }
    for (za::SizeT v = 0; v < vertexCount; v++)
    {
        fanStart[v + 1] += fanStart[v];
    }
    {
        za::Vector<za::I32> at(fanStart.begin(), fanStart.end() - 1);
        for (za::SizeT t = 0; t < triangleCount; t++)
        {
            for (int k = 0; k < 3; k++)
            {
                fans[static_cast<za::SizeT>(at[static_cast<za::SizeT>(corner(t, k))]++)] = static_cast<za::I32>(t);
            }
        }
    }
    out.resize(own.size(), nullptr);
    jobs::parallelFor(chunkSite,
                      own.size(),
                      1,
                      [&](za::SizeT begin, za::SizeT end)
    {
        ankerl::unordered_dense::set<za::I32>          taken;
        ankerl::unordered_dense::map<za::I32, za::I32> local;
        za::Vector<za::I32>                            context, indices;
        za::Vector<b3Vec3>                             vertices;
        for (za::SizeT c = begin; c < end; c++)
        {
            const za::Vector<za::I32>& mine = own[c];
            taken.clear();
            local.clear();
            context.clear();
            indices.clear();
            vertices.clear();
            taken.insert(mine.begin(), mine.end());
            // (the context: every other triangle sharing a corner with one of the chunk's: its corners' fans whole)
            for (const za::I32 t : mine)
            {
                for (int k = 0; k < 3; k++)
                {
                    const auto v = static_cast<za::SizeT>(corner(static_cast<za::SizeT>(t), k));
                    for (za::I32 f = fanStart[v]; f < fanStart[v + 1]; f++)
                    {
                        if (taken.insert(fans[static_cast<za::SizeT>(f)]).second)
                        {
                            context.pushBack(fans[static_cast<za::SizeT>(f)]);
                        }
                    }
                }
            }
            const auto add = [&](za::I32 t)
            {
                for (int k = 0; k < 3; k++)
                {
                    const za::I32 v       = corner(static_cast<za::SizeT>(t), k);
                    const auto [it, made] = local.try_emplace(v, static_cast<za::I32>(vertices.size()));
                    if (made)
                    {
                        vertices.pushBack(verts[v]);
                    }
                    indices.pushBack(it->second);
                }
            };
            for (const za::I32 t : mine)
            {
                add(t);
            }
            for (const za::I32 t : context)
            {
                add(t);
            }
            b3MeshDef def{};
            def.vertices             = vertices.data();
            def.stride               = 0;
            def.indices              = indices.data();
            def.materialIndices      = nullptr;
            def.vertexCount          = static_cast<int>(vertices.size());
            def.triangleCount        = static_cast<int>(indices.size() / 3);
            def.weldVertices         = false; // (the whole mesh's corners: shared as there)
            def.weldTolerance        = 0.f;
            def.useMedianSplit       = false;
            def.identifyEdges        = true;
            def.clockWiseWinding     = false;
            def.contextTriangleCount = static_cast<int>(context.size());
            out[c]                   = b3CreateMesh(&def, nullptr, 0);
        }
    });
    za::SizeT kept = 0;
    for (b3MeshData* m : out)
    {
        if (m)
        {
            out[kept++] = m; // (a chunk of degenerate triangles only: none)
        }
    }
    out.resize(kept);
    return out;
}

float levelCell()
{
    const float c = vr_box3d_level_chunk.value;
    return c > 0.f ? za::max(c, 128.f) : 0.f;
}

const za::Vector<b3MeshData*>& levelChunks(MeshCache& c, float cell)
{
    if (c.chunkCell != cell)
    {
        freeChunks(c);
        const double t0 = Sys_DoubleTime();
        c.chunks        = chunksOf(c.mesh, cell, c.m2u);
        c.chunkCell     = cell;
        c.chunkMs       = (Sys_DoubleTime() - t0) * 1000.0;
    }
    return c.chunks;
}

void freeChunks(MeshCache& c)
{
    for (b3MeshData* m : c.chunks)
    {
        b3DestroyMesh(m);
    }
    c.chunks.clear();
    c.chunkCell = -1.f;
}

b3ShapeId makeLevelShape(const b3MeshData* mesh)
{
    b3ShapeDef      shape = shapeDef(0, catWorld, catProp | catCorpse | catGun); // (catGun: gunLevelMask)
    const b3ShapeId id    = b3CreateMeshShape(world->levelBody, &shape, mesh, b3Vec3_one);
    if (world->friction >= 0.f)
    {
        b3Shape_SetFriction(id, world->friction);
    }
    return id;
}

bool isLevelShape(b3ShapeId shape)
{
    return world && B3_IS_NON_NULL(world->levelBody) && B3_ID_EQUALS(b3Shape_GetBody(shape), world->levelBody);
}

void buildLevel()
{
    world->levelCell = levelCell();
    world->level.clear();
    if (!world->mesh)
    {
        return;
    }
    MeshCache*                     c      = findMesh(world->map, world->m2u);
    const za::Vector<b3MeshData*>* chunks = c && world->levelCell > 0.f ? &levelChunks(*c, world->levelCell) : nullptr;
    const auto                     add    = [&](const b3MeshData* m)
    {
        World::LevelPart& p = world->level.emplaceBack();
        p.base              = m;
        // (all its corners, the context's too: m->bounds are the colliding triangles' only, and a carve meeting only
        // its context changes its edges' angles)
        const b3Vec3* v = b3GetMeshVertices(m);
        glm::dvec3    lo{1e30}, hi{-1e30};
        for (int i = 0; i < m->vertexCount; i++)
        {
            lo = glm::min(lo, glm::dvec3{v[i].x, v[i].y, v[i].z});
            hi = glm::max(hi, glm::dvec3{v[i].x, v[i].y, v[i].z});
        }
        p.lo = lo * double{world->m2u};
        p.hi = hi * double{world->m2u};
    };
    if (chunks && !chunks->empty())
    {
        for (const b3MeshData* m : *chunks)
        {
            add(m);
        }
    }
    else
    {
        add(world->mesh);
    }
}

void makeLevelShapes()
{
    if (world->level.empty())
    {
        return;
    }
    b3BodyDef body   = b3DefaultBodyDef();
    body.type        = b3_staticBody;
    body.userData    = userOf(0);
    world->levelBody = b3CreateBody(world->id, &body);
    for (World::LevelPart& p : world->level)
    {
        p.shape = makeLevelShape(p.base);
    }
}

namespace
{
// Whether the box lo..hi meets the part's triangles' bounds (generously: one that only nears it, made again for
// nothing, clips none of its triangles).
[[nodiscard]] bool meetsPart(const World::LevelPart& p, const glm::dvec3& lo, const glm::dvec3& hi)
{
    constexpr double pad = 1.0;
    return lo.x < p.hi.x + pad && hi.x > p.lo.x - pad && lo.y < p.hi.y + pad && hi.y > p.lo.y - pad &&
           lo.z < p.hi.z + pad && hi.z > p.lo.z - pad;
}

// The remade parts' shapes made again (each old one destroyed: the bodies touching it woken), their meshes taken.
void take(za::Vector<World::Remake>&& made)
{
    const double t0        = Sys_DoubleTime();
    int          triangles = 0;
    double       jobMs = 0.0, longest = 0.0; // (the pool's: all the parts', the slowest part's)
    for (World::Remake& r : made)
    {
        jobMs += r.ms;
        longest             = za::max(longest, r.ms);
        World::LevelPart& p = world->level[r.part];
        if (B3_IS_NON_NULL(p.shape))
        {
            b3DestroyShape(p.shape, false);
            p.shape = b3_nullShapeId;
        }
        const b3MeshData* m = r.boxes.empty() ? p.base : r.mesh; // (null with boxes: all of it carved away)
        if (m)
        {
            p.shape = makeLevelShape(m);
            triangles += m->triangleCount;
        }
        if (p.carved)
        {
            b3DestroyMesh(p.carved); // (after its shape went)
        }
        p.carved = r.boxes.empty() ? nullptr : r.mesh;
        p.boxes  = ZA_MOVE(r.boxes);
    }
    world->carveVersion = world->carveJobVersion;
    world->carveRemade  = static_cast<int>(made.size());
    if (vr_debug_box3d.value)
    {
        Con_Printf(
            "box3d: the carved world: %d boxes, %d of the level's %d parts made again (%d triangles, context "
            "too): %.2f ms on the pool (the slowest part %.2f), taken %.1f ms after the carve (%d frames "
            "waited), put in their shapes in %.2f ms\n",
            qvr::geomod::boxCount(),
            static_cast<int>(made.size()),
            static_cast<int>(world->level.size()),
            triangles,
            jobMs,
            longest,
            (t0 - world->carveStart) * 1000.0,
            world->carveFrames,
            (Sys_DoubleTime() - t0) * 1000.0);
    }
}
} // namespace

void carveFrame()
{
    if (!world || world->level.empty())
    {
        return;
    }
    const unsigned version = qvr::geomod::version();
    if (world->carveJob.valid())
    {
        // (taken when made, or after a few frames on this thread: never a frame's long wait while the pool is busy)
        if (world->carveJob.ready() || ++world->carveFrames >= waitFrames)
        {
            take(world->carveJob.get());
        }
        return;
    }
    if (version == world->carveVersion)
    {
        return;
    }
    // The parts whose boxes changed: each with the boxes meeting it now.
    const za::Vector<glm::dvec3>& boxes = qvr::geomod::boxList();
    za::Vector<World::Remake>     todo;
    za::Vector<glm::dvec3>        meeting;
    bool                          clip = false;
    for (za::SizeT i = 0; i < world->level.size(); i++)
    {
        meeting.clear();
        for (za::SizeT b = 0; b + 1 < boxes.size(); b += 2)
        {
            if (meetsPart(world->level[i], boxes[b], boxes[b + 1]))
            {
                meeting.pushBack(boxes[b]);
                meeting.pushBack(boxes[b + 1]);
            }
        }
        if (meeting != world->level[i].boxes)
        {
            World::Remake& r = todo.emplaceBack();
            r.part           = i;
            r.boxes          = meeting;
            clip             = clip || !meeting.empty();
        }
    }
    world->carveJobVersion = version;
    world->carveStart      = Sys_DoubleTime();
    world->carveFrames     = 0;
    if (!clip)
    {
        take(ZA_MOVE(todo)); // (none to clip: the parts' own meshes again, or nothing changed)
        return;
    }
    za::Vector<const b3MeshData*> bases;
    for (const World::Remake& r : todo)
    {
        bases.pushBack(world->level[r.part].base);
    }
    world->carveJob = jobs::async([todo = ZA_MOVE(todo), bases = ZA_MOVE(bases), m2u = world->m2u]() mutable
    {
        jobs::parallelFor(carveSite,
                          todo.size(),
                          1,
                          [&](za::SizeT begin, za::SizeT end)
        {
            for (za::SizeT k = begin; k < end; k++)
            {
                if (!todo[k].boxes.empty())
                {
                    const double t0 = Sys_DoubleTime();
                    todo[k].mesh    = carvedMeshOf(bases[k], todo[k].boxes, m2u);
                    todo[k].ms      = (Sys_DoubleTime() - t0) * 1000.0;
                }
            }
        });
        return ZA_MOVE(todo);
    });
}

void carveRelease()
{
    if (!world)
    {
        return;
    }
    if (world->carveJob.valid())
    {
        for (World::Remake& r : world->carveJob.get())
        {
            if (r.mesh)
            {
                b3DestroyMesh(r.mesh);
            }
        }
    }
    for (World::LevelPart& p : world->level)
    {
        if (p.carved)
        {
            b3DestroyMesh(p.carved);
            p.carved = nullptr;
        }
    }
}

} // namespace box3d::detail

namespace qvr::box3d
{
namespace
{
// The level's part a line from `a` to `b` (units) first meets, and where; -1: none.
[[nodiscard]] int lineHit(const glm::vec3& a, const glm::vec3& b, glm::vec3& hit)
{
    if (!world)
    {
        return -1;
    }
    const b3Vec3 from = world->toM(a), to = world->toM(b);
    float        best = 2.f;
    int          part = -1;
    for (za::SizeT i = 0; i < world->level.size(); i++)
    {
        if (B3_IS_NULL(world->level[i].shape))
        {
            continue;
        }
        const b3WorldCastOutput out = b3Shape_RayCast(world->level[i].shape,
                                                      b3Pos{from.x, from.y, from.z},
                                                      b3Vec3{to.x - from.x, to.y - from.y, to.z - from.z});
        if (out.hit && out.fraction < best)
        {
            best = out.fraction;
            part = static_cast<int>(i);
            hit  = glm::vec3{static_cast<float>(out.point.x),
                             static_cast<float>(out.point.y),
                             static_cast<float>(out.point.z)} *
                   world->m2u;
        }
    }
    return part;
}
} // namespace

bool levelLine(const glm::vec3& a, const glm::vec3& b, glm::vec3& hit)
{
    return lineHit(a, b, hit) >= 0;
}

int levelPartAt(const glm::vec3& a, const glm::vec3& b)
{
    glm::vec3 hit{0.f};
    return lineHit(a, b, hit);
}

unsigned levelCarveVersion()
{
    return world ? world->carveVersion : 0u;
}

void levelParts(int& parts, int& remade)
{
    parts  = world ? static_cast<int>(world->level.size()) : 0;
    remade = world ? world->carveRemade : 0;
}
} // namespace qvr::box3d
