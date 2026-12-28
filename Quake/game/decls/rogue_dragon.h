// decls/rogue_dragon.h -- the game functions of rogue_dragon.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void dragon_stop_attack (game::Ent);
void VR_Dragon_ParryInterrupt (game::Ent);
void dragon_check_attack ();
void dragon_move (float);
void FireballTouch ();
game::Ent launch_fireball (game::Ent, glm::vec3, glm::vec3);
void dragon_fireball (game::Ent);
void dragon_tail_touch ();
void dragon_tail ();
void dragon_pain (game::Ent, game::Ent, float);
void dragon_boom2 ();
void dragon_boom1 (game::Ent);
void dragon_explode (game::Ent);
void dragon_squish ();
void dragon_use (game::Ent);
void dragon_activate (game::Ent);
void monster_dragon (game::Ent);
void trigger_dragon (game::Ent);
void dragon_corner_touch (game::Ent);
void dragon_corner (game::Ent);
} // namespace qc
namespace qct
{
void dragon_stop_attack ();
void VR_Dragon_ParryInterrupt ();
void dragon_check_attack ();
void dragon_move ();
void FireballTouch ();
void launch_fireball ();
void dragon_fireball ();
void dragon_tail_touch ();
void dragon_tail ();
void dragon_pain ();
void dragon_boom2 ();
void dragon_boom1 ();
void dragon_explode ();
void dragon_squish ();
void dragon_use ();
void dragon_activate ();
void monster_dragon ();
void trigger_dragon ();
void dragon_corner_touch ();
void dragon_corner ();
} // namespace qct
