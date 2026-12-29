// decls/ad_player.h -- the game functions of ad/ad_player.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
float ad_frame_pause ();
void ad_remoteplayer_run (game::Ent);
void ad_nail_upd (float, float);
void ad_snail_upd (float, float, float);
void ad_death_bubble_spawn (game::Ent self);
void ad_death_bubbles (game::Ent self, float);
void ad_PainSound (game::Ent self);
void ad_player_pain (game::Ent, game::Ent, game::Ent, float);
void ad_player_dead (game::Ent);
void ad_player_death_sound (game::Ent self);
void ad_player_gib (game::Ent self);
void ad_player_death ();
void ad_set_suicide_frame (game::Ent self);
} // namespace qc
