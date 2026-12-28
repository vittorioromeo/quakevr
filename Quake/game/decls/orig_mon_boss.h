// decls/orig_mon_boss.h -- the game functions of orig_mon_boss.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"
#include <glm/vec3.hpp>

namespace qc
{
void boss_face (game::Ent);
void boss_missile (float, glm::vec3);
void boss_awake (game::Ent);
void monster_boss (game::Ent);
void lightning_fire ();
void lightning_use ();
void event_lightning (game::Ent);
} // namespace qc
namespace qct
{
void boss_face ();
void boss_missile ();
void boss_awake ();
void monster_boss ();
void lightning_fire ();
void lightning_use ();
void event_lightning ();
} // namespace qct
