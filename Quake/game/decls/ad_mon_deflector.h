// decls/ad_mon_deflector.h -- the game functions of ad/ad_mon_deflector.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_deflect_shieldon (game::Ent self);
void ad_deflect_shieldoff (game::Ent self);
void ad_deflect_shieldsound_on (game::Ent self);
void ad_deflect_shieldsound_off (game::Ent self);
void ad_deflect_shieldparticle (game::Ent self);
void ad_deflect_run (float);
void ad_deflect_fireflame (game::Ent self, float);
void ad_deflect_flameframe (game::Ent self);
void ad_deflect_fireplasma (game::Ent self, float);
void ad_deflect_plasmaframe (game::Ent self);
void ad_deflect_melee (game::Ent self);
void ad_deflect_fire_rocket (game::Ent self, float);
void ad_deflect_rocketframe (game::Ent self);
void ad_deflector_range (game::Ent self);
void ad_deflect_pain (game::Ent, game::Ent, game::Ent, float);
void ad_deflect_die ();
void ad_monster_deflector ();
} // namespace qc
