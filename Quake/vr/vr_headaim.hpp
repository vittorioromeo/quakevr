// vr_headaim.hpp -- a monster's head turned to its target while it fires (stancefix; his VR note 2026-12-04: the plain
// grunt "seem[s] to have his head turned a little bit to the side when he's firing [...] make the grunt face [...] its
// target rather than look to the side"). Quake's soldier.mdl turns its head away from where its body faces in its
// shoot frames; the monster faces its target as it fires (ai_face), so its head is turned back to its own forward (the
// model's +x) about its neck, drawn on its authored rig (vr_rig2_game.cpp liveAll) or the bone path
// (hitreact::boneTurns, vr_animsmooth.cpp kickInstance), eased in and out with the frames' lerp. vr_monster_head_aim
// (0..1) its share; 0 the model's own frames. Not the armed humanoids (their own rigs and upper bodies: vr_agbody.cpp),
// nor a corpse.

#pragma once

#include "render.h"
#include "vr_ragdoll.hpp"
#include "vr_rigpose.hpp"

namespace qvr::headaim
{

// Whether `e` (a living monster's entity) turns its head now: its model listed, its frames (or the lerp's other one)
// among its firing frames.
[[nodiscard]] bool wanted(const entity_t* e);

// The head's turn (boneKicks' form: each bone's rigid motion on top of `posed`) composed onto `out` (head and the
// bones on it). False: none now.
bool turn(const entity_t* e, const ragdoll::Rig& rig, const rigpose::Rigid* posed, rigpose::Rigid* out);

// vr_monster_head_aim_frames <model>: each frame's head yaw from its body's forward (degrees), the frames the rig sees.
void registerCommands();

} // namespace qvr::headaim
