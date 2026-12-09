// vr_deform.hpp -- the Red Faction-like world-deformation experiment (path 1): destructible geometry is fine
// `func_qvr_brush` chunks (vr_brushes.hpp). vr_test_carve_sphere subtracts a sphere from the chunks near the
// crosshair; removing a chunk drops its entity, and with it its collision, its reserved-slot draw and its baked
// light, so the hole is real (walk and shoot through it) and visible. M1 is carve + collision + a visible hole;
// relighting the cavity, rebuilding the navmesh and vis (connecting rooms) come later. docs/vr-port/DEFORMATION.md.
#pragma once

namespace qvr::deform
{

// Registers the experiment's commands: vr_test_chunkwall, vr_test_carve_sphere.
void registerCommands();

} // namespace qvr::deform