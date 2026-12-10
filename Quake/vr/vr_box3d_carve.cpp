// vr_box3d_carve.cpp -- the carved world in Box3D's world (geomodphys; DEFORMATION.md "Path 3", ROUND28 "geomodphys"):
// props, corpses and ragdolls fall through a crater and through a hole in a wall instead of resting on the faces the
// carve took away. The level's shape is its faces as a triangle mesh made once a map (vr_box3d_mesh.cpp worldMesh);
// a carve promotes the world inside a box to runtime brushes (vr_geomod.hpp), which Box3D already has as movers (their
// hull 0's convex pieces), but the mesh still held the world's own faces there. Now each time the boxes change
// (geomod::version) the mesh is made again less the boxes, on the job pool, and the shape takes it the next frame:
// every triangle meeting a box clipped to its parts outside all of them (a face's part inside a box is the promoted
// pieces' to collide with, with the crater cut in them). The shape is destroyed and made again on the same static
// body, which wakes the bodies touching it. Shared by Path 3's commands, the explosions' craters and a saved game's
// boxes (restoreAfterLoad); no box left (a new map): the cached mesh again.
//
// Debug: vr_debug_box3d prints each carved mesh's triangles and time.
#include "vr_box3d_internal.hpp"
#include "vr_geomod.hpp"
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

b3MeshData* carvedMeshOf(const b3MeshData* base, const za::Vector<glm::dvec3>& boxes, float m2u)
{
    const b3Vec3*         verts = b3GetMeshVertices(base);
    const b3MeshTriangle* tris  = b3GetMeshTriangles(base);
    if (!verts || !tris || base->triangleCount <= 0)
    {
        return nullptr;
    }
    const double        u = m2u;
    za::Vector<b3Vec3>  vertices(verts, verts + base->vertexCount);
    za::Vector<za::I32> indices;
    indices.reserve(static_cast<za::SizeT>(base->triangleCount) * 3);
    const za::SizeT  boxCount = boxes.size() / 2;
    za::Vector<Poly> parts, next;
    const auto       unitsOf = [&](za::I32 i)
    {
        const b3Vec3& v = verts[i];
        return glm::dvec3{v.x, v.y, v.z} * u;
    };
    for (za::I32 t = 0; t < base->triangleCount; t++)
    {
        const b3MeshTriangle& tri = tris[t];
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
    if (indices.empty())
    {
        return nullptr;
    }
    b3MeshDef def{};
    def.vertices        = vertices.data();
    def.stride          = 0;
    def.indices         = indices.data();
    def.materialIndices = nullptr;
    def.vertexCount     = static_cast<int>(vertices.size());
    def.triangleCount   = static_cast<int>(indices.size() / 3);
    def.weldVertices = true; // (the clipped parts' corners joined with each other's and the mesh's: their edges shared)
    def.weldTolerance    = static_cast<float>(0.01 / u);
    def.useMedianSplit   = false;
    def.identifyEdges    = true;
    def.clockWiseWinding = false;
    return b3CreateMesh(&def, nullptr, 0);
}

namespace
{
// The shape made again on its body with `mesh` (the old one destroyed: the bodies touching it woken).
void reshape(const b3MeshData* mesh)
{
    if (B3_IS_NULL(world->worldShape) || !mesh)
    {
        return;
    }
    const b3BodyId body = b3Shape_GetBody(world->worldShape);
    b3DestroyShape(world->worldShape, false);
    b3ShapeDef shape  = shapeDef(0, catWorld, catProp | catCorpse | catGun); // (buildWorld's)
    world->worldShape = b3CreateMeshShape(body, &shape, mesh, b3Vec3_one);
    if (world->friction >= 0.f)
    {
        b3Shape_SetFriction(world->worldShape, world->friction);
    }
}

void startJob(unsigned version)
{
    const b3MeshData* base = world->mesh;
    const float       m2u  = world->m2u;
    world->carveJobVersion = version;
    world->carveFrames     = 0;
    world->carveJob = jobs::async([base, m2u, boxes = qvr::geomod::boxList()] { return carvedMeshOf(base, boxes, m2u); });
}

void take(b3MeshData* made)
{
    const double t0 = Sys_DoubleTime();
    reshape(made ? made : world->mesh);
    if (world->carvedMesh)
    {
        b3DestroyMesh(world->carvedMesh); // (after its shape went)
    }
    world->carvedMesh   = made;
    world->carveVersion = world->carveJobVersion;
    if (vr_debug_box3d.value)
    {
        Con_Printf("box3d: the carved world's mesh: %d boxes, %d triangles (the level's %d), put in its shape in %.2f ms\n",
                   qvr::geomod::boxCount(),
                   made ? made->triangleCount : 0,
                   world->mesh ? world->mesh->triangleCount : 0,
                   (Sys_DoubleTime() - t0) * 1000.0);
    }
}
} // namespace

void carveFrame()
{
    if (!world || !world->mesh || B3_IS_NULL(world->worldShape))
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
    if (qvr::geomod::boxCount() == 0)
    {
        world->carveJobVersion = version;
        if (world->carvedMesh)
        {
            take(nullptr); // (the boxes gone: the level's own mesh again)
        }
        world->carveVersion = version;
        return;
    }
    startJob(version);
}

void carveRelease()
{
    if (!world)
    {
        return;
    }
    if (world->carveJob.valid())
    {
        if (b3MeshData* m = world->carveJob.get())
        {
            b3DestroyMesh(m);
        }
    }
    if (world->carvedMesh)
    {
        b3DestroyMesh(world->carvedMesh);
        world->carvedMesh = nullptr;
    }
}

} // namespace box3d::detail

namespace qvr::box3d
{
bool levelLine(const glm::vec3& a, const glm::vec3& b, glm::vec3& hit)
{
    if (!world || B3_IS_NULL(world->worldShape))
    {
        return false;
    }
    const b3Vec3            from = world->toM(a), to = world->toM(b);
    const b3WorldCastOutput out = b3Shape_RayCast(world->worldShape,
                                                  b3Pos{from.x, from.y, from.z},
                                                  b3Vec3{to.x - from.x, to.y - from.y, to.z - from.z});
    if (!out.hit)
    {
        return false;
    }
    hit = glm::vec3{static_cast<float>(out.point.x), static_cast<float>(out.point.y), static_cast<float>(out.point.z)} *
          world->m2u;
    return true;
}

unsigned levelCarveVersion()
{
    return world ? world->carveVersion : 0u;
}
} // namespace qvr::box3d
