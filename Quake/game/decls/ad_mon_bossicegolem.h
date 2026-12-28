// decls/ad_mon_bossicegolem.h -- the game functions of ad/ad_mon_bossicegolem.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
float ad_iceg_FindTarget (game::Ent);
void ad_iceg_WaveSetupHP (game::Ent);
float ad_iceg_WaveCheck ();
float ad_iceg_CheckTether (game::Ent);
void ad_iceg_CheckCombo (game::Ent);
void ad_IcegCheckAttack ();
void ad_iceg_idleframe (game::Ent);
void ad_iceg_stand1 (game::Ent);
void ad_iceg_walkframe (game::Ent);
void ad_iceg_walk1 (game::Ent);
void ad_iceg_runframe ();
void ad_iceg_run1 ();
void ad_iceg_mcharge (game::Ent, float);
void ad_iceg_shardanimate (game::Ent);
void ad_iceg_shardtrail (game::Ent);
void ad_iceg_icestorm (game::Ent, game::Ent);
void ad_iceg_magtime (game::Ent);
void ad_iceg_ceilingrubble (game::Ent);
void ad_iceg_footstomp (game::Ent);
void ad_iceg_aiturn (game::Ent);
void ad_iceg_waveface (game::Ent);
void ad_iceg_turnframe (game::Ent);
void ad_iceg_waveboundary (game::Ent);
void ad_iceg_pain (game::Ent, game::Ent, float);
void ad_iceg_fadeout (game::Ent);
void ad_iceg_startfade ();
void ad_iceg_brk (game::Ent, float);
void ad_iceg_die (game::Ent);
void ad_iceg_birth (game::Ent);
void ad_iceg_setup ();
void ad_monster_icegolem (game::Ent);
void ad_monster_icegolem_wavetrig (game::Ent);
} // namespace qc
namespace qct
{
void ad_iceg_FindTarget ();
void ad_iceg_WaveSetupHP ();
void ad_iceg_WaveCheck ();
void ad_iceg_CheckTether ();
void ad_iceg_CheckCombo ();
void ad_IcegCheckAttack ();
void ad_iceg_idleframe ();
void ad_iceg_stand1 ();
void ad_iceg_walkframe ();
void ad_iceg_walk1 ();
void ad_iceg_runframe ();
void ad_iceg_run1 ();
void ad_iceg_mcharge ();
void ad_iceg_shardanimate ();
void ad_iceg_shardtrail ();
void ad_iceg_icestorm ();
void ad_iceg_magtime ();
void ad_iceg_ceilingrubble ();
void ad_iceg_footstomp ();
void ad_iceg_aiturn ();
void ad_iceg_waveface ();
void ad_iceg_turnframe ();
void ad_iceg_waveboundary ();
void ad_iceg_pain ();
void ad_iceg_fadeout ();
void ad_iceg_startfade ();
void ad_iceg_brk ();
void ad_iceg_die ();
void ad_iceg_birth ();
void ad_iceg_setup ();
void ad_monster_icegolem ();
void ad_monster_icegolem_wavetrig ();
} // namespace qct
