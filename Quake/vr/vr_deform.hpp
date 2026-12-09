// vr_deform.hpp -- the Red Faction-like world-deformation experiment (path 1): destructible geometry is fine
// `func_qvr_brush` chunks (vr_brushes.hpp). vr_test_chunkwall raises a wall of them; the vr_test_carve_* commands
// subtract a shape (sphere, capsule, cylinder) from the chunks near the crosshair. Removing a chunk drops its
// entity, and with it its collision, its reserved-slot draw and its baked light, so the hole is real (walk and
// shoot through it) and visible, and the neighbours relight through it. The navmesh (M3) and vis (M4) come later.
// docs/vr-port/DEFORMATION.md.
#pragma once

#include <glm/vec3.hpp>

namespace qvr::deform
{

// Registers the experiment's commands: vr_test_chunkwall, vr_test_carve_sphere, vr_test_carve_capsule,
// vr_test_carve_cylinder.
void registerCommands();

// Cuts a sphere out of the world's destructible chunks at `origin` (world space) -- the explosions' carve, called
// where a blast happens (the game's T_RadiusDamage). The radius is vr_deform_explosion_radius (0 or less: nothing is
// carved, the code path is off); the cut is the same one the commands make (CSG tessellation, DEFORMATION.md §4). A
// no-op without a local game.
void carveSphereAt(const glm::vec3& origin);

} // namespace qvr::deform
