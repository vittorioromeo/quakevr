// ad_mon_bossjudicator.cpp -- the game code of QuakeC's ad/ad_mon_bossjudicator.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_mon_bossjudicator.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon_gaunt.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_bossjudicator.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int nextthink = 46;
constexpr int frame = 30;
constexpr int ad_walkframe = 3033;
constexpr int ad_pausetime = 3063;
constexpr int ad_pain_finished = 3035;
constexpr int pos2 = 533;
constexpr int pos2_z = 535;
constexpr int targetname = 91;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_judge_sword_sound = 19164;
constexpr int ad_judge_WaveSetupHP = 19165;
constexpr int ad_judge_WaveCheck = 19166;
constexpr int ad_judge_CheckTether = 19167;
constexpr int ad_JudgeCheckAttack = 19168;
constexpr int ad_justice_create_attachment = 19169;
constexpr int ad_justice_finish_attachment = 19170;
constexpr int ad_justice_remove_attachment = 19171;
constexpr int ad_justice_update_attachment = 19172;
constexpr int ad_justice_setup_attachment = 19173;
constexpr int ad_judge_standframe = 19174;
constexpr int ad_judge_tauntframe = 19175;
constexpr int ad_judge_idleCframe = 19176;
constexpr int ad_judge_idleDframe = 19177;
constexpr int ad_judge_walkframe = 19178;
constexpr int ad_judge_runframe = 19179;
constexpr int ad_judge_fistframe = 19180;
constexpr int ad_judge_chargeframe = 19181;
constexpr int ad_judge_swingframe = 19182;
constexpr int ad_judge_smashframe = 19183;
constexpr int ad_judge_firemagicA = 19184;
constexpr int ad_judge_magicAframe = 19185;
constexpr int ad_judge_fireflamewall = 19186;
constexpr int ad_judge_flamewall = 19187;
constexpr int ad_judge_firemagicB = 19188;
constexpr int ad_judge_magicBframe = 19189;
constexpr int ad_judge_fireflameline = 19190;
constexpr int ad_judge_flameline = 19191;
constexpr int ad_judge_JumpTouch = 19192;
constexpr int ad_judge_jump1 = 19193;
constexpr int ad_judge_jump2 = 19194;
constexpr int ad_judge_jump3 = 19195;
constexpr int ad_judge_jump4 = 19196;
constexpr int ad_judge_jump5 = 19197;
constexpr int ad_judge_jump6 = 19198;
constexpr int ad_judge_jump7 = 19199;
constexpr int ad_judge_jump = 19200;
constexpr int ad_judge_stand = 19201;
constexpr int ad_judge_walk = 19202;
constexpr int ad_judge_run = 19203;
constexpr int ad_judge_melee = 19204;
constexpr int ad_judge_range = 19205;
constexpr int ad_judge_finishsword = 19206;
constexpr int ad_judge_movesword = 19207;
constexpr int ad_judge_checksword = 19208;
constexpr int ad_Spawn_judgeMinFX = 19209;
constexpr int ad_Fire_judgePlasma = 19210;
constexpr int ad_Spawn_judgeMin = 19211;
constexpr int ad_Setup_judgeMin = 19212;
constexpr int ad_judge_summonframe = 19213;
constexpr int ad_judge_summon = 19214;
constexpr int ad_judge_painA1 = 19215;
constexpr int ad_judge_painA2 = 19216;
constexpr int ad_judge_painA3 = 19217;
constexpr int ad_judge_painA4 = 19218;
constexpr int ad_judge_pain = 19219;
constexpr int ad_judge_dieA1 = 19220;
constexpr int ad_judge_dieA2 = 19221;
constexpr int ad_judge_dieA3 = 19222;
constexpr int ad_judge_dieA4 = 19223;
constexpr int ad_judge_dieA5 = 19224;
constexpr int ad_judge_dieA6 = 19225;
constexpr int ad_judge_dieA7 = 19226;
constexpr int ad_judge_dieA8 = 19227;
constexpr int ad_judge_dieA9 = 19228;
constexpr int ad_judge_dieA10 = 19229;
constexpr int ad_judge_dieB1 = 19230;
constexpr int ad_judge_dieB2 = 19231;
constexpr int ad_judge_dieB3 = 19232;
constexpr int ad_judge_dieB4 = 19233;
constexpr int ad_judge_dieB5 = 19234;
constexpr int ad_judge_dieB6 = 19235;
constexpr int ad_judge_dieB7 = 19236;
constexpr int ad_judge_dieB8 = 19237;
constexpr int ad_judge_dieB9 = 19238;
constexpr int ad_judge_die = 19239;
constexpr int ad_judge_minionsetup = 19240;
constexpr int ad_judge_spawntether = 19241;
constexpr int ad_judge_readyframe = 19242;
constexpr int ad_judge_awake = 19243;
constexpr int ad_monster_judicator = 19244;
constexpr int ad_monster_justice = 19245;
constexpr int ad_monster_baron = 19246;
constexpr int ad_SUB_Null = 9730;
constexpr int ad_SUB_Remove = 9731;
constexpr int ad_JusticeCheckAttack = 10300;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm cannot_create_minion_chain_nl {70269}; // "....... Cannot create minion chain!\n"
constexpr game::StrImm dot_dot_dot_dot_dot_dot {70298}; // "....... ("
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm generated_tetherpoint_nl {70270}; // "....... Generated tetherpoint!\n"
constexpr game::StrImm hp {67610}; // ") HP ("
constexpr game::StrImm judge_death1_wav {70279}; // "judge/death1.wav"
constexpr game::StrImm judge_elec_arch1_wav {70266}; // "judge/elec_arch1.wav"
constexpr game::StrImm judge_elec_arch2_wav {70267}; // "judge/elec_arch2.wav"
constexpr game::StrImm judge_flame_attack_wav {70259}; // "judge/flame_attack.wav"
constexpr game::StrImm judge_idle1_wav {70276}; // "judge/idle1.wav"
constexpr game::StrImm judge_leap1_wav {70260}; // "judge/leap1.wav"
constexpr game::StrImm judge_magic_attack_wav {70258}; // "judge/magic_attack.wav"
constexpr game::StrImm judge_magic_fire_wav {70257}; // "judge/magic_fire.wav"
constexpr game::StrImm judge_magic_hit_wav {67657}; // "judge/magic_hit.wav"
constexpr game::StrImm judge_pain1_wav {70278}; // "judge/pain1.wav"
constexpr game::StrImm judge_sight1_wav {70277}; // "judge/sight1.wav"
constexpr game::StrImm judge_smash_ground_wav {70243}; // "judge/smash_ground.wav"
constexpr game::StrImm judge_smash_hit_wav {70246}; // "judge/smash_hit.wav"
constexpr game::StrImm judge_smash_hitheavy_wav {70250}; // "judge/smash_hitheavy.wav"
constexpr game::StrImm judge_smash_roar_wav {70242}; // "judge/smash_roar.wav"
constexpr game::StrImm judge_summon_wav {70268}; // "judge/summon.wav"
constexpr game::StrImm judge_sword_draw_wav {70262}; // "judge/sword_draw.wav"
constexpr game::StrImm judge_sword_sheath_wav {70264}; // "judge/sword_sheath.wav"
constexpr game::StrImm justice_death1_wav {70308}; // "justice/death1.wav"
constexpr game::StrImm justice_flame_attack_wav {70256}; // "justice/flame_attack.wav"
constexpr game::StrImm justice_flame_explode_wav {70254}; // "justice/flame_explode.wav"
constexpr game::StrImm justice_flame_fire_wav {70255}; // "justice/flame_fire.wav"
constexpr game::StrImm justice_idle1_wav {70303}; // "justice/idle1.wav"
constexpr game::StrImm justice_leap1_wav {70261}; // "justice/leap1.wav"
constexpr game::StrImm justice_magic_attack_wav {70253}; // "justice/magic_attack.wav"
constexpr game::StrImm justice_magic_fire_wav {70252}; // "justice/magic_fire.wav"
constexpr game::StrImm justice_magic_hit_wav {70305}; // "justice/magic_hit.wav"
constexpr game::StrImm justice_pain1_wav {70307}; // "justice/pain1.wav"
constexpr game::StrImm justice_sight1_wav {70306}; // "justice/sight1.wav"
constexpr game::StrImm justice_smash_hit_wav {70247}; // "justice/smash_hit.wav"
constexpr game::StrImm justice_smash_hitheavy_wav {70251}; // "justice/smash_hitheavy.wav"
constexpr game::StrImm justice_sword_draw_wav {70263}; // "justice/sword_draw.wav"
constexpr game::StrImm justice_sword_sheath_wav {70265}; // "justice/sword_sheath.wav"
constexpr game::StrImm misc_r_tele1_wav {56854}; // "misc/r_tele1.wav"
constexpr game::StrImm misc_r_tele2_wav {56855}; // "misc/r_tele2.wav"
constexpr game::StrImm misc_r_tele3_wav {56856}; // "misc/r_tele3.wav"
constexpr game::StrImm misc_r_tele4_wav {53948}; // "misc/r_tele4.wav"
constexpr game::StrImm misc_r_tele5_wav {56857}; // "misc/r_tele5.wav"
constexpr game::StrImm missing_targetname_name_nl {70296}; // "....... Missing targetname name!\n"
constexpr game::StrImm missing_tether_target_nl {70297}; // "....... Missing tether target!\n"
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm no_monster_count_nl {68090}; // ") - no monster count\n"
constexpr game::StrImm progs_gib_judgeboot_mdl {70274}; // "progs/gib_judgeboot.mdl"
constexpr game::StrImm progs_gib_judgeshould_mdl {70275}; // "progs/gib_judgeshould.mdl"
constexpr game::StrImm progs_gib_justiceboot_mdl {70301}; // "progs/gib_justiceboot.mdl"
constexpr game::StrImm progs_gib_justiceshould_mdl {70302}; // "progs/gib_justiceshould.mdl"
constexpr game::StrImm progs_h_judge_mdl {58025}; // "progs/h_judge.mdl"
constexpr game::StrImm progs_h_justice_mdl {58024}; // "progs/h_justice.mdl"
constexpr game::StrImm progs_mon_judge_mdl {70272}; // "progs/mon_judge.mdl"
constexpr game::StrImm progs_mon_justice_mdl {70299}; // "progs/mon_justice.mdl"
constexpr game::StrImm progs_s_judgemagic_spr {70304}; // "progs/s_judgemagic.spr"
constexpr game::StrImm progs_w_judgesword_mdl {70273}; // "progs/w_judgesword.mdl"
constexpr game::StrImm progs_w_justicesword_mdl {70300}; // "progs/w_justicesword.mdl"
constexpr game::StrImm space_slash_space {66996}; // " / "
constexpr game::StrImm tether_target_not_found_nl {70271}; // "....... Tether target not found!\n"
constexpr game::StrImm trig {67612}; // ") Trig ("
constexpr game::StrImm was_cut_down_by_the_sword {70309}; // " was cut down by The Sword of Justice\n"
constexpr game::StrImm was_judged_unworthy_by_the_judicator {70292}; // " was judged unworthy by The Judicator\n"
constexpr game::StrImm wave {69817}; // "...... Wave ("
constexpr game::StrImm weapons_sword1a_wav {68693}; // "weapons/sword1a.wav"
constexpr game::StrImm weapons_sword1b_wav {68694}; // "weapons/sword1b.wav"
constexpr game::StrImm weapons_sword2a_wav {68716}; // "weapons/sword2a.wav"
constexpr game::StrImm weapons_sword2b_wav {68717}; // "weapons/sword2b.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_bossjudicator.qc:173
void ad_judge_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_sword_sound);
	self.set (&qfields::lip, qbi::random ());
	if (self->lip < 0.25f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword1a_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (self->lip < 0.5f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword2a_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	if (self->lip < 0.75f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword1b_wav, 1.0f, qk::ATTN_NORM);
		return;
	}
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword2b_wav, 1.0f, qk::ATTN_NORM);
}

// ad/ad_mon_bossjudicator.qc:185
void ad_judge_WaveSetupHP (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_WaveSetupHP);
	if (self->ad_bosswave >= self->ad_bosswavetotal)
	{
		self.set (&qfields::health, self->ad_bosswaveqty);
		self.set (&qfields::ad_bosswavetrig, -1000.0f);
	}
	else
	{
		self.set (&qfields::health, ((self->ad_bosswavetotal - self->ad_bosswave) + 1.0f) * self->ad_bosswaveqty);
		self.set (&qfields::ad_bosswavetrig, self->health - self->ad_bosswaveqty);
	}
	game::dprint (qstr::wave,
	              self->ad_bosswave,
	              qstr::space_slash_space,
	              self->ad_bosswavetotal,
	              qstr::hp,
	              self->health,
	              qstr::trig,
	              self->ad_bosswavetrig,
	              qstr::nl);
}

// ad/ad_mon_bossjudicator.qc:211
float ad_judge_WaveCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_WaveCheck);
	const Ent self = game::self ();
	if (self->style == qk::ad_JUDGE_PHASE3)
	{
		return 1.0f;
	}
	if (self->health > 1.0f && self->health < self->ad_bosswavetrig)
	{
		self.set (&qfields::noise, qstr::empty);
		switch (qcpp_case (self->ad_bosswave))
		{
			case 1:
				self.set (&qfields::noise, self->noise1);
				break;
			case 2:
				self.set (&qfields::noise, self->noise2);
				break;
			case 3:
				self.set (&qfields::noise, self->noise3);
				break;
			case 4:
				self.set (&qfields::noise, self->noise4);
				break;
		}
		if (QI (QCPP_SNE (self->noise, qstr::empty)))
		{
			qc::ad_trigger_strs (self->noise, G->self);
		}
		self.set (&qfields::ad_bosswave, self->ad_bosswave + 1.0f);
		qc::ad_judge_WaveSetupHP (self);
		// Summon mode
		self.set (&qfields::style, qk::ad_JUDGE_PHASE3);
		return 1.0f;
	}
	return 0.0f;
}

// ad/ad_mon_bossjudicator.qc:239
float ad_judge_CheckTether (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_CheckTether);
	if (self->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		return 0.0f;
	}
	float ad_currentdist = qbi::vlen (self->origin - E (self->ad_movelast)->origin);
	if (ad_currentdist < self->ad_tetherrange)
	{
		return 0.0f;
	}
	float t0 = qc::ad_infront (self, self->ad_movelast);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::ad_infront (self, Ent (QI (qc::ad_SUB_entEnemyTarget (self).bits ())));
	}
	if (t0 && F (OFS_RETURN))
	{
		return 0.0f;
	}
	return 1.0f;
}

// ad/ad_mon_bossjudicator.qc:260
void ad_JudgeCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_JudgeCheckAttack);
	if ((float)((int)E (E (G->self)->enemy)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		if (E (G->self)->ad_enemydist > E (G->self)->ad_meleerange)
		{
			game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
			return;
		}
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	int t0 = QI ((float)((int)E (E (G->self)->enemy)->flags & (int)qk::FL_CLIENT));
	float t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (E (G->self)->enemy)->ad_moditems & (int)qk::ad_IT_ARTBLASTBELT);
	}
	if (QF (t0) && t1)
	{
		game::self ().set (&qfields::ad_attack_chance, qbi::random ());
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
	}
	if ((E (G->self)->ad_enemydist < qk::ad_MONAI_MELEEJUDGE) && (E (G->self)->ad_attack_chance < 0.5f))
	{
		game::self ().set (&qfields::ad_attack_state, qk::AS_MELEE);
		return;
	}
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	if (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f)
	{
		return;
	}
	if ((E (G->self)->jump_flag < G->time) && qc::ad_infront (game::self (), Ent (QI (E (G->self)->enemy.bits ()))))
	{
		if (E (E (G->self)->enemy)->origin.z <= E (G->self)->origin.z)
		{
			if ((E (G->self)->ad_enemydist > E (G->self)->ad_jumprange.x) &&
			    (E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.y))
			{
				qc::ad_SUB_AttackFinished (game::self (), qbi::random ());
				// Reset last object touched
				game::self ().set (&qfields::ad_jumptouch, G->world);
				// Number of times jumped
				game::self ().set (&qfields::count, 0.0f);
				QCALLD (E (G->self)->ad_th_jump);
				return;
			}
		}
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	game::self ().set (&qfields::ad_attack_state, qk::AS_MISSILE);
	qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
}

// ad/ad_mon_bossjudicator.qc:325
void ad_justice_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_justice_create_attachment);
	if (!self->ad_attachment)
	{
		self.set (&qfields::ad_attachment, bi::spawn ());
		self->ad_attachment.set (&qfields::owner, self);
		self->ad_attachment.set (&qfields::ad_classtype, qk::ad_CT_ATTACHMENT);
	}
}

// ad/ad_mon_bossjudicator.qc:335
void ad_justice_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_justice_finish_attachment);
	if (self->ad_attachment)
	{
		bi::setmodel (self->ad_attachment, qstr::empty);
		self->ad_attachment.set (&qfields::state, qk::ad_STATE_OFF);
	}
}

// ad/ad_mon_bossjudicator.qc:344
void ad_justice_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_justice_remove_attachment);
	if (self->ad_attachment)
	{
		self->ad_attachment.set (&qfields::think, game::Fn (fnum::ad_SUB_Remove));
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// ad/ad_mon_bossjudicator.qc:353
void ad_justice_update_attachment (Ent self, float ad_att_frame)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_justice_update_attachment);
	bi::makevectors (self->angles);
	int t0 = self->ad_attachment.ofs ();
	glm::vec3 v0 = self->origin;
	Ent (t0).set (&qfields::origin, v0 + qc::ad_attack_vector (self->ad_meleeoffset));
	bi::setorigin (self->ad_attachment, E (self->ad_attachment)->origin);
	self->ad_attachment.set (&qfields::frame, ad_att_frame);
}

// ad/ad_mon_bossjudicator.qc:363
void ad_justice_setup_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_justice_setup_attachment);
	if (!self->ad_attachment)
	{
		qc::ad_justice_create_attachment (self);
	}
	self->ad_attachment.set (&qfields::state, qk::ad_STATE_ON);
	bi::setmodel (self->ad_attachment, self->ad_weaponglow);
	self->ad_attachment.set (&qfields::skin, 0.0f);
	qc::ad_justice_update_attachment (self, 0.0f);
}

// ad/ad_mon_bossjudicator.qc:377
void ad_judge_standframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_standframe);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_standframe));
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// self.frame = $stand1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 79.0f + E (G->self)->ad_walkframe);
	int t1 = QCPP_ADDRESS (G->self, fld::ad_walkframe, 610219);
	QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe + 1.0f));
	if (E (G->self)->ad_walkframe > 15.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
		float t0 = E (G->self)->goalentity.bits ();
		if (QI (t0))
		{
			t1 = QI (G->time > (E (G->self)->ad_pausetime + 0.5f));
		}
		if (t0 && QF (t1))
		{
			game::self ().set (&qfields::lip, 0.0f);
		}
		else
		{
			game::self ().set (&qfields::lip, qbi::random ());
		}
		if (!(E (G->self)->lip < qk::ad_MON_IDLE_ANIMATION))
		{
			return;
		}
		if (E (G->self)->ad_pausetime > 0.0f)
		{
			game::self ().set (&qfields::ad_pausetime, E (G->self)->ad_pausetime + 0.5f);
		}
		game::self ().set (&qfields::lip, E (G->self)->lefty);
		while (frame.turn () && (E (G->self)->lefty == E (G->self)->lip))
		{
			game::self ().set (&qfields::lefty, qbi::rint (qbi::random () * 3.0f));
		}
		if (E (G->self)->lefty <= 1.0f)
		{
			game::self ().set (&qfields::state, qk::ad_JUDGE_TAUNT);
			qc::ad_judge_checksword (qk::ad_JUDGE_SWSHOULDER, qk::ad_JUDGE_SFXSWOOSH);
			return;
		}
		if (E (G->self)->lefty <= 2.0f)
		{
			game::self ().set (&qfields::state, qk::ad_JUDGE_IDLEC);
			qc::ad_judge_checksword (qk::ad_JUDGE_SWSHOULDER, qk::ad_JUDGE_SFXSWOOSH);
			return;
		}
		if (!(E (G->self)->ad_attack_switch == 0.0f))
		{
			return;
		}
		game::self ().set (&qfields::state, qk::ad_JUDGE_IDLED);
		game::self ().set (&qfields::cnt, 0.0f);
		qc::ad_judge_checksword (qk::ad_JUDGE_SWFLOOR, qk::ad_JUDGE_SFXSWOOSH);
		return;
	}
	qc::ad_ai_stand ();
}

// ad/ad_mon_bossjudicator.qc:438
void ad_judge_tauntframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_tauntframe);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	QSETF (G->self, fld::nextthink, 610302, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_tauntframe));
	if (E (G->self)->ad_pausetime > 0.0f)
	{
		QSETF (G->self, fld::ad_pausetime, 610311, E (G->self)->ad_pausetime + 0.100000001f);
	}
	if ((E (G->self)->ad_walkframe == 3.0f) || (E (G->self)->ad_walkframe == 12.0f))
	{
		qc::ad_judge_sword_sound (game::self ());
	}
	// if (self.ad_walkframe <= 7) self.frame = $taunt1 + self.ad_walkframe;
	if (E (G->self)->ad_walkframe <= 7.0f)
	{
		game::self ().set (&qfields::frame, 24.0f + E (G->self)->ad_walkframe);
		// else if (self.ad_walkframe == 8) self.frame = $taunt8;
	}
	else if (E (G->self)->ad_walkframe == 8.0f)
	{
		game::self ().set (&qfields::frame, 31.0f);
		// else self.frame = $taunt1 + (16-self.ad_walkframe);
	}
	else
	{
		game::self ().set (&qfields::frame, 24.0f + (16.0f - E (G->self)->ad_walkframe));
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 16.0f)
	{
		QCALLD (E (G->self)->ad_th_stand);
		return;
	}
	qc::ad_ai_stand ();
}

// ad/ad_mon_bossjudicator.qc:468
void ad_judge_idleCframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_idleCframe);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	QSETF (G->self, fld::nextthink, 610361, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_idleCframe));
	if (E (G->self)->ad_pausetime > 0.0f)
	{
		QSETF (G->self, fld::ad_pausetime, 610370, E (G->self)->ad_pausetime + 0.100000001f);
	}
	if ((E (G->self)->ad_walkframe == 1.0f) || (E (G->self)->ad_walkframe == 22.0f))
	{
		qc::ad_judge_sword_sound (game::self ());
	}
	// if (self.ad_walkframe <= 12) self.frame = $idleC1 + self.ad_walkframe;
	if (E (G->self)->ad_walkframe <= 12.0f)
	{
		game::self ().set (&qfields::frame, 163.0f + E (G->self)->ad_walkframe);
		// else self.frame = $idleC1 + (24-self.ad_walkframe);
	}
	else
	{
		game::self ().set (&qfields::frame, 163.0f + (24.0f - E (G->self)->ad_walkframe));
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 24.0f)
	{
		QCALLD (E (G->self)->ad_th_stand);
		return;
	}
	qc::ad_ai_stand ();
}

// ad/ad_mon_bossjudicator.qc:496
void ad_judge_idleDframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_idleDframe);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_idleDframe));
	if (E (G->self)->ad_pausetime > 0.0f)
	{
		game::self ().set (&qfields::ad_pausetime, E (G->self)->ad_pausetime + 0.100000001f);
	}
	// self.frame = $idleD1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 181.0f + E (G->self)->ad_walkframe);
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 13.0f)
	{
		if (qbi::random () < E (G->self)->ad_attack_chance)
		{
			game::self ().set (&qfields::state, qk::ad_JUDGE_STAND);
			qc::ad_judge_checksword (qk::ad_JUDGE_SWSHOULDER, qk::ad_JUDGE_SFXSWOOSH);
		}
		else
		{
			game::self ().set (&qfields::ad_walkframe, 0.0f);
		}
		game::self ().set (&qfields::ad_attack_chance, E (G->self)->ad_attack_chance + 0.200000003f);
		return;
	}
	qc::ad_ai_stand ();
}

// ad/ad_mon_bossjudicator.qc:528
void ad_judge_walkframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_walkframe);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	QSETF (G->self, fld::nextthink, 610464, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_walkframe));
	game::self ().set (&qfields::ad_attack_switch, 1.0f);
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	if ((E (G->self)->ad_walkframe == 0.0f) || (E (G->self)->ad_walkframe == 7.0f))
	{
		qc::ad_monster_footstep (game::self (), 0.0f);
	}
	if (E (G->self)->ad_walkframe == 3.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// if (self.ad_move_altwalk > 0) self.frame = $walkB1 + self.ad_walkframe;
	if (E (G->self)->ad_move_altwalk > 0.0f)
	{
		game::self ().set (&qfields::frame, 145.0f + E (G->self)->ad_walkframe);
		// else self.frame = $walk1 + self.ad_walkframe;
	}
	else
	{
		game::self ().set (&qfields::frame, 11.0f + E (G->self)->ad_walkframe);
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 11.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		qc::ad_ai_walk (qk::ad_JUDGESPD_WALK);
		return;
	}
	qc::ad_ai_walk (qk::ad_JUSTICESPD_WALK);
}

// ad/ad_mon_bossjudicator.qc:559
void ad_judge_runframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_runframe);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		if (qc::ad_judge_WaveCheck () == 1.0f)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
	}
	QSETF (G->self, fld::nextthink, 610535, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_runframe));
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	if ((E (G->self)->ad_walkframe == 0.0f) || (E (G->self)->ad_walkframe == 4.0f))
	{
		qc::ad_monster_footstep (game::self (), 0.0f);
	}
	if (E (G->self)->ad_walkframe == 2.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// self.frame = $run1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 56.0f + E (G->self)->ad_walkframe);
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 5.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		if (E (G->self)->health < (E (G->self)->max_health * 0.5f))
		{
			qc::ad_ai_run (28.0f);
			return;
		}
		qc::ad_ai_run (24.0f);
		return;
	}
	if (qc::ad_judge_CheckTether (game::self ()) != 0.0f)
	{
		qc::ad_ai_run (0.0f);
		return;
	}
	qc::ad_ai_run (24.0f);
}

// ad/ad_mon_bossjudicator.qc:601
void ad_judge_fistframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_fistframe);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		return;
	}
	if (qc::ad_judge_WaveCheck () == 1.0f)
	{
		QCALLD (E (G->self)->ad_th_summon);
		return;
	}
	QSETF (G->self, fld::nextthink, 610611, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_fistframe));
	if ((E (G->self)->ad_walkframe >= 0.0f) && (E (G->self)->ad_walkframe <= 7.0f))
	{
		qc::ad_ai_face (game::self ());
	}
	// self.frame = $fist1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 67.0f + E (G->self)->ad_walkframe);
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::judge_smash_roar_wav, 1.0f, qk::ATTN_NORM);
	}
	else if ((E (G->self)->ad_walkframe == 6.0f) && E (G->self)->enemy.bits ())
	{
		float t91 = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), 0.0f);
		game::self ().set (&qfields::ad_enemydist, t91);
		if (E (G->self)->ad_enemydist > qk::ad_MONAI_MELEEJUDGE)
		{
			game::self ().set (&qfields::ad_attack_sidestep, 1.0f);
		}
	}
	else if (E (G->self)->ad_walkframe == 7.0f)
	{
		qc::ad_ai_chargenoturn (game::self (), 4.0f);
		game::self ().set (&qfields::ad_meleehitsound, qstr::judge_smash_ground_wav);
		qc::ad_ai_shockwave (qk::ad_MONAI_JUDGEIMPACT,
		                     qk::ad_MONAI_JUDGESMASHDMG,
		                     qk::ad_MONAI_JUDGERADIUS,
		                     qk::ad_MONAI_JUDGEFORWARD,
		                     qk::ad_MONAI_JUDGEUP);
	}
	if (E (G->self)->ad_attack_sidestep != 0.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
		if (qbi::random () < 0.699999988f)
		{
			QCALLD (E (G->self)->ad_th_jump);
			return;
		}
		QCALLD (E (G->self)->ad_th_missile);
		return;
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 11.0f)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
}

// ad/ad_mon_bossjudicator.qc:660
void ad_judge_chargeframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_chargeframe);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		return;
	}
	QSETF (G->self, fld::nextthink, 610703, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_chargeframe));
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	if ((E (G->self)->ad_walkframe == 2.0f) || (E (G->self)->ad_walkframe == 8.0f))
	{
		qc::ad_judge_sword_sound (game::self ());
	}
	else
	{
		if ((E (G->self)->ad_walkframe == 0.0f) || (E (G->self)->ad_walkframe == 3.0f) ||
		    (E (G->self)->ad_walkframe == 6.0f) || (E (G->self)->ad_walkframe == 9.0f))
		{
			qc::ad_monster_footstep (game::self (), 0.0f);
		}
	}
	if ((E (G->self)->ad_walkframe == 1.0f) || (E (G->self)->ad_walkframe == 2.0f))
	{
		qc::ad_ai_melee ();
	}
	else
	{
		if ((E (G->self)->ad_walkframe >= 5.0f) && (E (G->self)->frame <= 9.0f))
		{
			qc::ad_ai_melee ();
		}
		// self.frame = $charge1 + self.ad_walkframe;
	}
	game::self ().set (&qfields::frame, 234.0f + E (G->self)->ad_walkframe);
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 11.0f)
	{
		QCALLD (E (G->self)->ad_th_run);
		return;
	}
	if (E (G->self)->health < (E (G->self)->max_health * 0.5f))
	{
		qc::ad_ai_faceforward (game::self (), 28.0f);
		return;
	}
	qc::ad_ai_faceforward (game::self (), 20.0f);
}

// ad/ad_mon_bossjudicator.qc:698
void ad_judge_swingframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_swingframe);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		if (qc::ad_judge_WaveCheck () == 1.0f)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
	}
	QSETF (G->self, fld::nextthink, 610797, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_swingframe));
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	qc::ad_ai_face (game::self ());
	if ((E (G->self)->ad_walkframe >= 1.0f) && (E (G->self)->ad_walkframe <= 4.0f))
	{
		// if (self.ad_classtype == ad_CT_MONJUDGE) ad_ai_forward(ad_JUDGESPD_SWING/4);
		if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
		{
			qc::ad_ai_forward (game::self (), 7.8499999f);
			// else ad_ai_forward(ad_JUSTICESPD_SWING/4);
		}
		else
		{
			qc::ad_ai_forward (game::self (), 6.125f);
		}
	}
	if ((E (G->self)->ad_walkframe == 2.0f) || (E (G->self)->ad_walkframe == 7.0f))
	{
		qc::ad_judge_sword_sound (game::self ());
	}
	else
	{
		if ((E (G->self)->ad_walkframe == 3.0f) || (E (G->self)->ad_walkframe == 8.0f))
		{
			if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
			{
				game::self ().set (&qfields::ad_meleehitsound, qstr::judge_smash_hit_wav);
			}
			else
			{
				game::self ().set (&qfields::ad_meleehitsound, qstr::justice_smash_hit_wav);
			}
			game::self ().set (&qfields::ad_meleecontact, 1.0f);
			qc::ad_ai_meleesmash (qk::ad_MONAI_JUDGESWINGDMG);
		}
		// self.frame = $swing1 + self.ad_walkframe;
	}
	game::self ().set (&qfields::frame, 132.0f + E (G->self)->ad_walkframe);
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 11.0f)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
}

// ad/ad_mon_bossjudicator.qc:743
void ad_judge_smashframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_smashframe);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		if (qc::ad_judge_WaveCheck () == 1.0f)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
	}
	QSETF (G->self, fld::nextthink, 610881, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_smashframe));
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	qc::ad_ai_face (game::self ());
	if ((E (G->self)->ad_walkframe >= 1.0f) && (E (G->self)->ad_walkframe <= 5.0f))
	{
		// if (self.ad_classtype == ad_CT_MONJUDGE) ad_ai_forward(ad_JUDGESPD_SMASH/5);
		if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
		{
			qc::ad_ai_forward (game::self (), 5.85999966f);
			// else ad_ai_forward(ad_JUSTICESPD_SMASH/5);
		}
		else
		{
			qc::ad_ai_forward (game::self (), 4.57999992f);
		}
	}
	if (E (G->self)->ad_walkframe == 3.0f)
	{
		qc::ad_judge_sword_sound (game::self ());
	}
	else if (E (G->self)->ad_walkframe == 5.0f)
	{
		if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
		{
			game::self ().set (&qfields::ad_meleehitsound, qstr::judge_smash_hitheavy_wav);
		}
		else
		{
			game::self ().set (&qfields::ad_meleehitsound, qstr::justice_smash_hitheavy_wav);
		}
		game::self ().set (&qfields::ad_meleecontact, 1.0f);
		qc::ad_ai_meleesmash (qk::ad_MONAI_JUDGESMASHDMG);
	}
	// self.frame = $smash1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 1.0f + E (G->self)->ad_walkframe);
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 9.0f)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
}

// ad/ad_mon_bossjudicator.qc:790
void ad_judge_firemagicA (Ent self, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_firemagicA);
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (self, qk::CHAN_WEAPON, qstr::justice_magic_fire_wav, 1.0f, qk::ATTN_NORM);
	qc::ad_ai_trackenemy (self);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (self->ad_meleeoffset);
	glm::vec3 ad_dir = qbi::normalize (E (self->enemy)->origin - ad_org);
	self.set (&qfields::ad_attack_speed,
	          (qk::ad_SPEED_JUSTICEMISSILE + (G->ad_skill * qk::ad_SPEED_JUSTICESKILL)) + (qbi::random () * 10.0f));
	qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), qk::ad_CT_PROJ_JUSTICER, self->ad_attack_speed);
}

// ad/ad_mon_bossjudicator.qc:815
void ad_judge_magicAframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_magicAframe);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		return;
	}
	QSETF (G->self, fld::nextthink, 610995, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_magicAframe));
	qc::ad_ai_face (game::self ());
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::justice_magic_attack_wav, 1.0f, qk::ATTN_NORM);
		// self.frame = $magicA1;
		game::self ().set (&qfields::frame, 226.0f);
		qc::ad_justice_setup_attachment (game::self ());
		game::self ().set (&qfields::ad_attack_track, E (E (G->self)->enemy)->origin);
	}
	else
	{
		if ((E (G->self)->ad_walkframe >= 1.0f) && (E (G->self)->ad_walkframe <= 3.0f))
		{
			// self.frame = $magicA2;
			game::self ().set (&qfields::frame, 227.0f);
			qc::ad_justice_update_attachment (game::self (), E (G->self)->ad_walkframe);
			qc::ad_particle_implode (game::self (),
			                         E (QI (E (G->self)->ad_attachment.bits ()))->origin,
			                         20.0f + (qbi::random () * 20.0f),
			                         100.0f,
			                         100.0f,
			                         qk::ad_PARTICLE_BURST_YELLOW);
			qc::ad_ai_trackenemy (game::self ());
		}
		else
		{
			if ((E (G->self)->ad_walkframe >= 4.0f) && (E (G->self)->ad_walkframe <= 7.0f))
			{
				// self.frame = $magicA3 + (self.ad_walkframe-4);
				game::self ().set (&qfields::frame, 228.0f + (E (G->self)->ad_walkframe + -4.0f));
				qc::ad_justice_update_attachment (game::self (), E (G->self)->ad_walkframe);
				qc::ad_judge_firemagicA (game::self (), E (G->self)->ad_walkframe + -4.0f);
			}
			else if (E (G->self)->ad_walkframe == 8.0f)
			{
				// self.frame = $magicA7;
				game::self ().set (&qfields::frame, 232.0f);
				qc::ad_SpawnExplosion (qk::ad_EXPLODE_BURST_SMOKE,
				                       E (E (G->self)->ad_attachment)->origin,
				                       Str (G->ad_SOUND_RESIST_ROCKET));
				qc::ad_justice_finish_attachment (game::self ());
			}
			else
			{
				QCALLD (E (G->self)->ad_th_run);
			}
		}
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
}

// ad/ad_mon_bossjudicator.qc:862
void ad_judge_fireflamewall (Ent self, float ad_fire_explode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_fireflamewall);
	float ad_expl_type;
	if (!self->enemy)
	{
		return;
	}
	qc::ad_ai_face (self);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	glm::vec3 ad_eorg = ad_org + qc::ad_attack_vector (glm::vec3 (16.0f, 0.0f, 16.0f));
	if (ad_fire_explode == 1.0f)
	{
		self.set (&qfields::ad_proj_attarc, 1.0f + G->ad_skill);
		if (self->ad_proj_attarc > 3.0f)
		{
			self.set (&qfields::ad_proj_attarc, 3.0f);
		}
		self.set (&qfields::ad_proj_attarc, 0.0f - self->ad_proj_attarc);
		if (qbi::random () < 0.5f)
		{
			ad_expl_type = qk::ad_EXPLODE_MED;
		}
		else
		{
			ad_expl_type = qk::ad_EXPLODE_BIG;
		}
		qc::ad_SpawnExplosion (ad_expl_type, ad_eorg, qstr::justice_flame_explode_wav);
	}
	else
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::justice_flame_fire_wav, 1.0f, qk::ATTN_NORM);
		if (qbi::random () > 0.5f)
		{
			qc::ad_SpawnProjectileSmoke (ad_eorg, 200.0f, 50.0f, 250.0f);
		}
	}
	bi::makevectors (self->angles);
	glm::vec3 ad_torg = E (self->enemy)->origin + (G->v_right * (self->ad_proj_attarc * 24.0f));
	float ad_targetang = qc::ad_SUB_Elevation (self, qk::ad_ELEV_DEFAULT, self->origin, ad_torg, qk::ad_SPEED_FLAME);
	glm::vec3 ad_ang = bi::vectoangles (ad_torg - ad_org);
	// Negative = upwards angle
	ad_ang.x = 0.0f - ad_targetang;
	bi::makevectors (ad_ang);
	glm::vec3 ad_dir = (G->v_forward + (G->v_up * (qbi::random () * 0.200000003f))) * qk::ad_SPEED_FLAME;
	// ad_fire_life = (ad_LIFE_FLAME/2) + random() + random();
	int t1 = QI (2.5f + qbi::random ());
	float ad_fire_life = QF (t1) + qbi::random ();
	if (qbi::random () < 0.5f)
	{
		self.set (&qfields::ad_part_exitpuff, 0.0f);
	}
	else
	{
		self.set (&qfields::ad_part_exitpuff, 1.0f);
	}
	qc::ad_Launch_Flame (self, ad_org, ad_dir, qk::ad_FLAME_RED, -1.0f, ad_fire_life, qk::ad_SPEED_FLAME);
	self.set (&qfields::ad_proj_attarc, self->ad_proj_attarc + 1.0f);
}

// ad/ad_mon_bossjudicator.qc:922
void ad_judge_flamewall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_flamewall);
	if (self->health < 1.0f)
	{
		return;
	}
	if (self->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	if (self->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		return;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::ad_judge_flamewall));
	// self.frame = $flame1 + self.ad_walkframe;
	QSETF (self, fld::frame, 611198, 43.0f + self->ad_walkframe);
	if ((self->ad_walkframe >= 0.0f) && (self->ad_walkframe <= 6.0f))
	{
		qc::ad_ai_face (self);
	}
	if (self->ad_walkframe == 0.0f)
	{
		self.set (&qfields::ad_attack_rage, 1.0f);
		qc::sound (self, qk::CHAN_WEAPON, qstr::justice_flame_attack_wav, 1.0f, qk::ATTN_NORM);
	}
	else if (self->ad_walkframe == 6.0f)
	{
		self.set (&qfields::ad_attack_count, qc::ad_SpriteCount_Flame (self->ad_proj_attqty));
		qc::ad_judge_fireflamewall (self, 1.0f);
	}
	else if (self->ad_walkframe >= 12.0f)
	{
		qc::ad_ai_face (self);
		self.set (&qfields::ad_attack_timer, (G->time + 1.0f) + qbi::random ());
		self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		self.set (&qfields::think, self->ad_th_run);
	}
	else
	{
		if ((self->ad_walkframe >= 7.0f) && (self->ad_walkframe <= 10.0f))
		{
			if (qc::ad_visblocked_wide (self, self->enemy, self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f)) != 0.0f)
			{
				self.set (&qfields::ad_walkframe, 11.0f);
				// self.frame = $flame1 + self.ad_walkframe;
				self.set (&qfields::frame, 43.0f + self->ad_walkframe);
			}
			else
			{
				self.set (&qfields::ad_attack_count, self->ad_attack_count - 1.0f);
				if (self->ad_attack_count > 0.0f)
				{
					if (self->ad_walkframe == 10.0f)
					{
						self.set (&qfields::ad_walkframe, 6.0f);
					}
					qc::ad_judge_fireflamewall (self, 0.0f);
					self.set (&qfields::nextthink, G->time + 0.0500000007f);
				}
				else
				{
					self.set (&qfields::ad_walkframe, 11.0f);
					// self.frame = $flame1 + self.ad_walkframe;
					self.set (&qfields::frame, 43.0f + self->ad_walkframe);
					self.set (&qfields::ad_attack_rage, self->ad_attack_rage + 1.0f);
					if (self->ad_attack_rage <= (3.0f - G->ad_skill))
					{
						self.set (&qfields::ad_attack_count, qc::ad_SpriteCount_Flame (self->ad_proj_attqty));
						if (qc::ad_HazardProjectile_CheckLimit (self, self->ad_attack_count) != 0.0f)
						{
							self.set (&qfields::ad_walkframe, 1.0f);
						}
					}
				}
			}
		}
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
}

// ad/ad_mon_bossjudicator.qc:1002
void ad_judge_firemagicB (Ent self, float ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_firemagicB);
	if (!self->enemy)
	{
		return;
	}
	if (self->health < 1.0f)
	{
		return;
	}
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	qc::sound (self, qk::CHAN_WEAPON, qstr::judge_magic_fire_wav, 1.0f, qk::ATTN_NORM);
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_JUDGEMISSILE + (G->ad_skill * qk::ad_SPEED_JUDGESKILL));
	qc::ad_ai_trackenemy (self);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (self->ad_meleeoffset);
	glm::vec3 ad_fire_pat = glm::vec3 (0.0f, 0.0f, 0.0f);
	ad_fire_pat.y = -2.0f + ad_offset;
	ad_org = ad_org + qc::ad_attack_vector (ad_fire_pat * 16.0f);
	glm::vec3 ad_dir = G->v_forward + (G->v_right * (ad_fire_pat.y * 0.200000003f));
	float ad_projcol = qk::ad_CT_PROJ_JUDGER;
	float ad_fire_col = qk::ad_FLAME_RED;
	if (ad_offset <= G->ad_skill)
	{
		qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), ad_projcol, self->ad_attack_speed);
	}
	if (ad_offset == 0.0f)
	{
		if ((qbi::random () < 0.100000001f) && qc::ad_HazardProjectile_CheckLimit (self, 1.0f))
		{
			ad_dir = G->v_forward * (100.0f + (100.0f * qbi::random ()));
			qc::ad_Launch_Flame (self, ad_org, ad_dir, ad_fire_col, qk::ad_FLAME_TINY, -1.0f, qk::ad_SPEED_FLAME);
			return;
		}
		qc::ad_SpawnVelocitySmoke (ad_org, ad_dir + G->v_up, 200.0f, 50.0f);
		return;
	}
	qc::ad_SpawnVelocitySmoke (ad_org, ad_dir + G->v_up, 200.0f, 50.0f);
}

// ad/ad_mon_bossjudicator.qc:1055
void ad_judge_magicBframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_magicBframe);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		return;
	}
	if (qc::ad_judge_WaveCheck () == 1.0f)
	{
		QCALLD (E (G->self)->ad_th_summon);
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_magicBframe));
	qc::ad_ai_face (game::self ());
	// self.frame = $magicB1 + self.ad_walkframe;
	QSETF (G->self, fld::frame, 611422, 200.0f + E (G->self)->ad_walkframe);
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::judge_magic_attack_wav, 1.0f, qk::ATTN_NORM);
		game::self ().set (&qfields::ad_attack_track, E (E (G->self)->enemy)->origin);
	}
	else
	{
		if ((E (G->self)->ad_walkframe >= 1.0f) && (E (G->self)->ad_walkframe <= 4.0f))
		{
			qc::ad_ai_trackenemy (game::self ());
		}
		else
		{
			if ((E (G->self)->ad_walkframe >= 5.0f) && (E (G->self)->ad_walkframe <= 8.0f))
			{
				qc::ad_judge_firemagicB (game::self (), E (G->self)->ad_walkframe + -5.0f);
			}
		}
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 13.0f)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
}

// ad/ad_mon_bossjudicator.qc:1095
void ad_judge_fireflameline (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_fireflameline);
	if (!self->enemy)
	{
		return;
	}
	qc::ad_ai_face (self);
	bi::makevectors (self->angles);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset2);
	glm::vec3 ad_dir = G->v_forward;
	float ad_fire_col = qk::ad_FLAME_RED;
	qc::ad_Launch_Trail (self, ad_org, ad_dir, ad_fire_col, qstr::empty);
}

// ad/ad_mon_bossjudicator.qc:1117
void ad_judge_flameline ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_flameline);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		return;
	}
	if (qc::ad_judge_WaveCheck () == 1.0f)
	{
		QCALLD (E (G->self)->ad_th_summon);
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_flameline));
	if (E (G->self)->ad_walkframe <= 6.0f)
	{
		qc::ad_ai_face (game::self ());
	}
	// self.frame = $flameT1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 214.0f + E (G->self)->ad_walkframe);
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::judge_flame_attack_wav, 1.0f, qk::ATTN_NORM);
	}
	else if (E (G->self)->ad_walkframe == 6.0f)
	{
		qc::ad_judge_fireflameline (game::self ());
	}
	else if (E (G->self)->ad_walkframe > 11.0f)
	{
		game::self ().set (&qfields::ad_attack_timer, (G->time + 1.0f) + qbi::random ());
		game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
		game::self ().set (&qfields::think, E (G->self)->ad_th_run);
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
}

// ad/ad_mon_bossjudicator.qc:1159
void ad_judge_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_JumpTouch);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// Damage any breakables
	qc::ad_ai_jumpbreakable (30.0f);
	// No more touching
	game::self ().set (&qfields::touch, game::Fn (fnum::ad_SUB_Null));
	// Total amount of touch jumps
	game::self ().set (&qfields::count, E (G->self)->count + 1.0f);
	// Exit frame
	game::self ().set (&qfields::think, E (G->self)->ad_th_jumpexit);
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	if (E (G->self)->ad_jumptouch == G->other)
	{
		game::self ().set (&qfields::jump_flag, G->time + qk::ad_MONAI_JUMPTIMEOUT);
	}
	// Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	if ((E (G->self)->ad_classtype != E (G->other)->ad_classtype) && E (G->other)->takedamage)
	{
		if (qbi::vlen (E (G->self)->velocity) > 300.0f)
		{
			float ad_ldmg = 20.0f + (10.0f * qbi::random ());
			qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg, qk::ad_DAMARMOR);
			qc::ad_SpawnMeatSpray (G->self, G->other, 0.0f);
			qc::ad_SpawnMeatSpray (G->self, G->other, 0.0f);
			qc::ad_SpawnMeatSpray (G->self, G->other, 0.0f);
		}
		// QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (!QI (bi::checkbottom (G->self)))
	{
		if (!((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f))
		{
			return;
		}
		if (!(E (G->self)->count < 2.0f))
		{
			return;
		}
		game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
		return;
	}
	QCALLD (E (G->self)->ad_th_jumpexit);
}

// ad/ad_mon_bossjudicator.qc:1205
static void ad_judge_jump2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_judge_jump2 = [ $jump2, ad_judge_jump3 ] {
	qc::ad_ai_face (self);
	self.set (&qfields::touch, game::Fn (fnum::ad_judge_JumpTouch));
	if (self->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		self.set (&qfields::jump_flag, G->time + qk::ad_MONAI_JUMPJUDGETIME);
		qc::sound (self, qk::CHAN_WEAPON, qstr::judge_leap1_wav, 1.0f, qk::ATTN_NORM);
	}
	else
	{
		self.set (&qfields::jump_flag, G->time + qk::ad_MONAI_JUMPJUSTICETIME);
		qc::sound (self, qk::CHAN_WEAPON, qstr::justice_leap1_wav, 1.0f, qk::ATTN_NORM);
	}
	bi::makevectors (self->angles);
	self.set (&qfields::velocity,
	          (G->v_forward * self->ad_jumpdist.x) + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z));
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
	self.set (&qfields::oldorigin, self->origin);
}

// ad/ad_mon_bossjudicator.qc:1226
static void ad_judge_jump5_act (Ent self)
{
	// void() ad_judge_jump5 = [ $jump5, ad_judge_jump5 ] {
	if (qc::ad_CheckZeroVector (self->velocity) || qveq (self->oldorigin, self->origin))
	{
		// random jump angle
		self.set (&qfields::ideal_yaw, qbi::random () * 360.0f);
		self.set (&qfields::think, self->ad_th_jumpexit);
	}
	self.set (&qfields::oldorigin, self->origin);
}

// ad/ad_mon_bossjudicator.qc:1238
static void ad_judge_jump7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_judge_jump7 = [ $jump7, ad_judge_run ] {
	self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
	qc::ad_ai_resetangles (self);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossjudicator.qc:1243
void ad_judge_jump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_jump);
	game::self ().set (&qfields::ad_attack_active, 1.0f);
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		if (qc::ad_judge_WaveCheck () == 1.0f)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
	}
	game::self ().set (&qfields::state, qk::ad_JUDGE_JUMP);
	game::self ().set (&qfields::ad_pain_finished, G->time + 1.0f);
	qc::ad_judge_checksword (qk::ad_JUDGE_SWHAND, qk::ad_JUDGE_SFXDEF);
}

// ad/ad_mon_bossjudicator.qc:1264
void ad_judge_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_stand);
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	if (E (G->self)->ad_pausetime > 0.0f && E (G->self)->ad_weaponstate != qk::ad_JUDGE_SWSHOULDER)
	{
		game::self ().set (&qfields::ad_pausetime, E (G->self)->ad_pausetime + 0.5f);
	}
	game::self ().set (&qfields::state, qk::ad_JUDGE_STAND);
	qc::ad_judge_checksword (qk::ad_JUDGE_SWSHOULDER, qk::ad_JUDGE_SFXDEF);
}

// ad/ad_mon_bossjudicator.qc:1277
void ad_judge_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_walk);
	game::self ().set (&qfields::state, qk::ad_JUDGE_WALK);
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	if (E (G->self)->ad_move_altwalk > 0.0f)
	{
		qc::ad_judge_checksword (qk::ad_JUDGE_SWHAND, qk::ad_JUDGE_SFXDEF);
		return;
	}
	qc::ad_judge_checksword (qk::ad_JUDGE_SWBACK, qk::ad_JUDGE_SFXDEF);
}

// ad/ad_mon_bossjudicator.qc:1290
void ad_judge_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_run);
	if (!QI (E (G->self)->ad_attack_active))
	{
		game::self ().set (&qfields::jump_flag, G->time + 2.0f);
	}
	game::self ().set (&qfields::ad_attack_active, 1.0f);
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		if (qc::ad_judge_WaveCheck () == 1.0f)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
	}
	game::self ().set (&qfields::state, qk::ad_JUDGE_RUN);
	qc::ad_judge_checksword (qk::ad_JUDGE_SWHAND, qk::ad_JUDGE_SFXDEF);
}

// ad/ad_mon_bossjudicator.qc:1309
void ad_judge_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_melee);
	game::self ().set (&qfields::ad_attack_active, 1.0f);
	game::self ().set (&qfields::ad_attack_sidestep, 0.0f);
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		if (qc::ad_judge_WaveCheck () == 1.0f)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
	}
	game::self ().set (&qfields::state, qk::ad_JUDGE_MELEE);
	game::self ().set (&qfields::ad_pain_finished, G->time + 1.0f);
	qc::ad_judge_checksword (qk::ad_JUDGE_SWHAND, qk::ad_JUDGE_SFXDEF);
}

// ad/ad_mon_bossjudicator.qc:1330
void ad_judge_range ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_range);
	game::self ().set (&qfields::ad_attack_active, 1.0f);
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		if (qc::ad_judge_WaveCheck () == 1.0f)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		if ((float)((int)E (E (G->self)->enemy)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			game::self ().set (&qfields::state, qk::ad_JUDGE_MAGICB);
		}
		else
		{
			float t91 = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), 1.0f);
			game::self ().set (&qfields::ad_enemydist, t91);
			if (E (G->self)->ad_enemydist < qk::ad_MONAI_FLAMELINEJUDGE)
			{
				game::self ().set (&qfields::state, qk::ad_JUDGE_LINE);
			}
			else
			{
				game::self ().set (&qfields::state, qk::ad_JUDGE_MAGICB);
			}
			if (E (G->self)->ad_attack_timer < G->time)
			{
				if (!QI (qc::ad_HazardProjectile_CheckLimit (G->self, qk::ad_FLAME_TRCOUNT)))
				{
					game::self ().set (&qfields::state, qk::ad_JUDGE_MAGICB);
				}
			}
			else
			{
				game::self ().set (&qfields::state, qk::ad_JUDGE_MAGICB);
			}
		}
	}
	else if ((float)((int)E (E (G->self)->enemy)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		game::self ().set (&qfields::state, qk::ad_JUDGE_MAGICA);
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.600000024f - (G->ad_skill * 0.100000001f));
		if (qbi::random () > E (G->self)->ad_attack_chance)
		{
			game::self ().set (&qfields::state, qk::ad_JUDGE_FLAME);
		}
		else
		{
			game::self ().set (&qfields::state, qk::ad_JUDGE_MAGICA);
		}
		if (E (E (G->self)->enemy)->origin.z > (E (G->self)->origin.z + qk::ad_MONAI_STEPLARGE))
		{
			game::self ().set (&qfields::state, qk::ad_JUDGE_MAGICA);
		}
		if (E (G->self)->ad_attack_timer < G->time)
		{
			float t93 = qc::ad_SpriteCount_Flame (E (G->self)->ad_proj_attqty);
			game::self ().set (&qfields::ad_attack_count, t93);
			if (!QI (qc::ad_HazardProjectile_CheckLimit (G->self, E (G->self)->ad_attack_count)))
			{
				game::self ().set (&qfields::state, qk::ad_JUDGE_MAGICA);
			}
		}
		else
		{
			game::self ().set (&qfields::state, qk::ad_JUDGE_MAGICA);
		}
	}
	game::self ().set (&qfields::ad_pain_finished, G->time + 1.0f);
	qc::ad_judge_checksword (qk::ad_JUDGE_SWHAND, qk::ad_JUDGE_SFXDEF);
}

// ad/ad_mon_bossjudicator.qc:1403
void ad_judge_finishsword ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_finishsword);
	game::self ().set (&qfields::ad_attack_chance, 0.0f);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	if (E (G->self)->state == qk::ad_JUDGE_STAND)
	{
		qc::ad_judge_standframe ();
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_TAUNT)
	{
		qc::ad_judge_tauntframe ();
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_IDLEC)
	{
		qc::ad_judge_idleCframe ();
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_IDLED)
	{
		qc::ad_judge_idleDframe ();
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_WALK)
	{
		qc::ad_judge_walkframe ();
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_MELEE)
	{
		if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
		{
			if ((float)((int)E (E (G->self)->enemy)->flags & (int)qk::FL_MONSTER) != 0.0f)
			{
				qc::ad_judge_smashframe ();
				return;
			}
			if (qc::ad_ai_checkmelee (game::self (), E (G->self)->ad_meleerange, qk::ad_MONAI_MELEEZTALL) != 0.0f)
			{
				qc::ad_judge_swingframe ();
				return;
			}
			qc::ad_judge_fistframe ();
			return;
		}
		float t90 = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), 1.0f);
		game::self ().set (&qfields::ad_enemydist, t90);
		if (E (G->self)->ad_enemydist < qk::ad_MONAI_CLOSEJUSTICE)
		{
			qc::ad_judge_smashframe ();
			return;
		}
		qc::ad_judge_chargeframe ();
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_JUMP)
	{
		game::playFrame (game::Fn (fnum::ad_judge_jump1));
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_MAGICA)
	{
		qc::ad_judge_magicAframe ();
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_MAGICB)
	{
		qc::ad_judge_magicBframe ();
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_LINE)
	{
		qc::ad_judge_flameline ();
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_FLAME)
	{
		qc::ad_judge_flamewall (game::self ());
		return;
	}
	qc::ad_judge_runframe ();
}

// ad/ad_mon_bossjudicator.qc:1440
void ad_judge_movesword ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_movesword);
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		if (qc::ad_judge_WaveCheck () == 1.0f)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_movesword));
	if (E (G->self)->ad_walkframe == 2.0f)
	{
		if (E (G->self)->ad_blendsfx == qk::ad_JUDGE_SFXDRAW)
		{
			if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
			{
				game::self ().set (&qfields::ad_customsound, qstr::judge_sword_draw_wav);
			}
			else
			{
				game::self ().set (&qfields::ad_customsound, qstr::justice_sword_draw_wav);
			}
			qc::sound (G->self, qk::CHAN_WEAPON, Str (QI (E (G->self)->ad_customsound.bits ())), 1.0f, qk::ATTN_NORM);
		}
		else if (E (G->self)->ad_blendsfx == qk::ad_JUDGE_SFXSHEATH)
		{
			if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
			{
				game::self ().set (&qfields::ad_customsound, qstr::judge_sword_sheath_wav);
			}
			else
			{
				game::self ().set (&qfields::ad_customsound, qstr::justice_sword_sheath_wav);
			}
			qc::sound (G->self, qk::CHAN_WEAPON, Str (QI (E (G->self)->ad_customsound.bits ())), 1.0f, qk::ATTN_NORM);
		}
		else if (E (G->self)->ad_blendsfx == qk::ad_JUDGE_SFXSWOOSH)
		{
			qc::ad_judge_sword_sound (game::self ());
		}
	}
	if (E (G->self)->ad_blenddir == 1.0f)
	{
		game::self ().set (&qfields::frame, E (G->self)->ad_blendstart + E (G->self)->ad_walkframe);
	}
	else
	{
		game::self ().set (&qfields::frame, E (G->self)->ad_blendstart + (4.0f - E (G->self)->ad_walkframe));
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 4.0f)
	{
		qc::ad_judge_finishsword ();
	}
}

// ad/ad_mon_bossjudicator.qc:1477
void ad_judge_checksword (float ad_finalstate, float ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_checksword);
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	if (E (G->self)->state == qk::ad_JUDGE_DEAD)
	{
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	if (ad_finalstate == E (G->self)->ad_weaponstate)
	{
		qc::ad_judge_finishsword ();
		return;
	}
	// self.ad_blendstart = $drawA1; self.ad_blenddir = 1;
	game::self ().set (&qfields::ad_blendstart, 122.0f);
	game::self ().set (&qfields::ad_blenddir, 1.0f);
	game::self ().set (&qfields::ad_blendsfx, ad_soundtype);
	if (E (G->self)->ad_weaponstate == qk::ad_JUDGE_SWBACK)
	{
		if (ad_finalstate == qk::ad_JUDGE_SWSHOULDER)
		{
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, qk::ad_JUDGE_SFXDRAW);
			}
			// self.ad_blendstart = $drawC1; self.ad_blenddir = -1; }
			game::self ().set (&qfields::ad_blendstart, 158.0f);
			game::self ().set (&qfields::ad_blenddir, -1.0f);
		}
		else if (ad_finalstate == qk::ad_JUDGE_SWHAND)
		{
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, qk::ad_JUDGE_SFXDRAW);
			}
			// self.ad_blendstart = $drawA1; self.ad_blenddir = 1; }
			game::self ().set (&qfields::ad_blendstart, 122.0f);
			game::self ().set (&qfields::ad_blenddir, 1.0f);
		}
		else if (ad_finalstate == qk::ad_JUDGE_SWFLOOR)
		{
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, qk::ad_JUDGE_SFXSHEATH);
			}
			// self.ad_blendstart = $drawD1; self.ad_blenddir = 1;
			game::self ().set (&qfields::ad_blendstart, 176.0f);
			game::self ().set (&qfields::ad_blenddir, 1.0f);
		}
	}
	else if (E (G->self)->ad_weaponstate == qk::ad_JUDGE_SWSHOULDER)
	{
		if (ad_finalstate == qk::ad_JUDGE_SWBACK)
		{
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, qk::ad_JUDGE_SFXSHEATH);
			}
			// self.ad_blendstart = $drawC1; self.ad_blenddir = 1; }
			game::self ().set (&qfields::ad_blendstart, 158.0f);
			game::self ().set (&qfields::ad_blenddir, 1.0f);
		}
		else if (ad_finalstate == qk::ad_JUDGE_SWHAND)
		{
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, qk::ad_JUDGE_SFXSHEATH);
			}
			// self.ad_blendstart = $drawB1; self.ad_blenddir = -1; }
			game::self ().set (&qfields::ad_blendstart, 127.0f);
			game::self ().set (&qfields::ad_blenddir, -1.0f);
		}
		else if (ad_finalstate == qk::ad_JUDGE_SWFLOOR)
		{
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, qk::ad_JUDGE_SFXSHEATH);
			}
			// self.ad_blendstart = $drawD1; self.ad_blenddir = 1;
			game::self ().set (&qfields::ad_blendstart, 176.0f);
			game::self ().set (&qfields::ad_blenddir, 1.0f);
		}
	}
	else if (E (G->self)->ad_weaponstate == qk::ad_JUDGE_SWHAND)
	{
		if (ad_finalstate == qk::ad_JUDGE_SWBACK)
		{
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, qk::ad_JUDGE_SFXDRAW);
			}
			// self.ad_blendstart = $drawA1; self.ad_blenddir = -1; }
			game::self ().set (&qfields::ad_blendstart, 122.0f);
			game::self ().set (&qfields::ad_blenddir, -1.0f);
		}
		else if (ad_finalstate == qk::ad_JUDGE_SWSHOULDER)
		{
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, qk::ad_JUDGE_SFXSHEATH);
			}
			// self.ad_blendstart = $drawB1; self.ad_blenddir = 1; }
			game::self ().set (&qfields::ad_blendstart, 127.0f);
			game::self ().set (&qfields::ad_blenddir, 1.0f);
		}
		else if (ad_finalstate == qk::ad_JUDGE_SWFLOOR)
		{
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, qk::ad_JUDGE_SFXSHEATH);
			}
			// self.ad_blendstart = $drawE1; self.ad_blenddir = -1;
			game::self ().set (&qfields::ad_blendstart, 195.0f);
			game::self ().set (&qfields::ad_blenddir, -1.0f);
		}
	}
	else if (E (G->self)->ad_weaponstate == qk::ad_JUDGE_SWFLOOR)
	{
		if (ad_finalstate == qk::ad_JUDGE_SWBACK)
		{
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, qk::ad_JUDGE_SFXDRAW);
			}
			// self.ad_blendstart = $drawD1; self.ad_blenddir = -1; }
			game::self ().set (&qfields::ad_blendstart, 176.0f);
			game::self ().set (&qfields::ad_blenddir, -1.0f);
		}
		else if (ad_finalstate == qk::ad_JUDGE_SWSHOULDER)
		{
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, qk::ad_JUDGE_SFXSHEATH);
			}
			// self.ad_blendstart = $drawD1; self.ad_blenddir = -1; }
			game::self ().set (&qfields::ad_blendstart, 176.0f);
			game::self ().set (&qfields::ad_blenddir, -1.0f);
		}
		else if (ad_finalstate == qk::ad_JUDGE_SWHAND)
		{
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, qk::ad_JUDGE_SFXSHEATH);
			}
			// self.ad_blendstart = $drawE1; self.ad_blenddir = -1; }
			game::self ().set (&qfields::ad_blendstart, 195.0f);
			game::self ().set (&qfields::ad_blenddir, -1.0f);
		}
	}
	game::self ().set (&qfields::ad_weaponstate, ad_finalstate);
	qc::ad_judge_movesword ();
}

// ad/ad_mon_bossjudicator.qc:1571
void ad_Spawn_judgeMinFX (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Spawn_judgeMinFX);
	self.set (&qfields::lip, qbi::random () * 5.0f);
	if (self->lip < 1.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele1_wav);
	}
	else if (self->lip < 2.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele2_wav);
	}
	else if (self->lip < 3.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele3_wav);
	}
	else if (self->lip < 4.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele4_wav);
	}
	else
	{
		self.set (&qfields::noise, qstr::misc_r_tele5_wav);
	}
	qc::sound (self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_TELEPORT);
	qc::WriteCoord (to::everyoneLossy (), self->origin.x);
	qc::WriteCoord (to::everyoneLossy (), self->origin.y);
	qc::WriteCoord (to::everyoneLossy (), self->origin.z);
}

// ad/ad_mon_bossjudicator.qc:1593
void ad_Fire_judgePlasma (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Fire_judgePlasma);
	bi::makevectors (self->angles);
	glm::vec3 ad_ovec = self->ad_attack_offset3 + (qbi::random () * self->ad_attack_offset4);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_ovec);
	glm::vec3 ad_rndvec = qc::ad_vecrand (0.0f, 50.0f, 1.0f);
	glm::vec3 ad_destvec = qbi::normalize (ad_rndvec);
	qc::ad_launch_plasma (self, ad_org, ad_destvec, qk::ad_CT_SUMMONLIGHT, qk::ad_SPEED_REFLECTION);
}

// ad/ad_mon_bossjudicator.qc:1606
void ad_Spawn_judgeMin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Spawn_judgeMin);
	const Ent self = game::self ();
	qc::ad_Fire_judgePlasma (self);
	self.set (&qfields::lip, self->ad_attack_summon);
	while (frame.turn () && (self->lip > 0.0f))
	{
		self->ad_bossminchain.set (&qfields::think, game::Fn (fnum::ad_Spawn_judgeMinFX));
		float t0 = self->ad_bossminchain.bits ();
		Ent (QI (t0)).set (&qfields::nextthink, (G->time + 0.00999999978f) + (qbi::random () * 0.300000012f));
		self.set (&qfields::pos1, E (self->ad_bossminchain)->origin);
		self.set (&qfields::aflag, qc::ad_find_minionspace (self->pos1));
		if (self->aflag == 1.0f)
		{
			qc::ad_minion_gaunt (self->pos1, self->enemy, 0.0f);
		}
		self.set (&qfields::ad_bossminchain, E (self->ad_bossminchain)->ad_entchain);
		self.set (&qfields::lip, self->lip - 1.0f);
	}
}

// ad/ad_mon_bossjudicator.qc:1630
void ad_Setup_judgeMin (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Setup_judgeMin);
	bi::makevectors (self->angles);
	glm::vec3 ad_ovec = self->ad_attack_offset3 + (qbi::random () * self->ad_attack_offset4);
	glm::vec3 v0 = self->origin;
	glm::vec3 ad_org = v0 + qc::ad_attack_vector (ad_ovec);
	qc::ad_particle_implode (self, ad_org, 20.0f + (qbi::random () * 20.0f), 75.0f, 75.0f, qk::ad_PARTICLE_BURST_BLUE);
	qc::ad_Fire_judgePlasma (self);
	self.set (&qfields::lip, self->ad_attack_summon);
	while (frame.turn () && (self->lip > 0.0f))
	{
		self.set (&qfields::pos1, E (self->ad_bossminchain)->origin - ad_org);
		self.set (&qfields::pos2, qc::ad_vecrand (0.0f, 50.0f, 1.0f));
		self.set (&qfields::ad_pos3, qbi::normalize (self->pos1 + self->pos2));
		bi::traceline (ad_org, ad_org + (self->ad_pos3 * 600.0f), 0.0f, self);
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
		qc::WriteEntity (to::everyoneLossy (), self->ad_bossminchain);
		qc::WriteByte (to::everyoneLossy (), 0.0f);
		qc::WriteCoord (to::everyoneLossy (), ad_org.x);
		qc::WriteCoord (to::everyoneLossy (), ad_org.y);
		qc::WriteCoord (to::everyoneLossy (), ad_org.z);
		qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.x);
		qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.y);
		qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.z);
		if (qbi::random () < 0.5f)
		{
			if (qbi::random () < 0.5f)
			{
				qc::sound (self->ad_bossminchain, qk::CHAN_BODY, qstr::judge_elec_arch1_wav, 1.0f, qk::ATTN_NORM);
			}
			else
			{
				qc::sound (self->ad_bossminchain, qk::CHAN_BODY, qstr::judge_elec_arch2_wav, 1.0f, qk::ATTN_NORM);
			}
		}
		self.set (&qfields::ad_bossminchain, E (self->ad_bossminchain)->ad_entchain);
		self.set (&qfields::lip, self->lip - 1.0f);
	}
}

// ad/ad_mon_bossjudicator.qc:1679
void ad_judge_summonframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_summonframe);
	QSETF (G->self, fld::nextthink, 612514, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_summonframe));
	game::self ().set (&qfields::ad_part_exitbusy, 1.0f);
	if ((E (G->self)->ad_walkframe < 4.0f) || (E (G->self)->ad_walkframe > 9.0f))
	{
		qc::ad_ai_face (game::self ());
	}
	if ((E (G->self)->ad_walkframe >= 0.0f) && (E (G->self)->ad_walkframe <= 3.0f))
	{
		// self.frame = $summon1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 33.0f + E (G->self)->ad_walkframe);
		if (E (G->self)->ad_walkframe == 0.0f)
		{
			qc::sound (G->self, qk::CHAN_WEAPON, qstr::judge_summon_wav, 1.0f, qk::ATTN_NORM);
		}
	}
	else
	{
		if ((E (G->self)->ad_walkframe >= 4.0f) && (E (G->self)->ad_walkframe <= 9.0f))
		{
			// self.frame = $summon1 + self.ad_walkframe;
			QSETF (G->self, fld::frame, 612558, 33.0f + E (G->self)->ad_walkframe);
			if ((E (G->self)->ad_walkframe == 9.0f) && (E (G->self)->ad_attack_count == 1.0f))
			{
				qc::ad_Spawn_judgeMin ();
			}
			else
			{
				qc::ad_Setup_judgeMin (game::self ());
			}
		}
	}
	if (E (G->self)->ad_walkframe > 8.0f)
	{
		game::self ().set (&qfields::ad_attack_count, E (G->self)->ad_attack_count - 1.0f);
		if (E (G->self)->ad_attack_count > 0.0f)
		{
			game::self ().set (&qfields::ad_walkframe, 3.0f);
			// else self.frame = $summon1 + (13-self.ad_walkframe);
		}
		else
		{
			game::self ().set (&qfields::frame, 33.0f + (13.0f - E (G->self)->ad_walkframe));
		}
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	if (E (G->self)->ad_walkframe > 13.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
		qc::ad_Resist_ChangeType (G->self, 0.0f);
		// Fight mode
		game::self ().set (&qfields::style, qk::ad_JUDGE_PHASE2);
		game::self ().set (&qfields::ad_part_exitbusy, 0.0f);
		QCALLD (E (G->self)->ad_th_run);
	}
}

// ad/ad_mon_bossjudicator.qc:1727
void ad_judge_summon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_summon);
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		game::self ().set (&qfields::think, E (G->self)->ad_th_run);
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	game::self ().set (&qfields::think, game::Fn (fnum::ad_judge_summonframe));
	qc::ad_Resist_ChangeType (G->self, 1.0f);
	game::self ().set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
	game::self ().set (&qfields::lip, E (G->self)->ad_attack_summon);
	while (frame.turn () && (E (G->self)->lip > 0.0f))
	{
		// Try 4 times, no infinite loops
		game::self ().set (&qfields::cnt, 4.0f);
		while (frame.turn () && (E (G->self)->cnt > 0.0f))
		{
			QSETV (OFS_RETURN, qc::ad_vecrand (E (G->self)->ad_bossminbase, E (G->self)->ad_bossminrnd, 1.0f));
			QSETV3 (G->self, fld::pos2, 612639, QV (OFS_RETURN));
			if (E (G->self)->pos2.z < E (G->self)->maxs.z)
			{
				QSETF (G->self, fld::pos2_z, 612646, E (G->self)->maxs.z);
			}
			game::self ().set (&qfields::pos1, E (G->self)->origin + E (G->self)->pos2);
			float t90 = qc::ad_find_minionspace (E (G->self)->pos1);
			game::self ().set (&qfields::aflag, t90);
			game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
			if (!(E (G->self)->aflag == 1.0f))
				continue;
			game::self ().set (&qfields::cnt, -10.0f);
		}
		if (E (G->self)->cnt == -10.0f)
		{
			Ent (E (G->self)->ad_bossminchain).set (&qfields::origin, E (G->self)->pos1);
		}
		else
		{
			Ent (E (G->self)->ad_bossminchain).set (&qfields::origin, E (G->self)->origin);
		}
		game::self ().set (&qfields::ad_bossminchain, E (E (G->self)->ad_bossminchain)->ad_entchain);
		game::self ().set (&qfields::lip, E (G->self)->lip - 1.0f);
	}
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::ad_attack_count, 2.0f);
	qc::ad_judge_summonframe ();
}

// ad/ad_mon_bossjudicator.qc:1781
void ad_judge_pain (Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_pain);
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		if (qc::ad_judge_WaveCheck () == 1.0f)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
	}
	qc::ad_monster_pain_check (game::self (), ad_attacker, ad_damage);
	if (E (G->self)->ad_pain_check > 0.0f)
	{
		qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->ad_pain_sound.bits ())), 1.0f, qk::ATTN_NORM);
		QSETF (G->self, fld::ad_pain_finished, 612728, G->time + 2.0f);
		if ((E (G->self)->ad_pain_check == 1.0f) || (E (G->self)->ad_pain_check == 2.0f))
		{
			game::playFrame (game::Fn (fnum::ad_judge_painA1));
		}
	}
}

// ad/ad_mon_bossjudicator.qc:1833
void ad_judge_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_die);
	qc::ad_monster_death_precheck ();
	// Finally Judge Dead!
	game::self ().set (&qfields::state, qk::ad_JUDGE_DEAD);
	// Remove effects on death
	game::self ().set (&qfields::effects, 0.0f);
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
		qc::ad_justice_remove_attachment (game::self ());
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_MONJUDGE)
	{
		if (QI (QCPP_SNE (E (G->self)->ad_message2, qstr::empty)))
		{
			qc::ad_trigger_strs (Str (QI (E (G->self)->ad_message2.bits ())), G->self);
		}
	}
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, qk::ATTN_NORM);
		if (qbi::random () > 0.5f)
		{
			game::playFrame (game::Fn (fnum::ad_judge_dieA1));
			return;
		}
		game::playFrame (game::Fn (fnum::ad_judge_dieB1));
	}
}

// ad/ad_mon_bossjudicator.qc:1864
float ad_judge_minionsetup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_minionsetup);
	self.set (&qfields::lip, self->ad_attack_summon);
	int ad_min_first = G->world.ofs ();
	int ad_min_prev = G->world.ofs ();
	while (frame.turn () && (self->lip > 0.0f))
	{
		G->ad_newmis = Ent (bi::spawn ().ofs ());
		G->ad_newmis.set (&qfields::origin, self->origin);
		G->ad_newmis.set (&qfields::owner, self);
		if (!ad_min_first)
		{
			ad_min_first = G->ad_newmis.ofs ();
		}
		if (!ad_min_prev)
		{
			ad_min_prev = G->ad_newmis.ofs ();
		}
		else
		{
			Ent (ad_min_prev).set (&qfields::ad_entchain, G->ad_newmis);
			ad_min_prev = G->ad_newmis.ofs ();
		}
		self.set (&qfields::lip, self->lip - 1.0f);
	}
	if (ad_min_first)
	{
		G->ad_newmis.set (&qfields::ad_entchain, Ent (ad_min_first));
		self.set (&qfields::ad_bossminchain, Ent (ad_min_first));
		return 0.0f;
	}
	return 1.0f;
}

// ad/ad_mon_bossjudicator.qc:1899
void ad_judge_spawntether (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_spawntether);
	self.set (&qfields::ad_movelast, bi::spawn ());
	self->ad_movelast.set (&qfields::owner, self);
	self->ad_movelast.set (&qfields::ad_classtype, qk::ad_CT_TETHERENT);
	self->ad_movelast.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self->ad_movelast.set (&qfields::solid, qk::SOLID_NOT);
	self->ad_movelast.set (&qfields::origin, self->origin);
	bi::setsize (self->ad_movelast, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
}

// ad/ad_mon_bossjudicator.qc:1914
void ad_judge_readyframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_readyframe);
	// Can take damage
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	// Time to fight!
	self.set (&qfields::style, qk::ad_JUDGE_PHASE2);
	// restore resistance
	qc::ad_Resist_ChangeType (self, 0.0f);
	qc::ad_monster_targets (self);
}

// ad/ad_mon_bossjudicator.qc:1931
void ad_judge_awake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_awake);
	const Ent self = game::self ();
	if (self->ad_classtype == qk::ad_CT_MONJUSTICE)
	{
		return;
	}
	// No more triggers
	self.set (&qfields::use, game::Fn (fnum::ad_SUB_Null));
	// Bursting intro sequence
	self.set (&qfields::style, qk::ad_JUDGE_PHASE1);
	// Reset flag (no user settings)
	self.set (&qfields::flags, qk::FL_MONSTER);
	// self.frame = $stand1; self.skin = self.ad_exactskin;
	self.set (&qfields::frame, 79.0f);
	self.set (&qfields::skin, self->ad_exactskin);
	// Setup bounding box
	qc::ad_monster_bbox (self);
	// Still immune to damage
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	// Average Speed
	self.set (&qfields::yaw_speed, 20.0f);
	// Make sure stationary
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// reset for animation
	self.set (&qfields::ad_walkframe, 0.0f);
	// Total amount of minions
	self.set (&qfields::ad_attack_summon, G->ad_skill + 1.0f);
	if (self->ad_tetherrange < 32.0f)
	{
		self.set (&qfields::ad_tetherrange, qk::ad_MONAI_MAXJUDGE);
	}
	if (self->ad_bossminbase <= 64.0f)
	{
		self.set (&qfields::ad_bossminbase, qk::ad_MONAI_BOSS_SUMDIST);
	}
	if (self->ad_bossminrnd <= 64.0f)
	{
		self.set (&qfields::ad_bossminrnd, qk::ad_MONAI_BOSS_SUMRND);
	}
	if (self->ad_attack_summon > 3.0f)
	{
		self.set (&qfields::ad_attack_summon, 3.0f);
	}
	if (qc::ad_judge_minionsetup (self) != 0.0f)
	{
		bi::dprint (qstr::cannot_create_minion_chain_nl);
		// ad_spawn_marker(self.origin+'0 0 32', ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin + glm::vec3 (0.0f, 0.0f, 32.0f), 0.0f);
		qc::ad_entity_hide (G->self);
		return;
	}
	if (QCPP_SEQ (self->ad_tethertarget, qstr::empty))
	{
		bi::dprint (qstr::generated_tetherpoint_nl);
		qc::ad_judge_spawntether (self);
	}
	else
	{
		self.set (&qfields::ad_movelast, bi::find (G->world, fld::targetname, self->ad_tethertarget));
	}
	if (!self->ad_movelast)
	{
		bi::dprint (qstr::tether_target_not_found_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		qc::ad_entity_hide (G->self);
		return;
	}
	qc::ad_spawn_marker (E (self->ad_movelast)->origin + glm::vec3 (0.0f, 0.0f, 8.0f), qk::ad_SPNMARK_RED);
	if (self->ad_nospawndamage == 0.0f)
	{
		qc::ad_spawn_tdeath (self->origin, G->self);
	}
	if (!QI ((float)((int)self->spawnflags & (int)qk::ad_MON_SPAWN_NOGFX)))
	{
		qc::ad_spawn_tfog (self->origin);
	}
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	// Setup model
	bi::setmodel (G->self, self->mdl);
	// Restore BB size
	bi::setsize (G->self, self->ad_bbmins, self->ad_bbmaxs);
	if (self->ad_delaymonstercount != 0.0f)
	{
		self.set (&qfields::ad_delaymonstercount, 0.0f);
		self.set (&qfields::ad_nomonstercount, 0.0f);
		G->total_monsters = G->total_monsters + 1.0f;
		qc::ad_update_hud_totals (qk::ad_HUD_MONSTERS);
	}
	// Save for Later
	qc::ad_Resist_Save (G->self);
	// resist everything
	qc::ad_Resist_ChangeType (G->self, 1.0f);
	self.set (&qfields::deadflag, qk::DEAD_NO);
	self.set (&qfields::ad_liquidcheck, 0.0f);
	self.set (&qfields::ad_liquidbase, 0.0f);
	self.set (&qfields::ad_dmgtimeframe, 0.0f);
	self.set (&qfields::ad_dmgcombined, 0.0f);
	if (self->ad_bosswave < 1.0f)
	{
		self.set (&qfields::ad_bosswavetotal, 4.0f);
	}
	else
	{
		self.set (&qfields::ad_bosswavetotal, self->ad_bosswave);
	}
	self.set (&qfields::ad_bosswave, 1.0f);
	if (self->ad_bosswaveqty < 1.0f)
	{
		self.set (&qfields::ad_bosswaveqty, 500.0f);
	}
	self.set (&qfields::max_health, self->ad_bosswavetotal * self->ad_bosswaveqty);
	qc::ad_judge_WaveSetupHP (self);
	// Make pain go away
	self.set (&qfields::ad_pain_finished, G->time + 3.0f);
	// Reset attack system
	self.set (&qfields::ad_attack_finished, G->time + 2.0f);
	self.set (&qfields::ad_movetarget, G->world);
	self.set (&qfields::goalentity, G->world);
	self.set (&qfields::enemy, G->world);
	if (QI (QCPP_SNE (self->message, qstr::empty)))
	{
		qc::ad_trigger_strs (self->message, G->self);
		self.set (&qfields::message, qstr::empty);
	}
	self.set (&qfields::ad_message2, self->target);
	self.set (&qfields::ad_deathtarget, qstr::empty);
	self.set (&qfields::ad_target2, qstr::empty);
	self.set (&qfields::target, qstr::empty);
	qc::ad_judge_readyframe (self);
}

// ad/ad_mon_bossjudicator.qc:2045
void ad_monster_judicator (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_judicator);
	if (qc::ad_monster_checkspawn (self) == 1.0f)
	{
		return;
	}
	// Judicator Knight
	self.set (&qfields::mdl, qstr::progs_mon_judge_mdl);
	// Bloody head
	self.set (&qfields::ad_headmdl, qstr::progs_h_judge_mdl);
	// Broken sword
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_judgesword_mdl);
	// Boot lying down
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_judgeboot_mdl);
	// Shoulder pad
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_judgeshould_mdl);
	bi::precache_model (self->mdl);
	bi::precache_model (self->ad_headmdl);
	bi::precache_model (self->ad_gib1mdl);
	bi::precache_model (self->ad_gib2mdl);
	bi::precache_model (self->ad_gib3mdl);
	self.set (&qfields::ad_gib1sound, qk::ad_GIB_IMPACT_METALA);
	self.set (&qfields::ad_idle_sound, qstr::judge_idle1_wav);
	bi::precache_sound (self->ad_idle_sound);
	bi::precache_model (Str (G->ad_MODEL_PROJ_RINGSHOCK));
	bi::precache_sound (qstr::judge_smash_roar_wav);
	bi::precache_sound (qstr::judge_smash_ground_wav);
	bi::precache_sound (qstr::judge_smash_hit_wav);
	bi::precache_sound (qstr::judge_smash_hitheavy_wav);
	if ((float)((int)self->spawnflags & (int)qk::ad_MON_JUDGE_BLUE) != 0.0f)
	{
		self.set (&qfields::skin, 1.0f);
	}
	else
	{
		self.set (&qfields::skin, 0.0f);
	}
	qc::ad_PreCache_Flame ();
	bi::precache_model (Str (G->ad_MODEL_PROJ_JUDGER));
	bi::precache_sound (qstr::judge_magic_attack_wav);
	bi::precache_sound (qstr::judge_magic_fire_wav);
	bi::precache_sound (qstr::judge_magic_hit_wav);
	bi::precache_sound (qstr::judge_flame_attack_wav);
	bi::precache_sound (qstr::judge_leap1_wav);
	self.set (&qfields::ad_sight_sound, qstr::judge_sight1_wav);
	bi::precache_sound (self->ad_sight_sound);
	self.set (&qfields::ad_pain_sound, qstr::judge_pain1_wav);
	self.set (&qfields::ad_death_sound, qstr::judge_death1_wav);
	bi::precache_sound (self->ad_pain_sound);
	bi::precache_sound (self->ad_death_sound);
	bi::precache_sound (qstr::judge_elec_arch1_wav);
	bi::precache_sound (qstr::judge_elec_arch2_wav);
	bi::precache_sound (qstr::judge_summon_wav);
	bi::precache_sound (qstr::judge_sword_draw_wav);
	bi::precache_sound (qstr::judge_sword_sheath_wav);
	bi::precache_sound (qstr::weapons_sword1a_wav);
	bi::precache_sound (qstr::weapons_sword1b_wav);
	bi::precache_sound (qstr::weapons_sword2a_wav);
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_XMASSIVE);
	}
	self.set (&qfields::ad_gibhealth, -60.0f);
	// Starts complete
	self.set (&qfields::ad_gibbed, 0.0f);
	// Really low chance of pain
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// No axe advantage
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// High pain level
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// High infighting damage
	if (self->ad_infightextra <= 0.0f)
	{
		self.set (&qfields::ad_infightextra, 4.0f);
	}
	// Giant feet
	self.set (&qfields::ad_steptype, qk::ad_FS_TYPELARGE);
	// No Poison version
	self.set (&qfields::ad_poisonous, 0.0f);
	// Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, 1.0f);
	// No waves setup
	self.set (&qfields::style, qk::ad_JUDGE_PHASE0);
	// Default state
	self.set (&qfields::state, qk::ad_JUDGE_STAND);
	// Default sword position
	self.set (&qfields::ad_weaponstate, qk::ad_JUDGE_SWSHOULDER);
	// Avoid idleD if patrolling
	self.set (&qfields::ad_attack_switch, 0.0f);
	// No alternative walk
	self.set (&qfields::ad_move_altwalk, 0.0f);
	// Not started combat yet
	self.set (&qfields::ad_attack_active, 0.0f);
	// swing/smash range
	self.set (&qfields::ad_meleerange, qk::ad_MONAI_CLOSEJUDGE);
	// Smash contact sound
	self.set (&qfields::ad_meleecontact, 0.0f);
	// Arrow spawn height
	self.set (&qfields::ad_meleeoffset, glm::vec3 (24.0f, 0.0f, 32.0f));
	// Firewall ground explosion
	self.set (&qfields::ad_attack_offset, glm::vec3 (32.0f, 0.0f, -16.0f));
	// Fireline starting point
	self.set (&qfields::ad_attack_offset2, glm::vec3 (48.0f, 0.0f, 0.0f));
	// Hilt of summon sword
	self.set (&qfields::ad_attack_offset3, glm::vec3 (24.0f, 8.0f, 112.0f));
	// Movement vector along sword
	self.set (&qfields::ad_attack_offset4, glm::vec3 (-16.0f, -12.0f, 32.0f));
	self.set (&qfields::ad_deathstring, qstr::was_judged_unworthy_by_the_judicator);
	self.set (&qfields::ad_attack_timer, 0.0f);
	self.set (&qfields::ad_attack_count, 0.0f);
	self.set (&qfields::ad_part_exitsound, 1.0f);
	self.set (&qfields::ad_part_exitpuff, 1.0f);
	self.set (&qfields::ad_part_exitbusy, 0.0f);
	self.set (&qfields::ad_part_exitfade, 0.0f);
	if (self->ad_proj_trqty <= 1.0f)
	{
		self.set (&qfields::ad_proj_trqty, 32.0f);
	}
	if (self->ad_proj_trdist <= 1.0f)
	{
		self.set (&qfields::ad_proj_trdist, 32.0f);
	}
	if (self->ad_proj_limit > qk::ad_PROJ_MAXLIMIT)
	{
		self.set (&qfields::ad_proj_limit, qk::ad_PROJ_MAXLIMIT);
	}
	if (qc::ad_CheckZeroVector (self->ad_proj_attqty) != 0.0f)
	{
		self.set (&qfields::ad_proj_attqty, glm::vec3 (3.0f, 2.0f, 7.0f));
	}
	if (qc::ad_CheckZeroVector (self->ad_jumpdist) != 0.0f)
	{
		self.set (&qfields::ad_jumpdist, glm::vec3 (450.0f, 0.0f, 225.0f));
	}
	if (self->ad_jumprange.x <= 0.0f)
	{
		QSETF (self, fld::ad_jumprange_x, 613282, qk::ad_MONAI_JUMPJUDGENEAR);
	}
	if (self->ad_jumprange.y <= self->ad_jumprange.x)
	{
		QSETF (self, fld::ad_jumprange_y, 613288, qk::ad_MONAI_JUMPJUDGEFAR);
	}
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	self.set (&qfields::ad_resist_cells, 0.75f);
	self.set (&qfields::ad_resist_rockets, 0.75f);
	// Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, 1.0f);
	// Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, 1.0f);
	self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_JudgeCheckAttack));
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_judge_stand));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_judge_walk));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_judge_run));
	self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_judge_melee));
	self.set (&qfields::ad_th_charge, game::Fn (fnum::ad_SUB_Null));
	self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_judge_range));
	self.set (&qfields::ad_th_jump, game::Fn (fnum::ad_judge_jump));
	self.set (&qfields::ad_th_jumpexit, game::Fn (fnum::ad_judge_jump6));
	self.set (&qfields::ad_th_summon, game::Fn (fnum::ad_judge_summon));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_judge_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_judge_die));
	self.set (&qfields::ad_classtype, qk::ad_CT_MONJUDGE);
	self.set (&qfields::ad_classgroup, qk::ad_CG_DCAPTAIN);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	self.set (&qfields::max_health, qk::ad_MEGADEATH);
	self.set (&qfields::health, qk::ad_MEGADEATH);
	self.set (&qfields::ad_pain_finished, qk::ad_LARGE_TIMER);
	// Immune to damage
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	// Reset flag (no user settings)
	self.set (&qfields::flags, qk::FL_MONSTER);
	// Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, 1.0f);
	// Prevent axe damage
	self.set (&qfields::ad_reflectaxe, 1.0f);
	qc::ad_setup_passivestate_boss (self);
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::missing_targetname_name_nl);
		qc::ad_spawn_marker (self->origin, qk::ad_SPNMARK_YELLOW);
		return;
	}
	if (QCPP_SEQ (self->ad_tethertarget, qstr::empty))
	{
		bi::dprint (qstr::missing_tether_target_nl);
	}
	if (self->ad_nomonstercount > 0.0f || self->ad_delaymonstercount > 0.0f)
	{
		if (E (G->world)->ad_no_moncountdevmsg <= 0.0f)
		{
			game::dprint (qstr::dot_dot_dot_dot_dot_dot, self->targetname, qstr::no_monster_count_nl);
		}
	}
	else
	{
		G->total_monsters = G->total_monsters + 1.0f;
	}
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::ad_exactskin, self->skin);
	qc::ad_monster_devmarker (self);
	self.set (&qfields::use, game::Fn (fnum::ad_judge_awake));
}

// ad/ad_mon_bossjudicator.qc:2229
void ad_monster_justice ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_justice);
	const Ent self = game::self ();
	// Justice Knight
	self.set (&qfields::mdl, qstr::progs_mon_justice_mdl);
	// Bloody head
	self.set (&qfields::ad_headmdl, qstr::progs_h_justice_mdl);
	// Broken sword
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_justicesword_mdl);
	// Boot lying down
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_justiceboot_mdl);
	// Shoulder pad
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_justiceshould_mdl);
	bi::precache_model (self->mdl);
	bi::precache_model (self->ad_headmdl);
	bi::precache_model (self->ad_gib1mdl);
	bi::precache_model (self->ad_gib2mdl);
	bi::precache_model (self->ad_gib3mdl);
	self.set (&qfields::ad_gib1sound, qk::ad_GIB_IMPACT_METALA);
	self.set (&qfields::ad_idle_sound, qstr::justice_idle1_wav);
	bi::precache_sound (self->ad_idle_sound);
	bi::precache_sound (qstr::justice_smash_hit_wav);
	bi::precache_sound (qstr::justice_smash_hitheavy_wav);
	qc::ad_PreCache_Flame ();
	bi::precache_model (Str (G->ad_MODEL_PROJ_JUDGER));
	self.set (&qfields::ad_weaponglow, qstr::progs_s_judgemagic_spr);
	bi::precache_model (self->ad_weaponglow);
	bi::precache_sound (qstr::justice_magic_attack_wav);
	bi::precache_sound (qstr::justice_magic_fire_wav);
	bi::precache_sound (qstr::justice_magic_hit_wav);
	bi::precache_sound (qstr::justice_flame_attack_wav);
	bi::precache_sound (qstr::justice_flame_fire_wav);
	bi::precache_sound (qstr::justice_flame_explode_wav);
	bi::precache_sound (qstr::justice_leap1_wav);
	self.set (&qfields::ad_sight_sound, qstr::justice_sight1_wav);
	bi::precache_sound (self->ad_sight_sound);
	self.set (&qfields::ad_pain_sound, qstr::justice_pain1_wav);
	self.set (&qfields::ad_death_sound, qstr::justice_death1_wav);
	bi::precache_sound (self->ad_pain_sound);
	bi::precache_sound (self->ad_death_sound);
	bi::precache_sound (qstr::justice_sword_draw_wav);
	bi::precache_sound (qstr::justice_sword_sheath_wav);
	bi::precache_sound (qstr::weapons_sword1a_wav);
	bi::precache_sound (qstr::weapons_sword1b_wav);
	bi::precache_sound (qstr::weapons_sword2a_wav);
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// No interaction with world
	self.set (&qfields::solid, qk::SOLID_NOT);
	// Static item, no movement
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_JUSTICE);
	}
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 600.0f);
	}
	self.set (&qfields::ad_gibhealth, -60.0f);
	// Starts complete
	self.set (&qfields::ad_gibbed, 0.0f);
	// Really low chance of pain
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// No axe advantage
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// High pain level
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// High infighting damage
	if (self->ad_infightextra <= 0.0f)
	{
		self.set (&qfields::ad_infightextra, 2.0f);
	}
	// Giant feet
	self.set (&qfields::ad_steptype, qk::ad_FS_TYPELARGE);
	// No Poison version
	self.set (&qfields::ad_poisonous, 0.0f);
	// Default state
	self.set (&qfields::state, qk::ad_JUDGE_STAND);
	// Default sword position
	self.set (&qfields::ad_weaponstate, qk::ad_JUDGE_SWSHOULDER);
	// Avoid idleD if patrolling
	self.set (&qfields::ad_attack_switch, 0.0f);
	// Not started combat yet
	self.set (&qfields::ad_attack_active, 0.0f);
	// swing/smash range
	self.set (&qfields::ad_meleerange, qk::ad_MONAI_CLOSEJUDGE);
	// Smash contact sound
	self.set (&qfields::ad_meleecontact, 0.0f);
	// Arrow spawn height
	self.set (&qfields::ad_meleeoffset, glm::vec3 (24.0f, 0.0f, 32.0f));
	// Firewall ground explosion
	self.set (&qfields::ad_attack_offset, glm::vec3 (32.0f, 0.0f, -16.0f));
	self.set (&qfields::ad_deathstring, qstr::was_cut_down_by_the_sword);
	self.set (&qfields::ad_attack_timer, 0.0f);
	self.set (&qfields::ad_attack_count, 0.0f);
	self.set (&qfields::ad_part_exitsound, 1.0f);
	self.set (&qfields::ad_part_exitpuff, 1.0f);
	self.set (&qfields::ad_part_exitbusy, 0.0f);
	self.set (&qfields::ad_part_exitfade, 0.0f);
	if (self->ad_proj_limit > qk::ad_PROJ_MAXLIMIT)
	{
		self.set (&qfields::ad_proj_limit, qk::ad_PROJ_MAXLIMIT);
	}
	if (qc::ad_CheckZeroVector (self->ad_proj_attqty) != 0.0f)
	{
		self.set (&qfields::ad_proj_attqty, glm::vec3 (3.0f, 2.0f, 7.0f));
	}
	if (qc::ad_CheckZeroVector (self->ad_jumpdist) != 0.0f)
	{
		self.set (&qfields::ad_jumpdist, glm::vec3 (500.0f, 0.0f, 250.0f));
	}
	if (self->ad_jumprange.x <= 0.0f)
	{
		QSETF (G->self, fld::ad_jumprange_x, 613548, qk::ad_MONAI_JUMPJUSTICENEAR);
	}
	if (self->ad_jumprange.y <= self->ad_jumprange.x)
	{
		QSETF (G->self, fld::ad_jumprange_y, 613554, qk::ad_MONAI_JUMPJUSTICEFAR);
	}
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	self.set (&qfields::ad_th_checkattack, game::Fn (fnum::ad_JusticeCheckAttack));
	self.set (&qfields::ad_th_stand, game::Fn (fnum::ad_judge_stand));
	self.set (&qfields::ad_th_walk, game::Fn (fnum::ad_judge_walk));
	self.set (&qfields::ad_th_run, game::Fn (fnum::ad_judge_run));
	self.set (&qfields::ad_th_melee, game::Fn (fnum::ad_judge_melee));
	self.set (&qfields::ad_th_charge, game::Fn (fnum::ad_judge_chargeframe));
	self.set (&qfields::ad_th_missile, game::Fn (fnum::ad_judge_range));
	self.set (&qfields::ad_th_jump, game::Fn (fnum::ad_judge_jump));
	self.set (&qfields::ad_th_jumpexit, game::Fn (fnum::ad_judge_jump6));
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_judge_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_judge_die));
	self.set (&qfields::ad_classtype, qk::ad_CT_MONJUSTICE);
	self.set (&qfields::ad_classgroup, qk::ad_CG_DCAPTAIN);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	qc::ad_monster_start ();
}

// ad/ad_mon_bossjudicator.qc:2357
void ad_monster_baron ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_baron);
	qc::ad_monster_justice ();
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_bossjudicator[] = {
	// ad/ad_mon_bossjudicator.qc:1204
	{fnum::ad_judge_jump1, 96, fnum::ad_judge_jump2, [] (Ent self) { qc::ad_ai_face (self); }}, // $jump1
	{fnum::ad_judge_jump2, 97, fnum::ad_judge_jump3, ad_judge_jump2_act}, // $jump2
	{fnum::ad_judge_jump3, 98, fnum::ad_judge_jump4}, // $jump3
	{fnum::ad_judge_jump4, 99, fnum::ad_judge_jump5}, // $jump4
	{fnum::ad_judge_jump5, 100, fnum::ad_judge_jump5, ad_judge_jump5_act}, // $jump5
	{fnum::ad_judge_jump6, 101, fnum::ad_judge_jump7, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); }}, // $jump6
	{fnum::ad_judge_jump7, 102, fnum::ad_judge_run, ad_judge_jump7_act}, // $jump7

	// ad/ad_mon_bossjudicator.qc:1774
	{fnum::ad_judge_painA1, 63, fnum::ad_judge_painA2}, // $painA1
	{fnum::ad_judge_painA2, 64, fnum::ad_judge_painA3}, // $painA2
	{fnum::ad_judge_painA3, 65, fnum::ad_judge_painA4}, // $painA3
	{fnum::ad_judge_painA4, 66, fnum::ad_judge_run}, // $painA4

	// ad/ad_mon_bossjudicator.qc:1807
	{fnum::ad_judge_dieA1, 112, fnum::ad_judge_dieA2}, // $deathA1
	{fnum::ad_judge_dieA2, 113, fnum::ad_judge_dieA3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathA2
	{fnum::ad_judge_dieA3, 114, fnum::ad_judge_dieA4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathA3
	{fnum::ad_judge_dieA4, 115, fnum::ad_judge_dieA5}, // $deathA4
	{fnum::ad_judge_dieA5, 116, fnum::ad_judge_dieA6}, // $deathA5
	{fnum::ad_judge_dieA6, 117, fnum::ad_judge_dieA7, [] (Ent self) { QCPP_VM (); qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_GIB_SOUND_METALA), 1.0f, qk::ATTN_NORM); }}, // $deathA6
	{fnum::ad_judge_dieA7, 118, fnum::ad_judge_dieA8}, // $deathA7
	{fnum::ad_judge_dieA8, 119, fnum::ad_judge_dieA9}, // $deathA8
	{fnum::ad_judge_dieA9, 120, fnum::ad_judge_dieA10, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathA9
	{fnum::ad_judge_dieA10, 121, fnum::ad_judge_dieA10, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathA10

	// ad/ad_mon_bossjudicator.qc:1820
	{fnum::ad_judge_dieB1, 103, fnum::ad_judge_dieB2}, // $deathB1
	{fnum::ad_judge_dieB2, 104, fnum::ad_judge_dieB3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathB2
	{fnum::ad_judge_dieB3, 105, fnum::ad_judge_dieB4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathB3
	{fnum::ad_judge_dieB4, 106, fnum::ad_judge_dieB5}, // $deathB4
	{fnum::ad_judge_dieB5, 107, fnum::ad_judge_dieB6}, // $deathB5
	{fnum::ad_judge_dieB6, 108, fnum::ad_judge_dieB7}, // $deathB6
	{fnum::ad_judge_dieB7, 109, fnum::ad_judge_dieB8, [] (Ent self) { QCPP_VM (); qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_GIB_SOUND_METALA), 1.0f, qk::ATTN_NORM); }}, // $deathB7
	{fnum::ad_judge_dieB8, 110, fnum::ad_judge_dieB9, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathB8
	{fnum::ad_judge_dieB9, 111, fnum::ad_judge_dieB9, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathB9
};
// clang-format on
extern const game::FrameTable ad_mon_bossjudicator_frames {frames_ad_mon_bossjudicator,
                                                           (int)Q_COUNTOF (frames_ad_mon_bossjudicator)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
