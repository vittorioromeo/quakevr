// decls/ad_mon_bossicegolem.h -- the game functions of ad/ad_mon_bossicegolem.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
float ad_iceg_FindTarget (game::Ent self);
void ad_iceg_WaveSetupHP (game::Ent self);
float ad_iceg_WaveCheck ();
float ad_iceg_CheckTether (game::Ent self);
void ad_iceg_CheckCombo (game::Ent self);
void ad_IcegCheckAttack ();
void ad_iceg_idleframe (game::Ent self);
void ad_iceg_stand1 (game::Ent self);
void ad_iceg_walkframe (game::Ent self);
void ad_iceg_walk1 (game::Ent self);
void ad_iceg_runframe ();
void ad_iceg_run1 ();
void ad_iceg_mcharge (game::Ent self, float);
void ad_iceg_shardanimate (game::Ent self);
void ad_iceg_shardtrail (game::Ent self);
void ad_iceg_icestorm (game::Ent self, game::Ent);
void ad_iceg_magtime (game::Ent self);
void ad_iceg_ceilingrubble (game::Ent);
void ad_iceg_footstomp (game::Ent);
void ad_iceg_aiturn (game::Ent);
void ad_iceg_waveface (game::Ent);
void ad_iceg_turnframe (game::Ent self);
void ad_iceg_waveboundary (game::Ent self);
void ad_iceg_pain (game::Ent, game::Ent, float);
void ad_iceg_fadeout (game::Ent self);
void ad_iceg_startfade ();
void ad_iceg_brk (game::Ent self, float);
void ad_iceg_die (game::Ent);
void ad_iceg_birth (game::Ent);
void ad_iceg_setup ();
void ad_monster_icegolem (game::Ent self);
void ad_monster_icegolem_wavetrig (game::Ent self);
} // namespace qc
