// decls/ad_mon_dfury.h -- the game functions of ad/ad_mon_dfury.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_dfury_JumpTouch ();
void ad_dfury_melee (game::Ent);
void ad_dfury_magica_shot (game::Ent, float);
void ad_dfury_magicb_shot (game::Ent);
void ad_dfury_attachment_finish (game::Ent);
void ad_dfury_attachment_setup (game::Ent, float);
void ad_dfury_attachment_update (game::Ent);
void ad_dfury_magic (game::Ent);
void ad_dfury_pain (game::Ent, game::Ent, game::Ent, float);
void ad_dfury_die ();
void ad_dfury_sword_sound (game::Ent);
void ad_dfury_grunt_sound (game::Ent, float);
void ad_monster_dfury ();
} // namespace qc
namespace qct
{
void ad_dfury_JumpTouch ();
void ad_dfury_melee ();
void ad_dfury_magica_shot ();
void ad_dfury_magicb_shot ();
void ad_dfury_attachment_finish ();
void ad_dfury_attachment_setup ();
void ad_dfury_attachment_update ();
void ad_dfury_magic ();
void ad_dfury_pain ();
void ad_dfury_die ();
void ad_dfury_sword_sound ();
void ad_dfury_grunt_sound ();
void ad_monster_dfury ();
} // namespace qct
