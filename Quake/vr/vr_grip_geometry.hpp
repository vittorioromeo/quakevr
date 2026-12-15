// Model-space measurements from the authored weapon and hand rig. No live view or player entity.
#pragma once
#include <glm/vec3.hpp>
struct qmodel_s;
namespace qvr::modelgrip
{
// The second grip of a weapon model in its own frame (as weaponLocalGeometry's), where an armed humanoid's off hand
// holds it: its first Grip hotspot's point (type 1); a weapon whose first is a Cup, its Two-Handed Hand Anchor if that
// is a handle well ahead of the main one (vr_agarms_cup_handle: the Widowmaker's front handle; type 1), else 2 (a cup
// under and round the hand on the handle, no point); 0 none (false).
bool secondGrip(qmodel_s* model, glm::vec3& second, int& type);

// Angles are the loose model's entity angles (pitch inverted from hand angles).
bool reversed(const qmodel_s* model, const glm::vec3& origin, const glm::vec3& angles, glm::vec3& point);
// A weapon model's points in its own frame (as a weapon lying about or a monster's held one is drawn off its origin and
// angles; x forward, y left, z up, units): its muzzle (a blade's tip), its butt (its rearmost along the handle-muzzle
// line), its second grip (secondGrip's: secondType 1 a point; 2 a Cup's, no point; 0 none). False: no weapon's model.
// Armed humanoids hold weapons as you do from these (QC vr_armedgrunt_pose.qc, weapondrawnpose 8..10).
bool weaponLocalGeometry(qmodel_s* model, glm::vec3& muzzle, glm::vec3& butt, glm::vec3& second, int& secondType);

} // namespace qvr::modelgrip
