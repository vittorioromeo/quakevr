// decls/copper_cu_m_hknight.h -- the game functions of copper/cu_m_hknight.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
float cu_hkCheckCharge ();
float cu_hkCheckContinueCharge ();
void cu_hknight_die (game::Ent self);
void cu_hknight_bolt (game::Ent self, glm::vec3, glm::vec3);
void cu_hknight_shot (game::Ent self, float, float);
void cu_hknight_shot2 (game::Ent self, float);
void cu_hk_idle_sound (game::Ent self);
void cu_hknight_pain_go (game::Ent self);
void cu_hknight_pain (game::Ent self, game::Ent, float);
void cu_hknight_melee ();
void cu_hknight_ranged ();
void cu_monster_hell_knight_spawn ();
void cu_monster_hell_knight_spawner ();
void cu_monster_hell_knight ();
} // namespace qc
