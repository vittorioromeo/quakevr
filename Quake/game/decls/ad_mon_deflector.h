// decls/ad_mon_deflector.h -- the game functions of ad/ad_mon_deflector.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_deflect_shieldon (game::Ent);
void ad_deflect_shieldoff (game::Ent);
void ad_deflect_shieldsound_on (game::Ent);
void ad_deflect_shieldsound_off (game::Ent);
void ad_deflect_shieldparticle (game::Ent);
void ad_deflect_run (float);
void ad_deflect_fireflame (game::Ent, float);
void ad_deflect_flameframe (game::Ent);
void ad_deflect_fireplasma (game::Ent, float);
void ad_deflect_plasmaframe (game::Ent);
void ad_deflect_melee (game::Ent);
void ad_deflect_fire_rocket (game::Ent, float);
void ad_deflect_rocketframe (game::Ent);
void ad_deflector_range (game::Ent);
void ad_deflect_pain (game::Ent, game::Ent, game::Ent, float);
void ad_deflect_die ();
void ad_monster_deflector ();
} // namespace qc
namespace qct
{
void ad_deflect_shieldon ();
void ad_deflect_shieldoff ();
void ad_deflect_shieldsound_on ();
void ad_deflect_shieldsound_off ();
void ad_deflect_shieldparticle ();
void ad_deflect_run ();
void ad_deflect_fireflame ();
void ad_deflect_flameframe ();
void ad_deflect_fireplasma ();
void ad_deflect_plasmaframe ();
void ad_deflect_melee ();
void ad_deflect_fire_rocket ();
void ad_deflect_rocketframe ();
void ad_deflector_range ();
void ad_deflect_pain ();
void ad_deflect_die ();
void ad_monster_deflector ();
} // namespace qct
