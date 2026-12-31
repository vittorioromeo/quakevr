// decls/ad_player.h -- the game functions of ad/ad_player.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
float ad_frame_pause ();
void ad_remoteplayer_run (game::Ent);
void ad_set_suicide_frame (game::Ent self);
} // namespace qc
