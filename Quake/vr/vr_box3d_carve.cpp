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
#include "cvars/vr_cvars_misc_g.hpp"
#include "Zancle/Base/BitCast.hpp"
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

// A cut point's position, exactly (chunksOf: the pieces' shared corners).
struct CutKey
{
    za::U32            x{0}, y{0}, z{0};
    [[nodiscard]] bool operator==(const CutKey&) const = default;
};
struct CutKeyHash
{
    [[nodiscard]] za::U64 operator()(const CutKey& k) const noexcept
    {
        return (static_cast<za::U64>(k.x) * 0x9E3779B97F4A7C15ull) ^
               (static_cast<za::U64>(k.y) * 0xC2B2AE3D27D4EB4Full) ^ (static_cast<za::U64>(k.z) * 0x165667B19E3779F9ull);
    }
};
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
    // The triangles split at the cells' walls, each piece in the cell its middle is in (the chunks in the order their
    // first piece comes): the chunks' own triangles stay inside their cells, so their shapes' bounds don't overlap and
    // a body pairs only with the chunks under it (a big triangle in one chunk reached over its neighbours: +4-15% on
    // the step). A cut point is made from its edge's two ends alone (clipSide), so the triangles sharing an edge cut
    // it at the same point: joined by their exact position; the pieces of a face are flat to each other.
    const double                                              cellM   = static_cast<double>(cell) / m2u; // (metres)
    const double                                              perCell = 1.0 / cellM;
    za::Vector<b3Vec3>                                        sv(verts, verts + mesh->vertexCount);
    za::Vector<za::I32>                                       st;
    ankerl::unordered_dense::map<za::U64, za::I32>            chunkOfKey;
    za::Vector<za::Vector<za::I32>>                           own;
    ankerl::unordered_dense::map<CutKey, za::I32, CutKeyHash> cuts;
    st.reserve(static_cast<za::SizeT>(mesh->triangleCount) * 4);
    const auto keyOf = [](const glm::ivec3& c)
    {
        const auto part = [](int v) { return static_cast<za::U64>(static_cast<za::U32>(v) & 0x1fffffu); };
        return (part(c.x) << 42) | (part(c.y) << 21) | part(c.z);
    };
    const auto place = [&](za::I32 a, za::I32 b, za::I32 c)
    {
        glm::dvec3 middle{0.0};
        for (const za::I32 v : {a, b, c})
        {
            middle += glm::dvec3{sv[static_cast<za::SizeT>(v)].x,
                                 sv[static_cast<za::SizeT>(v)].y,
                                 sv[static_cast<za::SizeT>(v)].z} /
                      3.0;
        }
        const auto [it, made] = chunkOfKey.try_emplace(keyOf(glm::ivec3{glm::floor(middle * perCell)}),
                                                       static_cast<za::I32>(own.size()));
        if (made)
        {
            own.emplaceBack();
        }
        own[static_cast<za::SizeT>(it->second)].pushBack(static_cast<za::I32>(st.size() / 3));
        st.pushBack(a);
        st.pushBack(b);
        st.pushBack(c);
    };
    const auto indexOf = [&](const glm::dvec3& p, const za::I32* original, const Poly& from)
    {
        for (int k = 0; k < 3; k++) // (one of the triangle's own corners: its number)
        {
            if (from.p[static_cast<za::SizeT>(k)] == p)
            {
                return original[k];
            }
        }
        const b3Vec3 f{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
        const auto [it, made] = cuts.try_emplace(CutKey{ZA_BIT_CAST(za::U32, f.x),
                                                        ZA_BIT_CAST(za::U32, f.y),
                                                        ZA_BIT_CAST(za::U32, f.z)},
                                                 static_cast<za::I32>(sv.size()));
        if (made)
        {
            sv.pushBack(f);
        }
        return it->second;
    };
    za::Vector<Poly> pieces, next;
    for (za::I32 t = 0; t < mesh->triangleCount; t++)
    {
        const b3MeshTriangle& tri         = tris[t];
        const za::I32         original[3] = {tri.index1, tri.index2, tri.index3};
        Poly                  poly;
        poly.n = 3;
        glm::dvec3 lo{1e30}, hi{-1e30};
        for (int k = 0; k < 3; k++)
        {
            const b3Vec3& v                   = verts[original[k]];
            poly.p[static_cast<za::SizeT>(k)] = glm::dvec3{v.x, v.y, v.z};
            lo                                = glm::min(lo, poly.p[static_cast<za::SizeT>(k)]);
            hi                                = glm::max(hi, poly.p[static_cast<za::SizeT>(k)]);
        }
        const glm::ivec3 cellLo{glm::floor(lo * perCell)}, cellHi{glm::floor(hi * perCell)};
        if (cellLo == cellHi)
        {
            place(original[0], original[1], original[2]); // (in one cell)
            continue;
        }
        pieces.clear();
        pieces.pushBack(poly);
        for (int axis = 0; axis < 3; axis++)
        {
            for (int c = cellLo[axis] + 1; c <= cellHi[axis]; c++)
            {
                const double at = c * cellM;
                next.clear();
                for (const Poly& piece : pieces)
                {
                    Poly below, above;
                    clipSide(piece, axis, at, -1.0, below);
                    clipSide(piece, axis, at, 1.0, above);
                    for (const Poly* part : {&below, &above})
                    {
                        if (part->n >= 3)
                        {
                            next.pushBack(*part);
                        }
                    }
                }
                pieces.swap(next);
            }
        }
        for (const Poly& piece : pieces)
        {
            const za::I32 first = indexOf(piece.p[0], original, poly);
            for (int k = 2; k < piece.n; k++)
            {
                const glm::dvec3& b = piece.p[static_cast<za::SizeT>(k - 1)];
                const glm::dvec3& c = piece.p[static_cast<za::SizeT>(k)];
                if (glm::length(glm::cross(b - piece.p[0], c - piece.p[0])) < 1e-9)
                {
                    continue; // (a sliver: a cut through a corner)
                }
                place(first, indexOf(b, original, poly), indexOf(c, original, poly));
            }
        }
    }
    const za::SizeT triangleCount = st.size() / 3;
    const za::SizeT vertexCount   = sv.size();
    const auto      corner        = [&](za::SizeT t, int k) { return st[t * 3 + static_cast<za::SizeT>(k)]; };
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
                        vertices.pushBack(sv[static_cast<za::SizeT>(v)]);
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
            def.weldVertices         = false; // (the whole mesh's corners and the cuts': shared as there)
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
    // (no carving without vr_geomod: the whole mesh, one shape, as before chunks; switched mid-map, the world is made
    // again at the next frame's physics: vr_box3d_step.cpp's check)
    const float c = vr_box3d_level_chunk.value;
    return vr_geomod.value != 0.f && c > 0.f ? za::max(c, 128.f) : 0.f;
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

b3ShapeId makeLevelShape(const b3MeshData* mesh, bool pairNow)
{
    b3ShapeDef shape            = shapeDef(0, catWorld, catProp | catCorpse | catGun); // (catGun: gunLevelMask)
    shape.invokeContactCreation = pairNow; // (remade by a carve: its contacts with the bodies asleep on it made now)
    const b3ShapeId id          = b3CreateMeshShape(world->levelBody, &shape, mesh, b3Vec3_one);
    if (world->friction >= 0.f)
    {
        b3Shape_SetFriction(id, world->friction);
    }
    return id;
}

bool isLevelShape(b3ShapeId shape)
{
    if (!world || world->level.empty())
    {
        return false;
    }
    if (world->level.size() == 1) // (whole: the pre-solve's compare, per contact point, as before chunks)
    {
        return B3_ID_EQUALS(shape, world->level[0].shape);
    }
    return B3_ID_EQUALS(b3Shape_GetBody(shape), world->levelBody);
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

// geomodperf4: the dynamic bodies asleep (props, gibs, pushable corpses, ragdolls' parts). A part's shape destroyed
// wakes every body touching it: a part is a cube of vr_box3d_level_chunk units, so each blast woke every gib and corpse
// lying in it (a run of blasts kept 130-170 gibs awake: Box3D steps of 6-32 ms).
void asleepBodies(za::Vector<b3BodyId>& out)
{
    out.clear();
    const auto add = [&](b3BodyId b)
    {
        if (B3_IS_NON_NULL(b) && b3Body_GetType(b) == b3_dynamicBody && !b3Body_IsAwake(b))
        {
            out.pushBack(b);
        }
    };
    for (const Slot& s : world->slots)
    {
        if (s.kind != Kind::None)
        {
            add(s.body);
        }
    }
    for (const RagdollBodies& r : world->ragdolls)
    {
        for (int i = 0; i < r.count; ++i)
        {
            add(r.body[static_cast<za::SizeT>(i)]);
        }
    }
}

// Whether body `b` is within reach of a box of `boxes` (lo, hi pairs in units): its ground may have gone.
[[nodiscard]] bool nearBoxes(b3BodyId b, const za::Vector<glm::dvec3>& boxes)
{
    constexpr double reach = 32.0;
    const b3AABB     a     = b3Body_ComputeAABB(b);
    const glm::dvec3 lo    = glm::dvec3{world->toU(a.lowerBound)} - reach;
    const glm::dvec3 hi    = glm::dvec3{world->toU(a.upperBound)} + reach;
    for (za::SizeT i = 0; i + 1 < boxes.size(); i += 2)
    {
        if (lo.x < boxes[i + 1].x && hi.x > boxes[i].x && lo.y < boxes[i + 1].y && hi.y > boxes[i].y &&
            lo.z < boxes[i + 1].z && hi.z > boxes[i].z)
        {
            return true;
        }
    }
    return false;
}

// The boxes `now` has that `before` hadn't (lo, hi pairs); false if `before` had one `now` lacks (a box gone: the world
// back there, every body woken as before).
[[nodiscard]] bool addedBoxes(const za::Vector<glm::dvec3>& before,
                              const za::Vector<glm::dvec3>& now,
                              za::Vector<glm::dvec3>&       out)
{
    const auto has = [](const za::Vector<glm::dvec3>& v, const glm::dvec3& lo, const glm::dvec3& hi)
    {
        for (za::SizeT i = 0; i + 1 < v.size(); i += 2)
        {
            if (v[i] == lo && v[i + 1] == hi)
            {
                return true;
            }
        }
        return false;
    };
    for (za::SizeT i = 0; i + 1 < before.size(); i += 2)
    {
        if (!has(now, before[i], before[i + 1]))
        {
            return false;
        }
    }
    for (za::SizeT i = 0; i + 1 < now.size(); i += 2)
    {
        if (!has(before, now[i], now[i + 1]))
        {
            out.pushBack(now[i]);
            out.pushBack(now[i + 1]);
        }
    }
    return true;
}

// The remade parts' shapes made again, their meshes taken. When the carve only added boxes (a blast), the old shapes go
// quietly (b3DestroyStaticShapeQuiet, a local Box3D change), the new ones pair with every body on them at once, and
// only the bodies asleep near a new box are woken (their ground may have gone); the rest sleep on, their ground as it
// was. Otherwise (a box gone: a load, a rollback) every body touching an old shape is woken, as Box3D does.
void take(za::Vector<World::Remake>&& made)
{
    const double           t0        = Sys_DoubleTime();
    int                    triangles = 0;
    double                 jobMs = 0.0, longest = 0.0; // (the pool's: all the parts', the slowest part's)
    za::Vector<b3BodyId>   asleep;
    za::Vector<glm::dvec3> added;
    bool                   onlyAdded = !made.empty();
    for (const World::Remake& r : made)
    {
        onlyAdded = onlyAdded && addedBoxes(world->level[r.part].boxes, r.boxes, added);
    }
    if (onlyAdded)
    {
        asleepBodies(asleep);
    }
    for (World::Remake& r : made)
    {
        jobMs += r.ms;
        longest             = za::max(longest, r.ms);
        World::LevelPart& p = world->level[r.part];
        if (B3_IS_NON_NULL(p.shape))
        {
            if (onlyAdded)
            {
                b3DestroyStaticShapeQuiet(p.shape);
            }
            else
            {
                b3DestroyShape(p.shape, false);
            }
            p.shape = b3_nullShapeId;
        }
        const b3MeshData* m = r.boxes.empty() ? p.base : r.mesh; // (null with boxes: all of it carved away)
        if (m)
        {
            p.shape = makeLevelShape(m, onlyAdded);
            triangles += m->triangleCount;
        }
        if (p.carved)
        {
            b3DestroyMesh(p.carved); // (after its shape went)
        }
        p.carved = r.boxes.empty() ? nullptr : r.mesh;
        p.boxes  = ZA_MOVE(r.boxes);
    }
    int woken = 0;
    for (const b3BodyId b : asleep)
    {
        if (b3Body_IsValid(b) && !b3Body_IsAwake(b) && nearBoxes(b, added))
        {
            b3Body_SetAwake(b, true);
            ++woken;
        }
    }
    if (vr_debug_box3d.value && !asleep.empty())
    {
        Con_Printf("box3d: the carved world: %d of %d bodies asleep woken (near the new boxes)\n",
                   woken,
                   static_cast<int>(asleep.size()));
    }
    world->carveVersion = world->carveJobVersion;
    world->carveRemade  = static_cast<int>(made.size());
    if (vr_debug_box3d.value)
    {
        Con_Printf(
            "box3d: the carved world: %d boxes, %d of the level's %d parts made again (%d triangles, context "
            "too): %.2f ms on the pool (the slowest part %.2f), taken %.1f ms after the carve (%d frames)"
            ", put in their shapes in %.2f ms\n",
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
        // (taken once made, never waited for here: geomodquest -- vrstart's 140k triangles took 70 ms on a PC, waited
        // for after 3 frames: a 70 ms frame, ~4x that on a Quest. The bodies meet the old shape a few frames longer)
        ++world->carveFrames;
        if (world->carveJob.ready())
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
