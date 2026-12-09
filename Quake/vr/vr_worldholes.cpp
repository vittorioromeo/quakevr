// vr_worldholes.cpp -- the blast-carved spheres in the world's existing geometry (vr_worldholes.hpp): the registry
// (bounded, emptied by a map change), the recording (from the chunks' carve, vr_deform.cpp's carveSphereAt), the
// renderer's buffer (VR_WorldHolesBind: the solid world's shader discards the fragments inside them) and the debug
// draw (vr_worldholes_debug: the wireframes, over the scene). Collision's pass-through (VR_WorldHolesAt and
// VR_WorldHolesExit, read by world.c's SV_Move and SV_PointContents) reads the registry -- see the header.

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/trigonometric.hpp>
#include <atomic>
#include <cmath>
#include "server.h"
#include "world.h"
#include "vr_api_render.h"
#include "vr_gfx.hpp"
#include "vr_main.hpp"
#include "vr_lines.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "vr_worldholes.hpp"

namespace qvr::worldholes
{
namespace
{

// The registry: a fixed array that never moves -- each sphere is fully written before count's release-store sees
// it, so a reader on any thread sees exactly the spheres count() has passed (acquire) -- and the worldGeneration
// the registry was last synced to. Full: the newest blast's sphere is dropped (vr_worldholes_max caps the live
// count; the storage holds 256). Retiring the oldest or merging overlapping holes: later.
constexpr int kStorage = 256;

std::atomic<int> g_count{0};
Sphere           g_spheres[kStorage];
int              g_generation = -1; // (-1: never synced; the first add or debugDraw stamps it)

// The renderer's buffer (VR_WorldHolesBind): the spheres as the world's shaders read them (QVR_WORLD_HOLES_BUFFER,
// vr_glsl_surface.h), uploaded when the registry has changed. Binding 11: the alias shaders' PoseFracBuffer is the
// slot's other reader, bound for the models' draws after the world's (the same sharing as the recolour masks' 4 and
// the decals'); the world's path never binds it -- 7 is the gather's remap (r_world.c), the array items and the
// casters' FaceBuffer.
constexpr unsigned kHoleBinding = 11;

unsigned           g_version  = 1; // the registry's change count (main thread: add, clearIfNewMap)
unsigned           g_uploaded = 0; // the version g_holeBuffer holds (0: never uploaded)
gfx::StorageBuffer g_holeBuffer;

// The upload's staging: the count (then three pads, the vec4s' alignment), then the spheres' centre and radius
// (xyz, w; the Sphere's own layout).
struct Upload
{
    unsigned header[4];
    float    data[4 * kStorage];
};

// Empties the registry when the map has changed since the last call. Main thread only (add, debugDraw, the
// renderer's VR_WorldHolesBind and VR_WorldHolesCount): the generation is the engine's, stamped at the map's load.
void clearIfNewMap()
{
    const int gen = worldGeneration();
    if (g_generation != gen)
    {
        g_count.store(0, std::memory_order_release);
        g_generation = gen;
        ++g_version; // the renderer's bind uploads the emptied registry again
    }
}

void uploadSpheres()
{
    Upload    u{};
    const int n = g_count.load(std::memory_order_acquire);
    u.header[0] = static_cast<unsigned>(n);
    for (int i = 0; i < n; ++i)
    {
        const Sphere& s   = g_spheres[i];
        u.data[4 * i + 0] = s.center.x;
        u.data[4 * i + 1] = s.center.y;
        u.data[4 * i + 2] = s.center.z;
        u.data[4 * i + 3] = s.radius;
    }
    gfx::upload(g_holeBuffer, &u, sizeof(u.header) + static_cast<za::SizeT>(n) * 4 * sizeof(u.data[0]));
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
    const int n = g_count.load(std::memory_order_relaxed);
    if (n >= cap)
    {
        return; // full: the newest is dropped (the chunks' carve still runs)
    }
    g_spheres[n] = Sphere{center, radius};
    g_count.store(n + 1, std::memory_order_release);
    ++g_version; // the renderer's bind uploads again (VR_WorldHolesBind)
}

int count()
{
    return g_count.load(std::memory_order_acquire);
}

Sphere sphere(int i)
{
    if (i < 0 || i >= count())
    {
        return Sphere{{0.f, 0.f, 0.f}, 0.f};
    }
    return g_spheres[i];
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
    if (g_version != g_uploaded)
    {
        g_uploaded = g_version;
        uploadSpheres();
    }
    gfx::bindStorage(kHoleBinding, g_holeBuffer);
}

// ... how many are recorded (r_world.c: the pre-pass's program, while any are). Main thread (the renderer's); the
// sync keeps the count the new map's.
extern "C" int VR_WorldHolesCount(void)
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

// ... the distance along `dir` (a unit vector) from `p` to the far side of the spheres' union that holds `p`: the
// farthest ray-sphere exit of every sphere containing `p`. -1: `p` sits in none (the caller leaves its trace as it
// is). `p` strictly inside a sphere makes the exit positive.
extern "C" float VR_WorldHolesExit(const float* p, const float* dir)
{
    if (g_generation != worldGeneration())
    {
        return -1.f;
    }
    float best = -1.f;
    forEach([&best, p, dir](const Sphere& s)
    {
        const float dx = p[0] - s.center.x;
        const float dy = p[1] - s.center.y;
        const float dz = p[2] - s.center.z;
        const float dd = dx * dx + dy * dy + dz * dz;
        const float r2 = s.radius * s.radius;
        if (dd >= r2)
        {
            return; // not in this one
        }
        const float b = dx * dir[0] + dy * dir[1] + dz * dir[2];
        const float t = -b + std::sqrt(b * b - dd + r2);
        if (t > best)
        {
            best = t;
        }
    });
    return best;
}

} // namespace qvr::worldholes
