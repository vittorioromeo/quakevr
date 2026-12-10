// vr_worldholes.cpp -- the blast-carved spheres in the world's existing geometry (vr_worldholes.hpp): the registry
// (bounded, emptied by a map change), the recording (from the chunks' carve, vr_deform.cpp's carveSphereAt), the
// renderer's buffer (VR_WorldHolesBind: the solid world's shader discards the fragments inside them) and the debug
// draw (vr_worldholes_debug: the wireframes, over the scene). Collision reads the registry: the crater walk
// (VR_WorldHolesWalk) and the pass-through test (VR_WorldHolesAt), by world.c's SV_Move and SV_PointContents -- see
// the header.

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/trigonometric.hpp>
#include "mathlib.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "vr_api_render.h"
#include "vr_gfx.hpp"
#include "vr_main.hpp"
#include "vr_lines.hpp"
#include "vr_progs.hpp" // (progs::playerEdict: the tests' player origin -- client 0's edict, any current VM)
#include "cvars/vr_cvars_misc_w.hpp"
#include "vr_testkit.hpp"
#include "vr_worldholes.hpp"
#include "vr_geomod.hpp" // (the carved world's boxes: the buffer carries them after the spheres)
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::worldholes
{
namespace
{

// The registry: a fixed array that never moves -- each sphere is fully written before count's release-store sees
// it, so a reader on any thread sees exactly the spheres count() has passed (acquire) -- and the worldGeneration
// the registry was last synced to. Full: the newest blast's sphere is dropped (vr_worldholes_max caps the live
// count; the storage holds 256). Retiring the oldest or merging overlapping holes: later.
constexpr int kStorage = 256;

za::Atomic<int> g_count{0};          // seat-shared: the server world's craters
Sphere          g_spheres[kStorage]; // seat-shared: the server world's craters
int g_generation = -1; // seat-shared: the server world's; // (-1: never synced; the first add or debugDraw stamps it)

// The renderer's buffer (VR_WorldHolesBind): the spheres as the world's shaders read them (QVR_WORLD_HOLES_BUFFER,
// vr_glsl_surface.h), uploaded when the registry has changed. Binding 11: the alias shaders' PoseFracBuffer is the
// slot's other reader, bound for the models' draws after the world's (the same sharing as the recolour masks' 4 and
// the decals'); the world's path never binds it -- 7 is the gather's remap (r_world.c), the array items and the
// casters' FaceBuffer.
constexpr unsigned kHoleBinding = 11;

unsigned g_version = 1; // seat-shared: the one world buffer's state // the registry's change count (main thread: add, clearIfNewMap)
unsigned g_uploaded = 0; // seat-shared: the one world buffer's state // the version g_holeBuffer holds (0: never uploaded)
gfx::StorageBuffer g_holeBuffer; // seat-shared: the one world buffer

// The upload's staging: the count (then three pads, the vec4s' alignment), then the spheres' centre and radius
// (xyz, w; the Sphere's own layout).
struct Upload
{
    unsigned header[4];                                 // the spheres' count, the carved boxes' count, two pads
    float    data[4 * kStorage + 8 * geomod::maxBoxes]; // the spheres, then the boxes (lo, hi: a vec4 each)
};
unsigned g_boxesUploaded = 0; // seat-shared: the carved world's version g_holeBuffer holds (geomod::version; one GL context)

// Empties the registry when the map has changed since the last call. Main thread only (add, debugDraw, the
// renderer's VR_WorldHolesBind and VR_WorldHolesCount): the generation is the engine's, stamped at the map's load.
void clearIfNewMap()
{
    const int gen = worldGeneration();
    if (g_generation != gen)
    {
        g_count.storeRelease(0);
        g_generation = gen;
        ++g_version; // the renderer's bind uploads the emptied registry again
    }
}

void uploadSpheres()
{
    Upload    u{};
    const int n = g_count.loadAcquire();
    u.header[0] = static_cast<unsigned>(n);
    for (int i = 0; i < n; ++i)
    {
        const Sphere& s   = g_spheres[i];
        u.data[4 * i + 0] = s.center.x;
        u.data[4 * i + 1] = s.center.y;
        u.data[4 * i + 2] = s.center.z;
        u.data[4 * i + 3] = s.radius;
    }
    // The carved world's boxes (Path 3, vr_geomod.cpp): the world's own faces in them give way to the promoted brushes.
    // Shrunk by an eighth of a unit: the world's face overlaps the brush's own along the box's edge (no crack).
    const int boxes = geomod::boxCount();
    u.header[1]     = static_cast<unsigned>(boxes);
    for (int i = 0; i < boxes; ++i)
    {
        glm::vec3 lo{}, hi{};
        geomod::box(i, lo, hi);
        float* d = &u.data[4 * n + 8 * i];
        d[0]     = lo.x + 0.125f;
        d[1]     = lo.y + 0.125f;
        d[2]     = lo.z + 0.125f;
        d[4]     = hi.x - 0.125f;
        d[5]     = hi.y - 0.125f;
        d[6]     = hi.z - 0.125f;
    }
    gfx::upload(g_holeBuffer, &u, sizeof(u.header) + static_cast<za::SizeT>(4 * n + 8 * boxes) * sizeof(u.data[0]));
}

} // namespace

void add(const glm::vec3& center, float radius)
{
    if (vr_worldholes.value == 0.f || !(radius > 0.f))
    {
        return;
    }
    clearIfNewMap();
    int cap = static_cast<int>(vr_worldholes_max.value);
    if (cap < 0)
    {
        cap = 0;
    }
    else if (cap > kStorage)
    {
        cap = kStorage;
    }
    const int n = g_count.loadRelaxed();
    if (n >= cap)
    {
        return; // full: the newest is dropped (the chunks' carve still runs)
    }
    g_spheres[n] = Sphere{center, radius};
    g_count.storeRelease(n + 1);
    ++g_version; // the renderer's bind uploads again (VR_WorldHolesBind)
}

int count()
{
    return g_count.loadAcquire();
}

Sphere sphere(int i)
{
    if (i < 0 || i >= count())
    {
        return Sphere{{0.f, 0.f, 0.f}, 0.f};
    }
    return g_spheres[i];
}

// Empties the registry (main thread: the self-test's cleanup and reset). The generation is stamped, so the next
// add on this map is not cleared again.
void clear()
{
    clearIfNewMap();
    g_count.storeRelease(0);
    ++g_version; // the renderer's bind uploads the emptied registry again
}

void debugDraw()
{
    if (vr_worldholes_debug.value == 0.f || !sv.active || !sv.worldmodel)
    {
        return;
    }
    clearIfNewMap();
    const int n = count();
    if (n == 0)
    {
        return;
    }
    const glm::vec4 blastOrange{1.f, 0.5f, 0.12f, 0.9f};
    constexpr int   segments = 24;
    const float     step     = 2.f * glm::pi<float>() / segments;
    for (int s = 0; s < n; ++s)
    {
        const Sphere& sp = g_spheres[s];
        // The three great circles (XY, XZ, YZ): the sphere's wireframe, over the scene (the spheres sit inside the
        // world's geometry -- a depth-tested line would hide them until the renderer's discard opens the holes).
        for (int axis = 0; axis < 3; ++axis)
        {
            glm::vec3 prev{};
            for (int k = 0; k <= segments; ++k)
            {
                const float a = static_cast<float>(k) * step;
                const float u = glm::cos(a) * sp.radius;
                const float v = glm::sin(a) * sp.radius;
                glm::vec3   p = sp.center;
                if (axis == 0)
                {
                    p.x += u;
                    p.y += v;
                }
                else if (axis == 1)
                {
                    p.x += u;
                    p.z += v;
                }
                else
                {
                    p.y += u;
                    p.z += v;
                }
                if (k > 0)
                {
                    lines::sceneOverLine(prev, p, 0.6f, blastOrange, blastOrange);
                }
                prev = p;
            }
        }
    }
}

// The renderer's bridge (vr_api_render.h): R_DrawBrushModels_Real binds the spheres' buffer (kHoleBinding) before
// the world's draws; the solid world's shader discards the fragments inside them (QVR_WORLD_HOLES_DISCARD). Main
// thread (the renderer's): the sync keeps the registry the new map's, and the buffer uploads when it has changed.
extern "C" void VR_WorldHolesBind(void)
{
    clearIfNewMap();
    if (g_version != g_uploaded || geomod::version() != g_boxesUploaded)
    {
        g_uploaded      = g_version;
        g_boxesUploaded = geomod::version();
        uploadSpheres();
    }
    gfx::bindStorage(kHoleBinding, g_holeBuffer);
}

// ... how many are recorded (r_world.c: the pre-pass's program, while any are). Main thread (the renderer's); the
// sync keeps the count the new map's.
extern "C" int VR_WorldHolesCount(void)
{
    clearIfNewMap();
    return count() + geomod::boxCount(); // (and the carved world's boxes: the same discard)
}

// ... the spheres alone (r_world.c R_ChooseVis: HM3's stopgap, no PVS while any; the carved world's boxes keep the PVS,
// opened through them: vr_geomod_vis.cpp).
extern "C" int VR_WorldHolesNoVis(void)
{
    clearIfNewMap();
    return count();
}

// Collision's bridge (vr_api_phys.h): the world's traces (SV_Move's pass-through, SV_PointContents; world.c) consult
// the registry read-only -- the spheres change only on the main thread (add, the renderer's sync), the array never
// moves (count's acquire-store sees each sphere fully written), and a map change's stale spheres read as none until
// the renderer's next sync stamps the generation. Safe from the game's thread pool (the hull's traces run there too,
// vr/vr_ledges.cpp); no clearIfNewMap here (that mutates, main thread only).
extern "C" int VR_WorldHolesAt(const float* p)
{
    if (g_generation != worldGeneration())
    {
        return 0;
    }
    bool inside = false;
    forEach([&inside, p](const Sphere& s)
    {
        if (inside)
        {
            return;
        }
        const float dx = p[0] - s.center.x;
        const float dy = p[1] - s.center.y;
        const float dz = p[2] - s.center.z;
        inside         = dx * dx + dy * dy + dz * dz < s.radius * s.radius;
    });
    return inside ? 1 : 0;
}

// ... how close to one (vr_api_phys.h): the same read-only registry walk, with the sphere's reach widened by the
// margin. Main thread (SV_MoveHoles); the generation guard keeps a map change's stale spheres reading as none.
extern "C" int VR_WorldHolesNear(const float* p, float margin)
{
    if (g_generation != worldGeneration())
    {
        return 0;
    }
    if (margin < 0.f)
    {
        margin = 0.f;
    }
    bool found = false;
    forEach([&found, p, margin](const Sphere& s)
    {
        if (found)
        {
            return;
        }
        const float dx = p[0] - s.center.x;
        const float dy = p[1] - s.center.y;
        const float dz = p[2] - s.center.z;
        const float rr = s.radius + margin;
        found          = dx * dx + dy * dy + dz * dz <= rr * rr;
    });
    return found ? 1 : 0;
}

// ---- the Q3-style wall carve (the HM1 collision fix) ----
//
// The hull tree is never carved (HM2 only discards rendered fragments), so a re-trace through a region the carve
// calls "carved" would still hit solid hull -- the old pass-through's startsolid fallback was treating that symptom.
// The walk therefore resolves the wall crossing entirely with the analytic carve test and re-traces (the bridge's
// caller, SV_MoveRun) only from strictly behind the wall, where the hull is genuinely open. The carve is the sphere's
// reach behind the hit wall's plane, capped by the wall's probed thickness -- no wall-left cap, by design: a piercing
// sphere makes a passable hole, a shallow one a dent. The box test is Q3's (the crater under the box's footprint is
// at least as deep as the box's leading edge has penetrated, with a small rim), sampled at the footprint's farthest
// corner: the depth is monotone in the in-plane distance to the sphere's centre, so that corner is the shallowest
// point under the footprint and one sample is exact.

namespace
{

constexpr float kRim            = 2.f;   // Q3's WORLD_HOLE_RIM: the crater must be this deep to count as carved
constexpr float kProbeStep      = 4.f;   // the thickness probe's step along -normal
constexpr float kProbeMax       = 256.f; // ... and its reach
constexpr float kWalkStep       = 2.f;   // Q3's HOLE_TRACE_STEP
constexpr int   kWalkMaxSteps   = 512;   // ... the walk's cap (kWalkStep * kWalkMaxSteps = 1024 units)
constexpr int   kMaxWalkSpheres = 8;     // the spheres one hit may consult (a hit point sits in several: rare)

// One wall's carve, from one trace hit: the hit plane's basis and the wall's thickness, plus each consulted sphere's
// centre in the plane's local coords. Built lazily per walk (main thread: SV_Move), from the trace's exact hit --
// the plane is the wall's true BSP plane, more accurate than a normal probed at explosion time (blasts carry no
// normal), and functionally "on explosion" (the record builds on first contact). Not cached: a rebuild per walk call
// sidesteps stale-plane corner cases when one sphere is hit on two walls; the cost (~64 hull walks for the probe) is
// fine, carved-wall traces are rare (and only a hit a sphere reaches probes: buildCarveRecord).
struct CarveRecord
{
    vec3_t origin; // a point on the hit plane (dot(p, normal) == dist)
    vec3_t axis;   // the plane's orthonormal basis
    vec3_t up;
    vec3_t normal; // toward the approaching box (dot(normal, move dir) < 0)
    float  thickness;
    int    n;
    float  a[kMaxWalkSpheres], b[kMaxWalkSpheres], h[kMaxWalkSpheres], r[kMaxWalkSpheres];
};

// The wall's thickness along -normal from `origin` (on the surface): the raw hull's solid run, probed with
// SV_TruePointContents (it bypasses the sphere hook -- the hull there is the un-carved one). -1: no solid found (not
// a wall); kProbeMax: solid to the probe's reach (very thick).
float probeThickness(const vec3_t origin, const vec3_t normal)
{
    float thickness = -1.f;
    bool  entered   = false;
    for (float t = 0.f; t <= kProbeMax; t += kProbeStep)
    {
        vec3_t     p     = {origin[0] - t * normal[0], origin[1] - t * normal[1], origin[2] - t * normal[2]};
        const bool solid = SV_TruePointContents(p) == CONTENTS_SOLID;
        if (solid)
        {
            entered = true;
        }
        else if (entered)
        {
            thickness = t;
            break; // exited the wall
        }
    }
    if (!entered)
    {
        return -1.f;
    }
    return thickness < 0.f ? kProbeMax : thickness;
}

// Builds the record from the trace's hit. False: no sphere reaches the box where it meets the wall, or no wall stands
// behind it. `mid`/`he` are the box's centre offset and half-extents (the swept box's origin is `hitPoint`).
bool buildCarveRecord(CarveRecord& rec,
                      const float* hitPoint,
                      const float* hitNormalRaw,
                      const float  hitDist,
                      const float* dir,
                      const float* mid,
                      const float* he)
{
    vec3_t normal = {hitNormalRaw[0], hitNormalRaw[1], hitNormalRaw[2]};
    if (normal[0] * dir[0] + normal[1] * dir[1] + normal[2] * dir[2] > 0.f)
    {
        normal[0] = -normal[0]; // the normal must face the box (dot(normal, dir) < 0); defensively flip
        normal[1] = -normal[1];
        normal[2] = -normal[2];
    }
    const float nl = za::sqrt(normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2]);
    if (nl > 1e-6f)
    {
        normal[0] /= nl;
        normal[1] /= nl;
        normal[2] /= nl;
    }

    // The plane's origin: the hit point projected onto {p : dot(p, normal) == dist} (the wall's true surface, so the
    // depths below are measured from it -- an offset plane would shift need and the sphere's reach together).
    const float  off    = hitPoint[0] * normal[0] + hitPoint[1] * normal[1] + hitPoint[2] * normal[2] - hitDist;
    const vec3_t origin = {hitPoint[0] - off * normal[0], hitPoint[1] - off * normal[1], hitPoint[2] - off * normal[2]};

    // The plane's orthonormal basis: cross the least-aligned world axis with the normal, then the normal with that.
    const float  fa    = za::fabs(normal[0]);
    const float  fb    = za::fabs(normal[1]);
    const float  fc    = za::fabs(normal[2]);
    const bool   pickX = fa <= fb && fa <= fc;
    const bool   pickY = !pickX && fb <= fc;
    const vec3_t seed  = {pickX ? 1.f : 0.f, pickY ? 1.f : 0.f, (!pickX && !pickY) ? 1.f : 0.f};
    vec3_t       axis  = {seed[1] * normal[2] - seed[2] * normal[1],
                          seed[2] * normal[0] - seed[0] * normal[2],
                          seed[0] * normal[1] - seed[1] * normal[0]};
    const float  al    = za::sqrt(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
    if (al > 1e-6f)
    {
        axis[0] /= al;
        axis[1] /= al;
        axis[2] /= al;
    }
    const vec3_t up = {normal[1] * axis[2] - normal[2] * axis[1],
                       normal[2] * axis[0] - normal[0] * axis[2],
                       normal[0] * axis[1] - normal[1] * axis[0]};

    VectorCopy(origin, rec.origin);
    VectorCopy(axis, rec.axis);
    VectorCopy(up, rec.up);
    VectorCopy(normal, rec.normal);
    rec.n       = 0;
    const int n = count();
    for (int i = 0; i < n && rec.n < kMaxWalkSpheres; ++i)
    {
        const Sphere& s = sphere(i);
        // The box where it meets the wall: its centre at hitPoint + mid, half-extents he. A sphere is consulted when
        // it reaches that box -- not only when it holds the hit point (the swept box's origin): a wide box stopped
        // short of the wall keeps its origin outside a surface-centred sphere even with the crater plainly under it,
        // and the old origin-only test read such a wall as solid. The footprint test (carvedAt) decides coverage
        // exactly; this only keeps spheres that cannot reach the box out of the record.
        const float dx = s.center.x - hitPoint[0] - mid[0];
        const float dy = s.center.y - hitPoint[1] - mid[1];
        const float dz = s.center.z - hitPoint[2] - mid[2];
        const float ax = za::fabs(dx) - he[0];
        const float ay = za::fabs(dy) - he[1];
        const float az = za::fabs(dz) - he[2];
        const float ox = ax > 0.f ? ax : 0.f;
        const float oy = ay > 0.f ? ay : 0.f;
        const float oz = az > 0.f ? az : 0.f;
        if (ox * ox + oy * oy + oz * oz > s.radius * s.radius)
        {
            continue; // the sphere does not reach the box where it meets the wall
        }
        const vec3_t d = {s.center.x - origin[0], s.center.y - origin[1], s.center.z - origin[2]};
        rec.a[rec.n]   = d[0] * axis[0] + d[1] * axis[1] + d[2] * axis[2];
        rec.b[rec.n]   = d[0] * up[0] + d[1] * up[1] + d[2] * up[2];
        rec.h[rec.n]   = d[0] * normal[0] + d[1] * normal[1] + d[2] * normal[2];
        rec.r[rec.n]   = s.radius;
        ++rec.n;
    }
    // The wall's thickness only once a sphere reaches the box (crouchfps, 2026-12-10): probed first, every trace that
    // met the world paid its ~64 hull walks, carved or not -- 4.3 us a short line against 0.2, and a flat-screen
    // weapon's pose against a wall (vr_flatsight.cpp pushBack: ~1,300 lines, three poses a frame) took 13 ms a frame.
    if (rec.n == 0)
    {
        return false; // no sphere reaches the box where it meets the wall
    }
    rec.thickness = probeThickness(origin, normal);
    return rec.thickness >= 0.f; // (none: no wall behind the hit, nothing to carve)
}

} // namespace

// The walk (vr_api_phys.h): see the block comment above. Returns 1 passable (*resumeDist), 0 blocked (*stopDist,
// *exitNormal), -1 leave the caller's trace. Main thread (SV_Move): the record's probe reads the hull, the registry
// changes only here.
extern "C" int VR_WorldHolesWalk(
    const float* start,
    const float* mins,
    const float* maxs,
    const float* end,
    const float  hitFraction,
    const float* hitPoint,
    const float* hitNormal,
    const float  hitDist,
    float*       exitNormal,
    float*       resumeDist,
    float*       stopDist)
{
    if (g_generation != worldGeneration())
    {
        return -1; // the registry changed under us (a map change): leave the trace
    }

    float dir[3] = {end[0] - start[0], end[1] - start[1], end[2] - start[2]};
    float len    = za::sqrt(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
    if (len <= 1e-6f)
    {
        return -1; // a point move: nowhere to walk
    }
    dir[0] /= len;
    dir[1] /= len;
    dir[2] /= len;

    // The box's centre offset and half-extents (hitPoint is the swept origin; hitPoint + mid the box's centre there).
    const vec3_t mid = {(maxs[0] + mins[0]) * 0.5f, (maxs[1] + mins[1]) * 0.5f, (maxs[2] + mins[2]) * 0.5f};
    const vec3_t he  = {(maxs[0] - mins[0]) * 0.5f, (maxs[1] - mins[1]) * 0.5f, (maxs[2] - mins[2]) * 0.5f};

    CarveRecord rec{};
    if (!buildCarveRecord(rec, hitPoint, hitNormal, hitDist, dir, mid, he))
    {
        return -1; // no sphere reaches the box at the hit, or no wall stands behind it
    }

    // Their projections on the plane's basis (Q3's conservative bounding).
    const float en = za::fabs(he[0] * rec.normal[0]) + za::fabs(he[1] * rec.normal[1]) + za::fabs(he[2] * rec.normal[2]);
    const float ea = za::fabs(he[0] * rec.axis[0]) + za::fabs(he[1] * rec.axis[1]) + za::fabs(he[2] * rec.axis[2]);
    const float eb = za::fabs(he[0] * rec.up[0]) + za::fabs(he[1] * rec.up[1]) + za::fabs(he[2] * rec.up[2]);

    // The box centre's plane coords at the move's start, and the coords' rates along the move.
    const vec3_t c0 = {start[0] + mid[0] - rec.origin[0],
                       start[1] + mid[1] - rec.origin[1],
                       start[2] + mid[2] - rec.origin[2]};
    const float  h0 = c0[0] * rec.normal[0] + c0[1] * rec.normal[1] + c0[2] * rec.normal[2];
    const float  a0 = c0[0] * rec.axis[0] + c0[1] * rec.axis[1] + c0[2] * rec.axis[2];
    const float  b0 = c0[0] * rec.up[0] + c0[1] * rec.up[1] + c0[2] * rec.up[2];
    const float  dh = dir[0] * rec.normal[0] + dir[1] * rec.normal[1] + dir[2] * rec.normal[2];
    const float  da = dir[0] * rec.axis[0] + dir[1] * rec.axis[1] + dir[2] * rec.axis[2];
    const float  db = dir[0] * rec.up[0] + dir[1] * rec.up[1] + dir[2] * rec.up[2];
    if (dh >= -1e-6f)
    {
        return -1; // the move does not run into the wall (degenerate)
    }

    const float d_hit = hitFraction * len;
    // need(d) = en - h(d), h(d) = h0 + d*dh: the leading edge's penetration behind the plane. d_exit: need == T (the
    // leading edge at the far face); d_full_exit: the trailing edge past it (the box strictly behind the wall).
    const float d_exit      = (en - rec.thickness - h0) / dh;
    const float d_full_exit = (-rec.thickness - en - h0) / dh;
    if (d_exit <= d_hit)
    {
        return -1; // the box is already past the wall's near face (degenerate): leave the trace
    }

    // Is the box carved at a distance d along the move? The footprint's farthest corner from each sphere's centre
    // (the shallowest point under it) sets that sphere's reach; the box passes if any sphere's crater is at least as
    // deep as max(rim, need) there.
    const auto carvedAt = [&](const float d)
    {
        const float a_box       = a0 + d * da;
        const float b_box       = b0 + d * db;
        const float need        = en - (h0 + d * dh);
        const float needAtLeast = need > kRim ? need : kRim;
        for (int s = 0; s < rec.n; ++s)
        {
            float daFar = za::fabs(a_box - ea - rec.a[s]);
            if (za::fabs(a_box + ea - rec.a[s]) > daFar)
            {
                daFar = za::fabs(a_box + ea - rec.a[s]);
            }
            float dbFar = za::fabs(b_box - eb - rec.b[s]);
            if (za::fabs(b_box + eb - rec.b[s]) > dbFar)
            {
                dbFar = za::fabs(b_box + eb - rec.b[s]);
            }
            const float e2      = daFar * daFar + dbFar * dbFar;
            const float rad2    = rec.r[s] * rec.r[s];
            const float sqrtArg = rad2 - e2;
            if (sqrtArg < 0.f)
            {
                continue; // the sphere does not reach the footprint at all
            }
            const float sq    = za::sqrt(sqrtArg);
            const float tFar  = -rec.h[s] + sq;
            const float tNear = -rec.h[s] - sq;
            if (tNear > 0.f)
            {
                continue; // the sphere does not cover the surface at the farthest corner: that corner is lip
            }
            float depth = tFar < rec.thickness ? tFar : rec.thickness;
            if (depth < 0.f)
            {
                depth = 0.f;
            }
            if (depth >= needAtLeast)
            {
                return true; // this sphere's crater carries the box
            }
        }
        return false;
    };

    if (!carvedAt(d_hit))
    {
        return -1; // blocked at the hit (the footprint clips the lip): the caller's trace already stops there
    }

    // Walk the box through the crater, 2 units at a time, until it meets material still there or clears the wall.
    const float d_limit = d_exit < len ? d_exit : len;
    float       d       = d_hit;
    int         steps   = 0;
    while (d <= d_limit && steps < kWalkMaxSteps)
    {
        if (!carvedAt(d))
        {
            // blocked between the last carved step and here: bisect to the contact, stop just short of it
            float lo = d - kWalkStep;
            float hi = d;
            for (int it = 0; it < 10; ++it)
            {
                const float midD = (lo + hi) * 0.5f;
                if (carvedAt(midD))
                {
                    lo = midD;
                }
                else
                {
                    hi = midD;
                }
            }
            *stopDist     = lo;
            exitNormal[0] = rec.normal[0];
            exitNormal[1] = rec.normal[1];
            exitNormal[2] = rec.normal[2];
            return 0;
        }
        d += kWalkStep;
        ++steps;
    }

    if (steps >= kWalkMaxSteps && d <= d_limit)
    {
        return -1; // the cap ran out before the wall cleared (a very oblique, very thick wall): leave the trace
    }

    // Passable. Resume a fresh trace from strictly behind the wall (the trailing edge a couple of units past the far
    // face, where the hull is open); clamp to the move's length -- the move then simply completes through the hole.
    float resume = d_full_exit + 2.f / -dh;
    if (resume > len)
    {
        resume = len;
    }
    *resumeDist = resume;
    return 1;
}

// ---- the self-test (vr_worldholes_test, vr_worldholes_dump) ----
//
// The collision self-test: the registry's recording and queries, the sphere selection against the swept box's
// footprint (buildCarveRecord's box test -- the old origin-only test rejected a wide box stopped short of a
// surface-centred crater), and the crater walk through SV_Move itself -- the player's own path and the bullets'
// (point traces). Self-calibrating: it finds the map's walls by tracing out from where the player stands, filters
// to one the crater can pass through (thick enough that the walk's resume clamps to the move's end, or open space
// behind), and measures the wall's thickness to size the piercing sphere. Clears the registry before
// and after (main thread, like the rest of this file). Verdict: "worldholes: N passed, M failed" (testkit::Tally --
// qvrtest's grammar; Misc/quakevr/worldholes_test.sh runs it headless).

namespace
{

constexpr float kMidR     = 36.f;  // the selection unit's sphere
constexpr float kDishR    = 8.f;   // the shallow dent: blocks (the crater never reaches the box's footprint)
constexpr float kReleaseR = 96.f;  // the startsolid releases' sphere (At / Near)
constexpr float kFront    = 64.f;  // the test box's start, in front of the wall
constexpr float kTraceLen = 192.f; // ... and the trace's length: past the resume's clamp for most walls
constexpr float kReach    = 384.f; // the wall search's reach from the player
constexpr float kBuried   = 8.f;   // the buried box's reach behind the face (the releases)

// The player's hull -- the box the walk carries in the real moves.
constexpr float kMins[3] = {-16.f, -16.f, -24.f};
constexpr float kMaxs[3] = {16.f, 16.f, 32.f};

// SV_Move with the player's hull (its signature takes writable vectors: the box is copied out of the constants).
trace_t hullMove(vec3_t start, vec3_t end)
{
    vec3_t mins = {kMins[0], kMins[1], kMins[2]};
    vec3_t maxs = {kMaxs[0], kMaxs[1], kMaxs[2]};
    return SV_Move(start, mins, maxs, end, MOVE_NOMONSTERS, nullptr);
}

struct Wall
{
    bool  found = false;
    bool  open  = false; // the crater can pass through it (openBehind: thick enough, or open space behind)
    float point[3];      // the hit, on the wall's face
    float normal[3];     // the face's normal, toward the tracer (the BSP plane's, as the trace reported it)
    float lateral[3];    // the world axis the normal is least aligned with (the footprint test's offset axis)
    float dist = 0.f;    // the face plane's dist (dot(point, normal))
};

float dot3(const float a[3], const float b[3])
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

// The squared distance from a point to an axis-aligned box -- the selection's footprint test, mirrored so the
// unit's preconditions are computed the same way buildCarveRecord computes them.
float pointBoxDist2(const float p[3], const float c[3], const float he[3])
{
    float d2 = 0.f;
    for (int a = 0; a < 3; ++a)
    {
        const float dx = za::fabs(p[a] - c[a]) - he[a];
        if (dx > 0.f)
        {
            d2 += dx * dx;
        }
    }
    return d2;
}

// The wall search: a point move (a bullet's hull) out from `from`; the static world's hit becomes the Wall. A
// prop in the way (not the world) is not a wall here: try another direction.
bool traceWall(float from[3], const float dir[3], Wall& w)
{
    float         zero[3] = {0.f, 0.f, 0.f};
    float         end[3]  = {from[0] + dir[0] * kReach, from[1] + dir[1] * kReach, from[2] + dir[2] * kReach};
    const trace_t t       = SV_Move(from, zero, zero, end, MOVE_NOMONSTERS, nullptr);
    if (t.fraction >= 1.f || t.ent != EDICT_NUM(0))
    {
        return false;
    }
    VectorCopy(t.endpos, w.point);
    VectorCopy(t.plane.normal, w.normal);
    w.dist  = dot3(w.point, w.normal);
    w.found = true;
    // The lateral axis: the world axis the normal is least aligned with (perpendicular enough for the offsets,
    // however the face is tilted).
    int   bi   = 0;
    float best = za::fabs(w.normal[0]);
    if (za::fabs(w.normal[1]) < best)
    {
        best = za::fabs(w.normal[1]);
        bi   = 1;
    }
    if (za::fabs(w.normal[2]) < best)
    {
        bi = 2;
    }
    w.lateral[0] = w.lateral[1] = w.lateral[2] = 0.f;
    w.lateral[bi]                              = 1.f;
    return true;
}

// Passable: either the wall is thick enough that the walk's resume clamps to the move's end (the hole swallows the
// whole rest -- the move completes through it, no open space needed), or open space stands at the trace's end depth
// (the resumed move runs from behind the wall to there). A thin wall with sealed rock behind: the crater is a dent,
// the resumed move would hit rock -- not passable. SV_TruePointContents reads the uncarved hull, so the probes see
// the rock the registry has not touched.
bool openBehind(const Wall& w)
{
    const float T = probeThickness(w.point, w.normal);
    // The hull's reach along the normal (the player's half-extents: 16, 16, 28).
    const float en = 16.f * za::fabs(w.normal[0]) + 16.f * za::fabs(w.normal[1]) + 28.f * za::fabs(w.normal[2]);
    // The walk's resume is kFront + T + en + 2 from the start; at or past the move's end (kTraceLen) it clamps, and
    // the hole completes the move.
    if (T + en + 66.f >= kTraceLen)
    {
        return true;
    }
    const float d    = kTraceLen - kFront;
    float       p[3] = {w.point[0] - w.normal[0] * d, w.point[1] - w.normal[1] * d, w.point[2] - w.normal[2] * d};
    return SV_TruePointContents(p) != CONTENTS_SOLID;
}

// The box trace through a wall: the player's hull (or a point -- the bullet's -- with `point`), starting `front`
// in front of the face (and `lateral` sideways along it), running `len` through the wall.
trace_t wallTrace(const Wall& w, const float front, const float len, const float lateral, const bool point)
{
    float start[3], end[3];
    for (int a = 0; a < 3; ++a)
    {
        start[a] = w.point[a] + w.normal[a] * front + w.lateral[a] * lateral;
        end[a]   = start[a] - w.normal[a] * len;
    }
    float zero[3] = {0.f, 0.f, 0.f};
    if (point)
    {
        return SV_Move(start, zero, zero, end, MOVE_NOMONSTERS, nullptr);
    }
    return hullMove(start, end);
}

} // namespace

QVR_DEBUG_CMD void test_f()
{
    testkit::Tally t;
    // The test carves: add() records nothing while vr_worldholes is 0 -- force it on for the run, restore after.
    const float holesWas = vr_worldholes.value;
    vr_worldholes.value  = 1.f;
    clear();
    if (!sv.active || !sv.worldmodel)
    {
        t.check(false, "worldholes", "a map is loaded (sv.active)");
        vr_worldholes.value = holesWas;
        t.verdict("worldholes");
        return;
    }

    // A. The registry: recording, the count, the point queries (analytic -- no geometry involved).
    const edict_t* pl = progs::playerEdict(); // client 0's edict (the old EDICT_NUM(1), any current VM)
    if (pl == nullptr)
    {
        t.check(false, "worldholes", "the player edict (client 0)");
        vr_worldholes.value = holesWas;
        t.verdict("worldholes");
        return;
    }
    // The traces' SV_Move reads qcvm->edicts (world.c's SV_MoveRun), and console commands run with no VM current on
    // this thread: push the server's VM for the test's body (as the entity tab-completion does, gl_rmisc.c).
    progs::ServerVm vm;
    float           C[3] = {pl->v.origin[0], pl->v.origin[1], pl->v.origin[2]};
    add(glm::vec3{C[0], C[1], C[2]}, 48.f);
    t.check(count() == 1, "worldholes", "add records the sphere");
    const Sphere s0 = sphere(0);
    t.check(s0.radius == 48.f && s0.center.x == C[0] && s0.center.y == C[1] && s0.center.z == C[2],
            "worldholes",
            "the recorded sphere is the blast's");
    float p[3];
    VectorCopy(C, p);
    t.check(VR_WorldHolesAt(p) == 1, "worldholes", "At: the centre is inside");
    p[0] += 47.f;
    t.check(VR_WorldHolesAt(p) == 1, "worldholes", "At: 47 of 48 is inside");
    p[0] += 2.f; // 49
    t.check(VR_WorldHolesAt(p) == 0, "worldholes", "At: 49 of 48 is outside");
    VectorCopy(C, p);
    p[0] += 60.f;
    t.check(VR_WorldHolesNear(p, 16.f) == 1, "worldholes", "Near: 60 within 48+16");
    t.check(VR_WorldHolesNear(p, 8.f) == 0, "worldholes", "Near: 60 outside 48+8");
    VectorCopy(C, p);
    p[0] += 40.f;
    t.check(VR_WorldHolesNear(p, -5.f) == 1, "worldholes", "Near: a negative margin clamps to zero");
    clear();
    t.check(count() == 0 && VR_WorldHolesAt(C) == 0, "worldholes", "clear empties the registry");

    // B. The wall search: six point moves out from where the player stands.
    const float dirs[6][3] =
        {{1.f, 0.f, 0.f}, {-1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, -1.f, 0.f}, {0.f, 0.f, 1.f}, {0.f, 0.f, -1.f}};
    Wall  walls[6];
    int   nwalls = 0;
    Wall* any    = nullptr;
    Wall* open   = nullptr;
    for (int i = 0; i < 6; ++i)
    {
        Wall& w = walls[i];
        if (!traceWall(C, dirs[i], w))
        {
            continue;
        }
        ++nwalls;
        if (!any)
        {
            any = &w;
        }
        w.open = openBehind(w);
        if (w.open && !open)
        {
            open = &w;
        }
    }
    t.check(nwalls > 0, "worldholes", "a world wall within reach (384) of the player");
    if (!any)
    {
        Con_Printf("worldholes test: no wall found from (%.0f %.0f %.0f) -- run where the player stands by a wall\n",
                   C[0],
                   C[1],
                   C[2]);
        vr_worldholes.value = holesWas;
        t.verdict("worldholes");
        return;
    }
    t.check(open != nullptr,
            "worldholes",
            "a wall the crater can pass through (thick enough to clamp the resume, or open space behind)");

    // C. The selection unit (buildCarveRecord): the sphere is chosen by the swept box's footprint, not its origin
    // -- the old origin-only test rejected a wide box stopped short of a surface-centred crater.
    {
        clear();
        add(glm::vec3{any->point[0], any->point[1], any->point[2]}, kMidR);
        CarveRecord rec{};
        const float zero[3] = {0.f, 0.f, 0.f};
        const float mid[3]  = {0.f, 0.f, 4.f};
        const float he[3]   = {16.f, 16.f, 28.f};
        const float back[3] = {-any->normal[0], -any->normal[1], -any->normal[2]};
        // C1: the point hit at the sphere's centre: selected.
        t.check(buildCarveRecord(rec, any->point, any->normal, any->dist, back, zero, zero) && rec.n == 1,
                "worldholes",
                "selection: the point hit at the sphere's centre is selected");
        // C2: the footprint. The origin 44 sideways and 10 in front -- outside the sphere (the old test rejected
        // it) -- but the box's body reaches the sphere (the footprint test selects it). The preconditions are
        // computed, not assumed: a tilted face's lateral axis is not perpendicular to the normal, so the offsets
        // shift; if they ever stop separating the two tests, the check is skipped with a note, not failed.
        float org[3];
        for (int a = 0; a < 3; ++a)
        {
            org[a] = any->point[a] + any->lateral[a] * 44.f - any->normal[a] * 10.f;
        }
        float bc[3];
        for (int a = 0; a < 3; ++a)
        {
            bc[a] = org[a] + mid[a];
        }
        const float dxo = org[0] - any->point[0], dyo = org[1] - any->point[1], dzo = org[2] - any->point[2];
        const float dOrg2 = dxo * dxo + dyo * dyo + dzo * dzo;
        const float dBox2 = pointBoxDist2(any->point, bc, he);
        if (dOrg2 > kMidR * kMidR && dBox2 <= kMidR * kMidR)
        {
            t.check(buildCarveRecord(rec, org, any->normal, any->dist, back, mid, he) && rec.n == 1,
                    "worldholes",
                    "selection: the footprint reaches a sphere the origin misses (the P2 fix)");
        }
        else
        {
            Con_Printf(
                "worldholes test: C2 preconditions do not hold for this wall (origin d2=%.0f, box d2=%.0f, "
                "r2=%.0f) -- skipped\n",
                dOrg2,
                dBox2,
                kMidR * kMidR);
        }
        // C3: the far box: not selected (the walk's radius test is the same footprint).
        float org2[3];
        for (int a = 0; a < 3; ++a)
        {
            org2[a] = any->point[a] + any->lateral[a] * 300.f;
        }
        t.check(!buildCarveRecord(rec, org2, any->normal, any->dist, back, mid, he) && rec.n == 0,
                "worldholes",
                "selection: a box 300 away is not selected");
        clear();
    }

    // D. The crater walk through SV_Move itself -- the player's own path, on the passable wall.
    if (open)
    {
        const float T0 = probeThickness(open->point, open->normal);
        Con_Printf("worldholes test: wall at %.0f %.0f %.0f, normal %.0f %.0f %.0f, thickness %.0f\n",
                   open->point[0],
                   open->point[1],
                   open->point[2],
                   open->normal[0],
                   open->normal[1],
                   open->normal[2],
                   T0);
        // The piercing radius: the wall's thickness plus the rim's margin -- the crater always goes through, so the
        // pass-through checks do not branch on thickness. (probeThickness reads the uncarved hull; -1 would mean no
        // solid behind the hit, which a real wall is not: fall back to the release radius.)
        float       T = T0 < 0.f ? 96.f : T0;
        const float R = za::fmin(za::fmax(T + 48.f, 64.f), 240.f);

        // D1: control, no sphere: the box stops at the wall (the walk does not move what it did not carve).
        clear();
        trace_t tr = wallTrace(*open, kFront, kTraceLen, 0.f, false);
        t.check(tr.fraction < 1.f && tr.ent == EDICT_NUM(0) && !tr.startsolid,
                "worldholes",
                "control: without a sphere the box stops at the wall");

        // D2: the piercing sphere: the crater opens a path all the way through.
        clear();
        add(glm::vec3{open->point[0], open->point[1], open->point[2]}, R);
        tr = wallTrace(*open, kFront, kTraceLen, 0.f, false);
        t.check(tr.fraction >= 0.99f, "worldholes", "the pierced wall lets the box through (fraction 1)");

        // D3: determinism -- the same move four times (the walk's bisection and resume must not drift).
        bool allPass = true;
        for (int i = 0; i < 4; ++i)
        {
            allPass = allPass && wallTrace(*open, kFront, kTraceLen, 0.f, false).fraction >= 0.99f;
        }
        t.check(allPass, "worldholes", "the pierce is deterministic (4 repeats)");

        // D4: lateral offsets -- the box grazing the crater's rim still passes (the footprint's far corners clear).
        const bool latPass = wallTrace(*open, kFront, kTraceLen, 24.f, false).fraction >= 0.99f &&
                             wallTrace(*open, kFront, kTraceLen, -24.f, false).fraction >= 0.99f;
        t.check(latPass, "worldholes", "the box passes 24 off-centre laterally");

        // D5: the shallow dent: the crater never reaches the box's footprint -- the box still stops at the wall.
        clear();
        add(glm::vec3{open->point[0], open->point[1], open->point[2]}, kDishR);
        tr = wallTrace(*open, kFront, kTraceLen, 0.f, false);
        t.check(tr.fraction < 1.f && tr.ent == EDICT_NUM(0),
                "worldholes",
                "the shallow dent (r=8) blocks: the box stops at the wall");

        // The buried box: its centre near the face, its body in the wall's hull (the hull is never carved, so a box
        // sliding out of a crater reads buried even at its mouth). D6: wholly inside the sphere -> At releases it.
        // D7: just outside, within the sphere's reach -> Near releases it. D8: far from every sphere -> stuck.
        const float mid[3] = {0.f, 0.f, 4.f};
        const float he[3]  = {16.f, 16.f, 28.f};
        const float heN    = he[0] * za::fabs(open->normal[0]) + he[1] * za::fabs(open->normal[1]) +
                             he[2] * za::fabs(open->normal[2]);
        float       start[3], end[3];
        // D6: the centre 8 behind the face (the sphere, r=96, contains it).
        clear();
        add(glm::vec3{open->point[0], open->point[1], open->point[2]}, kReleaseR);
        for (int a = 0; a < 3; ++a)
        {
            start[a] = open->point[a] - open->normal[a] * kBuried - mid[a];
            end[a]   = start[a] + open->normal[a] * kTraceLen;
        }
        tr = hullMove(start, end);
        t.check(tr.fraction >= 0.99f && !tr.startsolid,
                "worldholes",
                "the buried box (centre 8 behind the face) passes: At releases it");
        // D7: the centre heN-8 in front (outside the r=4 sphere: At does not reach; within its reach: Near does).
        clear();
        add(glm::vec3{open->point[0], open->point[1], open->point[2]}, 4.f);
        for (int a = 0; a < 3; ++a)
        {
            start[a] = open->point[a] + open->normal[a] * (heN - kBuried) - mid[a];
            end[a]   = start[a] + open->normal[a] * kTraceLen;
        }
        tr = hullMove(start, end);
        t.check(tr.fraction >= 0.99f && !tr.startsolid,
                "worldholes",
                "the buried box (centre outside the small sphere) passes: Near releases it");
        // D8: the same box, no sphere: genuinely embedded -- the trace stays stuck (the walk leaves it as it is). The
        // engine's stuck representation is the solid flags: the fraction stays at the clip's default 1 (the embedded
        // box never finds an exit hit), so the flags are the contract, not the fraction.
        clear();
        tr = hullMove(start, end);
        t.check(tr.startsolid || tr.allsolid,
                "worldholes",
                "the box buried far from every sphere stays stuck (solid flags, not released)");

        // D9: the bullets -- point traces (pr_cmds.c's hull of zero): the control is stopped by the wall; the
        // pierced wall lets the point through (the crater swallows the whole move).
        clear();
        const trace_t tp0 = wallTrace(*open, kFront, kTraceLen, 0.f, true);
        t.check(tp0.fraction < 1.f, "worldholes", "control: the bullet's point stops at the wall");
        add(glm::vec3{open->point[0], open->point[1], open->point[2]}, R);
        const trace_t tp1 = wallTrace(*open, kFront, kTraceLen, 0.f, true);
        t.check(tp1.fraction >= 0.99f, "worldholes", "the pierced wall lets the bullet's point through");
    }

    t.verdict("worldholes");
    clear(); // the registry back to empty (the self-test's marks are not the game's)
    vr_worldholes.value = holesWas;
}

// vr_worldholes_dump: the registry's state for the shell tests (Misc/quakevr/worldholes_test.sh): the cvars, every
// live sphere (grep-able), and the player's origin -- the wall search and the blast chain's start, and the anchor
// for a walk-through end-to-end check.
QVR_DEBUG_CMD void dump_f()
{
    if (!sv.active || !sv.worldmodel)
    {
        Con_Printf("worldholes dump: no map\n");
        return;
    }
    Con_Printf("worldholes dump: vr_worldholes=%.0f vr_worldholes_max=%.0f count=%d\n",
               vr_worldholes.value,
               vr_worldholes_max.value,
               count());
    int i = 0;
    forEach([&i](const Sphere& s)
    {
        Con_Printf("worldholes dump: sphere %d = %.0f %.0f %.0f r=%.0f\n", i++, s.center.x, s.center.y, s.center.z, s.radius);
    });
    const edict_t* pl = progs::playerEdict();
    if (pl != nullptr)
    {
        Con_Printf("worldholes dump: player = %.0f %.0f %.0f\n", pl->v.origin[0], pl->v.origin[1], pl->v.origin[2]);
    }
}

void registerCommands()
{
    Cmd_AddCommand("vr_worldholes_test", test_f);
    Cmd_AddCommand("vr_worldholes_dump", dump_f);
}

} // namespace qvr::worldholes
