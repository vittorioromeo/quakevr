// decls/ad_mon_bossjudicator.h -- the game functions of ad/ad_mon_bossjudicator.cpp: each one's declaration (qc::, typed) and its table thunk's (qct::).
// (Split from game_funcs.h, includes-4: a game file includes the decls headers of the functions it calls, its own
// group's first; a new function's declaration goes in its file's group: docs/vr-port/CODE_STYLE.md.)
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
void ad_judge_sword_sound (game::Ent);
void ad_judge_WaveSetupHP (game::Ent);
float ad_judge_WaveCheck ();
float ad_judge_CheckTether (game::Ent);
void ad_JudgeCheckAttack ();
void ad_justice_create_attachment (game::Ent);
void ad_justice_finish_attachment (game::Ent);
void ad_justice_remove_attachment (game::Ent);
void ad_justice_update_attachment (game::Ent, float);
void ad_justice_setup_attachment (game::Ent);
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
void ad_judge_firemagicA (game::Ent, float);
void ad_judge_magicAframe ();
void ad_judge_fireflamewall (game::Ent, float);
void ad_judge_flamewall (game::Ent);
void ad_judge_firemagicB (game::Ent, float);
void ad_judge_magicBframe ();
void ad_judge_fireflameline (game::Ent);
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
void ad_Spawn_judgeMinFX (game::Ent);
void ad_Fire_judgePlasma (game::Ent);
void ad_Spawn_judgeMin ();
void ad_Setup_judgeMin (game::Ent);
void ad_judge_summonframe ();
void ad_judge_summon ();
void ad_judge_pain (game::Ent, game::Ent, float);
void ad_judge_die ();
float ad_judge_minionsetup (game::Ent);
void ad_judge_spawntether (game::Ent);
void ad_judge_readyframe (game::Ent);
void ad_judge_awake ();
void ad_monster_judicator (game::Ent);
void ad_monster_justice ();
void ad_monster_baron ();
} // namespace qc
namespace qct
{
void ad_judge_sword_sound ();
void ad_judge_WaveSetupHP ();
void ad_judge_WaveCheck ();
void ad_judge_CheckTether ();
void ad_JudgeCheckAttack ();
void ad_justice_create_attachment ();
void ad_justice_finish_attachment ();
void ad_justice_remove_attachment ();
void ad_justice_update_attachment ();
void ad_justice_setup_attachment ();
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
void ad_judge_firemagicA ();
void ad_judge_magicAframe ();
void ad_judge_fireflamewall ();
void ad_judge_flamewall ();
void ad_judge_firemagicB ();
void ad_judge_magicBframe ();
void ad_judge_fireflameline ();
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
void ad_judge_checksword ();
void ad_Spawn_judgeMinFX ();
void ad_Fire_judgePlasma ();
void ad_Spawn_judgeMin ();
void ad_Setup_judgeMin ();
void ad_judge_summonframe ();
void ad_judge_summon ();
void ad_judge_pain ();
void ad_judge_die ();
void ad_judge_minionsetup ();
void ad_judge_spawntether ();
void ad_judge_readyframe ();
void ad_judge_awake ();
void ad_monster_judicator ();
void ad_monster_justice ();
void ad_monster_baron ();
} // namespace qct
