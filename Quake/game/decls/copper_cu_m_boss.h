// decls/copper_cu_m_boss.h -- the game functions of copper/cu_m_boss.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void cu_boss_missile_touch ();
void cu_boss_lavahiss (game::Ent, float);
void cu_boss_missile_think (game::Ent);
void cu_boss_missile (game::Ent, glm::vec3);
void cu_boss_pain (game::Ent, game::Ent, float);
void cu_boss_awake (game::Ent);
void cu_monster_boss (game::Ent);
void cu_lightning_fire ();
void cu_lightning_use ();
void cu_event_lightning (game::Ent);
} // namespace qc
namespace qct
{
void cu_boss_missile_touch ();
void cu_boss_lavahiss ();
void cu_boss_missile_think ();
void cu_boss_missile ();
void cu_boss_pain ();
void cu_boss_awake ();
void cu_monster_boss ();
void cu_lightning_fire ();
void cu_lightning_use ();
void cu_event_lightning ();
} // namespace qct
