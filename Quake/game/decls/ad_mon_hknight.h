// decls/ad_mon_hknight.h -- the game functions of ad/ad_mon_hknight.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_CheckForCharge ();
void ad_CheckContinueCharge ();
void ad_hknight_melee (game::Ent);
void ad_hknight_shot (game::Ent, float);
void ad_hknight_create_attachment (game::Ent);
void ad_hknight_remove_attachment (game::Ent);
void ad_hknight_pointfire ();
void ad_hknight_pointsetup ();
void ad_hknight_pain (game::Ent, game::Ent, game::Ent, float);
void ad_hknight_die ();
void ad_hknight_sword_sound (game::Ent);
void ad_hknight_aistates (game::Ent);
void ad_hknight_wakeup (game::Ent);
void ad_hknight_pointwakeup ();
void ad_hknight_pointpain (game::Ent, game::Ent, float);
void ad_hknight_pointuse ();
void ad_monster_hell_knight ();
void ad_monster_hell_pointknight ();
} // namespace qc
namespace qct
{
void ad_CheckForCharge ();
void ad_CheckContinueCharge ();
void ad_hknight_melee ();
void ad_hknight_shot ();
void ad_hknight_create_attachment ();
void ad_hknight_remove_attachment ();
void ad_hknight_pointfire ();
void ad_hknight_pointsetup ();
void ad_hknight_pain ();
void ad_hknight_die ();
void ad_hknight_sword_sound ();
void ad_hknight_aistates ();
void ad_hknight_wakeup ();
void ad_hknight_pointwakeup ();
void ad_hknight_pointpain ();
void ad_hknight_pointuse ();
void ad_monster_hell_knight ();
void ad_monster_hell_pointknight ();
} // namespace qct
