// decls/copper_cu_m_oldone.h -- the game functions of copper/cu_m_oldone.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void cu_shub_set_viewpoints (game::Ent);
void cu_shub_dudecycle (game::Ent);
void cu_shub_finale_1 (game::Ent);
void cu_shub_finale_2 (game::Ent);
void cu_shub_finale_3 (game::Ent);
void cu_shub_finale_4 ();
void cu_shub_axefinale_1 ();
void cu_shub_gibnearby ();
void cu_shub_die ();
void cu_shub_use ();
void cu_shub_pain (game::Ent, float);
void cu_monster_oldone (game::Ent);
} // namespace qc
namespace qct
{
void cu_shub_set_viewpoints ();
void cu_shub_dudecycle ();
void cu_shub_finale_1 ();
void cu_shub_finale_2 ();
void cu_shub_finale_3 ();
void cu_shub_finale_4 ();
void cu_shub_axefinale_1 ();
void cu_shub_gibnearby ();
void cu_shub_die ();
void cu_shub_use ();
void cu_shub_pain ();
void cu_monster_oldone ();
} // namespace qct
