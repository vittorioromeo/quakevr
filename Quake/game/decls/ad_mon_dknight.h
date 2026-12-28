// decls/ad_mon_dknight.h -- the game functions of ad/ad_mon_dknight.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_dk_stand ();
void ad_dk_walk (float);
void ad_dknight_melee (game::Ent);
void ad_dknight_pain (game::Ent, game::Ent, game::Ent, float);
void ad_dknight_die ();
void ad_dknight_ghostnull ();
void ad_dknight_ghost_glow (game::Ent);
void ad_dknight_ghost_particle (game::Ent);
void ad_dknight_ghost_use ();
void ad_dknight_ghost_fade (game::Ent);
void ad_dknight_ghost_off (game::Ent);
void ad_dknight_ghost_on ();
void ad_dknight_sword_sound (game::Ent);
void ad_monster_dknight ();
void ad_monster_dknightghost ();
void ad_monster_death_knight ();
} // namespace qc
namespace qct
{
void ad_dk_stand ();
void ad_dk_walk ();
void ad_dknight_melee ();
void ad_dknight_pain ();
void ad_dknight_die ();
void ad_dknight_ghostnull ();
void ad_dknight_ghost_glow ();
void ad_dknight_ghost_particle ();
void ad_dknight_ghost_use ();
void ad_dknight_ghost_fade ();
void ad_dknight_ghost_off ();
void ad_dknight_ghost_on ();
void ad_dknight_sword_sound ();
void ad_monster_dknight ();
void ad_monster_dknightghost ();
void ad_monster_death_knight ();
} // namespace qct
