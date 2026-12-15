// vr_adtank.hpp -- AD support: the flamethrowers' fuel (the pyro's flamethrower, the fumigator's poison sprayer: our
// burst rifle's variants, vr_adgunart.cpp) held, a small tank on the player's back and a hose from it to the gun, as
// AD's pyro and fumigator carry theirs (vr_adgun_hose; archive/ROUND22.md, "AD guns as burst rifle variants").
//
// The tank stands upright on the middle of the back (carried by the chest, vr_adgun_tank_x/y/z). Carried guns share
// the last held gun's tank, the same model as a loose or enemy tank. The hose leaves its
// bottom and runs to the gun's inlet (the fuel canister's back, vr_adgunart.cpp hoseInlet) by the body's side: through
// a clip at the hip (vr_adgun_hose_route 0) or over the shoulder (1), on the gun's hand's side. It is a chain of points
// stepped by Verlet (vr_verlet.cpp: falling, held to its length, pushed out of the torso, carried by the body's
// movement; the gun's swings swing it), drawn as the flashlight's plain cord (vr_coil.cpp), lit, depth-tested in each
// eye's opaque scene; also in the body's mirror image while a menu page tweaks the body (vr_bodyclone.cpp), reflected.

#pragma once

#include <glm/vec3.hpp>
#include "vr_hands.hpp"

struct qmodel_s;

namespace qvr::adtank
{

void init(); // vr_adgun_hose_info

// Once a frame, as the view is set up (after the weapons are placed): each hand's hose stepped, the tanks placed.
struct TankPose
{
    qmodel_s* model{nullptr};
    glm::vec3 origin{}, angles{};
};
void setupView(const hands::State& s, TankPose (&tanks)[2]); // back and optional second pickup in flight

// The hoses in each eye's opaque scene and their mirror image. The tanks are worn view entities.
void drawOpaque();

// Once a frame at the end of CL_RelinkEntities (VR_RelinkWornTanks, after the armed monsters' weapons are on their
// drawn hands): the armed monsters' back tanks (QC vr_adtankworn.qc) found and carried onto their drawn bodies (a
// listen server's), for the hoses to their guns.
void relinkWorn();

// The hose cut (QC vr_ad_enemyguns.qc "Cutting the hose"; archive/ROUND22.md, "Cutting a dropped flamethrower's hose"):
// the world hoses of the guns lying about with their tanks (not the armed monsters' worn ones, nor a flail's chain) as
// drawn last frame for a local player, or the physical tether for a remote player. crossHose: whether the hose of tank
// `tank` (its edict number) passes within `radius` units of the segment p0..p1: 1, its nearest point there (`at`) and
// how far along the hose (`share`: 0 at the tank, 1 at the gun); -1 not; -2 no active link. (QC's hitmodel_segment,
// hitclass -1.) The cut pieces' stubs (QC .vr_hosecut) are drawn by setupView and drawOpaque.
[[nodiscard]] int crossHose(int seatIndex, int tank, const glm::vec3& p0, const glm::vec3& p1, float radius, glm::vec3& at, float& share);

} // namespace qvr::adtank
