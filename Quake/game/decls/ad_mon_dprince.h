// decls/ad_mon_dprince.h -- the game functions of ad/ad_mon_dprince.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_dprince_melee (game::Ent self);
void ad_dprince_rocket (game::Ent self);
void ad_dprince_hazard (game::Ent self, float);
void ad_dprince_magicframe ();
void ad_dprince_range ();
void ad_dprince_pain (game::Ent, game::Ent, game::Ent, float);
void ad_dprince_die ();
void ad_dprince_sword_sound (game::Ent self);
void ad_monster_dprince ();
} // namespace qc
