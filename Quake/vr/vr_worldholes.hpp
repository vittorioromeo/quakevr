// vr_worldholes.hpp -- the spheres a blast carves out of the world's existing geometry: the hybrid's overlay half
// (docs/vr-port/DEFORMATION-RESEARCH.md). The chunks' carve (vr_deform.cpp) cuts the destructible func_qvr_brush
// walls; the maps built before them are solid BSP, and a blast there used to leave no mark. Now every blast also
// records a sphere where it went off (vr_deform.cpp's carveSphereAt, from T_RadiusDamage): the renderer discards
// the world's fragments inside a sphere, and collision walks a trace through the crater the sphere carved in the
// wall it hit (world.c's SV_MoveHoles -> VR_WorldHolesWalk: the crossing is resolved against the spheres' analytic
// reach, never by re-tracing the un-carved hull) -- the hole is real to the eye and to the player on any map, the
// geometry untouched. Analytic (spheres, not a per-brush depth grid) and passable (no wall-left cap, by design).
// Bounded; a map change empties it.

#pragma once

#include <glm/vec3.hpp>

namespace qvr::worldholes
{

// One blast's hole: its centre and radius, in world units.
struct Sphere
{
    glm::vec3 center;
    float     radius;
};

// Records one blast's sphere (server side, from carveSphereAt). vr_worldholes 0: nothing recorded. At the cap
// (vr_worldholes_max; the storage holds 256): the newest is dropped -- the chunks' carve still runs. A map change
// (a new worldGeneration) empties the registry; the main-thread paths (add, debugDraw, the renderer's
// VR_WorldHolesBind and VR_WorldHolesCount) do the clearing.
void add(const glm::vec3& center, float radius);

// The live spheres. count() is atomic -- safe from any thread (each sphere is fully written before count's
// release-store sees it); the array never moves, so sphere(i)'s copy is sound while i < count(). forEach calls fn
// on each live sphere (collision's point queries, world.c).
[[nodiscard]] int    count();
[[nodiscard]] Sphere sphere(int i);

template <typename Fn>
void forEach(Fn&& fn)
{
    const int n = count();
    for (int i = 0; i < n; ++i)
    {
        fn(sphere(i));
    }
}

// vr_worldholes_debug: the live spheres' wireframes (three great circles each), over the scene -- among the view's
// debug draws (vr_view.cpp).
void debugDraw();

// Empties the registry (main thread: the self-test's cleanup and reset). The generation is stamped, so the next
// add on this map is not cleared again.
void clear();

// The self-test's commands (vr_worldholes_test, vr_worldholes_dump); registration is from vr_main.cpp's init,
// like the other modules'.
void registerCommands();

} // namespace qvr::worldholes
