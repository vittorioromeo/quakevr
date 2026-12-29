// decls/ad_mon_bossjudicator.h -- the game functions of ad/ad_mon_bossjudicator.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_judge_sword_sound (game::Ent self);
void ad_judge_WaveSetupHP (game::Ent self);
float ad_judge_WaveCheck ();
float ad_judge_CheckTether (game::Ent self);
void ad_JudgeCheckAttack ();
void ad_justice_create_attachment (game::Ent self);
void ad_justice_finish_attachment (game::Ent self);
void ad_justice_remove_attachment (game::Ent self);
void ad_justice_update_attachment (game::Ent self, float);
void ad_justice_setup_attachment (game::Ent self);
void ad_judge_standframe ();
void ad_judge_tauntframe ();
void ad_judge_idleCframe ();
void ad_judge_idleDframe ();
void ad_judge_walkframe ();
void ad_judge_runframe ();
void ad_judge_fistframe ();
void ad_judge_chargeframe ();
void ad_judge_swingframe ();
void ad_judge_smashframe ();
void ad_judge_firemagicA (game::Ent self, float);
void ad_judge_magicAframe ();
void ad_judge_fireflamewall (game::Ent self, float);
void ad_judge_flamewall (game::Ent self);
void ad_judge_firemagicB (game::Ent self, float);
void ad_judge_magicBframe ();
void ad_judge_fireflameline (game::Ent self);
void ad_judge_flameline ();
void ad_judge_JumpTouch ();
void ad_judge_jump ();
void ad_judge_stand ();
void ad_judge_walk ();
void ad_judge_run ();
void ad_judge_melee ();
void ad_judge_range ();
void ad_judge_finishsword ();
void ad_judge_movesword ();
void ad_judge_checksword (float, float);
void ad_Spawn_judgeMinFX (game::Ent self);
void ad_Fire_judgePlasma (game::Ent self);
void ad_Spawn_judgeMin ();
void ad_Setup_judgeMin (game::Ent self);
void ad_judge_summonframe ();
void ad_judge_summon ();
void ad_judge_pain (game::Ent, game::Ent, float);
void ad_judge_die ();
float ad_judge_minionsetup (game::Ent self);
void ad_judge_spawntether (game::Ent self);
void ad_judge_readyframe (game::Ent self);
void ad_judge_awake ();
void ad_monster_judicator (game::Ent self);
void ad_monster_justice ();
void ad_monster_baron ();
} // namespace qc
