// vr_shoulderjoin.hpp -- the player body's shoulder joins (archive/ROUND26.md, "shoulderjoin"): a soft sleeve of the vest's
// fabric over each shoulder, from inside the torso round the shoulder's ball to the upper arm, so the arms no longer
// stand beside the vest as stumps (pauldrons off most of all). Made for each body model (progs/vrbody*: every build,
// bracers or bare forearms) from its own measurements, drawn as an entity of its own on the body (view::drawBody: yours,
// your mirror image and every other player's copy), its rings posed each frame from the body's chest and upper-arm
// bones as the leather junctions are (a curve from the torso's end to the arm's, each ring's frame turned part of the
// way between the two: no candy-wrapper twist, its girth kept when the arm is raised). vr_body_shoulders 0: none.
#pragma once

struct qmodel_s;

namespace qvr::shoulderjoin
{

inline constexpr int ringsPerSide = 10; // round each shoulder: a dome over its top, the torso's end .. the arm's, its hem
inline constexpr int mostBones = 2 * ringsPerSide; // a bone a ring, both sides

// "<body>#shoulder": the shoulder joins' model for a player body model (VR_SyntheticModel, as Mod_LoadModel loads it).
[[nodiscard]] bool makeModel(qmodel_s* mod);

// The shoulder joins' model for body model `body` (progs/vrbody*), nullptr when it is not one or they are off
// (vr_body_shoulders 0).
[[nodiscard]] qmodel_s* modelFor(const qmodel_s* body);

// The joins' ring bones (mostBones of them, 12 floats each, as VR_AliasBonePoses gives them) posed from the body's own
// skinning matrices `src` (`have` of them, the body model's order) into `out`. Returns the bones (0: none to draw).
// under: a bit a side (1 the left, 2 the right) whose pauldron is drawn over it: that side's top kept down on the
// shoulder's ball, under the pauldron's cap (it covers the arm's top itself).
int bones(const qmodel_s* body, const float* src, int have, float* out, unsigned under = 0);

void init(); // vr_body_shoulders_info

} // namespace qvr::shoulderjoin
