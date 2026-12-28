// decls/rogue_lavaman.h -- the game functions of rogue_lavaman.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
float LavaManCheckAttack ();
void lavaman_hunt (game::Ent);
void lavaman_stand ();
void lavaman_walk ();
void lavaman_run ();
void lavaman_charge (game::Ent);
void lavaman_pain (game::Ent, game::Ent, float);
void lavaman_touch ();
void lavaman_missile (game::Ent, float);
void lavaman_awake (game::Ent);
void monster_lava_man (game::Ent);
} // namespace qc
namespace qct
{
void LavaManCheckAttack ();
void lavaman_hunt ();
void lavaman_stand ();
void lavaman_walk ();
void lavaman_run ();
void lavaman_charge ();
void lavaman_pain ();
void lavaman_touch ();
void lavaman_missile ();
void lavaman_awake ();
void monster_lava_man ();
} // namespace qct
