// decls/copper_cu_m_boss.h -- the game functions of copper/cu_m_boss.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void cu_boss_missile_touch ();
void cu_boss_lavahiss (game::Ent self, float);
void cu_boss_missile_think (game::Ent self);
void cu_boss_missile (game::Ent self, glm::vec3);
void cu_boss_pain (game::Ent self, game::Ent, float);
void cu_boss_awake (game::Ent self);
void cu_monster_boss (game::Ent self);
void cu_lightning_fire ();
void cu_lightning_use ();
void cu_event_lightning (game::Ent self);
} // namespace qc
