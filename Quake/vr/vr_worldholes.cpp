// vr_worldholes.cpp -- the blast-carved spheres in the world's existing geometry (vr_worldholes.hpp): the registry
// (bounded, emptied by a map change), the recording (from the chunks' carve, vr_deform.cpp's carveSphereAt) and the
// debug draw (vr_worldholes_debug: the wireframes, over the scene). The renderer's discard and collision's
// pass-through (to come) read the registry -- see the header.

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/trigonometric.hpp>
#include <atomic>
#include "server.h"
#include "world.h"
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

// Empties the registry when the map has changed since the last call. Main thread only (add, debugDraw): the
// generation is the engine's, stamped at the map's load.
void clearIfNewMap()
{
    const int gen = worldGeneration();
    if (g_generation != gen)
    {
        g_count.store(0, std::memory_order_release);
        g_generation = gen;
    }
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

} // namespace qvr::worldholes
