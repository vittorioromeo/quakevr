// decls/ad_mon_zombie.h -- the game functions of ad/ad_mon_zombie.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void ad_ZombieThrowFlesh (game::Ent, glm::vec3);
void ad_zombie_missile (game::Ent);
void ad_zombie_pain (game::Ent, game::Ent, float);
void ad_zombie_wakeup ();
void ad_zombie_onground (game::Ent self, float);
void ad_zombie_sound (game::Ent self, float);
void ad_zombie_die ();
void ad_zombie_cruc_pain (game::Ent self, game::Ent, game::Ent, float);
void ad_zombie_cruc_spawn (game::Ent self);
void ad_zombie_cruc_setup (game::Ent self);
void ad_monster_zombie ();
void ad_monster_mummy ();
} // namespace qc
