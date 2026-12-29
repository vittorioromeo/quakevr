// decls/orig_mon_hknight.h -- the game functions of orig_mon_hknight.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void hknight_shot (float);
void CheckForCharge (game::Ent self);
void CheckContinueCharge ();
void hknight_die ();
void hk_idle_sound (game::Ent self);
void hknight_pain (game::Ent self, game::Ent, float);
void hknight_melee (game::Ent self);
void hknight_pause (game::Ent self);
void hknight_pause1 (game::Ent self);
void monster_hell_knight ();
} // namespace qc
