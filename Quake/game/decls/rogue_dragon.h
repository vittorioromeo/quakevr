// decls/rogue_dragon.h -- the game functions of rogue_dragon.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void dragon_stop_attack (game::Ent self);
void VR_Dragon_ParryInterrupt (game::Ent self);
void dragon_check_attack ();
void dragon_move (float);
void FireballTouch ();
game::Ent launch_fireball (game::Ent self, glm::vec3, glm::vec3);
void dragon_fireball (game::Ent self);
void dragon_tail_touch ();
void dragon_tail ();
void dragon_pain (game::Ent self, game::Ent, float);
void dragon_boom2 ();
void dragon_boom1 (game::Ent self);
void dragon_explode (game::Ent self);
void dragon_squish ();
void dragon_use (game::Ent self);
void dragon_activate (game::Ent self);
void monster_dragon (game::Ent self);
void trigger_dragon (game::Ent self);
void dragon_corner_touch (game::Ent self);
void dragon_corner (game::Ent self);
} // namespace qc
