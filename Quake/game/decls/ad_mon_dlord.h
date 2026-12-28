// decls/ad_mon_dlord.h -- the game functions of ad/ad_mon_dlord.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_dlord_shieldon (game::Ent);
void ad_dlord_shieldoff (game::Ent);
void ad_dlord_run (float);
void ad_dlord_lightning (float);
void ad_dlord_spike_think (game::Ent);
void ad_dlord_attackb (game::Ent);
void ad_dlord_pain (game::Ent, game::Ent, game::Ent, float);
void ad_dlord_die ();
void ad_dlord_sword_sound (game::Ent);
void ad_monster_death_lord ();
} // namespace qc
namespace qct
{
void ad_dlord_shieldon ();
void ad_dlord_shieldoff ();
void ad_dlord_run ();
void ad_dlord_lightning ();
void ad_dlord_spike_think ();
void ad_dlord_attackb ();
void ad_dlord_pain ();
void ad_dlord_die ();
void ad_dlord_sword_sound ();
void ad_monster_death_lord ();
} // namespace qct
